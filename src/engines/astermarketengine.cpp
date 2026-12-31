#include <filesystem>
#include <stdexcept>
#include <utility>
#include <windows.h>

#include <trantor/utils/Logger.h>

#include "asteraccount.h"
#include "asteraccountchangedevent.h"
#include "asterappstartevent.h"
#include "asterappstopevent.h"
#include "asterenginestatechangeevent.h"
#include "astererror.h"
#include "astereventengine.h"
#include "asterloginrequest.h"
#include "astermdapi.h"
#include "astermdconnectionevent.h"
#include "astermderrorevent.h"
#include "astermdforquoteevent.h"
#include "astermdheartbeatevent.h"
#include "astermdloginevent.h"
#include "astermdlogoutevent.h"
#include "astermdmulticastevent.h"
#include "astermdsubscriptionevent.h"
#include "astermdtickevent.h"
#include "astersystemmessageevent.h"
#include "asterthreaddata.h"

#include "astermarketengine.h"

static constexpr int mdLocalError = -10001; ///< 行情引擎本地错误码。

AsterMarketEngine::AsterMarketEngine(AsterObject* parent)
    : AsterObject(parent)
    , m_state(Aster::EngineState::Created)
    , m_config()
    , m_accountId(0)
    , m_loginRequest()
    , m_loginRequestId(0)
    , m_connected(false)
    , m_login()
    , m_marketSubscriptions()
    , m_quoteSubscriptions()
    , m_instruments()
    , m_multicast()
    , m_pendingTicks()
    , m_quotes()
    , m_api(nullptr)
{
    if (!eventEngine())
    {
        throw std::logic_error("创建行情引擎前必须在当前线程创建事件引擎");
    }
    eventEngine()->addBroadcastReceiver(this);
}

AsterMarketEngine::~AsterMarketEngine()
{
    eventEngine()->removeBroadcastReceiver(this);
}

void AsterMarketEngine::onAccountChanged(AsterAccountChangedEvent* event)
{
    if (state() == Aster::EngineState::Created)
    {
        throw std::logic_error("行情引擎尚未接收系统启动配置");
    }
    const AsterAccount& account = event->account();
    if (m_api)
    {
        if (account.id() != m_accountId)
        {
            error("行情接口运行期间暂不支持切换账户");
        }
        return;
    }
    try
    {
        const std::filesystem::path directory = m_config.mdFlowPath() / std::to_string(account.id());
        std::filesystem::create_directories(directory);
        const UINT page = GetACP();
        const DWORD flags = page == CP_UTF8 ? WC_ERR_INVALID_CHARS : WC_NO_BEST_FIT_CHARS;
        BOOL replaced = FALSE;
        BOOL* used = page == CP_UTF8 ? nullptr : &replaced;
        const int length = static_cast<int>(directory.native().size());
        const int count = WideCharToMultiByte(page, flags, directory.c_str(), length, nullptr, 0, nullptr, used);
        std::string flowPath(count, '\0');
        if (count == 0 || replaced || WideCharToMultiByte(page, flags, directory.c_str(), length, flowPath.data(), count, nullptr, used) != count || replaced)
        {
            throw std::runtime_error("行情流目录编码失败");
        }
        flowPath += "\\";
        m_loginRequest = std::make_unique<AsterLoginRequest>(account.brokerCode(), account.userId());
        m_loginRequest->setProductInfo(account.productInfo());
        m_loginRequest->setInterfaceProductInfo(m_config.interfaceProductInfo());
        m_loginRequest->setProtocolInfo(m_config.protocolInfo());
        m_loginRequest->setLoginRemark(m_config.loginRemark());
        m_api = std::make_unique<AsterMdApi>(eventEngine());
        m_api->init(flowPath, m_config.mdUseUdp(), m_config.mdMulticast());
        m_api->registerFront(account.mdFronts());
        m_accountId = account.id();
    }
    catch (const std::exception& exception)
    {
        const AsterError failure(mdLocalError, exception.what());
        setState(Aster::EngineState::Unavailable, failure);
        error(failure.message());
    }
}

void AsterMarketEngine::onConnectionChanged(AsterMdConnectionEvent* event)
{
    clearSession();
    m_connected = event->state() == AsterMdConnectionEvent::State::Connected;
    if (!m_connected)
    {
        LOG_WARN << "行情前置断开，原因编号：" << event->reason();
        return;
    }
    const int code = m_api->reqUserLogin(*m_loginRequest, ++m_loginRequestId);
    if (code != 0)
    {
        const AsterError failure(code, "行情登录请求提交失败");
        setState(Aster::EngineState::Unavailable, failure);
        error(failure.message());
    }
}

void AsterMarketEngine::onHeartbeatWarning(AsterMdHeartbeatEvent* event) const
{
    LOG_WARN << "行情心跳超时，间隔秒数：" << event->seconds();
}

void AsterMarketEngine::onLogin(AsterMdLoginEvent* event)
{
    if (event->requestId() != m_loginRequestId)
    {
        LOG_WARN << "忽略过期行情登录回报，请求编号：" << event->requestId();
        return;
    }
    if (event->error().isError())
    {
        setState(Aster::EngineState::Unavailable, event->error());
        error(event->error().message());
        return;
    }
    if (!m_connected)
    {
        LOG_WARN << "行情连接已断开，不接受登录回报，请求编号：" << event->requestId();
        return;
    }
    if (event->response())
    {
        m_login = event->response();
    }
    else if (event->isLast() && !m_login)
    {
        error("行情登录结束但未收到登录记录");
    }
}

void AsterMarketEngine::onLogout(AsterMdLogoutEvent* event)
{
    if (event->error().isError())
    {
        error(event->error().message());
        return;
    }
    if (event->hasRecord() && m_login && (m_login->brokerCode() != event->brokerCode() || m_login->userId() != event->userId()))
    {
        LOG_WARN << "行情登出响应与当前身份不符，请求编号：" << event->requestId();
        return;
    }
    if (event->isLast())
    {
        clearSession();
    }
}

void AsterMarketEngine::onMulticastInstrument(AsterMdMulticastEvent* event)
{
    if (event->error().isError())
    {
        error(event->error().message());
        return;
    }
    if (event->record() && m_connected)
    {
        const AsterMulticastInstrument& record = *event->record();
        m_multicast.insert_or_assign(std::make_pair(record.topicId(), record.instrumentNo()), record);
    }
}

void AsterMarketEngine::onError(AsterMdErrorEvent* event) const
{
    LOG_ERROR << "行情接入异常，错误编号：" << event->error().code() << "，请求编号：" << event->requestId() << "，末条：" << event->isLast();
}

void AsterMarketEngine::onSubscription(AsterMdSubscriptionEvent* event)
{
    if (event->error().isError())
    {
        error(event->error().message());
        return;
    }
    if (!event->hasRecord() || !m_login)
    {
        return;
    }
    if (event->nativeCode().empty())
    {
        error("行情订阅响应缺少合约代码");
        return;
    }
    std::unordered_set<std::string>& subscriptions = event->subscriptionType() == AsterSubscriptionType::MarketData ? m_marketSubscriptions : m_quoteSubscriptions;
    if (event->action() == AsterSubscriptionAction::Subscribe)
    {
        subscriptions.insert(event->nativeCode());
    }
    else
    {
        subscriptions.erase(event->nativeCode());
    }
}

void AsterMarketEngine::onTick(AsterMdTickEvent* event)
{
    AsterTick tick = event->tick();
    const AsterInstrument* instrument = resolveInstrument(tick.exchangeCode(), tick.instrumentCode());
    if (!instrument)
    {
        error("合约映射缺失或冲突：" + tick.instrumentCode());
        return;
    }
    tick.setInstrument(instrument->exchangeCode(), instrument->code());
    m_pendingTicks.insert_or_assign(InstrumentKey(instrument->exchangeCode(), instrument->code()), PendingTick{std::move(tick), event->updateTime()});
}

void AsterMarketEngine::onForQuote(AsterMdForQuoteEvent* event)
{
    AsterForQuote notice = event->notice();
    const AsterInstrument* instrument = resolveInstrument(notice.exchangeCode(), notice.instrumentCode());
    if (!instrument)
    {
        error("合约映射缺失或冲突：" + notice.instrumentCode());
        return;
    }
    notice.setInstrument(instrument->exchangeCode(), instrument->code());
    if (!notice.hasIdentity())
    {
        error("询价通知缺少询价编号");
        return;
    }
    m_quotes.insert_or_assign(InstrumentKey(instrument->exchangeCode(), instrument->code()), std::move(notice));
}

void AsterMarketEngine::appStopEvent(AsterAppStopEvent*)
{
    m_api.reset();
    m_loginRequest.reset();
    m_accountId = 0;
    m_connected = false;
    clearSession();
    setState(Aster::EngineState::Stopped);
}

Aster::EngineState AsterMarketEngine::state() const noexcept
{
    return m_state;
}

bool AsterMarketEngine::isAvailable() const noexcept
{
    return m_state == Aster::EngineState::Available;
}

bool AsterMarketEngine::isRunning() const noexcept
{
    return m_state != Aster::EngineState::Created && !isStopped();
}

bool AsterMarketEngine::isStopped() const noexcept
{
    return m_state == Aster::EngineState::Stopped;
}

void AsterMarketEngine::setInstruments(const std::vector<AsterInstrument>& instruments)
{
    InstrumentIndex index;
    index.reserve(instruments.size());
    for (const AsterInstrument& instrument : instruments)
    {
        if (instrument.exchangeCode().empty() || instrument.code().empty() || instrument.nativeCode().empty())
        {
            throw std::invalid_argument("合约映射缺少交易所、合约代码或原生代码");
        }
        const std::pair<InstrumentIndex::iterator, InstrumentIndex::iterator> matches = index.equal_range(instrument.nativeCode());
        for (InstrumentIndex::iterator it = matches.first; it != matches.second; ++it)
        {
            if (it->second.exchangeCode() == instrument.exchangeCode())
            {
                throw std::invalid_argument("同一交易所内原生合约代码重复");
            }
        }
        index.emplace(instrument.nativeCode(), instrument);
    }
    m_instruments.swap(index);
    m_pendingTicks.clear();
    m_quotes.clear();
}

const AsterInstrument* AsterMarketEngine::resolveInstrument(const std::string& exchangeCode, const std::string& nativeCode) const
{
    const std::pair<InstrumentIndex::const_iterator, InstrumentIndex::const_iterator> matches = m_instruments.equal_range(nativeCode);
    const AsterInstrument* match = nullptr;
    for (InstrumentIndex::const_iterator it = matches.first; it != matches.second; ++it)
    {
        if (!exchangeCode.empty() && it->second.exchangeCode() != exchangeCode)
        {
            continue;
        }
        if (match)
        {
            return nullptr;
        }
        match = &it->second;
    }
    return match;
}

void AsterMarketEngine::setState(Aster::EngineState state, const AsterError& error)
{
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在引擎所属线程更新状态");
    }
    if (m_state == state)
    {
        return;
    }

    bool allowed = false;
    switch (state)
    {
    case Aster::EngineState::Created:
    case Aster::EngineState::Running:
        break;
    case Aster::EngineState::Starting:
        allowed = m_state == Aster::EngineState::Created || isStopped();
        break;
    case Aster::EngineState::Available:
    case Aster::EngineState::Unavailable:
        // 迟到的连接回报不能让正在停止或已经停止的引擎恢复业务。
        if (m_state == Aster::EngineState::Stopping || isStopped())
        {
            return;
        }
        allowed = isRunning();
        break;
    case Aster::EngineState::Stopping:
        allowed = isRunning();
        break;
    case Aster::EngineState::Stopped:
        allowed = m_state == Aster::EngineState::Created || m_state == Aster::EngineState::Stopping;
        break;
    }
    if (!allowed)
    {
        throw std::logic_error("引擎生命周期状态转换非法");
    }

    AsterEngineStateChangeEvent change(Aster::EngineType::Market, state, error);
    m_state = state;
    eventEngine()->broadcastEvent(&change);
}

void AsterMarketEngine::error(const std::string& message) const
{
    AsterSystemMessageEvent event(AsterSystemMessageEvent::Level::Error, message);
    eventEngine()->broadcastEvent(&event);
}

void AsterMarketEngine::clearSession()
{
    m_login.reset();
    m_marketSubscriptions.clear();
    m_quoteSubscriptions.clear();
    m_multicast.clear();
    m_pendingTicks.clear();
    m_quotes.clear();
}

bool AsterMarketEngine::event(AsterEvent* event)
{
    switch (event->type())
    {
    case Aster::EventType::AppStart:
    {
        if (!isRunning())
        {
            setState(Aster::EngineState::Starting);
            // 同步状态广播期间可能已经收到停止请求。
            if (m_state == Aster::EngineState::Starting)
            {
                m_config = static_cast<AsterAppStartEvent*>(event)->config();
            }
        }
        return true;
    }
    case Aster::EventType::AppStop:
    {
        if (m_state == Aster::EngineState::Created)
        {
            setState(Aster::EngineState::Stopped);
        }
        else if (m_state != Aster::EngineState::Stopping && !isStopped())
        {
            setState(Aster::EngineState::Stopping);
            if (m_state == Aster::EngineState::Stopping)
            {
                appStopEvent(static_cast<AsterAppStopEvent*>(event));
            }
        }
        return true;
    }
    default:
        break;
    }
    if (state() == Aster::EngineState::Stopping || isStopped())
    {
        return AsterObject::event(event);
    }
    switch (event->type())
    {
    case Aster::EventType::AccountChanged:
        onAccountChanged(static_cast<AsterAccountChangedEvent*>(event));
        return true;
    case Aster::EventType::MdConnection:
        onConnectionChanged(static_cast<AsterMdConnectionEvent*>(event));
        return true;
    case Aster::EventType::MdHeartbeat:
        onHeartbeatWarning(static_cast<AsterMdHeartbeatEvent*>(event));
        return true;
    case Aster::EventType::MdLogin:
        onLogin(static_cast<AsterMdLoginEvent*>(event));
        return true;
    case Aster::EventType::MdLogout:
        onLogout(static_cast<AsterMdLogoutEvent*>(event));
        return true;
    case Aster::EventType::MdMulticast:
        onMulticastInstrument(static_cast<AsterMdMulticastEvent*>(event));
        return true;
    case Aster::EventType::MdError:
        onError(static_cast<AsterMdErrorEvent*>(event));
        return true;
    case Aster::EventType::MdSubscription:
        onSubscription(static_cast<AsterMdSubscriptionEvent*>(event));
        return true;
    case Aster::EventType::MdTick:
        onTick(static_cast<AsterMdTickEvent*>(event));
        return true;
    case Aster::EventType::MdForQuote:
        onForQuote(static_cast<AsterMdForQuoteEvent*>(event));
        return true;
    default:
        return AsterObject::event(event);
    }
}
