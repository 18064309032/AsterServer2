#pragma once

#include <json/value.h>

#include "asterctpconfig.h"

/**
 * @brief 保存一次行情接入的启动参数。名字服务器优先，行情传输协议由前置地址确定。
 */
class AsterMdConfig : public AsterCtpConfig
{
public:
    /**
     * @brief 创建未指定行情前置的空配置。
     */
    AsterMdConfig() noexcept;

    /**
     * @brief 使用单个行情前置创建配置。
     *
     * @param address 行情前置地址，保留原始值供校验。
     */
    explicit AsterMdConfig(const AsterCtpAddress& address);

    /**
     * @brief 从 JSON 对象读取行情接入配置，缺省的可选字段沿用默认值。
     *
     * @param json market 节点。
     *
     * @throws std::invalid_argument 字段格式错误时指出对应字段。
     */
    explicit AsterMdConfig(const Json::Value& json);

public:
    /**
     * @brief 查询行情接收模式。
     *
     * @return 启用组播时返回 true。
     */
    bool isMulticast() const noexcept;

    /**
     * @brief 设置组播开关。
     *
     * @param multicast 是否启用组播。
     */
    void setMulticast(bool multicast) noexcept;

    /**
     * @brief 从首个行情前置读取传输协议，启动前需先校验整体配置。
     *
     * @return 首个前置使用 UDP 时返回 true，未配置前置时返回 false。
     */
    bool isUdp() const noexcept;

    /**
     * @brief 检查前置及协议、名字服务器、FENS 和路径格式。
     *
     * @return 返回首个配置错误，全部通过时返回无错误对象。
     */
    AsterError validate() const;

    /**
     * @brief 检查当前配置能否通过启动参数校验。
     *
     * @return 全部字段及组合有效时返回 true。
     */
    bool isValid() const;

    /**
     * @brief 检查配置是否处于默认状态。
     *
     * @return 未指定任何地址、目录和 FENS 信息且关闭组播时返回 true。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 清除全部配置，恢复默认构造状态。
     */
    void clear() noexcept;

private:
    bool m_multicast; ///< 是否启用组播。
};
