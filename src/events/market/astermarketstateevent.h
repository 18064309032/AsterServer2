#pragma once

#include <string>
#include <string_view>

#include "astermarket.h"
#include "asterevent.h"

/**
 * @brief 市场交易状态已改变。
 */
class AsterMarketStateEvent final : public AsterEvent
{
public:
    /**
     * @brief 保存指定交易所和品种的市场状态快照。
     *
     * @param exchangeCode 交易所编码。
     * @param productCode 品种编码。
     * @param state 当前市场状态。
     * @param effectiveTime 状态生效时间。
     */
    AsterMarketStateEvent(const std::string& exchangeCode,
                          const std::string& productCode,
                          AsterMarket::State state,
                          const AsterDateTime& effectiveTime);
    ~AsterMarketStateEvent() override = default;

public:
    /**
     * @brief 获取交易所编码。
     *
     * @return 交易所编码。
     */
    const std::string& exchangeCode() const noexcept;

    /**
     * @brief 获取品种编码。
     *
     * @return 品种编码。
     */
    const std::string& productCode() const noexcept;

    /**
     * @brief 获取当前市场状态。
     *
     * @return 当前市场状态。
     */
    AsterMarket::State state() const noexcept;

    /**
     * @brief 获取状态生效时间。
     *
     * @return 状态生效时间。
     */
    const AsterDateTime& effectiveTime() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterMarketStateEvent"。
     */
    std::string_view name() const noexcept override;

    /**
     * @brief 获取发布引擎名称。
     *
     * @return "AsterMarketEngine"。
     */
    std::string_view source() const noexcept override;

    /**
     * @brief 获取事件说明。
     *
     * @return "市场交易状态已改变"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Market。
     */
    AsterEvent::Category category() const noexcept override;

private:
    std::string m_exchangeCode; ///< 交易所编码。
    std::string m_productCode; ///< 品种编码。
    AsterMarket::State m_state; ///< 当前市场状态。
    AsterDateTime m_effectiveTime; ///< 状态生效时间。
};
