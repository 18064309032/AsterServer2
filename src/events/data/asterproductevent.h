#pragma once

#include <string_view>

#include "asterevent.h"
#include "asterproduct.h"

/**
 * @brief 品种资料已更新。
 */
class AsterProductEvent : public AsterEvent
{
public:
    /**
     * @brief 保存事件发生时的数据快照。
     *
     * @param product 品种资料。
     */
    explicit AsterProductEvent(const AsterProduct& product);
    ~AsterProductEvent() override = default;

public:
    /**
     * @brief 获取品种资料。
     *
     * @return 品种资料。
     */
    const AsterProduct& product() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterProductEvent"。
     */
    std::string_view name() const noexcept override;

    /**
     * @brief 获取发布引擎名称。
     *
     * @return "AsterDataEngine"。
     */
    std::string_view source() const noexcept override;

    /**
     * @brief 获取事件说明。
     *
     * @return "品种资料已更新"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Data。
     */
    AsterEvent::Category category() const noexcept override;

private:
    AsterProduct m_product; ///< 品种资料。
};
