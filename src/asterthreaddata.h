#pragma once

#include <thread>

class AsterEventEngine;

/**
 * @brief 保存所属线程的标识及其借用的事件引擎，每个线程拥有独立的上下文。
 */
class AsterThreadData final
{
private:
    /**
     * @brief 记录创建线程的标识，初始时不关联事件引擎。
     */
    AsterThreadData() noexcept;

    /**
     * @brief 在线程退出时销毁上下文，事件引擎由其所有者释放。
     */
    ~AsterThreadData();

public:
    /**
     * @brief 读取上下文所属线程的标识。
     *
     * @return 创建该上下文的线程标识。
     */
    std::thread::id threadId() const noexcept;

    /**
     * @brief 判断调用方是否正在所属线程中执行。
     *
     * @return 调用线程与所属线程相同时返回真。
     */
    bool isCurrentThread() const noexcept;

    /**
     * @brief 获取所属线程关联的事件引擎。跨线程读取期间须保持关联稳定且引擎存活。
     *
     * @return 借用的事件引擎指针，未关联时返回空指针。
     */
    AsterEventEngine* eventEngine() const noexcept;

    /**
     * @brief 由所属线程设置关联，变更前须确保其他线程已停止访问该引擎。
     *
     * @param engine 由外部管理的事件引擎，传入空指针解除关联。
     */
    void setEventEngine(AsterEventEngine* engine) noexcept;

public:
    /**
     * @brief 获取当前执行线程的上下文，同一线程内多次调用返回同一实例。
     *
     * @return 借用的线程上下文指针，所属线程退出后失效。
     */
    static AsterThreadData* current() noexcept;

private:
    AsterThreadData(const AsterThreadData&) = delete;
    AsterThreadData& operator=(const AsterThreadData&) = delete;
    AsterThreadData(AsterThreadData&&) = delete;
    AsterThreadData& operator=(AsterThreadData&&) = delete;

private:
    static thread_local AsterThreadData s_current; ///< 当前线程独有的上下文。

    std::thread::id m_threadId; ///< 所属线程标识。
    AsterEventEngine* m_eventEngine; ///< 所属线程关联的事件引擎，不持有所有权。
};
