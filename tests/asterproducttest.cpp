#include <iostream>
#include <string>
#include <vector>

#include "asterproduct.h"

/**
 * @brief 检查分步赋值、值副本、字段修改与校验恢复。
 *
 * @return 全部通过返回零，失败时输出具体场景并返回非零值。
 */
int main()
{
    const std::string exchange("SHFE");
    const AsterTradingHours hours(std::vector<AsterTimeRange>{AsterTimeRange(AsterTime(9, 0), AsterTime(11, 30))},
                                  std::vector<AsterTimeRange>{AsterTimeRange(AsterTime(21, 0), AsterTime(2, 30))});
    const AsterTradingHours dayOnly(hours.day());
    const AsterProduct::Type futures = AsterProduct::Type::Futures;
    AsterProduct product;
    {
        std::string source = exchange;
        AsterTradingHours sessions = hours;
        std::string code("au");
        std::string name("黄金");
        std::string currency("CNY");
        if (product.isValid() || product.type() != AsterProduct::Type::Unknown)
        {
            std::cerr << "默认品种状态错误\n";
            return 1;
        }
        product.setTradingHours(sessions);
        product.setName(name);
        product.setExchangeCode(source);
        product.setType(futures);
        product.setCode(code);
        if (product.isValid() || product.code() != code || product.tradingHours() != sessions)
        {
            std::cerr << "未完成赋值时的品种状态错误\n";
            return 1;
        }
        product.setCurrency(currency);
        if (&product.exchangeCode() == &source || &product.tradingHours() == &sessions)
        {
            std::cerr << "品种借用了外部对象\n";
            return 1;
        }
        source.clear();
        sessions = dayOnly;
        code.clear();
        name.clear();
        currency.clear();
    }
    {
        AsterProduct extra = product;
        extra.setTradingHours(AsterTradingHours());
        if (!extra.hasValidDefinition() ||
            extra.isValid())
        {
            std::cerr << "柜台资料和交易时间校验混淆\n";
            return 1;
        }
        extra.setTradingHours(product.tradingHours());
        extra.setExchangeProductCode("X1");
        extra.setMultiplier(2);
        extra.setPriceTick(0.5);
        extra.setMinMarketOrderVolume(2);
        extra.setMaxMarketOrderVolume(2);
        extra.setMinLimitOrderVolume(2);
        extra.setMaxLimitOrderVolume(2);
        extra.setPositionType(AsterProduct::PositionType::Net);
        extra.setPositionDateType(AsterProduct::PositionDateType::UseHistory);
        extra.setCloseDealType(AsterProduct::CloseDealType::Normal);
        extra.setMortgageFundUseRange(AsterProduct::MortgageFundUseRange::Disabled);
        extra.setUnderlyingMultiple(0.5);
        extra.setOpenLimitControlLevel(AsterProduct::ControlLevel::Disabled);
        extra.setOrderFrequencyControlLevel(AsterProduct::ControlLevel::Disabled);
        if (!extra.isValid() ||
            extra.exchangeProductCode() != "X1" ||
            extra.multiplier() != 2 ||
            extra.priceTick() != 0.5 ||
            extra.minMarketOrderVolume() != 2 ||
            extra.maxMarketOrderVolume() != 2 ||
            extra.minLimitOrderVolume() != 2 ||
            extra.maxLimitOrderVolume() != 2 ||
            extra.positionType() != AsterProduct::PositionType::Net ||
            extra.positionDateType() != AsterProduct::PositionDateType::UseHistory ||
            extra.closeDealType() != AsterProduct::CloseDealType::Normal ||
            extra.mortgageFundUseRange() != AsterProduct::MortgageFundUseRange::Disabled ||
            extra.underlyingMultiple() != 0.5 ||
            extra.openLimitControlLevel() != AsterProduct::ControlLevel::Disabled ||
            extra.orderFrequencyControlLevel() != AsterProduct::ControlLevel::Disabled ||
            extra == product)
        {
            std::cerr << "AsterProduct 扩展资料读取或校验失败\n";
            return 1;
        }
        extra.setMaxMarketOrderVolume(1);
        if (extra.isValid())
        {
            std::cerr << "AsterProduct 未拒绝无效扩展资料\n";
            return 1;
        }
    }
    if (!product.isValid() || product.exchangeCode() != exchange || product.code() != "au" ||
        product.name() != "黄金" || product.type() != futures || product.currency() != "CNY" ||
        product.tradingHours() != hours || !product.tradingHours().isNightSession(AsterTime(1, 30)) ||
        product.tradingHours().contains(AsterTime(2, 30)))
    {
        std::cerr << "源对象销毁后品种资料或夜盘边界错误\n";
        return 1;
    }
    const AsterProduct copy(product);
    if (copy != product || &copy.exchangeCode() == &product.exchangeCode() ||
        &copy.tradingHours() == &product.tradingHours() ||
        copy.tradingHours().day().data() == product.tradingHours().day().data())
    {
        std::cerr << "品种副本不独立\n";
        return 1;
    }

    AsterProduct item = product;
    item.setExchangeCode("NEW");
    if (!item.isValid() || item == product)
    {
        std::cerr << "setExchangeCode 修改或比较失败\n";
        return 1;
    }
    item.setExchangeCode("S HFE");
    if (item.isValid())
    {
        std::cerr << "setExchangeCode 未识别非法值\n";
        return 1;
    }
    item.setExchangeCode(exchange);
    if (!item.isValid() || item != product)
    {
        std::cerr << "setExchangeCode 恢复后资料不一致\n";
        return 1;
    }

    item.setCode("AU");
    if (!item.isValid() || item == product)
    {
        std::cerr << "setCode 修改或比较失败\n";
        return 1;
    }
    item.setCode("a u");
    if (item.isValid())
    {
        std::cerr << "setCode 未识别非法值\n";
        return 1;
    }
    item.setCode("au");
    if (!item.isValid() || item != product)
    {
        std::cerr << "setCode 恢复后资料不一致\n";
        return 1;
    }

    item.setName("其他名称");
    if (!item.isValid() || item == product)
    {
        std::cerr << "setName 修改或比较失败\n";
        return 1;
    }
    item.setName(" \t");
    if (item.isValid())
    {
        std::cerr << "setName 未识别非法值\n";
        return 1;
    }
    item.setName("黄金");
    if (!item.isValid() || item != product)
    {
        std::cerr << "setName 恢复后资料不一致\n";
        return 1;
    }

    item.setType(AsterProduct::Type::Spot);
    if (!item.isValid() || item == product)
    {
        std::cerr << "setType 修改或比较失败\n";
        return 1;
    }
    item.setType(AsterProduct::Type::Unknown);
    if (item.isValid())
    {
        std::cerr << "setType 未识别非法值\n";
        return 1;
    }
    item.setType(futures);
    if (!item.isValid() || item != product)
    {
        std::cerr << "setType 恢复后资料不一致\n";
        return 1;
    }

    item.setCurrency("USD");
    if (!item.isValid() || item == product)
    {
        std::cerr << "setCurrency 修改或比较失败\n";
        return 1;
    }
    item.setCurrency("CN Y");
    if (item.isValid())
    {
        std::cerr << "setCurrency 未识别非法值\n";
        return 1;
    }
    item.setCurrency("CNY");
    if (!item.isValid() || item != product)
    {
        std::cerr << "setCurrency 恢复后资料不一致\n";
        return 1;
    }

    item.setTradingHours(dayOnly);
    if (!item.isValid() || item == product)
    {
        std::cerr << "setTradingHours 修改或比较失败\n";
        return 1;
    }
    item.setTradingHours(AsterTradingHours());
    if (item.isValid())
    {
        std::cerr << "setTradingHours 未识别非法值\n";
        return 1;
    }
    item.setTradingHours(hours);
    if (!item.isValid() || item != product)
    {
        std::cerr << "setTradingHours 恢复后资料不一致\n";
        return 1;
    }

    for (const AsterProduct::Type type : {futures, AsterProduct::Type::FuturesOption, AsterProduct::Type::Combination,
                                          AsterProduct::Type::Spot, AsterProduct::Type::EFP, AsterProduct::Type::SpotOption,
                                          AsterProduct::Type::TAS, AsterProduct::Type::MetalIndex})
    {
        item.setType(type);
        if (!item.isValid() || item.type() != type)
        {
            std::cerr << "产品类型赋值失败\n";
            return 1;
        }
    }
    item = product;
    item.setType(static_cast<AsterProduct::Type>(-1));
    if (item.isValid())
    {
        std::cerr << "未拒绝负值枚举 AsterProduct::Type\n";
        return 1;
    }
    item = product;
    item.setType(static_cast<AsterProduct::Type>(255));
    if (item.isValid())
    {
        std::cerr << "未识别未知枚举值\n";
        return 1;
    }
    item.setType(futures);
    for (const std::string& text : {std::string(), std::string("a\0b", 3)})
    {
        item.setExchangeCode(text);
        if (item.isValid())
        {
            return 1;
        }
        item.setExchangeCode(exchange);
        item.setName(text);
        if (item.isValid())
        {
            return 1;
        }
        item.setName(product.name());
        item.setCurrency(text);
        if (item.isValid())
        {
            return 1;
        }
        item.setCurrency(product.currency());
        item.setCode(text);
        if (item.isValid())
        {
            return 1;
        }
        item.setCode(product.code());
    }
    if (item != product || product != copy || !item.isValid())
    {
        std::cerr << "恢复字段后副本或原对象发生意外变化\n";
        return 1;
    }
    return 0;
}
