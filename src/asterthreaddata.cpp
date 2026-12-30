#include "asterthreaddata.h"

thread_local AsterThreadData AsterThreadData::s_current;

AsterThreadData::AsterThreadData() noexcept
    : m_threadId(std::this_thread::get_id()),
      m_eventEngine(nullptr)
{
}

AsterThreadData::~AsterThreadData() = default;

std::thread::id AsterThreadData::threadId() const noexcept
{
    return m_threadId;
}

bool AsterThreadData::isCurrentThread() const noexcept
{
    return m_threadId == std::this_thread::get_id();
}

AsterEventEngine* AsterThreadData::eventEngine() const noexcept
{
    return m_eventEngine;
}

void AsterThreadData::setEventEngine(AsterEventEngine* engine) noexcept
{
    m_eventEngine = engine;
}

AsterThreadData* AsterThreadData::current() noexcept
{
    return &s_current;
}
