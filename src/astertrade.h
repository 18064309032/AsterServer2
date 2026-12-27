#pragma once

#include <string>

#include "asterdate.h"
#include "asterdatetime.h"
#include "astertypedef.h"

/**
 * @brief 单笔成交的值副本，适用于实时和查询回报。编号保留原始格式。
 */
class AsterTrade
{
public:
    enum class PriceSource
    {
        Unknown,   ///< 未知。
        LastPrice, ///< 前成交价。
        Buy,       ///< 买委托价。
        Sell,      ///< 卖委托价。
        OTC        ///< 场外成交价。
    };

    enum class Source
    {
        Unknown, ///< 未知。
        Normal,  ///< 交易所普通回报。
        Query    ///< 查询回报。
    };

    enum class TradingRole
    {
        Unknown, ///< 未知。
        Broker,  ///< 代理。
        Host,    ///< 自营。
        Maker    ///< 做市商。
    };

public:
    /**
     * @brief 创建空成交，价格为 NaN，数量为零，枚举均为未知。
     */
    AsterTrade();

public:
    /**
     * @brief 获取经纪公司代码。
     *
     * @return 本成交对象持有的只读字符串引用。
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
     * @return 本成交对象持有的只读字符串引用。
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
     * @return 本成交对象持有的只读字符串引用。
     */
    const std::string& userId() const noexcept;

    /**
     * @brief 设置用户代码。
     *
     * @param userId 用户代码。
     */
    void setUserId(const std::string& userId);

    /**
     * @brief 获取投资单元代码。
     *
     * @return 本成交对象持有的只读字符串引用。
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
     * @return 本成交对象持有的只读字符串引用。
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
     * @return 本成交对象持有的只读字符串引用。
     */
    const std::string& instrumentCode() const noexcept;

    /**
     * @brief 设置标准合约编码。
     *
     * @param instrumentCode 标准合约编码。
     */
    void setInstrumentCode(const std::string& instrumentCode);

    /**
     * @brief 获取原生合约编码。
     *
     * @return 对象持有的原生编码引用，未提供时为空。
     */
    const std::string& nativeInstrumentCode() const noexcept;

    /**
     * @brief 设置原生合约编码。
     *
     * @param nativeInstrumentCode 柜台返回的合约编码，允许为空，不改变标准编码。
     */
    void setNativeInstrumentCode(const std::string& nativeInstrumentCode);

    /**
     * @brief 获取成交编号。
     *
     * @return 本成交对象持有的只读字符串引用。
     */
    const std::string& tradeId() const noexcept;

    /**
     * @brief 设置成交编号。
     *
     * @param tradeId 成交编号。
     */
    void setTradeId(const std::string& tradeId);

    /**
     * @brief 获取报单引用。
     *
     * @return 本成交对象持有的只读字符串引用。
     */
    const std::string& orderRef() const noexcept;

    /**
     * @brief 设置报单引用。
     *
     * @param orderRef 报单引用。
     */
    void setOrderRef(const std::string& orderRef);

    /**
     * @brief 获取交易所报单编号。
     *
     * @return 本成交对象持有的只读字符串引用。
     */
    const std::string& orderSysId() const noexcept;

    /**
     * @brief 设置交易所报单编号。
     *
     * @param orderSysId 交易所报单编号。
     */
    void setOrderSysId(const std::string& orderSysId);

    /**
     * @brief 获取本地报单编号。
     *
     * @return 本成交对象持有的只读字符串引用。
     */
    const std::string& orderLocalId() const noexcept;

    /**
     * @brief 设置本地报单编号。
     *
     * @param orderLocalId 本地报单编号。
     */
    void setOrderLocalId(const std::string& orderLocalId);

    /**
     * @brief 获取经纪公司报单编号。
     *
     * @return 经纪公司报单编号。
     */
    int brokerOrderSequence() const noexcept;

    /**
     * @brief 设置经纪公司报单编号。
     *
     * @param brokerOrderSequence 经纪公司报单编号。
     */
    void setBrokerOrderSequence(int brokerOrderSequence) noexcept;

    /**
     * @brief 获取成交回报序号。
     *
     * @return 成交回报序号。
     */
    int sequence() const noexcept;

    /**
     * @brief 设置成交回报序号。
     *
     * @param sequence 成交回报序号。
     */
    void setSequence(int sequence) noexcept;

    /**
     * @brief 获取结算编号。
     *
     * @return 结算编号。
     */
    int settlementId() const noexcept;

    /**
     * @brief 设置结算编号。
     *
     * @param settlementId 结算编号。
     */
    void setSettlementId(int settlementId) noexcept;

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
     * @brief 获取本次成交价格。
     *
     * @return 本次成交价格，缺失时为 NaN。
     */
    double price() const noexcept;

    /**
     * @brief 设置本次成交价格。
     *
     * @param price 本次成交价格。
     */
    void setPrice(double price) noexcept;

    /**
     * @brief 获取本次成交手数。
     *
     * @return 本次成交手数。
     */
    int volume() const noexcept;

    /**
     * @brief 设置本次成交手数。
     *
     * @param volume 本次成交手数。
     */
    void setVolume(int volume) noexcept;

    /**
     * @brief 获取成交类型。
     *
     * @return 成交类型。
     */
    Aster::TradeType type() const noexcept;

    /**
     * @brief 设置成交类型。
     *
     * @param type 成交类型。
     */
    void setType(Aster::TradeType type) noexcept;

    /**
     * @brief 获取成交价来源。
     *
     * @return 成交价来源。
     */
    PriceSource priceSource() const noexcept;

    /**
     * @brief 设置成交价来源。
     *
     * @param priceSource 成交价来源。
     */
    void setPriceSource(PriceSource priceSource) noexcept;

    /**
     * @brief 获取成交来源。
     *
     * @return 成交来源。
     */
    Source source() const noexcept;

    /**
     * @brief 设置成交来源。
     *
     * @param source 成交来源。
     */
    void setSource(Source source) noexcept;

    /**
     * @brief 获取交易角色。
     *
     * @return 交易角色。
     */
    TradingRole tradingRole() const noexcept;

    /**
     * @brief 设置交易角色。
     *
     * @param tradingRole 交易角色。
     */
    void setTradingRole(TradingRole tradingRole) noexcept;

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
     * @brief 获取实际成交时间。
     *
     * @return 实际成交时间。
     */
    AsterDateTime tradeTime() const;

    /**
     * @brief 设置实际成交时间。
     *
     * @param tradeTime 实际成交时间。
     */
    void setTradeTime(const AsterDateTime& tradeTime);

    /**
     * @brief 获取交易所合约代码。
     *
     * @return 由对象持有的只读引用。
     */
    const std::string& exchangeInstrumentCode() const noexcept;

    /**
     * @brief 设置交易所合约代码。
     *
     * @param exchangeInstrumentCode 交易所合约代码，按值复制。
     */
    void setExchangeInstrumentCode(const std::string& exchangeInstrumentCode);

    /**
     * @brief 获取客户代码。
     *
     * @return 由对象持有的只读引用。
     */
    const std::string& clientId() const noexcept;

    /**
     * @brief 设置客户代码。
     *
     * @param clientId 客户代码，按值复制。
     */
    void setClientId(const std::string& clientId);

    /**
     * @brief 获取业务单元。
     *
     * @return 由对象持有的只读引用。
     */
    const std::string& businessUnit() const noexcept;

    /**
     * @brief 设置业务单元。
     *
     * @param businessUnit 业务单元，按值复制。
     */
    void setBusinessUnit(const std::string& businessUnit);

    /**
     * @brief 获取会员代码。
     *
     * @return 由对象持有的只读引用。
     */
    const std::string& participantId() const noexcept;

    /**
     * @brief 设置会员代码。
     *
     * @param participantId 会员代码，按值复制。
     */
    void setParticipantId(const std::string& participantId);

    /**
     * @brief 获取结算会员代码。
     *
     * @return 由对象持有的只读引用。
     */
    const std::string& clearingParticipantId() const noexcept;

    /**
     * @brief 设置结算会员代码。
     *
     * @param clearingParticipantId 结算会员代码，按值复制。
     */
    void setClearingParticipantId(const std::string& clearingParticipantId);

    /**
     * @brief 获取交易员代码。
     *
     * @return 由对象持有的只读引用。
     */
    const std::string& traderId() const noexcept;

    /**
     * @brief 设置交易员代码。
     *
     * @param traderId 交易员代码，按值复制。
     */
    void setTraderId(const std::string& traderId);

    /**
     * @brief 检查成交身份、交易属性、价格、手数和时间，允许夜盘成交日期与交易日不同。
     *
     * @return 经纪公司、投资者、交易所、合约及成交编号有效，方向、开平、套保、类型和来源明确且量价有效时为真。
     */
    bool isValid() const noexcept;

    /**
     * @brief 检查全部字段是否处于初始状态。
     *
     * @return 空成交返回真。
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
     * @brief 判断是否为平仓，包含平今、平昨、强平和强减。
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
     * @brief 将成交恢复为默认空状态。
     */
    void clear();

private:
    /**
     * @brief 检查编号，允许保留前导空格。
     *
     * @param text 原始编号。
     *
     * @return 含非空白字符且无内嵌空字符时为真。
     */
    static bool hasText(const std::string& text) noexcept;

    /**
     * @brief 检查交易所或合约编码。
     *
     * @param code 待检查的编码。
     *
     * @return 非空且不含 ASCII 空白和控制字符时为真。
     */
    static bool isValidCode(const std::string& code) noexcept;

private:
    std::string m_brokerId;                  ///< 经纪公司代码
    std::string m_investorId;                ///< 投资者代码
    std::string m_userId;                    ///< 用户代码
    std::string m_investUnitId;              ///< 投资单元代码
    std::string m_exchangeCode;              ///< 交易所编码
    std::string m_instrumentCode;            ///< 标准合约编码
    std::string m_nativeInstrumentCode;      ///< 原生合约编码

    std::string m_tradeId;                   ///< 成交编号
    std::string m_orderRef;                  ///< 报单引用
    std::string m_orderSysId;                ///< 交易所报单编号
    std::string m_orderLocalId;              ///< 本地报单编号

    int m_brokerOrderSequence;               ///< 经纪公司报单编号
    int m_sequence;                          ///< 成交回报序号
    int m_settlementId;                      ///< 结算编号

    Aster::Direction m_direction;            ///< 买卖方向
    Aster::OffsetFlag m_offsetFlag;          ///< 开平标志
    Aster::HedgeFlag m_hedgeFlag;            ///< 投机套保标志

    double m_price;                          ///< 本次成交价格
    int m_volume;                            ///< 本次成交手数

    Aster::TradeType m_type;                 ///< 成交类型
    PriceSource m_priceSource;        ///< 成交价来源
    Source m_source;             ///< 成交来源
    TradingRole m_tradingRole;        ///< 交易角色

    AsterDate m_tradingDate;                 ///< 交易日
    AsterDateTime m_tradeTime;               ///< 实际成交时间

    std::string m_exchangeInstrumentCode; ///< 交易所合约代码。
    std::string m_clientId; ///< 客户代码。
    std::string m_businessUnit; ///< 业务单元。
    std::string m_participantId; ///< 会员代码。
    std::string m_clearingParticipantId; ///< 结算会员代码。
    std::string m_traderId; ///< 交易员代码。
};
