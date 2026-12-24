#pragma once

#include <cstddef>
#include <mutex>
#include <string>
#include <vector>

#include <ThostFtdcMdApi.h>

#include "asterdate.h"
#include "astererror.h"
#include "astertypedef.h"

class AsterTick;

/**
 * @brief CTP 行情会话，首次连接和重连后均由调用方发起登录。合约编码均为原生编码。
 *
 * 生命周期操作由同一控制线程串行调用。连接前须创建 AsterApplication，并在应用销毁前断开。
 * 事件由应用主线程异步派发。断开不会撤回已投递的事件，接收者销毁前须退订。
 */
class AsterMdApi final : private CThostFtdcMdSpi
{
public:
    /**
     * @brief 创建尚未连接的行情会话。
     */
    AsterMdApi();

    /**
     * @brief 断开行情会话并释放 SDK 实例。
     */
    ~AsterMdApi();

public:
    /**
     * @brief 启动异步连接，已启动的会话必须先断开。
     *
     * @param address 前置地址，格式为 tcp://主机:端口。
     *
     * @return 成功仅表示已启动，连接成功由 AsterMdConnectedEvent 通知。
     */
    AsterError connect(const std::string& address);

    /**
     * @brief 停止重连并释放会话，可重复调用，禁止在 SDK 回调线程调用。
     */
    void disconnect();

    /**
     * @brief 使用空凭据提交行情登录请求，是否允许由前置决定。
     *
     * @return 提交失败时直接返回错误，成功提交后由 AsterMdLoginEvent 通知结果。
     */
    AsterError login();

    /**
     * @brief 在已连接且未登录时提交异步行情登录请求。
     *
     * @param brokerId 经纪公司编码，最多 10 字节。
     * @param userId 用户编码，最多 15 字节。
     * @param password 密码，最多 40 字节。凭据仅用于本次请求。
     *
     * @return 参数含空字符、超长、状态不符或提交失败时直接返回错误，不触发 AsterMdLoginEvent。
     *         提交成功后由 AsterMdLoginEvent 通知登录结果，断线重连后须重新提交。
     */
    AsterError login(const std::string& brokerId, const std::string& userId, const std::string& password);

    /**
     * @brief 登录成功后订阅行情。
     *
     * @param code 原生合约编码。
     *
     * @return 提交结果，实际处理结果由 AsterMdSubscribeEvent 通知。
     */
    AsterError subscribe(const std::string& code);

    /**
     * @brief 登录成功后批量订阅行情。
     *
     * @param codes 非空原生合约编码列表。
     *
     * @return 提交结果，实际处理结果由 AsterMdSubscribeEvent 通知。
     */
    AsterError subscribe(const std::vector<std::string>& codes);

    /**
     * @brief 登录成功后退订行情。
     *
     * @param code 原生合约编码。
     *
     * @return 提交结果，实际处理结果由 AsterMdSubscribeEvent 通知。
     */
    AsterError unsubscribe(const std::string& code);

    /**
     * @brief 登录成功后批量退订行情。
     *
     * @param codes 非空原生合约编码列表。
     *
     * @return 提交结果，实际处理结果由 AsterMdSubscribeEvent 通知。
     */
    AsterError unsubscribe(const std::vector<std::string>& codes);

    /**
     * @brief 登录成功后订阅询价。
     *
     * @param code 原生合约编码。
     *
     * @return 提交结果，实际处理结果由 AsterMdSubscribeEvent 通知。
     */
    AsterError subscribeForQuote(const std::string& code);

    /**
     * @brief 登录成功后批量订阅询价。
     *
     * @param codes 非空原生合约编码列表。
     *
     * @return 提交结果，实际处理结果由 AsterMdSubscribeEvent 通知。
     */
    AsterError subscribeForQuote(const std::vector<std::string>& codes);

    /**
     * @brief 登录成功后退订询价。
     *
     * @param code 原生合约编码。
     *
     * @return 提交结果，实际处理结果由 AsterMdSubscribeEvent 通知。
     */
    AsterError unsubscribeForQuote(const std::string& code);

    /**
     * @brief 登录成功后批量退订询价。
     *
     * @param codes 非空原生合约编码列表。
     *
     * @return 提交结果，实际处理结果由 AsterMdSubscribeEvent 通知。
     */
    AsterError unsubscribeForQuote(const std::vector<std::string>& codes);

    /**
     * @brief 读取会话状态快照。
     *
     * @return 当前会话状态。
     */
    Aster::CtpState state() const noexcept;

    /**
     * @brief 查询前置连接状态。
     *
     * @return 网络已连接时为 true，包括等待登录期间。
     */
    bool isConnected() const noexcept;

    /**
     * @brief 查询行情登录状态。
     *
     * @return 登录成功且连接有效时为 true。
     */
    bool isLoggedIn() const noexcept;

    /**
     * @brief 读取当前会话的交易日。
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

private:
    /**
     * @brief 校验原生合约编码并提交一批订退请求。
     *
     * @param codes 交易所原生合约编码。
     * @param method 与本次操作对应的 CTP 接口。
     * @param failure 请求提交失败时的中文提示。
     *
     * @return 成功仅表示 SDK 已接受请求。
     */
    AsterError submitSubscription(const std::vector<std::string>& codes,
                                  int (CThostFtdcMdApi::*method)(char**, int), const char* failure);

    /**
     * @brief 校验订退响应并投递行情或询价订退事件。
     *
     * @param instrument 可为空的合约信息。
     * @param info 可为空的响应信息。
     * @param isLast 是否为最后一条响应。
     * @param type 对应操作的事件类型。
     */
    void notifySubscription(const CThostFtdcSpecificInstrumentField* instrument,
                            const CThostFtdcRspInfoField* info, bool isLast,
                            Aster::EventType type);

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

    /**
     * @brief 复制行情字段，按东八区解析行情时间。
     *
     * @param md SDK 回调期间有效的行情。
     *
     * @return 保留原生合约编码的独立快照。
     */
    static AsterTick createTick(const CThostFtdcDepthMarketDataField& md);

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
