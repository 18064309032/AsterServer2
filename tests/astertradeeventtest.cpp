#include <iostream>
#include <string>

#include "events/account/asteraccountevent.h"
#include "events/account/asterpositiondetailevent.h"
#include "events/account/asterpositionevent.h"
#include "events/ctp/asterctpstateevent.h"
#include "events/data/asterexchangeevent.h"
#include "events/data/asterinstrumentevent.h"
#include "events/data/asterproductevent.h"
#include "events/market/asterinstrumentstatusevent.h"
#include "events/market/astertickevent.h"
#include "events/trade/asterordererrorevent.h"
#include "events/trade/asterorderevent.h"
#include "events/trade/astertradeerrorevent.h"
#include "events/trade/astertradeevent.h"

/**
 * @brief 检查同一业务事件的来源、记录存在性、查询结束和按值复制。
 *
 * @return 所有快照均符合预期时返回零。
 */
int main()
{
    const AsterError success;
    const AsterError failure(17, "柜台拒绝");
    {
        AsterOrder original;
        const AsterOrderEvent live(original);
        AsterOrder row;
        row.setOrderRef("X");
        const AsterOrderEvent part(&row, success, 41, false);
        row.clear();
        const AsterOrderEvent last(nullptr, failure, 41, true);
        if (live.kind() != AsterOrderEvent::Kind::Realtime || live.source() != "AsterTdApi" ||
            !live.hasRecord() || live.isLast() || part.kind() != AsterOrderEvent::Kind::Query ||
            part.source() != "AsterTdApi" || part.error() || part.isLast() || !part.hasRecord() ||
            part.order().orderRef() != "X" ||
            last.hasRecord() || !last.isLast() || last.requestId() != 41 || last.error().code() != 17)
        {
            std::cerr << "Order 事件来源、查询快照或空末条错误\n";
            return 1;
        }
    }
    {
        AsterTrade original;
        const AsterTradeEvent live(original);
        AsterTrade row;
        row.setTradeId("X");
        const AsterTradeEvent part(&row, success, 41, false);
        row.clear();
        const AsterTradeEvent last(nullptr, failure, 41, true);
        if (live.kind() != AsterTradeEvent::Kind::Realtime || live.source() != "AsterTdApi" ||
            !live.hasRecord() || live.isLast() || part.kind() != AsterTradeEvent::Kind::Query ||
            part.source() != "AsterTdApi" || part.error() || part.isLast() || !part.hasRecord() ||
            part.trade().tradeId() != "X" ||
            last.hasRecord() || !last.isLast() || last.requestId() != 41 || last.error().code() != 17)
        {
            std::cerr << "Trade 事件来源、查询快照或空末条错误\n";
            return 1;
        }
    }
    {
        AsterAccount original;
        const AsterAccountEvent live(original);
        AsterAccount row;
        row.setAccountId("X");
        const AsterAccountEvent part(AsterAccountEvent::Scope::SecAgent, &row, success, 41, false);
        row.clear();
        const AsterAccountEvent last(AsterAccountEvent::Scope::SecAgent, nullptr, failure, 41, true);
        if (live.kind() != AsterAccountEvent::Kind::Update || live.source() != "AsterTradeEngine" ||
            !live.hasRecord() || live.isLast() || part.kind() != AsterAccountEvent::Kind::Query ||
            part.source() != "AsterTdApi" || part.error() || part.isLast() || !part.hasRecord() ||
            part.scope() != AsterAccountEvent::Scope::SecAgent ||
            part.account().accountId() != "X" ||
            last.hasRecord() || !last.isLast() || last.requestId() != 41 || last.error().code() != 17)
        {
            std::cerr << "Account 事件来源、查询快照或空末条错误\n";
            return 1;
        }
    }
    {
        AsterPosition original;
        const AsterPositionEvent live(original);
        AsterPosition row;
        row.setNativeInstrumentCode("X");
        const AsterPositionEvent part(AsterPositionEvent::Purpose::RiskSettlement, &row, success, 41, false);
        row.clear();
        const AsterPositionEvent last(AsterPositionEvent::Purpose::RiskSettlement, nullptr, failure, 41, true);
        if (live.kind() != AsterPositionEvent::Kind::Update || live.source() != "AsterTradeEngine" ||
            !live.hasRecord() || live.isLast() || part.kind() != AsterPositionEvent::Kind::Query ||
            part.source() != "AsterTdApi" || part.error() || part.isLast() || !part.hasRecord() ||
            part.purpose() != AsterPositionEvent::Purpose::RiskSettlement ||
            part.position().nativeInstrumentCode() != "X" ||
            last.hasRecord() || !last.isLast() || last.requestId() != 41 || last.error().code() != 17)
        {
            std::cerr << "Position 事件来源、查询快照或空末条错误\n";
            return 1;
        }
    }
    {
        AsterPositionDetail original;
        const AsterPositionDetailEvent live(original);
        AsterPositionDetail row;
        row.setTradeId("X");
        const AsterPositionDetailEvent part(&row, success, 41, false);
        row.clear();
        const AsterPositionDetailEvent last(nullptr, failure, 41, true);
        if (live.kind() != AsterPositionDetailEvent::Kind::Update || live.source() != "AsterTradeEngine" ||
            !live.hasRecord() || live.isLast() || part.kind() != AsterPositionDetailEvent::Kind::Query ||
            part.source() != "AsterTdApi" || part.error() || part.isLast() || !part.hasRecord() ||
            part.positionDetail().tradeId() != "X" ||
            last.hasRecord() || !last.isLast() || last.requestId() != 41 || last.error().code() != 17)
        {
            std::cerr << "PositionDetail 事件来源、查询快照或空末条错误\n";
            return 1;
        }
    }
    {
        AsterExchange original;
        const AsterExchangeEvent live(original);
        AsterTd::Exchange row;
        row.exchangeId = "X";
        const AsterExchangeEvent part(&row, success, 41, false);
        row.exchangeId.clear();
        const AsterExchangeEvent last(nullptr, failure, 41, true);
        if (live.kind() != AsterExchangeEvent::Kind::Update || live.source() != "AsterDataEngine" ||
            !live.hasRecord() || live.isLast() || part.kind() != AsterExchangeEvent::Kind::Query ||
            part.source() != "AsterTdApi" || part.error() || part.isLast() || !part.hasRecord() ||
            part.queryRecord().exchangeId != "X" ||
            last.hasRecord() || !last.isLast() || last.requestId() != 41 || last.error().code() != 17)
        {
            std::cerr << "Exchange 事件来源、查询快照或空末条错误\n";
            return 1;
        }
    }
    {
        AsterProduct original;
        const AsterProductEvent live(original);
        AsterTd::Product row;
        row.productId = "X";
        const AsterProductEvent part(&row, success, 41, false);
        row.productId.clear();
        const AsterProductEvent last(nullptr, failure, 41, true);
        if (live.kind() != AsterProductEvent::Kind::Update || live.source() != "AsterDataEngine" ||
            !live.hasRecord() || live.isLast() || part.kind() != AsterProductEvent::Kind::Query ||
            part.source() != "AsterTdApi" || part.error() || part.isLast() || !part.hasRecord() ||
            part.queryRecord().productId != "X" ||
            last.hasRecord() || !last.isLast() || last.requestId() != 41 || last.error().code() != 17)
        {
            std::cerr << "Product 事件来源、查询快照或空末条错误\n";
            return 1;
        }
    }
    {
        AsterInstrument original;
        const AsterInstrumentEvent live(original);
        AsterTd::Instrument row;
        row.instrumentId = "X";
        const AsterInstrumentEvent part(AsterInstrumentEvent::QueryMode::Classified, &row, success, 41, false);
        row.instrumentId.clear();
        const AsterInstrumentEvent last(AsterInstrumentEvent::QueryMode::Classified, nullptr, failure, 41, true);
        if (live.kind() != AsterInstrumentEvent::Kind::Update || live.source() != "AsterDataEngine" ||
            !live.hasRecord() || live.isLast() || part.kind() != AsterInstrumentEvent::Kind::Query ||
            part.source() != "AsterTdApi" || part.error() || part.isLast() || !part.hasRecord() ||
            part.queryMode() != AsterInstrumentEvent::QueryMode::Classified ||
            part.queryRecord().instrumentId != "X" ||
            last.hasRecord() || !last.isLast() || last.requestId() != 41 || last.error().code() != 17)
        {
            std::cerr << "Instrument 事件来源、查询快照或空末条错误\n";
            return 1;
        }
    }
    {
        AsterTick original;
        const AsterTickEvent live(original);
        AsterTick row;
        row.setNativeInstrumentCode("X");
        const AsterTickEvent part(&row, "CZCE", success, 41, false);
        row.clear();
        const AsterTickEvent last(nullptr, std::string(), failure, 41, true);
        if (live.kind() != AsterTickEvent::Kind::Realtime || live.source() != "AsterMarketEngine" ||
            !live.hasRecord() || live.isLast() || part.kind() != AsterTickEvent::Kind::Query ||
            part.source() != "AsterTdApi" || part.error() || part.isLast() || !part.hasRecord() ||
            part.exchangeCode() != "CZCE" || part.tick().nativeInstrumentCode() != "X" ||
            last.hasRecord() || !last.isLast() || last.requestId() != 41 || last.error().code() != 17)
        {
            std::cerr << "Tick 事件来源、查询快照或空末条错误\n";
            return 1;
        }
    }
    {
        const AsterPosition zero;
        const AsterPositionEvent position(AsterPositionEvent::Purpose::Trading, &zero, success, 8, true);
        const AsterAccountEvent account(AsterAccountEvent::Scope::Investor, nullptr, success, 9, true);
        const AsterInstrumentEvent instrument(AsterInstrumentEvent::QueryMode::Normal, nullptr, success, 10, true);
        if (!position.hasRecord() || !position.position().isEmpty() || !position.isLast() ||
            account.hasRecord() || account.error() || !account.isLast() ||
            instrument.hasRecord() || !instrument.isLast() || instrument.error())
        {
            std::cerr << "空查询成功与内容全空的记录未区分\n";
            return 1;
        }
    }
    {
        using State = AsterCtpStateEvent::State;
        using Front = AsterCtpStateEvent::Front;
        using Response = AsterCtpStateEvent::Response;
        const AsterCtpStateEvent connected(Front::Connected, 0);
        const AsterCtpStateEvent disconnected(Front::Disconnected, 4097);
        const AsterCtpStateEvent auth(Response::Authenticate, success, 11, true);
        const AsterCtpStateEvent authError(Response::Authenticate, failure, 12, true);
        const AsterCtpStateEvent logout(Response::Logout, success, 13, true);
        const AsterCtpStateEvent logoutError(Response::Logout, failure, 14, true);
        const AsterCtpStateEvent invalid(nullptr, success, 15, true);
        const AsterCtpStateEvent rejected(nullptr, failure, 16, true);
        AsterLoginResponse login;
        login.setBrokerId("9999");
        login.setUserId("U01");
        login.setTradingDate(AsterDate(2026, 12, 25));
        login.setLoginTime(AsterTime(9, 0));
        login.setFrontId(1);
        login.setSessionId(23);
        const AsterCtpStateEvent pending(&login, success, 18, false);
        const AsterCtpStateEvent logged(&login, success, 18, true);
        login.clear();
        if (connected.state() != State::TdConnected || disconnected.reason() != 4097 ||
            disconnected.state() != State::TdDisconnected || auth.state() != State::TdAuthenticated ||
            authError.state() != State::TdAuthenticationFailed || logout.state() != State::TdLoggedOut ||
            logoutError.state() != State::TdLogoutFailed || invalid.state() != State::TdLoginIncomplete ||
            rejected.state() != State::TdLoginFailed || rejected.hasLoginResponse() ||
            rejected.error().code() != 17 || pending.state() != State::TdLoggingIn ||
            logged.state() != State::TdLoggedIn || !logged.hasLoginResponse() || !logged.isLast() ||
            logged.requestId() != 18 || logged.loginResponse().sessionId() != 23 ||
            logged.source() != "AsterTdApi" || logged.category() != AsterEvent::Category::Trade)
        {
            std::cerr << "交易会话响应或状态错误\n";
            return 1;
        }
    }
    {
        AsterTd::InstrumentStatus report;
        report.instrumentStatus = AsterTd::Codes::InstrumentStatus::Continous;
        report.instrumentId = "MA705";
        report.enterTime = AsterTime(21, 0);
        report.tradingSegmentSN = 2;
        const AsterInstrumentStatusEvent status(report);
        report.instrumentId.clear();
        if (!status.hasReport() || status.source() != "AsterTdApi" || !status.instrumentCode().empty() ||
            status.previousStatus() != AsterInstrumentStatusEvent::Status::Unknown ||
            status.currentStatus() != AsterInstrumentStatusEvent::Status::Continuous ||
            !status.effectiveTime().isNull() || status.report().enterTime != AsterTime(21, 0) ||
            status.report().instrumentId != "MA705" || status.report().tradingSegmentSN != 2)
        {
            std::cerr << "原始合约状态不应补造前值或日期\n";
            return 1;
        }
    }
    {
        const AsterTradeErrorEvent local(failure);
        const AsterTradeErrorEvent response(failure, 19, true);
        if (local.source() != "AsterTradeEngine" || local.kind() != AsterTradeErrorEvent::Kind::Business ||
            response.source() != "AsterTdApi" || response.requestId() != 19 || !response.isLast() ||
            response.kind() != AsterTradeErrorEvent::Kind::Response || response.error().code() != 17)
        {
            std::cerr << "通用错误未正确关联请求\n";
            return 1;
        }
    }
    {
        using Operation = AsterOrderErrorEvent::Operation;
        const AsterOrderErrorEvent local(12345678901ULL, Operation::Insert, "42", failure);
        AsterOrderRequest request;
        request.setOrderRef("42");
        const AsterOrderErrorEvent insert(request, 12, failure);
        request.clear();
        AsterOrderAction action;
        action.setOrderRef("42");
        action.setActionFlag(Aster::ActionFlag::Delete);
        AsterOrderActionReport report;
        report.setAction(action);
        report.setRequestId(13);
        const AsterOrderErrorEvent cancel(report, failure);
        action.setActionFlag(Aster::ActionFlag::Modify);
        report.setAction(action);
        const AsterOrderErrorEvent modify(report, failure);
        AsterTd::ErrorConditionalOrder conditional;
        conditional.requestId = 14;
        conditional.errorId = 17;
        conditional.errorMsg = "柜台拒绝";
        const AsterOrderErrorEvent trigger(conditional);
        AsterTd::BatchOrderAction batch;
        batch.orderActionRef = 98;
        batch.requestId = 15;
        const AsterOrderErrorEvent batchError(batch, failure);
        const AsterOrderErrorEvent missing(Operation::Unknown, failure);
        if (!local.hasBusinessRequestId() || local.requestId() != 12345678901ULL || local.hasCtpRequestId() ||
            insert.hasBusinessRequestId() || !insert.hasCtpRequestId() || insert.ctpRequestId() != 12 ||
            !insert.insertRequest() || insert.insertRequest()->orderRef() != "42" ||
            cancel.operation() != Operation::Cancel || !cancel.actionReport() || cancel.ctpRequestId() != 13 ||
            modify.operation() != Operation::Modify || !trigger.conditionalOrder() || trigger.error().code() != 17 ||
            trigger.ctpRequestId() != 14 || batchError.operation() != Operation::Batch ||
            !batchError.batchAction() || batchError.batchAction()->orderActionRef != 98 ||
            batchError.ctpRequestId() != 15 || batchError.actionReport() || missing.hasCtpRequestId() ||
            missing.hasBusinessRequestId() || missing.source() != "AsterTdApi")
        {
            std::cerr << "委托错误来源、操作或回显错误\n";
            return 1;
        }
    }
    return 0;
}
