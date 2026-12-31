#pragma once

#include <string>
#include <vector>

#include <ThostFtdcMdApi.h>

#include "asterdate.h"

class AsterLoginRequest;
class AsterEventEngine;
/**
 * @brief 封装 CTP 行情接口，在原生回调中转换数据。
 */
class AsterMdApi : private CThostFtdcMdSpi
{
public:
    /**
     * @brief 保存事件引擎指针，原生行情实例由 init() 创建。
     *
     * @param eventEngine 借用的事件引擎，由调用方管理其生命周期。
     */
    explicit AsterMdApi(AsterEventEngine* eventEngine);

    /**
     * @brief 释放原生行情实例。
     */
    ~AsterMdApi();

public:
    /**
     * @brief 创建原生行情实例并注册当前对象接收 SPI 回调。调用 registerFront() 后才启动连接。
     *
     * @param flowPath 本地编码的行情流文件目录。
     * @param isUsingUdp 是否使用 UDP 接收行情。
     * @param isMulticast 是否使用组播接收行情。
     */
    void init(const std::string& flowPath, bool isUsingUdp, bool isMulticast);

    /**
     * @brief 等待原生行情线程结束。
     *
     * @return 原生线程退出码。
     */
    int join();

    /**
     * @brief 转换柜台交易日。
     *
     * @return 柜台交易日。
     */
    AsterDate getTradingDay() const;

    /**
     * @brief 按顺序注册全部前置地址后启动行情接口，每个实例调用一次。
     *
     * @param addresses 按值接收的前置地址列表，内部副本供 SDK 读取，不修改调用方资料。
     */
    void registerFront(std::vector<std::string> addresses);

    /**
     * @brief 注册名字服务器地址。
     *
     * @param address 可写的地址字符串。
     */
    void registerNameServer(std::string& address);

    /**
     * @brief 注册 FENS 用户信息。
     *
     * @param brokerCode 经纪公司代码。
     * @param userId 用户编号。
     * @param loginMode 柜台登录模式。
     */
    void registerFensUserInfo(const std::string& brokerCode, const std::string& userId, char loginMode);

    /**
     * @brief 订阅行情。
     *
     * @param codes 原生合约编码列表。
     *
     * @return CTP 同步返回码。
     */
    int subscribeMarketData(std::vector<std::string> codes);

    /**
     * @brief 退订行情。
     *
     * @param codes 原生合约编码列表。
     *
     * @return CTP 同步返回码。
     */
    int unsubscribeMarketData(std::vector<std::string> codes);

    /**
     * @brief 订阅询价。
     *
     * @param codes 原生合约编码列表。
     *
     * @return CTP 同步返回码。
     */
    int subscribeForQuoteRsp(std::vector<std::string> codes);

    /**
     * @brief 退订询价。
     *
     * @param codes 原生合约编码列表。
     *
     * @return CTP 同步返回码。
     */
    int unsubscribeForQuoteRsp(std::vector<std::string> codes);

    /**
     * @brief 提交行情登录请求。
     *
     * @param request 登录参数。
     * @param requestId 请求编号。
     *
     * @return CTP 同步返回码。
     */
    int reqUserLogin(const AsterLoginRequest& request, int requestId);

    /**
     * @brief 提交行情登出请求。
     *
     * @param brokerCode 经纪公司代码。
     * @param userId 用户编号。
     * @param requestId 请求编号。
     *
     * @return CTP 同步返回码。
     */
    int reqUserLogout(const std::string& brokerCode, const std::string& userId, int requestId);

    /**
     * @brief 查询组播合约。
     *
     * @param topicId 组播主题编号。
     * @param nativeCode 原生合约编码。
     * @param requestId 请求编号。
     *
     * @return CTP 同步返回码。
     */
    int reqQryMulticastInstrument(int topicId, const std::string& nativeCode, int requestId);

public:
    /**
     * @brief 读取行情接口版本。
     *
     * @return SDK 版本字符串。
     */
    static std::string getApiVersion();

private:
    /**
     * @brief CTP 行情原生回调 OnFrontConnected。
     */
    void OnFrontConnected() override;

    /**
     * @brief CTP 行情原生回调 OnFrontDisconnected。
     *
     * @param nReason 断开原因。
     */
    void OnFrontDisconnected(int nReason) override;

    /**
     * @brief CTP 行情原生回调 OnHeartBeatWarning。
     *
     * @param nTimeLapse 心跳超时秒数。
     */
    void OnHeartBeatWarning(int nTimeLapse) override;

    /**
     * @brief CTP 行情原生回调 OnRspUserLogin。
     *
     * @param pRspUserLogin SDK 借用记录，仅在本次回调内读取。
     * @param pRspInfo SDK 借用记录，仅在本次回调内读取。
     * @param nRequestID 柜台响应编号。
     * @param bIsLast 是否为最后一条响应。
     */
    void OnRspUserLogin(CThostFtdcRspUserLoginField* pRspUserLogin, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 行情原生回调 OnRspUserLogout。
     *
     * @param pUserLogout SDK 借用记录，仅在本次回调内读取。
     * @param pRspInfo SDK 借用记录，仅在本次回调内读取。
     * @param nRequestID 柜台响应编号。
     * @param bIsLast 是否为最后一条响应。
     */
    void OnRspUserLogout(CThostFtdcUserLogoutField* pUserLogout, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 行情原生回调 OnRspQryMulticastInstrument。
     *
     * @param pMulticastInstrument SDK 借用记录，仅在本次回调内读取。
     * @param pRspInfo SDK 借用记录，仅在本次回调内读取。
     * @param nRequestID 柜台响应编号。
     * @param bIsLast 是否为最后一条响应。
     */
    void OnRspQryMulticastInstrument(CThostFtdcMulticastInstrumentField* pMulticastInstrument, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 行情原生回调 OnRspError。
     *
     * @param pRspInfo SDK 借用记录，仅在本次回调内读取。
     * @param nRequestID 柜台响应编号。
     * @param bIsLast 是否为最后一条响应。
     */
    void OnRspError(CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 行情原生回调 OnRspSubMarketData。
     *
     * @param pSpecificInstrument SDK 借用记录，仅在本次回调内读取。
     * @param pRspInfo SDK 借用记录，仅在本次回调内读取。
     * @param nRequestID 柜台响应编号。
     * @param bIsLast 是否为最后一条响应。
     */
    void OnRspSubMarketData(CThostFtdcSpecificInstrumentField* pSpecificInstrument, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 行情原生回调 OnRspUnSubMarketData。
     *
     * @param pSpecificInstrument SDK 借用记录，仅在本次回调内读取。
     * @param pRspInfo SDK 借用记录，仅在本次回调内读取。
     * @param nRequestID 柜台响应编号。
     * @param bIsLast 是否为最后一条响应。
     */
    void OnRspUnSubMarketData(CThostFtdcSpecificInstrumentField* pSpecificInstrument, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 行情原生回调 OnRspSubForQuoteRsp。
     *
     * @param pSpecificInstrument SDK 借用记录，仅在本次回调内读取。
     * @param pRspInfo SDK 借用记录，仅在本次回调内读取。
     * @param nRequestID 柜台响应编号。
     * @param bIsLast 是否为最后一条响应。
     */
    void OnRspSubForQuoteRsp(CThostFtdcSpecificInstrumentField* pSpecificInstrument, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 行情原生回调 OnRspUnSubForQuoteRsp。
     *
     * @param pSpecificInstrument SDK 借用记录，仅在本次回调内读取。
     * @param pRspInfo SDK 借用记录，仅在本次回调内读取。
     * @param nRequestID 柜台响应编号。
     * @param bIsLast 是否为最后一条响应。
     */
    void OnRspUnSubForQuoteRsp(CThostFtdcSpecificInstrumentField* pSpecificInstrument, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

    /**
     * @brief CTP 行情原生回调 OnRtnDepthMarketData。
     *
     * @param pDepthMarketData SDK 借用记录，仅在本次回调内读取。
     */
    void OnRtnDepthMarketData(CThostFtdcDepthMarketDataField* pDepthMarketData) override;

    /**
     * @brief CTP 行情原生回调 OnRtnForQuoteRsp。
     *
     * @param pForQuoteRsp SDK 借用记录，仅在本次回调内读取。
     */
    void OnRtnForQuoteRsp(CThostFtdcForQuoteRspField* pForQuoteRsp) override;

private:
    AsterMdApi(const AsterMdApi&) = delete;
    AsterMdApi& operator=(const AsterMdApi&) = delete;
    AsterMdApi(AsterMdApi&&) = delete;
    AsterMdApi& operator=(AsterMdApi&&) = delete;

private:
    CThostFtdcMdApi* m_api; ///< 通过 CTP Release 释放的原生实例。
    AsterEventEngine* m_eventEngine; ///< 借用的事件引擎指针。
};
