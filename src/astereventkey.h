#pragma once

class AsterEvent;

/**
 * @brief 以模板参数约定事件的负载类型，标识本身不保存投递数据。
 *
 * @tparam Args 按回调参数顺序排列的值类型，无参数事件使用空参数包。
 */
template<typename... Args>
class AsterEventKey
{
    friend class AsterEvent;

private:
    /**
     * @brief 仅允许 AsterEvent 创建具有静态存储期的标识，避免订阅表引用临时对象。
     */
    constexpr AsterEventKey() noexcept = default;

private:
    AsterEventKey(const AsterEventKey&) = delete;
    AsterEventKey& operator=(const AsterEventKey&) = delete;
    AsterEventKey(AsterEventKey&&) = delete;
    AsterEventKey& operator=(AsterEventKey&&) = delete;
};
