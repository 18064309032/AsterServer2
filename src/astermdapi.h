#pragma once

#include <memory>
#include <thread>
#include <string>
#include <vector>

#include <ThostFtdcMdApi.h>

#include "asterctpaddress.h"
#include "asterdate.h"
#include "astererror.h"
#include "astereventkey.h"
#include "astertypedef.h"

class AsterMulticastInstrument;
class AsterTick;

/**
 * @brief 由服务独占的 CTP 行情接口。应用先创建后销毁，所有实例接口限构造它的应用主线程使用。
 * SDK 回调只投递自有快照。跨线程访问会话时抛出逻辑错误。
 */
class AsterMdApi : private CThostFtdcMdSpi
{
public:
    /**
     * @brief 创建未启动的行情接口。
     */
    AsterMdApi();

    /**
     * @brief 在应用主线程停止会话并释放 SDK 实例。
     */
    ~AsterMdApi();

public:
    /**
     * @brief 使用默认流文件目录启动行情前置连接。
     *
     * @param address 前置地址，配置名字服务器时优先使用名字服务器。
     *
     * @return 成功表示连接已启动，连接成功后投递 MdConnected。
     */
    AsterError start(const AsterCtpAddress& address);

    /**
     * @brief 在应用主线程启动行情，首次连接及重连成功后均由调用方显式登录。
     *
     * @param address 前置地址，协议决定是否启用 UDP。
     * @param flowPath SDK 流文件目录，空字符串表示默认目录。
     * @param multicast 是否启用组播。
     *
     * @return 重复启动、配置无效或创建失败时返回错误。
     */
    AsterError start(const AsterCtpAddress& address, const std::string& flowPath, bool multicast = false);

    /**
     * @brief 在主线程注销回调并释放行情会话，可重复调用。
     */
    void stop();

    /**
     * @brief 检查行情接口是否已启动。
     *
     * @return 等待连接、登录及重连期间均为真。
     */
    bool isRunning() const;

    /**
     * @brief 启动前配置名字服务器。
     *
     * @param address 有效的名字服务器地址，空地址取消配置。
     *
     * @return 已启动或地址无效时返回错误。
     */
    AsterError setNameServer(const AsterCtpAddress& address);

    /**
     * @brief 启动前配置名字服务器的 FENS 用户信息。
     *
     * @param brokerId 经纪公司编码。
     * @param userId 用户编码。
     * @param loginMode 交易或转账登录模式。
     *
     * @return 已启动、编码无效或登录模式未知时返回错误。
     */
    AsterError setFensUserInfo(const std::string& brokerId, const std::string& userId, Aster::LoginMode loginMode);

    /**
     * @brief 使用空凭据提交行情登录请求，是否允许由前置决定。
     *
     * @return 提交失败时直接返回错误，成功提交后由 AsterEvent::MdLoginFinished 通知结果。
     */
    AsterError login();

    /**
     * @brief 在已连接且未登录时提交异步行情登录请求。
     *
     * @param brokerId 经纪公司编码，最多 10 字节。
     * @param userId 用户编码，最多 15 字节。
     * @param password 密码，最多 40 字节。凭据仅用于本次请求。
     *
     * @return 参数含空字符、超长、状态不符或提交失败时直接返回错误，不触发 AsterEvent::MdLoginFinished。
     *         提交成功后由 AsterEvent::MdLoginFinished 通知登录结果，断线重连后须重新提交。
     */
    AsterError login(const std::string& brokerId, const std::string& userId, const std::string& password);

    /**
     * @brief 提交登出请求，成功后保留网络连接。
     *
     * @return 同步提交结果，柜台结果通过 AsterEvent::MdLogoutFinished 通知。
     */
    AsterError logout();

    /**
     * @brief 读取会话状态快照。
     *
     * @return 当前会话状态。
     */
    Aster::CtpState state() const;

    /**
     * @brief 查询前置连接状态。
     *
     * @return 网络已连接时为 true，包括等待登录期间。
     */
    bool isConnected() const;

    /**
     * @brief 查询行情登录状态。
     *
     * @return 登录成功且连接有效时为 true。
     */
    bool isLoggedIn() const;

    /**
     * @brief 读取当前会话的交易日。
     *
     * @return 登录回报的交易日，未登录时为无效日期。
     */
    AsterDate tradingDate() const;

    /**
     * @brief 登录成功后订阅行情。
     *
     * @param code 原生合约编码。
     *
     * @return 提交结果，实际处理结果由 AsterEvent::MdSubscribed 通知。
     */
    AsterError subscribe(const std::string& code);

    /**
     * @brief 登录成功后批量订阅行情。
     *
     * @param codes 非空原生合约编码列表。
     *
     * @return 提交结果，实际处理结果由 AsterEvent::MdSubscribed 通知。
     */
    AsterError subscribe(const std::vector<std::string>& codes);

    /**
     * @brief 登录成功后退订行情。
     *
     * @param code 原生合约编码。
     *
     * @return 提交结果，实际处理结果由 AsterEvent::MdUnsubscribed 通知。
     */
    AsterError unsubscribe(const std::string& code);

    /**
     * @brief 登录成功后批量退订行情。
     *
     * @param codes 非空原生合约编码列表。
     *
     * @return 提交结果，实际处理结果由 AsterEvent::MdUnsubscribed 通知。
     */
    AsterError unsubscribe(const std::vector<std::string>& codes);

    /**
     * @brief 登录成功后订阅询价。
     *
     * @param code 原生合约编码。
     *
     * @return 提交结果，实际处理结果由 AsterEvent::MdForQuoteSubscribed 通知。
     */
    AsterError subscribeForQuote(const std::string& code);

    /**
     * @brief 登录成功后批量订阅询价。
     *
     * @param codes 非空原生合约编码列表。
     *
     * @return 提交结果，实际处理结果由 AsterEvent::MdForQuoteSubscribed 通知。
     */
    AsterError subscribeForQuote(const std::vector<std::string>& codes);

    /**
     * @brief 登录成功后退订询价。
     *
     * @param code 原生合约编码。
     *
     * @return 提交结果，实际处理结果由 AsterEvent::MdForQuoteUnsubscribed 通知。
     */
    AsterError unsubscribeForQuote(const std::string& code);

    /**
     * @brief 登录成功后批量退订询价。
     *
     * @param codes 非空原生合约编码列表。
     *
     * @return 提交结果，实际处理结果由 AsterEvent::MdForQuoteUnsubscribed 通知。
     */
    AsterError unsubscribeForQuote(const std::vector<std::string>& codes);

    /**
     * @brief 查询指定组播主题的全部合约。
     *
     * @param topicId 组播主题编号。
     *
     * @return 提交结果，逐条回报由 MdMulticastInstrumentQueried 通知。
     */
    AsterError queryMulticastInstruments(int topicId);

    /**
     * @brief 查询指定主题中的原生合约，同一时间允许一个查询。
     *
     * @param topicId 组播主题编号。
     * @param code 原生合约编码，空字符串表示全部。
     *
     * @return 提交失败直接返回错误，成功后等待最后一条响应。
     */
    AsterError queryMulticastInstruments(int topicId, const std::string& code);

public:
    /**
     * @brief 读取行情 SDK 版本。
     *
     * @return 版本字符串。
     */
    static std::string version();

private:
    /**
     * @brief 拒绝从构造线程外访问会话，误用时抛出逻辑错误。
     */
    void checkThread() const;

private:
    /**
     * @brief 确认连接后再通知服务，由服务决定登录时机。
     */
    void onConnected();

    /**
     * @brief 清除会话状态并结束在途请求。
     *
     * @param reason 断线原因码。
     */
    void onDisconnected(int reason);

    /**
     * @brief 忽略断线后到达的心跳警告。
     *
     * @param seconds 距上次接收数据的秒数。
     */
    void onHeartbeatWarning(int seconds);

    /**
     * @brief 核对在途登录请求，成功后保存登出所需信息。
     *
     * @param requestId 登录请求编号。
     * @param date 柜台交易日。
     * @param brokerId 回报的经纪公司编码。
     * @param userId 回报的用户编码。
     * @param error 登录结果。
     */
    void onLoginFinished(int requestId, AsterDate date, std::string brokerId, std::string userId, AsterError error);

    /**
     * @brief 登出成功后保留前置连接。
     *
     * @param requestId 登出请求编号。
     * @param error 登出结果。
     */
    void onLogoutFinished(int requestId, AsterError error);

    /**
     * @brief 仅转发当前组播查询的结果。
     *
     * @param snapshot 合约快照，结束时可为空。
     * @param error 查询错误。
     * @param requestId 查询请求编号。
     * @param isLast 是否结束。
     */
    void onMulticastInstrumentQueried(AsterMulticastInstrument snapshot, AsterError error, int requestId, bool isLast);

    /**
     * @brief 将通用错误交给对应的请求处理流程。
     *
     * @param error 柜台错误。
     * @param requestId 请求编号。
     * @param isLast 是否最后一条。
     */
    void onError(AsterError error, int requestId, bool isLast);

    /**
     * @brief 仅向已登录会话转发订退响应。
     *
     * @param event 订退事件标识。
     * @param code 原生合约编码。
     * @param error 响应结果。
     * @param isLast 是否最后一条。
     */
    void onSubscription(const AsterEventKey<std::string, AsterError, bool>& event, std::string code, AsterError error, bool isLast);

    /**
     * @brief 仅在已登录时发布五档行情。
     *
     * @param tick 队列任务持有的快照，发布时移交所有权。
     */
    void onTickReceived(AsterTick& tick);

    /**
     * @brief 仅在已登录时发布询价。
     *
     * @param code 原生合约编码。
     */
    void onForQuoteReceived(std::string code);

private:
    /**
     * @brief 更新连接状态并通知调用方。
     */
    void OnFrontConnected() override;

    /**
     * @brief 清空当前登录状态。
     *
     * @param reason 断线原因。
     */
    void OnFrontDisconnected(int reason) override;

    /**
     * @brief 转发心跳警告。
     *
     * @param seconds 超时秒数。
     */
    void OnHeartBeatWarning(int seconds) override;

    /**
     * @brief 处理登录响应。
     *
     * @param login 回报数据。
     * @param info 响应信息。
     * @param requestId 请求编号。
     * @param isLast 是否为最后一条响应。
     */
    void OnRspUserLogin(CThostFtdcRspUserLoginField* login,
                        CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 处理登出结果。
     *
     * @param logout 登出回报。
     * @param info 响应信息。
     * @param requestId 请求编号。
     * @param isLast 是否为最后一条响应。
     */
    void OnRspUserLogout(CThostFtdcUserLogoutField* logout, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 投递组播合约的独立字段快照。
     *
     * @param instrument 组播合约，查询结束时可为空。
     * @param info 响应信息。
     * @param requestId 请求编号。
     * @param isLast 是否为最后一条响应。
     */
    void OnRspQryMulticastInstrument(CThostFtdcMulticastInstrumentField* instrument,
                                     CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 处理通用错误响应。
     *
     * @param info 响应信息。
     * @param requestId 请求编号。
     * @param isLast 是否为最后一条响应。
     */
    void OnRspError(CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 处理订阅行情响应。
     *
     * @param instrument 回报数据。
     * @param info 响应信息。
     * @param requestId 请求编号。
     * @param isLast 是否为最后一条响应。
     */
    void OnRspSubMarketData(CThostFtdcSpecificInstrumentField* instrument,
                            CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 处理退订行情响应。
     *
     * @param instrument 回报数据。
     * @param info 响应信息。
     * @param requestId 请求编号。
     * @param isLast 是否为最后一条响应。
     */
    void OnRspUnSubMarketData(CThostFtdcSpecificInstrumentField* instrument,
                              CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 处理订阅询价响应。
     *
     * @param instrument 回报数据。
     * @param info 响应信息。
     * @param requestId 请求编号。
     * @param isLast 是否为最后一条响应。
     */
    void OnRspSubForQuoteRsp(CThostFtdcSpecificInstrumentField* instrument,
                             CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 处理退订询价响应。
     *
     * @param instrument 回报数据。
     * @param info 响应信息。
     * @param requestId 请求编号。
     * @param isLast 是否为最后一条响应。
     */
    void OnRspUnSubForQuoteRsp(CThostFtdcSpecificInstrumentField* instrument,
                               CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 转换五档行情。
     *
     * @param marketData 原始行情。
     */
    void OnRtnDepthMarketData(CThostFtdcDepthMarketDataField* marketData) override;

    /**
     * @brief 转发询价合约编码。
     *
     * @param quote 询价通知。
     */
    void OnRtnForQuoteRsp(CThostFtdcForQuoteRspField* quote) override;

private:
    /**
     * @brief 在 SDK 回调返回前将柜台错误描述从 GBK 转为 UTF-8。
     *
     * @param info 当前回调内有效的错误信息，可为空。
     *
     * @return 无错误信息或错误码为零时返回成功。
     */
    static AsterError responseError(const CThostFtdcRspInfoField* info);

    /**
     * @brief 转换 CTP 行情中的缺省浮点数。
     *
     * @param value 原始字段值。
     *
     * @return 有效数值或 NaN。
     */
    static double number(double value) noexcept;

private:
    AsterMdApi(const AsterMdApi&) = delete;
    AsterMdApi& operator=(const AsterMdApi&) = delete;
    AsterMdApi(AsterMdApi&&) = delete;
    AsterMdApi& operator=(AsterMdApi&&) = delete;

private:
    const std::thread::id m_ownerThread; ///< 构造和操作接口实例的主线程。
    CThostFtdcMdApi* m_api; ///< 由 Release 释放的 SDK 实例。
    std::shared_ptr<const AsterCtpAddress> m_session; ///< 每次启动独立持有前置地址，排队任务只保留弱引用。
    AsterCtpAddress m_nameServer; ///< 优先使用的名字服务器地址。
    std::string m_registeredAddress; ///< SDK 注册期间保持有效的可写地址缓冲区。
    CThostFtdcFensUserInfoField m_fensUserInfo; ///< FENS 用户信息，未配置时为空。

    std::string m_brokerId; ///< 当前登录的经纪公司编码。
    std::string m_userId; ///< 当前登录用户编码。

    Aster::CtpState m_state; ///< 网络及登录状态。
    AsterDate m_tradingDate; ///< 登录成功后有效的交易日。
    int m_requestId; ///< 柜台请求序号。
    int m_logoutRequestId; ///< 在途登出请求编号，零表示空闲。
    int m_multicastRequestId; ///< 在途组播查询编号，零表示空闲。
};
