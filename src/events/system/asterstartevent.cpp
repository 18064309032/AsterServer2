#include "asterstartevent.h"

AsterStartEvent::AsterStartEvent(const std::shared_ptr<drogon::orm::DbClient>& database)
    : m_database(database)
{
}

std::uint64_t AsterStartEvent::generation() const
{
    return id();
}

std::shared_ptr<drogon::orm::DbClient> AsterStartEvent::database() const noexcept
{
    return m_database;
}
