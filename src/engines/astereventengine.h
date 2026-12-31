#pragma once

#include <chrono>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <utility>
#include <vector>

#include <json/value.h>

#include "asterevent.h"
#include "astereventloop.h"
#include "asterobject.h"

/**
 * @brief 持有所属线程的事件循环，通过循环投递和清理事件，先于业务对象构造，最后销毁。
 * 同步发送借用事件，异步投递接管事件所有权。
 */
class AsterEventEngine : public AsterObject
{
public:
    /**
     * @brief 创建持有内部派发器的 Drogon 事件循环，并关联当前线程上下文。
     *
     * @throws std::logic_error 当前线程已关联其他事件引擎。
     */
    AsterEventEngine();

    /**
     * @brief 主循环返回且所有投递源停止后，在创建线程解除关联并销毁引擎。
     */
    ~AsterEventEngine() override;

public:
    /**
     * @brief 在所属线程通过事件循环加载底层运行配置，须在 exec() 前调用，加载异常向外传播。
     *
     * @param filePath 配置文件路径。
     */
    void loadConfigFile(const std::filesystem::path& filePath);

    /**
     * @brief 在所属线程读取已加载的业务配置，不复制底层 JSON。
     *
     * @return 底层持有的 custom_config 只读引用，须在下一次加载配置前完成读取或复制。
     */
    const Json::Value& customConfig() const;

    /**
     * @brief 通过持有的事件循环运行底层框架，每个进程只运行一次。
     *
     * @return 退出码，重复运行返回 EXIT_FAILURE。
     */
    int exec();

    /**
     * @brief 请求正常退出，等价于 exit(EXIT_SUCCESS)。
     */
    void quit();

    /**
     * @brief 启动或运行期间可跨线程请求退出，仅第一次有效请求决定退出码。
     *
     * @param code 返回给 exec() 调用者的退出码。
     */
    void exit(int code = 0);

    /**
     * @brief 读取事件循环保存的退出码，不另存退出状态。
     *
     * @return 首次有效退出请求的退出码，尚未请求时为 EXIT_SUCCESS。
     */
    int exitCode() const;

    /**
     * @brief 查询主循环是否已启动且尚未返回。
     *
     * @return 收尾阶段仍返回 true。
     */
    bool isRunning() const noexcept;

    /**
     * @brief 获取主循环当前的生命周期状态。
     * @return 调用时的状态快照。
     */
    AsterEventLoop::State state() const noexcept;

    /**
     * @brief 在接收对象所属线程同步发送事件，返回前完成过滤和处理。
     *
     * @param receiver 关联当前引擎的接收对象。
     * @param event 调用方持有的事件，发送期间必须有效。
     *
     * @return 事件被拦截或接收对象已处理时返回真。
     * @throws std::invalid_argument 接收对象或事件为空。
     * @throws std::logic_error 跨线程发送或接收对象不属于当前引擎。
     */
    bool sendEvent(AsterObject* receiver, AsterEvent* event);

    /**
     * @brief 在所属线程登记全局广播接收对象，重复登记无效。
     *
     * @param receiver 借用的同线程对象，销毁前必须移出广播名单。
     * @throws std::invalid_argument 接收对象为空。
     * @throws std::logic_error 调用线程不符或接收对象不属于当前引擎。
     */
    void addBroadcastReceiver(AsterObject* receiver);

    /**
     * @brief 在所属线程移除广播接收对象，立即影响尚未发送的广播。
     *
     * @param receiver 要移除的对象，未登记时无需处理。
     * @throws std::logic_error 调用方不在引擎所属线程。
     */
    void removeBroadcastReceiver(AsterObject* receiver);

    /**
     * @brief 所属线程同步广播，其他线程复制事件排队后在所属线程广播。
     *
     * @param event 仅在调用期间借用的原始事件；跨线程排队保留副本，派发时按广播名单生成接收副本。
     * @throws std::invalid_argument 事件为空、类型为 None 或仅适用于指定对象。
     * @throws std::logic_error 跨线程广播时事件引擎正在停止或已经停止。
     */
    void broadcastEvent(AsterEvent* event);

    /**
     * @brief 从任意线程异步投递事件，由主循环按入队顺序派发，Created 和 Starting 时只入队，Started 后派发。
     *
     * @param receiver 借用的接收对象，开始析构前须停止向它投递。
     * @param event 转移所有权的事件，投递失败时也会释放。
     *
     * @return 成功入队返回真，循环处于 Stopping 或 Stopped 时返回假。
     * @throws std::invalid_argument 接收对象或事件为空。
     * @throws std::logic_error 接收对象不属于当前引擎。
     */
    bool postEvent(AsterObject* receiver, std::unique_ptr<AsterEvent> event);

    /**
     * @brief 在所属线程移除发给指定对象的所有待派发事件，不中断正在处理的事件。
     *
     * @param receiver 要清理的接收对象。
     * @throws std::invalid_argument 接收对象为空。
     * @throws std::logic_error 调用方不在引擎所属线程。
     */
    void removePostedEvents(AsterObject* receiver);

    /**
     * @brief 在所属线程登记周期定时器，到期时向接收对象同步发送定时器事件。
     *
     * @param interval 大于零的触发间隔。
     * @param receiver 借用的同线程接收对象。
     *
     * @return 定时器编号，间隔无效或调度失败时返回 0。
     * @throws std::invalid_argument 接收对象为空。
     * @throws std::logic_error 调用线程不符或接收对象不属于当前引擎。
     */
    std::uint64_t registerTimer(std::chrono::milliseconds interval, AsterObject* receiver);

    /**
     * @brief 在所属线程注销定时器，忽略未登记或接收对象不匹配的编号。
     *
     * @param timerId 登记时返回的编号。
     * @param receiver 指定时仅注销该对象的定时器，省略时仅按编号注销。
     * @throws std::logic_error 调用方不在引擎所属线程。
     */
    void unregisterTimer(std::uint64_t timerId, AsterObject* receiver = nullptr);

    /**
     * @brief 在所属线程注销指定对象的全部定时器。
     *
     * @param receiver 要清理的接收对象。
     * @throws std::logic_error 调用方不在引擎所属线程。
     */
    void unregisterTimers(AsterObject* receiver);

private:
    /**
     * @brief 定时器仍有效时发送到期事件。
     *
     * @param receiver 登记时借用的接收对象。
     * @param timerId 注销后失效的编号弱引用。
     */
    static void dispatchTimerEvent(AsterObject* receiver, std::weak_ptr<std::uint64_t> timerId);

private:
    AsterEventEngine(const AsterEventEngine&) = delete;
    AsterEventEngine& operator=(const AsterEventEngine&) = delete;
    AsterEventEngine(AsterEventEngine&&) = delete;
    AsterEventEngine& operator=(AsterEventEngine&&) = delete;

private:
    AsterEventLoop m_loop; ///< 本引擎持有的事件循环，统一管理循环状态和退出码。
    std::vector<AsterObject*> m_broadcastReceivers; ///< 按登记顺序借用的广播接收对象，仅所属线程访问。
    std::vector<std::pair<AsterObject*, std::shared_ptr<std::uint64_t>>> m_timers; ///< 借用接收对象，持有活动定时器编号。
};
