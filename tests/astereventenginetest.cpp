#include <chrono>
#include <cstdlib>
#include <string>
#include <thread>

#include "astereventengine.h"

/**
 * @brief 在独立进程中检查注册、调度、定时器及退出顺序。
 */
class EngineProbe
{
public:
    /**
     * @brief 主循环就绪后安排测试任务。
     *
     * @param event 启动通知。
     */
    void start(const AsterStartEvent& event)
    {
        if (!engine.isRunning() || event.source() != "AsterEventEngine" || !engine.post(&EngineProbe::send))
        {
            std::abort();
        }
        timer = engine.runEvery(std::chrono::milliseconds(5), this, &EngineProbe::timeout);
    }

    /**
     * @brief 从工作线程按类型投递字符串副本。
     */
    void send()
    {
        std::thread worker(&EngineProbe::postMessage, this);
        worker.join();
        if (received)
        {
            std::abort();
        }
    }

    /**
     * @brief 修改投递后的源数据。
     */
    void postMessage()
    {
        std::string message("snapshot");
        if (!engine.post(&EngineProbe::receive, message))
        {
            std::abort();
        }
        message.clear();
    }

    /**
     * @brief 检查回调执行线程和参数副本。
     *
     * @param message 投递时的文本。
     */
    void receive(const std::string& message)
    {
        received = message == "snapshot" && threadId == std::this_thread::get_id();
    }

    /**
     * @brief 两次触发后取消周期任务，检查一次性定时器。
     */
    void timeout()
    {
        if (++count == 2)
        {
            engine.cancelTimer(timer);
            engine.runAfter(std::chrono::milliseconds(10), this, &EngineProbe::finish);
        }
    }

    /**
     * @brief 验证工作线程发起退出，首次请求决定退出码。
     */
    void finish()
    {
        std::thread worker(&AsterEventEngine::exit, &engine, expected);
        worker.join();
        engine.exit(99);
    }

    /**
     * @brief 记录停止通知次数。
     *
     * @param event 停止事件。
     */
    void stop(const AsterStopEvent& event)
    {
        if (event.category() == AsterEvent::Category::System)
        {
            ++stops;
        }
    }

    AsterEventEngine& engine; ///< 借用测试主循环。
    std::thread::id threadId = std::this_thread::get_id(); ///< 主线程编号。
    std::uint64_t timer = 0; ///< 周期任务编号。
    int count = 0; ///< 定时器触发次数。
    int stops = 0; ///< 停止事件次数。
    int expected = 7; ///< 预期退出码。
    bool received = false; ///< 已在主线程收到参数副本。
};

/**
 * @brief 检查事件循环的正常退出和指定退出码。
 *
 * @param argc 传入额外参数时测试正常退出。
 * @param argv 主程序的启动参数。
 *
 * @return 成功返回零。
 */
int main(int argc, char* argv[])
{
    AsterEventEngine engine(argc, argv);
    EngineProbe probe{engine};
    probe.expected = argc > 1 ? 0 : 7;
    if (engine.config()["profile"].asString() != "offline")
    {
        return 4;
    }
    if (engine.post(&EngineProbe::send) || !engine.registerObject(&probe) || engine.registerObject(&probe) ||
        !engine.subscribe(&probe, &EngineProbe::start) || !engine.subscribe(&probe, &EngineProbe::stop))
    {
        return 1;
    }
    const int code = engine.exec();
    return code == probe.expected && !engine.isRunning() && probe.received && probe.count == 2 && probe.stops == 1 &&
        engine.unregisterObject(&probe) && !engine.post(&EngineProbe::send) && engine.unsubscribe(&probe) == 2 ? 0 : 2;
}
