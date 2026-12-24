#include <algorithm>
#include <chrono>
#include <cmath>
#include <functional>
#include <ranges>
#include <stdexcept>
#include <utility>

#include <trantor/utils/Logger.h>

#include "asterapplication.h"
#include "asterevent.h"
#include "astermdapi.h"

#include "astermarketengine.h"

AsterMarketEngine::AsterMarketEngine()
    : m_api(std::make_unique<AsterMdApi>())
    , m_market()
    , m_intervals()
    , m_barBuilders()
    , m_subscribedCodes()
    , m_subscribing(false)
    , m_unsubscribing(false)
    , m_marketChanged(false)
    , m_timerId(0)
    , m_running(false)
{
}

AsterMarketEngine::~AsterMarketEngine()
{
    stop();
}

AsterError AsterMarketEngine::start(const AsterCtpAddress& address)
{
    if (!asterApp.isCurrentThread())
    {
        return AsterError(-1, "请在应用主线程启动行情引擎");
    }
    if (m_running)
    {
        return AsterError(-1, "行情引擎已启动");
    }

    asterApp.subscribe(AsterEvent::MarketLoaded, this, &AsterMarketEngine::onMarketLoaded);
    asterApp.subscribe(AsterEvent::MdConnected, this, &AsterMarketEngine::onMarketConnected);
    asterApp.subscribe(AsterEvent::MdDisconnected, this, &AsterMarketEngine::onMarketDisconnected);
    asterApp.subscribe(AsterEvent::MdLoginFinished, this, &AsterMarketEngine::onMarketSessionChanged);
    asterApp.subscribe(AsterEvent::MdLogoutFinished, this, &AsterMarketEngine::onMarketSessionChanged);
    asterApp.subscribe(AsterEvent::MdSubscribed, this, &AsterMarketEngine::onSubscribed);
    asterApp.subscribe(AsterEvent::MdUnsubscribed, this, &AsterMarketEngine::onUnsubscribed);
    asterApp.subscribe(AsterEvent::MdTickReceived, this, &AsterMarketEngine::onTickReceived);

    m_timerId = asterApp.runEvery(std::chrono::seconds(1), this, &AsterMarketEngine::onTimer);
    if (m_timerId == 0)
    {
        asterApp.unsubscribe(this);
        return AsterError(-1, "行情定时器启动失败");
    }
    const AsterError error = m_api->start(address);
    if (error)
    {
        asterApp.cancelTimer(m_timerId);
        m_timerId = 0;
        asterApp.unsubscribe(this);
        return error;
    }
    m_running = true;
    return AsterError();
}

void AsterMarketEngine::stop()
{
    if (!m_running)
    {
        return;
    }
    if (!asterApp.isCurrentThread())
    {
        throw std::logic_error("请在应用主线程停止行情引擎");
    }

    m_running = false;
    asterApp.cancelTimer(m_timerId);
    m_timerId = 0;
    asterApp.unsubscribe(this);
    m_api->stop();
    resetSubscriptions();
}

bool AsterMarketEngine::isRunning() const noexcept
{
    return m_running;
}

AsterMdApi* AsterMarketEngine::api() noexcept
{
    return m_api.get();
}

const AsterMarket& AsterMarketEngine::market() const noexcept
{
    return m_market;
}

AsterError AsterMarketEngine::setIntervals(const std::vector<AsterInterval>& intervals)
{
    AsterBarBuilderGroup configuration;
    if (!configuration.setIntervals(intervals))
    {
        return AsterError(-1, "K 线周期无效或重复");
    }
    std::vector<AsterInterval> selected = configuration.intervals();
    if (selected == m_intervals)
    {
        return AsterError();
    }

    // 新周期需要沿用各合约的累计基准，全部配置成功后再替换。
    decltype(m_barBuilders) groups(m_barBuilders);
    for (AsterBarBuilderGroup& group : std::views::values(groups))
    {
        if (!group.setIntervals(selected))
        {
            return AsterError(-1, std::string("无法更新合约的 K 线周期 ") + group.instrumentCode());
        }
    }

    const std::vector<AsterBar> bars = m_market.bars();
    m_market.clearBars();
    for (const AsterBar& bar : bars)
    {
        if (configuration.containsInterval(bar.interval()))
        {
            m_market.updateBar(bar);
        }
    }
    m_barBuilders.swap(groups);
    m_intervals.swap(selected);
    return AsterError();
}

const std::vector<AsterInterval>& AsterMarketEngine::intervals() const noexcept
{
    return m_intervals;
}

void AsterMarketEngine::onMarketLoaded(const AsterMarket& market)
{
    AsterMarket next(market);
    // 资料加载期间行情仍在更新，沿用同一合约的最新快照。
    for (const AsterInstrument* instrument : m_market.instruments())
    {
        const std::string code = instrument->code();
        const AsterInstrument* current = next.instrument(code);
        if (!current || current->nativeCode() != instrument->nativeCode())
        {
            m_barBuilders.erase(code);
            continue;
        }

        if (m_market.containsTick(code))
        {
            next.updateTick(m_market.tick(code));
        }
        const AsterProduct* product = next.product(*current);
        const AsterTradingCalendar* calendar = product ? next.tradingCalendar(product->exchangeCode()) : nullptr;
        const decltype(m_barBuilders)::iterator it = m_barBuilders.find(code);
        if (it != m_barBuilders.end() &&
            (!calendar || it->second.tradingHours() != product->tradingHours() || it->second.tradingCalendar() != *calendar))
        {
            m_barBuilders.erase(it);
            continue;
        }
        for (const AsterBar& bar : m_market.bars(code))
        {
            next.updateBar(bar);
        }
    }
    m_market = std::move(next);
    for (const AsterExchange* exchange : m_market.exchanges())
    {
        if (!m_market.tradingCalendar(*exchange))
        {
            LOG_WARN << "交易所 " << exchange->code() << " 缺少交易日历，无法校正夜盘或合成 K 线";
        }
    }
    syncSubscriptions();
}

void AsterMarketEngine::onMarketConnected()
{
    const AsterError error = m_api->login();
    if (error)
    {
        LOG_ERROR << "行情登录提交失败 " << error.toString();
        asterApp.publish(AsterEvent::MdLoginFinished, error);
    }
}

void AsterMarketEngine::onMarketDisconnected(int)
{
    resetSubscriptions();
}

void AsterMarketEngine::onMarketSessionChanged(const AsterError& error)
{
    if (!error)
    {
        resetSubscriptions();
        syncSubscriptions();
    }
}

void AsterMarketEngine::onSubscribed(const std::string& code, const AsterError& error, bool isLast)
{
    if (!error)
    {
        m_subscribedCodes.insert(code);
    }
    if (isLast)
    {
        m_subscribing = false;
        if (m_marketChanged)
        {
            syncSubscriptions();
        }
    }
}

void AsterMarketEngine::onUnsubscribed(const std::string& code, const AsterError& error, bool isLast)
{
    if (!error)
    {
        m_subscribedCodes.erase(code);
    }
    if (isLast)
    {
        m_unsubscribing = false;
        if (m_marketChanged)
        {
            syncSubscriptions();
        }
    }
}

void AsterMarketEngine::onTickReceived(const AsterTick& tick)
{
    AsterTick normalized(tick);
    if (!normalizeTick(normalized) || !m_market.updateTick(normalized))
    {
        return;
    }
    asterApp.post(AsterEvent::TickReceived, normalized);

    if (m_intervals.empty() || !std::isfinite(normalized.lastPrice()))
    {
        return;
    }

    const std::string& code = normalized.instrumentCode();
    decltype(m_barBuilders)::iterator it = m_barBuilders.find(code);
    if (it == m_barBuilders.end())
    {
        const AsterProduct& product = *m_market.product(*m_market.instrument(code));
        const AsterTradingCalendar* calendar = m_market.tradingCalendar(product.exchangeCode());
        if (!calendar)
        {
            return;
        }
        AsterBarBuilderGroup group(code, m_intervals);
        group.setTradingHours(product.tradingHours());
        group.setTradingCalendar(*calendar);
        it = m_barBuilders.emplace(code, std::move(group)).first;
    }

    AsterBarBuilderGroup& group = it->second;
    const Aster::BarStatus status = group.update(normalized);
    if (status == Aster::BarStatus::Ignored || status == Aster::BarStatus::Rejected)
    {
        return;
    }

    for (const AsterBarBuilder& builder : group.builders())
    {
        if (builder.hasCompletedBar())
        {
            const AsterBar completed = builder.completedBar();
            if (m_market.updateBar(completed))
            {
                asterApp.post(AsterEvent::BarCompleted, completed);
            }
        }

        if (builder.status() == Aster::BarStatus::Ignored || !builder.hasCurrentBar())
        {
            continue;
        }
        const AsterBar current = builder.currentBar();
        if (m_market.updateBar(current))
        {
            asterApp.post(builder.status() == Aster::BarStatus::Updated ? AsterEvent::BarUpdated : AsterEvent::BarStarted,
                          current);
        }
    }
}

void AsterMarketEngine::onTimer()
{
    const AsterDateTime now = AsterDateTime::currentDateTimeUtc();
    for (AsterBarBuilderGroup& group : std::views::values(m_barBuilders))
    {
        if (!group.finish(now))
        {
            continue;
        }
        for (const AsterBar& bar : group.completedBars())
        {
            if (m_market.updateBar(bar))
            {
                asterApp.post(AsterEvent::BarCompleted, bar);
            }
        }
    }
}

void AsterMarketEngine::resetSubscriptions()
{
    m_subscribedCodes.clear();
    m_subscribing = false;
    m_unsubscribing = false;
    m_marketChanged = false;
}

void AsterMarketEngine::syncSubscriptions()
{
    if (!m_running || !m_api->isLoggedIn())
    {
        return;
    }
    if (m_subscribing || m_unsubscribing)
    {
        m_marketChanged = true;
        return;
    }
    m_marketChanged = false;
    const AsterDate date = m_api->tradingDate();
    std::unordered_set<std::string> removals(m_subscribedCodes);
    std::vector<std::string> additions;
    for (const AsterInstrument* instrument : m_market.instruments())
    {
        if (!instrument->isListed(date) || instrument->lifePhase() == Aster::InstrumentLifePhase::Expired)
        {
            continue;
        }
        const std::string& code = instrument->nativeCode();
        if (removals.erase(code) == 0)
        {
            additions.push_back(code);
        }
    }

    if (!removals.empty())
    {
        const AsterError error = m_api->unsubscribe(std::vector<std::string>(removals.begin(), removals.end()));
        if (error)
        {
            LOG_ERROR << "行情退订提交失败 " << error.toString();
        }
        m_unsubscribing = !error;
    }
    if (!additions.empty())
    {
        const AsterError error = m_api->subscribe(additions);
        if (error)
        {
            LOG_ERROR << "行情订阅提交失败 " << error.toString();
        }
        m_subscribing = !error;
    }
}

bool AsterMarketEngine::normalizeTick(AsterTick& tick) const
{
    const AsterInstrument* instrument = m_market.instrumentByNativeCode(tick.nativeInstrumentCode());
    if (!instrument)
    {
        return false;
    }
    tick.setInstrumentCode(instrument->code());

    const AsterProduct& product = *m_market.product(*instrument);
    const AsterExchange& exchange = *m_market.exchange(product);
    const AsterTradingHours& hours = product.tradingHours();
    const AsterTradingCalendar* calendar = m_market.tradingCalendar(exchange);
    AsterDateTime local = tick.dateTime();
    if (local.isValid())
    {
        local = local.toTimeZone(exchange.timeZone());
    }
    const AsterTime clock = local.time();
    if (!clock.isValid() || !hours.contains(clock))
    {
        return false;
    }

    AsterDate actual = local.date();
    AsterDate trading = tick.tradingDate();
    if (hours.isDaySession(clock))
    {
        if (!actual.isValid())
        {
            actual = trading;
        }
        if (calendar)
        {
            if (!calendar->isTradingDay(actual))
            {
                return false;
            }
            trading = actual;
        }
        else if (trading != actual)
        {
            return false;
        }
    }
    else
    {
        if (!calendar)
        {
            return false;
        }

        // 凌晨时段属于前一自然日开盘的夜盘，周末及节假日由日历映射。
        const AsterTime firstDay = std::ranges::min_element(hours.day(), std::ranges::less(), &AsterTimeRange::start)->start();
        const int offset = clock < firstDay ? 1 : 0;
        const AsterDate night = calendar->nightDate(trading);
        if (night.isValid() && (!actual.isValid() || actual == night.addDays(offset)))
        {
            actual = night.addDays(offset);
        }
        else
        {
            const AsterDate mapped = calendar->tradingDayForNight(actual.addDays(-offset));
            if (night.isValid() && actual == trading &&
                (!mapped.isValid() || tick.receiveTime().toTimeZone(exchange.timeZone()).date() == night.addDays(offset)))
            {
                actual = night.addDays(offset);
            }
            else if (mapped.isValid())
            {
                trading = mapped;
            }
            else
            {
                return false;
            }
        }
    }
    tick.setTradingDate(trading);
    tick.setDateTime(AsterDateTime(actual, clock, exchange.timeZone()));
    return true;
}
