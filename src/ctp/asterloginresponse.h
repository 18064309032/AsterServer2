#pragma once

#include <string>

#include "asterdate.h"
#include "astertime.h"

/**
 * @brief 行情和交易共用的登录回报快照。请求上下文和响应错误由接入回调单独传递。
 */
class AsterLoginResponse
{
public:
    /**
     * @brief 复制柜台返回的身份。日期、时刻及会话标识初始未设置。
     *
     * @param brokerCode 回报中的经纪公司代码。
     * @param userId 回报中的用户编号。
     */
    AsterLoginResponse(const std::string& brokerCode, const std::string& userId);

public:
    /**
     * @brief 读取经纪公司代码。
     *
     * @return 经纪公司代码的只读引用，对象销毁后失效。
     */
    const std::string& brokerCode() const noexcept;

    /**
     * @brief 读取登录用户编号。
     *
     * @return 登录用户编号的只读引用，对象销毁后失效。
     */
    const std::string& userId() const noexcept;

    /**
     * @brief 读取柜台交易日。
     *
     * @return 柜台交易日的只读引用，对象销毁后失效。
     */
    const AsterDate& tradingDay() const noexcept;

    /**
     * @brief 设置柜台交易日。
     *
     * @param tradingDay 柜台交易日。
     */
    void setTradingDay(const AsterDate& tradingDay) noexcept;

    /**
     * @brief 读取柜台登录时间。
     *
     * @return 柜台登录时间的只读引用，对象销毁后失效。
     */
    const AsterTime& loginTime() const noexcept;

    /**
     * @brief 设置柜台登录时间。
     *
     * @param loginTime 柜台登录时间。
     */
    void setLoginTime(const AsterTime& loginTime) noexcept;

    /**
     * @brief 读取柜台系统名称。
     *
     * @return 柜台系统名称的只读引用，对象销毁后失效。
     */
    const std::string& systemName() const noexcept;

    /**
     * @brief 设置柜台系统名称。
     *
     * @param systemName 柜台系统名称。
     */
    void setSystemName(const std::string& systemName);

    /**
     * @brief 读取柜台系统版本。
     *
     * @return 柜台系统版本的只读引用，对象销毁后失效。
     */
    const std::string& systemVersion() const noexcept;

    /**
     * @brief 设置柜台系统版本。
     *
     * @param systemVersion 柜台系统版本。
     */
    void setSystemVersion(const std::string& systemVersion);

    /**
     * @brief 读取最大报单引用，保留原始文本。
     *
     * @return 最大报单引用，保留原始文本的只读引用，对象销毁后失效。
     */
    const std::string& maxOrderRef() const noexcept;

    /**
     * @brief 设置最大报单引用，保留原始文本。
     *
     * @param maxOrderRef 最大报单引用，保留原始文本。
     */
    void setMaxOrderRef(const std::string& maxOrderRef);

    /**
     * @brief 读取前置编号，仅在会话标识已设置时有效。
     *
     * @return 前置编号，仅在会话标识已设置时有效。
     */
    int frontId() const noexcept;

    /**
     * @brief 读取会话编号，仅在会话标识已设置时有效。
     *
     * @return 会话编号，仅在会话标识已设置时有效。
     */
    int sessionId() const noexcept;

    /**
     * @brief 读取是否已同时设置前置编号与会话编号。
     *
     * @return 是否已同时设置前置编号与会话编号。
     */
    bool hasSessionIdentity() const noexcept;

    /**
     * @brief 一次记录完整会话标识，不以编号是否为零判断存在性。
     *
     * @param frontId 前置编号。
     * @param sessionId 会话编号。
     */
    void setSessionIdentity(int frontId, int sessionId) noexcept;

    /**
     * @brief 读取上期所时间。
     *
     * @return 登录回报中的上期所时间。
     */
    const AsterTime& shfeTime() const noexcept;

    /**
     * @brief 设置上期所时间。
     *
     * @param time 柜台返回的上期所时间。
     */
    void setShfeTime(const AsterTime& time) noexcept;

    /**
     * @brief 读取大商所时间。
     *
     * @return 登录回报中的大商所时间。
     */
    const AsterTime& dceTime() const noexcept;

    /**
     * @brief 设置大商所时间。
     *
     * @param time 柜台返回的大商所时间。
     */
    void setDceTime(const AsterTime& time) noexcept;

    /**
     * @brief 读取郑商所时间。
     *
     * @return 登录回报中的郑商所时间。
     */
    const AsterTime& czceTime() const noexcept;

    /**
     * @brief 设置郑商所时间。
     *
     * @param time 柜台返回的郑商所时间。
     */
    void setCzceTime(const AsterTime& time) noexcept;

    /**
     * @brief 读取中金所时间。
     *
     * @return 登录回报中的中金所时间。
     */
    const AsterTime& cffexTime() const noexcept;

    /**
     * @brief 设置中金所时间。
     *
     * @param time 柜台返回的中金所时间。
     */
    void setCffexTime(const AsterTime& time) noexcept;

    /**
     * @brief 读取上海国际能源交易中心时间。
     *
     * @return 登录回报中的上海国际能源交易中心时间。
     */
    const AsterTime& ineTime() const noexcept;

    /**
     * @brief 设置上海国际能源交易中心时间。
     *
     * @param time 柜台返回的上海国际能源交易中心时间。
     */
    void setIneTime(const AsterTime& time) noexcept;

    /**
     * @brief 读取广期所时间。
     *
     * @return 登录回报中的广期所时间。
     */
    const AsterTime& gfexTime() const noexcept;

    /**
     * @brief 设置广期所时间。
     *
     * @param time 柜台返回的广期所时间。
     */
    void setGfexTime(const AsterTime& time) noexcept;

private:
    std::string m_brokerCode; ///< 经纪公司代码。
    std::string m_userId; ///< 登录用户编号。
    AsterDate m_tradingDay; ///< 柜台交易日。
    AsterTime m_loginTime; ///< 柜台登录时间。
    std::string m_systemName; ///< 柜台系统名称。
    std::string m_systemVersion; ///< 柜台系统版本。
    std::string m_maxOrderRef; ///< 最大报单引用，保留原始文本。
    int m_frontId; ///< 前置编号，仅在会话标识已设置时有效。
    int m_sessionId; ///< 会话编号，仅在会话标识已设置时有效。
    bool m_hasSessionIdentity; ///< 是否已同时设置前置编号与会话编号。
    AsterTime m_shfeTime; ///< 上期所时间。
    AsterTime m_dceTime; ///< 大商所时间。
    AsterTime m_czceTime; ///< 郑商所时间。
    AsterTime m_cffexTime; ///< 中金所时间。
    AsterTime m_ineTime; ///< 上海国际能源交易中心时间。
    AsterTime m_gfexTime; ///< 广期所时间。
};
