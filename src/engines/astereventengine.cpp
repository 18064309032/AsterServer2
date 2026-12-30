#include <algorithm>
#include <cstdlib>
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
    : m_exitCode(EXIT_SUCCESS),
      m_threadData(AsterThreadData::current()),
      m_loop(drogon::app().getLoop()),
      m_state(AsterEventEngine::State::Created)
{
    if (m_threadData->eventEngine())
    {
        throw std::logic_error("当前线程已关联事件引擎");
    }
    m_threadData->setEventEngine(this);
}

AsterEventEngine::~AsterEventEngine()
{
    while (!m_timers.empty())
    {
        const std::uint64_t timerId = *m_timers.back().second;
        m_timers.pop_back();
        m_loop->invalidateTimer(timerId);
    }
    if (m_threadData->eventEngine() == this)
    {
        m_threadData->setEventEngine(nullptr);
    }
}

int AsterEventEngine::exec()
{
    if (!m_threadData->isCurrentThread())
    {
        throw std::logic_error("请在事件引擎所属线程启动事件循环");
    }
    if (m_state.load() != AsterEventEngine::State::Created)
    {
        return EXIT_FAILURE;
    }

    m_state = AsterEventEngine::State::Starting;
    // 仅允许 Starting 转为 Running，保留启动期间已收到的退出请求。
    using Transition = bool (std::atomic<State>::*)(State&, State, std::memory_order) noexcept;
    drogon::app().registerBeginningAdvice(std::bind_front(
        static_cast<Transition>(&std::atomic<State>::compare_exchange_strong),
        &m_state, State::Starting, State::Running, std::memory_order_seq_cst));
    drogon::app().setTermSignalHandler(std::bind_front(&AsterEventEngine::quit, this));
    drogon::app().setIntSignalHandler(std::bind_front(&AsterEventEngine::quit, this));
    drogon::app().run();
    {
        std::lock_guard<std::mutex> lock(m_exitMutex);
        m_state = AsterEventEngine::State::Stopped;
    }
    // 框架的信号处理器比引擎存活更久，解除对当前实例的借用。
    const std::function<void()> quitLoop = std::bind_front(&drogon::HttpAppFramework::quit, &drogon::app());
    drogon::app().setTermSignalHandler(quitLoop);
    drogon::app().setIntSignalHandler(quitLoop);
    return m_exitCode;
}

void AsterEventEngine::quit()
{
    exit(EXIT_SUCCESS);
}

void AsterEventEngine::exit(int code)
{
    std::lock_guard<std::mutex> lock(m_exitMutex);
    const State current = state();
    if (current != State::Starting && current != State::Running)
    {
        return;
    }
    m_loop->queueInLoop(std::bind_front(&drogon::HttpAppFramework::quit, &drogon::app()));
    m_exitCode = code;
    m_state = State::Stopping;
}

bool AsterEventEngine::isRunning() const noexcept
{
    const AsterEventEngine::State current = state();
    return current == AsterEventEngine::State::Running || current == AsterEventEngine::State::Stopping;
}

AsterEventEngine::State AsterEventEngine::state() const noexcept
{
    return m_state.load();
}

bool AsterEventEngine::sendEvent(AsterObject* receiver, AsterEvent* event)
{
    if (!receiver || !event)
    {
        throw std::invalid_argument("同步发送需要有效的接收对象和事件");
    }
    if (!m_threadData->isCurrentThread() || receiver->threadData() != m_threadData)
    {
        throw std::logic_error("同步发送要求调用方、接收对象和事件引擎属于同一线程");
    }
    if (receiver->eventEngine() != this)
    {
        throw std::logic_error("接收对象未关联当前事件引擎");
    }
    return notify(receiver, event);
}

void AsterEventEngine::addBroadcastReceiver(AsterObject* receiver)
{
    if (!receiver)
    {
        throw std::invalid_argument("广播接收对象不能为空");
    }
    if (!m_threadData->isCurrentThread() || receiver->threadData() != m_threadData || receiver->eventEngine() != this)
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
    if (!m_threadData->isCurrentThread())
    {
        throw std::logic_error("请在事件引擎所属线程移除广播接收对象");
    }
    std::erase(m_broadcastReceivers, receiver);
}

void AsterEventEngine::broadcastEvent(AsterEvent* event)
{
    if (!m_threadData->isCurrentThread())
    {
        throw std::logic_error("请在事件引擎所属线程广播事件");
    }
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
    if (receiver->threadData() != m_threadData || receiver->eventEngine() != this)
    {
        throw std::logic_error("接收对象不属于当前事件引擎");
    }
    std::lock_guard<std::mutex> lock(m_postedEventsMutex);
    if (state() != AsterEventEngine::State::Running)
    {
        return false;
    }
    m_postedEvents.emplace_back(receiver, std::move(event));
    if (m_postedEvents.size() == 1)
    {
        m_loop->queueInLoop(std::bind_front(&AsterEventEngine::sendPostedEvents, this));
    }
    return true;
}

void AsterEventEngine::sendPostedEvents()
{
    if (!m_threadData->isCurrentThread())
    {
        throw std::logic_error("请在事件引擎所属线程派发已投递事件");
    }
    {
        std::lock_guard<std::mutex> lock(m_postedEventsMutex);
        m_dispatchingEvents.splice(m_dispatchingEvents.end(), m_postedEvents);
    }
    while (!m_dispatchingEvents.empty())
    {
        // 回调可能销毁接收对象，先移出当前事件，避免清理时提前释放。
        const std::pair<AsterObject*, std::unique_ptr<AsterEvent>> entry = std::move(m_dispatchingEvents.front());
        m_dispatchingEvents.pop_front();
        sendEvent(entry.first, entry.second.get());
    }
}

void AsterEventEngine::removePostedEvents(AsterObject* receiver)
{
    if (!receiver)
    {
        throw std::invalid_argument("移除待派发事件需要有效的接收对象");
    }
    if (!m_threadData->isCurrentThread())
    {
        throw std::logic_error("请在事件引擎所属线程移除待派发事件");
    }

    // 先摘下匹配的节点，解锁后再销毁事件。
    decltype(m_postedEvents) removed;
    std::lock_guard<std::mutex> lock(m_postedEventsMutex);
    for (decltype(m_postedEvents)* events : {&m_postedEvents, &m_dispatchingEvents})
    {
        decltype(m_postedEvents)::iterator it = events->begin();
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

std::uint64_t AsterEventEngine::registerTimer(std::chrono::milliseconds interval, AsterObject* receiver)
{
    if (!receiver)
    {
        throw std::invalid_argument("定时器接收对象不能为空");
    }
    if (!m_threadData->isCurrentThread() || receiver->threadData() != m_threadData || receiver->eventEngine() != this)
    {
        throw std::logic_error("定时器接收对象和调用方必须属于当前事件引擎所在的线程");
    }
    if (interval.count() <= 0)
    {
        return trantor::InvalidTimerId;
    }

    m_timers.reserve(m_timers.size() + 1);
    const std::shared_ptr<std::uint64_t> timerId = std::make_shared<std::uint64_t>();
    const std::weak_ptr<std::uint64_t> weakId(timerId);
    *timerId = m_loop->runEvery(interval, std::bind_front(&AsterEventEngine::dispatchTimerEvent, receiver, weakId));
    if (*timerId != trantor::InvalidTimerId)
    {
        m_timers.emplace_back(receiver, timerId);
    }
    return *timerId;
}

void AsterEventEngine::unregisterTimer(std::uint64_t timerId, AsterObject* receiver)
{
    if (!m_threadData->isCurrentThread())
    {
        throw std::logic_error("请在事件引擎所属线程注销定时器");
    }
    for (decltype(m_timers)::iterator it = m_timers.begin(); it != m_timers.end(); ++it)
    {
        if (*it->second == timerId && (!receiver || it->first == receiver))
        {
            m_timers.erase(it);
            m_loop->invalidateTimer(timerId);
            return;
        }
    }
}

void AsterEventEngine::unregisterTimers(AsterObject* receiver)
{
    if (!m_threadData->isCurrentThread())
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
        m_loop->invalidateTimer(timerId);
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

bool AsterEventEngine::notify(AsterObject* receiver, AsterEvent* event)
{
    if (receiver->filterEvent(event))
    {
        return true;
    }
    return receiver->event(event);
}
