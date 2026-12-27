#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>

#include "asterorder.h"

/**
 * @brief 检查委托字段、终态、提交拒绝和撤单条件。
 *
 * @return 成功返回零，失败时输出场景并返回一。
 */
int main()
{
    AsterOrder order;
    if (!order.isEmpty() || order.isValid() || order.isActive() || order.isCompleted() ||
        order.isCancelable() || !std::isnan(order.limitPrice()) || !std::isnan(order.stopPrice()))
    {
        std::cerr << "默认委托状态错误\n";
        return 1;
    }
    const AsterDate date(2027, 1, 5);
    const AsterDateTime time(date, AsterTime(9, 0), AsterTimeZone(AsterTimeZone::UTC));
    order.setBrokerId("B1");
    order.setInvestorId("I1");
    order.setUserId("U1");
    order.setAccountId("001");
    order.setInvestUnitId("unit");
    order.setExchangeCode("CZCE");
    order.setInstrumentCode("MA2705");
    order.setNativeInstrumentCode("MA705");
    order.setOrderRef("000001");
    order.setOrderLocalId("L1");
    order.setOrderSysId(" 0123");
    order.setFrontId(1);
    order.setSessionId(2);
    order.setRequestId(3);
    order.setDirection(Aster::Direction::Buy);
    order.setOffsetFlag(Aster::OffsetFlag::Open);
    order.setHedgeFlag(Aster::HedgeFlag::Speculation);
    order.setPriceType(Aster::OrderPriceType::LimitPrice);
    order.setLimitPrice(2500.0);
    order.setTimeCondition(Aster::TimeCondition::GFD);
    order.setGtdDate(date);
    order.setVolumeCondition(Aster::VolumeCondition::Any);
    order.setMinVolume(1);
    order.setContingentCondition(Aster::ContingentCondition::Immediately);
    order.setStopPrice(2400.0);
    order.setForceCloseReason(Aster::ForceCloseReason::NotForceClose);
    order.setAutoSuspend(true);
    order.setUserForceClose(true);
    order.setSwapOrder(true);
    order.setOriginalVolume(10);
    order.setTradedVolume(3);
    order.setRemainingVolume(7);
    order.setStatus(AsterOrder::Status::PartTradedQueueing);
    order.setSubmitStatus(AsterOrder::SubmitStatus::Accepted);
    order.setSource(AsterOrder::Source::Participant);
    order.setType(AsterOrder::Type::Normal);
    order.setSequence(42);
    order.setBrokerOrderSequence(43);
    order.setSettlementId(44);
    order.setSessionRequestSequence(45);
    order.setNotifySequence(46);
    order.setStatusMessage("部分成交");
    order.setMemo("test");
    order.setTradingDate(date);
    order.setInsertTime(time);
    order.setActiveTime(time.addSecs(1));
    order.setSuspendTime(time.addSecs(2));
    order.setUpdateTime(time.addSecs(3));
    order.setCancelTime(time.addSecs(4));
    {
        AsterOrder extra = order;
        extra.setExchangeInstrumentCode("X1");
        extra.setClientId("X1");
        extra.setBusinessUnit("X1");
        extra.setParticipantId("X1");
        extra.setClearingParticipantId("X1");
        extra.setTraderId("X1");
        extra.setCurrency("X1");
        extra.setRelativeOrderSysId("X1");
        extra.setZceTotalTradedVolume(2);
        extra.setActiveTraderId("X1");
        extra.setActiveUserId("X1");
        extra.setBranchId("X1");
        extra.setUserProductInfo("X1");
        extra.setInstallId(2);
        extra.setMacAddress("X1");
        extra.setIpAddress("X1");
        extra.setLegFlags(0, Aster::OffsetFlag::Open, Aster::HedgeFlag::Speculation);
        extra.setLegFlags(1, Aster::OffsetFlag::Close, Aster::HedgeFlag::Hedge);
        if (!extra.isValid() ||
            extra.exchangeInstrumentCode() != "X1" ||
            extra.clientId() != "X1" ||
            extra.businessUnit() != "X1" ||
            extra.participantId() != "X1" ||
            extra.clearingParticipantId() != "X1" ||
            extra.traderId() != "X1" ||
            extra.currency() != "X1" ||
            extra.relativeOrderSysId() != "X1" ||
            extra.zceTotalTradedVolume() != 2 ||
            extra.activeTraderId() != "X1" ||
            extra.activeUserId() != "X1" ||
            extra.branchId() != "X1" ||
            extra.userProductInfo() != "X1" ||
            extra.installId() != 2 ||
            extra.macAddress() != "X1" ||
            extra.ipAddress() != "X1" ||
            extra.offsetFlag() != Aster::OffsetFlag::Open ||
            extra.hedgeFlag() != Aster::HedgeFlag::Speculation ||
            extra.legOffsetFlag(1) != Aster::OffsetFlag::Close ||
            extra.legHedgeFlag(1) != Aster::HedgeFlag::Hedge)
        {
            std::cerr << "AsterOrder 扩展资料读取或校验失败\n";
            return 1;
        }
        extra.setLegFlags(1, Aster::OffsetFlag::Open, Aster::HedgeFlag::Unknown);
        if (extra.isValid())
        {
            std::cerr << "AsterOrder 未拒绝无效扩展资料\n";
            return 1;
        }
        extra.clear();
        try
        {
            extra.setLegFlags(5, Aster::OffsetFlag::Open, Aster::HedgeFlag::Hedge);
            std::cerr << "未拒绝第六腿\n";
            return 1;
        }
        catch (const std::out_of_range&)
        {
            // 越界不能写入任何一腿。
        }
        if (!extra.isEmpty())
        {
            std::cerr << "AsterOrder 重置后仍有扩展字段\n";
            return 1;
        }
    }
    if (order.isEmpty() || !order.isValid() ||
        order.brokerId() != "B1" ||
        order.investorId() != "I1" ||
        order.userId() != "U1" ||
        order.accountId() != "001" ||
        order.investUnitId() != "unit" ||
        order.exchangeCode() != "CZCE" ||
        order.instrumentCode() != "MA2705" ||
        order.nativeInstrumentCode() != "MA705" ||
        order.orderRef() != "000001" ||
        order.orderLocalId() != "L1" ||
        order.orderSysId() != " 0123" ||
        order.frontId() != 1 ||
        order.sessionId() != 2 ||
        order.requestId() != 3 ||
        order.direction() != Aster::Direction::Buy ||
        order.offsetFlag() != Aster::OffsetFlag::Open ||
        order.hedgeFlag() != Aster::HedgeFlag::Speculation ||
        order.priceType() != Aster::OrderPriceType::LimitPrice ||
        order.limitPrice() != 2500.0 ||
        order.timeCondition() != Aster::TimeCondition::GFD ||
        order.gtdDate() != date ||
        order.volumeCondition() != Aster::VolumeCondition::Any ||
        order.minVolume() != 1 ||
        order.contingentCondition() != Aster::ContingentCondition::Immediately ||
        order.stopPrice() != 2400.0 ||
        order.forceCloseReason() != Aster::ForceCloseReason::NotForceClose ||
        order.isAutoSuspend() != true ||
        order.isUserForceClose() != true ||
        order.isSwapOrder() != true ||
        order.originalVolume() != 10 ||
        order.tradedVolume() != 3 ||
        order.remainingVolume() != 7 ||
        order.status() != AsterOrder::Status::PartTradedQueueing ||
        order.submitStatus() != AsterOrder::SubmitStatus::Accepted ||
        order.source() != AsterOrder::Source::Participant ||
        order.type() != AsterOrder::Type::Normal ||
        order.sequence() != 42 ||
        order.brokerOrderSequence() != 43 ||
        order.settlementId() != 44 ||
        order.sessionRequestSequence() != 45 ||
        order.notifySequence() != 46 ||
        order.statusMessage() != "部分成交" ||
        order.memo() != "test" ||
        order.tradingDate() != date ||
        order.insertTime() != time ||
        order.activeTime() != time.addSecs(1) ||
        order.suspendTime() != time.addSecs(2) ||
        order.updateTime() != time.addSecs(3) ||
        order.cancelTime() != time.addSecs(4))
    {
        std::cerr << "委托属性读写错误\n";
        return 1;
    }
    const AsterOrder partial = order;
    if (!order.isBuy() || order.isSell() || !order.isOpen() || order.isClose() ||
        !order.isLimitPrice() || order.isMarketPrice() || !order.isPartiallyTraded() ||
        order.isAllTraded() || !order.isActive() || order.isCompleted() || !order.isCancelable())
    {
        std::cerr << "部分成交排队状态错误\n";
        return 1;
    }
    order.setSubmitStatus(AsterOrder::SubmitStatus::CancelSubmitted);
    if (!order.isActive() || order.isCancelable())
    {
        std::cerr << "撤单处理中不应再次撤单\n";
        return 1;
    }
    order.setSubmitStatus(AsterOrder::SubmitStatus::CancelRejected);
    if (order.isRejected() || !order.isActive() || !order.isCancelable() || order.isCompleted())
    {
        std::cerr << "撤单拒绝不应视为报单拒绝\n";
        return 1;
    }
    order.setStatus(AsterOrder::Status::PartTradedNotQueueing);
    order.setRemainingVolume(0);
    if (!order.isCompleted() || order.isActive() || !order.isPartiallyTraded() ||
        order.isCancelable() || order.remainingVolume() != 0 || !order.isValid())
    {
        std::cerr << "部分成交不再排队时应保留回报剩余量\n";
        return 1;
    }
    order.setStatus(AsterOrder::Status::Canceled);
    if (!order.isCanceled() || !order.isCompleted() || order.isActive() || order.isCancelable())
    {
        std::cerr << "撤销状态错误\n";
        return 1;
    }
    order.setStatus(AsterOrder::Status::AllTraded);
    order.setTradedVolume(10);
    if (!order.isValid() || !order.isAllTraded() || !order.isCompleted() || order.isPartiallyTraded())
    {
        std::cerr << "全部成交状态错误\n";
        return 1;
    }
    order = partial;
    order.setTradedVolume(0);
    order.setRemainingVolume(10);
    order.setStatus(AsterOrder::Status::NoTradeQueueing);
    order.setOrderSysId("");
    if (!order.isActive() || !order.isCancelable() || !order.isValid())
    {
        std::cerr << "前置会话和报单引用未能定位委托\n";
        return 1;
    }
    order.setOrderRef("");
    if (order.isCancelable())
    {
        std::cerr << "缺少撤单定位信息\n";
        return 1;
    }
    order.setOrderRef("000002");
    order.setStatus(AsterOrder::Status::Unknown);
    order.setSubmitStatus(AsterOrder::SubmitStatus::InsertSubmitted);
    if (!order.isValid() || order.isCompleted() || order.isCancelable())
    {
        std::cerr << "等待报单回报状态错误\n";
        return 1;
    }
    order.setStatus(AsterOrder::Status::Canceled);
    order.setSubmitStatus(AsterOrder::SubmitStatus::InsertRejected);
    if (!order.isRejected() || !order.isCompleted() || order.isCanceled() || order.isActive())
    {
        std::cerr << "报单拒绝应优先于撤销状态\n";
        return 1;
    }
    order = partial;
    order.setDirection(Aster::Direction::Sell);
    order.setOffsetFlag(Aster::OffsetFlag::CloseToday);
    order.setPriceType(Aster::OrderPriceType::AnyPrice);
    order.setLimitPrice(std::numeric_limits<double>::quiet_NaN());
    if (!order.isValid() || !order.isMarketPrice() || !order.isSell() || !order.isClose() ||
        !order.isCloseToday() || order.isCloseYesterday())
    {
        std::cerr << "市价或平今判断错误\n";
        return 1;
    }
    order.setOffsetFlag(Aster::OffsetFlag::CloseYesterday);
    if (!order.isClose() || !order.isCloseYesterday() || order.isCloseToday())
    {
        std::cerr << "平昨判断错误\n";
        return 1;
    }
    order = partial;
    order.setOriginalVolume(0);
    if (order.isValid() || order.isCancelable())
    {
        std::cerr << "异常字段 OriginalVolume 未被识别\n";
        return 1;
    }
    order = partial;
    order.setTradedVolume(11);
    if (order.isValid() || order.isCancelable())
    {
        std::cerr << "异常字段 TradedVolume 未被识别\n";
        return 1;
    }
    order = partial;
    order.setRemainingVolume(8);
    if (order.isValid() || order.isCancelable())
    {
        std::cerr << "异常字段 RemainingVolume 未被识别\n";
        return 1;
    }
    order = partial;
    order.setLimitPrice(0.0);
    if (order.isValid() || order.isCancelable())
    {
        std::cerr << "异常字段 LimitPrice 未被识别\n";
        return 1;
    }
    order = partial;
    order.setDirection(static_cast<Aster::Direction>(255));
    if (order.isValid() || order.isCancelable())
    {
        std::cerr << "异常字段 Direction 未被识别\n";
        return 1;
    }
    order = partial;
    order.setNativeInstrumentCode("");
    if (!order.isValid())
    {
        std::cerr << "原生合约编码缺省时应允许使用标准编码\n";
        return 1;
    }
    order.setNativeInstrumentCode("MA 705");
    if (order.isValid())
    {
        std::cerr << "未识别含空格的原生合约编码\n";
        return 1;
    }
    order.setNativeInstrumentCode("MA705");
    order.setBrokerOrderSequence(-1);
    if (order.isValid())
    {
        std::cerr << "未识别负数经纪公司报单序号\n";
        return 1;
    }
    order.setBrokerOrderSequence(43);
    order.setSettlementId(-1);
    if (order.isValid())
    {
        std::cerr << "未识别负数结算编号\n";
        return 1;
    }
    order.setSettlementId(44);
    order.setSessionRequestSequence(-1);
    if (order.isValid())
    {
        std::cerr << "未识别负数会话请求序号\n";
        return 1;
    }
    order.setSessionRequestSequence(45);
    order.setNotifySequence(-1);
    if (order.isValid())
    {
        std::cerr << "未识别负数通知序号\n";
        return 1;
    }
    order.setNotifySequence(46);
    order.setInstrumentCode("MA 2705");
    if (order.isValid() || order.isCancelable())
    {
        std::cerr << "异常字段 InstrumentCode 未被识别\n";
        return 1;
    }
    order = partial;
    order.setMinVolume(-1);
    if (order.isValid() || order.isCancelable())
    {
        std::cerr << "异常字段 MinVolume 未被识别\n";
        return 1;
    }
    order = partial;
    order.setStatus(AsterOrder::Status::AllTraded);
    if (order.isValid() || order.isCancelable())
    {
        std::cerr << "异常字段 Status 未被识别\n";
        return 1;
    }
    order = partial;
    order.setTimeCondition(Aster::TimeCondition::GTD);
    order.setGtdDate(AsterDate());
    if (order.isValid())
    {
        std::cerr << "指定日期委托缺少日期\n";
        return 1;
    }
    order = partial;
    order.setFrontId(0);
    order.setSessionId(0);
    order.setOrderRef("");
    order.setSubmitStatus(AsterOrder::SubmitStatus::ModifySubmitted);
    if (order.isCancelable() || !order.isActive())
    {
        std::cerr << "改单处理中不能重复提交撤单\n";
        return 1;
    }
    order.setSubmitStatus(AsterOrder::SubmitStatus::ModifyRejected);
    if (!order.isCancelable() || order.isRejected() || order.orderSysId() != " 0123")
    {
        std::cerr << "改单被拒后未能通过交易所编号定位委托\n";
        return 1;
    }
    order.setVolumeCondition(Aster::VolumeCondition::Minimum);
    order.setMinVolume(0);
    if (order.isValid())
    {
        std::cerr << "最小成交量条件需要正数手数\n";
        return 1;
    }
    order.setMinVolume(2);
    order.setTradedVolume(0);
    order.setRemainingVolume(10);
    order.setSubmitStatus(AsterOrder::SubmitStatus::Accepted);
    order.setStatus(AsterOrder::Status::NotTouched);
    order.setType(AsterOrder::Type::ConditionalOrder);
    order.setContingentCondition(Aster::ContingentCondition::LastPriceGreaterEqualStopPrice);
    order.setStopPrice(std::numeric_limits<double>::quiet_NaN());
    if (order.isValid())
    {
        std::cerr << "触发价格缺失未被识别\n";
        return 1;
    }
    order.setStopPrice(2499.0);
    if (!order.isValid() || !order.isActive() || order.isCompleted())
    {
        std::cerr << "未触发条件单状态错误\n";
        return 1;
    }
    order.setStatus(AsterOrder::Status::Touched);
    if (!order.isActive() || order.isCompleted())
    {
        std::cerr << "已触发不应直接视为终态\n";
        return 1;
    }
    order.setStatus(AsterOrder::Status::NoTradeNotQueueing);
    if (!order.isCompleted() || order.isActive() || order.isCancelable())
    {
        std::cerr << "未成交不再排队状态错误\n";
        return 1;
    }
    order = partial;
    order.setStatus(static_cast<AsterOrder::Status>(-1));
    if (order.isValid())
    {
        std::cerr << "未拒绝负值枚举 AsterOrder::Status\n";
        return 1;
    }
    order = partial;
    order.clear();
    if (!order.isEmpty() || order.isValid() || !partial.isValid() || !order.orderRef().empty())
    {
        std::cerr << "委托清空或副本独立性错误\n";
        return 1;
    }

    order.setNativeInstrumentCode("MA705");
    if (order.isEmpty() || order.isValid())
    {
        std::cerr << "仅设置 nativeInstrumentCode 时应非空且不完整\n";
        return 1;
    }
    order.clear();
    order.setBrokerOrderSequence(1);
    if (order.isEmpty() || order.isValid())
    {
        std::cerr << "仅设置 brokerOrderSequence 时应非空且不完整\n";
        return 1;
    }
    order.clear();
    order.setSettlementId(1);
    if (order.isEmpty() || order.isValid())
    {
        std::cerr << "仅设置 settlementId 时应非空且不完整\n";
        return 1;
    }
    order.clear();
    order.setSessionRequestSequence(1);
    if (order.isEmpty() || order.isValid())
    {
        std::cerr << "仅设置 sessionRequestSequence 时应非空且不完整\n";
        return 1;
    }
    order.clear();
    order.setNotifySequence(1);
    if (order.isEmpty() || order.isValid())
    {
        std::cerr << "仅设置 notifySequence 时应非空且不完整\n";
        return 1;
    }
    order.clear();
    if (!order.isEmpty())
    {
        std::cerr << "清空后仍有回报字段残留\n";
        return 1;
    }
    return 0;
}
