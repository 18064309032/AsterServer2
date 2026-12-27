#include <iostream>

#include "events/account/asterbankaccountevent.h"
#include "events/account/asterbankbalanceevent.h"
#include "events/account/asterbanktransferevent.h"
#include "events/account/astercfmmccredentialstatusevent.h"
#include "events/account/astercombinedpositiondetailevent.h"
#include "events/account/asterewarrantoffsetevent.h"
#include "events/account/asterinvestorevent.h"
#include "events/account/asterinvestorprodrcamsmarginevent.h"
#include "events/account/asterinvestorprodrulemarginevent.h"
#include "events/account/asterinvestorprodspbmdetailevent.h"
#include "events/account/asterinvestorproductgroupmarginevent.h"
#include "events/account/asterinvestunitevent.h"
#include "events/account/asterrcamsinvestorcombpositionevent.h"
#include "events/account/astersecagentaccountmapevent.h"
#include "events/account/astersecagentcheckmodeevent.h"
#include "events/account/astersecagenttradeinfoevent.h"
#include "events/account/asterspmmmarginevent.h"
#include "events/account/astertradingcodeevent.h"
#include "events/account/astertransferbankevent.h"
#include "events/account/astertransferserialevent.h"
#include "events/ctp/asterheartbeatwarningevent.h"
#include "events/ctp/asterloginverificationevent.h"
#include "events/ctp/asterpasswordupdateevent.h"
#include "events/data/asterexchangerateevent.h"
#include "events/data/asterproductgroupevent.h"
#include "events/trade/asterbrokertradingalgosevent.h"
#include "events/trade/asterbrokertradingparamsevent.h"
#include "events/trade/astercombinationactionevent.h"
#include "events/trade/astercombinationmarginparameterevent.h"
#include "events/trade/astercommissionrateevent.h"
#include "events/trade/asterexecorderevent.h"
#include "events/trade/asterforquoteevent.h"
#include "events/trade/asterinvestorportfolioconfigevent.h"
#include "events/trade/astermarginrateevent.h"
#include "events/trade/astermaxordervolumeevent.h"
#include "events/trade/asteroptioninstrtradecostevent.h"
#include "events/trade/asteroptionselfcloseevent.h"
#include "events/trade/asterorderresponseevent.h"
#include "events/trade/asterparkedorderevent.h"
#include "events/trade/asterquoteevent.h"
#include "events/trade/asterrcamscombproductinfoevent.h"
#include "events/trade/asterrcamsparameterevent.h"
#include "events/trade/asterrisksettleproductstatusevent.h"
#include "events/trade/asterruleparameterevent.h"
#include "events/trade/astersettlementconfirmevent.h"
#include "events/trade/astersettlementinfoevent.h"
#include "events/trade/asterspbmparameterevent.h"
#include "events/trade/asterspbmportfolioevent.h"
#include "events/trade/asterspmmcommoditymappingevent.h"
#include "events/trade/astertraderofferevent.h"
#include "events/trade/astertradingnoticeevent.h"

/**
 * @brief 检查交易事件的快照、业务分支和响应边界。
 *
 * @return 全部事件均符合约定时返回零。
 */
int main()
{
    const AsterError failure(17, "请求失败");
    const AsterHeartbeatWarningEvent heartbeat(9);
    if (heartbeat.elapsedSeconds() != 9 || heartbeat.source() != "AsterTdApi")
    {
        std::cerr << "心跳告警间隔错误\n";
        return 1;
    }
    {
        AsterTd::UserPasswordUpdate record;
        const AsterPasswordUpdateEvent event(&record, failure, 42, true);
        const AsterPasswordUpdateEvent last(
                static_cast<const AsterTd::UserPasswordUpdate*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.kind() != AsterPasswordUpdateEvent::Kind::User ||
            !event.userPasswordUpdate() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "密码修改回调 7 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::TradingAccountPasswordUpdate record;
        const AsterPasswordUpdateEvent event(&record, failure, 42, true);
        if (event.kind() != AsterPasswordUpdateEvent::Kind::TradingAccount ||
            !event.tradingAccountPasswordUpdate() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "密码修改回调 8 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::RspUserAuthMethod record;
        const AsterLoginVerificationEvent event(&record, failure, 42, true);
        const AsterLoginVerificationEvent last(
                static_cast<const AsterTd::RspUserAuthMethod*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.kind() != AsterLoginVerificationEvent::Kind::AuthMethod ||
            !event.authMethod() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "登录验证回调 9 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::RspGenUserCaptcha record;
        record.captchaInfo.push_back(1);
        const AsterLoginVerificationEvent event(&record, failure, 42, true);
        if (event.kind() != AsterLoginVerificationEvent::Kind::Captcha ||
            !event.captchaAvailable() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "登录验证回调 10 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::RspGenUserText record;
        const AsterLoginVerificationEvent event(&record, failure, 42, true);
        if (event.kind() != AsterLoginVerificationEvent::Kind::TextMessage ||
            !event.textMessage() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "登录验证回调 11 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterOrderRequest record;
        const AsterOrderResponseEvent event(&record, failure, 42, true);
        const AsterOrderResponseEvent last(
                static_cast<const AsterOrderRequest*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.kind() != AsterOrderResponseEvent::Kind::Insert ||
            !event.insertRequest() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "委托操作响应回调 12 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::ParkedOrder record;
        record.errorId = 27;
        const AsterParkedOrderEvent event(AsterParkedOrderEvent::Mode::Insert, &record, failure, 42, true);
        const AsterParkedOrderEvent last(
                AsterParkedOrderEvent::Mode::Insert,
                static_cast<const AsterTd::ParkedOrder*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.operation() != AsterParkedOrderEvent::Operation::Insert ||
            event.target() != AsterParkedOrderEvent::Target::Order ||
            !event.parkedOrder() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "预埋委托回调 13 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::ParkedOrderAction record;
        record.errorId = 27;
        const AsterParkedOrderEvent event(AsterParkedOrderEvent::Mode::Insert, &record, failure, 42, true);
        if (event.operation() != AsterParkedOrderEvent::Operation::Insert ||
            event.target() != AsterParkedOrderEvent::Target::Action ||
            !event.parkedOrderAction() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "预埋委托回调 14 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterOrderAction record;
        const AsterOrderResponseEvent event(&record, failure, 42, true);
        if (event.kind() != AsterOrderResponseEvent::Kind::Action ||
            !event.orderAction() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "委托操作响应回调 15 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::QryMaxOrderVolume record;
        const AsterMaxOrderVolumeEvent event(&record, failure, 42, true);
        const AsterMaxOrderVolumeEvent last(
                static_cast<const AsterTd::QryMaxOrderVolume*>(nullptr),
                AsterError(),
                42,
                true);
        if (!event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "最大报单数量回调 16 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterSettlementConfirm record;
        const AsterSettlementConfirmEvent event(
                AsterSettlementConfirmEvent::Kind::Submit,
                &record,
                failure,
                42,
                true);
        const AsterSettlementConfirmEvent last(
                AsterSettlementConfirmEvent::Kind::Submit,
                static_cast<const AsterSettlementConfirm*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.kind() != AsterSettlementConfirmEvent::Kind::Submit ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "结算确认回调 17 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::RemoveParkedOrder record;
        const AsterParkedOrderEvent event(&record, failure, 42, true);
        if (event.operation() != AsterParkedOrderEvent::Operation::Remove ||
            event.target() != AsterParkedOrderEvent::Target::Order ||
            !event.removeParkedOrder() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "预埋委托回调 18 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::RemoveParkedOrderAction record;
        const AsterParkedOrderEvent event(&record, failure, 42, true);
        if (event.operation() != AsterParkedOrderEvent::Operation::Remove ||
            event.target() != AsterParkedOrderEvent::Target::Action ||
            !event.removeParkedOrderAction() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "预埋委托回调 19 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InputExecOrder record;
        const AsterExecOrderEvent event(&record, failure, 42, true);
        const AsterExecOrderEvent last(
                static_cast<const AsterTd::InputExecOrder*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.kind() != AsterExecOrderEvent::Kind::InsertResponse ||
            !event.inputExecOrder() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "执行宣告回调 20 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InputExecOrderAction record;
        const AsterExecOrderEvent event(&record, failure, 42, true);
        if (event.kind() != AsterExecOrderEvent::Kind::ActionResponse ||
            !event.inputExecOrderAction() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 42)
        {
            std::cerr << "执行宣告回调 21 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InputForQuote record;
        const AsterForQuoteEvent event(&record, failure, 42, true);
        const AsterForQuoteEvent last(
                static_cast<const AsterTd::InputForQuote*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.kind() != AsterForQuoteEvent::Kind::InsertResponse ||
            !event.inputForQuote() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "询价回调 22 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InputQuote record;
        const AsterQuoteEvent event(&record, failure, 42, true);
        const AsterQuoteEvent last(
                static_cast<const AsterTd::InputQuote*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.kind() != AsterQuoteEvent::Kind::InsertResponse ||
            !event.inputQuote() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "报价回调 23 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InputQuoteAction record;
        const AsterQuoteEvent event(&record, failure, 42, true);
        if (event.kind() != AsterQuoteEvent::Kind::ActionResponse ||
            !event.inputQuoteAction() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 42)
        {
            std::cerr << "报价回调 24 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InputBatchOrderAction record;
        const AsterOrderResponseEvent event(&record, failure, 42, true);
        if (event.kind() != AsterOrderResponseEvent::Kind::Batch ||
            !event.batchAction() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "委托操作响应回调 25 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InputOptionSelfClose record;
        const AsterOptionSelfCloseEvent event(&record, failure, 42, true);
        const AsterOptionSelfCloseEvent last(
                static_cast<const AsterTd::InputOptionSelfClose*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.kind() != AsterOptionSelfCloseEvent::Kind::InsertResponse ||
            !event.inputOptionSelfClose() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "期权自对冲回调 26 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InputOptionSelfCloseAction record;
        const AsterOptionSelfCloseEvent event(&record, failure, 42, true);
        if (event.kind() != AsterOptionSelfCloseEvent::Kind::ActionResponse ||
            !event.inputOptionSelfCloseAction() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 42)
        {
            std::cerr << "期权自对冲回调 27 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InputCombAction record;
        const AsterCombinationActionEvent event(&record, failure, 42, true);
        const AsterCombinationActionEvent last(
                static_cast<const AsterTd::InputCombAction*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.kind() != AsterCombinationActionEvent::Kind::InsertResponse ||
            !event.inputCombAction() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "组合申请回调 28 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterInvestor record;
        record.setInvestorId("I9");
        record.setIdCardNumber("X");
        const AsterInvestorEvent event(&record, failure, 42, true);
        record.setInvestorId("I2");
        const AsterInvestorEvent last(static_cast<const AsterInvestor*>(nullptr), AsterError(), 42, true);
        if (event.investor().investorId() != "I9" ||
            !event.investor().idCardNumber().empty() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "投资者回调 33 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::TradingCode record;
        const AsterTradingCodeEvent event(&record, failure, 42, true);
        const AsterTradingCodeEvent last(
                static_cast<const AsterTd::TradingCode*>(nullptr),
                AsterError(),
                42,
                true);
        if (!event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "交易编码回调 34 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InstrumentMarginRate record;
        const AsterMarginRateEvent event(&record, failure, 42, true);
        const AsterMarginRateEvent last(
                static_cast<const AsterTd::InstrumentMarginRate*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.kind() != AsterMarginRateEvent::Kind::Investor ||
            !event.instrumentMarginRate() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "保证金率回调 35 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InstrumentCommissionRate record;
        const AsterCommissionRateEvent event(&record, failure, 42, true);
        const AsterCommissionRateEvent last(
                static_cast<const AsterTd::InstrumentCommissionRate*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.kind() != AsterCommissionRateEvent::Kind::Instrument ||
            !event.instrumentCommissionRate() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "手续费率回调 36 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::TraderOffer record;
        const AsterTraderOfferEvent event(&record, failure, 42, true);
        const AsterTraderOfferEvent last(
                static_cast<const AsterTd::TraderOffer*>(nullptr),
                AsterError(),
                42,
                true);
        if (!event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "交易员报盘机回调 41 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterSettlementInfo record;
        const AsterSettlementInfoEvent event(&record, failure, 42, true);
        const AsterSettlementInfoEvent last(
                static_cast<const AsterSettlementInfo*>(nullptr),
                AsterError(),
                42,
                true);
        if (!event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "结算单片段回调 42 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::TransferBank record;
        const AsterTransferBankEvent event(&record, failure, 42, true);
        const AsterTransferBankEvent last(
                static_cast<const AsterTd::TransferBank*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.kind() != AsterTransferBankEvent::Kind::Transfer ||
            !event.transferBank() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "转账银行回调 43 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::Notice record;
        const AsterTradingNoticeEvent event(&record, failure, 42, true);
        const AsterTradingNoticeEvent last(
                static_cast<const AsterTd::Notice*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.kind() != AsterTradingNoticeEvent::Kind::ClientNotice ||
            !event.notice() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "交易通知回调 45 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterSettlementConfirm record;
        const AsterSettlementConfirmEvent event(
                AsterSettlementConfirmEvent::Kind::Query,
                &record,
                failure,
                42,
                true);
        if (event.kind() != AsterSettlementConfirmEvent::Kind::Query ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "结算确认回调 46 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InvestorPositionCombineDetail record;
        const AsterCombinedPositionDetailEvent event(&record, failure, 42, true);
        const AsterCombinedPositionDetailEvent last(
                static_cast<const AsterTd::InvestorPositionCombineDetail*>(nullptr),
                AsterError(),
                42,
                true);
        if (!event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "组合持仓明细回调 47 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::CFMMCTradingAccountKey record;
        const AsterCfmmcCredentialStatusEvent event(&record, failure, 42, true);
        const AsterCfmmcCredentialStatusEvent last(
                static_cast<const AsterTd::CFMMCTradingAccountKey*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.kind() != AsterCfmmcCredentialStatusEvent::Kind::KeyQuery ||
            !event.keyStatus() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "监控中心凭据状态回调 48 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::EWarrantOffset record;
        const AsterEWarrantOffsetEvent event(&record, failure, 42, true);
        const AsterEWarrantOffsetEvent last(
                static_cast<const AsterTd::EWarrantOffset*>(nullptr),
                AsterError(),
                42,
                true);
        if (!event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "仓单折抵回调 49 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InvestorProductGroupMargin record;
        const AsterInvestorProductGroupMarginEvent event(&record, failure, 42, true);
        const AsterInvestorProductGroupMarginEvent last(
                static_cast<const AsterTd::InvestorProductGroupMargin*>(nullptr),
                AsterError(),
                42,
                true);
        if (!event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "投资者产品组保证金回调 50 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::ExchangeMarginRate record;
        const AsterMarginRateEvent event(&record, failure, 42, true);
        if (event.kind() != AsterMarginRateEvent::Kind::Exchange ||
            !event.exchangeMarginRate() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "保证金率回调 51 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::ExchangeMarginRateAdjust record;
        const AsterMarginRateEvent event(&record, failure, 42, true);
        if (event.kind() != AsterMarginRateEvent::Kind::ExchangeAdjustment ||
            !event.exchangeMarginRateAdjust() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "保证金率回调 52 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::ExchangeRate record;
        const AsterExchangeRateEvent event(&record, failure, 42, true);
        const AsterExchangeRateEvent last(
                static_cast<const AsterTd::ExchangeRate*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.kind() != AsterExchangeRateEvent::Kind::Currency ||
            !event.exchangeRate() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "汇率回调 53 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::SecAgentACIDMap record;
        const AsterSecAgentAccountMapEvent event(&record, failure, 42, true);
        const AsterSecAgentAccountMapEvent last(
                static_cast<const AsterTd::SecAgentACIDMap*>(nullptr),
                AsterError(),
                42,
                true);
        if (!event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "二级代理账户映射回调 54 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::ProductExchRate record;
        const AsterExchangeRateEvent event(&record, failure, 42, true);
        if (event.kind() != AsterExchangeRateEvent::Kind::Product ||
            !event.productExchRate() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "汇率回调 55 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::ProductGroup record;
        const AsterProductGroupEvent event(&record, failure, 42, true);
        const AsterProductGroupEvent last(
                static_cast<const AsterTd::ProductGroup*>(nullptr),
                AsterError(),
                42,
                true);
        if (!event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "产品组回调 56 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::MMInstrumentCommissionRate record;
        const AsterCommissionRateEvent event(&record, failure, 42, true);
        if (event.kind() != AsterCommissionRateEvent::Kind::MarketMakerInstrument ||
            !event.marketMakerInstrumentRate() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "手续费率回调 57 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::MMOptionInstrCommRate record;
        const AsterCommissionRateEvent event(&record, failure, 42, true);
        if (event.kind() != AsterCommissionRateEvent::Kind::MarketMakerOption ||
            !event.marketMakerOptionRate() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "手续费率回调 58 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InstrumentOrderCommRate record;
        const AsterCommissionRateEvent event(&record, failure, 42, true);
        if (event.kind() != AsterCommissionRateEvent::Kind::OrderAction ||
            !event.instrumentOrderCommRate() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "手续费率回调 59 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::SecAgentCheckMode record;
        const AsterSecAgentCheckModeEvent event(&record, failure, 42, true);
        const AsterSecAgentCheckModeEvent last(
                static_cast<const AsterTd::SecAgentCheckMode*>(nullptr),
                AsterError(),
                42,
                true);
        if (!event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "二级代理资金校验模式回调 61 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::SecAgentTradeInfo record;
        const AsterSecAgentTradeInfoEvent event(&record, failure, 42, true);
        const AsterSecAgentTradeInfoEvent last(
                static_cast<const AsterTd::SecAgentTradeInfo*>(nullptr),
                AsterError(),
                42,
                true);
        if (!event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "二级代理交易信息回调 62 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::OptionInstrTradeCost record;
        const AsterOptionInstrTradeCostEvent event(&record, failure, 42, true);
        const AsterOptionInstrTradeCostEvent last(
                static_cast<const AsterTd::OptionInstrTradeCost*>(nullptr),
                AsterError(),
                42,
                true);
        if (!event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "期权交易成本回调 63 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::OptionInstrCommRate record;
        const AsterCommissionRateEvent event(&record, failure, 42, true);
        if (event.kind() != AsterCommissionRateEvent::Kind::Option ||
            !event.optionInstrCommRate() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "手续费率回调 64 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::ExecOrder record;
        const AsterExecOrderEvent event(&record, failure, 42, true);
        if (event.kind() != AsterExecOrderEvent::Kind::Query ||
            !event.execOrder() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 42)
        {
            std::cerr << "执行宣告回调 65 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::ForQuote record;
        const AsterForQuoteEvent event(&record, failure, 42, true);
        if (event.kind() != AsterForQuoteEvent::Kind::Query ||
            !event.forQuote() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 42)
        {
            std::cerr << "询价回调 66 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::Quote record;
        const AsterQuoteEvent event(&record, failure, 42, true);
        if (event.kind() != AsterQuoteEvent::Kind::Query ||
            !event.quote() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 42)
        {
            std::cerr << "报价回调 67 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::OptionSelfClose record;
        const AsterOptionSelfCloseEvent event(&record, failure, 42, true);
        if (event.kind() != AsterOptionSelfCloseEvent::Kind::Query ||
            !event.optionSelfClose() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 42)
        {
            std::cerr << "期权自对冲回调 68 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InvestUnit record;
        const AsterInvestUnitEvent event(&record, failure, 42, true);
        const AsterInvestUnitEvent last(
                static_cast<const AsterTd::InvestUnit*>(nullptr),
                AsterError(),
                42,
                true);
        if (!event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "投资单元回调 69 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::CombInstrumentGuard record;
        const AsterCombinationMarginParameterEvent event(&record, failure, 42, true);
        const AsterCombinationMarginParameterEvent last(
                static_cast<const AsterTd::CombInstrumentGuard*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.kind() != AsterCombinationMarginParameterEvent::Kind::Guard ||
            !event.combInstrumentGuard() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "组合合约保证金参数回调 70 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::CombAction record;
        const AsterCombinationActionEvent event(&record, failure, 42, true);
        if (event.kind() != AsterCombinationActionEvent::Kind::Query ||
            !event.combAction() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 42)
        {
            std::cerr << "组合申请回调 71 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::TransferSerial record;
        record.errorId = 27;
        const AsterTransferSerialEvent event(&record, failure, 42, true);
        const AsterTransferSerialEvent last(
                static_cast<const AsterTd::TransferSerial*>(nullptr),
                AsterError(),
                42,
                true);
        if (!event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "银期转账流水回调 72 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::Accountregister record;
        const AsterBankAccountEvent event(&record, failure, 42, true);
        const AsterBankAccountEvent last(
                static_cast<const AsterTd::Accountregister*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.kind() != AsterBankAccountEvent::Kind::Registration ||
            !event.registration() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "银期账户回调 73 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::Bulletin record;
        const AsterTradingNoticeEvent event(&record);
        if (event.kind() != AsterTradingNoticeEvent::Kind::Bulletin ||
            !event.bulletin() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 0 ||
            event.hasRequestId())
        {
            std::cerr << "交易通知回调 80 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::TradingNoticeInfo record;
        const AsterTradingNoticeEvent event(&record);
        if (event.kind() != AsterTradingNoticeEvent::Kind::Realtime ||
            !event.tradingNoticeInfo() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 0 ||
            event.hasRequestId())
        {
            std::cerr << "交易通知回调 81 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::ExecOrder record;
        record.requestId = 63;
        const AsterExecOrderEvent event(&record);
        if (event.kind() != AsterExecOrderEvent::Kind::Realtime ||
            !event.execOrder() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 0 ||
            !event.hasRequestId() ||
            event.requestId() != 63)
        {
            std::cerr << "执行宣告回调 83 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InputExecOrder record;
        record.requestId = 63;
        const AsterExecOrderEvent event(&record, failure);
        if (event.kind() != AsterExecOrderEvent::Kind::InsertError ||
            !event.inputExecOrder() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 63)
        {
            std::cerr << "执行宣告回调 84 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::ExecOrderAction record;
        record.requestId = 63;
        const AsterExecOrderEvent event(&record, failure);
        if (event.kind() != AsterExecOrderEvent::Kind::ActionError ||
            !event.execOrderAction() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 63)
        {
            std::cerr << "执行宣告回调 85 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InputForQuote record;
        const AsterForQuoteEvent event(&record, failure);
        if (event.kind() != AsterForQuoteEvent::Kind::InsertError ||
            !event.inputForQuote() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 17 ||
            event.hasRequestId())
        {
            std::cerr << "询价回调 86 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::Quote record;
        record.requestId = 63;
        const AsterQuoteEvent event(&record);
        if (event.kind() != AsterQuoteEvent::Kind::Realtime ||
            !event.quote() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 0 ||
            !event.hasRequestId() ||
            event.requestId() != 63)
        {
            std::cerr << "报价回调 87 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InputQuote record;
        record.requestId = 63;
        const AsterQuoteEvent event(&record, failure);
        if (event.kind() != AsterQuoteEvent::Kind::InsertError ||
            !event.inputQuote() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 63)
        {
            std::cerr << "报价回调 88 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::QuoteAction record;
        record.requestId = 63;
        const AsterQuoteEvent event(&record, failure);
        if (event.kind() != AsterQuoteEvent::Kind::ActionError ||
            !event.quoteAction() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 63)
        {
            std::cerr << "报价回调 89 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::ForQuoteRsp record;
        const AsterForQuoteEvent event(&record);
        if (event.kind() != AsterForQuoteEvent::Kind::Inquiry ||
            !event.forQuoteRsp() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 0 ||
            event.hasRequestId())
        {
            std::cerr << "询价回调 90 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::CFMMCTradingAccountToken record;
        const AsterCfmmcCredentialStatusEvent event(&record);
        if (event.kind() != AsterCfmmcCredentialStatusEvent::Kind::TokenReport ||
            !event.tokenStatus() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 0 ||
            event.hasRequestId())
        {
            std::cerr << "监控中心凭据状态回调 91 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::OptionSelfClose record;
        record.requestId = 63;
        const AsterOptionSelfCloseEvent event(&record);
        if (event.kind() != AsterOptionSelfCloseEvent::Kind::Realtime ||
            !event.optionSelfClose() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 0 ||
            !event.hasRequestId() ||
            event.requestId() != 63)
        {
            std::cerr << "期权自对冲回调 93 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InputOptionSelfClose record;
        record.requestId = 63;
        const AsterOptionSelfCloseEvent event(&record, failure);
        if (event.kind() != AsterOptionSelfCloseEvent::Kind::InsertError ||
            !event.inputOptionSelfClose() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 63)
        {
            std::cerr << "期权自对冲回调 94 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::OptionSelfCloseAction record;
        record.requestId = 63;
        const AsterOptionSelfCloseEvent event(&record, failure);
        if (event.kind() != AsterOptionSelfCloseEvent::Kind::ActionError ||
            !event.optionSelfCloseAction() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 63)
        {
            std::cerr << "期权自对冲回调 95 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::CombAction record;
        const AsterCombinationActionEvent event(&record);
        if (event.kind() != AsterCombinationActionEvent::Kind::Realtime ||
            !event.combAction() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 0 ||
            event.hasRequestId())
        {
            std::cerr << "组合申请回调 96 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InputCombAction record;
        const AsterCombinationActionEvent event(&record, failure);
        if (event.kind() != AsterCombinationActionEvent::Kind::InsertError ||
            !event.inputCombAction() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 17 ||
            event.hasRequestId())
        {
            std::cerr << "组合申请回调 97 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::ContractBank record;
        const AsterTransferBankEvent event(&record, failure, 42, true);
        if (event.kind() != AsterTransferBankEvent::Kind::Contract ||
            !event.contractBank() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "转账银行回调 98 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::ParkedOrder record;
        record.errorId = 27;
        const AsterParkedOrderEvent event(AsterParkedOrderEvent::Mode::Query, &record, failure, 42, true);
        if (event.operation() != AsterParkedOrderEvent::Operation::Query ||
            event.target() != AsterParkedOrderEvent::Target::Order ||
            !event.parkedOrder() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "预埋委托回调 99 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::ParkedOrderAction record;
        record.errorId = 27;
        const AsterParkedOrderEvent event(AsterParkedOrderEvent::Mode::Query, &record, failure, 42, true);
        if (event.operation() != AsterParkedOrderEvent::Operation::Query ||
            event.target() != AsterParkedOrderEvent::Target::Action ||
            !event.parkedOrderAction() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "预埋委托回调 100 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::TradingNotice record;
        const AsterTradingNoticeEvent event(&record, failure, 42, true);
        if (event.kind() != AsterTradingNoticeEvent::Kind::Query ||
            !event.tradingNotice() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 42)
        {
            std::cerr << "交易通知回调 101 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::BrokerTradingParams record;
        const AsterBrokerTradingParamsEvent event(&record, failure, 42, true);
        const AsterBrokerTradingParamsEvent last(
                static_cast<const AsterTd::BrokerTradingParams*>(nullptr),
                AsterError(),
                42,
                true);
        if (!event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "经纪公司交易参数回调 102 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::BrokerTradingAlgos record;
        const AsterBrokerTradingAlgosEvent event(&record, failure, 42, true);
        const AsterBrokerTradingAlgosEvent last(
                static_cast<const AsterTd::BrokerTradingAlgos*>(nullptr),
                AsterError(),
                42,
                true);
        if (!event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "经纪公司交易算法回调 103 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::QueryCFMMCTradingAccountToken record;
        const AsterCfmmcCredentialStatusEvent event(&record, failure, 42, true);
        if (event.kind() != AsterCfmmcCredentialStatusEvent::Kind::TokenResponse ||
            !event.tokenRequest() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 42)
        {
            std::cerr << "监控中心凭据状态回调 104 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::RspTransfer record;
        record.requestId = 63;
        record.errorId = 27;
        record.bankSerial = "001";
        const AsterBankTransferEvent event(
                AsterBankTransferEvent::Direction::BankToFuture,
                AsterBankTransferEvent::Initiator::Bank,
                &record);
        record.bankSerial.clear();
        if (event.direction() != AsterBankTransferEvent::Direction::BankToFuture ||
            event.initiator() != AsterBankTransferEvent::Initiator::Bank ||
            event.operation() != AsterBankTransferEvent::Operation::Transfer ||
            event.stage() != AsterBankTransferEvent::Stage::Report ||
            !event.transferReport() || event.transferReport()->bankSerial != "001" ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 27 ||
            !event.hasRequestId() ||
            event.requestId() != 63)
        {
            std::cerr << "银期转账回调 105 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::RspTransfer record;
        record.requestId = 63;
        record.errorId = 27;
        const AsterBankTransferEvent event(
                AsterBankTransferEvent::Direction::FutureToBank,
                AsterBankTransferEvent::Initiator::Bank,
                &record);
        if (event.direction() != AsterBankTransferEvent::Direction::FutureToBank ||
            event.initiator() != AsterBankTransferEvent::Initiator::Bank ||
            event.operation() != AsterBankTransferEvent::Operation::Transfer ||
            event.stage() != AsterBankTransferEvent::Stage::Report ||
            !event.transferReport() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 27 ||
            !event.hasRequestId() ||
            event.requestId() != 63)
        {
            std::cerr << "银期转账回调 106 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::RspRepeal record;
        record.requestId = 63;
        record.errorId = 27;
        const AsterBankTransferEvent event(
                AsterBankTransferEvent::Direction::BankToFuture,
                AsterBankTransferEvent::RepealSource::Bank,
                &record);
        if (event.direction() != AsterBankTransferEvent::Direction::BankToFuture ||
            event.initiator() != AsterBankTransferEvent::Initiator::Bank ||
            event.operation() != AsterBankTransferEvent::Operation::Repeal ||
            event.stage() != AsterBankTransferEvent::Stage::Report ||
            !event.repealReport() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 27 ||
            !event.hasRequestId() ||
            event.requestId() != 63)
        {
            std::cerr << "银期转账回调 107 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::RspRepeal record;
        record.requestId = 63;
        record.errorId = 27;
        const AsterBankTransferEvent event(
                AsterBankTransferEvent::Direction::FutureToBank,
                AsterBankTransferEvent::RepealSource::Bank,
                &record);
        if (event.direction() != AsterBankTransferEvent::Direction::FutureToBank ||
            event.initiator() != AsterBankTransferEvent::Initiator::Bank ||
            event.operation() != AsterBankTransferEvent::Operation::Repeal ||
            event.stage() != AsterBankTransferEvent::Stage::Report ||
            !event.repealReport() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 27 ||
            !event.hasRequestId() ||
            event.requestId() != 63)
        {
            std::cerr << "银期转账回调 108 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::RspTransfer record;
        record.requestId = 63;
        record.errorId = 27;
        const AsterBankTransferEvent event(
                AsterBankTransferEvent::Direction::BankToFuture,
                AsterBankTransferEvent::Initiator::Future,
                &record);
        if (event.direction() != AsterBankTransferEvent::Direction::BankToFuture ||
            event.initiator() != AsterBankTransferEvent::Initiator::Future ||
            event.operation() != AsterBankTransferEvent::Operation::Transfer ||
            event.stage() != AsterBankTransferEvent::Stage::Report ||
            !event.transferReport() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 27 ||
            !event.hasRequestId() ||
            event.requestId() != 63)
        {
            std::cerr << "银期转账回调 109 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::RspTransfer record;
        record.requestId = 63;
        record.errorId = 27;
        const AsterBankTransferEvent event(
                AsterBankTransferEvent::Direction::FutureToBank,
                AsterBankTransferEvent::Initiator::Future,
                &record);
        if (event.direction() != AsterBankTransferEvent::Direction::FutureToBank ||
            event.initiator() != AsterBankTransferEvent::Initiator::Future ||
            event.operation() != AsterBankTransferEvent::Operation::Transfer ||
            event.stage() != AsterBankTransferEvent::Stage::Report ||
            !event.transferReport() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 27 ||
            !event.hasRequestId() ||
            event.requestId() != 63)
        {
            std::cerr << "银期转账回调 110 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::RspRepeal record;
        record.requestId = 63;
        record.errorId = 27;
        const AsterBankTransferEvent event(
                AsterBankTransferEvent::Direction::BankToFuture,
                AsterBankTransferEvent::RepealSource::FutureManual,
                &record);
        if (event.direction() != AsterBankTransferEvent::Direction::BankToFuture ||
            event.initiator() != AsterBankTransferEvent::Initiator::Future ||
            event.operation() != AsterBankTransferEvent::Operation::ManualRepeal ||
            event.stage() != AsterBankTransferEvent::Stage::Report ||
            !event.repealReport() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 27 ||
            !event.hasRequestId() ||
            event.requestId() != 63)
        {
            std::cerr << "银期转账回调 111 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::RspRepeal record;
        record.requestId = 63;
        record.errorId = 27;
        const AsterBankTransferEvent event(
                AsterBankTransferEvent::Direction::FutureToBank,
                AsterBankTransferEvent::RepealSource::FutureManual,
                &record);
        if (event.direction() != AsterBankTransferEvent::Direction::FutureToBank ||
            event.initiator() != AsterBankTransferEvent::Initiator::Future ||
            event.operation() != AsterBankTransferEvent::Operation::ManualRepeal ||
            event.stage() != AsterBankTransferEvent::Stage::Report ||
            !event.repealReport() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 27 ||
            !event.hasRequestId() ||
            event.requestId() != 63)
        {
            std::cerr << "银期转账回调 112 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::NotifyQueryAccount record;
        record.requestId = 63;
        record.errorId = 27;
        const AsterBankBalanceEvent event(&record);
        if (event.kind() != AsterBankBalanceEvent::Kind::Report ||
            !event.notifyQueryAccount() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 27 ||
            !event.hasRequestId() ||
            event.requestId() != 63)
        {
            std::cerr << "银行余额回调 113 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::ReqTransfer record;
        record.requestId = 63;
        const AsterBankTransferEvent event(
                AsterBankTransferEvent::Direction::BankToFuture,
                &record,
                failure);
        if (event.direction() != AsterBankTransferEvent::Direction::BankToFuture ||
            event.initiator() != AsterBankTransferEvent::Initiator::Future ||
            event.operation() != AsterBankTransferEvent::Operation::Transfer ||
            event.stage() != AsterBankTransferEvent::Stage::Error ||
            !event.transferRequest() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 63)
        {
            std::cerr << "银期转账回调 114 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::ReqTransfer record;
        record.requestId = 63;
        const AsterBankTransferEvent event(
                AsterBankTransferEvent::Direction::FutureToBank,
                &record,
                failure);
        if (event.direction() != AsterBankTransferEvent::Direction::FutureToBank ||
            event.initiator() != AsterBankTransferEvent::Initiator::Future ||
            event.operation() != AsterBankTransferEvent::Operation::Transfer ||
            event.stage() != AsterBankTransferEvent::Stage::Error ||
            !event.transferRequest() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 63)
        {
            std::cerr << "银期转账回调 115 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::ReqRepeal record;
        record.requestId = 63;
        const AsterBankTransferEvent event(
                AsterBankTransferEvent::Direction::BankToFuture,
                &record,
                failure);
        if (event.direction() != AsterBankTransferEvent::Direction::BankToFuture ||
            event.initiator() != AsterBankTransferEvent::Initiator::Future ||
            event.operation() != AsterBankTransferEvent::Operation::ManualRepeal ||
            event.stage() != AsterBankTransferEvent::Stage::Error ||
            !event.repealRequest() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 63)
        {
            std::cerr << "银期转账回调 116 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::ReqRepeal record;
        record.requestId = 63;
        const AsterBankTransferEvent event(
                AsterBankTransferEvent::Direction::FutureToBank,
                &record,
                failure);
        if (event.direction() != AsterBankTransferEvent::Direction::FutureToBank ||
            event.initiator() != AsterBankTransferEvent::Initiator::Future ||
            event.operation() != AsterBankTransferEvent::Operation::ManualRepeal ||
            event.stage() != AsterBankTransferEvent::Stage::Error ||
            !event.repealRequest() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 63)
        {
            std::cerr << "银期转账回调 117 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::ReqQueryAccount record;
        record.requestId = 63;
        const AsterBankBalanceEvent event(&record, failure);
        if (event.kind() != AsterBankBalanceEvent::Kind::Error ||
            !event.reqQueryAccount() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 63)
        {
            std::cerr << "银行余额回调 118 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::RspRepeal record;
        record.requestId = 63;
        record.errorId = 27;
        const AsterBankTransferEvent event(
                AsterBankTransferEvent::Direction::BankToFuture,
                AsterBankTransferEvent::RepealSource::Future,
                &record);
        if (event.direction() != AsterBankTransferEvent::Direction::BankToFuture ||
            event.initiator() != AsterBankTransferEvent::Initiator::Future ||
            event.operation() != AsterBankTransferEvent::Operation::Repeal ||
            event.stage() != AsterBankTransferEvent::Stage::Report ||
            !event.repealReport() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 27 ||
            !event.hasRequestId() ||
            event.requestId() != 63)
        {
            std::cerr << "银期转账回调 119 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::RspRepeal record;
        record.requestId = 63;
        record.errorId = 27;
        const AsterBankTransferEvent event(
                AsterBankTransferEvent::Direction::FutureToBank,
                AsterBankTransferEvent::RepealSource::Future,
                &record);
        if (event.direction() != AsterBankTransferEvent::Direction::FutureToBank ||
            event.initiator() != AsterBankTransferEvent::Initiator::Future ||
            event.operation() != AsterBankTransferEvent::Operation::Repeal ||
            event.stage() != AsterBankTransferEvent::Stage::Report ||
            !event.repealReport() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 27 ||
            !event.hasRequestId() ||
            event.requestId() != 63)
        {
            std::cerr << "银期转账回调 120 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::ReqTransfer record;
        const AsterBankTransferEvent event(
                AsterBankTransferEvent::Direction::BankToFuture,
                &record,
                failure,
                42,
                true);
        const AsterBankTransferEvent last(
                AsterBankTransferEvent::Direction::BankToFuture,
                static_cast<const AsterTd::ReqTransfer*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.direction() != AsterBankTransferEvent::Direction::BankToFuture ||
            event.initiator() != AsterBankTransferEvent::Initiator::Future ||
            event.operation() != AsterBankTransferEvent::Operation::Transfer ||
            event.stage() != AsterBankTransferEvent::Stage::Response ||
            !event.transferRequest() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "银期转账回调 121 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::ReqTransfer record;
        const AsterBankTransferEvent event(
                AsterBankTransferEvent::Direction::FutureToBank,
                &record,
                failure,
                42,
                true);
        if (event.direction() != AsterBankTransferEvent::Direction::FutureToBank ||
            event.initiator() != AsterBankTransferEvent::Initiator::Future ||
            event.operation() != AsterBankTransferEvent::Operation::Transfer ||
            event.stage() != AsterBankTransferEvent::Stage::Response ||
            !event.transferRequest() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 42)
        {
            std::cerr << "银期转账回调 122 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::ReqQueryAccount record;
        const AsterBankBalanceEvent event(&record, failure, 42, true);
        const AsterBankBalanceEvent last(
                static_cast<const AsterTd::ReqQueryAccount*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.kind() != AsterBankBalanceEvent::Kind::Response ||
            !event.reqQueryAccount() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            !event.hasRequestId() ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "银行余额回调 123 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::OpenAccount record;
        record.errorId = 27;
        const AsterBankAccountEvent event(&record);
        if (event.kind() != AsterBankAccountEvent::Kind::Open ||
            !event.openAccount() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 27 ||
            event.hasRequestId())
        {
            std::cerr << "银期账户回调 124 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::CancelAccount record;
        record.errorId = 27;
        const AsterBankAccountEvent event(&record);
        if (event.kind() != AsterBankAccountEvent::Kind::Cancel ||
            !event.cancelAccount() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 27 ||
            event.hasRequestId())
        {
            std::cerr << "银期账户回调 125 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::ChangeAccount record;
        record.errorId = 27;
        const AsterBankAccountEvent event(&record);
        if (event.kind() != AsterBankAccountEvent::Kind::Change ||
            !event.changeAccount() ||
            !event.hasRecord() ||
            event.isLast() ||
            event.error().code() != 27 ||
            event.hasRequestId())
        {
            std::cerr << "银期账户回调 126 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::CombPromotionParam record;
        const AsterCombinationMarginParameterEvent event(&record, failure, 42, true);
        if (event.kind() != AsterCombinationMarginParameterEvent::Kind::Promotion ||
            !event.combPromotionParam() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "组合合约保证金参数回调 128 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::RiskSettleProductStatus record;
        const AsterRiskSettleProductStatusEvent event(&record, failure, 42, true);
        const AsterRiskSettleProductStatusEvent last(
                static_cast<const AsterTd::RiskSettleProductStatus*>(nullptr),
                AsterError(),
                42,
                true);
        if (!event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "风险结算产品状态回调 130 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::SPBMFutureParameter record;
        const AsterSpbmParameterEvent event(&record, failure, 42, true);
        const AsterSpbmParameterEvent last(
                static_cast<const AsterTd::SPBMFutureParameter*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.kind() != AsterSpbmParameterEvent::Kind::Future ||
            !event.spbmFutureParameter() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "SPBM参数回调 131 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::SPBMOptionParameter record;
        const AsterSpbmParameterEvent event(&record, failure, 42, true);
        if (event.kind() != AsterSpbmParameterEvent::Kind::Option ||
            !event.spbmOptionParameter() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "SPBM参数回调 132 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::SPBMIntraParameter record;
        const AsterSpbmParameterEvent event(&record, failure, 42, true);
        if (event.kind() != AsterSpbmParameterEvent::Kind::Intra ||
            !event.spbmIntraParameter() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "SPBM参数回调 133 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::SPBMInterParameter record;
        const AsterSpbmParameterEvent event(&record, failure, 42, true);
        if (event.kind() != AsterSpbmParameterEvent::Kind::Inter ||
            !event.spbmInterParameter() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "SPBM参数回调 134 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::SPBMPortfDefinition record;
        const AsterSpbmPortfolioEvent event(&record, failure, 42, true);
        const AsterSpbmPortfolioEvent last(
                static_cast<const AsterTd::SPBMPortfDefinition*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.kind() != AsterSpbmPortfolioEvent::Kind::Definition ||
            !event.spbmPortfDefinition() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "SPBM组合定义与选择回调 135 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::SPBMInvestorPortfDef record;
        const AsterSpbmPortfolioEvent event(&record, failure, 42, true);
        if (event.kind() != AsterSpbmPortfolioEvent::Kind::InvestorSelection ||
            !event.spbmInvestorPortfDef() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "SPBM组合定义与选择回调 136 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InvestorPortfMarginRatio record;
        const AsterInvestorPortfolioConfigEvent event(&record, failure, 42, true);
        const AsterInvestorPortfolioConfigEvent last(
                static_cast<const AsterTd::InvestorPortfMarginRatio*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.kind() != AsterInvestorPortfolioConfigEvent::Kind::MarginRatio ||
            !event.investorPortfMarginRatio() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "投资者组合保证金配置回调 137 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InvestorProdSPBMDetail record;
        const AsterInvestorProdSpbmDetailEvent event(&record, failure, 42, true);
        const AsterInvestorProdSpbmDetailEvent last(
                static_cast<const AsterTd::InvestorProdSPBMDetail*>(nullptr),
                AsterError(),
                42,
                true);
        if (!event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "投资者产品SPBM明细回调 138 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InvestorCommoditySPMMMargin record;
        const AsterSpmmMarginEvent event(&record, failure, 42, true);
        const AsterSpmmMarginEvent last(
                static_cast<const AsterTd::InvestorCommoditySPMMMargin*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.kind() != AsterSpmmMarginEvent::Kind::Commodity ||
            !event.investorCommoditySpmmMargin() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "SPMM保证金回调 139 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InvestorCommodityGroupSPMMMargin record;
        const AsterSpmmMarginEvent event(&record, failure, 42, true);
        if (event.kind() != AsterSpmmMarginEvent::Kind::CommodityGroup ||
            !event.investorCommodityGroupSpmmMargin() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "SPMM保证金回调 140 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::SPMMInstParam record;
        const AsterSpmmCommodityMappingEvent event(&record, failure, 42, true);
        const AsterSpmmCommodityMappingEvent last(
                static_cast<const AsterTd::SPMMInstParam*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.kind() != AsterSpmmCommodityMappingEvent::Kind::Instrument ||
            !event.spmmInstParam() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "SPMM商品归属回调 141 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::SPMMProductParam record;
        const AsterSpmmCommodityMappingEvent event(&record, failure, 42, true);
        if (event.kind() != AsterSpmmCommodityMappingEvent::Kind::Product ||
            !event.spmmProductParam() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "SPMM商品归属回调 142 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::SPBMAddOnInterParameter record;
        const AsterSpbmParameterEvent event(&record, failure, 42, true);
        if (event.kind() != AsterSpbmParameterEvent::Kind::AdditionalInter ||
            !event.spbmAddOnInterParameter() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "SPBM参数回调 143 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::RCAMSCombProductInfo record;
        const AsterRcamsCombProductInfoEvent event(&record, failure, 42, true);
        const AsterRcamsCombProductInfoEvent last(
                static_cast<const AsterTd::RCAMSCombProductInfo*>(nullptr),
                AsterError(),
                42,
                true);
        if (!event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "RCAMS组合产品回调 144 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::RCAMSInstrParameter record;
        const AsterRcamsParameterEvent event(&record, failure, 42, true);
        const AsterRcamsParameterEvent last(
                static_cast<const AsterTd::RCAMSInstrParameter*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.kind() != AsterRcamsParameterEvent::Kind::Instrument ||
            !event.rcamsInstrParameter() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "RCAMS参数回调 145 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::RCAMSIntraParameter record;
        const AsterRcamsParameterEvent event(&record, failure, 42, true);
        if (event.kind() != AsterRcamsParameterEvent::Kind::Intra ||
            !event.rcamsIntraParameter() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "RCAMS参数回调 146 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::RCAMSInterParameter record;
        const AsterRcamsParameterEvent event(&record, failure, 42, true);
        if (event.kind() != AsterRcamsParameterEvent::Kind::Inter ||
            !event.rcamsInterParameter() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "RCAMS参数回调 147 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::RCAMSShortOptAdjustParam record;
        const AsterRcamsParameterEvent event(&record, failure, 42, true);
        if (event.kind() != AsterRcamsParameterEvent::Kind::ShortOptionAdjustment ||
            !event.rcamsShortOptAdjustParam() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "RCAMS参数回调 148 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::RCAMSInvestorCombPosition record;
        const AsterRcamsInvestorCombPositionEvent event(&record, failure, 42, true);
        const AsterRcamsInvestorCombPositionEvent last(
                static_cast<const AsterTd::RCAMSInvestorCombPosition*>(nullptr),
                AsterError(),
                42,
                true);
        if (!event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "RCAMS投资者组合持仓回调 149 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InvestorProdRCAMSMargin record;
        const AsterInvestorProdRcamsMarginEvent event(&record, failure, 42, true);
        const AsterInvestorProdRcamsMarginEvent last(
                static_cast<const AsterTd::InvestorProdRCAMSMargin*>(nullptr),
                AsterError(),
                42,
                true);
        if (!event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "投资者品种RCAMS保证金回调 150 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::RULEInstrParameter record;
        const AsterRuleParameterEvent event(&record, failure, 42, true);
        const AsterRuleParameterEvent last(
                static_cast<const AsterTd::RULEInstrParameter*>(nullptr),
                AsterError(),
                42,
                true);
        if (event.kind() != AsterRuleParameterEvent::Kind::Instrument ||
            !event.ruleInstrParameter() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "RULE参数回调 151 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::RULEIntraParameter record;
        const AsterRuleParameterEvent event(&record, failure, 42, true);
        if (event.kind() != AsterRuleParameterEvent::Kind::Intra ||
            !event.ruleIntraParameter() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "RULE参数回调 152 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::RULEInterParameter record;
        const AsterRuleParameterEvent event(&record, failure, 42, true);
        if (event.kind() != AsterRuleParameterEvent::Kind::Inter ||
            !event.ruleInterParameter() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "RULE参数回调 153 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InvestorProdRULEMargin record;
        const AsterInvestorProdRuleMarginEvent event(&record, failure, 42, true);
        const AsterInvestorProdRuleMarginEvent last(
                static_cast<const AsterTd::InvestorProdRULEMargin*>(nullptr),
                AsterError(),
                42,
                true);
        if (!event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42 ||
            last.hasRecord() ||
            !last.isLast() ||
            last.error().code() != 0 ||
            last.requestId() != 42)
        {
            std::cerr << "投资者产品RULE保证金回调 154 的事件数据错误\n";
            return 1;
        }
    }
    {
        AsterTd::InvestorPortfSetting record;
        const AsterInvestorPortfolioConfigEvent event(&record, failure, 42, true);
        if (event.kind() != AsterInvestorPortfolioConfigEvent::Kind::UsePortfolio ||
            !event.investorPortfSetting() ||
            !event.hasRecord() ||
            !event.isLast() ||
            event.error().code() != 17 ||
            event.requestId() != 42)
        {
            std::cerr << "投资者组合保证金配置回调 155 的事件数据错误\n";
            return 1;
        }
    }
    return 0;
}
