#include <array>
#include <cstdint>
#include <iostream>
#include <string>

#include "asterexchange.h"

/**
 * @brief 校验动态交易所资料、输入边界、值比较和交易所当地时间。
 *
 * @return 全部通过返回零，失败时输出场景并返回非零值。
 */
int main()
{
    const AsterTimeZone shanghai("Asia/Shanghai");
    const AsterTimeZone utc(AsterTimeZone::UTC);
    const AsterExchange exchange("SHFE", "上海期货交易所", shanghai);
    {
        AsterExchange extra = exchange;
        const AsterExchange raw("SHFE", "上海期货交易所", AsterExchange::Property::Normal);
        extra.setProperty(AsterExchange::Property::Normal);
        if (!extra.isValid() ||
            extra.property() != AsterExchange::Property::Normal ||
            extra == exchange ||
            !raw.hasValidDefinition() ||
            raw.isValid() ||
            raw.property() != AsterExchange::Property::Normal)
        {
            std::cerr << "AsterExchange 扩展资料读取或校验失败\n";
            return 1;
        }
        extra.setProperty(static_cast<AsterExchange::Property>(99));
        if (extra.isValid())
        {
            std::cerr << "AsterExchange 未拒绝无效扩展资料\n";
            return 1;
        }
    }
    if (!exchange.isValid() || exchange.code() != "SHFE" || exchange.name() != "上海期货交易所" ||
        exchange.timeZone() != shanghai)
    {
        std::cerr << "交易所基础资料错误\n";
        return 1;
    }

    std::string code("New-Market-123");
    std::string name("New Market");
    const AsterExchange custom(code, name, utc);
    code.clear();
    name.clear();
    if (!custom.isValid() || custom.code() != "New-Market-123" || custom.name() != "New Market" ||
        custom.timeZone() != utc)
    {
        std::cerr << "动态代码或资料所有权错误\n";
        return 1;
    }

    const std::array<AsterExchange, 9> invalid{
        AsterExchange(),
        AsterExchange("", "交易所", utc),
        AsterExchange("A B", "交易所", utc),
        AsterExchange("A\t", "交易所", utc),
        AsterExchange(std::string("A\0B", 3), "交易所", utc),
        AsterExchange("ABC", "", utc),
        AsterExchange("ABC", " \t", utc),
        AsterExchange("ABC", std::string("A\0B", 3), utc),
        AsterExchange("ABC", "交易所", AsterTimeZone())
    };
    for (const AsterExchange& item : invalid)
    {
        if (item.isValid() || !item.code().empty() || !item.name().empty() || item.timeZone().isValid() ||
            item.currentDateTime().isValid() || item != AsterExchange())
        {
            std::cerr << "非法资料未整体拒绝\n";
            return 1;
        }
    }

    if (exchange != AsterExchange("SHFE", "上海期货交易所", shanghai) ||
        exchange == AsterExchange("shfe", exchange.name(), shanghai) ||
        exchange == AsterExchange("SHFE", "其他名称", shanghai) ||
        exchange == AsterExchange("SHFE", exchange.name(), utc))
    {
        std::cerr << "交易所相等比较错误\n";
        return 1;
    }

    const AsterTimeZone fixed = AsterTimeZone::fromSecondsAheadOfUtc(-12600);
    const AsterExchange west("WEST", "西区测试交易所", fixed);
    const std::array<AsterExchange, 3> markets{exchange, custom, west};
    for (const AsterExchange& market : markets)
    {
        const std::int64_t before = AsterDateTime::currentMSecsSinceEpoch();
        const AsterDateTime now = market.currentDateTime();
        const std::int64_t after = AsterDateTime::currentMSecsSinceEpoch();
        if (!now.isValid() || now.timeRepresentation() != market.timeZone() ||
            now.toMSecsSinceEpoch() < before || now.toMSecsSinceEpoch() > after ||
            now.offsetFromUtc() != market.timeZone().offsetFromUtc(now))
        {
            std::cerr << "交易所当地时间错误 " << market.code() << '\n';
            return 1;
        }
    }
    if (west.currentDateTime().offsetFromUtc() != -12600 || custom.currentDateTime().offsetFromUtc() != 0)
    {
        std::cerr << "固定偏移或 UTC 时区错误\n";
        return 1;
    }
    return 0;
}
