#pragma once

#include <string>

class AsterError;
class AsterMulticastInstrument;
class AsterTick;

/**
 * @brief 行情接口的定向回调接收方。按需重写回调，接收方须存活至主循环完成投递。
 */
class AsterMdSpi
{
public:
    virtual ~AsterMdSpi() = default;

    /**
     * @brief 前置已连接。
     */
    virtual void onConnected() {}

    /**
     * @brief 前置断开。
     *
     * @param reason 断线原因。
     */
    virtual void onDisconnected(int) {}

    /**
     * @brief 心跳告警。
     *
     * @param seconds 间隔秒数。
     */
    virtual void onHeartbeat(int) {}

    /**
     * @brief 登录结果。
     *
     * @param error 登录错误。
     */
    virtual void onLogin(const AsterError&) {}

    /**
     * @brief 登出结果。
     *
     * @param error 登出错误。
     */
    virtual void onLogout(const AsterError&) {}

    /**
     * @brief 组播合约查询结果。
     *
     * @param instrument 合约快照。
     * @param error 查询错误。
     * @param requestId 请求编号。
     * @param isLast 是否最后一条。
     */
    virtual void onMulticastInstrumentQueried(const AsterMulticastInstrument&, const AsterError&, int, bool) {}

    /**
     * @brief 柜台错误。
     *
     * @param error 错误信息。
     * @param requestId 请求编号。
     * @param isLast 是否最后一条。
     */
    virtual void onError(const AsterError&, int, bool) {}

    /**
     * @brief 行情订阅结果。
     *
     * @param code 合约编码。
     * @param error 订退错误。
     * @param isLast 是否最后一条。
     */
    virtual void onSubscribed(const std::string&, const AsterError&, bool) {}

    /**
     * @brief 行情退订结果。
     *
     * @param code 合约编码。
     * @param error 订退错误。
     * @param isLast 是否最后一条。
     */
    virtual void onUnsubscribed(const std::string&, const AsterError&, bool) {}

    /**
     * @brief 询价订阅结果。
     *
     * @param code 合约编码。
     * @param error 订退错误。
     * @param isLast 是否最后一条。
     */
    virtual void onForQuoteSubscribed(const std::string&, const AsterError&, bool) {}

    /**
     * @brief 询价退订结果。
     *
     * @param code 合约编码。
     * @param error 订退错误。
     * @param isLast 是否最后一条。
     */
    virtual void onForQuoteUnsubscribed(const std::string&, const AsterError&, bool) {}

    /**
     * @brief 原始行情。
     *
     * @param tick 行情快照。
     */
    virtual void onTick(const AsterTick&) {}

    /**
     * @brief 询价通知。
     *
     * @param code 合约编码。
     */
    virtual void onQuote(const std::string&) {}
};
