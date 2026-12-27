#pragma once

#include <string_view>

#include "astererror.h"
#include "asterevent.h"
#include "asterloginresponse.h"

/**
 * @brief 行情和交易会话状态。交易登录响应不代表账户已同步。
 */
class AsterCtpStateEvent : public AsterEvent
{
public:
    enum class State
    {
        MdConnected, ///< 行情前置已连接。
        MdDisconnected, ///< 行情前置已断开。
        MdLoggedIn, ///< 行情已登录。
        MdLoggedOut, ///< 行情已登出。
        MdReady, ///< 行情已就绪。
        TdConnected, ///< 交易前置已连接。
        TdDisconnected, ///< 交易前置已断开。
        TdAuthenticated, ///< 交易认证已通过。
        TdLoggedIn, ///< 交易已登录。
        TdLoggedOut, ///< 交易已登出。
        TdReady, ///< 交易已就绪。
        TdAuthenticationFailed, ///< 交易认证失败。
        TdLoginFailed, ///< 交易登录失败。
        TdLogoutFailed, ///< 交易登出失败。
        TdAuthenticating, ///< 认证响应尚未结束。
        TdLoggingIn, ///< 登录响应尚未结束。
        TdLoggingOut, ///< 登出响应尚未结束。
        TdLoginIncomplete ///< 登录响应结束但会话资料不完整。
    };

    enum class Front
    {
        Connected, ///< 交易前置已连接。
        Disconnected ///< 交易前置已断开。
    };

    enum class Response
    {
        Authenticate, ///< 客户端认证。
        Logout ///< 登出。
    };

public:
    /**
     * @brief 保存业务引擎已确认的状态。
     *
     * @param state 行情或交易状态。
     */
    explicit AsterCtpStateEvent(State state);

    /**
     * @brief 保存交易前置连接通知。
     *
     * @param front 连接或断开。
     * @param reason 断线原因码，连接时传零。
     */
    AsterCtpStateEvent(Front front, int reason);

    /**
     * @brief 保存认证或登出响应。
     *
     * @param response 请求操作。
     * @param error 本次响应错误。
     * @param requestId 当前会话的柜台请求编号。
     * @param isLast 是否为本次响应末条。
     */
    AsterCtpStateEvent(Response response, const AsterError& error, int requestId, bool isLast);

    /**
     * @brief 复制交易登录响应，只有无错的末条且会话完整时才标记登录成功。
     *
     * @param login 构造期间借用的登录响应，可为空。
     * @param error 本次响应错误。
     * @param requestId 当前会话的柜台请求编号。
     * @param isLast 是否为本次响应末条。
     */
    AsterCtpStateEvent(const AsterLoginResponse* login, const AsterError& error, int requestId, bool isLast);
    ~AsterCtpStateEvent() override = default;

public:
    /**
     * @brief 获取当前接口状态。
     *
     * @return 当前接口状态。
     */
    State state() const noexcept;

    /**
     * @brief 获取断线原因码。
     *
     * @return 仅交易前置断开时有效。
     */
    int reason() const noexcept;

    /**
     * @brief 获取登录记录存在标志。
     *
     * @return 登录记录存在标志。
     */
    bool hasLoginResponse() const noexcept;

    /**
     * @brief 获取登录响应。
     *
     * @return 由事件持有，须先检查 hasLoginResponse()。
     */
    const AsterLoginResponse& loginResponse() const noexcept;

    /**
     * @brief 获取响应错误。
     *
     * @return 由事件持有的响应错误只读引用。
     */
    const AsterError& error() const noexcept;

    /**
     * @brief 获取柜台请求编号。
     *
     * @return 柜台请求编号。
     */
    int requestId() const noexcept;

    /**
     * @brief 获取末条标志。
     *
     * @return 仅查询响应使用，空记录也可能是末条。
     */
    bool isLast() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return AsterCtpStateEvent。
     */
    std::string_view name() const noexcept override;

    /**
     * @brief 获取事件来源。
     *
     * @return 实际发布接口或引擎的名称。
     */
    std::string_view source() const noexcept override;

    /**
     * @brief 获取事件说明。
     *
     * @return 当前事件的业务含义。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return 所属业务类别。
     */
    Category category() const noexcept override;

private:
    State m_state; ///< 当前接口状态。
    bool m_fromApi; ///< 交易接口直接发布标志。
    int m_reason; ///< 断线原因码。
    bool m_hasLoginResponse; ///< 登录记录存在标志。
    AsterLoginResponse m_loginResponse; ///< 登录响应。
    AsterError m_error; ///< 响应错误。
    int m_requestId; ///< 柜台请求编号。
    bool m_isLast; ///< 末条标志。
};
