#include <type_traits>

#include "events/ctp/asterctpstateevent.h"
#include "events/market/astermarketstateevent.h"
#include "events/system/asterstartevent.h"
#include "events/system/asterstopevent.h"
#include "events/market/astermarketerrorevent.h"

/**
 * @brief 检查事件身份、元数据和业务快照的独立性。
 *
 * @return 成功返回零。
 */
int main()
{
    static_assert(std::is_abstract_v<AsterEvent>);
    const AsterStartEvent start;
    const AsterStopEvent stop;
    AsterError error(7, "登录失败");
    const AsterMarketErrorEvent event(error);
    const AsterMarketErrorEvent copy(event);
    error = AsterError();
    if (start.id() == stop.id() || start.category() != AsterEvent::Category::System ||
        start.source() != "AsterEventEngine" || stop.name() != "AsterStopEvent")
    {
        return 1;
    }
    using CtpState = AsterCtpStateEvent::State;
    for (CtpState state : {CtpState::MdConnected, CtpState::MdDisconnected, CtpState::MdLoggedIn,
                           CtpState::MdLoggedOut, CtpState::MdReady})
    {
        const AsterCtpStateEvent md(state);
        if (md.name() != "AsterCtpStateEvent" || md.state() != state ||
            md.source() != "AsterMarketEngine" || md.category() != AsterEvent::Category::Market)
        {
            return 3;
        }
    }
    for (CtpState state : {CtpState::TdConnected, CtpState::TdDisconnected, CtpState::TdAuthenticated,
                           CtpState::TdLoggedIn, CtpState::TdLoggedOut, CtpState::TdReady})
    {
        const AsterCtpStateEvent td(state);
        if (td.name() != "AsterCtpStateEvent" || td.state() != state ||
            td.source() != "AsterTradeEngine" || td.category() != AsterEvent::Category::Trade)
        {
            return 4;
        }
    }
    using MarketState = AsterMarket::State;
    const AsterDateTime time = AsterDateTime::fromMSecsSinceEpoch(1234567890000);
    for (MarketState state : {MarketState::Closed, MarketState::Auction, MarketState::Open, MarketState::Break})
    {
        const AsterMarketStateEvent market("CZCE", "MA", state, time);
        if (market.name() != "AsterMarketStateEvent" || market.source() != "AsterMarketEngine" ||
            market.category() != AsterEvent::Category::Market || market.state() != state ||
            market.exchangeCode() != "CZCE" || market.productCode() != "MA" || market.effectiveTime() != time)
        {
            return 5;
        }
    }
    return copy.id() == event.id() && copy.timestamp() == event.timestamp() &&
        copy.error().code() == 7 && copy.category() == AsterEvent::Category::Market &&
        copy.toString().find("AsterMarketErrorEvent") != std::string::npos ? 0 : 2;
}
