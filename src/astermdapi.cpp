#include <cmath>
#include <cstring>
#include <functional>
#include <limits>
#include <stdexcept>
#include <utility>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <trantor/utils/Logger.h>

#include "asterapplication.h"
#include "asterevent.h"
#include "astermulticastinstrument.h"
#include "astertick.h"
#include "astertimezone.h"

#include "astermdapi.h"

AsterMdApi::AsterMdApi()
    : m_ownerThread(std::this_thread::get_id())
    , m_api(nullptr)
    , m_session()
    , m_nameServer()
    , m_registeredAddress()
    , m_fensUserInfo()
    , m_brokerId()
    , m_userId()
    , m_state(Aster::CtpState::Disconnected)
    , m_tradingDate()
    , m_requestId(0)
    , m_logoutRequestId(0)
    , m_multicastRequestId(0)
{
}

AsterMdApi::~AsterMdApi()
{
    stop();
}

AsterError AsterMdApi::start(const AsterCtpAddress& address)
{
    return start(address, std::string(), false);
}

AsterError AsterMdApi::start(const AsterCtpAddress& address, const std::string& flowPath, bool multicast)
{
    if (!address.isValid() || flowPath.find('\0') != std::string::npos)
    {
        return AsterError(-1, "行情前置地址或流文件目录无效");
    }
    if (!asterApp.isCurrentThread())
    {
        return AsterError(-1, "行情接口必须在主线程启动");
    }
    checkThread();
    if (m_api)
    {
        return AsterError(-1, "行情接口已启动");
    }
    m_session = std::make_shared<const AsterCtpAddress>(address);
    m_registeredAddress = m_nameServer.isEmpty() ? m_session->toString() : m_nameServer.toString();
    m_api = CThostFtdcMdApi::CreateFtdcMdApi(flowPath.c_str(), m_session->protocol() == "udp", multicast);
    if (!m_api)
    {
        m_session.reset();
        return AsterError(-1, "创建行情接口失败");
    }
    m_state = Aster::CtpState::Connecting;
    m_api->RegisterSpi(this);
    if (m_nameServer.isEmpty())
    {
        m_api->RegisterFront(m_registeredAddress.data());
    }
    else
    {
        m_api->RegisterNameServer(m_registeredAddress.data());
        if (m_fensUserInfo.LoginMode != '\0')
        {
            m_api->RegisterFensUserInfo(&m_fensUserInfo);
        }
    }
    m_api->Init();
    return AsterError();
}

void AsterMdApi::stop()
{
    checkThread();
    if (!m_api)
    {
        return;
    }

    // 回调投递时只读取会话标识，SDK 退出前不能改写它。
    m_api->RegisterSpi(nullptr);
    m_api->Release();
    m_session.reset();
    m_api = nullptr;
    m_registeredAddress.clear();
    m_state = Aster::CtpState::Disconnected;
    m_tradingDate = AsterDate();
    m_logoutRequestId = 0;
    m_multicastRequestId = 0;
    m_brokerId.clear();
    m_userId.clear();
}

bool AsterMdApi::isRunning() const
{
    checkThread();
    return m_api != nullptr;
}

AsterError AsterMdApi::setNameServer(const AsterCtpAddress& address)
{
    checkThread();
    if (m_api || (!address.isEmpty() && !address.isValid()))
    {
        return AsterError(-1, "请在启动前配置有效的名字服务器地址");
    }
    m_nameServer = address;
    return AsterError();
}

AsterError AsterMdApi::setFensUserInfo(const std::string& brokerId, const std::string& userId, Aster::LoginMode loginMode)
{
    CThostFtdcFensUserInfoField request{};
    if (brokerId.size() >= sizeof(request.BrokerID) || brokerId.find('\0') != std::string::npos ||
        userId.size() >= sizeof(request.UserID) || userId.find('\0') != std::string::npos)
    {
        return AsterError(-1, "FENS 经纪公司或用户编码无效");
    }
    switch (loginMode)
    {
    case Aster::LoginMode::Trade:
        request.LoginMode = THOST_FTDC_LM_Trade;
        break;
    case Aster::LoginMode::Transfer:
        request.LoginMode = THOST_FTDC_LM_Transfer;
        break;
    default:
        return AsterError(-1, "FENS 登录模式无效");
    }
    std::memcpy(request.BrokerID, brokerId.data(), brokerId.size());
    std::memcpy(request.UserID, userId.data(), userId.size());
    checkThread();
    if (m_api)
    {
        return AsterError(-1, "请在启动前配置 FENS 用户信息");
    }
    m_fensUserInfo = request;
    return AsterError();
}

AsterError AsterMdApi::login()
{
    return login(std::string(), std::string(), std::string());
}

AsterError AsterMdApi::login(const std::string& brokerId, const std::string& userId, const std::string& password)
{
    CThostFtdcReqUserLoginField request{};
    if (brokerId.size() >= sizeof(request.BrokerID) || brokerId.find('\0') != std::string::npos)
    {
        return AsterError(-1, "行情经纪公司编码无效");
    }
    if (userId.size() >= sizeof(request.UserID) || userId.find('\0') != std::string::npos)
    {
        return AsterError(-1, "行情用户编码无效");
    }
    if (password.size() >= sizeof(request.Password) || password.find('\0') != std::string::npos)
    {
        return AsterError(-1, "行情密码无效");
    }

    checkThread();
    if (m_state == Aster::CtpState::LoggingIn)
    {
        return AsterError(-1, "行情正在登录");
    }
    if (m_state == Aster::CtpState::LoggedIn)
    {
        return AsterError(-1, "行情已登录");
    }
    if (m_state != Aster::CtpState::Connected)
    {
        return AsterError(-1, "行情前置尚未连接");
    }

    std::memcpy(request.BrokerID, brokerId.data(), brokerId.size());
    std::memcpy(request.UserID, userId.data(), userId.size());
    std::memcpy(request.Password, password.data(), password.size());
    m_requestId = m_requestId == std::numeric_limits<int>::max() ? 1 : m_requestId + 1;
    const int status = m_api->ReqUserLogin(&request, m_requestId);
    if (status != 0)
    {
        return AsterError(status, "行情登录请求提交失败");
    }
    m_state = Aster::CtpState::LoggingIn;
    m_brokerId = brokerId;
    m_userId = userId;
    return AsterError();
}

AsterError AsterMdApi::logout()
{
    checkThread();
    if (m_state != Aster::CtpState::LoggedIn || m_logoutRequestId || m_multicastRequestId)
    {
        return AsterError(-1, "行情未登录或已有登出、组播查询请求");
    }
    CThostFtdcUserLogoutField request{};
    std::memcpy(request.BrokerID, m_brokerId.data(), m_brokerId.size());
    std::memcpy(request.UserID, m_userId.data(), m_userId.size());
    m_requestId = m_requestId == std::numeric_limits<int>::max() ? 1 : m_requestId + 1;
    const int status = m_api->ReqUserLogout(&request, m_requestId);
    if (status != 0)
    {
        return AsterError(status, "行情登出请求提交失败");
    }
    m_logoutRequestId = m_requestId;
    return AsterError();
}

Aster::CtpState AsterMdApi::state() const
{
    checkThread();
    return m_state;
}

bool AsterMdApi::isConnected() const
{
    const Aster::CtpState current = state();
    return current == Aster::CtpState::Connected || current == Aster::CtpState::LoggingIn ||
           current == Aster::CtpState::LoggedIn;
}

bool AsterMdApi::isLoggedIn() const
{
    return state() == Aster::CtpState::LoggedIn;
}

AsterDate AsterMdApi::tradingDate() const
{
    checkThread();
    return m_tradingDate;
}

AsterError AsterMdApi::subscribe(const std::string& code)
{
    return subscribe(std::vector<std::string>{code});
}

AsterError AsterMdApi::subscribe(const std::vector<std::string>& codes)
{
    if (codes.empty() || codes.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))
    {
        return AsterError(-1, "行情合约数量无效");
    }

    std::vector<std::string> storage(codes);
    std::vector<char*> instruments;
    instruments.reserve(storage.size());

    for (std::string& code : storage)
    {
        if (code.empty() || code.size() >= sizeof(TThostFtdcInstrumentIDType) ||
            code.find_first_of(" \r\n\t\0", 0, 5) != std::string::npos)
        {
            return AsterError(-1, "原生合约编码无效");
        }
        instruments.push_back(code.data());
    }

    checkThread();
    if (m_state != Aster::CtpState::LoggedIn || m_logoutRequestId)
    {
        return AsterError(-1, "行情尚未登录");
    }
    const int status = m_api->SubscribeMarketData(instruments.data(), static_cast<int>(instruments.size()));
    return status == 0 ? AsterError() : AsterError(status, "行情订阅请求提交失败");
}

AsterError AsterMdApi::unsubscribe(const std::string& code)
{
    return unsubscribe(std::vector<std::string>{code});
}

AsterError AsterMdApi::unsubscribe(const std::vector<std::string>& codes)
{
    if (codes.empty() || codes.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))
    {
        return AsterError(-1, "行情合约数量无效");
    }

    std::vector<std::string> storage(codes);
    std::vector<char*> instruments;
    instruments.reserve(storage.size());

    for (std::string& code : storage)
    {
        if (code.empty() || code.size() >= sizeof(TThostFtdcInstrumentIDType) ||
            code.find_first_of(" \r\n\t\0", 0, 5) != std::string::npos)
        {
            return AsterError(-1, "原生合约编码无效");
        }
        instruments.push_back(code.data());
    }

    checkThread();
    if (m_state != Aster::CtpState::LoggedIn || m_logoutRequestId)
    {
        return AsterError(-1, "行情尚未登录");
    }
    const int status = m_api->UnSubscribeMarketData(instruments.data(), static_cast<int>(instruments.size()));
    return status == 0 ? AsterError() : AsterError(status, "行情退订请求提交失败");
}

AsterError AsterMdApi::subscribeForQuote(const std::string& code)
{
    return subscribeForQuote(std::vector<std::string>{code});
}

AsterError AsterMdApi::subscribeForQuote(const std::vector<std::string>& codes)
{
    if (codes.empty() || codes.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))
    {
        return AsterError(-1, "行情合约数量无效");
    }

    std::vector<std::string> storage(codes);
    std::vector<char*> instruments;
    instruments.reserve(storage.size());

    for (std::string& code : storage)
    {
        if (code.empty() || code.size() >= sizeof(TThostFtdcInstrumentIDType) ||
            code.find_first_of(" \r\n\t\0", 0, 5) != std::string::npos)
        {
            return AsterError(-1, "原生合约编码无效");
        }
        instruments.push_back(code.data());
    }

    checkThread();
    if (m_state != Aster::CtpState::LoggedIn || m_logoutRequestId)
    {
        return AsterError(-1, "行情尚未登录");
    }
    const int status = m_api->SubscribeForQuoteRsp(instruments.data(), static_cast<int>(instruments.size()));
    return status == 0 ? AsterError() : AsterError(status, "询价订阅请求提交失败");
}

AsterError AsterMdApi::unsubscribeForQuote(const std::string& code)
{
    return unsubscribeForQuote(std::vector<std::string>{code});
}

AsterError AsterMdApi::unsubscribeForQuote(const std::vector<std::string>& codes)
{
    if (codes.empty() || codes.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))
    {
        return AsterError(-1, "行情合约数量无效");
    }

    std::vector<std::string> storage(codes);
    std::vector<char*> instruments;
    instruments.reserve(storage.size());

    for (std::string& code : storage)
    {
        if (code.empty() || code.size() >= sizeof(TThostFtdcInstrumentIDType) ||
            code.find_first_of(" \r\n\t\0", 0, 5) != std::string::npos)
        {
            return AsterError(-1, "原生合约编码无效");
        }
        instruments.push_back(code.data());
    }

    checkThread();
    if (m_state != Aster::CtpState::LoggedIn || m_logoutRequestId)
    {
        return AsterError(-1, "行情尚未登录");
    }
    const int status = m_api->UnSubscribeForQuoteRsp(instruments.data(), static_cast<int>(instruments.size()));
    return status == 0 ? AsterError() : AsterError(status, "询价退订请求提交失败");
}

AsterError AsterMdApi::queryMulticastInstruments(int topicId)
{
    return queryMulticastInstruments(topicId, std::string());
}

AsterError AsterMdApi::queryMulticastInstruments(int topicId, const std::string& code)
{
    CThostFtdcQryMulticastInstrumentField request{};
    if (code.size() >= sizeof(request.InstrumentID) || code.find_first_of(" \r\n\t\0", 0, 5) != std::string::npos)
    {
        return AsterError(-1, "原生合约编码无效");
    }
    request.TopicID = topicId;
    std::memcpy(request.InstrumentID, code.data(), code.size());
    checkThread();
    if (m_state != Aster::CtpState::LoggedIn || m_logoutRequestId || m_multicastRequestId)
    {
        return AsterError(-1, "行情未登录或已有登出、组播查询请求");
    }
    m_requestId = m_requestId == std::numeric_limits<int>::max() ? 1 : m_requestId + 1;
    const int status = m_api->ReqQryMulticastInstrument(&request, m_requestId);
    if (status != 0)
    {
        return AsterError(status, "行情组播合约查询提交失败");
    }
    m_multicastRequestId = m_requestId;
    return AsterError();
}

std::string AsterMdApi::version()
{
    return std::string(CThostFtdcMdApi::GetApiVersion());
}

void AsterMdApi::checkThread() const
{
    if (std::this_thread::get_id() != m_ownerThread)
    {
        throw std::logic_error("请在应用主线程访问行情接口");
    }
}

void AsterMdApi::onConnected()
{
    if (m_state == Aster::CtpState::Connecting)
    {
        m_state = Aster::CtpState::Connected;
        asterApp.publish(AsterEvent::MdConnected);
    }
}

void AsterMdApi::onDisconnected(int reason)
{
    const bool loggingIn = m_state == Aster::CtpState::LoggingIn;
    const int logoutId = std::exchange(m_logoutRequestId, 0);
    const int queryId = std::exchange(m_multicastRequestId, 0);
    m_state = Aster::CtpState::Connecting;
    m_tradingDate = AsterDate();
    m_brokerId.clear();
    m_userId.clear();
    LOG_WARN << "行情前置断开，原因码 " << reason;

    // 结果接收者可能在回调中停止或重启接口实例。
    const std::weak_ptr<const void> session = m_session;
    if (loggingIn)
    {
        asterApp.publish(AsterEvent::MdLoginFinished, AsterError(-1, "行情登录期间断开连接"));
    }
    else if (logoutId)
    {
        asterApp.publish(AsterEvent::MdLogoutFinished, AsterError(-1, "行情登出期间断开连接"));
    }
    else if (queryId)
    {
        asterApp.publish(AsterEvent::MdMulticastInstrumentQueried, AsterMulticastInstrument(),
                         AsterError(-1, "组播查询期间断开连接"), queryId, true);
    }
    if (!session.expired())
    {
        asterApp.publish(AsterEvent::MdDisconnected, reason);
    }
}

void AsterMdApi::onHeartbeatWarning(int seconds)
{
    if (isConnected())
    {
        LOG_WARN << "行情心跳超时秒数 " << seconds;
        asterApp.publish(AsterEvent::MdHeartbeatWarning, seconds);
    }
}

void AsterMdApi::onLoginFinished(int requestId, AsterDate date, std::string brokerId, std::string userId, AsterError error)
{
    // 登录期间不允许提交其他带编号的请求。
    if (m_state != Aster::CtpState::LoggingIn || requestId != m_requestId)
    {
        return;
    }
    m_state = error ? Aster::CtpState::Connected : Aster::CtpState::LoggedIn;
    m_tradingDate = date;
    if (error)
    {
        m_brokerId.clear();
        m_userId.clear();
        LOG_ERROR << "行情登录失败 " << error.toString();
    }
    else
    {
        if (!brokerId.empty())
        {
            m_brokerId = std::move(brokerId);
        }
        if (!userId.empty())
        {
            m_userId = std::move(userId);
        }
    }
    asterApp.publish(AsterEvent::MdLoginFinished, std::move(error));
}

void AsterMdApi::onLogoutFinished(int requestId, AsterError error)
{
    if (!m_logoutRequestId || requestId != m_logoutRequestId)
    {
        return;
    }
    m_logoutRequestId = 0;
    if (!error)
    {
        m_state = Aster::CtpState::Connected;
        m_tradingDate = AsterDate();
        m_brokerId.clear();
        m_userId.clear();
    }
    else
    {
        LOG_ERROR << "行情登出失败 " << error.toString();
    }
    asterApp.publish(AsterEvent::MdLogoutFinished, std::move(error));
}

void AsterMdApi::onMulticastInstrumentQueried(AsterMulticastInstrument snapshot, AsterError error, int requestId, bool isLast)
{
    if (!m_multicastRequestId || requestId != m_multicastRequestId)
    {
        return;
    }
    if (isLast || error)
    {
        m_multicastRequestId = 0;
        isLast = true;
    }
    asterApp.publish(AsterEvent::MdMulticastInstrumentQueried, std::move(snapshot), std::move(error), requestId, isLast);
}

void AsterMdApi::onError(AsterError error, int requestId, bool isLast)
{
    if (!isConnected())
    {
        return;
    }
    if (m_state == Aster::CtpState::LoggingIn && requestId == m_requestId)
    {
        onLoginFinished(requestId, AsterDate(), std::string(), std::string(), std::move(error));
    }
    else if (requestId && requestId == m_logoutRequestId)
    {
        onLogoutFinished(requestId, std::move(error));
    }
    else if (requestId && requestId == m_multicastRequestId)
    {
        onMulticastInstrumentQueried(AsterMulticastInstrument(), std::move(error), requestId, true);
    }
    else
    {
        LOG_ERROR << "行情请求 " << requestId << " 失败 " << error.toString();
        asterApp.publish(AsterEvent::MdError, std::move(error), requestId, isLast);
    }
}

void AsterMdApi::onSubscription(const AsterEventKey<std::string, AsterError, bool>& event, std::string code, AsterError error, bool isLast)
{
    if (!isLoggedIn())
    {
        return;
    }
    if (error)
    {
        LOG_ERROR << "行情订退失败，合约 " << code << " " << error.toString();
    }
    asterApp.publish(event, std::move(code), std::move(error), isLast);
}

void AsterMdApi::onTickReceived(AsterTick& tick)
{
    if (m_state == Aster::CtpState::LoggedIn)
    {
        asterApp.publish(AsterEvent::MdTickReceived, std::move(tick));
    }
}

void AsterMdApi::onForQuoteReceived(std::string code)
{
    if (!isLoggedIn())
    {
        return;
    }
    if (code.empty())
    {
        asterApp.publish(AsterEvent::MdError, AsterError(-1, "询价通知缺少合约编码"), 0, true);
        return;
    }
    asterApp.publish(AsterEvent::MdForQuoteReceived, std::move(code));
}

void AsterMdApi::OnFrontConnected()
{
    asterApp.post(m_session, std::bind_front(&AsterMdApi::onConnected, this));
}

void AsterMdApi::OnFrontDisconnected(int reason)
{
    asterApp.post(m_session, std::bind_front(&AsterMdApi::onDisconnected, this, reason));
}

void AsterMdApi::OnHeartBeatWarning(int seconds)
{
    asterApp.post(m_session, std::bind_front(&AsterMdApi::onHeartbeatWarning, this, seconds));
}

void AsterMdApi::OnRspUserLogin(CThostFtdcRspUserLoginField* login,
                               CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterError error = responseError(info);
    if (!isLast && !error)
    {
        return;
    }
    AsterDate date;
    std::string brokerId;
    std::string userId;
    if (!error)
    {
        if (login)
        {
            date = AsterDate::fromString(std::string(login->TradingDay, strnlen_s(login->TradingDay, sizeof(login->TradingDay))));
            brokerId.assign(login->BrokerID, strnlen_s(login->BrokerID, sizeof(login->BrokerID)));
            userId.assign(login->UserID, strnlen_s(login->UserID, sizeof(login->UserID)));
        }
        if (!date.isValid())
        {
            error = AsterError(-1, "行情登录响应缺少有效交易日");
        }
    }
    asterApp.post(m_session, std::bind_front(&AsterMdApi::onLoginFinished, this, requestId, date,
                                            std::move(brokerId), std::move(userId), std::move(error)));
}

void AsterMdApi::OnRspUserLogout(CThostFtdcUserLogoutField*, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterError error = responseError(info);
    if (!isLast && !error)
    {
        return;
    }
    asterApp.post(m_session, std::bind_front(&AsterMdApi::onLogoutFinished, this, requestId, std::move(error)));
}

void AsterMdApi::OnRspQryMulticastInstrument(CThostFtdcMulticastInstrumentField* instrument,
                                               CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterMulticastInstrument snapshot;
    if (instrument)
    {
        const std::size_t length = strnlen_s(instrument->InstrumentID, sizeof(instrument->InstrumentID));
        snapshot.setInstrumentCode(std::string(instrument->InstrumentID, length));
        snapshot.setTopicId(instrument->TopicID);
        snapshot.setInstrumentNo(instrument->InstrumentNo);
        snapshot.setCodePrice(instrument->CodePrice);
        snapshot.setVolumeMultiple(instrument->VolumeMultiple);
        snapshot.setPriceTick(instrument->PriceTick);
    }
    asterApp.post(m_session, std::bind_front(&AsterMdApi::onMulticastInstrumentQueried, this,
                                            std::move(snapshot), responseError(info), requestId, isLast));
}

void AsterMdApi::OnRspError(CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterError error = responseError(info);
    if (!error)
    {
        error = AsterError(-1, "行情错误响应缺少错误信息");
    }
    asterApp.post(m_session, std::bind_front(&AsterMdApi::onError, this, std::move(error), requestId, isLast));
}

void AsterMdApi::OnRspSubMarketData(CThostFtdcSpecificInstrumentField* instrument,
    CThostFtdcRspInfoField* info, int, bool isLast)
{
    std::string code;
    if (instrument)
    {
        code.assign(instrument->InstrumentID, strnlen_s(instrument->InstrumentID, sizeof(instrument->InstrumentID)));
    }
    AsterError error = responseError(info);
    if (!error && code.empty())
    {
        error = AsterError(-1, "行情订退响应缺少合约编码");
    }
    asterApp.post(m_session, std::bind_front(&AsterMdApi::onSubscription, this, std::cref(AsterEvent::MdSubscribed),
                                            std::move(code), std::move(error), isLast));
}

void AsterMdApi::OnRspUnSubMarketData(CThostFtdcSpecificInstrumentField* instrument,
    CThostFtdcRspInfoField* info, int, bool isLast)
{
    std::string code;
    if (instrument)
    {
        code.assign(instrument->InstrumentID, strnlen_s(instrument->InstrumentID, sizeof(instrument->InstrumentID)));
    }
    AsterError error = responseError(info);
    if (!error && code.empty())
    {
        error = AsterError(-1, "行情订退响应缺少合约编码");
    }
    asterApp.post(m_session, std::bind_front(&AsterMdApi::onSubscription, this, std::cref(AsterEvent::MdUnsubscribed),
                                            std::move(code), std::move(error), isLast));
}

void AsterMdApi::OnRspSubForQuoteRsp(CThostFtdcSpecificInstrumentField* instrument,
    CThostFtdcRspInfoField* info, int, bool isLast)
{
    std::string code;
    if (instrument)
    {
        code.assign(instrument->InstrumentID, strnlen_s(instrument->InstrumentID, sizeof(instrument->InstrumentID)));
    }
    AsterError error = responseError(info);
    if (!error && code.empty())
    {
        error = AsterError(-1, "行情订退响应缺少合约编码");
    }
    asterApp.post(m_session, std::bind_front(&AsterMdApi::onSubscription, this, std::cref(AsterEvent::MdForQuoteSubscribed),
                                            std::move(code), std::move(error), isLast));
}

void AsterMdApi::OnRspUnSubForQuoteRsp(CThostFtdcSpecificInstrumentField* instrument,
    CThostFtdcRspInfoField* info, int, bool isLast)
{
    std::string code;
    if (instrument)
    {
        code.assign(instrument->InstrumentID, strnlen_s(instrument->InstrumentID, sizeof(instrument->InstrumentID)));
    }
    AsterError error = responseError(info);
    if (!error && code.empty())
    {
        error = AsterError(-1, "行情订退响应缺少合约编码");
    }
    asterApp.post(m_session, std::bind_front(&AsterMdApi::onSubscription, this, std::cref(AsterEvent::MdForQuoteUnsubscribed),
                                            std::move(code), std::move(error), isLast));
}

void AsterMdApi::OnRtnDepthMarketData(CThostFtdcDepthMarketDataField* marketData)
{
    if (!marketData)
    {
        asterApp.post(m_session, std::bind_front(&AsterMdApi::onError, this, AsterError(-1, "缺少行情数据"), 0, true));
        return;
    }
    const CThostFtdcDepthMarketDataField& md = *marketData;
    const AsterTimeZone zone(8 * 3600);
    AsterTick tick;
    tick.setReceiveTime(AsterDateTime::currentDateTime(zone));
    tick.setNativeInstrumentCode(std::string(md.InstrumentID, strnlen_s(md.InstrumentID, sizeof(md.InstrumentID))));

    tick.setTradingDate(AsterDate::fromString(std::string(md.TradingDay, strnlen_s(md.TradingDay, sizeof(md.TradingDay)))));
    const AsterDate actionDate = AsterDate::fromString(std::string(md.ActionDay, strnlen_s(md.ActionDay, sizeof(md.ActionDay))));
    const AsterTime updateTime = AsterTime::fromString(std::string(md.UpdateTime, strnlen_s(md.UpdateTime, sizeof(md.UpdateTime))), md.UpdateMillisec);
    tick.setDateTime(AsterDateTime(actionDate, updateTime, zone));

    tick.setLastPrice(number(md.LastPrice));
    tick.setOpenPrice(number(md.OpenPrice));
    tick.setHighPrice(number(md.HighestPrice));
    tick.setLowPrice(number(md.LowestPrice));
    tick.setClosePrice(number(md.ClosePrice));
    tick.setSettlementPrice(number(md.SettlementPrice));
    tick.setAveragePrice(number(md.AveragePrice));
    tick.setUpperLimitPrice(number(md.UpperLimitPrice));
    tick.setLowerLimitPrice(number(md.LowerLimitPrice));
    tick.setPreviousClosePrice(number(md.PreClosePrice));
    tick.setPreviousSettlementPrice(number(md.PreSettlementPrice));
    tick.setTurnover(number(md.Turnover));
    tick.setOpenInterest(number(md.OpenInterest));
    tick.setPreviousOpenInterest(number(md.PreOpenInterest));
    tick.setVolume(md.Volume);
    tick.setBid1(AsterPriceLevel(number(md.BidPrice1), md.BidVolume1));
    tick.setBid2(AsterPriceLevel(number(md.BidPrice2), md.BidVolume2));
    tick.setBid3(AsterPriceLevel(number(md.BidPrice3), md.BidVolume3));
    tick.setBid4(AsterPriceLevel(number(md.BidPrice4), md.BidVolume4));
    tick.setBid5(AsterPriceLevel(number(md.BidPrice5), md.BidVolume5));
    tick.setAsk1(AsterPriceLevel(number(md.AskPrice1), md.AskVolume1));
    tick.setAsk2(AsterPriceLevel(number(md.AskPrice2), md.AskVolume2));
    tick.setAsk3(AsterPriceLevel(number(md.AskPrice3), md.AskVolume3));
    tick.setAsk4(AsterPriceLevel(number(md.AskPrice4), md.AskVolume4));
    tick.setAsk5(AsterPriceLevel(number(md.AskPrice5), md.AskVolume5));
    asterApp.post(m_session, std::bind_front(&AsterMdApi::onTickReceived, this, std::move(tick)));
}

void AsterMdApi::OnRtnForQuoteRsp(CThostFtdcForQuoteRspField* quote)
{
    std::string code;
    if (quote)
    {
        code.assign(quote->InstrumentID, strnlen_s(quote->InstrumentID, sizeof(quote->InstrumentID)));
    }
    asterApp.post(m_session, std::bind_front(&AsterMdApi::onForQuoteReceived, this, std::move(code)));
}

AsterError AsterMdApi::responseError(const CThostFtdcRspInfoField* info)
{
    AsterError error;
    if (info && info->ErrorID != 0)
    {
        const int length = static_cast<int>(strnlen_s(info->ErrorMsg, sizeof(info->ErrorMsg)));
        wchar_t wide[sizeof(info->ErrorMsg)]{};
        const int count = MultiByteToWideChar(936, MB_ERR_INVALID_CHARS, info->ErrorMsg, length,
                                              wide, static_cast<int>(sizeof(info->ErrorMsg)));
        char utf8[sizeof(info->ErrorMsg) * 4]{};
        const int size = WideCharToMultiByte(CP_UTF8, 0, wide, count, utf8, static_cast<int>(sizeof(utf8)), nullptr, nullptr);
        error = AsterError(info->ErrorID, size || !length ? std::string(utf8, static_cast<std::size_t>(size))
                                                        : std::string("无法解码行情错误描述"));
    }
    return error;
}

double AsterMdApi::number(double value) noexcept
{
    return std::isfinite(value) && value != std::numeric_limits<double>::max()
        ? value : std::numeric_limits<double>::quiet_NaN();
}
