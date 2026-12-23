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
 * @brief CTP 行情会话，首次连接和重连后均由调用方发起登录。合约编码均为原生编码。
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
     * @return 成功仅表示已启动，连接成功由 onConnected 通知。
     */
    AsterError connect(const std::string& address);

    /**
     * @brief 停止重连并释放会话，可重复调用，禁止在 SDK 回调线程调用。
     */
    void disconnect();

    /**
     * @brief 在已连接且未登录时提交异步行情登录请求。省略全部参数时使用空凭据。
     *
     * @param brokerId 经纪公司编码，最多 10 字节，默认空。
     * @param userId 用户编码，最多 15 字节，默认空。
     * @param password 密码，最多 40 字节，默认空。凭据仅用于本次请求。
     *
     * @return 参数含空字符、超长、状态不符或提交失败时直接返回错误，不触发 onLogin。
     *         提交成功后由 onLogin 通知登录结果，断线重连后须重新提交。
     */
    AsterError login(const std::string& brokerId = std::string(), const std::string& userId = std::string(),
                     const std::string& password = std::string());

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
     * @brief 前置网络已连接，调用方可在此提交登录请求。
     */
    virtual void onConnected();

    /**
     * @brief 前置意外断开，SDK 将尝试重连。
     *
     * @param reason 原始断开原因。
     */
    virtual void onDisconnected(int reason);

    /**
     * @brief 收到登录结果，成功后可以提交订阅。
     *
     * @param error 登录回报错误，成功时为空。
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
     * @brief 收到未经市场引擎校验的行情快照。
     *
     * 交易日与行情发生时间独立解析，转换失败的字段保持无效，仍转发快照。
     *
     * @param tick nativeInstrumentCode() 保存原生编码，instrumentCode() 为空。引擎写入市场前须补齐标准编码。
     */
    virtual void onTick(const AsterTick& tick);

    /**
     * @brief 收到询价通知。
     *
     * @param code 原生合约编码。
     */
    virtual void onForQuote(const std::string& code);

    /**
     * @brief 收到通用错误、空行情指针或无效询价通知。
     *
     * @param error 原始错误码和 UTF-8 描述。
     * @param requestId CTP 请求编号，本地错误默认为 0。
     * @param isLast 是否为最后一条响应，本地错误默认为 true。
     */
    virtual void onError(const AsterError& error, int requestId = 0, bool isLast = true);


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
     * @return 非有限值和 CTP 最大浮点数占位符转为 NaN，其余值原样保留。
     */
    static double number(double value) noexcept;


private:
    /**
     * @brief 更新连接状态并通知调用方。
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
