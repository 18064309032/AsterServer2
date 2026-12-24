#pragma once

#include <string>

#include "asterevent.h"

/**
 * @brief 询价通知。
 */
class AsterMdQuoteEvent : public AsterEvent
{
public:
    /**
     * @brief 创建询价通知事件。
     *
     * @param nativeInstrumentCode 行情源提供的原生合约编码。
     */
    explicit AsterMdQuoteEvent(std::string nativeInstrumentCode);

public:
    /**
     * @brief 读取行情源提供的原生合约编码。
     *
     * @return 行情源提供的原生合约编码的只读引用，随事件对象失效。
     */
    const std::string& nativeInstrumentCode() const noexcept;

private:
    std::string m_nativeInstrumentCode; ///< 行情源提供的原生合约编码。
};
