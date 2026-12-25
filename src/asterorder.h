#pragma once

#include <string>

#include "asterdate.h"
#include "asterdatetime.h"
#include "astertypedef.h"

/**
 * @brief 普通期货单腿委托的状态快照，按值保存交易回报，不执行报单或撤单操作。
 * 编号保留原始格式，缺失的价格使用 NaN，零数量不代表回报已完成。
 */
class AsterOrder
{
public:
    enum class Status
    {
        Unknown,               ///< 未知。
        AllTraded,             ///< 全部成交。
        PartTradedQueueing,    ///< 部分成交还在队列中。
        PartTradedNotQueueing, ///< 部分成交不在队列中。
        NoTradeQueueing,       ///< 未成交还在队列中。
        NoTradeNotQueueing,    ///< 未成交不在队列中。
        Canceled,              ///< 撤单。
        NotTouched,            ///< 尚未触发。
        Touched                ///< 已触发。
    };

    enum class SubmitStatus
    {
        Unknown,         ///< 未知。
        InsertSubmitted, ///< 已经提交。
        CancelSubmitted, ///< 撤单已经提交。
        ModifySubmitted, ///< 修改已经提交。
        Accepted,        ///< 已经接受。
        InsertRejected,  ///< 报单已经被拒绝。
        CancelRejected,  ///< 撤单已经被拒绝。
        ModifyRejected   ///< 改单已经被拒绝。
    };

    enum class Source
    {
        Unknown,       ///< 未知。
        Participant,   ///< 来自参与者。
        Administrator  ///< 来自管理员。
    };

    enum class Type
    {
        Unknown,               ///< 未知。
        Normal,                ///< 正常。
        DeriveFromQuote,       ///< 报价衍生。
        DeriveFromCombination, ///< 组合衍生。
        Combination,           ///< 组合报单。
        ConditionalOrder,      ///< 条件单。
        Swap,                  ///< 互换单。
        DeriveFromBlockTrade,  ///< 大宗交易成交衍生。
        DeriveFromEfpTrade     ///< 期转现成交衍生。
    };

public:
    /**
     * @brief 创建枚举未知、价格缺失、编号及时间为空的委托。
     */
    AsterOrder();

public:
    /**
     * @brief 获取经纪公司代码。
     *
     * @return 本委托持有的只读字符串引用。
     */
    const std::string& brokerId() const noexcept;

    /**
     * @brief 设置经纪公司代码。
     *
     * @param brokerId 经纪公司代码。
     */
    void setBrokerId(const std::string& brokerId);

    /**
     * @brief 获取投资者代码。
     *
     * @return 本委托持有的只读字符串引用。
     */
    const std::string& investorId() const noexcept;

    /**
     * @brief 设置投资者代码。
     *
     * @param investorId 投资者代码。
     */
    void setInvestorId(const std::string& investorId);

    /**
     * @brief 获取用户代码。
     *
     * @return 本委托持有的只读字符串引用。
     */
    const std::string& userId() const noexcept;

    /**
     * @brief 设置用户代码。
     *
     * @param userId 用户代码。
     */
    void setUserId(const std::string& userId);

    /**
     * @brief 获取资金账号。
     *
     * @return 本委托持有的只读字符串引用。
     */
    const std::string& accountId() const noexcept;

    /**
     * @brief 设置资金账号。
     *
     * @param accountId 资金账号。
     */
    void setAccountId(const std::string& accountId);

    /**
     * @brief 获取投资单元代码。
     *
     * @return 本委托持有的只读字符串引用。
     */
    const std::string& investUnitId() const noexcept;

    /**
     * @brief 设置投资单元代码。
     *
     * @param investUnitId 投资单元代码。
     */
    void setInvestUnitId(const std::string& investUnitId);

    /**
     * @brief 获取交易所编码。
     *
     * @return 本委托持有的只读字符串引用。
     */
    const std::string& exchangeCode() const noexcept;

    /**
     * @brief 设置交易所编码。
     *
     * @param exchangeCode 交易所编码。
     */
    void setExchangeCode(const std::string& exchangeCode);

    /**
     * @brief 获取标准合约编码。
     *
     * @return 本委托持有的只读字符串引用。
     */
    const std::string& instrumentCode() const noexcept;

    /**
     * @brief 设置标准合约编码。
     *
     * @param instrumentCode 标准合约编码。
     */
    void setInstrumentCode(const std::string& instrumentCode);

    /**
     * @brief 获取报单引用。
     *
     * @return 本委托持有的只读字符串引用。
     */
    const std::string& orderRef() const noexcept;

    /**
     * @brief 设置报单引用。
     *
     * @param orderRef 报单引用。
     */
    void setOrderRef(const std::string& orderRef);

    /**
     * @brief 获取本地报单编号。
     *
     * @return 本委托持有的只读字符串引用。
     */
    const std::string& orderLocalId() const noexcept;

    /**
     * @brief 设置本地报单编号。
     *
     * @param orderLocalId 本地报单编号。
     */
    void setOrderLocalId(const std::string& orderLocalId);

    /**
     * @brief 获取交易所报单编号。
     *
     * @return 本委托持有的只读字符串引用。
     */
    const std::string& orderSysId() const noexcept;

    /**
     * @brief 设置交易所报单编号。
     *
     * @param orderSysId 交易所报单编号。
     */
    void setOrderSysId(const std::string& orderSysId);

    /**
     * @brief 获取前置编号。
     *
     * @return 前置编号。
     */
    int frontId() const noexcept;

    /**
     * @brief 设置前置编号。
     *
     * @param frontId 前置编号。
     */
    void setFrontId(int frontId) noexcept;

    /**
     * @brief 获取会话编号。
     *
     * @return 会话编号。
     */
    int sessionId() const noexcept;

    /**
     * @brief 设置会话编号。
     *
     * @param sessionId 会话编号。
     */
    void setSessionId(int sessionId) noexcept;

    /**
     * @brief 获取请求编号。
     *
     * @return 请求编号。
     */
    int requestId() const noexcept;

    /**
     * @brief 设置请求编号。
     *
     * @param requestId 请求编号。
     */
    void setRequestId(int requestId) noexcept;

    /**
     * @brief 获取买卖方向。
     *
     * @return 买卖方向。
     */
    Aster::Direction direction() const noexcept;

    /**
     * @brief 设置买卖方向。
     *
     * @param direction 买卖方向。
     */
    void setDirection(Aster::Direction direction) noexcept;

    /**
     * @brief 获取开平标志。
     *
     * @return 开平标志。
     */
    Aster::OffsetFlag offsetFlag() const noexcept;

    /**
     * @brief 设置开平标志。
     *
     * @param offsetFlag 开平标志。
     */
    void setOffsetFlag(Aster::OffsetFlag offsetFlag) noexcept;

    /**
     * @brief 获取投机套保标志。
     *
     * @return 投机套保标志。
     */
    Aster::HedgeFlag hedgeFlag() const noexcept;

    /**
     * @brief 设置投机套保标志。
     *
     * @param hedgeFlag 投机套保标志。
     */
    void setHedgeFlag(Aster::HedgeFlag hedgeFlag) noexcept;

    /**
     * @brief 获取报单价格条件。
     *
     * @return 报单价格条件。
     */
    Aster::OrderPriceType priceType() const noexcept;

    /**
     * @brief 设置报单价格条件。
     *
     * @param priceType 报单价格条件。
     */
    void setPriceType(Aster::OrderPriceType priceType) noexcept;

    /**
     * @brief 获取委托价格。
     *
     * @return 委托价格，缺失时为 NaN。
     */
    double limitPrice() const noexcept;

    /**
     * @brief 设置委托价格。
     *
     * @param limitPrice 委托价格。
     */
    void setLimitPrice(double limitPrice) noexcept;

    /**
     * @brief 获取有效期类型。
     *
     * @return 有效期类型。
     */
    Aster::TimeCondition timeCondition() const noexcept;

    /**
     * @brief 设置有效期类型。
     *
     * @param timeCondition 有效期类型。
     */
    void setTimeCondition(Aster::TimeCondition timeCondition) noexcept;

    /**
     * @brief 获取指定有效日期。
     *
     * @return 指定有效日期。
     */
    AsterDate gtdDate() const noexcept;

    /**
     * @brief 设置指定有效日期。
     *
     * @param gtdDate 指定有效日期。
     */
    void setGtdDate(const AsterDate& gtdDate) noexcept;

    /**
     * @brief 获取成交量类型。
     *
     * @return 成交量类型。
     */
    Aster::VolumeCondition volumeCondition() const noexcept;

    /**
     * @brief 设置成交量类型。
     *
     * @param volumeCondition 成交量类型。
     */
    void setVolumeCondition(Aster::VolumeCondition volumeCondition) noexcept;

    /**
     * @brief 获取最小成交量。
     *
     * @return 最小成交量。
     */
    int minVolume() const noexcept;

    /**
     * @brief 设置最小成交量。
     *
     * @param minVolume 最小成交量。
     */
    void setMinVolume(int minVolume) noexcept;

    /**
     * @brief 获取触发条件。
     *
     * @return 触发条件。
     */
    Aster::ContingentCondition contingentCondition() const noexcept;

    /**
     * @brief 设置触发条件。
     *
     * @param contingentCondition 触发条件。
     */
    void setContingentCondition(Aster::ContingentCondition contingentCondition) noexcept;

    /**
     * @brief 获取触发价格。
     *
     * @return 触发价格，缺失时为 NaN。
     */
    double stopPrice() const noexcept;

    /**
     * @brief 设置触发价格。
     *
     * @param stopPrice 触发价格。
     */
    void setStopPrice(double stopPrice) noexcept;

    /**
     * @brief 获取强平原因。
     *
     * @return 强平原因。
     */
    Aster::ForceCloseReason forceCloseReason() const noexcept;

    /**
     * @brief 设置强平原因。
     *
     * @param forceCloseReason 强平原因。
     */
    void setForceCloseReason(Aster::ForceCloseReason forceCloseReason) noexcept;

    /**
     * @brief 获取自动挂起标志。
     *
     * @return 自动挂起标志。
     */
    bool isAutoSuspend() const noexcept;

    /**
     * @brief 设置自动挂起标志。
     *
     * @param autoSuspend 自动挂起标志。
     */
    void setAutoSuspend(bool autoSuspend) noexcept;

    /**
     * @brief 获取用户强平标志。
     *
     * @return 用户强平标志。
     */
    bool isUserForceClose() const noexcept;

    /**
     * @brief 设置用户强平标志。
     *
     * @param userForceClose 用户强平标志。
     */
    void setUserForceClose(bool userForceClose) noexcept;

    /**
     * @brief 获取互换单标志。
     *
     * @return 互换单标志。
     */
    bool isSwapOrder() const noexcept;

    /**
     * @brief 设置互换单标志。
     *
     * @param swapOrder 互换单标志。
     */
    void setSwapOrder(bool swapOrder) noexcept;

    /**
     * @brief 获取原始委托数量。
     *
     * @return 原始委托数量。
     */
    int originalVolume() const noexcept;

    /**
     * @brief 设置原始委托数量。
     *
     * @param originalVolume 原始委托数量。
     */
    void setOriginalVolume(int originalVolume) noexcept;

    /**
     * @brief 获取已成交数量。
     *
     * @return 已成交数量。
     */
    int tradedVolume() const noexcept;

    /**
     * @brief 设置已成交数量。
     *
     * @param tradedVolume 已成交数量。
     */
    void setTradedVolume(int tradedVolume) noexcept;

    /**
     * @brief 获取回报中的剩余数量。
     *
     * @return 回报中的剩余数量。
     */
    int remainingVolume() const noexcept;

    /**
     * @brief 设置回报中的剩余数量。
     *
     * @param remainingVolume 回报中的剩余数量。
     */
    void setRemainingVolume(int remainingVolume) noexcept;

    /**
     * @brief 获取报单状态。
     *
     * @return 报单状态。
     */
    Status status() const noexcept;

    /**
     * @brief 设置报单状态。
     *
     * @param status 报单状态。
     */
    void setStatus(Status status) noexcept;

    /**
     * @brief 获取报单提交状态。
     *
     * @return 报单提交状态。
     */
    SubmitStatus submitStatus() const noexcept;

    /**
     * @brief 设置报单提交状态。
     *
     * @param submitStatus 报单提交状态。
     */
    void setSubmitStatus(SubmitStatus submitStatus) noexcept;

    /**
     * @brief 获取报单来源。
     *
     * @return 报单来源。
     */
    Source source() const noexcept;

    /**
     * @brief 设置报单来源。
     *
     * @param source 报单来源。
     */
    void setSource(Source source) noexcept;

    /**
     * @brief 获取报单类型。
     *
     * @return 报单类型。
     */
    Type type() const noexcept;

    /**
     * @brief 设置报单类型。
     *
     * @param type 报单类型。
     */
    void setType(Type type) noexcept;

    /**
     * @brief 获取回报序号。
     *
     * @return 回报序号。
     */
    int sequence() const noexcept;

    /**
     * @brief 设置回报序号。
     *
     * @param sequence 回报序号。
     */
    void setSequence(int sequence) noexcept;

    /**
     * @brief 获取状态信息。
     *
     * @return 本委托持有的只读字符串引用。
     */
    const std::string& statusMessage() const noexcept;

    /**
     * @brief 设置状态信息。
     *
     * @param statusMessage 状态信息。
     */
    void setStatusMessage(const std::string& statusMessage);

    /**
     * @brief 获取报单回显字段。
     *
     * @return 本委托持有的只读字符串引用。
     */
    const std::string& memo() const noexcept;

    /**
     * @brief 设置报单回显字段。
     *
     * @param memo 报单回显字段。
     */
    void setMemo(const std::string& memo);

    /**
     * @brief 获取交易日。
     *
     * @return 交易日。
     */
    AsterDate tradingDate() const noexcept;

    /**
     * @brief 设置交易日。
     *
     * @param tradingDate 交易日。
     */
    void setTradingDate(const AsterDate& tradingDate) noexcept;

    /**
     * @brief 获取报单时间。
     *
     * @return 报单时间。
     */
    AsterDateTime insertTime() const;

    /**
     * @brief 设置报单时间。
     *
     * @param insertTime 报单时间。
     */
    void setInsertTime(const AsterDateTime& insertTime);

    /**
     * @brief 获取激活时间。
     *
     * @return 激活时间。
     */
    AsterDateTime activeTime() const;

    /**
     * @brief 设置激活时间。
     *
     * @param activeTime 激活时间。
     */
    void setActiveTime(const AsterDateTime& activeTime);

    /**
     * @brief 获取挂起时间。
     *
     * @return 挂起时间。
     */
    AsterDateTime suspendTime() const;

    /**
     * @brief 设置挂起时间。
     *
     * @param suspendTime 挂起时间。
     */
    void setSuspendTime(const AsterDateTime& suspendTime);

    /**
     * @brief 获取最后修改时间。
     *
     * @return 最后修改时间。
     */
    AsterDateTime updateTime() const;

    /**
     * @brief 设置最后修改时间。
     *
     * @param updateTime 最后修改时间。
     */
    void setUpdateTime(const AsterDateTime& updateTime);

    /**
     * @brief 获取撤销时间。
     *
     * @return 撤销时间。
     */
    AsterDateTime cancelTime() const;

    /**
     * @brief 设置撤销时间。
     *
     * @param cancelTime 撤销时间。
     */
    void setCancelTime(const AsterDateTime& cancelTime);

    /**
     * @brief 检查单腿委托的身份、交易日、条件、数量及回报状态，不校验交易所业务规则。
     *
     * @return 具备经纪公司、投资者、合约及报单标识，且已填状态和数量一致时为真。
     */
    bool isValid() const noexcept;

    /**
     * @brief 检查是否为初始空委托。
     *
     * @return 全部字段与默认状态一致时为真。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 判断是否为买入。
     *
     * @return 满足条件时为真。
     */
    bool isBuy() const noexcept;

    /**
     * @brief 判断是否为卖出。
     *
     * @return 满足条件时为真。
     */
    bool isSell() const noexcept;

    /**
     * @brief 判断是否为开仓。
     *
     * @return 满足条件时为真。
     */
    bool isOpen() const noexcept;

    /**
     * @brief 判断是否为平仓，包含平今、平昨和强制平仓。
     *
     * @return 满足条件时为真。
     */
    bool isClose() const noexcept;

    /**
     * @brief 判断是否为平今。
     *
     * @return 满足条件时为真。
     */
    bool isCloseToday() const noexcept;

    /**
     * @brief 判断是否为平昨。
     *
     * @return 满足条件时为真。
     */
    bool isCloseYesterday() const noexcept;

    /**
     * @brief 判断是否为限价报单。
     *
     * @return 满足条件时为真。
     */
    bool isLimitPrice() const noexcept;

    /**
     * @brief 判断是否为任意价报单。
     *
     * @return 满足条件时为真。
     */
    bool isMarketPrice() const noexcept;

    /**
     * @brief 判断是否为活动委托，包含排队和待处理的触发状态。
     *
     * @return 满足条件时为真。
     */
    bool isActive() const noexcept;

    /**
     * @brief 判断是否为终态，包含报单拒绝、全部成交、撤销和不再排队。
     *
     * @return 满足条件时为真。
     */
    bool isCompleted() const noexcept;

    /**
     * @brief 判断是否为全部成交。
     *
     * @return 满足条件时为真。
     */
    bool isAllTraded() const noexcept;

    /**
     * @brief 判断是否为部分成交状态，包含排队及不再排队。
     *
     * @return 满足条件时为真。
     */
    bool isPartiallyTraded() const noexcept;

    /**
     * @brief 判断是否为撤单状态，排除报单拒绝。
     *
     * @return 满足条件时为真。
     */
    bool isCanceled() const noexcept;

    /**
     * @brief 判断是否为报单被拒绝，撤单或改单拒绝不计入。
     *
     * @return 满足条件时为真。
     */
    bool isRejected() const noexcept;

    /**
     * @brief 根据当前快照和定位字段判断本地撤单条件，最终结果以交易回报为准。
     *
     * @return 委托有效且活动、有剩余量及定位信息且没有待处理的提交时为真。
     */
    bool isCancelable() const noexcept;

    /**
     * @brief 恢复为空委托，清除所有编号、条件和回报字段。
     */
    void clear();

private:
    /**
     * @brief 检查标识内容，允许交易所编号带前导空格。
     *
     * @param text 原始标识。
     *
     * @return 存在非空白字符且没有内嵌空字符时为真。
     */
    static bool hasText(const std::string& text) noexcept;

private:
    std::string m_brokerId;                                ///< 经纪公司代码
    std::string m_investorId;                              ///< 投资者代码
    std::string m_userId;                                  ///< 用户代码
    std::string m_accountId;                               ///< 资金账号
    std::string m_investUnitId;                            ///< 投资单元代码

    std::string m_exchangeCode;                            ///< 交易所编码
    std::string m_instrumentCode;                          ///< 标准合约编码

    std::string m_orderRef;                                ///< 报单引用
    std::string m_orderLocalId;                            ///< 本地报单编号
    std::string m_orderSysId;                              ///< 交易所报单编号
    int m_frontId;                                         ///< 前置编号
    int m_sessionId;                                       ///< 会话编号
    int m_requestId;                                       ///< 请求编号

    Aster::Direction m_direction;                          ///< 买卖方向
    Aster::OffsetFlag m_offsetFlag;                        ///< 开平标志
    Aster::HedgeFlag m_hedgeFlag;                          ///< 投机套保标志

    Aster::OrderPriceType m_priceType;                     ///< 报单价格条件
    double m_limitPrice;                                   ///< 委托价格

    Aster::TimeCondition m_timeCondition;                  ///< 有效期类型
    AsterDate m_gtdDate;                                   ///< 指定有效日期
    Aster::VolumeCondition m_volumeCondition;              ///< 成交量类型
    int m_minVolume;                                       ///< 最小成交量

    Aster::ContingentCondition m_contingentCondition;      ///< 触发条件
    double m_stopPrice;                                    ///< 触发价格
    Aster::ForceCloseReason m_forceCloseReason;            ///< 强平原因
    bool m_autoSuspend;                                    ///< 自动挂起标志
    bool m_userForceClose;                                 ///< 用户强平标志
    bool m_swapOrder;                                      ///< 互换单标志

    int m_originalVolume;                                  ///< 原始委托数量
    int m_tradedVolume;                                    ///< 已成交数量
    int m_remainingVolume;                                 ///< 回报中的剩余数量

    Status m_status;                           ///< 报单状态
    SubmitStatus m_submitStatus;               ///< 报单提交状态
    Source m_source;                           ///< 报单来源
    Type m_type;                               ///< 报单类型
    int m_sequence;                                        ///< 回报序号
    std::string m_statusMessage;                           ///< 状态信息
    std::string m_memo;                                    ///< 报单回显字段

    AsterDate m_tradingDate;                               ///< 交易日
    AsterDateTime m_insertTime;                            ///< 报单时间
    AsterDateTime m_activeTime;                            ///< 激活时间
    AsterDateTime m_suspendTime;                           ///< 挂起时间
    AsterDateTime m_updateTime;                            ///< 最后修改时间
    AsterDateTime m_cancelTime;                            ///< 撤销时间
};
