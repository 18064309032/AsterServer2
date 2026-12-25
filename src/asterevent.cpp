#include <atomic>
#include <format>
#include <stdexcept>

#include "asterevent.h"

AsterEvent::AsterEvent()
    : m_id(0)
    , m_timestamp(AsterDateTime::currentDateTime())
{
    static std::atomic<std::uint64_t> sequence(0);
    m_id = sequence.fetch_add(1, std::memory_order_relaxed) + 1;
}

std::uint64_t AsterEvent::id() const noexcept
{
    return m_id;
}

const AsterDateTime& AsterEvent::timestamp() const noexcept
{
    return m_timestamp;
}

std::string AsterEvent::toString() const
{
    std::string_view categoryName;
    switch (category())
    {
    case AsterEvent::Category::System:
        categoryName = "System";
        break;
    case AsterEvent::Category::Network:
        categoryName = "Network";
        break;
    case AsterEvent::Category::Data:
        categoryName = "Data";
        break;
    case AsterEvent::Category::Market:
        categoryName = "Market";
        break;
    case AsterEvent::Category::Trade:
        categoryName = "Trade";
        break;
    case AsterEvent::Category::Account:
        categoryName = "Account";
        break;
    case AsterEvent::Category::Indicator:
        categoryName = "Indicator";
        break;
    case AsterEvent::Category::Strategy:
        categoryName = "Strategy";
        break;
    case AsterEvent::Category::Risk:
        categoryName = "Risk";
        break;
    default:
        throw std::logic_error("未定义的事件类别");
    }

    return std::format("[{}] [{}] [{}] [{}] [{}] {}", m_id, m_timestamp.toString("yyyy-MM-dd HH:mm:ss.zzz"),
                       categoryName, source(), name(), description());
}
