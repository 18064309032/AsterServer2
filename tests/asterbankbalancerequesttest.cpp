#include <iostream>
#include <string>
#include <type_traits>

#include "asterbankbalancerequest.h"

static_assert(!std::is_copy_constructible_v<AsterBankBalanceRequest> && !std::is_move_constructible_v<AsterBankBalanceRequest>);

/**
 * @brief 验证银行余额查询的初始化、字段组合与边界。
 *
 * @return 通过返回零，失败返回一。
 */
int main()
{
    AsterBankBalanceRequest initial;
    if (!initial.isEmpty() || initial.isValid())
    {
        std::cerr << "默认状态错误\n";
        return 1;
    }
    AsterBankBalanceRequest item("001", "test", "test", "CNY");
    if (item.isEmpty() || !item.isValid())
    {
        std::cerr << "有效参数被拒绝\n";
        return 1;
    }
    if (item.bankId() != "001")
    {
        std::cerr << "银行代码读取错误\n";
        return 1;
    }
    if (item.accountId() != "test")
    {
        std::cerr << "投资者帐号读取错误\n";
        return 1;
    }
    if (item.bankAccount() != "test")
    {
        std::cerr << "银行帐号读取错误\n";
        return 1;
    }
    if (item.currency() != "CNY")
    {
        std::cerr << "币种代码读取错误\n";
        return 1;
    }
    item.setBankPasswordFlag(Aster::BankPasswordFlag::PlainCheck);
    if (item.isValid())
    {
        std::cerr << "无效参数未被拒绝\n";
        return 1;
    }
    item.setBankPasswordFlag(Aster::BankPasswordFlag::PlainCheck);
    item.setBankPassword("test");
    item.setAccountPassword("test");
    item.setAccountPasswordFlag(Aster::BankPasswordFlag::EncryptedCheck);
    if (!item.isValid())
    {
        std::cerr << "口令标志与字段匹配失败\n";
        return 1;
    }
    item.setAccountPassword("");
    if (item.isValid())
    {
        std::cerr << "缺少资金口令时未拒绝\n";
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
