#include "asterevent.h"

std::atomic<std::uint64_t> AsterEvent::s_nextId(1);

AsterEvent::AsterEvent(Aster::EventType type) noexcept
    : m_type(type)
    , m_id(s_nextId.fetch_add(1, std::memory_order_relaxed))
    , m_timestamp(std::chrono::duration_cast<std::chrono::microseconds>(
          std::chrono::system_clock::now().time_since_epoch()).count())
    , m_createdAt(std::chrono::steady_clock::now())
{
}

Aster::EventType AsterEvent::type() const noexcept
{
    return m_type;
}

std::uint64_t AsterEvent::id() const noexcept
{
    return m_id;
}

std::int64_t AsterEvent::timestamp() const noexcept
{
    return m_timestamp;
}

AsterDateTime AsterEvent::dateTime() const
{
    return AsterDateTime::fromMSecsSinceEpoch(m_timestamp / 1000);
}

std::int64_t AsterEvent::elapsed() const noexcept
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - m_createdAt).count();
}

std::int64_t AsterEvent::elapsedMicroseconds() const noexcept
{
    return std::chrono::duration_cast<std::chrono::microseconds>(
        std::chrono::steady_clock::now() - m_createdAt).count();
}

bool AsterEvent::hasExpired(std::chrono::milliseconds timeout) const noexcept
{
    return elapsed() >= timeout.count();
}

std::int64_t AsterEvent::msecsTo(const AsterEvent& other) const noexcept
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(other.m_createdAt - m_createdAt).count();
}

std::int64_t AsterEvent::usecsTo(const AsterEvent& other) const noexcept
{
    return std::chrono::duration_cast<std::chrono::microseconds>(other.m_createdAt - m_createdAt).count();
}

bool AsterEvent::operator==(const AsterEvent& other) const noexcept
{
    return m_id == other.m_id;
}
