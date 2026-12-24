#include <cstdlib>
#include <ranges>
#include <stdexcept>

#include <drogon/HttpAppFramework.h>
#include <trantor/net/EventLoop.h>
#include <trantor/utils/Logger.h>

#include "asterapplication.h"

AsterApplication* AsterApplication::s_instance = nullptr;
std::atomic<bool> AsterApplication::s_started(false);

AsterApplication::AsterApplication(int& argc, char* argv[])
    : m_arguments()
    , m_stopping(std::make_shared<std::atomic<bool>>(s_started.load()))
    , m_exitCode(EXIT_SUCCESS)
    , m_subscriptionMutex()
    , m_subscriptions()
{
    if (s_instance)
    {
        throw std::logic_error("应用实例已经存在");
    }
    if (argc < 0 || (argc > 0 && !argv))
    {
        throw std::invalid_argument("应用启动参数无效");
    }

    m_arguments.reserve(static_cast<std::size_t>(argc));
    for (int index = 0; index < argc; ++index)
    {
        if (!argv[index])
        {
            throw std::invalid_argument("应用启动参数包含空指针");
        }
        m_arguments.emplace_back(argv[index]);
    }

    drogon::app().getLoop();
    s_instance = this;
}

AsterApplication::~AsterApplication()
{
    m_stopping->store(true);
    s_instance = nullptr;
}

const std::vector<std::string>& AsterApplication::arguments() const noexcept
{
    return m_arguments;
}

int AsterApplication::exec()
{
    if (!isCurrentThread() || s_started.exchange(true))
    {
        return EXIT_FAILURE;
    }

    try
    {
        drogon::app().run();
    }
    catch (const std::exception& error)
    {
        LOG_ERROR << "应用运行异常 " << error.what();
        m_exitCode = EXIT_FAILURE;
    }

    m_stopping->store(true);
    return m_exitCode;
}

void AsterApplication::quit()
{
    exit(EXIT_SUCCESS);
}

void AsterApplication::exit(int code)
{
    if (isRunning())
    {
        drogon::app().getLoop()->queueInLoop(std::bind_front(&AsterApplication::shutdown, this, code));
    }
}

bool AsterApplication::isRunning() const noexcept
{
    return s_started && !m_stopping->load();
}

bool AsterApplication::isCurrentThread() const noexcept
{
    return drogon::app().getLoop()->isInLoopThread();
}

AsterError AsterApplication::loadConfig(const std::string& path)
{
    if (!isCurrentThread() || s_started)
    {
        return AsterError(-1, "请在启动前从主线程加载应用配置");
    }
    if (path.empty())
    {
        return AsterError(-1, "应用配置路径为空");
    }

    try
    {
        drogon::app().loadConfigFile(path);
        return AsterError();
    }
    catch (const std::exception& error)
    {
        return AsterError(-1, std::string("加载应用配置失败 ") + error.what());
    }
}

AsterApplication& AsterApplication::setThreadCount(std::size_t count)
{
    checkConfiguration();
    drogon::app().setThreadNum(count);
    return *this;
}

std::size_t AsterApplication::threadCount() const
{
    return drogon::app().getThreadNum();
}

AsterApplication& AsterApplication::listen(const std::string& address, std::uint16_t port)
{
    checkConfiguration();
    drogon::app().addListener(address, port);
    return *this;
}

std::size_t AsterApplication::unsubscribe(const void* object)
{
    checkSubscriptionThread();
    std::lock_guard<std::mutex> lock(m_subscriptionMutex);
    std::size_t count = 0;
    for (std::unordered_map<const void*, std::shared_ptr<std::function<void(const void*)>>>& subscriptions :
         std::views::values(m_subscriptions))
    {
        count += subscriptions.erase(object);
    }
    return count;
}

void AsterApplication::post(std::weak_ptr<const void> session, std::function<void()> task)
{
    enqueue(std::bind_front(&AsterApplication::executeSession, std::move(session), std::move(task)));
}

void AsterApplication::cancelTimer(std::uint64_t id)
{
    if (id != trantor::InvalidTimerId && !m_stopping->load())
    {
        drogon::app().getLoop()->invalidateTimer(id);
    }
}

AsterApplication& AsterApplication::instance()
{
    if (!s_instance)
    {
        throw std::logic_error("请在 main 中创建 AsterApplication 实例后再访问应用");
    }
    return *s_instance;
}

void AsterApplication::checkConfiguration() const
{
    if (!isCurrentThread() || s_started)
    {
        throw std::logic_error("请在启动前从主线程配置网络服务");
    }
}

void AsterApplication::checkSubscriptionThread() const
{
    if (!isCurrentThread())
    {
        throw std::logic_error("请在应用主线程修改订阅或同步发布事件");
    }
}

std::vector<std::weak_ptr<std::function<void(const void*)>>> AsterApplication::subscribers(const void* key) const
{
    std::vector<std::weak_ptr<std::function<void(const void*)>>> receivers;
    std::lock_guard<std::mutex> lock(m_subscriptionMutex);
    const decltype(m_subscriptions)::const_iterator it = m_subscriptions.find(key);
    if (m_stopping->load() || it == m_subscriptions.end())
    {
        return receivers;
    }

    receivers.reserve(it->second.size());
    for (const std::shared_ptr<std::function<void(const void*)>>& callback :
         std::views::values(it->second))
    {
        receivers.emplace_back(callback);
    }
    return receivers;
}

void AsterApplication::enqueue(std::function<void()> task)
{
    if (!m_stopping->load())
    {
        drogon::app().getLoop()->queueInLoop(std::bind_front(&AsterApplication::execute, m_stopping, std::move(task)));
    }
}

std::uint64_t AsterApplication::schedule(std::chrono::milliseconds interval, bool repeating, std::function<void()> task)
{
    if (m_stopping->load() || interval.count() < 0 || (repeating && interval.count() == 0))
    {
        return trantor::InvalidTimerId;
    }
    if (interval > std::chrono::duration_cast<std::chrono::milliseconds>(
            (std::chrono::steady_clock::time_point::max)() - std::chrono::steady_clock::now()))
    {
        return trantor::InvalidTimerId;
    }

    trantor::EventLoop* loop = drogon::app().getLoop();
    std::function<void()> callback = std::bind_front(&AsterApplication::execute, m_stopping, std::move(task));
    return repeating ? loop->runEvery(interval, std::move(callback)) : loop->runAfter(interval, std::move(callback));
}

void AsterApplication::shutdown(int code)
{
    if (!m_stopping->exchange(true))
    {
        m_exitCode = code;
        drogon::app().quit();
    }
}

void AsterApplication::dispatch(const std::vector<std::weak_ptr<std::function<void(const void*)>>>& receivers,
                                const std::shared_ptr<const void>& event)
{
    for (const std::weak_ptr<std::function<void(const void*)>>& receiver : receivers)
    {
        const std::shared_ptr<std::function<void(const void*)>> callback = receiver.lock();
        if (!callback)
        {
            continue;
        }

        try
        {
            (*callback)(event.get());
        }
        catch (const std::exception& error)
        {
            LOG_ERROR << "事件处理异常 " << error.what();
        }
        catch (...)
        {
            LOG_ERROR << "事件处理出现未知异常";
        }
    }
}

void AsterApplication::executeSession(const std::weak_ptr<const void>& session, const std::function<void()>& task)
{
    if (!session.expired())
    {
        task();
    }
}

void AsterApplication::execute(const std::shared_ptr<std::atomic<bool>>& stopping, const std::function<void()>& task)
{
    if (stopping->load())
    {
        return;
    }

    try
    {
        task();
    }
    catch (const std::exception& error)
    {
        LOG_ERROR << "应用任务执行异常 " << error.what();
    }
    catch (...)
    {
        LOG_ERROR << "应用任务出现未知异常";
    }
}
