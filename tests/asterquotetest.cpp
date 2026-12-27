#include <iostream>

#include "asterquote.h"

/**
 * @brief 验证双边报价回报的值语义和边界条件。
 *
 * @return 全部通过返回零，否则返回一。
 */
int main()
{
    AsterQuote item;
    if (!item.isEmpty() ||
        item.isValid())
    {
        std::cerr << "默认记录状态错误\n";
        return 1;
    }
    AsterQuoteRequest request;
    request.setNativeInstrumentCode("MA705");
    request.setQuoteRef("42");
    request.setAskPrice(12.0);
    request.setBidPrice(11.0);
    request.setAskVolume(2);
    request.setBidVolume(3);
    item.setRequest(request);
    request.clear();
    item.setBrokerId("B");
    item.setInvestorId("I");
    item.setTradingDate(AsterDate(2026, 6, 8));
    item.setSubmitStatus(AsterOrder::SubmitStatus::Accepted);
    item.setSequence(3);
    if (!item.isValid() ||
        item.isEmpty() ||
        item.request().quoteRef() != "42" ||
        item.request().nativeInstrumentCode() != "MA705" ||
        item.brokerId() != "B" ||
        item.investorId() != "I" ||
        item.tradingDate() != AsterDate(2026, 6, 8) ||
        item.submitStatus() != AsterOrder::SubmitStatus::Accepted ||
        item.sequence() != 3)
    {
        std::cerr << "业务字段或值复制错误\n";
        return 1;
    }
    const AsterQuote original = item;
    item.setSequence(-1);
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
    item = original;
    item.setSubmitStatus(AsterOrder::SubmitStatus::InsertRejected);
    if (!item.isValid())
    {
        std::cerr << "拒绝回报不要求已分配系统编号\n";
        return 1;
    }
    item.setInsertDate(AsterDate(2026, 6, 8));
    if (item.isValid())
    {
        std::cerr << "申报日期和时间应成对出现\n";
        return 1;
    }
    item.setInsertTime(AsterTime(9, 30));
    item.setStatus(AsterOrder::Status::Canceled);
    item.setAskOrderSysId("S");
    item.setBidOrderSysId("B");
    if (!item.isValid() ||
        item.askOrderSysId() != "S" ||
        item.bidOrderSysId() != "B")
    {
        std::cerr << "状态回报读取错误\n";
        return 1;
    }
    return 0;
}
