#pragma once

#include <string>

#include "asterdate.h"
#include "astertypedef.h"

/**
 * @brief 投资者基础资料，证件和联系方式不得直接输出到日志。
 */
class AsterInvestor
{
public:
    /**
     * @brief 创建空对象，枚举默认为未知。
     */
    AsterInvestor();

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
     * @brief 获取投资者分组代码。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& investorGroupId() const noexcept;

    /**
     * @brief 设置投资者分组代码。
     *
     * @param investorGroupId 投资者分组代码。
     */
    void setInvestorGroupId(const std::string& investorGroupId);

    /**
     * @brief 获取投资者名称。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& name() const noexcept;

    /**
     * @brief 设置投资者名称。
     *
     * @param name 投资者名称。
     */
    void setName(const std::string& name);

    /**
     * @brief 获取证件类型。
     *
     * @return 证件类型。
     */
    Aster::IdCardType idCardType() const noexcept;

    /**
     * @brief 设置证件类型。
     *
     * @param idCardType 证件类型。
     */
    void setIdCardType(Aster::IdCardType idCardType) noexcept;

    /**
     * @brief 获取证件号码。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& idCardNumber() const noexcept;

    /**
     * @brief 设置证件号码。
     *
     * @param idCardNumber 证件号码。
     */
    void setIdCardNumber(const std::string& idCardNumber);

    /**
     * @brief 获取活跃标志。
     *
     * @return 活跃标志。
     */
    bool isActive() const noexcept;

    /**
     * @brief 设置活跃标志。
     *
     * @param active 活跃标志。
     */
    void setActive(bool active) noexcept;

    /**
     * @brief 获取联系电话。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& telephone() const noexcept;

    /**
     * @brief 设置联系电话。
     *
     * @param telephone 联系电话。
     */
    void setTelephone(const std::string& telephone);

    /**
     * @brief 获取通讯地址。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& address() const noexcept;

    /**
     * @brief 设置通讯地址。
     *
     * @param address 通讯地址。
     */
    void setAddress(const std::string& address);

    /**
     * @brief 获取开户日期。
     *
     * @return 开户日期。
     */
    AsterDate openDate() const noexcept;

    /**
     * @brief 设置开户日期。
     *
     * @param openDate 开户日期。
     */
    void setOpenDate(const AsterDate& openDate) noexcept;

    /**
     * @brief 获取手机号码。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& mobile() const noexcept;

    /**
     * @brief 设置手机号码。
     *
     * @param mobile 手机号码。
     */
    void setMobile(const std::string& mobile);

    /**
     * @brief 获取手续费率模板代码。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& commissionModelId() const noexcept;

    /**
     * @brief 设置手续费率模板代码。
     *
     * @param commissionModelId 手续费率模板代码。
     */
    void setCommissionModelId(const std::string& commissionModelId);

    /**
     * @brief 获取保证金率模板代码。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& marginModelId() const noexcept;

    /**
     * @brief 设置保证金率模板代码。
     *
     * @param marginModelId 保证金率模板代码。
     */
    void setMarginModelId(const std::string& marginModelId);

    /**
     * @brief 获取报单频率控制标志。
     *
     * @return 报单频率控制标志。
     */
    bool isOrderFrequencyControlled() const noexcept;

    /**
     * @brief 设置报单频率控制标志。
     *
     * @param orderFrequencyControlled 报单频率控制标志。
     */
    void setOrderFrequencyControlled(bool orderFrequencyControlled) noexcept;

    /**
     * @brief 获取开仓量限制标志。
     *
     * @return 开仓量限制标志。
     */
    bool isOpenVolumeLimited() const noexcept;

    /**
     * @brief 设置开仓量限制标志。
     *
     * @param openVolumeLimited 开仓量限制标志。
     */
    void setOpenVolumeLimited(bool openVolumeLimited) noexcept;

    /**
     * @brief 检查经纪公司、投资者及已填分类与代码，允许资料不完整或账户不活跃。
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
    std::string m_investorGroupId;                     ///< 投资者分组代码

    std::string m_name;                                ///< 投资者名称
    Aster::IdCardType m_idCardType;                    ///< 证件类型
    std::string m_idCardNumber;                        ///< 证件号码

    bool m_active;                                     ///< 活跃标志
    std::string m_telephone;                           ///< 联系电话
    std::string m_address;                             ///< 通讯地址
    AsterDate m_openDate;                              ///< 开户日期

    std::string m_mobile;                              ///< 手机号码
    std::string m_commissionModelId;                   ///< 手续费率模板代码
    std::string m_marginModelId;                       ///< 保证金率模板代码

    bool m_orderFrequencyControlled;                   ///< 报单频率控制标志
    bool m_openVolumeLimited;                          ///< 开仓量限制标志
};
