#include <iostream>

#include "asterexchangerate.h"

/**
 * @brief 验证币种汇率或交易所品种折算汇率的值语义和边界条件。
 *
 * @return 全部通过返回零，否则返回一。
 */
int main()
{
    AsterExchangeRate item;
    if (!item.isEmpty() ||
        item.isValid())
    {
        std::cerr << "默认记录状态错误\n";
        return 1;
    }
    item.setKind(AsterExchangeRate::Kind::Currency);
    item.setBrokerId("B");
    item.setFromCurrency("USD");
    item.setFromCurrencyUnit(100.0);
    item.setToCurrency("CNY");
    item.setRate(710.0);
    if (!item.isValid() ||
        item.isEmpty() ||
        item.kind() != AsterExchangeRate::Kind::Currency ||
        item.brokerId() != "B" ||
        item.fromCurrency() != "USD" ||
        item.fromCurrencyUnit() != 100.0 ||
        item.toCurrency() != "CNY" ||
        item.rate() != 710.0)
    {
        std::cerr << "业务字段或值复制错误\n";
        return 1;
    }
    const AsterExchangeRate original = item;
    item.setFromCurrencyUnit(0.0);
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
    item.setKind(AsterExchangeRate::Kind::Product);
    item.setExchangeCode("EX");
    item.setProductCode("AU");
    item.setQuoteCurrency("USD");
    item.setRate(7.1);
    if (!item.isValid())
    {
        std::cerr << "品种折算汇率不需要源币种\n";
        return 1;
    }
    item.setFromCurrency("USD");
    if (item.isValid())
    {
        std::cerr << "混用了两类汇率字段\n";
        return 1;
    }
    return 0;
}
