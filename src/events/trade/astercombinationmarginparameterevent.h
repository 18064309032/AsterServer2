#pragma once

#include <string_view>
#include <variant>

#include "astererror.h"
#include "asterevent.h"
#include "astertdrecords.h"

/**
 * @brief 组合合约保证金参数。
 */
class AsterCombinationMarginParameterEvent : public AsterEvent
{
public:
    enum class Kind
    {
        Guard, ///< 组合合约安全系数。
        Promotion ///< 组合合约优惠参数。
    };

public:
    /**
     * @brief 按值保存组合合约安全系数。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为响应末条。
     */
    AsterCombinationMarginParameterEvent(
        const AsterTd::CombInstrumentGuard* record,
        const AsterError& error,
        int requestId,
        bool isLast);

    /**
     * @brief 按值保存组合合约优惠参数。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为响应末条。
     */
    AsterCombinationMarginParameterEvent(
        const AsterTd::CombPromotionParam* record,
        const AsterError& error,
        int requestId,
        bool isLast);
    ~AsterCombinationMarginParameterEvent() override = default;

public:
    /**
     * @brief 获取组合合约保证金参数类型。
     *
     * @return 组合合约保证金参数类型。
     */
    Kind kind() const noexcept;

    /**
     * @brief 获取组合合约安全系数记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::CombInstrumentGuard* combInstrumentGuard() const noexcept;

    /**
     * @brief 获取组合合约优惠参数记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::CombPromotionParam* combPromotionParam() const noexcept;

    /**
     * @brief 获取是否包含柜台记录。
     *
     * @return 是否包含柜台记录。
     */
    bool hasRecord() const noexcept;

    /**
     * @brief 获取响应或回报错误。
     *
     * @return 由事件持有的响应或回报错误只读引用。
     */
    const AsterError& error() const noexcept;

    /**
     * @brief 获取柜台请求编号。
     *
     * @return 柜台请求编号。
     */
    int requestId() const noexcept;

    /**
     * @brief 获取是否为本次响应的末条。
     *
     * @return 是否为本次响应的末条。
     */
    bool isLast() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return AsterCombinationMarginParameterEvent。
     */
    std::string_view name() const noexcept override;

    /**
     * @brief 获取事件来源。
     *
     * @return 实际发布接口或引擎的名称。
     */
    std::string_view source() const noexcept override;

    /**
     * @brief 获取事件说明。
     *
     * @return 当前事件的业务含义。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return 所属业务类别。
     */
    Category category() const noexcept override;

private:
    Kind m_kind; ///< 组合合约保证金参数类型。
    std::variant<std::monostate,
                 AsterTd::CombInstrumentGuard,
                 AsterTd::CombPromotionParam> m_record; ///< 当前业务记录，空记录使用 monostate。
    AsterError m_error; ///< 响应或回报错误。
    int m_requestId; ///< 柜台请求编号。
    bool m_isLast; ///< 是否为本次响应的末条。
};
