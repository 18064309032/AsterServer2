#pragma once

#include <string>

#include <ThostFtdcMdApi.h>

/**
 * @brief 离线替代 SDK，记录请求并由测试显式驱动回报。
 */
class TestMdApi : public CThostFtdcMdApi
{
public:
    /**
     * @brief 初始化空会话。
     */
    TestMdApi();

public:
    /**
     * @brief 获取 SDK 回调入口。
     *
     * @return 仅在注册后有效。
     */
    CThostFtdcMdSpi& spi() const;

    /**
     * @brief 获取最近的请求编号。
     *
     * @return 未登录时为零。
     */
    int requestId() const;

    /**
     * @brief 指定空凭据登录的提交结果。
     *
     * @param status 零表示受理，其他值模拟同步拒绝。
     */
    void setLoginStatus(int status);

    /**
     * @brief 检查释放顺序。
     *
     * @return 先注销再释放时为真。
     */
    bool released() const;

    /**
     * @brief 检查提交的操作及合约。
     *
     * @return 本次测试的请求记录。
     */
    const std::string& requests() const;

public:
    /**
     * @brief 获取测试工厂使用的实例。
     *
     * @return 进程内的测试会话。
     */
    static TestMdApi& instance();

public:
    /**
     * @brief 验证释放前已解除注册。
     */
    void Release() override;

    /**
     * @brief 保留异步连接阶段，等待测试驱动。
     */
    void Init() override;

    /**
     * @brief 无需等待网络线程。
     *
     * @return 固定成功。
     */
    int Join() override;

    /**
     * @brief 禁用同步交易日查询。
     *
     * @return 空字符串。
     */
    const char* GetTradingDay() override;

    /**
     * @brief 前置地址不用于网络连接。
     */
    void RegisterFront(char*) override;

    /**
     * @brief 不使用名字服务。
     */
    void RegisterNameServer(char*) override;

    /**
     * @brief 不使用 FENS。
     */
    void RegisterFensUserInfo(CThostFtdcFensUserInfoField*) override;

    /**
     * @brief 记录回调对象。
     *
     * @param spi 注销时为空。
     */
    void RegisterSpi(CThostFtdcMdSpi* spi) override;

    /**
     * @brief 记录行情订阅。
     *
     * @param codes 原生合约编码。
     * @param count 数量。
     *
     * @return 提交状态。
     */
    int SubscribeMarketData(char** codes, int count) override;

    /**
     * @brief 记录行情退订。
     *
     * @param codes 原生合约编码。
     * @param count 数量。
     *
     * @return 提交状态。
     */
    int UnSubscribeMarketData(char** codes, int count) override;

    /**
     * @brief 记录询价订阅。
     *
     * @param codes 原生合约编码。
     * @param count 数量。
     *
     * @return 提交状态。
     */
    int SubscribeForQuoteRsp(char** codes, int count) override;

    /**
     * @brief 记录询价退订。
     *
     * @param codes 原生合约编码。
     * @param count 数量。
     *
     * @return 提交状态。
     */
    int UnSubscribeForQuoteRsp(char** codes, int count) override;

    /**
     * @brief 分别检查空凭据和显式凭据。
     *
     * @param request 本次请求。
     * @param requestId 请求序号。
     *
     * @return 拒绝指定的测试用户。
     */
    int ReqUserLogin(CThostFtdcReqUserLoginField* request, int requestId) override;

    /**
     * @brief 不使用登出。
     *
     * @return 拒绝未预期的请求。
     */
    int ReqUserLogout(CThostFtdcUserLogoutField*, int) override;

    /**
     * @brief 不使用组播。
     *
     * @return 拒绝未预期的请求。
     */
    int ReqQryMulticastInstrument(CThostFtdcQryMulticastInstrumentField*, int) override;

private:
    /**
     * @brief 记录提交的原生编码。
     *
     * @param operation 操作标识。
     * @param codes 原生编码数组。
     * @param count 数组大小。
     *
     * @return 退订询价时模拟同步失败。
     */
    int record(char operation, char** codes, int count);

private:
    CThostFtdcMdSpi* m_spi; ///< 当前注册的生产代码回调对象。
    int m_requestId; ///< 原始请求编号。
    int m_loginStatus; ///< 空凭据登录的同步提交结果。
    bool m_released; ///< 注销及释放顺序是否正确。
    std::string m_requests; ///< 按提交顺序记录的合约。
};
