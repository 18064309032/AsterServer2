#include <algorithm>
#include <type_traits>
#include <utility>

#include "asterbarbuildergroup.h"

AsterBarBuilderGroup::AsterBarBuilderGroup()
    : m_instrumentCode()
    , m_tradingHours()
    , m_tradingCalendar()
    , m_previousBar()
    , m_builders()
{
}

AsterBarBuilderGroup::AsterBarBuilderGroup(const std::string& instrumentCode)
    : AsterBarBuilderGroup()
{
    setInstrumentCode(instrumentCode);
}

AsterBarBuilderGroup::AsterBarBuilderGroup(const AsterInstrument& instrument)
    : AsterBarBuilderGroup(instrument.code())
{
}

AsterBarBuilderGroup::AsterBarBuilderGroup(const std::string& instrumentCode, const std::vector<AsterInterval>& intervals)
    : AsterBarBuilderGroup(instrumentCode)
{
    if (m_instrumentCode.empty() || !setIntervals(intervals))
    {
        clear();
    }
}

AsterBarBuilderGroup::AsterBarBuilderGroup(const AsterInstrument& instrument, const std::vector<AsterInterval>& intervals)
    : AsterBarBuilderGroup(instrument.code(), intervals)
{
}

const std::string& AsterBarBuilderGroup::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

bool AsterBarBuilderGroup::setInstrumentCode(const std::string& instrumentCode)
{
    AsterBarBuilder binding;
    if (!isEmpty() || !binding.setInstrumentCode(instrumentCode))
    {
        return false;
    }
    m_instrumentCode = instrumentCode;
    for (AsterBarBuilder& item : m_builders)
    {
        item.setInstrumentCode(m_instrumentCode);
    }
    return true;
}

bool AsterBarBuilderGroup::setInstrument(const AsterInstrument& instrument)
{
    return setInstrumentCode(instrument.code());
}

bool AsterBarBuilderGroup::addInterval(const AsterInterval& interval)
{
    return addIntervals(std::vector<AsterInterval>{interval});
}

bool AsterBarBuilderGroup::addIntervals(const std::vector<AsterInterval>& intervals)
{
    if (intervals.empty())
    {
        return false;
    }
    std::vector<AsterInterval> combined = this->intervals();
    combined.insert(combined.end(), intervals.begin(), intervals.end());
    return setIntervals(combined);
}

bool AsterBarBuilderGroup::setIntervals(const std::vector<AsterInterval>& intervals)
{
    std::vector<AsterBarBuilder> next;
    next.reserve(intervals.size());
    for (const AsterInterval& interval : intervals)
    {
        std::vector<AsterBarBuilder>::iterator it = next.begin();
        while (it != next.end())
        {
            const AsterInterval existingPeriod = it->interval();
            if (existingPeriod == interval)
            {
                return false;
            }
            if (interval.isIntraday() && (existingPeriod.isCalendar() || existingPeriod.toSeconds() > interval.toSeconds()))
            {
                break;
            }
            if (interval.isCalendar() && (existingPeriod.unit() > interval.unit() ||
                (existingPeriod.unit() == interval.unit() && existingPeriod.value() > interval.value())))
            {
                break;
            }
            ++it;
        }
        const AsterBarBuilder* existing = builder(interval);
        if (existing)
        {
            next.insert(it, *existing);
            continue;
        }
        AsterBarBuilder added(interval);
        if (!added.interval().isValid() || (!m_instrumentCode.empty() && !added.setInstrumentCode(m_instrumentCode)))
        {
            return false;
        }
        if (m_tradingHours.isValid())
        {
            added.setTradingHours(m_tradingHours);
        }
        if (m_tradingCalendar.isValid())
        {
            added.setTradingCalendar(m_tradingCalendar);
        }
        if (hasPreviousTick() && !added.setPreviousTick(previousTick()))
        {
            return false;
        }
        next.insert(it, std::move(added));
    }
    m_builders.swap(next);
    if (m_builders.empty())
    {
        m_previousBar.clear();
    }
    return true;
}

bool AsterBarBuilderGroup::removeInterval(const AsterInterval& interval)
{
    for (std::vector<AsterBarBuilder>::iterator it = m_builders.begin(); it != m_builders.end(); ++it)
    {
        if (it->interval() == interval)
        {
            m_builders.erase(it);
            if (m_builders.empty())
            {
                m_previousBar.clear();
            }
            return true;
        }
    }
    return false;
}

bool AsterBarBuilderGroup::containsInterval(const AsterInterval& interval) const noexcept
{
    return builder(interval) != nullptr;
}

std::vector<AsterInterval> AsterBarBuilderGroup::intervals() const
{
    std::vector<AsterInterval> periods;
    periods.reserve(m_builders.size());
    for (const AsterBarBuilder& item : m_builders)
    {
        periods.push_back(item.interval());
    }
    return periods;
}

std::size_t AsterBarBuilderGroup::intervalCount() const noexcept
{
    return m_builders.size();
}

void AsterBarBuilderGroup::clearIntervals()
{
    m_builders.clear();
    m_previousBar.clear();
}

const AsterBarBuilder* AsterBarBuilderGroup::builder(const AsterInterval& interval) const noexcept
{
    for (const AsterBarBuilder& item : m_builders)
    {
        if (item.interval() == interval)
        {
            return &item;
        }
    }
    return nullptr;
}

const std::vector<AsterBarBuilder>& AsterBarBuilderGroup::builders() const noexcept
{
    return m_builders;
}

const AsterTradingHours& AsterBarBuilderGroup::tradingHours() const noexcept
{
    return m_tradingHours;
}

bool AsterBarBuilderGroup::setTradingHours(const AsterTradingHours& hours)
{
    if (!isEmpty() || !hours.isValid())
    {
        return false;
    }
    m_tradingHours = hours;
    for (AsterBarBuilder& item : m_builders)
    {
        item.setTradingHours(m_tradingHours);
    }
    return true;
}

const AsterTradingCalendar& AsterBarBuilderGroup::tradingCalendar() const noexcept
{
    return m_tradingCalendar;
}

bool AsterBarBuilderGroup::setTradingCalendar(const AsterTradingCalendar& calendar)
{
    if (!isEmpty() || !calendar.isValid())
    {
        return false;
    }
    m_tradingCalendar = calendar;
    for (AsterBarBuilder& item : m_builders)
    {
        item.setTradingCalendar(m_tradingCalendar);
    }
    return true;
}

AsterTick AsterBarBuilderGroup::previousTick() const
{
    return hasPreviousTick() ? m_builders.front().previousTick() : AsterTick();
}

bool AsterBarBuilderGroup::setPreviousTick(const AsterTick& tick)
{
    if (!isValid() || !isEmpty())
    {
        return false;
    }
    std::vector<AsterBarBuilder> pending = m_builders;
    for (AsterBarBuilder& item : pending)
    {
        if (!item.setPreviousTick(tick))
        {
            return false;
        }
    }
    std::move(pending.begin(), pending.end(), m_builders.begin());
    return true;
}

bool AsterBarBuilderGroup::hasPreviousTick() const noexcept
{
    return !m_builders.empty() && m_builders.front().hasPreviousTick();
}

AsterBarBuilder::Status AsterBarBuilderGroup::update(const AsterTick& tick)
{
    if (!isValid())
    {
        return rejectUpdate();
    }

    return dispatch(tick);
}

AsterBarBuilder::Status AsterBarBuilderGroup::update(const AsterBar& bar)
{
    if (!isValid())
    {
        return rejectUpdate();
    }
    return dispatch(bar);
}

template<typename Input>
AsterBarBuilder::Status AsterBarBuilderGroup::dispatch(const Input& input)
{
    bool crossing = !std::is_same_v<Input, AsterTick> || tradingDate() != input.tradingDate();
    if constexpr (std::is_same_v<Input, AsterTick>)
    {
        for (const AsterBarBuilder& item : m_builders)
        {
            crossing = crossing || !item.contains(input.dateTime()) ||
                       (item.interval().isCalendar() && item.interval() != AsterInterval::days(1));
        }
    }
    if constexpr (std::is_same_v<Input, AsterBar>)
    {
        if (hasPreviousTick() || !input.isValid() || !input.isCompleted() || input.instrumentCode() != m_instrumentCode)
        {
            return rejectUpdate();
        }
        if (!m_previousBar.instrumentCode().empty())
        {
            if (input.interval() != m_previousBar.interval() || input.tradingDate() < m_previousBar.tradingDate())
            {
                return rejectUpdate();
            }
            if (input.startTime() == m_previousBar.startTime() && input.endTime() == m_previousBar.endTime() &&
                input.tradingDate() == m_previousBar.tradingDate())
            {
                for (AsterBarBuilder& item : m_builders)
                {
                    item.m_status = AsterBarBuilder::Status::Ignored;
                }
                return AsterBarBuilder::Status::Ignored;
            }
            if (input.startTime() < m_previousBar.endTime())
            {
                return rejectUpdate();
            }
        }
    }
    else if (!m_previousBar.instrumentCode().empty())
    {
        return rejectUpdate();
    }

    // 跨边界时先试算，所有周期均接受后再原位提交，保持借用指针有效。
    std::vector<AsterBarBuilder> pending;
    if (crossing)
    {
        pending = m_builders;
    }
    std::vector<AsterBarBuilder>& targets = crossing ? pending : m_builders;
    AsterBarBuilder::Status status = AsterBarBuilder::Status::Ignored;
    for (AsterBarBuilder& item : targets)
    {
        const AsterBarBuilder::Status change = item.update(input);
        if (change == AsterBarBuilder::Status::Rejected)
        {
            return rejectUpdate();
        }
        if (change == AsterBarBuilder::Status::Completed ||
            (change == AsterBarBuilder::Status::Started && status != AsterBarBuilder::Status::Completed) ||
            (change == AsterBarBuilder::Status::Updated && status == AsterBarBuilder::Status::Ignored))
        {
            status = change;
        }
    }
    if (crossing)
    {
        std::move(pending.begin(), pending.end(), m_builders.begin());
    }
    if constexpr (std::is_same_v<Input, AsterBar>)
    {
        m_previousBar = input;
    }
    return status;
}

AsterBar AsterBarBuilderGroup::currentBar(const AsterInterval& interval) const
{
    const AsterBarBuilder* item = builder(interval);
    return item ? item->currentBar() : AsterBar();
}

std::vector<AsterBar> AsterBarBuilderGroup::currentBars() const
{
    std::vector<AsterBar> bars;
    for (const AsterBarBuilder& item : m_builders)
    {
        if (item.hasCurrentBar())
        {
            bars.push_back(item.currentBar());
        }
    }
    return bars;
}

std::vector<AsterBar> AsterBarBuilderGroup::currentBars(const std::vector<AsterInterval>& intervals) const
{
    return selectBars(intervals, &AsterBarBuilder::currentBar);
}

bool AsterBarBuilderGroup::hasCurrentBar(const AsterInterval& interval) const noexcept
{
    const AsterBarBuilder* item = builder(interval);
    return item && item->hasCurrentBar();
}

bool AsterBarBuilderGroup::hasCurrentBars() const noexcept
{
    return currentBarCount() != 0;
}

std::size_t AsterBarBuilderGroup::currentBarCount() const noexcept
{
    std::size_t count = 0;
    for (const AsterBarBuilder& item : m_builders)
    {
        if (item.hasCurrentBar())
        {
            ++count;
        }
    }
    return count;
}

AsterBar AsterBarBuilderGroup::completedBar(const AsterInterval& interval) const
{
    const AsterBarBuilder* item = builder(interval);
    return item ? item->completedBar() : AsterBar();
}

std::vector<AsterBar> AsterBarBuilderGroup::completedBars() const
{
    std::vector<AsterBar> bars;
    for (const AsterBarBuilder& item : m_builders)
    {
        if (item.hasCompletedBar())
        {
            bars.push_back(item.completedBar());
        }
    }
    return bars;
}

std::vector<AsterBar> AsterBarBuilderGroup::completedBars(const std::vector<AsterInterval>& intervals) const
{
    return selectBars(intervals, &AsterBarBuilder::completedBar);
}

bool AsterBarBuilderGroup::hasCompletedBar(const AsterInterval& interval) const noexcept
{
    const AsterBarBuilder* item = builder(interval);
    return item && item->hasCompletedBar();
}

bool AsterBarBuilderGroup::hasCompletedBars() const noexcept
{
    return completedBarCount() != 0;
}

std::size_t AsterBarBuilderGroup::completedBarCount() const noexcept
{
    std::size_t count = 0;
    for (const AsterBarBuilder& item : m_builders)
    {
        if (item.hasCompletedBar())
        {
            ++count;
        }
    }
    return count;
}

AsterBar AsterBarBuilderGroup::lastBar(const AsterInterval& interval) const
{
    const AsterBarBuilder* item = builder(interval);
    return item ? item->lastBar() : AsterBar();
}

std::vector<AsterBar> AsterBarBuilderGroup::lastBars() const
{
    std::vector<AsterBar> bars;
    for (const AsterBarBuilder& item : m_builders)
    {
        if (item.hasLastBar())
        {
            bars.push_back(item.lastBar());
        }
    }
    return bars;
}

std::vector<AsterBar> AsterBarBuilderGroup::lastBars(const std::vector<AsterInterval>& intervals) const
{
    return selectBars(intervals, &AsterBarBuilder::lastBar);
}

bool AsterBarBuilderGroup::hasLastBar(const AsterInterval& interval) const noexcept
{
    const AsterBarBuilder* item = builder(interval);
    return item && item->hasLastBar();
}

bool AsterBarBuilderGroup::hasLastBars() const noexcept
{
    return lastBarCount() != 0;
}

std::size_t AsterBarBuilderGroup::lastBarCount() const noexcept
{
    std::size_t count = 0;
    for (const AsterBarBuilder& item : m_builders)
    {
        if (item.hasLastBar())
        {
            ++count;
        }
    }
    return count;
}

AsterDate AsterBarBuilderGroup::tradingDate() const
{
    return hasPreviousTick() ? m_builders.front().tradingDate() : m_previousBar.tradingDate();
}

AsterDateTime AsterBarBuilderGroup::startTime(const AsterInterval& interval) const
{
    const AsterBarBuilder* item = builder(interval);
    return item ? item->startTime() : AsterDateTime();
}

AsterDateTime AsterBarBuilderGroup::endTime(const AsterInterval& interval) const
{
    const AsterBarBuilder* item = builder(interval);
    return item ? item->endTime() : AsterDateTime();
}

bool AsterBarBuilderGroup::contains(const AsterInterval& interval, const AsterDateTime& dateTime) const
{
    const AsterBarBuilder* item = builder(interval);
    return item && item->contains(dateTime);
}

bool AsterBarBuilderGroup::finish()
{
    return finishBars(nullptr, nullptr);
}

bool AsterBarBuilderGroup::finish(const AsterInterval& interval)
{
    return finishBars(&interval, nullptr);
}

bool AsterBarBuilderGroup::finish(const AsterDateTime& dateTime)
{
    return finishBars(nullptr, &dateTime);
}

bool AsterBarBuilderGroup::finish(const AsterInterval& interval, const AsterDateTime& dateTime)
{
    return finishBars(&interval, &dateTime);
}

bool AsterBarBuilderGroup::isValid() const noexcept
{
    for (const AsterBarBuilder& item : m_builders)
    {
        if (!item.isValid())
        {
            return false;
        }
    }
    return !m_instrumentCode.empty() && !m_builders.empty();
}

bool AsterBarBuilderGroup::isEmpty() const noexcept
{
    return !hasPreviousTick() && m_previousBar.instrumentCode().empty();
}

void AsterBarBuilderGroup::reset()
{
    m_previousBar.clear();
    for (AsterBarBuilder& item : m_builders)
    {
        item.reset();
    }
}

void AsterBarBuilderGroup::clear()
{
    clearIntervals();
    m_instrumentCode.clear();
    m_tradingHours = AsterTradingHours();
    m_tradingCalendar = AsterTradingCalendar();
}

AsterBarBuilder::Status AsterBarBuilderGroup::rejectUpdate() noexcept
{
    for (AsterBarBuilder& item : m_builders)
    {
        item.m_status = AsterBarBuilder::Status::Rejected;
    }
    return AsterBarBuilder::Status::Rejected;
}

bool AsterBarBuilderGroup::finishBars(const AsterInterval* target, const AsterDateTime* deadline)
{
    bool finished = false;
    for (AsterBarBuilder& item : m_builders)
    {
        if (target && item.interval() != *target)
        {
            item.m_status = AsterBarBuilder::Status::Ignored;
            continue;
        }
        if (deadline ? item.finish(*deadline) : item.finish())
        {
            finished = true;
        }
    }
    return finished;
}

std::vector<AsterBar> AsterBarBuilderGroup::selectBars(const std::vector<AsterInterval>& intervals,
                                                       AsterBar (AsterBarBuilder::*query)() const) const
{
    std::vector<AsterBar> bars;
    bars.reserve(std::min(intervals.size(), m_builders.size()));
    for (const AsterInterval& interval : intervals)
    {
        const AsterBarBuilder* item = builder(interval);
        if (!item || std::ranges::find(bars, interval, &AsterBar::interval) != bars.end())
        {
            continue;
        }
        AsterBar bar = (item->*query)();
        if (!bar.isEmpty())
        {
            bars.push_back(std::move(bar));
        }
    }
    return bars;
}
