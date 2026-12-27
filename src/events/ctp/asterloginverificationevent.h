#pragma once

#include <string_view>
#include <variant>

#include "astererror.h"
#include "asterevent.h"
#include "astertdrecords.h"

/**
 * @brief 登录验证。
 */
class AsterLoginVerificationEvent : public AsterEvent
{
public:
    enum class Kind
    {
        AuthMethod, ///< 认证方式。
        Captcha, ///< 图形验证结果。
        TextMessage ///< 短信发送结果。
    };

public:
    /**
     * @brief 按值保存认证方式。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为响应末条。
     */
    AsterLoginVerificationEvent(
        const AsterTd::RspUserAuthMethod* record,
        const AsterError& error,
        int requestId,
        bool isLast);

    /**
     * @brief 记录图形验证码获取结果，不保存图片。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为响应末条。
     */
    AsterLoginVerificationEvent(
        const AsterTd::RspGenUserCaptcha* record,
        const AsterError& error,
        int requestId,
        bool isLast);

    /**
     * @brief 按值保存短信发送结果。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为响应末条。
     */
    AsterLoginVerificationEvent(
        const AsterTd::RspGenUserText* record,
        const AsterError& error,
        int requestId,
        bool isLast);
    ~AsterLoginVerificationEvent() override = default;

public:
    /**
     * @brief 获取登录验证类型。
     *
     * @return 登录验证类型。
     */
    Kind kind() const noexcept;

    /**
     * @brief 获取认证方式记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::RspUserAuthMethod* authMethod() const noexcept;

    /**
     * @brief 获取图形验证码响应是否包含图片，事件不保存图片。
     *
     * @return 图形验证码响应是否包含图片，事件不保存图片。
     */
    bool captchaAvailable() const noexcept;

    /**
     * @brief 获取短信发送结果记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::RspGenUserText* textMessage() const noexcept;

    /**
     * @brief 获取是否包含柜台记录。
     *
     * @return 是否包含柜台记录。
     */
    bool hasRecord() const noexcept;

    /**
     * @brief 获取响应或回报错误。
     *
     * @return 由事件持有的响应或回报错误只读引用。
     */
    const AsterError& error() const noexcept;

    /**
     * @brief 获取柜台请求编号。
     *
     * @return 柜台请求编号。
     */
    int requestId() const noexcept;

    /**
     * @brief 获取是否为本次响应的末条。
     *
     * @return 是否为本次响应的末条。
     */
    bool isLast() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return AsterLoginVerificationEvent。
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
    Kind m_kind; ///< 登录验证类型。
    std::variant<std::monostate,
                 AsterTd::RspUserAuthMethod,
                 AsterTd::RspGenUserText> m_record; ///< 当前业务记录，空记录使用 monostate。
    bool m_captchaAvailable; ///< 图形验证码响应是否包含图片，事件不保存图片。
    bool m_hasRecord; ///< 是否包含柜台记录。
    AsterError m_error; ///< 响应或回报错误。
    int m_requestId; ///< 柜台请求编号。
    bool m_isLast; ///< 是否为本次响应的末条。
};
