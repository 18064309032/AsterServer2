#include <atomic>

#include "asterevent.h"

AsterEvent::AsterEvent()
    : m_id(0),
      m_createdAt(AsterDateTime::currentDateTime())
{
    static std::atomic<std::uint64_t> sequence(0);
    m_id = sequence.fetch_add(1, std::memory_order_relaxed) + 1;
}

std::uint64_t AsterEvent::id() const
{
    return m_id;
}

AsterDateTime AsterEvent::createdAt() const
{
    return m_createdAt;
}
