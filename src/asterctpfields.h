#pragma once

#include <cstddef>
#include <string>
#include <string_view>

namespace Aster
{
    /**
     * @brief 校验 CTP 请求中非空的标识编码，字节上限不包含结束符。
     *
     * @param code 当前调用期间借用的编码。
     * @param maxLength 字段允许的最大字节数。
     *
     * @return 长度有效且未包含 ASCII 空白和控制字符时返回 true。
     */
    bool isValidCtpCode(std::string_view code, std::size_t maxLength) noexcept;

    /**
     * @brief 擦除当前请求所持有的口令内容，调用方负责清理自己的原始输入。
     *
     * @param password 清理后为空的口令字符串。
     */
    void eraseCtpPassword(std::string& password) noexcept;
}
