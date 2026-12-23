#pragma once

#include <mutex>
#include <string>
#include <vector>

#include <ThostFtdcMdApi.h>

#include "asterdate.h"
#include "astererror.h"
#include "astertick.h"
#include "astertypedef.h"

/**
 * @brief CTP 行情会话，连接和重连后自动以空凭据登录。合约编码均为原生编码。
 *
 * 生命周期操作由同一控制线程串行调用。派生类销毁前须先断开连接。
 * 通知在 SDK 线程执行，引用仅在回调期间有效。回调不得抛出异常或同步释放会话。
 */
class AsterMdApi : private CThostFtdcMdSpi
{
public:
    /**
     * @brief 创建尚未连接的行情会话。
     */
    AsterMdApi();

    /**
     * @brief 释放行情接口并等待 SDK 线程退出。
     */
    virtual ~AsterMdApi();


public:
    /**
     * @brief 启动异步连接，已启动的会话必须先断开。
     *
     * @param address 前置地址，格式为 tcp://主机:端口。
     *
     * @return 成功仅表示已启动，登录结果由 onLogin 通知。
     */
    AsterError connect(const std::string& address);

    /**
     * @brief 停止重连并释放会话，可重复调用，禁止在 SDK 回调线程调用。
     */
    void disconnect();

    /**
     * @brief 登录成功后订阅行情。
     *
     * @param code 原生合约编码。
     *
     * @return 提交结果，实际处理结果由回调通知。
     */
    AsterError subscribe(const std::string& code);

    /**
     * @brief 登录成功后批量订阅行情。
     *
     * @param codes 非空原生合约编码列表。
     *
     * @return 提交结果，实际处理结果由回调通知。
     */
    AsterError subscribe(const std::vector<std::string>& codes);

    /**
     * @brief 登录成功后退订行情。
     *
     * @param code 原生合约编码。
     *
     * @return 提交结果，实际处理结果由回调通知。
     */
    AsterError unsubscribe(const std::string& code);

    /**
     * @brief 登录成功后批量退订行情。
     *
     * @param codes 非空原生合约编码列表。
     *
     * @return 提交结果，实际处理结果由回调通知。
     */
    AsterError unsubscribe(const std::vector<std::string>& codes);

    /**
     * @brief 登录成功后订阅询价。
     *
     * @param code 原生合约编码。
     *
     * @return 提交结果，实际处理结果由回调通知。
     */
    AsterError subscribeForQuote(const std::string& code);

    /**
     * @brief 登录成功后批量订阅询价。
     *
     * @param codes 非空原生合约编码列表。
     *
     * @return 提交结果，实际处理结果由回调通知。
     */
    AsterError subscribeForQuote(const std::vector<std::string>& codes);

    /**
     * @brief 登录成功后退订询价。
     *
     * @param code 原生合约编码。
     *
     * @return 提交结果，实际处理结果由回调通知。
     */
    AsterError unsubscribeForQuote(const std::string& code);

    /**
     * @brief 登录成功后批量退订询价。
     *
     * @param codes 非空原生合约编码列表。
     *
     * @return 提交结果，实际处理结果由回调通知。
     */
    AsterError unsubscribeForQuote(const std::vector<std::string>& codes);

    /**
     * @brief 读取会话状态快照。
     *
     * @return 当前会话状态。
     */
    Aster::CtpState state() const noexcept;

    /**
     * @brief 读取会话状态快照。
     *
     * @return 网络已连接时为 true，包括等待登录期间。
     */
    bool isConnected() const noexcept;

    /**
     * @brief 读取会话状态快照。
     *
     * @return 登录成功且连接有效时为 true。
     */
    bool isLoggedIn() const noexcept;

    /**
     * @brief 读取会话状态快照。
     *
     * @return 登录回报的交易日，未登录时为无效日期。
     */
    AsterDate tradingDate() const noexcept;


public:
    /**
     * @brief 读取行情 SDK 版本。
     *
     * @return 版本字符串。
     */
    static std::string version();


protected:
    /**
     * @brief 前置网络已连接，等待自动登录。
     */
    virtual void onConnected();

    /**
     * @brief 前置意外断开，SDK 将尝试重连。
     *
     * @param reason 原始断开原因。
     */
    virtual void onDisconnected(int reason);

    /**
     * @brief 自动登录结束，成功后可以提交订阅。
     *
     * @param error 提交失败或登录回报错误，成功时为空。
     */
    virtual void onLogin(const AsterError& error);

    /**
     * @brief 收到心跳超时警告。
     *
     * @param seconds 距上次接收数据的秒数。
     */
    virtual void onHeartbeatWarning(int seconds);

    /**
     * @brief 订阅行情请求收到响应。
     *
     * @param code 原生合约编码，缺失时为空。
     * @param error 本条响应的错误信息。
     * @param isLast 是否为本批最后一条响应。
     */
    virtual void onSubscribed(const std::string& code, const AsterError& error, bool isLast);

    /**
     * @brief 退订行情请求收到响应。
     *
     * @param code 原生合约编码，缺失时为空。
     * @param error 本条响应的错误信息。
     * @param isLast 是否为本批最后一条响应。
     */
    virtual void onUnsubscribed(const std::string& code, const AsterError& error, bool isLast);

    /**
     * @brief 订阅询价请求收到响应。
     *
     * @param code 原生合约编码，缺失时为空。
     * @param error 本条响应的错误信息。
     * @param isLast 是否为本批最后一条响应。
     */
    virtual void onForQuoteSubscribed(const std::string& code, const AsterError& error, bool isLast);

    /**
     * @brief 退订询价请求收到响应。
     *
     * @param code 原生合约编码，缺失时为空。
     * @param error 本条响应的错误信息。
     * @param isLast 是否为本批最后一条响应。
     */
    virtual void onForQuoteUnsubscribed(const std::string& code, const AsterError& error, bool isLast);

    /**
     * @brief 收到行情快照。
     *
     * @param tick 使用原生合约编码的快照，写入市场前由引擎转换编码。
     */
    virtual void onTick(const AsterTick& tick);

    /**
     * @brief 收到询价通知。
     *
     * @param code 原生合约编码。
     */
    virtual void onForQuote(const std::string& code);

    /**
     * @brief 收到通用错误或无效行情数据。
     *
     * @param error 原始错误码和 UTF-8 描述。
     */
    virtual void onError(const AsterError& error);


private:
    using Subscription = int (CThostFtdcMdApi::*)(char*[], int);

    /**
     * @brief 校验整批合约并提交订退请求。
     *
     * @param codes 原生编码列表。
     * @param request SDK 订退操作。
     *
     * @return 同步提交结果。
     */
    AsterError submit(const std::vector<std::string>& codes, Subscription request);


private:
    /**
     * @brief 转换 CTP 的 GBK 错误文本。
     *
     * @param info 可为空的响应信息。
     *
     * @return 无错误信息时返回成功。
     */
    static AsterError responseError(const CThostFtdcRspInfoField* info);

    /**
     * @brief 限长读取 SDK 文本。
     *
     * @param text 定长字符数组。
     * @param capacity 字段容量。
     *
     * @return 首个空字符之前的内容。
     */
    static std::string field(const char* text, std::size_t capacity);

    /**
     * @brief 清理行情数值占位符。
     *
     * @param value 原始数值。
     *
     * @return 无效值转为 NaN。
     */
    static double number(double value);

    /**
     * @brief 清理无效价格及零占位。
     *
     * @param value 原始价格。
     *
     * @return 有效正价或 NaN。
     */
    static double price(double value) noexcept;

    /**
     * @brief 转换盘口档位。
     *
     * @param price 原始价格。
     * @param volume 挂单量。
     *
     * @return 缺少有效报价时返回空档位。
     */
    static AsterPriceLevel level(double price, int volume);


private:
    /**
     * @brief 通知连接成功并提交空凭据登录请求。
     */
    void OnFrontConnected() override;

    /**
     * @brief 清空当前登录状态。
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
     * @brief 处理通用错误响应。
     *
     * @param info 响应信息。
     * @param requestId 请求编号。
     * @param isLast 是否为最后一条响应。
     */
    void OnRspError(CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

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
    AsterMdApi(const AsterMdApi&) = delete;
    AsterMdApi& operator=(const AsterMdApi&) = delete;
    AsterMdApi(AsterMdApi&&) = delete;
    AsterMdApi& operator=(AsterMdApi&&) = delete;

private:
    CThostFtdcMdApi* m_api; ///< 由 Release 释放的行情实例。
    std::string m_address; ///< 注册期间有效的前置地址。
    Aster::CtpState m_state; ///< 网络与登录状态。
    AsterDate m_tradingDate; ///< 本次登录的交易日。
    int m_requestId; ///< 最近提交的登录请求编号。
    mutable std::mutex m_mutex; ///< 保护会话状态及请求提交。
};
