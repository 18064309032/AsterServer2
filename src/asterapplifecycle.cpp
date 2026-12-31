#include <cstdlib>
#include <filesystem>
#include <stdexcept>

#include <drogon/utils/Utilities.h>

#include "asterapplication.h"
#include "asterappstartevent.h"
#include "asterappstopevent.h"
#include "astereventengine.h"
#include "asterserverconfig.h"
#include "asterthreaddata.h"

#include "asterapplifecycle.h"

AsterAppLifecycle::AsterAppLifecycle() = default;

void AsterAppLifecycle::initAndStart(const Json::Value&)
{
#ifdef ASTER_TEST_CONFIG_FILE
    const std::filesystem::path baseDirectory = std::filesystem::path(drogon::utils::toWidePath(ASTER_TEST_CONFIG_FILE)).parent_path();
    const AsterServerConfig::Environment expected = AsterServerConfig::Environment::Test;
#else
    const std::filesystem::path baseDirectory = AsterApplication::executablePath().parent_path();
    const AsterServerConfig::Environment expected = AsterServerConfig::Environment::Server;
#endif
    AsterEventEngine* engine = AsterThreadData::current()->eventEngine();
    const AsterServerConfig config(engine->customConfig(), baseDirectory);
    if (config.environment() != expected)
    {
        throw std::invalid_argument("custom_config.environment 与当前运行目标不匹配");
    }
    AsterAppStartEvent start(config);
    engine->broadcastEvent(&start);
}

void AsterAppLifecycle::shutdown()
{
    AsterEventEngine* engine = AsterThreadData::current()->eventEngine();
    const int code = engine->exitCode();
    AsterAppStopEvent stop(code,
        code == EXIT_SUCCESS ? AsterAppStopEvent::Reason::Requested : AsterAppStopEvent::Reason::Failure);
    engine->broadcastEvent(&stop);
}
