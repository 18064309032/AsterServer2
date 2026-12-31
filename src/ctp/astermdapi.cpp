#include <chrono>
#include <climits>
#include <cmath>
#include <cstring>
#include <iterator>
#include <limits>
#include <memory>
#include <string_view>
#include <windows.h>

#include "asterdatetime.h"
#include "astererror.h"
#include "astereventengine.h"
#include "asterforquote.h"
#include "asterloginrequest.h"
#include "asterloginresponse.h"
#include "astermdconnectionevent.h"
#include "astermderrorevent.h"
#include "astermdforquoteevent.h"
#include "astermdheartbeatevent.h"
#include "astermdloginevent.h"
#include "astermdlogoutevent.h"
#include "astermdmulticastevent.h"
#include "astermdsubscriptionevent.h"
#include "astermdtickevent.h"
#include "astermulticastinstrument.h"
#include "asterorderbook.h"
#include "asterpricelevel.h"
#include "astertick.h"
#include "astertime.h"

#include "astermdapi.h"

AsterMdApi::AsterMdApi(AsterEventEngine* eventEngine)
    : m_api(nullptr)
    , m_eventEngine(eventEngine)
{
}

AsterMdApi::~AsterMdApi()
{
    m_api->Release();
}

void AsterMdApi::init(const std::string& flowPath, bool isUsingUdp, bool isMulticast)
{
    m_api = CThostFtdcMdApi::CreateFtdcMdApi(flowPath.data(), isUsingUdp, isMulticast);
    m_api->RegisterSpi(this);
}

int AsterMdApi::join()
{
    return m_api->Join();
}

AsterDate AsterMdApi::getTradingDay() const
{
    return AsterDate::fromString(m_api->GetTradingDay());
}

void AsterMdApi::registerFront(std::vector<std::string> addresses)
{
    for (std::string& address : addresses)
    {
        m_api->RegisterFront(address.data());
    }
    m_api->Init();
}

void AsterMdApi::registerNameServer(std::string& address)
{
    m_api->RegisterNameServer(address.data());
}

void AsterMdApi::registerFensUserInfo(const std::string& brokerCode, const std::string& userId, char loginMode)
{
    CThostFtdcFensUserInfoField input{};
    strcpy_s(input.BrokerID, brokerCode.c_str());
    strcpy_s(input.UserID, userId.c_str());
    input.LoginMode = loginMode;
    m_api->RegisterFensUserInfo(&input);
}

int AsterMdApi::subscribeMarketData(std::vector<std::string> codes)
{
    std::vector<char*> addresses;
    addresses.reserve(codes.size());
    for (std::string& code : codes)
    {
        addresses.push_back(code.data());
    }
    return m_api->SubscribeMarketData(addresses.data(), static_cast<int>(addresses.size()));
}

int AsterMdApi::unsubscribeMarketData(std::vector<std::string> codes)
{
    std::vector<char*> addresses;
    addresses.reserve(codes.size());
    for (std::string& code : codes)
    {
        addresses.push_back(code.data());
    }
    return m_api->UnSubscribeMarketData(addresses.data(), static_cast<int>(addresses.size()));
}

int AsterMdApi::subscribeForQuoteRsp(std::vector<std::string> codes)
{
    std::vector<char*> addresses;
    addresses.reserve(codes.size());
    for (std::string& code : codes)
    {
        addresses.push_back(code.data());
    }
    return m_api->SubscribeForQuoteRsp(addresses.data(), static_cast<int>(addresses.size()));
}

int AsterMdApi::unsubscribeForQuoteRsp(std::vector<std::string> codes)
{
    std::vector<char*> addresses;
    addresses.reserve(codes.size());
    for (std::string& code : codes)
    {
        addresses.push_back(code.data());
    }
    return m_api->UnSubscribeForQuoteRsp(addresses.data(), static_cast<int>(addresses.size()));
}

int AsterMdApi::reqUserLogin(const AsterLoginRequest& request, int requestId)
{
    CThostFtdcReqUserLoginField input{};
    strcpy_s(input.TradingDay, request.tradingDay().toString(true).c_str());
    strcpy_s(input.BrokerID, request.brokerCode().c_str());
    strcpy_s(input.UserID, request.userId().c_str());
    {
        wchar_t wide[sizeof(input.UserProductInfo)]{};
        const int count = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, request.productInfo().c_str(), -1,
                                              wide, static_cast<int>(std::size(wide)));
        WideCharToMultiByte(936, WC_NO_BEST_FIT_CHARS, wide, count, input.UserProductInfo, sizeof(input.UserProductInfo), nullptr, nullptr);
    }
    {
        wchar_t wide[sizeof(input.InterfaceProductInfo)]{};
        const int count = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, request.interfaceProductInfo().c_str(), -1,
                                              wide, static_cast<int>(std::size(wide)));
        WideCharToMultiByte(936, WC_NO_BEST_FIT_CHARS, wide, count, input.InterfaceProductInfo, sizeof(input.InterfaceProductInfo), nullptr, nullptr);
    }
    {
        wchar_t wide[sizeof(input.ProtocolInfo)]{};
        const int count = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, request.protocolInfo().c_str(), -1,
                                              wide, static_cast<int>(std::size(wide)));
        WideCharToMultiByte(936, WC_NO_BEST_FIT_CHARS, wide, count, input.ProtocolInfo, sizeof(input.ProtocolInfo), nullptr, nullptr);
    }
    strcpy_s(input.MacAddress, request.macAddress().c_str());
    {
        wchar_t wide[sizeof(input.LoginRemark)]{};
        const int count = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, request.loginRemark().c_str(), -1,
                                              wide, static_cast<int>(std::size(wide)));
        WideCharToMultiByte(936, WC_NO_BEST_FIT_CHARS, wide, count, input.LoginRemark, sizeof(input.LoginRemark), nullptr, nullptr);
    }
    strcpy_s(input.ClientIPAddress, request.clientIpAddress().c_str());
    strcpy_s(input.Password, request.password().c_str());
    strcpy_s(input.OneTimePassword, request.oneTimePassword().c_str());
    input.ClientIPPort = request.clientIpPort();
    return m_api->ReqUserLogin(&input, requestId);
}

int AsterMdApi::reqUserLogout(const std::string& brokerCode, const std::string& userId, int requestId)
{
    CThostFtdcUserLogoutField input{};
    strcpy_s(input.BrokerID, brokerCode.c_str());
    strcpy_s(input.UserID, userId.c_str());
    return m_api->ReqUserLogout(&input, requestId);
}

int AsterMdApi::reqQryMulticastInstrument(int topicId, const std::string& nativeCode, int requestId)
{
    CThostFtdcQryMulticastInstrumentField input{};
    input.TopicID = topicId;
    strcpy_s(input.InstrumentID, nativeCode.c_str());
    return m_api->ReqQryMulticastInstrument(&input, requestId);
}

std::string AsterMdApi::getApiVersion()
{
    return CThostFtdcMdApi::GetApiVersion();
}

void AsterMdApi::OnFrontConnected()
{
    AsterMdConnectionEvent event(AsterMdConnectionEvent::State::Connected, 0);
    m_eventEngine->broadcastEvent(&event);
}

void AsterMdApi::OnFrontDisconnected(int nReason)
{
    AsterMdConnectionEvent event(AsterMdConnectionEvent::State::Disconnected, nReason);
    m_eventEngine->broadcastEvent(&event);
}

void AsterMdApi::OnHeartBeatWarning(int nTimeLapse)
{
    AsterMdHeartbeatEvent event(nTimeLapse);
    m_eventEngine->broadcastEvent(&event);
}

void AsterMdApi::OnRspUserLogin(CThostFtdcRspUserLoginField* pRspUserLogin, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast)
{
    const CThostFtdcRspInfoField info = pRspInfo ? *pRspInfo : CThostFtdcRspInfoField{};
    wchar_t wide[sizeof(info.ErrorMsg)]{};
    char message[sizeof(info.ErrorMsg) * 3]{};
    const int length = static_cast<int>(strnlen_s(info.ErrorMsg, sizeof(info.ErrorMsg)));
    const int count = MultiByteToWideChar(936, MB_ERR_INVALID_CHARS, info.ErrorMsg, length, wide, static_cast<int>(std::size(wide)));
    const int size = WideCharToMultiByte(CP_UTF8, 0, wide, count, message, sizeof(message), nullptr, nullptr);
    const AsterError error(info.ErrorID, std::string(message, size));
    const CThostFtdcRspUserLoginField& login = *pRspUserLogin;
    AsterLoginResponse response(
        std::string(login.BrokerID, strnlen_s(login.BrokerID, sizeof(login.BrokerID))),
        std::string(login.UserID, strnlen_s(login.UserID, sizeof(login.UserID))));
    {
        wchar_t text[sizeof(login.SystemName)]{};
        char utf8[sizeof(login.SystemName) * 3]{};
        const int bytes = static_cast<int>(strnlen_s(login.SystemName, sizeof(login.SystemName)));
        const int chars = MultiByteToWideChar(936, MB_ERR_INVALID_CHARS, login.SystemName, bytes, text, static_cast<int>(std::size(text)));
        const int written = WideCharToMultiByte(CP_UTF8, 0, text, chars, utf8, sizeof(utf8), nullptr, nullptr);
        response.setSystemName(std::string(utf8, written));
    }
    {
        wchar_t text[sizeof(login.SysVersion)]{};
        char utf8[sizeof(login.SysVersion) * 3]{};
        const int bytes = static_cast<int>(strnlen_s(login.SysVersion, sizeof(login.SysVersion)));
        const int chars = MultiByteToWideChar(936, MB_ERR_INVALID_CHARS, login.SysVersion, bytes, text, static_cast<int>(std::size(text)));
        const int written = WideCharToMultiByte(CP_UTF8, 0, text, chars, utf8, sizeof(utf8), nullptr, nullptr);
        response.setSystemVersion(std::string(utf8, written));
    }
    response.setMaxOrderRef(std::string(login.MaxOrderRef, strnlen_s(login.MaxOrderRef, sizeof(login.MaxOrderRef))));
    response.setSessionIdentity(login.FrontID, login.SessionID);
    response.setTradingDay(AsterDate::fromString(std::string_view(login.TradingDay, strnlen_s(login.TradingDay, sizeof(login.TradingDay)))));
    response.setLoginTime(AsterTime::fromString(std::string_view(login.LoginTime, strnlen_s(login.LoginTime, sizeof(login.LoginTime)))));
    response.setShfeTime(AsterTime::fromString(std::string_view(login.SHFETime, strnlen_s(login.SHFETime, sizeof(login.SHFETime)))));
    response.setDceTime(AsterTime::fromString(std::string_view(login.DCETime, strnlen_s(login.DCETime, sizeof(login.DCETime)))));
    response.setCzceTime(AsterTime::fromString(std::string_view(login.CZCETime, strnlen_s(login.CZCETime, sizeof(login.CZCETime)))));
    response.setCffexTime(AsterTime::fromString(std::string_view(login.FFEXTime, strnlen_s(login.FFEXTime, sizeof(login.FFEXTime)))));
    response.setIneTime(AsterTime::fromString(std::string_view(login.INETime, strnlen_s(login.INETime, sizeof(login.INETime)))));
    response.setGfexTime(AsterTime::fromString(std::string_view(login.GFEXTime, strnlen_s(login.GFEXTime, sizeof(login.GFEXTime)))));
    AsterMdLoginEvent event(std::make_shared<const AsterLoginResponse>(response), error, nRequestID, bIsLast);
    m_eventEngine->broadcastEvent(&event);
}

void AsterMdApi::OnRspUserLogout(CThostFtdcUserLogoutField* pUserLogout, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast)
{
    const CThostFtdcRspInfoField info = pRspInfo ? *pRspInfo : CThostFtdcRspInfoField{};
    wchar_t wide[sizeof(info.ErrorMsg)]{};
    char message[sizeof(info.ErrorMsg) * 3]{};
    const int length = static_cast<int>(strnlen_s(info.ErrorMsg, sizeof(info.ErrorMsg)));
    const int count = MultiByteToWideChar(936, MB_ERR_INVALID_CHARS, info.ErrorMsg, length, wide, static_cast<int>(std::size(wide)));
    const int size = WideCharToMultiByte(CP_UTF8, 0, wide, count, message, sizeof(message), nullptr, nullptr);
    const AsterError error(info.ErrorID, std::string(message, size));
    const std::string brokerCode = pUserLogout
        ? std::string(pUserLogout->BrokerID, strnlen_s(pUserLogout->BrokerID, sizeof(pUserLogout->BrokerID)))
        : std::string();
    const std::string userId = pUserLogout
        ? std::string(pUserLogout->UserID, strnlen_s(pUserLogout->UserID, sizeof(pUserLogout->UserID)))
        : std::string();
    AsterMdLogoutEvent event(brokerCode, userId, pUserLogout != nullptr, error, nRequestID, bIsLast);
    m_eventEngine->broadcastEvent(&event);
}

void AsterMdApi::OnRspQryMulticastInstrument(CThostFtdcMulticastInstrumentField* pMulticastInstrument, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast)
{
    const CThostFtdcRspInfoField info = pRspInfo ? *pRspInfo : CThostFtdcRspInfoField{};
    wchar_t wide[sizeof(info.ErrorMsg)]{};
    char message[sizeof(info.ErrorMsg) * 3]{};
    const int length = static_cast<int>(strnlen_s(info.ErrorMsg, sizeof(info.ErrorMsg)));
    const int count = MultiByteToWideChar(936, MB_ERR_INVALID_CHARS, info.ErrorMsg, length, wide, static_cast<int>(std::size(wide)));
    const int size = WideCharToMultiByte(CP_UTF8, 0, wide, count, message, sizeof(message), nullptr, nullptr);
    const AsterError error(info.ErrorID, std::string(message, size));
    const CThostFtdcMulticastInstrumentField& record = *pMulticastInstrument;
    AsterMulticastInstrument response(record.TopicID, record.InstrumentNo, std::string(record.InstrumentID, strnlen_s(record.InstrumentID, sizeof(record.InstrumentID))));
    response.setCodePrice(std::isfinite(record.CodePrice) && record.CodePrice != std::numeric_limits<double>::max()
                              ? record.CodePrice : std::numeric_limits<double>::quiet_NaN());
    response.setVolumeMultiple(record.VolumeMultiple < 0 || record.VolumeMultiple == INT_MAX ? -1 : record.VolumeMultiple);
    response.setPriceTick(std::isfinite(record.PriceTick) && record.PriceTick != std::numeric_limits<double>::max()
                              ? record.PriceTick : std::numeric_limits<double>::quiet_NaN());
    AsterMdMulticastEvent event(std::make_shared<const AsterMulticastInstrument>(response), error, nRequestID, bIsLast);
    m_eventEngine->broadcastEvent(&event);
}

void AsterMdApi::OnRspError(CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast)
{
    const CThostFtdcRspInfoField info = pRspInfo ? *pRspInfo : CThostFtdcRspInfoField{};
    wchar_t wide[sizeof(info.ErrorMsg)]{};
    char message[sizeof(info.ErrorMsg) * 3]{};
    const int length = static_cast<int>(strnlen_s(info.ErrorMsg, sizeof(info.ErrorMsg)));
    const int count = MultiByteToWideChar(936, MB_ERR_INVALID_CHARS, info.ErrorMsg, length, wide, static_cast<int>(std::size(wide)));
    const int size = WideCharToMultiByte(CP_UTF8, 0, wide, count, message, sizeof(message), nullptr, nullptr);
    const AsterError error(info.ErrorID, std::string(message, size));
    AsterMdErrorEvent event(error, nRequestID, bIsLast);
    m_eventEngine->broadcastEvent(&event);
}

void AsterMdApi::OnRspSubMarketData(CThostFtdcSpecificInstrumentField* pSpecificInstrument, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast)
{
    const CThostFtdcRspInfoField info = pRspInfo ? *pRspInfo : CThostFtdcRspInfoField{};
    wchar_t wide[sizeof(info.ErrorMsg)]{};
    char message[sizeof(info.ErrorMsg) * 3]{};
    const int length = static_cast<int>(strnlen_s(info.ErrorMsg, sizeof(info.ErrorMsg)));
    const int count = MultiByteToWideChar(936, MB_ERR_INVALID_CHARS, info.ErrorMsg, length, wide, static_cast<int>(std::size(wide)));
    const int size = WideCharToMultiByte(CP_UTF8, 0, wide, count, message, sizeof(message), nullptr, nullptr);
    const AsterError error(info.ErrorID, std::string(message, size));
    const std::string code = pSpecificInstrument
        ? std::string(pSpecificInstrument->InstrumentID, strnlen_s(pSpecificInstrument->InstrumentID, sizeof(pSpecificInstrument->InstrumentID)))
        : std::string();
    AsterMdSubscriptionEvent event(AsterSubscriptionType::MarketData, AsterSubscriptionAction::Subscribe, code, pSpecificInstrument != nullptr, error, nRequestID, bIsLast);
    m_eventEngine->broadcastEvent(&event);
}

void AsterMdApi::OnRspUnSubMarketData(CThostFtdcSpecificInstrumentField* pSpecificInstrument, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast)
{
    const CThostFtdcRspInfoField info = pRspInfo ? *pRspInfo : CThostFtdcRspInfoField{};
    wchar_t wide[sizeof(info.ErrorMsg)]{};
    char message[sizeof(info.ErrorMsg) * 3]{};
    const int length = static_cast<int>(strnlen_s(info.ErrorMsg, sizeof(info.ErrorMsg)));
    const int count = MultiByteToWideChar(936, MB_ERR_INVALID_CHARS, info.ErrorMsg, length, wide, static_cast<int>(std::size(wide)));
    const int size = WideCharToMultiByte(CP_UTF8, 0, wide, count, message, sizeof(message), nullptr, nullptr);
    const AsterError error(info.ErrorID, std::string(message, size));
    const std::string code = pSpecificInstrument
        ? std::string(pSpecificInstrument->InstrumentID, strnlen_s(pSpecificInstrument->InstrumentID, sizeof(pSpecificInstrument->InstrumentID)))
        : std::string();
    AsterMdSubscriptionEvent event(AsterSubscriptionType::MarketData, AsterSubscriptionAction::Unsubscribe, code, pSpecificInstrument != nullptr, error, nRequestID, bIsLast);
    m_eventEngine->broadcastEvent(&event);
}

void AsterMdApi::OnRspSubForQuoteRsp(CThostFtdcSpecificInstrumentField* pSpecificInstrument, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast)
{
    const CThostFtdcRspInfoField info = pRspInfo ? *pRspInfo : CThostFtdcRspInfoField{};
    wchar_t wide[sizeof(info.ErrorMsg)]{};
    char message[sizeof(info.ErrorMsg) * 3]{};
    const int length = static_cast<int>(strnlen_s(info.ErrorMsg, sizeof(info.ErrorMsg)));
    const int count = MultiByteToWideChar(936, MB_ERR_INVALID_CHARS, info.ErrorMsg, length, wide, static_cast<int>(std::size(wide)));
    const int size = WideCharToMultiByte(CP_UTF8, 0, wide, count, message, sizeof(message), nullptr, nullptr);
    const AsterError error(info.ErrorID, std::string(message, size));
    const std::string code = pSpecificInstrument
        ? std::string(pSpecificInstrument->InstrumentID, strnlen_s(pSpecificInstrument->InstrumentID, sizeof(pSpecificInstrument->InstrumentID)))
        : std::string();
    AsterMdSubscriptionEvent event(AsterSubscriptionType::ForQuote, AsterSubscriptionAction::Subscribe, code, pSpecificInstrument != nullptr, error, nRequestID, bIsLast);
    m_eventEngine->broadcastEvent(&event);
}

void AsterMdApi::OnRspUnSubForQuoteRsp(CThostFtdcSpecificInstrumentField* pSpecificInstrument, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast)
{
    const CThostFtdcRspInfoField info = pRspInfo ? *pRspInfo : CThostFtdcRspInfoField{};
    wchar_t wide[sizeof(info.ErrorMsg)]{};
    char message[sizeof(info.ErrorMsg) * 3]{};
    const int length = static_cast<int>(strnlen_s(info.ErrorMsg, sizeof(info.ErrorMsg)));
    const int count = MultiByteToWideChar(936, MB_ERR_INVALID_CHARS, info.ErrorMsg, length, wide, static_cast<int>(std::size(wide)));
    const int size = WideCharToMultiByte(CP_UTF8, 0, wide, count, message, sizeof(message), nullptr, nullptr);
    const AsterError error(info.ErrorID, std::string(message, size));
    const std::string code = pSpecificInstrument
        ? std::string(pSpecificInstrument->InstrumentID, strnlen_s(pSpecificInstrument->InstrumentID, sizeof(pSpecificInstrument->InstrumentID)))
        : std::string();
    AsterMdSubscriptionEvent event(AsterSubscriptionType::ForQuote, AsterSubscriptionAction::Unsubscribe, code, pSpecificInstrument != nullptr, error, nRequestID, bIsLast);
    m_eventEngine->broadcastEvent(&event);
}

void AsterMdApi::OnRtnDepthMarketData(CThostFtdcDepthMarketDataField* pDepthMarketData)
{
    const AsterDateTime receivedAt = AsterDateTime::currentDateTime();
    CThostFtdcDepthMarketDataField record = *pDepthMarketData;
    for (double* field : {&record.LastPrice, &record.PreSettlementPrice, &record.PreClosePrice, &record.PreOpenInterest,
                          &record.OpenPrice, &record.HighestPrice, &record.LowestPrice, &record.Turnover,
                          &record.OpenInterest, &record.ClosePrice, &record.SettlementPrice, &record.UpperLimitPrice,
                          &record.LowerLimitPrice, &record.PreDelta, &record.CurrDelta, &record.AveragePrice,
                          &record.BandingUpperPrice, &record.BandingLowerPrice, &record.BidPrice1, &record.BidPrice2,
                          &record.BidPrice3, &record.BidPrice4, &record.BidPrice5, &record.AskPrice1,
                          &record.AskPrice2, &record.AskPrice3, &record.AskPrice4, &record.AskPrice5})
    {
        *field = std::isfinite(*field) && *field != std::numeric_limits<double>::max()
            ? *field : std::numeric_limits<double>::quiet_NaN();
    }
    for (int* field : {&record.Volume, &record.BidVolume1, &record.BidVolume2, &record.BidVolume3, &record.BidVolume4,
                          &record.BidVolume5, &record.AskVolume1, &record.AskVolume2, &record.AskVolume3, &record.AskVolume4,
                          &record.AskVolume5})
    {
        *field = *field < 0 || *field == INT_MAX ? -1 : *field;
    }
    AsterTick tick(
        std::string(record.ExchangeID, strnlen_s(record.ExchangeID, sizeof(record.ExchangeID))),
        std::string(record.InstrumentID, strnlen_s(record.InstrumentID, sizeof(record.InstrumentID))));
    tick.setTradingDay(AsterDate::fromString(std::string_view(record.TradingDay, strnlen_s(record.TradingDay, sizeof(record.TradingDay)))));
    tick.setActionDay(AsterDate::fromString(std::string_view(record.ActionDay, strnlen_s(record.ActionDay, sizeof(record.ActionDay)))));
    const std::string_view time(record.UpdateTime, strnlen_s(record.UpdateTime, sizeof(record.UpdateTime)));
    const AsterTime updateTime = AsterTime::fromString(time).addDuration(std::chrono::milliseconds(record.UpdateMillisec));

    tick.setLastPrice(record.LastPrice);
    tick.setPreSettlementPrice(record.PreSettlementPrice);
    tick.setPreClosePrice(record.PreClosePrice);
    tick.setPreOpenInterest(record.PreOpenInterest);
    tick.setOpenPrice(record.OpenPrice);
    tick.setHighestPrice(record.HighestPrice);
    tick.setLowestPrice(record.LowestPrice);
    tick.setTurnover(record.Turnover);
    tick.setOpenInterest(record.OpenInterest);
    tick.setClosePrice(record.ClosePrice);
    tick.setSettlementPrice(record.SettlementPrice);
    tick.setUpperLimitPrice(record.UpperLimitPrice);
    tick.setLowerLimitPrice(record.LowerLimitPrice);
    tick.setPreDelta(record.PreDelta);
    tick.setDelta(record.CurrDelta);
    tick.setAveragePrice(record.AveragePrice);
    tick.setBandingUpperPrice(record.BandingUpperPrice);
    tick.setBandingLowerPrice(record.BandingLowerPrice);
    tick.setVolume(record.Volume);
    AsterOrderBook book;
    book.setBid(1, AsterPriceLevel(record.BidPrice1, record.BidVolume1));
    book.setBid(2, AsterPriceLevel(record.BidPrice2, record.BidVolume2));
    book.setBid(3, AsterPriceLevel(record.BidPrice3, record.BidVolume3));
    book.setBid(4, AsterPriceLevel(record.BidPrice4, record.BidVolume4));
    book.setBid(5, AsterPriceLevel(record.BidPrice5, record.BidVolume5));
    book.setAsk(1, AsterPriceLevel(record.AskPrice1, record.AskVolume1));
    book.setAsk(2, AsterPriceLevel(record.AskPrice2, record.AskVolume2));
    book.setAsk(3, AsterPriceLevel(record.AskPrice3, record.AskVolume3));
    book.setAsk(4, AsterPriceLevel(record.AskPrice4, record.AskVolume4));
    book.setAsk(5, AsterPriceLevel(record.AskPrice5, record.AskVolume5));
    tick.setOrderBook(book);
    tick.setReceivedAt(receivedAt);
    AsterMdTickEvent event(tick, updateTime);
    m_eventEngine->broadcastEvent(&event);
}

void AsterMdApi::OnRtnForQuoteRsp(CThostFtdcForQuoteRspField* pForQuoteRsp)
{
    const CThostFtdcForQuoteRspField& record = *pForQuoteRsp;
    AsterForQuote notice(
        std::string(record.ExchangeID, strnlen_s(record.ExchangeID, sizeof(record.ExchangeID))),
        std::string(record.InstrumentID, strnlen_s(record.InstrumentID, sizeof(record.InstrumentID))));
    notice.setForQuoteSysId(std::string(record.ForQuoteSysID, strnlen_s(record.ForQuoteSysID, sizeof(record.ForQuoteSysID))));
    notice.setTradingDay(AsterDate::fromString(std::string_view(record.TradingDay, strnlen_s(record.TradingDay, sizeof(record.TradingDay)))));
    notice.setActionDay(AsterDate::fromString(std::string_view(record.ActionDay, strnlen_s(record.ActionDay, sizeof(record.ActionDay)))));
    notice.setForQuoteTime(AsterTime::fromString(std::string_view(record.ForQuoteTime, strnlen_s(record.ForQuoteTime, sizeof(record.ForQuoteTime)))));
    AsterMdForQuoteEvent event(notice);
    m_eventEngine->broadcastEvent(&event);
}
