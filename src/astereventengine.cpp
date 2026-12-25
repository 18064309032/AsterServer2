#include <cstdlib>
#include <filesystem>
#include <ranges>
#include <stdexcept>
#include <string>
#include <system_error>

#include <drogon/HttpAppFramework.h>
#include <drogon/utils/Utilities.h>
#include <trantor/net/EventLoop.h>
#include <windows.h>

#include "astereventengine.h"

AsterEventEngine::AsterEventEngine(int argc, char* argv[])
    : m_argc(argc)
    , m_argv(argv)
    , m_loop(drogon::app().getLoop())
    , m_running(false)
    , m_started(false)
    , m_stopping(false)
    , m_exitCode(EXIT_SUCCESS)
    , m_registryMutex()
    , m_objects()
    , m_subscriptions()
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
    if (m_started)
    {
        return EXIT_FAILURE;
    }

    m_started = true;
    drogon::app().registerBeginningAdvice(std::bind_front(&AsterEventEngine::onStarted, this));
    drogon::app().setTermSignalHandler(std::bind_front(&AsterEventEngine::quit, this));
    drogon::app().setIntSignalHandler(std::bind_front(&AsterEventEngine::quit, this));
    drogon::app().run();
    m_running = false;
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
    if (isRunning())
    {
        post(this, &AsterEventEngine::shutdown, code);
    }
}

bool AsterEventEngine::isRunning() const noexcept
{
    return m_running.load();
}

std::size_t AsterEventEngine::unsubscribe(const void* object)
{
    checkThread();
    std::lock_guard<std::mutex> lock(m_registryMutex);
    std::size_t count = 0;
    for (Subscriptions& subscriptions : std::views::values(m_subscriptions))
    {
        count += subscriptions.erase(object);
    }
    return count;
}

void AsterEventEngine::cancelTimer(std::uint64_t id)
{
    m_loop->invalidateTimer(id);
}

void AsterEventEngine::onStarted()
{
    m_running = true;
    post(AsterStartEvent());
}

void AsterEventEngine::checkThread() const
{
    if (!m_loop->isInLoopThread())
    {
        throw std::logic_error("请在主线程启动事件循环或修改事件订阅");
    }
}

AsterEventEngine::Receivers AsterEventEngine::subscribers(std::type_index type) const
{
    Receivers receivers;
    std::lock_guard<std::mutex> lock(m_registryMutex);
    const decltype(m_subscriptions)::const_iterator it = m_subscriptions.find(type);
    if (it != m_subscriptions.end())
    {
        receivers.reserve(it->second.size());
        for (const std::shared_ptr<Callback>& callback : std::views::values(it->second))
        {
            receivers.emplace_back(callback);
        }
    }
    return receivers;
}

void AsterEventEngine::enqueue(std::function<void()> task)
{
    m_loop->queueInLoop(std::move(task));
}

std::uint64_t AsterEventEngine::schedule(std::chrono::milliseconds interval, bool repeating, std::function<void()> task)
{
    if (interval.count() < 0 || (repeating && interval.count() == 0))
    {
        return trantor::InvalidTimerId;
    }

    return repeating ? m_loop->runEvery(interval, std::move(task)) : m_loop->runAfter(interval, std::move(task));
}

void AsterEventEngine::shutdown(int code)
{
    if (m_stopping)
    {
        return;
    }

    m_stopping = true;
    m_exitCode = code;
    dispatch(subscribers(typeid(AsterStopEvent)), std::make_shared<const AsterStopEvent>());
    // 停止通知中直接投递的清理任务排在退出操作之前。
    enqueue(std::bind_front(&drogon::HttpAppFramework::quit, &drogon::app()));
}

void AsterEventEngine::dispatch(const Receivers& receivers, const std::shared_ptr<const void>& event)
{
    for (const std::weak_ptr<Callback>& receiver : receivers)
    {
        const std::shared_ptr<Callback> callback = receiver.lock();
        if (callback)
        {
            (*callback)(event.get());
        }
    }
}
