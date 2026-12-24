#include "astermarketengine.h"

#include "asterserver.h"

AsterServer::AsterServer()
    : m_marketEngine(std::make_unique<AsterMarketEngine>())
{
}

AsterServer::~AsterServer()
{
    stop();
}

AsterError AsterServer::start(const AsterCtpAddress& address)
{
    return m_marketEngine->start(address);
}

void AsterServer::stop()
{
    m_marketEngine->stop();
}

const AsterMarket& AsterServer::market() const noexcept
{
    return m_marketEngine->market();
}
