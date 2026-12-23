#pragma once

#include <string>

#include "astertypedef.h"

/**
 * @brief 撤单和改单请求，仅描述操作，不向交易接口发送请求。
 */
class AsterOrderAction
{
public:
    /**
     * @brief 创建空对象，枚举默认为未知，浮点字段默认为 NaN。
     */
    AsterOrderAction();

public:
    /**
     * @brief 获取经纪公司代码。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& brokerId() const noexcept;

    /**
     * @brief 设置经纪公司代码。
     *
     * @param brokerId 经纪公司代码。
     */
    void setBrokerId(const std::string& brokerId);

    /**
     * @brief 获取投资者代码。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& investorId() const noexcept;

    /**
     * @brief 设置投资者代码。
     *
     * @param investorId 投资者代码。
     */
    void setInvestorId(const std::string& investorId);

    /**
     * @brief 获取用户代码。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& userId() const noexcept;

    /**
     * @brief 设置用户代码。
     *
     * @param userId 用户代码。
     */
    void setUserId(const std::string& userId);

    /**
     * @brief 获取投资单元代码。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& investUnitId() const noexcept;

    /**
     * @brief 设置投资单元代码。
     *
     * @param investUnitId 投资单元代码。
     */
    void setInvestUnitId(const std::string& investUnitId);

    /**
     * @brief 获取交易所编码。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& exchangeCode() const noexcept;

    /**
     * @brief 设置交易所编码。
     *
     * @param exchangeCode 交易所编码。
     */
    void setExchangeCode(const std::string& exchangeCode);

    /**
     * @brief 获取标准合约编码。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& instrumentCode() const noexcept;

    /**
     * @brief 设置标准合约编码。
     *
     * @param instrumentCode 标准合约编码。
     */
    void setInstrumentCode(const std::string& instrumentCode);

    /**
     * @brief 获取报单引用。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& orderRef() const noexcept;

    /**
     * @brief 设置报单引用。
     *
     * @param orderRef 报单引用。
     */
    void setOrderRef(const std::string& orderRef);

    /**
     * @brief 获取交易所报单编号。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& orderSysId() const noexcept;

    /**
     * @brief 设置交易所报单编号。
     *
     * @param orderSysId 交易所报单编号。
     */
    void setOrderSysId(const std::string& orderSysId);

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
     * @brief 获取请求编号。
     *
     * @return 请求编号。
     */
    int requestId() const noexcept;

    /**
     * @brief 设置请求编号。
     *
     * @param requestId 请求编号。
     */
    void setRequestId(int requestId) noexcept;

    /**
     * @brief 获取报单操作引用。
     *
     * @return 报单操作引用。
     */
    int orderActionRef() const noexcept;

    /**
     * @brief 设置报单操作引用。
     *
     * @param orderActionRef 报单操作引用。
     */
    void setOrderActionRef(int orderActionRef) noexcept;

    /**
     * @brief 获取报单操作标志。
     *
     * @return 报单操作标志。
     */
    Aster::ActionFlag actionFlag() const noexcept;

    /**
     * @brief 设置报单操作标志。
     *
     * @param actionFlag 报单操作标志。
     */
    void setActionFlag(Aster::ActionFlag actionFlag) noexcept;

    /**
     * @brief 获取委托价格。
     *
     * @return 委托价格，缺失时为 NaN。
     */
    double limitPrice() const noexcept;

    /**
     * @brief 设置委托价格。
     *
     * @param limitPrice 委托价格。
     */
    void setLimitPrice(double limitPrice) noexcept;

    /**
     * @brief 获取数量变化。
     *
     * @return 数量变化。
     */
    int volumeChange() const noexcept;

    /**
     * @brief 设置数量变化。
     *
     * @param volumeChange 数量变化。
     */
    void setVolumeChange(int volumeChange) noexcept;

    /**
     * @brief 获取报单回显字段。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& memo() const noexcept;

    /**
     * @brief 设置报单回显字段。
     *
     * @param memo 报单回显字段。
     */
    void setMemo(const std::string& memo);

    /**
     * @brief 获取MAC地址。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& macAddress() const noexcept;

    /**
     * @brief 设置MAC地址。
     *
     * @param macAddress MAC地址。
     */
    void setMacAddress(const std::string& macAddress);

    /**
     * @brief 获取IP地址。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& ipAddress() const noexcept;

    /**
     * @brief 设置IP地址。
     *
     * @param ipAddress IP地址。
     */
    void setIpAddress(const std::string& ipAddress);

    /**
     * @brief 获取接口维护的会话请求计数。
     *
     * @return 接口维护的会话请求计数。
     */
    int sessionRequestSequence() const noexcept;

    /**
     * @brief 设置接口维护的会话请求计数。
     *
     * @param sessionRequestSequence 接口维护的会话请求计数。
     */
    void setSessionRequestSequence(int sessionRequestSequence) noexcept;

    /**
     * @brief 检查标识及至少一套定位信息。撤单不得携带变更，改单须有新价格或数量变化。
     *
     * @return 字段满足上述条件时为真。
     */
    bool isValid() const noexcept;

    /**
     * @brief 检查所有字段是否均为默认值。
     *
     * @return 未填入数据时为真。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 判断是否撤单。
     *
     * @return 符合条件时为真。
     */
    bool isCancel() const noexcept;

    /**
     * @brief 判断是否改单。
     *
     * @return 符合条件时为真。
     */
    bool isModify() const noexcept;

    /**
     * @brief 判断是否具备前置、会话和报单引用。
     *
     * @return 符合条件时为真。
     */
    bool hasSessionOrder() const noexcept;

    /**
     * @brief 判断是否具备交易所代码及非空报单编号，保留编号中的空格。
     *
     * @return 符合条件时为真。
     */
    bool hasExchangeOrder() const noexcept;

    /**
     * @brief 将全部字段恢复为默认值。
     */
    void clear();

private:
    /**
     * @brief 检查业务编码格式。
     *
     * @param code 待检查的编码。
     *
     * @return 非空且无 ASCII 空白和控制字符时为真。
     */
    static bool isValidCode(const std::string& code) noexcept;

private:
    std::string m_brokerId;                            ///< 经纪公司代码
    std::string m_investorId;                          ///< 投资者代码
    std::string m_userId;                              ///< 用户代码
    std::string m_investUnitId;                        ///< 投资单元代码
    std::string m_exchangeCode;                        ///< 交易所编码
    std::string m_instrumentCode;                      ///< 标准合约编码

    std::string m_orderRef;                            ///< 报单引用
    std::string m_orderSysId;                          ///< 交易所报单编号
    int m_frontId;                                     ///< 前置编号
    int m_sessionId;                                   ///< 会话编号
    int m_requestId;                                   ///< 请求编号
    int m_orderActionRef;                              ///< 报单操作引用

    Aster::ActionFlag m_actionFlag;                    ///< 报单操作标志
    double m_limitPrice;                               ///< 委托价格
    int m_volumeChange;                                ///< 数量变化

    std::string m_memo;                                ///< 报单回显字段
    std::string m_macAddress;                          ///< MAC地址
    std::string m_ipAddress;                           ///< IP地址
    int m_sessionRequestSequence;                      ///< 接口维护的会话请求计数
};
