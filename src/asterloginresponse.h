#pragma once

#include <string>

#include "asterdate.h"
#include "astertime.h"

/**
 * @brief 交易登录响应，交易日与各交易所时钟独立保存。
 */
class AsterLoginResponse
{
public:
    /**
     * @brief 创建空对象。
     */
    AsterLoginResponse();

public:
    /**
     * @brief 获取交易日。
     *
     * @return 交易日。
     */
    AsterDate tradingDate() const noexcept;

    /**
     * @brief 设置交易日。
     *
     * @param tradingDate 交易日。
     */
    void setTradingDate(AsterDate tradingDate) noexcept;

    /**
     * @brief 获取登录时间。
     *
     * @return 登录时间。
     */
    AsterTime loginTime() const noexcept;

    /**
     * @brief 设置登录时间。
     *
     * @param loginTime 登录时间。
     */
    void setLoginTime(AsterTime loginTime) noexcept;

    /**
     * @brief 获取经纪公司代码。
     *
     * @return 对象持有的只读引用，随对象销毁而失效。
     */
    const std::string& brokerId() const noexcept;

    /**
     * @brief 复制经纪公司代码。
     *
     * @param brokerId 经纪公司代码。
     */
    void setBrokerId(const std::string& brokerId);

    /**
     * @brief 获取用户代码。
     *
     * @return 对象持有的只读引用，随对象销毁而失效。
     */
    const std::string& userId() const noexcept;

    /**
     * @brief 复制用户代码。
     *
     * @param userId 用户代码。
     */
    void setUserId(const std::string& userId);

    /**
     * @brief 获取交易系统名称。
     *
     * @return 对象持有的只读引用，随对象销毁而失效。
     */
    const std::string& systemName() const noexcept;

    /**
     * @brief 复制交易系统名称。
     *
     * @param systemName 交易系统名称。
     */
    void setSystemName(const std::string& systemName);

    /**
     * @brief 获取交易系统版本。
     *
     * @return 对象持有的只读引用，随对象销毁而失效。
     */
    const std::string& systemVersion() const noexcept;

    /**
     * @brief 复制交易系统版本。
     *
     * @param systemVersion 交易系统版本。
     */
    void setSystemVersion(const std::string& systemVersion);

    /**
     * @brief 获取前置编号。
     *
     * @return 前置编号。
     */
    int frontId() const noexcept;

    /**
     * @brief 设置前置编号。
     *
     * @param frontId 前置编号。
     */
    void setFrontId(int frontId) noexcept;

    /**
     * @brief 获取会话编号。
     *
     * @return 会话编号。
     */
    int sessionId() const noexcept;

    /**
     * @brief 设置会话编号。
     *
     * @param sessionId 会话编号。
     */
    void setSessionId(int sessionId) noexcept;

    /**
     * @brief 获取最大报单引用，保留前导零。
     *
     * @return 对象持有的只读引用，随对象销毁而失效。
     */
    const std::string& maxOrderRef() const noexcept;

    /**
     * @brief 复制最大报单引用，保留前导零。
     *
     * @param maxOrderRef 最大报单引用，保留前导零。
     */
    void setMaxOrderRef(const std::string& maxOrderRef);

    /**
     * @brief 获取上期所时间。
     *
     * @return 上期所时间。
     */
    AsterTime shfeTime() const noexcept;

    /**
     * @brief 设置上期所时间。
     *
     * @param shfeTime 上期所时间。
     */
    void setShfeTime(AsterTime shfeTime) noexcept;

    /**
     * @brief 获取大商所时间。
     *
     * @return 大商所时间。
     */
    AsterTime dceTime() const noexcept;

    /**
     * @brief 设置大商所时间。
     *
     * @param dceTime 大商所时间。
     */
    void setDceTime(AsterTime dceTime) noexcept;

    /**
     * @brief 获取郑商所时间。
     *
     * @return 郑商所时间。
     */
    AsterTime czceTime() const noexcept;

    /**
     * @brief 设置郑商所时间。
     *
     * @param czceTime 郑商所时间。
     */
    void setCzceTime(AsterTime czceTime) noexcept;

    /**
     * @brief 获取中金所时间。
     *
     * @return 中金所时间。
     */
    AsterTime ffexTime() const noexcept;

    /**
     * @brief 设置中金所时间。
     *
     * @param ffexTime 中金所时间。
     */
    void setFfexTime(AsterTime ffexTime) noexcept;

    /**
     * @brief 获取能源中心时间。
     *
     * @return 能源中心时间。
     */
    AsterTime ineTime() const noexcept;

    /**
     * @brief 设置能源中心时间。
     *
     * @param ineTime 能源中心时间。
     */
    void setIneTime(AsterTime ineTime) noexcept;

    /**
     * @brief 获取广期所时间。
     *
     * @return 广期所时间。
     */
    AsterTime gfexTime() const noexcept;

    /**
     * @brief 设置广期所时间。
     *
     * @param gfexTime 广期所时间。
     */
    void setGfexTime(AsterTime gfexTime) noexcept;

    /**
     * @brief 检查回报字段的完整性。
     *
     * @return 经纪公司、用户、交易日、登录时间及会话标识完整时为真，交易所时间和最大报单引用允许缺省。
     */
    bool isValid() const noexcept;

    /**
     * @brief 检查是否仍为默认状态。
     *
     * @return 所有字段均为默认值时为真。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 将全部字段恢复为默认值。
     */
    void clear();

private:
    AsterDate m_tradingDate; ///< 交易日。
    AsterTime m_loginTime; ///< 登录时间。
    std::string m_brokerId; ///< 经纪公司代码。
    std::string m_userId; ///< 用户代码。
    std::string m_systemName; ///< 交易系统名称。
    std::string m_systemVersion; ///< 交易系统版本。
    int m_frontId; ///< 前置编号。
    int m_sessionId; ///< 会话编号。
    std::string m_maxOrderRef; ///< 最大报单引用，保留前导零。
    AsterTime m_shfeTime; ///< 上期所时间。
    AsterTime m_dceTime; ///< 大商所时间。
    AsterTime m_czceTime; ///< 郑商所时间。
    AsterTime m_ffexTime; ///< 中金所时间。
    AsterTime m_ineTime; ///< 能源中心时间。
    AsterTime m_gfexTime; ///< 广期所时间。
};
