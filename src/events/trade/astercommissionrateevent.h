#pragma once

#include <string_view>
#include <variant>

#include "astererror.h"
#include "asterevent.h"
#include "astertdrecords.h"

/**
 * @brief 手续费率。
 */
class AsterCommissionRateEvent : public AsterEvent
{
public:
    enum class Kind
    {
        Instrument, ///< 合约成交费率。
        MarketMakerInstrument, ///< 做市合约成交费率。
        MarketMakerOption, ///< 做市期权成交费率。
        OrderAction, ///< 报撤单费用。
        Option ///< 期权成交费率。
    };

public:
    /**
     * @brief 按值保存合约成交费率。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为响应末条。
     */
    AsterCommissionRateEvent(
        const AsterTd::InstrumentCommissionRate* record,
        const AsterError& error,
        int requestId,
        bool isLast);

    /**
     * @brief 按值保存做市合约成交费率。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为响应末条。
     */
    AsterCommissionRateEvent(
        const AsterTd::MMInstrumentCommissionRate* record,
        const AsterError& error,
        int requestId,
        bool isLast);

    /**
     * @brief 按值保存做市期权成交费率。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为响应末条。
     */
    AsterCommissionRateEvent(
        const AsterTd::MMOptionInstrCommRate* record,
        const AsterError& error,
        int requestId,
        bool isLast);

    /**
     * @brief 按值保存报撤单费用。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为响应末条。
     */
    AsterCommissionRateEvent(
        const AsterTd::InstrumentOrderCommRate* record,
        const AsterError& error,
        int requestId,
        bool isLast);

    /**
     * @brief 按值保存期权成交费率。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为响应末条。
     */
    AsterCommissionRateEvent(
        const AsterTd::OptionInstrCommRate* record,
        const AsterError& error,
        int requestId,
        bool isLast);
    ~AsterCommissionRateEvent() override = default;

public:
    /**
     * @brief 获取手续费率类型。
     *
     * @return 手续费率类型。
     */
    Kind kind() const noexcept;

    /**
     * @brief 获取合约成交费率记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::InstrumentCommissionRate* instrumentCommissionRate() const noexcept;

    /**
     * @brief 获取做市合约成交费率记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::MMInstrumentCommissionRate* marketMakerInstrumentRate() const noexcept;

    /**
     * @brief 获取做市期权成交费率记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::MMOptionInstrCommRate* marketMakerOptionRate() const noexcept;

    /**
     * @brief 获取报撤单费用记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::InstrumentOrderCommRate* instrumentOrderCommRate() const noexcept;

    /**
     * @brief 获取期权成交费率记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::OptionInstrCommRate* optionInstrCommRate() const noexcept;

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
     * @return AsterCommissionRateEvent。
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
    Kind m_kind; ///< 手续费率类型。
    std::variant<std::monostate,
                 AsterTd::InstrumentCommissionRate,
                 AsterTd::MMInstrumentCommissionRate,
                 AsterTd::MMOptionInstrCommRate,
                 AsterTd::InstrumentOrderCommRate,
                 AsterTd::OptionInstrCommRate> m_record; ///< 当前业务记录，空记录使用 monostate。
    AsterError m_error; ///< 响应或回报错误。
    int m_requestId; ///< 柜台请求编号。
    bool m_isLast; ///< 是否为本次响应的末条。
};
