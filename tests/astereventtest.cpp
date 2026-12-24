#include <algorithm>
#include <type_traits>
#include <utility>

#include "asterapplication.h"
#include "asterevent.h"
#include "astereventkey.h"

template<typename Key, typename... Values>
concept CanPost = requires(AsterApplication& app, const Key& key, Values&&... values)
{
    app.post(key, std::forward<Values>(values)...);
};

template<typename Key, typename... Params>
concept CanSubscribe = requires(AsterApplication& app, const Key& key, AsterApplication* object,
                                void (AsterApplication::*method)(Params...))
{
    app.subscribe(key, object, method);
};

static_assert(!std::is_default_constructible_v<AsterEventKey<int>>);
static_assert(!std::is_copy_constructible_v<AsterEventKey<int>>);
static_assert(!std::is_move_constructible_v<AsterEventKey<int>>);

static_assert(CanPost<decltype(AsterEvent::MdConnected)>);
static_assert(!CanPost<decltype(AsterEvent::MdConnected), int>);
static_assert(CanPost<decltype(AsterEvent::MdDisconnected), const int&>);
static_assert(!CanPost<decltype(AsterEvent::MdDisconnected), unsigned int>);
static_assert(!CanPost<decltype(AsterEvent::MdSubscribed), std::string, AsterError>);
static_assert(CanPost<decltype(AsterEvent::MdSubscribed), std::string&, const AsterError&, bool>);
static_assert(!CanPost<decltype(AsterEvent::MdSubscribed), AsterError, std::string, bool>);
static_assert(!CanPost<decltype(AsterEvent::TickReceived), AsterBar>);

static_assert(CanSubscribe<decltype(AsterEvent::MdConnected)>);
static_assert(!CanSubscribe<decltype(AsterEvent::MdConnected), int>);
static_assert(CanSubscribe<decltype(AsterEvent::MdError), const AsterError&, int, bool>);
static_assert(!CanSubscribe<decltype(AsterEvent::MdError), const AsterError&, int>);
static_assert(!CanSubscribe<decltype(AsterEvent::MdDisconnected), long>);
static_assert(!CanSubscribe<decltype(AsterEvent::TickReceived), AsterTick&>);
static_assert(!CanSubscribe<decltype(AsterEvent::TickReceived), AsterTick&&>);

/**
 * @brief 核对相同负载的事件标识是否独立。
 *
 * @return 任意标识地址重复时返回一，否则返回零。
 */
int main()
{
    const void* keys[] = {
        &AsterEvent::MarketLoaded, &AsterEvent::MdConnected, &AsterEvent::MdDisconnected, &AsterEvent::MdHeartbeatWarning,
        &AsterEvent::MdLoginFinished, &AsterEvent::MdLogoutFinished, &AsterEvent::MdMulticastInstrumentQueried,
        &AsterEvent::MdSubscribed, &AsterEvent::MdUnsubscribed,
        &AsterEvent::MdForQuoteSubscribed, &AsterEvent::MdForQuoteUnsubscribed, &AsterEvent::MdForQuoteReceived,
        &AsterEvent::MdError, &AsterEvent::MdTickReceived, &AsterEvent::TickReceived,
        &AsterEvent::BarStarted, &AsterEvent::BarUpdated, &AsterEvent::BarCompleted
    };
    for (const void* key : keys)
    {
        if (std::ranges::count(keys, key) != 1)
        {
            return 1;
        }
    }
    return 0;
}
