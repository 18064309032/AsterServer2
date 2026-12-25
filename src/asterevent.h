#pragma once

#include <cstdint>
#include <string>
#include <string_view>

#include "asterdatetime.h"

/**
 * @brief 事件的公共元数据。创建时分配编号并记录本地时间，复制和移动保留原事件身份。
 */
class AsterEvent
{
public:
    enum class Category
    {
        System,    ///< 系统事件。
        Network,   ///< 网络事件。
        Data,      ///< 数据事件。
        Market,    ///< 行情事件。
        Trade,     ///< 交易事件。
        Account,   ///< 账户事件。
        Indicator, ///< 指标事件。
        Strategy,  ///< 策略事件。
        Risk       ///< 风控事件。
    };

public:
    /**
     * @brief 为新事件分配进程内的编号并记录时间。
     */
    AsterEvent();
    virtual ~AsterEvent() = default;

public:
    /**
     * @brief 获取事件编号。
     *
     * @return 从 1 开始的进程内编号，不表示派发顺序。
     */
    std::uint64_t id() const noexcept;

    /**
     * @brief 获取本地创建时间。
     *
     * @return 由事件持有的毫秒级时间，不代表柜台业务时间。
     */
    const AsterDateTime& timestamp() const noexcept;

    /**
     * @brief 将公共元数据格式化为单行文本。
     *
     * @return 包含编号、时间、类别、来源、名称和描述的字符串。
     */
    std::string toString() const;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return 事件类名的只读视图。
     */
    virtual std::string_view name() const noexcept = 0;

    /**
     * @brief 获取事件来源。
     *
     * @return 发送模块名称的只读视图。
     */
    virtual std::string_view source() const noexcept = 0;

    /**
     * @brief 获取事件说明。
     *
     * @return 事件含义的只读视图。
     */
    virtual std::string_view description() const noexcept = 0;

    /**
     * @brief 获取事件所属业务类别。
     *
     * @return 事件类别，与发送模块独立。
     */
    virtual Category category() const noexcept = 0;

private:
    std::uint64_t m_id; ///< 进程内事件编号。
    AsterDateTime m_timestamp; ///< 事件创建时间。
};
