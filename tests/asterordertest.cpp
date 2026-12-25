#include <cmath>
#include <iostream>
#include <limits>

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
    order.setStatusMessage("部分成交");
    order.setMemo("test");
    order.setTradingDate(date);
    order.setInsertTime(time);
    order.setActiveTime(time.addSecs(1));
    order.setSuspendTime(time.addSecs(2));
    order.setUpdateTime(time.addSecs(3));
    order.setCancelTime(time.addSecs(4));
    if (order.isEmpty() || !order.isValid() ||
        order.brokerId() != "B1" ||
        order.investorId() != "I1" ||
        order.userId() != "U1" ||
        order.accountId() != "001" ||
        order.investUnitId() != "unit" ||
        order.exchangeCode() != "CZCE" ||
        order.instrumentCode() != "MA2705" ||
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
    return 0;
}
