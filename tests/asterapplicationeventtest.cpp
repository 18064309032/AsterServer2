#include <iostream>
#include <stdexcept>
#include <string>
#include <thread>

#include "asterapplication.h"

enum class TestStep
{
    Exercise,
    Verify,
    Finish
};

/**
 * @brief 验证多个接收者共享事件，订阅操作只在主线程执行。
 */
class EventReceiver final
{
public:
    /**
     * @brief 清空所有通知记录。
     */
    EventReceiver()
        : m_text()
        , m_total(0)
        , m_notified(false)
        , m_rejected(false)
        , m_peer(nullptr)
    {
    }

public:
    /**
     * @brief 记录主线程收到的消息。
     *
     * @param text 投递时保存的消息。
     */
    void onText(const std::string& text)
    {
        m_text += asterApp.isCurrentThread() ? text : "!";
    }

    /**
     * @brief 验证同一类型的第二个方法不会覆盖原订阅。
     *
     * @param text 意外收到的消息。
     */
    void onDuplicate(const std::string& text)
    {
        m_text += "重复" + text;
    }

    /**
     * @brief 记录整数并在回调中退订自身。
     *
     * @param value 投递值。
     */
    void onNumber(const int& value)
    {
        m_total += value;
        asterApp.unsubscribe<int>(this);
    }

    /**
     * @brief 在同轮派发中取消另一个接收者。
     *
     * @param value 本轮计数。
     */
    void onCancelPeer(const unsigned int& value)
    {
        m_total += static_cast<int>(value);
        asterApp.unsubscribe<unsigned int>(m_peer);
    }

    /**
     * @brief 记录回调后抛出异常，检验另一个接收者仍可执行。
     *
     * @param value 测试事件。
     */
    void onFailure(const bool& value)
    {
        m_notified = value;
        asterApp.unsubscribe<bool>(this);
        throw std::runtime_error("测试事件回调异常隔离");
    }

    /**
     * @brief 指定同轮需要取消的另一个接收者。
     *
     * @param peer 测试期间有效的接收者。
     */
    void setPeer(EventReceiver* peer)
    {
        m_peer = peer;
    }

    /**
     * @brief 在工作线程尝试退订并检验参数复制。
     */
    void produce()
    {
        try
        {
            asterApp.unsubscribe(this);
        }
        catch (const std::logic_error&)
        {
            m_rejected = true;
        }
        std::string text("B");
        asterApp.post(text);
        text.clear();
    }

    /**
     * @brief 由持续订阅的第二个接收者推进测试，首个对象可安全取消全部订阅。
     *
     * @param step 当前检查阶段。
     */
    void onStep(const TestStep& step)
    {
        switch (step)
        {
        case TestStep::Exercise:
            m_peer->exercise();
            break;
        case TestStep::Verify:
            m_peer->verify();
            break;
        case TestStep::Finish:
            m_peer->finish();
            break;
        }
    }

    /**
     * @brief 在主线程执行投递和重新订阅。
     */
    void exercise()
    {
        asterApp.post(std::string("A"));
        if (!asterApp.unsubscribe<std::string>(this) || asterApp.unsubscribe<std::string>(this) ||
            !asterApp.subscribe(this, &EventReceiver::onText))
        {
            asterApp.exit(11);
            return;
        }

        std::thread worker(&EventReceiver::produce, this);
        worker.join();
        asterApp.post(2);
        asterApp.post(3);
        asterApp.post(10U);
        asterApp.post(true);
        if (!m_text.empty() || m_total != 0)
        {
            asterApp.exit(12);
            return;
        }
        asterApp.post(TestStep::Verify);
    }

    /**
     * @brief 确认旧消息未发给重新注册的对象，且退订不依赖回调顺序。
     */
    void verify()
    {
        if (!m_rejected || !m_notified || !m_peer->m_notified || m_text != "B" || m_peer->m_text != "AB" ||
            m_total + m_peer->m_total != 14 || (m_total != 2 && m_total != 12))
        {
            asterApp.exit(13);
            return;
        }

        if (!asterApp.subscribe(this, &EventReceiver::onNumber) ||
            asterApp.unsubscribe(this) != (m_total == 12 ? 3U : 2U) ||
            asterApp.unsubscribe(this) != 0)
        {
            asterApp.exit(14);
            return;
        }
        asterApp.post(5);
        asterApp.post(std::string("C"));
        asterApp.post(TestStep::Finish);
    }

    /**
     * @brief 批量退订不影响另一对象接收事件。
     */
    void finish()
    {
        if (m_text != "B" || m_peer->m_text != "ABC" || m_total + m_peer->m_total != 14)
        {
            asterApp.exit(15);
            return;
        }
        asterApp.unsubscribe(m_peer);
        asterApp.quit();
    }

private:
    std::string m_text; ///< 字符串通知顺序。
    int m_total; ///< 两类数值事件的累计结果。
    bool m_notified; ///< 异常回调是否执行。
    bool m_rejected; ///< 工作线程修改订阅是否被拒绝。
    EventReceiver* m_peer; ///< 借用另一个接收对象。
};

/**
 * @brief 在独立进程中检查事件广播及订阅生命周期。
 *
 * @param argc 参数个数。
 * @param argv 启动参数。
 *
 * @return 成功返回零，其他值定位失败阶段。
 */
int main(int argc, char** argv)
{
    AsterApplication app(argc, argv);
    app.setThreadCount(1);
    EventReceiver first;
    EventReceiver second;
    first.setPeer(&second);
    second.setPeer(&first);

    {
        EventReceiver temporary;
        if (!app.subscribe(&temporary, &EventReceiver::onText))
        {
            return 3;
        }
        app.post(std::string("退订后销毁"));
        if (app.unsubscribe(&temporary) != 1)
        {
            return 4;
        }
    }

    app.post(std::string("无人订阅"));
    if (!app.subscribe(&first, &EventReceiver::onText) ||
        app.subscribe(&first, &EventReceiver::onDuplicate) ||
        app.subscribe(&first, &EventReceiver::onText) ||
        !app.subscribe(&second, &EventReceiver::onText) ||
        !app.subscribe(&first, &EventReceiver::onFailure) ||
        !app.subscribe(&second, &EventReceiver::onFailure) ||
        !app.subscribe(&first, &EventReceiver::onNumber) ||
        !app.subscribe(&second, &EventReceiver::onNumber) ||
        !app.subscribe(&first, &EventReceiver::onCancelPeer) ||
        !app.subscribe(&second, &EventReceiver::onCancelPeer) ||
        !app.subscribe(&second, &EventReceiver::onStep))
    {
        return 1;
    }

    app.post(TestStep::Exercise);
    const int code = app.exec();
    if (code != 0 || app.subscribe(&first, &EventReceiver::onNumber))
    {
        std::cerr << "事件订阅测试失败，阶段 " << code << '\n';
        return 2;
    }
    return 0;
}
