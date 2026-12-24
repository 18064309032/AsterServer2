#pragma once

#include <cstdint>
#include <string>

/**
 * @brief CTP 前置或名字服务器地址，仅校验格式，不解析域名或建立连接。
 */
class AsterCtpAddress
{
public:
    /**
     * @brief 创建协议为空、主机为空、端口为零的空地址。
     */
    AsterCtpAddress();

    /**
     * @brief 解析完整地址，格式无效时保持空地址。
     *
     * @param address 形如 tcp://host:1234 或 udp://[::1]:1234 的地址。
     */
    explicit AsterCtpAddress(const std::string& address);

    /**
     * @brief 保存各地址分量，允许随后修改并通过 isValid() 校验。
     *
     * @param protocol 小写协议名 tcp 或 udp。
     * @param host IPv4、无方括号的 IPv6 或 ASCII 主机名。
     * @param port 端口号，零表示未设置。
     */
    AsterCtpAddress(const std::string& protocol, const std::string& host, std::uint16_t port);

public:
    /**
     * @brief 获取传输协议。
     *
     * @return 当前对象持有的协议字符串，未设置时为空。
     */
    const std::string& protocol() const noexcept;

    /**
     * @brief 更新传输协议。
     *
     * @param protocol 新协议。
     */
    void setProtocol(const std::string& protocol);

    /**
     * @brief 获取主机名或 IP 地址。
     *
     * @return 当前对象持有的主机字符串，IPv6 不含方括号。
     */
    const std::string& host() const noexcept;

    /**
     * @brief 更新主机名或 IP 地址。
     *
     * @param host 不含协议、方括号和端口的主机字符串。
     */
    void setHost(const std::string& host);

    /**
     * @brief 获取端口号。
     *
     * @return 未设置时返回零。
     */
    std::uint16_t port() const noexcept;

    /**
     * @brief 更新端口号。
     *
     * @param port 新端口号，零表示未设置。
     */
    void setPort(std::uint16_t port) noexcept;

    /**
     * @brief 校验协议、主机格式及端口。
     *
     * @return 三个分量均有效时为真。
     */
    bool isValid() const noexcept;

    /**
     * @brief 检查地址是否尚未设置。
     *
     * @return 三个分量均未设置时为真。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 拼接包含协议和端口的完整地址。
     *
     * @return 协议小写，IPv6 带方括号，地址无效时返回空字符串。
     */
    std::string toString() const;

    /**
     * @brief 清空地址的全部分量。
     */
    void clear();

    /**
     * @brief 比较地址的三个分量，主机按原始文本比较。
     *
     * @param other 待比较的地址。
     *
     * @return 协议、主机和端口均相同时为真。
     */
    bool operator==(const AsterCtpAddress& other) const noexcept;

private:
    std::string m_protocol; ///< 传输协议。
    std::string m_host; ///< 主机名或 IP 地址。
    std::uint16_t m_port; ///< 端口号。
};
