#include <stdexcept>

#include "asterenginestatechangeevent.h"
#include "astererror.h"
#include "asterevent.h"
#include "astereventengine.h"
#include "astersystemmessageevent.h"
#include "astersystemstartevent.h"
#include "astersystemstopevent.h"
#include "asterthreaddata.h"

#include "asterengine.h"

AsterEngine::AsterEngine(Aster::EngineType type, AsterObject* parent)
    : AsterObject(parent),
      m_type(type),
      m_state(Aster::EngineState::Created)
{
    AsterEventEngine* engine = eventEngine();
    if (!engine)
    {
        throw std::logic_error("创建业务引擎前必须在当前线程创建事件引擎");
    }
    engine->addBroadcastReceiver(this);
}

AsterEngine::~AsterEngine()
{
    if (AsterEventEngine* engine = eventEngine())
    {
        engine->removeBroadcastReceiver(this);
    }
}

Aster::EngineType AsterEngine::type() const noexcept
{
    return m_type;
}

Aster::EngineState AsterEngine::state() const noexcept
{
    return m_state;
}

bool AsterEngine::isAvailable() const noexcept
{
    return m_state == Aster::EngineState::Available;
}

bool AsterEngine::isRunning() const noexcept
{
    return m_state != Aster::EngineState::Created && !isStopped();
}

bool AsterEngine::isStopped() const noexcept
{
    return m_state == Aster::EngineState::Stopped;
}

void AsterEngine::setState(Aster::EngineState state)
{
    setState(state, AsterError());
}

void AsterEngine::setState(Aster::EngineState state, const AsterError& error)
{
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在业务引擎所属线程更新状态");
    }
    if (m_state == state)
    {
        return;
    }

    bool allowed = false;
    switch (state)
    {
    case Aster::EngineState::Created:
        break;
    case Aster::EngineState::Starting:
        allowed = m_state == Aster::EngineState::Created || isStopped();
        break;
    case Aster::EngineState::Available:
    case Aster::EngineState::Unavailable:
        // 迟到的连接回报不能让正在停止或已经停止的引擎恢复业务。
        if (m_state == Aster::EngineState::Stopping || isStopped())
        {
            return;
        }
        allowed = isRunning();
        break;
    case Aster::EngineState::Stopping:
        allowed = isRunning();
        break;
    case Aster::EngineState::Stopped:
        allowed = m_state == Aster::EngineState::Created || m_state == Aster::EngineState::Stopping;
        break;
    }
    if (!allowed)
    {
        throw std::logic_error("业务引擎生命周期状态转换非法");
    }

    AsterEngineStateChangeEvent change(m_type, state, error);
    m_state = state;
    eventEngine()->broadcastEvent(&change);
}

void AsterEngine::info(const std::string& message) const
{
    AsterSystemMessageEvent event(AsterSystemMessageEvent::Level::Info, message);
    eventEngine()->broadcastEvent(&event);
}

void AsterEngine::warning(const std::string& message) const
{
    AsterSystemMessageEvent event(AsterSystemMessageEvent::Level::Warning, message);
    eventEngine()->broadcastEvent(&event);
}

void AsterEngine::error(const std::string& message) const
{
    AsterSystemMessageEvent event(AsterSystemMessageEvent::Level::Error, message);
    eventEngine()->broadcastEvent(&event);
}

bool AsterEngine::event(AsterEvent* event)
{
    switch (event->type())
    {
    case Aster::EventType::SystemStart:
    {
        AsterSystemStartEvent& start = dynamic_cast<AsterSystemStartEvent&>(*event);
        if (!isRunning())
        {
            setState(Aster::EngineState::Starting);
            // 同步广播期间可能已经收到停止通知。
            if (m_state == Aster::EngineState::Starting)
            {
                systemStartEvent(&start);
            }
        }
        return true;
    }
    case Aster::EventType::SystemStop:
    {
        AsterSystemStopEvent& stop = dynamic_cast<AsterSystemStopEvent&>(*event);
        if (m_state == Aster::EngineState::Created)
        {
            setState(Aster::EngineState::Stopped);
        }
        else if (m_state != Aster::EngineState::Stopping && !isStopped())
        {
            setState(Aster::EngineState::Stopping);
            if (m_state == Aster::EngineState::Stopping)
            {
                systemStopEvent(&stop);
            }
        }
        return true;
    }
    case Aster::EventType::SystemMessage:
        systemMessageEvent(&dynamic_cast<AsterSystemMessageEvent&>(*event));
        return true;
    case Aster::EventType::EngineStateChange:
        engineStateChangeEvent(&dynamic_cast<AsterEngineStateChangeEvent&>(*event));
        return true;
    default:
        return AsterObject::event(event);
    }
}

void AsterEngine::systemMessageEvent(AsterSystemMessageEvent*)
{
}

void AsterEngine::engineStateChangeEvent(AsterEngineStateChangeEvent*)
{
}
