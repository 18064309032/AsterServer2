#include <cmath>
#include <cstring>
#include <limits>
#include <utility>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include "astereventengine.h"
#include "astermdspi.h"
#include "astermulticastinstrument.h"
#include "astertick.h"
#include "astertimezone.h"

#include "astermdapi.h"

AsterMdApi::AsterMdApi(AsterEventEngine* eventEngine, AsterMdSpi* spi)
    : m_eventEngine(eventEngine)
    , m_spi(spi)
    , m_api(nullptr)
    , m_flowPath()
    , m_registeredAddresses()
    , m_fensUserInfo()
    , m_requestId(0)
{
}


AsterMdApi::~AsterMdApi()
{
    release();
}

AsterError AsterMdApi::init(const AsterCtpAddress& address)
{
    return init(AsterMdConfig(address));
}

AsterError AsterMdApi::init(const AsterMdConfig& config)
{
    if (m_api)
    {
        return AsterError(-1, "行情接口已启动");
    }
    const AsterError error = config.validate();
    if (error)
    {
        return error;
    }

    // 先完成全部地址转换，再交出可写指针，避免容器扩容使已注册的地址失效。
    const AsterCtpAddress* nameServer = config.nameServer();
    std::vector<std::string> addresses;
    if (nameServer)
    {
        addresses.push_back(nameServer->toString());
    }
    else
    {
        addresses.reserve(config.addresses().size());
        for (const AsterCtpAddress& address : config.addresses())
        {
            addresses.push_back(address.toString());
        }
    }

    m_flowPath = config.flowPath();
    m_api = CThostFtdcMdApi::CreateFtdcMdApi(m_flowPath.c_str(), config.isUdp(), config.isMulticast());
    if (!m_api)
    {
        m_flowPath.clear();
        return AsterError(-1, "创建行情接口失败");
    }
    m_registeredAddresses.swap(addresses);
    m_api->RegisterSpi(this);
    if (nameServer)
    {
        m_api->RegisterNameServer(m_registeredAddresses.front().data());
        const AsterFensUserInfo* user = config.fensUserInfo();
        if (user)
        {
            static_assert(sizeof(m_fensUserInfo.BrokerID) == 11 && sizeof(m_fensUserInfo.UserID) == 16,
                          "请核对 AsterFensUserInfo 的编码长度限制");
            std::memcpy(m_fensUserInfo.BrokerID, user->brokerId().c_str(), user->brokerId().size() + 1);
            std::memcpy(m_fensUserInfo.UserID, user->userId().c_str(), user->userId().size() + 1);
            m_fensUserInfo.LoginMode = user->loginMode() == AsterFensUserInfo::LoginMode::Trade ? THOST_FTDC_LM_Trade : THOST_FTDC_LM_Transfer;
            m_api->RegisterFensUserInfo(&m_fensUserInfo);
        }
    }
    else
    {
        for (std::string& address : m_registeredAddresses)
        {
            m_api->RegisterFront(address.data());
        }
    }
    m_api->Init();
    return AsterError();
}

void AsterMdApi::release()
{
    if (!m_api)
    {
        return;
    }

    m_api->RegisterSpi(nullptr);
    m_api->Release();
    m_flowPath.clear();
    m_api = nullptr;
    m_registeredAddresses.clear();
    m_fensUserInfo = CThostFtdcFensUserInfoField();
}

bool AsterMdApi::isInitialized() const noexcept
{
    return m_api != nullptr;
}

AsterError AsterMdApi::login()
{
    return login(std::string(), std::string(), std::string());
}

AsterError AsterMdApi::login(const std::string& brokerId, const std::string& userId, const std::string& password)
{
    CThostFtdcReqUserLoginField request{};
    strcpy_s(request.BrokerID, brokerId.c_str());
    strcpy_s(request.UserID, userId.c_str());
    strcpy_s(request.Password, password.c_str());
    const int status = m_api->ReqUserLogin(&request, ++m_requestId);
    return AsterError(status, "行情登录请求提交失败");
}

AsterError AsterMdApi::logout(const std::string& brokerId, const std::string& userId)
{
    CThostFtdcUserLogoutField request{};
    strcpy_s(request.BrokerID, brokerId.c_str());
    strcpy_s(request.UserID, userId.c_str());
    const int status = m_api->ReqUserLogout(&request, ++m_requestId);
    return AsterError(status, "行情登出请求提交失败");
}

AsterDate AsterMdApi::tradingDate() const
{
    return AsterDate::fromString(m_api->GetTradingDay());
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

    const int status = m_api->SubscribeMarketData(instruments.data(), static_cast<int>(instruments.size()));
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

    const int status = m_api->UnSubscribeMarketData(instruments.data(), static_cast<int>(instruments.size()));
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

    const int status = m_api->SubscribeForQuoteRsp(instruments.data(), static_cast<int>(instruments.size()));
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

    const int status = m_api->UnSubscribeForQuoteRsp(instruments.data(), static_cast<int>(instruments.size()));
    return AsterError(status, "询价退订请求提交失败");
}

AsterError AsterMdApi::queryMulticastInstruments(int topicId)
{
    return queryMulticastInstruments(topicId, std::string());
}

AsterError AsterMdApi::queryMulticastInstruments(int topicId, const std::string& code)
{
    CThostFtdcQryMulticastInstrumentField request{};
    request.TopicID = topicId;
    strcpy_s(request.InstrumentID, code.c_str());
    const int status = m_api->ReqQryMulticastInstrument(&request, ++m_requestId);
    return AsterError(status, "行情组播合约查询提交失败");
}

std::string AsterMdApi::version()
{
    return std::string(CThostFtdcMdApi::GetApiVersion());
}

void AsterMdApi::OnFrontConnected()
{
    m_eventEngine->post(m_spi, &AsterMdSpi::onConnected);
}

void AsterMdApi::OnFrontDisconnected(int reason)
{
    m_eventEngine->post(m_spi, &AsterMdSpi::onDisconnected, reason);
}

void AsterMdApi::OnHeartBeatWarning(int seconds)
{
    m_eventEngine->post(m_spi, &AsterMdSpi::onHeartbeat, seconds);
}

void AsterMdApi::OnRspUserLogin(CThostFtdcRspUserLoginField*, CThostFtdcRspInfoField* info, int, bool isLast)
{
    AsterError error = responseError(info);
    if (isLast || error)
    {
        m_eventEngine->post(m_spi, &AsterMdSpi::onLogin, std::move(error));
    }
}

void AsterMdApi::OnRspUserLogout(CThostFtdcUserLogoutField*, CThostFtdcRspInfoField* info, int, bool isLast)
{
    AsterError error = responseError(info);
    if (isLast || error)
    {
        m_eventEngine->post(m_spi, &AsterMdSpi::onLogout, std::move(error));
    }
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
    m_eventEngine->post(m_spi, &AsterMdSpi::onMulticastInstrumentQueried, std::move(snapshot), responseError(info), requestId, isLast);
}

void AsterMdApi::OnRspError(CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterError error = responseError(info);
    if (!error)
    {
        error = AsterError(-1, "行情错误响应缺少错误信息");
    }
    m_eventEngine->post(m_spi, &AsterMdSpi::onError, std::move(error), requestId, isLast);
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
    m_eventEngine->post(m_spi, &AsterMdSpi::onSubscribed, std::move(code), std::move(error), isLast);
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
    m_eventEngine->post(m_spi, &AsterMdSpi::onUnsubscribed, std::move(code), std::move(error), isLast);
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
    m_eventEngine->post(m_spi, &AsterMdSpi::onForQuoteSubscribed, std::move(code), std::move(error), isLast);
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
    m_eventEngine->post(m_spi, &AsterMdSpi::onForQuoteUnsubscribed, std::move(code), std::move(error), isLast);
}

void AsterMdApi::OnRtnDepthMarketData(CThostFtdcDepthMarketDataField* marketData)
{
    if (!marketData)
    {
        m_eventEngine->post(m_spi, &AsterMdSpi::onError, AsterError(-1, "缺少行情数据"), 0, true);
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
    m_eventEngine->post(m_spi, &AsterMdSpi::onTick, std::move(tick));
}

void AsterMdApi::OnRtnForQuoteRsp(CThostFtdcForQuoteRspField* quote)
{
    std::string code;
    if (quote)
    {
        code.assign(quote->InstrumentID, strnlen_s(quote->InstrumentID, sizeof(quote->InstrumentID)));
    }
    if (code.empty())
    {
        m_eventEngine->post(m_spi, &AsterMdSpi::onError, AsterError(-1, "询价通知缺少合约编码"), 0, true);
        return;
    }
    m_eventEngine->post(m_spi, &AsterMdSpi::onQuote, std::move(code));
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
