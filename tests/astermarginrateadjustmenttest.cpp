#include <iostream>
#include <limits>

#include "astermarginrateadjustment.h"

/**
 * @brief 验证交易所保证金率调整的值语义和边界条件。
 *
 * @return 全部通过返回零，否则返回一。
 */
int main()
{
    AsterMarginRateAdjustment item;
    if (!item.isEmpty() ||
        item.isValid())
    {
        std::cerr << "默认记录状态错误\n";
        return 1;
    }
    item.setBrokerId("B");
    item.setNativeInstrumentCode("MA705");
    item.setHedgeFlag(Aster::HedgeFlag::Speculation);
    item.setLongMarginRatioByMoney(0.01);
    item.setLongMarginRatioByVolume(0.02);
    item.setShortMarginRatioByMoney(0.03);
    item.setShortMarginRatioByVolume(0.04);
    item.setExchangeLongMarginRatioByMoney(0.05);
    item.setExchangeLongMarginRatioByVolume(0.06);
    item.setExchangeShortMarginRatioByMoney(0.07);
    item.setExchangeShortMarginRatioByVolume(0.08);
    item.setIndependentLongMarginRatioByMoney(0.09);
    item.setIndependentLongMarginRatioByVolume(0.10);
    item.setIndependentShortMarginRatioByMoney(0.11);
    item.setIndependentShortMarginRatioByVolume(0.12);
    if (!item.isValid() ||
        item.isEmpty() ||
        item.brokerId() != "B" ||
        item.nativeInstrumentCode() != "MA705" ||
        item.hedgeFlag() != Aster::HedgeFlag::Speculation ||
        item.longMarginRatioByMoney() != 0.01 ||
        item.longMarginRatioByVolume() != 0.02 ||
        item.shortMarginRatioByMoney() != 0.03 ||
        item.shortMarginRatioByVolume() != 0.04 ||
        item.exchangeLongMarginRatioByMoney() != 0.05 ||
        item.exchangeLongMarginRatioByVolume() != 0.06 ||
        item.exchangeShortMarginRatioByMoney() != 0.07 ||
        item.exchangeShortMarginRatioByVolume() != 0.08 ||
        item.independentLongMarginRatioByMoney() != 0.09 ||
        item.independentLongMarginRatioByVolume() != 0.10 ||
        item.independentShortMarginRatioByMoney() != 0.11 ||
        item.independentShortMarginRatioByVolume() != 0.12)
    {
        std::cerr << "业务字段或值复制错误\n";
        return 1;
    }
    const AsterMarginRateAdjustment original = item;
    item.setExchangeLongMarginRatioByMoney(std::numeric_limits<double>::quiet_NaN());
    if (item.isValid() ||
        !original.isValid())
    {
        std::cerr << "异常输入校验或副本隔离失败\n";
        return 1;
    }
    item.clear();
    if (!item.isEmpty() ||
        item.isValid())
    {
        std::cerr << "重置后仍有数据\n";
        return 1;
    }
    return 0;
}
