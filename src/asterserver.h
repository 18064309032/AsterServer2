#pragma once

#include <memory>

#include "astererror.h"

class AsterCtpAddress;
class AsterMarket;
class AsterMarketEngine;

/**
 * @brief 在应用主线程管理行情接入和业务引擎，先于应用销毁。
 */
class AsterServer
{
public:
    /**
     * @brief 创建持有行情接口和市场缓存的行情引擎。
     */
    AsterServer();

    /**
     * @brief 停止服务并释放行情引擎。
     */
    ~AsterServer();

public:
    /**
     * @brief 启动行情引擎，由引擎管理前置连接和登录。
     *
     * @param address 行情前置地址。
     *
     * @return 同步启动结果，登录结果由 MdLoginFinished 通知。
     */
    AsterError start(const AsterCtpAddress& address);

    /**
     * @brief 停止行情处理并释放柜台会话，可重复调用。
     */
    void stop();

    /**
     * @brief 读取行情引擎当前的市场缓存。
     *
     * @return 服务存续期间有效的只读引用，资料更新后须重新查询内部对象。
     */
    const AsterMarket& market() const noexcept;

private:
    AsterServer(const AsterServer&) = delete;
    AsterServer& operator=(const AsterServer&) = delete;
    AsterServer(AsterServer&&) = delete;
    AsterServer& operator=(AsterServer&&) = delete;

private:
    std::unique_ptr<AsterMarketEngine> m_marketEngine; ///< 管理行情接入及市场状态。
};
