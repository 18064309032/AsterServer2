#include "asterdataengine.h"
#include "astereventengine.h"

/**
 * @brief 创建事件引擎并运行主循环。
 *
 * @param argc 启动参数数量。
 * @param argv 启动参数数组。
 *
 * @return 主循环退出码。
 */
int main(int argc, char** argv)
{
    AsterEventEngine eventEngine(argc, argv);
    AsterDataEngine dataEngine(&eventEngine);

    return eventEngine.exec();
}
