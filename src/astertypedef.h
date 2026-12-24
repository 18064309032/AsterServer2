#pragma once

namespace Aster
{
    enum class EventType
    {
        MdConnected,            ///< 行情连接成功。
        MdDisconnected,         ///< 行情连接断开。
        MdHeartbeatWarning,     ///< 行情心跳警告。
        MdLogin,                ///< 行情登录响应。
        MdSubscribed,           ///< 行情订阅响应。
        MdUnsubscribed,         ///< 行情取消订阅响应。
        MdForQuoteSubscribed,   ///< 询价订阅响应。
        MdForQuoteUnsubscribed, ///< 询价取消订阅响应。
        MdForQuote,             ///< 询价通知。
        MdError,                ///< 行情错误。
        Tick,                   ///< 行情快照。
        BarStarted,             ///< K 线开始。
        BarUpdated,             ///< K 线更新。
        BarCompleted            ///< K 线完成。
    };

    enum class CtpState
    {
        Disconnected, ///< 未启动或已主动断开。
        Connecting,   ///< 初次连接或等待自动重连。
        Connected,    ///< 网络已连接，尚未登录或登录失败。
        LoggingIn,    ///< 已提交登录请求。
        LoggedIn      ///< 已登录，可以订阅。
    };

    enum class TimeSpec
    {
        LocalTime,
        UTC,
        OffsetFromUTC,
        TimeZone
    };

    enum class ProductType
    {
        Unknown,        ///< 未知类型。
        Futures,        ///< 期货。
        FuturesOption,  ///< 期货期权。
        Combination,    ///< 组合。
        Spot,           ///< 即期。
        EFP,            ///< 期转现。
        SpotOption,     ///< 现货期权。
        TAS,            ///< TAS 合约。
        MetalIndex      ///< 金属指数。
    };

    enum class InstrumentLifePhase
    {
        Unknown,    ///< 未知。
        NotStarted, ///< 尚未开始。
        Started,    ///< 已开始。
        Paused,     ///< 暂停。
        Expired     ///< 已到期。
    };

    enum class PositionType
    {
        Unknown, ///< 未知。
        Net,     ///< 净持仓。
        Gross    ///< 综合持仓。
    };

    enum class PositionDateType
    {
        Unknown,    ///< 未知。
        UseHistory, ///< 区分今昨仓。
        NoHistory   ///< 不区分今昨仓。
    };

    enum class BarStatus
    {
        Rejected,  ///< 输入无效或不符合合成条件。
        Ignored,   ///< 快照未发生与合成相关的变化。
        Started,   ///< 新 K 线开始形成。
        Updated,   ///< 当前 K 线已更新。
        Completed  ///< 上一根 K 线完成，同时开始下一根。
    };

    enum class IntervalUnit
    {
        Unknown, ///< 未知单位。
        Second, ///< 秒。
        Minute, ///< 分钟。
        Hour, ///< 小时。
        Day, ///< 日。
        Week, ///< 周。
        Month, ///< 月。
        Quarter, ///< 季度。
        Year ///< 年。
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

    enum class OrderStatus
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

    enum class OrderSubmitStatus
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

    enum class OrderSource
    {
        Unknown,       ///< 未知。
        Participant,   ///< 来自参与者。
        Administrator  ///< 来自管理员。
    };

    enum class OrderType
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

    enum class PriceSource
    {
        Unknown,   ///< 未知。
        LastPrice, ///< 前成交价。
        Buy,       ///< 买委托价。
        Sell,      ///< 卖委托价。
        OTC        ///< 场外成交价。
    };

    enum class TradeSource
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

    enum class PositionDirection
    {
        Unknown, ///< 未知。
        Net,     ///< 净持仓。
        Long,    ///< 多头。
        Short    ///< 空头。
    };

    enum class PositionDate
    {
        Unknown, ///< 未知。
        Today,   ///< 今日持仓。
        History  ///< 历史持仓。
    };

    enum class SpecialPositionType
    {
        Unknown, ///< 未知。
        Common,  ///< 普通持仓明细。
        TAS      ///< TAS 合约成交产生的标的合约持仓明细。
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
