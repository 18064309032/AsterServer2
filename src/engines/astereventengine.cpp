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

AsterEventEngine::AsterEventEngine(int argc, char** argv)
    : m_argc(argc),
      m_argv(argv),
      m_loop(drogon::app().getLoop()),
      m_state(AsterEventEngine::State::Created),
      m_exitCode(EXIT_SUCCESS)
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
    drogon::app().registerBeginningAdvice(std::bind_front(&AsterEventEngine::onStarted, this));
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
    post(this, &AsterEventEngine::shutdown, code);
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

std::size_t AsterEventEngine::unsubscribe(const void* object)
{
    checkThread();
    std::lock_guard<std::mutex> lock(m_registryMutex);
    std::size_t count = 0;
    for (decltype(m_subscriptions)::mapped_type& subscriptions : std::views::values(m_subscriptions))
    {
        const std::vector<std::shared_ptr<AsterEventSubscription>>::iterator position =
            std::ranges::find(subscriptions, object, &AsterEventSubscription::object);
        if (position != subscriptions.end())
        {
            subscriptions.erase(position);
            ++count;
        }
    }
    return count;
}

void AsterEventEngine::cancelTimer(std::uint64_t id)
{
    m_loop->invalidateTimer(id);
}

void AsterEventEngine::onStarted()
{
    m_state = AsterEventEngine::State::Running;
    post(AsterStartEvent());
}

void AsterEventEngine::checkThread() const
{
    if (!m_loop->isInLoopThread())
    {
        throw std::logic_error("请在主线程启动事件循环或修改事件订阅");
    }
}

std::vector<std::weak_ptr<AsterEventSubscription>> AsterEventEngine::subscribers(std::type_index type) const
{
    std::vector<std::weak_ptr<AsterEventSubscription>> receivers;
    std::lock_guard<std::mutex> lock(m_registryMutex);
    const decltype(m_subscriptions)::const_iterator it = m_subscriptions.find(type);
    if (it != m_subscriptions.end())
    {
        receivers.assign(it->second.begin(), it->second.end());
    }
    return receivers;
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
    dispatch(subscribers(typeid(AsterStopEvent)), std::make_shared<const AsterStopEvent>(reason));
    // 停止通知中直接投递的清理任务排在退出操作之前。
    m_loop->queueInLoop(std::bind_front(&drogon::HttpAppFramework::quit, &drogon::app()));
}

void AsterEventEngine::dispatch(const std::vector<std::weak_ptr<AsterEventSubscription>>& receivers,
                                const std::shared_ptr<const void>& event)
{
    for (const std::weak_ptr<AsterEventSubscription>& receiver : receivers)
    {
        const std::shared_ptr<AsterEventSubscription> subscription = receiver.lock();
        if (subscription)
        {
            subscription->invoke(event.get());
        }
    }
}
