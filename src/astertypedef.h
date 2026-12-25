#pragma once

namespace Aster
{
    enum class TimeSpec
    {
        LocalTime,
        UTC,
        OffsetFromUTC,
        TimeZone
    };

    enum class Direction
    {
        Unknown, ///< 未知。
        Buy,     ///< 买。
        Sell     ///< 卖。
    };

    enum class OffsetFlag
    {
        Unknown,         ///< 未知。
        Open,            ///< 开仓。
        Close,           ///< 平仓。
        ForceClose,      ///< 强平。
        CloseToday,      ///< 平今。
        CloseYesterday,  ///< 平昨。
        ForceOff,        ///< 强减。
        LocalForceClose  ///< 本地强平。
    };

    enum class HedgeFlag
    {
        Unknown,     ///< 未知。
        Speculation, ///< 投机。
        Arbitrage,   ///< 套利。
        Hedge,       ///< 套保。
        MarketMaker, ///< 做市商。
        SpecHedge,   ///< 第一腿投机，第二腿套保。
        HedgeSpec    ///< 第一腿套保，第二腿投机。
    };

    enum class OrderPriceType
    {
        Unknown,                 ///< 未知。
        AnyPrice,                ///< 任意价。
        LimitPrice,              ///< 限价。
        BestPrice,               ///< 最优价。
        LastPrice,               ///< 最新价。
        LastPricePlusOneTick,    ///< 最新价上浮 1 个最小价位。
        LastPricePlusTwoTicks,   ///< 最新价上浮 2 个最小价位。
        LastPricePlusThreeTicks, ///< 最新价上浮 3 个最小价位。
        AskPrice1,               ///< 卖一价。
        AskPrice1PlusOneTick,    ///< 卖一价上浮 1 个最小价位。
        AskPrice1PlusTwoTicks,   ///< 卖一价上浮 2 个最小价位。
        AskPrice1PlusThreeTicks, ///< 卖一价上浮 3 个最小价位。
        BidPrice1,               ///< 买一价。
        BidPrice1PlusOneTick,    ///< 买一价上浮 1 个最小价位。
        BidPrice1PlusTwoTicks,   ///< 买一价上浮 2 个最小价位。
        BidPrice1PlusThreeTicks, ///< 买一价上浮 3 个最小价位。
        FiveLevelPrice           ///< 五档价。
    };

    enum class TimeCondition
    {
        Unknown, ///< 未知。
        IOC,     ///< 立即完成，否则撤销。
        GFS,     ///< 本节有效。
        GFD,     ///< 当日有效。
        GTD,     ///< 指定日期前有效。
        GTC,     ///< 撤销前有效。
        GFA      ///< 集合竞价有效。
    };

    enum class VolumeCondition
    {
        Unknown, ///< 未知。
        Any,     ///< 任何数量。
        Minimum, ///< 最小数量。
        All      ///< 全部数量。
    };

    enum class ContingentCondition
    {
        Unknown,                        ///< 未知。
        Immediately,                    ///< 立即。
        Touch,                          ///< 止损。
        TouchProfit,                    ///< 止盈。
        ParkedOrder,                    ///< 预埋单。
        LastPriceGreaterThanStopPrice,  ///< 最新价大于条件价。
        LastPriceGreaterEqualStopPrice, ///< 最新价大于等于条件价。
        LastPriceLesserThanStopPrice,   ///< 最新价小于条件价。
        LastPriceLesserEqualStopPrice,  ///< 最新价小于等于条件价。
        AskPriceGreaterThanStopPrice,   ///< 卖一价大于条件价。
        AskPriceGreaterEqualStopPrice,  ///< 卖一价大于等于条件价。
        AskPriceLesserThanStopPrice,    ///< 卖一价小于条件价。
        AskPriceLesserEqualStopPrice,   ///< 卖一价小于等于条件价。
        BidPriceGreaterThanStopPrice,   ///< 买一价大于条件价。
        BidPriceGreaterEqualStopPrice,  ///< 买一价大于等于条件价。
        BidPriceLesserThanStopPrice,    ///< 买一价小于条件价。
        BidPriceLesserEqualStopPrice    ///< 买一价小于等于条件价。
    };

    enum class ForceCloseReason
    {
        Unknown,                 ///< 未知。
        NotForceClose,           ///< 非强平。
        LackDeposit,             ///< 资金不足。
        ClientOverPositionLimit, ///< 客户超仓。
        MemberOverPositionLimit, ///< 会员超仓。
        NotMultiple,             ///< 持仓非整数倍。
        Violation,               ///< 违规。
        Other,                   ///< 其他。
        PersonDelivery,          ///< 自然人临近交割。
        NotVerifyCapital,        ///< 本地强平资金不足忽略敞口。
        LocalLackDeposit,        ///< 本地强平资金不足。
        LocalViolationNoCheck,   ///< 本地强平违规持仓忽略敞口。
        LocalViolation           ///< 本地强平违规持仓。
    };

    enum class TradeType
    {
        Unknown,            ///< 未知。
        Common,             ///< 普通成交。
        OptionsExecution,   ///< 期权执行。
        OTC,                ///< 场外成交。
        EFPDerived,         ///< 期转现衍生成交。
        CombinationDerived, ///< 组合衍生成交。
        BlockTrade,         ///< 大宗交易成交。
        SplitCombination    ///< 组合持仓拆分。
    };

    enum class PositionDirection
    {
        Unknown, ///< 未知。
        Net,     ///< 净持仓。
        Long,    ///< 多头。
        Short    ///< 空头。
    };

    enum class BusinessType
    {
        Unknown, ///< 未知。
        Futures, ///< 期货。
        Stock    ///< 证券。
    };

    enum class InvestorRange
    {
        Unknown, ///< 未知。
        All,     ///< 所有投资者。
        Group,   ///< 投资者组。
        Single   ///< 单一投资者。
    };

    enum class ActionFlag
    {
        Unknown, ///< 未知。
        Delete,  ///< 撤单。
        Modify   ///< 改单。
    };

    enum class BankAccountType
    {
        Unknown, ///< 未指定。
        BankBook, ///< 存折。
        SavingCard, ///< 储蓄卡。
        CreditCard ///< 信用卡。
    };

    enum class BankPasswordFlag
    {
        Unknown, ///< 未指定。
        NoCheck, ///< 不核对。
        PlainCheck, ///< 明文核对。
        EncryptedCheck ///< 密文核对。
    };

    enum class CustomerType
    {
        Unknown, ///< 未指定。
        Person, ///< 自然人。
        Institution ///< 机构。
    };

    enum class IdCardType
    {
        Unknown,                     ///< 未知。
        OrganizationCode,            ///< 组织机构代码。
        IdCard,                      ///< 中国公民身份证。
        OfficerIdCard,               ///< 军官证。
        PoliceIdCard,                ///< 警官证。
        SoldierIdCard,               ///< 士兵证。
        HouseholdRegister,           ///< 户口簿。
        Passport,                    ///< 护照。
        TaiwanCompatriotIdCard,      ///< 台胞证。
        HomeComingCard,              ///< 回乡证。
        LicenseNumber,               ///< 营业执照号。
        TaxNumber,                   ///< 税务登记号或当地纳税编号。
        HongKongMacaoTravelPermit,   ///< 港澳居民来往内地通行证。
        TaiwanTravelPermit,          ///< 台湾居民来往大陆通行证。
        DrivingLicense,              ///< 驾照。
        SocialId,                    ///< 当地社保编号。
        LocalId,                     ///< 当地身份证。
        BusinessRegistration,        ///< 商业登记证。
        HongKongMacaoIdCard,         ///< 港澳永久性居民身份证。
        AccountPermit,               ///< 人行开户许可证。
        ForeignPermanentResident,    ///< 外国人永久居留证。
        AssetManagementRegistration, ///< 资管产品备案函。
        ResidencePermit,             ///< 港澳台居民居住证。
        UnifiedSocialCreditCode,     ///< 统一社会信用代码。
        CorporateCertificate,        ///< 机构成立证明文件。
        Other                        ///< 其他证件。
    };
}
