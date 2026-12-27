#include <iostream>
#include <limits>
#include <stdexcept>

#include "asterorderrequest.h"

/**
 * @brief 检查字段往返、业务边界、异常输入及副本独立性。
 *
 * @return 通过返回零，失败时输出具体场景并返回一。
 */
int main()
{
    AsterOrderRequest item;
    if (!item.isEmpty() || item.isValid())
    {
        std::cerr << "初始状态错误\n";
        return 1;
    }
    item.setAccountId("001");
    item.setInvestUnitId("unit");
    item.setExchangeCode("CZCE");
    item.setNativeInstrumentCode("MA705");
    item.setOrderRef("000001");
    item.setCurrency("CNY");
    item.setClientId("C1");
    item.setBusinessUnit("unit");
    item.setDirection(Aster::Direction::Buy);
    item.setOffsetFlag(Aster::OffsetFlag::Open);
    item.setHedgeFlag(Aster::HedgeFlag::Speculation);
    item.setPriceType(Aster::OrderPriceType::LimitPrice);
    item.setLimitPrice(2500.0);
    item.setOriginalVolume(10);
    item.setTimeCondition(Aster::TimeCondition::GFD);
    item.setGtdDate(AsterDate(2027, 1, 5));
    item.setVolumeCondition(Aster::VolumeCondition::Any);
    item.setMinVolume(1);
    item.setContingentCondition(Aster::ContingentCondition::Immediately);
    item.setStopPrice(2400.0);
    item.setForceCloseReason(Aster::ForceCloseReason::NotForceClose);
    item.setAutoSuspend(true);
    item.setUserForceClose(true);
    item.setSwapOrder(true);
    item.setMemo("test");
    item.setMacAddress("00:00:00:00:00:00");
    item.setIpAddress("192.0.2.1");
    item.setSessionRequestSequence(5);
    {
        AsterOrderRequest extra = item;
        extra.setLegFlags(0, Aster::OffsetFlag::Open, Aster::HedgeFlag::Speculation);
        extra.setLegFlags(1, Aster::OffsetFlag::Close, Aster::HedgeFlag::Hedge);
        if (!extra.isValid() ||
            extra.offsetFlag() != Aster::OffsetFlag::Open ||
            extra.hedgeFlag() != Aster::HedgeFlag::Speculation ||
            extra.legOffsetFlag(1) != Aster::OffsetFlag::Close ||
            extra.legHedgeFlag(1) != Aster::HedgeFlag::Hedge)
        {
            std::cerr << "AsterOrderRequest 扩展资料读取或校验失败\n";
            return 1;
        }
        extra.setLegFlags(4, Aster::OffsetFlag::Open, Aster::HedgeFlag::Hedge);
        if (extra.isValid())
        {
            std::cerr << "AsterOrderRequest 未拒绝无效扩展资料\n";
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
            std::cerr << "AsterOrderRequest 重置后仍有扩展字段\n";
            return 1;
        }
    }
    if (!item.isValid() || item.isEmpty() ||
        item.accountId() != "001" ||
        item.investUnitId() != "unit" ||
        item.exchangeCode() != "CZCE" ||
        item.nativeInstrumentCode() != "MA705" ||
        item.orderRef() != "000001" ||
        item.currency() != "CNY" ||
        item.clientId() != "C1" ||
        item.businessUnit() != "unit" ||
        item.direction() != Aster::Direction::Buy ||
        item.offsetFlag() != Aster::OffsetFlag::Open ||
        item.hedgeFlag() != Aster::HedgeFlag::Speculation ||
        item.priceType() != Aster::OrderPriceType::LimitPrice ||
        item.limitPrice() != 2500.0 ||
        item.originalVolume() != 10 ||
        item.timeCondition() != Aster::TimeCondition::GFD ||
        item.gtdDate() != AsterDate(2027, 1, 5) ||
        item.volumeCondition() != Aster::VolumeCondition::Any ||
        item.minVolume() != 1 ||
        item.contingentCondition() != Aster::ContingentCondition::Immediately ||
        item.stopPrice() != 2400.0 ||
        item.forceCloseReason() != Aster::ForceCloseReason::NotForceClose ||
        item.isAutoSuspend() != true ||
        item.isUserForceClose() != true ||
        item.isSwapOrder() != true ||
        item.memo() != "test" ||
        item.macAddress() != "00:00:00:00:00:00" ||
        item.ipAddress() != "192.0.2.1" ||
        item.sessionRequestSequence() != 5)
    {
        std::cerr << "字段读写错误\n";
        return 1;
    }
    const AsterOrderRequest original = item;
    if (!item.isBuy() || item.isSell() || !item.isOpen() || item.isClose() ||
        !item.isLimitPrice() || item.isMarketPrice())
    {
        std::cerr << "买入开仓属性错误\n";
        return 1;
    }
    item.setLimitPrice(std::numeric_limits<double>::quiet_NaN());
    if (item.isValid())
    {
        std::cerr << "限价单缺失价格\n";
        return 1;
    }
    item.setPriceType(Aster::OrderPriceType::AnyPrice);
    item.setOffsetFlag(Aster::OffsetFlag::CloseToday);
    item.setDirection(Aster::Direction::Sell);
    if (!item.isValid() || !item.isMarketPrice() || !item.isCloseToday() || !item.isSell() ||
        !item.isClose() || item.isCloseYesterday())
    {
        std::cerr << "市价平今判断错误\n";
        return 1;
    }
    item.setTimeCondition(Aster::TimeCondition::GTD);
    item.setGtdDate(AsterDate());
    if (item.isValid())
    {
        std::cerr << "指定日期委托缺少日期\n";
        return 1;
    }
    item = original;
    item.setVolumeCondition(Aster::VolumeCondition::Minimum);
    item.setMinVolume(0);
    if (item.isValid())
    {
        std::cerr << "最小成交量校验错误\n";
        return 1;
    }
    item = original;
    item.setContingentCondition(Aster::ContingentCondition::Touch);
    item.setStopPrice(std::numeric_limits<double>::quiet_NaN());
    if (item.isValid())
    {
        std::cerr << "缺少触发价\n";
        return 1;
    }
    item = original;
    item.setNativeInstrumentCode("  ");
    if (item.isValid())
    {
        std::cerr << "异常字段 NativeInstrumentCode 未识别\n";
        return 1;
    }
    item = original;
    item.setOriginalVolume(0);
    if (item.isValid())
    {
        std::cerr << "异常字段 OriginalVolume 未识别\n";
        return 1;
    }
    item = original;
    item.setDirection(static_cast<Aster::Direction>(-1));
    if (item.isValid())
    {
        std::cerr << "异常字段 Direction 未识别\n";
        return 1;
    }
    item = original;
    item.setMinVolume(11);
    if (item.isValid())
    {
        std::cerr << "异常字段 MinVolume 未识别\n";
        return 1;
    }
    item.clear();
    if (!item.isEmpty() || item.isValid() || !original.isValid())
    {
        std::cerr << "清空或副本独立性错误\n";
        return 1;
    }
    return 0;
}
