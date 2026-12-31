#include <cstdlib>
#include <functional>
#include <stdexcept>
#include <utility>

#include <drogon/HttpAppFramework.h>
#include <drogon/utils/Utilities.h>
#include <trantor/net/EventLoop.h>

#include "asterapplifecycle.h"
#include "asterevent.h"

#include "astereventloop.h"

AsterEventLoop::AsterEventLoop()
    : m_dispatcher()
    , m_exitMutex()
    , m_exitCode(EXIT_SUCCESS)
    , m_loop(drogon::app().getLoop())
    , m_state(State::Created)
{
}

AsterEventLoop::~AsterEventLoop() = default;

void AsterEventLoop::loadConfigFile(const std::filesystem::path& filePath)
{
    drogon::app().loadConfigFile(drogon::utils::fromWidePath(filePath.native()));
}

const Json::Value& AsterEventLoop::customConfig() const
{
    return drogon::app().getCustomConfig();
}

int AsterEventLoop::exec()
{
    if (!m_loop->isInLoopThread())
    {
        throw std::logic_error("请在主循环所属线程运行事件循环");
    }
    if (state() != State::Created)
    {
        return EXIT_FAILURE;
    }

    m_state = State::Starting;
    try
    {
        drogon::app().addPlugin(AsterAppLifecycle::classTypeName(), {}, Json::Value(Json::objectValue));
        State expected = State::Starting;
        m_state.compare_exchange_strong(expected, State::Started);
        m_loop->queueInLoop(std::bind_front(&AsterEventDispatcher::sendPostedEvents, &m_dispatcher));
        drogon::app().run();
    }
    catch (...)
    {
        std::lock_guard<std::mutex> lock(m_exitMutex);
        m_state = State::Stopped;
        throw;
    }
    {
        std::lock_guard<std::mutex> lock(m_exitMutex);
        m_state = State::Stopped;
    }
    return m_exitCode;
}

void AsterEventLoop::quit()
{
    exit(EXIT_SUCCESS);
}

void AsterEventLoop::exit(int code)
{
    std::lock_guard<std::mutex> lock(m_exitMutex);
    const State current = state();
    if (current != State::Starting && current != State::Started)
    {
        return;
    }
    m_loop->queueInLoop(std::bind_front(&drogon::HttpAppFramework::quit, &drogon::app()));
    m_exitCode = code;
    m_state = State::Stopping;
}

int AsterEventLoop::exitCode() const
{
    std::lock_guard<std::mutex> lock(m_exitMutex);
    return m_exitCode;
}

bool AsterEventLoop::isRunning() const noexcept
{
    const State current = state();
    return current == State::Started || current == State::Stopping;
}

AsterEventLoop::State AsterEventLoop::state() const noexcept
{
    return m_state.load();
}

bool AsterEventLoop::postEvent(AsterObject* receiver, std::unique_ptr<AsterEvent> event)
{
    return m_dispatcher.postEvent(receiver, std::move(event));
}

void AsterEventLoop::removePostedEvents(AsterObject* receiver)
{
    m_dispatcher.removePostedEvents(receiver);
}

void AsterEventLoop::clearPostedEvents()
{
    m_dispatcher.clearPostedEvents();
}
