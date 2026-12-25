#include <iostream>
#include <vector>

#include "astertradingbook.h"

/**
 * @brief 验证账簿身份隔离、回报关联、持仓快照和费率查询。
 *
 * @return 全部通过返回零，失败时输出场景并返回一。
 */
int main()
{
    const AsterDate date(2027, 1, 5);
    const AsterDateTime time(date, AsterTime(9, 0), AsterTimeZone(AsterTimeZone::UTC));
    AsterInvestor investor;
    investor.setBrokerId("B1");
    investor.setInvestorId("I1");
    investor.setInvestorGroupId("G1");
    AsterInstrument instrument;
    instrument.setProductCode("MA");
    instrument.setDelivery(2027, 5);
    AsterTradingBook book;
    AsterAccount account;
    account.setBrokerId("B1");
    account.setAccountId("000001");
    account.setCurrency("CNY");
    account.setBusinessType(Aster::BusinessType::Futures);
    account.setPreviousBalance(7.5);
    account.setBalance(100000.0);
    account.setAvailable(75000.0);
    account.setReserveBalance(13.5);
    account.setFundMortgageAvailable(35.5);
    account.setTradingDate(AsterDate(2027, 1, 5));
    if (book.isValid() || !book.isEmpty() || book.updateAccount(account) ||
        !book.setInvestor(investor) || !book.setTradingDate(date) || !book.isValid() ||
        !book.updateAccount(account) || book.setTradingDate(date.addDays(1)))
    {
        std::cerr << "账簿初始化或交易日隔离失败\n";
        return 1;
    }
    account.setCurrency("USD");
    if (!book.updateAccount(account) || book.accountCount() != 2 ||
        book.account(account.accountId()).isValid() || book.accounts(account.accountId()).size() != 2 ||
        book.accounts({"000001", "missing", "000001"}).size() != 2 || !book.accounts({}).empty() ||
        !book.account(account.accountId(), "USD", account.businessType()).isValid() ||
        !book.removeAccount(account) || book.containsAccount(account))
    {
        std::cerr << "多币种账户定位失败\n";
        return 1;
    }

    AsterOrder order;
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
    AsterOrder first = order;
    first.setOrderSysId("");
    if (!book.updateOrder(first) || !book.updateOrder(order) || book.orderCount() != 1 ||
        book.order(1, 2, "000001").orderSysId() != " 0123" || !book.hasActiveOrders(instrument) ||
        book.activeOrders("MA2705").size() != 1 || !book.containsOrder(first))
    {
        std::cerr << "委托回报合并失败\n";
        return 1;
    }
    AsterTrade trade;
    trade.setBrokerId("B1");
    trade.setInvestorId("I1");
    trade.setUserId("user");
    trade.setInvestUnitId("unit");
    trade.setExchangeCode("CZCE");
    trade.setInstrumentCode("MA2705");
    trade.setTradeId("000001");
    trade.setOrderRef("000001");
    trade.setOrderSysId(" 0123");
    trade.setOrderLocalId("L1");
    trade.setBrokerOrderSequence(123);
    trade.setSequence(456);
    trade.setSettlementId(1);
    trade.setDirection(Aster::Direction::Buy);
    trade.setOffsetFlag(Aster::OffsetFlag::Open);
    trade.setHedgeFlag(Aster::HedgeFlag::Speculation);
    trade.setPrice(2500.5);
    trade.setVolume(3);
    trade.setType(Aster::TradeType::Common);
    trade.setPriceSource(AsterTrade::PriceSource::LastPrice);
    trade.setSource(AsterTrade::Source::Normal);
    trade.setTradingRole(AsterTrade::TradingRole::Broker);
    trade.setTradingDate(date);
    trade.setTradeTime(time);
    if (!book.addTrade(trade) || book.addTrade(trade) || book.tradeCount() != 1 ||
        book.trades(first).size() != 1 || book.order(trade).sessionId() != 2 ||
        !book.trade("CZCE", trade.tradeId()).isValid() || book.trades(instrument).size() != 1)
    {
        std::cerr << "成交去重或双向关联失败\n";
        return 1;
    }
    AsterOrder conflict = order;
    conflict.setOrderSysId("S2");
    if (book.updateOrder(conflict) || book.containsOrder(conflict) || book.tradeCount(conflict) != 0 ||
        book.orderCount() != 1 || book.order("000001").orderSysId() != order.orderSysId())
    {
        std::cerr << "冲突的报单标识污染了已有委托或成交关联\n";
        return 1;
    }
    AsterOrder other = order;
    other.setSessionId(3);
    other.setOrderSysId("S2");
    other.setOrderLocalId("L2");
    if (!book.updateOrder(other) || book.order("000001").isValid() ||
        book.tradeCount(other) != 0 || book.tradeCount(order) != 1 || book.orderCount() != 2)
    {
        std::cerr << "不同会话的相同引用被混淆\n";
        return 1;
    }
    AsterTrade ambiguous = trade;
    ambiguous.setOrderLocalId("");
    ambiguous.setOrderSysId("");
    if (book.order(ambiguous).isValid())
    {
        std::cerr << "错误关联了有歧义的成交\n";
        return 1;
    }
    other.setStatus(AsterOrder::Status::Canceled);
    if (!book.updateOrder(other) || book.activeOrderCount() != 1 ||
        !book.orderBySysId("CZCE", "S2").isCanceled())
    {
        std::cerr << "撤单后活动委托数量错误\n";
        return 1;
    }

    AsterPosition position;
    position.setBrokerId("B1");
    position.setInvestorId("I1");
    position.setExchangeCode("CZCE");
    position.setInstrumentCode("MA2705");
    position.setInvestUnitId("unit");
    position.setDirection(Aster::PositionDirection::Long);
    position.setHedgeFlag(Aster::HedgeFlag::Speculation);
    position.setPositionDate(AsterPosition::DateType::Today);
    position.setVolume(10);
    position.setYesterdayVolume(8);
    position.setTodayVolume(5);
    position.setOpenVolume(5);
    position.setCloseVolume(3);
    position.setLongFrozen(2);
    position.setShortFrozen(3);
    position.setLongFrozenAmount(120.0);
    position.setShortFrozenAmount(130.0);
    position.setFrozenMargin(40.0);
    position.setFrozenCash(50.0);
    position.setFrozenCommission(1.5);
    position.setOpenAmount(125000.0);
    position.setCloseAmount(75000.0);
    position.setOpenCost(250000.0);
    position.setPositionCost(251000.0);
    position.setPositionCostOffset(-1000.0);
    position.setPreviousMargin(8000.0);
    position.setMargin(10000.0);
    position.setExchangeMargin(9000.0);
    position.setMarginRateByMoney(0.04);
    position.setMarginRateByVolume(0.0);
    position.setCashIn(-2.0);
    position.setCommission(16.0);
    position.setCloseProfit(-500.0);
    position.setPositionProfit(300.0);
    position.setCloseProfitByDate(-510.0);
    position.setCloseProfitByTrade(-490.0);
    position.setPreviousSettlementPrice(2500.0);
    position.setSettlementPrice(2510.0);
    position.setTradingDate(AsterDate(2027, 1, 5));
    position.setSettlementId(1);
    AsterPosition history = position;
    history.setPositionDate(AsterPosition::DateType::History);
    AsterPosition shortPosition = position;
    shortPosition.setDirection(Aster::PositionDirection::Short);
    if (!book.setPositions(std::vector<AsterPosition>{position, history, shortPosition}) || book.positionCount() != 3 ||
        book.positions(instrument).size() != 3 || book.longVolume("MA2705") != 20 ||
        book.shortVolume("MA2705") != 10 || book.netVolume("MA2705") != 10 ||
        book.availableLongVolume("MA2705") != 2 * position.availableVolume() ||
        book.availableShortVolume("MA2705") != shortPosition.availableVolume() ||
        !book.hasPosition(instrument) || !book.hasShortPosition("MA2705"))
    {
        std::cerr << "多空与今昨仓汇总错误\n";
        return 1;
    }
    AsterPosition invalid = position;
    invalid.setInvestorId("I2");
    if (book.setPositions(std::vector<AsterPosition>{history, invalid}) ||
        book.setPositions(std::vector<AsterPosition>{position, position}) ||
        book.positionCount() != 3 || !book.position(history).isValid())
    {
        std::cerr << "错误快照破坏了原持仓\n";
        return 1;
    }
    AsterPositionDetail detail;
    detail.setBrokerId("B1");
    detail.setInvestorId("I1");
    detail.setExchangeCode("CZCE");
    detail.setInstrumentCode("MA2705");
    detail.setInvestUnitId("unit");
    detail.setCombinationInstrumentCode("SPD MA705&MA709");
    detail.setTradeId(" 000001");
    detail.setDirection(Aster::Direction::Buy);
    detail.setHedgeFlag(Aster::HedgeFlag::Speculation);
    detail.setTradeType(Aster::TradeType::CombinationDerived);
    detail.setSpecialPositionType(AsterPositionDetail::SpecialType::Common);
    detail.setOpenDate(AsterDate(2027, 1, 4));
    detail.setOpenPrice(2500.0);
    detail.setVolume(10);
    detail.setCloseVolume(3);
    detail.setCloseAmount(75000.0);
    detail.setTimeFirstVolume(7);
    detail.setCloseProfitByDate(-25.0);
    detail.setCloseProfitByTrade(15.0);
    detail.setPositionProfitByDate(10.0);
    detail.setPositionProfitByTrade(20.0);
    detail.setMargin(25000.0);
    detail.setExchangeMargin(20000.0);
    detail.setMarginRateByMoney(0.1);
    detail.setMarginRateByVolume(0.0);
    detail.setPreviousSettlementPrice(2490.0);
    detail.setSettlementPrice(2510.0);
    detail.setTradingDate(AsterDate(2027, 1, 5));
    detail.setSettlementId(1);
    if (!book.setPositionDetails(std::vector<AsterPositionDetail>{detail}) || !book.updatePositionDetail(detail) ||
        book.positionDetails(history).size() != 1 || !book.positionDetails(position).empty() ||
        book.positionDetailCount() != 1 ||
        !book.setPositionDetails(std::vector<AsterPositionDetail>{}) ||
        !book.setPositions(std::vector<AsterPosition>{}) ||
        book.positionDetailCount() != 0 || book.hasPosition())
    {
        std::cerr << "持仓明细归属或空快照清理失败\n";
        return 1;
    }

    AsterMarginRate margin;
    margin.setBrokerId("B1");
    margin.setInvestorId("I1");
    margin.setInvestUnitId("unit");
    margin.setExchangeCode("CZCE");
    margin.setInstrumentCode("MA2705");
    margin.setInvestorRange(Aster::InvestorRange::Single);
    margin.setHedgeFlag(Aster::HedgeFlag::Speculation);
    margin.setLongMarginRatioByMoney(0.12);
    margin.setLongMarginRatioByVolume(5.0);
    margin.setShortMarginRatioByMoney(0.13);
    margin.setShortMarginRatioByVolume(6.0);
    margin.setRelative(true);
    AsterCommissionRate commission;
    commission.setBrokerId("B1");
    commission.setInvestorId("I1");
    commission.setInvestUnitId("unit");
    commission.setExchangeCode("CZCE");
    commission.setInstrumentCode("MA2705");
    commission.setInvestorRange(Aster::InvestorRange::Single);
    commission.setBusinessType(Aster::BusinessType::Futures);
    commission.setOpenRatioByMoney(0.01);
    commission.setOpenRatioByVolume(1.0);
    commission.setCloseRatioByMoney(0.02);
    commission.setCloseRatioByVolume(2.0);
    commission.setCloseTodayRatioByMoney(0.03);
    commission.setCloseTodayRatioByVolume(3.0);
    if (!book.updateMarginRate(margin) || !book.updateCommissionRate(commission) ||
        !book.marginRate(instrument, margin.hedgeFlag()).isValid() ||
        !book.commissionRate(instrument, commission.businessType()).isValid())
    {
        std::cerr << "费率写入或合约查询失败\n";
        return 1;
    }
    margin.setInvestorRange(Aster::InvestorRange::Group);
    margin.setInvestorId("G2");
    if (book.updateMarginRate(margin))
    {
        std::cerr << "错误接受其他投资者组费率\n";
        return 1;
    }
    margin.setInvestorId("G1");
    if (!book.updateMarginRate(margin) || book.marginRates(instrument).size() != 2 ||
        book.marginRate(instrument, margin.hedgeFlag()).isValid() || !book.removeMarginRate(margin))
    {
        std::cerr << "未识别费率歧义\n";
        return 1;
    }
    AsterTradingBook batch = book;
    AsterOrder later = order;
    later.setInstrumentCode("MA2709");
    later.setOrderRef("000003");
    later.setOrderLocalId("L3");
    later.setOrderSysId("S3");
    AsterTrade fill = trade;
    fill.setInstrumentCode("MA2709");
    fill.setTradeId("T3");
    fill.setOrderRef("000003");
    fill.setOrderSysId("S3");
    const std::vector<std::string> codes{"MA2709", "unknown", "MA2705", "MA2709"};
    if (!batch.updateOrder(later) || !batch.addTrade(fill) ||
        !batch.setPositions(std::vector<AsterPosition>{history, position, shortPosition}) || !batch.updatePositionDetail(detail))
    {
        std::cerr << "批量查询数据构造失败\n";
        return 1;
    }
    const std::vector<AsterOrder> selected = batch.orders(codes);
    const std::vector<AsterTrade> fills = batch.trades({"MA2709", "MA2705"});
    if (selected.size() != 3 || selected[0].orderSysId() != "S3" ||
        selected[1].orderSysId() != order.orderSysId() || !selected[2].isCanceled() ||
        batch.activeOrders(codes).size() != 2 || batch.activeOrders({"MA2705"}).size() != 1 ||
        fills.size() != 2 || fills.front().tradeId() != "T3" || batch.positions(codes).size() != 3 ||
        batch.longPositions(codes).size() != 2 || batch.shortPositions(codes).size() != 1 ||
        batch.positionDetails(codes).size() != 1 || batch.marginRates(codes).size() != 1 ||
        batch.commissionRates(codes).size() != 1 || !batch.orders({}).empty() || !batch.trades({}).empty() ||
        !batch.positions({}).empty() || !batch.positionDetails({}).empty() || !batch.marginRates({}).empty() ||
        !batch.commissionRates({}).empty() || batch.orders("MA2705").size() != 2)
    {
        std::cerr << "账簿批量查询顺序、去重或同合约多条记录错误\n";
        return 1;
    }
    batch.clear();
    if (!selected.front().isValid() || !fills.front().isValid())
    {
        std::cerr << "批量快照在账簿清空后失效\n";
        return 1;
    }
    investor.setInvestorId("I2");
    trade.setTradingDate(date.addDays(1));
    trade.setTradeId("T2");
    if (book.setInvestor(investor) || book.addTrade(trade))
    {
        std::cerr << "跨投资者或跨交易日写入未被拒绝\n";
        return 1;
    }
    const std::vector<AsterOrder> snapshot = book.orders();
    book.clear();
    if (!book.isEmpty() || book.isValid() || snapshot.size() != 2)
    {
        std::cerr << "清空账簿或快照生命周期错误\n";
        return 1;
    }
    return 0;
}
