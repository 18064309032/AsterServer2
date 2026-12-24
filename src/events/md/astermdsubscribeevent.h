#pragma once

#include <string>

#include "astererror.h"
#include "asterevent.h"

/**
 * @brief 行情或询价的订阅、取消订阅响应。
 */
class AsterMdSubscribeEvent : public AsterEvent
{
public:
    /**
     * @brief 创建行情或询价的订阅、取消订阅响应。
     *
     * @param type 行情或询价的订阅、取消订阅响应的事件类型。
     * @param nativeInstrumentCode 行情源提供的原生合约编码，错误响应可为空。
     * @param error 错误信息。
     * @param isLast 是否为本批最后一条响应。
     *
     * @throws std::invalid_argument 事件类型与负载不匹配。
     */
    AsterMdSubscribeEvent(Aster::EventType type,
                          std::string nativeInstrumentCode,
                          AsterError error,
                          bool isLast);

public:
    /**
     * @brief 读取行情源提供的原生合约编码。
     *
     * @return 行情源提供的原生合约编码的只读引用，随事件对象失效。
     */
    const std::string& nativeInstrumentCode() const noexcept;

    /**
     * @brief 读取错误信息。
     *
     * @return 错误信息的只读引用，随事件对象失效。
     */
    const AsterError& error() const noexcept;

    /**
     * @brief 判断本批响应是否结束。
     *
     * @return 最后一条响应返回 true，包括失败响应。
     */
    bool isLast() const noexcept;

    /**
     * @brief 判断当前响应是否成功。
     *
     * @return 没有错误时返回 true。
     */
    bool isSuccessful() const noexcept;

    /**
     * @brief 判断当前响应是否失败。
     *
     * @return 存在错误时返回 true。
     */
    bool hasError() const noexcept;

private:
    std::string m_nativeInstrumentCode; ///< 行情源提供的原生合约编码。
    AsterError m_error; ///< 错误信息。
    bool m_isLast; ///< 是否为本批最后一条响应。
};
