#pragma once

#include <functional>

/**
 * @brief 绑定一个接收对象及其处理某种事件的成员函数。
 */
class AsterEventSubscription
{
public:
    /**
     * @brief 创建订阅，调用方保证对象和方法均非空。
     *
     * @param object 借用的接收对象，须存活至退订且正在执行的回调结束。
     * @param method 接收指定事件常量引用的成员函数。
     */
    template<typename T, typename Event>
    AsterEventSubscription(T* object, void (T::*method)(const Event&))
        : m_object(object),
          m_callback(std::bind_front(&AsterEventSubscription::deliver<T, Event>, object, method))
    {
    }

    /**
     * @brief 获取接收对象地址，用于查重和退订。
     *
     * @return 创建订阅时传入的对象地址。
     */
    const void* object() const noexcept;

    /**
     * @brief 同步调用已绑定的事件处理函数。
     *
     * @param event 非空事件指针，实际类型须与订阅类型一致，回调期间有效。
     */
    void invoke(const void* event) const;

private:
    /**
     * @brief 按订阅时推导出的类型还原事件。
     *
     * @param object 接收对象。
     * @param method 成员函数。
     * @param event 当前派发的只读快照。
     */
    template<typename T, typename Event>
    static void deliver(T* object, void (T::*method)(const Event&), const void* event)
    {
        (object->*method)(*static_cast<const Event*>(event));
    }

private:
    const void* m_object; ///< 借用的接收对象地址。
    std::function<void(const void*)> m_callback; ///< 已绑定接收对象和成员函数的回调。
};
