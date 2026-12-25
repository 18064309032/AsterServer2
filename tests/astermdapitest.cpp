#include <iostream>
#include <type_traits>
#include <vector>

#include "astereventengine.h"
#include "astermdapi.h"
#include "astermdspi.h"

/**
 * @brief 离线检查初始状态、错误输入及重复停止。
 *
 * @param argc 启动参数数量。
 * @param argv 主程序的启动参数。
 *
 * @return 检查通过返回零，失败时输出原因并返回一。
 */
int main(int argc, char* argv[])
{
    static_assert(!std::is_default_constructible_v<AsterMdApi>);
    AsterEventEngine engine(argc, argv);
    AsterMdSpi spi;
    AsterMdApi api(&engine, &spi);
    if (api.isInitialized() || AsterMdApi::version().empty())
    {
        std::cerr << "初始行情状态或 SDK 版本错误\n";
        return 1;
    }
    if (!api.init(AsterCtpAddress("")) || !api.init(AsterCtpAddress("tcp://:1234")) || !api.init(AsterCtpAddress("tcp://localhost:65536")) ||
        !api.init(AsterCtpAddress("tcp://localhost:0")) || !api.init(AsterCtpAddress("tcp://localhost:1234x")))
    {
        std::cerr << "非法前置地址未被拒绝\n";
        return 1;
    }
    if (api.subscribe(std::vector<std::string>()).message() != "行情合约数量无效" ||
        api.subscribe(std::string("MA\0X", 4)).message() != "原生合约编码无效" ||
        api.subscribe(std::string(sizeof(TThostFtdcInstrumentIDType), 'x')).message() != "原生合约编码无效")
    {
        std::cerr << "合约编码校验异常\n";
        return 1;
    }
    api.release();
    api.release();
    if (api.isInitialized())
    {
        std::cerr << "重复断开后状态异常\n";
        return 1;
    }
    return 0;
}
