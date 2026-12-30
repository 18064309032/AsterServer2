#include <algorithm>
#include <memory>
#include <ranges>
#include <stdexcept>

#include "asterchildevent.h"
#include "asterevent.h"
#include "astereventengine.h"
#include "asterthreaddata.h"
#include "astertimerevent.h"
#include "astertypedef.h"

#include "asterobject.h"

AsterObject::AsterObject(AsterObject* parent)
    : m_threadData(AsterThreadData::current()),
      m_objectName(),
      m_parent(nullptr),
      m_children(),
      m_eventFilters(),
      m_watchedObjects()
{
    try
    {
        setParent(parent);
    }
    catch (...)
    {
        // 构造期间通知失败时，析构函数不会执行。
        if (AsterEventEngine* engine = eventEngine())
        {
            engine->unregisterTimers(this);
            engine->removePostedEvents(this);
        }
        if (m_parent)
        {
            std::erase(m_parent->m_children, this);
        }
        throw;
    }
}

AsterObject::~AsterObject()
{
    if (AsterEventEngine* engine = eventEngine())
    {
        engine->unregisterTimers(this);
        engine->removePostedEvents(this);
    }
    while (!m_watchedObjects.empty())
    {
        m_watchedObjects.back()->removeEventFilter(this);
    }
    while (!m_eventFilters.empty())
    {
        removeEventFilter(m_eventFilters.back());
    }
    setParent(nullptr);
    while (!m_children.empty())
    {
        AsterObject* child = m_children.back();
        m_children.pop_back();
        child->m_parent = nullptr;
        delete child;
    }
}

AsterThreadData* AsterObject::threadData() const noexcept
{
    return m_threadData;
}

AsterEventEngine* AsterObject::eventEngine() const noexcept
{
    return m_threadData->eventEngine();
}

void AsterObject::deleteLater()
{
    AsterEventEngine* engine = eventEngine();
    if (!engine || !engine->postEvent(this, std::make_unique<AsterEvent>(Aster::EventType::DeferredDelete)))
    {
        throw std::logic_error("延迟销毁需要已关联且正在接受投递的事件引擎");
    }
}

std::uint64_t AsterObject::startTimer(std::chrono::milliseconds interval)
{
    if (!m_threadData->isCurrentThread() || !eventEngine())
    {
        throw std::logic_error("启动定时器需要在已关联事件引擎的对象所属线程执行");
    }
    return eventEngine()->registerTimer(interval, this);
}

void AsterObject::killTimer(std::uint64_t timerId)
{
    if (!m_threadData->isCurrentThread() || !eventEngine())
    {
        throw std::logic_error("停止定时器需要在已关联事件引擎的对象所属线程执行");
    }
    eventEngine()->unregisterTimer(timerId, this);
}

const std::string& AsterObject::objectName() const noexcept
{
    return m_objectName;
}

void AsterObject::setObjectName(const std::string& name)
{
    m_objectName = name;
}

AsterObject* AsterObject::parent() const noexcept
{
    return m_parent;
}

void AsterObject::setParent(AsterObject* parent)
{
    if (parent == m_parent)
    {
        return;
    }
    if (!m_threadData->isCurrentThread() || (parent && parent->threadData() != m_threadData))
    {
        throw std::logic_error("父子关系必须在父子对象共同所属的线程修改");
    }
    for (AsterObject* ancestor = parent; ancestor; ancestor = ancestor->m_parent)
    {
        if (ancestor == this)
        {
            throw std::invalid_argument("不能将对象自身或其后代设为父对象");
        }
    }
    if (parent)
    {
        parent->m_children.push_back(this);
    }
    AsterObject* previousParent = m_parent;
    if (previousParent)
    {
        std::erase(previousParent->m_children, this);
    }
    m_parent = parent;

    AsterEventEngine* engine = eventEngine();
    if (!engine)
    {
        return;
    }
    if (previousParent)
    {
        AsterChildEvent removed(Aster::EventType::ChildRemoved, this);
        engine->sendEvent(previousParent, &removed);
    }
    // 旧父对象的同步回调可能再次改变父子关系。
    if (parent && m_parent == parent)
    {
        AsterChildEvent added(Aster::EventType::ChildAdded, this);
        engine->sendEvent(parent, &added);
    }
}

const std::vector<AsterObject*>& AsterObject::children() const noexcept
{
    return m_children;
}

void AsterObject::installEventFilter(AsterObject* filter)
{
    if (!filter)
    {
        return;
    }
    if (!m_threadData->isCurrentThread() || filter->threadData() != m_threadData)
    {
        throw std::logic_error("事件过滤器必须在被观察对象所属线程创建并安装");
    }
    const std::vector<AsterObject*>::iterator it = std::find(m_eventFilters.begin(), m_eventFilters.end(), filter);
    if (it != m_eventFilters.end())
    {
        std::rotate(it, it + 1, m_eventFilters.end());
        return;
    }
    m_eventFilters.reserve(m_eventFilters.size() + 1);
    filter->m_watchedObjects.push_back(this);
    m_eventFilters.push_back(filter);
}

void AsterObject::removeEventFilter(AsterObject* filter) noexcept
{
    if (std::erase(m_eventFilters, filter) != 0)
    {
        std::erase(filter->m_watchedObjects, this);
    }
}

bool AsterObject::filterEvent(AsterEvent* event)
{
    // 回调可能增删过滤器，按本次快照遍历并跳过已移除的对象。
    const std::vector<AsterObject*> filters = m_eventFilters;
    for (AsterObject* filter : std::views::reverse(filters))
    {
        if (std::ranges::find(m_eventFilters, filter) == m_eventFilters.end())
        {
            continue;
        }
        if (filter->eventFilter(this, event))
        {
            return true;
        }
    }
    return false;
}

bool AsterObject::event(AsterEvent* event)
{
    switch (event->type())
    {
    case Aster::EventType::None:
        return false;
    case Aster::EventType::Timer:
        timerEvent(&dynamic_cast<AsterTimerEvent&>(*event));
        return true;
    case Aster::EventType::ChildAdded:
    case Aster::EventType::ChildRemoved:
        childEvent(&dynamic_cast<AsterChildEvent&>(*event));
        return true;
    case Aster::EventType::DeferredDelete:
        delete this;
        return true;
    default:
        customEvent(event);
        return true;
    }
}

bool AsterObject::eventFilter(AsterObject*, AsterEvent*)
{
    return false;
}

void AsterObject::timerEvent(AsterTimerEvent*)
{
}

void AsterObject::childEvent(AsterChildEvent*)
{
}

void AsterObject::customEvent(AsterEvent*)
{
}
