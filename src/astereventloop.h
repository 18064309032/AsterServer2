#pragma once

#include <atomic>
#include <filesystem>
#include <memory>
#include <mutex>

#include <json/value.h>

#include "astereventdispatcher.h"

class AsterEvent;
class AsterObject;

namespace trantor
{
class EventLoop;
}

/**
 * @brief 持有内部事件派发器并控制 Drogon 主循环的运行和退出，不负责业务停止协调。
 * 每个进程只使用一个实例，在主循环所属线程创建、运行和销毁，不支持嵌套或重复运行。
 */
class AsterEventLoop
{
public:
    /**
     * @brief 状态仅用于循环内部判断，应用启停事件由 AsterAppLifecycle 直接广播。
     */
    enum class State
    {
        Created, ///< 已创建，尚未调用 exec()，不发送阶段通知。
        Starting, ///< 正在初始化，底层资源就绪后由生命周期对象启动业务。
        Started, ///< 已启动，仅用于内部判断和队列派发。
        Stopping, ///< 正在退出，生命周期对象在数据库资源释放前通知业务停止。
        Stopped ///< 已停止，仅用于内部判断。
    };

    /**
     * @brief 创建内部事件派发器并借用 Drogon 主循环，不启动主循环。
     */
    AsterEventLoop();

    /**
     * @brief 主循环返回且外部调用停止后销毁，不释放 Drogon 持有的底层主循环。
     */
    ~AsterEventLoop();

public:
    /**
     * @brief 在所属线程且调用 exec() 前加载底层运行配置，加载异常直接向调用方传播。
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
     * @brief 在所属线程登记生命周期对象，更新内部 Started 状态并排队派发启动前事件，然后运行 Drogon。
     * 已接受退出请求时保留 Stopping 状态，返回或异常退出时更新为 Stopped。
     *
     * @return 首次有效退出请求指定的退出码，未指定时为 EXIT_SUCCESS，重复运行返回 EXIT_FAILURE。
     * @throws std::logic_error 调用方不在主循环所属线程。
     */
    int exec();

    /**
     * @brief 请求正常退出，等价于 exit(0)，可跨线程调用。
     */
    void quit();

    /**
     * @brief 启动或运行期间请求退出，保留首次有效退出请求；尚未启动、已经停止及重复请求不生效。
     * 本接口只排队请求 Drogon 退出，生命周期通知由 AsterAppLifecycle 发送，不等待业务异步停止。
     *
     * @param code 返回给 exec 调用者的退出码。
     */
    void exit(int code = 0);

    /**
     * @brief 读取首次有效退出请求保存的退出码，可跨线程读取。
     *
     * @return 已保存的退出码，尚未请求退出时为 EXIT_SUCCESS。
     */
    int exitCode() const;

    /**
     * @brief 查询循环是否已进入运行阶段且尚未返回，可跨线程调用。
     *
     * @return Started 或 Stopping 时返回真，Starting 时返回假。
     */
    bool isRunning() const noexcept;

    /**
     * @brief 读取主循环生命周期状态，可跨线程调用。
     *
     * @return 调用时的状态快照。
     */
    State state() const noexcept;

    /**
     * @brief 由内部派发器接管事件并排队，循环启动后派发。
     *
     * @param receiver 借用的接收对象，空指针表示广播，销毁前须停止外部投递。
     * @param event 转移所有权的非空事件，调用方已完成有效性和对象归属检查。
     *
     * @return 入队成功返回真，循环正在停止或已经停止时返回假。
     */
    bool postEvent(AsterObject* receiver, std::unique_ptr<AsterEvent> event);

    /**
     * @brief 在所属线程移除指定对象尚未派发的事件。
     *
     * @param receiver 要清理的非空接收对象。
     */
    void removePostedEvents(AsterObject* receiver);

    /**
     * @brief 在所属线程且外部投递停止后清理队列，供事件引擎解除线程关联前收尾。
     */
    void clearPostedEvents();

private:
    AsterEventLoop(const AsterEventLoop&) = delete;
    AsterEventLoop& operator=(const AsterEventLoop&) = delete;
    AsterEventLoop(AsterEventLoop&&) = delete;
    AsterEventLoop& operator=(AsterEventLoop&&) = delete;

private:
    AsterEventDispatcher m_dispatcher; ///< 本循环持有的内部事件派发器。
    mutable std::mutex m_exitMutex; ///< 同步退出请求与主循环返回时的收尾。
    int m_exitCode; ///< 首次有效退出请求指定的退出码。
    trantor::EventLoop* m_loop; ///< 借用的 Drogon 主循环，用于线程判断和排队退出。
    std::atomic<State> m_state; ///< 主循环生命周期状态，允许跨线程读取。
};
