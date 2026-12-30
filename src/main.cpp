#include "asterapplication.h"

/**
 * @brief 创建应用程序并运行主循环。
 *
 * @param argc 启动参数数量。
 * @param argv 启动参数数组。
 *
 * @return 主循环退出码。
 */
int main(int argc, char** argv)
{
    AsterApplication app(argc, argv);
    return app.exec();
}
