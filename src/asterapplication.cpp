#include <cstdlib>
#include <system_error>
#include <windows.h>

#include <drogon/utils/Utilities.h>

#include "asterdataengine.h"
#include "astereventengine.h"
#include "astermarketengine.h"

#include "asterapplication.h"

AsterApplication::AsterApplication(int argc, char** argv)
    : AsterObject()
    , m_arguments(argv, argv + argc)
    , m_applicationFilePath(executablePath())
    , m_applicationDirPath(m_applicationFilePath.parent_path())
    , m_applicationName(drogon::utils::fromWidePath(m_applicationFilePath.stem().native()))
    , m_applicationVersion()
    , m_marketEngine()
    , m_dataEngine()
{
    m_eventEngine = std::make_unique<AsterEventEngine>();
    m_marketEngine = std::make_unique<AsterMarketEngine>();
    m_dataEngine = std::make_unique<AsterDataEngine>();
}

AsterApplication::~AsterApplication() = default;

int AsterApplication::exec()
{
    if (m_eventEngine->state() == AsterEventLoop::State::Created)
    {
#ifdef ASTER_TEST_CONFIG_FILE
        const std::filesystem::path configFile(drogon::utils::toWidePath(ASTER_TEST_CONFIG_FILE));
#else
        const std::filesystem::path configFile = m_applicationDirPath / L"config/asterserver.json";
#endif
        m_eventEngine->loadConfigFile(configFile);
    }
    return m_eventEngine->exec();
}

void AsterApplication::quit()
{
    exit(EXIT_SUCCESS);
}

void AsterApplication::exit(int code)
{
    m_eventEngine->exit(code);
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
