#pragma once

#include <chrono>
#include <cstdint>
#include <string>
#include <vector>

class AsterChildEvent;
class AsterEvent;
class AsterEventEngine;
class AsterThreadData;
class AsterTimerEvent;

/**
 * @brief 对象基类。父对象拥有子对象，事件过滤器之间仅相互借用。
 */
class AsterObject
{
public:
    /**
     * @brief 关联创建线程的上下文，并加入指定父对象的子对象列表。
     *
     * @param parent 父对象，空指针表示独立对象。
     */
    explicit AsterObject(AsterObject* parent = nullptr);

    /**
     * @brief 解除过滤关系，脱离父对象并销毁仍由本对象持有的子对象。
     */
    virtual ~AsterObject();

public:
    /**
     * @brief 获取对象构造时关联的线程上下文。
     *
     * @return 借用的上下文指针，所属线程退出后失效。
     */
    AsterThreadData* threadData() const noexcept;

    /**
     * @brief 从对象所属线程的上下文获取当前关联的事件引擎。
     *
     * @return 借用的事件引擎指针，尚未关联或已解除关联时返回空指针。
     */
    AsterEventEngine* eventEngine() const noexcept;

    /**
     * @brief 投递延迟销毁事件，由所属线程在处理该事件时销毁当前对象。
     * @note 仅用于允许直接 delete 的堆对象。投递后不得继续依赖对象存活。
     *
     * @throws std::logic_error 未关联事件引擎或引擎不接受投递。
     */
    void deleteLater();

    /**
     * @brief 在对象所属线程启动周期定时器，到期时发送定时器事件。
     *
     * @param interval 大于零的触发间隔。
     *
     * @return 定时器编号，间隔无效或启动失败时返回 trantor::InvalidTimerId。
     * @throws std::logic_error 调用线程不符或未关联事件引擎。
     */
    std::uint64_t startTimer(std::chrono::milliseconds interval);

    /**
     * @brief 在对象所属线程停止本对象的定时器，忽略不属于本对象的编号。
     *
     * @param timerId 启动定时器时返回的编号。
     * @throws std::logic_error 调用线程不符或未关联事件引擎。
     */
    void killTimer(std::uint64_t timerId);

    /**
     * @brief 读取对象名称。
     *
     * @return 对象持有的名称，默认为空。
     */
    const std::string& objectName() const noexcept;

    /**
     * @brief 复制并保存对象名称。
     *
     * @param name 新名称，允许为空。
     */
    void setObjectName(const std::string& name);

    /**
     * @brief 读取当前父对象。
     *
     * @return 借用的父对象指针，独立对象返回空指针。
     */
    AsterObject* parent() const noexcept;

    /**
     * @brief 转移所有权。已关联事件引擎时，依次同步通知旧父对象和新父对象。
     *
     * @param parent 新父对象，传入空指针后由调用方负责对象的生命周期。
     * @throws std::invalid_argument 新的父子关系会形成环。
     * @throws std::logic_error 调用线程与父子对象所属线程不一致。
     */
    void setParent(AsterObject* parent);

    /**
     * @brief 读取直接子对象。
     *
     * @return 按加入顺序排列的只读列表，父子关系变化时同步更新。
     */
    const std::vector<AsterObject*>& children() const noexcept;

    /**
     * @brief 安装同线程过滤器，最后安装或重新安装的过滤器优先执行。
     *
     * @param filter 借用的非空过滤器对象，调用方须保证其有效。
     * @throws std::logic_error 安装操作或过滤器与被观察对象不在同一线程。
     */
    void installEventFilter(AsterObject* filter);

    /**
     * @brief 解除过滤关系，不销毁过滤器。
     *
     * @param filter 要移除的过滤器，未安装时无需处理。
     */
    void removeEventFilter(AsterObject* filter) noexcept;

    /**
     * @brief 由事件引擎在所属线程按安装顺序逆序检查过滤器。
     *
     * @param event 本次通知借用的事件。
     *
     * @return 任一过滤器拦截时立即返回真，否则返回假。
     */
    bool filterEvent(AsterEvent* event);

public:
    /**
     * @brief 分发定时器和子对象事件，处理延迟销毁，其余有效事件交给 customEvent()。
     * @note DeferredDelete 会立即销毁接收者，仅可用于允许直接 delete 的堆对象。
     *
     * @param event 当前调用期间借用的事件。
     * @return 空事件类型 None 返回假，完成分发或销毁后返回真。
     */
    virtual bool event(AsterEvent* event);

    /**
     * @brief 在被观察对象处理事件之前决定是否拦截事件。
     *
     * @param watched 被观察对象。
     * @param event 当前调用期间借用的事件。
     * @return 拦截时返回真，默认返回假。若销毁了被观察对象，必须立即返回真。
     */
    virtual bool eventFilter(AsterObject* watched, AsterEvent* event);

protected:
    /**
     * @brief 接收定时器事件，默认不处理。
     *
     * @param event 当前调用期间借用的定时器事件。
     */
    virtual void timerEvent(AsterTimerEvent* event);

    /**
     * @brief 接收子对象变化通知，默认不处理。
     * @note 子对象可能正在构造或析构。回调期间不得销毁该子对象或抛出异常。
     *
     * @param event 当前调用期间借用的子对象事件。
     */
    virtual void childEvent(AsterChildEvent* event);

    /**
     * @brief 接收自定义事件，默认不处理。
     *
     * @param event 当前调用期间借用的自定义事件。
     */
    virtual void customEvent(AsterEvent* event);

private:
    AsterObject(const AsterObject&) = delete;
    AsterObject& operator=(const AsterObject&) = delete;
    AsterObject(AsterObject&&) = delete;
    AsterObject& operator=(AsterObject&&) = delete;

private:
    AsterThreadData* m_threadData; ///< 借用的创建线程上下文。
    std::string m_objectName; ///< 对象名称。
    AsterObject* m_parent; ///< 拥有当前对象的父对象。
    std::vector<AsterObject*> m_children; ///< 当前对象拥有的直接子对象。
    std::vector<AsterObject*> m_eventFilters; ///< 安装在当前对象上的过滤器。
    std::vector<AsterObject*> m_watchedObjects; ///< 使用当前对象作为过滤器的对象。
};
