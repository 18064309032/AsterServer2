#include <cstdlib>
#include <functional>
#include <stdexcept>
#include <system_error>

#include <drogon/HttpAppFramework.h>
#include <drogon/utils/Utilities.h>
#include <trantor/net/EventLoop.h>
#include <windows.h>

#include "asterdataengine.h"
#include "asterenginestatechangeevent.h"
#include "asterevent.h"
#include "astereventengine.h"
#include "astersystemstartevent.h"
#include "asterthreaddata.h"
#include "astertypedef.h"

#include "asterapplication.h"

AsterApplication::AsterApplication(int argc, char** argv)
    : AsterObject(),
      m_arguments(argv, argv + argc),
      m_applicationFilePath(executablePath()),
      m_applicationDirPath(m_applicationFilePath.parent_path()),
      m_applicationName(drogon::utils::fromWidePath(m_applicationFilePath.stem().native())),
      m_applicationVersion(),
      m_eventEngine(),
      m_dataEngine(),
      m_config(initialize()),
      m_exitRequested(false),
      m_exitCode(EXIT_SUCCESS),
      m_waitingForEngines(false)
{
    m_eventEngine->addBroadcastReceiver(this);
}

AsterApplication::~AsterApplication()
{
    m_eventEngine->removeBroadcastReceiver(this);
}

void AsterApplication::onLoopStarted()
{
    const std::function<void()> stop = std::bind_front(&AsterApplication::requestExit, this, EXIT_SUCCESS,
                                                       AsterSystemStopEvent::Reason::Signal);
    drogon::app().setTermSignalHandler(stop);
    drogon::app().setIntSignalHandler(stop);
    // 等事件引擎的启动通知完成后再广播，接收方此时可以投递异步事件。
    drogon::app().getLoop()->queueInLoop(std::bind_front(&AsterApplication::onSystemStart, this));
}

void AsterApplication::onSystemStart()
{
    if (m_exitRequested.load() || m_eventEngine->state() != AsterEventEngine::State::Running)
    {
        return;
    }
    AsterSystemStartEvent start(nullptr, m_config);
    m_eventEngine->broadcastEvent(&start);
}

void AsterApplication::onSystemStop(int code, AsterSystemStopEvent::Reason reason)
{
    m_exitCode = code;
    AsterSystemStopEvent stop(reason);
    m_eventEngine->broadcastEvent(&stop);

    // 同步广播期间部分引擎可能已经发出 Stopped，广播结束后统一检查。
    m_waitingForEngines = !allEnginesStopped();
    if (!m_waitingForEngines)
    {
        m_eventEngine->exit(m_exitCode);
    }
}

void AsterApplication::engineStateChangeEvent(AsterEngineStateChangeEvent* event)
{
    if (m_waitingForEngines && event->state() == Aster::EngineState::Stopped && allEnginesStopped())
    {
        m_waitingForEngines = false;
        m_eventEngine->exit(m_exitCode);
    }
}

int AsterApplication::exec()
{
    if (threadData()->isCurrentThread() && m_eventEngine->state() == AsterEventEngine::State::Created)
    {
        drogon::app().registerBeginningAdvice(std::bind_front(&AsterApplication::onLoopStarted, this));
    }
    return m_eventEngine->exec();
}

void AsterApplication::quit()
{
    exit(EXIT_SUCCESS);
}

void AsterApplication::exit(int code)
{
    requestExit(code, code == EXIT_SUCCESS ? AsterSystemStopEvent::Reason::Requested
                                           : AsterSystemStopEvent::Reason::Failure);
}

bool AsterApplication::isRunning() const noexcept
{
    return m_eventEngine->isRunning();
}

const std::vector<std::string>& AsterApplication::arguments() const noexcept
{
    return m_arguments;
}

const std::string& AsterApplication::applicationName() const noexcept
{
    return m_applicationName;
}

void AsterApplication::setApplicationName(const std::string& name)
{
    m_applicationName = name;
}

const std::string& AsterApplication::applicationVersion() const noexcept
{
    return m_applicationVersion;
}

void AsterApplication::setApplicationVersion(const std::string& version)
{
    m_applicationVersion = version;
}

const std::filesystem::path& AsterApplication::applicationFilePath() const noexcept
{
    return m_applicationFilePath;
}

const std::filesystem::path& AsterApplication::applicationDirPath() const noexcept
{
    return m_applicationDirPath;
}

const AsterServerConfig& AsterApplication::config() const noexcept
{
    return m_config;
}

void AsterApplication::requestExit(int code, AsterSystemStopEvent::Reason reason)
{
    const AsterEventEngine::State state = m_eventEngine->state();
    if (state != AsterEventEngine::State::Starting && state != AsterEventEngine::State::Running)
    {
        return;
    }
    if (!m_exitRequested.exchange(true))
    {
        drogon::app().getLoop()->queueInLoop(std::bind_front(&AsterApplication::onSystemStop, this, code, reason));
    }
}

bool AsterApplication::allEnginesStopped() const noexcept
{
    return m_dataEngine->isStopped();
}

AsterServerConfig AsterApplication::initialize()
{
#ifdef ASTER_TEST_CONFIG_FILE
    const std::filesystem::path configFile(drogon::utils::toWidePath(ASTER_TEST_CONFIG_FILE));
    const std::filesystem::path baseDirectory = configFile.parent_path();
    const AsterServerConfig::Environment expected = AsterServerConfig::Environment::Test;
#else
    const std::filesystem::path& baseDirectory = m_applicationDirPath;
    const std::filesystem::path configFile = baseDirectory / L"config/asterserver.json";
    const AsterServerConfig::Environment expected = AsterServerConfig::Environment::Server;
#endif
    drogon::app().loadConfigFile(drogon::utils::fromWidePath(configFile.native()));
    const AsterServerConfig config(drogon::app().getCustomConfig(), baseDirectory);
    if (config.environment() != expected)
    {
        throw std::invalid_argument("custom_config.environment 与当前运行目标不匹配");
    }
    m_eventEngine = std::make_unique<AsterEventEngine>();
    m_dataEngine = std::make_unique<AsterDataEngine>();
    return config;
}

std::filesystem::path AsterApplication::executablePath()
{
    std::wstring executable(32768, L'\0');
    const DWORD length = GetModuleFileNameW(nullptr, executable.data(), static_cast<DWORD>(executable.size()));
    if (length == 0 || length == executable.size())
    {
        throw std::system_error(static_cast<int>(GetLastError()), std::system_category(), "无法获取可执行文件路径");
    }
    executable.resize(length);
    return std::filesystem::path(executable);
}

bool AsterApplication::event(AsterEvent* event)
{
    if (event->type() == Aster::EventType::EngineStateChange)
    {
        engineStateChangeEvent(&dynamic_cast<AsterEngineStateChangeEvent&>(*event));
        return true;
    }
    return AsterObject::event(event);
}
