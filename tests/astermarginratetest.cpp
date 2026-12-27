#include <iostream>
#include <limits>

#include "astermarginrate.h"

/**
 * @brief 检查字段往返、业务边界、异常输入及副本独立性。
 *
 * @return 通过返回零，失败时输出具体场景并返回一。
 */
int main()
{
    AsterMarginRate item;
    if (!item.isEmpty() || item.isValid())
    {
        std::cerr << "初始状态错误\n";
        return 1;
    }
    item.setBrokerId("B1");
    item.setInvestorId("I1");
    item.setInvestUnitId("unit");
    item.setExchangeCode("CZCE");
    item.setInstrumentCode("MA2705");
    item.setInvestorRange(Aster::InvestorRange::Single);
    item.setHedgeFlag(Aster::HedgeFlag::Speculation);
    item.setLongMarginRatioByMoney(0.12);
    item.setLongMarginRatioByVolume(5.0);
    item.setShortMarginRatioByMoney(0.13);
    item.setShortMarginRatioByVolume(6.0);
    item.setRelative(true);
    {
        AsterMarginRate extra = item;
        extra.setInstrumentCode("");
        extra.setNativeInstrumentCode("X1");
        if (!extra.isValid() ||
            extra.nativeInstrumentCode() != "X1")
        {
            std::cerr << "AsterMarginRate 扩展资料读取或校验失败\n";
            return 1;
        }
        extra.setNativeInstrumentCode(" ");
        if (extra.isValid())
        {
            std::cerr << "AsterMarginRate 未拒绝无效扩展资料\n";
            return 1;
        }
        extra.clear();
        if (!extra.isEmpty())
        {
            std::cerr << "AsterMarginRate 重置后仍有扩展字段\n";
            return 1;
        }
    }
    if (!item.isValid() || item.isEmpty() ||
        item.brokerId() != "B1" ||
        item.investorId() != "I1" ||
        item.investUnitId() != "unit" ||
        item.exchangeCode() != "CZCE" ||
        item.instrumentCode() != "MA2705" ||
        item.investorRange() != Aster::InvestorRange::Single ||
        item.hedgeFlag() != Aster::HedgeFlag::Speculation ||
        item.longMarginRatioByMoney() != 0.12 ||
        item.longMarginRatioByVolume() != 5.0 ||
        item.shortMarginRatioByMoney() != 0.13 ||
        item.shortMarginRatioByVolume() != 6.0 ||
        item.isRelative() != true)
    {
        std::cerr << "字段读写错误\n";
        return 1;
    }
    const AsterMarginRate original = item;
    item.setLongMarginRatioByMoney(-0.02);
    if (!item.isValid() || !item.isRelative())
    {
        std::cerr << "相对费率应保留调整方向\n";
        return 1;
    }
    item.setRelative(false);
    if (item.isValid())
    {
        std::cerr << "绝对保证金率不能为负\n";
        return 1;
    }
    item = original;
    item.setInvestorId("");
    if (item.isValid())
    {
        std::cerr << "单一投资者范围缺少编号\n";
        return 1;
    }
    item.setInvestorRange(Aster::InvestorRange::All);
    if (!item.isValid())
    {
        std::cerr << "全部投资者范围允许省略投资者编号\n";
        return 1;
    }
    item = original;
    item.setBrokerId("  ");
    if (item.isValid())
    {
        std::cerr << "异常字段 BrokerId 未识别\n";
        return 1;
    }
    item = original;
    item.setHedgeFlag(Aster::HedgeFlag::Unknown);
    if (item.isValid())
    {
        std::cerr << "异常字段 HedgeFlag 未识别\n";
        return 1;
    }
    item = original;
    item.setShortMarginRatioByMoney(std::numeric_limits<double>::infinity());
    if (item.isValid())
    {
        std::cerr << "异常字段 ShortMarginRatioByMoney 未识别\n";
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
