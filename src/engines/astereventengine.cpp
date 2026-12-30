#include <cstdlib>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <system_error>
#include <utility>

#include <drogon/HttpAppFramework.h>
#include <drogon/utils/Utilities.h>
#include <trantor/net/EventLoop.h>
#include <trantor/utils/Logger.h>
#include <windows.h>

#include "astereventengine.h"

AsterEventEngine::AsterEventEngine(int argc, char** argv)
    : m_argc(argc),
      m_exitCode(EXIT_SUCCESS),
      m_argv(argv, argv + argc),
      m_loop(drogon::app().getLoop()),
      m_state(AsterEventEngine::State::Created)
{
    std::wstring executable(32768, L'\0');
    const DWORD length = GetModuleFileNameW(nullptr, executable.data(), static_cast<DWORD>(executable.size()));
    if (length == 0 || length == executable.size())
    {
        throw std::system_error(static_cast<int>(GetLastError()), std::system_category(), "无法获取可执行文件路径");
    }
    executable.resize(length);
    const std::filesystem::path configFile = std::filesystem::path(executable).parent_path() / L"config/asterserver.json";
    drogon::app().loadConfigFile(drogon::utils::fromWidePath(configFile.native()));
}

AsterEventEngine::~AsterEventEngine() = default;

const Json::Value& AsterEventEngine::config() const
{
    return drogon::app().getCustomConfig();
}

int AsterEventEngine::exec()
{
    checkThread();
    if (m_state.load() != AsterEventEngine::State::Created)
    {
        return EXIT_FAILURE;
    }

    m_state = AsterEventEngine::State::Starting;
    drogon::app().registerBeginningAdvice(std::bind_front(&AsterEventEngine::start, this));
    drogon::app().setTermSignalHandler(std::bind_front(&AsterEventEngine::quit, this));
    drogon::app().setIntSignalHandler(std::bind_front(&AsterEventEngine::quit, this));
    drogon::app().run();
    m_state = AsterEventEngine::State::Stopped;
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
    post(std::bind_front(&AsterEventEngine::shutdown, this, code));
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

bool AsterEventEngine::subscribe(std::type_index type, std::function<void(const AsterEvent&)> callback)
{
    checkThread();
    if (!callback)
    {
        return false;
    }
    m_callbacks[type].push_back(std::move(callback));
    return true;
}

bool AsterEventEngine::unsubscribe(std::type_index type)
{
    checkThread();
    return m_callbacks.erase(type) != 0;
}

bool AsterEventEngine::request(std::shared_ptr<const AsterEvent> event)
{
    if (!event || m_state.load() != AsterEventEngine::State::Running)
    {
        return false;
    }
    m_loop->queueInLoop(std::bind_front(&AsterEventEngine::deliverRequest, this, std::move(event)));
    return true;
}

bool AsterEventEngine::publish(std::shared_ptr<const AsterEvent> event)
{
    const AsterEventEngine::State current = m_state.load();
    if (!event || (current != AsterEventEngine::State::Running && current != AsterEventEngine::State::Stopping))
    {
        return false;
    }
    m_loop->queueInLoop(std::bind_front(&AsterEventEngine::deliverFact, this, std::move(event)));
    return true;
}

bool AsterEventEngine::post(std::function<void()> callback)
{
    if (!callback || m_state.load() != AsterEventEngine::State::Running)
    {
        return false;
    }
    m_loop->queueInLoop(std::move(callback));
    return true;
}

std::uint64_t AsterEventEngine::runAt(const AsterDateTime& time, std::function<void()> callback)
{
    if (!callback)
    {
        return trantor::InvalidTimerId;
    }
    return m_loop->runAt(trantor::Date(time.microsecondsSinceEpoch()), std::move(callback));
}

std::uint64_t AsterEventEngine::runAfter(std::chrono::milliseconds interval, std::function<void()> callback)
{
    if (!callback || interval.count() < 0)
    {
        return trantor::InvalidTimerId;
    }
    return m_loop->runAfter(interval, std::move(callback));
}

std::uint64_t AsterEventEngine::runEvery(std::chrono::milliseconds interval, std::function<void()> callback)
{
    if (!callback || interval.count() <= 0)
    {
        return trantor::InvalidTimerId;
    }
    return m_loop->runEvery(interval, std::move(callback));
}

void AsterEventEngine::cancelTimer(std::uint64_t id)
{
    m_loop->invalidateTimer(id);
}

void AsterEventEngine::start()
{
    m_state = AsterEventEngine::State::Running;
    // 当前尚未配置数据库客户端，后续由启动流程提供实际对象。
    publish(std::make_shared<AsterStartEvent>(nullptr));
}

void AsterEventEngine::checkThread() const
{
    if (!m_loop->isInLoopThread())
    {
        throw std::logic_error("请在主线程启动事件循环或修改事件订阅");
    }
}

void AsterEventEngine::shutdown(int code)
{
    if (m_state.load() != AsterEventEngine::State::Running)
    {
        return;
    }

    m_state = AsterEventEngine::State::Stopping;
    m_exitCode = code;
    const AsterStopEvent::Reason reason = code == EXIT_SUCCESS ? AsterStopEvent::Reason::Requested
                                                              : AsterStopEvent::Reason::Failure;
    deliverFact(std::make_shared<AsterStopEvent>(reason));
    // 最终停止通知只执行同步清理。
    m_loop->queueInLoop(std::bind_front(&drogon::HttpAppFramework::quit, &drogon::app()));
}

void AsterEventEngine::deliverRequest(const std::shared_ptr<const AsterEvent>& event)
{
    const decltype(m_callbacks)::const_iterator it = m_callbacks.find(typeid(*event));
    if (it == m_callbacks.end() || it->second.size() != 1)
    {
        LOG_ERROR << "请求必须恰好有一个处理者，事件类型：" << typeid(*event).name() << "，事件编号：" << event->id();
        return;
    }
    const std::function<void(const AsterEvent&)> callback = it->second.front();
    callback(*event);
}

void AsterEventEngine::deliverFact(const std::shared_ptr<const AsterEvent>& event)
{
    const decltype(m_callbacks)::const_iterator it = m_callbacks.find(typeid(*event));
    if (it == m_callbacks.end())
    {
        return;
    }
    const std::vector<std::function<void(const AsterEvent&)>> callbacks = it->second;
    for (const std::function<void(const AsterEvent&)>& callback : callbacks)
    {
        callback(*event);
    }
}
