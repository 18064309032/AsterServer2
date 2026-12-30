#include <algorithm>
#include <cstdint>
#include <functional>
#include <stdexcept>

#include "astertradingcalendar.h"

AsterTradingCalendar::AsterTradingCalendar(const std::string& exchangeCode, const std::string& productCode, const std::vector<AsterTradingDay>& days)
    : m_exchangeCode(exchangeCode),
      m_productCode(productCode),
      m_days(days),
      m_invalidDay()
{
    if (m_exchangeCode.empty() || m_productCode.empty())
    {
        throw std::invalid_argument("日历交易所和品种编码不能为空");
    }
    std::ranges::sort(m_days, std::ranges::less(), &AsterTradingDay::calendarDate);
    for (std::size_t i = 0; i < m_days.size(); ++i)
    {
        const AsterTradingDay& record = m_days[i];
        if (!record.isValid() || record.exchangeCode() != m_exchangeCode ||
            record.productCode() != m_productCode)
        {
            throw std::invalid_argument("日历记录身份无效或归属不一致");
        }
        if (i > 0 && m_days[i - 1].calendarDate() == record.calendarDate())
        {
            throw std::invalid_argument("日历日期重复");
        }
        // 构造临时快照以检查每日连续区间，不另存第二套缓存。
        static_cast<void>(AsterTradingHours(record));
    }
}

const std::string& AsterTradingCalendar::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

const std::string& AsterTradingCalendar::productCode() const noexcept
{
    return m_productCode;
}

const std::vector<AsterTradingDay>& AsterTradingCalendar::days() const noexcept
{
    return m_days;
}

const AsterTradingDay& AsterTradingCalendar::day(const AsterDate& date) const
{
    if (!date.isValid())
    {
        throw std::invalid_argument("日历查询日期无效");
    }
    const std::vector<AsterTradingDay>::const_iterator found =
        std::ranges::lower_bound(m_days, date, std::ranges::less(), &AsterTradingDay::calendarDate);
    if (found == m_days.end() || found->calendarDate() != date)
    {
        return m_invalidDay;
    }
    return *found;
}

bool AsterTradingCalendar::isTradingDay(const AsterDate& date) const
{
    const AsterTradingDay& record = day(date);
    if (!record.isValid())
    {
        throw std::out_of_range("缺少指定日期的交易安排");
    }
    return record.isTradingDay();
}

AsterTradingHours AsterTradingCalendar::tradingHours(const AsterDate& date) const
{
    const AsterTradingDay& record = day(date);
    if (!record.isValid())
    {
        throw std::out_of_range("缺少指定日期的交易安排");
    }
    return AsterTradingHours(record);
}

const AsterTradingDay& AsterTradingCalendar::previousTradingDay(const AsterDate& date) const
{
    if (!date.isValid())
    {
        throw std::invalid_argument("日历查询日期无效");
    }
    if (m_days.empty() || date <= m_days.front().calendarDate())
    {
        return m_invalidDay;
    }
    AsterDate cursor = date;
    while (cursor > m_days.front().calendarDate())
    {
        cursor = cursor.addDays(-1);
        const AsterTradingDay& record = day(cursor);
        if (!record.isValid())
        {
            throw std::out_of_range("前一交易日查询遇到未知日期");
        }
        if (record.isTradingDay())
        {
            return record;
        }
    }
    return m_invalidDay;
}

const AsterTradingDay& AsterTradingCalendar::nextTradingDay(const AsterDate& date) const
{
    if (!date.isValid())
    {
        throw std::invalid_argument("日历查询日期无效");
    }
    if (m_days.empty() || date >= m_days.back().calendarDate())
    {
        return m_invalidDay;
    }
    AsterDate cursor = date;
    while (cursor < m_days.back().calendarDate())
    {
        cursor = cursor.addDays(1);
        const AsterTradingDay& record = day(cursor);
        if (!record.isValid())
        {
            throw std::out_of_range("下一交易日查询遇到未知日期");
        }
        if (record.isTradingDay())
        {
            return record;
        }
    }
    return m_invalidDay;
}

const AsterTradingDay& AsterTradingCalendar::addTradingDays(const AsterDate& date, int count) const
{
    if (!isTradingDay(date))
    {
        throw std::invalid_argument("偏移起点必须是交易日");
    }
    AsterDate cursor = date;
    std::int64_t remaining = count;
    while (remaining != 0)
    {
        const AsterTradingDay& target = remaining > 0 ? nextTradingDay(cursor) : previousTradingDay(cursor);
        if (!target.isValid())
        {
            throw std::out_of_range("交易日偏移超出已知日历范围");
        }
        cursor = target.calendarDate();
        remaining += remaining > 0 ? -1 : 1;
    }
    return day(cursor);
}

int AsterTradingCalendar::tradingDaysTo(const AsterDate& first, const AsterDate& last) const
{
    if (!isTradingDay(first) || !isTradingDay(last))
    {
        throw std::invalid_argument("交易日差端点必须为交易日");
    }
    AsterDate cursor = first;
    const int direction = first <= last ? 1 : -1;
    int count = 0;
    while (cursor != last)
    {
        cursor = cursor.addDays(direction);
        if (isTradingDay(cursor))
        {
            count += direction;
        }
    }
    return count;
}

const AsterTradingDay& AsterTradingCalendar::resolveTradingDay(const AsterDateTime& point) const
{
    if (!point.isValid())
    {
        throw std::invalid_argument("交易日归属查询时间未设置");
    }
    std::size_t match = m_days.size();
    for (std::size_t i = 0; i < m_days.size(); ++i)
    {
        const AsterTradingHours hours(m_days[i]);
        if (hours.contains(point))
        {
            if (match != m_days.size())
            {
                throw std::invalid_argument("实际时间同时属于多个交易日");
            }
            match = i;
        }
    }
    return match == m_days.size() ? m_invalidDay : m_days[match];
}
