#include <charconv>
#include <filesystem>
#include <stdexcept>
#include <string_view>
#include <system_error>
#include <utility>
#include <windows.h>

#include <trantor/utils/Logger.h>

#include "asteraccount.h"
#include "astereventengine.h"
#include "astermdapi.h"
#include "asterserverconfig.h"

#include "astermarketengine.h"

static constexpr int mdLocalError = -10001; ///< 行情引擎本地错误码。

AsterMarketEngine::AsterMarketEngine(AsterEventEngine& eventEngine)
    : m_events(eventEngine),
      m_connected(false),
      m_login(),
      m_marketSubscriptions(),
      m_quoteSubscriptions(),
      m_instruments(),
      m_multicast(),
      m_pendingTicks(),
      m_quotes(),
      m_api(nullptr)
{
}

AsterMarketEngine::~AsterMarketEngine() = default;

AsterError AsterMarketEngine::initialize(const AsterAccount& account)
{
    if (m_api)
    {
        return AsterError(mdLocalError, "行情接口已初始化");
    }
    if (!account.isEnabled())
    {
        return AsterError(mdLocalError, "行情账户未启用");
    }
    if (account.id() <= 0 || account.id() != m_events.config().activeAccountId())
    {
        return AsterError(mdLocalError, "行情账户与当前配置不一致");
    }
    if (account.mdFronts().empty() || account.brokerCode().empty() || account.userId().empty())
    {
        return AsterError(mdLocalError, "行情前置地址或登录身份缺失");
    }
    std::unordered_set<std::string> addresses;
    for (const std::string& front : account.mdFronts())
    {
        std::string_view address(front);
        if ((!address.starts_with("tcp://") && !address.starts_with("udp://")) ||
            address.find_first_of(" \r\n\t") != std::string_view::npos || address.find('\0') != std::string_view::npos)
        {
            return AsterError(mdLocalError, "行情前置地址无效");
        }
        address.remove_prefix(6);
        const std::size_t split = address.rfind(':');
        if (split == std::string_view::npos || split == 0 || split + 1 == address.size())
        {
            return AsterError(mdLocalError, "行情前置地址无效");
        }
        const std::string_view host = address.substr(0, split);
        if (host.find_first_of("/?#@") != std::string_view::npos ||
            (host.find(':') != std::string_view::npos && !(host.starts_with('[') && host.ends_with(']'))))
        {
            return AsterError(mdLocalError, "行情前置地址无效");
        }
        unsigned int port = 0;
        const char* end = address.data() + address.size();
        const std::from_chars_result parsed = std::from_chars(address.data() + split + 1, end, port);
        if (parsed.ec != std::errc() || parsed.ptr != end || port == 0 || port > 65535 || !addresses.insert(front).second)
        {
            return AsterError(mdLocalError, "行情前置地址无效或重复");
        }
    }

    const AsterServerConfig& config = m_events.config();
    const std::filesystem::path directory = config.mdFlowPath() / std::to_string(account.id());
    std::error_code error;
    std::filesystem::create_directories(directory, error);
    if (error)
    {
        return AsterError(mdLocalError, "行情流目录创建失败");
    }
    try
    {
        const UINT page = GetACP();
        const DWORD flags = page == CP_UTF8 ? WC_ERR_INVALID_CHARS : WC_NO_BEST_FIT_CHARS;
        BOOL replaced = FALSE;
        BOOL* used = page == CP_UTF8 ? nullptr : &replaced;
        const int length = static_cast<int>(directory.native().size());
        const int count = WideCharToMultiByte(page, flags, directory.c_str(), length, nullptr, 0, nullptr, used);
        std::string flowPath(count, '\0');
        if (count == 0 || replaced || WideCharToMultiByte(page, flags, directory.c_str(), length, flowPath.data(), count, nullptr, used) != count || replaced)
        {
            return AsterError(mdLocalError, "行情流目录编码失败");
        }
        flowPath += "\\";
        std::vector<std::string> fronts = account.mdFronts();
        std::unique_ptr<AsterMdApi> api = std::make_unique<AsterMdApi>(&m_events);
        api->init(flowPath, config.mdUseUdp(), config.mdMulticast());
        api->registerFront(fronts);
        m_api = std::move(api);
        return {};
    }
    catch (const std::runtime_error& exception)
    {
        return AsterError(mdLocalError, exception.what());
    }
    catch (const std::invalid_argument& exception)
    {
        return AsterError(mdLocalError, exception.what());
    }
}

void AsterMarketEngine::onConnected()
{
    clearSession();
    m_connected = true;
}

void AsterMarketEngine::onDisconnected(int reason)
{
    m_connected = false;
    clearSession();
    LOG_WARN << "行情前置断开，原因编号：" << reason;
}

void AsterMarketEngine::onHeartbeatWarning(int seconds) const
{
    LOG_WARN << "行情心跳超时，间隔秒数：" << seconds;
}

void AsterMarketEngine::onLogin(std::shared_ptr<const AsterLoginResponse> response, const AsterError& error, int requestId, bool isLast)
{
    if (error.isError())
    {
        onError(error, requestId, isLast);
        return;
    }
    if (!m_connected)
    {
        LOG_WARN << "连接已断开，忽略过期登录响应，请求编号：" << requestId;
        return;
    }
    if (response)
    {
        m_login = std::move(response);
    }
    else if (isLast && !m_login)
    {
        LOG_ERROR << "行情登录结束但未收到登录记录，请求编号：" << requestId;
    }
}

void AsterMarketEngine::onLogout(const std::string& brokerCode, const std::string& userId, bool hasRecord, const AsterError& error, int requestId, bool isLast)
{
    if (error.isError())
    {
        onError(error, requestId, isLast);
        return;
    }
    if (hasRecord && m_login && (m_login->brokerCode() != brokerCode || m_login->userId() != userId))
    {
        LOG_WARN << "行情登出响应与当前身份不符，请求编号：" << requestId;
        return;
    }
    if (isLast)
    {
        clearSession();
    }
}

void AsterMarketEngine::onMulticastInstrument(const std::shared_ptr<const AsterMulticastInstrument>& record, const AsterError& error, int requestId, bool isLast)
{
    if (error.isError())
    {
        onError(error, requestId, isLast);
        return;
    }
    if (record && m_connected)
    {
        m_multicast.insert_or_assign(std::make_pair(record->topicId(), record->instrumentNo()), *record);
    }
}

void AsterMarketEngine::onError(const AsterError& error, int requestId, bool isLast) const
{
    LOG_ERROR << "行情接入异常，错误编号：" << error.code() << "，请求编号：" << requestId << "，末条：" << isLast;
}

void AsterMarketEngine::onSubscription(AsterSubscriptionType type, AsterSubscriptionAction action, const std::string& nativeCode, bool hasRecord,
                                      const AsterError& error, int requestId, bool isLast)
{
    if (error.isError())
    {
        onError(error, requestId, isLast);
        return;
    }
    if (!hasRecord || !m_login)
    {
        return;
    }
    if (nativeCode.empty())
    {
        LOG_ERROR << "行情订阅响应缺少合约代码，请求编号：" << requestId;
        return;
    }
    std::unordered_set<std::string>& subscriptions = type == AsterSubscriptionType::MarketData ? m_marketSubscriptions : m_quoteSubscriptions;
    if (action == AsterSubscriptionAction::Subscribe)
    {
        subscriptions.insert(nativeCode);
    }
    else
    {
        subscriptions.erase(nativeCode);
    }
}

void AsterMarketEngine::onTick(AsterTick tick, const AsterTime& updateTime)
{
    const AsterInstrument* instrument = resolveInstrument(tick.exchangeCode(), tick.instrumentCode());
    if (!instrument)
    {
        onError(AsterError(mdLocalError, "合约映射缺失或冲突：" + tick.instrumentCode()), 0, true);
        return;
    }
    tick.setInstrument(instrument->exchangeCode(), instrument->code());
    const InstrumentKey key(tick.exchangeCode(), tick.instrumentCode());
    m_pendingTicks.insert_or_assign(key, PendingTick{std::move(tick), updateTime});
}

void AsterMarketEngine::onForQuote(AsterForQuote notice)
{
    const AsterInstrument* instrument = resolveInstrument(notice.exchangeCode(), notice.instrumentCode());
    if (!instrument)
    {
        onError(AsterError(mdLocalError, "合约映射缺失或冲突：" + notice.instrumentCode()), 0, true);
        return;
    }
    notice.setInstrument(instrument->exchangeCode(), instrument->code());
    if (!notice.hasIdentity())
    {
        onError(AsterError(mdLocalError, "询价通知缺少询价编号"), 0, true);
        return;
    }
    const InstrumentKey key(notice.exchangeCode(), notice.instrumentCode());
    m_quotes.insert_or_assign(key, std::move(notice));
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

void AsterMarketEngine::clearSession()
{
    m_login.reset();
    m_marketSubscriptions.clear();
    m_quoteSubscriptions.clear();
    m_multicast.clear();
    m_pendingTicks.clear();
    m_quotes.clear();
}
