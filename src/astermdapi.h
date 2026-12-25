#pragma once

#include <string>
#include <vector>

#include <ThostFtdcMdApi.h>

#include "asterctpaddress.h"
#include "asterdate.h"
#include "astererror.h"
#include "astermdconfig.h"

class AsterEventEngine;
class AsterMdSpi;
class AsterMulticastInstrument;
class AsterTick;

/**
 * @brief 由行情引擎独占的 CTP 行情接口。事件引擎先创建后销毁，调用方在应用主线程串行调用。
 * SDK 回调只投递自有快照。停止或重启不会取消已入队的回调。
 */
class AsterMdApi : private CThostFtdcMdSpi
{
public:
    /**
     * @brief 创建向指定接收方投递回调的行情接口。
     *
     * @param eventEngine 借用的非空事件引擎指针。
     * @param spi 借用的非空接收方指针，须存活至排队任务全部结束。
     */
    AsterMdApi(AsterEventEngine* eventEngine, AsterMdSpi* spi);

    /**
     * @brief 在应用主线程停止会话并释放 SDK 实例。
     */
    ~AsterMdApi();

public:
    /**
     * @brief 使用默认流文件目录启动行情前置连接。
     *
     * @param address 单个行情前置地址。
     *
     * @return 成功表示连接已启动，连接成功后投递 AsterMdSpi::onConnected。
     */
    AsterError init(const AsterCtpAddress& address);

    /**
     * @brief 在应用主线程启动行情，首次连接及重连成功后均由调用方显式登录。
     *
     * @param config 本次启动配置，返回后可销毁。配置名字服务器时只注册名字服务器，否则按顺序注册各前置。
     *
     * @return 配置无效、重复启动或创建失败时返回错误，成功仅表示已发起连接。
     */
    AsterError init(const AsterMdConfig& config);

    /**
     * @brief 在主线程注销回调并释放行情会话，可重复调用。
     */
    void release();

    /**
     * @brief 检查行情接口是否已初始化。
     *
     * @return 等待连接、登录及重连期间均为真。
     */
    bool isInitialized() const noexcept;

    /**
     * @brief 使用空凭据提交行情登录请求，是否允许由前置决定。
     *
     * @return 提交失败时直接返回错误，成功提交后由 AsterMdSpi::onLogin 通知结果。
     */
    AsterError login();

    /**
     * @brief 提交异步行情登录请求。
     *
     * @param brokerId 经纪公司编码，最多 10 字节。
     * @param userId 用户编码，最多 15 字节。
     * @param password 密码，最多 40 字节。凭据仅用于本次请求。
     *
     * @return CTP 同步提交结果。提交成功后由 AsterMdSpi::onLogin 通知登录结果，断线重连后须重新提交。
     */
    AsterError login(const std::string& brokerId, const std::string& userId, const std::string& password);

    /**
     * @brief 提交登出请求，匿名登录时两个参数均留空。
     * @param brokerId 登录使用的经纪公司代码。
     * @param userId 登录使用的用户代码。
     * @return CTP 同步提交结果。
     */
    AsterError logout(const std::string& brokerId = std::string(), const std::string& userId = std::string());

    /**
     * @brief 读取当前会话的交易日。
     *
     * @return SDK 当前交易日，登录成功后有效。
     */
    AsterDate tradingDate() const;

    /**
     * @brief 登录成功后订阅行情。
     *
     * @param code 原生合约编码。
     *
     * @return 提交结果，实际处理结果由 AsterMdSpi::onSubscribed 通知。
     */
    AsterError subscribe(const std::string& code);

    /**
     * @brief 登录成功后批量订阅行情。
     *
     * @param codes 非空原生合约编码列表。
     *
     * @return 提交结果，实际处理结果由 AsterMdSpi::onSubscribed 通知。
     */
    AsterError subscribe(const std::vector<std::string>& codes);

    /**
     * @brief 登录成功后退订行情。
     *
     * @param code 原生合约编码。
     *
     * @return 提交结果，实际处理结果由 AsterMdSpi::onUnsubscribed 通知。
     */
    AsterError unsubscribe(const std::string& code);

    /**
     * @brief 登录成功后批量退订行情。
     *
     * @param codes 非空原生合约编码列表。
     *
     * @return 提交结果，实际处理结果由 AsterMdSpi::onUnsubscribed 通知。
     */
    AsterError unsubscribe(const std::vector<std::string>& codes);

    /**
     * @brief 登录成功后订阅询价。
     *
     * @param code 原生合约编码。
     *
     * @return 提交结果，实际处理结果由 AsterMdSpi::onForQuoteSubscribed 通知。
     */
    AsterError subscribeForQuote(const std::string& code);

    /**
     * @brief 登录成功后批量订阅询价。
     *
     * @param codes 非空原生合约编码列表。
     *
     * @return 提交结果，实际处理结果由 AsterMdSpi::onForQuoteSubscribed 通知。
     */
    AsterError subscribeForQuote(const std::vector<std::string>& codes);

    /**
     * @brief 登录成功后退订询价。
     *
     * @param code 原生合约编码。
     *
     * @return 提交结果，实际处理结果由 AsterMdSpi::onForQuoteUnsubscribed 通知。
     */
    AsterError unsubscribeForQuote(const std::string& code);

    /**
     * @brief 登录成功后批量退订询价。
     *
     * @param codes 非空原生合约编码列表。
     *
     * @return 提交结果，实际处理结果由 AsterMdSpi::onForQuoteUnsubscribed 通知。
     */
    AsterError unsubscribeForQuote(const std::vector<std::string>& codes);

    /**
     * @brief 查询指定组播主题的全部合约。
     *
     * @param topicId 组播主题编号。
     *
     * @return 提交结果，逐条回报由 AsterMdSpi::onMulticastInstrumentQueried 通知。
     */
    AsterError queryMulticastInstruments(int topicId);

    /**
     * @brief 查询指定主题中的原生合约。
     *
     * @param topicId 组播主题编号。
     * @param code 原生合约编码，空字符串表示全部。
     *
     * @return 提交失败直接返回错误，成功后等待最后一条响应。
     */
    AsterError queryMulticastInstruments(int topicId, const std::string& code);

public:
    /**
     * @brief 读取行情 SDK 版本。
     *
     * @return 版本字符串。
     */
    static std::string version();

private:
    /**
     * @brief 投递连接通知。
     */
    void OnFrontConnected() override;

    /**
     * @brief 投递断线通知。
     *
     * @param reason 断线原因。
     */
    void OnFrontDisconnected(int reason) override;

    /**
     * @brief 转发心跳警告。
     *
     * @param seconds 超时秒数。
     */
    void OnHeartBeatWarning(int seconds) override;

    /**
     * @brief 处理登录响应。
     *
     * @param login 回报数据。
     * @param info 响应信息。
     * @param requestId 请求编号。
     * @param isLast 是否为最后一条响应。
     */
    void OnRspUserLogin(CThostFtdcRspUserLoginField* login,
                        CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 处理登出结果。
     *
     * @param logout 登出回报。
     * @param info 响应信息。
     * @param requestId 请求编号。
     * @param isLast 是否为最后一条响应。
     */
    void OnRspUserLogout(CThostFtdcUserLogoutField* logout, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 投递组播合约的独立字段快照。
     *
     * @param instrument 组播合约，查询结束时可为空。
     * @param info 响应信息。
     * @param requestId 请求编号。
     * @param isLast 是否为最后一条响应。
     */
    void OnRspQryMulticastInstrument(CThostFtdcMulticastInstrumentField* instrument,
                                     CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 处理通用错误响应。
     *
     * @param info 响应信息。
     * @param requestId 请求编号。
     * @param isLast 是否为最后一条响应。
     */
    void OnRspError(CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 处理订阅行情响应。
     *
     * @param instrument 回报数据。
     * @param info 响应信息。
     * @param requestId 请求编号。
     * @param isLast 是否为最后一条响应。
     */
    void OnRspSubMarketData(CThostFtdcSpecificInstrumentField* instrument,
                            CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 处理退订行情响应。
     *
     * @param instrument 回报数据。
     * @param info 响应信息。
     * @param requestId 请求编号。
     * @param isLast 是否为最后一条响应。
     */
    void OnRspUnSubMarketData(CThostFtdcSpecificInstrumentField* instrument,
                              CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 处理订阅询价响应。
     *
     * @param instrument 回报数据。
     * @param info 响应信息。
     * @param requestId 请求编号。
     * @param isLast 是否为最后一条响应。
     */
    void OnRspSubForQuoteRsp(CThostFtdcSpecificInstrumentField* instrument,
                             CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 处理退订询价响应。
     *
     * @param instrument 回报数据。
     * @param info 响应信息。
     * @param requestId 请求编号。
     * @param isLast 是否为最后一条响应。
     */
    void OnRspUnSubForQuoteRsp(CThostFtdcSpecificInstrumentField* instrument,
                               CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 转换五档行情。
     *
     * @param marketData 原始行情。
     */
    void OnRtnDepthMarketData(CThostFtdcDepthMarketDataField* marketData) override;

    /**
     * @brief 转发询价合约编码。
     *
     * @param quote 询价通知。
     */
    void OnRtnForQuoteRsp(CThostFtdcForQuoteRspField* quote) override;

private:
    /**
     * @brief 在 SDK 回调返回前将柜台错误描述从 GBK 转为 UTF-8。
     *
     * @param info 当前回调内有效的错误信息，可为空。
     *
     * @return 无错误信息或错误码为零时返回成功。
     */
    static AsterError responseError(const CThostFtdcRspInfoField* info);

    /**
     * @brief 转换 CTP 行情中的缺省浮点数。
     *
     * @param value 原始字段值。
     *
     * @return 有效数值或 NaN。
     */
    static double number(double value) noexcept;

private:
    AsterMdApi(const AsterMdApi&) = delete;
    AsterMdApi& operator=(const AsterMdApi&) = delete;
    AsterMdApi(AsterMdApi&&) = delete;
    AsterMdApi& operator=(AsterMdApi&&) = delete;

private:
    AsterEventEngine* m_eventEngine; ///< 借用的事件引擎。
    AsterMdSpi* m_spi; ///< 借用的行情回调接收方。
    CThostFtdcMdApi* m_api; ///< 由 Release 释放的 SDK 实例。
    std::string m_flowPath; ///< 保持流目录字符串有效至 SDK 释放。
    std::vector<std::string> m_registeredAddresses; ///< 预先构造的可写注册地址，保持至 SDK 释放。
    CThostFtdcFensUserInfoField m_fensUserInfo; ///< FENS 用户信息，未配置时为空。

    int m_requestId; ///< 柜台请求序号。
};
