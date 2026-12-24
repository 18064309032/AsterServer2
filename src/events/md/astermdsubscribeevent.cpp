#include <stdexcept>
#include <utility>

#include "astermdsubscribeevent.h"

AsterMdSubscribeEvent::AsterMdSubscribeEvent(Aster::EventType type,
                                             std::string nativeInstrumentCode,
                                             AsterError error,
                                             bool isLast)
    : AsterEvent(type)
    , m_nativeInstrumentCode(std::move(nativeInstrumentCode))
    , m_error(std::move(error))
    , m_isLast(isLast)
{
    if (type != Aster::EventType::MdSubscribed && type != Aster::EventType::MdUnsubscribed &&
        type != Aster::EventType::MdForQuoteSubscribed && type != Aster::EventType::MdForQuoteUnsubscribed)
    {
        throw std::invalid_argument("无效的行情订阅响应类型");
    }
}

const std::string& AsterMdSubscribeEvent::nativeInstrumentCode() const noexcept
{
    return m_nativeInstrumentCode;
}

const AsterError& AsterMdSubscribeEvent::error() const noexcept
{
    return m_error;
}

bool AsterMdSubscribeEvent::isLast() const noexcept
{
    return m_isLast;
}

bool AsterMdSubscribeEvent::isSuccessful() const noexcept
{
    return !m_error.hasError();
}

bool AsterMdSubscribeEvent::hasError() const noexcept
{
    return m_error.hasError();
}
