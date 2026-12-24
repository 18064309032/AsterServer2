#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <functional>
#include <limits>

#include "asterbarbuilder.h"

AsterBarBuilder::AsterBarBuilder()
    : m_instrumentCode()
    , m_interval()
    , m_tradingHours()
    , m_tradingCalendar()
    , m_previousTick()
    , m_previousBar()
    , m_currentBar()
    , m_lastBar()
    , m_status(Aster::BarStatus::Ignored)
{
}

AsterBarBuilder::AsterBarBuilder(const AsterInterval& interval)
    : AsterBarBuilder()
{
    setInterval(interval);
}

AsterBarBuilder::AsterBarBuilder(const std::string& instrumentCode, const AsterInterval& interval)
    : AsterBarBuilder()
{
    if (!setInterval(interval) || !setInstrumentCode(instrumentCode))
    {
        clear();
    }
}

AsterBarBuilder::AsterBarBuilder(const AsterInstrument& instrument, const AsterInterval& interval)
    : AsterBarBuilder(instrument.code(), interval)
{
}

const std::string& AsterBarBuilder::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

bool AsterBarBuilder::setInstrumentCode(const std::string& instrumentCode)
{
    if (!isEmpty() || instrumentCode.empty())
    {
        return false;
    }
    for (const unsigned char character : instrumentCode)
    {
        if (character <= 0x20 || character == 0x7f)
        {
            return false;
        }
    }
    m_instrumentCode = instrumentCode;
    return true;
}

bool AsterBarBuilder::setInstrument(const AsterInstrument& instrument)
{
    return setInstrumentCode(instrument.code());
}

AsterInterval AsterBarBuilder::interval() const noexcept
{
    return m_interval;
}

bool AsterBarBuilder::setInterval(const AsterInterval& interval)
{
    const bool intraday = interval.isIntraday() && interval.toSeconds() <= std::chrono::seconds(std::chrono::days(1)).count();
    if (!isEmpty() || (!intraday && !interval.isCalendar()))
    {
        return false;
    }
    m_interval = interval;
    return true;
}

const AsterTradingHours& AsterBarBuilder::tradingHours() const noexcept
{
    return m_tradingHours;
}

bool AsterBarBuilder::setTradingHours(const AsterTradingHours& hours)
{
    if (!isEmpty() || !hours.isValid())
    {
        return false;
    }
    m_tradingHours = hours;
    return true;
}

const AsterTradingCalendar& AsterBarBuilder::tradingCalendar() const noexcept
{
    return m_tradingCalendar;
}

bool AsterBarBuilder::setTradingCalendar(const AsterTradingCalendar& calendar)
{
    if (!isEmpty() || !calendar.isValid())
    {
        return false;
    }
    m_tradingCalendar = calendar;
    return true;
}

AsterTick AsterBarBuilder::previousTick() const
{
    return m_previousTick;
}

bool AsterBarBuilder::setPreviousTick(const AsterTick& tick)
{
    if (!isEmpty() || !accepts(tick))
    {
        return false;
    }
    AsterDateTime start;
    AsterDateTime end;
    if (!periodBounds(m_interval, tick.dateTime(), tick.tradingDate(), start, end))
    {
        return false;
    }
    m_instrumentCode = tick.instrumentCode();
    m_previousTick = tick;
    return true;
}

bool AsterBarBuilder::hasPreviousTick() const noexcept
{
    return !m_previousTick.instrumentCode().empty();
}

Aster::BarStatus AsterBarBuilder::update(const AsterTick& tick)
{
    m_status = Aster::BarStatus::Rejected;
    if (!m_previousBar.instrumentCode().empty() || !accepts(tick))
    {
        return m_status;
    }

    const AsterDateTime time = tick.dateTime();
    const bool sameDay = !isEmpty() && tick.tradingDate() == m_previousTick.tradingDate();
    if (!isEmpty() && (time < m_previousTick.dateTime() || tick.tradingDate() < m_previousTick.tradingDate()))
    {
        return m_status;
    }
    if (sameDay && (tick.volume() < m_previousTick.volume() || tick.turnover() < m_previousTick.turnover()))
    {
        return m_status;
    }
    if (sameDay && isDuplicate(tick))
    {
        m_status = Aster::BarStatus::Ignored;
        return m_status;
    }

    AsterDateTime start;
    AsterDateTime end;
    if (m_currentBar.contains(time) && sameDay && m_interval.isIntraday())
    {
        start = startTime();
        end = endTime();
    }
    else if (!periodBounds(m_interval, time, tick.tradingDate(), start, end))
    {
        return m_status;
    }
    if (m_lastBar.contains(time))
    {
        m_previousTick = tick;
        m_status = Aster::BarStatus::Ignored;
        return m_status;
    }
    if (m_currentBar.contains(time) && !sameDay && m_interval.isIntraday())
    {
        return m_status;
    }

    AsterBar input;
    input.setInstrumentCode(tick.instrumentCode());
    input.setTradingDate(tick.tradingDate());
    input.setOpenPrice(tick.lastPrice());
    input.setHighPrice(tick.lastPrice());
    input.setLowPrice(tick.lastPrice());
    input.setClosePrice(tick.lastPrice());
    input.setVolume(sameDay ? tick.volume() - m_previousTick.volume() : 0);
    if (sameDay)
    {
        input.setTurnover(tick.turnover() - m_previousTick.turnover());
    }
    else if (std::isfinite(tick.turnover()))
    {
        input.setTurnover(0.0);
    }
    input.setOpenInterest(tick.openInterest());
    input.setSettlementPrice(tick.settlementPrice());
    input.setPreviousSettlementPrice(tick.previousSettlementPrice());
    m_status = aggregate(input, start, end);
    if (m_status != Aster::BarStatus::Rejected)
    {
        m_previousTick = tick;
    }
    return m_status;
}

Aster::BarStatus AsterBarBuilder::update(const AsterBar& bar)
{
    m_status = Aster::BarStatus::Rejected;
    if (!isValid() || hasPreviousTick() || !bar.isCompleted() || !bar.isValid() ||
        (!m_instrumentCode.empty() && bar.instrumentCode() != m_instrumentCode))
    {
        return m_status;
    }
    const AsterInterval source = bar.interval();
    const bool lower = m_interval.isCalendar() &&
                       (source.isIntraday() || source == AsterInterval::days(1));
    if (source == m_interval || (!lower && m_interval.multipleOf(source) <= 1))
    {
        return m_status;
    }
    if (!m_previousBar.instrumentCode().empty())
    {
        if (source != m_previousBar.interval() || bar.tradingDate() < m_previousBar.tradingDate())
        {
            return m_status;
        }
        if (bar.startTime() == m_previousBar.startTime() && bar.endTime() == m_previousBar.endTime() &&
            bar.tradingDate() == m_previousBar.tradingDate())
        {
            m_status = Aster::BarStatus::Ignored;
            return m_status;
        }
        if (bar.startTime() < m_previousBar.endTime())
        {
            return m_status;
        }
    }

    // 已配置时段的日线从夜盘起算。更长的源线按末端时刻及交易日校验边界。
    const bool useOpen = source.isIntraday() || (source == AsterInterval::days(1) && m_tradingHours.isValid());
    const AsterDateTime time = useOpen ? bar.startTime() : bar.endTime().addMSecs(-1);
    AsterDateTime sourceStart;
    AsterDateTime sourceEnd;
    const AsterDateTime anchor = source.isCalendar() && source != AsterInterval::days(1) && m_tradingHours.isValid()
        ? AsterDateTime(bar.tradingDate(), m_tradingHours.day().front().start(), time.timeRepresentation())
        : time;
    if (!periodBounds(source, anchor, bar.tradingDate(), sourceStart, sourceEnd))
    {
        return m_status;
    }
    if (source != AsterInterval::days(1) || m_tradingHours.isValid())
    {
        if (bar.startTime() != sourceStart || bar.endTime() != sourceEnd)
        {
            return m_status;
        }
    }
    else if (time.date() != bar.tradingDate() || bar.startTime() < sourceStart || bar.endTime() > sourceEnd)
    {
        return m_status;
    }

    AsterDateTime start;
    AsterDateTime end;
    if (!periodBounds(m_interval, anchor, bar.tradingDate(), start, end) ||
        bar.startTime() < start || bar.endTime() > end || m_lastBar.contains(bar.startTime()))
    {
        return m_status;
    }
    m_status = aggregate(bar, start, end);
    if (m_status == Aster::BarStatus::Rejected)
    {
        return m_status;
    }
    m_previousBar = bar;
    // 一次只发布一根完成线。跳空时优先发布上一根，当前线可由 finish 或下一次输入完成。
    if (m_status != Aster::BarStatus::Completed && bar.endTime() == end)
    {
        finish();
    }
    return m_status;
}

bool AsterBarBuilder::finish()
{
    m_status = Aster::BarStatus::Ignored;
    if (!hasCurrentBar())
    {
        return false;
    }
    m_lastBar = m_currentBar;
    m_lastBar.setCompleted(true);
    m_status = Aster::BarStatus::Completed;
    m_currentBar.clear();
    return true;
}

bool AsterBarBuilder::finish(const AsterDateTime& dateTime)
{
    m_status = Aster::BarStatus::Ignored;
    return dateTime.isValid() && hasCurrentBar() && dateTime >= endTime() && finish();
}

Aster::BarStatus AsterBarBuilder::status() const noexcept
{
    return m_status;
}

AsterBar AsterBarBuilder::currentBar() const
{
    return m_currentBar;
}

AsterBar AsterBarBuilder::completedBar() const
{
    return hasCompletedBar() ? m_lastBar : AsterBar();
}

AsterBar AsterBarBuilder::lastBar() const
{
    return m_lastBar;
}

void AsterBarBuilder::clearCompletedBar() noexcept
{
    if (hasCompletedBar())
    {
        m_status = Aster::BarStatus::Ignored;
    }
}

AsterDate AsterBarBuilder::tradingDate() const
{
    return hasPreviousTick() ? m_previousTick.tradingDate() : m_previousBar.tradingDate();
}

AsterDateTime AsterBarBuilder::startTime() const
{
    return m_currentBar.startTime();
}

AsterDateTime AsterBarBuilder::endTime() const
{
    return m_currentBar.endTime();
}

bool AsterBarBuilder::isValid() const noexcept
{
    return m_interval.isValid() && (m_interval != AsterInterval::days(1) || m_tradingHours.isValid());
}

bool AsterBarBuilder::isEmpty() const noexcept
{
    return !hasPreviousTick() && m_previousBar.instrumentCode().empty();
}

bool AsterBarBuilder::hasCurrentBar() const noexcept
{
    return !m_currentBar.instrumentCode().empty();
}

bool AsterBarBuilder::hasCompletedBar() const noexcept
{
    return m_status == Aster::BarStatus::Completed;
}

bool AsterBarBuilder::hasLastBar() const noexcept
{
    return m_lastBar.isCompleted();
}

bool AsterBarBuilder::contains(const AsterDateTime& dateTime) const
{
    if (!m_currentBar.contains(dateTime))
    {
        return false;
    }
    if (m_interval.isIntraday())
    {
        return true;
    }
    AsterDateTime start;
    AsterDateTime end;
    AsterDate date = tradingDate();
    if (m_interval != AsterInterval::days(1))
    {
        date = dateTime.date();
        if (m_tradingHours.isNightSession(dateTime.time()))
        {
            AsterDate night = date;
            const std::vector<AsterTimeRange>& ranges = m_tradingHours.day();
            for (const AsterTimeRange& range : ranges)
            {
                if (dateTime.time() >= range.start())
                {
                    night = date.addDays(1);
                    break;
                }
            }
            date = m_tradingCalendar.isValid() ? m_tradingCalendar.tradingDayForNight(night.addDays(-1)) : night;
        }
    }
    return tradingBounds(m_interval, dateTime, date, start, end);
}

void AsterBarBuilder::reset()
{
    m_previousTick.clear();
    m_previousBar.clear();
    m_currentBar.clear();
    m_lastBar.clear();
    m_status = Aster::BarStatus::Ignored;
}

void AsterBarBuilder::clear()
{
    reset();
    m_instrumentCode.clear();
    m_tradingHours = AsterTradingHours();
    m_tradingCalendar = AsterTradingCalendar();
    m_interval = AsterInterval();
}

bool AsterBarBuilder::accepts(const AsterTick& tick) const
{
    return isValid() && tick.isValid() && std::isfinite(tick.lastPrice()) &&
           (m_instrumentCode.empty() || tick.instrumentCode() == m_instrumentCode);
}

bool AsterBarBuilder::periodDates(const AsterInterval& interval, const AsterDate& date,
                                  AsterDate& first, AsterDate& last) const
{
    const std::int64_t count = interval.value();
    const AsterDate epoch(1, 1, 1);
    const std::vector<AsterTradingDay>& days = m_tradingCalendar.tradingDays();
    if (m_tradingCalendar.isValid() && !m_tradingCalendar.isTradingDay(date))
    {
        return false;
    }
    if (interval.unit() == Aster::IntervalUnit::Day && m_tradingCalendar.isValid())
    {
        const std::int64_t index = std::ranges::lower_bound(days, date, std::ranges::less(), &AsterTradingDay::date) - days.begin();
        const std::int64_t begin = index - index % count;
        const std::int64_t limit = std::min(begin + count, static_cast<std::int64_t>(days.size()));
        first = days[static_cast<std::size_t>(begin)].date();
        last = days[static_cast<std::size_t>(limit - 1)].date();
        return true;
    }
    if (interval.unit() == Aster::IntervalUnit::Day || interval.unit() == Aster::IntervalUnit::Week)
    {
        const std::int64_t width = interval.unit() == Aster::IntervalUnit::Week ? count * 7 : count;
        first = date.addDays(-(epoch.daysTo(date) % width));
        last = first.addDays(width - 1);
    }
    else
    {
        std::int64_t months = count;
        if (interval.unit() == Aster::IntervalUnit::Quarter)
        {
            months *= 3;
        }
        else if (interval.unit() == Aster::IntervalUnit::Year)
        {
            months *= 12;
        }
        const int index = (date.year() - 1) * 12 + date.month() - 1;
        const std::int64_t begin = index - index % months;
        if (begin + months > 9999 * 12)
        {
            return false;
        }
        first = epoch.addMonths(static_cast<int>(begin));
        last = first.addMonths(static_cast<int>(months - 1)).endOfMonth();
    }
    if (!first.isValid() || !last.isValid())
    {
        return false;
    }
    if (m_tradingCalendar.isValid())
    {
        // 所属交易日已验证存在，两个边界之间至少有一个交易日。
        first = std::ranges::lower_bound(days, first, std::ranges::less(), &AsterTradingDay::date)->date();
        last = (std::ranges::upper_bound(days, last, std::ranges::less(), &AsterTradingDay::date) - 1)->date();
    }
    return true;
}

bool AsterBarBuilder::periodBounds(const AsterInterval& interval, const AsterDateTime& time, const AsterDate& date,
                                   AsterDateTime& start, AsterDateTime& end) const
{
    if (!tradingBounds(interval, time, date, start, end))
    {
        return false;
    }
    if (interval.isIntraday())
    {
        const std::int64_t duration = interval.toMilliseconds();
        const std::int64_t elapsed = m_tradingHours.isValid() ? start.msecsTo(time) : time.time().msecsSinceStartOfDay();
        start = time.addMSecs(-(elapsed % duration));
        end = std::min(start.addMSecs(duration), end);
    }
    else if (interval != AsterInterval::days(1))
    {
        AsterDate first;
        AsterDate last;
        if (!periodDates(interval, date, first, last))
        {
            return false;
        }
        const AsterTimeZone zone = time.timeRepresentation();
        if (!m_tradingHours.isValid())
        {
            start = AsterDateTime(first, AsterTime(0, 0), zone);
            end = AsterDateTime(last.addDays(1), AsterTime(0, 0), zone);
        }
        else
        {
            const AsterTime open = m_tradingHours.day().front().start();
            if (first != date)
            {
                AsterDateTime firstOpen;
                AsterDateTime firstClose;
                if (!tradingBounds(interval, AsterDateTime(first, open, zone), first, firstOpen, firstClose))
                {
                    return false;
                }
                start = std::min(firstOpen, start);
            }
            if (last != date)
            {
                AsterDateTime lastOpen;
                AsterDateTime lastClose;
                if (!tradingBounds(interval, AsterDateTime(last, open, zone), last, lastOpen, lastClose))
                {
                    return false;
                }
                end = lastClose;
            }
        }
    }
    return start.isValid() && end.isValid() && start <= time && time < end;
}

Aster::BarStatus AsterBarBuilder::aggregate(const AsterBar& input, const AsterDateTime& start, const AsterDateTime& end)
{
    const bool continuing = hasCurrentBar() && end == endTime();
    Aster::BarStatus status = Aster::BarStatus::Updated;
    if (continuing)
    {
        if (input.volume() > std::numeric_limits<std::int64_t>::max() - m_currentBar.volume())
        {
            return Aster::BarStatus::Rejected;
        }
        const double turnover = m_currentBar.turnover() + input.turnover();
        if (std::isinf(turnover))
        {
            return Aster::BarStatus::Rejected;
        }
        m_currentBar.setVolume(m_currentBar.volume() + input.volume());
        m_currentBar.setTurnover(turnover);
        m_currentBar.setHighPrice(std::max(m_currentBar.highPrice(), input.highPrice()));
        m_currentBar.setLowPrice(std::min(m_currentBar.lowPrice(), input.lowPrice()));
    }
    else
    {
        if ((hasCurrentBar() && start < endTime()) || (hasLastBar() && start < m_lastBar.endTime()))
        {
            return Aster::BarStatus::Rejected;
        }
        status = finish() ? Aster::BarStatus::Completed : Aster::BarStatus::Started;
        if (m_instrumentCode.empty())
        {
            m_instrumentCode = input.instrumentCode();
        }
        m_currentBar.setInstrumentCode(m_instrumentCode);
        m_currentBar.setInterval(m_interval);
        m_currentBar.setStartTime(start);
        m_currentBar.setEndTime(end);
        m_currentBar.setOpenPrice(input.openPrice());
        m_currentBar.setHighPrice(input.highPrice());
        m_currentBar.setLowPrice(input.lowPrice());
        m_currentBar.setVolume(input.volume());
        m_currentBar.setTurnover(input.turnover());
        if (hasLastBar())
        {
            m_currentBar.setPreviousClosePrice(m_lastBar.closePrice());
            m_currentBar.setPreviousOpenInterest(m_lastBar.openInterest());
        }
    }
    m_currentBar.setTradingDate(input.tradingDate());
    m_currentBar.setClosePrice(input.closePrice());
    m_currentBar.setOpenInterest(input.openInterest());
    m_currentBar.setSettlementPrice(input.settlementPrice());
    m_currentBar.setPreviousSettlementPrice(input.previousSettlementPrice());
    return status;
}

bool AsterBarBuilder::tradingBounds(const AsterInterval& interval, const AsterDateTime& time, const AsterDate& date,
                                    AsterDateTime& start, AsterDateTime& end) const
{
    const bool scheduled = m_tradingCalendar.isValid();
    const AsterTradingDay day = m_tradingCalendar.tradingDay(date);
    if (scheduled && !day.isValid())
    {
        return false;
    }

    const AsterDate actual = time.date();
    const AsterTime clock = time.time();
    const AsterTimeZone zone = time.timeRepresentation();
    if (!m_tradingHours.isValid())
    {
        if (scheduled && actual != date &&
            (!day.hasNightSession() || (actual != day.nightDate() && actual != day.nightDate().addDays(1))))
        {
            return false;
        }
        start = AsterDateTime(actual, AsterTime(0, 0), zone);
        end = AsterDateTime(actual.addDays(1), AsterTime(0, 0), zone);
        return start.isValid() && end.isValid();
    }

    // 时段可无序传入。凌晨的独立夜盘段归入夜盘开盘日期的次日。
    AsterTime firstDay = m_tradingHours.day().front().start();
    for (const AsterTimeRange& range : m_tradingHours.day())
    {
        firstDay = std::min(firstDay, range.start());
    }
    const bool night = m_tradingHours.isNightSession(clock);
    AsterDate nightDate = day.nightDate();
    if (!scheduled)
    {
        if (interval == AsterInterval::days(1) && m_interval == interval && m_currentBar.tradingDate() == date && m_tradingHours.isNightSession(m_currentBar.startTime().time()))
        {
            const AsterDateTime first = m_currentBar.startTime();
            nightDate = first.time() < firstDay ? first.date().addDays(-1) : first.date();
        }
        else if (hasPreviousTick() && tradingDate() == date && m_tradingHours.isNightSession(m_previousTick.dateTime().time()))
        {
            const AsterDateTime previous = m_previousTick.dateTime();
            nightDate = previous.time() < firstDay ? previous.date().addDays(-1) : previous.date();
        }
        else if (night)
        {
            nightDate = clock < firstDay ? actual.addDays(-1) : actual;
        }
        if (nightDate.isValid() && nightDate >= date)
        {
            return false;
        }
    }

    const bool daily = interval.isCalendar();
    bool matched = false;
    for (const bool overnight : {false, true})
    {
        const std::vector<AsterTimeRange>& ranges = overnight ? m_tradingHours.night() : m_tradingHours.day();
        if (overnight && !nightDate.isValid())
        {
            continue;
        }
        for (const AsterTimeRange& range : ranges)
        {
            if (!daily && !range.contains(clock))
            {
                continue;
            }
            AsterDate opening = overnight ? nightDate : date;
            if (overnight && range.start() < firstDay)
            {
                opening = opening.addDays(1);
            }
            const AsterDate closing = range.crossesMidnight() ? opening.addDays(1) : opening;
            const AsterDateTime from(opening, range.start(), zone);
            const AsterDateTime to(closing, range.end(), zone);
            if (!from.isValid() || !to.isValid() || from >= to)
            {
                return false;
            }
            if (time >= from && time < to)
            {
                matched = true;
            }
            if (!start.isValid() || from < start)
            {
                start = from;
            }
            if (!end.isValid() || to > end)
            {
                end = to;
            }
        }
    }
    return matched;
}

bool AsterBarBuilder::isDuplicate(const AsterTick& tick) const
{
    return m_previousTick.dateTime() == tick.dateTime() && m_previousTick.lastPrice() == tick.lastPrice() &&
           m_previousTick.volume() == tick.volume() && sameAmount(m_previousTick.turnover(), tick.turnover()) &&
           sameAmount(m_previousTick.openInterest(), tick.openInterest()) &&
           sameAmount(m_previousTick.settlementPrice(), tick.settlementPrice()) &&
           sameAmount(m_previousTick.previousSettlementPrice(), tick.previousSettlementPrice());
}

bool AsterBarBuilder::sameAmount(double left, double right)
{
    return left == right || (std::isnan(left) && std::isnan(right));
}
