#include "asterdataenginereadyevent.h"

AsterDataEngineReadyEvent::AsterDataEngineReadyEvent(AsterDataEngine* dataEngine)
    : m_dataEngine(dataEngine)
{
}

AsterDataEngine* AsterDataEngineReadyEvent::dataEngine() const noexcept
{
    return m_dataEngine;
}
