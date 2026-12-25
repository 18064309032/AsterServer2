#include <algorithm>
#include <chrono>
#include <cmath>
#include <ranges>
#include <stdexcept>
#include <utility>

#include <trantor/utils/Logger.h>

#include "astereventengine.h"
#include "events/market/asterbarevent.h"
#include "events/market/astermarketstateevent.h"
#include "events/market/astertickevent.h"
#include "events/market/astermarketerrorevent.h"
#include "astermdapi.h"
#include "astermdconfig.h"

#include "astermarketengine.h"

AsterMarketEngine::AsterMarketEngine(AsterEventEngine* eventEngine)
    : m_eventEngine(eventEngine)
    , m_api(std::make_unique<AsterMdApi>(eventEngine, this))
    , m_market()
    , m_intervals()
    , m_barBuilders()
    , m_subscribedCodes()
    , m_subscribing(false)
    , m_unsubscribing(false)
    , m_marketChanged(false)
    , m_timerId(0)
    , m_loggedIn(false)
{
    if (!m_eventEngine->registerObject(this))
    {
        throw std::logic_error("行情引擎已注册");
    }
    m_eventEngine->subscribe(this, &AsterMarketEngine::onStart);
    m_eventEngine->subscribe(this, &AsterMarketEngine::onStop);
    m_eventEngine->subscribe(this, &AsterMarketEngine::onMarketState);
}

AsterMarketEngine::~AsterMarketEngine()
{
    if (m_timerId != 0)
    {
        m_eventEngine->cancelTimer(m_timerId);
    }
    m_eventEngine->unsubscribe(this);
    m_eventEngine->unregisterObject(this);
}

void AsterMarketEngine::onStart(const AsterStartEvent&)
{
    const AsterMdConfig config(m_eventEngine->config()["market"]);
    const AsterError error = m_api->init(config);
    if (error)
    {
        m_eventEngine->post(AsterMarketErrorEvent(error));
        return;
    }
    initMarketStates(AsterMarket());
}

void AsterMarketEngine::onStop(const AsterStopEvent&)
{
    if (m_timerId != 0)
    {
        m_eventEngine->cancelTimer(m_timerId);
        m_timerId = 0;
    }
    m_api->release();
    resetSubscriptions();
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
    std::swap(m_market, next);
    if (m_api->isInitialized())
    {
        initMarketStates(next);
    }
    for (const AsterExchange* exchange : m_market.exchanges())
    {
        if (!m_market.tradingCalendar(*exchange))
        {
            LOG_WARN << "交易所 " << exchange->code() << " 缺少交易日历，无法校正夜盘或合成 K 线";
        }
    }
    syncSubscriptions();
}

void AsterMarketEngine::onConnected()
{
    // 停止通知前排队的连接回调可能在 SDK 释放后才执行。
    if (!m_api->isInitialized())
    {
        return;
    }
    const AsterError error = m_api->login();
    if (error)
    {
        LOG_ERROR << "行情登录提交失败 " << error.toString();
        onLogin(error);
    }
}

void AsterMarketEngine::onDisconnected(int)
{
    resetSubscriptions();
}

void AsterMarketEngine::onLogin(const AsterError& error)
{
    if (!m_api->isInitialized())
    {
        return;
    }
    if (error)
    {
        m_eventEngine->post(AsterMarketErrorEvent(error));
    }
    else
    {
        resetSubscriptions();
        m_loggedIn = true;
        syncSubscriptions();
    }
}

void AsterMarketEngine::onLogout(const AsterError& error)
{
    if (!error)
    {
        resetSubscriptions();
    }
}

void AsterMarketEngine::onSubscribed(const std::string& code, const AsterError& error, bool isLast)
{
    if (!m_loggedIn)
    {
        return;
    }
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
    if (!m_loggedIn)
    {
        return;
    }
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

void AsterMarketEngine::onTick(const AsterTick& tick)
{
    if (!m_loggedIn)
    {
        return;
    }
    AsterTick normalized(tick);
    if (!normalizeTick(normalized) || !m_market.updateTick(normalized))
    {
        return;
    }
    m_eventEngine->post(AsterTickEvent(normalized));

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
    const AsterBarBuilder::Status status = group.update(normalized);
    if (status == AsterBarBuilder::Status::Ignored || status == AsterBarBuilder::Status::Rejected)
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
                m_eventEngine->post(AsterBarEvent(completed));
            }
        }

        if (builder.status() == AsterBarBuilder::Status::Ignored || !builder.hasCurrentBar())
        {
            continue;
        }
        const AsterBar current = builder.currentBar();
        if (m_market.updateBar(current))
        {
            m_eventEngine->post(AsterBarEvent(current));
        }
    }
}

void AsterMarketEngine::onError(const AsterError& error, int, bool)
{
    m_eventEngine->post(AsterMarketErrorEvent(error));
}

void AsterMarketEngine::initMarketStates(const AsterMarket& previous)
{
    if (m_timerId != 0)
    {
        m_eventEngine->cancelTimer(m_timerId);
        m_timerId = 0;
    }

    const AsterDateTime now = AsterDateTime::currentDateTimeUtc();
    for (const AsterProduct* product : m_market.products())
    {
        const AsterMarket::State state = m_market.state(*product, now);
        const AsterProduct* old = previous.product(product->code());
        if (old && old->exchangeCode() == product->exchangeCode() && previous.state(*old, now) == state)
        {
            continue;
        }
        m_eventEngine->post(AsterMarketStateEvent(product->exchangeCode(), product->code(), state, now));
    }
    scheduleMarketState(now);
}

void AsterMarketEngine::scheduleMarketState(const AsterDateTime& dateTime)
{
    std::pair<AsterDateTime, std::vector<std::string>> next = m_market.nextStateChange(dateTime);
    if (!next.first.isValid())
    {
        return;
    }

    // 主循环延迟跨过多个边界时，依次补发每一次变化。
    const std::int64_t delay = AsterDateTime::currentDateTimeUtc().msecsTo(next.first);
    m_timerId = m_eventEngine->runAfter(std::chrono::milliseconds(std::max<std::int64_t>(0, delay)),
        this, &AsterMarketEngine::onMarketStateTimer, next.first, std::move(next.second));
}

void AsterMarketEngine::onMarketStateTimer(const AsterDateTime& effectiveTime,
                                           const std::vector<std::string>& productCodes)
{
    m_timerId = 0;
    for (const std::string& code : productCodes)
    {
        const AsterProduct* product = m_market.product(code);
        m_eventEngine->post(AsterMarketStateEvent(product->exchangeCode(), code,
            m_market.state(*product, effectiveTime), effectiveTime));
    }
    scheduleMarketState(effectiveTime);
}

void AsterMarketEngine::onMarketState(const AsterMarketStateEvent& event)
{
    if (event.state() != AsterMarket::State::Break && event.state() != AsterMarket::State::Closed)
    {
        return;
    }

    for (const AsterInstrument* instrument : m_market.instruments(event.productCode()))
    {
        const decltype(m_barBuilders)::iterator it = m_barBuilders.find(instrument->code());
        if (it == m_barBuilders.end() || !it->second.finish(event.effectiveTime()))
        {
            continue;
        }
        for (const AsterBar& bar : it->second.completedBars())
        {
            if (m_market.updateBar(bar))
            {
                m_eventEngine->post(AsterBarEvent(bar));
            }
        }
    }
}

void AsterMarketEngine::resetSubscriptions()
{
    m_loggedIn = false;
    m_subscribedCodes.clear();
    m_subscribing = false;
    m_unsubscribing = false;
    m_marketChanged = false;
}

void AsterMarketEngine::syncSubscriptions()
{
    if (!m_loggedIn)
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
        if (!instrument->isListed(date) || instrument->lifePhase() == AsterInstrument::LifePhase::Expired)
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
        const int offset = clock < hours.dayStart() ? 1 : 0;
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
