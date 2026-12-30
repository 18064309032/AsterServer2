#pragma once

#include <ThostFtdcMdApi.h>

/**
 * @brief CTP 行情回调骨架，仅供 ctp 目录内部使用；全部回调留空。
 */
class AsterMdApi : private CThostFtdcMdSpi
{
private:
    /**
     * @brief CTP 行情原生回调 OnFrontConnected，当前留空。
     */
    void OnFrontConnected() override;

    /**
     * @brief CTP 行情原生回调 OnFrontDisconnected，当前留空。
     *
     * @param nReason SDK 原始参数，当前不处理。
     */
    void OnFrontDisconnected(int nReason) override;

    /**
     * @brief CTP 行情原生回调 OnHeartBeatWarning，当前留空。
     *
     * @param nTimeLapse SDK 原始参数，当前不处理。
     */
    void OnHeartBeatWarning(int nTimeLapse) override;

    /**
     * @brief CTP 行情原生回调 OnRspUserLogin，当前留空。
     *
     * @param pRspUserLogin SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspUserLogin(CThostFtdcRspUserLoginField* pRspUserLogin, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 行情原生回调 OnRspUserLogout，当前留空。
     *
     * @param pUserLogout SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspUserLogout(CThostFtdcUserLogoutField* pUserLogout, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 行情原生回调 OnRspQryMulticastInstrument，当前留空。
     *
     * @param pMulticastInstrument SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspQryMulticastInstrument(CThostFtdcMulticastInstrumentField* pMulticastInstrument, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 行情原生回调 OnRspError，当前留空。
     *
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspError(CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 行情原生回调 OnRspSubMarketData，当前留空。
     *
     * @param pSpecificInstrument SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspSubMarketData(CThostFtdcSpecificInstrumentField* pSpecificInstrument, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 行情原生回调 OnRspUnSubMarketData，当前留空。
     *
     * @param pSpecificInstrument SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspUnSubMarketData(CThostFtdcSpecificInstrumentField* pSpecificInstrument, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 行情原生回调 OnRspSubForQuoteRsp，当前留空。
     *
     * @param pSpecificInstrument SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspSubForQuoteRsp(CThostFtdcSpecificInstrumentField* pSpecificInstrument, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 行情原生回调 OnRspUnSubForQuoteRsp，当前留空。
     *
     * @param pSpecificInstrument SDK 原始参数，当前不处理。
     * @param pRspInfo SDK 原始参数，当前不处理。
     * @param nRequestID SDK 原始参数，当前不处理。
     * @param bIsLast SDK 原始参数，当前不处理。
     */
    void OnRspUnSubForQuoteRsp(CThostFtdcSpecificInstrumentField* pSpecificInstrument, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 行情原生回调 OnRtnDepthMarketData，当前留空。
     *
     * @param pDepthMarketData SDK 原始参数，当前不处理。
     */
    void OnRtnDepthMarketData(CThostFtdcDepthMarketDataField* pDepthMarketData) override;

    /**
     * @brief CTP 行情原生回调 OnRtnForQuoteRsp，当前留空。
     *
     * @param pForQuoteRsp SDK 原始参数，当前不处理。
     */
    void OnRtnForQuoteRsp(CThostFtdcForQuoteRspField* pForQuoteRsp) override;
};
