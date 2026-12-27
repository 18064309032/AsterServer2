#include <iostream>
#include <limits>

#include "asterspbmparameter.h"

/**
 * @brief 检查SPBM 期货、期权及品种内外的保证金参数的字段、有效性与重置行为。
 *
 * @return 全部通过返回零，否则返回一。
 */
int main()
{
    {
        AsterSpbmParameter item;
        if (!item.isEmpty() ||
            item.isValid())
        {
            std::cerr << "默认对象状态错误\n";
            return 1;
        }
        item.setKind(AsterSpbmParameter::Kind::Future);
        item.setTradingDate(AsterDate(2026, 12, 25));
        item.setExchangeCode("X3");
        item.setNativeInstrumentCode("X4");
        item.setProductFamilyCode("X5");
        item.setContractFactor(6);
        item.setTimeRange(AsterSpbmParameter::TimeRange::Delivery);
        item.setMarginRate(8.125);
        item.setLockRate(9.125);
        item.setAddOnRate(10.125);
        item.setPreviousSettlementPrice(11.125);
        item.setAdditionalLockRate(12.125);
        if (item.isEmpty() ||
            !item.isValid() ||
            item.kind() != AsterSpbmParameter::Kind::Future ||
            item.tradingDate() != AsterDate(2026, 12, 25) ||
            item.exchangeCode() != "X3" ||
            item.nativeInstrumentCode() != "X4" ||
            item.productFamilyCode() != "X5" ||
            item.contractFactor() != 6 ||
            item.timeRange() != AsterSpbmParameter::TimeRange::Delivery ||
            item.marginRate() != 8.125 ||
            item.lockRate() != 9.125 ||
            item.addOnRate() != 10.125 ||
            item.previousSettlementPrice() != 11.125 ||
            item.additionalLockRate() != 12.125)
        {
            std::cerr << "SPBM 期货、期权及品种内外的保证金参数字段错误（131）\n";
            return 1;
        }
        const AsterSpbmParameter original = item;
        item.setMarginRate(std::numeric_limits<double>::infinity());
        if (item.isValid() ||
            !original.isValid())
        {
            std::cerr << "非有限数值校验或副本隔离失败\n";
            return 1;
        }
        item = original;
        item.setOptionOffsetPrice(0.0);
        if (item.isValid())
        {
            std::cerr << "不应接受其他分支残留的零值\n";
            return 1;
        }
        item.clear();
        if (!item.isEmpty() ||
            item.isValid())
        {
            std::cerr << "清空后仍有数据\n";
            return 1;
        }
    }
    {
        AsterSpbmParameter item;
        if (!item.isEmpty() ||
            item.isValid())
        {
            std::cerr << "默认对象状态错误\n";
            return 1;
        }
        item.setKind(AsterSpbmParameter::Kind::Option);
        item.setTradingDate(AsterDate(2026, 12, 25));
        item.setExchangeCode("X3");
        item.setNativeInstrumentCode("X4");
        item.setProductFamilyCode("X5");
        item.setContractFactor(6);
        item.setPreviousSettlementPrice(7.125);
        item.setOptionOffsetPrice(8.125);
        item.setDelta(-0.25);
        item.setMinimumSellerDelta(10.125);
        if (item.isEmpty() ||
            !item.isValid() ||
            item.kind() != AsterSpbmParameter::Kind::Option ||
            item.tradingDate() != AsterDate(2026, 12, 25) ||
            item.exchangeCode() != "X3" ||
            item.nativeInstrumentCode() != "X4" ||
            item.productFamilyCode() != "X5" ||
            item.contractFactor() != 6 ||
            item.previousSettlementPrice() != 7.125 ||
            item.optionOffsetPrice() != 8.125 ||
            item.delta() != -0.25 ||
            item.minimumSellerDelta() != 10.125)
        {
            std::cerr << "SPBM 期货、期权及品种内外的保证金参数字段错误（132）\n";
            return 1;
        }
        const AsterSpbmParameter original = item;
        item.setDelta(std::numeric_limits<double>::infinity());
        if (item.isValid() ||
            !original.isValid())
        {
            std::cerr << "非有限数值校验或副本隔离失败\n";
            return 1;
        }
        item = original;
        item.setMarginRate(0.0);
        if (item.isValid())
        {
            std::cerr << "不应接受其他分支残留的零值\n";
            return 1;
        }
        item.clear();
        if (!item.isEmpty() ||
            item.isValid())
        {
            std::cerr << "清空后仍有数据\n";
            return 1;
        }
    }
    {
        AsterSpbmParameter item;
        if (!item.isEmpty() ||
            item.isValid())
        {
            std::cerr << "默认对象状态错误\n";
            return 1;
        }
        item.setKind(AsterSpbmParameter::Kind::Intra);
        item.setTradingDate(AsterDate(2026, 12, 25));
        item.setExchangeCode("X3");
        item.setProductFamilyCode("X4");
        item.setIntraRate(5.125);
        item.setAdditionalIntraRate(6.125);
        if (item.isEmpty() ||
            !item.isValid() ||
            item.kind() != AsterSpbmParameter::Kind::Intra ||
            item.tradingDate() != AsterDate(2026, 12, 25) ||
            item.exchangeCode() != "X3" ||
            item.productFamilyCode() != "X4" ||
            item.intraRate() != 5.125 ||
            item.additionalIntraRate() != 6.125)
        {
            std::cerr << "SPBM 期货、期权及品种内外的保证金参数字段错误（133）\n";
            return 1;
        }
        const AsterSpbmParameter original = item;
        item.setIntraRate(std::numeric_limits<double>::infinity());
        if (item.isValid() ||
            !original.isValid())
        {
            std::cerr << "非有限数值校验或副本隔离失败\n";
            return 1;
        }
        item = original;
        item.setMarginRate(0.0);
        if (item.isValid())
        {
            std::cerr << "不应接受其他分支残留的零值\n";
            return 1;
        }
        item.clear();
        if (!item.isEmpty() ||
            item.isValid())
        {
            std::cerr << "清空后仍有数据\n";
            return 1;
        }
    }
    {
        AsterSpbmParameter item;
        if (!item.isEmpty() ||
            item.isValid())
        {
            std::cerr << "默认对象状态错误\n";
            return 1;
        }
        item.setKind(AsterSpbmParameter::Kind::Inter);
        item.setTradingDate(AsterDate(2026, 12, 25));
        item.setExchangeCode("X3");
        item.setSpreadId(0);
        item.setInterRate(5.125);
        item.setFirstProductFamilyCode("X6");
        item.setSecondProductFamilyCode("X7");
        if (item.isEmpty() ||
            !item.isValid() ||
            item.kind() != AsterSpbmParameter::Kind::Inter ||
            item.tradingDate() != AsterDate(2026, 12, 25) ||
            item.exchangeCode() != "X3" ||
            item.spreadId() != 0 ||
            item.interRate() != 5.125 ||
            item.firstProductFamilyCode() != "X6" ||
            item.secondProductFamilyCode() != "X7")
        {
            std::cerr << "SPBM 期货、期权及品种内外的保证金参数字段错误（134）\n";
            return 1;
        }
        const AsterSpbmParameter original = item;
        item.setInterRate(std::numeric_limits<double>::infinity());
        if (item.isValid() ||
            !original.isValid())
        {
            std::cerr << "非有限数值校验或副本隔离失败\n";
            return 1;
        }
        item = original;
        item.setMarginRate(0.0);
        if (item.isValid())
        {
            std::cerr << "不应接受其他分支残留的零值\n";
            return 1;
        }
        item.clear();
        if (!item.isEmpty() ||
            item.isValid())
        {
            std::cerr << "清空后仍有数据\n";
            return 1;
        }
    }
    {
        AsterSpbmParameter item;
        if (!item.isEmpty() ||
            item.isValid())
        {
            std::cerr << "默认对象状态错误\n";
            return 1;
        }
        item.setKind(AsterSpbmParameter::Kind::AdditionalInter);
        item.setTradingDate(AsterDate(2026, 12, 25));
        item.setExchangeCode("X3");
        item.setSpreadId(0);
        item.setFirstProductFamilyCode("X5");
        item.setSecondProductFamilyCode("X6");
        item.setAdditionalInterRate(7.125);
        if (item.isEmpty() ||
            !item.isValid() ||
            item.kind() != AsterSpbmParameter::Kind::AdditionalInter ||
            item.tradingDate() != AsterDate(2026, 12, 25) ||
            item.exchangeCode() != "X3" ||
            item.spreadId() != 0 ||
            item.firstProductFamilyCode() != "X5" ||
            item.secondProductFamilyCode() != "X6" ||
            item.additionalInterRate() != 7.125)
        {
            std::cerr << "SPBM 期货、期权及品种内外的保证金参数字段错误（143）\n";
            return 1;
        }
        const AsterSpbmParameter original = item;
        item.setAdditionalInterRate(std::numeric_limits<double>::infinity());
        if (item.isValid() ||
            !original.isValid())
        {
            std::cerr << "非有限数值校验或副本隔离失败\n";
            return 1;
        }
        item = original;
        item.setMarginRate(0.0);
        if (item.isValid())
        {
            std::cerr << "不应接受其他分支残留的零值\n";
            return 1;
        }
        item.clear();
        if (!item.isEmpty() ||
            item.isValid())
        {
            std::cerr << "清空后仍有数据\n";
            return 1;
        }
    }
    return 0;
}
