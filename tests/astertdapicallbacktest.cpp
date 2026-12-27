#include <cmath>
#include <cstring>
#include <iostream>
#include <limits>
#include <thread>

#include "astereventengine.h"
#include "astertdapi.h"
#include "events/trade/astertdevent.h"

/**
 * @brief 只触发 SDK 回调，不初始化或连接柜台。
 */
class OfflineTdApi final : public AsterTdApi
{
public:
    using AsterTdApi::AsterTdApi;

public:
    /**
     * @brief 在工作线程生成回报，返回后销毁所有原生记录。
     */
    void replay()
    {
        OnFrontConnected();
        OnFrontDisconnected(17);
        OnHeartBeatWarning(8);
        OnRspAuthenticate(nullptr, nullptr, 1, true);

        CThostFtdcRspUserLoginField login{};
        login.SessionID = 9;
        strcpy_s(login.MaxOrderRef, "00042");
        OnRspUserLogin(&login, nullptr, 2, true);
        OnRspUserLogout(nullptr, nullptr, 3, true);

        CThostFtdcRspInfoField error{};
        error.ErrorID = 7;
        strcpy_s(error.ErrorMsg, "\xB2\xE2\xCA\xD4");
        OnRspError(&error, 4, true);

        CThostFtdcSettlementInfoConfirmField confirmation{};
        confirmation.SettlementID = 10;
        OnRspSettlementInfoConfirm(&confirmation, nullptr, 5, true);
        CThostFtdcSettlementInfoField fragment{};
        fragment.SequenceNo = 4;
        strcpy_s(fragment.Content, "\x81");
        OnRspQrySettlementInfo(&fragment, nullptr, 6, false);
        OnRspQrySettlementInfoConfirm(nullptr, nullptr, 7, true);

        CThostFtdcOrderField order{};
        strcpy_s(order.InstrumentID, "MA705");
        strcpy_s(order.InsertDate, "20261224");
        strcpy_s(order.InsertTime, "23:59:00");
        strcpy_s(order.UpdateTime, "00:01:00");
        order.SequenceNo = 77;
        order.NotifySequence = 88;
        order.OrderStatus = THOST_FTDC_OST_Canceled;
        OnRspQryOrder(&order, nullptr, 8, true);

        CThostFtdcTradeField trade{};
        strcpy_s(trade.TradeID, "T001");
        trade.Direction = THOST_FTDC_D_Buy;
        OnRspQryTrade(&trade, nullptr, 9, true);
        CThostFtdcInvestorPositionField position{};
        position.Position = 12;
        OnRspQryInvestorPosition(&position, nullptr, 10, true);
        CThostFtdcTradingAccountField account{};
        account.Balance = 1500;
        account.Available = std::numeric_limits<double>::max();
        OnRspQryTradingAccount(&account, nullptr, 11, true);
        CThostFtdcInvestorPositionDetailField detail{};
        detail.OpenPrice = 2100;
        OnRspQryInvestorPositionDetail(&detail, nullptr, 12, true);

        CThostFtdcInputOrderField request{};
        strcpy_s(request.OrderRef, "42");
        request.RequestID = 23;
        OnRspOrderInsert(&request, &error, 13, true);
        CThostFtdcInputOrderActionField action{};
        action.ActionFlag = THOST_FTDC_AF_Delete;
        OnRspOrderAction(&action, &error, 14, true);
        OnRtnOrder(&order);
        OnRtnTrade(&trade);
        OnErrRtnOrderInsert(&request, &error);

        CThostFtdcOrderActionField report{};
        report.RequestID = 24;
        report.ActionFlag = THOST_FTDC_AF_Delete;
        report.OrderActionStatus = THOST_FTDC_OAS_Rejected;
        OnErrRtnOrderAction(&report, &error);
        {
            CThostFtdcUserPasswordUpdateField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspUserPasswordUpdate(&record, &error, 7, true);
        }
        {
            CThostFtdcTradingAccountPasswordUpdateField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspTradingAccountPasswordUpdate(&record, &error, 8, true);
        }
        {
            CThostFtdcRspUserAuthMethodField record{};
            record.UsableAuthMethod = 11;
            OnRspUserAuthMethod(&record, &error, 9, true);
        }
        {
            CThostFtdcRspGenUserCaptchaField record{};
            record.CaptchaInfoLen = 3;
            record.CaptchaInfo[2] = 42;
            OnRspGenUserCaptcha(&record, &error, 10, true);
        }
        {
            CThostFtdcRspGenUserTextField record{};
            record.UserTextSeq = 11;
            OnRspGenUserText(&record, &error, 11, true);
        }
        {
            CThostFtdcParkedOrderField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspParkedOrderInsert(&record, &error, 13, true);
        }
        {
            CThostFtdcParkedOrderActionField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspParkedOrderAction(&record, &error, 14, true);
        }
        {
            CThostFtdcQryMaxOrderVolumeField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryMaxOrderVolume(&record, &error, 16, true);
        }
        {
            CThostFtdcRemoveParkedOrderField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspRemoveParkedOrder(&record, &error, 18, true);
        }
        {
            CThostFtdcRemoveParkedOrderActionField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspRemoveParkedOrderAction(&record, &error, 19, true);
        }
        {
            CThostFtdcInputExecOrderField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspExecOrderInsert(&record, &error, 20, true);
        }
        {
            CThostFtdcInputExecOrderActionField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspExecOrderAction(&record, &error, 21, true);
        }
        {
            CThostFtdcInputForQuoteField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspForQuoteInsert(&record, &error, 22, true);
        }
        {
            CThostFtdcInputQuoteField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQuoteInsert(&record, &error, 23, true);
        }
        {
            CThostFtdcInputQuoteActionField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQuoteAction(&record, &error, 24, true);
        }
        {
            CThostFtdcInputBatchOrderActionField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspBatchOrderAction(&record, &error, 25, true);
        }
        {
            CThostFtdcInputOptionSelfCloseField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspOptionSelfCloseInsert(&record, &error, 26, true);
        }
        {
            CThostFtdcInputOptionSelfCloseActionField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspOptionSelfCloseAction(&record, &error, 27, true);
        }
        {
            CThostFtdcInputCombActionField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspCombActionInsert(&record, &error, 28, true);
        }
        {
            CThostFtdcInvestorField record{};
            strcpy_s(record.InvestorID, "X");
            OnRspQryInvestor(&record, &error, 33, true);
        }
        {
            CThostFtdcTradingCodeField record{};
            strcpy_s(record.InvestorID, "X");
            OnRspQryTradingCode(&record, &error, 34, true);
        }
        {
            CThostFtdcInstrumentMarginRateField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryInstrumentMarginRate(&record, &error, 35, true);
        }
        {
            CThostFtdcInstrumentCommissionRateField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryInstrumentCommissionRate(&record, &error, 36, true);
        }
        {
            CThostFtdcExchangeField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQryExchange(&record, &error, 37, true);
        }
        {
            CThostFtdcProductField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQryProduct(&record, &error, 38, true);
        }
        {
            CThostFtdcInstrumentField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQryInstrument(&record, &error, 39, true);
        }
        {
            CThostFtdcDepthMarketDataField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQryDepthMarketData(&record, &error, 40, true);
        }
        {
            CThostFtdcTraderOfferField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQryTraderOffer(&record, &error, 41, true);
        }
        {
            CThostFtdcTransferBankField record{};
            strcpy_s(record.BankID, "X");
            OnRspQryTransferBank(&record, &error, 43, true);
        }
        {
            CThostFtdcNoticeField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryNotice(&record, &error, 45, true);
        }
        {
            CThostFtdcInvestorPositionCombineDetailField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQryInvestorPositionCombineDetail(&record, &error, 47, true);
        }
        {
            CThostFtdcCFMMCTradingAccountKeyField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryCFMMCTradingAccountKey(&record, &error, 48, true);
        }
        {
            CThostFtdcEWarrantOffsetField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryEWarrantOffset(&record, &error, 49, true);
        }
        {
            CThostFtdcInvestorProductGroupMarginField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryInvestorProductGroupMargin(&record, &error, 50, true);
        }
        {
            CThostFtdcExchangeMarginRateField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryExchangeMarginRate(&record, &error, 51, true);
        }
        {
            CThostFtdcExchangeMarginRateAdjustField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryExchangeMarginRateAdjust(&record, &error, 52, true);
        }
        {
            CThostFtdcExchangeRateField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryExchangeRate(&record, &error, 53, true);
        }
        {
            CThostFtdcSecAgentACIDMapField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQrySecAgentACIDMap(&record, &error, 54, true);
        }
        {
            CThostFtdcProductExchRateField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQryProductExchRate(&record, &error, 55, true);
        }
        {
            CThostFtdcProductGroupField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQryProductGroup(&record, &error, 56, true);
        }
        {
            CThostFtdcMMInstrumentCommissionRateField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryMMInstrumentCommissionRate(&record, &error, 57, true);
        }
        {
            CThostFtdcMMOptionInstrCommRateField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryMMOptionInstrCommRate(&record, &error, 58, true);
        }
        {
            CThostFtdcInstrumentOrderCommRateField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryInstrumentOrderCommRate(&record, &error, 59, true);
        }
        {
            CThostFtdcTradingAccountField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQrySecAgentTradingAccount(&record, &error, 60, true);
        }
        {
            CThostFtdcSecAgentCheckModeField record{};
            strcpy_s(record.InvestorID, "X");
            OnRspQrySecAgentCheckMode(&record, &error, 61, true);
        }
        {
            CThostFtdcSecAgentTradeInfoField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQrySecAgentTradeInfo(&record, &error, 62, true);
        }
        {
            CThostFtdcOptionInstrTradeCostField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryOptionInstrTradeCost(&record, &error, 63, true);
        }
        {
            CThostFtdcOptionInstrCommRateField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryOptionInstrCommRate(&record, &error, 64, true);
        }
        {
            CThostFtdcExecOrderField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryExecOrder(&record, &error, 65, true);
        }
        {
            CThostFtdcForQuoteField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryForQuote(&record, &error, 66, true);
        }
        {
            CThostFtdcQuoteField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryQuote(&record, &error, 67, true);
        }
        {
            CThostFtdcOptionSelfCloseField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryOptionSelfClose(&record, &error, 68, true);
        }
        {
            CThostFtdcInvestUnitField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryInvestUnit(&record, &error, 69, true);
        }
        {
            CThostFtdcCombInstrumentGuardField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryCombInstrumentGuard(&record, &error, 70, true);
        }
        {
            CThostFtdcCombActionField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryCombAction(&record, &error, 71, true);
        }
        {
            CThostFtdcTransferSerialField record{};
            strcpy_s(record.TradeCode, "X");
            OnRspQryTransferSerial(&record, &error, 72, true);
        }
        {
            CThostFtdcAccountregisterField record{};
            strcpy_s(record.BankID, "X");
            OnRspQryAccountregister(&record, &error, 73, true);
        }
        {
            CThostFtdcInstrumentStatusField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRtnInstrumentStatus(&record);
        }
        {
            CThostFtdcBulletinField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRtnBulletin(&record);
        }
        {
            CThostFtdcTradingNoticeInfoField record{};
            strcpy_s(record.BrokerID, "X");
            OnRtnTradingNotice(&record);
        }
        {
            CThostFtdcErrorConditionalOrderField record{};
            strcpy_s(record.BrokerID, "X");
            OnRtnErrorConditionalOrder(&record);
        }
        {
            CThostFtdcExecOrderField record{};
            strcpy_s(record.BrokerID, "X");
            OnRtnExecOrder(&record);
        }
        {
            CThostFtdcInputExecOrderField record{};
            strcpy_s(record.BrokerID, "X");
            record.RequestID = 84;
            OnErrRtnExecOrderInsert(&record, &error);
        }
        {
            CThostFtdcExecOrderActionField record{};
            strcpy_s(record.BrokerID, "X");
            record.RequestID = 85;
            OnErrRtnExecOrderAction(&record, &error);
        }
        {
            CThostFtdcInputForQuoteField record{};
            strcpy_s(record.BrokerID, "X");
            OnErrRtnForQuoteInsert(&record, &error);
        }
        {
            CThostFtdcQuoteField record{};
            strcpy_s(record.BrokerID, "X");
            OnRtnQuote(&record);
        }
        {
            CThostFtdcInputQuoteField record{};
            strcpy_s(record.BrokerID, "X");
            record.RequestID = 88;
            OnErrRtnQuoteInsert(&record, &error);
        }
        {
            CThostFtdcQuoteActionField record{};
            strcpy_s(record.BrokerID, "X");
            record.RequestID = 89;
            OnErrRtnQuoteAction(&record, &error);
        }
        {
            CThostFtdcForQuoteRspField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRtnForQuoteRsp(&record);
        }
        {
            CThostFtdcCFMMCTradingAccountTokenField record{};
            strcpy_s(record.BrokerID, "X");
            OnRtnCFMMCTradingAccountToken(&record);
        }
        {
            CThostFtdcBatchOrderActionField record{};
            strcpy_s(record.BrokerID, "X");
            record.RequestID = 92;
            OnErrRtnBatchOrderAction(&record, &error);
        }
        {
            CThostFtdcOptionSelfCloseField record{};
            strcpy_s(record.BrokerID, "X");
            OnRtnOptionSelfClose(&record);
        }
        {
            CThostFtdcInputOptionSelfCloseField record{};
            strcpy_s(record.BrokerID, "X");
            record.RequestID = 94;
            OnErrRtnOptionSelfCloseInsert(&record, &error);
        }
        {
            CThostFtdcOptionSelfCloseActionField record{};
            strcpy_s(record.BrokerID, "X");
            record.RequestID = 95;
            OnErrRtnOptionSelfCloseAction(&record, &error);
        }
        {
            CThostFtdcCombActionField record{};
            strcpy_s(record.BrokerID, "X");
            OnRtnCombAction(&record);
        }
        {
            CThostFtdcInputCombActionField record{};
            strcpy_s(record.BrokerID, "X");
            OnErrRtnCombActionInsert(&record, &error);
        }
        {
            CThostFtdcContractBankField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryContractBank(&record, &error, 98, true);
        }
        {
            CThostFtdcParkedOrderField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryParkedOrder(&record, &error, 99, true);
        }
        {
            CThostFtdcParkedOrderActionField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryParkedOrderAction(&record, &error, 100, true);
        }
        {
            CThostFtdcTradingNoticeField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryTradingNotice(&record, &error, 101, true);
        }
        {
            CThostFtdcBrokerTradingParamsField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryBrokerTradingParams(&record, &error, 102, true);
        }
        {
            CThostFtdcBrokerTradingAlgosField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryBrokerTradingAlgos(&record, &error, 103, true);
        }
        {
            CThostFtdcQueryCFMMCTradingAccountTokenField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQueryCFMMCTradingAccountToken(&record, &error, 104, true);
        }
        {
            CThostFtdcRspTransferField record{};
            strcpy_s(record.TradeCode, "X");
            OnRtnFromBankToFutureByBank(&record);
        }
        {
            CThostFtdcRspTransferField record{};
            strcpy_s(record.TradeCode, "X");
            OnRtnFromFutureToBankByBank(&record);
        }
        {
            CThostFtdcRspRepealField record{};
            strcpy_s(record.TradeCode, "X");
            OnRtnRepealFromBankToFutureByBank(&record);
        }
        {
            CThostFtdcRspRepealField record{};
            strcpy_s(record.TradeCode, "X");
            OnRtnRepealFromFutureToBankByBank(&record);
        }
        {
            CThostFtdcRspTransferField record{};
            strcpy_s(record.TradeCode, "X");
            OnRtnFromBankToFutureByFuture(&record);
        }
        {
            CThostFtdcRspTransferField record{};
            strcpy_s(record.TradeCode, "X");
            OnRtnFromFutureToBankByFuture(&record);
        }
        {
            CThostFtdcRspRepealField record{};
            strcpy_s(record.TradeCode, "X");
            OnRtnRepealFromBankToFutureByFutureManual(&record);
        }
        {
            CThostFtdcRspRepealField record{};
            strcpy_s(record.TradeCode, "X");
            OnRtnRepealFromFutureToBankByFutureManual(&record);
        }
        {
            CThostFtdcNotifyQueryAccountField record{};
            strcpy_s(record.TradeCode, "X");
            OnRtnQueryBankBalanceByFuture(&record);
        }
        {
            CThostFtdcReqTransferField record{};
            strcpy_s(record.TradeCode, "X");
            record.RequestID = 114;
            OnErrRtnBankToFutureByFuture(&record, &error);
        }
        {
            CThostFtdcReqTransferField record{};
            strcpy_s(record.TradeCode, "X");
            record.RequestID = 115;
            OnErrRtnFutureToBankByFuture(&record, &error);
        }
        {
            CThostFtdcReqRepealField record{};
            strcpy_s(record.TradeCode, "X");
            record.RequestID = 116;
            OnErrRtnRepealBankToFutureByFutureManual(&record, &error);
        }
        {
            CThostFtdcReqRepealField record{};
            strcpy_s(record.TradeCode, "X");
            record.RequestID = 117;
            OnErrRtnRepealFutureToBankByFutureManual(&record, &error);
        }
        {
            CThostFtdcReqQueryAccountField record{};
            strcpy_s(record.TradeCode, "X");
            record.RequestID = 118;
            OnErrRtnQueryBankBalanceByFuture(&record, &error);
        }
        {
            CThostFtdcRspRepealField record{};
            strcpy_s(record.TradeCode, "X");
            OnRtnRepealFromBankToFutureByFuture(&record);
        }
        {
            CThostFtdcRspRepealField record{};
            strcpy_s(record.TradeCode, "X");
            OnRtnRepealFromFutureToBankByFuture(&record);
        }
        {
            CThostFtdcReqTransferField record{};
            strcpy_s(record.TradeCode, "X");
            OnRspFromBankToFutureByFuture(&record, &error, 121, true);
        }
        {
            CThostFtdcReqTransferField record{};
            strcpy_s(record.TradeCode, "X");
            OnRspFromFutureToBankByFuture(&record, &error, 122, true);
        }
        {
            CThostFtdcReqQueryAccountField record{};
            strcpy_s(record.TradeCode, "X");
            OnRspQueryBankAccountMoneyByFuture(&record, &error, 123, true);
        }
        {
            CThostFtdcOpenAccountField record{};
            strcpy_s(record.TradeCode, "X");
            OnRtnOpenAccountByBank(&record);
        }
        {
            CThostFtdcCancelAccountField record{};
            strcpy_s(record.TradeCode, "X");
            OnRtnCancelAccountByBank(&record);
        }
        {
            CThostFtdcChangeAccountField record{};
            strcpy_s(record.TradeCode, "X");
            OnRtnChangeAccountByBank(&record);
        }
        {
            CThostFtdcInstrumentField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQryClassifiedInstrument(&record, &error, 127, true);
        }
        {
            CThostFtdcCombPromotionParamField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQryCombPromotionParam(&record, &error, 128, true);
        }
        {
            CThostFtdcRiskSettleInvstPositionField record{};
            strcpy_s(record.InstrumentID, "X");
            OnRspQryRiskSettleInvstPosition(&record, &error, 129, true);
        }
        {
            CThostFtdcRiskSettleProductStatusField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQryRiskSettleProductStatus(&record, &error, 130, true);
        }
        {
            CThostFtdcSPBMFutureParameterField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQrySPBMFutureParameter(&record, &error, 131, true);
        }
        {
            CThostFtdcSPBMOptionParameterField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQrySPBMOptionParameter(&record, &error, 132, true);
        }
        {
            CThostFtdcSPBMIntraParameterField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQrySPBMIntraParameter(&record, &error, 133, true);
        }
        {
            CThostFtdcSPBMInterParameterField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQrySPBMInterParameter(&record, &error, 134, true);
        }
        {
            CThostFtdcSPBMPortfDefinitionField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQrySPBMPortfDefinition(&record, &error, 135, true);
        }
        {
            CThostFtdcSPBMInvestorPortfDefField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQrySPBMInvestorPortfDef(&record, &error, 136, true);
        }
        {
            CThostFtdcInvestorPortfMarginRatioField record{};
            strcpy_s(record.BrokerID, "X");
            OnRspQryInvestorPortfMarginRatio(&record, &error, 137, true);
        }
        {
            CThostFtdcInvestorProdSPBMDetailField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQryInvestorProdSPBMDetail(&record, &error, 138, true);
        }
        {
            CThostFtdcInvestorCommoditySPMMMarginField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQryInvestorCommoditySPMMMargin(&record, &error, 139, true);
        }
        {
            CThostFtdcInvestorCommodityGroupSPMMMarginField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQryInvestorCommodityGroupSPMMMargin(&record, &error, 140, true);
        }
        {
            CThostFtdcSPMMInstParamField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQrySPMMInstParam(&record, &error, 141, true);
        }
        {
            CThostFtdcSPMMProductParamField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQrySPMMProductParam(&record, &error, 142, true);
        }
        {
            CThostFtdcSPBMAddOnInterParameterField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQrySPBMAddOnInterParameter(&record, &error, 143, true);
        }
        {
            CThostFtdcRCAMSCombProductInfoField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQryRCAMSCombProductInfo(&record, &error, 144, true);
        }
        {
            CThostFtdcRCAMSInstrParameterField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQryRCAMSInstrParameter(&record, &error, 145, true);
        }
        {
            CThostFtdcRCAMSIntraParameterField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQryRCAMSIntraParameter(&record, &error, 146, true);
        }
        {
            CThostFtdcRCAMSInterParameterField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQryRCAMSInterParameter(&record, &error, 147, true);
        }
        {
            CThostFtdcRCAMSShortOptAdjustParamField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQryRCAMSShortOptAdjustParam(&record, &error, 148, true);
        }
        {
            CThostFtdcRCAMSInvestorCombPositionField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQryRCAMSInvestorCombPosition(&record, &error, 149, true);
        }
        {
            CThostFtdcInvestorProdRCAMSMarginField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQryInvestorProdRCAMSMargin(&record, &error, 150, true);
        }
        {
            CThostFtdcRULEInstrParameterField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQryRULEInstrParameter(&record, &error, 151, true);
        }
        {
            CThostFtdcRULEIntraParameterField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQryRULEIntraParameter(&record, &error, 152, true);
        }
        {
            CThostFtdcRULEInterParameterField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQryRULEInterParameter(&record, &error, 153, true);
        }
        {
            CThostFtdcInvestorProdRULEMarginField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQryInvestorProdRULEMargin(&record, &error, 154, true);
        }
        {
            CThostFtdcInvestorPortfSettingField record{};
            strcpy_s(record.ExchangeID, "X");
            OnRspQryInvestorPortfSetting(&record, &error, 155, true);
        }
    }
};

/**
 * @brief 核对主线程收到的快照、回调顺序与错误信息。
 */
class TdReceiver final
{
public:
    /**
     * @brief 在主线程记录预期执行线程。
     */
    TdReceiver()
        : m_thread(std::this_thread::get_id())
        , m_count(0)
        , m_passed(true)
    {
    }

public:
    /**
     * @brief 检查全部投递。
     *
     * @return 每个回调恰好一次且数据正确时为真。
     */
    bool passed() const noexcept
    {
        return m_count == 155 && m_passed;
    }

    /**
     * @brief 订阅所有交易接入事件，检查不同回调即使负载相同也不会混淆。
     *
     * @param engine 事件引擎。
     *
     * @return 全部订阅成功时为真。
     */
    bool subscribe(AsterEventEngine& engine)
    {
        bool success = true;
        success = engine.subscribe(this, &TdReceiver::onFrontConnected) && success;
        success = engine.subscribe(this, &TdReceiver::onFrontDisconnected) && success;
        success = engine.subscribe(this, &TdReceiver::onHeartBeatWarning) && success;
        success = engine.subscribe(this, &TdReceiver::onRspAuthenticate) && success;
        success = engine.subscribe(this, &TdReceiver::onRspUserLogin) && success;
        success = engine.subscribe(this, &TdReceiver::onRspUserLogout) && success;
        success = engine.subscribe(this, &TdReceiver::onRspError) && success;
        success = engine.subscribe(this, &TdReceiver::onRspSettlementInfoConfirm) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQrySettlementInfo) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQrySettlementInfoConfirm) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryOrder) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryTrade) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryInvestorPosition) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryTradingAccount) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryInvestorPositionDetail) && success;
        success = engine.subscribe(this, &TdReceiver::onRspOrderInsert) && success;
        success = engine.subscribe(this, &TdReceiver::onRspOrderAction) && success;
        success = engine.subscribe(this, &TdReceiver::onRtnOrder) && success;
        success = engine.subscribe(this, &TdReceiver::onRtnTrade) && success;
        success = engine.subscribe(this, &TdReceiver::onErrRtnOrderInsert) && success;
        success = engine.subscribe(this, &TdReceiver::onErrRtnOrderAction) && success;
        success = engine.subscribe(this, &TdReceiver::onRspUserPasswordUpdate) && success;
        success = engine.subscribe(this, &TdReceiver::onRspTradingAccountPasswordUpdate) && success;
        success = engine.subscribe(this, &TdReceiver::onRspUserAuthMethod) && success;
        success = engine.subscribe(this, &TdReceiver::onRspGenUserCaptcha) && success;
        success = engine.subscribe(this, &TdReceiver::onRspGenUserText) && success;
        success = engine.subscribe(this, &TdReceiver::onRspParkedOrderInsert) && success;
        success = engine.subscribe(this, &TdReceiver::onRspParkedOrderAction) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryMaxOrderVolume) && success;
        success = engine.subscribe(this, &TdReceiver::onRspRemoveParkedOrder) && success;
        success = engine.subscribe(this, &TdReceiver::onRspRemoveParkedOrderAction) && success;
        success = engine.subscribe(this, &TdReceiver::onRspExecOrderInsert) && success;
        success = engine.subscribe(this, &TdReceiver::onRspExecOrderAction) && success;
        success = engine.subscribe(this, &TdReceiver::onRspForQuoteInsert) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQuoteInsert) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQuoteAction) && success;
        success = engine.subscribe(this, &TdReceiver::onRspBatchOrderAction) && success;
        success = engine.subscribe(this, &TdReceiver::onRspOptionSelfCloseInsert) && success;
        success = engine.subscribe(this, &TdReceiver::onRspOptionSelfCloseAction) && success;
        success = engine.subscribe(this, &TdReceiver::onRspCombActionInsert) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryInvestor) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryTradingCode) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryInstrumentMarginRate) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryInstrumentCommissionRate) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryExchange) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryProduct) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryInstrument) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryDepthMarketData) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryTraderOffer) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryTransferBank) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryNotice) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryInvestorPositionCombineDetail) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryCFMMCTradingAccountKey) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryEWarrantOffset) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryInvestorProductGroupMargin) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryExchangeMarginRate) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryExchangeMarginRateAdjust) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryExchangeRate) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQrySecAgentACIDMap) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryProductExchRate) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryProductGroup) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryMMInstrumentCommissionRate) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryMMOptionInstrCommRate) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryInstrumentOrderCommRate) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQrySecAgentTradingAccount) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQrySecAgentCheckMode) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQrySecAgentTradeInfo) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryOptionInstrTradeCost) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryOptionInstrCommRate) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryExecOrder) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryForQuote) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryQuote) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryOptionSelfClose) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryInvestUnit) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryCombInstrumentGuard) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryCombAction) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryTransferSerial) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryAccountregister) && success;
        success = engine.subscribe(this, &TdReceiver::onRtnInstrumentStatus) && success;
        success = engine.subscribe(this, &TdReceiver::onRtnBulletin) && success;
        success = engine.subscribe(this, &TdReceiver::onRtnTradingNotice) && success;
        success = engine.subscribe(this, &TdReceiver::onRtnErrorConditionalOrder) && success;
        success = engine.subscribe(this, &TdReceiver::onRtnExecOrder) && success;
        success = engine.subscribe(this, &TdReceiver::onErrRtnExecOrderInsert) && success;
        success = engine.subscribe(this, &TdReceiver::onErrRtnExecOrderAction) && success;
        success = engine.subscribe(this, &TdReceiver::onErrRtnForQuoteInsert) && success;
        success = engine.subscribe(this, &TdReceiver::onRtnQuote) && success;
        success = engine.subscribe(this, &TdReceiver::onErrRtnQuoteInsert) && success;
        success = engine.subscribe(this, &TdReceiver::onErrRtnQuoteAction) && success;
        success = engine.subscribe(this, &TdReceiver::onRtnForQuoteRsp) && success;
        success = engine.subscribe(this, &TdReceiver::onRtnCFMMCTradingAccountToken) && success;
        success = engine.subscribe(this, &TdReceiver::onErrRtnBatchOrderAction) && success;
        success = engine.subscribe(this, &TdReceiver::onRtnOptionSelfClose) && success;
        success = engine.subscribe(this, &TdReceiver::onErrRtnOptionSelfCloseInsert) && success;
        success = engine.subscribe(this, &TdReceiver::onErrRtnOptionSelfCloseAction) && success;
        success = engine.subscribe(this, &TdReceiver::onRtnCombAction) && success;
        success = engine.subscribe(this, &TdReceiver::onErrRtnCombActionInsert) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryContractBank) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryParkedOrder) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryParkedOrderAction) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryTradingNotice) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryBrokerTradingParams) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryBrokerTradingAlgos) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQueryCFMMCTradingAccountToken) && success;
        success = engine.subscribe(this, &TdReceiver::onRtnFromBankToFutureByBank) && success;
        success = engine.subscribe(this, &TdReceiver::onRtnFromFutureToBankByBank) && success;
        success = engine.subscribe(this, &TdReceiver::onRtnRepealFromBankToFutureByBank) && success;
        success = engine.subscribe(this, &TdReceiver::onRtnRepealFromFutureToBankByBank) && success;
        success = engine.subscribe(this, &TdReceiver::onRtnFromBankToFutureByFuture) && success;
        success = engine.subscribe(this, &TdReceiver::onRtnFromFutureToBankByFuture) && success;
        success = engine.subscribe(this, &TdReceiver::onRtnRepealFromBankToFutureByFutureManual) && success;
        success = engine.subscribe(this, &TdReceiver::onRtnRepealFromFutureToBankByFutureManual) && success;
        success = engine.subscribe(this, &TdReceiver::onRtnQueryBankBalanceByFuture) && success;
        success = engine.subscribe(this, &TdReceiver::onErrRtnBankToFutureByFuture) && success;
        success = engine.subscribe(this, &TdReceiver::onErrRtnFutureToBankByFuture) && success;
        success = engine.subscribe(this, &TdReceiver::onErrRtnRepealBankToFutureByFutureManual) && success;
        success = engine.subscribe(this, &TdReceiver::onErrRtnRepealFutureToBankByFutureManual) && success;
        success = engine.subscribe(this, &TdReceiver::onErrRtnQueryBankBalanceByFuture) && success;
        success = engine.subscribe(this, &TdReceiver::onRtnRepealFromBankToFutureByFuture) && success;
        success = engine.subscribe(this, &TdReceiver::onRtnRepealFromFutureToBankByFuture) && success;
        success = engine.subscribe(this, &TdReceiver::onRspFromBankToFutureByFuture) && success;
        success = engine.subscribe(this, &TdReceiver::onRspFromFutureToBankByFuture) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQueryBankAccountMoneyByFuture) && success;
        success = engine.subscribe(this, &TdReceiver::onRtnOpenAccountByBank) && success;
        success = engine.subscribe(this, &TdReceiver::onRtnCancelAccountByBank) && success;
        success = engine.subscribe(this, &TdReceiver::onRtnChangeAccountByBank) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryClassifiedInstrument) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryCombPromotionParam) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryRiskSettleInvstPosition) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryRiskSettleProductStatus) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQrySPBMFutureParameter) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQrySPBMOptionParameter) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQrySPBMIntraParameter) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQrySPBMInterParameter) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQrySPBMPortfDefinition) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQrySPBMInvestorPortfDef) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryInvestorPortfMarginRatio) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryInvestorProdSPBMDetail) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryInvestorCommoditySPMMMargin) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryInvestorCommodityGroupSPMMMargin) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQrySPMMInstParam) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQrySPMMProductParam) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQrySPBMAddOnInterParameter) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryRCAMSCombProductInfo) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryRCAMSInstrParameter) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryRCAMSIntraParameter) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryRCAMSInterParameter) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryRCAMSShortOptAdjustParam) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryRCAMSInvestorCombPosition) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryInvestorProdRCAMSMargin) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryRULEInstrParameter) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryRULEIntraParameter) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryRULEInterParameter) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryInvestorProdRULEMargin) && success;
        success = engine.subscribe(this, &TdReceiver::onRspQryInvestorPortfSetting) && success;
        return success;
    }

private:
    /**
     * @brief 核对一次回调并输出失败位置。
     *
     * @param index 回调预期序号。
     * @param matches 快照是否符合预期。
     */
    void check(int index, bool matches)
    {
        ++m_count;
        if (m_count != index || !matches || std::this_thread::get_id() != m_thread)
        {
            std::cerr << "交易回调验证失败，序号 " << index << '\n';
            m_passed = false;
        }
    }

    /**
     * @brief 验证前置连接。
     *
     * @param event 主循环投递的回报。
     */
    void onFrontConnected(const AsterTd::FrontConnectedEvent& event)
    {
        check(1, !event.hasRecord());
    }

    /**
     * @brief 验证前置断开。
     *
     * @param event 主循环投递的回报。
     */
    void onFrontDisconnected(const AsterTd::FrontDisconnectedEvent& event)
    {
        check(2, event.record() == 17);
    }

    /**
     * @brief 验证心跳告警。
     *
     * @param event 主循环投递的回报。
     */
    void onHeartBeatWarning(const AsterTd::HeartBeatWarningEvent& event)
    {
        check(3, event.record() == 8);
    }

    /**
     * @brief 验证客户端认证响应。
     *
     * @param event 主循环投递的回报。
     */
    void onRspAuthenticate(const AsterTd::RspAuthenticateEvent& event)
    {
        check(4, !event.error() &&
                  event.requestId() == 1 &&
                  event.isLast());
    }

    /**
     * @brief 验证登录请求响应。
     *
     * @param event 主循环投递的回报。
     */
    void onRspUserLogin(const AsterTd::RspUserLoginEvent& event)
    {
        check(5, !event.error() &&
                  event.requestId() == 2 &&
                  event.isLast() &&
                  event.record().sessionId() == 9 &&
                  event.record().maxOrderRef() == "00042");
    }

    /**
     * @brief 验证登出请求响应。
     *
     * @param event 主循环投递的回报。
     */
    void onRspUserLogout(const AsterTd::RspUserLogoutEvent& event)
    {
        check(6, !event.error() &&
                  event.requestId() == 3 &&
                  event.isLast());
    }

    /**
     * @brief 验证错误应答。
     *
     * @param event 主循环投递的回报。
     */
    void onRspError(const AsterTd::RspErrorEvent& event)
    {
        check(7, event.error().code() == 7 &&
                  event.error().message() == "测试" &&
                  event.requestId() == 4 &&
                  event.isLast());
    }

    /**
     * @brief 验证投资者结算结果确认响应。
     *
     * @param event 主循环投递的回报。
     */
    void onRspSettlementInfoConfirm(const AsterTd::RspSettlementInfoConfirmEvent& event)
    {
        check(8, !event.error() &&
                  event.requestId() == 5 &&
                  event.isLast() &&
                  event.record().settlementId() == 10);
    }

    /**
     * @brief 验证请求查询投资者结算结果响应。
     *
     * @param event 主循环投递的回报。
     */
    void onRspQrySettlementInfo(const AsterTd::RspQrySettlementInfoEvent& event)
    {
        check(9, !event.error() &&
                  event.requestId() == 6 &&
                  !event.isLast() &&
                  event.record().content() == "\x81" &&
                  event.record().sequence() == 4);
    }

    /**
     * @brief 验证请求查询结算信息确认响应。
     *
     * @param event 主循环投递的回报。
     */
    void onRspQrySettlementInfoConfirm(const AsterTd::RspQrySettlementInfoConfirmEvent& event)
    {
        check(10, !event.error() &&
                  event.requestId() == 7 &&
                  event.isLast() &&
                  event.record().isEmpty() &&
                  !event.hasRecord());
    }

    /**
     * @brief 验证请求查询报单响应。
     *
     * @param event 主循环投递的回报。
     */
    void onRspQryOrder(const AsterTd::RspQryOrderEvent& event)
    {
        check(11, !event.error() &&
                  event.requestId() == 8 &&
                  event.isLast() &&
                  event.record().nativeInstrumentCode() == "MA705" &&
                  event.record().sequence() == 77);
    }

    /**
     * @brief 验证请求查询成交响应。
     *
     * @param event 主循环投递的回报。
     */
    void onRspQryTrade(const AsterTd::RspQryTradeEvent& event)
    {
        check(12, !event.error() &&
                  event.requestId() == 9 &&
                  event.isLast() &&
                  event.record().tradeId() == "T001");
    }

    /**
     * @brief 验证请求查询投资者持仓响应。
     *
     * @param event 主循环投递的回报。
     */
    void onRspQryInvestorPosition(const AsterTd::RspQryInvestorPositionEvent& event)
    {
        check(13, !event.error() &&
                  event.requestId() == 10 &&
                  event.isLast() &&
                  event.record().volume() == 12);
    }

    /**
     * @brief 验证请求查询资金账户响应。
     *
     * @param event 主循环投递的回报。
     */
    void onRspQryTradingAccount(const AsterTd::RspQryTradingAccountEvent& event)
    {
        check(14, !event.error() &&
                  event.requestId() == 11 &&
                  event.isLast() &&
                  event.record().balance() == 1500 &&
                  std::isnan(event.record().available()));
    }

    /**
     * @brief 验证请求查询投资者持仓明细响应。
     *
     * @param event 主循环投递的回报。
     */
    void onRspQryInvestorPositionDetail(const AsterTd::RspQryInvestorPositionDetailEvent& event)
    {
        check(15, !event.error() &&
                  event.requestId() == 12 &&
                  event.isLast() &&
                  event.record().openPrice() == 2100);
    }

    /**
     * @brief 验证报单录入请求响应。
     *
     * @param event 主循环投递的回报。
     */
    void onRspOrderInsert(const AsterTd::RspOrderInsertEvent& event)
    {
        check(16, event.error().code() == 7 &&
                  event.requestId() == 13 &&
                  event.isLast() &&
                  event.record().orderRef() == "42");
    }

    /**
     * @brief 验证报单操作请求响应。
     *
     * @param event 主循环投递的回报。
     */
    void onRspOrderAction(const AsterTd::RspOrderActionEvent& event)
    {
        check(17, event.error().code() == 7 &&
                  event.requestId() == 14 &&
                  event.isLast() &&
                  event.record().isCancel());
    }

    /**
     * @brief 验证报单通知。
     *
     * @param event 主循环投递的回报。
     */
    void onRtnOrder(const AsterTd::RtnOrderEvent& event)
    {
        check(18, event.record().notifySequence() == 88 &&
                  event.record().status() == AsterOrder::Status::Canceled &&
                  event.record().updateTime().date().isNull() &&
                  event.record().updateTime().time() == AsterTime(0, 1));
    }

    /**
     * @brief 验证成交通知。
     *
     * @param event 主循环投递的回报。
     */
    void onRtnTrade(const AsterTd::RtnTradeEvent& event)
    {
        check(19, event.record().tradeId() == "T001" &&
                  event.record().direction() == Aster::Direction::Buy);
    }

    /**
     * @brief 验证报单录入错误回报。
     *
     * @param event 主循环投递的回报。
     */
    void onErrRtnOrderInsert(const AsterTd::ErrRtnOrderInsertEvent& event)
    {
        check(20, event.error().code() == 7 &&
                  event.requestId() == 23 &&
                  event.record().orderRef() == "42");
    }

    /**
     * @brief 验证报单操作错误回报。
     *
     * @param event 主循环投递的回报。
     */
    void onErrRtnOrderAction(const AsterTd::ErrRtnOrderActionEvent& event)
    {
        check(21, event.error().code() == 7 &&
                  event.record().requestId() == 24 &&
                  event.record().action().isCancel() &&
                  event.record().status() == AsterOrderActionReport::Status::Rejected);
    }

    /**
     * @brief 验证用户口令更新请求响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspUserPasswordUpdate(const AsterTd::RspUserPasswordUpdateEvent& event)
    {
        check(22, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 7 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证资金账户口令更新请求响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspTradingAccountPasswordUpdate(const AsterTd::RspTradingAccountPasswordUpdateEvent& event)
    {
        check(23, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 8 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证查询用户当前支持的认证模式的回复。
     *
     * @param event 主循环投递的快照。
     */
    void onRspUserAuthMethod(const AsterTd::RspUserAuthMethodEvent& event)
    {
        check(24, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 9 &&
                   event.isLast() &&
                   event.record().usableAuthMethod == 11);
    }

    /**
     * @brief 验证获取图形验证码请求的回复。
     *
     * @param event 主循环投递的快照。
     */
    void onRspGenUserCaptcha(const AsterTd::RspGenUserCaptchaEvent& event)
    {
        check(25, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 10 &&
                   event.isLast() &&
                   event.record().captchaInfo.size() == 3 &&
                   event.record().captchaInfo[2] == 42);
    }

    /**
     * @brief 验证获取短信验证码请求的回复。
     *
     * @param event 主循环投递的快照。
     */
    void onRspGenUserText(const AsterTd::RspGenUserTextEvent& event)
    {
        check(26, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 11 &&
                   event.isLast() &&
                   event.record().userTextSeq == 11);
    }

    /**
     * @brief 验证预埋单录入请求响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspParkedOrderInsert(const AsterTd::RspParkedOrderInsertEvent& event)
    {
        check(27, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 13 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证预埋撤单录入请求响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspParkedOrderAction(const AsterTd::RspParkedOrderActionEvent& event)
    {
        check(28, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 14 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证查询最大报单数量响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryMaxOrderVolume(const AsterTd::RspQryMaxOrderVolumeEvent& event)
    {
        check(29, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 16 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证删除预埋单响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspRemoveParkedOrder(const AsterTd::RspRemoveParkedOrderEvent& event)
    {
        check(30, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 18 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证删除预埋撤单响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspRemoveParkedOrderAction(const AsterTd::RspRemoveParkedOrderActionEvent& event)
    {
        check(31, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 19 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证执行宣告录入请求响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspExecOrderInsert(const AsterTd::RspExecOrderInsertEvent& event)
    {
        check(32, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 20 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证执行宣告操作请求响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspExecOrderAction(const AsterTd::RspExecOrderActionEvent& event)
    {
        check(33, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 21 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证询价录入请求响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspForQuoteInsert(const AsterTd::RspForQuoteInsertEvent& event)
    {
        check(34, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 22 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证报价录入请求响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQuoteInsert(const AsterTd::RspQuoteInsertEvent& event)
    {
        check(35, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 23 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证报价操作请求响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQuoteAction(const AsterTd::RspQuoteActionEvent& event)
    {
        check(36, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 24 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证批量报单操作请求响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspBatchOrderAction(const AsterTd::RspBatchOrderActionEvent& event)
    {
        check(37, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 25 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证期权自对冲录入请求响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspOptionSelfCloseInsert(const AsterTd::RspOptionSelfCloseInsertEvent& event)
    {
        check(38, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 26 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证期权自对冲操作请求响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspOptionSelfCloseAction(const AsterTd::RspOptionSelfCloseActionEvent& event)
    {
        check(39, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 27 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证申请组合录入请求响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspCombActionInsert(const AsterTd::RspCombActionInsertEvent& event)
    {
        check(40, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 28 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询投资者响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryInvestor(const AsterTd::RspQryInvestorEvent& event)
    {
        check(41, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 33 &&
                   event.isLast() &&
                   event.record().investorId() == "X");
    }

    /**
     * @brief 验证请求查询交易编码响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryTradingCode(const AsterTd::RspQryTradingCodeEvent& event)
    {
        check(42, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 34 &&
                   event.isLast() &&
                   event.record().investorId == "X");
    }

    /**
     * @brief 验证请求查询合约保证金率响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryInstrumentMarginRate(const AsterTd::RspQryInstrumentMarginRateEvent& event)
    {
        check(43, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 35 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询合约手续费率响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryInstrumentCommissionRate(const AsterTd::RspQryInstrumentCommissionRateEvent& event)
    {
        check(44, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 36 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询交易所响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryExchange(const AsterTd::RspQryExchangeEvent& event)
    {
        check(45, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 37 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证请求查询产品响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryProduct(const AsterTd::RspQryProductEvent& event)
    {
        check(46, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 38 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证请求查询合约响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryInstrument(const AsterTd::RspQryInstrumentEvent& event)
    {
        check(47, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 39 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证请求查询行情响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryDepthMarketData(const AsterTd::RspQryDepthMarketDataEvent& event)
    {
        check(48, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 40 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证请求查询交易员报盘机响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryTraderOffer(const AsterTd::RspQryTraderOfferEvent& event)
    {
        check(49, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 41 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证请求查询转帐银行响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryTransferBank(const AsterTd::RspQryTransferBankEvent& event)
    {
        check(50, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 43 &&
                   event.isLast() &&
                   event.record().bankId == "X");
    }

    /**
     * @brief 验证请求查询客户通知响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryNotice(const AsterTd::RspQryNoticeEvent& event)
    {
        check(51, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 45 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询投资者持仓明细响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryInvestorPositionCombineDetail(const AsterTd::RspQryInvestorPositionCombineDetailEvent& event)
    {
        check(52, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 47 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证查询保证金监管系统经纪公司资金账户密钥响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryCFMMCTradingAccountKey(const AsterTd::RspQryCFMMCTradingAccountKeyEvent& event)
    {
        check(53, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 48 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询仓单折抵信息响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryEWarrantOffset(const AsterTd::RspQryEWarrantOffsetEvent& event)
    {
        check(54, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 49 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询投资者品种/跨品种保证金响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryInvestorProductGroupMargin(const AsterTd::RspQryInvestorProductGroupMarginEvent& event)
    {
        check(55, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 50 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询交易所保证金率响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryExchangeMarginRate(const AsterTd::RspQryExchangeMarginRateEvent& event)
    {
        check(56, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 51 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询交易所调整保证金率响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryExchangeMarginRateAdjust(const AsterTd::RspQryExchangeMarginRateAdjustEvent& event)
    {
        check(57, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 52 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询汇率响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryExchangeRate(const AsterTd::RspQryExchangeRateEvent& event)
    {
        check(58, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 53 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询二级代理操作员银期权限响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQrySecAgentACIDMap(const AsterTd::RspQrySecAgentACIDMapEvent& event)
    {
        check(59, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 54 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询产品报价汇率。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryProductExchRate(const AsterTd::RspQryProductExchRateEvent& event)
    {
        check(60, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 55 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证请求查询产品组。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryProductGroup(const AsterTd::RspQryProductGroupEvent& event)
    {
        check(61, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 56 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证请求查询做市商合约手续费率响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryMMInstrumentCommissionRate(const AsterTd::RspQryMMInstrumentCommissionRateEvent& event)
    {
        check(62, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 57 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询做市商期权合约手续费响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryMMOptionInstrCommRate(const AsterTd::RspQryMMOptionInstrCommRateEvent& event)
    {
        check(63, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 58 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询报单手续费响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryInstrumentOrderCommRate(const AsterTd::RspQryInstrumentOrderCommRateEvent& event)
    {
        check(64, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 59 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询资金账户响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQrySecAgentTradingAccount(const AsterTd::RspQrySecAgentTradingAccountEvent& event)
    {
        check(65, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 60 &&
                   event.isLast() &&
                   event.record().brokerId() == "X");
    }

    /**
     * @brief 验证请求查询二级代理商资金校验模式响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQrySecAgentCheckMode(const AsterTd::RspQrySecAgentCheckModeEvent& event)
    {
        check(66, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 61 &&
                   event.isLast() &&
                   event.record().investorId == "X");
    }

    /**
     * @brief 验证请求查询二级代理商信息响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQrySecAgentTradeInfo(const AsterTd::RspQrySecAgentTradeInfoEvent& event)
    {
        check(67, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 62 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询期权交易成本响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryOptionInstrTradeCost(const AsterTd::RspQryOptionInstrTradeCostEvent& event)
    {
        check(68, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 63 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询期权合约手续费响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryOptionInstrCommRate(const AsterTd::RspQryOptionInstrCommRateEvent& event)
    {
        check(69, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 64 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询执行宣告响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryExecOrder(const AsterTd::RspQryExecOrderEvent& event)
    {
        check(70, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 65 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询询价响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryForQuote(const AsterTd::RspQryForQuoteEvent& event)
    {
        check(71, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 66 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询报价响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryQuote(const AsterTd::RspQryQuoteEvent& event)
    {
        check(72, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 67 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询期权自对冲响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryOptionSelfClose(const AsterTd::RspQryOptionSelfCloseEvent& event)
    {
        check(73, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 68 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询投资单元响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryInvestUnit(const AsterTd::RspQryInvestUnitEvent& event)
    {
        check(74, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 69 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询组合合约安全系数响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryCombInstrumentGuard(const AsterTd::RspQryCombInstrumentGuardEvent& event)
    {
        check(75, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 70 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询申请组合响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryCombAction(const AsterTd::RspQryCombActionEvent& event)
    {
        check(76, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 71 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询转帐流水响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryTransferSerial(const AsterTd::RspQryTransferSerialEvent& event)
    {
        check(77, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 72 &&
                   event.isLast() &&
                   event.record().tradeCode == "X");
    }

    /**
     * @brief 验证请求查询银期签约关系响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryAccountregister(const AsterTd::RspQryAccountregisterEvent& event)
    {
        check(78, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 73 &&
                   event.isLast() &&
                   event.record().bankId == "X");
    }

    /**
     * @brief 验证合约交易状态通知。
     *
     * @param event 主循环投递的快照。
     */
    void onRtnInstrumentStatus(const AsterTd::RtnInstrumentStatusEvent& event)
    {
        check(79, event.hasRecord() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证交易所公告通知。
     *
     * @param event 主循环投递的快照。
     */
    void onRtnBulletin(const AsterTd::RtnBulletinEvent& event)
    {
        check(80, event.hasRecord() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证交易通知。
     *
     * @param event 主循环投递的快照。
     */
    void onRtnTradingNotice(const AsterTd::RtnTradingNoticeEvent& event)
    {
        check(81, event.hasRecord() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证提示条件单校验错误。
     *
     * @param event 主循环投递的快照。
     */
    void onRtnErrorConditionalOrder(const AsterTd::RtnErrorConditionalOrderEvent& event)
    {
        check(82, event.hasRecord() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证执行宣告通知。
     *
     * @param event 主循环投递的快照。
     */
    void onRtnExecOrder(const AsterTd::RtnExecOrderEvent& event)
    {
        check(83, event.hasRecord() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证执行宣告录入错误回报。
     *
     * @param event 主循环投递的快照。
     */
    void onErrRtnExecOrderInsert(const AsterTd::ErrRtnExecOrderInsertEvent& event)
    {
        check(84, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 84 &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证执行宣告操作错误回报。
     *
     * @param event 主循环投递的快照。
     */
    void onErrRtnExecOrderAction(const AsterTd::ErrRtnExecOrderActionEvent& event)
    {
        check(85, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 85 &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证询价录入错误回报。
     *
     * @param event 主循环投递的快照。
     */
    void onErrRtnForQuoteInsert(const AsterTd::ErrRtnForQuoteInsertEvent& event)
    {
        check(86, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证报价通知。
     *
     * @param event 主循环投递的快照。
     */
    void onRtnQuote(const AsterTd::RtnQuoteEvent& event)
    {
        check(87, event.hasRecord() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证报价录入错误回报。
     *
     * @param event 主循环投递的快照。
     */
    void onErrRtnQuoteInsert(const AsterTd::ErrRtnQuoteInsertEvent& event)
    {
        check(88, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 88 &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证报价操作错误回报。
     *
     * @param event 主循环投递的快照。
     */
    void onErrRtnQuoteAction(const AsterTd::ErrRtnQuoteActionEvent& event)
    {
        check(89, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 89 &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证询价通知。
     *
     * @param event 主循环投递的快照。
     */
    void onRtnForQuoteRsp(const AsterTd::RtnForQuoteRspEvent& event)
    {
        check(90, event.hasRecord() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证保证金监控中心用户令牌。
     *
     * @param event 主循环投递的快照。
     */
    void onRtnCFMMCTradingAccountToken(const AsterTd::RtnCFMMCTradingAccountTokenEvent& event)
    {
        check(91, event.hasRecord() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证批量报单操作错误回报。
     *
     * @param event 主循环投递的快照。
     */
    void onErrRtnBatchOrderAction(const AsterTd::ErrRtnBatchOrderActionEvent& event)
    {
        check(92, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 92 &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证期权自对冲通知。
     *
     * @param event 主循环投递的快照。
     */
    void onRtnOptionSelfClose(const AsterTd::RtnOptionSelfCloseEvent& event)
    {
        check(93, event.hasRecord() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证期权自对冲录入错误回报。
     *
     * @param event 主循环投递的快照。
     */
    void onErrRtnOptionSelfCloseInsert(const AsterTd::ErrRtnOptionSelfCloseInsertEvent& event)
    {
        check(94, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 94 &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证期权自对冲操作错误回报。
     *
     * @param event 主循环投递的快照。
     */
    void onErrRtnOptionSelfCloseAction(const AsterTd::ErrRtnOptionSelfCloseActionEvent& event)
    {
        check(95, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 95 &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证申请组合通知。
     *
     * @param event 主循环投递的快照。
     */
    void onRtnCombAction(const AsterTd::RtnCombActionEvent& event)
    {
        check(96, event.hasRecord() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证申请组合录入错误回报。
     *
     * @param event 主循环投递的快照。
     */
    void onErrRtnCombActionInsert(const AsterTd::ErrRtnCombActionInsertEvent& event)
    {
        check(97, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询签约银行响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryContractBank(const AsterTd::RspQryContractBankEvent& event)
    {
        check(98, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 98 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询预埋单响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryParkedOrder(const AsterTd::RspQryParkedOrderEvent& event)
    {
        check(99, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 99 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询预埋撤单响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryParkedOrderAction(const AsterTd::RspQryParkedOrderActionEvent& event)
    {
        check(100, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 100 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询交易通知响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryTradingNotice(const AsterTd::RspQryTradingNoticeEvent& event)
    {
        check(101, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 101 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询经纪公司交易参数响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryBrokerTradingParams(const AsterTd::RspQryBrokerTradingParamsEvent& event)
    {
        check(102, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 102 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询经纪公司交易算法响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryBrokerTradingAlgos(const AsterTd::RspQryBrokerTradingAlgosEvent& event)
    {
        check(103, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 103 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证请求查询监控中心用户令牌。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQueryCFMMCTradingAccountToken(const AsterTd::RspQueryCFMMCTradingAccountTokenEvent& event)
    {
        check(104, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 104 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证银行发起银行资金转期货通知。
     *
     * @param event 主循环投递的快照。
     */
    void onRtnFromBankToFutureByBank(const AsterTd::RtnFromBankToFutureByBankEvent& event)
    {
        check(105, event.hasRecord() &&
                   event.record().tradeCode == "X");
    }

    /**
     * @brief 验证银行发起期货资金转银行通知。
     *
     * @param event 主循环投递的快照。
     */
    void onRtnFromFutureToBankByBank(const AsterTd::RtnFromFutureToBankByBankEvent& event)
    {
        check(106, event.hasRecord() &&
                   event.record().tradeCode == "X");
    }

    /**
     * @brief 验证银行发起冲正银行转期货通知。
     *
     * @param event 主循环投递的快照。
     */
    void onRtnRepealFromBankToFutureByBank(const AsterTd::RtnRepealFromBankToFutureByBankEvent& event)
    {
        check(107, event.hasRecord() &&
                   event.record().tradeCode == "X");
    }

    /**
     * @brief 验证银行发起冲正期货转银行通知。
     *
     * @param event 主循环投递的快照。
     */
    void onRtnRepealFromFutureToBankByBank(const AsterTd::RtnRepealFromFutureToBankByBankEvent& event)
    {
        check(108, event.hasRecord() &&
                   event.record().tradeCode == "X");
    }

    /**
     * @brief 验证期货发起银行资金转期货通知。
     *
     * @param event 主循环投递的快照。
     */
    void onRtnFromBankToFutureByFuture(const AsterTd::RtnFromBankToFutureByFutureEvent& event)
    {
        check(109, event.hasRecord() &&
                   event.record().tradeCode == "X");
    }

    /**
     * @brief 验证期货发起期货资金转银行通知。
     *
     * @param event 主循环投递的快照。
     */
    void onRtnFromFutureToBankByFuture(const AsterTd::RtnFromFutureToBankByFutureEvent& event)
    {
        check(110, event.hasRecord() &&
                   event.record().tradeCode == "X");
    }

    /**
     * @brief 验证系统运行时期货端手工发起冲正银行转期货请求，银行处理完毕后报盘发回的通知。
     *
     * @param event 主循环投递的快照。
     */
    void onRtnRepealFromBankToFutureByFutureManual(const AsterTd::RtnRepealFromBankToFutureByFutureManualEvent& event)
    {
        check(111, event.hasRecord() &&
                   event.record().tradeCode == "X");
    }

    /**
     * @brief 验证系统运行时期货端手工发起冲正期货转银行请求，银行处理完毕后报盘发回的通知。
     *
     * @param event 主循环投递的快照。
     */
    void onRtnRepealFromFutureToBankByFutureManual(const AsterTd::RtnRepealFromFutureToBankByFutureManualEvent& event)
    {
        check(112, event.hasRecord() &&
                   event.record().tradeCode == "X");
    }

    /**
     * @brief 验证期货发起查询银行余额通知。
     *
     * @param event 主循环投递的快照。
     */
    void onRtnQueryBankBalanceByFuture(const AsterTd::RtnQueryBankBalanceByFutureEvent& event)
    {
        check(113, event.hasRecord() &&
                   event.record().tradeCode == "X");
    }

    /**
     * @brief 验证期货发起银行资金转期货错误回报。
     *
     * @param event 主循环投递的快照。
     */
    void onErrRtnBankToFutureByFuture(const AsterTd::ErrRtnBankToFutureByFutureEvent& event)
    {
        check(114, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 114 &&
                   event.record().tradeCode == "X");
    }

    /**
     * @brief 验证期货发起期货资金转银行错误回报。
     *
     * @param event 主循环投递的快照。
     */
    void onErrRtnFutureToBankByFuture(const AsterTd::ErrRtnFutureToBankByFutureEvent& event)
    {
        check(115, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 115 &&
                   event.record().tradeCode == "X");
    }

    /**
     * @brief 验证系统运行时期货端手工发起冲正银行转期货错误回报。
     *
     * @param event 主循环投递的快照。
     */
    void onErrRtnRepealBankToFutureByFutureManual(const AsterTd::ErrRtnRepealBankToFutureByFutureManualEvent& event)
    {
        check(116, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 116 &&
                   event.record().tradeCode == "X");
    }

    /**
     * @brief 验证系统运行时期货端手工发起冲正期货转银行错误回报。
     *
     * @param event 主循环投递的快照。
     */
    void onErrRtnRepealFutureToBankByFutureManual(const AsterTd::ErrRtnRepealFutureToBankByFutureManualEvent& event)
    {
        check(117, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 117 &&
                   event.record().tradeCode == "X");
    }

    /**
     * @brief 验证期货发起查询银行余额错误回报。
     *
     * @param event 主循环投递的快照。
     */
    void onErrRtnQueryBankBalanceByFuture(const AsterTd::ErrRtnQueryBankBalanceByFutureEvent& event)
    {
        check(118, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 118 &&
                   event.record().tradeCode == "X");
    }

    /**
     * @brief 验证期货发起冲正银行转期货请求，银行处理完毕后报盘发回的通知。
     *
     * @param event 主循环投递的快照。
     */
    void onRtnRepealFromBankToFutureByFuture(const AsterTd::RtnRepealFromBankToFutureByFutureEvent& event)
    {
        check(119, event.hasRecord() &&
                   event.record().tradeCode == "X");
    }

    /**
     * @brief 验证期货发起冲正期货转银行请求，银行处理完毕后报盘发回的通知。
     *
     * @param event 主循环投递的快照。
     */
    void onRtnRepealFromFutureToBankByFuture(const AsterTd::RtnRepealFromFutureToBankByFutureEvent& event)
    {
        check(120, event.hasRecord() &&
                   event.record().tradeCode == "X");
    }

    /**
     * @brief 验证期货发起银行资金转期货应答。
     *
     * @param event 主循环投递的快照。
     */
    void onRspFromBankToFutureByFuture(const AsterTd::RspFromBankToFutureByFutureEvent& event)
    {
        check(121, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 121 &&
                   event.isLast() &&
                   event.record().tradeCode == "X");
    }

    /**
     * @brief 验证期货发起期货资金转银行应答。
     *
     * @param event 主循环投递的快照。
     */
    void onRspFromFutureToBankByFuture(const AsterTd::RspFromFutureToBankByFutureEvent& event)
    {
        check(122, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 122 &&
                   event.isLast() &&
                   event.record().tradeCode == "X");
    }

    /**
     * @brief 验证期货发起查询银行余额应答。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQueryBankAccountMoneyByFuture(const AsterTd::RspQueryBankAccountMoneyByFutureEvent& event)
    {
        check(123, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 123 &&
                   event.isLast() &&
                   event.record().tradeCode == "X");
    }

    /**
     * @brief 验证银行发起银期开户通知。
     *
     * @param event 主循环投递的快照。
     */
    void onRtnOpenAccountByBank(const AsterTd::RtnOpenAccountByBankEvent& event)
    {
        check(124, event.hasRecord() &&
                   event.record().tradeCode == "X");
    }

    /**
     * @brief 验证银行发起银期销户通知。
     *
     * @param event 主循环投递的快照。
     */
    void onRtnCancelAccountByBank(const AsterTd::RtnCancelAccountByBankEvent& event)
    {
        check(125, event.hasRecord() &&
                   event.record().tradeCode == "X");
    }

    /**
     * @brief 验证银行发起变更银行账号通知。
     *
     * @param event 主循环投递的快照。
     */
    void onRtnChangeAccountByBank(const AsterTd::RtnChangeAccountByBankEvent& event)
    {
        check(126, event.hasRecord() &&
                   event.record().tradeCode == "X");
    }

    /**
     * @brief 验证请求查询分类合约响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryClassifiedInstrument(const AsterTd::RspQryClassifiedInstrumentEvent& event)
    {
        check(127, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 127 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证请求组合优惠比例响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryCombPromotionParam(const AsterTd::RspQryCombPromotionParamEvent& event)
    {
        check(128, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 128 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证投资者风险结算持仓查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryRiskSettleInvstPosition(const AsterTd::RspQryRiskSettleInvstPositionEvent& event)
    {
        check(129, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 129 &&
                   event.isLast() &&
                   event.record().instrumentId == "X");
    }

    /**
     * @brief 验证风险结算产品查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryRiskSettleProductStatus(const AsterTd::RspQryRiskSettleProductStatusEvent& event)
    {
        check(130, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 130 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证SPBM期货合约参数查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQrySPBMFutureParameter(const AsterTd::RspQrySPBMFutureParameterEvent& event)
    {
        check(131, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 131 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证SPBM期权合约参数查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQrySPBMOptionParameter(const AsterTd::RspQrySPBMOptionParameterEvent& event)
    {
        check(132, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 132 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证SPBM品种内对锁仓折扣参数查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQrySPBMIntraParameter(const AsterTd::RspQrySPBMIntraParameterEvent& event)
    {
        check(133, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 133 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证SPBM跨品种抵扣参数查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQrySPBMInterParameter(const AsterTd::RspQrySPBMInterParameterEvent& event)
    {
        check(134, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 134 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证SPBM组合保证金套餐查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQrySPBMPortfDefinition(const AsterTd::RspQrySPBMPortfDefinitionEvent& event)
    {
        check(135, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 135 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证投资者SPBM套餐选择查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQrySPBMInvestorPortfDef(const AsterTd::RspQrySPBMInvestorPortfDefEvent& event)
    {
        check(136, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 136 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证投资者新型组合保证金系数查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryInvestorPortfMarginRatio(const AsterTd::RspQryInvestorPortfMarginRatioEvent& event)
    {
        check(137, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 137 &&
                   event.isLast() &&
                   event.record().brokerId == "X");
    }

    /**
     * @brief 验证投资者产品SPBM明细查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryInvestorProdSPBMDetail(const AsterTd::RspQryInvestorProdSPBMDetailEvent& event)
    {
        check(138, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 138 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证投资者商品组SPMM记录查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryInvestorCommoditySPMMMargin(const AsterTd::RspQryInvestorCommoditySPMMMarginEvent& event)
    {
        check(139, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 139 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证投资者商品群SPMM记录查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryInvestorCommodityGroupSPMMMargin(const AsterTd::RspQryInvestorCommodityGroupSPMMMarginEvent& event)
    {
        check(140, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 140 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证SPMM合约参数查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQrySPMMInstParam(const AsterTd::RspQrySPMMInstParamEvent& event)
    {
        check(141, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 141 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证SPMM产品参数查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQrySPMMProductParam(const AsterTd::RspQrySPMMProductParamEvent& event)
    {
        check(142, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 142 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证SPBM附加跨品种抵扣参数查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQrySPBMAddOnInterParameter(const AsterTd::RspQrySPBMAddOnInterParameterEvent& event)
    {
        check(143, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 143 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证RCAMS产品组合信息查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryRCAMSCombProductInfo(const AsterTd::RspQryRCAMSCombProductInfoEvent& event)
    {
        check(144, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 144 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证RCAMS同合约风险对冲参数查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryRCAMSInstrParameter(const AsterTd::RspQryRCAMSInstrParameterEvent& event)
    {
        check(145, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 145 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证RCAMS品种内风险对冲参数查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryRCAMSIntraParameter(const AsterTd::RspQryRCAMSIntraParameterEvent& event)
    {
        check(146, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 146 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证RCAMS跨品种风险折抵参数查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryRCAMSInterParameter(const AsterTd::RspQryRCAMSInterParameterEvent& event)
    {
        check(147, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 147 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证RCAMS空头期权风险调整参数查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryRCAMSShortOptAdjustParam(const AsterTd::RspQryRCAMSShortOptAdjustParamEvent& event)
    {
        check(148, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 148 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证RCAMS策略组合持仓查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryRCAMSInvestorCombPosition(const AsterTd::RspQryRCAMSInvestorCombPositionEvent& event)
    {
        check(149, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 149 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证投资者品种RCAMS保证金查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryInvestorProdRCAMSMargin(const AsterTd::RspQryInvestorProdRCAMSMarginEvent& event)
    {
        check(150, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 150 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证RULE合约保证金参数查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryRULEInstrParameter(const AsterTd::RspQryRULEInstrParameterEvent& event)
    {
        check(151, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 151 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证RULE品种内对锁仓折扣参数查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryRULEIntraParameter(const AsterTd::RspQryRULEIntraParameterEvent& event)
    {
        check(152, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 152 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证RULE跨品种抵扣参数查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryRULEInterParameter(const AsterTd::RspQryRULEInterParameterEvent& event)
    {
        check(153, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 153 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证投资者产品RULE保证金查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryInvestorProdRULEMargin(const AsterTd::RspQryInvestorProdRULEMarginEvent& event)
    {
        check(154, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 154 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

    /**
     * @brief 验证投资者投资者新组保设置查询响应。
     *
     * @param event 主循环投递的快照。
     */
    void onRspQryInvestorPortfSetting(const AsterTd::RspQryInvestorPortfSettingEvent& event)
    {
        check(155, event.hasRecord() &&
                   event.error().code() == 7 &&
                   event.requestId() == 155 &&
                   event.isLast() &&
                   event.record().exchangeId == "X");
    }

private:
    std::thread::id m_thread; ///< 主循环线程。
    int m_count; ///< 已收到的回调数量。
    bool m_passed; ///< 已收到的回调是否都符合预期。
};

/**
 * @brief 在主循环启动前销毁回调来源，验证异步快照的独立性。
 *
 * @param argc 参数个数。
 * @param argv 启动参数。
 *
 * @return 全部通过返回零。
 */
int main(int argc, char* argv[])
{
    AsterEventEngine engine(argc, argv);
    TdReceiver receiver;
    if (!receiver.subscribe(engine))
    {
        return 2;
    }
    {
        OfflineTdApi api(&engine);
        std::thread worker(&OfflineTdApi::replay, &api);
        worker.join();
    }
    engine.post(&engine, &AsterEventEngine::quit);
    const int status = engine.exec();
    const std::size_t removed = engine.unsubscribe(&receiver);
    return status == 0 && receiver.passed() && removed == 155 ? 0 : 1;
}
