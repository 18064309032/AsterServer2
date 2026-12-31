#include <algorithm>
#include <functional>
#include <stdexcept>
#include <utility>

#include <drogon/HttpAppFramework.h>
#include <trantor/net/EventLoop.h>

#include "asterobject.h"
#include "asterthreaddata.h"
#include "astertimerevent.h"
#include "astertypedef.h"

#include "astereventengine.h"

AsterEventEngine::AsterEventEngine()
    : AsterObject()
    , m_loop()
    , m_broadcastReceivers()
    , m_timers()
{
    if (threadData()->eventEngine())
    {
        throw std::logic_error("当前线程已关联事件引擎");
    }
    threadData()->setEventEngine(this);
}

AsterEventEngine::~AsterEventEngine()
{
    while (!m_timers.empty())
    {
        const std::uint64_t timerId = *m_timers.back().second;
        m_timers.pop_back();
        drogon::app().getLoop()->invalidateTimer(timerId);
    }
    m_loop.clearPostedEvents();
    if (threadData()->eventEngine() == this)
    {
        threadData()->setEventEngine(nullptr);
    }
}

void AsterEventEngine::loadConfigFile(const std::filesystem::path& filePath)
{
    m_loop.loadConfigFile(filePath);
}

const Json::Value& AsterEventEngine::customConfig() const
{
    return m_loop.customConfig();
}

int AsterEventEngine::exec()
{
    return m_loop.exec();
}

void AsterEventEngine::quit()
{
    m_loop.quit();
}

void AsterEventEngine::exit(int code)
{
    m_loop.exit(code);
}

int AsterEventEngine::exitCode() const
{
    return m_loop.exitCode();
}

bool AsterEventEngine::isRunning() const noexcept
{
    return m_loop.isRunning();
}

AsterEventLoop::State AsterEventEngine::state() const noexcept
{
    return m_loop.state();
}

bool AsterEventEngine::sendEvent(AsterObject* receiver, AsterEvent* event)
{
    if (!receiver || !event)
    {
        throw std::invalid_argument("同步发送需要有效的接收对象和事件");
    }
    if (!threadData()->isCurrentThread() || receiver->threadData() != threadData())
    {
        throw std::logic_error("同步发送要求调用方、接收对象和事件引擎属于同一线程");
    }
    if (receiver->eventEngine() != this)
    {
        throw std::logic_error("接收对象未关联当前事件引擎");
    }
    if (receiver->filterEvent(event))
    {
        return true;
    }
    return receiver->event(event);
}

void AsterEventEngine::addBroadcastReceiver(AsterObject* receiver)
{
    if (!receiver)
    {
        throw std::invalid_argument("广播接收对象不能为空");
    }
    if (!threadData()->isCurrentThread() || receiver->threadData() != threadData() || receiver->eventEngine() != this)
    {
        throw std::logic_error("广播接收对象和调用方必须属于当前事件引擎所在的线程");
    }
    if (std::ranges::find(m_broadcastReceivers, receiver) == m_broadcastReceivers.end())
    {
        m_broadcastReceivers.push_back(receiver);
    }
}

void AsterEventEngine::removeBroadcastReceiver(AsterObject* receiver)
{
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在事件引擎所属线程移除广播接收对象");
    }
    std::erase(m_broadcastReceivers, receiver);
}

void AsterEventEngine::broadcastEvent(AsterEvent* event)
{
    if (!event)
    {
        throw std::invalid_argument("广播事件不能为空");
    }
    switch (event->type())
    {
    case Aster::EventType::None:
    case Aster::EventType::Timer:
    case Aster::EventType::ChildAdded:
    case Aster::EventType::ChildRemoved:
    case Aster::EventType::DeferredDelete:
        throw std::invalid_argument("该事件类型不支持全局广播");
    default:
        break;
    }

    if (!threadData()->isCurrentThread())
    {
        if (!m_loop.postEvent(nullptr, std::unique_ptr<AsterEvent>(event->clone())))
        {
            throw std::logic_error("事件引擎正在停止或已经停止，无法排队广播事件");
        }
        return;
    }

    const std::vector<AsterObject*> receivers = m_broadcastReceivers;
    for (AsterObject* receiver : receivers)
    {
        if (std::ranges::find(m_broadcastReceivers, receiver) == m_broadcastReceivers.end())
        {
            continue;
        }
        const std::unique_ptr<AsterEvent> copy(event->clone());
        sendEvent(receiver, copy.get());
    }
}

bool AsterEventEngine::postEvent(AsterObject* receiver, std::unique_ptr<AsterEvent> event)
{
    if (!receiver || !event)
    {
        throw std::invalid_argument("异步投递需要有效的接收对象和事件");
    }
    if (receiver->threadData() != threadData() || receiver->eventEngine() != this)
    {
        throw std::logic_error("接收对象不属于当前事件引擎");
    }
    return m_loop.postEvent(receiver, std::move(event));
}

void AsterEventEngine::removePostedEvents(AsterObject* receiver)
{
    m_loop.removePostedEvents(receiver);
}

std::uint64_t AsterEventEngine::registerTimer(std::chrono::milliseconds interval, AsterObject* receiver)
{
    if (!receiver)
    {
        throw std::invalid_argument("定时器接收对象不能为空");
    }
    if (!threadData()->isCurrentThread() || receiver->threadData() != threadData() || receiver->eventEngine() != this)
    {
        throw std::logic_error("定时器接收对象和调用方必须属于当前事件引擎所在的线程");
    }
    if (interval.count() <= 0)
    {
        return 0;
    }

    m_timers.reserve(m_timers.size() + 1);
    const std::shared_ptr<std::uint64_t> timerId = std::make_shared<std::uint64_t>();
    *timerId = drogon::app().getLoop()->runEvery(interval, std::bind_front(&AsterEventEngine::dispatchTimerEvent, receiver, std::weak_ptr<std::uint64_t>(timerId)));
    if (*timerId != 0)
    {
        m_timers.emplace_back(receiver, timerId);
    }
    return *timerId;
}

void AsterEventEngine::unregisterTimer(std::uint64_t timerId, AsterObject* receiver)
{
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在事件引擎所属线程注销定时器");
    }
    for (decltype(m_timers)::iterator it = m_timers.begin(); it != m_timers.end(); ++it)
    {
        if (*it->second == timerId && (!receiver || it->first == receiver))
        {
            m_timers.erase(it);
            drogon::app().getLoop()->invalidateTimer(timerId);
            return;
        }
    }
}

void AsterEventEngine::unregisterTimers(AsterObject* receiver)
{
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在事件引擎所属线程注销定时器");
    }
    for (decltype(m_timers)::iterator it = m_timers.begin(); it != m_timers.end();)
    {
        if (it->first != receiver)
        {
            ++it;
            continue;
        }
        const std::uint64_t timerId = *it->second;
        it = m_timers.erase(it);
        drogon::app().getLoop()->invalidateTimer(timerId);
    }
}

void AsterEventEngine::dispatchTimerEvent(AsterObject* receiver, std::weak_ptr<std::uint64_t> timerId)
{
    // 取消调度后，主循环可能仍持有本轮已到期的回调。
    std::shared_ptr<std::uint64_t> id = timerId.lock();
    if (!id)
    {
        return;
    }
    AsterTimerEvent event(*id);
    id.reset();
    receiver->eventEngine()->sendEvent(receiver, &event);
}
