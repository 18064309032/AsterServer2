#include <iostream>
#include <string>

#include "asterquoterequest.h"

/**
 * @brief 验证双边报价的初始化、字段组合与边界。
 *
 * @return 通过返回零，失败返回一。
 */
int main()
{
    AsterQuoteRequest initial;
    if (!initial.isEmpty() || initial.isValid())
    {
        std::cerr << "默认状态错误\n";
        return 1;
    }
    AsterQuoteRequest item("TEST01", 11.0, 1, 10.0, 1);
    item.setAskOffsetFlag(Aster::OffsetFlag::Open);
    item.setBidOffsetFlag(Aster::OffsetFlag::Open);
    item.setAskHedgeFlag(Aster::HedgeFlag::Speculation);
    item.setBidHedgeFlag(Aster::HedgeFlag::Speculation);
    {
        AsterQuoteRequest extra = item;
        extra.setSessionRequestSequence(2);
        if (!extra.isValid() ||
            extra.sessionRequestSequence() != 2)
        {
            std::cerr << "AsterQuoteRequest 扩展资料读取或校验失败\n";
            return 1;
        }
        extra.setSessionRequestSequence(-1);
        if (extra.isValid())
        {
            std::cerr << "AsterQuoteRequest 未拒绝无效扩展资料\n";
            return 1;
        }
        extra.clear();
        if (!extra.isEmpty())
        {
            std::cerr << "AsterQuoteRequest 重置后仍有扩展字段\n";
            return 1;
        }
    }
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
    if (item.askPrice() != 11.0)
    {
        std::cerr << "卖价格读取错误\n";
        return 1;
    }
    if (item.askVolume() != 1)
    {
        std::cerr << "卖数量读取错误\n";
        return 1;
    }
    if (item.bidPrice() != 10.0)
    {
        std::cerr << "买价格读取错误\n";
        return 1;
    }
    if (item.bidVolume() != 1)
    {
        std::cerr << "买数量读取错误\n";
        return 1;
    }
    item.setAskPrice(9.0);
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
