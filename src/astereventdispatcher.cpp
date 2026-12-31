#include <functional>
#include <mutex>
#include <stdexcept>
#include <utility>

#include <drogon/HttpAppFramework.h>
#include <trantor/net/EventLoop.h>

#include "asterevent.h"
#include "astereventengine.h"
#include "asterthreaddata.h"

#include "astereventdispatcher.h"

AsterEventDispatcher::AsterEventDispatcher()
    : m_threadData(AsterThreadData::current())
    , m_loop(drogon::app().getLoop())
    , m_eventMutex()
    , m_pendingEvents()
    , m_dispatchingEvents()
    , m_dispatchScheduled(false)
{
}

AsterEventDispatcher::~AsterEventDispatcher() = default;

bool AsterEventDispatcher::postEvent(AsterObject* receiver, std::unique_ptr<AsterEvent> event)
{
    std::lock_guard<std::mutex> lock(m_eventMutex);
    const AsterEventLoop::State current = m_threadData->eventEngine()->state();
    if (current == AsterEventLoop::State::Stopping || current == AsterEventLoop::State::Stopped)
    {
        return false;
    }
    m_pendingEvents.emplace_back(receiver, std::move(event));
    if (current == AsterEventLoop::State::Started && !m_dispatchScheduled)
    {
        m_loop->queueInLoop(std::bind_front(&AsterEventDispatcher::sendPostedEvents, this));
        m_dispatchScheduled = true;
    }
    return true;
}

void AsterEventDispatcher::sendPostedEvents()
{
    AsterEventEngine* engine = m_threadData->eventEngine();
    if (engine->state() != AsterEventLoop::State::Started)
    {
        return;
    }
    {
        std::lock_guard<std::mutex> lock(m_eventMutex);
        m_dispatchScheduled = false;
        m_dispatchingEvents.splice(m_dispatchingEvents.end(), m_pendingEvents);
    }
    while (!m_dispatchingEvents.empty())
    {
        // 先移出当前事件，接收对象在回调中销毁时只清理尚未处理的事件。
        const std::pair<AsterObject*, std::unique_ptr<AsterEvent>> entry = std::move(m_dispatchingEvents.front());
        m_dispatchingEvents.pop_front();
        if (entry.first)
        {
            engine->sendEvent(entry.first, entry.second.get());
        }
        else
        {
            engine->broadcastEvent(entry.second.get());
        }
    }
}

void AsterEventDispatcher::removePostedEvents(AsterObject* receiver)
{
    if (!m_threadData->isCurrentThread())
    {
        throw std::logic_error("请在所属线程移除待派发事件");
    }
    std::list<std::pair<AsterObject*, std::unique_ptr<AsterEvent>>> removed;
    std::lock_guard<std::mutex> lock(m_eventMutex);
    for (std::list<std::pair<AsterObject*, std::unique_ptr<AsterEvent>>>* events : {&m_pendingEvents, &m_dispatchingEvents})
    {
        std::list<std::pair<AsterObject*, std::unique_ptr<AsterEvent>>>::iterator it = events->begin();
        while (it != events->end())
        {
            if (it->first == receiver)
            {
                removed.splice(removed.end(), *events, it++);
            }
            else
            {
                ++it;
            }
        }
    }
}

void AsterEventDispatcher::clearPostedEvents()
{
    std::list<std::pair<AsterObject*, std::unique_ptr<AsterEvent>>> removed;
    std::lock_guard<std::mutex> lock(m_eventMutex);
    removed.splice(removed.end(), m_pendingEvents);
    removed.splice(removed.end(), m_dispatchingEvents);
    m_dispatchScheduled = false;
}
