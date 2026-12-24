#include <iostream>
#include <type_traits>
#include <vector>

#include "astermdapi.h"

/**
 * @brief 离线检查初始状态、错误输入、未登录请求及重复断开。
 *
 * @return 检查通过返回零，失败时输出原因并返回一。
 */
int main()
{
    static_assert(std::is_default_constructible_v<AsterMdApi>);
    AsterMdApi api;
    if (api.state() != Aster::CtpState::Disconnected || api.isConnected() ||
        api.isLoggedIn() || api.tradingDate().isValid() || AsterMdApi::version().empty())
    {
        std::cerr << "初始行情状态或 SDK 版本错误\n";
        return 1;
    }
    if (!api.start(AsterCtpAddress("")) || !api.start(AsterCtpAddress("tcp://:1234")) || !api.start(AsterCtpAddress("tcp://localhost:65536")) ||
        !api.start(AsterCtpAddress("tcp://localhost:0")) || !api.start(AsterCtpAddress("tcp://localhost:1234x")))
    {
        std::cerr << "非法前置地址未被拒绝\n";
        return 1;
    }
    if (api.login().message() != "行情前置尚未连接" ||
        api.login("9999", "user", "test").message() != "行情前置尚未连接" ||
        api.state() != Aster::CtpState::Disconnected)
    {
        std::cerr << "未连接时应拒绝行情登录并保持断开状态\n";
        return 1;
    }
    if (api.login(std::string(11, 'a'), "", "").message() != "行情经纪公司编码无效" ||
        api.login("", std::string(16, 'b'), "").message() != "行情用户编码无效" ||
        api.login("", "", std::string(41, 'c')).message() != "行情密码无效" ||
        api.login("", "", std::string("a\0b", 3)).message() != "行情密码无效")
    {
        std::cerr << "行情登录凭据校验异常\n";
        return 1;
    }
    const std::vector<std::string> codes{"MA705", "rb2705"};
    if (!api.subscribe("MA705") || !api.unsubscribe(codes) || !api.subscribeForQuote(codes) ||
        !api.unsubscribeForQuote("MA705") || !api.subscribe(codes) || !api.unsubscribe("MA705") ||
        !api.subscribeForQuote("MA705") || !api.unsubscribeForQuote(codes))
    {
        std::cerr << "未登录时应拒绝所有订退请求\n";
        return 1;
    }
    if (api.subscribe(std::vector<std::string>()).message() != "行情合约数量无效" ||
        api.subscribe(std::string("MA\0X", 4)).message() != "原生合约编码无效" ||
        api.subscribe(std::string(sizeof(TThostFtdcInstrumentIDType), 'x')).message() != "原生合约编码无效")
    {
        std::cerr << "合约编码校验异常\n";
        return 1;
    }
    api.stop();
    api.stop();
    if (api.state() != Aster::CtpState::Disconnected)
    {
        std::cerr << "重复断开后状态异常\n";
        return 1;
    }
    return 0;
}
