#pragma once

#include <ThostFtdcTraderApi.h>

/**
 * @brief CTP 交易回调骨架，仅供 ctp 目录内部使用；全部回调留空。
 */
class AsterTdApi : private CThostFtdcTraderSpi
{
private:
    /**
     * @brief CTP 交易原生回调 OnFrontConnected，当前留空。
     */
    void OnFrontConnected() override;

    /**
     * @brief CTP 交易原生回调 OnFrontDisconnected，当前留空。
     *
     * @param nReason SDK 原始参数，当前不处理。
     */
    void OnFrontDisconnected(int nReason) override;

    /**
     * @brief CTP 交易原生回调 OnHeartBeatWarning，当前留空。
     *
     * @param nTimeLapse SDK 原始参数，当前不处理。
     */
    void OnHeartBeatWarning(int nTimeLapse) override;

    /**
     * @brief CTP 交易原生回调 OnRspAuthenticate，当前留空。
     *
     * @param pRspAuthenticateField SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspAuthenticate(CThostFtdcRspAuthenticateField* pRspAuthenticateField, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspUserLogin，当前留空。
     *
     * @param pRspUserLogin SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspUserLogin(CThostFtdcRspUserLoginField* pRspUserLogin, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspUserLogout，当前留空。
     *
     * @param pUserLogout SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspUserLogout(CThostFtdcUserLogoutField* pUserLogout, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspUserPasswordUpdate，当前留空。
     *
     * @param pUserPasswordUpdate SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspUserPasswordUpdate(CThostFtdcUserPasswordUpdateField* pUserPasswordUpdate, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspTradingAccountPasswordUpdate，当前留空。
     *
     * @param pTradingAccountPasswordUpdate SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspTradingAccountPasswordUpdate(CThostFtdcTradingAccountPasswordUpdateField* pTradingAccountPasswordUpdate, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspUserAuthMethod，当前留空。
     *
     * @param pRspUserAuthMethod SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspUserAuthMethod(CThostFtdcRspUserAuthMethodField* pRspUserAuthMethod, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspGenUserCaptcha，当前留空。
     *
     * @param pRspGenUserCaptcha SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspGenUserCaptcha(CThostFtdcRspGenUserCaptchaField* pRspGenUserCaptcha, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspGenUserText，当前留空。
     *
     * @param pRspGenUserText SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspGenUserText(CThostFtdcRspGenUserTextField* pRspGenUserText, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspOrderInsert，当前留空。
     *
     * @param pInputOrder SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspOrderInsert(CThostFtdcInputOrderField* pInputOrder, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspParkedOrderInsert，当前留空。
     *
     * @param pParkedOrder SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspParkedOrderInsert(CThostFtdcParkedOrderField* pParkedOrder, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspParkedOrderAction，当前留空。
     *
     * @param pParkedOrderAction SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspParkedOrderAction(CThostFtdcParkedOrderActionField* pParkedOrderAction, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspOrderAction，当前留空。
     *
     * @param pInputOrderAction SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspOrderAction(CThostFtdcInputOrderActionField* pInputOrderAction, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryMaxOrderVolume，当前留空。
     *
     * @param pQryMaxOrderVolume SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryMaxOrderVolume(CThostFtdcQryMaxOrderVolumeField* pQryMaxOrderVolume, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspSettlementInfoConfirm，当前留空。
     *
     * @param pSettlementInfoConfirm SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspSettlementInfoConfirm(CThostFtdcSettlementInfoConfirmField* pSettlementInfoConfirm, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspRemoveParkedOrder，当前留空。
     *
     * @param pRemoveParkedOrder SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspRemoveParkedOrder(CThostFtdcRemoveParkedOrderField* pRemoveParkedOrder, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspRemoveParkedOrderAction，当前留空。
     *
     * @param pRemoveParkedOrderAction SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspRemoveParkedOrderAction(CThostFtdcRemoveParkedOrderActionField* pRemoveParkedOrderAction, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspExecOrderInsert，当前留空。
     *
     * @param pInputExecOrder SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspExecOrderInsert(CThostFtdcInputExecOrderField* pInputExecOrder, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspExecOrderAction，当前留空。
     *
     * @param pInputExecOrderAction SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspExecOrderAction(CThostFtdcInputExecOrderActionField* pInputExecOrderAction, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspForQuoteInsert，当前留空。
     *
     * @param pInputForQuote SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspForQuoteInsert(CThostFtdcInputForQuoteField* pInputForQuote, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQuoteInsert，当前留空。
     *
     * @param pInputQuote SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQuoteInsert(CThostFtdcInputQuoteField* pInputQuote, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQuoteAction，当前留空。
     *
     * @param pInputQuoteAction SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQuoteAction(CThostFtdcInputQuoteActionField* pInputQuoteAction, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspBatchOrderAction，当前留空。
     *
     * @param pInputBatchOrderAction SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspBatchOrderAction(CThostFtdcInputBatchOrderActionField* pInputBatchOrderAction, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspOptionSelfCloseInsert，当前留空。
     *
     * @param pInputOptionSelfClose SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspOptionSelfCloseInsert(CThostFtdcInputOptionSelfCloseField* pInputOptionSelfClose, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspOptionSelfCloseAction，当前留空。
     *
     * @param pInputOptionSelfCloseAction SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspOptionSelfCloseAction(CThostFtdcInputOptionSelfCloseActionField* pInputOptionSelfCloseAction, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspCombActionInsert，当前留空。
     *
     * @param pInputCombAction SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspCombActionInsert(CThostFtdcInputCombActionField* pInputCombAction, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryOrder，当前留空。
     *
     * @param pOrder SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryOrder(CThostFtdcOrderField* pOrder, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryTrade，当前留空。
     *
     * @param pTrade SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryTrade(CThostFtdcTradeField* pTrade, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryInvestorPosition，当前留空。
     *
     * @param pInvestorPosition SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryInvestorPosition(CThostFtdcInvestorPositionField* pInvestorPosition, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryTradingAccount，当前留空。
     *
     * @param pTradingAccount SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryTradingAccount(CThostFtdcTradingAccountField* pTradingAccount, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryInvestor，当前留空。
     *
     * @param pInvestor SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryInvestor(CThostFtdcInvestorField* pInvestor, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryTradingCode，当前留空。
     *
     * @param pTradingCode SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryTradingCode(CThostFtdcTradingCodeField* pTradingCode, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryInstrumentMarginRate，当前留空。
     *
     * @param pInstrumentMarginRate SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryInstrumentMarginRate(CThostFtdcInstrumentMarginRateField* pInstrumentMarginRate, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryInstrumentCommissionRate，当前留空。
     *
     * @param pInstrumentCommissionRate SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryInstrumentCommissionRate(CThostFtdcInstrumentCommissionRateField* pInstrumentCommissionRate, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryExchange，当前留空。
     *
     * @param pExchange SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryExchange(CThostFtdcExchangeField* pExchange, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryProduct，当前留空。
     *
     * @param pProduct SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryProduct(CThostFtdcProductField* pProduct, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryInstrument，当前留空。
     *
     * @param pInstrument SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryInstrument(CThostFtdcInstrumentField* pInstrument, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryDepthMarketData，当前留空。
     *
     * @param pDepthMarketData SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryDepthMarketData(CThostFtdcDepthMarketDataField* pDepthMarketData, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryTraderOffer，当前留空。
     *
     * @param pTraderOffer SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryTraderOffer(CThostFtdcTraderOfferField* pTraderOffer, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQrySettlementInfo，当前留空。
     *
     * @param pSettlementInfo SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQrySettlementInfo(CThostFtdcSettlementInfoField* pSettlementInfo, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryTransferBank，当前留空。
     *
     * @param pTransferBank SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryTransferBank(CThostFtdcTransferBankField* pTransferBank, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryInvestorPositionDetail，当前留空。
     *
     * @param pInvestorPositionDetail SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryInvestorPositionDetail(CThostFtdcInvestorPositionDetailField* pInvestorPositionDetail, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryNotice，当前留空。
     *
     * @param pNotice SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryNotice(CThostFtdcNoticeField* pNotice, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQrySettlementInfoConfirm，当前留空。
     *
     * @param pSettlementInfoConfirm SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQrySettlementInfoConfirm(CThostFtdcSettlementInfoConfirmField* pSettlementInfoConfirm, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryInvestorPositionCombineDetail，当前留空。
     *
     * @param pInvestorPositionCombineDetail SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryInvestorPositionCombineDetail(CThostFtdcInvestorPositionCombineDetailField* pInvestorPositionCombineDetail, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryCFMMCTradingAccountKey，当前留空。
     *
     * @param pCFMMCTradingAccountKey SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryCFMMCTradingAccountKey(CThostFtdcCFMMCTradingAccountKeyField* pCFMMCTradingAccountKey, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryEWarrantOffset，当前留空。
     *
     * @param pEWarrantOffset SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryEWarrantOffset(CThostFtdcEWarrantOffsetField* pEWarrantOffset, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryInvestorProductGroupMargin，当前留空。
     *
     * @param pInvestorProductGroupMargin SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryInvestorProductGroupMargin(CThostFtdcInvestorProductGroupMarginField* pInvestorProductGroupMargin, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryExchangeMarginRate，当前留空。
     *
     * @param pExchangeMarginRate SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryExchangeMarginRate(CThostFtdcExchangeMarginRateField* pExchangeMarginRate, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryExchangeMarginRateAdjust，当前留空。
     *
     * @param pExchangeMarginRateAdjust SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryExchangeMarginRateAdjust(CThostFtdcExchangeMarginRateAdjustField* pExchangeMarginRateAdjust, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryExchangeRate，当前留空。
     *
     * @param pExchangeRate SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryExchangeRate(CThostFtdcExchangeRateField* pExchangeRate, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQrySecAgentACIDMap，当前留空。
     *
     * @param pSecAgentACIDMap SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQrySecAgentACIDMap(CThostFtdcSecAgentACIDMapField* pSecAgentACIDMap, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryProductExchRate，当前留空。
     *
     * @param pProductExchRate SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryProductExchRate(CThostFtdcProductExchRateField* pProductExchRate, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryProductGroup，当前留空。
     *
     * @param pProductGroup SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryProductGroup(CThostFtdcProductGroupField* pProductGroup, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryMMInstrumentCommissionRate，当前留空。
     *
     * @param pMMInstrumentCommissionRate SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryMMInstrumentCommissionRate(CThostFtdcMMInstrumentCommissionRateField* pMMInstrumentCommissionRate, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryMMOptionInstrCommRate，当前留空。
     *
     * @param pMMOptionInstrCommRate SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryMMOptionInstrCommRate(CThostFtdcMMOptionInstrCommRateField* pMMOptionInstrCommRate, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryInstrumentOrderCommRate，当前留空。
     *
     * @param pInstrumentOrderCommRate SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryInstrumentOrderCommRate(CThostFtdcInstrumentOrderCommRateField* pInstrumentOrderCommRate, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQrySecAgentTradingAccount，当前留空。
     *
     * @param pTradingAccount SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQrySecAgentTradingAccount(CThostFtdcTradingAccountField* pTradingAccount, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQrySecAgentCheckMode，当前留空。
     *
     * @param pSecAgentCheckMode SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQrySecAgentCheckMode(CThostFtdcSecAgentCheckModeField* pSecAgentCheckMode, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQrySecAgentTradeInfo，当前留空。
     *
     * @param pSecAgentTradeInfo SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQrySecAgentTradeInfo(CThostFtdcSecAgentTradeInfoField* pSecAgentTradeInfo, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryOptionInstrTradeCost，当前留空。
     *
     * @param pOptionInstrTradeCost SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryOptionInstrTradeCost(CThostFtdcOptionInstrTradeCostField* pOptionInstrTradeCost, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryOptionInstrCommRate，当前留空。
     *
     * @param pOptionInstrCommRate SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryOptionInstrCommRate(CThostFtdcOptionInstrCommRateField* pOptionInstrCommRate, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryExecOrder，当前留空。
     *
     * @param pExecOrder SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryExecOrder(CThostFtdcExecOrderField* pExecOrder, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryForQuote，当前留空。
     *
     * @param pForQuote SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryForQuote(CThostFtdcForQuoteField* pForQuote, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryQuote，当前留空。
     *
     * @param pQuote SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryQuote(CThostFtdcQuoteField* pQuote, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryOptionSelfClose，当前留空。
     *
     * @param pOptionSelfClose SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryOptionSelfClose(CThostFtdcOptionSelfCloseField* pOptionSelfClose, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryInvestUnit，当前留空。
     *
     * @param pInvestUnit SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryInvestUnit(CThostFtdcInvestUnitField* pInvestUnit, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryCombInstrumentGuard，当前留空。
     *
     * @param pCombInstrumentGuard SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryCombInstrumentGuard(CThostFtdcCombInstrumentGuardField* pCombInstrumentGuard, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryCombAction，当前留空。
     *
     * @param pCombAction SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryCombAction(CThostFtdcCombActionField* pCombAction, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryTransferSerial，当前留空。
     *
     * @param pTransferSerial SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryTransferSerial(CThostFtdcTransferSerialField* pTransferSerial, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryAccountregister，当前留空。
     *
     * @param pAccountregister SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryAccountregister(CThostFtdcAccountregisterField* pAccountregister, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspError，当前留空。
     *
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspError(CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRtnOrder，当前留空。
     *
     * @param pOrder SDK 原始参数，当前不处理。
     */
    void OnRtnOrder(CThostFtdcOrderField* pOrder) override;

    /**
     * @brief CTP 交易原生回调 OnRtnTrade，当前留空。
     *
     * @param pTrade SDK 原始参数，当前不处理。
     */
    void OnRtnTrade(CThostFtdcTradeField* pTrade) override;

    /**
     * @brief CTP 交易原生回调 OnErrRtnOrderInsert，当前留空。
     *
     * @param pInputOrder SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     */
    void OnErrRtnOrderInsert(CThostFtdcInputOrderField* pInputOrder, CThostFtdcRspInfoField* pRspInfo) override;

    /**
     * @brief CTP 交易原生回调 OnErrRtnOrderAction，当前留空。
     *
     * @param pOrderAction SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     */
    void OnErrRtnOrderAction(CThostFtdcOrderActionField* pOrderAction, CThostFtdcRspInfoField* pRspInfo) override;

    /**
     * @brief CTP 交易原生回调 OnRtnInstrumentStatus，当前留空。
     *
     * @param pInstrumentStatus SDK 原始参数，当前不处理。
     */
    void OnRtnInstrumentStatus(CThostFtdcInstrumentStatusField* pInstrumentStatus) override;

    /**
     * @brief CTP 交易原生回调 OnRtnBulletin，当前留空。
     *
     * @param pBulletin SDK 原始参数，当前不处理。
     */
    void OnRtnBulletin(CThostFtdcBulletinField* pBulletin) override;

    /**
     * @brief CTP 交易原生回调 OnRtnTradingNotice，当前留空。
     *
     * @param pTradingNoticeInfo SDK 原始参数，当前不处理。
     */
    void OnRtnTradingNotice(CThostFtdcTradingNoticeInfoField* pTradingNoticeInfo) override;

    /**
     * @brief CTP 交易原生回调 OnRtnErrorConditionalOrder，当前留空。
     *
     * @param pErrorConditionalOrder SDK 原始参数，当前不处理。
     */
    void OnRtnErrorConditionalOrder(CThostFtdcErrorConditionalOrderField* pErrorConditionalOrder) override;

    /**
     * @brief CTP 交易原生回调 OnRtnExecOrder，当前留空。
     *
     * @param pExecOrder SDK 原始参数，当前不处理。
     */
    void OnRtnExecOrder(CThostFtdcExecOrderField* pExecOrder) override;

    /**
     * @brief CTP 交易原生回调 OnErrRtnExecOrderInsert，当前留空。
     *
     * @param pInputExecOrder SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     */
    void OnErrRtnExecOrderInsert(CThostFtdcInputExecOrderField* pInputExecOrder, CThostFtdcRspInfoField* pRspInfo) override;

    /**
     * @brief CTP 交易原生回调 OnErrRtnExecOrderAction，当前留空。
     *
     * @param pExecOrderAction SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     */
    void OnErrRtnExecOrderAction(CThostFtdcExecOrderActionField* pExecOrderAction, CThostFtdcRspInfoField* pRspInfo) override;

    /**
     * @brief CTP 交易原生回调 OnErrRtnForQuoteInsert，当前留空。
     *
     * @param pInputForQuote SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     */
    void OnErrRtnForQuoteInsert(CThostFtdcInputForQuoteField* pInputForQuote, CThostFtdcRspInfoField* pRspInfo) override;

    /**
     * @brief CTP 交易原生回调 OnRtnQuote，当前留空。
     *
     * @param pQuote SDK 原始参数，当前不处理。
     */
    void OnRtnQuote(CThostFtdcQuoteField* pQuote) override;

    /**
     * @brief CTP 交易原生回调 OnErrRtnQuoteInsert，当前留空。
     *
     * @param pInputQuote SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     */
    void OnErrRtnQuoteInsert(CThostFtdcInputQuoteField* pInputQuote, CThostFtdcRspInfoField* pRspInfo) override;

    /**
     * @brief CTP 交易原生回调 OnErrRtnQuoteAction，当前留空。
     *
     * @param pQuoteAction SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     */
    void OnErrRtnQuoteAction(CThostFtdcQuoteActionField* pQuoteAction, CThostFtdcRspInfoField* pRspInfo) override;

    /**
     * @brief CTP 交易原生回调 OnRtnForQuoteRsp，当前留空。
     *
     * @param pForQuoteRsp SDK 原始参数，当前不处理。
     */
    void OnRtnForQuoteRsp(CThostFtdcForQuoteRspField* pForQuoteRsp) override;

    /**
     * @brief CTP 交易原生回调 OnRtnCFMMCTradingAccountToken，当前留空。
     *
     * @param pCFMMCTradingAccountToken SDK 原始参数，当前不处理。
     */
    void OnRtnCFMMCTradingAccountToken(CThostFtdcCFMMCTradingAccountTokenField* pCFMMCTradingAccountToken) override;

    /**
     * @brief CTP 交易原生回调 OnErrRtnBatchOrderAction，当前留空。
     *
     * @param pBatchOrderAction SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     */
    void OnErrRtnBatchOrderAction(CThostFtdcBatchOrderActionField* pBatchOrderAction, CThostFtdcRspInfoField* pRspInfo) override;

    /**
     * @brief CTP 交易原生回调 OnRtnOptionSelfClose，当前留空。
     *
     * @param pOptionSelfClose SDK 原始参数，当前不处理。
     */
    void OnRtnOptionSelfClose(CThostFtdcOptionSelfCloseField* pOptionSelfClose) override;

    /**
     * @brief CTP 交易原生回调 OnErrRtnOptionSelfCloseInsert，当前留空。
     *
     * @param pInputOptionSelfClose SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     */
    void OnErrRtnOptionSelfCloseInsert(CThostFtdcInputOptionSelfCloseField* pInputOptionSelfClose, CThostFtdcRspInfoField* pRspInfo) override;

    /**
     * @brief CTP 交易原生回调 OnErrRtnOptionSelfCloseAction，当前留空。
     *
     * @param pOptionSelfCloseAction SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     */
    void OnErrRtnOptionSelfCloseAction(CThostFtdcOptionSelfCloseActionField* pOptionSelfCloseAction, CThostFtdcRspInfoField* pRspInfo) override;

    /**
     * @brief CTP 交易原生回调 OnRtnCombAction，当前留空。
     *
     * @param pCombAction SDK 原始参数，当前不处理。
     */
    void OnRtnCombAction(CThostFtdcCombActionField* pCombAction) override;

    /**
     * @brief CTP 交易原生回调 OnErrRtnCombActionInsert，当前留空。
     *
     * @param pInputCombAction SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     */
    void OnErrRtnCombActionInsert(CThostFtdcInputCombActionField* pInputCombAction, CThostFtdcRspInfoField* pRspInfo) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryContractBank，当前留空。
     *
     * @param pContractBank SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryContractBank(CThostFtdcContractBankField* pContractBank, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryParkedOrder，当前留空。
     *
     * @param pParkedOrder SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryParkedOrder(CThostFtdcParkedOrderField* pParkedOrder, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryParkedOrderAction，当前留空。
     *
     * @param pParkedOrderAction SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryParkedOrderAction(CThostFtdcParkedOrderActionField* pParkedOrderAction, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryTradingNotice，当前留空。
     *
     * @param pTradingNotice SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryTradingNotice(CThostFtdcTradingNoticeField* pTradingNotice, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryBrokerTradingParams，当前留空。
     *
     * @param pBrokerTradingParams SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryBrokerTradingParams(CThostFtdcBrokerTradingParamsField* pBrokerTradingParams, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryBrokerTradingAlgos，当前留空。
     *
     * @param pBrokerTradingAlgos SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryBrokerTradingAlgos(CThostFtdcBrokerTradingAlgosField* pBrokerTradingAlgos, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQueryCFMMCTradingAccountToken，当前留空。
     *
     * @param pQueryCFMMCTradingAccountToken SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQueryCFMMCTradingAccountToken(CThostFtdcQueryCFMMCTradingAccountTokenField* pQueryCFMMCTradingAccountToken, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRtnFromBankToFutureByBank，当前留空。
     *
     * @param pRspTransfer SDK 原始参数，当前不处理。
     */
    void OnRtnFromBankToFutureByBank(CThostFtdcRspTransferField* pRspTransfer) override;

    /**
     * @brief CTP 交易原生回调 OnRtnFromFutureToBankByBank，当前留空。
     *
     * @param pRspTransfer SDK 原始参数，当前不处理。
     */
    void OnRtnFromFutureToBankByBank(CThostFtdcRspTransferField* pRspTransfer) override;

    /**
     * @brief CTP 交易原生回调 OnRtnRepealFromBankToFutureByBank，当前留空。
     *
     * @param pRspRepeal SDK 原始参数，当前不处理。
     */
    void OnRtnRepealFromBankToFutureByBank(CThostFtdcRspRepealField* pRspRepeal) override;

    /**
     * @brief CTP 交易原生回调 OnRtnRepealFromFutureToBankByBank，当前留空。
     *
     * @param pRspRepeal SDK 原始参数，当前不处理。
     */
    void OnRtnRepealFromFutureToBankByBank(CThostFtdcRspRepealField* pRspRepeal) override;

    /**
     * @brief CTP 交易原生回调 OnRtnFromBankToFutureByFuture，当前留空。
     *
     * @param pRspTransfer SDK 原始参数，当前不处理。
     */
    void OnRtnFromBankToFutureByFuture(CThostFtdcRspTransferField* pRspTransfer) override;

    /**
     * @brief CTP 交易原生回调 OnRtnFromFutureToBankByFuture，当前留空。
     *
     * @param pRspTransfer SDK 原始参数，当前不处理。
     */
    void OnRtnFromFutureToBankByFuture(CThostFtdcRspTransferField* pRspTransfer) override;

    /**
     * @brief CTP 交易原生回调 OnRtnRepealFromBankToFutureByFutureManual，当前留空。
     *
     * @param pRspRepeal SDK 原始参数，当前不处理。
     */
    void OnRtnRepealFromBankToFutureByFutureManual(CThostFtdcRspRepealField* pRspRepeal) override;

    /**
     * @brief CTP 交易原生回调 OnRtnRepealFromFutureToBankByFutureManual，当前留空。
     *
     * @param pRspRepeal SDK 原始参数，当前不处理。
     */
    void OnRtnRepealFromFutureToBankByFutureManual(CThostFtdcRspRepealField* pRspRepeal) override;

    /**
     * @brief CTP 交易原生回调 OnRtnQueryBankBalanceByFuture，当前留空。
     *
     * @param pNotifyQueryAccount SDK 原始参数，当前不处理。
     */
    void OnRtnQueryBankBalanceByFuture(CThostFtdcNotifyQueryAccountField* pNotifyQueryAccount) override;

    /**
     * @brief CTP 交易原生回调 OnErrRtnBankToFutureByFuture，当前留空。
     *
     * @param pReqTransfer SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     */
    void OnErrRtnBankToFutureByFuture(CThostFtdcReqTransferField* pReqTransfer, CThostFtdcRspInfoField* pRspInfo) override;

    /**
     * @brief CTP 交易原生回调 OnErrRtnFutureToBankByFuture，当前留空。
     *
     * @param pReqTransfer SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     */
    void OnErrRtnFutureToBankByFuture(CThostFtdcReqTransferField* pReqTransfer, CThostFtdcRspInfoField* pRspInfo) override;

    /**
     * @brief CTP 交易原生回调 OnErrRtnRepealBankToFutureByFutureManual，当前留空。
     *
     * @param pReqRepeal SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     */
    void OnErrRtnRepealBankToFutureByFutureManual(CThostFtdcReqRepealField* pReqRepeal, CThostFtdcRspInfoField* pRspInfo) override;

    /**
     * @brief CTP 交易原生回调 OnErrRtnRepealFutureToBankByFutureManual，当前留空。
     *
     * @param pReqRepeal SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     */
    void OnErrRtnRepealFutureToBankByFutureManual(CThostFtdcReqRepealField* pReqRepeal, CThostFtdcRspInfoField* pRspInfo) override;

    /**
     * @brief CTP 交易原生回调 OnErrRtnQueryBankBalanceByFuture，当前留空。
     *
     * @param pReqQueryAccount SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     */
    void OnErrRtnQueryBankBalanceByFuture(CThostFtdcReqQueryAccountField* pReqQueryAccount, CThostFtdcRspInfoField* pRspInfo) override;

    /**
     * @brief CTP 交易原生回调 OnRtnRepealFromBankToFutureByFuture，当前留空。
     *
     * @param pRspRepeal SDK 原始参数，当前不处理。
     */
    void OnRtnRepealFromBankToFutureByFuture(CThostFtdcRspRepealField* pRspRepeal) override;

    /**
     * @brief CTP 交易原生回调 OnRtnRepealFromFutureToBankByFuture，当前留空。
     *
     * @param pRspRepeal SDK 原始参数，当前不处理。
     */
    void OnRtnRepealFromFutureToBankByFuture(CThostFtdcRspRepealField* pRspRepeal) override;

    /**
     * @brief CTP 交易原生回调 OnRspFromBankToFutureByFuture，当前留空。
     *
     * @param pReqTransfer SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspFromBankToFutureByFuture(CThostFtdcReqTransferField* pReqTransfer, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspFromFutureToBankByFuture，当前留空。
     *
     * @param pReqTransfer SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspFromFutureToBankByFuture(CThostFtdcReqTransferField* pReqTransfer, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQueryBankAccountMoneyByFuture，当前留空。
     *
     * @param pReqQueryAccount SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQueryBankAccountMoneyByFuture(CThostFtdcReqQueryAccountField* pReqQueryAccount, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRtnOpenAccountByBank，当前留空。
     *
     * @param pOpenAccount SDK 原始参数，当前不处理。
     */
    void OnRtnOpenAccountByBank(CThostFtdcOpenAccountField* pOpenAccount) override;

    /**
     * @brief CTP 交易原生回调 OnRtnCancelAccountByBank，当前留空。
     *
     * @param pCancelAccount SDK 原始参数，当前不处理。
     */
    void OnRtnCancelAccountByBank(CThostFtdcCancelAccountField* pCancelAccount) override;

    /**
     * @brief CTP 交易原生回调 OnRtnChangeAccountByBank，当前留空。
     *
     * @param pChangeAccount SDK 原始参数，当前不处理。
     */
    void OnRtnChangeAccountByBank(CThostFtdcChangeAccountField* pChangeAccount) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryClassifiedInstrument，当前留空。
     *
     * @param pInstrument SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryClassifiedInstrument(CThostFtdcInstrumentField* pInstrument, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryCombPromotionParam，当前留空。
     *
     * @param pCombPromotionParam SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryCombPromotionParam(CThostFtdcCombPromotionParamField* pCombPromotionParam, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryRiskSettleInvstPosition，当前留空。
     *
     * @param pRiskSettleInvstPosition SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryRiskSettleInvstPosition(CThostFtdcRiskSettleInvstPositionField* pRiskSettleInvstPosition, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryRiskSettleProductStatus，当前留空。
     *
     * @param pRiskSettleProductStatus SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryRiskSettleProductStatus(CThostFtdcRiskSettleProductStatusField* pRiskSettleProductStatus, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQrySPBMFutureParameter，当前留空。
     *
     * @param pSPBMFutureParameter SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQrySPBMFutureParameter(CThostFtdcSPBMFutureParameterField* pSPBMFutureParameter, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQrySPBMOptionParameter，当前留空。
     *
     * @param pSPBMOptionParameter SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQrySPBMOptionParameter(CThostFtdcSPBMOptionParameterField* pSPBMOptionParameter, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQrySPBMIntraParameter，当前留空。
     *
     * @param pSPBMIntraParameter SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQrySPBMIntraParameter(CThostFtdcSPBMIntraParameterField* pSPBMIntraParameter, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQrySPBMInterParameter，当前留空。
     *
     * @param pSPBMInterParameter SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQrySPBMInterParameter(CThostFtdcSPBMInterParameterField* pSPBMInterParameter, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQrySPBMPortfDefinition，当前留空。
     *
     * @param pSPBMPortfDefinition SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQrySPBMPortfDefinition(CThostFtdcSPBMPortfDefinitionField* pSPBMPortfDefinition, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQrySPBMInvestorPortfDef，当前留空。
     *
     * @param pSPBMInvestorPortfDef SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQrySPBMInvestorPortfDef(CThostFtdcSPBMInvestorPortfDefField* pSPBMInvestorPortfDef, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryInvestorPortfMarginRatio，当前留空。
     *
     * @param pInvestorPortfMarginRatio SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryInvestorPortfMarginRatio(CThostFtdcInvestorPortfMarginRatioField* pInvestorPortfMarginRatio, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryInvestorProdSPBMDetail，当前留空。
     *
     * @param pInvestorProdSPBMDetail SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryInvestorProdSPBMDetail(CThostFtdcInvestorProdSPBMDetailField* pInvestorProdSPBMDetail, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryInvestorCommoditySPMMMargin，当前留空。
     *
     * @param pInvestorCommoditySPMMMargin SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryInvestorCommoditySPMMMargin(CThostFtdcInvestorCommoditySPMMMarginField* pInvestorCommoditySPMMMargin, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryInvestorCommodityGroupSPMMMargin，当前留空。
     *
     * @param pInvestorCommodityGroupSPMMMargin SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryInvestorCommodityGroupSPMMMargin(CThostFtdcInvestorCommodityGroupSPMMMarginField* pInvestorCommodityGroupSPMMMargin, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQrySPMMInstParam，当前留空。
     *
     * @param pSPMMInstParam SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQrySPMMInstParam(CThostFtdcSPMMInstParamField* pSPMMInstParam, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQrySPMMProductParam，当前留空。
     *
     * @param pSPMMProductParam SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQrySPMMProductParam(CThostFtdcSPMMProductParamField* pSPMMProductParam, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQrySPBMAddOnInterParameter，当前留空。
     *
     * @param pSPBMAddOnInterParameter SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQrySPBMAddOnInterParameter(CThostFtdcSPBMAddOnInterParameterField* pSPBMAddOnInterParameter, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryRCAMSCombProductInfo，当前留空。
     *
     * @param pRCAMSCombProductInfo SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryRCAMSCombProductInfo(CThostFtdcRCAMSCombProductInfoField* pRCAMSCombProductInfo, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryRCAMSInstrParameter，当前留空。
     *
     * @param pRCAMSInstrParameter SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryRCAMSInstrParameter(CThostFtdcRCAMSInstrParameterField* pRCAMSInstrParameter, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryRCAMSIntraParameter，当前留空。
     *
     * @param pRCAMSIntraParameter SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryRCAMSIntraParameter(CThostFtdcRCAMSIntraParameterField* pRCAMSIntraParameter, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryRCAMSInterParameter，当前留空。
     *
     * @param pRCAMSInterParameter SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryRCAMSInterParameter(CThostFtdcRCAMSInterParameterField* pRCAMSInterParameter, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryRCAMSShortOptAdjustParam，当前留空。
     *
     * @param pRCAMSShortOptAdjustParam SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryRCAMSShortOptAdjustParam(CThostFtdcRCAMSShortOptAdjustParamField* pRCAMSShortOptAdjustParam, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryRCAMSInvestorCombPosition，当前留空。
     *
     * @param pRCAMSInvestorCombPosition SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryRCAMSInvestorCombPosition(CThostFtdcRCAMSInvestorCombPositionField* pRCAMSInvestorCombPosition, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryInvestorProdRCAMSMargin，当前留空。
     *
     * @param pInvestorProdRCAMSMargin SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryInvestorProdRCAMSMargin(CThostFtdcInvestorProdRCAMSMarginField* pInvestorProdRCAMSMargin, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryRULEInstrParameter，当前留空。
     *
     * @param pRULEInstrParameter SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryRULEInstrParameter(CThostFtdcRULEInstrParameterField* pRULEInstrParameter, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryRULEIntraParameter，当前留空。
     *
     * @param pRULEIntraParameter SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryRULEIntraParameter(CThostFtdcRULEIntraParameterField* pRULEIntraParameter, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryRULEInterParameter，当前留空。
     *
     * @param pRULEInterParameter SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryRULEInterParameter(CThostFtdcRULEInterParameterField* pRULEInterParameter, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryInvestorProdRULEMargin，当前留空。
     *
     * @param pInvestorProdRULEMargin SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryInvestorProdRULEMargin(CThostFtdcInvestorProdRULEMarginField* pInvestorProdRULEMargin, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 交易原生回调 OnRspQryInvestorPortfSetting，当前留空。
     *
     * @param pInvestorPortfSetting SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryInvestorPortfSetting(CThostFtdcInvestorPortfSettingField* pInvestorPortfSetting, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;
};
