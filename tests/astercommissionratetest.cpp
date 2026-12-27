#include <iostream>
#include <limits>

#include "astercommissionrate.h"

/**
 * @brief 检查字段往返、业务边界、异常输入及副本独立性。
 *
 * @return 通过返回零，失败时输出具体场景并返回一。
 */
int main()
{
    AsterCommissionRate item;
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
    item.setBusinessType(Aster::BusinessType::Futures);
    item.setOpenRatioByMoney(0.01);
    item.setOpenRatioByVolume(1.0);
    item.setCloseRatioByMoney(0.02);
    item.setCloseRatioByVolume(2.0);
    item.setCloseTodayRatioByMoney(0.03);
    item.setCloseTodayRatioByVolume(3.0);
    {
        AsterCommissionRate extra = item;
        extra.setInstrumentCode("");
        extra.setNativeInstrumentCode("X1");
        extra.setStrikeRatioByMoney(0.5);
        extra.setStrikeRatioByVolume(0.5);
        if (!extra.isValid() ||
            extra.nativeInstrumentCode() != "X1" ||
            extra.strikeRatioByMoney() != 0.5 ||
            extra.strikeRatioByVolume() != 0.5)
        {
            std::cerr << "AsterCommissionRate 扩展资料读取或校验失败\n";
            return 1;
        }
        extra.setStrikeRatioByVolume(-1.0);
        if (extra.isValid())
        {
            std::cerr << "AsterCommissionRate 未拒绝无效扩展资料\n";
            return 1;
        }
        extra.clear();
        if (!extra.isEmpty())
        {
            std::cerr << "AsterCommissionRate 重置后仍有扩展字段\n";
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
        item.businessType() != Aster::BusinessType::Futures ||
        item.openRatioByMoney() != 0.01 ||
        item.openRatioByVolume() != 1.0 ||
        item.closeRatioByMoney() != 0.02 ||
        item.closeRatioByVolume() != 2.0 ||
        item.closeTodayRatioByMoney() != 0.03 ||
        item.closeTodayRatioByVolume() != 3.0)
    {
        std::cerr << "字段读写错误\n";
        return 1;
    }
    const AsterCommissionRate original = item;
    item.setCloseTodayRatioByMoney(0.0);
    item.setCloseTodayRatioByVolume(0.0);
    if (!item.isValid() || item.closeRatioByVolume() != 2.0)
    {
        std::cerr << "平今零费率与普通平仓费率未独立保存\n";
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
    item.setBusinessType(Aster::BusinessType::Unknown);
    if (item.isValid())
    {
        std::cerr << "异常字段 BusinessType 未识别\n";
        return 1;
    }
    item = original;
    item.setOpenRatioByMoney(-0.1);
    if (item.isValid())
    {
        std::cerr << "异常字段 OpenRatioByMoney 未识别\n";
        return 1;
    }
    item = original;
    item.setCloseRatioByVolume(std::numeric_limits<double>::quiet_NaN());
    if (item.isValid())
    {
        std::cerr << "异常字段 CloseRatioByVolume 未识别\n";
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
