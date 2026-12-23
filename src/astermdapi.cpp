#include <charconv>
#include <cmath>
#include <cstring>
#include <limits>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include "astertimezone.h"

#include "astermdapi.h"

AsterMdApi::AsterMdApi()
    : m_api(nullptr)
    , m_address()
    , m_state(Aster::CtpState::Disconnected)
    , m_tradingDate()
    , m_requestId(0)
    , m_mutex()
{
}

AsterMdApi::~AsterMdApi()
{
    disconnect();
}

AsterError AsterMdApi::connect(const std::string& address)
{
    const std::size_t separator = address.rfind(':');
    if (!address.starts_with("tcp://") || separator == std::string::npos || separator <= 6 ||
        address.find_first_of(" \r\n\t\0", 0, 5) != std::string::npos)
    {
        return AsterError(-1, "行情前置地址无效");
    }
    unsigned int port = 0;
    const char* end = address.data() + address.size();
    const std::from_chars_result parsed = std::from_chars(address.data() + separator + 1, end, port);
    if (parsed.ec != std::errc() || parsed.ptr != end || port == 0 || port > 65535)
    {
        return AsterError(-1, "行情前置端口无效");
    }

    CThostFtdcMdApi* api = nullptr;
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_api)
        {
            return AsterError(-1, "行情接口已启动");
        }
        m_address = address;
        api = CThostFtdcMdApi::CreateFtdcMdApi();
        if (!api)
        {
            return AsterError(-1, "创建行情接口失败");
        }
        m_api = api;
        m_state = Aster::CtpState::Connecting;
    }
    api->RegisterSpi(this);
    api->RegisterFront(m_address.data());
    api->Init();
    return AsterError();
}

void AsterMdApi::disconnect()
{
    CThostFtdcMdApi* api = nullptr;
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        api = m_api;
        m_api = nullptr;
        m_state = Aster::CtpState::Disconnected;
        m_tradingDate = AsterDate();
    }
    if (api)
    {
        api->RegisterSpi(nullptr);
        api->Release();
        m_address.clear();
    }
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

    std::lock_guard<std::mutex> lock(m_mutex);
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
    m_state = Aster::CtpState::LoggingIn;
    m_requestId = m_requestId == std::numeric_limits<int>::max() ? 1 : m_requestId + 1;
    const int status = m_api->ReqUserLogin(&request, m_requestId);
    if (status != 0)
    {
        m_state = Aster::CtpState::Connected;
        return AsterError(status, "行情登录请求提交失败");
    }
    return AsterError();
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

    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_state != Aster::CtpState::LoggedIn)
    {
        return AsterError(-1, "行情尚未登录");
    }
    const int status = m_api->SubscribeMarketData(
        instruments.data(), static_cast<int>(instruments.size()));
    return AsterError(status, "行情订阅请求提交失败");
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

    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_state != Aster::CtpState::LoggedIn)
    {
        return AsterError(-1, "行情尚未登录");
    }
    const int status = m_api->UnSubscribeMarketData(
        instruments.data(), static_cast<int>(instruments.size()));
    return AsterError(status, "行情退订请求提交失败");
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

    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_state != Aster::CtpState::LoggedIn)
    {
        return AsterError(-1, "行情尚未登录");
    }
    const int status = m_api->SubscribeForQuoteRsp(
        instruments.data(), static_cast<int>(instruments.size()));
    return AsterError(status, "询价订阅请求提交失败");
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

    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_state != Aster::CtpState::LoggedIn)
    {
        return AsterError(-1, "行情尚未登录");
    }
    const int status = m_api->UnSubscribeForQuoteRsp(
        instruments.data(), static_cast<int>(instruments.size()));
    return AsterError(status, "询价退订请求提交失败");
}

Aster::CtpState AsterMdApi::state() const noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_state;
}

bool AsterMdApi::isConnected() const noexcept
{
    const Aster::CtpState current = state();
    return current == Aster::CtpState::Connected || current == Aster::CtpState::LoggingIn ||
           current == Aster::CtpState::LoggedIn;
}

bool AsterMdApi::isLoggedIn() const noexcept
{
    return state() == Aster::CtpState::LoggedIn;
}

AsterDate AsterMdApi::tradingDate() const noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_tradingDate;
}

std::string AsterMdApi::version()
{
    return std::string(CThostFtdcMdApi::GetApiVersion());
}

void AsterMdApi::onConnected()
{
}

void AsterMdApi::onDisconnected(int)
{
}

void AsterMdApi::onLogin(const AsterError&)
{
}

void AsterMdApi::onHeartbeatWarning(int)
{
}

void AsterMdApi::onSubscribed(const std::string&, const AsterError&, bool)
{
}

void AsterMdApi::onUnsubscribed(const std::string&, const AsterError&, bool)
{
}

void AsterMdApi::onForQuoteSubscribed(const std::string&, const AsterError&, bool)
{
}

void AsterMdApi::onForQuoteUnsubscribed(const std::string&, const AsterError&, bool)
{
}

void AsterMdApi::onTick(const AsterTick&)
{
}

void AsterMdApi::onForQuote(const std::string&)
{
}

void AsterMdApi::onError(const AsterError&, int, bool)
{
}

AsterError AsterMdApi::responseError(const CThostFtdcRspInfoField* info)
{
    if (!info || info->ErrorID == 0)
    {
        return AsterError();
    }
    const std::string text = field(info->ErrorMsg, sizeof(info->ErrorMsg));
    if (text.empty())
    {
        return AsterError(info->ErrorID, "");
    }
    wchar_t wide[sizeof(info->ErrorMsg)]{};
    const int count = MultiByteToWideChar(936, MB_ERR_INVALID_CHARS, text.data(),
        static_cast<int>(text.size()), wide, static_cast<int>(sizeof(info->ErrorMsg)));
    char utf8[sizeof(info->ErrorMsg) * 4]{};
    const int size = WideCharToMultiByte(CP_UTF8, 0, wide, count, utf8, static_cast<int>(sizeof(utf8)), nullptr, nullptr);
    if (size == 0)
    {
        return AsterError(info->ErrorID, "无法解码行情错误描述");
    }
    return AsterError(info->ErrorID, std::string(utf8, static_cast<std::size_t>(size)));
}

std::string AsterMdApi::field(const char* text, std::size_t capacity)
{
    return std::string(text, strnlen_s(text, capacity));
}

double AsterMdApi::number(double value) noexcept
{
    return std::isfinite(value) && value != std::numeric_limits<double>::max()
        ? value : std::numeric_limits<double>::quiet_NaN();
}

void AsterMdApi::OnFrontConnected()
{
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (!m_api || m_state != Aster::CtpState::Connecting)
        {
            return;
        }
        m_state = Aster::CtpState::Connected;
    }
    onConnected();
}

void AsterMdApi::OnFrontDisconnected(int reason)
{
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (!m_api)
        {
            return;
        }
        m_state = Aster::CtpState::Connecting;
        m_tradingDate = AsterDate();
    }
    onDisconnected(reason);
}

void AsterMdApi::OnHeartBeatWarning(int seconds)
{
    if (isConnected())
    {
        onHeartbeatWarning(seconds);
    }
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
    if (!error)
    {
        if (login)
        {
            date = AsterDate::fromString(field(login->TradingDay, sizeof(login->TradingDay)));
        }
        if (!date.isValid())
        {
            error = AsterError(-1, "行情登录响应缺少有效交易日");
        }
    }
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_state != Aster::CtpState::LoggingIn || requestId != m_requestId)
        {
            return;
        }
        m_tradingDate = date;
        m_state = error ? Aster::CtpState::Connected : Aster::CtpState::LoggedIn;
    }
    onLogin(error);
}

void AsterMdApi::OnRspSubMarketData(CThostFtdcSpecificInstrumentField* instrument,
    CThostFtdcRspInfoField* info, int, bool isLast)
{
    if (!isLoggedIn())
    {
        return;
    }
    const std::string code = instrument ? field(instrument->InstrumentID, sizeof(instrument->InstrumentID)) : std::string();
    AsterError error = responseError(info);
    if (!error && code.empty())
    {
        error = AsterError(-1, "行情订退响应缺少合约编码");
    }
    onSubscribed(code, error, isLast);
}

void AsterMdApi::OnRspUnSubMarketData(CThostFtdcSpecificInstrumentField* instrument,
    CThostFtdcRspInfoField* info, int, bool isLast)
{
    if (!isLoggedIn())
    {
        return;
    }
    const std::string code = instrument ? field(instrument->InstrumentID, sizeof(instrument->InstrumentID)) : std::string();
    AsterError error = responseError(info);
    if (!error && code.empty())
    {
        error = AsterError(-1, "行情订退响应缺少合约编码");
    }
    onUnsubscribed(code, error, isLast);
}

void AsterMdApi::OnRspSubForQuoteRsp(CThostFtdcSpecificInstrumentField* instrument,
    CThostFtdcRspInfoField* info, int, bool isLast)
{
    if (!isLoggedIn())
    {
        return;
    }
    const std::string code = instrument ? field(instrument->InstrumentID, sizeof(instrument->InstrumentID)) : std::string();
    AsterError error = responseError(info);
    if (!error && code.empty())
    {
        error = AsterError(-1, "行情订退响应缺少合约编码");
    }
    onForQuoteSubscribed(code, error, isLast);
}

void AsterMdApi::OnRspUnSubForQuoteRsp(CThostFtdcSpecificInstrumentField* instrument,
    CThostFtdcRspInfoField* info, int, bool isLast)
{
    if (!isLoggedIn())
    {
        return;
    }
    const std::string code = instrument ? field(instrument->InstrumentID, sizeof(instrument->InstrumentID)) : std::string();
    AsterError error = responseError(info);
    if (!error && code.empty())
    {
        error = AsterError(-1, "行情订退响应缺少合约编码");
    }
    onForQuoteUnsubscribed(code, error, isLast);
}

void AsterMdApi::OnRspError(CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterError error = responseError(info);
    if (!error)
    {
        error = AsterError(-1, "行情错误响应缺少错误信息");
    }
    bool loginFailed = false;
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (!m_api || m_state == Aster::CtpState::Connecting)
        {
            return;
        }
        if (m_state == Aster::CtpState::LoggingIn && requestId == m_requestId)
        {
            m_state = Aster::CtpState::Connected;
            loginFailed = true;
        }
    }
    if (loginFailed)
    {
        onLogin(error);
    }
    else
    {
        onError(error, requestId, isLast);
    }
}

void AsterMdApi::OnRtnDepthMarketData(CThostFtdcDepthMarketDataField* marketData)
{
    if (!isLoggedIn())
    {
        return;
    }
    if (!marketData)
    {
        onError(AsterError(-1, "缺少行情数据"));
        return;
    }
    const CThostFtdcDepthMarketDataField& md = *marketData;
    const AsterTimeZone zone(8 * 3600);
    AsterTick tick;
    tick.setReceiveTime(AsterDateTime::currentDateTime(zone));
    tick.setNativeInstrumentCode(field(md.InstrumentID, sizeof(md.InstrumentID)));

    tick.setTradingDate(AsterDate::fromString(field(md.TradingDay, sizeof(md.TradingDay))));
    const AsterDate actionDate = AsterDate::fromString(field(md.ActionDay, sizeof(md.ActionDay)));
    const AsterTime updateTime = AsterTime::fromString(field(md.UpdateTime, sizeof(md.UpdateTime)), md.UpdateMillisec);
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
    onTick(tick);
}

void AsterMdApi::OnRtnForQuoteRsp(CThostFtdcForQuoteRspField* quote)
{
    if (!isLoggedIn())
    {
        return;
    }
    const std::string code = quote ? field(quote->InstrumentID, sizeof(quote->InstrumentID)) : std::string();
    if (code.empty())
    {
        onError(AsterError(-1, "询价通知缺少合约编码"));
        return;
    }
    onForQuote(code);
}
