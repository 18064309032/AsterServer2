#include <cmath>
#include <iostream>
#include <limits>
#include <string>

#include "asterinstrument.h"

/**
 * @brief 检查原生编码、标准编码、值副本和交割年月边界。
 *
 * @return 全部通过返回零，失败时报告场景并返回非零值。
 */
int main()
{
    AsterInstrument instrument;
    if (instrument.isValid() || !instrument.code().empty() || !instrument.nativeCode().empty())
    {
        std::cerr << "默认合约状态错误\n";
        return 1;
    }
    std::string productCode("MA");
    instrument.setDelivery(2027, 5);
    instrument.setProductCode(productCode);
    if (instrument.isValid() || instrument.code() != "MA2705")
    {
        std::cerr << "原生编码缺失时应能独立生成标准编码\n";
        return 1;
    }
    instrument.setNativeCode("MA705");
    if (instrument.isValid() || instrument.isValidPrice(1.0) || instrument.isValidMarketOrderVolume(1) ||
        !std::isnan(instrument.tickValue()) || !std::isnan(instrument.turnover(1.0, 1)))
    {
        std::cerr << "仅有编码的合约不能视为完整合约\n";
        return 1;
    }
    instrument.setName("甲醇2705");
    instrument.setMultiplier(10);
    instrument.setPriceTick(0.2);
    instrument.setMinMarketOrderVolume(2);
    instrument.setMaxMarketOrderVolume(50);
    instrument.setMinLimitOrderVolume(1);
    instrument.setMaxLimitOrderVolume(100);
    instrument.setCreateDate(AsterDate(2026, 4, 1));
    instrument.setOpenDate(AsterDate(2026, 5, 1));
    instrument.setExpireDate(AsterDate(2027, 5, 15));
    instrument.setStartDeliveryDate(AsterDate(2027, 5, 16));
    instrument.setEndDeliveryDate(AsterDate(2027, 5, 20));
    instrument.setLifePhase(AsterInstrument::LifePhase::Started);
    instrument.setTrading(true);
    instrument.setPositionType(AsterProduct::PositionType::Gross);
    instrument.setPositionDateType(AsterProduct::PositionDateType::UseHistory);
    instrument.setLongMarginRatio(0.08);
    instrument.setShortMarginRatio(0.09);
    instrument.setMaxMarginSide(true);
    if (instrument.name() != "甲醇2705" ||
        instrument.multiplier() != 10 ||
        instrument.priceTick() != 0.2 ||
        instrument.minMarketOrderVolume() != 2 ||
        instrument.maxMarketOrderVolume() != 50 ||
        instrument.minLimitOrderVolume() != 1 ||
        instrument.maxLimitOrderVolume() != 100 ||
        instrument.createDate() != AsterDate(2026, 4, 1) ||
        instrument.openDate() != AsterDate(2026, 5, 1) ||
        instrument.expireDate() != AsterDate(2027, 5, 15) ||
        instrument.startDeliveryDate() != AsterDate(2027, 5, 16) ||
        instrument.endDeliveryDate() != AsterDate(2027, 5, 20) ||
        instrument.lifePhase() != AsterInstrument::LifePhase::Started ||
        instrument.isTrading() != true ||
        instrument.positionType() != AsterProduct::PositionType::Gross ||
        instrument.positionDateType() != AsterProduct::PositionDateType::UseHistory ||
        instrument.longMarginRatio() != 0.08 ||
        instrument.shortMarginRatio() != 0.09 ||
        instrument.usesMaxMarginSide() != true)
    {
        std::cerr << "合约资料读写错误\n";
        return 1;
    }
    {
        AsterInstrument extra = instrument;
        extra.setExchangeCode("X1");
        extra.setNativeProductCode("X1");
        extra.setExchangeInstrumentCode("X1");
        extra.setProductType(AsterProduct::Type::FuturesOption);
        extra.setStrikePrice(0.5);
        extra.setOptionType(AsterInstrument::OptionType::Call);
        extra.setUnderlyingInstrumentCode("X1");
        extra.setUnderlyingMultiple(0.5);
        if (!extra.isValid() ||
            extra.exchangeCode() != "X1" ||
            extra.nativeProductCode() != "X1" ||
            extra.exchangeInstrumentCode() != "X1" ||
            extra.productType() != AsterProduct::Type::FuturesOption ||
            extra.strikePrice() != 0.5 ||
            extra.optionType() != AsterInstrument::OptionType::Call ||
            extra.underlyingInstrumentCode() != "X1" ||
            extra.underlyingMultiple() != 0.5 ||
            extra == instrument ||
            !extra.code().empty())
        {
            std::cerr << "AsterInstrument 扩展资料读取或校验失败\n";
            return 1;
        }
        extra.setUnderlyingInstrumentCode("");
        if (extra.isValid())
        {
            std::cerr << "期权缺少标的合约\n";
            return 1;
        }
        extra = instrument;
        extra.setProductType(AsterProduct::Type::Combination);
        extra.setCombinationType(AsterInstrument::CombinationType::CalendarSpread);
        if (extra.combinationType() != AsterInstrument::CombinationType::CalendarSpread)
        {
            std::cerr << "组合类型读取错误\n";
            return 1;
        }
        extra.setUnderlyingMultiple(-1.0);
        if (extra.isValid())
        {
            std::cerr << "AsterInstrument 未拒绝无效扩展资料\n";
            return 1;
        }
    }
    const AsterInstrument original = instrument;
    if (!instrument.isValidPrice(0.6) || instrument.isValidPrice(0.61) || instrument.isValidPrice(0.0) ||
        instrument.isValidPrice(-0.2) || instrument.isValidPrice(std::numeric_limits<double>::infinity()) ||
        instrument.isValidPrice(std::numeric_limits<double>::quiet_NaN()) ||
        instrument.tickValue() != 2.0 || instrument.turnover(2000.0, 3) != 60000.0 ||
        !std::isnan(instrument.turnover(2000.0, 0)) ||
        !std::isnan(instrument.turnover(std::numeric_limits<double>::max(), 2)))
    {
        std::cerr << "价格校验或金额计算错误\n";
        return 1;
    }
    if (instrument.isValidMarketOrderVolume(1) || !instrument.isValidMarketOrderVolume(2) ||
        !instrument.isValidMarketOrderVolume(50) || instrument.isValidMarketOrderVolume(51) ||
        instrument.isValidLimitOrderVolume(0) || !instrument.isValidLimitOrderVolume(1) ||
        !instrument.isValidLimitOrderVolume(100) || instrument.isValidLimitOrderVolume(101))
    {
        std::cerr << "委托手数边界错误\n";
        return 1;
    }
    if (!instrument.isListed(instrument.openDate()) || !instrument.isListed(instrument.expireDate()) ||
        instrument.isListed(instrument.createDate()) || instrument.isListed(instrument.endDeliveryDate()) ||
        instrument.isExpired(instrument.expireDate()) || !instrument.isExpired(instrument.endDeliveryDate()) ||
        instrument.isListed(AsterDate()) || instrument.isExpired(AsterDate()))
    {
        std::cerr << "上市与到期边界错误\n";
        return 1;
    }
    instrument.setMinMarketOrderVolume(0);
    instrument.setMaxMarketOrderVolume(0);
    instrument.setLifePhase(AsterInstrument::LifePhase::Expired);
    instrument.setTrading(false);
    if (!instrument.isValid() || instrument.isValidMarketOrderVolume(1) || instrument.isTrading())
    {
        std::cerr << "到期合约或禁用市价委托的处理错误\n";
        return 1;
    }
    instrument = original;
    instrument.setName("");
    if (instrument == original || instrument.isValid())
    {
        std::cerr << "合约名称校验或比较错误\n";
        return 1;
    }
    instrument = original;
    instrument.setMultiplier(0);
    if (instrument == original || instrument.isValid())
    {
        std::cerr << "每手合约乘数校验或比较错误\n";
        return 1;
    }
    instrument = original;
    instrument.setPriceTick(std::numeric_limits<double>::quiet_NaN());
    if (instrument == original || instrument.isValid())
    {
        std::cerr << "最小变动价位校验或比较错误\n";
        return 1;
    }
    instrument = original;
    instrument.setMinMarketOrderVolume(0);
    if (instrument == original || instrument.isValid())
    {
        std::cerr << "市价单最小手数校验或比较错误\n";
        return 1;
    }
    instrument = original;
    instrument.setMaxMarketOrderVolume(1);
    if (instrument == original || instrument.isValid())
    {
        std::cerr << "市价单最大手数校验或比较错误\n";
        return 1;
    }
    instrument = original;
    instrument.setMinLimitOrderVolume(0);
    if (instrument == original || instrument.isValid())
    {
        std::cerr << "限价单最小手数校验或比较错误\n";
        return 1;
    }
    instrument = original;
    instrument.setMaxLimitOrderVolume(0);
    if (instrument == original || instrument.isValid())
    {
        std::cerr << "限价单最大手数校验或比较错误\n";
        return 1;
    }
    instrument = original;
    instrument.setCreateDate(AsterDate(2027, 1, 1));
    if (instrument == original || instrument.isValid())
    {
        std::cerr << "创建日校验或比较错误\n";
        return 1;
    }
    instrument = original;
    instrument.setOpenDate(AsterDate());
    if (instrument == original || instrument.isValid())
    {
        std::cerr << "上市日校验或比较错误\n";
        return 1;
    }
    instrument = original;
    instrument.setExpireDate(AsterDate(2025, 1, 1));
    if (instrument == original || instrument.isValid())
    {
        std::cerr << "到期日校验或比较错误\n";
        return 1;
    }
    instrument = original;
    instrument.setStartDeliveryDate(AsterDate());
    if (instrument == original || instrument.isValid())
    {
        std::cerr << "开始交割日校验或比较错误\n";
        return 1;
    }
    instrument = original;
    instrument.setEndDeliveryDate(AsterDate(2027, 5, 1));
    if (instrument == original || instrument.isValid())
    {
        std::cerr << "结束交割日校验或比较错误\n";
        return 1;
    }
    instrument = original;
    instrument.setLifePhase(AsterInstrument::LifePhase::Unknown);
    if (instrument == original || instrument.isValid())
    {
        std::cerr << "合约生命周期阶段校验或比较错误\n";
        return 1;
    }
    instrument = original;
    instrument.setTrading(false);
    if (instrument == original || !instrument.isValid())
    {
        std::cerr << "接口报告的当前交易标志校验或比较错误\n";
        return 1;
    }
    instrument = original;
    instrument.setPositionType(AsterProduct::PositionType::Net);
    if (instrument == original || !instrument.isValid())
    {
        std::cerr << "持仓类型校验或比较错误\n";
        return 1;
    }
    instrument = original;
    instrument.setPositionDateType(AsterProduct::PositionDateType::NoHistory);
    if (instrument == original || !instrument.isValid())
    {
        std::cerr << "持仓日期类型校验或比较错误\n";
        return 1;
    }
    instrument = original;
    instrument.setLongMarginRatio(-0.1);
    if (instrument == original || instrument.isValid())
    {
        std::cerr << "接口提供的多头保证金率校验或比较错误\n";
        return 1;
    }
    instrument = original;
    instrument.setShortMarginRatio(-0.1);
    if (instrument == original || instrument.isValid())
    {
        std::cerr << "接口提供的空头保证金率校验或比较错误\n";
        return 1;
    }
    instrument = original;
    instrument.setMaxMarginSide(false);
    if (instrument == original || !instrument.isValid())
    {
        std::cerr << "是否采用大额单边保证金算法校验或比较错误\n";
        return 1;
    }
    instrument = original;
    instrument.setPositionType(static_cast<AsterProduct::PositionType>(-1));
    if (instrument.isValid())
    {
        std::cerr << "未拒绝负值枚举 AsterProduct::PositionType\n";
        return 1;
    }
    instrument = original;
    productCode = "SR";
    if (!instrument.isValid() || instrument.productCode() != "MA" || instrument.nativeCode() != "MA705" ||
        instrument.code() != "MA2705" || instrument.deliveryYear() != 2027 || instrument.deliveryMonth() != 5 ||
        original != instrument)
    {
        std::cerr << "郑商所合约编码或品种编码副本错误\n";
        return 1;
    }
    instrument.setDelivery(2017, 5);
    if (instrument.code() != "MA1705" || instrument.nativeCode() != "MA705" || instrument == original)
    {
        std::cerr << "同一原生编码跨年代区分失败\n";
        return 1;
    }
    instrument.setProductCode(productCode);
    instrument.setDelivery(2030, 1);
    instrument.setNativeCode("SR001");
    if (!instrument.isValid() || instrument.code() != "SR3001" || instrument.nativeCode() != "SR001")
    {
        std::cerr << "更换品种或跨年代补零失败\n";
        return 1;
    }
    for (const int year : {0, -1, 10000})
    {
        instrument.setDelivery(year, 1);
        if (instrument.isValid() || !instrument.code().empty())
        {
            std::cerr << "无效交割年份未被识别\n";
            return 1;
        }
    }
    for (const int month : {0, -1, 13})
    {
        instrument.setDelivery(2030, month);
        if (instrument.isValid() || !instrument.code().empty())
        {
            std::cerr << "无效交割月份未被识别\n";
            return 1;
        }
    }
    productCode = "rb";
    instrument.setProductCode(productCode);
    instrument.setDelivery(2009, 12);
    instrument.setNativeCode("rb0912");
    if (!instrument.isValid() || instrument.code() != "rb0912" || instrument.nativeCode() != instrument.code())
    {
        std::cerr << "四位年月或品种大小写错误\n";
        return 1;
    }
    instrument.setNativeCode(std::string("rb\0X", 4));
    if (instrument.isValid() || instrument.nativeCode().size() != 4)
    {
        std::cerr << "原生编码未保留或控制字符未被识别\n";
        return 1;
    }
    for (const std::string& code : {std::string(), std::string("M A"), std::string("M\0A", 3)})
    {
        instrument = original;
        instrument.setProductCode(code);
        if (instrument.isValid() || !instrument.code().empty() || instrument == original ||
            instrument.nativeCode() != "MA705")
        {
            std::cerr << "非法品种编码校验失败\n";
            return 1;
        }
    }
    instrument.setProductCode("MA");
    if (!instrument.isValid() || instrument != original)
    {
        std::cerr << "品种编码恢复失败\n";
        return 1;
    }
    return 0;
}
