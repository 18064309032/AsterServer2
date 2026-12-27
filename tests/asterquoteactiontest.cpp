#include <iostream>
#include <string>

#include "asterquoteaction.h"

/**
 * @brief 验证报价撤销的初始化、字段组合与边界。
 *
 * @return 通过返回零，失败返回一。
 */
int main()
{
    AsterQuoteAction initial;
    if (!initial.isEmpty() || initial.isValid())
    {
        std::cerr << "默认状态错误\n";
        return 1;
    }
    AsterQuoteAction item("TEST01", "EX", "Q01");
    {
        AsterQuoteAction extra = item;
        extra.setSessionRequestSequence(2);
        if (!extra.isValid() ||
            extra.sessionRequestSequence() != 2)
        {
            std::cerr << "AsterQuoteAction 扩展资料读取或校验失败\n";
            return 1;
        }
        extra.setSessionRequestSequence(-1);
        if (extra.isValid())
        {
            std::cerr << "AsterQuoteAction 未拒绝无效扩展资料\n";
            return 1;
        }
        extra.clear();
        if (!extra.isEmpty())
        {
            std::cerr << "AsterQuoteAction 重置后仍有扩展字段\n";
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
    if (item.exchangeCode() != "EX")
    {
        std::cerr << "交易所代码读取错误\n";
        return 1;
    }
    if (item.quoteSysId() != "Q01")
    {
        std::cerr << "报价操作编号读取错误\n";
        return 1;
    }
    item.setQuoteSysId("");
    if (item.isValid())
    {
        std::cerr << "缺少定位字段仍然通过\n";
        return 1;
    }
    item.setFrontId(1);
    item.setSessionId(2);
    item.setQuoteRef("33");
    if (!item.isValid() || !item.hasSessionTarget())
    {
        std::cerr << "会话定位失败\n";
        return 1;
    }
    item.setSessionId(0);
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
