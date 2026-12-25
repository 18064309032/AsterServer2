#include <algorithm>
#include <functional>
#include <unordered_set>
#include <utility>

#include "astermarket.h"

AsterMarket::AsterMarket()
    : m_exchanges()
    , m_products()
    , m_instruments()
    , m_nativeCodes()
    , m_tradingCalendars()
    , m_ticks()
    , m_bars()
{
}

bool AsterMarket::addExchange(const AsterExchange& exchange)
{
    return exchange.isValid() && m_exchanges.try_emplace(exchange.code(), exchange).second;
}

bool AsterMarket::updateExchange(const AsterExchange& exchange)
{
    const std::unordered_map<std::string, AsterExchange>::iterator it = m_exchanges.find(exchange.code());
    if (!exchange.isValid() || it == m_exchanges.end())
    {
        return false;
    }
    it->second = AsterExchange(exchange);
    return true;
}

bool AsterMarket::removeExchange(const std::string& code)
{
    if (productCount(code) != 0)
    {
        return false;
    }
    m_tradingCalendars.erase(code);
    return m_exchanges.erase(code) != 0;
}

const AsterExchange* AsterMarket::exchange(const std::string& code) const
{
    const std::unordered_map<std::string, AsterExchange>::const_iterator it = m_exchanges.find(code);
    return it == m_exchanges.end() ? nullptr : &it->second;
}

std::vector<const AsterExchange*> AsterMarket::exchanges() const
{
    std::vector<const AsterExchange*> result;
    result.reserve(m_exchanges.size());
    for (const std::pair<const std::string, AsterExchange>& entry : m_exchanges)
    {
        result.push_back(&entry.second);
    }
    return result;
}

std::vector<const AsterExchange*> AsterMarket::exchanges(const std::vector<std::string>& codes) const
{
    return selectRecords(m_exchanges, codes);
}

bool AsterMarket::containsExchange(const std::string& code) const
{
    return m_exchanges.contains(code);
}

std::size_t AsterMarket::exchangeCount() const noexcept
{
    return m_exchanges.size();
}

bool AsterMarket::addProduct(const AsterProduct& product)
{
    return product.isValid() && containsExchange(product.exchangeCode()) &&
           m_products.try_emplace(product.code(), product).second;
}

bool AsterMarket::updateProduct(const AsterProduct& product)
{
    const std::unordered_map<std::string, AsterProduct>::iterator it = m_products.find(product.code());
    if (!product.isValid() || it == m_products.end() || it->second.exchangeCode() != product.exchangeCode())
    {
        return false;
    }
    if (product.type() != AsterProduct::Type::Futures && instrumentCount(product.code()) != 0)
    {
        return false;
    }
    it->second = AsterProduct(product);
    return true;
}

bool AsterMarket::removeProduct(const std::string& code)
{
    return instrumentCount(code) == 0 && m_products.erase(code) != 0;
}

const AsterProduct* AsterMarket::product(const std::string& code) const
{
    const std::unordered_map<std::string, AsterProduct>::const_iterator it = m_products.find(code);
    return it == m_products.end() ? nullptr : &it->second;
}

std::vector<const AsterProduct*> AsterMarket::products() const
{
    std::vector<const AsterProduct*> result;
    result.reserve(m_products.size());
    for (const std::pair<const std::string, AsterProduct>& entry : m_products)
    {
        result.push_back(&entry.second);
    }
    return result;
}

std::vector<const AsterProduct*> AsterMarket::products(const std::vector<std::string>& codes) const
{
    return selectRecords(m_products, codes);
}

std::vector<const AsterProduct*> AsterMarket::products(std::initializer_list<std::string> codes) const
{
    return products(std::vector<std::string>(codes));
}

std::vector<const AsterProduct*> AsterMarket::products(const AsterExchange& exchange) const
{
    return products(exchange.code());
}

std::vector<const AsterProduct*> AsterMarket::products(const std::string& exchangeCode) const
{
    std::vector<const AsterProduct*> result;
    for (const std::pair<const std::string, AsterProduct>& entry : m_products)
    {
        if (entry.second.exchangeCode() == exchangeCode)
        {
            result.push_back(&entry.second);
        }
    }
    return result;
}

bool AsterMarket::containsProduct(const std::string& code) const
{
    return m_products.contains(code);
}

std::size_t AsterMarket::productCount() const noexcept
{
    return m_products.size();
}

std::size_t AsterMarket::productCount(const std::string& exchangeCode) const
{
    std::size_t count = 0;
    for (const std::pair<const std::string, AsterProduct>& entry : m_products)
    {
        if (entry.second.exchangeCode() == exchangeCode)
        {
            ++count;
        }
    }
    return count;
}

bool AsterMarket::addInstrument(const AsterInstrument& instrument)
{
    const AsterProduct* parent = product(instrument);
    if (!instrument.isValid() || !parent || parent->type() != AsterProduct::Type::Futures)
    {
        return false;
    }
    const std::string code = instrument.code();
    if (m_instruments.contains(code) || !m_nativeCodes.emplace(instrument.nativeCode(), code).second)
    {
        return false;
    }
    try
    {
        m_instruments.emplace(code, instrument);
    }
    catch (...)
    {
        m_nativeCodes.erase(instrument.nativeCode());
        throw;
    }
    return true;
}

bool AsterMarket::updateInstrument(const AsterInstrument& instrument)
{
    const std::unordered_map<std::string, AsterInstrument>::iterator it = m_instruments.find(instrument.code());
    if (!instrument.isValid() || it == m_instruments.end() ||
        it->second.productCode() != instrument.productCode() || it->second.deliveryYear() != instrument.deliveryYear())
    {
        return false;
    }
    AsterInstrument replacement(instrument);
    if (it->second.nativeCode() != instrument.nativeCode())
    {
        if (!m_nativeCodes.emplace(instrument.nativeCode(), it->first).second)
        {
            return false;
        }
        m_nativeCodes.erase(it->second.nativeCode());
    }
    it->second = std::move(replacement);
    return true;
}

bool AsterMarket::removeInstrument(const std::string& code)
{
    const std::unordered_map<std::string, AsterInstrument>::const_iterator it = m_instruments.find(code);
    if (it == m_instruments.end())
    {
        return false;
    }
    m_nativeCodes.erase(it->second.nativeCode());
    m_bars.erase(code);
    m_ticks.erase(code);
    m_instruments.erase(it);
    return true;
}

const AsterInstrument* AsterMarket::instrument(const std::string& code) const
{
    const std::unordered_map<std::string, AsterInstrument>::const_iterator it = m_instruments.find(code);
    return it == m_instruments.end() ? nullptr : &it->second;
}

std::vector<const AsterInstrument*> AsterMarket::instruments() const
{
    std::vector<const AsterInstrument*> result;
    result.reserve(m_instruments.size());
    for (const std::pair<const std::string, AsterInstrument>& entry : m_instruments)
    {
        result.push_back(&entry.second);
    }
    return result;
}

std::vector<const AsterInstrument*> AsterMarket::instruments(const std::vector<std::string>& codes) const
{
    return selectRecords(m_instruments, codes);
}

std::vector<const AsterInstrument*> AsterMarket::instruments(std::initializer_list<std::string> codes) const
{
    return instruments(std::vector<std::string>(codes));
}

std::vector<const AsterInstrument*> AsterMarket::instruments(const AsterProduct& product) const
{
    return instruments(product.code());
}

std::vector<const AsterInstrument*> AsterMarket::instruments(const std::string& productCode) const
{
    std::vector<const AsterInstrument*> result;
    for (const std::pair<const std::string, AsterInstrument>& entry : m_instruments)
    {
        if (entry.second.productCode() == productCode)
        {
            result.push_back(&entry.second);
        }
    }
    return result;
}

bool AsterMarket::containsInstrument(const std::string& code) const
{
    return m_instruments.contains(code);
}

std::size_t AsterMarket::instrumentCount() const noexcept
{
    return m_instruments.size();
}

std::size_t AsterMarket::instrumentCount(const std::string& productCode) const
{
    std::size_t count = 0;
    for (const std::pair<const std::string, AsterInstrument>& entry : m_instruments)
    {
        if (entry.second.productCode() == productCode)
        {
            ++count;
        }
    }
    return count;
}

const AsterInstrument* AsterMarket::instrumentByNativeCode(const std::string& nativeCode) const
{
    const std::unordered_map<std::string, std::string>::const_iterator it = m_nativeCodes.find(nativeCode);
    return it == m_nativeCodes.end() ? nullptr : instrument(it->second);
}

std::vector<const AsterInstrument*> AsterMarket::instrumentsByNativeCodes(const std::vector<std::string>& nativeCodes) const
{
    std::vector<const AsterInstrument*> records;
    std::unordered_set<std::string> seen;
    for (const std::string& nativeCode : nativeCodes)
    {
        if (seen.insert(nativeCode).second)
        {
            const AsterInstrument* item = instrumentByNativeCode(nativeCode);
            if (item)
            {
                records.push_back(item);
            }
        }
    }
    return records;
}

const AsterExchange* AsterMarket::exchange(const AsterProduct& product) const
{
    return exchange(product.exchangeCode());
}

const AsterProduct* AsterMarket::product(const AsterInstrument& instrument) const
{
    return product(instrument.productCode());
}

const AsterExchange* AsterMarket::exchange(const AsterInstrument& instrument) const
{
    const AsterProduct* parent = product(instrument);
    return parent ? exchange(*parent) : nullptr;
}

bool AsterMarket::setTradingCalendar(const std::string& exchangeCode, const AsterTradingCalendar& calendar)
{
    if (!containsExchange(exchangeCode) || !calendar.isValid())
    {
        return false;
    }
    m_tradingCalendars.insert_or_assign(exchangeCode, AsterTradingCalendar(calendar));
    return true;
}

const AsterTradingCalendar* AsterMarket::tradingCalendar(const std::string& exchangeCode) const
{
    const std::unordered_map<std::string, AsterTradingCalendar>::const_iterator it =
        m_tradingCalendars.find(exchangeCode);
    return it == m_tradingCalendars.end() ? nullptr : &it->second;
}

const AsterTradingCalendar* AsterMarket::tradingCalendar(const AsterExchange& exchange) const
{
    return tradingCalendar(exchange.code());
}

std::vector<const AsterTradingCalendar*> AsterMarket::tradingCalendars(const std::vector<std::string>& exchangeCodes) const
{
    return selectRecords(m_tradingCalendars, exchangeCodes);
}

std::vector<const AsterTradingCalendar*> AsterMarket::tradingCalendars() const
{
    std::vector<const AsterTradingCalendar*> calendars;
    calendars.reserve(m_tradingCalendars.size());
    for (const std::pair<const std::string, AsterTradingCalendar>& entry : m_tradingCalendars)
    {
        calendars.push_back(&entry.second);
    }
    return calendars;
}

std::size_t AsterMarket::tradingCalendarCount() const
{
    return m_tradingCalendars.size();
}

bool AsterMarket::containsTradingCalendar(const std::string& exchangeCode) const
{
    return m_tradingCalendars.contains(exchangeCode);
}

AsterMarket::State AsterMarket::state(const std::string& productCode, const AsterDateTime& dateTime) const
{
    const AsterProduct* item = product(productCode);
    return item ? state(*item, dateTime) : State::Closed;
}

AsterMarket::State AsterMarket::state(const AsterProduct& product, const AsterDateTime& dateTime) const
{
    return stateAndNextTime(product, dateTime).first;
}

AsterDateTime AsterMarket::nextStateTime(const std::string& productCode, const AsterDateTime& dateTime) const
{
    const AsterProduct* item = product(productCode);
    return item ? nextStateTime(*item, dateTime) : AsterDateTime();
}

AsterDateTime AsterMarket::nextStateTime(const AsterProduct& product, const AsterDateTime& dateTime) const
{
    return stateAndNextTime(product, dateTime).second;
}

std::pair<AsterDateTime, std::vector<std::string>> AsterMarket::nextStateChange(const AsterDateTime& dateTime) const
{
    AsterDateTime earliest;
    std::vector<std::string> codes;
    for (const std::pair<const std::string, AsterProduct>& entry : m_products)
    {
        const AsterDateTime next = nextStateTime(entry.second, dateTime);
        if (!next.isValid())
        {
            continue;
        }
        if (!earliest.isValid() || next < earliest)
        {
            earliest = next;
            codes.clear();
        }
        if (next == earliest)
        {
            codes.push_back(entry.first);
        }
    }
    return {earliest, std::move(codes)};
}

std::pair<AsterMarket::State, AsterDateTime> AsterMarket::stateAndNextTime(
    const AsterProduct& product, const AsterDateTime& dateTime) const
{
    const AsterExchange* venue = exchange(product);
    const AsterTradingCalendar* calendar = tradingCalendar(product.exchangeCode());
    const AsterTradingHours& hours = product.tradingHours();
    if (!venue || !calendar || !hours.isValid() || !dateTime.isValid())
    {
        return {State::Closed, AsterDateTime()};
    }

    const AsterTimeZone& zone = venue->timeZone();
    const AsterDate date = dateTime.toTimeZone(zone).date();
    const std::vector<AsterTradingDay>& days = calendar->tradingDays();
    // 从前一自然日开始，包含跨午夜延续至查询日的时段。
    std::vector<AsterTradingDay>::const_iterator day =
        std::ranges::lower_bound(days, date.addDays(-1), std::ranges::less(), &AsterTradingDay::date);
    AsterDateTime close;
    for (; day != days.end(); ++day)
    {
        const std::vector<AsterDateTimeRange> sessions = hours.sessions(*day, zone);
        const AsterDateTimeRange* previous = nullptr;
        for (const AsterDateTimeRange& session : sessions)
        {
            if (session.end() <= dateTime)
            {
                previous = &session;
                continue;
            }
            if (close.isValid())
            {
                if (session.start() > close)
                {
                    return {State::Open, close};
                }
                close = std::max(close, session.end());
            }
            else if (session.contains(dateTime))
            {
                close = session.end();
            }
            else
            {
                // 只有同一交易日的同一盘内才存在休市间歇。
                const bool sameSession = previous &&
                    hours.isNightSession(previous->start().time()) == hours.isNightSession(session.start().time());
                return {sameSession ? State::Break : State::Closed, session.start()};
            }
        }
    }
    return {close.isValid() ? State::Open : State::Closed, close};
}

bool AsterMarket::updateTick(const AsterTick& tick)
{
    const std::string& code = tick.instrumentCode();
    if (!tick.isValid() || !containsInstrument(code))
    {
        return false;
    }
    const std::unordered_map<std::string, AsterTick>::iterator it = m_ticks.find(code);
    if (it == m_ticks.end())
    {
        m_ticks.emplace(code, tick);
        return true;
    }
    if (tick.dateTime() < it->second.dateTime())
    {
        return false;
    }
    it->second = AsterTick(tick);
    return true;
}

AsterTick AsterMarket::tick(const std::string& instrumentCode) const
{
    const std::unordered_map<std::string, AsterTick>::const_iterator it = m_ticks.find(instrumentCode);
    if (it == m_ticks.end())
    {
        return AsterTick();
    }
    return it->second;
}

AsterTick AsterMarket::tick(const AsterInstrument& instrument) const
{
    return tick(instrument.code());
}

std::vector<AsterTick> AsterMarket::ticks(const std::vector<std::string>& instrumentCodes) const
{
    std::vector<AsterTick> snapshots;
    for (const AsterTick* item : selectRecords(m_ticks, instrumentCodes))
    {
        snapshots.push_back(*item);
    }
    return snapshots;
}

std::vector<AsterTick> AsterMarket::ticks() const
{
    std::vector<AsterTick> snapshots;
    snapshots.reserve(m_ticks.size());
    for (const std::pair<const std::string, AsterTick>& entry : m_ticks)
    {
        snapshots.push_back(entry.second);
    }
    return snapshots;
}

bool AsterMarket::containsTick(const std::string& instrumentCode) const
{
    return m_ticks.contains(instrumentCode);
}

std::size_t AsterMarket::tickCount() const
{
    return m_ticks.size();
}

void AsterMarket::clearTicks()
{
    m_ticks.clear();
}

bool AsterMarket::updateBar(const AsterBar& bar)
{
    const std::string& code = bar.instrumentCode();
    if (!bar.isValid() || !containsInstrument(code))
    {
        return false;
    }
    std::unordered_map<AsterInterval, AsterBar>& periods = m_bars[code];
    const std::unordered_map<AsterInterval, AsterBar>::iterator it = periods.find(bar.interval());
    if (it == periods.end())
    {
        periods.emplace(bar.interval(), bar);
        return true;
    }
    const AsterDateTime start = bar.startTime();
    const AsterDateTime previousStart = it->second.startTime();
    if (start < previousStart || (start == previousStart && it->second.isCompleted() && !bar.isCompleted()))
    {
        return false;
    }
    it->second = AsterBar(bar);
    return true;
}

AsterBar AsterMarket::bar(const std::string& instrumentCode, const AsterInterval& interval) const
{
    const decltype(m_bars)::const_iterator group = m_bars.find(instrumentCode);
    if (group == m_bars.end())
    {
        return AsterBar();
    }
    const std::unordered_map<AsterInterval, AsterBar>::const_iterator it = group->second.find(interval);
    if (it == group->second.end())
    {
        return AsterBar();
    }
    return it->second;
}

AsterBar AsterMarket::bar(const AsterInstrument& instrument, const AsterInterval& interval) const
{
    return bar(instrument.code(), interval);
}

std::vector<AsterBar> AsterMarket::bars(const std::string& instrumentCode, const std::vector<AsterInterval>& intervals) const
{
    const decltype(m_bars)::const_iterator group = m_bars.find(instrumentCode);
    if (group == m_bars.end())
    {
        return std::vector<AsterBar>();
    }
    std::vector<AsterBar> snapshots;
    std::unordered_set<AsterInterval> seen;
    for (const AsterInterval& interval : intervals)
    {
        const std::unordered_map<AsterInterval, AsterBar>::const_iterator it = group->second.find(interval);
        if (it != group->second.end() && seen.insert(interval).second)
        {
            snapshots.push_back(it->second);
        }
    }
    return snapshots;
}

std::vector<AsterBar> AsterMarket::bars(const AsterInstrument& instrument, const std::vector<AsterInterval>& intervals) const
{
    return bars(instrument.code(), intervals);
}

std::vector<AsterBar> AsterMarket::bars(const std::string& instrumentCode) const
{
    const decltype(m_bars)::const_iterator group = m_bars.find(instrumentCode);
    if (group == m_bars.end())
    {
        return std::vector<AsterBar>();
    }
    std::vector<AsterBar> snapshots;
    for (const std::pair<const AsterInterval, AsterBar>& item : group->second)
    {
        snapshots.push_back(item.second);
    }
    return snapshots;
}

std::vector<AsterBar> AsterMarket::bars(const AsterInstrument& instrument) const
{
    return bars(instrument.code());
}

std::vector<AsterBar> AsterMarket::bars(const std::vector<std::string>& instrumentCodes, const AsterInterval& interval) const
{
    std::vector<AsterBar> snapshots;
    std::unordered_set<std::string> seen;
    for (const std::string& instrumentCode : instrumentCodes)
    {
        const decltype(m_bars)::const_iterator group = m_bars.find(instrumentCode);
        if (group == m_bars.end() || !seen.insert(instrumentCode).second)
        {
            continue;
        }
        const std::unordered_map<AsterInterval, AsterBar>::const_iterator it = group->second.find(interval);
        if (it != group->second.end())
        {
            snapshots.push_back(it->second);
        }
    }
    return snapshots;
}

std::vector<AsterBar> AsterMarket::bars(std::initializer_list<std::string> instrumentCodes, const AsterInterval& interval) const
{
    return bars(std::vector<std::string>(instrumentCodes), interval);
}

std::vector<AsterBar> AsterMarket::bars(const AsterInterval& interval) const
{
    std::vector<AsterBar> snapshots;
    for (const decltype(m_bars)::value_type& entry : m_bars)
    {
        const std::unordered_map<AsterInterval, AsterBar>::const_iterator it = entry.second.find(interval);
        if (it != entry.second.end())
        {
            snapshots.push_back(it->second);
        }
    }
    return snapshots;
}

std::vector<AsterBar> AsterMarket::bars() const
{
    std::vector<AsterBar> snapshots;
    for (const decltype(m_bars)::value_type& entry : m_bars)
    {
        for (const std::pair<const AsterInterval, AsterBar>& item : entry.second)
        {
            snapshots.push_back(item.second);
        }
    }
    return snapshots;
}

bool AsterMarket::containsBar(const std::string& instrumentCode, const AsterInterval& interval) const
{
    const decltype(m_bars)::const_iterator group = m_bars.find(instrumentCode);
    return group != m_bars.end() && group->second.contains(interval);
}

std::size_t AsterMarket::barCount() const
{
    std::size_t count = 0;
    for (const decltype(m_bars)::value_type& entry : m_bars)
    {
        count += entry.second.size();
    }
    return count;
}

std::size_t AsterMarket::barCount(const std::string& instrumentCode) const
{
    const decltype(m_bars)::const_iterator group = m_bars.find(instrumentCode);
    return group == m_bars.end() ? 0 : group->second.size();
}

void AsterMarket::clearBars()
{
    m_bars.clear();
}

bool AsterMarket::isEmpty() const noexcept
{
    return m_exchanges.empty();
}

void AsterMarket::clear() noexcept
{
    m_bars.clear();
    m_ticks.clear();
    m_nativeCodes.clear();
    m_instruments.clear();
    m_products.clear();
    m_tradingCalendars.clear();
    m_exchanges.clear();
}

template<typename T>
std::vector<const T*> AsterMarket::selectRecords(const std::unordered_map<std::string, T>& records,
                                                 const std::vector<std::string>& codes)
{
    std::vector<const T*> matches;
    std::unordered_set<std::string> seen;
    for (const std::string& code : codes)
    {
        const typename std::unordered_map<std::string, T>::const_iterator it = records.find(code);
        if (it != records.end() && seen.insert(code).second)
        {
            matches.push_back(&it->second);
        }
    }
    return matches;
}
