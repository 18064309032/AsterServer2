#include <iostream>
#include <string>

#include "asterinstrumentquery.h"

/**
 * @brief 验证分类合约查询，默认不限制类别或交易状态的初始化、字段组合与边界。
 *
 * @return 通过返回零，失败返回一。
 */
int main()
{
    AsterInstrumentQuery initial;
    if (!initial.isEmpty() || !initial.isValid())
    {
        std::cerr << "默认状态错误\n";
        return 1;
    }
    AsterInstrumentQuery item(AsterInstrumentQuery::InstrumentClass::Futures, AsterInstrumentQuery::TradingType::Trading);
    if (item.isEmpty() || !item.isValid())
    {
        std::cerr << "有效参数被拒绝\n";
        return 1;
    }
    if (item.instrumentClass() != AsterInstrumentQuery::InstrumentClass::Futures)
    {
        std::cerr << "合约分类类型读取错误\n";
        return 1;
    }
    if (item.tradingType() != AsterInstrumentQuery::TradingType::Trading)
    {
        std::cerr << "合约交易状态读取错误\n";
        return 1;
    }
    item.setNativeInstrumentCode(std::string(81, 'x'));
    if (item.isValid())
    {
        std::cerr << "超长原生编码未被拒绝\n";
        return 1;
    }
    item.setNativeInstrumentCode("TEST01");
    item.setTradingType(static_cast<AsterInstrumentQuery::TradingType>(99));
    if (item.isValid())
    {
        std::cerr << "无效参数未被拒绝\n";
        return 1;
    }
    item.clear();
    if (!item.isEmpty())
    {
        std::cerr << "清空后仍有残留\n";
        return 1;
    }
    return 0;
}
