#pragma once

#include <string>

#include "asterdate.h"
#include "astertypedef.h"

/**
 * @brief 普通期货单腿报单请求，合约编码采用系统标准编码。
 */
class AsterOrderRequest
{
public:
    /**
     * @brief 创建空对象，枚举默认为未知，浮点字段默认为 NaN。
     */
    AsterOrderRequest();

public:
    /**
     * @brief 获取经纪公司代码。
     *
     * @return 本对象持有的只读字符串引用。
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
     * @return 本对象持有的只读字符串引用。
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
     * @return 本对象持有的只读字符串引用。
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
     * @return 本对象持有的只读字符串引用。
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
     * @return 本对象持有的只读字符串引用。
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
     * @return 本对象持有的只读字符串引用。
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
     * @return 本对象持有的只读字符串引用。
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
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& orderRef() const noexcept;

    /**
     * @brief 设置报单引用。
     *
     * @param orderRef 报单引用。
     */
    void setOrderRef(const std::string& orderRef);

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
     * @brief 获取币种代码。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& currency() const noexcept;

    /**
     * @brief 设置币种代码。
     *
     * @param currency 币种代码。
     */
    void setCurrency(const std::string& currency);

    /**
     * @brief 获取交易编码。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& clientId() const noexcept;

    /**
     * @brief 设置交易编码。
     *
     * @param clientId 交易编码。
     */
    void setClientId(const std::string& clientId);

    /**
     * @brief 获取业务单元。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& businessUnit() const noexcept;

    /**
     * @brief 设置业务单元。
     *
     * @param businessUnit 业务单元。
     */
    void setBusinessUnit(const std::string& businessUnit);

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
     * @brief 获取报单回显字段。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& memo() const noexcept;

    /**
     * @brief 设置报单回显字段。
     *
     * @param memo 报单回显字段。
     */
    void setMemo(const std::string& memo);

    /**
     * @brief 获取MAC地址。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& macAddress() const noexcept;

    /**
     * @brief 设置MAC地址。
     *
     * @param macAddress MAC地址。
     */
    void setMacAddress(const std::string& macAddress);

    /**
     * @brief 获取IP地址。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& ipAddress() const noexcept;

    /**
     * @brief 设置IP地址。
     *
     * @param ipAddress IP地址。
     */
    void setIpAddress(const std::string& ipAddress);

    /**
     * @brief 获取接口维护的会话请求计数。
     *
     * @return 接口维护的会话请求计数。
     */
    int sessionRequestSequence() const noexcept;

    /**
     * @brief 设置接口维护的会话请求计数。
     *
     * @param sessionRequestSequence 接口维护的会话请求计数。
     */
    void setSessionRequestSequence(int sessionRequestSequence) noexcept;

    /**
     * @brief 检查报单引用、单腿交易条件和量价，不校验交易所支持范围、价格档位或可用资金。
     *
     * @return 字段满足上述条件时为真。
     */
    bool isValid() const noexcept;

    /**
     * @brief 检查所有字段是否均为默认值。
     *
     * @return 未填入数据时为真。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 判断是否买入。
     *
     * @return 符合条件时为真。
     */
    bool isBuy() const noexcept;

    /**
     * @brief 判断是否卖出。
     *
     * @return 符合条件时为真。
     */
    bool isSell() const noexcept;

    /**
     * @brief 判断是否开仓。
     *
     * @return 符合条件时为真。
     */
    bool isOpen() const noexcept;

    /**
     * @brief 判断是否平仓，含强平和强减。
     *
     * @return 符合条件时为真。
     */
    bool isClose() const noexcept;

    /**
     * @brief 判断是否平今。
     *
     * @return 符合条件时为真。
     */
    bool isCloseToday() const noexcept;

    /**
     * @brief 判断是否平昨。
     *
     * @return 符合条件时为真。
     */
    bool isCloseYesterday() const noexcept;

    /**
     * @brief 判断是否限价报单。
     *
     * @return 符合条件时为真。
     */
    bool isLimitPrice() const noexcept;

    /**
     * @brief 判断是否任意价报单。
     *
     * @return 符合条件时为真。
     */
    bool isMarketPrice() const noexcept;

    /**
     * @brief 将全部字段恢复为默认值。
     */
    void clear();

private:
    /**
     * @brief 检查业务编码格式。
     *
     * @param code 待检查的编码。
     *
     * @return 非空且无 ASCII 空白和控制字符时为真。
     */
    static bool isValidCode(const std::string& code) noexcept;

private:
    std::string m_brokerId;                            ///< 经纪公司代码
    std::string m_investorId;                          ///< 投资者代码
    std::string m_userId;                              ///< 用户代码
    std::string m_accountId;                           ///< 资金账号
    std::string m_investUnitId;                        ///< 投资单元代码
    std::string m_exchangeCode;                        ///< 交易所编码
    std::string m_instrumentCode;                      ///< 标准合约编码

    std::string m_orderRef;                            ///< 报单引用
    int m_requestId;                                   ///< 请求编号
    std::string m_currency;                            ///< 币种代码
    std::string m_clientId;                            ///< 交易编码
    std::string m_businessUnit;                        ///< 业务单元

    Aster::Direction m_direction;                      ///< 买卖方向
    Aster::OffsetFlag m_offsetFlag;                    ///< 开平标志
    Aster::HedgeFlag m_hedgeFlag;                      ///< 投机套保标志
    Aster::OrderPriceType m_priceType;                 ///< 报单价格条件
    double m_limitPrice;                               ///< 委托价格
    int m_originalVolume;                              ///< 原始委托数量

    Aster::TimeCondition m_timeCondition;              ///< 有效期类型
    AsterDate m_gtdDate;                               ///< 指定有效日期
    Aster::VolumeCondition m_volumeCondition;          ///< 成交量类型
    int m_minVolume;                                   ///< 最小成交量
    Aster::ContingentCondition m_contingentCondition;  ///< 触发条件
    double m_stopPrice;                                ///< 触发价格

    Aster::ForceCloseReason m_forceCloseReason;        ///< 强平原因
    bool m_autoSuspend;                                ///< 自动挂起标志
    bool m_userForceClose;                             ///< 用户强平标志
    bool m_swapOrder;                                  ///< 互换单标志

    std::string m_memo;                                ///< 报单回显字段
    std::string m_macAddress;                          ///< MAC地址
    std::string m_ipAddress;                           ///< IP地址
    int m_sessionRequestSequence;                      ///< 接口维护的会话请求计数
};
