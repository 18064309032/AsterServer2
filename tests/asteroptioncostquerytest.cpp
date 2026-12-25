#include <iostream>
#include <string>

#include "asteroptioncostquery.h"

/**
 * @brief 验证期权交易成本查询的初始化、字段组合与边界。
 *
 * @return 通过返回零，失败返回一。
 */
int main()
{
    AsterOptionCostQuery initial;
    if (!initial.isEmpty() || initial.isValid())
    {
        std::cerr << "默认状态错误\n";
        return 1;
    }
    AsterOptionCostQuery item("TEST01", Aster::HedgeFlag::Speculation, 2.0, 0.0);
    if (item.isEmpty() || !item.isValid())
    {
        std::cerr << "有效参数被拒绝\n";
        return 1;
    }
    if (item.nativeInstrumentCode() != "TEST01")
    {
        std::cerr << "CTP 原生合约代码读取错误\n";
        return 1;
    }
    if (item.hedgeFlag() != Aster::HedgeFlag::Speculation)
    {
        std::cerr << "投机套保标志读取错误\n";
        return 1;
    }
    if (item.inputPrice() != 2.0)
    {
        std::cerr << "期权合约报价读取错误\n";
        return 1;
    }
    if (item.underlyingPrice() != 0.0)
    {
        std::cerr << "标的价格，零表示使用昨结算价读取错误\n";
        return 1;
    }
    item.setUnderlyingPrice(-1.0);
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
