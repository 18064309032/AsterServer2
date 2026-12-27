#pragma once

#include <string_view>
#include <variant>

#include "astererror.h"
#include "asterevent.h"
#include "astertdrecords.h"

/**
 * @brief 银期转账。
 */
class AsterBankTransferEvent : public AsterEvent
{
public:
    enum class Direction
    {
        BankToFuture, ///< 银行转期货。
        FutureToBank ///< 期货转银行。
    };

    enum class Initiator
    {
        Bank, ///< 银行。
        Future ///< 期货。
    };

    enum class Operation
    {
        Transfer, ///< 转账。
        Repeal, ///< 冲正。
        ManualRepeal ///< 手工冲正。
    };

    enum class Stage
    {
        Response, ///< 请求响应。
        Report, ///< 业务通知。
        Error ///< 错误回报。
    };

    enum class RepealSource
    {
        Bank, ///< 银行冲正。
        Future, ///< 期货冲正。
        FutureManual ///< 期货手工冲正。
    };

public:
    /**
     * @brief 按值保存银期通知及资金方向。
     *
     * @param direction 资金方向。
     * @param initiator 业务发起方。
     * @param record 仅构造期间借用，nullptr 表示无记录。
     */
    AsterBankTransferEvent(Direction direction, Initiator initiator, const AsterTd::RspTransfer* record);

    /**
     * @brief 按值保存银期通知及资金方向。
     *
     * @param direction 资金方向。
     * @param repealSource 冲正来源与方式。
     * @param record 仅构造期间借用，nullptr 表示无记录。
     */
    AsterBankTransferEvent(Direction direction, RepealSource repealSource, const AsterTd::RspRepeal* record);

    /**
     * @brief 按值保存银期错误回报及资金方向。
     *
     * @param direction 资金方向。
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     */
    AsterBankTransferEvent(Direction direction, const AsterTd::ReqTransfer* record, const AsterError& error);

    /**
     * @brief 按值保存银期错误回报及资金方向。
     *
     * @param direction 资金方向。
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     */
    AsterBankTransferEvent(Direction direction, const AsterTd::ReqRepeal* record, const AsterError& error);

    /**
     * @brief 按值保存银期响应及资金方向。
     *
     * @param direction 资金方向。
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为响应末条。
     */
    AsterBankTransferEvent(
        Direction direction,
        const AsterTd::ReqTransfer* record,
        const AsterError& error,
        int requestId,
        bool isLast);
    ~AsterBankTransferEvent() override = default;

public:
    /**
     * @brief 获取资金方向。
     *
     * @return 资金方向。
     */
    Direction direction() const noexcept;

    /**
     * @brief 获取业务发起方。
     *
     * @return 业务发起方。
     */
    Initiator initiator() const noexcept;

    /**
     * @brief 获取转账或冲正方式。
     *
     * @return 转账或冲正方式。
     */
    Operation operation() const noexcept;

    /**
     * @brief 获取处理阶段。
     *
     * @return 处理阶段。
     */
    Stage stage() const noexcept;

    /**
     * @brief 获取银行转入通知、银行转出通知、期货转入通知、期货转出通知记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::RspTransfer* transferReport() const noexcept;

    /**
     * @brief 获取银行转入冲正、银行转出冲正、期货手工转入冲正、期货手工转出冲正、期货转入冲正、期货转出冲正记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::RspRepeal* repealReport() const noexcept;

    /**
     * @brief 获取转入错误、转出错误、转入响应、转出响应记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::ReqTransfer* transferRequest() const noexcept;

    /**
     * @brief 获取手工转入错误、手工转出错误记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::ReqRepeal* repealRequest() const noexcept;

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
     * @brief 获取是否携带请求编号。
     *
     * @return 是否携带请求编号。
     */
    bool hasRequestId() const noexcept;

    /**
     * @brief 获取柜台请求编号，仅在 hasRequestId() 为真时有效。
     *
     * @return 柜台请求编号，仅在 hasRequestId() 为真时有效。
     */
    int requestId() const noexcept;

    /**
     * @brief 获取是否为响应末条，异步通知和错误回报不设置末条。
     *
     * @return 是否为响应末条，异步通知和错误回报不设置末条。
     */
    bool isLast() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return AsterBankTransferEvent。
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
    Direction m_direction; ///< 资金方向。
    Initiator m_initiator; ///< 业务发起方。
    Operation m_operation; ///< 转账或冲正方式。
    Stage m_stage; ///< 处理阶段。
    std::variant<std::monostate,
                 AsterTd::RspTransfer,
                 AsterTd::RspRepeal,
                 AsterTd::ReqTransfer,
                 AsterTd::ReqRepeal> m_record; ///< 当前业务记录，空记录使用 monostate。
    AsterError m_error; ///< 响应或回报错误。
    bool m_hasRequestId; ///< 是否携带请求编号。
    int m_requestId; ///< 柜台请求编号，仅在 hasRequestId() 为真时有效。
    bool m_isLast; ///< 是否为响应末条，异步通知和错误回报不设置末条。
};
