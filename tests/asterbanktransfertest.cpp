#include <iostream>

#include "asterbanktransfer.h"

/**
 * @brief 验证银期转账流水、转账及冲正回报的值语义和边界条件。
 *
 * @return 全部通过返回零，否则返回一。
 */
int main()
{
    AsterBankTransfer item;
    if (!item.isEmpty() ||
        item.isValid())
    {
        std::cerr << "默认记录状态错误\n";
        return 1;
    }
    item.setKind(AsterBankTransfer::Kind::Serial);
    item.setBrokerId("B");
    item.setBankId("BK");
    item.setAccountId("A");
    item.setCurrency("CNY");
    item.setBankSerial("0009");
    item.setTradeAmount(200.0);
    item.setAvailability(AsterBankTransfer::Availability::Valid);
    if (!item.isValid() ||
        item.isEmpty() ||
        item.kind() != AsterBankTransfer::Kind::Serial ||
        item.brokerId() != "B" ||
        item.bankId() != "BK" ||
        item.accountId() != "A" ||
        item.currency() != "CNY" ||
        item.bankSerial() != "0009" ||
        item.tradeAmount() != 200.0 ||
        item.availability() != AsterBankTransfer::Availability::Valid)
    {
        std::cerr << "业务字段或值复制错误\n";
        return 1;
    }
    const AsterBankTransfer original = item;
    item.setStatus(AsterBankTransfer::Status::Normal);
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
    item.setAvailability(AsterBankTransfer::Availability::Unknown);
    item.setKind(AsterBankTransfer::Kind::Transfer);
    item.setStatus(AsterBankTransfer::Status::Normal);
    if (!item.isValid())
    {
        std::cerr << "转账回报与流水有效性混淆\n";
        return 1;
    }
    item.setKind(AsterBankTransfer::Kind::Repeal);
    if (item.isValid())
    {
        std::cerr << "冲正缺少原流水\n";
        return 1;
    }
    item.setBankRepealSerial("0008");
    item.setBankRepealStatus(AsterBankTransfer::RepealStatus::Completed);
    item.setBrokerRepealStatus(AsterBankTransfer::RepealStatus::Pending);
    item.setError(AsterError(7, "冲正处理中"));
    if (!item.isValid() ||
        item.error().code() != 7 ||
        item.bankSerial() != "0009" ||
        item.bankRepealSerial() != "0008" ||
        item.bankRepealStatus() == item.brokerRepealStatus())
    {
        std::cerr << "冲正关联或记录错误信息丢失\n";
        return 1;
    }
    item.clear();
    if (!item.isEmpty())
    {
        std::cerr << "冲正数据未清空\n";
        return 1;
    }
    return 0;
}
