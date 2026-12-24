#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>
#include <thread>

#include "asterapplication.h"

/**
 * @brief 在真实主循环中检查任务顺序和定时调度。
 */
class ApplicationProbe
{
public:
    /**
     * @brief 初始化测试记录。
     */
    ApplicationProbe()
        : m_timer(0)
        , m_count(0)
        , m_trace()
    {
    }

public:
    /**
     * @brief 收到启动事件后进入相应的测试流程。
     *
     * @param quit 是否直接请求正常退出。
     */
    void onStart(int quit)
    {
        if (quit != 0)
        {
            asterApp.quit();
            return;
        }
        begin();
    }

    /**
     * @brief 从主循环投递，验证同线程任务也异步执行。
     */
    void begin()
    {
        if (!asterApp.isCurrentThread() || !asterApp.isRunning() || !asterApp.loadConfig("unused.json"))
        {
            asterApp.exit(2);
            return;
        }
        try
        {
            asterApp.setThreadCount(2);
            asterApp.exit(3);
            return;
        }
        catch (const std::logic_error&)
        {
            m_trace += "A";
        }

        std::thread worker(&ApplicationProbe::produce, this);
        worker.join();
        asterApp.post(AsterEvent::MdForQuoteReceived, std::string("C"));
        if (m_trace != "A")
        {
            asterApp.exit(4);
        }
    }

    /**
     * @brief 后台线程投递后修改原字符串。
     */
    void produce()
    {
        std::string message = asterApp.isCurrentThread() ? "!" : "B";
        asterApp.post(AsterEvent::MdForQuoteReceived, message);
        message.clear();
    }

    /**
     * @brief 检查参数副本和主线程归属。
     *
     * @param message 入队时保存的消息。
     */
    void receive(const std::string& message)
    {
        m_trace += asterApp.isCurrentThread() ? message : "!";
        if (message == "C")
        {
            m_timer = asterApp.runEvery(std::chrono::milliseconds(5), this, &ApplicationProbe::repeat);
        }
    }

    /**
     * @brief 在第二次触发时取消周期任务并安排一次性检查。
     */
    void repeat()
    {
        ++m_count;
        if (m_count == 2)
        {
            asterApp.cancelTimer(m_timer);
            asterApp.runAfter(std::chrono::milliseconds(25), this, &ApplicationProbe::finish, 7);
        }
    }

    /**
     * @brief 从工作线程请求退出并验证首个退出码优先。
     *
     * @param code 预期退出码。
     */
    void finish(int code) const
    {
        if (m_trace != "ABC" || m_count != 2 || !asterApp.isCurrentThread())
        {
            asterApp.exit(5);
            return;
        }
        std::thread worker(&AsterApplication::exit, &asterApp, code);
        worker.join();
        asterApp.quit();
    }

private:
    std::uint64_t m_timer; ///< 周期定时器编号。
    int m_count; ///< 周期任务执行次数。
    std::string m_trace; ///< 主循环收取的消息。
};

/**
 * @brief 每个测试进程独立启动主循环。
 *
 * @param argc 参数个数。
 * @param argv 指定 quit 时测试正常退出。
 *
 * @return 成功返回零。
 */
int main(int argc, char** argv)
{
    try
    {
        AsterApplication::instance();
        return 4;
    }
    catch (const std::logic_error&)
    {
        // 首次访问不得隐式创建应用。
    }

    ApplicationProbe probe;
    {
        AsterApplication previous(argc, argv);
        if (!previous.subscribe(AsterEvent::MdForQuoteReceived, &probe, &ApplicationProbe::receive))
        {
            return 8;
        }
        previous.post(AsterEvent::MdForQuoteReceived, std::string("旧事件"));
        previous.runAfter(std::chrono::milliseconds(1), &probe, &ApplicationProbe::receive, std::string("旧定时器"));
    }

    AsterApplication app(argc, argv);
    if (&asterApp != &app || app.arguments().size() != static_cast<std::size_t>(argc))
    {
        return 5;
    }
    for (int index = 0; index < argc; ++index)
    {
        if (app.arguments().at(static_cast<std::size_t>(index)) != argv[index])
        {
            return 6;
        }
    }
    try
    {
        AsterApplication duplicate(argc, argv);
        return 7;
    }
    catch (const std::logic_error&)
    {
        // 拒绝第二个实例，原实例必须仍然可用。
    }

    const bool normal = app.arguments().size() > 1 && app.arguments().at(1) == "quit";
    if (&asterApp != &app || !asterApp.isCurrentThread() || asterApp.isRunning() ||
        !asterApp.loadConfig("") || asterApp.setThreadCount(1).threadCount() != 1)
    {
        return 1;
    }

    asterApp.cancelTimer(0);
    if (asterApp.runAfter(std::chrono::milliseconds(-1), &probe, &ApplicationProbe::begin) ||
        asterApp.runEvery(std::chrono::milliseconds(0), &probe, &ApplicationProbe::begin))
    {
        return 2;
    }

    if (!app.subscribe(AsterEvent::MdDisconnected, &probe, &ApplicationProbe::onStart) ||
        !app.subscribe(AsterEvent::MdForQuoteReceived, &probe, &ApplicationProbe::receive))
    {
        return 9;
    }
    if (!normal)
    {
        app.listen("127.0.0.1", 0);
    }

    app.post(AsterEvent::MdDisconnected, static_cast<int>(normal));
    const int code = app.exec();
    app.unsubscribe(&probe);
    if (code != (normal ? EXIT_SUCCESS : 7) || asterApp.isRunning() || asterApp.exec() != EXIT_FAILURE ||
        asterApp.runAfter(std::chrono::milliseconds(1), &probe, &ApplicationProbe::begin))
    {
        std::cerr << "应用退出状态错误，退出码 " << code << '\n';
        return 3;
    }
    return 0;
}
