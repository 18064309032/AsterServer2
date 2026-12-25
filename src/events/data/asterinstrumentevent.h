#pragma once

#include <string_view>

#include "asterevent.h"
#include "asterinstrument.h"

/**
 * @brief 合约资料已更新。
 */
class AsterInstrumentEvent : public AsterEvent
{
public:
    /**
     * @brief 保存事件发生时的数据快照。
     *
     * @param instrument 合约资料。
     */
    explicit AsterInstrumentEvent(const AsterInstrument& instrument);
    ~AsterInstrumentEvent() override = default;

public:
    /**
     * @brief 获取合约资料。
     *
     * @return 合约资料。
     */
    const AsterInstrument& instrument() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterInstrumentEvent"。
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
     * @return "合约资料已更新"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Data。
     */
    AsterEvent::Category category() const noexcept override;

private:
    AsterInstrument m_instrument; ///< 合约资料。
};
