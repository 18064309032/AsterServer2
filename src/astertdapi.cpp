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
#include "asteraccount.h"
#include "astercommissionrate.h"
#include "asterexchange.h"
#include "asterinstrument.h"
#include "asterinvestor.h"
#include "astermarginrate.h"
#include "astermarket.h"
#include "asterorder.h"
#include "asterorderaction.h"
#include "asterorderrequest.h"
#include "asterposition.h"
#include "asterpositiondetail.h"
#include "asterproduct.h"
#include "astertimezone.h"
#include "astertrade.h"

#include "astertdapi.h"

AsterTdApi::AsterTdApi()
    : m_ownerThread(std::this_thread::get_id())
    , m_api(nullptr)
    , m_session()
    , m_nameServer()
    , m_registeredAddress()
    , m_fensUserInfo()
    , m_brokerId()
    , m_userId()
    , m_investorId()
    , m_state(Aster::CtpState::Disconnected)
    , m_authenticated(false)
    , m_tradingDate()
    , m_frontId(0)
    , m_sessionId(0)
    , m_maxOrderRef()
    , m_requestId(0)
    , m_pendingId(0)
    , m_pendingEvent(nullptr)
    , m_nativeCodes()
    , m_standardCodes()
    , m_settlementBytes()
    , m_instruments()
    , m_fullQuery(false)
    , m_exchanges()
{
}

AsterTdApi::~AsterTdApi()
{
    stop();
}

AsterError AsterTdApi::start(const AsterCtpAddress& address)
{
    return start(address, std::string());
}

AsterError AsterTdApi::start(const AsterCtpAddress& address, const std::string& flowPath)
{
    if (!address.isValid() || address.protocol() != "tcp" || flowPath.find('\0') != std::string::npos)
    {
        return AsterError(-1, "交易前置地址或流文件目录无效");
    }
    if (!asterApp.isCurrentThread())
    {
        return AsterError(-1, "交易接口必须在主线程启动");
    }
    checkThread();
    if (m_api)
    {
        return AsterError(-1, "交易接口已启动");
    }
    m_session = std::make_shared<const AsterCtpAddress>(address);
    m_registeredAddress = m_nameServer.isEmpty() ? m_session->toString() : m_nameServer.toString();
    m_api = CThostFtdcTraderApi::CreateFtdcTraderApi(flowPath.c_str());
    if (!m_api)
    {
        m_session.reset();
        return AsterError(-1, "创建交易接口失败");
    }
    m_state = Aster::CtpState::Connecting;
    asterApp.subscribe(AsterEvent::MarketLoaded, this, &AsterTdApi::onMarketLoaded);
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
    // 仅接收本次登录后的回报，历史委托与成交由上层显式查询核对。
    m_api->SubscribePrivateTopic(THOST_TERT_QUICK);
    m_api->SubscribePublicTopic(THOST_TERT_QUICK);
    m_api->Init();
    return AsterError();
}

void AsterTdApi::stop()
{
    checkThread();
    if (!m_api)
    {
        return;
    }

    // 回调投递时只读取会话标识，SDK 退出前不能改写它。
    asterApp.unsubscribe(this);
    m_api->RegisterSpi(nullptr);
    m_api->Release();
    m_session.reset();
    m_api = nullptr;
    m_registeredAddress.clear();
    resetSession(Aster::CtpState::Disconnected);
    m_exchanges.clear();
    m_nativeCodes.clear();
    m_standardCodes.clear();
}

bool AsterTdApi::isRunning() const
{
    checkThread();
    return m_api != nullptr;
}

AsterError AsterTdApi::setNameServer(const AsterCtpAddress& address)
{
    checkThread();
    if (m_api || (!address.isEmpty() && (!address.isValid() || address.protocol() != "tcp")))
    {
        return AsterError(-1, "请在启动前配置有效的名字服务器地址");
    }
    m_nameServer = address;
    return AsterError();
}

AsterError AsterTdApi::setFensUserInfo(const std::string& brokerId, const std::string& userId, Aster::LoginMode loginMode)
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

AsterError AsterTdApi::authenticate(const std::string& brokerId,
                                    const std::string& userId,
                                    const std::string& appId,
                                    const std::string& authCode,
                                    const std::string& userProductInfo)
{
    checkThread();
    if (m_pendingId || m_state != Aster::CtpState::Connected || m_authenticated)
    {
        return AsterError(-1, "当前交易会话不能发起认证");
    }
    if (brokerId.empty() || userId.empty() || appId.empty() || authCode.empty())
    {
        return AsterError(-1, "认证信息不完整");
    }
    CThostFtdcReqAuthenticateField request{};
    if (!writeField(request.BrokerID, brokerId) ||
        !writeField(request.UserID, userId) ||
        !writeField(request.AppID, appId) ||
        !writeField(request.AuthCode, authCode) ||
        !writeField(request.UserProductInfo, userProductInfo))
    {
        SecureZeroMemory(&request, sizeof(request));
        return AsterError(-1, "认证字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqAuthenticate(&request, id);
    SecureZeroMemory(&request, sizeof(request));
    if (status != 0)
    {
        return AsterError(status, "客户端认证提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdAuthenticationFinished;
    m_brokerId = brokerId;
    m_userId = userId;
    return AsterError();
}

AsterError AsterTdApi::login(const std::string& brokerId, const std::string& userId, const std::string& password)
{
    checkThread();
    if (m_pendingId || m_state != Aster::CtpState::Connected)
    {
        return AsterError(-1, "当前交易会话不能登录");
    }
    if (brokerId.empty() || userId.empty() || password.empty() ||
        (m_authenticated && (brokerId != m_brokerId || userId != m_userId)))
    {
        return AsterError(-1, "登录信息缺失或与认证身份不一致");
    }
    CThostFtdcReqUserLoginField request{};
    if (!writeField(request.BrokerID, brokerId) ||
        !writeField(request.UserID, userId) ||
        !writeField(request.Password, password))
    {
        SecureZeroMemory(&request, sizeof(request));
        return AsterError(-1, "登录字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqUserLogin(&request, id);
    SecureZeroMemory(&request, sizeof(request));
    if (status != 0)
    {
        return AsterError(status, "交易登录提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdLoginFinished;
    m_brokerId = brokerId;
    m_userId = userId;
    m_state = Aster::CtpState::LoggingIn;
    return AsterError();
}

AsterError AsterTdApi::logout()
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能登出");
    }
    CThostFtdcUserLogoutField request{};
    if (!writeField(request.BrokerID, m_brokerId) ||
        !writeField(request.UserID, m_userId))
    {
        return AsterError(-1, "登出字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqUserLogout(&request, id);
    if (status != 0)
    {
        return AsterError(status, "交易登出提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdLogoutFinished;
    return AsterError();
}

AsterError AsterTdApi::updatePassword(const std::string& oldPassword, const std::string& newPassword)
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能修改交易密码");
    }
    if (oldPassword.empty() || newPassword.empty())
    {
        return AsterError(-1, "交易密码不能为空");
    }
    CThostFtdcUserPasswordUpdateField request{};
    if (!writeField(request.BrokerID, m_brokerId) ||
        !writeField(request.UserID, m_userId) ||
        !writeField(request.OldPassword, oldPassword) ||
        !writeField(request.NewPassword, newPassword))
    {
        SecureZeroMemory(&request, sizeof(request));
        return AsterError(-1, "密码字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqUserPasswordUpdate(&request, id);
    SecureZeroMemory(&request, sizeof(request));
    if (status != 0)
    {
        return AsterError(status, "修改交易密码提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdPasswordUpdated;
    return AsterError();
}

Aster::CtpState AsterTdApi::state() const
{
    checkThread();
    return m_state;
}

bool AsterTdApi::isConnected() const
{
    checkThread();
    return m_state == Aster::CtpState::Connected || m_state == Aster::CtpState::LoggingIn ||
           m_state == Aster::CtpState::LoggedIn;
}

bool AsterTdApi::isAuthenticated() const
{
    checkThread();
    return m_authenticated;
}

bool AsterTdApi::isLoggedIn() const
{
    checkThread();
    return m_state == Aster::CtpState::LoggedIn;
}

AsterDate AsterTdApi::tradingDate() const
{
    checkThread();
    return m_tradingDate;
}

const std::string& AsterTdApi::brokerId() const
{
    checkThread();
    return m_brokerId;
}

const std::string& AsterTdApi::userId() const
{
    checkThread();
    return m_userId;
}

int AsterTdApi::frontId() const
{
    checkThread();
    return m_frontId;
}

int AsterTdApi::sessionId() const
{
    checkThread();
    return m_sessionId;
}

const std::string& AsterTdApi::maxOrderRef() const
{
    checkThread();
    return m_maxOrderRef;
}

AsterError AsterTdApi::queryExchanges()
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询交易所");
    }
    CThostFtdcQryExchangeField request{};
    const int id = nextRequestId();
    const int status = m_api->ReqQryExchange(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询交易所提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdExchangeQueried;
    return AsterError();
}

AsterError AsterTdApi::queryExchange(const std::string& exchangeCode)
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询交易所");
    }
    if (exchangeCode.empty())
    {
        return AsterError(-1, "交易所查询条件无效");
    }
    CThostFtdcQryExchangeField request{};
    if (!writeField(request.ExchangeID, exchangeCode))
    {
        return AsterError(-1, "交易所查询字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqQryExchange(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询交易所提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdExchangeQueried;
    return AsterError();
}

AsterError AsterTdApi::queryProducts()
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询品种");
    }
    CThostFtdcQryProductField request{};
    const int id = nextRequestId();
    const int status = m_api->ReqQryProduct(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询品种提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdProductQueried;
    return AsterError();
}

AsterError AsterTdApi::queryProducts(const std::string& exchangeCode)
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询品种");
    }
    if (exchangeCode.empty())
    {
        return AsterError(-1, "品种查询条件无效");
    }
    CThostFtdcQryProductField request{};
    if (!writeField(request.ExchangeID, exchangeCode))
    {
        return AsterError(-1, "品种查询字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqQryProduct(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询品种提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdProductQueried;
    return AsterError();
}

AsterError AsterTdApi::queryProduct(const std::string& productCode)
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询品种");
    }
    if (productCode.empty())
    {
        return AsterError(-1, "品种查询条件无效");
    }
    CThostFtdcQryProductField request{};
    if (!writeField(request.ProductID, productCode))
    {
        return AsterError(-1, "品种查询字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqQryProduct(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询品种提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdProductQueried;
    return AsterError();
}

AsterError AsterTdApi::queryInstruments()
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询合约");
    }
    CThostFtdcQryInstrumentField request{};
    const int id = nextRequestId();
    const int status = m_api->ReqQryInstrument(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询合约提交失败");
    }
    m_fullQuery = true;
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdInstrumentQueried;
    return AsterError();
}

AsterError AsterTdApi::queryInstruments(const std::string& productCode)
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询合约");
    }
    if (productCode.empty())
    {
        return AsterError(-1, "合约查询条件无效");
    }
    CThostFtdcQryInstrumentField request{};
    if (!writeField(request.ProductID, productCode))
    {
        return AsterError(-1, "合约查询字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqQryInstrument(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询合约提交失败");
    }
    m_fullQuery = false;
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdInstrumentQueried;
    return AsterError();
}

AsterError AsterTdApi::queryInstrument(const std::string& nativeInstrumentCode)
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询合约");
    }
    if (nativeInstrumentCode.empty())
    {
        return AsterError(-1, "合约查询条件无效");
    }
    CThostFtdcQryInstrumentField request{};
    if (!writeField(request.InstrumentID, nativeInstrumentCode))
    {
        return AsterError(-1, "合约查询字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqQryInstrument(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询合约提交失败");
    }
    m_fullQuery = false;
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdInstrumentQueried;
    return AsterError();
}

AsterError AsterTdApi::queryInvestor()
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询投资者");
    }
    CThostFtdcQryInvestorField request{};
    if (!writeField(request.BrokerID, m_brokerId) ||
        !writeField(request.InvestorID, m_investorId))
    {
        return AsterError(-1, "投资者查询字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqQryInvestor(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询投资者提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdInvestorQueried;
    return AsterError();
}

AsterError AsterTdApi::queryAccounts()
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询资金账户");
    }
    CThostFtdcQryTradingAccountField request{};
    if (!writeField(request.BrokerID, m_brokerId) ||
        !writeField(request.InvestorID, m_investorId))
    {
        return AsterError(-1, "资金账户查询字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqQryTradingAccount(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询资金账户提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdAccountQueried;
    return AsterError();
}

AsterError AsterTdApi::queryAccount(const std::string& currency)
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询资金账户");
    }
    if (currency.empty())
    {
        return AsterError(-1, "资金账户查询条件无效");
    }
    CThostFtdcQryTradingAccountField request{};
    if (!writeField(request.BrokerID, m_brokerId) ||
        !writeField(request.InvestorID, m_investorId) ||
        !writeField(request.CurrencyID, currency))
    {
        return AsterError(-1, "资金账户查询字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqQryTradingAccount(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询资金账户提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdAccountQueried;
    return AsterError();
}

AsterError AsterTdApi::queryPositions()
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询持仓");
    }
    CThostFtdcQryInvestorPositionField request{};
    if (!writeField(request.BrokerID, m_brokerId) ||
        !writeField(request.InvestorID, m_investorId))
    {
        return AsterError(-1, "持仓查询字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqQryInvestorPosition(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询持仓提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdPositionQueried;
    return AsterError();
}

AsterError AsterTdApi::queryPositions(const std::string& nativeInstrumentCode)
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询持仓");
    }
    if (nativeInstrumentCode.empty())
    {
        return AsterError(-1, "持仓查询条件无效");
    }
    CThostFtdcQryInvestorPositionField request{};
    if (!writeField(request.BrokerID, m_brokerId) ||
        !writeField(request.InvestorID, m_investorId) ||
        !writeField(request.InstrumentID, nativeInstrumentCode))
    {
        return AsterError(-1, "持仓查询字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqQryInvestorPosition(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询持仓提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdPositionQueried;
    return AsterError();
}

AsterError AsterTdApi::queryPositionDetails()
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询持仓明细");
    }
    CThostFtdcQryInvestorPositionDetailField request{};
    if (!writeField(request.BrokerID, m_brokerId) ||
        !writeField(request.InvestorID, m_investorId))
    {
        return AsterError(-1, "持仓明细查询字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqQryInvestorPositionDetail(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询持仓明细提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdPositionDetailQueried;
    return AsterError();
}

AsterError AsterTdApi::queryPositionDetails(const std::string& nativeInstrumentCode)
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询持仓明细");
    }
    if (nativeInstrumentCode.empty())
    {
        return AsterError(-1, "持仓明细查询条件无效");
    }
    CThostFtdcQryInvestorPositionDetailField request{};
    if (!writeField(request.BrokerID, m_brokerId) ||
        !writeField(request.InvestorID, m_investorId) ||
        !writeField(request.InstrumentID, nativeInstrumentCode))
    {
        return AsterError(-1, "持仓明细查询字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqQryInvestorPositionDetail(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询持仓明细提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdPositionDetailQueried;
    return AsterError();
}

AsterError AsterTdApi::queryOrders()
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询委托");
    }
    CThostFtdcQryOrderField request{};
    if (!writeField(request.BrokerID, m_brokerId) ||
        !writeField(request.InvestorID, m_investorId))
    {
        return AsterError(-1, "委托查询字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqQryOrder(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询委托提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdOrderQueried;
    return AsterError();
}

AsterError AsterTdApi::queryOrders(const std::string& nativeInstrumentCode)
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询委托");
    }
    if (nativeInstrumentCode.empty())
    {
        return AsterError(-1, "委托查询条件无效");
    }
    CThostFtdcQryOrderField request{};
    if (!writeField(request.BrokerID, m_brokerId) ||
        !writeField(request.InvestorID, m_investorId) ||
        !writeField(request.InstrumentID, nativeInstrumentCode))
    {
        return AsterError(-1, "委托查询字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqQryOrder(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询委托提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdOrderQueried;
    return AsterError();
}

AsterError AsterTdApi::queryOrder(const std::string& exchangeCode, const std::string& orderSysId)
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询委托");
    }
    if (exchangeCode.empty() || orderSysId.empty())
    {
        return AsterError(-1, "委托查询条件无效");
    }
    CThostFtdcQryOrderField request{};
    if (!writeField(request.BrokerID, m_brokerId) ||
        !writeField(request.InvestorID, m_investorId) ||
        !writeField(request.ExchangeID, exchangeCode) ||
        !writeField(request.OrderSysID, orderSysId))
    {
        return AsterError(-1, "委托查询字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqQryOrder(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询委托提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdOrderQueried;
    return AsterError();
}

AsterError AsterTdApi::queryTrades()
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询成交");
    }
    CThostFtdcQryTradeField request{};
    if (!writeField(request.BrokerID, m_brokerId) ||
        !writeField(request.InvestorID, m_investorId))
    {
        return AsterError(-1, "成交查询字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqQryTrade(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询成交提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdTradeQueried;
    return AsterError();
}

AsterError AsterTdApi::queryTrades(const std::string& nativeInstrumentCode)
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询成交");
    }
    if (nativeInstrumentCode.empty())
    {
        return AsterError(-1, "成交查询条件无效");
    }
    CThostFtdcQryTradeField request{};
    if (!writeField(request.BrokerID, m_brokerId) ||
        !writeField(request.InvestorID, m_investorId) ||
        !writeField(request.InstrumentID, nativeInstrumentCode))
    {
        return AsterError(-1, "成交查询字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqQryTrade(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询成交提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdTradeQueried;
    return AsterError();
}

AsterError AsterTdApi::queryTrade(const std::string& exchangeCode, const std::string& tradeId)
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询成交");
    }
    if (exchangeCode.empty() || tradeId.empty())
    {
        return AsterError(-1, "成交查询条件无效");
    }
    CThostFtdcQryTradeField request{};
    if (!writeField(request.BrokerID, m_brokerId) ||
        !writeField(request.InvestorID, m_investorId) ||
        !writeField(request.ExchangeID, exchangeCode) ||
        !writeField(request.TradeID, tradeId))
    {
        return AsterError(-1, "成交查询字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqQryTrade(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询成交提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdTradeQueried;
    return AsterError();
}

AsterError AsterTdApi::queryMarginRate(const std::string& nativeInstrumentCode, Aster::HedgeFlag hedgeFlag)
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询保证金率");
    }
    if (nativeInstrumentCode.empty())
    {
        return AsterError(-1, "保证金率查询条件无效");
    }
    CThostFtdcQryInstrumentMarginRateField request{};
    request.HedgeFlag = encode(hedgeFlag);
    if (!request.HedgeFlag)
    {
        return AsterError(-1, "查询条件编码无效");
    }
    if (!writeField(request.BrokerID, m_brokerId) ||
        !writeField(request.InvestorID, m_investorId) ||
        !writeField(request.InstrumentID, nativeInstrumentCode))
    {
        return AsterError(-1, "保证金率查询字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqQryInstrumentMarginRate(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询保证金率提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdMarginRateQueried;
    return AsterError();
}

AsterError AsterTdApi::queryCommissionRate(const std::string& nativeInstrumentCode)
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询手续费率");
    }
    if (nativeInstrumentCode.empty())
    {
        return AsterError(-1, "手续费率查询条件无效");
    }
    CThostFtdcQryInstrumentCommissionRateField request{};
    if (!writeField(request.BrokerID, m_brokerId) ||
        !writeField(request.InvestorID, m_investorId) ||
        !writeField(request.InstrumentID, nativeInstrumentCode))
    {
        return AsterError(-1, "手续费率查询字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqQryInstrumentCommissionRate(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询手续费率提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdCommissionRateQueried;
    return AsterError();
}

AsterError AsterTdApi::querySettlementInfo()
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询结算单");
    }
    CThostFtdcQrySettlementInfoField request{};
    if (!writeField(request.BrokerID, m_brokerId) ||
        !writeField(request.InvestorID, m_investorId))
    {
        return AsterError(-1, "结算单查询字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqQrySettlementInfo(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询结算单提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdSettlementInfoQueried;
    return AsterError();
}

AsterError AsterTdApi::querySettlementInfo(const AsterDate& tradingDate)
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询结算单");
    }
    if (!tradingDate.isValid())
    {
        return AsterError(-1, "结算单查询条件无效");
    }
    CThostFtdcQrySettlementInfoField request{};
    if (!writeField(request.BrokerID, m_brokerId) ||
        !writeField(request.InvestorID, m_investorId) ||
        !writeField(request.TradingDay, tradingDate.toString("yyyyMMdd")))
    {
        return AsterError(-1, "结算单查询字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqQrySettlementInfo(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询结算单提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdSettlementInfoQueried;
    return AsterError();
}

AsterError AsterTdApi::querySettlementConfirmation()
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询结算确认记录");
    }
    CThostFtdcQrySettlementInfoConfirmField request{};
    if (!writeField(request.BrokerID, m_brokerId) ||
        !writeField(request.InvestorID, m_investorId))
    {
        return AsterError(-1, "结算确认记录查询字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqQrySettlementInfoConfirm(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询结算确认记录提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdSettlementConfirmationQueried;
    return AsterError();
}

AsterError AsterTdApi::queryMaxOrderVolume(const std::string& nativeInstrumentCode,
                                           Aster::Direction direction,
                                           Aster::OffsetFlag offsetFlag,
                                           Aster::HedgeFlag hedgeFlag)
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能查询最大报单数量");
    }
    if (nativeInstrumentCode.empty())
    {
        return AsterError(-1, "最大报单数量查询条件无效");
    }
    CThostFtdcQryMaxOrderVolumeField request{};
    request.Direction = encode(direction);
    request.OffsetFlag = encode(offsetFlag);
    request.HedgeFlag = encode(hedgeFlag);
    if (!request.Direction || !request.OffsetFlag || !request.HedgeFlag)
    {
        return AsterError(-1, "查询条件编码无效");
    }
    if (!writeField(request.BrokerID, m_brokerId) ||
        !writeField(request.InvestorID, m_investorId) ||
        !writeField(request.InstrumentID, nativeInstrumentCode))
    {
        return AsterError(-1, "最大报单数量查询字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqQryMaxOrderVolume(&request, id);
    if (status != 0)
    {
        return AsterError(status, "查询最大报单数量提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdMaxOrderVolumeQueried;
    return AsterError();
}

AsterError AsterTdApi::confirmSettlement()
{
    checkThread();
    if (m_pendingId || !isLoggedIn())
    {
        return AsterError(-1, "当前交易会话不能确认结算单");
    }
    CThostFtdcSettlementInfoConfirmField request{};
    if (!writeField(request.BrokerID, m_brokerId) ||
        !writeField(request.InvestorID, m_investorId))
    {
        return AsterError(-1, "结算账户字段无效");
    }
    const int id = nextRequestId();
    const int status = m_api->ReqSettlementInfoConfirm(&request, id);
    if (status != 0)
    {
        return AsterError(status, "确认结算单提交失败");
    }
    m_pendingId = id;
    m_pendingEvent = &AsterEvent::TdSettlementConfirmed;
    return AsterError();
}

AsterError AsterTdApi::insertOrder(const AsterOrderRequest& input)
{
    checkThread();
    if (!isLoggedIn() || m_pendingEvent == &AsterEvent::TdLogoutFinished)
    {
        return AsterError(-1, "当前会话不能报单");
    }
    if (!input.isValid() || input.contingentCondition() != Aster::ContingentCondition::Immediately ||
        input.brokerId() != m_brokerId || input.investorId() != m_investorId ||
        (!input.userId().empty() && input.userId() != m_userId))
    {
        return AsterError(-1, "报单参数、操作类型或账户无效");
    }
    const decltype(m_nativeCodes)::const_iterator it = m_nativeCodes.find(input.instrumentCode());
    if (it == m_nativeCodes.end())
    {
        return AsterError(-1, "缺少真实合约的柜台编码");
    }
    if (!input.exchangeCode().empty() && input.exchangeCode() != m_exchanges.at(input.instrumentCode()))
    {
        return AsterError(-1, "委托合约与交易所不匹配");
    }
    const std::string memo = toGbk(input.memo());
    if (!input.memo().empty() && memo.empty())
    {
        return AsterError(-1, "无法编码委托备注");
    }
    CThostFtdcInputOrderField request{};
    if (!writeField(request.BrokerID, m_brokerId) ||
        !writeField(request.InvestorID, m_investorId) ||
        !writeField(request.UserID, m_userId) ||
        !writeField(request.InvestUnitID, input.investUnitId()) ||
        !writeField(request.InstrumentID, it->second) ||
        !writeField(request.ExchangeID, m_exchanges.at(input.instrumentCode())) ||
        !writeField(request.OrderRef, input.orderRef()) ||
        !writeField(request.IPAddress, input.ipAddress()) ||
        !writeField(request.MacAddress, input.macAddress()) ||
        !writeField(request.OrderMemo, memo) ||
        !writeField(request.AccountID, input.accountId()) ||
        !writeField(request.CurrencyID, input.currency()) ||
        !writeField(request.ClientID, input.clientId()) ||
        !writeField(request.BusinessUnit, input.businessUnit()) ||
        !writeField(request.GTDDate, input.gtdDate().toString("yyyyMMdd")))
    {
        return AsterError(-1, "报单字段超长或含空字符");
    }
    request.SessionReqSeq = input.sessionRequestSequence();
    request.Direction = encode(input.direction());
    request.CombOffsetFlag[0] = encode(input.offsetFlag());
    request.CombHedgeFlag[0] = encode(input.hedgeFlag());
    request.OrderPriceType = encode(input.priceType());
    request.LimitPrice = std::isfinite(input.limitPrice()) ? input.limitPrice() : 0.0;
    request.VolumeTotalOriginal = input.originalVolume();
    request.TimeCondition = encode(input.timeCondition());
    request.VolumeCondition = encode(input.volumeCondition());
    request.MinVolume = input.minVolume();
    request.ContingentCondition = encode(input.contingentCondition());
    request.StopPrice = std::isfinite(input.stopPrice()) ? input.stopPrice() : 0.0;
    request.ForceCloseReason = encode(input.forceCloseReason());
    request.IsAutoSuspend = input.isAutoSuspend();
    request.UserForceClose = input.isUserForceClose();
    request.IsSwapOrder = input.isSwapOrder();
    const int id = nextRequestId();
    request.RequestID = input.requestId() ? input.requestId() : id;
    const int status = m_api->ReqOrderInsert(&request, id);
    return status == 0 ? AsterError() : AsterError(status, "报单提交失败");
}

AsterError AsterTdApi::cancelOrder(const AsterOrderAction& input)
{
    checkThread();
    if (!isLoggedIn() || m_pendingEvent == &AsterEvent::TdLogoutFinished)
    {
        return AsterError(-1, "当前会话不能撤单");
    }
    if (!input.isValid() || !input.isCancel() ||
        input.brokerId() != m_brokerId || input.investorId() != m_investorId ||
        (!input.userId().empty() && input.userId() != m_userId))
    {
        return AsterError(-1, "撤单参数、操作类型或账户无效");
    }
    const decltype(m_nativeCodes)::const_iterator it = m_nativeCodes.find(input.instrumentCode());
    if (it == m_nativeCodes.end())
    {
        return AsterError(-1, "缺少真实合约的柜台编码");
    }
    if (!input.exchangeCode().empty() && input.exchangeCode() != m_exchanges.at(input.instrumentCode()))
    {
        return AsterError(-1, "委托合约与交易所不匹配");
    }
    const std::string memo = toGbk(input.memo());
    if (!input.memo().empty() && memo.empty())
    {
        return AsterError(-1, "无法编码委托备注");
    }
    CThostFtdcInputOrderActionField request{};
    if (!writeField(request.BrokerID, m_brokerId) ||
        !writeField(request.InvestorID, m_investorId) ||
        !writeField(request.UserID, m_userId) ||
        !writeField(request.InvestUnitID, input.investUnitId()) ||
        !writeField(request.InstrumentID, it->second) ||
        !writeField(request.ExchangeID, m_exchanges.at(input.instrumentCode())) ||
        !writeField(request.OrderRef, input.orderRef()) ||
        !writeField(request.IPAddress, input.ipAddress()) ||
        !writeField(request.MacAddress, input.macAddress()) ||
        !writeField(request.OrderMemo, memo) ||
        !writeField(request.OrderSysID, input.orderSysId()))
    {
        return AsterError(-1, "撤单字段超长或含空字符");
    }
    request.SessionReqSeq = input.sessionRequestSequence();
    request.ActionFlag = THOST_FTDC_AF_Delete;
    request.OrderActionRef = input.orderActionRef();
    request.FrontID = input.frontId();
    request.SessionID = input.sessionId();
    const int id = nextRequestId();
    request.RequestID = input.requestId() ? input.requestId() : id;
    const int status = m_api->ReqOrderAction(&request, id);
    return status == 0 ? AsterError() : AsterError(status, "撤单提交失败");
}

std::string AsterTdApi::version()
{
    return std::string(CThostFtdcTraderApi::GetApiVersion());
}

void AsterTdApi::checkThread() const
{
    if (std::this_thread::get_id() != m_ownerThread)
    {
        throw std::logic_error("请在应用主线程访问交易接口");
    }
}

int AsterTdApi::nextRequestId()
{
    do
    {
        m_requestId = m_requestId == std::numeric_limits<int>::max() ? 1 : m_requestId + 1;
    }
    while (m_requestId == m_pendingId);
    return m_requestId;
}

void AsterTdApi::resetSession(Aster::CtpState state)
{
    m_state = state;
    m_authenticated = false;
    m_brokerId.clear();
    m_userId.clear();
    m_investorId.clear();
    m_tradingDate = AsterDate();
    m_frontId = 0;
    m_sessionId = 0;
    m_maxOrderRef.clear();
    m_pendingId = 0;
    m_pendingEvent = nullptr;
    m_settlementBytes.clear();
    m_instruments.clear();
}

bool AsterTdApi::acceptResponse(const void* event, int requestId, bool finished)
{
    if (!requestId || requestId != m_pendingId || event != m_pendingEvent)
    {
        return false;
    }
    if (finished)
    {
        m_pendingId = 0;
        m_pendingEvent = nullptr;
    }
    return true;
}

std::string AsterTdApi::standardCode(const std::string& nativeCode) const
{
    const decltype(m_standardCodes)::const_iterator it = m_standardCodes.find(nativeCode);
    return it == m_standardCodes.end() ? std::string() : it->second;
}

void AsterTdApi::rememberInstrument(const AsterInstrument& instrument, const std::string& exchange)
{
    const std::string code = instrument.code();
    const std::string& native = instrument.nativeCode();
    if (code.empty() || native.empty() || exchange.empty())
    {
        return;
    }
    const decltype(m_nativeCodes)::iterator old = m_nativeCodes.find(code);
    if (old != m_nativeCodes.end())
    {
        m_standardCodes.erase(old->second);
    }
    const decltype(m_standardCodes)::iterator previous = m_standardCodes.find(native);
    if (previous != m_standardCodes.end())
    {
        m_exchanges.erase(previous->second);
        m_nativeCodes.erase(previous->second);
    }
    m_exchanges.insert_or_assign(code, exchange);
    m_standardCodes.insert_or_assign(native, code);
    m_nativeCodes.insert_or_assign(code, native);
}

void AsterTdApi::publishFailure(const void* event, AsterError error, int requestId)
{
    if (event == &AsterEvent::TdAuthenticationFinished)
    {
        asterApp.publish(AsterEvent::TdAuthenticationFinished, std::move(error));
        return;
    }
    if (event == &AsterEvent::TdLoginFinished)
    {
        asterApp.publish(AsterEvent::TdLoginFinished, std::move(error));
        return;
    }
    if (event == &AsterEvent::TdLogoutFinished)
    {
        asterApp.publish(AsterEvent::TdLogoutFinished, std::move(error));
        return;
    }
    if (event == &AsterEvent::TdPasswordUpdated)
    {
        asterApp.publish(AsterEvent::TdPasswordUpdated, std::move(error));
        return;
    }
    if (event == &AsterEvent::TdSettlementConfirmed)
    {
        asterApp.publish(AsterEvent::TdSettlementConfirmed, std::move(error));
        return;
    }
    if (event == &AsterEvent::TdExchangeQueried)
    {
        asterApp.publish(AsterEvent::TdExchangeQueried, AsterExchange(), std::move(error), requestId, true);
        return;
    }
    if (event == &AsterEvent::TdProductQueried)
    {
        asterApp.publish(AsterEvent::TdProductQueried, AsterProduct(), std::move(error), requestId, true);
        return;
    }
    if (event == &AsterEvent::TdInstrumentQueried)
    {
        asterApp.publish(AsterEvent::TdInstrumentQueried, AsterInstrument(), std::move(error), requestId, true);
        return;
    }
    if (event == &AsterEvent::TdInvestorQueried)
    {
        asterApp.publish(AsterEvent::TdInvestorQueried, AsterInvestor(), std::move(error), requestId, true);
        return;
    }
    if (event == &AsterEvent::TdAccountQueried)
    {
        asterApp.publish(AsterEvent::TdAccountQueried, AsterAccount(), std::move(error), requestId, true);
        return;
    }
    if (event == &AsterEvent::TdPositionQueried)
    {
        asterApp.publish(AsterEvent::TdPositionQueried, AsterPosition(), std::move(error), requestId, true);
        return;
    }
    if (event == &AsterEvent::TdPositionDetailQueried)
    {
        asterApp.publish(AsterEvent::TdPositionDetailQueried, AsterPositionDetail(), std::move(error), requestId, true);
        return;
    }
    if (event == &AsterEvent::TdOrderQueried)
    {
        asterApp.publish(AsterEvent::TdOrderQueried, AsterOrder(), std::move(error), requestId, true);
        return;
    }
    if (event == &AsterEvent::TdTradeQueried)
    {
        asterApp.publish(AsterEvent::TdTradeQueried, AsterTrade(), std::move(error), requestId, true);
        return;
    }
    if (event == &AsterEvent::TdMarginRateQueried)
    {
        asterApp.publish(AsterEvent::TdMarginRateQueried, AsterMarginRate(), std::move(error), requestId, true);
        return;
    }
    if (event == &AsterEvent::TdCommissionRateQueried)
    {
        asterApp.publish(AsterEvent::TdCommissionRateQueried, AsterCommissionRate(), std::move(error), requestId, true);
        return;
    }
    if (event == &AsterEvent::TdSettlementInfoQueried)
    {
        asterApp.publish(AsterEvent::TdSettlementInfoQueried, std::string(), std::move(error), requestId, true);
        return;
    }
    if (event == &AsterEvent::TdSettlementConfirmationQueried)
    {
        asterApp.publish(AsterEvent::TdSettlementConfirmationQueried, AsterDate(), std::move(error), requestId, true);
        return;
    }
    if (event == &AsterEvent::TdMaxOrderVolumeQueried)
    {
        asterApp.publish(AsterEvent::TdMaxOrderVolumeQueried, 0, std::move(error), requestId, true);
        return;
    }
    asterApp.publish(AsterEvent::TdError, std::move(error), requestId, true);
}

AsterExchange AsterTdApi::convert(const CThostFtdcExchangeField& data) const
{
    return AsterExchange(field(data.ExchangeID), fromGbk(field(data.ExchangeName)), AsterTimeZone(8 * 3600));
}

AsterProduct AsterTdApi::convert(const CThostFtdcProductField& data) const
{
    AsterProduct value;
    value.setExchangeCode(field(data.ExchangeID));
    value.setCode(field(data.ProductID));
    value.setName(fromGbk(field(data.ProductName)));
    value.setType(toProductType(data.ProductClass));
    value.setCurrency(field(data.TradeCurrencyID));
    return value;
}

AsterInstrument AsterTdApi::convert(const CThostFtdcInstrumentField& data) const
{
    AsterInstrument value;
    value.setProductCode(field(data.ProductID));
    value.setNativeCode(field(data.InstrumentID));
    value.setDelivery(data.DeliveryYear, data.DeliveryMonth);
    value.setName(fromGbk(field(data.InstrumentName)));
    value.setMultiplier(data.VolumeMultiple);
    value.setPriceTick(number(data.PriceTick));
    value.setMinMarketOrderVolume(data.MinMarketOrderVolume);
    value.setMaxMarketOrderVolume(data.MaxMarketOrderVolume);
    value.setMinLimitOrderVolume(data.MinLimitOrderVolume);
    value.setMaxLimitOrderVolume(data.MaxLimitOrderVolume);
    value.setCreateDate(AsterDate::fromString(field(data.CreateDate)));
    value.setOpenDate(AsterDate::fromString(field(data.OpenDate)));
    value.setExpireDate(AsterDate::fromString(field(data.ExpireDate)));
    value.setStartDeliveryDate(AsterDate::fromString(field(data.StartDelivDate)));
    value.setEndDeliveryDate(AsterDate::fromString(field(data.EndDelivDate)));
    value.setLifePhase(toInstrumentLifePhase(data.InstLifePhase));
    value.setTrading(data.IsTrading != 0);
    value.setPositionType(toPositionType(data.PositionType));
    value.setPositionDateType(toPositionDateType(data.PositionDateType));
    value.setLongMarginRatio(number(data.LongMarginRatio));
    value.setShortMarginRatio(number(data.ShortMarginRatio));
    value.setMaxMarginSide(data.MaxMarginSideAlgorithm == THOST_FTDC_MMSA_YES);
    return value;
}

AsterInvestor AsterTdApi::convert(const CThostFtdcInvestorField& data) const
{
    AsterInvestor value;
    value.setBrokerId(field(data.BrokerID));
    value.setInvestorId(field(data.InvestorID));
    value.setInvestorGroupId(field(data.InvestorGroupID));
    value.setName(fromGbk(field(data.InvestorName)));
    value.setIdCardType(toIdCardType(data.IdentifiedCardType));
    value.setIdCardNumber(field(data.IdentifiedCardNo));
    value.setActive(data.IsActive != 0);
    value.setTelephone(field(data.Telephone));
    value.setAddress(fromGbk(field(data.Address)));
    value.setOpenDate(AsterDate::fromString(field(data.OpenDate)));
    value.setMobile(field(data.Mobile));
    value.setCommissionModelId(field(data.CommModelID));
    value.setMarginModelId(field(data.MarginModelID));
    value.setOrderFrequencyControlled(data.IsOrderFreq == THOST_FTDC_EBL_True);
    value.setOpenVolumeLimited(data.IsOpenVolLimit == THOST_FTDC_EBL_True);
    return value;
}

AsterAccount AsterTdApi::convert(const CThostFtdcTradingAccountField& data) const
{
    AsterAccount value;
    value.setBrokerId(field(data.BrokerID));
    value.setAccountId(field(data.AccountID));
    value.setCurrency(field(data.CurrencyID));
    value.setBusinessType(toBusinessType(data.BizType));
    value.setPreviousMortgage(number(data.PreMortgage));
    value.setPreviousCredit(number(data.PreCredit));
    value.setPreviousDeposit(number(data.PreDeposit));
    value.setPreviousBalance(number(data.PreBalance));
    value.setPreviousMargin(number(data.PreMargin));
    value.setBalance(number(data.Balance));
    value.setAvailable(number(data.Available));
    value.setWithdrawQuota(number(data.WithdrawQuota));
    value.setReserve(number(data.Reserve));
    value.setReserveBalance(number(data.ReserveBalance));
    value.setCredit(number(data.Credit));
    value.setMortgage(number(data.Mortgage));
    value.setDeposit(number(data.Deposit));
    value.setWithdraw(number(data.Withdraw));
    value.setInterestBase(number(data.InterestBase));
    value.setInterest(number(data.Interest));
    value.setCashIn(number(data.CashIn));
    value.setMargin(number(data.CurrMargin));
    value.setExchangeMargin(number(data.ExchangeMargin));
    value.setDeliveryMargin(number(data.DeliveryMargin));
    value.setExchangeDeliveryMargin(number(data.ExchangeDeliveryMargin));
    value.setFrozenMargin(number(data.FrozenMargin));
    value.setFrozenCash(number(data.FrozenCash));
    value.setFrozenCommission(number(data.FrozenCommission));
    value.setCommission(number(data.Commission));
    value.setCloseProfit(number(data.CloseProfit));
    value.setPositionProfit(number(data.PositionProfit));
    value.setPreviousFundMortgageIn(number(data.PreFundMortgageIn));
    value.setPreviousFundMortgageOut(number(data.PreFundMortgageOut));
    value.setFundMortgageIn(number(data.FundMortgageIn));
    value.setFundMortgageOut(number(data.FundMortgageOut));
    value.setFundMortgageAvailable(number(data.FundMortgageAvailable));
    value.setMortgageableFund(number(data.MortgageableFund));
    value.setSpecialProductMargin(number(data.SpecProductMargin));
    value.setSpecialProductFrozenMargin(number(data.SpecProductFrozenMargin));
    value.setSpecialProductCommission(number(data.SpecProductCommission));
    value.setSpecialProductFrozenCommission(number(data.SpecProductFrozenCommission));
    value.setSpecialProductPositionProfit(number(data.SpecProductPositionProfit));
    value.setSpecialProductCloseProfit(number(data.SpecProductCloseProfit));
    value.setSpecialProductPositionProfitByAlgorithm(number(data.SpecProductPositionProfitByAlg));
    value.setSpecialProductExchangeMargin(number(data.SpecProductExchangeMargin));
    value.setFrozenSwap(number(data.FrozenSwap));
    value.setRemainingSwap(number(data.RemainSwap));
    value.setTradingDate(AsterDate::fromString(field(data.TradingDay)));
    value.setSettlementId(data.SettlementID);
    return value;
}

AsterPosition AsterTdApi::convert(const CThostFtdcInvestorPositionField& data) const
{
    AsterPosition value;
    value.setBrokerId(field(data.BrokerID));
    value.setInvestorId(field(data.InvestorID));
    value.setExchangeCode(field(data.ExchangeID));
    value.setInstrumentCode(standardCode(field(data.InstrumentID)));
    value.setInvestUnitId(field(data.InvestUnitID));
    value.setDirection(toPositionDirection(data.PosiDirection));
    value.setHedgeFlag(toHedgeFlag(data.HedgeFlag));
    value.setPositionDate(toPositionDate(data.PositionDate));
    value.setVolume(data.Position);
    value.setYesterdayVolume(data.YdPosition);
    value.setTodayVolume(data.TodayPosition);
    value.setOpenVolume(data.OpenVolume);
    value.setCloseVolume(data.CloseVolume);
    value.setLongFrozen(data.LongFrozen);
    value.setShortFrozen(data.ShortFrozen);
    value.setLongFrozenAmount(number(data.LongFrozenAmount));
    value.setShortFrozenAmount(number(data.ShortFrozenAmount));
    value.setFrozenMargin(number(data.FrozenMargin));
    value.setFrozenCash(number(data.FrozenCash));
    value.setFrozenCommission(number(data.FrozenCommission));
    value.setOpenAmount(number(data.OpenAmount));
    value.setCloseAmount(number(data.CloseAmount));
    value.setOpenCost(number(data.OpenCost));
    value.setPositionCost(number(data.PositionCost));
    value.setPositionCostOffset(number(data.PositionCostOffset));
    value.setPreviousMargin(number(data.PreMargin));
    value.setMargin(number(data.UseMargin));
    value.setExchangeMargin(number(data.ExchangeMargin));
    value.setMarginRateByMoney(number(data.MarginRateByMoney));
    value.setMarginRateByVolume(number(data.MarginRateByVolume));
    value.setCashIn(number(data.CashIn));
    value.setCommission(number(data.Commission));
    value.setCloseProfit(number(data.CloseProfit));
    value.setPositionProfit(number(data.PositionProfit));
    value.setCloseProfitByDate(number(data.CloseProfitByDate));
    value.setCloseProfitByTrade(number(data.CloseProfitByTrade));
    value.setPreviousSettlementPrice(number(data.PreSettlementPrice));
    value.setSettlementPrice(number(data.SettlementPrice));
    value.setTradingDate(AsterDate::fromString(field(data.TradingDay)));
    value.setSettlementId(data.SettlementID);
    return value;
}

AsterPositionDetail AsterTdApi::convert(const CThostFtdcInvestorPositionDetailField& data) const
{
    AsterPositionDetail value;
    value.setBrokerId(field(data.BrokerID));
    value.setInvestorId(field(data.InvestorID));
    value.setExchangeCode(field(data.ExchangeID));
    value.setInstrumentCode(standardCode(field(data.InstrumentID)));
    value.setInvestUnitId(field(data.InvestUnitID));
    value.setCombinationInstrumentCode(standardCode(field(data.CombInstrumentID)));
    value.setTradeId(field(data.TradeID));
    value.setDirection(toDirection(data.Direction));
    value.setHedgeFlag(toHedgeFlag(data.HedgeFlag));
    value.setTradeType(toTradeType(data.TradeType));
    value.setSpecialPositionType(toSpecialPositionType(data.SpecPosiType));
    value.setOpenDate(AsterDate::fromString(field(data.OpenDate)));
    value.setOpenPrice(number(data.OpenPrice));
    value.setVolume(data.Volume);
    value.setCloseVolume(data.CloseVolume);
    value.setCloseAmount(number(data.CloseAmount));
    value.setTimeFirstVolume(data.TimeFirstVolume);
    value.setCloseProfitByDate(number(data.CloseProfitByDate));
    value.setCloseProfitByTrade(number(data.CloseProfitByTrade));
    value.setPositionProfitByDate(number(data.PositionProfitByDate));
    value.setPositionProfitByTrade(number(data.PositionProfitByTrade));
    value.setMargin(number(data.Margin));
    value.setExchangeMargin(number(data.ExchMargin));
    value.setMarginRateByMoney(number(data.MarginRateByMoney));
    value.setMarginRateByVolume(number(data.MarginRateByVolume));
    value.setPreviousSettlementPrice(number(data.LastSettlementPrice));
    value.setSettlementPrice(number(data.SettlementPrice));
    value.setTradingDate(AsterDate::fromString(field(data.TradingDay)));
    value.setSettlementId(data.SettlementID);
    return value;
}

AsterOrder AsterTdApi::convert(const CThostFtdcOrderField& data) const
{
    const AsterDate date = AsterDate::fromString(field(data.InsertDate));
    const AsterTimeZone zone(8 * 3600);
    AsterOrder value;
    value.setBrokerId(field(data.BrokerID));
    value.setInvestorId(field(data.InvestorID));
    value.setUserId(field(data.UserID));
    value.setAccountId(field(data.AccountID));
    value.setInvestUnitId(field(data.InvestUnitID));
    value.setExchangeCode(field(data.ExchangeID));
    value.setInstrumentCode(standardCode(field(data.InstrumentID)));
    value.setOrderRef(field(data.OrderRef));
    value.setOrderLocalId(field(data.OrderLocalID));
    value.setOrderSysId(field(data.OrderSysID));
    value.setFrontId(data.FrontID);
    value.setSessionId(data.SessionID);
    value.setRequestId(data.RequestID);
    value.setDirection(toDirection(data.Direction));
    value.setOffsetFlag(toOffsetFlag(data.CombOffsetFlag[0]));
    value.setHedgeFlag(toHedgeFlag(data.CombHedgeFlag[0]));
    value.setPriceType(toOrderPriceType(data.OrderPriceType));
    value.setLimitPrice(number(data.LimitPrice));
    value.setTimeCondition(toTimeCondition(data.TimeCondition));
    value.setGtdDate(AsterDate::fromString(field(data.GTDDate)));
    value.setVolumeCondition(toVolumeCondition(data.VolumeCondition));
    value.setMinVolume(data.MinVolume);
    value.setContingentCondition(toContingentCondition(data.ContingentCondition));
    value.setStopPrice(number(data.StopPrice));
    value.setForceCloseReason(toForceCloseReason(data.ForceCloseReason));
    value.setAutoSuspend(data.IsAutoSuspend != 0);
    value.setUserForceClose(data.UserForceClose != 0);
    value.setSwapOrder(data.IsSwapOrder != 0);
    value.setOriginalVolume(data.VolumeTotalOriginal);
    value.setTradedVolume(data.VolumeTraded);
    value.setRemainingVolume(data.VolumeTotal);
    value.setStatus(toOrderStatus(data.OrderStatus));
    value.setSubmitStatus(toOrderSubmitStatus(data.OrderSubmitStatus));
    value.setSource(toOrderSource(data.OrderSource));
    value.setType(toOrderType(data.OrderType));
    value.setSequence(data.SequenceNo);
    value.setStatusMessage(fromGbk(field(data.StatusMsg)));
    value.setMemo(fromGbk(field(data.OrderMemo)));
    value.setTradingDate(AsterDate::fromString(field(data.TradingDay)));
    value.setInsertTime(AsterDateTime(date, AsterTime::fromString(field(data.InsertTime)), zone));
    value.setActiveTime(AsterDateTime(date, AsterTime::fromString(field(data.ActiveTime)), zone));
    value.setSuspendTime(AsterDateTime(date, AsterTime::fromString(field(data.SuspendTime)), zone));
    value.setUpdateTime(AsterDateTime(date, AsterTime::fromString(field(data.UpdateTime)), zone));
    value.setCancelTime(AsterDateTime(date, AsterTime::fromString(field(data.CancelTime)), zone));
    return value;
}

AsterTrade AsterTdApi::convert(const CThostFtdcTradeField& data) const
{
    const AsterDate date = AsterDate::fromString(field(data.TradeDate));
    const AsterTimeZone zone(8 * 3600);
    AsterTrade value;
    value.setBrokerId(field(data.BrokerID));
    value.setInvestorId(field(data.InvestorID));
    value.setUserId(field(data.UserID));
    value.setInvestUnitId(field(data.InvestUnitID));
    value.setExchangeCode(field(data.ExchangeID));
    value.setInstrumentCode(standardCode(field(data.InstrumentID)));
    value.setTradeId(field(data.TradeID));
    value.setOrderRef(field(data.OrderRef));
    value.setOrderSysId(field(data.OrderSysID));
    value.setOrderLocalId(field(data.OrderLocalID));
    value.setBrokerOrderSequence(data.BrokerOrderSeq);
    value.setSequence(data.SequenceNo);
    value.setSettlementId(data.SettlementID);
    value.setDirection(toDirection(data.Direction));
    value.setOffsetFlag(toOffsetFlag(data.OffsetFlag));
    value.setHedgeFlag(toHedgeFlag(data.HedgeFlag));
    value.setPrice(number(data.Price));
    value.setVolume(data.Volume);
    value.setType(toTradeType(data.TradeType));
    value.setPriceSource(toPriceSource(data.PriceSource));
    value.setSource(toTradeSource(data.TradeSource));
    value.setTradingRole(toTradingRole(data.TradingRole));
    value.setTradingDate(AsterDate::fromString(field(data.TradingDay)));
    value.setTradeTime(AsterDateTime(date, AsterTime::fromString(field(data.TradeTime)), zone));
    return value;
}

AsterMarginRate AsterTdApi::convert(const CThostFtdcInstrumentMarginRateField& data) const
{
    AsterMarginRate value;
    value.setBrokerId(field(data.BrokerID));
    value.setInvestorId(field(data.InvestorID));
    value.setInvestUnitId(field(data.InvestUnitID));
    value.setExchangeCode(field(data.ExchangeID));
    value.setInstrumentCode(standardCode(field(data.InstrumentID)));
    value.setInvestorRange(toInvestorRange(data.InvestorRange));
    value.setHedgeFlag(toHedgeFlag(data.HedgeFlag));
    value.setLongMarginRatioByMoney(number(data.LongMarginRatioByMoney));
    value.setLongMarginRatioByVolume(number(data.LongMarginRatioByVolume));
    value.setShortMarginRatioByMoney(number(data.ShortMarginRatioByMoney));
    value.setShortMarginRatioByVolume(number(data.ShortMarginRatioByVolume));
    value.setRelative(data.IsRelative != 0);
    return value;
}

AsterCommissionRate AsterTdApi::convert(const CThostFtdcInstrumentCommissionRateField& data) const
{
    AsterCommissionRate value;
    value.setBrokerId(field(data.BrokerID));
    value.setInvestorId(field(data.InvestorID));
    value.setInvestUnitId(field(data.InvestUnitID));
    value.setExchangeCode(field(data.ExchangeID));
    value.setInstrumentCode(standardCode(field(data.InstrumentID)));
    value.setInvestorRange(toInvestorRange(data.InvestorRange));
    value.setBusinessType(toBusinessType(data.BizType));
    value.setOpenRatioByMoney(number(data.OpenRatioByMoney));
    value.setOpenRatioByVolume(number(data.OpenRatioByVolume));
    value.setCloseRatioByMoney(number(data.CloseRatioByMoney));
    value.setCloseRatioByVolume(number(data.CloseRatioByVolume));
    value.setCloseTodayRatioByMoney(number(data.CloseTodayRatioByMoney));
    value.setCloseTodayRatioByVolume(number(data.CloseTodayRatioByVolume));
    return value;
}

void AsterTdApi::onMarketLoaded(const AsterMarket& market)
{
    m_exchanges.clear();
    m_nativeCodes.clear();
    m_standardCodes.clear();
    for (const AsterInstrument* instrument : market.instruments())
    {
        const AsterExchange* exchange = market.exchange(*instrument);
        if (exchange)
        {
            rememberInstrument(*instrument, exchange->code());
        }
    }
}

void AsterTdApi::onConnected()
{
    if (m_state == Aster::CtpState::Connecting)
    {
        m_state = Aster::CtpState::Connected;
        asterApp.publish(AsterEvent::TdConnected);
    }
}

void AsterTdApi::onDisconnected(int reason)
{
    const std::weak_ptr<const void> session = m_session;
    const int id = m_pendingId;
    const void* event = m_pendingEvent;
    resetSession(Aster::CtpState::Connecting);
    if (id)
    {
        publishFailure(event, AsterError(-1, "交易前置断开，请求结果未确认"), id);
    }
    if (!session.expired())
    {
        asterApp.publish(AsterEvent::TdDisconnected, reason);
    }
}

void AsterTdApi::onHeartbeatWarning(int seconds)
{
    if (isConnected())
    {
        asterApp.publish(AsterEvent::TdHeartbeatWarning, seconds);
    }
}

void AsterTdApi::onAuthenticationFinished(AsterError error, int requestId)
{
    if (!acceptResponse(&AsterEvent::TdAuthenticationFinished, requestId, true))
    {
        return;
    }
    m_authenticated = !error;
    if (error)
    {
        m_brokerId.clear();
        m_userId.clear();
    }
    asterApp.publish(AsterEvent::TdAuthenticationFinished, std::move(error));
}

void AsterTdApi::onLoginFinished(const CThostFtdcRspUserLoginField& login, AsterError error, int requestId)
{
    if (!acceptResponse(&AsterEvent::TdLoginFinished, requestId, true))
    {
        return;
    }
    const AsterDate date = AsterDate::fromString(field(login.TradingDay));
    if (!error && (!date.isValid() || field(login.BrokerID) != m_brokerId || field(login.UserID) != m_userId))
    {
        error = AsterError(-1, "交易登录回报的身份或交易日无效");
    }
    m_state = error ? Aster::CtpState::Connected : Aster::CtpState::LoggedIn;
    if (!error)
    {
        m_tradingDate = date;
        m_frontId = login.FrontID;
        m_sessionId = login.SessionID;
        m_maxOrderRef = field(login.MaxOrderRef);
        m_investorId = m_userId;
    }
    asterApp.publish(AsterEvent::TdLoginFinished, std::move(error));
}

void AsterTdApi::onLogoutFinished(AsterError error, int requestId)
{
    if (!acceptResponse(&AsterEvent::TdLogoutFinished, requestId, true))
    {
        return;
    }
    if (!error)
    {
        resetSession(Aster::CtpState::Connected);
    }
    asterApp.publish(AsterEvent::TdLogoutFinished, std::move(error));
}

void AsterTdApi::onPasswordUpdated(AsterError error, int requestId)
{
    if (!acceptResponse(&AsterEvent::TdPasswordUpdated, requestId, true))
    {
        return;
    }
    asterApp.publish(AsterEvent::TdPasswordUpdated, std::move(error));
}

void AsterTdApi::onSettlementConfirmed(AsterError error, int requestId)
{
    if (!acceptResponse(&AsterEvent::TdSettlementConfirmed, requestId, true))
    {
        return;
    }
    asterApp.publish(AsterEvent::TdSettlementConfirmed, std::move(error));
}

void AsterTdApi::onError(AsterError error, int requestId, bool isLast)
{
    if (!error)
    {
        error = AsterError(-1, "交易柜台返回空错误信息");
    }
    const void* event = m_pendingEvent;
    if (acceptResponse(event, requestId, true))
    {
        if (m_state == Aster::CtpState::LoggingIn)
        {
            m_state = Aster::CtpState::Connected;
        }
        m_instruments.clear();
        m_settlementBytes.clear();
        publishFailure(event, std::move(error), requestId);
        return;
    }
    asterApp.publish(AsterEvent::TdError, std::move(error), requestId, isLast);
}

void AsterTdApi::onExchangeQueried(const std::optional<CThostFtdcExchangeField>& data,
                                   AsterError error,
                                   int requestId,
                                   bool isLast)
{
    if (requestId != m_pendingId || m_pendingEvent != &AsterEvent::TdExchangeQueried)
    {
        return;
    }
    AsterExchange value;
    if (data && !error)
    {
        value = convert(*data);
    }
    isLast = isLast || error.hasError();
    acceptResponse(&AsterEvent::TdExchangeQueried, requestId, isLast);
    asterApp.publish(AsterEvent::TdExchangeQueried, std::move(value), std::move(error), requestId, isLast);
}

void AsterTdApi::onProductQueried(const std::optional<CThostFtdcProductField>& data,
                                  AsterError error,
                                  int requestId,
                                  bool isLast)
{
    if (requestId != m_pendingId || m_pendingEvent != &AsterEvent::TdProductQueried)
    {
        return;
    }
    AsterProduct value;
    if (data && !error)
    {
        value = convert(*data);
    }
    isLast = isLast || error.hasError();
    acceptResponse(&AsterEvent::TdProductQueried, requestId, isLast);
    asterApp.publish(AsterEvent::TdProductQueried, std::move(value), std::move(error), requestId, isLast);
}

void AsterTdApi::onInstrumentQueried(const std::optional<CThostFtdcInstrumentField>& data,
                                     AsterError error,
                                     int requestId,
                                     bool isLast)
{
    if (requestId != m_pendingId || m_pendingEvent != &AsterEvent::TdInstrumentQueried)
    {
        return;
    }
    AsterInstrument value;
    if (data && !error)
    {
        if (data->ProductClass != THOST_FTDC_PC_Futures)
        {
            if (!isLast)
            {
                return;
            }
        }
        else
        {
            value = convert(*data);
            if (value.code().empty() || value.nativeCode().empty() || !data->ExchangeID[0])
            {
                error = AsterError(-1, "合约编码或交割年月无效");
            }
            else
            {
                m_instruments.emplace_back(value, field(data->ExchangeID));
            }
        }
    }
    isLast = isLast || error.hasError();
    acceptResponse(&AsterEvent::TdInstrumentQueried, requestId, isLast);
    if (isLast)
    {
        if (!error)
        {
            if (m_fullQuery)
            {
                m_exchanges.clear();
                m_nativeCodes.clear();
                m_standardCodes.clear();
            }
            for (const std::pair<AsterInstrument, std::string>& instrument : m_instruments)
            {
                rememberInstrument(instrument.first, instrument.second);
            }
        }
        m_instruments.clear();
    }
    asterApp.publish(AsterEvent::TdInstrumentQueried, std::move(value), std::move(error), requestId, isLast);
}

void AsterTdApi::onInvestorQueried(const std::optional<CThostFtdcInvestorField>& data,
                                   AsterError error,
                                   int requestId,
                                   bool isLast)
{
    if (requestId != m_pendingId || m_pendingEvent != &AsterEvent::TdInvestorQueried)
    {
        return;
    }
    AsterInvestor value;
    if (data && !error)
    {
        value = convert(*data);
        if (!value.investorId().empty() && value.brokerId() == m_brokerId)
        {
            m_investorId = value.investorId();
        }
    }
    isLast = isLast || error.hasError();
    acceptResponse(&AsterEvent::TdInvestorQueried, requestId, isLast);
    asterApp.publish(AsterEvent::TdInvestorQueried, std::move(value), std::move(error), requestId, isLast);
}

void AsterTdApi::onAccountQueried(const std::optional<CThostFtdcTradingAccountField>& data,
                                  AsterError error,
                                  int requestId,
                                  bool isLast)
{
    if (requestId != m_pendingId || m_pendingEvent != &AsterEvent::TdAccountQueried)
    {
        return;
    }
    AsterAccount value;
    if (data && !error)
    {
        value = convert(*data);
    }
    isLast = isLast || error.hasError();
    acceptResponse(&AsterEvent::TdAccountQueried, requestId, isLast);
    asterApp.publish(AsterEvent::TdAccountQueried, std::move(value), std::move(error), requestId, isLast);
}

void AsterTdApi::onPositionQueried(const std::optional<CThostFtdcInvestorPositionField>& data,
                                   AsterError error,
                                   int requestId,
                                   bool isLast)
{
    if (requestId != m_pendingId || m_pendingEvent != &AsterEvent::TdPositionQueried)
    {
        return;
    }
    AsterPosition value;
    if (data && !error)
    {
        value = convert(*data);
        if (value.instrumentCode().empty())
        {
            error = AsterError(-1, std::string("未找到持仓合约映射 ") + field(data->InstrumentID));
        }
    }
    isLast = isLast || error.hasError();
    acceptResponse(&AsterEvent::TdPositionQueried, requestId, isLast);
    asterApp.publish(AsterEvent::TdPositionQueried, std::move(value), std::move(error), requestId, isLast);
}

void AsterTdApi::onPositionDetailQueried(const std::optional<CThostFtdcInvestorPositionDetailField>& data,
                                         AsterError error,
                                         int requestId,
                                         bool isLast)
{
    if (requestId != m_pendingId || m_pendingEvent != &AsterEvent::TdPositionDetailQueried)
    {
        return;
    }
    AsterPositionDetail value;
    if (data && !error)
    {
        value = convert(*data);
        if (value.instrumentCode().empty())
        {
            error = AsterError(-1, std::string("未找到持仓明细合约映射 ") + field(data->InstrumentID));
        }
    }
    isLast = isLast || error.hasError();
    acceptResponse(&AsterEvent::TdPositionDetailQueried, requestId, isLast);
    asterApp.publish(AsterEvent::TdPositionDetailQueried, std::move(value), std::move(error), requestId, isLast);
}

void AsterTdApi::onOrderQueried(const std::optional<CThostFtdcOrderField>& data,
                                AsterError error,
                                int requestId,
                                bool isLast)
{
    if (requestId != m_pendingId || m_pendingEvent != &AsterEvent::TdOrderQueried)
    {
        return;
    }
    AsterOrder value;
    if (data && !error)
    {
        value = convert(*data);
        if (value.instrumentCode().empty())
        {
            error = AsterError(-1, std::string("未找到委托合约映射 ") + field(data->InstrumentID));
        }
    }
    isLast = isLast || error.hasError();
    acceptResponse(&AsterEvent::TdOrderQueried, requestId, isLast);
    asterApp.publish(AsterEvent::TdOrderQueried, std::move(value), std::move(error), requestId, isLast);
}

void AsterTdApi::onTradeQueried(const std::optional<CThostFtdcTradeField>& data,
                                AsterError error,
                                int requestId,
                                bool isLast)
{
    if (requestId != m_pendingId || m_pendingEvent != &AsterEvent::TdTradeQueried)
    {
        return;
    }
    AsterTrade value;
    if (data && !error)
    {
        value = convert(*data);
        if (value.instrumentCode().empty())
        {
            error = AsterError(-1, std::string("未找到成交合约映射 ") + field(data->InstrumentID));
        }
    }
    isLast = isLast || error.hasError();
    acceptResponse(&AsterEvent::TdTradeQueried, requestId, isLast);
    asterApp.publish(AsterEvent::TdTradeQueried, std::move(value), std::move(error), requestId, isLast);
}

void AsterTdApi::onMarginRateQueried(const std::optional<CThostFtdcInstrumentMarginRateField>& data,
                                     AsterError error,
                                     int requestId,
                                     bool isLast)
{
    if (requestId != m_pendingId || m_pendingEvent != &AsterEvent::TdMarginRateQueried)
    {
        return;
    }
    AsterMarginRate value;
    if (data && !error)
    {
        value = convert(*data);
        if (value.instrumentCode().empty())
        {
            error = AsterError(-1, std::string("未找到保证金率合约映射 ") + field(data->InstrumentID));
        }
    }
    isLast = isLast || error.hasError();
    acceptResponse(&AsterEvent::TdMarginRateQueried, requestId, isLast);
    asterApp.publish(AsterEvent::TdMarginRateQueried, std::move(value), std::move(error), requestId, isLast);
}

void AsterTdApi::onCommissionRateQueried(const std::optional<CThostFtdcInstrumentCommissionRateField>& data,
                                         AsterError error,
                                         int requestId,
                                         bool isLast)
{
    if (requestId != m_pendingId || m_pendingEvent != &AsterEvent::TdCommissionRateQueried)
    {
        return;
    }
    AsterCommissionRate value;
    if (data && !error)
    {
        value = convert(*data);
        if (value.instrumentCode().empty())
        {
            error = AsterError(-1, std::string("未找到手续费率合约映射 ") + field(data->InstrumentID));
        }
    }
    isLast = isLast || error.hasError();
    acceptResponse(&AsterEvent::TdCommissionRateQueried, requestId, isLast);
    asterApp.publish(AsterEvent::TdCommissionRateQueried, std::move(value), std::move(error), requestId, isLast);
}

void AsterTdApi::onSettlementInfoQueried(const std::optional<CThostFtdcSettlementInfoField>& data,
                                         AsterError error,
                                         int requestId,
                                         bool isLast)
{
    if (requestId != m_pendingId || m_pendingEvent != &AsterEvent::TdSettlementInfoQueried)
    {
        return;
    }
    std::string value;
    if (data && !error)
    {
        m_settlementBytes.append(field(data->Content));
    }
    isLast = isLast || error.hasError();
    acceptResponse(&AsterEvent::TdSettlementInfoQueried, requestId, isLast);
    if (!isLast)
    {
        return;
    }
    if (!error)
    {
        value = fromGbk(m_settlementBytes);
        if (!m_settlementBytes.empty() && value.empty())
        {
            error = AsterError(-1, "结算单编码无效");
        }
    }
    m_settlementBytes.clear();
    asterApp.publish(AsterEvent::TdSettlementInfoQueried, std::move(value), std::move(error), requestId, isLast);
}

void AsterTdApi::onSettlementConfirmationQueried(const std::optional<CThostFtdcSettlementInfoConfirmField>& data,
                                                 AsterError error,
                                                 int requestId,
                                                 bool isLast)
{
    if (requestId != m_pendingId || m_pendingEvent != &AsterEvent::TdSettlementConfirmationQueried)
    {
        return;
    }
    AsterDate value;
    if (data && !error)
    {
        value = AsterDate::fromString(field(data->ConfirmDate));
    }
    isLast = isLast || error.hasError();
    acceptResponse(&AsterEvent::TdSettlementConfirmationQueried, requestId, isLast);
    asterApp.publish(AsterEvent::TdSettlementConfirmationQueried, std::move(value), std::move(error), requestId, isLast);
}

void AsterTdApi::onMaxOrderVolumeQueried(const std::optional<CThostFtdcQryMaxOrderVolumeField>& data,
                                         AsterError error,
                                         int requestId,
                                         bool isLast)
{
    if (requestId != m_pendingId || m_pendingEvent != &AsterEvent::TdMaxOrderVolumeQueried)
    {
        return;
    }
    int value = 0;
    if (data && !error)
    {
        value = data->MaxVolume;
    }
    isLast = isLast || error.hasError();
    acceptResponse(&AsterEvent::TdMaxOrderVolumeQueried, requestId, isLast);
    asterApp.publish(AsterEvent::TdMaxOrderVolumeQueried, std::move(value), std::move(error), requestId, isLast);
}

void AsterTdApi::onOrderReceived(const CThostFtdcOrderField& data)
{
    if (!isLoggedIn())
    {
        return;
    }
    AsterOrder value = convert(data);
    if (value.instrumentCode().empty())
    {
        asterApp.publish(AsterEvent::TdError, AsterError(-1, std::string("请核对未映射的委托 ") +
                         field(data.InstrumentID) + " " + field(data.OrderRef)), 0, true);
        return;
    }
    asterApp.publish(AsterEvent::TdOrderReceived, std::move(value));
}

void AsterTdApi::onTradeReceived(const CThostFtdcTradeField& data)
{
    if (!isLoggedIn())
    {
        return;
    }
    AsterTrade value = convert(data);
    if (value.instrumentCode().empty())
    {
        asterApp.publish(AsterEvent::TdError, AsterError(-1, std::string("请核对未映射的成交 ") +
                         field(data.InstrumentID) + " " + field(data.TradeID)), 0, true);
        return;
    }
    asterApp.publish(AsterEvent::TdTradeReceived, std::move(value));
}

void AsterTdApi::onOrderInsertFailed(std::string reference, AsterError error, int requestId)
{
    if (!error)
    {
        error = AsterError(-1, "柜台返回未说明原因的报单错误");
    }
    asterApp.publish(AsterEvent::TdOrderInsertFailed, std::move(reference), std::move(error), requestId);
}

void AsterTdApi::onOrderActionFailed(int reference, AsterError error, int requestId)
{
    if (!error)
    {
        error = AsterError(-1, "柜台返回未说明原因的撤单错误");
    }
    asterApp.publish(AsterEvent::TdOrderActionFailed, reference, std::move(error), requestId);
}

void AsterTdApi::onInstrumentStatusChanged(std::string exchange, std::string code, std::string status)
{
    if (isConnected())
    {
        asterApp.publish(AsterEvent::TdInstrumentStatusChanged, std::move(exchange), std::move(code), std::move(status));
    }
}

void AsterTdApi::OnFrontConnected()
{
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onConnected, this));
}

void AsterTdApi::OnFrontDisconnected(int reason)
{
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onDisconnected, this, reason));
}

void AsterTdApi::OnHeartBeatWarning(int seconds)
{
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onHeartbeatWarning, this, seconds));
}

void AsterTdApi::OnRspAuthenticate(CThostFtdcRspAuthenticateField* data,
                                   CThostFtdcRspInfoField* info,
                                   int requestId,
                                   bool isLast)
{
    AsterError error = responseError(info);
    if (!error && !isLast)
    {
        return;
    }
    if (!error && !data)
    {
        error = AsterError(-1, "客户端认证回报缺少数据");
    }
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onAuthenticationFinished, this, std::move(error), requestId));
}

void AsterTdApi::OnRspUserLogin(CThostFtdcRspUserLoginField* data, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterError error = responseError(info);
    if (!error && !isLast)
    {
        return;
    }
    if (!error && !data)
    {
        error = AsterError(-1, "登录回报缺少数据");
    }
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onLoginFinished, this, data ? *data : CThostFtdcRspUserLoginField(),
                                            std::move(error), requestId));
}

void AsterTdApi::OnRspUserLogout(CThostFtdcUserLogoutField* data, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterError error = responseError(info);
    if (!error && !isLast)
    {
        return;
    }
    if (!error && !data)
    {
        error = AsterError(-1, "登出回报缺少数据");
    }
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onLogoutFinished, this, std::move(error), requestId));
}

void AsterTdApi::OnRspUserPasswordUpdate(CThostFtdcUserPasswordUpdateField* data,
                                         CThostFtdcRspInfoField* info,
                                         int requestId,
                                         bool isLast)
{
    AsterError error = responseError(info);
    if (!error && !isLast)
    {
        return;
    }
    if (!error && !data)
    {
        error = AsterError(-1, "修改密码回报缺少数据");
    }
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onPasswordUpdated, this, std::move(error), requestId));
}

void AsterTdApi::OnRspSettlementInfoConfirm(CThostFtdcSettlementInfoConfirmField* data,
                                            CThostFtdcRspInfoField* info,
                                            int requestId,
                                            bool isLast)
{
    AsterError error = responseError(info);
    if (!error && !isLast)
    {
        return;
    }
    if (!error && !data)
    {
        error = AsterError(-1, "结算确认回报缺少数据");
    }
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onSettlementConfirmed, this, std::move(error), requestId));
}

void AsterTdApi::OnRspError(CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onError, this, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryExchange(CThostFtdcExchangeField* data, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    std::optional<CThostFtdcExchangeField> snapshot;
    if (data)
    {
        snapshot.emplace(*data);
    }
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onExchangeQueried, this, std::move(snapshot),
                                            responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryProduct(CThostFtdcProductField* data, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    std::optional<CThostFtdcProductField> snapshot;
    if (data)
    {
        snapshot.emplace(*data);
    }
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onProductQueried, this, std::move(snapshot),
                                            responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryInstrument(CThostFtdcInstrumentField* data,
                                    CThostFtdcRspInfoField* info,
                                    int requestId,
                                    bool isLast)
{
    std::optional<CThostFtdcInstrumentField> snapshot;
    if (data)
    {
        snapshot.emplace(*data);
    }
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onInstrumentQueried, this, std::move(snapshot),
                                            responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryInvestor(CThostFtdcInvestorField* data, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    std::optional<CThostFtdcInvestorField> snapshot;
    if (data)
    {
        snapshot.emplace(*data);
    }
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onInvestorQueried, this, std::move(snapshot),
                                            responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryTradingAccount(CThostFtdcTradingAccountField* data,
                                        CThostFtdcRspInfoField* info,
                                        int requestId,
                                        bool isLast)
{
    std::optional<CThostFtdcTradingAccountField> snapshot;
    if (data)
    {
        snapshot.emplace(*data);
    }
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onAccountQueried, this, std::move(snapshot),
                                            responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryInvestorPosition(CThostFtdcInvestorPositionField* data,
                                          CThostFtdcRspInfoField* info,
                                          int requestId,
                                          bool isLast)
{
    std::optional<CThostFtdcInvestorPositionField> snapshot;
    if (data)
    {
        snapshot.emplace(*data);
    }
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onPositionQueried, this, std::move(snapshot),
                                            responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryInvestorPositionDetail(CThostFtdcInvestorPositionDetailField* data,
                                                CThostFtdcRspInfoField* info,
                                                int requestId,
                                                bool isLast)
{
    std::optional<CThostFtdcInvestorPositionDetailField> snapshot;
    if (data)
    {
        snapshot.emplace(*data);
    }
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onPositionDetailQueried, this, std::move(snapshot),
                                            responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryOrder(CThostFtdcOrderField* data, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    std::optional<CThostFtdcOrderField> snapshot;
    if (data)
    {
        snapshot.emplace(*data);
    }
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onOrderQueried, this, std::move(snapshot),
                                            responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryTrade(CThostFtdcTradeField* data, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    std::optional<CThostFtdcTradeField> snapshot;
    if (data)
    {
        snapshot.emplace(*data);
    }
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onTradeQueried, this, std::move(snapshot),
                                            responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryInstrumentMarginRate(CThostFtdcInstrumentMarginRateField* data,
                                              CThostFtdcRspInfoField* info,
                                              int requestId,
                                              bool isLast)
{
    std::optional<CThostFtdcInstrumentMarginRateField> snapshot;
    if (data)
    {
        snapshot.emplace(*data);
    }
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onMarginRateQueried, this, std::move(snapshot),
                                            responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryInstrumentCommissionRate(CThostFtdcInstrumentCommissionRateField* data,
                                                  CThostFtdcRspInfoField* info,
                                                  int requestId,
                                                  bool isLast)
{
    std::optional<CThostFtdcInstrumentCommissionRateField> snapshot;
    if (data)
    {
        snapshot.emplace(*data);
    }
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onCommissionRateQueried, this, std::move(snapshot),
                                            responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQrySettlementInfo(CThostFtdcSettlementInfoField* data,
                                        CThostFtdcRspInfoField* info,
                                        int requestId,
                                        bool isLast)
{
    std::optional<CThostFtdcSettlementInfoField> snapshot;
    if (data)
    {
        snapshot.emplace(*data);
    }
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onSettlementInfoQueried, this, std::move(snapshot),
                                            responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQrySettlementInfoConfirm(CThostFtdcSettlementInfoConfirmField* data,
                                               CThostFtdcRspInfoField* info,
                                               int requestId,
                                               bool isLast)
{
    std::optional<CThostFtdcSettlementInfoConfirmField> snapshot;
    if (data)
    {
        snapshot.emplace(*data);
    }
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onSettlementConfirmationQueried, this, std::move(snapshot),
                                            responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryMaxOrderVolume(CThostFtdcQryMaxOrderVolumeField* data,
                                        CThostFtdcRspInfoField* info,
                                        int requestId,
                                        bool isLast)
{
    std::optional<CThostFtdcQryMaxOrderVolumeField> snapshot;
    if (data)
    {
        snapshot.emplace(*data);
    }
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onMaxOrderVolumeQueried, this, std::move(snapshot),
                                            responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspOrderInsert(CThostFtdcInputOrderField* data, CThostFtdcRspInfoField* info, int requestId, bool)
{
    if (!info || !info->ErrorID)
    {
        return;
    }
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onOrderInsertFailed, this, data ? field(data->OrderRef) : std::string(),
                                            responseError(info), data && data->RequestID ? data->RequestID : requestId));
}

void AsterTdApi::OnErrRtnOrderInsert(CThostFtdcInputOrderField* data, CThostFtdcRspInfoField* info)
{
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onOrderInsertFailed, this, data ? field(data->OrderRef) : std::string(),
                                            responseError(info), data ? data->RequestID : 0));
}

void AsterTdApi::OnRspOrderAction(CThostFtdcInputOrderActionField* data, CThostFtdcRspInfoField* info, int requestId, bool)
{
    if (!info || !info->ErrorID)
    {
        return;
    }
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onOrderActionFailed, this, data ? data->OrderActionRef : 0,
                                            responseError(info), data && data->RequestID ? data->RequestID : requestId));
}

void AsterTdApi::OnErrRtnOrderAction(CThostFtdcOrderActionField* data, CThostFtdcRspInfoField* info)
{
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onOrderActionFailed, this, data ? data->OrderActionRef : 0,
                                            responseError(info), data ? data->RequestID : 0));
}

void AsterTdApi::OnRtnOrder(CThostFtdcOrderField* data)
{
    if (!data)
    {
        asterApp.post(m_session, std::bind_front(&AsterTdApi::onError, this, AsterError(-1, "交易通知缺少数据"), 0, true));
        return;
    }
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onOrderReceived, this, *data));
}

void AsterTdApi::OnRtnTrade(CThostFtdcTradeField* data)
{
    if (!data)
    {
        asterApp.post(m_session, std::bind_front(&AsterTdApi::onError, this, AsterError(-1, "交易通知缺少数据"), 0, true));
        return;
    }
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onTradeReceived, this, *data));
}

void AsterTdApi::OnRtnInstrumentStatus(CThostFtdcInstrumentStatusField* data)
{
    if (!data)
    {
        asterApp.post(m_session, std::bind_front(&AsterTdApi::onError, this, AsterError(-1, "交易通知缺少数据"), 0, true));
        return;
    }
    asterApp.post(m_session, std::bind_front(&AsterTdApi::onInstrumentStatusChanged, this, field(data->ExchangeID),
                                            field(data->InstrumentID), std::string(1, data->InstrumentStatus)));
}

AsterError AsterTdApi::responseError(const CThostFtdcRspInfoField* info)
{
    if (!info || !info->ErrorID)
    {
        return AsterError();
    }
    const std::string message = fromGbk(field(info->ErrorMsg));
    return AsterError(info->ErrorID, message.empty() ? std::string("交易柜台返回错误") : message);
}

double AsterTdApi::number(double value) noexcept
{
    return std::isfinite(value) && value != std::numeric_limits<double>::max()
        ? value : std::numeric_limits<double>::quiet_NaN();
}

std::string AsterTdApi::fromGbk(const std::string& text)
{
    if (text.empty() || text.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))
    {
        return std::string();
    }
    const int length = static_cast<int>(text.size());
    const int count = MultiByteToWideChar(936, MB_ERR_INVALID_CHARS, text.data(), length, nullptr, 0);
    if (!count)
    {
        return std::string();
    }
    std::wstring wide(static_cast<std::size_t>(count), L'\0');
    if (MultiByteToWideChar(936, MB_ERR_INVALID_CHARS, text.data(), length, wide.data(), count) != count)
    {
        return std::string();
    }
    const int size = WideCharToMultiByte(CP_UTF8, 0, wide.data(), count, nullptr, 0, nullptr, nullptr);
    if (!size)
    {
        return std::string();
    }
    std::string result(static_cast<std::size_t>(size), '\0');
    if (WideCharToMultiByte(CP_UTF8, 0, wide.data(), count, result.data(), size, nullptr, nullptr) != size)
    {
        return std::string();
    }
    return result;
}

std::string AsterTdApi::toGbk(const std::string& text)
{
    if (text.empty() || text.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))
    {
        return std::string();
    }
    const int length = static_cast<int>(text.size());
    const int count = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text.data(), length, nullptr, 0);
    if (!count)
    {
        return std::string();
    }
    std::wstring wide(static_cast<std::size_t>(count), L'\0');
    if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text.data(), length, wide.data(), count) != count)
    {
        return std::string();
    }
    BOOL substituted = FALSE;
    const int size = WideCharToMultiByte(936, WC_NO_BEST_FIT_CHARS, wide.data(), count, nullptr, 0, nullptr, &substituted);
    if (!size || substituted)
    {
        return std::string();
    }
    std::string result(static_cast<std::size_t>(size), '\0');
    if (WideCharToMultiByte(936, WC_NO_BEST_FIT_CHARS, wide.data(), count, result.data(), size, nullptr, &substituted) != size || substituted)
    {
        return std::string();
    }
    return result;
}

Aster::ProductType AsterTdApi::toProductType(char value) noexcept
{
    switch (value)
    {
    case THOST_FTDC_PC_Futures: return Aster::ProductType::Futures;
    case THOST_FTDC_PC_Options: return Aster::ProductType::FuturesOption;
    case THOST_FTDC_PC_Combination: return Aster::ProductType::Combination;
    case THOST_FTDC_PC_Spot: return Aster::ProductType::Spot;
    case THOST_FTDC_PC_EFP: return Aster::ProductType::EFP;
    case THOST_FTDC_PC_SpotOption: return Aster::ProductType::SpotOption;
    case THOST_FTDC_PC_TAS: return Aster::ProductType::TAS;
    case THOST_FTDC_PC_MI: return Aster::ProductType::MetalIndex;
    default: return Aster::ProductType::Unknown;
    }
}

Aster::InstrumentLifePhase AsterTdApi::toInstrumentLifePhase(char value) noexcept
{
    switch (value)
    {
    case THOST_FTDC_IP_NotStart: return Aster::InstrumentLifePhase::NotStarted;
    case THOST_FTDC_IP_Started: return Aster::InstrumentLifePhase::Started;
    case THOST_FTDC_IP_Pause: return Aster::InstrumentLifePhase::Paused;
    case THOST_FTDC_IP_Expired: return Aster::InstrumentLifePhase::Expired;
    default: return Aster::InstrumentLifePhase::Unknown;
    }
}

Aster::PositionType AsterTdApi::toPositionType(char value) noexcept
{
    switch (value)
    {
    case THOST_FTDC_PT_Net: return Aster::PositionType::Net;
    case THOST_FTDC_PT_Gross: return Aster::PositionType::Gross;
    default: return Aster::PositionType::Unknown;
    }
}

Aster::PositionDateType AsterTdApi::toPositionDateType(char value) noexcept
{
    switch (value)
    {
    case THOST_FTDC_PDT_UseHistory: return Aster::PositionDateType::UseHistory;
    case THOST_FTDC_PDT_NoUseHistory: return Aster::PositionDateType::NoHistory;
    default: return Aster::PositionDateType::Unknown;
    }
}

Aster::Direction AsterTdApi::toDirection(char value) noexcept
{
    switch (value)
    {
    case THOST_FTDC_D_Buy: return Aster::Direction::Buy;
    case THOST_FTDC_D_Sell: return Aster::Direction::Sell;
    default: return Aster::Direction::Unknown;
    }
}

char AsterTdApi::encode(Aster::Direction value) noexcept
{
    switch (value)
    {
    case Aster::Direction::Buy: return THOST_FTDC_D_Buy;
    case Aster::Direction::Sell: return THOST_FTDC_D_Sell;
    default: return '\0';
    }
}

Aster::OffsetFlag AsterTdApi::toOffsetFlag(char value) noexcept
{
    switch (value)
    {
    case THOST_FTDC_OF_Open: return Aster::OffsetFlag::Open;
    case THOST_FTDC_OF_Close: return Aster::OffsetFlag::Close;
    case THOST_FTDC_OF_ForceClose: return Aster::OffsetFlag::ForceClose;
    case THOST_FTDC_OF_CloseToday: return Aster::OffsetFlag::CloseToday;
    case THOST_FTDC_OF_CloseYesterday: return Aster::OffsetFlag::CloseYesterday;
    case THOST_FTDC_OF_ForceOff: return Aster::OffsetFlag::ForceOff;
    case THOST_FTDC_OF_LocalForceClose: return Aster::OffsetFlag::LocalForceClose;
    default: return Aster::OffsetFlag::Unknown;
    }
}

char AsterTdApi::encode(Aster::OffsetFlag value) noexcept
{
    switch (value)
    {
    case Aster::OffsetFlag::Open: return THOST_FTDC_OF_Open;
    case Aster::OffsetFlag::Close: return THOST_FTDC_OF_Close;
    case Aster::OffsetFlag::ForceClose: return THOST_FTDC_OF_ForceClose;
    case Aster::OffsetFlag::CloseToday: return THOST_FTDC_OF_CloseToday;
    case Aster::OffsetFlag::CloseYesterday: return THOST_FTDC_OF_CloseYesterday;
    case Aster::OffsetFlag::ForceOff: return THOST_FTDC_OF_ForceOff;
    case Aster::OffsetFlag::LocalForceClose: return THOST_FTDC_OF_LocalForceClose;
    default: return '\0';
    }
}

Aster::HedgeFlag AsterTdApi::toHedgeFlag(char value) noexcept
{
    switch (value)
    {
    case THOST_FTDC_HF_Speculation: return Aster::HedgeFlag::Speculation;
    case THOST_FTDC_HF_Arbitrage: return Aster::HedgeFlag::Arbitrage;
    case THOST_FTDC_HF_Hedge: return Aster::HedgeFlag::Hedge;
    case THOST_FTDC_HF_MarketMaker: return Aster::HedgeFlag::MarketMaker;
    case THOST_FTDC_HF_SpecHedge: return Aster::HedgeFlag::SpecHedge;
    case THOST_FTDC_HF_HedgeSpec: return Aster::HedgeFlag::HedgeSpec;
    default: return Aster::HedgeFlag::Unknown;
    }
}

char AsterTdApi::encode(Aster::HedgeFlag value) noexcept
{
    switch (value)
    {
    case Aster::HedgeFlag::Speculation: return THOST_FTDC_HF_Speculation;
    case Aster::HedgeFlag::Arbitrage: return THOST_FTDC_HF_Arbitrage;
    case Aster::HedgeFlag::Hedge: return THOST_FTDC_HF_Hedge;
    case Aster::HedgeFlag::MarketMaker: return THOST_FTDC_HF_MarketMaker;
    case Aster::HedgeFlag::SpecHedge: return THOST_FTDC_HF_SpecHedge;
    case Aster::HedgeFlag::HedgeSpec: return THOST_FTDC_HF_HedgeSpec;
    default: return '\0';
    }
}

Aster::OrderPriceType AsterTdApi::toOrderPriceType(char value) noexcept
{
    switch (value)
    {
    case THOST_FTDC_OPT_AnyPrice: return Aster::OrderPriceType::AnyPrice;
    case THOST_FTDC_OPT_LimitPrice: return Aster::OrderPriceType::LimitPrice;
    case THOST_FTDC_OPT_BestPrice: return Aster::OrderPriceType::BestPrice;
    case THOST_FTDC_OPT_LastPrice: return Aster::OrderPriceType::LastPrice;
    case THOST_FTDC_OPT_LastPricePlusOneTicks: return Aster::OrderPriceType::LastPricePlusOneTick;
    case THOST_FTDC_OPT_LastPricePlusTwoTicks: return Aster::OrderPriceType::LastPricePlusTwoTicks;
    case THOST_FTDC_OPT_LastPricePlusThreeTicks: return Aster::OrderPriceType::LastPricePlusThreeTicks;
    case THOST_FTDC_OPT_AskPrice1: return Aster::OrderPriceType::AskPrice1;
    case THOST_FTDC_OPT_AskPrice1PlusOneTicks: return Aster::OrderPriceType::AskPrice1PlusOneTick;
    case THOST_FTDC_OPT_AskPrice1PlusTwoTicks: return Aster::OrderPriceType::AskPrice1PlusTwoTicks;
    case THOST_FTDC_OPT_AskPrice1PlusThreeTicks: return Aster::OrderPriceType::AskPrice1PlusThreeTicks;
    case THOST_FTDC_OPT_BidPrice1: return Aster::OrderPriceType::BidPrice1;
    case THOST_FTDC_OPT_BidPrice1PlusOneTicks: return Aster::OrderPriceType::BidPrice1PlusOneTick;
    case THOST_FTDC_OPT_BidPrice1PlusTwoTicks: return Aster::OrderPriceType::BidPrice1PlusTwoTicks;
    case THOST_FTDC_OPT_BidPrice1PlusThreeTicks: return Aster::OrderPriceType::BidPrice1PlusThreeTicks;
    case THOST_FTDC_OPT_FiveLevelPrice: return Aster::OrderPriceType::FiveLevelPrice;
    default: return Aster::OrderPriceType::Unknown;
    }
}

char AsterTdApi::encode(Aster::OrderPriceType value) noexcept
{
    switch (value)
    {
    case Aster::OrderPriceType::AnyPrice: return THOST_FTDC_OPT_AnyPrice;
    case Aster::OrderPriceType::LimitPrice: return THOST_FTDC_OPT_LimitPrice;
    case Aster::OrderPriceType::BestPrice: return THOST_FTDC_OPT_BestPrice;
    case Aster::OrderPriceType::LastPrice: return THOST_FTDC_OPT_LastPrice;
    case Aster::OrderPriceType::LastPricePlusOneTick: return THOST_FTDC_OPT_LastPricePlusOneTicks;
    case Aster::OrderPriceType::LastPricePlusTwoTicks: return THOST_FTDC_OPT_LastPricePlusTwoTicks;
    case Aster::OrderPriceType::LastPricePlusThreeTicks: return THOST_FTDC_OPT_LastPricePlusThreeTicks;
    case Aster::OrderPriceType::AskPrice1: return THOST_FTDC_OPT_AskPrice1;
    case Aster::OrderPriceType::AskPrice1PlusOneTick: return THOST_FTDC_OPT_AskPrice1PlusOneTicks;
    case Aster::OrderPriceType::AskPrice1PlusTwoTicks: return THOST_FTDC_OPT_AskPrice1PlusTwoTicks;
    case Aster::OrderPriceType::AskPrice1PlusThreeTicks: return THOST_FTDC_OPT_AskPrice1PlusThreeTicks;
    case Aster::OrderPriceType::BidPrice1: return THOST_FTDC_OPT_BidPrice1;
    case Aster::OrderPriceType::BidPrice1PlusOneTick: return THOST_FTDC_OPT_BidPrice1PlusOneTicks;
    case Aster::OrderPriceType::BidPrice1PlusTwoTicks: return THOST_FTDC_OPT_BidPrice1PlusTwoTicks;
    case Aster::OrderPriceType::BidPrice1PlusThreeTicks: return THOST_FTDC_OPT_BidPrice1PlusThreeTicks;
    case Aster::OrderPriceType::FiveLevelPrice: return THOST_FTDC_OPT_FiveLevelPrice;
    default: return '\0';
    }
}

Aster::TimeCondition AsterTdApi::toTimeCondition(char value) noexcept
{
    switch (value)
    {
    case THOST_FTDC_TC_IOC: return Aster::TimeCondition::IOC;
    case THOST_FTDC_TC_GFS: return Aster::TimeCondition::GFS;
    case THOST_FTDC_TC_GFD: return Aster::TimeCondition::GFD;
    case THOST_FTDC_TC_GTD: return Aster::TimeCondition::GTD;
    case THOST_FTDC_TC_GTC: return Aster::TimeCondition::GTC;
    case THOST_FTDC_TC_GFA: return Aster::TimeCondition::GFA;
    default: return Aster::TimeCondition::Unknown;
    }
}

char AsterTdApi::encode(Aster::TimeCondition value) noexcept
{
    switch (value)
    {
    case Aster::TimeCondition::IOC: return THOST_FTDC_TC_IOC;
    case Aster::TimeCondition::GFS: return THOST_FTDC_TC_GFS;
    case Aster::TimeCondition::GFD: return THOST_FTDC_TC_GFD;
    case Aster::TimeCondition::GTD: return THOST_FTDC_TC_GTD;
    case Aster::TimeCondition::GTC: return THOST_FTDC_TC_GTC;
    case Aster::TimeCondition::GFA: return THOST_FTDC_TC_GFA;
    default: return '\0';
    }
}

Aster::VolumeCondition AsterTdApi::toVolumeCondition(char value) noexcept
{
    switch (value)
    {
    case THOST_FTDC_VC_AV: return Aster::VolumeCondition::Any;
    case THOST_FTDC_VC_MV: return Aster::VolumeCondition::Minimum;
    case THOST_FTDC_VC_CV: return Aster::VolumeCondition::All;
    default: return Aster::VolumeCondition::Unknown;
    }
}

char AsterTdApi::encode(Aster::VolumeCondition value) noexcept
{
    switch (value)
    {
    case Aster::VolumeCondition::Any: return THOST_FTDC_VC_AV;
    case Aster::VolumeCondition::Minimum: return THOST_FTDC_VC_MV;
    case Aster::VolumeCondition::All: return THOST_FTDC_VC_CV;
    default: return '\0';
    }
}

Aster::ContingentCondition AsterTdApi::toContingentCondition(char value) noexcept
{
    switch (value)
    {
    case THOST_FTDC_CC_Immediately: return Aster::ContingentCondition::Immediately;
    case THOST_FTDC_CC_Touch: return Aster::ContingentCondition::Touch;
    case THOST_FTDC_CC_TouchProfit: return Aster::ContingentCondition::TouchProfit;
    case THOST_FTDC_CC_ParkedOrder: return Aster::ContingentCondition::ParkedOrder;
    case THOST_FTDC_CC_LastPriceGreaterThanStopPrice: return Aster::ContingentCondition::LastPriceGreaterThanStopPrice;
    case THOST_FTDC_CC_LastPriceGreaterEqualStopPrice: return Aster::ContingentCondition::LastPriceGreaterEqualStopPrice;
    case THOST_FTDC_CC_LastPriceLesserThanStopPrice: return Aster::ContingentCondition::LastPriceLesserThanStopPrice;
    case THOST_FTDC_CC_LastPriceLesserEqualStopPrice: return Aster::ContingentCondition::LastPriceLesserEqualStopPrice;
    case THOST_FTDC_CC_AskPriceGreaterThanStopPrice: return Aster::ContingentCondition::AskPriceGreaterThanStopPrice;
    case THOST_FTDC_CC_AskPriceGreaterEqualStopPrice: return Aster::ContingentCondition::AskPriceGreaterEqualStopPrice;
    case THOST_FTDC_CC_AskPriceLesserThanStopPrice: return Aster::ContingentCondition::AskPriceLesserThanStopPrice;
    case THOST_FTDC_CC_AskPriceLesserEqualStopPrice: return Aster::ContingentCondition::AskPriceLesserEqualStopPrice;
    case THOST_FTDC_CC_BidPriceGreaterThanStopPrice: return Aster::ContingentCondition::BidPriceGreaterThanStopPrice;
    case THOST_FTDC_CC_BidPriceGreaterEqualStopPrice: return Aster::ContingentCondition::BidPriceGreaterEqualStopPrice;
    case THOST_FTDC_CC_BidPriceLesserThanStopPrice: return Aster::ContingentCondition::BidPriceLesserThanStopPrice;
    case THOST_FTDC_CC_BidPriceLesserEqualStopPrice: return Aster::ContingentCondition::BidPriceLesserEqualStopPrice;
    default: return Aster::ContingentCondition::Unknown;
    }
}

char AsterTdApi::encode(Aster::ContingentCondition value) noexcept
{
    switch (value)
    {
    case Aster::ContingentCondition::Immediately: return THOST_FTDC_CC_Immediately;
    case Aster::ContingentCondition::Touch: return THOST_FTDC_CC_Touch;
    case Aster::ContingentCondition::TouchProfit: return THOST_FTDC_CC_TouchProfit;
    case Aster::ContingentCondition::ParkedOrder: return THOST_FTDC_CC_ParkedOrder;
    case Aster::ContingentCondition::LastPriceGreaterThanStopPrice: return THOST_FTDC_CC_LastPriceGreaterThanStopPrice;
    case Aster::ContingentCondition::LastPriceGreaterEqualStopPrice: return THOST_FTDC_CC_LastPriceGreaterEqualStopPrice;
    case Aster::ContingentCondition::LastPriceLesserThanStopPrice: return THOST_FTDC_CC_LastPriceLesserThanStopPrice;
    case Aster::ContingentCondition::LastPriceLesserEqualStopPrice: return THOST_FTDC_CC_LastPriceLesserEqualStopPrice;
    case Aster::ContingentCondition::AskPriceGreaterThanStopPrice: return THOST_FTDC_CC_AskPriceGreaterThanStopPrice;
    case Aster::ContingentCondition::AskPriceGreaterEqualStopPrice: return THOST_FTDC_CC_AskPriceGreaterEqualStopPrice;
    case Aster::ContingentCondition::AskPriceLesserThanStopPrice: return THOST_FTDC_CC_AskPriceLesserThanStopPrice;
    case Aster::ContingentCondition::AskPriceLesserEqualStopPrice: return THOST_FTDC_CC_AskPriceLesserEqualStopPrice;
    case Aster::ContingentCondition::BidPriceGreaterThanStopPrice: return THOST_FTDC_CC_BidPriceGreaterThanStopPrice;
    case Aster::ContingentCondition::BidPriceGreaterEqualStopPrice: return THOST_FTDC_CC_BidPriceGreaterEqualStopPrice;
    case Aster::ContingentCondition::BidPriceLesserThanStopPrice: return THOST_FTDC_CC_BidPriceLesserThanStopPrice;
    case Aster::ContingentCondition::BidPriceLesserEqualStopPrice: return THOST_FTDC_CC_BidPriceLesserEqualStopPrice;
    default: return '\0';
    }
}

Aster::ForceCloseReason AsterTdApi::toForceCloseReason(char value) noexcept
{
    switch (value)
    {
    case THOST_FTDC_FCC_NotForceClose: return Aster::ForceCloseReason::NotForceClose;
    case THOST_FTDC_FCC_LackDeposit: return Aster::ForceCloseReason::LackDeposit;
    case THOST_FTDC_FCC_ClientOverPositionLimit: return Aster::ForceCloseReason::ClientOverPositionLimit;
    case THOST_FTDC_FCC_MemberOverPositionLimit: return Aster::ForceCloseReason::MemberOverPositionLimit;
    case THOST_FTDC_FCC_NotMultiple: return Aster::ForceCloseReason::NotMultiple;
    case THOST_FTDC_FCC_Violation: return Aster::ForceCloseReason::Violation;
    case THOST_FTDC_FCC_Other: return Aster::ForceCloseReason::Other;
    case THOST_FTDC_FCC_PersonDeliv: return Aster::ForceCloseReason::PersonDelivery;
    case THOST_FTDC_FCC_Notverifycapital: return Aster::ForceCloseReason::NotVerifyCapital;
    case THOST_FTDC_FCC_LocalLackDeposit: return Aster::ForceCloseReason::LocalLackDeposit;
    case THOST_FTDC_FCC_LocalViolationNocheck: return Aster::ForceCloseReason::LocalViolationNoCheck;
    case THOST_FTDC_FCC_LocalViolation: return Aster::ForceCloseReason::LocalViolation;
    default: return Aster::ForceCloseReason::Unknown;
    }
}

char AsterTdApi::encode(Aster::ForceCloseReason value) noexcept
{
    switch (value)
    {
    case Aster::ForceCloseReason::NotForceClose: return THOST_FTDC_FCC_NotForceClose;
    case Aster::ForceCloseReason::LackDeposit: return THOST_FTDC_FCC_LackDeposit;
    case Aster::ForceCloseReason::ClientOverPositionLimit: return THOST_FTDC_FCC_ClientOverPositionLimit;
    case Aster::ForceCloseReason::MemberOverPositionLimit: return THOST_FTDC_FCC_MemberOverPositionLimit;
    case Aster::ForceCloseReason::NotMultiple: return THOST_FTDC_FCC_NotMultiple;
    case Aster::ForceCloseReason::Violation: return THOST_FTDC_FCC_Violation;
    case Aster::ForceCloseReason::Other: return THOST_FTDC_FCC_Other;
    case Aster::ForceCloseReason::PersonDelivery: return THOST_FTDC_FCC_PersonDeliv;
    case Aster::ForceCloseReason::NotVerifyCapital: return THOST_FTDC_FCC_Notverifycapital;
    case Aster::ForceCloseReason::LocalLackDeposit: return THOST_FTDC_FCC_LocalLackDeposit;
    case Aster::ForceCloseReason::LocalViolationNoCheck: return THOST_FTDC_FCC_LocalViolationNocheck;
    case Aster::ForceCloseReason::LocalViolation: return THOST_FTDC_FCC_LocalViolation;
    default: return '\0';
    }
}

Aster::OrderStatus AsterTdApi::toOrderStatus(char value) noexcept
{
    switch (value)
    {
    case THOST_FTDC_OST_AllTraded: return Aster::OrderStatus::AllTraded;
    case THOST_FTDC_OST_PartTradedQueueing: return Aster::OrderStatus::PartTradedQueueing;
    case THOST_FTDC_OST_PartTradedNotQueueing: return Aster::OrderStatus::PartTradedNotQueueing;
    case THOST_FTDC_OST_NoTradeQueueing: return Aster::OrderStatus::NoTradeQueueing;
    case THOST_FTDC_OST_NoTradeNotQueueing: return Aster::OrderStatus::NoTradeNotQueueing;
    case THOST_FTDC_OST_Canceled: return Aster::OrderStatus::Canceled;
    case THOST_FTDC_OST_NotTouched: return Aster::OrderStatus::NotTouched;
    case THOST_FTDC_OST_Touched: return Aster::OrderStatus::Touched;
    default: return Aster::OrderStatus::Unknown;
    }
}

Aster::OrderSubmitStatus AsterTdApi::toOrderSubmitStatus(char value) noexcept
{
    switch (value)
    {
    case THOST_FTDC_OSS_InsertSubmitted: return Aster::OrderSubmitStatus::InsertSubmitted;
    case THOST_FTDC_OSS_CancelSubmitted: return Aster::OrderSubmitStatus::CancelSubmitted;
    case THOST_FTDC_OSS_ModifySubmitted: return Aster::OrderSubmitStatus::ModifySubmitted;
    case THOST_FTDC_OSS_Accepted: return Aster::OrderSubmitStatus::Accepted;
    case THOST_FTDC_OSS_InsertRejected: return Aster::OrderSubmitStatus::InsertRejected;
    case THOST_FTDC_OSS_CancelRejected: return Aster::OrderSubmitStatus::CancelRejected;
    case THOST_FTDC_OSS_ModifyRejected: return Aster::OrderSubmitStatus::ModifyRejected;
    default: return Aster::OrderSubmitStatus::Unknown;
    }
}

Aster::OrderSource AsterTdApi::toOrderSource(char value) noexcept
{
    switch (value)
    {
    case THOST_FTDC_OSRC_Participant: return Aster::OrderSource::Participant;
    case THOST_FTDC_OSRC_Administrator: return Aster::OrderSource::Administrator;
    default: return Aster::OrderSource::Unknown;
    }
}

Aster::OrderType AsterTdApi::toOrderType(char value) noexcept
{
    switch (value)
    {
    case THOST_FTDC_ORDT_Normal: return Aster::OrderType::Normal;
    case THOST_FTDC_ORDT_DeriveFromQuote: return Aster::OrderType::DeriveFromQuote;
    case THOST_FTDC_ORDT_DeriveFromCombination: return Aster::OrderType::DeriveFromCombination;
    case THOST_FTDC_ORDT_Combination: return Aster::OrderType::Combination;
    case THOST_FTDC_ORDT_ConditionalOrder: return Aster::OrderType::ConditionalOrder;
    case THOST_FTDC_ORDT_Swap: return Aster::OrderType::Swap;
    case THOST_FTDC_ORDT_DeriveFromBlockTrade: return Aster::OrderType::DeriveFromBlockTrade;
    case THOST_FTDC_ORDT_DeriveFromEFPTrade: return Aster::OrderType::DeriveFromEfpTrade;
    default: return Aster::OrderType::Unknown;
    }
}

Aster::TradeType AsterTdApi::toTradeType(char value) noexcept
{
    switch (value)
    {
    case THOST_FTDC_TRDT_Common: return Aster::TradeType::Common;
    case THOST_FTDC_TRDT_OptionsExecution: return Aster::TradeType::OptionsExecution;
    case THOST_FTDC_TRDT_OTC: return Aster::TradeType::OTC;
    case THOST_FTDC_TRDT_EFPDerived: return Aster::TradeType::EFPDerived;
    case THOST_FTDC_TRDT_CombinationDerived: return Aster::TradeType::CombinationDerived;
    case THOST_FTDC_TRDT_BlockTrade: return Aster::TradeType::BlockTrade;
    case THOST_FTDC_TRDT_SplitCombination: return Aster::TradeType::SplitCombination;
    default: return Aster::TradeType::Unknown;
    }
}

Aster::PriceSource AsterTdApi::toPriceSource(char value) noexcept
{
    switch (value)
    {
    case THOST_FTDC_PSRC_LastPrice: return Aster::PriceSource::LastPrice;
    case THOST_FTDC_PSRC_Buy: return Aster::PriceSource::Buy;
    case THOST_FTDC_PSRC_Sell: return Aster::PriceSource::Sell;
    case THOST_FTDC_PSRC_OTC: return Aster::PriceSource::OTC;
    default: return Aster::PriceSource::Unknown;
    }
}

Aster::TradeSource AsterTdApi::toTradeSource(char value) noexcept
{
    switch (value)
    {
    case THOST_FTDC_TSRC_NORMAL: return Aster::TradeSource::Normal;
    case THOST_FTDC_TSRC_QUERY: return Aster::TradeSource::Query;
    default: return Aster::TradeSource::Unknown;
    }
}

Aster::TradingRole AsterTdApi::toTradingRole(char value) noexcept
{
    switch (value)
    {
    case THOST_FTDC_ER_Broker: return Aster::TradingRole::Broker;
    case THOST_FTDC_ER_Host: return Aster::TradingRole::Host;
    case THOST_FTDC_ER_Maker: return Aster::TradingRole::Maker;
    default: return Aster::TradingRole::Unknown;
    }
}

Aster::PositionDirection AsterTdApi::toPositionDirection(char value) noexcept
{
    switch (value)
    {
    case THOST_FTDC_PD_Net: return Aster::PositionDirection::Net;
    case THOST_FTDC_PD_Long: return Aster::PositionDirection::Long;
    case THOST_FTDC_PD_Short: return Aster::PositionDirection::Short;
    default: return Aster::PositionDirection::Unknown;
    }
}

Aster::PositionDate AsterTdApi::toPositionDate(char value) noexcept
{
    switch (value)
    {
    case THOST_FTDC_PSD_Today: return Aster::PositionDate::Today;
    case THOST_FTDC_PSD_History: return Aster::PositionDate::History;
    default: return Aster::PositionDate::Unknown;
    }
}

Aster::SpecialPositionType AsterTdApi::toSpecialPositionType(char value) noexcept
{
    switch (value)
    {
    case THOST_FTDC_SPOST_Common: return Aster::SpecialPositionType::Common;
    case THOST_FTDC_SPOST_Tas: return Aster::SpecialPositionType::TAS;
    default: return Aster::SpecialPositionType::Unknown;
    }
}

Aster::BusinessType AsterTdApi::toBusinessType(char value) noexcept
{
    switch (value)
    {
    case THOST_FTDC_BZTP_Future: return Aster::BusinessType::Futures;
    case THOST_FTDC_BZTP_Stock: return Aster::BusinessType::Stock;
    default: return Aster::BusinessType::Unknown;
    }
}

Aster::InvestorRange AsterTdApi::toInvestorRange(char value) noexcept
{
    switch (value)
    {
    case THOST_FTDC_IR_All: return Aster::InvestorRange::All;
    case THOST_FTDC_IR_Group: return Aster::InvestorRange::Group;
    case THOST_FTDC_IR_Single: return Aster::InvestorRange::Single;
    default: return Aster::InvestorRange::Unknown;
    }
}

Aster::IdCardType AsterTdApi::toIdCardType(char value) noexcept
{
    switch (value)
    {
    case THOST_FTDC_ICT_EID: return Aster::IdCardType::OrganizationCode;
    case THOST_FTDC_ICT_IDCard: return Aster::IdCardType::IdCard;
    case THOST_FTDC_ICT_OfficerIDCard: return Aster::IdCardType::OfficerIdCard;
    case THOST_FTDC_ICT_PoliceIDCard: return Aster::IdCardType::PoliceIdCard;
    case THOST_FTDC_ICT_SoldierIDCard: return Aster::IdCardType::SoldierIdCard;
    case THOST_FTDC_ICT_HouseholdRegister: return Aster::IdCardType::HouseholdRegister;
    case THOST_FTDC_ICT_Passport: return Aster::IdCardType::Passport;
    case THOST_FTDC_ICT_TaiwanCompatriotIDCard: return Aster::IdCardType::TaiwanCompatriotIdCard;
    case THOST_FTDC_ICT_HomeComingCard: return Aster::IdCardType::HomeComingCard;
    case THOST_FTDC_ICT_LicenseNo: return Aster::IdCardType::LicenseNumber;
    case THOST_FTDC_ICT_TaxNo: return Aster::IdCardType::TaxNumber;
    case THOST_FTDC_ICT_HMMainlandTravelPermit: return Aster::IdCardType::HongKongMacaoTravelPermit;
    case THOST_FTDC_ICT_TwMainlandTravelPermit: return Aster::IdCardType::TaiwanTravelPermit;
    case THOST_FTDC_ICT_DrivingLicense: return Aster::IdCardType::DrivingLicense;
    case THOST_FTDC_ICT_SocialID: return Aster::IdCardType::SocialId;
    case THOST_FTDC_ICT_LocalID: return Aster::IdCardType::LocalId;
    case THOST_FTDC_ICT_BusinessRegistration: return Aster::IdCardType::BusinessRegistration;
    case THOST_FTDC_ICT_HKMCIDCard: return Aster::IdCardType::HongKongMacaoIdCard;
    case THOST_FTDC_ICT_AccountsPermits: return Aster::IdCardType::AccountPermit;
    case THOST_FTDC_ICT_FrgPrmtRdCard: return Aster::IdCardType::ForeignPermanentResident;
    case THOST_FTDC_ICT_CptMngPrdLetter: return Aster::IdCardType::AssetManagementRegistration;
    case THOST_FTDC_ICT_HKMCTwResidencePermit: return Aster::IdCardType::ResidencePermit;
    case THOST_FTDC_ICT_UniformSocialCreditCode: return Aster::IdCardType::UnifiedSocialCreditCode;
    case THOST_FTDC_ICT_CorporationCertNo: return Aster::IdCardType::CorporateCertificate;
    case THOST_FTDC_ICT_OtherCard: return Aster::IdCardType::Other;
    default: return Aster::IdCardType::Unknown;
    }
}
