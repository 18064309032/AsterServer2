#include <cmath>
#include <cstring>
#include <limits>
#include <utility>
#include <vector>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include "astereventengine.h"
#include "astertimezone.h"
#include "events/trade/astertdevent.h"

#include "astertdapi.h"

AsterTdApi::AsterTdApi(AsterEventEngine* eventEngine)
    : m_eventEngine(eventEngine)
    , m_api(nullptr)
    , m_config()
    , m_requestId(0)
{
}

AsterTdApi::~AsterTdApi()
{
    release();
}

AsterError AsterTdApi::init(const AsterCtpAddress& address)
{
    return init(AsterTdConfig(address));
}

AsterError AsterTdApi::init(const AsterTdConfig& config)
{
    if (m_api)
    {
        return AsterError(-1, "交易接口已启动");
    }
    const AsterError error = config.validate();
    if (error)
    {
        return error;
    }

    const AsterCtpAddress* nameServer = config.nameServer();
    std::vector<std::string> addresses;
    if (nameServer)
    {
        addresses.push_back(nameServer->toString());
    }
    else
    {
        for (const AsterCtpAddress& address : config.addresses())
        {
            addresses.push_back(address.toString());
        }
    }

    m_config = config;
    m_api = CThostFtdcTraderApi::CreateFtdcTraderApi(m_config.flowPath().c_str());
    if (!m_api)
    {
        m_config.clear();
        return AsterError(-1, "创建交易接口失败");
    }

    m_api->RegisterSpi(this);
    CThostFtdcFensUserInfoField fens{};
    if (nameServer)
    {
        m_api->RegisterNameServer(addresses.front().data());
        const AsterFensUserInfo* user = config.fensUserInfo();
        if (user)
        {
            strcpy_s(fens.BrokerID, user->brokerId().c_str());
            strcpy_s(fens.UserID, user->userId().c_str());
            fens.LoginMode = user->loginMode() == AsterFensUserInfo::LoginMode::Trade ? THOST_FTDC_LM_Trade : THOST_FTDC_LM_Transfer;
            m_api->RegisterFensUserInfo(&fens);
        }
    }
    else
    {
        for (std::string& address : addresses)
        {
            m_api->RegisterFront(address.data());
        }
    }

    m_api->SubscribePrivateTopic(static_cast<THOST_TE_RESUME_TYPE>(config.privateTopic()));
    m_api->SubscribePublicTopic(static_cast<THOST_TE_RESUME_TYPE>(config.publicTopic()));
    m_api->Init();
    return AsterError();
}

void AsterTdApi::release()
{
    if (m_api)
    {
        m_api->RegisterSpi(nullptr);
        m_api->Release();
        m_api = nullptr;
        m_config.clear();
    }
}

bool AsterTdApi::isInitialized() const noexcept
{
    return m_api != nullptr;
}

AsterFrontInfo AsterTdApi::frontInfo() const
{
    CThostFtdcFrontInfoField info{};
    m_api->GetFrontInfo(&info);
    const std::string address(info.FrontAddr, strnlen_s(info.FrontAddr, sizeof(info.FrontAddr)));
    return AsterFrontInfo(AsterCtpAddress(address), info.QryFreq, info.FTDPkgFreq);
}

std::string AsterTdApi::version()
{
    return CThostFtdcTraderApi::GetApiVersion();
}

AsterError AsterTdApi::authenticate()
{
    CThostFtdcReqAuthenticateField request{};
    strcpy_s(request.BrokerID, m_config.brokerId().c_str());
    strcpy_s(request.UserID, m_config.userId().c_str());
    strcpy_s(request.AppID, m_config.appId().c_str());
    strcpy_s(request.AuthCode, m_config.authCode().c_str());
    strcpy_s(request.UserProductInfo, m_config.userProductInfo().c_str());
    const int status = m_api->ReqAuthenticate(&request, ++m_requestId);
    return AsterError(status, "客户端认证请求提交失败");
}

AsterError AsterTdApi::login(const std::string& userId, const std::string& password)
{
    CThostFtdcReqUserLoginField request{};
    strcpy_s(request.BrokerID, m_config.brokerId().c_str());
    strcpy_s(request.UserID, userId.c_str());
    strcpy_s(request.TradingDay, m_config.tradingDate().toString("yyyyMMdd").c_str());
    strcpy_s(request.UserProductInfo, m_config.userProductInfo().c_str());
    strcpy_s(request.InterfaceProductInfo, m_config.interfaceProductInfo().c_str());
    strcpy_s(request.ProtocolInfo, m_config.protocolInfo().c_str());
    strcpy_s(request.MacAddress, m_config.macAddress().c_str());
    strcpy_s(request.LoginRemark, m_config.loginRemark().c_str());
    strcpy_s(request.ClientIPAddress, m_config.clientIpAddress().c_str());
    strcpy_s(request.Password, password.c_str());
    request.ClientIPPort = m_config.clientPort();
    const int status = m_api->ReqUserLogin(&request, ++m_requestId);
    if (status == 0)
    {
        m_config.setUserId(userId);
    }
    return AsterError(status, "普通登录请求提交失败");
}

AsterError AsterTdApi::logout()
{
    CThostFtdcUserLogoutField request{};
    strcpy_s(request.BrokerID, m_config.brokerId().c_str());
    strcpy_s(request.UserID, m_config.userId().c_str());
    const int status = m_api->ReqUserLogout(&request, ++m_requestId);
    return AsterError(status, "登出请求提交失败");
}

AsterError AsterTdApi::queryAuthMethods()
{
    CThostFtdcReqUserAuthMethodField request{};
    strcpy_s(request.BrokerID, m_config.brokerId().c_str());
    strcpy_s(request.UserID, m_config.userId().c_str());
    strcpy_s(request.TradingDay, m_config.tradingDate().toString("yyyyMMdd").c_str());
    const int status = m_api->ReqUserAuthMethod(&request, ++m_requestId);
    return AsterError(status, "查询认证方式请求提交失败");
}

AsterError AsterTdApi::requestCaptcha()
{
    CThostFtdcReqGenUserCaptchaField request{};
    strcpy_s(request.BrokerID, m_config.brokerId().c_str());
    strcpy_s(request.UserID, m_config.userId().c_str());
    strcpy_s(request.TradingDay, m_config.tradingDate().toString("yyyyMMdd").c_str());
    const int status = m_api->ReqGenUserCaptcha(&request, ++m_requestId);
    return AsterError(status, "申请图形验证码请求提交失败");
}

AsterError AsterTdApi::requestLoginSms()
{
    CThostFtdcReqGenUserTextField request{};
    strcpy_s(request.BrokerID, m_config.brokerId().c_str());
    strcpy_s(request.UserID, m_config.userId().c_str());
    strcpy_s(request.TradingDay, m_config.tradingDate().toString("yyyyMMdd").c_str());
    const int status = m_api->ReqGenUserText(&request, ++m_requestId);
    return AsterError(status, "申请短信验证码请求提交失败");
}

AsterError AsterTdApi::loginWithCaptcha(const std::string& userId, const std::string& password, const std::string& captcha)
{
    CThostFtdcReqUserLoginWithCaptchaField request{};
    strcpy_s(request.BrokerID, m_config.brokerId().c_str());
    strcpy_s(request.UserID, userId.c_str());
    strcpy_s(request.TradingDay, m_config.tradingDate().toString("yyyyMMdd").c_str());
    strcpy_s(request.UserProductInfo, m_config.userProductInfo().c_str());
    strcpy_s(request.InterfaceProductInfo, m_config.interfaceProductInfo().c_str());
    strcpy_s(request.ProtocolInfo, m_config.protocolInfo().c_str());
    strcpy_s(request.MacAddress, m_config.macAddress().c_str());
    strcpy_s(request.LoginRemark, m_config.loginRemark().c_str());
    strcpy_s(request.ClientIPAddress, m_config.clientIpAddress().c_str());
    strcpy_s(request.Password, password.c_str());
    strcpy_s(request.Captcha, captcha.c_str());
    request.ClientIPPort = m_config.clientPort();
    const int status = m_api->ReqUserLoginWithCaptcha(&request, ++m_requestId);
    if (status == 0)
    {
        m_config.setUserId(userId);
    }
    return AsterError(status, "图形验证码登录请求提交失败");
}

AsterError AsterTdApi::loginWithSms(const std::string& userId, const std::string& password, const std::string& smsCode)
{
    CThostFtdcReqUserLoginWithTextField request{};
    strcpy_s(request.BrokerID, m_config.brokerId().c_str());
    strcpy_s(request.UserID, userId.c_str());
    strcpy_s(request.TradingDay, m_config.tradingDate().toString("yyyyMMdd").c_str());
    strcpy_s(request.UserProductInfo, m_config.userProductInfo().c_str());
    strcpy_s(request.InterfaceProductInfo, m_config.interfaceProductInfo().c_str());
    strcpy_s(request.ProtocolInfo, m_config.protocolInfo().c_str());
    strcpy_s(request.MacAddress, m_config.macAddress().c_str());
    strcpy_s(request.LoginRemark, m_config.loginRemark().c_str());
    strcpy_s(request.ClientIPAddress, m_config.clientIpAddress().c_str());
    strcpy_s(request.Password, password.c_str());
    strcpy_s(request.Text, smsCode.c_str());
    request.ClientIPPort = m_config.clientPort();
    const int status = m_api->ReqUserLoginWithText(&request, ++m_requestId);
    if (status == 0)
    {
        m_config.setUserId(userId);
    }
    return AsterError(status, "短信验证码登录请求提交失败");
}

AsterError AsterTdApi::loginWithOtp(const std::string& userId, const std::string& password, const std::string& otp)
{
    CThostFtdcReqUserLoginWithOTPField request{};
    strcpy_s(request.BrokerID, m_config.brokerId().c_str());
    strcpy_s(request.UserID, userId.c_str());
    strcpy_s(request.TradingDay, m_config.tradingDate().toString("yyyyMMdd").c_str());
    strcpy_s(request.UserProductInfo, m_config.userProductInfo().c_str());
    strcpy_s(request.InterfaceProductInfo, m_config.interfaceProductInfo().c_str());
    strcpy_s(request.ProtocolInfo, m_config.protocolInfo().c_str());
    strcpy_s(request.MacAddress, m_config.macAddress().c_str());
    strcpy_s(request.LoginRemark, m_config.loginRemark().c_str());
    strcpy_s(request.ClientIPAddress, m_config.clientIpAddress().c_str());
    strcpy_s(request.Password, password.c_str());
    strcpy_s(request.OTPPassword, otp.c_str());
    request.ClientIPPort = m_config.clientPort();
    const int status = m_api->ReqUserLoginWithOTP(&request, ++m_requestId);
    if (status == 0)
    {
        m_config.setUserId(userId);
    }
    return AsterError(status, "动态口令登录请求提交失败");
}

AsterError AsterTdApi::updatePassword(const std::string& oldPassword, const std::string& newPassword)
{
    CThostFtdcUserPasswordUpdateField request{};
    strcpy_s(request.BrokerID, m_config.brokerId().c_str());
    strcpy_s(request.UserID, m_config.userId().c_str());
    strcpy_s(request.OldPassword, oldPassword.c_str());
    strcpy_s(request.NewPassword, newPassword.c_str());
    const int status = m_api->ReqUserPasswordUpdate(&request, ++m_requestId);
    return AsterError(status, "修改交易密码请求提交失败");
}

AsterError AsterTdApi::updateTradingAccountPassword(const std::string& accountId,
                                                    const std::string& oldPassword,
                                                    const std::string& newPassword,
                                                    const std::string& currency)
{
    CThostFtdcTradingAccountPasswordUpdateField request{};
    strcpy_s(request.BrokerID, m_config.brokerId().c_str());
    strcpy_s(request.AccountID, accountId.c_str());
    strcpy_s(request.OldPassword, oldPassword.c_str());
    strcpy_s(request.NewPassword, newPassword.c_str());
    strcpy_s(request.CurrencyID, currency.c_str());
    const int status = m_api->ReqTradingAccountPasswordUpdate(&request, ++m_requestId);
    return AsterError(status, "修改资金密码请求提交失败");
}

AsterDate AsterTdApi::tradingDate() const
{
    return AsterDate::fromString(m_api->GetTradingDay());
}

AsterError AsterTdApi::queryInvestor()
{
    CThostFtdcQryInvestorField request{};
    strcpy_s(request.BrokerID, m_config.brokerId().c_str());
    strcpy_s(request.InvestorID, m_config.investorId().c_str());
    const int status = m_api->ReqQryInvestor(&request, ++m_requestId);
    return AsterError(status, "查询投资者请求提交失败");
}

AsterError AsterTdApi::querySettlementInfo(
    const AsterDate& tradingDate,
    const std::string& accountId,
    const std::string& currency)
{
    CThostFtdcQrySettlementInfoField request{};
    strcpy_s(request.BrokerID, m_config.brokerId().c_str());
    strcpy_s(request.InvestorID, m_config.investorId().c_str());
    strcpy_s(request.TradingDay, tradingDate.toString("yyyyMMdd").c_str());
    strcpy_s(request.AccountID, accountId.c_str());
    strcpy_s(request.CurrencyID, currency.c_str());
    const int status = m_api->ReqQrySettlementInfo(&request, ++m_requestId);
    return AsterError(status, "查询结算单请求提交失败");
}

AsterError AsterTdApi::querySettlementConfirmation(
    const std::string& accountId,
    const std::string& currency)
{
    CThostFtdcQrySettlementInfoConfirmField request{};
    strcpy_s(request.BrokerID, m_config.brokerId().c_str());
    strcpy_s(request.InvestorID, m_config.investorId().c_str());
    strcpy_s(request.AccountID, accountId.c_str());
    strcpy_s(request.CurrencyID, currency.c_str());
    const int status = m_api->ReqQrySettlementInfoConfirm(&request, ++m_requestId);
    return AsterError(status, "查询结算单确认情况请求提交失败");
}

AsterError AsterTdApi::confirmSettlement(
    const std::string& accountId,
    const std::string& currency)
{
    CThostFtdcSettlementInfoConfirmField request{};
    strcpy_s(request.BrokerID, m_config.brokerId().c_str());
    strcpy_s(request.InvestorID, m_config.investorId().c_str());
    strcpy_s(request.AccountID, accountId.c_str());
    strcpy_s(request.CurrencyID, currency.c_str());
    const int status = m_api->ReqSettlementInfoConfirm(&request, ++m_requestId);
    return AsterError(status, "确认结算单请求提交失败");
}

AsterError AsterTdApi::queryExchanges(
    const std::string& exchangeCode)
{
    CThostFtdcQryExchangeField request{};
    strcpy_s(request.ExchangeID, exchangeCode.c_str());
    const int status = m_api->ReqQryExchange(&request, ++m_requestId);
    return AsterError(status, "查询交易所请求提交失败");
}

AsterError AsterTdApi::queryProducts(
    const std::string& productCode,
    const std::string& exchangeCode,
    AsterProduct::Type productType)
{
    CThostFtdcQryProductField request{};
    strcpy_s(request.ProductID, productCode.c_str());
    strcpy_s(request.ExchangeID, exchangeCode.c_str());
    switch (productType)
    {
    case AsterProduct::Type::Unknown:
        request.ProductClass = '\0';
        break;
    case AsterProduct::Type::Futures:
        request.ProductClass = THOST_FTDC_PC_Futures;
        break;
    case AsterProduct::Type::FuturesOption:
        request.ProductClass = THOST_FTDC_PC_Options;
        break;
    case AsterProduct::Type::Combination:
        request.ProductClass = THOST_FTDC_PC_Combination;
        break;
    case AsterProduct::Type::Spot:
        request.ProductClass = THOST_FTDC_PC_Spot;
        break;
    case AsterProduct::Type::EFP:
        request.ProductClass = THOST_FTDC_PC_EFP;
        break;
    case AsterProduct::Type::SpotOption:
        request.ProductClass = THOST_FTDC_PC_SpotOption;
        break;
    case AsterProduct::Type::TAS:
        request.ProductClass = THOST_FTDC_PC_TAS;
        break;
    case AsterProduct::Type::MetalIndex:
        request.ProductClass = THOST_FTDC_PC_MI;
        break;
    }
    const int status = m_api->ReqQryProduct(&request, ++m_requestId);
    return AsterError(status, "查询品种请求提交失败");
}

AsterError AsterTdApi::queryInstruments(
    const std::string& instrumentCode,
    const std::string& exchangeCode,
    const std::string& productCode,
    const std::string& exchangeInstrumentCode)
{
    CThostFtdcQryInstrumentField request{};
    strcpy_s(request.InstrumentID, instrumentCode.c_str());
    strcpy_s(request.ExchangeID, exchangeCode.c_str());
    strcpy_s(request.ProductID, productCode.c_str());
    strcpy_s(request.ExchangeInstID, exchangeInstrumentCode.c_str());
    const int status = m_api->ReqQryInstrument(&request, ++m_requestId);
    return AsterError(status, "查询合约请求提交失败");
}

AsterError AsterTdApi::queryClassifiedInstruments(
    const AsterInstrumentQuery& query)
{
    CThostFtdcQryClassifiedInstrumentField request{};
    strcpy_s(request.ExchangeID, query.exchangeCode().c_str());
    strcpy_s(request.ProductID, query.productCode().c_str());
    strcpy_s(request.InstrumentID, query.nativeInstrumentCode().c_str());
    strcpy_s(request.ExchangeInstID, query.exchangeInstrumentCode().c_str());
    switch (query.tradingType())
    {
    case AsterInstrumentQuery::TradingType::All:
        request.TradingType = THOST_FTDC_TD_ALL;
        break;
    case AsterInstrumentQuery::TradingType::Trading:
        request.TradingType = THOST_FTDC_TD_TRADE;
        break;
    case AsterInstrumentQuery::TradingType::NotTrading:
        request.TradingType = THOST_FTDC_TD_UNTRADE;
        break;
    }
    switch (query.instrumentClass())
    {
    case AsterInstrumentQuery::InstrumentClass::All:
        request.ClassType = THOST_FTDC_INS_ALL;
        break;
    case AsterInstrumentQuery::InstrumentClass::Futures:
        request.ClassType = THOST_FTDC_INS_FUTURE;
        break;
    case AsterInstrumentQuery::InstrumentClass::Option:
        request.ClassType = THOST_FTDC_INS_OPTION;
        break;
    case AsterInstrumentQuery::InstrumentClass::Combination:
        request.ClassType = THOST_FTDC_INS_COMB;
        break;
    }
    const int status = m_api->ReqQryClassifiedInstrument(&request, ++m_requestId);
    return AsterError(status, "查询分类合约请求提交失败");
}

AsterError AsterTdApi::queryDepthMarketData(
    const std::string& instrumentCode,
    const std::string& exchangeCode,
    AsterProduct::Type productType)
{
    CThostFtdcQryDepthMarketDataField request{};
    strcpy_s(request.InstrumentID, instrumentCode.c_str());
    strcpy_s(request.ExchangeID, exchangeCode.c_str());
    switch (productType)
    {
    case AsterProduct::Type::Unknown:
        request.ProductClass = '\0';
        break;
    case AsterProduct::Type::Futures:
        request.ProductClass = THOST_FTDC_PC_Futures;
        break;
    case AsterProduct::Type::FuturesOption:
        request.ProductClass = THOST_FTDC_PC_Options;
        break;
    case AsterProduct::Type::Combination:
        request.ProductClass = THOST_FTDC_PC_Combination;
        break;
    case AsterProduct::Type::Spot:
        request.ProductClass = THOST_FTDC_PC_Spot;
        break;
    case AsterProduct::Type::EFP:
        request.ProductClass = THOST_FTDC_PC_EFP;
        break;
    case AsterProduct::Type::SpotOption:
        request.ProductClass = THOST_FTDC_PC_SpotOption;
        break;
    case AsterProduct::Type::TAS:
        request.ProductClass = THOST_FTDC_PC_TAS;
        break;
    case AsterProduct::Type::MetalIndex:
        request.ProductClass = THOST_FTDC_PC_MI;
        break;
    }
    const int status = m_api->ReqQryDepthMarketData(&request, ++m_requestId);
    return AsterError(status, "查询深度行情请求提交失败");
}

AsterError AsterTdApi::queryAccounts(
    const std::string& accountId,
    const std::string& currency,
    Aster::BusinessType businessType)
{
    CThostFtdcQryTradingAccountField request{};
    strcpy_s(request.BrokerID, m_config.brokerId().c_str());
    strcpy_s(request.InvestorID, m_config.investorId().c_str());
    strcpy_s(request.AccountID, accountId.c_str());
    strcpy_s(request.CurrencyID, currency.c_str());
    switch (businessType)
    {
    case Aster::BusinessType::Unknown:
        request.BizType = '\0';
        break;
    case Aster::BusinessType::Futures:
        request.BizType = THOST_FTDC_BZTP_Future;
        break;
    case Aster::BusinessType::Stock:
        request.BizType = THOST_FTDC_BZTP_Stock;
        break;
    }
    const int status = m_api->ReqQryTradingAccount(&request, ++m_requestId);
    return AsterError(status, "查询资金账户请求提交失败");
}

AsterError AsterTdApi::queryPositions(
    const std::string& instrumentCode,
    const std::string& exchangeCode,
    const std::string& investUnitId)
{
    CThostFtdcQryInvestorPositionField request{};
    strcpy_s(request.BrokerID, m_config.brokerId().c_str());
    strcpy_s(request.InvestorID, m_config.investorId().c_str());
    strcpy_s(request.InstrumentID, instrumentCode.c_str());
    strcpy_s(request.ExchangeID, exchangeCode.c_str());
    strcpy_s(request.InvestUnitID, investUnitId.c_str());
    const int status = m_api->ReqQryInvestorPosition(&request, ++m_requestId);
    return AsterError(status, "查询持仓请求提交失败");
}

AsterError AsterTdApi::queryPositionDetails(
    const std::string& instrumentCode,
    const std::string& exchangeCode,
    const std::string& investUnitId)
{
    CThostFtdcQryInvestorPositionDetailField request{};
    strcpy_s(request.BrokerID, m_config.brokerId().c_str());
    strcpy_s(request.InvestorID, m_config.investorId().c_str());
    strcpy_s(request.InstrumentID, instrumentCode.c_str());
    strcpy_s(request.ExchangeID, exchangeCode.c_str());
    strcpy_s(request.InvestUnitID, investUnitId.c_str());
    const int status = m_api->ReqQryInvestorPositionDetail(&request, ++m_requestId);
    return AsterError(status, "查询持仓明细请求提交失败");
}

AsterError AsterTdApi::queryCombinedPositionDetails(
    const std::string& combinationCode,
    const std::string& exchangeCode,
    const std::string& investUnitId)
{
    CThostFtdcQryInvestorPositionCombineDetailField request{};
    strcpy_s(request.BrokerID, m_config.brokerId().c_str());
    strcpy_s(request.InvestorID, m_config.investorId().c_str());
    strcpy_s(request.CombInstrumentID, combinationCode.c_str());
    strcpy_s(request.ExchangeID, exchangeCode.c_str());
    strcpy_s(request.InvestUnitID, investUnitId.c_str());
    const int status = m_api->ReqQryInvestorPositionCombineDetail(&request, ++m_requestId);
    return AsterError(status, "查询组合持仓明细请求提交失败");
}

AsterError AsterTdApi::queryInvestUnits(
    const std::string& investUnitId)
{
    CThostFtdcQryInvestUnitField request{};
    strcpy_s(request.BrokerID, m_config.brokerId().c_str());
    strcpy_s(request.InvestorID, m_config.investorId().c_str());
    strcpy_s(request.InvestUnitID, investUnitId.c_str());
    const int status = m_api->ReqQryInvestUnit(&request, ++m_requestId);
    return AsterError(status, "查询投资单元请求提交失败");
}

AsterError AsterTdApi::queryTradingCodes(
    const std::string& exchangeCode,
    const std::string& clientId,
    AsterTdApi::ClientIdType clientType,
    const std::string& investUnitId)
{
    CThostFtdcQryTradingCodeField request{};
    strcpy_s(request.BrokerID, m_config.brokerId().c_str());
    strcpy_s(request.InvestorID, m_config.investorId().c_str());
    strcpy_s(request.ExchangeID, exchangeCode.c_str());
    strcpy_s(request.ClientID, clientId.c_str());
    switch (clientType)
    {
    case AsterTdApi::ClientIdType::Unknown:
        request.ClientIDType = '\0';
        break;
    case AsterTdApi::ClientIdType::Speculation:
        request.ClientIDType = THOST_FTDC_CIDT_Speculation;
        break;
    case AsterTdApi::ClientIdType::Arbitrage:
        request.ClientIDType = THOST_FTDC_CIDT_Arbitrage;
        break;
    case AsterTdApi::ClientIdType::Hedge:
        request.ClientIDType = THOST_FTDC_CIDT_Hedge;
        break;
    case AsterTdApi::ClientIdType::MarketMaker:
        request.ClientIDType = THOST_FTDC_CIDT_MarketMaker;
        break;
    }
    strcpy_s(request.InvestUnitID, investUnitId.c_str());
    const int status = m_api->ReqQryTradingCode(&request, ++m_requestId);
    return AsterError(status, "查询交易编码请求提交失败");
}

AsterError AsterTdApi::insertOrder(const AsterOrderRequest& request)
{
    CThostFtdcInputOrderField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.UserID, m_config.userId().c_str());
    strcpy_s(input.InstrumentID, request.nativeInstrumentCode().c_str());
    strcpy_s(input.ExchangeID, request.exchangeCode().c_str());
    strcpy_s(input.InvestUnitID, request.investUnitId().c_str());
    strcpy_s(input.OrderRef, request.orderRef().c_str());
    strcpy_s(input.OrderMemo, request.memo().c_str());
    strcpy_s(input.MacAddress, request.macAddress().c_str());
    strcpy_s(input.IPAddress, request.ipAddress().c_str());
    input.SessionReqSeq = request.sessionRequestSequence();
    input.LimitPrice = std::isnan(request.limitPrice()) ? 0.0 : request.limitPrice();
    strcpy_s(input.AccountID, request.accountId().c_str());
    strcpy_s(input.CurrencyID, request.currency().c_str());
    strcpy_s(input.ClientID, request.clientId().c_str());
    strcpy_s(input.BusinessUnit, request.businessUnit().c_str());
    strcpy_s(input.GTDDate, request.gtdDate().toString("yyyyMMdd").c_str());
    input.VolumeTotalOriginal = request.originalVolume();
    input.MinVolume = request.minVolume();
    input.StopPrice = std::isnan(request.stopPrice()) ? 0.0 : request.stopPrice();
    input.IsAutoSuspend = request.isAutoSuspend();
    input.UserForceClose = request.isUserForceClose();
    input.IsSwapOrder = request.isSwapOrder();
    switch (request.direction())
    {
    case Aster::Direction::Unknown: break;
    case Aster::Direction::Buy: input.Direction = THOST_FTDC_D_Buy; break;
    case Aster::Direction::Sell: input.Direction = THOST_FTDC_D_Sell; break;
    }
    switch (request.offsetFlag())
    {
    case Aster::OffsetFlag::Unknown: break;
    case Aster::OffsetFlag::Open: input.CombOffsetFlag[0] = THOST_FTDC_OF_Open; break;
    case Aster::OffsetFlag::Close: input.CombOffsetFlag[0] = THOST_FTDC_OF_Close; break;
    case Aster::OffsetFlag::ForceClose: input.CombOffsetFlag[0] = THOST_FTDC_OF_ForceClose; break;
    case Aster::OffsetFlag::CloseToday: input.CombOffsetFlag[0] = THOST_FTDC_OF_CloseToday; break;
    case Aster::OffsetFlag::CloseYesterday: input.CombOffsetFlag[0] = THOST_FTDC_OF_CloseYesterday; break;
    case Aster::OffsetFlag::ForceOff: input.CombOffsetFlag[0] = THOST_FTDC_OF_ForceOff; break;
    case Aster::OffsetFlag::LocalForceClose: input.CombOffsetFlag[0] = THOST_FTDC_OF_LocalForceClose; break;
    }
    switch (request.hedgeFlag())
    {
    case Aster::HedgeFlag::Unknown: break;
    case Aster::HedgeFlag::Speculation: input.CombHedgeFlag[0] = THOST_FTDC_HF_Speculation; break;
    case Aster::HedgeFlag::Arbitrage: input.CombHedgeFlag[0] = THOST_FTDC_HF_Arbitrage; break;
    case Aster::HedgeFlag::Hedge: input.CombHedgeFlag[0] = THOST_FTDC_HF_Hedge; break;
    case Aster::HedgeFlag::MarketMaker: input.CombHedgeFlag[0] = THOST_FTDC_HF_MarketMaker; break;
    case Aster::HedgeFlag::SpecHedge: input.CombHedgeFlag[0] = THOST_FTDC_HF_SpecHedge; break;
    case Aster::HedgeFlag::HedgeSpec: input.CombHedgeFlag[0] = THOST_FTDC_HF_HedgeSpec; break;
    }
    switch (request.priceType())
    {
    case Aster::OrderPriceType::Unknown: break;
    case Aster::OrderPriceType::AnyPrice: input.OrderPriceType = THOST_FTDC_OPT_AnyPrice; break;
    case Aster::OrderPriceType::LimitPrice: input.OrderPriceType = THOST_FTDC_OPT_LimitPrice; break;
    case Aster::OrderPriceType::BestPrice: input.OrderPriceType = THOST_FTDC_OPT_BestPrice; break;
    case Aster::OrderPriceType::LastPrice: input.OrderPriceType = THOST_FTDC_OPT_LastPrice; break;
    case Aster::OrderPriceType::LastPricePlusOneTick: input.OrderPriceType = THOST_FTDC_OPT_LastPricePlusOneTicks; break;
    case Aster::OrderPriceType::LastPricePlusTwoTicks: input.OrderPriceType = THOST_FTDC_OPT_LastPricePlusTwoTicks; break;
    case Aster::OrderPriceType::LastPricePlusThreeTicks: input.OrderPriceType = THOST_FTDC_OPT_LastPricePlusThreeTicks; break;
    case Aster::OrderPriceType::AskPrice1: input.OrderPriceType = THOST_FTDC_OPT_AskPrice1; break;
    case Aster::OrderPriceType::AskPrice1PlusOneTick: input.OrderPriceType = THOST_FTDC_OPT_AskPrice1PlusOneTicks; break;
    case Aster::OrderPriceType::AskPrice1PlusTwoTicks: input.OrderPriceType = THOST_FTDC_OPT_AskPrice1PlusTwoTicks; break;
    case Aster::OrderPriceType::AskPrice1PlusThreeTicks: input.OrderPriceType = THOST_FTDC_OPT_AskPrice1PlusThreeTicks; break;
    case Aster::OrderPriceType::BidPrice1: input.OrderPriceType = THOST_FTDC_OPT_BidPrice1; break;
    case Aster::OrderPriceType::BidPrice1PlusOneTick: input.OrderPriceType = THOST_FTDC_OPT_BidPrice1PlusOneTicks; break;
    case Aster::OrderPriceType::BidPrice1PlusTwoTicks: input.OrderPriceType = THOST_FTDC_OPT_BidPrice1PlusTwoTicks; break;
    case Aster::OrderPriceType::BidPrice1PlusThreeTicks: input.OrderPriceType = THOST_FTDC_OPT_BidPrice1PlusThreeTicks; break;
    case Aster::OrderPriceType::FiveLevelPrice: input.OrderPriceType = THOST_FTDC_OPT_FiveLevelPrice; break;
    }
    switch (request.timeCondition())
    {
    case Aster::TimeCondition::Unknown: break;
    case Aster::TimeCondition::IOC: input.TimeCondition = THOST_FTDC_TC_IOC; break;
    case Aster::TimeCondition::GFS: input.TimeCondition = THOST_FTDC_TC_GFS; break;
    case Aster::TimeCondition::GFD: input.TimeCondition = THOST_FTDC_TC_GFD; break;
    case Aster::TimeCondition::GTD: input.TimeCondition = THOST_FTDC_TC_GTD; break;
    case Aster::TimeCondition::GTC: input.TimeCondition = THOST_FTDC_TC_GTC; break;
    case Aster::TimeCondition::GFA: input.TimeCondition = THOST_FTDC_TC_GFA; break;
    }
    switch (request.volumeCondition())
    {
    case Aster::VolumeCondition::Unknown: break;
    case Aster::VolumeCondition::Any: input.VolumeCondition = THOST_FTDC_VC_AV; break;
    case Aster::VolumeCondition::Minimum: input.VolumeCondition = THOST_FTDC_VC_MV; break;
    case Aster::VolumeCondition::All: input.VolumeCondition = THOST_FTDC_VC_CV; break;
    }
    switch (request.contingentCondition())
    {
    case Aster::ContingentCondition::Unknown: break;
    case Aster::ContingentCondition::Immediately: input.ContingentCondition = THOST_FTDC_CC_Immediately; break;
    case Aster::ContingentCondition::Touch: input.ContingentCondition = THOST_FTDC_CC_Touch; break;
    case Aster::ContingentCondition::TouchProfit: input.ContingentCondition = THOST_FTDC_CC_TouchProfit; break;
    case Aster::ContingentCondition::ParkedOrder: input.ContingentCondition = THOST_FTDC_CC_ParkedOrder; break;
    case Aster::ContingentCondition::LastPriceGreaterThanStopPrice: input.ContingentCondition = THOST_FTDC_CC_LastPriceGreaterThanStopPrice; break;
    case Aster::ContingentCondition::LastPriceGreaterEqualStopPrice: input.ContingentCondition = THOST_FTDC_CC_LastPriceGreaterEqualStopPrice; break;
    case Aster::ContingentCondition::LastPriceLesserThanStopPrice: input.ContingentCondition = THOST_FTDC_CC_LastPriceLesserThanStopPrice; break;
    case Aster::ContingentCondition::LastPriceLesserEqualStopPrice: input.ContingentCondition = THOST_FTDC_CC_LastPriceLesserEqualStopPrice; break;
    case Aster::ContingentCondition::AskPriceGreaterThanStopPrice: input.ContingentCondition = THOST_FTDC_CC_AskPriceGreaterThanStopPrice; break;
    case Aster::ContingentCondition::AskPriceGreaterEqualStopPrice: input.ContingentCondition = THOST_FTDC_CC_AskPriceGreaterEqualStopPrice; break;
    case Aster::ContingentCondition::AskPriceLesserThanStopPrice: input.ContingentCondition = THOST_FTDC_CC_AskPriceLesserThanStopPrice; break;
    case Aster::ContingentCondition::AskPriceLesserEqualStopPrice: input.ContingentCondition = THOST_FTDC_CC_AskPriceLesserEqualStopPrice; break;
    case Aster::ContingentCondition::BidPriceGreaterThanStopPrice: input.ContingentCondition = THOST_FTDC_CC_BidPriceGreaterThanStopPrice; break;
    case Aster::ContingentCondition::BidPriceGreaterEqualStopPrice: input.ContingentCondition = THOST_FTDC_CC_BidPriceGreaterEqualStopPrice; break;
    case Aster::ContingentCondition::BidPriceLesserThanStopPrice: input.ContingentCondition = THOST_FTDC_CC_BidPriceLesserThanStopPrice; break;
    case Aster::ContingentCondition::BidPriceLesserEqualStopPrice: input.ContingentCondition = THOST_FTDC_CC_BidPriceLesserEqualStopPrice; break;
    }
    switch (request.forceCloseReason())
    {
    case Aster::ForceCloseReason::Unknown: break;
    case Aster::ForceCloseReason::NotForceClose: input.ForceCloseReason = THOST_FTDC_FCC_NotForceClose; break;
    case Aster::ForceCloseReason::LackDeposit: input.ForceCloseReason = THOST_FTDC_FCC_LackDeposit; break;
    case Aster::ForceCloseReason::ClientOverPositionLimit: input.ForceCloseReason = THOST_FTDC_FCC_ClientOverPositionLimit; break;
    case Aster::ForceCloseReason::MemberOverPositionLimit: input.ForceCloseReason = THOST_FTDC_FCC_MemberOverPositionLimit; break;
    case Aster::ForceCloseReason::NotMultiple: input.ForceCloseReason = THOST_FTDC_FCC_NotMultiple; break;
    case Aster::ForceCloseReason::Violation: input.ForceCloseReason = THOST_FTDC_FCC_Violation; break;
    case Aster::ForceCloseReason::Other: input.ForceCloseReason = THOST_FTDC_FCC_Other; break;
    case Aster::ForceCloseReason::PersonDelivery: input.ForceCloseReason = THOST_FTDC_FCC_PersonDeliv; break;
    case Aster::ForceCloseReason::NotVerifyCapital: input.ForceCloseReason = THOST_FTDC_FCC_Notverifycapital; break;
    case Aster::ForceCloseReason::LocalLackDeposit: input.ForceCloseReason = THOST_FTDC_FCC_LocalLackDeposit; break;
    case Aster::ForceCloseReason::LocalViolationNoCheck: input.ForceCloseReason = THOST_FTDC_FCC_LocalViolationNocheck; break;
    case Aster::ForceCloseReason::LocalViolation: input.ForceCloseReason = THOST_FTDC_FCC_LocalViolation; break;
    }
    input.RequestID = ++m_requestId;
    const int status = m_api->ReqOrderInsert(&input, input.RequestID);
    return AsterError(status, "报单请求提交失败");
}

AsterError AsterTdApi::orderAction(const AsterOrderAction& action)
{
    CThostFtdcInputOrderActionField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.UserID, m_config.userId().c_str());
    strcpy_s(input.InstrumentID, action.nativeInstrumentCode().c_str());
    strcpy_s(input.ExchangeID, action.exchangeCode().c_str());
    strcpy_s(input.InvestUnitID, action.investUnitId().c_str());
    strcpy_s(input.OrderRef, action.orderRef().c_str());
    strcpy_s(input.OrderMemo, action.memo().c_str());
    strcpy_s(input.MacAddress, action.macAddress().c_str());
    strcpy_s(input.IPAddress, action.ipAddress().c_str());
    input.SessionReqSeq = action.sessionRequestSequence();
    input.LimitPrice = std::isnan(action.limitPrice()) ? 0.0 : action.limitPrice();
    strcpy_s(input.OrderSysID, action.orderSysId().c_str());
    input.OrderActionRef = action.orderActionRef();
    input.FrontID = action.frontId();
    input.SessionID = action.sessionId();
    input.VolumeChange = action.volumeChange();
    switch (action.actionFlag())
    {
    case Aster::ActionFlag::Unknown: break;
    case Aster::ActionFlag::Delete: input.ActionFlag = THOST_FTDC_AF_Delete; break;
    case Aster::ActionFlag::Modify: input.ActionFlag = THOST_FTDC_AF_Modify; break;
    }
    input.RequestID = ++m_requestId;
    const int status = m_api->ReqOrderAction(&input, input.RequestID);
    return AsterError(status, "委托操作请求提交失败");
}

AsterError AsterTdApi::queryMaxOrderVolume(
    const std::string& instrumentCode,
    const std::string& exchangeCode,
    Aster::Direction direction,
    Aster::OffsetFlag offsetFlag,
    Aster::HedgeFlag hedgeFlag,
    const std::string& investUnitId)
{
    CThostFtdcQryMaxOrderVolumeField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.InvestUnitID, investUnitId.c_str());
    switch (direction)
    {
    case Aster::Direction::Unknown: break;
    case Aster::Direction::Buy: input.Direction = THOST_FTDC_D_Buy; break;
    case Aster::Direction::Sell: input.Direction = THOST_FTDC_D_Sell; break;
    }
    switch (offsetFlag)
    {
    case Aster::OffsetFlag::Unknown: break;
    case Aster::OffsetFlag::Open: input.OffsetFlag = THOST_FTDC_OF_Open; break;
    case Aster::OffsetFlag::Close: input.OffsetFlag = THOST_FTDC_OF_Close; break;
    case Aster::OffsetFlag::ForceClose: input.OffsetFlag = THOST_FTDC_OF_ForceClose; break;
    case Aster::OffsetFlag::CloseToday: input.OffsetFlag = THOST_FTDC_OF_CloseToday; break;
    case Aster::OffsetFlag::CloseYesterday: input.OffsetFlag = THOST_FTDC_OF_CloseYesterday; break;
    case Aster::OffsetFlag::ForceOff: input.OffsetFlag = THOST_FTDC_OF_ForceOff; break;
    case Aster::OffsetFlag::LocalForceClose: input.OffsetFlag = THOST_FTDC_OF_LocalForceClose; break;
    }
    switch (hedgeFlag)
    {
    case Aster::HedgeFlag::Unknown: break;
    case Aster::HedgeFlag::Speculation: input.HedgeFlag = THOST_FTDC_HF_Speculation; break;
    case Aster::HedgeFlag::Arbitrage: input.HedgeFlag = THOST_FTDC_HF_Arbitrage; break;
    case Aster::HedgeFlag::Hedge: input.HedgeFlag = THOST_FTDC_HF_Hedge; break;
    case Aster::HedgeFlag::MarketMaker: input.HedgeFlag = THOST_FTDC_HF_MarketMaker; break;
    case Aster::HedgeFlag::SpecHedge: input.HedgeFlag = THOST_FTDC_HF_SpecHedge; break;
    case Aster::HedgeFlag::HedgeSpec: input.HedgeFlag = THOST_FTDC_HF_HedgeSpec; break;
    }
    const int status = m_api->ReqQryMaxOrderVolume(&input, ++m_requestId);
    return AsterError(status, "查询最大报单数量请求提交失败");
}

AsterError AsterTdApi::queryOrders(
    const std::string& instrumentCode,
    const std::string& exchangeCode,
    const std::string& orderSysId,
    const AsterTime& startTime,
    const AsterTime& endTime,
    const std::string& investUnitId)
{
    CThostFtdcQryOrderField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.OrderSysID, orderSysId.c_str());
    strcpy_s(input.InsertTimeStart, startTime.toString().c_str());
    strcpy_s(input.InsertTimeEnd, endTime.toString().c_str());
    strcpy_s(input.InvestUnitID, investUnitId.c_str());
    const int status = m_api->ReqQryOrder(&input, ++m_requestId);
    return AsterError(status, "查询委托请求提交失败");
}

AsterError AsterTdApi::queryTrades(
    const std::string& instrumentCode,
    const std::string& exchangeCode,
    const std::string& tradeId,
    const AsterTime& startTime,
    const AsterTime& endTime,
    const std::string& investUnitId)
{
    CThostFtdcQryTradeField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.TradeID, tradeId.c_str());
    strcpy_s(input.TradeTimeStart, startTime.toString().c_str());
    strcpy_s(input.TradeTimeEnd, endTime.toString().c_str());
    strcpy_s(input.InvestUnitID, investUnitId.c_str());
    const int status = m_api->ReqQryTrade(&input, ++m_requestId);
    return AsterError(status, "查询成交请求提交失败");
}

AsterError AsterTdApi::queryMarginRates(
    const std::string& instrumentCode,
    const std::string& exchangeCode,
    Aster::HedgeFlag hedgeFlag,
    const std::string& investUnitId)
{
    CThostFtdcQryInstrumentMarginRateField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.InvestUnitID, investUnitId.c_str());
    switch (hedgeFlag)
    {
    case Aster::HedgeFlag::Unknown: break;
    case Aster::HedgeFlag::Speculation: input.HedgeFlag = THOST_FTDC_HF_Speculation; break;
    case Aster::HedgeFlag::Arbitrage: input.HedgeFlag = THOST_FTDC_HF_Arbitrage; break;
    case Aster::HedgeFlag::Hedge: input.HedgeFlag = THOST_FTDC_HF_Hedge; break;
    case Aster::HedgeFlag::MarketMaker: input.HedgeFlag = THOST_FTDC_HF_MarketMaker; break;
    case Aster::HedgeFlag::SpecHedge: input.HedgeFlag = THOST_FTDC_HF_SpecHedge; break;
    case Aster::HedgeFlag::HedgeSpec: input.HedgeFlag = THOST_FTDC_HF_HedgeSpec; break;
    }
    const int status = m_api->ReqQryInstrumentMarginRate(&input, ++m_requestId);
    return AsterError(status, "查询合约保证金率请求提交失败");
}

AsterError AsterTdApi::queryExchangeMarginRates(
    const std::string& instrumentCode,
    const std::string& exchangeCode,
    Aster::HedgeFlag hedgeFlag)
{
    CThostFtdcQryExchangeMarginRateField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    switch (hedgeFlag)
    {
    case Aster::HedgeFlag::Unknown: break;
    case Aster::HedgeFlag::Speculation: input.HedgeFlag = THOST_FTDC_HF_Speculation; break;
    case Aster::HedgeFlag::Arbitrage: input.HedgeFlag = THOST_FTDC_HF_Arbitrage; break;
    case Aster::HedgeFlag::Hedge: input.HedgeFlag = THOST_FTDC_HF_Hedge; break;
    case Aster::HedgeFlag::MarketMaker: input.HedgeFlag = THOST_FTDC_HF_MarketMaker; break;
    case Aster::HedgeFlag::SpecHedge: input.HedgeFlag = THOST_FTDC_HF_SpecHedge; break;
    case Aster::HedgeFlag::HedgeSpec: input.HedgeFlag = THOST_FTDC_HF_HedgeSpec; break;
    }
    const int status = m_api->ReqQryExchangeMarginRate(&input, ++m_requestId);
    return AsterError(status, "查询交易所保证金率请求提交失败");
}

AsterError AsterTdApi::queryExchangeMarginRateAdjustments(
    const std::string& instrumentCode,
    Aster::HedgeFlag hedgeFlag)
{
    CThostFtdcQryExchangeMarginRateAdjustField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    switch (hedgeFlag)
    {
    case Aster::HedgeFlag::Unknown: break;
    case Aster::HedgeFlag::Speculation: input.HedgeFlag = THOST_FTDC_HF_Speculation; break;
    case Aster::HedgeFlag::Arbitrage: input.HedgeFlag = THOST_FTDC_HF_Arbitrage; break;
    case Aster::HedgeFlag::Hedge: input.HedgeFlag = THOST_FTDC_HF_Hedge; break;
    case Aster::HedgeFlag::MarketMaker: input.HedgeFlag = THOST_FTDC_HF_MarketMaker; break;
    case Aster::HedgeFlag::SpecHedge: input.HedgeFlag = THOST_FTDC_HF_SpecHedge; break;
    case Aster::HedgeFlag::HedgeSpec: input.HedgeFlag = THOST_FTDC_HF_HedgeSpec; break;
    }
    const int status = m_api->ReqQryExchangeMarginRateAdjust(&input, ++m_requestId);
    return AsterError(status, "查询交易所调整保证金率请求提交失败");
}

AsterError AsterTdApi::queryCommissionRates(
    const std::string& instrumentCode,
    const std::string& exchangeCode,
    const std::string& investUnitId)
{
    CThostFtdcQryInstrumentCommissionRateField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.InvestUnitID, investUnitId.c_str());
    const int status = m_api->ReqQryInstrumentCommissionRate(&input, ++m_requestId);
    return AsterError(status, "查询合约手续费率请求提交失败");
}

AsterError AsterTdApi::queryOrderCommissionRates(
    const std::string& instrumentCode)
{
    CThostFtdcQryInstrumentOrderCommRateField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    const int status = m_api->ReqQryInstrumentOrderCommRate(&input, ++m_requestId);
    return AsterError(status, "查询报单手续费率请求提交失败");
}

AsterError AsterTdApi::queryOptionCommissionRates(
    const std::string& instrumentCode,
    const std::string& exchangeCode,
    const std::string& investUnitId)
{
    CThostFtdcQryOptionInstrCommRateField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.InvestUnitID, investUnitId.c_str());
    const int status = m_api->ReqQryOptionInstrCommRate(&input, ++m_requestId);
    return AsterError(status, "查询期权合约手续费率请求提交失败");
}

AsterError AsterTdApi::queryMarketMakerCommissionRates(
    const std::string& instrumentCode)
{
    CThostFtdcQryMMInstrumentCommissionRateField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    const int status = m_api->ReqQryMMInstrumentCommissionRate(&input, ++m_requestId);
    return AsterError(status, "查询做市商合约手续费率请求提交失败");
}

AsterError AsterTdApi::queryMarketMakerOptionCommissionRates(
    const std::string& instrumentCode)
{
    CThostFtdcQryMMOptionInstrCommRateField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    const int status = m_api->ReqQryMMOptionInstrCommRate(&input, ++m_requestId);
    return AsterError(status, "查询做市商期权合约手续费率请求提交失败");
}

AsterError AsterTdApi::registerUserSystemInfo(const AsterUserSystemInfo& info)
{
    CThostFtdcUserSystemInfoField input{};
    strcpy_s(input.BrokerID, info.brokerId().c_str());
    strcpy_s(input.UserID, info.userId().c_str());
    if (info.clientSystemInfo().size() > sizeof(input.ClientSystemInfo))
    {
        return AsterError(-1, "终端采集信息超过柜台字段容量");
    }
    input.ClientSystemInfoLen = static_cast<int>(info.clientSystemInfo().size());
    if (input.ClientSystemInfoLen > 0)
    {
        std::memcpy(input.ClientSystemInfo, info.clientSystemInfo().data(), info.clientSystemInfo().size());
    }
    input.ClientIPPort = info.clientPort();
    strcpy_s(input.ClientLoginTime, info.clientLoginTime().toString().c_str());
    strcpy_s(input.ClientAppID, info.clientAppId().c_str());
    strcpy_s(input.ClientPublicIP, info.clientPublicIp().c_str());
    strcpy_s(input.ClientLoginRemark, info.clientLoginRemark().c_str());
    const int status = m_api->RegisterUserSystemInfo(&input);
    return AsterError(status, "注册多连接模式的用户终端信息提交失败");
}

AsterError AsterTdApi::submitUserSystemInfo(const AsterUserSystemInfo& info)
{
    CThostFtdcUserSystemInfoField input{};
    strcpy_s(input.BrokerID, info.brokerId().c_str());
    strcpy_s(input.UserID, info.userId().c_str());
    if (info.clientSystemInfo().size() > sizeof(input.ClientSystemInfo))
    {
        return AsterError(-1, "终端采集信息超过柜台字段容量");
    }
    input.ClientSystemInfoLen = static_cast<int>(info.clientSystemInfo().size());
    if (input.ClientSystemInfoLen > 0)
    {
        std::memcpy(input.ClientSystemInfo, info.clientSystemInfo().data(), info.clientSystemInfo().size());
    }
    input.ClientIPPort = info.clientPort();
    strcpy_s(input.ClientLoginTime, info.clientLoginTime().toString().c_str());
    strcpy_s(input.ClientAppID, info.clientAppId().c_str());
    strcpy_s(input.ClientPublicIP, info.clientPublicIp().c_str());
    strcpy_s(input.ClientLoginRemark, info.clientLoginRemark().c_str());
    const int status = m_api->SubmitUserSystemInfo(&input);
    return AsterError(status, "上报操作员模式的用户终端信息提交失败");
}

AsterError AsterTdApi::insertParkedOrder(const AsterOrderRequest& request)
{
    CThostFtdcParkedOrderField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.UserID, m_config.userId().c_str());
    strcpy_s(input.InstrumentID, request.nativeInstrumentCode().c_str());
    strcpy_s(input.ExchangeID, request.exchangeCode().c_str());
    strcpy_s(input.InvestUnitID, request.investUnitId().c_str());
    strcpy_s(input.OrderRef, request.orderRef().c_str());
    strcpy_s(input.MacAddress, request.macAddress().c_str());
    strcpy_s(input.IPAddress, request.ipAddress().c_str());
    input.LimitPrice = std::isnan(request.limitPrice()) ? 0.0 : request.limitPrice();
    strcpy_s(input.AccountID, request.accountId().c_str());
    strcpy_s(input.CurrencyID, request.currency().c_str());
    strcpy_s(input.ClientID, request.clientId().c_str());
    strcpy_s(input.BusinessUnit, request.businessUnit().c_str());
    strcpy_s(input.GTDDate, request.gtdDate().toString("yyyyMMdd").c_str());
    input.VolumeTotalOriginal = request.originalVolume();
    input.MinVolume = request.minVolume();
    input.StopPrice = std::isnan(request.stopPrice()) ? 0.0 : request.stopPrice();
    input.IsAutoSuspend = request.isAutoSuspend();
    input.UserForceClose = request.isUserForceClose();
    input.IsSwapOrder = request.isSwapOrder();
    switch (request.direction())
    {
    case Aster::Direction::Unknown: break;
    case Aster::Direction::Buy: input.Direction = THOST_FTDC_D_Buy; break;
    case Aster::Direction::Sell: input.Direction = THOST_FTDC_D_Sell; break;
    }
    switch (request.offsetFlag())
    {
    case Aster::OffsetFlag::Unknown: break;
    case Aster::OffsetFlag::Open: input.CombOffsetFlag[0] = THOST_FTDC_OF_Open; break;
    case Aster::OffsetFlag::Close: input.CombOffsetFlag[0] = THOST_FTDC_OF_Close; break;
    case Aster::OffsetFlag::ForceClose: input.CombOffsetFlag[0] = THOST_FTDC_OF_ForceClose; break;
    case Aster::OffsetFlag::CloseToday: input.CombOffsetFlag[0] = THOST_FTDC_OF_CloseToday; break;
    case Aster::OffsetFlag::CloseYesterday: input.CombOffsetFlag[0] = THOST_FTDC_OF_CloseYesterday; break;
    case Aster::OffsetFlag::ForceOff: input.CombOffsetFlag[0] = THOST_FTDC_OF_ForceOff; break;
    case Aster::OffsetFlag::LocalForceClose: input.CombOffsetFlag[0] = THOST_FTDC_OF_LocalForceClose; break;
    }
    switch (request.hedgeFlag())
    {
    case Aster::HedgeFlag::Unknown: break;
    case Aster::HedgeFlag::Speculation: input.CombHedgeFlag[0] = THOST_FTDC_HF_Speculation; break;
    case Aster::HedgeFlag::Arbitrage: input.CombHedgeFlag[0] = THOST_FTDC_HF_Arbitrage; break;
    case Aster::HedgeFlag::Hedge: input.CombHedgeFlag[0] = THOST_FTDC_HF_Hedge; break;
    case Aster::HedgeFlag::MarketMaker: input.CombHedgeFlag[0] = THOST_FTDC_HF_MarketMaker; break;
    case Aster::HedgeFlag::SpecHedge: input.CombHedgeFlag[0] = THOST_FTDC_HF_SpecHedge; break;
    case Aster::HedgeFlag::HedgeSpec: input.CombHedgeFlag[0] = THOST_FTDC_HF_HedgeSpec; break;
    }
    switch (request.priceType())
    {
    case Aster::OrderPriceType::Unknown: break;
    case Aster::OrderPriceType::AnyPrice: input.OrderPriceType = THOST_FTDC_OPT_AnyPrice; break;
    case Aster::OrderPriceType::LimitPrice: input.OrderPriceType = THOST_FTDC_OPT_LimitPrice; break;
    case Aster::OrderPriceType::BestPrice: input.OrderPriceType = THOST_FTDC_OPT_BestPrice; break;
    case Aster::OrderPriceType::LastPrice: input.OrderPriceType = THOST_FTDC_OPT_LastPrice; break;
    case Aster::OrderPriceType::LastPricePlusOneTick: input.OrderPriceType = THOST_FTDC_OPT_LastPricePlusOneTicks; break;
    case Aster::OrderPriceType::LastPricePlusTwoTicks: input.OrderPriceType = THOST_FTDC_OPT_LastPricePlusTwoTicks; break;
    case Aster::OrderPriceType::LastPricePlusThreeTicks: input.OrderPriceType = THOST_FTDC_OPT_LastPricePlusThreeTicks; break;
    case Aster::OrderPriceType::AskPrice1: input.OrderPriceType = THOST_FTDC_OPT_AskPrice1; break;
    case Aster::OrderPriceType::AskPrice1PlusOneTick: input.OrderPriceType = THOST_FTDC_OPT_AskPrice1PlusOneTicks; break;
    case Aster::OrderPriceType::AskPrice1PlusTwoTicks: input.OrderPriceType = THOST_FTDC_OPT_AskPrice1PlusTwoTicks; break;
    case Aster::OrderPriceType::AskPrice1PlusThreeTicks: input.OrderPriceType = THOST_FTDC_OPT_AskPrice1PlusThreeTicks; break;
    case Aster::OrderPriceType::BidPrice1: input.OrderPriceType = THOST_FTDC_OPT_BidPrice1; break;
    case Aster::OrderPriceType::BidPrice1PlusOneTick: input.OrderPriceType = THOST_FTDC_OPT_BidPrice1PlusOneTicks; break;
    case Aster::OrderPriceType::BidPrice1PlusTwoTicks: input.OrderPriceType = THOST_FTDC_OPT_BidPrice1PlusTwoTicks; break;
    case Aster::OrderPriceType::BidPrice1PlusThreeTicks: input.OrderPriceType = THOST_FTDC_OPT_BidPrice1PlusThreeTicks; break;
    case Aster::OrderPriceType::FiveLevelPrice: input.OrderPriceType = THOST_FTDC_OPT_FiveLevelPrice; break;
    }
    switch (request.timeCondition())
    {
    case Aster::TimeCondition::Unknown: break;
    case Aster::TimeCondition::IOC: input.TimeCondition = THOST_FTDC_TC_IOC; break;
    case Aster::TimeCondition::GFS: input.TimeCondition = THOST_FTDC_TC_GFS; break;
    case Aster::TimeCondition::GFD: input.TimeCondition = THOST_FTDC_TC_GFD; break;
    case Aster::TimeCondition::GTD: input.TimeCondition = THOST_FTDC_TC_GTD; break;
    case Aster::TimeCondition::GTC: input.TimeCondition = THOST_FTDC_TC_GTC; break;
    case Aster::TimeCondition::GFA: input.TimeCondition = THOST_FTDC_TC_GFA; break;
    }
    switch (request.volumeCondition())
    {
    case Aster::VolumeCondition::Unknown: break;
    case Aster::VolumeCondition::Any: input.VolumeCondition = THOST_FTDC_VC_AV; break;
    case Aster::VolumeCondition::Minimum: input.VolumeCondition = THOST_FTDC_VC_MV; break;
    case Aster::VolumeCondition::All: input.VolumeCondition = THOST_FTDC_VC_CV; break;
    }
    switch (request.contingentCondition())
    {
    case Aster::ContingentCondition::Unknown: break;
    case Aster::ContingentCondition::Immediately: input.ContingentCondition = THOST_FTDC_CC_Immediately; break;
    case Aster::ContingentCondition::Touch: input.ContingentCondition = THOST_FTDC_CC_Touch; break;
    case Aster::ContingentCondition::TouchProfit: input.ContingentCondition = THOST_FTDC_CC_TouchProfit; break;
    case Aster::ContingentCondition::ParkedOrder: input.ContingentCondition = THOST_FTDC_CC_ParkedOrder; break;
    case Aster::ContingentCondition::LastPriceGreaterThanStopPrice: input.ContingentCondition = THOST_FTDC_CC_LastPriceGreaterThanStopPrice; break;
    case Aster::ContingentCondition::LastPriceGreaterEqualStopPrice: input.ContingentCondition = THOST_FTDC_CC_LastPriceGreaterEqualStopPrice; break;
    case Aster::ContingentCondition::LastPriceLesserThanStopPrice: input.ContingentCondition = THOST_FTDC_CC_LastPriceLesserThanStopPrice; break;
    case Aster::ContingentCondition::LastPriceLesserEqualStopPrice: input.ContingentCondition = THOST_FTDC_CC_LastPriceLesserEqualStopPrice; break;
    case Aster::ContingentCondition::AskPriceGreaterThanStopPrice: input.ContingentCondition = THOST_FTDC_CC_AskPriceGreaterThanStopPrice; break;
    case Aster::ContingentCondition::AskPriceGreaterEqualStopPrice: input.ContingentCondition = THOST_FTDC_CC_AskPriceGreaterEqualStopPrice; break;
    case Aster::ContingentCondition::AskPriceLesserThanStopPrice: input.ContingentCondition = THOST_FTDC_CC_AskPriceLesserThanStopPrice; break;
    case Aster::ContingentCondition::AskPriceLesserEqualStopPrice: input.ContingentCondition = THOST_FTDC_CC_AskPriceLesserEqualStopPrice; break;
    case Aster::ContingentCondition::BidPriceGreaterThanStopPrice: input.ContingentCondition = THOST_FTDC_CC_BidPriceGreaterThanStopPrice; break;
    case Aster::ContingentCondition::BidPriceGreaterEqualStopPrice: input.ContingentCondition = THOST_FTDC_CC_BidPriceGreaterEqualStopPrice; break;
    case Aster::ContingentCondition::BidPriceLesserThanStopPrice: input.ContingentCondition = THOST_FTDC_CC_BidPriceLesserThanStopPrice; break;
    case Aster::ContingentCondition::BidPriceLesserEqualStopPrice: input.ContingentCondition = THOST_FTDC_CC_BidPriceLesserEqualStopPrice; break;
    }
    switch (request.forceCloseReason())
    {
    case Aster::ForceCloseReason::Unknown: break;
    case Aster::ForceCloseReason::NotForceClose: input.ForceCloseReason = THOST_FTDC_FCC_NotForceClose; break;
    case Aster::ForceCloseReason::LackDeposit: input.ForceCloseReason = THOST_FTDC_FCC_LackDeposit; break;
    case Aster::ForceCloseReason::ClientOverPositionLimit: input.ForceCloseReason = THOST_FTDC_FCC_ClientOverPositionLimit; break;
    case Aster::ForceCloseReason::MemberOverPositionLimit: input.ForceCloseReason = THOST_FTDC_FCC_MemberOverPositionLimit; break;
    case Aster::ForceCloseReason::NotMultiple: input.ForceCloseReason = THOST_FTDC_FCC_NotMultiple; break;
    case Aster::ForceCloseReason::Violation: input.ForceCloseReason = THOST_FTDC_FCC_Violation; break;
    case Aster::ForceCloseReason::Other: input.ForceCloseReason = THOST_FTDC_FCC_Other; break;
    case Aster::ForceCloseReason::PersonDelivery: input.ForceCloseReason = THOST_FTDC_FCC_PersonDeliv; break;
    case Aster::ForceCloseReason::NotVerifyCapital: input.ForceCloseReason = THOST_FTDC_FCC_Notverifycapital; break;
    case Aster::ForceCloseReason::LocalLackDeposit: input.ForceCloseReason = THOST_FTDC_FCC_LocalLackDeposit; break;
    case Aster::ForceCloseReason::LocalViolationNoCheck: input.ForceCloseReason = THOST_FTDC_FCC_LocalViolationNocheck; break;
    case Aster::ForceCloseReason::LocalViolation: input.ForceCloseReason = THOST_FTDC_FCC_LocalViolation; break;
    }
    input.UserType = THOST_FTDC_UT_Investor;
    input.RequestID = ++m_requestId;
    const int status = m_api->ReqParkedOrderInsert(&input, input.RequestID);
    return AsterError(status, "预埋单录入提交失败");
}

AsterError AsterTdApi::insertParkedOrderAction(const AsterOrderAction& action)
{
    CThostFtdcParkedOrderActionField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.UserID, m_config.userId().c_str());
    strcpy_s(input.InstrumentID, action.nativeInstrumentCode().c_str());
    strcpy_s(input.ExchangeID, action.exchangeCode().c_str());
    strcpy_s(input.InvestUnitID, action.investUnitId().c_str());
    strcpy_s(input.OrderRef, action.orderRef().c_str());
    strcpy_s(input.MacAddress, action.macAddress().c_str());
    strcpy_s(input.IPAddress, action.ipAddress().c_str());
    input.LimitPrice = std::isnan(action.limitPrice()) ? 0.0 : action.limitPrice();
    strcpy_s(input.OrderSysID, action.orderSysId().c_str());
    input.OrderActionRef = action.orderActionRef();
    input.FrontID = action.frontId();
    input.SessionID = action.sessionId();
    input.VolumeChange = action.volumeChange();
    switch (action.actionFlag())
    {
    case Aster::ActionFlag::Unknown: break;
    case Aster::ActionFlag::Delete: input.ActionFlag = THOST_FTDC_AF_Delete; break;
    case Aster::ActionFlag::Modify: input.ActionFlag = THOST_FTDC_AF_Modify; break;
    }
    input.UserType = THOST_FTDC_UT_Investor;
    input.RequestID = ++m_requestId;
    const int status = m_api->ReqParkedOrderAction(&input, input.RequestID);
    return AsterError(status, "录入预埋撤单提交失败");
}

AsterError AsterTdApi::removeParkedOrder(
    const std::string& parkedOrderId,
    const std::string& investUnitId)
{
    CThostFtdcRemoveParkedOrderField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.ParkedOrderID, parkedOrderId.c_str());
    strcpy_s(input.InvestUnitID, investUnitId.c_str());
    const int status = m_api->ReqRemoveParkedOrder(&input, ++m_requestId);
    return AsterError(status, "删除预埋单提交失败");
}

AsterError AsterTdApi::removeParkedOrderAction(
    const std::string& parkedActionId,
    const std::string& investUnitId)
{
    CThostFtdcRemoveParkedOrderActionField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.ParkedOrderActionID, parkedActionId.c_str());
    strcpy_s(input.InvestUnitID, investUnitId.c_str());
    const int status = m_api->ReqRemoveParkedOrderAction(&input, ++m_requestId);
    return AsterError(status, "删除预埋撤单提交失败");
}

AsterError AsterTdApi::insertExecOrder(const AsterExecOrderRequest& request)
{
    CThostFtdcInputExecOrderField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.ExecOrderRef, request.execOrderRef().c_str());
    strcpy_s(input.UserID, m_config.userId().c_str());
    input.Volume = request.volume();
    strcpy_s(input.BusinessUnit, request.businessUnit().c_str());
    switch (request.offsetFlag())
    {
    case Aster::OffsetFlag::Unknown: break;
    case Aster::OffsetFlag::Open: input.OffsetFlag = THOST_FTDC_OF_Open; break;
    case Aster::OffsetFlag::Close: input.OffsetFlag = THOST_FTDC_OF_Close; break;
    case Aster::OffsetFlag::ForceClose: input.OffsetFlag = THOST_FTDC_OF_ForceClose; break;
    case Aster::OffsetFlag::CloseToday: input.OffsetFlag = THOST_FTDC_OF_CloseToday; break;
    case Aster::OffsetFlag::CloseYesterday: input.OffsetFlag = THOST_FTDC_OF_CloseYesterday; break;
    case Aster::OffsetFlag::ForceOff: input.OffsetFlag = THOST_FTDC_OF_ForceOff; break;
    case Aster::OffsetFlag::LocalForceClose: input.OffsetFlag = THOST_FTDC_OF_LocalForceClose; break;
    }
    switch (request.hedgeFlag())
    {
    case Aster::HedgeFlag::Unknown: break;
    case Aster::HedgeFlag::Speculation: input.HedgeFlag = THOST_FTDC_HF_Speculation; break;
    case Aster::HedgeFlag::Arbitrage: input.HedgeFlag = THOST_FTDC_HF_Arbitrage; break;
    case Aster::HedgeFlag::Hedge: input.HedgeFlag = THOST_FTDC_HF_Hedge; break;
    case Aster::HedgeFlag::MarketMaker: input.HedgeFlag = THOST_FTDC_HF_MarketMaker; break;
    case Aster::HedgeFlag::SpecHedge: input.HedgeFlag = THOST_FTDC_HF_SpecHedge; break;
    case Aster::HedgeFlag::HedgeSpec: input.HedgeFlag = THOST_FTDC_HF_HedgeSpec; break;
    }
    switch (request.actionType())
    {
    case AsterExecOrderRequest::Type::Unknown: break;
    case AsterExecOrderRequest::Type::Exercise: input.ActionType = THOST_FTDC_ACTP_Exec; break;
    case AsterExecOrderRequest::Type::Abandon: input.ActionType = THOST_FTDC_ACTP_Abandon; break;
    }
    switch (request.positionDirection())
    {
    case Aster::PositionDirection::Unknown: break;
    case Aster::PositionDirection::Net: input.PosiDirection = THOST_FTDC_PD_Net; break;
    case Aster::PositionDirection::Long: input.PosiDirection = THOST_FTDC_PD_Long; break;
    case Aster::PositionDirection::Short: input.PosiDirection = THOST_FTDC_PD_Short; break;
    }
    input.ReservePositionFlag = request.reservePosition() ? THOST_FTDC_EOPF_Reserve : THOST_FTDC_EOPF_UnReserve;
    switch (request.closeFlag())
    {
    case AsterExecOrderRequest::CloseFlag::Unknown: break;
    case AsterExecOrderRequest::CloseFlag::AutoClose: input.CloseFlag = THOST_FTDC_EOCF_AutoClose; break;
    case AsterExecOrderRequest::CloseFlag::NotToClose: input.CloseFlag = THOST_FTDC_EOCF_NotToClose; break;
    }
    strcpy_s(input.ExchangeID, request.exchangeCode().c_str());
    strcpy_s(input.InvestUnitID, request.investUnitId().c_str());
    strcpy_s(input.AccountID, request.accountId().c_str());
    strcpy_s(input.CurrencyID, request.currency().c_str());
    strcpy_s(input.ClientID, request.clientId().c_str());
    strcpy_s(input.MacAddress, request.macAddress().c_str());
    strcpy_s(input.InstrumentID, request.nativeInstrumentCode().c_str());
    strcpy_s(input.IPAddress, request.ipAddress().c_str());
    input.RequestID = ++m_requestId;
    const int status = m_api->ReqExecOrderInsert(&input, input.RequestID);
    return AsterError(status, "执行宣告录入提交失败");
}

AsterError AsterTdApi::cancelExecOrder(const AsterExecOrderAction& action)
{
    CThostFtdcInputExecOrderActionField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    input.ExecOrderActionRef = action.execOrderActionRef();
    strcpy_s(input.ExecOrderRef, action.execOrderRef().c_str());
    input.FrontID = action.frontId();
    input.SessionID = action.sessionId();
    strcpy_s(input.ExchangeID, action.exchangeCode().c_str());
    strcpy_s(input.ExecOrderSysID, action.execOrderSysId().c_str());
    switch (action.actionFlag())
    {
    case Aster::ActionFlag::Unknown: break;
    case Aster::ActionFlag::Delete: input.ActionFlag = THOST_FTDC_AF_Delete; break;
    case Aster::ActionFlag::Modify: input.ActionFlag = THOST_FTDC_AF_Modify; break;
    }
    strcpy_s(input.UserID, m_config.userId().c_str());
    strcpy_s(input.InvestUnitID, action.investUnitId().c_str());
    strcpy_s(input.MacAddress, action.macAddress().c_str());
    strcpy_s(input.InstrumentID, action.nativeInstrumentCode().c_str());
    strcpy_s(input.IPAddress, action.ipAddress().c_str());
    input.RequestID = ++m_requestId;
    const int status = m_api->ReqExecOrderAction(&input, input.RequestID);
    return AsterError(status, "撤销执行宣告提交失败");
}

AsterError AsterTdApi::insertForQuote(
    const std::string& exchangeCode,
    const std::string& instrumentCode,
    const std::string& forQuoteRef,
    const std::string& investUnitId)
{
    CThostFtdcInputForQuoteField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.ForQuoteRef, forQuoteRef.c_str());
    strcpy_s(input.UserID, m_config.userId().c_str());
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.InvestUnitID, investUnitId.c_str());
    strcpy_s(input.MacAddress, m_config.macAddress().c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    strcpy_s(input.IPAddress, m_config.clientIpAddress().c_str());
    const int status = m_api->ReqForQuoteInsert(&input, ++m_requestId);
    return AsterError(status, "询价录入提交失败");
}

AsterError AsterTdApi::insertQuote(const AsterQuoteRequest& request)
{
    CThostFtdcInputQuoteField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.QuoteRef, request.quoteRef().c_str());
    strcpy_s(input.UserID, m_config.userId().c_str());
    input.AskPrice = request.askPrice();
    input.BidPrice = request.bidPrice();
    input.AskVolume = request.askVolume();
    input.BidVolume = request.bidVolume();
    strcpy_s(input.BusinessUnit, request.businessUnit().c_str());
    switch (request.askOffsetFlag())
    {
    case Aster::OffsetFlag::Unknown: break;
    case Aster::OffsetFlag::Open: input.AskOffsetFlag = THOST_FTDC_OF_Open; break;
    case Aster::OffsetFlag::Close: input.AskOffsetFlag = THOST_FTDC_OF_Close; break;
    case Aster::OffsetFlag::ForceClose: input.AskOffsetFlag = THOST_FTDC_OF_ForceClose; break;
    case Aster::OffsetFlag::CloseToday: input.AskOffsetFlag = THOST_FTDC_OF_CloseToday; break;
    case Aster::OffsetFlag::CloseYesterday: input.AskOffsetFlag = THOST_FTDC_OF_CloseYesterday; break;
    case Aster::OffsetFlag::ForceOff: input.AskOffsetFlag = THOST_FTDC_OF_ForceOff; break;
    case Aster::OffsetFlag::LocalForceClose: input.AskOffsetFlag = THOST_FTDC_OF_LocalForceClose; break;
    }
    switch (request.bidOffsetFlag())
    {
    case Aster::OffsetFlag::Unknown: break;
    case Aster::OffsetFlag::Open: input.BidOffsetFlag = THOST_FTDC_OF_Open; break;
    case Aster::OffsetFlag::Close: input.BidOffsetFlag = THOST_FTDC_OF_Close; break;
    case Aster::OffsetFlag::ForceClose: input.BidOffsetFlag = THOST_FTDC_OF_ForceClose; break;
    case Aster::OffsetFlag::CloseToday: input.BidOffsetFlag = THOST_FTDC_OF_CloseToday; break;
    case Aster::OffsetFlag::CloseYesterday: input.BidOffsetFlag = THOST_FTDC_OF_CloseYesterday; break;
    case Aster::OffsetFlag::ForceOff: input.BidOffsetFlag = THOST_FTDC_OF_ForceOff; break;
    case Aster::OffsetFlag::LocalForceClose: input.BidOffsetFlag = THOST_FTDC_OF_LocalForceClose; break;
    }
    switch (request.askHedgeFlag())
    {
    case Aster::HedgeFlag::Unknown: break;
    case Aster::HedgeFlag::Speculation: input.AskHedgeFlag = THOST_FTDC_HF_Speculation; break;
    case Aster::HedgeFlag::Arbitrage: input.AskHedgeFlag = THOST_FTDC_HF_Arbitrage; break;
    case Aster::HedgeFlag::Hedge: input.AskHedgeFlag = THOST_FTDC_HF_Hedge; break;
    case Aster::HedgeFlag::MarketMaker: input.AskHedgeFlag = THOST_FTDC_HF_MarketMaker; break;
    case Aster::HedgeFlag::SpecHedge: input.AskHedgeFlag = THOST_FTDC_HF_SpecHedge; break;
    case Aster::HedgeFlag::HedgeSpec: input.AskHedgeFlag = THOST_FTDC_HF_HedgeSpec; break;
    }
    switch (request.bidHedgeFlag())
    {
    case Aster::HedgeFlag::Unknown: break;
    case Aster::HedgeFlag::Speculation: input.BidHedgeFlag = THOST_FTDC_HF_Speculation; break;
    case Aster::HedgeFlag::Arbitrage: input.BidHedgeFlag = THOST_FTDC_HF_Arbitrage; break;
    case Aster::HedgeFlag::Hedge: input.BidHedgeFlag = THOST_FTDC_HF_Hedge; break;
    case Aster::HedgeFlag::MarketMaker: input.BidHedgeFlag = THOST_FTDC_HF_MarketMaker; break;
    case Aster::HedgeFlag::SpecHedge: input.BidHedgeFlag = THOST_FTDC_HF_SpecHedge; break;
    case Aster::HedgeFlag::HedgeSpec: input.BidHedgeFlag = THOST_FTDC_HF_HedgeSpec; break;
    }
    strcpy_s(input.AskOrderRef, request.askOrderRef().c_str());
    strcpy_s(input.BidOrderRef, request.bidOrderRef().c_str());
    strcpy_s(input.ForQuoteSysID, request.forQuoteSysId().c_str());
    strcpy_s(input.ExchangeID, request.exchangeCode().c_str());
    strcpy_s(input.InvestUnitID, request.investUnitId().c_str());
    strcpy_s(input.ClientID, request.clientId().c_str());
    strcpy_s(input.MacAddress, request.macAddress().c_str());
    strcpy_s(input.InstrumentID, request.nativeInstrumentCode().c_str());
    strcpy_s(input.IPAddress, request.ipAddress().c_str());
    strcpy_s(input.ReplaceSysID, request.replaceSysId().c_str());
    switch (request.timeCondition())
    {
    case Aster::TimeCondition::Unknown: break;
    case Aster::TimeCondition::IOC: input.TimeCondition = THOST_FTDC_TC_IOC; break;
    case Aster::TimeCondition::GFS: input.TimeCondition = THOST_FTDC_TC_GFS; break;
    case Aster::TimeCondition::GFD: input.TimeCondition = THOST_FTDC_TC_GFD; break;
    case Aster::TimeCondition::GTD: input.TimeCondition = THOST_FTDC_TC_GTD; break;
    case Aster::TimeCondition::GTC: input.TimeCondition = THOST_FTDC_TC_GTC; break;
    case Aster::TimeCondition::GFA: input.TimeCondition = THOST_FTDC_TC_GFA; break;
    }
    strcpy_s(input.OrderMemo, request.memo().c_str());
    input.RequestID = ++m_requestId;
    const int status = m_api->ReqQuoteInsert(&input, input.RequestID);
    return AsterError(status, "报价录入提交失败");
}

AsterError AsterTdApi::cancelQuote(const AsterQuoteAction& action)
{
    CThostFtdcInputQuoteActionField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    input.QuoteActionRef = action.quoteActionRef();
    strcpy_s(input.QuoteRef, action.quoteRef().c_str());
    input.FrontID = action.frontId();
    input.SessionID = action.sessionId();
    strcpy_s(input.ExchangeID, action.exchangeCode().c_str());
    strcpy_s(input.QuoteSysID, action.quoteSysId().c_str());
    switch (action.actionFlag())
    {
    case Aster::ActionFlag::Unknown: break;
    case Aster::ActionFlag::Delete: input.ActionFlag = THOST_FTDC_AF_Delete; break;
    case Aster::ActionFlag::Modify: input.ActionFlag = THOST_FTDC_AF_Modify; break;
    }
    strcpy_s(input.UserID, m_config.userId().c_str());
    strcpy_s(input.InvestUnitID, action.investUnitId().c_str());
    strcpy_s(input.ClientID, action.clientId().c_str());
    strcpy_s(input.MacAddress, action.macAddress().c_str());
    strcpy_s(input.InstrumentID, action.nativeInstrumentCode().c_str());
    strcpy_s(input.IPAddress, action.ipAddress().c_str());
    strcpy_s(input.OrderMemo, action.memo().c_str());
    input.RequestID = ++m_requestId;
    const int status = m_api->ReqQuoteAction(&input, input.RequestID);
    return AsterError(status, "撤销报价提交失败");
}

AsterError AsterTdApi::cancelOrders(const AsterBatchOrderAction& action)
{
    CThostFtdcInputBatchOrderActionField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    input.OrderActionRef = action.orderActionRef();
    input.FrontID = action.frontId();
    input.SessionID = action.sessionId();
    strcpy_s(input.ExchangeID, action.exchangeCode().c_str());
    strcpy_s(input.UserID, m_config.userId().c_str());
    strcpy_s(input.InvestUnitID, action.investUnitId().c_str());
    strcpy_s(input.MacAddress, action.macAddress().c_str());
    strcpy_s(input.IPAddress, action.ipAddress().c_str());
    input.RequestID = ++m_requestId;
    const int status = m_api->ReqBatchOrderAction(&input, input.RequestID);
    return AsterError(status, "批量撤单提交失败");
}

AsterError AsterTdApi::insertOptionSelfClose(const AsterOptionSelfCloseRequest& request)
{
    CThostFtdcInputOptionSelfCloseField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.OptionSelfCloseRef, request.optionSelfCloseRef().c_str());
    strcpy_s(input.UserID, m_config.userId().c_str());
    input.Volume = request.volume();
    strcpy_s(input.BusinessUnit, request.businessUnit().c_str());
    switch (request.hedgeFlag())
    {
    case Aster::HedgeFlag::Unknown: break;
    case Aster::HedgeFlag::Speculation: input.HedgeFlag = THOST_FTDC_HF_Speculation; break;
    case Aster::HedgeFlag::Arbitrage: input.HedgeFlag = THOST_FTDC_HF_Arbitrage; break;
    case Aster::HedgeFlag::Hedge: input.HedgeFlag = THOST_FTDC_HF_Hedge; break;
    case Aster::HedgeFlag::MarketMaker: input.HedgeFlag = THOST_FTDC_HF_MarketMaker; break;
    case Aster::HedgeFlag::SpecHedge: input.HedgeFlag = THOST_FTDC_HF_SpecHedge; break;
    case Aster::HedgeFlag::HedgeSpec: input.HedgeFlag = THOST_FTDC_HF_HedgeSpec; break;
    }
    switch (request.selfCloseFlag())
    {
    case AsterOptionSelfCloseRequest::CloseFlag::Unknown: break;
    case AsterOptionSelfCloseRequest::CloseFlag::CloseSelfOptionPosition: input.OptSelfCloseFlag = THOST_FTDC_OSCF_CloseSelfOptionPosition; break;
    case AsterOptionSelfCloseRequest::CloseFlag::ReserveOptionPosition: input.OptSelfCloseFlag = THOST_FTDC_OSCF_ReserveOptionPosition; break;
    case AsterOptionSelfCloseRequest::CloseFlag::SellCloseSelfFuturePosition: input.OptSelfCloseFlag = THOST_FTDC_OSCF_SellCloseSelfFuturePosition; break;
    case AsterOptionSelfCloseRequest::CloseFlag::ReserveFuturePosition: input.OptSelfCloseFlag = THOST_FTDC_OSCF_ReserveFuturePosition; break;
    }
    strcpy_s(input.ExchangeID, request.exchangeCode().c_str());
    strcpy_s(input.InvestUnitID, request.investUnitId().c_str());
    strcpy_s(input.AccountID, request.accountId().c_str());
    strcpy_s(input.CurrencyID, request.currency().c_str());
    strcpy_s(input.ClientID, request.clientId().c_str());
    strcpy_s(input.MacAddress, request.macAddress().c_str());
    strcpy_s(input.InstrumentID, request.nativeInstrumentCode().c_str());
    strcpy_s(input.IPAddress, request.ipAddress().c_str());
    input.RequestID = ++m_requestId;
    const int status = m_api->ReqOptionSelfCloseInsert(&input, input.RequestID);
    return AsterError(status, "期权自对冲录入提交失败");
}

AsterError AsterTdApi::cancelOptionSelfClose(const AsterOptionSelfCloseAction& action)
{
    CThostFtdcInputOptionSelfCloseActionField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    input.OptionSelfCloseActionRef = action.optionSelfCloseActionRef();
    strcpy_s(input.OptionSelfCloseRef, action.optionSelfCloseRef().c_str());
    input.FrontID = action.frontId();
    input.SessionID = action.sessionId();
    strcpy_s(input.ExchangeID, action.exchangeCode().c_str());
    strcpy_s(input.OptionSelfCloseSysID, action.optionSelfCloseSysId().c_str());
    switch (action.actionFlag())
    {
    case Aster::ActionFlag::Unknown: break;
    case Aster::ActionFlag::Delete: input.ActionFlag = THOST_FTDC_AF_Delete; break;
    case Aster::ActionFlag::Modify: input.ActionFlag = THOST_FTDC_AF_Modify; break;
    }
    strcpy_s(input.UserID, m_config.userId().c_str());
    strcpy_s(input.InvestUnitID, action.investUnitId().c_str());
    strcpy_s(input.MacAddress, action.macAddress().c_str());
    strcpy_s(input.InstrumentID, action.nativeInstrumentCode().c_str());
    strcpy_s(input.IPAddress, action.ipAddress().c_str());
    input.RequestID = ++m_requestId;
    const int status = m_api->ReqOptionSelfCloseAction(&input, input.RequestID);
    return AsterError(status, "撤销期权自对冲提交失败");
}

AsterError AsterTdApi::insertCombination(const AsterCombinationRequest& request)
{
    CThostFtdcInputCombActionField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.CombActionRef, request.combActionRef().c_str());
    strcpy_s(input.UserID, m_config.userId().c_str());
    switch (request.direction())
    {
    case Aster::Direction::Unknown: break;
    case Aster::Direction::Buy: input.Direction = THOST_FTDC_D_Buy; break;
    case Aster::Direction::Sell: input.Direction = THOST_FTDC_D_Sell; break;
    }
    input.Volume = request.volume();
    switch (request.combDirection())
    {
    case AsterCombinationRequest::Direction::Unknown: break;
    case AsterCombinationRequest::Direction::Combine: input.CombDirection = THOST_FTDC_CMDR_Comb; break;
    case AsterCombinationRequest::Direction::Uncombine: input.CombDirection = THOST_FTDC_CMDR_UnComb; break;
    case AsterCombinationRequest::Direction::DeleteCombination: input.CombDirection = THOST_FTDC_CMDR_DelComb; break;
    }
    switch (request.hedgeFlag())
    {
    case Aster::HedgeFlag::Unknown: break;
    case Aster::HedgeFlag::Speculation: input.HedgeFlag = THOST_FTDC_HF_Speculation; break;
    case Aster::HedgeFlag::Arbitrage: input.HedgeFlag = THOST_FTDC_HF_Arbitrage; break;
    case Aster::HedgeFlag::Hedge: input.HedgeFlag = THOST_FTDC_HF_Hedge; break;
    case Aster::HedgeFlag::MarketMaker: input.HedgeFlag = THOST_FTDC_HF_MarketMaker; break;
    case Aster::HedgeFlag::SpecHedge: input.HedgeFlag = THOST_FTDC_HF_SpecHedge; break;
    case Aster::HedgeFlag::HedgeSpec: input.HedgeFlag = THOST_FTDC_HF_HedgeSpec; break;
    }
    strcpy_s(input.ExchangeID, request.exchangeCode().c_str());
    strcpy_s(input.MacAddress, request.macAddress().c_str());
    strcpy_s(input.InvestUnitID, request.investUnitId().c_str());
    input.FrontID = request.frontId();
    input.SessionID = request.sessionId();
    strcpy_s(input.InstrumentID, request.nativeInstrumentCode().c_str());
    strcpy_s(input.IPAddress, request.ipAddress().c_str());
    const int status = m_api->ReqCombActionInsert(&input, ++m_requestId);
    return AsterError(status, "提交组合申请提交失败");
}

AsterError AsterTdApi::queryTraderOffers(
    const std::string& exchangeCode,
    const std::string& participantId,
    const std::string& traderId)
{
    CThostFtdcQryTraderOfferField input{};
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.ParticipantID, participantId.c_str());
    strcpy_s(input.TraderID, traderId.c_str());
    const int status = m_api->ReqQryTraderOffer(&input, ++m_requestId);
    return AsterError(status, "查询交易员报盘机提交失败");
}

AsterError AsterTdApi::queryTransferBanks(
    const std::string& bankId,
    const std::string& branchId)
{
    CThostFtdcQryTransferBankField input{};
    strcpy_s(input.BankID, bankId.c_str());
    strcpy_s(input.BankBrchID, branchId.c_str());
    const int status = m_api->ReqQryTransferBank(&input, ++m_requestId);
    return AsterError(status, "查询转账银行提交失败");
}

AsterError AsterTdApi::queryNotices()
{
    CThostFtdcQryNoticeField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    const int status = m_api->ReqQryNotice(&input, ++m_requestId);
    return AsterError(status, "查询客户通知提交失败");
}

AsterError AsterTdApi::queryCfmmcAccountKey()
{
    CThostFtdcQryCFMMCTradingAccountKeyField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    const int status = m_api->ReqQryCFMMCTradingAccountKey(&input, ++m_requestId);
    return AsterError(status, "查询保证金监管系统经纪公司资金账户密钥提交失败");
}

AsterError AsterTdApi::queryWarrantOffsets(
    const std::string& instrumentCode,
    const std::string& exchangeCode,
    const std::string& investUnitId)
{
    CThostFtdcQryEWarrantOffsetField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.InvestUnitID, investUnitId.c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    const int status = m_api->ReqQryEWarrantOffset(&input, ++m_requestId);
    return AsterError(status, "查询仓单折抵信息提交失败");
}

AsterError AsterTdApi::queryProductGroupMargins(
    const std::string& exchangeCode,
    const std::string& productGroupId,
    Aster::HedgeFlag hedgeFlag,
    const std::string& investUnitId)
{
    CThostFtdcQryInvestorProductGroupMarginField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    switch (hedgeFlag)
    {
    case Aster::HedgeFlag::Unknown: break;
    case Aster::HedgeFlag::Speculation: input.HedgeFlag = THOST_FTDC_HF_Speculation; break;
    case Aster::HedgeFlag::Arbitrage: input.HedgeFlag = THOST_FTDC_HF_Arbitrage; break;
    case Aster::HedgeFlag::Hedge: input.HedgeFlag = THOST_FTDC_HF_Hedge; break;
    case Aster::HedgeFlag::MarketMaker: input.HedgeFlag = THOST_FTDC_HF_MarketMaker; break;
    case Aster::HedgeFlag::SpecHedge: input.HedgeFlag = THOST_FTDC_HF_SpecHedge; break;
    case Aster::HedgeFlag::HedgeSpec: input.HedgeFlag = THOST_FTDC_HF_HedgeSpec; break;
    }
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.InvestUnitID, investUnitId.c_str());
    strcpy_s(input.ProductGroupID, productGroupId.c_str());
    const int status = m_api->ReqQryInvestorProductGroupMargin(&input, ++m_requestId);
    return AsterError(status, "查询投资者品种/跨品种保证金提交失败");
}

AsterError AsterTdApi::queryExchangeRates(
    const std::string& fromCurrency,
    const std::string& toCurrency)
{
    CThostFtdcQryExchangeRateField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.FromCurrencyID, fromCurrency.c_str());
    strcpy_s(input.ToCurrencyID, toCurrency.c_str());
    const int status = m_api->ReqQryExchangeRate(&input, ++m_requestId);
    return AsterError(status, "查询汇率提交失败");
}

AsterError AsterTdApi::queryAgentAccountMappings(
    const std::string& userId,
    const std::string& accountId,
    const std::string& currency)
{
    CThostFtdcQrySecAgentACIDMapField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.UserID, userId.c_str());
    strcpy_s(input.AccountID, accountId.c_str());
    strcpy_s(input.CurrencyID, currency.c_str());
    const int status = m_api->ReqQrySecAgentACIDMap(&input, ++m_requestId);
    return AsterError(status, "查询二级代理操作员银期权限提交失败");
}

AsterError AsterTdApi::queryProductExchangeRates(
    const std::string& exchangeCode,
    const std::string& productCode)
{
    CThostFtdcQryProductExchRateField input{};
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.ProductID, productCode.c_str());
    const int status = m_api->ReqQryProductExchRate(&input, ++m_requestId);
    return AsterError(status, "查询产品报价汇率提交失败");
}

AsterError AsterTdApi::queryProductGroups(
    const std::string& exchangeCode,
    const std::string& productCode)
{
    CThostFtdcQryProductGroupField input{};
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.ProductID, productCode.c_str());
    const int status = m_api->ReqQryProductGroup(&input, ++m_requestId);
    return AsterError(status, "查询产品组提交失败");
}

AsterError AsterTdApi::queryAgentAccounts(
    const std::string& accountId,
    const std::string& currency,
    Aster::BusinessType businessType)
{
    CThostFtdcQryTradingAccountField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.CurrencyID, currency.c_str());
    switch (businessType)
    {
    case Aster::BusinessType::Unknown: break;
    case Aster::BusinessType::Futures: input.BizType = THOST_FTDC_BZTP_Future; break;
    case Aster::BusinessType::Stock: input.BizType = THOST_FTDC_BZTP_Stock; break;
    }
    strcpy_s(input.AccountID, accountId.c_str());
    const int status = m_api->ReqQrySecAgentTradingAccount(&input, ++m_requestId);
    return AsterError(status, "查询二级代理商资金账户提交失败");
}

AsterError AsterTdApi::queryAgentCheckModes()
{
    CThostFtdcQrySecAgentCheckModeField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    const int status = m_api->ReqQrySecAgentCheckMode(&input, ++m_requestId);
    return AsterError(status, "查询二级代理商资金校验模式提交失败");
}

AsterError AsterTdApi::queryAgentTradeInfo(const std::string& agentId)
{
    CThostFtdcQrySecAgentTradeInfoField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.BrokerSecAgentID, agentId.c_str());
    const int status = m_api->ReqQrySecAgentTradeInfo(&input, ++m_requestId);
    return AsterError(status, "查询二级代理商信息提交失败");
}

AsterError AsterTdApi::queryOptionTradeCosts(const AsterOptionCostQuery& query)
{
    CThostFtdcQryOptionInstrTradeCostField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    switch (query.hedgeFlag())
    {
    case Aster::HedgeFlag::Unknown: break;
    case Aster::HedgeFlag::Speculation: input.HedgeFlag = THOST_FTDC_HF_Speculation; break;
    case Aster::HedgeFlag::Arbitrage: input.HedgeFlag = THOST_FTDC_HF_Arbitrage; break;
    case Aster::HedgeFlag::Hedge: input.HedgeFlag = THOST_FTDC_HF_Hedge; break;
    case Aster::HedgeFlag::MarketMaker: input.HedgeFlag = THOST_FTDC_HF_MarketMaker; break;
    case Aster::HedgeFlag::SpecHedge: input.HedgeFlag = THOST_FTDC_HF_SpecHedge; break;
    case Aster::HedgeFlag::HedgeSpec: input.HedgeFlag = THOST_FTDC_HF_HedgeSpec; break;
    }
    input.InputPrice = query.inputPrice();
    input.UnderlyingPrice = query.underlyingPrice();
    strcpy_s(input.ExchangeID, query.exchangeCode().c_str());
    strcpy_s(input.InvestUnitID, query.investUnitId().c_str());
    strcpy_s(input.InstrumentID, query.nativeInstrumentCode().c_str());
    const int status = m_api->ReqQryOptionInstrTradeCost(&input, ++m_requestId);
    return AsterError(status, "查询期权交易成本提交失败");
}

AsterError AsterTdApi::queryExecOrders(
    const std::string& instrumentCode,
    const std::string& exchangeCode,
    const std::string& execOrderSysId,
    const AsterTime& startTime,
    const AsterTime& endTime)
{
    CThostFtdcQryExecOrderField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.ExecOrderSysID, execOrderSysId.c_str());
    strcpy_s(input.InsertTimeStart, startTime.toString().c_str());
    strcpy_s(input.InsertTimeEnd, endTime.toString().c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    const int status = m_api->ReqQryExecOrder(&input, ++m_requestId);
    return AsterError(status, "查询执行宣告提交失败");
}

AsterError AsterTdApi::queryForQuotes(
    const std::string& instrumentCode,
    const std::string& exchangeCode,
    const std::string& investUnitId,
    const AsterTime& startTime,
    const AsterTime& endTime)
{
    CThostFtdcQryForQuoteField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.InsertTimeStart, startTime.toString().c_str());
    strcpy_s(input.InsertTimeEnd, endTime.toString().c_str());
    strcpy_s(input.InvestUnitID, investUnitId.c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    const int status = m_api->ReqQryForQuote(&input, ++m_requestId);
    return AsterError(status, "查询询价提交失败");
}

AsterError AsterTdApi::queryQuotes(
    const std::string& instrumentCode,
    const std::string& exchangeCode,
    const std::string& quoteSysId,
    const std::string& investUnitId,
    const AsterTime& startTime,
    const AsterTime& endTime)
{
    CThostFtdcQryQuoteField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.QuoteSysID, quoteSysId.c_str());
    strcpy_s(input.InsertTimeStart, startTime.toString().c_str());
    strcpy_s(input.InsertTimeEnd, endTime.toString().c_str());
    strcpy_s(input.InvestUnitID, investUnitId.c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    const int status = m_api->ReqQryQuote(&input, ++m_requestId);
    return AsterError(status, "查询报价提交失败");
}

AsterError AsterTdApi::queryOptionSelfCloses(
    const std::string& instrumentCode,
    const std::string& exchangeCode,
    const std::string& selfCloseSysId,
    const AsterTime& startTime,
    const AsterTime& endTime)
{
    CThostFtdcQryOptionSelfCloseField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.OptionSelfCloseSysID, selfCloseSysId.c_str());
    strcpy_s(input.InsertTimeStart, startTime.toString().c_str());
    strcpy_s(input.InsertTimeEnd, endTime.toString().c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    const int status = m_api->ReqQryOptionSelfClose(&input, ++m_requestId);
    return AsterError(status, "查询期权自对冲提交失败");
}

AsterError AsterTdApi::queryCombinationGuards(
    const std::string& instrumentCode,
    const std::string& exchangeCode)
{
    CThostFtdcQryCombInstrumentGuardField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    const int status = m_api->ReqQryCombInstrumentGuard(&input, ++m_requestId);
    return AsterError(status, "查询组合合约安全系数提交失败");
}

AsterError AsterTdApi::queryCombinations(
    const std::string& instrumentCode,
    const std::string& exchangeCode,
    const std::string& investUnitId)
{
    CThostFtdcQryCombActionField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.InvestUnitID, investUnitId.c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    const int status = m_api->ReqQryCombAction(&input, ++m_requestId);
    return AsterError(status, "查询申请组合提交失败");
}

AsterError AsterTdApi::queryTransferRecords(
    const std::string& accountId,
    const std::string& bankId,
    const std::string& currency)
{
    CThostFtdcQryTransferSerialField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.AccountID, accountId.c_str());
    strcpy_s(input.BankID, bankId.c_str());
    strcpy_s(input.CurrencyID, currency.c_str());
    const int status = m_api->ReqQryTransferSerial(&input, ++m_requestId);
    return AsterError(status, "查询转账流水提交失败");
}

AsterError AsterTdApi::queryBankRegistrations(
    const std::string& accountId,
    const std::string& bankId,
    const std::string& branchId,
    const std::string& currency)
{
    CThostFtdcQryAccountregisterField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.AccountID, accountId.c_str());
    strcpy_s(input.BankID, bankId.c_str());
    strcpy_s(input.BankBranchID, branchId.c_str());
    strcpy_s(input.CurrencyID, currency.c_str());
    const int status = m_api->ReqQryAccountregister(&input, ++m_requestId);
    return AsterError(status, "查询银期签约关系提交失败");
}

AsterError AsterTdApi::queryContractBanks(
    const std::string& bankId,
    const std::string& branchId)
{
    CThostFtdcQryContractBankField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.BankID, bankId.c_str());
    strcpy_s(input.BankBrchID, branchId.c_str());
    const int status = m_api->ReqQryContractBank(&input, ++m_requestId);
    return AsterError(status, "查询签约银行提交失败");
}

AsterError AsterTdApi::queryParkedOrders(
    const std::string& instrumentCode,
    const std::string& exchangeCode,
    const std::string& investUnitId)
{
    CThostFtdcQryParkedOrderField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.InvestUnitID, investUnitId.c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    const int status = m_api->ReqQryParkedOrder(&input, ++m_requestId);
    return AsterError(status, "查询预埋单提交失败");
}

AsterError AsterTdApi::queryParkedOrderActions(
    const std::string& instrumentCode,
    const std::string& exchangeCode,
    const std::string& investUnitId)
{
    CThostFtdcQryParkedOrderActionField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.InvestUnitID, investUnitId.c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    const int status = m_api->ReqQryParkedOrderAction(&input, ++m_requestId);
    return AsterError(status, "查询预埋撤单提交失败");
}

AsterError AsterTdApi::queryTradingNotices(const std::string& investUnitId)
{
    CThostFtdcQryTradingNoticeField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.InvestUnitID, investUnitId.c_str());
    const int status = m_api->ReqQryTradingNotice(&input, ++m_requestId);
    return AsterError(status, "查询交易通知提交失败");
}

AsterError AsterTdApi::queryBrokerTradingParams(
    const std::string& accountId,
    const std::string& currency)
{
    CThostFtdcQryBrokerTradingParamsField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.CurrencyID, currency.c_str());
    strcpy_s(input.AccountID, accountId.c_str());
    const int status = m_api->ReqQryBrokerTradingParams(&input, ++m_requestId);
    return AsterError(status, "查询经纪公司交易参数提交失败");
}

AsterError AsterTdApi::queryBrokerTradingAlgos(
    const std::string& instrumentCode,
    const std::string& exchangeCode)
{
    CThostFtdcQryBrokerTradingAlgosField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    const int status = m_api->ReqQryBrokerTradingAlgos(&input, ++m_requestId);
    return AsterError(status, "查询经纪公司交易算法提交失败");
}

AsterError AsterTdApi::queryCfmmcAccountToken(const std::string& investUnitId)
{
    CThostFtdcQueryCFMMCTradingAccountTokenField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.InvestUnitID, investUnitId.c_str());
    const int status = m_api->ReqQueryCFMMCTradingAccountToken(&input, ++m_requestId);
    return AsterError(status, "查询监控中心用户令牌提交失败");
}

AsterError AsterTdApi::transferBankToFuture(const AsterBankTransferRequest& request)
{
    CThostFtdcReqTransferField input{};
    strcpy_s(input.TradeCode, "202001");
    strcpy_s(input.BankID, request.bankId().c_str());
    strcpy_s(input.BankBranchID, request.bankBranchId().c_str());
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.BrokerBranchID, request.brokerBranchId().c_str());
    strcpy_s(input.TradeDate, request.tradeDate().toString("yyyyMMdd").c_str());
    strcpy_s(input.TradeTime, request.tradeTime().toString().c_str());
    strcpy_s(input.TradingDay, request.tradingDate().toString("yyyyMMdd").c_str());
    input.LastFragment = THOST_FTDC_LF_Yes;
    if (request.customerName().size() < sizeof(input.CustomerName))
    {
        strcpy_s(input.CustomerName, request.customerName().c_str());
    }
    strcpy_s(input.LongCustomerName, request.customerName().c_str());
    switch (request.idCardType())
    {
    case Aster::IdCardType::Unknown: break;
    case Aster::IdCardType::OrganizationCode: input.IdCardType = THOST_FTDC_ICT_EID; break;
    case Aster::IdCardType::IdCard: input.IdCardType = THOST_FTDC_ICT_IDCard; break;
    case Aster::IdCardType::OfficerIdCard: input.IdCardType = THOST_FTDC_ICT_OfficerIDCard; break;
    case Aster::IdCardType::PoliceIdCard: input.IdCardType = THOST_FTDC_ICT_PoliceIDCard; break;
    case Aster::IdCardType::SoldierIdCard: input.IdCardType = THOST_FTDC_ICT_SoldierIDCard; break;
    case Aster::IdCardType::HouseholdRegister: input.IdCardType = THOST_FTDC_ICT_HouseholdRegister; break;
    case Aster::IdCardType::Passport: input.IdCardType = THOST_FTDC_ICT_Passport; break;
    case Aster::IdCardType::TaiwanCompatriotIdCard: input.IdCardType = THOST_FTDC_ICT_TaiwanCompatriotIDCard; break;
    case Aster::IdCardType::HomeComingCard: input.IdCardType = THOST_FTDC_ICT_HomeComingCard; break;
    case Aster::IdCardType::LicenseNumber: input.IdCardType = THOST_FTDC_ICT_LicenseNo; break;
    case Aster::IdCardType::TaxNumber: input.IdCardType = THOST_FTDC_ICT_TaxNo; break;
    case Aster::IdCardType::HongKongMacaoTravelPermit: input.IdCardType = THOST_FTDC_ICT_HMMainlandTravelPermit; break;
    case Aster::IdCardType::TaiwanTravelPermit: input.IdCardType = THOST_FTDC_ICT_TwMainlandTravelPermit; break;
    case Aster::IdCardType::DrivingLicense: input.IdCardType = THOST_FTDC_ICT_DrivingLicense; break;
    case Aster::IdCardType::SocialId: input.IdCardType = THOST_FTDC_ICT_SocialID; break;
    case Aster::IdCardType::LocalId: input.IdCardType = THOST_FTDC_ICT_LocalID; break;
    case Aster::IdCardType::BusinessRegistration: input.IdCardType = THOST_FTDC_ICT_BusinessRegistration; break;
    case Aster::IdCardType::HongKongMacaoIdCard: input.IdCardType = THOST_FTDC_ICT_HKMCIDCard; break;
    case Aster::IdCardType::AccountPermit: input.IdCardType = THOST_FTDC_ICT_AccountsPermits; break;
    case Aster::IdCardType::ForeignPermanentResident: input.IdCardType = THOST_FTDC_ICT_FrgPrmtRdCard; break;
    case Aster::IdCardType::AssetManagementRegistration: input.IdCardType = THOST_FTDC_ICT_CptMngPrdLetter; break;
    case Aster::IdCardType::ResidencePermit: input.IdCardType = THOST_FTDC_ICT_HKMCTwResidencePermit; break;
    case Aster::IdCardType::UnifiedSocialCreditCode: input.IdCardType = THOST_FTDC_ICT_UniformSocialCreditCode; break;
    case Aster::IdCardType::CorporateCertificate: input.IdCardType = THOST_FTDC_ICT_CorporationCertNo; break;
    case Aster::IdCardType::Other: input.IdCardType = THOST_FTDC_ICT_OtherCard; break;
    }
    strcpy_s(input.IdentifiedCardNo, request.idCardNumber().c_str());
    switch (request.customerType())
    {
    case Aster::CustomerType::Unknown: break;
    case Aster::CustomerType::Person: input.CustType = THOST_FTDC_CUSTT_Person; break;
    case Aster::CustomerType::Institution: input.CustType = THOST_FTDC_CUSTT_Institution; break;
    }
    strcpy_s(input.BankAccount, request.bankAccount().c_str());
    strcpy_s(input.BankPassWord, request.bankPassword().c_str());
    strcpy_s(input.AccountID, request.accountId().c_str());
    strcpy_s(input.Password, request.accountPassword().c_str());
    strcpy_s(input.UserID, m_config.userId().c_str());
    input.VerifyCertNoFlag = request.verifyCertificate() ? THOST_FTDC_YNI_Yes : THOST_FTDC_YNI_No;
    strcpy_s(input.CurrencyID, request.currency().c_str());
    input.TradeAmount = request.tradeAmount();
    input.FutureFetchAmount = request.futureFetchAmount();
    switch (request.feePayFlag())
    {
    case AsterBankTransferRequest::FeePayFlag::Unknown: break;
    case AsterBankTransferRequest::FeePayFlag::Beneficiary: input.FeePayFlag = THOST_FTDC_FPF_BEN; break;
    case AsterBankTransferRequest::FeePayFlag::Our: input.FeePayFlag = THOST_FTDC_FPF_OUR; break;
    case AsterBankTransferRequest::FeePayFlag::Shared: input.FeePayFlag = THOST_FTDC_FPF_SHA; break;
    }
    input.CustFee = request.customerFee();
    input.BrokerFee = request.brokerFee();
    strcpy_s(input.Message, request.message().c_str());
    switch (request.bankAccountType())
    {
    case Aster::BankAccountType::Unknown: break;
    case Aster::BankAccountType::BankBook: input.BankAccType = THOST_FTDC_BAT_BankBook; break;
    case Aster::BankAccountType::SavingCard: input.BankAccType = THOST_FTDC_BAT_SavingCard; break;
    case Aster::BankAccountType::CreditCard: input.BankAccType = THOST_FTDC_BAT_CreditCard; break;
    }
    strcpy_s(input.DeviceID, request.deviceId().c_str());
    switch (request.bankSecuritiesAccountType())
    {
    case Aster::BankAccountType::Unknown: break;
    case Aster::BankAccountType::BankBook: input.BankSecuAccType = THOST_FTDC_BAT_BankBook; break;
    case Aster::BankAccountType::SavingCard: input.BankSecuAccType = THOST_FTDC_BAT_SavingCard; break;
    case Aster::BankAccountType::CreditCard: input.BankSecuAccType = THOST_FTDC_BAT_CreditCard; break;
    }
    strcpy_s(input.BrokerIDByBank, request.brokerIdByBank().c_str());
    strcpy_s(input.BankSecuAcc, request.bankSecuritiesAccount().c_str());
    switch (request.bankPasswordFlag())
    {
    case Aster::BankPasswordFlag::Unknown: break;
    case Aster::BankPasswordFlag::NoCheck: input.BankPwdFlag = THOST_FTDC_BPWDF_NoCheck; break;
    case Aster::BankPasswordFlag::PlainCheck: input.BankPwdFlag = THOST_FTDC_BPWDF_BlankCheck; break;
    case Aster::BankPasswordFlag::EncryptedCheck: input.BankPwdFlag = THOST_FTDC_BPWDF_EncryptCheck; break;
    }
    switch (request.accountPasswordFlag())
    {
    case Aster::BankPasswordFlag::Unknown: break;
    case Aster::BankPasswordFlag::NoCheck: input.SecuPwdFlag = THOST_FTDC_BPWDF_NoCheck; break;
    case Aster::BankPasswordFlag::PlainCheck: input.SecuPwdFlag = THOST_FTDC_BPWDF_BlankCheck; break;
    case Aster::BankPasswordFlag::EncryptedCheck: input.SecuPwdFlag = THOST_FTDC_BPWDF_EncryptCheck; break;
    }
    strcpy_s(input.OperNo, request.operatorCode().c_str());
    input.RequestID = ++m_requestId;
    const int status = m_api->ReqFromBankToFutureByFuture(&input, input.RequestID);
    return AsterError(status, "发起银行转期货提交失败");
}

AsterError AsterTdApi::transferFutureToBank(const AsterBankTransferRequest& request)
{
    CThostFtdcReqTransferField input{};
    strcpy_s(input.TradeCode, "202002");
    strcpy_s(input.BankID, request.bankId().c_str());
    strcpy_s(input.BankBranchID, request.bankBranchId().c_str());
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.BrokerBranchID, request.brokerBranchId().c_str());
    strcpy_s(input.TradeDate, request.tradeDate().toString("yyyyMMdd").c_str());
    strcpy_s(input.TradeTime, request.tradeTime().toString().c_str());
    strcpy_s(input.TradingDay, request.tradingDate().toString("yyyyMMdd").c_str());
    input.LastFragment = THOST_FTDC_LF_Yes;
    if (request.customerName().size() < sizeof(input.CustomerName))
    {
        strcpy_s(input.CustomerName, request.customerName().c_str());
    }
    strcpy_s(input.LongCustomerName, request.customerName().c_str());
    switch (request.idCardType())
    {
    case Aster::IdCardType::Unknown: break;
    case Aster::IdCardType::OrganizationCode: input.IdCardType = THOST_FTDC_ICT_EID; break;
    case Aster::IdCardType::IdCard: input.IdCardType = THOST_FTDC_ICT_IDCard; break;
    case Aster::IdCardType::OfficerIdCard: input.IdCardType = THOST_FTDC_ICT_OfficerIDCard; break;
    case Aster::IdCardType::PoliceIdCard: input.IdCardType = THOST_FTDC_ICT_PoliceIDCard; break;
    case Aster::IdCardType::SoldierIdCard: input.IdCardType = THOST_FTDC_ICT_SoldierIDCard; break;
    case Aster::IdCardType::HouseholdRegister: input.IdCardType = THOST_FTDC_ICT_HouseholdRegister; break;
    case Aster::IdCardType::Passport: input.IdCardType = THOST_FTDC_ICT_Passport; break;
    case Aster::IdCardType::TaiwanCompatriotIdCard: input.IdCardType = THOST_FTDC_ICT_TaiwanCompatriotIDCard; break;
    case Aster::IdCardType::HomeComingCard: input.IdCardType = THOST_FTDC_ICT_HomeComingCard; break;
    case Aster::IdCardType::LicenseNumber: input.IdCardType = THOST_FTDC_ICT_LicenseNo; break;
    case Aster::IdCardType::TaxNumber: input.IdCardType = THOST_FTDC_ICT_TaxNo; break;
    case Aster::IdCardType::HongKongMacaoTravelPermit: input.IdCardType = THOST_FTDC_ICT_HMMainlandTravelPermit; break;
    case Aster::IdCardType::TaiwanTravelPermit: input.IdCardType = THOST_FTDC_ICT_TwMainlandTravelPermit; break;
    case Aster::IdCardType::DrivingLicense: input.IdCardType = THOST_FTDC_ICT_DrivingLicense; break;
    case Aster::IdCardType::SocialId: input.IdCardType = THOST_FTDC_ICT_SocialID; break;
    case Aster::IdCardType::LocalId: input.IdCardType = THOST_FTDC_ICT_LocalID; break;
    case Aster::IdCardType::BusinessRegistration: input.IdCardType = THOST_FTDC_ICT_BusinessRegistration; break;
    case Aster::IdCardType::HongKongMacaoIdCard: input.IdCardType = THOST_FTDC_ICT_HKMCIDCard; break;
    case Aster::IdCardType::AccountPermit: input.IdCardType = THOST_FTDC_ICT_AccountsPermits; break;
    case Aster::IdCardType::ForeignPermanentResident: input.IdCardType = THOST_FTDC_ICT_FrgPrmtRdCard; break;
    case Aster::IdCardType::AssetManagementRegistration: input.IdCardType = THOST_FTDC_ICT_CptMngPrdLetter; break;
    case Aster::IdCardType::ResidencePermit: input.IdCardType = THOST_FTDC_ICT_HKMCTwResidencePermit; break;
    case Aster::IdCardType::UnifiedSocialCreditCode: input.IdCardType = THOST_FTDC_ICT_UniformSocialCreditCode; break;
    case Aster::IdCardType::CorporateCertificate: input.IdCardType = THOST_FTDC_ICT_CorporationCertNo; break;
    case Aster::IdCardType::Other: input.IdCardType = THOST_FTDC_ICT_OtherCard; break;
    }
    strcpy_s(input.IdentifiedCardNo, request.idCardNumber().c_str());
    switch (request.customerType())
    {
    case Aster::CustomerType::Unknown: break;
    case Aster::CustomerType::Person: input.CustType = THOST_FTDC_CUSTT_Person; break;
    case Aster::CustomerType::Institution: input.CustType = THOST_FTDC_CUSTT_Institution; break;
    }
    strcpy_s(input.BankAccount, request.bankAccount().c_str());
    strcpy_s(input.BankPassWord, request.bankPassword().c_str());
    strcpy_s(input.AccountID, request.accountId().c_str());
    strcpy_s(input.Password, request.accountPassword().c_str());
    strcpy_s(input.UserID, m_config.userId().c_str());
    input.VerifyCertNoFlag = request.verifyCertificate() ? THOST_FTDC_YNI_Yes : THOST_FTDC_YNI_No;
    strcpy_s(input.CurrencyID, request.currency().c_str());
    input.TradeAmount = request.tradeAmount();
    input.FutureFetchAmount = request.futureFetchAmount();
    switch (request.feePayFlag())
    {
    case AsterBankTransferRequest::FeePayFlag::Unknown: break;
    case AsterBankTransferRequest::FeePayFlag::Beneficiary: input.FeePayFlag = THOST_FTDC_FPF_BEN; break;
    case AsterBankTransferRequest::FeePayFlag::Our: input.FeePayFlag = THOST_FTDC_FPF_OUR; break;
    case AsterBankTransferRequest::FeePayFlag::Shared: input.FeePayFlag = THOST_FTDC_FPF_SHA; break;
    }
    input.CustFee = request.customerFee();
    input.BrokerFee = request.brokerFee();
    strcpy_s(input.Message, request.message().c_str());
    switch (request.bankAccountType())
    {
    case Aster::BankAccountType::Unknown: break;
    case Aster::BankAccountType::BankBook: input.BankAccType = THOST_FTDC_BAT_BankBook; break;
    case Aster::BankAccountType::SavingCard: input.BankAccType = THOST_FTDC_BAT_SavingCard; break;
    case Aster::BankAccountType::CreditCard: input.BankAccType = THOST_FTDC_BAT_CreditCard; break;
    }
    strcpy_s(input.DeviceID, request.deviceId().c_str());
    switch (request.bankSecuritiesAccountType())
    {
    case Aster::BankAccountType::Unknown: break;
    case Aster::BankAccountType::BankBook: input.BankSecuAccType = THOST_FTDC_BAT_BankBook; break;
    case Aster::BankAccountType::SavingCard: input.BankSecuAccType = THOST_FTDC_BAT_SavingCard; break;
    case Aster::BankAccountType::CreditCard: input.BankSecuAccType = THOST_FTDC_BAT_CreditCard; break;
    }
    strcpy_s(input.BrokerIDByBank, request.brokerIdByBank().c_str());
    strcpy_s(input.BankSecuAcc, request.bankSecuritiesAccount().c_str());
    switch (request.bankPasswordFlag())
    {
    case Aster::BankPasswordFlag::Unknown: break;
    case Aster::BankPasswordFlag::NoCheck: input.BankPwdFlag = THOST_FTDC_BPWDF_NoCheck; break;
    case Aster::BankPasswordFlag::PlainCheck: input.BankPwdFlag = THOST_FTDC_BPWDF_BlankCheck; break;
    case Aster::BankPasswordFlag::EncryptedCheck: input.BankPwdFlag = THOST_FTDC_BPWDF_EncryptCheck; break;
    }
    switch (request.accountPasswordFlag())
    {
    case Aster::BankPasswordFlag::Unknown: break;
    case Aster::BankPasswordFlag::NoCheck: input.SecuPwdFlag = THOST_FTDC_BPWDF_NoCheck; break;
    case Aster::BankPasswordFlag::PlainCheck: input.SecuPwdFlag = THOST_FTDC_BPWDF_BlankCheck; break;
    case Aster::BankPasswordFlag::EncryptedCheck: input.SecuPwdFlag = THOST_FTDC_BPWDF_EncryptCheck; break;
    }
    strcpy_s(input.OperNo, request.operatorCode().c_str());
    input.RequestID = ++m_requestId;
    const int status = m_api->ReqFromFutureToBankByFuture(&input, input.RequestID);
    return AsterError(status, "发起期货转银行提交失败");
}

AsterError AsterTdApi::queryBankBalance(const AsterBankBalanceRequest& request)
{
    CThostFtdcReqQueryAccountField input{};
    strcpy_s(input.TradeCode, "204002");
    strcpy_s(input.BankID, request.bankId().c_str());
    strcpy_s(input.BankBranchID, request.bankBranchId().c_str());
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.BrokerBranchID, request.brokerBranchId().c_str());
    strcpy_s(input.TradeDate, request.tradeDate().toString("yyyyMMdd").c_str());
    strcpy_s(input.TradeTime, request.tradeTime().toString().c_str());
    strcpy_s(input.TradingDay, request.tradingDate().toString("yyyyMMdd").c_str());
    input.LastFragment = THOST_FTDC_LF_Yes;
    if (request.customerName().size() < sizeof(input.CustomerName))
    {
        strcpy_s(input.CustomerName, request.customerName().c_str());
    }
    strcpy_s(input.LongCustomerName, request.customerName().c_str());
    switch (request.idCardType())
    {
    case Aster::IdCardType::Unknown: break;
    case Aster::IdCardType::OrganizationCode: input.IdCardType = THOST_FTDC_ICT_EID; break;
    case Aster::IdCardType::IdCard: input.IdCardType = THOST_FTDC_ICT_IDCard; break;
    case Aster::IdCardType::OfficerIdCard: input.IdCardType = THOST_FTDC_ICT_OfficerIDCard; break;
    case Aster::IdCardType::PoliceIdCard: input.IdCardType = THOST_FTDC_ICT_PoliceIDCard; break;
    case Aster::IdCardType::SoldierIdCard: input.IdCardType = THOST_FTDC_ICT_SoldierIDCard; break;
    case Aster::IdCardType::HouseholdRegister: input.IdCardType = THOST_FTDC_ICT_HouseholdRegister; break;
    case Aster::IdCardType::Passport: input.IdCardType = THOST_FTDC_ICT_Passport; break;
    case Aster::IdCardType::TaiwanCompatriotIdCard: input.IdCardType = THOST_FTDC_ICT_TaiwanCompatriotIDCard; break;
    case Aster::IdCardType::HomeComingCard: input.IdCardType = THOST_FTDC_ICT_HomeComingCard; break;
    case Aster::IdCardType::LicenseNumber: input.IdCardType = THOST_FTDC_ICT_LicenseNo; break;
    case Aster::IdCardType::TaxNumber: input.IdCardType = THOST_FTDC_ICT_TaxNo; break;
    case Aster::IdCardType::HongKongMacaoTravelPermit: input.IdCardType = THOST_FTDC_ICT_HMMainlandTravelPermit; break;
    case Aster::IdCardType::TaiwanTravelPermit: input.IdCardType = THOST_FTDC_ICT_TwMainlandTravelPermit; break;
    case Aster::IdCardType::DrivingLicense: input.IdCardType = THOST_FTDC_ICT_DrivingLicense; break;
    case Aster::IdCardType::SocialId: input.IdCardType = THOST_FTDC_ICT_SocialID; break;
    case Aster::IdCardType::LocalId: input.IdCardType = THOST_FTDC_ICT_LocalID; break;
    case Aster::IdCardType::BusinessRegistration: input.IdCardType = THOST_FTDC_ICT_BusinessRegistration; break;
    case Aster::IdCardType::HongKongMacaoIdCard: input.IdCardType = THOST_FTDC_ICT_HKMCIDCard; break;
    case Aster::IdCardType::AccountPermit: input.IdCardType = THOST_FTDC_ICT_AccountsPermits; break;
    case Aster::IdCardType::ForeignPermanentResident: input.IdCardType = THOST_FTDC_ICT_FrgPrmtRdCard; break;
    case Aster::IdCardType::AssetManagementRegistration: input.IdCardType = THOST_FTDC_ICT_CptMngPrdLetter; break;
    case Aster::IdCardType::ResidencePermit: input.IdCardType = THOST_FTDC_ICT_HKMCTwResidencePermit; break;
    case Aster::IdCardType::UnifiedSocialCreditCode: input.IdCardType = THOST_FTDC_ICT_UniformSocialCreditCode; break;
    case Aster::IdCardType::CorporateCertificate: input.IdCardType = THOST_FTDC_ICT_CorporationCertNo; break;
    case Aster::IdCardType::Other: input.IdCardType = THOST_FTDC_ICT_OtherCard; break;
    }
    strcpy_s(input.IdentifiedCardNo, request.idCardNumber().c_str());
    switch (request.customerType())
    {
    case Aster::CustomerType::Unknown: break;
    case Aster::CustomerType::Person: input.CustType = THOST_FTDC_CUSTT_Person; break;
    case Aster::CustomerType::Institution: input.CustType = THOST_FTDC_CUSTT_Institution; break;
    }
    strcpy_s(input.BankAccount, request.bankAccount().c_str());
    strcpy_s(input.BankPassWord, request.bankPassword().c_str());
    strcpy_s(input.AccountID, request.accountId().c_str());
    strcpy_s(input.Password, request.accountPassword().c_str());
    strcpy_s(input.UserID, m_config.userId().c_str());
    input.VerifyCertNoFlag = request.verifyCertificate() ? THOST_FTDC_YNI_Yes : THOST_FTDC_YNI_No;
    strcpy_s(input.CurrencyID, request.currency().c_str());
    switch (request.bankAccountType())
    {
    case Aster::BankAccountType::Unknown: break;
    case Aster::BankAccountType::BankBook: input.BankAccType = THOST_FTDC_BAT_BankBook; break;
    case Aster::BankAccountType::SavingCard: input.BankAccType = THOST_FTDC_BAT_SavingCard; break;
    case Aster::BankAccountType::CreditCard: input.BankAccType = THOST_FTDC_BAT_CreditCard; break;
    }
    strcpy_s(input.DeviceID, request.deviceId().c_str());
    switch (request.bankSecuritiesAccountType())
    {
    case Aster::BankAccountType::Unknown: break;
    case Aster::BankAccountType::BankBook: input.BankSecuAccType = THOST_FTDC_BAT_BankBook; break;
    case Aster::BankAccountType::SavingCard: input.BankSecuAccType = THOST_FTDC_BAT_SavingCard; break;
    case Aster::BankAccountType::CreditCard: input.BankSecuAccType = THOST_FTDC_BAT_CreditCard; break;
    }
    strcpy_s(input.BrokerIDByBank, request.brokerIdByBank().c_str());
    strcpy_s(input.BankSecuAcc, request.bankSecuritiesAccount().c_str());
    switch (request.bankPasswordFlag())
    {
    case Aster::BankPasswordFlag::Unknown: break;
    case Aster::BankPasswordFlag::NoCheck: input.BankPwdFlag = THOST_FTDC_BPWDF_NoCheck; break;
    case Aster::BankPasswordFlag::PlainCheck: input.BankPwdFlag = THOST_FTDC_BPWDF_BlankCheck; break;
    case Aster::BankPasswordFlag::EncryptedCheck: input.BankPwdFlag = THOST_FTDC_BPWDF_EncryptCheck; break;
    }
    switch (request.accountPasswordFlag())
    {
    case Aster::BankPasswordFlag::Unknown: break;
    case Aster::BankPasswordFlag::NoCheck: input.SecuPwdFlag = THOST_FTDC_BPWDF_NoCheck; break;
    case Aster::BankPasswordFlag::PlainCheck: input.SecuPwdFlag = THOST_FTDC_BPWDF_BlankCheck; break;
    case Aster::BankPasswordFlag::EncryptedCheck: input.SecuPwdFlag = THOST_FTDC_BPWDF_EncryptCheck; break;
    }
    strcpy_s(input.OperNo, request.operatorCode().c_str());
    input.RequestID = ++m_requestId;
    const int status = m_api->ReqQueryBankAccountMoneyByFuture(&input, input.RequestID);
    return AsterError(status, "查询银行余额提交失败");
}

AsterError AsterTdApi::queryCombinationDiscounts(
    const std::string& instrumentCode,
    const std::string& exchangeCode)
{
    CThostFtdcQryCombPromotionParamField input{};
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    const int status = m_api->ReqQryCombPromotionParam(&input, ++m_requestId);
    return AsterError(status, "查询组合优惠比例提交失败");
}

AsterError AsterTdApi::queryRiskSettlementPositions(const std::string& instrumentCode)
{
    CThostFtdcQryRiskSettleInvstPositionField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    const int status = m_api->ReqQryRiskSettleInvstPosition(&input, ++m_requestId);
    return AsterError(status, "投资者风险结算持仓查询提交失败");
}

AsterError AsterTdApi::queryRiskSettlementProductStatus(const std::string& productCode)
{
    CThostFtdcQryRiskSettleProductStatusField input{};
    strcpy_s(input.ProductID, productCode.c_str());
    const int status = m_api->ReqQryRiskSettleProductStatus(&input, ++m_requestId);
    return AsterError(status, "风险结算产品查询提交失败");
}

AsterError AsterTdApi::querySpbmFutureParameters(
    const std::string& instrumentCode,
    const std::string& exchangeCode,
    const std::string& productFamilyCode)
{
    CThostFtdcQrySPBMFutureParameterField input{};
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    strcpy_s(input.ProdFamilyCode, productFamilyCode.c_str());
    const int status = m_api->ReqQrySPBMFutureParameter(&input, ++m_requestId);
    return AsterError(status, "SPBM期货合约参数查询提交失败");
}

AsterError AsterTdApi::querySpbmOptionParameters(
    const std::string& instrumentCode,
    const std::string& exchangeCode,
    const std::string& productFamilyCode)
{
    CThostFtdcQrySPBMOptionParameterField input{};
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    strcpy_s(input.ProdFamilyCode, productFamilyCode.c_str());
    const int status = m_api->ReqQrySPBMOptionParameter(&input, ++m_requestId);
    return AsterError(status, "SPBM期权合约参数查询提交失败");
}

AsterError AsterTdApi::querySpbmIntraParameters(
    const std::string& exchangeCode,
    const std::string& productFamilyCode)
{
    CThostFtdcQrySPBMIntraParameterField input{};
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.ProdFamilyCode, productFamilyCode.c_str());
    const int status = m_api->ReqQrySPBMIntraParameter(&input, ++m_requestId);
    return AsterError(status, "SPBM品种内对锁仓折扣参数查询提交失败");
}

AsterError AsterTdApi::querySpbmInterParameters(
    const std::string& exchangeCode,
    const std::string& firstFamilyCode,
    const std::string& secondFamilyCode)
{
    CThostFtdcQrySPBMInterParameterField input{};
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.Leg1ProdFamilyCode, firstFamilyCode.c_str());
    strcpy_s(input.Leg2ProdFamilyCode, secondFamilyCode.c_str());
    const int status = m_api->ReqQrySPBMInterParameter(&input, ++m_requestId);
    return AsterError(status, "SPBM跨品种抵扣参数查询提交失败");
}

AsterError AsterTdApi::querySpbmPortfolioDefinitions(
    const std::string& exchangeCode,
    int portfolioDefinitionId,
    const std::string& productFamilyCode)
{
    CThostFtdcQrySPBMPortfDefinitionField input{};
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    input.PortfolioDefID = portfolioDefinitionId;
    strcpy_s(input.ProdFamilyCode, productFamilyCode.c_str());
    const int status = m_api->ReqQrySPBMPortfDefinition(&input, ++m_requestId);
    return AsterError(status, "SPBM组合保证金套餐查询提交失败");
}

AsterError AsterTdApi::querySpbmInvestorPortfolios(const std::string& exchangeCode)
{
    CThostFtdcQrySPBMInvestorPortfDefField input{};
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    const int status = m_api->ReqQrySPBMInvestorPortfDef(&input, ++m_requestId);
    return AsterError(status, "投资者SPBM套餐选择查询提交失败");
}

AsterError AsterTdApi::queryInvestorPortfolioMarginRatios(
    const std::string& exchangeCode,
    const std::string& productGroupId)
{
    CThostFtdcQryInvestorPortfMarginRatioField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.ProductGroupID, productGroupId.c_str());
    const int status = m_api->ReqQryInvestorPortfMarginRatio(&input, ++m_requestId);
    return AsterError(status, "投资者新型组合保证金系数查询提交失败");
}

AsterError AsterTdApi::queryInvestorProductSpbmDetails(
    const std::string& exchangeCode,
    const std::string& productFamilyCode)
{
    CThostFtdcQryInvestorProdSPBMDetailField input{};
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.ProdFamilyCode, productFamilyCode.c_str());
    const int status = m_api->ReqQryInvestorProdSPBMDetail(&input, ++m_requestId);
    return AsterError(status, "投资者产品SPBM明细查询提交失败");
}

AsterError AsterTdApi::queryInvestorCommoditySpmmMargins(const std::string& commodityId)
{
    CThostFtdcQryInvestorCommoditySPMMMarginField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.CommodityID, commodityId.c_str());
    const int status = m_api->ReqQryInvestorCommoditySPMMMargin(&input, ++m_requestId);
    return AsterError(status, "投资者商品组SPMM记录查询提交失败");
}

AsterError AsterTdApi::queryInvestorCommodityGroupSpmmMargins(const std::string& commodityGroupId)
{
    CThostFtdcQryInvestorCommodityGroupSPMMMarginField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.CommodityGroupID, commodityGroupId.c_str());
    const int status = m_api->ReqQryInvestorCommodityGroupSPMMMargin(&input, ++m_requestId);
    return AsterError(status, "投资者商品群SPMM记录查询提交失败");
}

AsterError AsterTdApi::querySpmmInstrumentParameters(const std::string& instrumentCode)
{
    CThostFtdcQrySPMMInstParamField input{};
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    const int status = m_api->ReqQrySPMMInstParam(&input, ++m_requestId);
    return AsterError(status, "SPMM合约参数查询提交失败");
}

AsterError AsterTdApi::querySpmmProductParameters(const std::string& productCode)
{
    CThostFtdcQrySPMMProductParamField input{};
    strcpy_s(input.ProductID, productCode.c_str());
    const int status = m_api->ReqQrySPMMProductParam(&input, ++m_requestId);
    return AsterError(status, "SPMM产品参数查询提交失败");
}

AsterError AsterTdApi::querySpbmAdditionalInterParameters(
    const std::string& exchangeCode,
    const std::string& firstFamilyCode,
    const std::string& secondFamilyCode)
{
    CThostFtdcQrySPBMAddOnInterParameterField input{};
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.Leg1ProdFamilyCode, firstFamilyCode.c_str());
    strcpy_s(input.Leg2ProdFamilyCode, secondFamilyCode.c_str());
    const int status = m_api->ReqQrySPBMAddOnInterParameter(&input, ++m_requestId);
    return AsterError(status, "SPBM附加跨品种抵扣参数查询提交失败");
}

AsterError AsterTdApi::queryRcamsCombinationProducts(
    const std::string& productCode,
    const std::string& combinationProductCode,
    const std::string& productGroupId)
{
    CThostFtdcQryRCAMSCombProductInfoField input{};
    strcpy_s(input.ProductID, productCode.c_str());
    strcpy_s(input.CombProductID, combinationProductCode.c_str());
    strcpy_s(input.ProductGroupID, productGroupId.c_str());
    const int status = m_api->ReqQryRCAMSCombProductInfo(&input, ++m_requestId);
    return AsterError(status, "RCAMS产品组合信息查询提交失败");
}

AsterError AsterTdApi::queryRcamsInstrumentParameters(const std::string& productCode)
{
    CThostFtdcQryRCAMSInstrParameterField input{};
    strcpy_s(input.ProductID, productCode.c_str());
    const int status = m_api->ReqQryRCAMSInstrParameter(&input, ++m_requestId);
    return AsterError(status, "RCAMS同合约风险对冲参数查询提交失败");
}

AsterError AsterTdApi::queryRcamsIntraParameters(const std::string& combinationProductCode)
{
    CThostFtdcQryRCAMSIntraParameterField input{};
    strcpy_s(input.CombProductID, combinationProductCode.c_str());
    const int status = m_api->ReqQryRCAMSIntraParameter(&input, ++m_requestId);
    return AsterError(status, "RCAMS品种内风险对冲参数查询提交失败");
}

AsterError AsterTdApi::queryRcamsInterParameters(
    const std::string& productGroupId,
    const std::string& firstCombinationProduct,
    const std::string& secondCombinationProduct)
{
    CThostFtdcQryRCAMSInterParameterField input{};
    strcpy_s(input.ProductGroupID, productGroupId.c_str());
    strcpy_s(input.CombProduct1, firstCombinationProduct.c_str());
    strcpy_s(input.CombProduct2, secondCombinationProduct.c_str());
    const int status = m_api->ReqQryRCAMSInterParameter(&input, ++m_requestId);
    return AsterError(status, "RCAMS跨品种风险折抵参数查询提交失败");
}

AsterError AsterTdApi::queryRcamsShortOptionAdjustments(const std::string& combinationProductCode)
{
    CThostFtdcQryRCAMSShortOptAdjustParamField input{};
    strcpy_s(input.CombProductID, combinationProductCode.c_str());
    const int status = m_api->ReqQryRCAMSShortOptAdjustParam(&input, ++m_requestId);
    return AsterError(status, "RCAMS空头期权风险调整参数查询提交失败");
}

AsterError AsterTdApi::queryRcamsInvestorCombinationPositions(
    const std::string& instrumentCode,
    const std::string& combinationCode)
{
    CThostFtdcQryRCAMSInvestorCombPositionField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    strcpy_s(input.CombInstrumentID, combinationCode.c_str());
    const int status = m_api->ReqQryRCAMSInvestorCombPosition(&input, ++m_requestId);
    return AsterError(status, "RCAMS策略组合持仓查询提交失败");
}

AsterError AsterTdApi::queryInvestorProductRcamsMargins(
    const std::string& combinationProductCode,
    const std::string& productGroupId)
{
    CThostFtdcQryInvestorProdRCAMSMarginField input{};
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.CombProductID, combinationProductCode.c_str());
    strcpy_s(input.ProductGroupID, productGroupId.c_str());
    const int status = m_api->ReqQryInvestorProdRCAMSMargin(&input, ++m_requestId);
    return AsterError(status, "投资者品种RCAMS保证金查询提交失败");
}

AsterError AsterTdApi::queryRuleInstrumentParameters(
    const std::string& instrumentCode,
    const std::string& exchangeCode)
{
    CThostFtdcQryRULEInstrParameterField input{};
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.InstrumentID, instrumentCode.c_str());
    const int status = m_api->ReqQryRULEInstrParameter(&input, ++m_requestId);
    return AsterError(status, "RULE合约保证金参数查询提交失败");
}

AsterError AsterTdApi::queryRuleIntraParameters(
    const std::string& exchangeCode,
    const std::string& productFamilyCode)
{
    CThostFtdcQryRULEIntraParameterField input{};
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.ProdFamilyCode, productFamilyCode.c_str());
    const int status = m_api->ReqQryRULEIntraParameter(&input, ++m_requestId);
    return AsterError(status, "RULE品种内对锁仓折扣参数查询提交失败");
}

AsterError AsterTdApi::queryRuleInterParameters(
    const std::string& exchangeCode,
    const std::string& firstFamilyCode,
    const std::string& secondFamilyCode,
    int commodityGroupId)
{
    CThostFtdcQryRULEInterParameterField input{};
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.Leg1ProdFamilyCode, firstFamilyCode.c_str());
    strcpy_s(input.Leg2ProdFamilyCode, secondFamilyCode.c_str());
    input.CommodityGroupID = commodityGroupId;
    const int status = m_api->ReqQryRULEInterParameter(&input, ++m_requestId);
    return AsterError(status, "RULE跨品种抵扣参数查询提交失败");
}

AsterError AsterTdApi::queryInvestorProductRuleMargins(
    const std::string& exchangeCode,
    const std::string& productFamilyCode,
    int commodityGroupId)
{
    CThostFtdcQryInvestorProdRULEMarginField input{};
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    strcpy_s(input.ProdFamilyCode, productFamilyCode.c_str());
    input.CommodityGroupID = commodityGroupId;
    const int status = m_api->ReqQryInvestorProdRULEMargin(&input, ++m_requestId);
    return AsterError(status, "投资者产品RULE保证金查询提交失败");
}

AsterError AsterTdApi::queryInvestorPortfolioSettings(const std::string& exchangeCode)
{
    CThostFtdcQryInvestorPortfSettingField input{};
    strcpy_s(input.ExchangeID, exchangeCode.c_str());
    strcpy_s(input.BrokerID, m_config.brokerId().c_str());
    strcpy_s(input.InvestorID, m_config.investorId().c_str());
    const int status = m_api->ReqQryInvestorPortfSetting(&input, ++m_requestId);
    return AsterError(status, "查询投资者组合保证金设置提交失败");
}

template<std::size_t N>
std::string AsterTdApi::field(const char (&source)[N])
{
    return std::string(source, strnlen_s(source, N));
}

template<std::size_t N>
std::string AsterTdApi::decode(const char (&source)[N])
{
    const int length = static_cast<int>(strnlen_s(source, N));
    if (length == 0)
    {
        return std::string();
    }
    wchar_t wide[N]{};
    const int count = MultiByteToWideChar(936, MB_ERR_INVALID_CHARS, source, length, wide, static_cast<int>(N));
    char utf8[N * 4]{};
    const int size = WideCharToMultiByte(CP_UTF8, 0, wide, count, utf8, static_cast<int>(sizeof(utf8)), nullptr, nullptr);
    return std::string(utf8, static_cast<std::size_t>(size));
}

AsterError AsterTdApi::responseError(const CThostFtdcRspInfoField* info)
{
    if (!info || info->ErrorID == 0)
    {
        return AsterError();
    }
    return AsterError(info->ErrorID, decode(info->ErrorMsg));
}

double AsterTdApi::number(double value)
{
    return std::isfinite(value) && value != std::numeric_limits<double>::max()
        ? value : std::numeric_limits<double>::quiet_NaN();
}

void AsterTdApi::OnFrontConnected()
{
    m_eventEngine->post(AsterTd::FrontConnectedEvent(AsterTd::Empty(), false));
}

void AsterTdApi::OnFrontDisconnected(int reason)
{
    m_eventEngine->post(AsterTd::FrontDisconnectedEvent(reason, true));
}

void AsterTdApi::OnHeartBeatWarning(int seconds)
{
    m_eventEngine->post(AsterTd::HeartBeatWarningEvent(seconds, true));
}

void AsterTdApi::OnRspAuthenticate(
        CThostFtdcRspAuthenticateField*, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    m_eventEngine->post(AsterTd::RspAuthenticateEvent(
        AsterTd::Empty(), false, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspUserLogin(
        CThostFtdcRspUserLoginField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterLoginResponse snapshot;
    if (record)
    {
        snapshot.setTradingDate(AsterDate::fromString(field(record->TradingDay)));
        snapshot.setLoginTime(AsterTime::fromString(field(record->LoginTime)));
        snapshot.setBrokerId(field(record->BrokerID));
        snapshot.setUserId(field(record->UserID));
        snapshot.setSystemName(decode(record->SystemName));
        snapshot.setSystemVersion(decode(record->SysVersion));
        snapshot.setFrontId(record->FrontID);
        snapshot.setSessionId(record->SessionID);
        snapshot.setMaxOrderRef(field(record->MaxOrderRef));
        snapshot.setShfeTime(AsterTime::fromString(field(record->SHFETime)));
        snapshot.setDceTime(AsterTime::fromString(field(record->DCETime)));
        snapshot.setCzceTime(AsterTime::fromString(field(record->CZCETime)));
        snapshot.setFfexTime(AsterTime::fromString(field(record->FFEXTime)));
        snapshot.setIneTime(AsterTime::fromString(field(record->INETime)));
        snapshot.setGfexTime(AsterTime::fromString(field(record->GFEXTime)));
    }
    m_eventEngine->post(AsterTd::RspUserLoginEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspUserLogout(
        CThostFtdcUserLogoutField*, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    m_eventEngine->post(AsterTd::RspUserLogoutEvent(
        AsterTd::Empty(), false, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspError(CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    m_eventEngine->post(AsterTd::RspErrorEvent(
        AsterTd::Empty(), false, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspSettlementInfoConfirm(
        CThostFtdcSettlementInfoConfirmField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterSettlementConfirm snapshot;
    if (record)
    {
        snapshot.setBrokerId(field(record->BrokerID));
        snapshot.setInvestorId(field(record->InvestorID));
        snapshot.setAccountId(field(record->AccountID));
        snapshot.setCurrency(field(record->CurrencyID));
        snapshot.setSettlementId(record->SettlementID);
        snapshot.setConfirmDate(AsterDate::fromString(field(record->ConfirmDate)));
        snapshot.setConfirmTime(AsterTime::fromString(field(record->ConfirmTime)));
    }
    m_eventEngine->post(AsterTd::RspSettlementInfoConfirmEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQrySettlementInfo(
        CThostFtdcSettlementInfoField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterSettlementInfo snapshot;
    if (record)
    {
        snapshot.setTradingDate(AsterDate::fromString(field(record->TradingDay)));
        snapshot.setBrokerId(field(record->BrokerID));
        snapshot.setInvestorId(field(record->InvestorID));
        snapshot.setAccountId(field(record->AccountID));
        snapshot.setCurrency(field(record->CurrencyID));
        snapshot.setSettlementId(record->SettlementID);
        snapshot.setSequence(record->SequenceNo);
        snapshot.setContent(field(record->Content));
    }
    m_eventEngine->post(AsterTd::RspQrySettlementInfoEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQrySettlementInfoConfirm(
        CThostFtdcSettlementInfoConfirmField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterSettlementConfirm snapshot;
    if (record)
    {
        snapshot.setBrokerId(field(record->BrokerID));
        snapshot.setInvestorId(field(record->InvestorID));
        snapshot.setAccountId(field(record->AccountID));
        snapshot.setCurrency(field(record->CurrencyID));
        snapshot.setSettlementId(record->SettlementID);
        snapshot.setConfirmDate(AsterDate::fromString(field(record->ConfirmDate)));
        snapshot.setConfirmTime(AsterTime::fromString(field(record->ConfirmTime)));
    }
    m_eventEngine->post(AsterTd::RspQrySettlementInfoConfirmEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryOrder(
        CThostFtdcOrderField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterOrder snapshot;
    if (record)
    {
        snapshot.setBrokerId(field(record->BrokerID));
        snapshot.setInvestorId(field(record->InvestorID));
        snapshot.setUserId(field(record->UserID));
        snapshot.setAccountId(field(record->AccountID));
        snapshot.setInvestUnitId(field(record->InvestUnitID));
        snapshot.setExchangeCode(field(record->ExchangeID));
        snapshot.setNativeInstrumentCode(field(record->InstrumentID));
        snapshot.setOrderRef(field(record->OrderRef));
        snapshot.setOrderLocalId(field(record->OrderLocalID));
        snapshot.setOrderSysId(field(record->OrderSysID));
        snapshot.setFrontId(record->FrontID);
        snapshot.setSessionId(record->SessionID);
        snapshot.setRequestId(record->RequestID);
        switch (record->Direction)
        {
        case THOST_FTDC_D_Buy: snapshot.setDirection(Aster::Direction::Buy); break;
        case THOST_FTDC_D_Sell: snapshot.setDirection(Aster::Direction::Sell); break;
        default: snapshot.setDirection(Aster::Direction::Unknown); break;
        }
        switch (record->CombOffsetFlag[0])
        {
        case THOST_FTDC_OF_Open: snapshot.setOffsetFlag(Aster::OffsetFlag::Open); break;
        case THOST_FTDC_OF_Close: snapshot.setOffsetFlag(Aster::OffsetFlag::Close); break;
        case THOST_FTDC_OF_ForceClose: snapshot.setOffsetFlag(Aster::OffsetFlag::ForceClose); break;
        case THOST_FTDC_OF_CloseToday: snapshot.setOffsetFlag(Aster::OffsetFlag::CloseToday); break;
        case THOST_FTDC_OF_CloseYesterday: snapshot.setOffsetFlag(Aster::OffsetFlag::CloseYesterday); break;
        case THOST_FTDC_OF_ForceOff: snapshot.setOffsetFlag(Aster::OffsetFlag::ForceOff); break;
        case THOST_FTDC_OF_LocalForceClose: snapshot.setOffsetFlag(Aster::OffsetFlag::LocalForceClose); break;
        default: snapshot.setOffsetFlag(Aster::OffsetFlag::Unknown); break;
        }
        switch (record->CombHedgeFlag[0])
        {
        case THOST_FTDC_HF_Speculation: snapshot.setHedgeFlag(Aster::HedgeFlag::Speculation); break;
        case THOST_FTDC_HF_Arbitrage: snapshot.setHedgeFlag(Aster::HedgeFlag::Arbitrage); break;
        case THOST_FTDC_HF_Hedge: snapshot.setHedgeFlag(Aster::HedgeFlag::Hedge); break;
        case THOST_FTDC_HF_MarketMaker: snapshot.setHedgeFlag(Aster::HedgeFlag::MarketMaker); break;
        case THOST_FTDC_HF_SpecHedge: snapshot.setHedgeFlag(Aster::HedgeFlag::SpecHedge); break;
        case THOST_FTDC_HF_HedgeSpec: snapshot.setHedgeFlag(Aster::HedgeFlag::HedgeSpec); break;
        default: snapshot.setHedgeFlag(Aster::HedgeFlag::Unknown); break;
        }
        switch (record->OrderPriceType)
        {
        case THOST_FTDC_OPT_AnyPrice: snapshot.setPriceType(Aster::OrderPriceType::AnyPrice); break;
        case THOST_FTDC_OPT_LimitPrice: snapshot.setPriceType(Aster::OrderPriceType::LimitPrice); break;
        case THOST_FTDC_OPT_BestPrice: snapshot.setPriceType(Aster::OrderPriceType::BestPrice); break;
        case THOST_FTDC_OPT_LastPrice: snapshot.setPriceType(Aster::OrderPriceType::LastPrice); break;
        case THOST_FTDC_OPT_LastPricePlusOneTicks: snapshot.setPriceType(Aster::OrderPriceType::LastPricePlusOneTick); break;
        case THOST_FTDC_OPT_LastPricePlusTwoTicks: snapshot.setPriceType(Aster::OrderPriceType::LastPricePlusTwoTicks); break;
        case THOST_FTDC_OPT_LastPricePlusThreeTicks: snapshot.setPriceType(Aster::OrderPriceType::LastPricePlusThreeTicks); break;
        case THOST_FTDC_OPT_AskPrice1: snapshot.setPriceType(Aster::OrderPriceType::AskPrice1); break;
        case THOST_FTDC_OPT_AskPrice1PlusOneTicks: snapshot.setPriceType(Aster::OrderPriceType::AskPrice1PlusOneTick); break;
        case THOST_FTDC_OPT_AskPrice1PlusTwoTicks: snapshot.setPriceType(Aster::OrderPriceType::AskPrice1PlusTwoTicks); break;
        case THOST_FTDC_OPT_AskPrice1PlusThreeTicks: snapshot.setPriceType(Aster::OrderPriceType::AskPrice1PlusThreeTicks); break;
        case THOST_FTDC_OPT_BidPrice1: snapshot.setPriceType(Aster::OrderPriceType::BidPrice1); break;
        case THOST_FTDC_OPT_BidPrice1PlusOneTicks: snapshot.setPriceType(Aster::OrderPriceType::BidPrice1PlusOneTick); break;
        case THOST_FTDC_OPT_BidPrice1PlusTwoTicks: snapshot.setPriceType(Aster::OrderPriceType::BidPrice1PlusTwoTicks); break;
        case THOST_FTDC_OPT_BidPrice1PlusThreeTicks: snapshot.setPriceType(Aster::OrderPriceType::BidPrice1PlusThreeTicks); break;
        case THOST_FTDC_OPT_FiveLevelPrice: snapshot.setPriceType(Aster::OrderPriceType::FiveLevelPrice); break;
        default: snapshot.setPriceType(Aster::OrderPriceType::Unknown); break;
        }
        snapshot.setLimitPrice(number(record->LimitPrice));
        switch (record->TimeCondition)
        {
        case THOST_FTDC_TC_IOC: snapshot.setTimeCondition(Aster::TimeCondition::IOC); break;
        case THOST_FTDC_TC_GFS: snapshot.setTimeCondition(Aster::TimeCondition::GFS); break;
        case THOST_FTDC_TC_GFD: snapshot.setTimeCondition(Aster::TimeCondition::GFD); break;
        case THOST_FTDC_TC_GTD: snapshot.setTimeCondition(Aster::TimeCondition::GTD); break;
        case THOST_FTDC_TC_GTC: snapshot.setTimeCondition(Aster::TimeCondition::GTC); break;
        case THOST_FTDC_TC_GFA: snapshot.setTimeCondition(Aster::TimeCondition::GFA); break;
        default: snapshot.setTimeCondition(Aster::TimeCondition::Unknown); break;
        }
        snapshot.setGtdDate(AsterDate::fromString(field(record->GTDDate)));
        switch (record->VolumeCondition)
        {
        case THOST_FTDC_VC_AV: snapshot.setVolumeCondition(Aster::VolumeCondition::Any); break;
        case THOST_FTDC_VC_MV: snapshot.setVolumeCondition(Aster::VolumeCondition::Minimum); break;
        case THOST_FTDC_VC_CV: snapshot.setVolumeCondition(Aster::VolumeCondition::All); break;
        default: snapshot.setVolumeCondition(Aster::VolumeCondition::Unknown); break;
        }
        snapshot.setMinVolume(record->MinVolume);
        switch (record->ContingentCondition)
        {
        case THOST_FTDC_CC_Immediately: snapshot.setContingentCondition(Aster::ContingentCondition::Immediately); break;
        case THOST_FTDC_CC_Touch: snapshot.setContingentCondition(Aster::ContingentCondition::Touch); break;
        case THOST_FTDC_CC_TouchProfit: snapshot.setContingentCondition(Aster::ContingentCondition::TouchProfit); break;
        case THOST_FTDC_CC_ParkedOrder: snapshot.setContingentCondition(Aster::ContingentCondition::ParkedOrder); break;
        case THOST_FTDC_CC_LastPriceGreaterThanStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::LastPriceGreaterThanStopPrice); break;
        case THOST_FTDC_CC_LastPriceGreaterEqualStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::LastPriceGreaterEqualStopPrice); break;
        case THOST_FTDC_CC_LastPriceLesserThanStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::LastPriceLesserThanStopPrice); break;
        case THOST_FTDC_CC_LastPriceLesserEqualStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::LastPriceLesserEqualStopPrice); break;
        case THOST_FTDC_CC_AskPriceGreaterThanStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::AskPriceGreaterThanStopPrice); break;
        case THOST_FTDC_CC_AskPriceGreaterEqualStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::AskPriceGreaterEqualStopPrice); break;
        case THOST_FTDC_CC_AskPriceLesserThanStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::AskPriceLesserThanStopPrice); break;
        case THOST_FTDC_CC_AskPriceLesserEqualStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::AskPriceLesserEqualStopPrice); break;
        case THOST_FTDC_CC_BidPriceGreaterThanStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::BidPriceGreaterThanStopPrice); break;
        case THOST_FTDC_CC_BidPriceGreaterEqualStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::BidPriceGreaterEqualStopPrice); break;
        case THOST_FTDC_CC_BidPriceLesserThanStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::BidPriceLesserThanStopPrice); break;
        case THOST_FTDC_CC_BidPriceLesserEqualStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::BidPriceLesserEqualStopPrice); break;
        default: snapshot.setContingentCondition(Aster::ContingentCondition::Unknown); break;
        }
        snapshot.setStopPrice(number(record->StopPrice));
        switch (record->ForceCloseReason)
        {
        case THOST_FTDC_FCC_NotForceClose: snapshot.setForceCloseReason(Aster::ForceCloseReason::NotForceClose); break;
        case THOST_FTDC_FCC_LackDeposit: snapshot.setForceCloseReason(Aster::ForceCloseReason::LackDeposit); break;
        case THOST_FTDC_FCC_ClientOverPositionLimit: snapshot.setForceCloseReason(Aster::ForceCloseReason::ClientOverPositionLimit); break;
        case THOST_FTDC_FCC_MemberOverPositionLimit: snapshot.setForceCloseReason(Aster::ForceCloseReason::MemberOverPositionLimit); break;
        case THOST_FTDC_FCC_NotMultiple: snapshot.setForceCloseReason(Aster::ForceCloseReason::NotMultiple); break;
        case THOST_FTDC_FCC_Violation: snapshot.setForceCloseReason(Aster::ForceCloseReason::Violation); break;
        case THOST_FTDC_FCC_Other: snapshot.setForceCloseReason(Aster::ForceCloseReason::Other); break;
        case THOST_FTDC_FCC_PersonDeliv: snapshot.setForceCloseReason(Aster::ForceCloseReason::PersonDelivery); break;
        case THOST_FTDC_FCC_Notverifycapital: snapshot.setForceCloseReason(Aster::ForceCloseReason::NotVerifyCapital); break;
        case THOST_FTDC_FCC_LocalLackDeposit: snapshot.setForceCloseReason(Aster::ForceCloseReason::LocalLackDeposit); break;
        case THOST_FTDC_FCC_LocalViolationNocheck: snapshot.setForceCloseReason(Aster::ForceCloseReason::LocalViolationNoCheck); break;
        case THOST_FTDC_FCC_LocalViolation: snapshot.setForceCloseReason(Aster::ForceCloseReason::LocalViolation); break;
        default: snapshot.setForceCloseReason(Aster::ForceCloseReason::Unknown); break;
        }
        snapshot.setAutoSuspend(record->IsAutoSuspend != 0);
        snapshot.setUserForceClose(record->UserForceClose != 0);
        snapshot.setSwapOrder(record->IsSwapOrder != 0);
        snapshot.setOriginalVolume(record->VolumeTotalOriginal);
        snapshot.setTradedVolume(record->VolumeTraded);
        snapshot.setRemainingVolume(record->VolumeTotal);
        switch (record->OrderStatus)
        {
        case THOST_FTDC_OST_AllTraded: snapshot.setStatus(AsterOrder::Status::AllTraded); break;
        case THOST_FTDC_OST_PartTradedQueueing: snapshot.setStatus(AsterOrder::Status::PartTradedQueueing); break;
        case THOST_FTDC_OST_PartTradedNotQueueing: snapshot.setStatus(AsterOrder::Status::PartTradedNotQueueing); break;
        case THOST_FTDC_OST_NoTradeQueueing: snapshot.setStatus(AsterOrder::Status::NoTradeQueueing); break;
        case THOST_FTDC_OST_NoTradeNotQueueing: snapshot.setStatus(AsterOrder::Status::NoTradeNotQueueing); break;
        case THOST_FTDC_OST_Canceled: snapshot.setStatus(AsterOrder::Status::Canceled); break;
        case THOST_FTDC_OST_Unknown: snapshot.setStatus(AsterOrder::Status::Unknown); break;
        case THOST_FTDC_OST_NotTouched: snapshot.setStatus(AsterOrder::Status::NotTouched); break;
        case THOST_FTDC_OST_Touched: snapshot.setStatus(AsterOrder::Status::Touched); break;
        default: snapshot.setStatus(AsterOrder::Status::Unknown); break;
        }
        switch (record->OrderSubmitStatus)
        {
        case THOST_FTDC_OSS_InsertSubmitted: snapshot.setSubmitStatus(AsterOrder::SubmitStatus::InsertSubmitted); break;
        case THOST_FTDC_OSS_CancelSubmitted: snapshot.setSubmitStatus(AsterOrder::SubmitStatus::CancelSubmitted); break;
        case THOST_FTDC_OSS_ModifySubmitted: snapshot.setSubmitStatus(AsterOrder::SubmitStatus::ModifySubmitted); break;
        case THOST_FTDC_OSS_Accepted: snapshot.setSubmitStatus(AsterOrder::SubmitStatus::Accepted); break;
        case THOST_FTDC_OSS_InsertRejected: snapshot.setSubmitStatus(AsterOrder::SubmitStatus::InsertRejected); break;
        case THOST_FTDC_OSS_CancelRejected: snapshot.setSubmitStatus(AsterOrder::SubmitStatus::CancelRejected); break;
        case THOST_FTDC_OSS_ModifyRejected: snapshot.setSubmitStatus(AsterOrder::SubmitStatus::ModifyRejected); break;
        default: snapshot.setSubmitStatus(AsterOrder::SubmitStatus::Unknown); break;
        }
        switch (record->OrderSource)
        {
        case THOST_FTDC_OSRC_Participant: snapshot.setSource(AsterOrder::Source::Participant); break;
        case THOST_FTDC_OSRC_Administrator: snapshot.setSource(AsterOrder::Source::Administrator); break;
        default: snapshot.setSource(AsterOrder::Source::Unknown); break;
        }
        switch (record->OrderType)
        {
        case THOST_FTDC_ORDT_Normal: snapshot.setType(AsterOrder::Type::Normal); break;
        case THOST_FTDC_ORDT_DeriveFromQuote: snapshot.setType(AsterOrder::Type::DeriveFromQuote); break;
        case THOST_FTDC_ORDT_DeriveFromCombination: snapshot.setType(AsterOrder::Type::DeriveFromCombination); break;
        case THOST_FTDC_ORDT_Combination: snapshot.setType(AsterOrder::Type::Combination); break;
        case THOST_FTDC_ORDT_ConditionalOrder: snapshot.setType(AsterOrder::Type::ConditionalOrder); break;
        case THOST_FTDC_ORDT_Swap: snapshot.setType(AsterOrder::Type::Swap); break;
        case THOST_FTDC_ORDT_DeriveFromBlockTrade: snapshot.setType(AsterOrder::Type::DeriveFromBlockTrade); break;
        case THOST_FTDC_ORDT_DeriveFromEFPTrade: snapshot.setType(AsterOrder::Type::DeriveFromEfpTrade); break;
        default: snapshot.setType(AsterOrder::Type::Unknown); break;
        }
        snapshot.setSequence(record->SequenceNo);
        snapshot.setBrokerOrderSequence(record->BrokerOrderSeq);
        snapshot.setSettlementId(record->SettlementID);
        snapshot.setSessionRequestSequence(record->SessionReqSeq);
        snapshot.setNotifySequence(record->NotifySequence);
        snapshot.setStatusMessage(decode(record->StatusMsg));
        snapshot.setMemo(field(record->OrderMemo));
        snapshot.setTradingDate(AsterDate::fromString(field(record->TradingDay)));
        snapshot.setInsertTime(AsterDateTime(AsterDate::fromString(field(record->InsertDate)),
                                         AsterTime::fromString(field(record->InsertTime)), AsterTimeZone(8 * 3600)));
        // 柜台仅给出时分秒，保留时间，日期留空。
        snapshot.setActiveTime(AsterDateTime(AsterDate(), AsterTime::fromString(field(record->ActiveTime)), AsterTimeZone(8 * 3600)));
        snapshot.setSuspendTime(AsterDateTime(AsterDate(), AsterTime::fromString(field(record->SuspendTime)), AsterTimeZone(8 * 3600)));
        snapshot.setUpdateTime(AsterDateTime(AsterDate(), AsterTime::fromString(field(record->UpdateTime)), AsterTimeZone(8 * 3600)));
        snapshot.setCancelTime(AsterDateTime(AsterDate(), AsterTime::fromString(field(record->CancelTime)), AsterTimeZone(8 * 3600)));
    }
    m_eventEngine->post(AsterTd::RspQryOrderEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryTrade(
        CThostFtdcTradeField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTrade snapshot;
    if (record)
    {
        snapshot.setBrokerId(field(record->BrokerID));
        snapshot.setInvestorId(field(record->InvestorID));
        snapshot.setUserId(field(record->UserID));
        snapshot.setInvestUnitId(field(record->InvestUnitID));
        snapshot.setExchangeCode(field(record->ExchangeID));
        snapshot.setNativeInstrumentCode(field(record->InstrumentID));
        snapshot.setTradeId(field(record->TradeID));
        snapshot.setOrderRef(field(record->OrderRef));
        snapshot.setOrderSysId(field(record->OrderSysID));
        snapshot.setOrderLocalId(field(record->OrderLocalID));
        snapshot.setBrokerOrderSequence(record->BrokerOrderSeq);
        snapshot.setSequence(record->SequenceNo);
        snapshot.setSettlementId(record->SettlementID);
        switch (record->Direction)
        {
        case THOST_FTDC_D_Buy: snapshot.setDirection(Aster::Direction::Buy); break;
        case THOST_FTDC_D_Sell: snapshot.setDirection(Aster::Direction::Sell); break;
        default: snapshot.setDirection(Aster::Direction::Unknown); break;
        }
        switch (record->OffsetFlag)
        {
        case THOST_FTDC_OF_Open: snapshot.setOffsetFlag(Aster::OffsetFlag::Open); break;
        case THOST_FTDC_OF_Close: snapshot.setOffsetFlag(Aster::OffsetFlag::Close); break;
        case THOST_FTDC_OF_ForceClose: snapshot.setOffsetFlag(Aster::OffsetFlag::ForceClose); break;
        case THOST_FTDC_OF_CloseToday: snapshot.setOffsetFlag(Aster::OffsetFlag::CloseToday); break;
        case THOST_FTDC_OF_CloseYesterday: snapshot.setOffsetFlag(Aster::OffsetFlag::CloseYesterday); break;
        case THOST_FTDC_OF_ForceOff: snapshot.setOffsetFlag(Aster::OffsetFlag::ForceOff); break;
        case THOST_FTDC_OF_LocalForceClose: snapshot.setOffsetFlag(Aster::OffsetFlag::LocalForceClose); break;
        default: snapshot.setOffsetFlag(Aster::OffsetFlag::Unknown); break;
        }
        switch (record->HedgeFlag)
        {
        case THOST_FTDC_HF_Speculation: snapshot.setHedgeFlag(Aster::HedgeFlag::Speculation); break;
        case THOST_FTDC_HF_Arbitrage: snapshot.setHedgeFlag(Aster::HedgeFlag::Arbitrage); break;
        case THOST_FTDC_HF_Hedge: snapshot.setHedgeFlag(Aster::HedgeFlag::Hedge); break;
        case THOST_FTDC_HF_MarketMaker: snapshot.setHedgeFlag(Aster::HedgeFlag::MarketMaker); break;
        case THOST_FTDC_HF_SpecHedge: snapshot.setHedgeFlag(Aster::HedgeFlag::SpecHedge); break;
        case THOST_FTDC_HF_HedgeSpec: snapshot.setHedgeFlag(Aster::HedgeFlag::HedgeSpec); break;
        default: snapshot.setHedgeFlag(Aster::HedgeFlag::Unknown); break;
        }
        snapshot.setPrice(number(record->Price));
        snapshot.setVolume(record->Volume);
        switch (record->TradeType)
        {
        case THOST_FTDC_TRDT_SplitCombination: snapshot.setType(Aster::TradeType::SplitCombination); break;
        case THOST_FTDC_TRDT_Common: snapshot.setType(Aster::TradeType::Common); break;
        case THOST_FTDC_TRDT_OptionsExecution: snapshot.setType(Aster::TradeType::OptionsExecution); break;
        case THOST_FTDC_TRDT_OTC: snapshot.setType(Aster::TradeType::OTC); break;
        case THOST_FTDC_TRDT_EFPDerived: snapshot.setType(Aster::TradeType::EFPDerived); break;
        case THOST_FTDC_TRDT_CombinationDerived: snapshot.setType(Aster::TradeType::CombinationDerived); break;
        case THOST_FTDC_TRDT_BlockTrade: snapshot.setType(Aster::TradeType::BlockTrade); break;
        default: snapshot.setType(Aster::TradeType::Unknown); break;
        }
        switch (record->PriceSource)
        {
        case THOST_FTDC_PSRC_LastPrice: snapshot.setPriceSource(AsterTrade::PriceSource::LastPrice); break;
        case THOST_FTDC_PSRC_Buy: snapshot.setPriceSource(AsterTrade::PriceSource::Buy); break;
        case THOST_FTDC_PSRC_Sell: snapshot.setPriceSource(AsterTrade::PriceSource::Sell); break;
        case THOST_FTDC_PSRC_OTC: snapshot.setPriceSource(AsterTrade::PriceSource::OTC); break;
        default: snapshot.setPriceSource(AsterTrade::PriceSource::Unknown); break;
        }
        switch (record->TradeSource)
        {
        case THOST_FTDC_TSRC_NORMAL: snapshot.setSource(AsterTrade::Source::Normal); break;
        case THOST_FTDC_TSRC_QUERY: snapshot.setSource(AsterTrade::Source::Query); break;
        default: snapshot.setSource(AsterTrade::Source::Unknown); break;
        }
        switch (record->TradingRole)
        {
        case THOST_FTDC_ER_Broker: snapshot.setTradingRole(AsterTrade::TradingRole::Broker); break;
        case THOST_FTDC_ER_Host: snapshot.setTradingRole(AsterTrade::TradingRole::Host); break;
        case THOST_FTDC_ER_Maker: snapshot.setTradingRole(AsterTrade::TradingRole::Maker); break;
        default: snapshot.setTradingRole(AsterTrade::TradingRole::Unknown); break;
        }
        snapshot.setTradingDate(AsterDate::fromString(field(record->TradingDay)));
        snapshot.setTradeTime(AsterDateTime(AsterDate::fromString(field(record->TradeDate)),
                                         AsterTime::fromString(field(record->TradeTime)), AsterTimeZone(8 * 3600)));
    }
    m_eventEngine->post(AsterTd::RspQryTradeEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryInvestorPosition(
        CThostFtdcInvestorPositionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterPosition snapshot;
    if (record)
    {
        snapshot.setBrokerId(field(record->BrokerID));
        snapshot.setInvestorId(field(record->InvestorID));
        snapshot.setExchangeCode(field(record->ExchangeID));
        snapshot.setNativeInstrumentCode(field(record->InstrumentID));
        snapshot.setInvestUnitId(field(record->InvestUnitID));
        switch (record->PosiDirection)
        {
        case THOST_FTDC_PD_Net: snapshot.setDirection(Aster::PositionDirection::Net); break;
        case THOST_FTDC_PD_Long: snapshot.setDirection(Aster::PositionDirection::Long); break;
        case THOST_FTDC_PD_Short: snapshot.setDirection(Aster::PositionDirection::Short); break;
        default: snapshot.setDirection(Aster::PositionDirection::Unknown); break;
        }
        switch (record->HedgeFlag)
        {
        case THOST_FTDC_HF_Speculation: snapshot.setHedgeFlag(Aster::HedgeFlag::Speculation); break;
        case THOST_FTDC_HF_Arbitrage: snapshot.setHedgeFlag(Aster::HedgeFlag::Arbitrage); break;
        case THOST_FTDC_HF_Hedge: snapshot.setHedgeFlag(Aster::HedgeFlag::Hedge); break;
        case THOST_FTDC_HF_MarketMaker: snapshot.setHedgeFlag(Aster::HedgeFlag::MarketMaker); break;
        case THOST_FTDC_HF_SpecHedge: snapshot.setHedgeFlag(Aster::HedgeFlag::SpecHedge); break;
        case THOST_FTDC_HF_HedgeSpec: snapshot.setHedgeFlag(Aster::HedgeFlag::HedgeSpec); break;
        default: snapshot.setHedgeFlag(Aster::HedgeFlag::Unknown); break;
        }
        switch (record->PositionDate)
        {
        case THOST_FTDC_PSD_Today: snapshot.setPositionDate(AsterPosition::DateType::Today); break;
        case THOST_FTDC_PSD_History: snapshot.setPositionDate(AsterPosition::DateType::History); break;
        default: snapshot.setPositionDate(AsterPosition::DateType::Unknown); break;
        }
        snapshot.setVolume(record->Position);
        snapshot.setYesterdayVolume(record->YdPosition);
        snapshot.setTodayVolume(record->TodayPosition);
        snapshot.setOpenVolume(record->OpenVolume);
        snapshot.setCloseVolume(record->CloseVolume);
        snapshot.setLongFrozen(record->LongFrozen);
        snapshot.setShortFrozen(record->ShortFrozen);
        snapshot.setLongFrozenAmount(number(record->LongFrozenAmount));
        snapshot.setShortFrozenAmount(number(record->ShortFrozenAmount));
        snapshot.setFrozenMargin(number(record->FrozenMargin));
        snapshot.setFrozenCash(number(record->FrozenCash));
        snapshot.setFrozenCommission(number(record->FrozenCommission));
        snapshot.setOpenAmount(number(record->OpenAmount));
        snapshot.setCloseAmount(number(record->CloseAmount));
        snapshot.setOpenCost(number(record->OpenCost));
        snapshot.setPositionCost(number(record->PositionCost));
        snapshot.setPositionCostOffset(number(record->PositionCostOffset));
        snapshot.setPreviousMargin(number(record->PreMargin));
        snapshot.setMargin(number(record->UseMargin));
        snapshot.setExchangeMargin(number(record->ExchangeMargin));
        snapshot.setMarginRateByMoney(number(record->MarginRateByMoney));
        snapshot.setMarginRateByVolume(number(record->MarginRateByVolume));
        snapshot.setCashIn(number(record->CashIn));
        snapshot.setCommission(number(record->Commission));
        snapshot.setCloseProfit(number(record->CloseProfit));
        snapshot.setPositionProfit(number(record->PositionProfit));
        snapshot.setCloseProfitByDate(number(record->CloseProfitByDate));
        snapshot.setCloseProfitByTrade(number(record->CloseProfitByTrade));
        snapshot.setPreviousSettlementPrice(number(record->PreSettlementPrice));
        snapshot.setSettlementPrice(number(record->SettlementPrice));
        snapshot.setTradingDate(AsterDate::fromString(field(record->TradingDay)));
        snapshot.setSettlementId(record->SettlementID);
    }
    m_eventEngine->post(AsterTd::RspQryInvestorPositionEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryTradingAccount(
        CThostFtdcTradingAccountField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterAccount snapshot;
    if (record)
    {
        snapshot.setBrokerId(field(record->BrokerID));
        snapshot.setAccountId(field(record->AccountID));
        snapshot.setCurrency(field(record->CurrencyID));
        switch (record->BizType)
        {
        case THOST_FTDC_BZTP_Future: snapshot.setBusinessType(Aster::BusinessType::Futures); break;
        case THOST_FTDC_BZTP_Stock: snapshot.setBusinessType(Aster::BusinessType::Stock); break;
        default: snapshot.setBusinessType(Aster::BusinessType::Unknown); break;
        }
        snapshot.setPreviousMortgage(number(record->PreMortgage));
        snapshot.setPreviousCredit(number(record->PreCredit));
        snapshot.setPreviousDeposit(number(record->PreDeposit));
        snapshot.setPreviousBalance(number(record->PreBalance));
        snapshot.setPreviousMargin(number(record->PreMargin));
        snapshot.setBalance(number(record->Balance));
        snapshot.setAvailable(number(record->Available));
        snapshot.setWithdrawQuota(number(record->WithdrawQuota));
        snapshot.setReserve(number(record->Reserve));
        snapshot.setReserveBalance(number(record->ReserveBalance));
        snapshot.setCredit(number(record->Credit));
        snapshot.setMortgage(number(record->Mortgage));
        snapshot.setDeposit(number(record->Deposit));
        snapshot.setWithdraw(number(record->Withdraw));
        snapshot.setInterestBase(number(record->InterestBase));
        snapshot.setInterest(number(record->Interest));
        snapshot.setCashIn(number(record->CashIn));
        snapshot.setMargin(number(record->CurrMargin));
        snapshot.setExchangeMargin(number(record->ExchangeMargin));
        snapshot.setDeliveryMargin(number(record->DeliveryMargin));
        snapshot.setExchangeDeliveryMargin(number(record->ExchangeDeliveryMargin));
        snapshot.setFrozenMargin(number(record->FrozenMargin));
        snapshot.setFrozenCash(number(record->FrozenCash));
        snapshot.setFrozenCommission(number(record->FrozenCommission));
        snapshot.setCommission(number(record->Commission));
        snapshot.setCloseProfit(number(record->CloseProfit));
        snapshot.setPositionProfit(number(record->PositionProfit));
        snapshot.setPreviousFundMortgageIn(number(record->PreFundMortgageIn));
        snapshot.setPreviousFundMortgageOut(number(record->PreFundMortgageOut));
        snapshot.setFundMortgageIn(number(record->FundMortgageIn));
        snapshot.setFundMortgageOut(number(record->FundMortgageOut));
        snapshot.setFundMortgageAvailable(number(record->FundMortgageAvailable));
        snapshot.setMortgageableFund(number(record->MortgageableFund));
        snapshot.setSpecialProductMargin(number(record->SpecProductMargin));
        snapshot.setSpecialProductFrozenMargin(number(record->SpecProductFrozenMargin));
        snapshot.setSpecialProductCommission(number(record->SpecProductCommission));
        snapshot.setSpecialProductFrozenCommission(number(record->SpecProductFrozenCommission));
        snapshot.setSpecialProductPositionProfit(number(record->SpecProductPositionProfit));
        snapshot.setSpecialProductCloseProfit(number(record->SpecProductCloseProfit));
        snapshot.setSpecialProductPositionProfitByAlgorithm(number(record->SpecProductPositionProfitByAlg));
        snapshot.setSpecialProductExchangeMargin(number(record->SpecProductExchangeMargin));
        snapshot.setFrozenSwap(number(record->FrozenSwap));
        snapshot.setRemainingSwap(number(record->RemainSwap));
        snapshot.setTradingDate(AsterDate::fromString(field(record->TradingDay)));
        snapshot.setSettlementId(record->SettlementID);
    }
    m_eventEngine->post(AsterTd::RspQryTradingAccountEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryInvestorPositionDetail(
        CThostFtdcInvestorPositionDetailField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterPositionDetail snapshot;
    if (record)
    {
        snapshot.setBrokerId(field(record->BrokerID));
        snapshot.setInvestorId(field(record->InvestorID));
        snapshot.setExchangeCode(field(record->ExchangeID));
        snapshot.setNativeInstrumentCode(field(record->InstrumentID));
        snapshot.setInvestUnitId(field(record->InvestUnitID));
        snapshot.setCombinationInstrumentCode(field(record->CombInstrumentID));
        snapshot.setTradeId(field(record->TradeID));
        switch (record->Direction)
        {
        case THOST_FTDC_D_Buy: snapshot.setDirection(Aster::Direction::Buy); break;
        case THOST_FTDC_D_Sell: snapshot.setDirection(Aster::Direction::Sell); break;
        default: snapshot.setDirection(Aster::Direction::Unknown); break;
        }
        switch (record->HedgeFlag)
        {
        case THOST_FTDC_HF_Speculation: snapshot.setHedgeFlag(Aster::HedgeFlag::Speculation); break;
        case THOST_FTDC_HF_Arbitrage: snapshot.setHedgeFlag(Aster::HedgeFlag::Arbitrage); break;
        case THOST_FTDC_HF_Hedge: snapshot.setHedgeFlag(Aster::HedgeFlag::Hedge); break;
        case THOST_FTDC_HF_MarketMaker: snapshot.setHedgeFlag(Aster::HedgeFlag::MarketMaker); break;
        case THOST_FTDC_HF_SpecHedge: snapshot.setHedgeFlag(Aster::HedgeFlag::SpecHedge); break;
        case THOST_FTDC_HF_HedgeSpec: snapshot.setHedgeFlag(Aster::HedgeFlag::HedgeSpec); break;
        default: snapshot.setHedgeFlag(Aster::HedgeFlag::Unknown); break;
        }
        switch (record->TradeType)
        {
        case THOST_FTDC_TRDT_SplitCombination: snapshot.setTradeType(Aster::TradeType::SplitCombination); break;
        case THOST_FTDC_TRDT_Common: snapshot.setTradeType(Aster::TradeType::Common); break;
        case THOST_FTDC_TRDT_OptionsExecution: snapshot.setTradeType(Aster::TradeType::OptionsExecution); break;
        case THOST_FTDC_TRDT_OTC: snapshot.setTradeType(Aster::TradeType::OTC); break;
        case THOST_FTDC_TRDT_EFPDerived: snapshot.setTradeType(Aster::TradeType::EFPDerived); break;
        case THOST_FTDC_TRDT_CombinationDerived: snapshot.setTradeType(Aster::TradeType::CombinationDerived); break;
        case THOST_FTDC_TRDT_BlockTrade: snapshot.setTradeType(Aster::TradeType::BlockTrade); break;
        default: snapshot.setTradeType(Aster::TradeType::Unknown); break;
        }
        switch (record->SpecPosiType)
        {
        case THOST_FTDC_SPOST_Common: snapshot.setSpecialPositionType(AsterPositionDetail::SpecialType::Common); break;
        case THOST_FTDC_SPOST_Tas: snapshot.setSpecialPositionType(AsterPositionDetail::SpecialType::TAS); break;
        default: snapshot.setSpecialPositionType(AsterPositionDetail::SpecialType::Unknown); break;
        }
        snapshot.setOpenDate(AsterDate::fromString(field(record->OpenDate)));
        snapshot.setOpenPrice(number(record->OpenPrice));
        snapshot.setVolume(record->Volume);
        snapshot.setCloseVolume(record->CloseVolume);
        snapshot.setCloseAmount(number(record->CloseAmount));
        snapshot.setTimeFirstVolume(record->TimeFirstVolume);
        snapshot.setCloseProfitByDate(number(record->CloseProfitByDate));
        snapshot.setCloseProfitByTrade(number(record->CloseProfitByTrade));
        snapshot.setPositionProfitByDate(number(record->PositionProfitByDate));
        snapshot.setPositionProfitByTrade(number(record->PositionProfitByTrade));
        snapshot.setMargin(number(record->Margin));
        snapshot.setExchangeMargin(number(record->ExchMargin));
        snapshot.setMarginRateByMoney(number(record->MarginRateByMoney));
        snapshot.setMarginRateByVolume(number(record->MarginRateByVolume));
        snapshot.setPreviousSettlementPrice(number(record->LastSettlementPrice));
        snapshot.setSettlementPrice(number(record->SettlementPrice));
        snapshot.setTradingDate(AsterDate::fromString(field(record->TradingDay)));
        snapshot.setSettlementId(record->SettlementID);
    }
    m_eventEngine->post(AsterTd::RspQryInvestorPositionDetailEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspOrderInsert(
        CThostFtdcInputOrderField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterOrderRequest snapshot;
    if (record)
    {
        snapshot.setAccountId(field(record->AccountID));
        snapshot.setInvestUnitId(field(record->InvestUnitID));
        snapshot.setExchangeCode(field(record->ExchangeID));
        snapshot.setNativeInstrumentCode(field(record->InstrumentID));
        snapshot.setOrderRef(field(record->OrderRef));
        snapshot.setCurrency(field(record->CurrencyID));
        snapshot.setClientId(field(record->ClientID));
        snapshot.setBusinessUnit(field(record->BusinessUnit));
        switch (record->Direction)
        {
        case THOST_FTDC_D_Buy: snapshot.setDirection(Aster::Direction::Buy); break;
        case THOST_FTDC_D_Sell: snapshot.setDirection(Aster::Direction::Sell); break;
        default: snapshot.setDirection(Aster::Direction::Unknown); break;
        }
        switch (record->CombOffsetFlag[0])
        {
        case THOST_FTDC_OF_Open: snapshot.setOffsetFlag(Aster::OffsetFlag::Open); break;
        case THOST_FTDC_OF_Close: snapshot.setOffsetFlag(Aster::OffsetFlag::Close); break;
        case THOST_FTDC_OF_ForceClose: snapshot.setOffsetFlag(Aster::OffsetFlag::ForceClose); break;
        case THOST_FTDC_OF_CloseToday: snapshot.setOffsetFlag(Aster::OffsetFlag::CloseToday); break;
        case THOST_FTDC_OF_CloseYesterday: snapshot.setOffsetFlag(Aster::OffsetFlag::CloseYesterday); break;
        case THOST_FTDC_OF_ForceOff: snapshot.setOffsetFlag(Aster::OffsetFlag::ForceOff); break;
        case THOST_FTDC_OF_LocalForceClose: snapshot.setOffsetFlag(Aster::OffsetFlag::LocalForceClose); break;
        default: snapshot.setOffsetFlag(Aster::OffsetFlag::Unknown); break;
        }
        switch (record->CombHedgeFlag[0])
        {
        case THOST_FTDC_HF_Speculation: snapshot.setHedgeFlag(Aster::HedgeFlag::Speculation); break;
        case THOST_FTDC_HF_Arbitrage: snapshot.setHedgeFlag(Aster::HedgeFlag::Arbitrage); break;
        case THOST_FTDC_HF_Hedge: snapshot.setHedgeFlag(Aster::HedgeFlag::Hedge); break;
        case THOST_FTDC_HF_MarketMaker: snapshot.setHedgeFlag(Aster::HedgeFlag::MarketMaker); break;
        case THOST_FTDC_HF_SpecHedge: snapshot.setHedgeFlag(Aster::HedgeFlag::SpecHedge); break;
        case THOST_FTDC_HF_HedgeSpec: snapshot.setHedgeFlag(Aster::HedgeFlag::HedgeSpec); break;
        default: snapshot.setHedgeFlag(Aster::HedgeFlag::Unknown); break;
        }
        switch (record->OrderPriceType)
        {
        case THOST_FTDC_OPT_AnyPrice: snapshot.setPriceType(Aster::OrderPriceType::AnyPrice); break;
        case THOST_FTDC_OPT_LimitPrice: snapshot.setPriceType(Aster::OrderPriceType::LimitPrice); break;
        case THOST_FTDC_OPT_BestPrice: snapshot.setPriceType(Aster::OrderPriceType::BestPrice); break;
        case THOST_FTDC_OPT_LastPrice: snapshot.setPriceType(Aster::OrderPriceType::LastPrice); break;
        case THOST_FTDC_OPT_LastPricePlusOneTicks: snapshot.setPriceType(Aster::OrderPriceType::LastPricePlusOneTick); break;
        case THOST_FTDC_OPT_LastPricePlusTwoTicks: snapshot.setPriceType(Aster::OrderPriceType::LastPricePlusTwoTicks); break;
        case THOST_FTDC_OPT_LastPricePlusThreeTicks: snapshot.setPriceType(Aster::OrderPriceType::LastPricePlusThreeTicks); break;
        case THOST_FTDC_OPT_AskPrice1: snapshot.setPriceType(Aster::OrderPriceType::AskPrice1); break;
        case THOST_FTDC_OPT_AskPrice1PlusOneTicks: snapshot.setPriceType(Aster::OrderPriceType::AskPrice1PlusOneTick); break;
        case THOST_FTDC_OPT_AskPrice1PlusTwoTicks: snapshot.setPriceType(Aster::OrderPriceType::AskPrice1PlusTwoTicks); break;
        case THOST_FTDC_OPT_AskPrice1PlusThreeTicks: snapshot.setPriceType(Aster::OrderPriceType::AskPrice1PlusThreeTicks); break;
        case THOST_FTDC_OPT_BidPrice1: snapshot.setPriceType(Aster::OrderPriceType::BidPrice1); break;
        case THOST_FTDC_OPT_BidPrice1PlusOneTicks: snapshot.setPriceType(Aster::OrderPriceType::BidPrice1PlusOneTick); break;
        case THOST_FTDC_OPT_BidPrice1PlusTwoTicks: snapshot.setPriceType(Aster::OrderPriceType::BidPrice1PlusTwoTicks); break;
        case THOST_FTDC_OPT_BidPrice1PlusThreeTicks: snapshot.setPriceType(Aster::OrderPriceType::BidPrice1PlusThreeTicks); break;
        case THOST_FTDC_OPT_FiveLevelPrice: snapshot.setPriceType(Aster::OrderPriceType::FiveLevelPrice); break;
        default: snapshot.setPriceType(Aster::OrderPriceType::Unknown); break;
        }
        snapshot.setLimitPrice(number(record->LimitPrice));
        snapshot.setOriginalVolume(record->VolumeTotalOriginal);
        switch (record->TimeCondition)
        {
        case THOST_FTDC_TC_IOC: snapshot.setTimeCondition(Aster::TimeCondition::IOC); break;
        case THOST_FTDC_TC_GFS: snapshot.setTimeCondition(Aster::TimeCondition::GFS); break;
        case THOST_FTDC_TC_GFD: snapshot.setTimeCondition(Aster::TimeCondition::GFD); break;
        case THOST_FTDC_TC_GTD: snapshot.setTimeCondition(Aster::TimeCondition::GTD); break;
        case THOST_FTDC_TC_GTC: snapshot.setTimeCondition(Aster::TimeCondition::GTC); break;
        case THOST_FTDC_TC_GFA: snapshot.setTimeCondition(Aster::TimeCondition::GFA); break;
        default: snapshot.setTimeCondition(Aster::TimeCondition::Unknown); break;
        }
        snapshot.setGtdDate(AsterDate::fromString(field(record->GTDDate)));
        switch (record->VolumeCondition)
        {
        case THOST_FTDC_VC_AV: snapshot.setVolumeCondition(Aster::VolumeCondition::Any); break;
        case THOST_FTDC_VC_MV: snapshot.setVolumeCondition(Aster::VolumeCondition::Minimum); break;
        case THOST_FTDC_VC_CV: snapshot.setVolumeCondition(Aster::VolumeCondition::All); break;
        default: snapshot.setVolumeCondition(Aster::VolumeCondition::Unknown); break;
        }
        snapshot.setMinVolume(record->MinVolume);
        switch (record->ContingentCondition)
        {
        case THOST_FTDC_CC_Immediately: snapshot.setContingentCondition(Aster::ContingentCondition::Immediately); break;
        case THOST_FTDC_CC_Touch: snapshot.setContingentCondition(Aster::ContingentCondition::Touch); break;
        case THOST_FTDC_CC_TouchProfit: snapshot.setContingentCondition(Aster::ContingentCondition::TouchProfit); break;
        case THOST_FTDC_CC_ParkedOrder: snapshot.setContingentCondition(Aster::ContingentCondition::ParkedOrder); break;
        case THOST_FTDC_CC_LastPriceGreaterThanStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::LastPriceGreaterThanStopPrice); break;
        case THOST_FTDC_CC_LastPriceGreaterEqualStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::LastPriceGreaterEqualStopPrice); break;
        case THOST_FTDC_CC_LastPriceLesserThanStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::LastPriceLesserThanStopPrice); break;
        case THOST_FTDC_CC_LastPriceLesserEqualStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::LastPriceLesserEqualStopPrice); break;
        case THOST_FTDC_CC_AskPriceGreaterThanStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::AskPriceGreaterThanStopPrice); break;
        case THOST_FTDC_CC_AskPriceGreaterEqualStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::AskPriceGreaterEqualStopPrice); break;
        case THOST_FTDC_CC_AskPriceLesserThanStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::AskPriceLesserThanStopPrice); break;
        case THOST_FTDC_CC_AskPriceLesserEqualStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::AskPriceLesserEqualStopPrice); break;
        case THOST_FTDC_CC_BidPriceGreaterThanStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::BidPriceGreaterThanStopPrice); break;
        case THOST_FTDC_CC_BidPriceGreaterEqualStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::BidPriceGreaterEqualStopPrice); break;
        case THOST_FTDC_CC_BidPriceLesserThanStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::BidPriceLesserThanStopPrice); break;
        case THOST_FTDC_CC_BidPriceLesserEqualStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::BidPriceLesserEqualStopPrice); break;
        default: snapshot.setContingentCondition(Aster::ContingentCondition::Unknown); break;
        }
        snapshot.setStopPrice(number(record->StopPrice));
        switch (record->ForceCloseReason)
        {
        case THOST_FTDC_FCC_NotForceClose: snapshot.setForceCloseReason(Aster::ForceCloseReason::NotForceClose); break;
        case THOST_FTDC_FCC_LackDeposit: snapshot.setForceCloseReason(Aster::ForceCloseReason::LackDeposit); break;
        case THOST_FTDC_FCC_ClientOverPositionLimit: snapshot.setForceCloseReason(Aster::ForceCloseReason::ClientOverPositionLimit); break;
        case THOST_FTDC_FCC_MemberOverPositionLimit: snapshot.setForceCloseReason(Aster::ForceCloseReason::MemberOverPositionLimit); break;
        case THOST_FTDC_FCC_NotMultiple: snapshot.setForceCloseReason(Aster::ForceCloseReason::NotMultiple); break;
        case THOST_FTDC_FCC_Violation: snapshot.setForceCloseReason(Aster::ForceCloseReason::Violation); break;
        case THOST_FTDC_FCC_Other: snapshot.setForceCloseReason(Aster::ForceCloseReason::Other); break;
        case THOST_FTDC_FCC_PersonDeliv: snapshot.setForceCloseReason(Aster::ForceCloseReason::PersonDelivery); break;
        case THOST_FTDC_FCC_Notverifycapital: snapshot.setForceCloseReason(Aster::ForceCloseReason::NotVerifyCapital); break;
        case THOST_FTDC_FCC_LocalLackDeposit: snapshot.setForceCloseReason(Aster::ForceCloseReason::LocalLackDeposit); break;
        case THOST_FTDC_FCC_LocalViolationNocheck: snapshot.setForceCloseReason(Aster::ForceCloseReason::LocalViolationNoCheck); break;
        case THOST_FTDC_FCC_LocalViolation: snapshot.setForceCloseReason(Aster::ForceCloseReason::LocalViolation); break;
        default: snapshot.setForceCloseReason(Aster::ForceCloseReason::Unknown); break;
        }
        snapshot.setAutoSuspend(record->IsAutoSuspend != 0);
        snapshot.setUserForceClose(record->UserForceClose != 0);
        snapshot.setSwapOrder(record->IsSwapOrder != 0);
        snapshot.setMemo(field(record->OrderMemo));
        snapshot.setMacAddress(field(record->MacAddress));
        snapshot.setIpAddress(field(record->IPAddress));
        snapshot.setSessionRequestSequence(record->SessionReqSeq);
    }
    m_eventEngine->post(AsterTd::RspOrderInsertEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspOrderAction(
        CThostFtdcInputOrderActionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterOrderAction snapshot;
    if (record)
    {
        snapshot.setInvestUnitId(field(record->InvestUnitID));
        snapshot.setExchangeCode(field(record->ExchangeID));
        snapshot.setNativeInstrumentCode(field(record->InstrumentID));
        snapshot.setOrderRef(field(record->OrderRef));
        snapshot.setOrderSysId(field(record->OrderSysID));
        snapshot.setFrontId(record->FrontID);
        snapshot.setSessionId(record->SessionID);
        snapshot.setOrderActionRef(record->OrderActionRef);
        switch (record->ActionFlag)
        {
        case THOST_FTDC_AF_Delete: snapshot.setActionFlag(Aster::ActionFlag::Delete); break;
        case THOST_FTDC_AF_Modify: snapshot.setActionFlag(Aster::ActionFlag::Modify); break;
        default: snapshot.setActionFlag(Aster::ActionFlag::Unknown); break;
        }
        snapshot.setLimitPrice(number(record->LimitPrice));
        snapshot.setVolumeChange(record->VolumeChange);
        snapshot.setMemo(field(record->OrderMemo));
        snapshot.setMacAddress(field(record->MacAddress));
        snapshot.setIpAddress(field(record->IPAddress));
        snapshot.setSessionRequestSequence(record->SessionReqSeq);
    }
    m_eventEngine->post(AsterTd::RspOrderActionEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRtnOrder(CThostFtdcOrderField* record)
{
    AsterOrder snapshot;
    if (record)
    {
        snapshot.setBrokerId(field(record->BrokerID));
        snapshot.setInvestorId(field(record->InvestorID));
        snapshot.setUserId(field(record->UserID));
        snapshot.setAccountId(field(record->AccountID));
        snapshot.setInvestUnitId(field(record->InvestUnitID));
        snapshot.setExchangeCode(field(record->ExchangeID));
        snapshot.setNativeInstrumentCode(field(record->InstrumentID));
        snapshot.setOrderRef(field(record->OrderRef));
        snapshot.setOrderLocalId(field(record->OrderLocalID));
        snapshot.setOrderSysId(field(record->OrderSysID));
        snapshot.setFrontId(record->FrontID);
        snapshot.setSessionId(record->SessionID);
        snapshot.setRequestId(record->RequestID);
        switch (record->Direction)
        {
        case THOST_FTDC_D_Buy: snapshot.setDirection(Aster::Direction::Buy); break;
        case THOST_FTDC_D_Sell: snapshot.setDirection(Aster::Direction::Sell); break;
        default: snapshot.setDirection(Aster::Direction::Unknown); break;
        }
        switch (record->CombOffsetFlag[0])
        {
        case THOST_FTDC_OF_Open: snapshot.setOffsetFlag(Aster::OffsetFlag::Open); break;
        case THOST_FTDC_OF_Close: snapshot.setOffsetFlag(Aster::OffsetFlag::Close); break;
        case THOST_FTDC_OF_ForceClose: snapshot.setOffsetFlag(Aster::OffsetFlag::ForceClose); break;
        case THOST_FTDC_OF_CloseToday: snapshot.setOffsetFlag(Aster::OffsetFlag::CloseToday); break;
        case THOST_FTDC_OF_CloseYesterday: snapshot.setOffsetFlag(Aster::OffsetFlag::CloseYesterday); break;
        case THOST_FTDC_OF_ForceOff: snapshot.setOffsetFlag(Aster::OffsetFlag::ForceOff); break;
        case THOST_FTDC_OF_LocalForceClose: snapshot.setOffsetFlag(Aster::OffsetFlag::LocalForceClose); break;
        default: snapshot.setOffsetFlag(Aster::OffsetFlag::Unknown); break;
        }
        switch (record->CombHedgeFlag[0])
        {
        case THOST_FTDC_HF_Speculation: snapshot.setHedgeFlag(Aster::HedgeFlag::Speculation); break;
        case THOST_FTDC_HF_Arbitrage: snapshot.setHedgeFlag(Aster::HedgeFlag::Arbitrage); break;
        case THOST_FTDC_HF_Hedge: snapshot.setHedgeFlag(Aster::HedgeFlag::Hedge); break;
        case THOST_FTDC_HF_MarketMaker: snapshot.setHedgeFlag(Aster::HedgeFlag::MarketMaker); break;
        case THOST_FTDC_HF_SpecHedge: snapshot.setHedgeFlag(Aster::HedgeFlag::SpecHedge); break;
        case THOST_FTDC_HF_HedgeSpec: snapshot.setHedgeFlag(Aster::HedgeFlag::HedgeSpec); break;
        default: snapshot.setHedgeFlag(Aster::HedgeFlag::Unknown); break;
        }
        switch (record->OrderPriceType)
        {
        case THOST_FTDC_OPT_AnyPrice: snapshot.setPriceType(Aster::OrderPriceType::AnyPrice); break;
        case THOST_FTDC_OPT_LimitPrice: snapshot.setPriceType(Aster::OrderPriceType::LimitPrice); break;
        case THOST_FTDC_OPT_BestPrice: snapshot.setPriceType(Aster::OrderPriceType::BestPrice); break;
        case THOST_FTDC_OPT_LastPrice: snapshot.setPriceType(Aster::OrderPriceType::LastPrice); break;
        case THOST_FTDC_OPT_LastPricePlusOneTicks: snapshot.setPriceType(Aster::OrderPriceType::LastPricePlusOneTick); break;
        case THOST_FTDC_OPT_LastPricePlusTwoTicks: snapshot.setPriceType(Aster::OrderPriceType::LastPricePlusTwoTicks); break;
        case THOST_FTDC_OPT_LastPricePlusThreeTicks: snapshot.setPriceType(Aster::OrderPriceType::LastPricePlusThreeTicks); break;
        case THOST_FTDC_OPT_AskPrice1: snapshot.setPriceType(Aster::OrderPriceType::AskPrice1); break;
        case THOST_FTDC_OPT_AskPrice1PlusOneTicks: snapshot.setPriceType(Aster::OrderPriceType::AskPrice1PlusOneTick); break;
        case THOST_FTDC_OPT_AskPrice1PlusTwoTicks: snapshot.setPriceType(Aster::OrderPriceType::AskPrice1PlusTwoTicks); break;
        case THOST_FTDC_OPT_AskPrice1PlusThreeTicks: snapshot.setPriceType(Aster::OrderPriceType::AskPrice1PlusThreeTicks); break;
        case THOST_FTDC_OPT_BidPrice1: snapshot.setPriceType(Aster::OrderPriceType::BidPrice1); break;
        case THOST_FTDC_OPT_BidPrice1PlusOneTicks: snapshot.setPriceType(Aster::OrderPriceType::BidPrice1PlusOneTick); break;
        case THOST_FTDC_OPT_BidPrice1PlusTwoTicks: snapshot.setPriceType(Aster::OrderPriceType::BidPrice1PlusTwoTicks); break;
        case THOST_FTDC_OPT_BidPrice1PlusThreeTicks: snapshot.setPriceType(Aster::OrderPriceType::BidPrice1PlusThreeTicks); break;
        case THOST_FTDC_OPT_FiveLevelPrice: snapshot.setPriceType(Aster::OrderPriceType::FiveLevelPrice); break;
        default: snapshot.setPriceType(Aster::OrderPriceType::Unknown); break;
        }
        snapshot.setLimitPrice(number(record->LimitPrice));
        switch (record->TimeCondition)
        {
        case THOST_FTDC_TC_IOC: snapshot.setTimeCondition(Aster::TimeCondition::IOC); break;
        case THOST_FTDC_TC_GFS: snapshot.setTimeCondition(Aster::TimeCondition::GFS); break;
        case THOST_FTDC_TC_GFD: snapshot.setTimeCondition(Aster::TimeCondition::GFD); break;
        case THOST_FTDC_TC_GTD: snapshot.setTimeCondition(Aster::TimeCondition::GTD); break;
        case THOST_FTDC_TC_GTC: snapshot.setTimeCondition(Aster::TimeCondition::GTC); break;
        case THOST_FTDC_TC_GFA: snapshot.setTimeCondition(Aster::TimeCondition::GFA); break;
        default: snapshot.setTimeCondition(Aster::TimeCondition::Unknown); break;
        }
        snapshot.setGtdDate(AsterDate::fromString(field(record->GTDDate)));
        switch (record->VolumeCondition)
        {
        case THOST_FTDC_VC_AV: snapshot.setVolumeCondition(Aster::VolumeCondition::Any); break;
        case THOST_FTDC_VC_MV: snapshot.setVolumeCondition(Aster::VolumeCondition::Minimum); break;
        case THOST_FTDC_VC_CV: snapshot.setVolumeCondition(Aster::VolumeCondition::All); break;
        default: snapshot.setVolumeCondition(Aster::VolumeCondition::Unknown); break;
        }
        snapshot.setMinVolume(record->MinVolume);
        switch (record->ContingentCondition)
        {
        case THOST_FTDC_CC_Immediately: snapshot.setContingentCondition(Aster::ContingentCondition::Immediately); break;
        case THOST_FTDC_CC_Touch: snapshot.setContingentCondition(Aster::ContingentCondition::Touch); break;
        case THOST_FTDC_CC_TouchProfit: snapshot.setContingentCondition(Aster::ContingentCondition::TouchProfit); break;
        case THOST_FTDC_CC_ParkedOrder: snapshot.setContingentCondition(Aster::ContingentCondition::ParkedOrder); break;
        case THOST_FTDC_CC_LastPriceGreaterThanStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::LastPriceGreaterThanStopPrice); break;
        case THOST_FTDC_CC_LastPriceGreaterEqualStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::LastPriceGreaterEqualStopPrice); break;
        case THOST_FTDC_CC_LastPriceLesserThanStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::LastPriceLesserThanStopPrice); break;
        case THOST_FTDC_CC_LastPriceLesserEqualStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::LastPriceLesserEqualStopPrice); break;
        case THOST_FTDC_CC_AskPriceGreaterThanStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::AskPriceGreaterThanStopPrice); break;
        case THOST_FTDC_CC_AskPriceGreaterEqualStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::AskPriceGreaterEqualStopPrice); break;
        case THOST_FTDC_CC_AskPriceLesserThanStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::AskPriceLesserThanStopPrice); break;
        case THOST_FTDC_CC_AskPriceLesserEqualStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::AskPriceLesserEqualStopPrice); break;
        case THOST_FTDC_CC_BidPriceGreaterThanStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::BidPriceGreaterThanStopPrice); break;
        case THOST_FTDC_CC_BidPriceGreaterEqualStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::BidPriceGreaterEqualStopPrice); break;
        case THOST_FTDC_CC_BidPriceLesserThanStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::BidPriceLesserThanStopPrice); break;
        case THOST_FTDC_CC_BidPriceLesserEqualStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::BidPriceLesserEqualStopPrice); break;
        default: snapshot.setContingentCondition(Aster::ContingentCondition::Unknown); break;
        }
        snapshot.setStopPrice(number(record->StopPrice));
        switch (record->ForceCloseReason)
        {
        case THOST_FTDC_FCC_NotForceClose: snapshot.setForceCloseReason(Aster::ForceCloseReason::NotForceClose); break;
        case THOST_FTDC_FCC_LackDeposit: snapshot.setForceCloseReason(Aster::ForceCloseReason::LackDeposit); break;
        case THOST_FTDC_FCC_ClientOverPositionLimit: snapshot.setForceCloseReason(Aster::ForceCloseReason::ClientOverPositionLimit); break;
        case THOST_FTDC_FCC_MemberOverPositionLimit: snapshot.setForceCloseReason(Aster::ForceCloseReason::MemberOverPositionLimit); break;
        case THOST_FTDC_FCC_NotMultiple: snapshot.setForceCloseReason(Aster::ForceCloseReason::NotMultiple); break;
        case THOST_FTDC_FCC_Violation: snapshot.setForceCloseReason(Aster::ForceCloseReason::Violation); break;
        case THOST_FTDC_FCC_Other: snapshot.setForceCloseReason(Aster::ForceCloseReason::Other); break;
        case THOST_FTDC_FCC_PersonDeliv: snapshot.setForceCloseReason(Aster::ForceCloseReason::PersonDelivery); break;
        case THOST_FTDC_FCC_Notverifycapital: snapshot.setForceCloseReason(Aster::ForceCloseReason::NotVerifyCapital); break;
        case THOST_FTDC_FCC_LocalLackDeposit: snapshot.setForceCloseReason(Aster::ForceCloseReason::LocalLackDeposit); break;
        case THOST_FTDC_FCC_LocalViolationNocheck: snapshot.setForceCloseReason(Aster::ForceCloseReason::LocalViolationNoCheck); break;
        case THOST_FTDC_FCC_LocalViolation: snapshot.setForceCloseReason(Aster::ForceCloseReason::LocalViolation); break;
        default: snapshot.setForceCloseReason(Aster::ForceCloseReason::Unknown); break;
        }
        snapshot.setAutoSuspend(record->IsAutoSuspend != 0);
        snapshot.setUserForceClose(record->UserForceClose != 0);
        snapshot.setSwapOrder(record->IsSwapOrder != 0);
        snapshot.setOriginalVolume(record->VolumeTotalOriginal);
        snapshot.setTradedVolume(record->VolumeTraded);
        snapshot.setRemainingVolume(record->VolumeTotal);
        switch (record->OrderStatus)
        {
        case THOST_FTDC_OST_AllTraded: snapshot.setStatus(AsterOrder::Status::AllTraded); break;
        case THOST_FTDC_OST_PartTradedQueueing: snapshot.setStatus(AsterOrder::Status::PartTradedQueueing); break;
        case THOST_FTDC_OST_PartTradedNotQueueing: snapshot.setStatus(AsterOrder::Status::PartTradedNotQueueing); break;
        case THOST_FTDC_OST_NoTradeQueueing: snapshot.setStatus(AsterOrder::Status::NoTradeQueueing); break;
        case THOST_FTDC_OST_NoTradeNotQueueing: snapshot.setStatus(AsterOrder::Status::NoTradeNotQueueing); break;
        case THOST_FTDC_OST_Canceled: snapshot.setStatus(AsterOrder::Status::Canceled); break;
        case THOST_FTDC_OST_Unknown: snapshot.setStatus(AsterOrder::Status::Unknown); break;
        case THOST_FTDC_OST_NotTouched: snapshot.setStatus(AsterOrder::Status::NotTouched); break;
        case THOST_FTDC_OST_Touched: snapshot.setStatus(AsterOrder::Status::Touched); break;
        default: snapshot.setStatus(AsterOrder::Status::Unknown); break;
        }
        switch (record->OrderSubmitStatus)
        {
        case THOST_FTDC_OSS_InsertSubmitted: snapshot.setSubmitStatus(AsterOrder::SubmitStatus::InsertSubmitted); break;
        case THOST_FTDC_OSS_CancelSubmitted: snapshot.setSubmitStatus(AsterOrder::SubmitStatus::CancelSubmitted); break;
        case THOST_FTDC_OSS_ModifySubmitted: snapshot.setSubmitStatus(AsterOrder::SubmitStatus::ModifySubmitted); break;
        case THOST_FTDC_OSS_Accepted: snapshot.setSubmitStatus(AsterOrder::SubmitStatus::Accepted); break;
        case THOST_FTDC_OSS_InsertRejected: snapshot.setSubmitStatus(AsterOrder::SubmitStatus::InsertRejected); break;
        case THOST_FTDC_OSS_CancelRejected: snapshot.setSubmitStatus(AsterOrder::SubmitStatus::CancelRejected); break;
        case THOST_FTDC_OSS_ModifyRejected: snapshot.setSubmitStatus(AsterOrder::SubmitStatus::ModifyRejected); break;
        default: snapshot.setSubmitStatus(AsterOrder::SubmitStatus::Unknown); break;
        }
        switch (record->OrderSource)
        {
        case THOST_FTDC_OSRC_Participant: snapshot.setSource(AsterOrder::Source::Participant); break;
        case THOST_FTDC_OSRC_Administrator: snapshot.setSource(AsterOrder::Source::Administrator); break;
        default: snapshot.setSource(AsterOrder::Source::Unknown); break;
        }
        switch (record->OrderType)
        {
        case THOST_FTDC_ORDT_Normal: snapshot.setType(AsterOrder::Type::Normal); break;
        case THOST_FTDC_ORDT_DeriveFromQuote: snapshot.setType(AsterOrder::Type::DeriveFromQuote); break;
        case THOST_FTDC_ORDT_DeriveFromCombination: snapshot.setType(AsterOrder::Type::DeriveFromCombination); break;
        case THOST_FTDC_ORDT_Combination: snapshot.setType(AsterOrder::Type::Combination); break;
        case THOST_FTDC_ORDT_ConditionalOrder: snapshot.setType(AsterOrder::Type::ConditionalOrder); break;
        case THOST_FTDC_ORDT_Swap: snapshot.setType(AsterOrder::Type::Swap); break;
        case THOST_FTDC_ORDT_DeriveFromBlockTrade: snapshot.setType(AsterOrder::Type::DeriveFromBlockTrade); break;
        case THOST_FTDC_ORDT_DeriveFromEFPTrade: snapshot.setType(AsterOrder::Type::DeriveFromEfpTrade); break;
        default: snapshot.setType(AsterOrder::Type::Unknown); break;
        }
        snapshot.setSequence(record->SequenceNo);
        snapshot.setBrokerOrderSequence(record->BrokerOrderSeq);
        snapshot.setSettlementId(record->SettlementID);
        snapshot.setSessionRequestSequence(record->SessionReqSeq);
        snapshot.setNotifySequence(record->NotifySequence);
        snapshot.setStatusMessage(decode(record->StatusMsg));
        snapshot.setMemo(field(record->OrderMemo));
        snapshot.setTradingDate(AsterDate::fromString(field(record->TradingDay)));
        snapshot.setInsertTime(AsterDateTime(AsterDate::fromString(field(record->InsertDate)),
                                         AsterTime::fromString(field(record->InsertTime)), AsterTimeZone(8 * 3600)));
        // 柜台仅给出时分秒，保留时间，日期留空。
        snapshot.setActiveTime(AsterDateTime(AsterDate(), AsterTime::fromString(field(record->ActiveTime)), AsterTimeZone(8 * 3600)));
        snapshot.setSuspendTime(AsterDateTime(AsterDate(), AsterTime::fromString(field(record->SuspendTime)), AsterTimeZone(8 * 3600)));
        snapshot.setUpdateTime(AsterDateTime(AsterDate(), AsterTime::fromString(field(record->UpdateTime)), AsterTimeZone(8 * 3600)));
        snapshot.setCancelTime(AsterDateTime(AsterDate(), AsterTime::fromString(field(record->CancelTime)), AsterTimeZone(8 * 3600)));
    }
    m_eventEngine->post(AsterTd::RtnOrderEvent(std::move(snapshot), record != nullptr));
}

void AsterTdApi::OnRtnTrade(CThostFtdcTradeField* record)
{
    AsterTrade snapshot;
    if (record)
    {
        snapshot.setBrokerId(field(record->BrokerID));
        snapshot.setInvestorId(field(record->InvestorID));
        snapshot.setUserId(field(record->UserID));
        snapshot.setInvestUnitId(field(record->InvestUnitID));
        snapshot.setExchangeCode(field(record->ExchangeID));
        snapshot.setNativeInstrumentCode(field(record->InstrumentID));
        snapshot.setTradeId(field(record->TradeID));
        snapshot.setOrderRef(field(record->OrderRef));
        snapshot.setOrderSysId(field(record->OrderSysID));
        snapshot.setOrderLocalId(field(record->OrderLocalID));
        snapshot.setBrokerOrderSequence(record->BrokerOrderSeq);
        snapshot.setSequence(record->SequenceNo);
        snapshot.setSettlementId(record->SettlementID);
        switch (record->Direction)
        {
        case THOST_FTDC_D_Buy: snapshot.setDirection(Aster::Direction::Buy); break;
        case THOST_FTDC_D_Sell: snapshot.setDirection(Aster::Direction::Sell); break;
        default: snapshot.setDirection(Aster::Direction::Unknown); break;
        }
        switch (record->OffsetFlag)
        {
        case THOST_FTDC_OF_Open: snapshot.setOffsetFlag(Aster::OffsetFlag::Open); break;
        case THOST_FTDC_OF_Close: snapshot.setOffsetFlag(Aster::OffsetFlag::Close); break;
        case THOST_FTDC_OF_ForceClose: snapshot.setOffsetFlag(Aster::OffsetFlag::ForceClose); break;
        case THOST_FTDC_OF_CloseToday: snapshot.setOffsetFlag(Aster::OffsetFlag::CloseToday); break;
        case THOST_FTDC_OF_CloseYesterday: snapshot.setOffsetFlag(Aster::OffsetFlag::CloseYesterday); break;
        case THOST_FTDC_OF_ForceOff: snapshot.setOffsetFlag(Aster::OffsetFlag::ForceOff); break;
        case THOST_FTDC_OF_LocalForceClose: snapshot.setOffsetFlag(Aster::OffsetFlag::LocalForceClose); break;
        default: snapshot.setOffsetFlag(Aster::OffsetFlag::Unknown); break;
        }
        switch (record->HedgeFlag)
        {
        case THOST_FTDC_HF_Speculation: snapshot.setHedgeFlag(Aster::HedgeFlag::Speculation); break;
        case THOST_FTDC_HF_Arbitrage: snapshot.setHedgeFlag(Aster::HedgeFlag::Arbitrage); break;
        case THOST_FTDC_HF_Hedge: snapshot.setHedgeFlag(Aster::HedgeFlag::Hedge); break;
        case THOST_FTDC_HF_MarketMaker: snapshot.setHedgeFlag(Aster::HedgeFlag::MarketMaker); break;
        case THOST_FTDC_HF_SpecHedge: snapshot.setHedgeFlag(Aster::HedgeFlag::SpecHedge); break;
        case THOST_FTDC_HF_HedgeSpec: snapshot.setHedgeFlag(Aster::HedgeFlag::HedgeSpec); break;
        default: snapshot.setHedgeFlag(Aster::HedgeFlag::Unknown); break;
        }
        snapshot.setPrice(number(record->Price));
        snapshot.setVolume(record->Volume);
        switch (record->TradeType)
        {
        case THOST_FTDC_TRDT_SplitCombination: snapshot.setType(Aster::TradeType::SplitCombination); break;
        case THOST_FTDC_TRDT_Common: snapshot.setType(Aster::TradeType::Common); break;
        case THOST_FTDC_TRDT_OptionsExecution: snapshot.setType(Aster::TradeType::OptionsExecution); break;
        case THOST_FTDC_TRDT_OTC: snapshot.setType(Aster::TradeType::OTC); break;
        case THOST_FTDC_TRDT_EFPDerived: snapshot.setType(Aster::TradeType::EFPDerived); break;
        case THOST_FTDC_TRDT_CombinationDerived: snapshot.setType(Aster::TradeType::CombinationDerived); break;
        case THOST_FTDC_TRDT_BlockTrade: snapshot.setType(Aster::TradeType::BlockTrade); break;
        default: snapshot.setType(Aster::TradeType::Unknown); break;
        }
        switch (record->PriceSource)
        {
        case THOST_FTDC_PSRC_LastPrice: snapshot.setPriceSource(AsterTrade::PriceSource::LastPrice); break;
        case THOST_FTDC_PSRC_Buy: snapshot.setPriceSource(AsterTrade::PriceSource::Buy); break;
        case THOST_FTDC_PSRC_Sell: snapshot.setPriceSource(AsterTrade::PriceSource::Sell); break;
        case THOST_FTDC_PSRC_OTC: snapshot.setPriceSource(AsterTrade::PriceSource::OTC); break;
        default: snapshot.setPriceSource(AsterTrade::PriceSource::Unknown); break;
        }
        switch (record->TradeSource)
        {
        case THOST_FTDC_TSRC_NORMAL: snapshot.setSource(AsterTrade::Source::Normal); break;
        case THOST_FTDC_TSRC_QUERY: snapshot.setSource(AsterTrade::Source::Query); break;
        default: snapshot.setSource(AsterTrade::Source::Unknown); break;
        }
        switch (record->TradingRole)
        {
        case THOST_FTDC_ER_Broker: snapshot.setTradingRole(AsterTrade::TradingRole::Broker); break;
        case THOST_FTDC_ER_Host: snapshot.setTradingRole(AsterTrade::TradingRole::Host); break;
        case THOST_FTDC_ER_Maker: snapshot.setTradingRole(AsterTrade::TradingRole::Maker); break;
        default: snapshot.setTradingRole(AsterTrade::TradingRole::Unknown); break;
        }
        snapshot.setTradingDate(AsterDate::fromString(field(record->TradingDay)));
        snapshot.setTradeTime(AsterDateTime(AsterDate::fromString(field(record->TradeDate)),
                                         AsterTime::fromString(field(record->TradeTime)), AsterTimeZone(8 * 3600)));
    }
    m_eventEngine->post(AsterTd::RtnTradeEvent(std::move(snapshot), record != nullptr));
}

void AsterTdApi::OnErrRtnOrderInsert(CThostFtdcInputOrderField* record, CThostFtdcRspInfoField* info)
{
    AsterOrderRequest snapshot;
    int requestId = 0;
    if (record)
    {
        snapshot.setAccountId(field(record->AccountID));
        snapshot.setInvestUnitId(field(record->InvestUnitID));
        snapshot.setExchangeCode(field(record->ExchangeID));
        snapshot.setNativeInstrumentCode(field(record->InstrumentID));
        snapshot.setOrderRef(field(record->OrderRef));
        snapshot.setCurrency(field(record->CurrencyID));
        snapshot.setClientId(field(record->ClientID));
        snapshot.setBusinessUnit(field(record->BusinessUnit));
        switch (record->Direction)
        {
        case THOST_FTDC_D_Buy: snapshot.setDirection(Aster::Direction::Buy); break;
        case THOST_FTDC_D_Sell: snapshot.setDirection(Aster::Direction::Sell); break;
        default: snapshot.setDirection(Aster::Direction::Unknown); break;
        }
        switch (record->CombOffsetFlag[0])
        {
        case THOST_FTDC_OF_Open: snapshot.setOffsetFlag(Aster::OffsetFlag::Open); break;
        case THOST_FTDC_OF_Close: snapshot.setOffsetFlag(Aster::OffsetFlag::Close); break;
        case THOST_FTDC_OF_ForceClose: snapshot.setOffsetFlag(Aster::OffsetFlag::ForceClose); break;
        case THOST_FTDC_OF_CloseToday: snapshot.setOffsetFlag(Aster::OffsetFlag::CloseToday); break;
        case THOST_FTDC_OF_CloseYesterday: snapshot.setOffsetFlag(Aster::OffsetFlag::CloseYesterday); break;
        case THOST_FTDC_OF_ForceOff: snapshot.setOffsetFlag(Aster::OffsetFlag::ForceOff); break;
        case THOST_FTDC_OF_LocalForceClose: snapshot.setOffsetFlag(Aster::OffsetFlag::LocalForceClose); break;
        default: snapshot.setOffsetFlag(Aster::OffsetFlag::Unknown); break;
        }
        switch (record->CombHedgeFlag[0])
        {
        case THOST_FTDC_HF_Speculation: snapshot.setHedgeFlag(Aster::HedgeFlag::Speculation); break;
        case THOST_FTDC_HF_Arbitrage: snapshot.setHedgeFlag(Aster::HedgeFlag::Arbitrage); break;
        case THOST_FTDC_HF_Hedge: snapshot.setHedgeFlag(Aster::HedgeFlag::Hedge); break;
        case THOST_FTDC_HF_MarketMaker: snapshot.setHedgeFlag(Aster::HedgeFlag::MarketMaker); break;
        case THOST_FTDC_HF_SpecHedge: snapshot.setHedgeFlag(Aster::HedgeFlag::SpecHedge); break;
        case THOST_FTDC_HF_HedgeSpec: snapshot.setHedgeFlag(Aster::HedgeFlag::HedgeSpec); break;
        default: snapshot.setHedgeFlag(Aster::HedgeFlag::Unknown); break;
        }
        switch (record->OrderPriceType)
        {
        case THOST_FTDC_OPT_AnyPrice: snapshot.setPriceType(Aster::OrderPriceType::AnyPrice); break;
        case THOST_FTDC_OPT_LimitPrice: snapshot.setPriceType(Aster::OrderPriceType::LimitPrice); break;
        case THOST_FTDC_OPT_BestPrice: snapshot.setPriceType(Aster::OrderPriceType::BestPrice); break;
        case THOST_FTDC_OPT_LastPrice: snapshot.setPriceType(Aster::OrderPriceType::LastPrice); break;
        case THOST_FTDC_OPT_LastPricePlusOneTicks: snapshot.setPriceType(Aster::OrderPriceType::LastPricePlusOneTick); break;
        case THOST_FTDC_OPT_LastPricePlusTwoTicks: snapshot.setPriceType(Aster::OrderPriceType::LastPricePlusTwoTicks); break;
        case THOST_FTDC_OPT_LastPricePlusThreeTicks: snapshot.setPriceType(Aster::OrderPriceType::LastPricePlusThreeTicks); break;
        case THOST_FTDC_OPT_AskPrice1: snapshot.setPriceType(Aster::OrderPriceType::AskPrice1); break;
        case THOST_FTDC_OPT_AskPrice1PlusOneTicks: snapshot.setPriceType(Aster::OrderPriceType::AskPrice1PlusOneTick); break;
        case THOST_FTDC_OPT_AskPrice1PlusTwoTicks: snapshot.setPriceType(Aster::OrderPriceType::AskPrice1PlusTwoTicks); break;
        case THOST_FTDC_OPT_AskPrice1PlusThreeTicks: snapshot.setPriceType(Aster::OrderPriceType::AskPrice1PlusThreeTicks); break;
        case THOST_FTDC_OPT_BidPrice1: snapshot.setPriceType(Aster::OrderPriceType::BidPrice1); break;
        case THOST_FTDC_OPT_BidPrice1PlusOneTicks: snapshot.setPriceType(Aster::OrderPriceType::BidPrice1PlusOneTick); break;
        case THOST_FTDC_OPT_BidPrice1PlusTwoTicks: snapshot.setPriceType(Aster::OrderPriceType::BidPrice1PlusTwoTicks); break;
        case THOST_FTDC_OPT_BidPrice1PlusThreeTicks: snapshot.setPriceType(Aster::OrderPriceType::BidPrice1PlusThreeTicks); break;
        case THOST_FTDC_OPT_FiveLevelPrice: snapshot.setPriceType(Aster::OrderPriceType::FiveLevelPrice); break;
        default: snapshot.setPriceType(Aster::OrderPriceType::Unknown); break;
        }
        snapshot.setLimitPrice(number(record->LimitPrice));
        snapshot.setOriginalVolume(record->VolumeTotalOriginal);
        switch (record->TimeCondition)
        {
        case THOST_FTDC_TC_IOC: snapshot.setTimeCondition(Aster::TimeCondition::IOC); break;
        case THOST_FTDC_TC_GFS: snapshot.setTimeCondition(Aster::TimeCondition::GFS); break;
        case THOST_FTDC_TC_GFD: snapshot.setTimeCondition(Aster::TimeCondition::GFD); break;
        case THOST_FTDC_TC_GTD: snapshot.setTimeCondition(Aster::TimeCondition::GTD); break;
        case THOST_FTDC_TC_GTC: snapshot.setTimeCondition(Aster::TimeCondition::GTC); break;
        case THOST_FTDC_TC_GFA: snapshot.setTimeCondition(Aster::TimeCondition::GFA); break;
        default: snapshot.setTimeCondition(Aster::TimeCondition::Unknown); break;
        }
        snapshot.setGtdDate(AsterDate::fromString(field(record->GTDDate)));
        switch (record->VolumeCondition)
        {
        case THOST_FTDC_VC_AV: snapshot.setVolumeCondition(Aster::VolumeCondition::Any); break;
        case THOST_FTDC_VC_MV: snapshot.setVolumeCondition(Aster::VolumeCondition::Minimum); break;
        case THOST_FTDC_VC_CV: snapshot.setVolumeCondition(Aster::VolumeCondition::All); break;
        default: snapshot.setVolumeCondition(Aster::VolumeCondition::Unknown); break;
        }
        snapshot.setMinVolume(record->MinVolume);
        switch (record->ContingentCondition)
        {
        case THOST_FTDC_CC_Immediately: snapshot.setContingentCondition(Aster::ContingentCondition::Immediately); break;
        case THOST_FTDC_CC_Touch: snapshot.setContingentCondition(Aster::ContingentCondition::Touch); break;
        case THOST_FTDC_CC_TouchProfit: snapshot.setContingentCondition(Aster::ContingentCondition::TouchProfit); break;
        case THOST_FTDC_CC_ParkedOrder: snapshot.setContingentCondition(Aster::ContingentCondition::ParkedOrder); break;
        case THOST_FTDC_CC_LastPriceGreaterThanStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::LastPriceGreaterThanStopPrice); break;
        case THOST_FTDC_CC_LastPriceGreaterEqualStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::LastPriceGreaterEqualStopPrice); break;
        case THOST_FTDC_CC_LastPriceLesserThanStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::LastPriceLesserThanStopPrice); break;
        case THOST_FTDC_CC_LastPriceLesserEqualStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::LastPriceLesserEqualStopPrice); break;
        case THOST_FTDC_CC_AskPriceGreaterThanStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::AskPriceGreaterThanStopPrice); break;
        case THOST_FTDC_CC_AskPriceGreaterEqualStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::AskPriceGreaterEqualStopPrice); break;
        case THOST_FTDC_CC_AskPriceLesserThanStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::AskPriceLesserThanStopPrice); break;
        case THOST_FTDC_CC_AskPriceLesserEqualStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::AskPriceLesserEqualStopPrice); break;
        case THOST_FTDC_CC_BidPriceGreaterThanStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::BidPriceGreaterThanStopPrice); break;
        case THOST_FTDC_CC_BidPriceGreaterEqualStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::BidPriceGreaterEqualStopPrice); break;
        case THOST_FTDC_CC_BidPriceLesserThanStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::BidPriceLesserThanStopPrice); break;
        case THOST_FTDC_CC_BidPriceLesserEqualStopPrice: snapshot.setContingentCondition(Aster::ContingentCondition::BidPriceLesserEqualStopPrice); break;
        default: snapshot.setContingentCondition(Aster::ContingentCondition::Unknown); break;
        }
        snapshot.setStopPrice(number(record->StopPrice));
        switch (record->ForceCloseReason)
        {
        case THOST_FTDC_FCC_NotForceClose: snapshot.setForceCloseReason(Aster::ForceCloseReason::NotForceClose); break;
        case THOST_FTDC_FCC_LackDeposit: snapshot.setForceCloseReason(Aster::ForceCloseReason::LackDeposit); break;
        case THOST_FTDC_FCC_ClientOverPositionLimit: snapshot.setForceCloseReason(Aster::ForceCloseReason::ClientOverPositionLimit); break;
        case THOST_FTDC_FCC_MemberOverPositionLimit: snapshot.setForceCloseReason(Aster::ForceCloseReason::MemberOverPositionLimit); break;
        case THOST_FTDC_FCC_NotMultiple: snapshot.setForceCloseReason(Aster::ForceCloseReason::NotMultiple); break;
        case THOST_FTDC_FCC_Violation: snapshot.setForceCloseReason(Aster::ForceCloseReason::Violation); break;
        case THOST_FTDC_FCC_Other: snapshot.setForceCloseReason(Aster::ForceCloseReason::Other); break;
        case THOST_FTDC_FCC_PersonDeliv: snapshot.setForceCloseReason(Aster::ForceCloseReason::PersonDelivery); break;
        case THOST_FTDC_FCC_Notverifycapital: snapshot.setForceCloseReason(Aster::ForceCloseReason::NotVerifyCapital); break;
        case THOST_FTDC_FCC_LocalLackDeposit: snapshot.setForceCloseReason(Aster::ForceCloseReason::LocalLackDeposit); break;
        case THOST_FTDC_FCC_LocalViolationNocheck: snapshot.setForceCloseReason(Aster::ForceCloseReason::LocalViolationNoCheck); break;
        case THOST_FTDC_FCC_LocalViolation: snapshot.setForceCloseReason(Aster::ForceCloseReason::LocalViolation); break;
        default: snapshot.setForceCloseReason(Aster::ForceCloseReason::Unknown); break;
        }
        snapshot.setAutoSuspend(record->IsAutoSuspend != 0);
        snapshot.setUserForceClose(record->UserForceClose != 0);
        snapshot.setSwapOrder(record->IsSwapOrder != 0);
        snapshot.setMemo(field(record->OrderMemo));
        snapshot.setMacAddress(field(record->MacAddress));
        snapshot.setIpAddress(field(record->IPAddress));
        snapshot.setSessionRequestSequence(record->SessionReqSeq);
        requestId = record->RequestID;
    }
    m_eventEngine->post(AsterTd::ErrRtnOrderInsertEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId));
}

void AsterTdApi::OnErrRtnOrderAction(CThostFtdcOrderActionField* record, CThostFtdcRspInfoField* info)
{
    AsterOrderActionReport snapshot;
    if (record)
    {
        AsterOrderAction action;
        action.setInvestUnitId(field(record->InvestUnitID));
        action.setExchangeCode(field(record->ExchangeID));
        action.setNativeInstrumentCode(field(record->InstrumentID));
        action.setOrderRef(field(record->OrderRef));
        action.setOrderSysId(field(record->OrderSysID));
        action.setFrontId(record->FrontID);
        action.setSessionId(record->SessionID);
        action.setOrderActionRef(record->OrderActionRef);
        switch (record->ActionFlag)
        {
        case THOST_FTDC_AF_Delete: action.setActionFlag(Aster::ActionFlag::Delete); break;
        case THOST_FTDC_AF_Modify: action.setActionFlag(Aster::ActionFlag::Modify); break;
        default: action.setActionFlag(Aster::ActionFlag::Unknown); break;
        }
        action.setLimitPrice(number(record->LimitPrice));
        action.setVolumeChange(record->VolumeChange);
        action.setMemo(field(record->OrderMemo));
        action.setMacAddress(field(record->MacAddress));
        action.setIpAddress(field(record->IPAddress));
        action.setSessionRequestSequence(record->SessionReqSeq);
        snapshot.setAction(action);
        snapshot.setRequestId(record->RequestID);
        snapshot.setOrderLocalId(field(record->OrderLocalID));
        snapshot.setActionLocalId(field(record->ActionLocalID));
        snapshot.setActionDate(AsterDate::fromString(field(record->ActionDate)));
        snapshot.setActionTime(AsterTime::fromString(field(record->ActionTime)));
        switch (record->OrderActionStatus)
        {
        case THOST_FTDC_OAS_Submitted: snapshot.setStatus(AsterOrderActionReport::Status::Submitted); break;
        case THOST_FTDC_OAS_Accepted: snapshot.setStatus(AsterOrderActionReport::Status::Accepted); break;
        case THOST_FTDC_OAS_Rejected: snapshot.setStatus(AsterOrderActionReport::Status::Rejected); break;
        default: snapshot.setStatus(AsterOrderActionReport::Status::Unknown); break;
        }
        snapshot.setStatusMessage(decode(record->StatusMsg));
    }
    m_eventEngine->post(AsterTd::ErrRtnOrderActionEvent(
        std::move(snapshot), record != nullptr, responseError(info), record ? record->RequestID : 0));
}

void AsterTdApi::OnRspUserPasswordUpdate(
        CThostFtdcUserPasswordUpdateField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::UserPasswordUpdate snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.userId = field(record->UserID);
    }
    m_eventEngine->post(AsterTd::RspUserPasswordUpdateEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspTradingAccountPasswordUpdate(
        CThostFtdcTradingAccountPasswordUpdateField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::TradingAccountPasswordUpdate snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.accountId = field(record->AccountID);
        snapshot.currencyId = field(record->CurrencyID);
    }
    m_eventEngine->post(AsterTd::RspTradingAccountPasswordUpdateEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspUserAuthMethod(
        CThostFtdcRspUserAuthMethodField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::RspUserAuthMethod snapshot;
    if (record)
    {
        snapshot.usableAuthMethod = record->UsableAuthMethod;
    }
    m_eventEngine->post(AsterTd::RspUserAuthMethodEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspGenUserCaptcha(
        CThostFtdcRspGenUserCaptchaField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::RspGenUserCaptcha snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.userId = field(record->UserID);
        if (record->CaptchaInfoLen > 0 && static_cast<std::size_t>(record->CaptchaInfoLen) <= sizeof(record->CaptchaInfo))
        {
            snapshot.captchaInfo.assign(record->CaptchaInfo, record->CaptchaInfo + record->CaptchaInfoLen);
        }
    }
    m_eventEngine->post(AsterTd::RspGenUserCaptchaEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspGenUserText(
        CThostFtdcRspGenUserTextField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::RspGenUserText snapshot;
    if (record)
    {
        snapshot.userTextSeq = record->UserTextSeq;
    }
    m_eventEngine->post(AsterTd::RspGenUserTextEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspParkedOrderInsert(
        CThostFtdcParkedOrderField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::ParkedOrder snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.orderRef = field(record->OrderRef);
        snapshot.userId = field(record->UserID);
        snapshot.orderPriceType = static_cast<AsterTd::Codes::OrderPriceType>(record->OrderPriceType);
        snapshot.direction = static_cast<AsterTd::Codes::Direction>(record->Direction);
        snapshot.combOffsetFlag = field(record->CombOffsetFlag);
        snapshot.combHedgeFlag = field(record->CombHedgeFlag);
        snapshot.limitPrice = number(record->LimitPrice);
        snapshot.volumeTotalOriginal = record->VolumeTotalOriginal;
        snapshot.timeCondition = static_cast<AsterTd::Codes::TimeCondition>(record->TimeCondition);
        snapshot.gtdDate = AsterDate::fromString(field(record->GTDDate));
        snapshot.volumeCondition = static_cast<AsterTd::Codes::VolumeCondition>(record->VolumeCondition);
        snapshot.minVolume = record->MinVolume;
        snapshot.contingentCondition = static_cast<AsterTd::Codes::ContingentCondition>(record->ContingentCondition);
        snapshot.stopPrice = number(record->StopPrice);
        snapshot.forceCloseReason = static_cast<AsterTd::Codes::ForceCloseReason>(record->ForceCloseReason);
        snapshot.isAutoSuspend = record->IsAutoSuspend;
        snapshot.businessUnit = field(record->BusinessUnit);
        snapshot.requestId = record->RequestID;
        snapshot.userForceClose = record->UserForceClose;
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.parkedOrderId = field(record->ParkedOrderID);
        snapshot.userType = static_cast<AsterTd::Codes::UserType>(record->UserType);
        snapshot.status = static_cast<AsterTd::Codes::ParkedOrderStatus>(record->Status);
        snapshot.errorId = record->ErrorID;
        snapshot.errorMsg = decode(record->ErrorMsg);
        snapshot.isSwapOrder = record->IsSwapOrder;
        snapshot.accountId = field(record->AccountID);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.clientId = field(record->ClientID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.ipAddress = field(record->IPAddress);
    }
    m_eventEngine->post(AsterTd::RspParkedOrderInsertEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspParkedOrderAction(
        CThostFtdcParkedOrderActionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::ParkedOrderAction snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.orderActionRef = record->OrderActionRef;
        snapshot.orderRef = field(record->OrderRef);
        snapshot.requestId = record->RequestID;
        snapshot.frontId = record->FrontID;
        snapshot.sessionId = record->SessionID;
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.orderSysId = field(record->OrderSysID);
        snapshot.actionFlag = static_cast<AsterTd::Codes::ActionFlag>(record->ActionFlag);
        snapshot.limitPrice = number(record->LimitPrice);
        snapshot.volumeChange = record->VolumeChange;
        snapshot.userId = field(record->UserID);
        snapshot.parkedOrderActionId = field(record->ParkedOrderActionID);
        snapshot.userType = static_cast<AsterTd::Codes::UserType>(record->UserType);
        snapshot.status = static_cast<AsterTd::Codes::ParkedOrderStatus>(record->Status);
        snapshot.errorId = record->ErrorID;
        snapshot.errorMsg = decode(record->ErrorMsg);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.ipAddress = field(record->IPAddress);
    }
    m_eventEngine->post(AsterTd::RspParkedOrderActionEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryMaxOrderVolume(
        CThostFtdcQryMaxOrderVolumeField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::QryMaxOrderVolume snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.direction = static_cast<AsterTd::Codes::Direction>(record->Direction);
        snapshot.offsetFlag = static_cast<AsterTd::Codes::OffsetFlag>(record->OffsetFlag);
        snapshot.hedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->HedgeFlag);
        snapshot.maxVolume = record->MaxVolume;
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.instrumentId = field(record->InstrumentID);
    }
    m_eventEngine->post(AsterTd::RspQryMaxOrderVolumeEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspRemoveParkedOrder(
        CThostFtdcRemoveParkedOrderField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::RemoveParkedOrder snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.parkedOrderId = field(record->ParkedOrderID);
        snapshot.investUnitId = field(record->InvestUnitID);
    }
    m_eventEngine->post(AsterTd::RspRemoveParkedOrderEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspRemoveParkedOrderAction(
        CThostFtdcRemoveParkedOrderActionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::RemoveParkedOrderAction snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.parkedOrderActionId = field(record->ParkedOrderActionID);
        snapshot.investUnitId = field(record->InvestUnitID);
    }
    m_eventEngine->post(AsterTd::RspRemoveParkedOrderActionEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspExecOrderInsert(
        CThostFtdcInputExecOrderField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::InputExecOrder snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.execOrderRef = field(record->ExecOrderRef);
        snapshot.userId = field(record->UserID);
        snapshot.volume = record->Volume;
        snapshot.requestId = record->RequestID;
        snapshot.businessUnit = field(record->BusinessUnit);
        snapshot.offsetFlag = static_cast<AsterTd::Codes::OffsetFlag>(record->OffsetFlag);
        snapshot.hedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->HedgeFlag);
        snapshot.actionType = static_cast<AsterTd::Codes::ActionType>(record->ActionType);
        snapshot.posiDirection = static_cast<AsterTd::Codes::PosiDirection>(record->PosiDirection);
        snapshot.reservePositionFlag = static_cast<AsterTd::Codes::ExecOrderPositionFlag>(record->ReservePositionFlag);
        snapshot.closeFlag = static_cast<AsterTd::Codes::ExecOrderCloseFlag>(record->CloseFlag);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.accountId = field(record->AccountID);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.clientId = field(record->ClientID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.ipAddress = field(record->IPAddress);
    }
    m_eventEngine->post(AsterTd::RspExecOrderInsertEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspExecOrderAction(
        CThostFtdcInputExecOrderActionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::InputExecOrderAction snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.execOrderActionRef = record->ExecOrderActionRef;
        snapshot.execOrderRef = field(record->ExecOrderRef);
        snapshot.requestId = record->RequestID;
        snapshot.frontId = record->FrontID;
        snapshot.sessionId = record->SessionID;
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.execOrderSysId = field(record->ExecOrderSysID);
        snapshot.actionFlag = static_cast<AsterTd::Codes::ActionFlag>(record->ActionFlag);
        snapshot.userId = field(record->UserID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.ipAddress = field(record->IPAddress);
    }
    m_eventEngine->post(AsterTd::RspExecOrderActionEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspForQuoteInsert(
        CThostFtdcInputForQuoteField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::InputForQuote snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.forQuoteRef = field(record->ForQuoteRef);
        snapshot.userId = field(record->UserID);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.ipAddress = field(record->IPAddress);
    }
    m_eventEngine->post(AsterTd::RspForQuoteInsertEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQuoteInsert(
        CThostFtdcInputQuoteField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::InputQuote snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.quoteRef = field(record->QuoteRef);
        snapshot.userId = field(record->UserID);
        snapshot.askPrice = number(record->AskPrice);
        snapshot.bidPrice = number(record->BidPrice);
        snapshot.askVolume = record->AskVolume;
        snapshot.bidVolume = record->BidVolume;
        snapshot.requestId = record->RequestID;
        snapshot.businessUnit = field(record->BusinessUnit);
        snapshot.askOffsetFlag = static_cast<AsterTd::Codes::OffsetFlag>(record->AskOffsetFlag);
        snapshot.bidOffsetFlag = static_cast<AsterTd::Codes::OffsetFlag>(record->BidOffsetFlag);
        snapshot.askHedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->AskHedgeFlag);
        snapshot.bidHedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->BidHedgeFlag);
        snapshot.askOrderRef = field(record->AskOrderRef);
        snapshot.bidOrderRef = field(record->BidOrderRef);
        snapshot.forQuoteSysId = field(record->ForQuoteSysID);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.clientId = field(record->ClientID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.ipAddress = field(record->IPAddress);
        snapshot.replaceSysId = field(record->ReplaceSysID);
        snapshot.timeCondition = static_cast<AsterTd::Codes::TimeCondition>(record->TimeCondition);
        snapshot.orderMemo = field(record->OrderMemo);
        snapshot.sessionReqSeq = record->SessionReqSeq;
    }
    m_eventEngine->post(AsterTd::RspQuoteInsertEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQuoteAction(
        CThostFtdcInputQuoteActionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::InputQuoteAction snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.quoteActionRef = record->QuoteActionRef;
        snapshot.quoteRef = field(record->QuoteRef);
        snapshot.requestId = record->RequestID;
        snapshot.frontId = record->FrontID;
        snapshot.sessionId = record->SessionID;
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.quoteSysId = field(record->QuoteSysID);
        snapshot.actionFlag = static_cast<AsterTd::Codes::ActionFlag>(record->ActionFlag);
        snapshot.userId = field(record->UserID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.clientId = field(record->ClientID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.ipAddress = field(record->IPAddress);
        snapshot.orderMemo = field(record->OrderMemo);
        snapshot.sessionReqSeq = record->SessionReqSeq;
    }
    m_eventEngine->post(AsterTd::RspQuoteActionEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspBatchOrderAction(
        CThostFtdcInputBatchOrderActionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::InputBatchOrderAction snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.orderActionRef = record->OrderActionRef;
        snapshot.requestId = record->RequestID;
        snapshot.frontId = record->FrontID;
        snapshot.sessionId = record->SessionID;
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.userId = field(record->UserID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.ipAddress = field(record->IPAddress);
    }
    m_eventEngine->post(AsterTd::RspBatchOrderActionEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspOptionSelfCloseInsert(
        CThostFtdcInputOptionSelfCloseField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::InputOptionSelfClose snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.optionSelfCloseRef = field(record->OptionSelfCloseRef);
        snapshot.userId = field(record->UserID);
        snapshot.volume = record->Volume;
        snapshot.requestId = record->RequestID;
        snapshot.businessUnit = field(record->BusinessUnit);
        snapshot.hedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->HedgeFlag);
        snapshot.optSelfCloseFlag = static_cast<AsterTd::Codes::OptSelfCloseFlag>(record->OptSelfCloseFlag);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.accountId = field(record->AccountID);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.clientId = field(record->ClientID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.ipAddress = field(record->IPAddress);
    }
    m_eventEngine->post(AsterTd::RspOptionSelfCloseInsertEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspOptionSelfCloseAction(
        CThostFtdcInputOptionSelfCloseActionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::InputOptionSelfCloseAction snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.optionSelfCloseActionRef = record->OptionSelfCloseActionRef;
        snapshot.optionSelfCloseRef = field(record->OptionSelfCloseRef);
        snapshot.requestId = record->RequestID;
        snapshot.frontId = record->FrontID;
        snapshot.sessionId = record->SessionID;
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.optionSelfCloseSysId = field(record->OptionSelfCloseSysID);
        snapshot.actionFlag = static_cast<AsterTd::Codes::ActionFlag>(record->ActionFlag);
        snapshot.userId = field(record->UserID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.ipAddress = field(record->IPAddress);
    }
    m_eventEngine->post(AsterTd::RspOptionSelfCloseActionEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspCombActionInsert(
        CThostFtdcInputCombActionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::InputCombAction snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.combActionRef = field(record->CombActionRef);
        snapshot.userId = field(record->UserID);
        snapshot.direction = static_cast<AsterTd::Codes::Direction>(record->Direction);
        snapshot.volume = record->Volume;
        snapshot.combDirection = static_cast<AsterTd::Codes::CombDirection>(record->CombDirection);
        snapshot.hedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->HedgeFlag);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.frontId = record->FrontID;
        snapshot.sessionId = record->SessionID;
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.ipAddress = field(record->IPAddress);
    }
    m_eventEngine->post(AsterTd::RspCombActionInsertEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryInvestor(
        CThostFtdcInvestorField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterInvestor snapshot;
    if (record)
    {
        snapshot.setBrokerId(field(record->BrokerID));
        snapshot.setInvestorId(field(record->InvestorID));
        snapshot.setInvestorGroupId(field(record->InvestorGroupID));
        switch (record->IdentifiedCardType)
        {
        case THOST_FTDC_ICT_EID: snapshot.setIdCardType(Aster::IdCardType::OrganizationCode); break;
        case THOST_FTDC_ICT_IDCard: snapshot.setIdCardType(Aster::IdCardType::IdCard); break;
        case THOST_FTDC_ICT_OfficerIDCard: snapshot.setIdCardType(Aster::IdCardType::OfficerIdCard); break;
        case THOST_FTDC_ICT_PoliceIDCard: snapshot.setIdCardType(Aster::IdCardType::PoliceIdCard); break;
        case THOST_FTDC_ICT_SoldierIDCard: snapshot.setIdCardType(Aster::IdCardType::SoldierIdCard); break;
        case THOST_FTDC_ICT_HouseholdRegister: snapshot.setIdCardType(Aster::IdCardType::HouseholdRegister); break;
        case THOST_FTDC_ICT_Passport: snapshot.setIdCardType(Aster::IdCardType::Passport); break;
        case THOST_FTDC_ICT_TaiwanCompatriotIDCard: snapshot.setIdCardType(Aster::IdCardType::TaiwanCompatriotIdCard); break;
        case THOST_FTDC_ICT_HomeComingCard: snapshot.setIdCardType(Aster::IdCardType::HomeComingCard); break;
        case THOST_FTDC_ICT_LicenseNo: snapshot.setIdCardType(Aster::IdCardType::LicenseNumber); break;
        case THOST_FTDC_ICT_TaxNo: snapshot.setIdCardType(Aster::IdCardType::TaxNumber); break;
        case THOST_FTDC_ICT_HMMainlandTravelPermit: snapshot.setIdCardType(Aster::IdCardType::HongKongMacaoTravelPermit); break;
        case THOST_FTDC_ICT_TwMainlandTravelPermit: snapshot.setIdCardType(Aster::IdCardType::TaiwanTravelPermit); break;
        case THOST_FTDC_ICT_DrivingLicense: snapshot.setIdCardType(Aster::IdCardType::DrivingLicense); break;
        case THOST_FTDC_ICT_SocialID: snapshot.setIdCardType(Aster::IdCardType::SocialId); break;
        case THOST_FTDC_ICT_LocalID: snapshot.setIdCardType(Aster::IdCardType::LocalId); break;
        case THOST_FTDC_ICT_BusinessRegistration: snapshot.setIdCardType(Aster::IdCardType::BusinessRegistration); break;
        case THOST_FTDC_ICT_HKMCIDCard: snapshot.setIdCardType(Aster::IdCardType::HongKongMacaoIdCard); break;
        case THOST_FTDC_ICT_AccountsPermits: snapshot.setIdCardType(Aster::IdCardType::AccountPermit); break;
        case THOST_FTDC_ICT_FrgPrmtRdCard: snapshot.setIdCardType(Aster::IdCardType::ForeignPermanentResident); break;
        case THOST_FTDC_ICT_CptMngPrdLetter: snapshot.setIdCardType(Aster::IdCardType::AssetManagementRegistration); break;
        case THOST_FTDC_ICT_HKMCTwResidencePermit: snapshot.setIdCardType(Aster::IdCardType::ResidencePermit); break;
        case THOST_FTDC_ICT_UniformSocialCreditCode: snapshot.setIdCardType(Aster::IdCardType::UnifiedSocialCreditCode); break;
        case THOST_FTDC_ICT_CorporationCertNo: snapshot.setIdCardType(Aster::IdCardType::CorporateCertificate); break;
        case THOST_FTDC_ICT_OtherCard: snapshot.setIdCardType(Aster::IdCardType::Other); break;
        }
        snapshot.setActive(record->IsActive != 0);
        snapshot.setOpenDate(AsterDate::fromString(field(record->OpenDate)));
        snapshot.setCommissionModelId(field(record->CommModelID));
        snapshot.setMarginModelId(field(record->MarginModelID));
        snapshot.setOrderFrequencyControlled(record->IsOrderFreq == THOST_FTDC_EBL_True);
        snapshot.setOpenVolumeLimited(record->IsOpenVolLimit == THOST_FTDC_EBL_True);
    }
    m_eventEngine->post(AsterTd::RspQryInvestorEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryTradingCode(
        CThostFtdcTradingCodeField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::TradingCode snapshot;
    if (record)
    {
        snapshot.investorId = field(record->InvestorID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.clientId = field(record->ClientID);
        snapshot.isActive = record->IsActive;
        snapshot.clientIdType = static_cast<AsterTd::Codes::ClientIDType>(record->ClientIDType);
        snapshot.branchId = field(record->BranchID);
        snapshot.bizType = static_cast<AsterTd::Codes::BizType>(record->BizType);
        snapshot.investUnitId = field(record->InvestUnitID);
    }
    m_eventEngine->post(AsterTd::RspQryTradingCodeEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryInstrumentMarginRate(
        CThostFtdcInstrumentMarginRateField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::InstrumentMarginRate snapshot;
    if (record)
    {
        snapshot.investorRange = static_cast<AsterTd::Codes::InvestorRange>(record->InvestorRange);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.hedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->HedgeFlag);
        snapshot.longMarginRatioByMoney = number(record->LongMarginRatioByMoney);
        snapshot.longMarginRatioByVolume = number(record->LongMarginRatioByVolume);
        snapshot.shortMarginRatioByMoney = number(record->ShortMarginRatioByMoney);
        snapshot.shortMarginRatioByVolume = number(record->ShortMarginRatioByVolume);
        snapshot.isRelative = record->IsRelative;
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.instrumentId = field(record->InstrumentID);
    }
    m_eventEngine->post(AsterTd::RspQryInstrumentMarginRateEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryInstrumentCommissionRate(
        CThostFtdcInstrumentCommissionRateField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::InstrumentCommissionRate snapshot;
    if (record)
    {
        snapshot.investorRange = static_cast<AsterTd::Codes::InvestorRange>(record->InvestorRange);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.openRatioByMoney = number(record->OpenRatioByMoney);
        snapshot.openRatioByVolume = number(record->OpenRatioByVolume);
        snapshot.closeRatioByMoney = number(record->CloseRatioByMoney);
        snapshot.closeRatioByVolume = number(record->CloseRatioByVolume);
        snapshot.closeTodayRatioByMoney = number(record->CloseTodayRatioByMoney);
        snapshot.closeTodayRatioByVolume = number(record->CloseTodayRatioByVolume);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.bizType = static_cast<AsterTd::Codes::BizType>(record->BizType);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.instrumentId = field(record->InstrumentID);
    }
    m_eventEngine->post(AsterTd::RspQryInstrumentCommissionRateEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryExchange(
        CThostFtdcExchangeField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::Exchange snapshot;
    if (record)
    {
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.exchangeName = decode(record->ExchangeName);
        snapshot.exchangeProperty = static_cast<AsterTd::Codes::ExchangeProperty>(record->ExchangeProperty);
    }
    m_eventEngine->post(AsterTd::RspQryExchangeEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryProduct(
        CThostFtdcProductField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::Product snapshot;
    if (record)
    {
        snapshot.productName = decode(record->ProductName);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.productClass = static_cast<AsterTd::Codes::ProductClass>(record->ProductClass);
        snapshot.volumeMultiple = record->VolumeMultiple;
        snapshot.priceTick = number(record->PriceTick);
        snapshot.maxMarketOrderVolume = record->MaxMarketOrderVolume;
        snapshot.minMarketOrderVolume = record->MinMarketOrderVolume;
        snapshot.maxLimitOrderVolume = record->MaxLimitOrderVolume;
        snapshot.minLimitOrderVolume = record->MinLimitOrderVolume;
        snapshot.positionType = static_cast<AsterTd::Codes::PositionType>(record->PositionType);
        snapshot.positionDateType = static_cast<AsterTd::Codes::PositionDateType>(record->PositionDateType);
        snapshot.closeDealType = static_cast<AsterTd::Codes::CloseDealType>(record->CloseDealType);
        snapshot.tradeCurrencyId = field(record->TradeCurrencyID);
        snapshot.mortgageFundUseRange = static_cast<AsterTd::Codes::MortgageFundUseRange>(record->MortgageFundUseRange);
        snapshot.underlyingMultiple = number(record->UnderlyingMultiple);
        snapshot.productId = field(record->ProductID);
        snapshot.exchangeProductId = field(record->ExchangeProductID);
        snapshot.openLimitControlLevel = static_cast<AsterTd::Codes::OpenLimitControlLevel>(record->OpenLimitControlLevel);
        snapshot.orderFreqControlLevel = static_cast<AsterTd::Codes::OrderFreqControlLevel>(record->OrderFreqControlLevel);
    }
    m_eventEngine->post(AsterTd::RspQryProductEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryInstrument(
        CThostFtdcInstrumentField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::Instrument snapshot;
    if (record)
    {
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.instrumentName = decode(record->InstrumentName);
        snapshot.productClass = static_cast<AsterTd::Codes::ProductClass>(record->ProductClass);
        snapshot.deliveryYear = record->DeliveryYear;
        snapshot.deliveryMonth = record->DeliveryMonth;
        snapshot.maxMarketOrderVolume = record->MaxMarketOrderVolume;
        snapshot.minMarketOrderVolume = record->MinMarketOrderVolume;
        snapshot.maxLimitOrderVolume = record->MaxLimitOrderVolume;
        snapshot.minLimitOrderVolume = record->MinLimitOrderVolume;
        snapshot.volumeMultiple = record->VolumeMultiple;
        snapshot.priceTick = number(record->PriceTick);
        snapshot.createDate = AsterDate::fromString(field(record->CreateDate));
        snapshot.openDate = AsterDate::fromString(field(record->OpenDate));
        snapshot.expireDate = AsterDate::fromString(field(record->ExpireDate));
        snapshot.startDelivDate = AsterDate::fromString(field(record->StartDelivDate));
        snapshot.endDelivDate = AsterDate::fromString(field(record->EndDelivDate));
        snapshot.instLifePhase = static_cast<AsterTd::Codes::InstLifePhase>(record->InstLifePhase);
        snapshot.isTrading = record->IsTrading;
        snapshot.positionType = static_cast<AsterTd::Codes::PositionType>(record->PositionType);
        snapshot.positionDateType = static_cast<AsterTd::Codes::PositionDateType>(record->PositionDateType);
        snapshot.longMarginRatio = number(record->LongMarginRatio);
        snapshot.shortMarginRatio = number(record->ShortMarginRatio);
        snapshot.maxMarginSideAlgorithm = static_cast<AsterTd::Codes::MaxMarginSideAlgorithm>(record->MaxMarginSideAlgorithm);
        snapshot.strikePrice = number(record->StrikePrice);
        snapshot.optionsType = static_cast<AsterTd::Codes::OptionsType>(record->OptionsType);
        snapshot.underlyingMultiple = number(record->UnderlyingMultiple);
        snapshot.combinationType = static_cast<AsterTd::Codes::CombinationType>(record->CombinationType);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.exchangeInstId = field(record->ExchangeInstID);
        snapshot.productId = field(record->ProductID);
        snapshot.underlyingInstrId = field(record->UnderlyingInstrID);
    }
    m_eventEngine->post(AsterTd::RspQryInstrumentEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryDepthMarketData(
        CThostFtdcDepthMarketDataField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::DepthMarketData snapshot;
    if (record)
    {
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.lastPrice = number(record->LastPrice);
        snapshot.preSettlementPrice = number(record->PreSettlementPrice);
        snapshot.preClosePrice = number(record->PreClosePrice);
        snapshot.preOpenInterest = number(record->PreOpenInterest);
        snapshot.openPrice = number(record->OpenPrice);
        snapshot.highestPrice = number(record->HighestPrice);
        snapshot.lowestPrice = number(record->LowestPrice);
        snapshot.volume = record->Volume;
        snapshot.turnover = number(record->Turnover);
        snapshot.openInterest = number(record->OpenInterest);
        snapshot.closePrice = number(record->ClosePrice);
        snapshot.settlementPrice = number(record->SettlementPrice);
        snapshot.upperLimitPrice = number(record->UpperLimitPrice);
        snapshot.lowerLimitPrice = number(record->LowerLimitPrice);
        snapshot.preDelta = number(record->PreDelta);
        snapshot.currDelta = number(record->CurrDelta);
        snapshot.updateTime = AsterTime::fromString(field(record->UpdateTime));
        snapshot.updateMillisec = record->UpdateMillisec;
        snapshot.bidPrice1 = number(record->BidPrice1);
        snapshot.bidVolume1 = record->BidVolume1;
        snapshot.askPrice1 = number(record->AskPrice1);
        snapshot.askVolume1 = record->AskVolume1;
        snapshot.bidPrice2 = number(record->BidPrice2);
        snapshot.bidVolume2 = record->BidVolume2;
        snapshot.askPrice2 = number(record->AskPrice2);
        snapshot.askVolume2 = record->AskVolume2;
        snapshot.bidPrice3 = number(record->BidPrice3);
        snapshot.bidVolume3 = record->BidVolume3;
        snapshot.askPrice3 = number(record->AskPrice3);
        snapshot.askVolume3 = record->AskVolume3;
        snapshot.bidPrice4 = number(record->BidPrice4);
        snapshot.bidVolume4 = record->BidVolume4;
        snapshot.askPrice4 = number(record->AskPrice4);
        snapshot.askVolume4 = record->AskVolume4;
        snapshot.bidPrice5 = number(record->BidPrice5);
        snapshot.bidVolume5 = record->BidVolume5;
        snapshot.askPrice5 = number(record->AskPrice5);
        snapshot.askVolume5 = record->AskVolume5;
        snapshot.averagePrice = number(record->AveragePrice);
        snapshot.actionDay = AsterDate::fromString(field(record->ActionDay));
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.exchangeInstId = field(record->ExchangeInstID);
        snapshot.bandingUpperPrice = number(record->BandingUpperPrice);
        snapshot.bandingLowerPrice = number(record->BandingLowerPrice);
    }
    m_eventEngine->post(AsterTd::RspQryDepthMarketDataEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryTraderOffer(
        CThostFtdcTraderOfferField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::TraderOffer snapshot;
    if (record)
    {
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.traderId = field(record->TraderID);
        snapshot.participantId = field(record->ParticipantID);
        snapshot.installId = record->InstallID;
        snapshot.orderLocalId = field(record->OrderLocalID);
        snapshot.traderConnectStatus = static_cast<AsterTd::Codes::TraderConnectStatus>(record->TraderConnectStatus);
        snapshot.connectRequestDate = AsterDate::fromString(field(record->ConnectRequestDate));
        snapshot.connectRequestTime = AsterTime::fromString(field(record->ConnectRequestTime));
        snapshot.lastReportDate = AsterDate::fromString(field(record->LastReportDate));
        snapshot.lastReportTime = AsterTime::fromString(field(record->LastReportTime));
        snapshot.connectDate = AsterDate::fromString(field(record->ConnectDate));
        snapshot.connectTime = AsterTime::fromString(field(record->ConnectTime));
        snapshot.startDate = AsterDate::fromString(field(record->StartDate));
        snapshot.startTime = AsterTime::fromString(field(record->StartTime));
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.brokerId = field(record->BrokerID);
        snapshot.maxTradeId = field(record->MaxTradeID);
        snapshot.maxOrderMessageReference = field(record->MaxOrderMessageReference);
        snapshot.orderCancelAlg = static_cast<AsterTd::Codes::OrderCancelAlg>(record->OrderCancelAlg);
    }
    m_eventEngine->post(AsterTd::RspQryTraderOfferEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryTransferBank(
        CThostFtdcTransferBankField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::TransferBank snapshot;
    if (record)
    {
        snapshot.bankId = field(record->BankID);
        snapshot.bankBrchId = field(record->BankBrchID);
        snapshot.bankName = decode(record->BankName);
        snapshot.isActive = record->IsActive;
    }
    m_eventEngine->post(AsterTd::RspQryTransferBankEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryNotice(
        CThostFtdcNoticeField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::Notice snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.content = decode(record->Content);
        snapshot.sequenceLabel = field(record->SequenceLabel);
    }
    m_eventEngine->post(AsterTd::RspQryNoticeEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryInvestorPositionCombineDetail(
        CThostFtdcInvestorPositionCombineDetailField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::InvestorPositionCombineDetail snapshot;
    if (record)
    {
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.openDate = AsterDate::fromString(field(record->OpenDate));
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.settlementId = record->SettlementID;
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.comTradeId = field(record->ComTradeID);
        snapshot.tradeId = field(record->TradeID);
        snapshot.hedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->HedgeFlag);
        snapshot.direction = static_cast<AsterTd::Codes::Direction>(record->Direction);
        snapshot.totalAmt = record->TotalAmt;
        snapshot.margin = number(record->Margin);
        snapshot.exchMargin = number(record->ExchMargin);
        snapshot.marginRateByMoney = number(record->MarginRateByMoney);
        snapshot.marginRateByVolume = number(record->MarginRateByVolume);
        snapshot.legId = record->LegID;
        snapshot.legMultiple = record->LegMultiple;
        snapshot.tradeGroupId = record->TradeGroupID;
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.combInstrumentId = field(record->CombInstrumentID);
    }
    m_eventEngine->post(AsterTd::RspQryInvestorPositionCombineDetailEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryCFMMCTradingAccountKey(
        CThostFtdcCFMMCTradingAccountKeyField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::CFMMCTradingAccountKey snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.participantId = field(record->ParticipantID);
        snapshot.accountId = field(record->AccountID);
        snapshot.keyId = record->KeyID;
    }
    m_eventEngine->post(AsterTd::RspQryCFMMCTradingAccountKeyEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryEWarrantOffset(
        CThostFtdcEWarrantOffsetField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::EWarrantOffset snapshot;
    if (record)
    {
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.direction = static_cast<AsterTd::Codes::Direction>(record->Direction);
        snapshot.hedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->HedgeFlag);
        snapshot.volume = record->Volume;
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.instrumentId = field(record->InstrumentID);
    }
    m_eventEngine->post(AsterTd::RspQryEWarrantOffsetEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryInvestorProductGroupMargin(
        CThostFtdcInvestorProductGroupMarginField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::InvestorProductGroupMargin snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.settlementId = record->SettlementID;
        snapshot.frozenMargin = number(record->FrozenMargin);
        snapshot.longFrozenMargin = number(record->LongFrozenMargin);
        snapshot.shortFrozenMargin = number(record->ShortFrozenMargin);
        snapshot.useMargin = number(record->UseMargin);
        snapshot.longUseMargin = number(record->LongUseMargin);
        snapshot.shortUseMargin = number(record->ShortUseMargin);
        snapshot.exchMargin = number(record->ExchMargin);
        snapshot.longExchMargin = number(record->LongExchMargin);
        snapshot.shortExchMargin = number(record->ShortExchMargin);
        snapshot.closeProfit = number(record->CloseProfit);
        snapshot.frozenCommission = number(record->FrozenCommission);
        snapshot.commission = number(record->Commission);
        snapshot.frozenCash = number(record->FrozenCash);
        snapshot.cashIn = number(record->CashIn);
        snapshot.positionProfit = number(record->PositionProfit);
        snapshot.offsetAmount = number(record->OffsetAmount);
        snapshot.longOffsetAmount = number(record->LongOffsetAmount);
        snapshot.shortOffsetAmount = number(record->ShortOffsetAmount);
        snapshot.exchOffsetAmount = number(record->ExchOffsetAmount);
        snapshot.longExchOffsetAmount = number(record->LongExchOffsetAmount);
        snapshot.shortExchOffsetAmount = number(record->ShortExchOffsetAmount);
        snapshot.hedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->HedgeFlag);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.productGroupId = field(record->ProductGroupID);
    }
    m_eventEngine->post(AsterTd::RspQryInvestorProductGroupMarginEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryExchangeMarginRate(
        CThostFtdcExchangeMarginRateField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::ExchangeMarginRate snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.hedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->HedgeFlag);
        snapshot.longMarginRatioByMoney = number(record->LongMarginRatioByMoney);
        snapshot.longMarginRatioByVolume = number(record->LongMarginRatioByVolume);
        snapshot.shortMarginRatioByMoney = number(record->ShortMarginRatioByMoney);
        snapshot.shortMarginRatioByVolume = number(record->ShortMarginRatioByVolume);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.instrumentId = field(record->InstrumentID);
    }
    m_eventEngine->post(AsterTd::RspQryExchangeMarginRateEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryExchangeMarginRateAdjust(
        CThostFtdcExchangeMarginRateAdjustField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::ExchangeMarginRateAdjust snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.hedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->HedgeFlag);
        snapshot.longMarginRatioByMoney = number(record->LongMarginRatioByMoney);
        snapshot.longMarginRatioByVolume = number(record->LongMarginRatioByVolume);
        snapshot.shortMarginRatioByMoney = number(record->ShortMarginRatioByMoney);
        snapshot.shortMarginRatioByVolume = number(record->ShortMarginRatioByVolume);
        snapshot.exchLongMarginRatioByMoney = number(record->ExchLongMarginRatioByMoney);
        snapshot.exchLongMarginRatioByVolume = number(record->ExchLongMarginRatioByVolume);
        snapshot.exchShortMarginRatioByMoney = number(record->ExchShortMarginRatioByMoney);
        snapshot.exchShortMarginRatioByVolume = number(record->ExchShortMarginRatioByVolume);
        snapshot.noLongMarginRatioByMoney = number(record->NoLongMarginRatioByMoney);
        snapshot.noLongMarginRatioByVolume = number(record->NoLongMarginRatioByVolume);
        snapshot.noShortMarginRatioByMoney = number(record->NoShortMarginRatioByMoney);
        snapshot.noShortMarginRatioByVolume = number(record->NoShortMarginRatioByVolume);
        snapshot.instrumentId = field(record->InstrumentID);
    }
    m_eventEngine->post(AsterTd::RspQryExchangeMarginRateAdjustEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryExchangeRate(
        CThostFtdcExchangeRateField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::ExchangeRate snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.fromCurrencyId = field(record->FromCurrencyID);
        snapshot.fromCurrencyUnit = number(record->FromCurrencyUnit);
        snapshot.toCurrencyId = field(record->ToCurrencyID);
        snapshot.exchangeRate = number(record->ExchangeRate);
    }
    m_eventEngine->post(AsterTd::RspQryExchangeRateEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQrySecAgentACIDMap(
        CThostFtdcSecAgentACIDMapField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::SecAgentACIDMap snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.userId = field(record->UserID);
        snapshot.accountId = field(record->AccountID);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.brokerSecAgentId = field(record->BrokerSecAgentID);
    }
    m_eventEngine->post(AsterTd::RspQrySecAgentACIDMapEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryProductExchRate(
        CThostFtdcProductExchRateField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::ProductExchRate snapshot;
    if (record)
    {
        snapshot.quoteCurrencyId = field(record->QuoteCurrencyID);
        snapshot.exchangeRate = number(record->ExchangeRate);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.productId = field(record->ProductID);
    }
    m_eventEngine->post(AsterTd::RspQryProductExchRateEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryProductGroup(
        CThostFtdcProductGroupField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::ProductGroup snapshot;
    if (record)
    {
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.productId = field(record->ProductID);
        snapshot.productGroupId = field(record->ProductGroupID);
    }
    m_eventEngine->post(AsterTd::RspQryProductGroupEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryMMInstrumentCommissionRate(
        CThostFtdcMMInstrumentCommissionRateField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::MMInstrumentCommissionRate snapshot;
    if (record)
    {
        snapshot.investorRange = static_cast<AsterTd::Codes::InvestorRange>(record->InvestorRange);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.openRatioByMoney = number(record->OpenRatioByMoney);
        snapshot.openRatioByVolume = number(record->OpenRatioByVolume);
        snapshot.closeRatioByMoney = number(record->CloseRatioByMoney);
        snapshot.closeRatioByVolume = number(record->CloseRatioByVolume);
        snapshot.closeTodayRatioByMoney = number(record->CloseTodayRatioByMoney);
        snapshot.closeTodayRatioByVolume = number(record->CloseTodayRatioByVolume);
        snapshot.instrumentId = field(record->InstrumentID);
    }
    m_eventEngine->post(AsterTd::RspQryMMInstrumentCommissionRateEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryMMOptionInstrCommRate(
        CThostFtdcMMOptionInstrCommRateField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::MMOptionInstrCommRate snapshot;
    if (record)
    {
        snapshot.investorRange = static_cast<AsterTd::Codes::InvestorRange>(record->InvestorRange);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.openRatioByMoney = number(record->OpenRatioByMoney);
        snapshot.openRatioByVolume = number(record->OpenRatioByVolume);
        snapshot.closeRatioByMoney = number(record->CloseRatioByMoney);
        snapshot.closeRatioByVolume = number(record->CloseRatioByVolume);
        snapshot.closeTodayRatioByMoney = number(record->CloseTodayRatioByMoney);
        snapshot.closeTodayRatioByVolume = number(record->CloseTodayRatioByVolume);
        snapshot.strikeRatioByMoney = number(record->StrikeRatioByMoney);
        snapshot.strikeRatioByVolume = number(record->StrikeRatioByVolume);
        snapshot.instrumentId = field(record->InstrumentID);
    }
    m_eventEngine->post(AsterTd::RspQryMMOptionInstrCommRateEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryInstrumentOrderCommRate(
        CThostFtdcInstrumentOrderCommRateField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::InstrumentOrderCommRate snapshot;
    if (record)
    {
        snapshot.investorRange = static_cast<AsterTd::Codes::InvestorRange>(record->InvestorRange);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.hedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->HedgeFlag);
        snapshot.orderCommByVolume = number(record->OrderCommByVolume);
        snapshot.orderActionCommByVolume = number(record->OrderActionCommByVolume);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.orderCommByTrade = number(record->OrderCommByTrade);
        snapshot.orderActionCommByTrade = number(record->OrderActionCommByTrade);
    }
    m_eventEngine->post(AsterTd::RspQryInstrumentOrderCommRateEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQrySecAgentTradingAccount(
        CThostFtdcTradingAccountField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterAccount snapshot;
    if (record)
    {
        snapshot.setBrokerId(field(record->BrokerID));
        snapshot.setAccountId(field(record->AccountID));
        snapshot.setCurrency(field(record->CurrencyID));
        switch (record->BizType)
        {
        case THOST_FTDC_BZTP_Future: snapshot.setBusinessType(Aster::BusinessType::Futures); break;
        case THOST_FTDC_BZTP_Stock: snapshot.setBusinessType(Aster::BusinessType::Stock); break;
        default: snapshot.setBusinessType(Aster::BusinessType::Unknown); break;
        }
        snapshot.setPreviousMortgage(number(record->PreMortgage));
        snapshot.setPreviousCredit(number(record->PreCredit));
        snapshot.setPreviousDeposit(number(record->PreDeposit));
        snapshot.setPreviousBalance(number(record->PreBalance));
        snapshot.setPreviousMargin(number(record->PreMargin));
        snapshot.setBalance(number(record->Balance));
        snapshot.setAvailable(number(record->Available));
        snapshot.setWithdrawQuota(number(record->WithdrawQuota));
        snapshot.setReserve(number(record->Reserve));
        snapshot.setReserveBalance(number(record->ReserveBalance));
        snapshot.setCredit(number(record->Credit));
        snapshot.setMortgage(number(record->Mortgage));
        snapshot.setDeposit(number(record->Deposit));
        snapshot.setWithdraw(number(record->Withdraw));
        snapshot.setInterestBase(number(record->InterestBase));
        snapshot.setInterest(number(record->Interest));
        snapshot.setCashIn(number(record->CashIn));
        snapshot.setMargin(number(record->CurrMargin));
        snapshot.setExchangeMargin(number(record->ExchangeMargin));
        snapshot.setDeliveryMargin(number(record->DeliveryMargin));
        snapshot.setExchangeDeliveryMargin(number(record->ExchangeDeliveryMargin));
        snapshot.setFrozenMargin(number(record->FrozenMargin));
        snapshot.setFrozenCash(number(record->FrozenCash));
        snapshot.setFrozenCommission(number(record->FrozenCommission));
        snapshot.setCommission(number(record->Commission));
        snapshot.setCloseProfit(number(record->CloseProfit));
        snapshot.setPositionProfit(number(record->PositionProfit));
        snapshot.setPreviousFundMortgageIn(number(record->PreFundMortgageIn));
        snapshot.setPreviousFundMortgageOut(number(record->PreFundMortgageOut));
        snapshot.setFundMortgageIn(number(record->FundMortgageIn));
        snapshot.setFundMortgageOut(number(record->FundMortgageOut));
        snapshot.setFundMortgageAvailable(number(record->FundMortgageAvailable));
        snapshot.setMortgageableFund(number(record->MortgageableFund));
        snapshot.setSpecialProductMargin(number(record->SpecProductMargin));
        snapshot.setSpecialProductFrozenMargin(number(record->SpecProductFrozenMargin));
        snapshot.setSpecialProductCommission(number(record->SpecProductCommission));
        snapshot.setSpecialProductFrozenCommission(number(record->SpecProductFrozenCommission));
        snapshot.setSpecialProductPositionProfit(number(record->SpecProductPositionProfit));
        snapshot.setSpecialProductCloseProfit(number(record->SpecProductCloseProfit));
        snapshot.setSpecialProductPositionProfitByAlgorithm(number(record->SpecProductPositionProfitByAlg));
        snapshot.setSpecialProductExchangeMargin(number(record->SpecProductExchangeMargin));
        snapshot.setFrozenSwap(number(record->FrozenSwap));
        snapshot.setRemainingSwap(number(record->RemainSwap));
        snapshot.setTradingDate(AsterDate::fromString(field(record->TradingDay)));
        snapshot.setSettlementId(record->SettlementID);
    }
    m_eventEngine->post(AsterTd::RspQrySecAgentTradingAccountEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQrySecAgentCheckMode(
        CThostFtdcSecAgentCheckModeField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::SecAgentCheckMode snapshot;
    if (record)
    {
        snapshot.investorId = field(record->InvestorID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.brokerSecAgentId = field(record->BrokerSecAgentID);
        snapshot.checkSelfAccount = record->CheckSelfAccount;
    }
    m_eventEngine->post(AsterTd::RspQrySecAgentCheckModeEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQrySecAgentTradeInfo(
        CThostFtdcSecAgentTradeInfoField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::SecAgentTradeInfo snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.brokerSecAgentId = field(record->BrokerSecAgentID);
        snapshot.investorId = field(record->InvestorID);
    }
    m_eventEngine->post(AsterTd::RspQrySecAgentTradeInfoEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryOptionInstrTradeCost(
        CThostFtdcOptionInstrTradeCostField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::OptionInstrTradeCost snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.hedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->HedgeFlag);
        snapshot.fixedMargin = number(record->FixedMargin);
        snapshot.miniMargin = number(record->MiniMargin);
        snapshot.royalty = number(record->Royalty);
        snapshot.exchFixedMargin = number(record->ExchFixedMargin);
        snapshot.exchMiniMargin = number(record->ExchMiniMargin);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.instrumentId = field(record->InstrumentID);
    }
    m_eventEngine->post(AsterTd::RspQryOptionInstrTradeCostEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryOptionInstrCommRate(
        CThostFtdcOptionInstrCommRateField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::OptionInstrCommRate snapshot;
    if (record)
    {
        snapshot.investorRange = static_cast<AsterTd::Codes::InvestorRange>(record->InvestorRange);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.openRatioByMoney = number(record->OpenRatioByMoney);
        snapshot.openRatioByVolume = number(record->OpenRatioByVolume);
        snapshot.closeRatioByMoney = number(record->CloseRatioByMoney);
        snapshot.closeRatioByVolume = number(record->CloseRatioByVolume);
        snapshot.closeTodayRatioByMoney = number(record->CloseTodayRatioByMoney);
        snapshot.closeTodayRatioByVolume = number(record->CloseTodayRatioByVolume);
        snapshot.strikeRatioByMoney = number(record->StrikeRatioByMoney);
        snapshot.strikeRatioByVolume = number(record->StrikeRatioByVolume);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.instrumentId = field(record->InstrumentID);
    }
    m_eventEngine->post(AsterTd::RspQryOptionInstrCommRateEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryExecOrder(
        CThostFtdcExecOrderField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::ExecOrder snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.execOrderRef = field(record->ExecOrderRef);
        snapshot.userId = field(record->UserID);
        snapshot.volume = record->Volume;
        snapshot.requestId = record->RequestID;
        snapshot.businessUnit = field(record->BusinessUnit);
        snapshot.offsetFlag = static_cast<AsterTd::Codes::OffsetFlag>(record->OffsetFlag);
        snapshot.hedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->HedgeFlag);
        snapshot.actionType = static_cast<AsterTd::Codes::ActionType>(record->ActionType);
        snapshot.posiDirection = static_cast<AsterTd::Codes::PosiDirection>(record->PosiDirection);
        snapshot.reservePositionFlag = static_cast<AsterTd::Codes::ExecOrderPositionFlag>(record->ReservePositionFlag);
        snapshot.closeFlag = static_cast<AsterTd::Codes::ExecOrderCloseFlag>(record->CloseFlag);
        snapshot.execOrderLocalId = field(record->ExecOrderLocalID);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.participantId = field(record->ParticipantID);
        snapshot.clientId = field(record->ClientID);
        snapshot.traderId = field(record->TraderID);
        snapshot.installId = record->InstallID;
        snapshot.orderSubmitStatus = static_cast<AsterTd::Codes::OrderSubmitStatus>(record->OrderSubmitStatus);
        snapshot.notifySequence = record->NotifySequence;
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.settlementId = record->SettlementID;
        snapshot.execOrderSysId = field(record->ExecOrderSysID);
        snapshot.insertDate = AsterDate::fromString(field(record->InsertDate));
        snapshot.insertTime = AsterTime::fromString(field(record->InsertTime));
        snapshot.cancelTime = AsterTime::fromString(field(record->CancelTime));
        snapshot.execResult = static_cast<AsterTd::Codes::ExecResult>(record->ExecResult);
        snapshot.clearingPartId = field(record->ClearingPartID);
        snapshot.sequenceNo = record->SequenceNo;
        snapshot.frontId = record->FrontID;
        snapshot.sessionId = record->SessionID;
        snapshot.userProductInfo = field(record->UserProductInfo);
        snapshot.statusMsg = decode(record->StatusMsg);
        snapshot.activeUserId = field(record->ActiveUserID);
        snapshot.brokerExecOrderSeq = record->BrokerExecOrderSeq;
        snapshot.branchId = field(record->BranchID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.accountId = field(record->AccountID);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.exchangeInstId = field(record->ExchangeInstID);
        snapshot.ipAddress = field(record->IPAddress);
    }
    m_eventEngine->post(AsterTd::RspQryExecOrderEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryForQuote(
        CThostFtdcForQuoteField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::ForQuote snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.forQuoteRef = field(record->ForQuoteRef);
        snapshot.userId = field(record->UserID);
        snapshot.forQuoteLocalId = field(record->ForQuoteLocalID);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.participantId = field(record->ParticipantID);
        snapshot.clientId = field(record->ClientID);
        snapshot.traderId = field(record->TraderID);
        snapshot.installId = record->InstallID;
        snapshot.insertDate = AsterDate::fromString(field(record->InsertDate));
        snapshot.insertTime = AsterTime::fromString(field(record->InsertTime));
        snapshot.forQuoteStatus = static_cast<AsterTd::Codes::ForQuoteStatus>(record->ForQuoteStatus);
        snapshot.frontId = record->FrontID;
        snapshot.sessionId = record->SessionID;
        snapshot.statusMsg = decode(record->StatusMsg);
        snapshot.activeUserId = field(record->ActiveUserID);
        snapshot.brokerForQutoSeq = record->BrokerForQutoSeq;
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.exchangeInstId = field(record->ExchangeInstID);
        snapshot.ipAddress = field(record->IPAddress);
    }
    m_eventEngine->post(AsterTd::RspQryForQuoteEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryQuote(
        CThostFtdcQuoteField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::Quote snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.quoteRef = field(record->QuoteRef);
        snapshot.userId = field(record->UserID);
        snapshot.askPrice = number(record->AskPrice);
        snapshot.bidPrice = number(record->BidPrice);
        snapshot.askVolume = record->AskVolume;
        snapshot.bidVolume = record->BidVolume;
        snapshot.requestId = record->RequestID;
        snapshot.businessUnit = field(record->BusinessUnit);
        snapshot.askOffsetFlag = static_cast<AsterTd::Codes::OffsetFlag>(record->AskOffsetFlag);
        snapshot.bidOffsetFlag = static_cast<AsterTd::Codes::OffsetFlag>(record->BidOffsetFlag);
        snapshot.askHedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->AskHedgeFlag);
        snapshot.bidHedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->BidHedgeFlag);
        snapshot.quoteLocalId = field(record->QuoteLocalID);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.participantId = field(record->ParticipantID);
        snapshot.clientId = field(record->ClientID);
        snapshot.traderId = field(record->TraderID);
        snapshot.installId = record->InstallID;
        snapshot.notifySequence = record->NotifySequence;
        snapshot.orderSubmitStatus = static_cast<AsterTd::Codes::OrderSubmitStatus>(record->OrderSubmitStatus);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.settlementId = record->SettlementID;
        snapshot.quoteSysId = field(record->QuoteSysID);
        snapshot.insertDate = AsterDate::fromString(field(record->InsertDate));
        snapshot.insertTime = AsterTime::fromString(field(record->InsertTime));
        snapshot.cancelTime = AsterTime::fromString(field(record->CancelTime));
        snapshot.quoteStatus = static_cast<AsterTd::Codes::OrderStatus>(record->QuoteStatus);
        snapshot.clearingPartId = field(record->ClearingPartID);
        snapshot.sequenceNo = record->SequenceNo;
        snapshot.askOrderSysId = field(record->AskOrderSysID);
        snapshot.bidOrderSysId = field(record->BidOrderSysID);
        snapshot.frontId = record->FrontID;
        snapshot.sessionId = record->SessionID;
        snapshot.userProductInfo = field(record->UserProductInfo);
        snapshot.statusMsg = decode(record->StatusMsg);
        snapshot.activeUserId = field(record->ActiveUserID);
        snapshot.brokerQuoteSeq = record->BrokerQuoteSeq;
        snapshot.askOrderRef = field(record->AskOrderRef);
        snapshot.bidOrderRef = field(record->BidOrderRef);
        snapshot.forQuoteSysId = field(record->ForQuoteSysID);
        snapshot.branchId = field(record->BranchID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.accountId = field(record->AccountID);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.exchangeInstId = field(record->ExchangeInstID);
        snapshot.ipAddress = field(record->IPAddress);
        snapshot.replaceSysId = field(record->ReplaceSysID);
        snapshot.timeCondition = static_cast<AsterTd::Codes::TimeCondition>(record->TimeCondition);
        snapshot.orderMemo = field(record->OrderMemo);
        snapshot.sessionReqSeq = record->SessionReqSeq;
    }
    m_eventEngine->post(AsterTd::RspQryQuoteEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryOptionSelfClose(
        CThostFtdcOptionSelfCloseField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::OptionSelfClose snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.optionSelfCloseRef = field(record->OptionSelfCloseRef);
        snapshot.userId = field(record->UserID);
        snapshot.volume = record->Volume;
        snapshot.requestId = record->RequestID;
        snapshot.businessUnit = field(record->BusinessUnit);
        snapshot.hedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->HedgeFlag);
        snapshot.optSelfCloseFlag = static_cast<AsterTd::Codes::OptSelfCloseFlag>(record->OptSelfCloseFlag);
        snapshot.optionSelfCloseLocalId = field(record->OptionSelfCloseLocalID);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.participantId = field(record->ParticipantID);
        snapshot.clientId = field(record->ClientID);
        snapshot.traderId = field(record->TraderID);
        snapshot.installId = record->InstallID;
        snapshot.orderSubmitStatus = static_cast<AsterTd::Codes::OrderSubmitStatus>(record->OrderSubmitStatus);
        snapshot.notifySequence = record->NotifySequence;
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.settlementId = record->SettlementID;
        snapshot.optionSelfCloseSysId = field(record->OptionSelfCloseSysID);
        snapshot.insertDate = AsterDate::fromString(field(record->InsertDate));
        snapshot.insertTime = AsterTime::fromString(field(record->InsertTime));
        snapshot.cancelTime = AsterTime::fromString(field(record->CancelTime));
        snapshot.execResult = static_cast<AsterTd::Codes::ExecResult>(record->ExecResult);
        snapshot.clearingPartId = field(record->ClearingPartID);
        snapshot.sequenceNo = record->SequenceNo;
        snapshot.frontId = record->FrontID;
        snapshot.sessionId = record->SessionID;
        snapshot.userProductInfo = field(record->UserProductInfo);
        snapshot.statusMsg = decode(record->StatusMsg);
        snapshot.activeUserId = field(record->ActiveUserID);
        snapshot.brokerOptionSelfCloseSeq = record->BrokerOptionSelfCloseSeq;
        snapshot.branchId = field(record->BranchID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.accountId = field(record->AccountID);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.exchangeInstId = field(record->ExchangeInstID);
        snapshot.ipAddress = field(record->IPAddress);
    }
    m_eventEngine->post(AsterTd::RspQryOptionSelfCloseEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryInvestUnit(
        CThostFtdcInvestUnitField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::InvestUnit snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.investorUnitName = decode(record->InvestorUnitName);
        snapshot.investorGroupId = field(record->InvestorGroupID);
        snapshot.commModelId = field(record->CommModelID);
        snapshot.marginModelId = field(record->MarginModelID);
        snapshot.accountId = field(record->AccountID);
        snapshot.currencyId = field(record->CurrencyID);
    }
    m_eventEngine->post(AsterTd::RspQryInvestUnitEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryCombInstrumentGuard(
        CThostFtdcCombInstrumentGuardField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::CombInstrumentGuard snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.guarantRatio = number(record->GuarantRatio);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.instrumentId = field(record->InstrumentID);
    }
    m_eventEngine->post(AsterTd::RspQryCombInstrumentGuardEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryCombAction(
        CThostFtdcCombActionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::CombAction snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.combActionRef = field(record->CombActionRef);
        snapshot.userId = field(record->UserID);
        snapshot.direction = static_cast<AsterTd::Codes::Direction>(record->Direction);
        snapshot.volume = record->Volume;
        snapshot.combDirection = static_cast<AsterTd::Codes::CombDirection>(record->CombDirection);
        snapshot.hedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->HedgeFlag);
        snapshot.actionLocalId = field(record->ActionLocalID);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.participantId = field(record->ParticipantID);
        snapshot.clientId = field(record->ClientID);
        snapshot.traderId = field(record->TraderID);
        snapshot.installId = record->InstallID;
        snapshot.actionStatus = static_cast<AsterTd::Codes::OrderActionStatus>(record->ActionStatus);
        snapshot.notifySequence = record->NotifySequence;
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.settlementId = record->SettlementID;
        snapshot.sequenceNo = record->SequenceNo;
        snapshot.frontId = record->FrontID;
        snapshot.sessionId = record->SessionID;
        snapshot.userProductInfo = field(record->UserProductInfo);
        snapshot.statusMsg = decode(record->StatusMsg);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.comTradeId = field(record->ComTradeID);
        snapshot.branchId = field(record->BranchID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.exchangeInstId = field(record->ExchangeInstID);
        snapshot.ipAddress = field(record->IPAddress);
    }
    m_eventEngine->post(AsterTd::RspQryCombActionEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryTransferSerial(
        CThostFtdcTransferSerialField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::TransferSerial snapshot;
    if (record)
    {
        snapshot.plateSerial = record->PlateSerial;
        snapshot.tradeDate = AsterDate::fromString(field(record->TradeDate));
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.tradeTime = AsterTime::fromString(field(record->TradeTime));
        snapshot.tradeCode = field(record->TradeCode);
        snapshot.sessionId = record->SessionID;
        snapshot.bankId = field(record->BankID);
        snapshot.bankBranchId = field(record->BankBranchID);
        snapshot.bankAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankAccType);
        snapshot.bankSerial = field(record->BankSerial);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.brokerBranchId = field(record->BrokerBranchID);
        snapshot.futureAccType = static_cast<AsterTd::Codes::FutureAccType>(record->FutureAccType);
        snapshot.accountId = field(record->AccountID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.futureSerial = record->FutureSerial;
        snapshot.idCardType = static_cast<AsterTd::Codes::IdCardType>(record->IdCardType);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.tradeAmount = number(record->TradeAmount);
        snapshot.custFee = number(record->CustFee);
        snapshot.brokerFee = number(record->BrokerFee);
        snapshot.availabilityFlag = static_cast<AsterTd::Codes::AvailabilityFlag>(record->AvailabilityFlag);
        snapshot.operatorCode = field(record->OperatorCode);
        snapshot.errorId = record->ErrorID;
        snapshot.errorMsg = decode(record->ErrorMsg);
    }
    m_eventEngine->post(AsterTd::RspQryTransferSerialEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryAccountregister(
        CThostFtdcAccountregisterField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::Accountregister snapshot;
    if (record)
    {
        snapshot.tradeDay = AsterDate::fromString(field(record->TradeDay));
        snapshot.bankId = field(record->BankID);
        snapshot.bankBranchId = field(record->BankBranchID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.brokerBranchId = field(record->BrokerBranchID);
        snapshot.accountId = field(record->AccountID);
        snapshot.idCardType = static_cast<AsterTd::Codes::IdCardType>(record->IdCardType);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.openOrDestroy = static_cast<AsterTd::Codes::OpenOrDestroy>(record->OpenOrDestroy);
        snapshot.regDate = AsterDate::fromString(field(record->RegDate));
        snapshot.outDate = AsterDate::fromString(field(record->OutDate));
        snapshot.tId = record->TID;
        snapshot.custType = static_cast<AsterTd::Codes::CustType>(record->CustType);
        snapshot.bankAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankAccType);
    }
    m_eventEngine->post(AsterTd::RspQryAccountregisterEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRtnInstrumentStatus(CThostFtdcInstrumentStatusField* record)
{
    AsterTd::InstrumentStatus snapshot;
    if (record)
    {
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.settlementGroupId = field(record->SettlementGroupID);
        snapshot.instrumentStatus = static_cast<AsterTd::Codes::InstrumentStatus>(record->InstrumentStatus);
        snapshot.tradingSegmentSN = record->TradingSegmentSN;
        snapshot.enterTime = AsterTime::fromString(field(record->EnterTime));
        snapshot.enterReason = static_cast<AsterTd::Codes::InstStatusEnterReason>(record->EnterReason);
        snapshot.exchangeInstId = field(record->ExchangeInstID);
        snapshot.instrumentId = field(record->InstrumentID);
    }
    m_eventEngine->post(AsterTd::RtnInstrumentStatusEvent(
        std::move(snapshot), record != nullptr));
}

void AsterTdApi::OnRtnBulletin(CThostFtdcBulletinField* record)
{
    AsterTd::Bulletin snapshot;
    if (record)
    {
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.bulletinId = record->BulletinID;
        snapshot.sequenceNo = record->SequenceNo;
        snapshot.newsType = field(record->NewsType);
        snapshot.newsUrgency = record->NewsUrgency;
        snapshot.sendTime = AsterTime::fromString(field(record->SendTime));
        snapshot.abstract = decode(record->Abstract);
        snapshot.comeFrom = decode(record->ComeFrom);
        snapshot.content = decode(record->Content);
        snapshot.urlLink = field(record->URLLink);
        snapshot.marketId = field(record->MarketID);
    }
    m_eventEngine->post(AsterTd::RtnBulletinEvent(
        std::move(snapshot), record != nullptr));
}

void AsterTdApi::OnRtnTradingNotice(CThostFtdcTradingNoticeInfoField* record)
{
    AsterTd::TradingNoticeInfo snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.sendTime = AsterTime::fromString(field(record->SendTime));
        snapshot.fieldContent = decode(record->FieldContent);
        snapshot.sequenceSeries = record->SequenceSeries;
        snapshot.sequenceNo = record->SequenceNo;
        snapshot.investUnitId = field(record->InvestUnitID);
    }
    m_eventEngine->post(AsterTd::RtnTradingNoticeEvent(
        std::move(snapshot), record != nullptr));
}

void AsterTdApi::OnRtnErrorConditionalOrder(CThostFtdcErrorConditionalOrderField* record)
{
    AsterTd::ErrorConditionalOrder snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.orderRef = field(record->OrderRef);
        snapshot.userId = field(record->UserID);
        snapshot.orderPriceType = static_cast<AsterTd::Codes::OrderPriceType>(record->OrderPriceType);
        snapshot.direction = static_cast<AsterTd::Codes::Direction>(record->Direction);
        snapshot.combOffsetFlag = field(record->CombOffsetFlag);
        snapshot.combHedgeFlag = field(record->CombHedgeFlag);
        snapshot.limitPrice = number(record->LimitPrice);
        snapshot.volumeTotalOriginal = record->VolumeTotalOriginal;
        snapshot.timeCondition = static_cast<AsterTd::Codes::TimeCondition>(record->TimeCondition);
        snapshot.gtdDate = AsterDate::fromString(field(record->GTDDate));
        snapshot.volumeCondition = static_cast<AsterTd::Codes::VolumeCondition>(record->VolumeCondition);
        snapshot.minVolume = record->MinVolume;
        snapshot.contingentCondition = static_cast<AsterTd::Codes::ContingentCondition>(record->ContingentCondition);
        snapshot.stopPrice = number(record->StopPrice);
        snapshot.forceCloseReason = static_cast<AsterTd::Codes::ForceCloseReason>(record->ForceCloseReason);
        snapshot.isAutoSuspend = record->IsAutoSuspend;
        snapshot.businessUnit = field(record->BusinessUnit);
        snapshot.requestId = record->RequestID;
        snapshot.orderLocalId = field(record->OrderLocalID);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.participantId = field(record->ParticipantID);
        snapshot.clientId = field(record->ClientID);
        snapshot.traderId = field(record->TraderID);
        snapshot.installId = record->InstallID;
        snapshot.orderSubmitStatus = static_cast<AsterTd::Codes::OrderSubmitStatus>(record->OrderSubmitStatus);
        snapshot.notifySequence = record->NotifySequence;
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.settlementId = record->SettlementID;
        snapshot.orderSysId = field(record->OrderSysID);
        snapshot.orderSource = static_cast<AsterTd::Codes::OrderSource>(record->OrderSource);
        snapshot.orderStatus = static_cast<AsterTd::Codes::OrderStatus>(record->OrderStatus);
        snapshot.orderType = static_cast<AsterTd::Codes::OrderType>(record->OrderType);
        snapshot.volumeTraded = record->VolumeTraded;
        snapshot.volumeTotal = record->VolumeTotal;
        snapshot.insertDate = AsterDate::fromString(field(record->InsertDate));
        snapshot.insertTime = AsterTime::fromString(field(record->InsertTime));
        snapshot.activeTime = AsterTime::fromString(field(record->ActiveTime));
        snapshot.suspendTime = AsterTime::fromString(field(record->SuspendTime));
        snapshot.updateTime = AsterTime::fromString(field(record->UpdateTime));
        snapshot.cancelTime = AsterTime::fromString(field(record->CancelTime));
        snapshot.activeTraderId = field(record->ActiveTraderID);
        snapshot.clearingPartId = field(record->ClearingPartID);
        snapshot.sequenceNo = record->SequenceNo;
        snapshot.frontId = record->FrontID;
        snapshot.sessionId = record->SessionID;
        snapshot.userProductInfo = field(record->UserProductInfo);
        snapshot.statusMsg = decode(record->StatusMsg);
        snapshot.userForceClose = record->UserForceClose;
        snapshot.activeUserId = field(record->ActiveUserID);
        snapshot.brokerOrderSeq = record->BrokerOrderSeq;
        snapshot.relativeOrderSysId = field(record->RelativeOrderSysID);
        snapshot.zceTotalTradedVolume = record->ZCETotalTradedVolume;
        snapshot.errorId = record->ErrorID;
        snapshot.errorMsg = decode(record->ErrorMsg);
        snapshot.isSwapOrder = record->IsSwapOrder;
        snapshot.branchId = field(record->BranchID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.accountId = field(record->AccountID);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.exchangeInstId = field(record->ExchangeInstID);
        snapshot.ipAddress = field(record->IPAddress);
    }
    m_eventEngine->post(AsterTd::RtnErrorConditionalOrderEvent(
        std::move(snapshot), record != nullptr));
}

void AsterTdApi::OnRtnExecOrder(CThostFtdcExecOrderField* record)
{
    AsterTd::ExecOrder snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.execOrderRef = field(record->ExecOrderRef);
        snapshot.userId = field(record->UserID);
        snapshot.volume = record->Volume;
        snapshot.requestId = record->RequestID;
        snapshot.businessUnit = field(record->BusinessUnit);
        snapshot.offsetFlag = static_cast<AsterTd::Codes::OffsetFlag>(record->OffsetFlag);
        snapshot.hedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->HedgeFlag);
        snapshot.actionType = static_cast<AsterTd::Codes::ActionType>(record->ActionType);
        snapshot.posiDirection = static_cast<AsterTd::Codes::PosiDirection>(record->PosiDirection);
        snapshot.reservePositionFlag = static_cast<AsterTd::Codes::ExecOrderPositionFlag>(record->ReservePositionFlag);
        snapshot.closeFlag = static_cast<AsterTd::Codes::ExecOrderCloseFlag>(record->CloseFlag);
        snapshot.execOrderLocalId = field(record->ExecOrderLocalID);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.participantId = field(record->ParticipantID);
        snapshot.clientId = field(record->ClientID);
        snapshot.traderId = field(record->TraderID);
        snapshot.installId = record->InstallID;
        snapshot.orderSubmitStatus = static_cast<AsterTd::Codes::OrderSubmitStatus>(record->OrderSubmitStatus);
        snapshot.notifySequence = record->NotifySequence;
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.settlementId = record->SettlementID;
        snapshot.execOrderSysId = field(record->ExecOrderSysID);
        snapshot.insertDate = AsterDate::fromString(field(record->InsertDate));
        snapshot.insertTime = AsterTime::fromString(field(record->InsertTime));
        snapshot.cancelTime = AsterTime::fromString(field(record->CancelTime));
        snapshot.execResult = static_cast<AsterTd::Codes::ExecResult>(record->ExecResult);
        snapshot.clearingPartId = field(record->ClearingPartID);
        snapshot.sequenceNo = record->SequenceNo;
        snapshot.frontId = record->FrontID;
        snapshot.sessionId = record->SessionID;
        snapshot.userProductInfo = field(record->UserProductInfo);
        snapshot.statusMsg = decode(record->StatusMsg);
        snapshot.activeUserId = field(record->ActiveUserID);
        snapshot.brokerExecOrderSeq = record->BrokerExecOrderSeq;
        snapshot.branchId = field(record->BranchID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.accountId = field(record->AccountID);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.exchangeInstId = field(record->ExchangeInstID);
        snapshot.ipAddress = field(record->IPAddress);
    }
    m_eventEngine->post(AsterTd::RtnExecOrderEvent(
        std::move(snapshot), record != nullptr));
}

void AsterTdApi::OnErrRtnExecOrderInsert(CThostFtdcInputExecOrderField* record, CThostFtdcRspInfoField* info)
{
    AsterTd::InputExecOrder snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.execOrderRef = field(record->ExecOrderRef);
        snapshot.userId = field(record->UserID);
        snapshot.volume = record->Volume;
        snapshot.requestId = record->RequestID;
        snapshot.businessUnit = field(record->BusinessUnit);
        snapshot.offsetFlag = static_cast<AsterTd::Codes::OffsetFlag>(record->OffsetFlag);
        snapshot.hedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->HedgeFlag);
        snapshot.actionType = static_cast<AsterTd::Codes::ActionType>(record->ActionType);
        snapshot.posiDirection = static_cast<AsterTd::Codes::PosiDirection>(record->PosiDirection);
        snapshot.reservePositionFlag = static_cast<AsterTd::Codes::ExecOrderPositionFlag>(record->ReservePositionFlag);
        snapshot.closeFlag = static_cast<AsterTd::Codes::ExecOrderCloseFlag>(record->CloseFlag);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.accountId = field(record->AccountID);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.clientId = field(record->ClientID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.ipAddress = field(record->IPAddress);
    }
    m_eventEngine->post(AsterTd::ErrRtnExecOrderInsertEvent(
        std::move(snapshot), record != nullptr, responseError(info), record ? record->RequestID : 0));
}

void AsterTdApi::OnErrRtnExecOrderAction(CThostFtdcExecOrderActionField* record, CThostFtdcRspInfoField* info)
{
    AsterTd::ExecOrderAction snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.execOrderActionRef = record->ExecOrderActionRef;
        snapshot.execOrderRef = field(record->ExecOrderRef);
        snapshot.requestId = record->RequestID;
        snapshot.frontId = record->FrontID;
        snapshot.sessionId = record->SessionID;
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.execOrderSysId = field(record->ExecOrderSysID);
        snapshot.actionFlag = static_cast<AsterTd::Codes::ActionFlag>(record->ActionFlag);
        snapshot.actionDate = AsterDate::fromString(field(record->ActionDate));
        snapshot.actionTime = AsterTime::fromString(field(record->ActionTime));
        snapshot.traderId = field(record->TraderID);
        snapshot.installId = record->InstallID;
        snapshot.execOrderLocalId = field(record->ExecOrderLocalID);
        snapshot.actionLocalId = field(record->ActionLocalID);
        snapshot.participantId = field(record->ParticipantID);
        snapshot.clientId = field(record->ClientID);
        snapshot.businessUnit = field(record->BusinessUnit);
        snapshot.orderActionStatus = static_cast<AsterTd::Codes::OrderActionStatus>(record->OrderActionStatus);
        snapshot.userId = field(record->UserID);
        snapshot.actionType = static_cast<AsterTd::Codes::ActionType>(record->ActionType);
        snapshot.statusMsg = decode(record->StatusMsg);
        snapshot.branchId = field(record->BranchID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.ipAddress = field(record->IPAddress);
    }
    m_eventEngine->post(AsterTd::ErrRtnExecOrderActionEvent(
        std::move(snapshot), record != nullptr, responseError(info), record ? record->RequestID : 0));
}

void AsterTdApi::OnErrRtnForQuoteInsert(CThostFtdcInputForQuoteField* record, CThostFtdcRspInfoField* info)
{
    AsterTd::InputForQuote snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.forQuoteRef = field(record->ForQuoteRef);
        snapshot.userId = field(record->UserID);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.ipAddress = field(record->IPAddress);
    }
    m_eventEngine->post(AsterTd::ErrRtnForQuoteInsertEvent(
        std::move(snapshot), record != nullptr, responseError(info)));
}

void AsterTdApi::OnRtnQuote(CThostFtdcQuoteField* record)
{
    AsterTd::Quote snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.quoteRef = field(record->QuoteRef);
        snapshot.userId = field(record->UserID);
        snapshot.askPrice = number(record->AskPrice);
        snapshot.bidPrice = number(record->BidPrice);
        snapshot.askVolume = record->AskVolume;
        snapshot.bidVolume = record->BidVolume;
        snapshot.requestId = record->RequestID;
        snapshot.businessUnit = field(record->BusinessUnit);
        snapshot.askOffsetFlag = static_cast<AsterTd::Codes::OffsetFlag>(record->AskOffsetFlag);
        snapshot.bidOffsetFlag = static_cast<AsterTd::Codes::OffsetFlag>(record->BidOffsetFlag);
        snapshot.askHedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->AskHedgeFlag);
        snapshot.bidHedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->BidHedgeFlag);
        snapshot.quoteLocalId = field(record->QuoteLocalID);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.participantId = field(record->ParticipantID);
        snapshot.clientId = field(record->ClientID);
        snapshot.traderId = field(record->TraderID);
        snapshot.installId = record->InstallID;
        snapshot.notifySequence = record->NotifySequence;
        snapshot.orderSubmitStatus = static_cast<AsterTd::Codes::OrderSubmitStatus>(record->OrderSubmitStatus);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.settlementId = record->SettlementID;
        snapshot.quoteSysId = field(record->QuoteSysID);
        snapshot.insertDate = AsterDate::fromString(field(record->InsertDate));
        snapshot.insertTime = AsterTime::fromString(field(record->InsertTime));
        snapshot.cancelTime = AsterTime::fromString(field(record->CancelTime));
        snapshot.quoteStatus = static_cast<AsterTd::Codes::OrderStatus>(record->QuoteStatus);
        snapshot.clearingPartId = field(record->ClearingPartID);
        snapshot.sequenceNo = record->SequenceNo;
        snapshot.askOrderSysId = field(record->AskOrderSysID);
        snapshot.bidOrderSysId = field(record->BidOrderSysID);
        snapshot.frontId = record->FrontID;
        snapshot.sessionId = record->SessionID;
        snapshot.userProductInfo = field(record->UserProductInfo);
        snapshot.statusMsg = decode(record->StatusMsg);
        snapshot.activeUserId = field(record->ActiveUserID);
        snapshot.brokerQuoteSeq = record->BrokerQuoteSeq;
        snapshot.askOrderRef = field(record->AskOrderRef);
        snapshot.bidOrderRef = field(record->BidOrderRef);
        snapshot.forQuoteSysId = field(record->ForQuoteSysID);
        snapshot.branchId = field(record->BranchID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.accountId = field(record->AccountID);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.exchangeInstId = field(record->ExchangeInstID);
        snapshot.ipAddress = field(record->IPAddress);
        snapshot.replaceSysId = field(record->ReplaceSysID);
        snapshot.timeCondition = static_cast<AsterTd::Codes::TimeCondition>(record->TimeCondition);
        snapshot.orderMemo = field(record->OrderMemo);
        snapshot.sessionReqSeq = record->SessionReqSeq;
    }
    m_eventEngine->post(AsterTd::RtnQuoteEvent(
        std::move(snapshot), record != nullptr));
}

void AsterTdApi::OnErrRtnQuoteInsert(CThostFtdcInputQuoteField* record, CThostFtdcRspInfoField* info)
{
    AsterTd::InputQuote snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.quoteRef = field(record->QuoteRef);
        snapshot.userId = field(record->UserID);
        snapshot.askPrice = number(record->AskPrice);
        snapshot.bidPrice = number(record->BidPrice);
        snapshot.askVolume = record->AskVolume;
        snapshot.bidVolume = record->BidVolume;
        snapshot.requestId = record->RequestID;
        snapshot.businessUnit = field(record->BusinessUnit);
        snapshot.askOffsetFlag = static_cast<AsterTd::Codes::OffsetFlag>(record->AskOffsetFlag);
        snapshot.bidOffsetFlag = static_cast<AsterTd::Codes::OffsetFlag>(record->BidOffsetFlag);
        snapshot.askHedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->AskHedgeFlag);
        snapshot.bidHedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->BidHedgeFlag);
        snapshot.askOrderRef = field(record->AskOrderRef);
        snapshot.bidOrderRef = field(record->BidOrderRef);
        snapshot.forQuoteSysId = field(record->ForQuoteSysID);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.clientId = field(record->ClientID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.ipAddress = field(record->IPAddress);
        snapshot.replaceSysId = field(record->ReplaceSysID);
        snapshot.timeCondition = static_cast<AsterTd::Codes::TimeCondition>(record->TimeCondition);
        snapshot.orderMemo = field(record->OrderMemo);
        snapshot.sessionReqSeq = record->SessionReqSeq;
    }
    m_eventEngine->post(AsterTd::ErrRtnQuoteInsertEvent(
        std::move(snapshot), record != nullptr, responseError(info), record ? record->RequestID : 0));
}

void AsterTdApi::OnErrRtnQuoteAction(CThostFtdcQuoteActionField* record, CThostFtdcRspInfoField* info)
{
    AsterTd::QuoteAction snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.quoteActionRef = record->QuoteActionRef;
        snapshot.quoteRef = field(record->QuoteRef);
        snapshot.requestId = record->RequestID;
        snapshot.frontId = record->FrontID;
        snapshot.sessionId = record->SessionID;
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.quoteSysId = field(record->QuoteSysID);
        snapshot.actionFlag = static_cast<AsterTd::Codes::ActionFlag>(record->ActionFlag);
        snapshot.actionDate = AsterDate::fromString(field(record->ActionDate));
        snapshot.actionTime = AsterTime::fromString(field(record->ActionTime));
        snapshot.traderId = field(record->TraderID);
        snapshot.installId = record->InstallID;
        snapshot.quoteLocalId = field(record->QuoteLocalID);
        snapshot.actionLocalId = field(record->ActionLocalID);
        snapshot.participantId = field(record->ParticipantID);
        snapshot.clientId = field(record->ClientID);
        snapshot.businessUnit = field(record->BusinessUnit);
        snapshot.orderActionStatus = static_cast<AsterTd::Codes::OrderActionStatus>(record->OrderActionStatus);
        snapshot.userId = field(record->UserID);
        snapshot.statusMsg = decode(record->StatusMsg);
        snapshot.branchId = field(record->BranchID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.ipAddress = field(record->IPAddress);
        snapshot.orderMemo = field(record->OrderMemo);
        snapshot.sessionReqSeq = record->SessionReqSeq;
    }
    m_eventEngine->post(AsterTd::ErrRtnQuoteActionEvent(
        std::move(snapshot), record != nullptr, responseError(info), record ? record->RequestID : 0));
}

void AsterTdApi::OnRtnForQuoteRsp(CThostFtdcForQuoteRspField* record)
{
    AsterTd::ForQuoteRsp snapshot;
    if (record)
    {
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.forQuoteSysId = field(record->ForQuoteSysID);
        snapshot.forQuoteTime = AsterTime::fromString(field(record->ForQuoteTime));
        snapshot.actionDay = AsterDate::fromString(field(record->ActionDay));
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.instrumentId = field(record->InstrumentID);
    }
    m_eventEngine->post(AsterTd::RtnForQuoteRspEvent(
        std::move(snapshot), record != nullptr));
}

void AsterTdApi::OnRtnCFMMCTradingAccountToken(CThostFtdcCFMMCTradingAccountTokenField* record)
{
    AsterTd::CFMMCTradingAccountToken snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.participantId = field(record->ParticipantID);
        snapshot.accountId = field(record->AccountID);
        snapshot.keyId = record->KeyID;
    }
    m_eventEngine->post(AsterTd::RtnCFMMCTradingAccountTokenEvent(
        std::move(snapshot), record != nullptr));
}

void AsterTdApi::OnErrRtnBatchOrderAction(CThostFtdcBatchOrderActionField* record, CThostFtdcRspInfoField* info)
{
    AsterTd::BatchOrderAction snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.orderActionRef = record->OrderActionRef;
        snapshot.requestId = record->RequestID;
        snapshot.frontId = record->FrontID;
        snapshot.sessionId = record->SessionID;
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.actionDate = AsterDate::fromString(field(record->ActionDate));
        snapshot.actionTime = AsterTime::fromString(field(record->ActionTime));
        snapshot.traderId = field(record->TraderID);
        snapshot.installId = record->InstallID;
        snapshot.actionLocalId = field(record->ActionLocalID);
        snapshot.participantId = field(record->ParticipantID);
        snapshot.clientId = field(record->ClientID);
        snapshot.businessUnit = field(record->BusinessUnit);
        snapshot.orderActionStatus = static_cast<AsterTd::Codes::OrderActionStatus>(record->OrderActionStatus);
        snapshot.userId = field(record->UserID);
        snapshot.statusMsg = decode(record->StatusMsg);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.ipAddress = field(record->IPAddress);
    }
    m_eventEngine->post(AsterTd::ErrRtnBatchOrderActionEvent(
        std::move(snapshot), record != nullptr, responseError(info), record ? record->RequestID : 0));
}

void AsterTdApi::OnRtnOptionSelfClose(CThostFtdcOptionSelfCloseField* record)
{
    AsterTd::OptionSelfClose snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.optionSelfCloseRef = field(record->OptionSelfCloseRef);
        snapshot.userId = field(record->UserID);
        snapshot.volume = record->Volume;
        snapshot.requestId = record->RequestID;
        snapshot.businessUnit = field(record->BusinessUnit);
        snapshot.hedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->HedgeFlag);
        snapshot.optSelfCloseFlag = static_cast<AsterTd::Codes::OptSelfCloseFlag>(record->OptSelfCloseFlag);
        snapshot.optionSelfCloseLocalId = field(record->OptionSelfCloseLocalID);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.participantId = field(record->ParticipantID);
        snapshot.clientId = field(record->ClientID);
        snapshot.traderId = field(record->TraderID);
        snapshot.installId = record->InstallID;
        snapshot.orderSubmitStatus = static_cast<AsterTd::Codes::OrderSubmitStatus>(record->OrderSubmitStatus);
        snapshot.notifySequence = record->NotifySequence;
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.settlementId = record->SettlementID;
        snapshot.optionSelfCloseSysId = field(record->OptionSelfCloseSysID);
        snapshot.insertDate = AsterDate::fromString(field(record->InsertDate));
        snapshot.insertTime = AsterTime::fromString(field(record->InsertTime));
        snapshot.cancelTime = AsterTime::fromString(field(record->CancelTime));
        snapshot.execResult = static_cast<AsterTd::Codes::ExecResult>(record->ExecResult);
        snapshot.clearingPartId = field(record->ClearingPartID);
        snapshot.sequenceNo = record->SequenceNo;
        snapshot.frontId = record->FrontID;
        snapshot.sessionId = record->SessionID;
        snapshot.userProductInfo = field(record->UserProductInfo);
        snapshot.statusMsg = decode(record->StatusMsg);
        snapshot.activeUserId = field(record->ActiveUserID);
        snapshot.brokerOptionSelfCloseSeq = record->BrokerOptionSelfCloseSeq;
        snapshot.branchId = field(record->BranchID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.accountId = field(record->AccountID);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.exchangeInstId = field(record->ExchangeInstID);
        snapshot.ipAddress = field(record->IPAddress);
    }
    m_eventEngine->post(AsterTd::RtnOptionSelfCloseEvent(
        std::move(snapshot), record != nullptr));
}

void AsterTdApi::OnErrRtnOptionSelfCloseInsert(
        CThostFtdcInputOptionSelfCloseField* record, CThostFtdcRspInfoField* info)
{
    AsterTd::InputOptionSelfClose snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.optionSelfCloseRef = field(record->OptionSelfCloseRef);
        snapshot.userId = field(record->UserID);
        snapshot.volume = record->Volume;
        snapshot.requestId = record->RequestID;
        snapshot.businessUnit = field(record->BusinessUnit);
        snapshot.hedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->HedgeFlag);
        snapshot.optSelfCloseFlag = static_cast<AsterTd::Codes::OptSelfCloseFlag>(record->OptSelfCloseFlag);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.accountId = field(record->AccountID);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.clientId = field(record->ClientID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.ipAddress = field(record->IPAddress);
    }
    m_eventEngine->post(AsterTd::ErrRtnOptionSelfCloseInsertEvent(
        std::move(snapshot), record != nullptr, responseError(info), record ? record->RequestID : 0));
}

void AsterTdApi::OnErrRtnOptionSelfCloseAction(
        CThostFtdcOptionSelfCloseActionField* record, CThostFtdcRspInfoField* info)
{
    AsterTd::OptionSelfCloseAction snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.optionSelfCloseActionRef = record->OptionSelfCloseActionRef;
        snapshot.optionSelfCloseRef = field(record->OptionSelfCloseRef);
        snapshot.requestId = record->RequestID;
        snapshot.frontId = record->FrontID;
        snapshot.sessionId = record->SessionID;
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.optionSelfCloseSysId = field(record->OptionSelfCloseSysID);
        snapshot.actionFlag = static_cast<AsterTd::Codes::ActionFlag>(record->ActionFlag);
        snapshot.actionDate = AsterDate::fromString(field(record->ActionDate));
        snapshot.actionTime = AsterTime::fromString(field(record->ActionTime));
        snapshot.traderId = field(record->TraderID);
        snapshot.installId = record->InstallID;
        snapshot.optionSelfCloseLocalId = field(record->OptionSelfCloseLocalID);
        snapshot.actionLocalId = field(record->ActionLocalID);
        snapshot.participantId = field(record->ParticipantID);
        snapshot.clientId = field(record->ClientID);
        snapshot.businessUnit = field(record->BusinessUnit);
        snapshot.orderActionStatus = static_cast<AsterTd::Codes::OrderActionStatus>(record->OrderActionStatus);
        snapshot.userId = field(record->UserID);
        snapshot.statusMsg = decode(record->StatusMsg);
        snapshot.branchId = field(record->BranchID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.ipAddress = field(record->IPAddress);
    }
    m_eventEngine->post(AsterTd::ErrRtnOptionSelfCloseActionEvent(
        std::move(snapshot), record != nullptr, responseError(info), record ? record->RequestID : 0));
}

void AsterTdApi::OnRtnCombAction(CThostFtdcCombActionField* record)
{
    AsterTd::CombAction snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.combActionRef = field(record->CombActionRef);
        snapshot.userId = field(record->UserID);
        snapshot.direction = static_cast<AsterTd::Codes::Direction>(record->Direction);
        snapshot.volume = record->Volume;
        snapshot.combDirection = static_cast<AsterTd::Codes::CombDirection>(record->CombDirection);
        snapshot.hedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->HedgeFlag);
        snapshot.actionLocalId = field(record->ActionLocalID);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.participantId = field(record->ParticipantID);
        snapshot.clientId = field(record->ClientID);
        snapshot.traderId = field(record->TraderID);
        snapshot.installId = record->InstallID;
        snapshot.actionStatus = static_cast<AsterTd::Codes::OrderActionStatus>(record->ActionStatus);
        snapshot.notifySequence = record->NotifySequence;
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.settlementId = record->SettlementID;
        snapshot.sequenceNo = record->SequenceNo;
        snapshot.frontId = record->FrontID;
        snapshot.sessionId = record->SessionID;
        snapshot.userProductInfo = field(record->UserProductInfo);
        snapshot.statusMsg = decode(record->StatusMsg);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.comTradeId = field(record->ComTradeID);
        snapshot.branchId = field(record->BranchID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.exchangeInstId = field(record->ExchangeInstID);
        snapshot.ipAddress = field(record->IPAddress);
    }
    m_eventEngine->post(AsterTd::RtnCombActionEvent(
        std::move(snapshot), record != nullptr));
}

void AsterTdApi::OnErrRtnCombActionInsert(CThostFtdcInputCombActionField* record, CThostFtdcRspInfoField* info)
{
    AsterTd::InputCombAction snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.combActionRef = field(record->CombActionRef);
        snapshot.userId = field(record->UserID);
        snapshot.direction = static_cast<AsterTd::Codes::Direction>(record->Direction);
        snapshot.volume = record->Volume;
        snapshot.combDirection = static_cast<AsterTd::Codes::CombDirection>(record->CombDirection);
        snapshot.hedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->HedgeFlag);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.frontId = record->FrontID;
        snapshot.sessionId = record->SessionID;
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.ipAddress = field(record->IPAddress);
    }
    m_eventEngine->post(AsterTd::ErrRtnCombActionInsertEvent(
        std::move(snapshot), record != nullptr, responseError(info)));
}

void AsterTdApi::OnRspQryContractBank(
        CThostFtdcContractBankField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::ContractBank snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.bankId = field(record->BankID);
        snapshot.bankBrchId = field(record->BankBrchID);
        snapshot.bankName = decode(record->BankName);
    }
    m_eventEngine->post(AsterTd::RspQryContractBankEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryParkedOrder(
        CThostFtdcParkedOrderField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::ParkedOrder snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.orderRef = field(record->OrderRef);
        snapshot.userId = field(record->UserID);
        snapshot.orderPriceType = static_cast<AsterTd::Codes::OrderPriceType>(record->OrderPriceType);
        snapshot.direction = static_cast<AsterTd::Codes::Direction>(record->Direction);
        snapshot.combOffsetFlag = field(record->CombOffsetFlag);
        snapshot.combHedgeFlag = field(record->CombHedgeFlag);
        snapshot.limitPrice = number(record->LimitPrice);
        snapshot.volumeTotalOriginal = record->VolumeTotalOriginal;
        snapshot.timeCondition = static_cast<AsterTd::Codes::TimeCondition>(record->TimeCondition);
        snapshot.gtdDate = AsterDate::fromString(field(record->GTDDate));
        snapshot.volumeCondition = static_cast<AsterTd::Codes::VolumeCondition>(record->VolumeCondition);
        snapshot.minVolume = record->MinVolume;
        snapshot.contingentCondition = static_cast<AsterTd::Codes::ContingentCondition>(record->ContingentCondition);
        snapshot.stopPrice = number(record->StopPrice);
        snapshot.forceCloseReason = static_cast<AsterTd::Codes::ForceCloseReason>(record->ForceCloseReason);
        snapshot.isAutoSuspend = record->IsAutoSuspend;
        snapshot.businessUnit = field(record->BusinessUnit);
        snapshot.requestId = record->RequestID;
        snapshot.userForceClose = record->UserForceClose;
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.parkedOrderId = field(record->ParkedOrderID);
        snapshot.userType = static_cast<AsterTd::Codes::UserType>(record->UserType);
        snapshot.status = static_cast<AsterTd::Codes::ParkedOrderStatus>(record->Status);
        snapshot.errorId = record->ErrorID;
        snapshot.errorMsg = decode(record->ErrorMsg);
        snapshot.isSwapOrder = record->IsSwapOrder;
        snapshot.accountId = field(record->AccountID);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.clientId = field(record->ClientID);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.ipAddress = field(record->IPAddress);
    }
    m_eventEngine->post(AsterTd::RspQryParkedOrderEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryParkedOrderAction(
        CThostFtdcParkedOrderActionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::ParkedOrderAction snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.orderActionRef = record->OrderActionRef;
        snapshot.orderRef = field(record->OrderRef);
        snapshot.requestId = record->RequestID;
        snapshot.frontId = record->FrontID;
        snapshot.sessionId = record->SessionID;
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.orderSysId = field(record->OrderSysID);
        snapshot.actionFlag = static_cast<AsterTd::Codes::ActionFlag>(record->ActionFlag);
        snapshot.limitPrice = number(record->LimitPrice);
        snapshot.volumeChange = record->VolumeChange;
        snapshot.userId = field(record->UserID);
        snapshot.parkedOrderActionId = field(record->ParkedOrderActionID);
        snapshot.userType = static_cast<AsterTd::Codes::UserType>(record->UserType);
        snapshot.status = static_cast<AsterTd::Codes::ParkedOrderStatus>(record->Status);
        snapshot.errorId = record->ErrorID;
        snapshot.errorMsg = decode(record->ErrorMsg);
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.macAddress = field(record->MacAddress);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.ipAddress = field(record->IPAddress);
    }
    m_eventEngine->post(AsterTd::RspQryParkedOrderActionEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryTradingNotice(
        CThostFtdcTradingNoticeField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::TradingNotice snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorRange = static_cast<AsterTd::Codes::InvestorRange>(record->InvestorRange);
        snapshot.investorId = field(record->InvestorID);
        snapshot.sequenceSeries = record->SequenceSeries;
        snapshot.userId = field(record->UserID);
        snapshot.sendTime = AsterTime::fromString(field(record->SendTime));
        snapshot.sequenceNo = record->SequenceNo;
        snapshot.fieldContent = decode(record->FieldContent);
        snapshot.investUnitId = field(record->InvestUnitID);
    }
    m_eventEngine->post(AsterTd::RspQryTradingNoticeEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryBrokerTradingParams(
        CThostFtdcBrokerTradingParamsField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::BrokerTradingParams snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.marginPriceType = static_cast<AsterTd::Codes::MarginPriceType>(record->MarginPriceType);
        snapshot.algorithm = static_cast<AsterTd::Codes::Algorithm>(record->Algorithm);
        snapshot.availIncludeCloseProfit = static_cast<AsterTd::Codes::IncludeCloseProfit>(record->AvailIncludeCloseProfit);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.optionRoyaltyPriceType = static_cast<AsterTd::Codes::OptionRoyaltyPriceType>(record->OptionRoyaltyPriceType);
        snapshot.accountId = field(record->AccountID);
    }
    m_eventEngine->post(AsterTd::RspQryBrokerTradingParamsEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryBrokerTradingAlgos(
        CThostFtdcBrokerTradingAlgosField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::BrokerTradingAlgos snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.handlePositionAlgoId = static_cast<AsterTd::Codes::HandlePositionAlgoID>(record->HandlePositionAlgoID);
        snapshot.findMarginRateAlgoId = static_cast<AsterTd::Codes::FindMarginRateAlgoID>(record->FindMarginRateAlgoID);
        snapshot.handleTradingAccountAlgoId = static_cast<AsterTd::Codes::HandleTradingAccountAlgoID>(record->HandleTradingAccountAlgoID);
        snapshot.instrumentId = field(record->InstrumentID);
    }
    m_eventEngine->post(AsterTd::RspQryBrokerTradingAlgosEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQueryCFMMCTradingAccountToken(
        CThostFtdcQueryCFMMCTradingAccountTokenField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::QueryCFMMCTradingAccountToken snapshot;
    if (record)
    {
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.investUnitId = field(record->InvestUnitID);
    }
    m_eventEngine->post(AsterTd::RspQueryCFMMCTradingAccountTokenEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRtnFromBankToFutureByBank(CThostFtdcRspTransferField* record)
{
    AsterTd::RspTransfer snapshot;
    if (record)
    {
        snapshot.tradeCode = field(record->TradeCode);
        snapshot.bankId = field(record->BankID);
        snapshot.bankBranchId = field(record->BankBranchID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.brokerBranchId = field(record->BrokerBranchID);
        snapshot.tradeDate = AsterDate::fromString(field(record->TradeDate));
        snapshot.tradeTime = AsterTime::fromString(field(record->TradeTime));
        snapshot.bankSerial = field(record->BankSerial);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.plateSerial = record->PlateSerial;
        snapshot.lastFragment = static_cast<AsterTd::Codes::LastFragment>(record->LastFragment);
        snapshot.sessionId = record->SessionID;
        snapshot.idCardType = static_cast<AsterTd::Codes::IdCardType>(record->IdCardType);
        snapshot.custType = static_cast<AsterTd::Codes::CustType>(record->CustType);
        snapshot.accountId = field(record->AccountID);
        snapshot.installId = record->InstallID;
        snapshot.futureSerial = record->FutureSerial;
        snapshot.userId = field(record->UserID);
        snapshot.verifyCertNoFlag = static_cast<AsterTd::Codes::YesNoIndicator>(record->VerifyCertNoFlag);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.tradeAmount = number(record->TradeAmount);
        snapshot.futureFetchAmount = number(record->FutureFetchAmount);
        snapshot.feePayFlag = static_cast<AsterTd::Codes::FeePayFlag>(record->FeePayFlag);
        snapshot.custFee = number(record->CustFee);
        snapshot.brokerFee = number(record->BrokerFee);
        snapshot.message = decode(record->Message);
        snapshot.bankAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankAccType);
        snapshot.deviceId = field(record->DeviceID);
        snapshot.bankSecuAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankSecuAccType);
        snapshot.brokerIdByBank = field(record->BrokerIDByBank);
        snapshot.bankPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->BankPwdFlag);
        snapshot.secuPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->SecuPwdFlag);
        snapshot.operNo = field(record->OperNo);
        snapshot.requestId = record->RequestID;
        snapshot.tId = record->TID;
        snapshot.transferStatus = static_cast<AsterTd::Codes::TransferStatus>(record->TransferStatus);
        snapshot.errorId = record->ErrorID;
        snapshot.errorMsg = decode(record->ErrorMsg);
    }
    m_eventEngine->post(AsterTd::RtnFromBankToFutureByBankEvent(
        std::move(snapshot), record != nullptr));
}

void AsterTdApi::OnRtnFromFutureToBankByBank(CThostFtdcRspTransferField* record)
{
    AsterTd::RspTransfer snapshot;
    if (record)
    {
        snapshot.tradeCode = field(record->TradeCode);
        snapshot.bankId = field(record->BankID);
        snapshot.bankBranchId = field(record->BankBranchID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.brokerBranchId = field(record->BrokerBranchID);
        snapshot.tradeDate = AsterDate::fromString(field(record->TradeDate));
        snapshot.tradeTime = AsterTime::fromString(field(record->TradeTime));
        snapshot.bankSerial = field(record->BankSerial);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.plateSerial = record->PlateSerial;
        snapshot.lastFragment = static_cast<AsterTd::Codes::LastFragment>(record->LastFragment);
        snapshot.sessionId = record->SessionID;
        snapshot.idCardType = static_cast<AsterTd::Codes::IdCardType>(record->IdCardType);
        snapshot.custType = static_cast<AsterTd::Codes::CustType>(record->CustType);
        snapshot.accountId = field(record->AccountID);
        snapshot.installId = record->InstallID;
        snapshot.futureSerial = record->FutureSerial;
        snapshot.userId = field(record->UserID);
        snapshot.verifyCertNoFlag = static_cast<AsterTd::Codes::YesNoIndicator>(record->VerifyCertNoFlag);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.tradeAmount = number(record->TradeAmount);
        snapshot.futureFetchAmount = number(record->FutureFetchAmount);
        snapshot.feePayFlag = static_cast<AsterTd::Codes::FeePayFlag>(record->FeePayFlag);
        snapshot.custFee = number(record->CustFee);
        snapshot.brokerFee = number(record->BrokerFee);
        snapshot.message = decode(record->Message);
        snapshot.bankAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankAccType);
        snapshot.deviceId = field(record->DeviceID);
        snapshot.bankSecuAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankSecuAccType);
        snapshot.brokerIdByBank = field(record->BrokerIDByBank);
        snapshot.bankPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->BankPwdFlag);
        snapshot.secuPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->SecuPwdFlag);
        snapshot.operNo = field(record->OperNo);
        snapshot.requestId = record->RequestID;
        snapshot.tId = record->TID;
        snapshot.transferStatus = static_cast<AsterTd::Codes::TransferStatus>(record->TransferStatus);
        snapshot.errorId = record->ErrorID;
        snapshot.errorMsg = decode(record->ErrorMsg);
    }
    m_eventEngine->post(AsterTd::RtnFromFutureToBankByBankEvent(
        std::move(snapshot), record != nullptr));
}

void AsterTdApi::OnRtnRepealFromBankToFutureByBank(CThostFtdcRspRepealField* record)
{
    AsterTd::RspRepeal snapshot;
    if (record)
    {
        snapshot.repealTimeInterval = record->RepealTimeInterval;
        snapshot.repealedTimes = record->RepealedTimes;
        snapshot.bankRepealFlag = static_cast<AsterTd::Codes::BankRepealFlag>(record->BankRepealFlag);
        snapshot.brokerRepealFlag = static_cast<AsterTd::Codes::BrokerRepealFlag>(record->BrokerRepealFlag);
        snapshot.plateRepealSerial = record->PlateRepealSerial;
        snapshot.bankRepealSerial = field(record->BankRepealSerial);
        snapshot.futureRepealSerial = record->FutureRepealSerial;
        snapshot.tradeCode = field(record->TradeCode);
        snapshot.bankId = field(record->BankID);
        snapshot.bankBranchId = field(record->BankBranchID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.brokerBranchId = field(record->BrokerBranchID);
        snapshot.tradeDate = AsterDate::fromString(field(record->TradeDate));
        snapshot.tradeTime = AsterTime::fromString(field(record->TradeTime));
        snapshot.bankSerial = field(record->BankSerial);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.plateSerial = record->PlateSerial;
        snapshot.lastFragment = static_cast<AsterTd::Codes::LastFragment>(record->LastFragment);
        snapshot.sessionId = record->SessionID;
        snapshot.idCardType = static_cast<AsterTd::Codes::IdCardType>(record->IdCardType);
        snapshot.custType = static_cast<AsterTd::Codes::CustType>(record->CustType);
        snapshot.accountId = field(record->AccountID);
        snapshot.installId = record->InstallID;
        snapshot.futureSerial = record->FutureSerial;
        snapshot.userId = field(record->UserID);
        snapshot.verifyCertNoFlag = static_cast<AsterTd::Codes::YesNoIndicator>(record->VerifyCertNoFlag);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.tradeAmount = number(record->TradeAmount);
        snapshot.futureFetchAmount = number(record->FutureFetchAmount);
        snapshot.feePayFlag = static_cast<AsterTd::Codes::FeePayFlag>(record->FeePayFlag);
        snapshot.custFee = number(record->CustFee);
        snapshot.brokerFee = number(record->BrokerFee);
        snapshot.message = decode(record->Message);
        snapshot.bankAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankAccType);
        snapshot.deviceId = field(record->DeviceID);
        snapshot.bankSecuAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankSecuAccType);
        snapshot.brokerIdByBank = field(record->BrokerIDByBank);
        snapshot.bankPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->BankPwdFlag);
        snapshot.secuPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->SecuPwdFlag);
        snapshot.operNo = field(record->OperNo);
        snapshot.requestId = record->RequestID;
        snapshot.tId = record->TID;
        snapshot.transferStatus = static_cast<AsterTd::Codes::TransferStatus>(record->TransferStatus);
        snapshot.errorId = record->ErrorID;
        snapshot.errorMsg = decode(record->ErrorMsg);
    }
    m_eventEngine->post(AsterTd::RtnRepealFromBankToFutureByBankEvent(
        std::move(snapshot), record != nullptr));
}

void AsterTdApi::OnRtnRepealFromFutureToBankByBank(CThostFtdcRspRepealField* record)
{
    AsterTd::RspRepeal snapshot;
    if (record)
    {
        snapshot.repealTimeInterval = record->RepealTimeInterval;
        snapshot.repealedTimes = record->RepealedTimes;
        snapshot.bankRepealFlag = static_cast<AsterTd::Codes::BankRepealFlag>(record->BankRepealFlag);
        snapshot.brokerRepealFlag = static_cast<AsterTd::Codes::BrokerRepealFlag>(record->BrokerRepealFlag);
        snapshot.plateRepealSerial = record->PlateRepealSerial;
        snapshot.bankRepealSerial = field(record->BankRepealSerial);
        snapshot.futureRepealSerial = record->FutureRepealSerial;
        snapshot.tradeCode = field(record->TradeCode);
        snapshot.bankId = field(record->BankID);
        snapshot.bankBranchId = field(record->BankBranchID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.brokerBranchId = field(record->BrokerBranchID);
        snapshot.tradeDate = AsterDate::fromString(field(record->TradeDate));
        snapshot.tradeTime = AsterTime::fromString(field(record->TradeTime));
        snapshot.bankSerial = field(record->BankSerial);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.plateSerial = record->PlateSerial;
        snapshot.lastFragment = static_cast<AsterTd::Codes::LastFragment>(record->LastFragment);
        snapshot.sessionId = record->SessionID;
        snapshot.idCardType = static_cast<AsterTd::Codes::IdCardType>(record->IdCardType);
        snapshot.custType = static_cast<AsterTd::Codes::CustType>(record->CustType);
        snapshot.accountId = field(record->AccountID);
        snapshot.installId = record->InstallID;
        snapshot.futureSerial = record->FutureSerial;
        snapshot.userId = field(record->UserID);
        snapshot.verifyCertNoFlag = static_cast<AsterTd::Codes::YesNoIndicator>(record->VerifyCertNoFlag);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.tradeAmount = number(record->TradeAmount);
        snapshot.futureFetchAmount = number(record->FutureFetchAmount);
        snapshot.feePayFlag = static_cast<AsterTd::Codes::FeePayFlag>(record->FeePayFlag);
        snapshot.custFee = number(record->CustFee);
        snapshot.brokerFee = number(record->BrokerFee);
        snapshot.message = decode(record->Message);
        snapshot.bankAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankAccType);
        snapshot.deviceId = field(record->DeviceID);
        snapshot.bankSecuAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankSecuAccType);
        snapshot.brokerIdByBank = field(record->BrokerIDByBank);
        snapshot.bankPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->BankPwdFlag);
        snapshot.secuPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->SecuPwdFlag);
        snapshot.operNo = field(record->OperNo);
        snapshot.requestId = record->RequestID;
        snapshot.tId = record->TID;
        snapshot.transferStatus = static_cast<AsterTd::Codes::TransferStatus>(record->TransferStatus);
        snapshot.errorId = record->ErrorID;
        snapshot.errorMsg = decode(record->ErrorMsg);
    }
    m_eventEngine->post(AsterTd::RtnRepealFromFutureToBankByBankEvent(
        std::move(snapshot), record != nullptr));
}

void AsterTdApi::OnRtnFromBankToFutureByFuture(CThostFtdcRspTransferField* record)
{
    AsterTd::RspTransfer snapshot;
    if (record)
    {
        snapshot.tradeCode = field(record->TradeCode);
        snapshot.bankId = field(record->BankID);
        snapshot.bankBranchId = field(record->BankBranchID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.brokerBranchId = field(record->BrokerBranchID);
        snapshot.tradeDate = AsterDate::fromString(field(record->TradeDate));
        snapshot.tradeTime = AsterTime::fromString(field(record->TradeTime));
        snapshot.bankSerial = field(record->BankSerial);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.plateSerial = record->PlateSerial;
        snapshot.lastFragment = static_cast<AsterTd::Codes::LastFragment>(record->LastFragment);
        snapshot.sessionId = record->SessionID;
        snapshot.idCardType = static_cast<AsterTd::Codes::IdCardType>(record->IdCardType);
        snapshot.custType = static_cast<AsterTd::Codes::CustType>(record->CustType);
        snapshot.accountId = field(record->AccountID);
        snapshot.installId = record->InstallID;
        snapshot.futureSerial = record->FutureSerial;
        snapshot.userId = field(record->UserID);
        snapshot.verifyCertNoFlag = static_cast<AsterTd::Codes::YesNoIndicator>(record->VerifyCertNoFlag);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.tradeAmount = number(record->TradeAmount);
        snapshot.futureFetchAmount = number(record->FutureFetchAmount);
        snapshot.feePayFlag = static_cast<AsterTd::Codes::FeePayFlag>(record->FeePayFlag);
        snapshot.custFee = number(record->CustFee);
        snapshot.brokerFee = number(record->BrokerFee);
        snapshot.message = decode(record->Message);
        snapshot.bankAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankAccType);
        snapshot.deviceId = field(record->DeviceID);
        snapshot.bankSecuAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankSecuAccType);
        snapshot.brokerIdByBank = field(record->BrokerIDByBank);
        snapshot.bankPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->BankPwdFlag);
        snapshot.secuPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->SecuPwdFlag);
        snapshot.operNo = field(record->OperNo);
        snapshot.requestId = record->RequestID;
        snapshot.tId = record->TID;
        snapshot.transferStatus = static_cast<AsterTd::Codes::TransferStatus>(record->TransferStatus);
        snapshot.errorId = record->ErrorID;
        snapshot.errorMsg = decode(record->ErrorMsg);
    }
    m_eventEngine->post(AsterTd::RtnFromBankToFutureByFutureEvent(
        std::move(snapshot), record != nullptr));
}

void AsterTdApi::OnRtnFromFutureToBankByFuture(CThostFtdcRspTransferField* record)
{
    AsterTd::RspTransfer snapshot;
    if (record)
    {
        snapshot.tradeCode = field(record->TradeCode);
        snapshot.bankId = field(record->BankID);
        snapshot.bankBranchId = field(record->BankBranchID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.brokerBranchId = field(record->BrokerBranchID);
        snapshot.tradeDate = AsterDate::fromString(field(record->TradeDate));
        snapshot.tradeTime = AsterTime::fromString(field(record->TradeTime));
        snapshot.bankSerial = field(record->BankSerial);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.plateSerial = record->PlateSerial;
        snapshot.lastFragment = static_cast<AsterTd::Codes::LastFragment>(record->LastFragment);
        snapshot.sessionId = record->SessionID;
        snapshot.idCardType = static_cast<AsterTd::Codes::IdCardType>(record->IdCardType);
        snapshot.custType = static_cast<AsterTd::Codes::CustType>(record->CustType);
        snapshot.accountId = field(record->AccountID);
        snapshot.installId = record->InstallID;
        snapshot.futureSerial = record->FutureSerial;
        snapshot.userId = field(record->UserID);
        snapshot.verifyCertNoFlag = static_cast<AsterTd::Codes::YesNoIndicator>(record->VerifyCertNoFlag);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.tradeAmount = number(record->TradeAmount);
        snapshot.futureFetchAmount = number(record->FutureFetchAmount);
        snapshot.feePayFlag = static_cast<AsterTd::Codes::FeePayFlag>(record->FeePayFlag);
        snapshot.custFee = number(record->CustFee);
        snapshot.brokerFee = number(record->BrokerFee);
        snapshot.message = decode(record->Message);
        snapshot.bankAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankAccType);
        snapshot.deviceId = field(record->DeviceID);
        snapshot.bankSecuAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankSecuAccType);
        snapshot.brokerIdByBank = field(record->BrokerIDByBank);
        snapshot.bankPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->BankPwdFlag);
        snapshot.secuPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->SecuPwdFlag);
        snapshot.operNo = field(record->OperNo);
        snapshot.requestId = record->RequestID;
        snapshot.tId = record->TID;
        snapshot.transferStatus = static_cast<AsterTd::Codes::TransferStatus>(record->TransferStatus);
        snapshot.errorId = record->ErrorID;
        snapshot.errorMsg = decode(record->ErrorMsg);
    }
    m_eventEngine->post(AsterTd::RtnFromFutureToBankByFutureEvent(
        std::move(snapshot), record != nullptr));
}

void AsterTdApi::OnRtnRepealFromBankToFutureByFutureManual(CThostFtdcRspRepealField* record)
{
    AsterTd::RspRepeal snapshot;
    if (record)
    {
        snapshot.repealTimeInterval = record->RepealTimeInterval;
        snapshot.repealedTimes = record->RepealedTimes;
        snapshot.bankRepealFlag = static_cast<AsterTd::Codes::BankRepealFlag>(record->BankRepealFlag);
        snapshot.brokerRepealFlag = static_cast<AsterTd::Codes::BrokerRepealFlag>(record->BrokerRepealFlag);
        snapshot.plateRepealSerial = record->PlateRepealSerial;
        snapshot.bankRepealSerial = field(record->BankRepealSerial);
        snapshot.futureRepealSerial = record->FutureRepealSerial;
        snapshot.tradeCode = field(record->TradeCode);
        snapshot.bankId = field(record->BankID);
        snapshot.bankBranchId = field(record->BankBranchID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.brokerBranchId = field(record->BrokerBranchID);
        snapshot.tradeDate = AsterDate::fromString(field(record->TradeDate));
        snapshot.tradeTime = AsterTime::fromString(field(record->TradeTime));
        snapshot.bankSerial = field(record->BankSerial);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.plateSerial = record->PlateSerial;
        snapshot.lastFragment = static_cast<AsterTd::Codes::LastFragment>(record->LastFragment);
        snapshot.sessionId = record->SessionID;
        snapshot.idCardType = static_cast<AsterTd::Codes::IdCardType>(record->IdCardType);
        snapshot.custType = static_cast<AsterTd::Codes::CustType>(record->CustType);
        snapshot.accountId = field(record->AccountID);
        snapshot.installId = record->InstallID;
        snapshot.futureSerial = record->FutureSerial;
        snapshot.userId = field(record->UserID);
        snapshot.verifyCertNoFlag = static_cast<AsterTd::Codes::YesNoIndicator>(record->VerifyCertNoFlag);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.tradeAmount = number(record->TradeAmount);
        snapshot.futureFetchAmount = number(record->FutureFetchAmount);
        snapshot.feePayFlag = static_cast<AsterTd::Codes::FeePayFlag>(record->FeePayFlag);
        snapshot.custFee = number(record->CustFee);
        snapshot.brokerFee = number(record->BrokerFee);
        snapshot.message = decode(record->Message);
        snapshot.bankAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankAccType);
        snapshot.deviceId = field(record->DeviceID);
        snapshot.bankSecuAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankSecuAccType);
        snapshot.brokerIdByBank = field(record->BrokerIDByBank);
        snapshot.bankPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->BankPwdFlag);
        snapshot.secuPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->SecuPwdFlag);
        snapshot.operNo = field(record->OperNo);
        snapshot.requestId = record->RequestID;
        snapshot.tId = record->TID;
        snapshot.transferStatus = static_cast<AsterTd::Codes::TransferStatus>(record->TransferStatus);
        snapshot.errorId = record->ErrorID;
        snapshot.errorMsg = decode(record->ErrorMsg);
    }
    m_eventEngine->post(AsterTd::RtnRepealFromBankToFutureByFutureManualEvent(
        std::move(snapshot), record != nullptr));
}

void AsterTdApi::OnRtnRepealFromFutureToBankByFutureManual(CThostFtdcRspRepealField* record)
{
    AsterTd::RspRepeal snapshot;
    if (record)
    {
        snapshot.repealTimeInterval = record->RepealTimeInterval;
        snapshot.repealedTimes = record->RepealedTimes;
        snapshot.bankRepealFlag = static_cast<AsterTd::Codes::BankRepealFlag>(record->BankRepealFlag);
        snapshot.brokerRepealFlag = static_cast<AsterTd::Codes::BrokerRepealFlag>(record->BrokerRepealFlag);
        snapshot.plateRepealSerial = record->PlateRepealSerial;
        snapshot.bankRepealSerial = field(record->BankRepealSerial);
        snapshot.futureRepealSerial = record->FutureRepealSerial;
        snapshot.tradeCode = field(record->TradeCode);
        snapshot.bankId = field(record->BankID);
        snapshot.bankBranchId = field(record->BankBranchID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.brokerBranchId = field(record->BrokerBranchID);
        snapshot.tradeDate = AsterDate::fromString(field(record->TradeDate));
        snapshot.tradeTime = AsterTime::fromString(field(record->TradeTime));
        snapshot.bankSerial = field(record->BankSerial);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.plateSerial = record->PlateSerial;
        snapshot.lastFragment = static_cast<AsterTd::Codes::LastFragment>(record->LastFragment);
        snapshot.sessionId = record->SessionID;
        snapshot.idCardType = static_cast<AsterTd::Codes::IdCardType>(record->IdCardType);
        snapshot.custType = static_cast<AsterTd::Codes::CustType>(record->CustType);
        snapshot.accountId = field(record->AccountID);
        snapshot.installId = record->InstallID;
        snapshot.futureSerial = record->FutureSerial;
        snapshot.userId = field(record->UserID);
        snapshot.verifyCertNoFlag = static_cast<AsterTd::Codes::YesNoIndicator>(record->VerifyCertNoFlag);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.tradeAmount = number(record->TradeAmount);
        snapshot.futureFetchAmount = number(record->FutureFetchAmount);
        snapshot.feePayFlag = static_cast<AsterTd::Codes::FeePayFlag>(record->FeePayFlag);
        snapshot.custFee = number(record->CustFee);
        snapshot.brokerFee = number(record->BrokerFee);
        snapshot.message = decode(record->Message);
        snapshot.bankAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankAccType);
        snapshot.deviceId = field(record->DeviceID);
        snapshot.bankSecuAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankSecuAccType);
        snapshot.brokerIdByBank = field(record->BrokerIDByBank);
        snapshot.bankPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->BankPwdFlag);
        snapshot.secuPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->SecuPwdFlag);
        snapshot.operNo = field(record->OperNo);
        snapshot.requestId = record->RequestID;
        snapshot.tId = record->TID;
        snapshot.transferStatus = static_cast<AsterTd::Codes::TransferStatus>(record->TransferStatus);
        snapshot.errorId = record->ErrorID;
        snapshot.errorMsg = decode(record->ErrorMsg);
    }
    m_eventEngine->post(AsterTd::RtnRepealFromFutureToBankByFutureManualEvent(
        std::move(snapshot), record != nullptr));
}

void AsterTdApi::OnRtnQueryBankBalanceByFuture(CThostFtdcNotifyQueryAccountField* record)
{
    AsterTd::NotifyQueryAccount snapshot;
    if (record)
    {
        snapshot.tradeCode = field(record->TradeCode);
        snapshot.bankId = field(record->BankID);
        snapshot.bankBranchId = field(record->BankBranchID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.brokerBranchId = field(record->BrokerBranchID);
        snapshot.tradeDate = AsterDate::fromString(field(record->TradeDate));
        snapshot.tradeTime = AsterTime::fromString(field(record->TradeTime));
        snapshot.bankSerial = field(record->BankSerial);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.plateSerial = record->PlateSerial;
        snapshot.lastFragment = static_cast<AsterTd::Codes::LastFragment>(record->LastFragment);
        snapshot.sessionId = record->SessionID;
        snapshot.idCardType = static_cast<AsterTd::Codes::IdCardType>(record->IdCardType);
        snapshot.custType = static_cast<AsterTd::Codes::CustType>(record->CustType);
        snapshot.accountId = field(record->AccountID);
        snapshot.futureSerial = record->FutureSerial;
        snapshot.installId = record->InstallID;
        snapshot.userId = field(record->UserID);
        snapshot.verifyCertNoFlag = static_cast<AsterTd::Codes::YesNoIndicator>(record->VerifyCertNoFlag);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.bankAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankAccType);
        snapshot.deviceId = field(record->DeviceID);
        snapshot.bankSecuAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankSecuAccType);
        snapshot.brokerIdByBank = field(record->BrokerIDByBank);
        snapshot.bankPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->BankPwdFlag);
        snapshot.secuPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->SecuPwdFlag);
        snapshot.operNo = field(record->OperNo);
        snapshot.requestId = record->RequestID;
        snapshot.tId = record->TID;
        snapshot.bankUseAmount = number(record->BankUseAmount);
        snapshot.bankFetchAmount = number(record->BankFetchAmount);
        snapshot.errorId = record->ErrorID;
        snapshot.errorMsg = decode(record->ErrorMsg);
    }
    m_eventEngine->post(AsterTd::RtnQueryBankBalanceByFutureEvent(
        std::move(snapshot), record != nullptr));
}

void AsterTdApi::OnErrRtnBankToFutureByFuture(CThostFtdcReqTransferField* record, CThostFtdcRspInfoField* info)
{
    AsterTd::ReqTransfer snapshot;
    if (record)
    {
        snapshot.tradeCode = field(record->TradeCode);
        snapshot.bankId = field(record->BankID);
        snapshot.bankBranchId = field(record->BankBranchID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.brokerBranchId = field(record->BrokerBranchID);
        snapshot.tradeDate = AsterDate::fromString(field(record->TradeDate));
        snapshot.tradeTime = AsterTime::fromString(field(record->TradeTime));
        snapshot.bankSerial = field(record->BankSerial);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.plateSerial = record->PlateSerial;
        snapshot.lastFragment = static_cast<AsterTd::Codes::LastFragment>(record->LastFragment);
        snapshot.sessionId = record->SessionID;
        snapshot.idCardType = static_cast<AsterTd::Codes::IdCardType>(record->IdCardType);
        snapshot.custType = static_cast<AsterTd::Codes::CustType>(record->CustType);
        snapshot.accountId = field(record->AccountID);
        snapshot.installId = record->InstallID;
        snapshot.futureSerial = record->FutureSerial;
        snapshot.userId = field(record->UserID);
        snapshot.verifyCertNoFlag = static_cast<AsterTd::Codes::YesNoIndicator>(record->VerifyCertNoFlag);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.tradeAmount = number(record->TradeAmount);
        snapshot.futureFetchAmount = number(record->FutureFetchAmount);
        snapshot.feePayFlag = static_cast<AsterTd::Codes::FeePayFlag>(record->FeePayFlag);
        snapshot.custFee = number(record->CustFee);
        snapshot.brokerFee = number(record->BrokerFee);
        snapshot.message = decode(record->Message);
        snapshot.bankAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankAccType);
        snapshot.deviceId = field(record->DeviceID);
        snapshot.bankSecuAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankSecuAccType);
        snapshot.brokerIdByBank = field(record->BrokerIDByBank);
        snapshot.bankPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->BankPwdFlag);
        snapshot.secuPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->SecuPwdFlag);
        snapshot.operNo = field(record->OperNo);
        snapshot.requestId = record->RequestID;
        snapshot.tId = record->TID;
        snapshot.transferStatus = static_cast<AsterTd::Codes::TransferStatus>(record->TransferStatus);
    }
    m_eventEngine->post(AsterTd::ErrRtnBankToFutureByFutureEvent(
        std::move(snapshot), record != nullptr, responseError(info), record ? record->RequestID : 0));
}

void AsterTdApi::OnErrRtnFutureToBankByFuture(CThostFtdcReqTransferField* record, CThostFtdcRspInfoField* info)
{
    AsterTd::ReqTransfer snapshot;
    if (record)
    {
        snapshot.tradeCode = field(record->TradeCode);
        snapshot.bankId = field(record->BankID);
        snapshot.bankBranchId = field(record->BankBranchID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.brokerBranchId = field(record->BrokerBranchID);
        snapshot.tradeDate = AsterDate::fromString(field(record->TradeDate));
        snapshot.tradeTime = AsterTime::fromString(field(record->TradeTime));
        snapshot.bankSerial = field(record->BankSerial);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.plateSerial = record->PlateSerial;
        snapshot.lastFragment = static_cast<AsterTd::Codes::LastFragment>(record->LastFragment);
        snapshot.sessionId = record->SessionID;
        snapshot.idCardType = static_cast<AsterTd::Codes::IdCardType>(record->IdCardType);
        snapshot.custType = static_cast<AsterTd::Codes::CustType>(record->CustType);
        snapshot.accountId = field(record->AccountID);
        snapshot.installId = record->InstallID;
        snapshot.futureSerial = record->FutureSerial;
        snapshot.userId = field(record->UserID);
        snapshot.verifyCertNoFlag = static_cast<AsterTd::Codes::YesNoIndicator>(record->VerifyCertNoFlag);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.tradeAmount = number(record->TradeAmount);
        snapshot.futureFetchAmount = number(record->FutureFetchAmount);
        snapshot.feePayFlag = static_cast<AsterTd::Codes::FeePayFlag>(record->FeePayFlag);
        snapshot.custFee = number(record->CustFee);
        snapshot.brokerFee = number(record->BrokerFee);
        snapshot.message = decode(record->Message);
        snapshot.bankAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankAccType);
        snapshot.deviceId = field(record->DeviceID);
        snapshot.bankSecuAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankSecuAccType);
        snapshot.brokerIdByBank = field(record->BrokerIDByBank);
        snapshot.bankPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->BankPwdFlag);
        snapshot.secuPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->SecuPwdFlag);
        snapshot.operNo = field(record->OperNo);
        snapshot.requestId = record->RequestID;
        snapshot.tId = record->TID;
        snapshot.transferStatus = static_cast<AsterTd::Codes::TransferStatus>(record->TransferStatus);
    }
    m_eventEngine->post(AsterTd::ErrRtnFutureToBankByFutureEvent(
        std::move(snapshot), record != nullptr, responseError(info), record ? record->RequestID : 0));
}

void AsterTdApi::OnErrRtnRepealBankToFutureByFutureManual(
        CThostFtdcReqRepealField* record, CThostFtdcRspInfoField* info)
{
    AsterTd::ReqRepeal snapshot;
    if (record)
    {
        snapshot.repealTimeInterval = record->RepealTimeInterval;
        snapshot.repealedTimes = record->RepealedTimes;
        snapshot.bankRepealFlag = static_cast<AsterTd::Codes::BankRepealFlag>(record->BankRepealFlag);
        snapshot.brokerRepealFlag = static_cast<AsterTd::Codes::BrokerRepealFlag>(record->BrokerRepealFlag);
        snapshot.plateRepealSerial = record->PlateRepealSerial;
        snapshot.bankRepealSerial = field(record->BankRepealSerial);
        snapshot.futureRepealSerial = record->FutureRepealSerial;
        snapshot.tradeCode = field(record->TradeCode);
        snapshot.bankId = field(record->BankID);
        snapshot.bankBranchId = field(record->BankBranchID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.brokerBranchId = field(record->BrokerBranchID);
        snapshot.tradeDate = AsterDate::fromString(field(record->TradeDate));
        snapshot.tradeTime = AsterTime::fromString(field(record->TradeTime));
        snapshot.bankSerial = field(record->BankSerial);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.plateSerial = record->PlateSerial;
        snapshot.lastFragment = static_cast<AsterTd::Codes::LastFragment>(record->LastFragment);
        snapshot.sessionId = record->SessionID;
        snapshot.idCardType = static_cast<AsterTd::Codes::IdCardType>(record->IdCardType);
        snapshot.custType = static_cast<AsterTd::Codes::CustType>(record->CustType);
        snapshot.accountId = field(record->AccountID);
        snapshot.installId = record->InstallID;
        snapshot.futureSerial = record->FutureSerial;
        snapshot.userId = field(record->UserID);
        snapshot.verifyCertNoFlag = static_cast<AsterTd::Codes::YesNoIndicator>(record->VerifyCertNoFlag);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.tradeAmount = number(record->TradeAmount);
        snapshot.futureFetchAmount = number(record->FutureFetchAmount);
        snapshot.feePayFlag = static_cast<AsterTd::Codes::FeePayFlag>(record->FeePayFlag);
        snapshot.custFee = number(record->CustFee);
        snapshot.brokerFee = number(record->BrokerFee);
        snapshot.message = decode(record->Message);
        snapshot.bankAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankAccType);
        snapshot.deviceId = field(record->DeviceID);
        snapshot.bankSecuAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankSecuAccType);
        snapshot.brokerIdByBank = field(record->BrokerIDByBank);
        snapshot.bankPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->BankPwdFlag);
        snapshot.secuPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->SecuPwdFlag);
        snapshot.operNo = field(record->OperNo);
        snapshot.requestId = record->RequestID;
        snapshot.tId = record->TID;
        snapshot.transferStatus = static_cast<AsterTd::Codes::TransferStatus>(record->TransferStatus);
    }
    m_eventEngine->post(AsterTd::ErrRtnRepealBankToFutureByFutureManualEvent(
        std::move(snapshot), record != nullptr, responseError(info), record ? record->RequestID : 0));
}

void AsterTdApi::OnErrRtnRepealFutureToBankByFutureManual(
        CThostFtdcReqRepealField* record, CThostFtdcRspInfoField* info)
{
    AsterTd::ReqRepeal snapshot;
    if (record)
    {
        snapshot.repealTimeInterval = record->RepealTimeInterval;
        snapshot.repealedTimes = record->RepealedTimes;
        snapshot.bankRepealFlag = static_cast<AsterTd::Codes::BankRepealFlag>(record->BankRepealFlag);
        snapshot.brokerRepealFlag = static_cast<AsterTd::Codes::BrokerRepealFlag>(record->BrokerRepealFlag);
        snapshot.plateRepealSerial = record->PlateRepealSerial;
        snapshot.bankRepealSerial = field(record->BankRepealSerial);
        snapshot.futureRepealSerial = record->FutureRepealSerial;
        snapshot.tradeCode = field(record->TradeCode);
        snapshot.bankId = field(record->BankID);
        snapshot.bankBranchId = field(record->BankBranchID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.brokerBranchId = field(record->BrokerBranchID);
        snapshot.tradeDate = AsterDate::fromString(field(record->TradeDate));
        snapshot.tradeTime = AsterTime::fromString(field(record->TradeTime));
        snapshot.bankSerial = field(record->BankSerial);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.plateSerial = record->PlateSerial;
        snapshot.lastFragment = static_cast<AsterTd::Codes::LastFragment>(record->LastFragment);
        snapshot.sessionId = record->SessionID;
        snapshot.idCardType = static_cast<AsterTd::Codes::IdCardType>(record->IdCardType);
        snapshot.custType = static_cast<AsterTd::Codes::CustType>(record->CustType);
        snapshot.accountId = field(record->AccountID);
        snapshot.installId = record->InstallID;
        snapshot.futureSerial = record->FutureSerial;
        snapshot.userId = field(record->UserID);
        snapshot.verifyCertNoFlag = static_cast<AsterTd::Codes::YesNoIndicator>(record->VerifyCertNoFlag);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.tradeAmount = number(record->TradeAmount);
        snapshot.futureFetchAmount = number(record->FutureFetchAmount);
        snapshot.feePayFlag = static_cast<AsterTd::Codes::FeePayFlag>(record->FeePayFlag);
        snapshot.custFee = number(record->CustFee);
        snapshot.brokerFee = number(record->BrokerFee);
        snapshot.message = decode(record->Message);
        snapshot.bankAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankAccType);
        snapshot.deviceId = field(record->DeviceID);
        snapshot.bankSecuAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankSecuAccType);
        snapshot.brokerIdByBank = field(record->BrokerIDByBank);
        snapshot.bankPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->BankPwdFlag);
        snapshot.secuPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->SecuPwdFlag);
        snapshot.operNo = field(record->OperNo);
        snapshot.requestId = record->RequestID;
        snapshot.tId = record->TID;
        snapshot.transferStatus = static_cast<AsterTd::Codes::TransferStatus>(record->TransferStatus);
    }
    m_eventEngine->post(AsterTd::ErrRtnRepealFutureToBankByFutureManualEvent(
        std::move(snapshot), record != nullptr, responseError(info), record ? record->RequestID : 0));
}

void AsterTdApi::OnErrRtnQueryBankBalanceByFuture(
        CThostFtdcReqQueryAccountField* record, CThostFtdcRspInfoField* info)
{
    AsterTd::ReqQueryAccount snapshot;
    if (record)
    {
        snapshot.tradeCode = field(record->TradeCode);
        snapshot.bankId = field(record->BankID);
        snapshot.bankBranchId = field(record->BankBranchID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.brokerBranchId = field(record->BrokerBranchID);
        snapshot.tradeDate = AsterDate::fromString(field(record->TradeDate));
        snapshot.tradeTime = AsterTime::fromString(field(record->TradeTime));
        snapshot.bankSerial = field(record->BankSerial);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.plateSerial = record->PlateSerial;
        snapshot.lastFragment = static_cast<AsterTd::Codes::LastFragment>(record->LastFragment);
        snapshot.sessionId = record->SessionID;
        snapshot.idCardType = static_cast<AsterTd::Codes::IdCardType>(record->IdCardType);
        snapshot.custType = static_cast<AsterTd::Codes::CustType>(record->CustType);
        snapshot.accountId = field(record->AccountID);
        snapshot.futureSerial = record->FutureSerial;
        snapshot.installId = record->InstallID;
        snapshot.userId = field(record->UserID);
        snapshot.verifyCertNoFlag = static_cast<AsterTd::Codes::YesNoIndicator>(record->VerifyCertNoFlag);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.bankAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankAccType);
        snapshot.deviceId = field(record->DeviceID);
        snapshot.bankSecuAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankSecuAccType);
        snapshot.brokerIdByBank = field(record->BrokerIDByBank);
        snapshot.bankPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->BankPwdFlag);
        snapshot.secuPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->SecuPwdFlag);
        snapshot.operNo = field(record->OperNo);
        snapshot.requestId = record->RequestID;
        snapshot.tId = record->TID;
    }
    m_eventEngine->post(AsterTd::ErrRtnQueryBankBalanceByFutureEvent(
        std::move(snapshot), record != nullptr, responseError(info), record ? record->RequestID : 0));
}

void AsterTdApi::OnRtnRepealFromBankToFutureByFuture(CThostFtdcRspRepealField* record)
{
    AsterTd::RspRepeal snapshot;
    if (record)
    {
        snapshot.repealTimeInterval = record->RepealTimeInterval;
        snapshot.repealedTimes = record->RepealedTimes;
        snapshot.bankRepealFlag = static_cast<AsterTd::Codes::BankRepealFlag>(record->BankRepealFlag);
        snapshot.brokerRepealFlag = static_cast<AsterTd::Codes::BrokerRepealFlag>(record->BrokerRepealFlag);
        snapshot.plateRepealSerial = record->PlateRepealSerial;
        snapshot.bankRepealSerial = field(record->BankRepealSerial);
        snapshot.futureRepealSerial = record->FutureRepealSerial;
        snapshot.tradeCode = field(record->TradeCode);
        snapshot.bankId = field(record->BankID);
        snapshot.bankBranchId = field(record->BankBranchID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.brokerBranchId = field(record->BrokerBranchID);
        snapshot.tradeDate = AsterDate::fromString(field(record->TradeDate));
        snapshot.tradeTime = AsterTime::fromString(field(record->TradeTime));
        snapshot.bankSerial = field(record->BankSerial);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.plateSerial = record->PlateSerial;
        snapshot.lastFragment = static_cast<AsterTd::Codes::LastFragment>(record->LastFragment);
        snapshot.sessionId = record->SessionID;
        snapshot.idCardType = static_cast<AsterTd::Codes::IdCardType>(record->IdCardType);
        snapshot.custType = static_cast<AsterTd::Codes::CustType>(record->CustType);
        snapshot.accountId = field(record->AccountID);
        snapshot.installId = record->InstallID;
        snapshot.futureSerial = record->FutureSerial;
        snapshot.userId = field(record->UserID);
        snapshot.verifyCertNoFlag = static_cast<AsterTd::Codes::YesNoIndicator>(record->VerifyCertNoFlag);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.tradeAmount = number(record->TradeAmount);
        snapshot.futureFetchAmount = number(record->FutureFetchAmount);
        snapshot.feePayFlag = static_cast<AsterTd::Codes::FeePayFlag>(record->FeePayFlag);
        snapshot.custFee = number(record->CustFee);
        snapshot.brokerFee = number(record->BrokerFee);
        snapshot.message = decode(record->Message);
        snapshot.bankAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankAccType);
        snapshot.deviceId = field(record->DeviceID);
        snapshot.bankSecuAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankSecuAccType);
        snapshot.brokerIdByBank = field(record->BrokerIDByBank);
        snapshot.bankPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->BankPwdFlag);
        snapshot.secuPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->SecuPwdFlag);
        snapshot.operNo = field(record->OperNo);
        snapshot.requestId = record->RequestID;
        snapshot.tId = record->TID;
        snapshot.transferStatus = static_cast<AsterTd::Codes::TransferStatus>(record->TransferStatus);
        snapshot.errorId = record->ErrorID;
        snapshot.errorMsg = decode(record->ErrorMsg);
    }
    m_eventEngine->post(AsterTd::RtnRepealFromBankToFutureByFutureEvent(
        std::move(snapshot), record != nullptr));
}

void AsterTdApi::OnRtnRepealFromFutureToBankByFuture(CThostFtdcRspRepealField* record)
{
    AsterTd::RspRepeal snapshot;
    if (record)
    {
        snapshot.repealTimeInterval = record->RepealTimeInterval;
        snapshot.repealedTimes = record->RepealedTimes;
        snapshot.bankRepealFlag = static_cast<AsterTd::Codes::BankRepealFlag>(record->BankRepealFlag);
        snapshot.brokerRepealFlag = static_cast<AsterTd::Codes::BrokerRepealFlag>(record->BrokerRepealFlag);
        snapshot.plateRepealSerial = record->PlateRepealSerial;
        snapshot.bankRepealSerial = field(record->BankRepealSerial);
        snapshot.futureRepealSerial = record->FutureRepealSerial;
        snapshot.tradeCode = field(record->TradeCode);
        snapshot.bankId = field(record->BankID);
        snapshot.bankBranchId = field(record->BankBranchID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.brokerBranchId = field(record->BrokerBranchID);
        snapshot.tradeDate = AsterDate::fromString(field(record->TradeDate));
        snapshot.tradeTime = AsterTime::fromString(field(record->TradeTime));
        snapshot.bankSerial = field(record->BankSerial);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.plateSerial = record->PlateSerial;
        snapshot.lastFragment = static_cast<AsterTd::Codes::LastFragment>(record->LastFragment);
        snapshot.sessionId = record->SessionID;
        snapshot.idCardType = static_cast<AsterTd::Codes::IdCardType>(record->IdCardType);
        snapshot.custType = static_cast<AsterTd::Codes::CustType>(record->CustType);
        snapshot.accountId = field(record->AccountID);
        snapshot.installId = record->InstallID;
        snapshot.futureSerial = record->FutureSerial;
        snapshot.userId = field(record->UserID);
        snapshot.verifyCertNoFlag = static_cast<AsterTd::Codes::YesNoIndicator>(record->VerifyCertNoFlag);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.tradeAmount = number(record->TradeAmount);
        snapshot.futureFetchAmount = number(record->FutureFetchAmount);
        snapshot.feePayFlag = static_cast<AsterTd::Codes::FeePayFlag>(record->FeePayFlag);
        snapshot.custFee = number(record->CustFee);
        snapshot.brokerFee = number(record->BrokerFee);
        snapshot.message = decode(record->Message);
        snapshot.bankAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankAccType);
        snapshot.deviceId = field(record->DeviceID);
        snapshot.bankSecuAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankSecuAccType);
        snapshot.brokerIdByBank = field(record->BrokerIDByBank);
        snapshot.bankPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->BankPwdFlag);
        snapshot.secuPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->SecuPwdFlag);
        snapshot.operNo = field(record->OperNo);
        snapshot.requestId = record->RequestID;
        snapshot.tId = record->TID;
        snapshot.transferStatus = static_cast<AsterTd::Codes::TransferStatus>(record->TransferStatus);
        snapshot.errorId = record->ErrorID;
        snapshot.errorMsg = decode(record->ErrorMsg);
    }
    m_eventEngine->post(AsterTd::RtnRepealFromFutureToBankByFutureEvent(
        std::move(snapshot), record != nullptr));
}

void AsterTdApi::OnRspFromBankToFutureByFuture(
        CThostFtdcReqTransferField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::ReqTransfer snapshot;
    if (record)
    {
        snapshot.tradeCode = field(record->TradeCode);
        snapshot.bankId = field(record->BankID);
        snapshot.bankBranchId = field(record->BankBranchID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.brokerBranchId = field(record->BrokerBranchID);
        snapshot.tradeDate = AsterDate::fromString(field(record->TradeDate));
        snapshot.tradeTime = AsterTime::fromString(field(record->TradeTime));
        snapshot.bankSerial = field(record->BankSerial);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.plateSerial = record->PlateSerial;
        snapshot.lastFragment = static_cast<AsterTd::Codes::LastFragment>(record->LastFragment);
        snapshot.sessionId = record->SessionID;
        snapshot.idCardType = static_cast<AsterTd::Codes::IdCardType>(record->IdCardType);
        snapshot.custType = static_cast<AsterTd::Codes::CustType>(record->CustType);
        snapshot.accountId = field(record->AccountID);
        snapshot.installId = record->InstallID;
        snapshot.futureSerial = record->FutureSerial;
        snapshot.userId = field(record->UserID);
        snapshot.verifyCertNoFlag = static_cast<AsterTd::Codes::YesNoIndicator>(record->VerifyCertNoFlag);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.tradeAmount = number(record->TradeAmount);
        snapshot.futureFetchAmount = number(record->FutureFetchAmount);
        snapshot.feePayFlag = static_cast<AsterTd::Codes::FeePayFlag>(record->FeePayFlag);
        snapshot.custFee = number(record->CustFee);
        snapshot.brokerFee = number(record->BrokerFee);
        snapshot.message = decode(record->Message);
        snapshot.bankAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankAccType);
        snapshot.deviceId = field(record->DeviceID);
        snapshot.bankSecuAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankSecuAccType);
        snapshot.brokerIdByBank = field(record->BrokerIDByBank);
        snapshot.bankPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->BankPwdFlag);
        snapshot.secuPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->SecuPwdFlag);
        snapshot.operNo = field(record->OperNo);
        snapshot.requestId = record->RequestID;
        snapshot.tId = record->TID;
        snapshot.transferStatus = static_cast<AsterTd::Codes::TransferStatus>(record->TransferStatus);
    }
    m_eventEngine->post(AsterTd::RspFromBankToFutureByFutureEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspFromFutureToBankByFuture(
        CThostFtdcReqTransferField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::ReqTransfer snapshot;
    if (record)
    {
        snapshot.tradeCode = field(record->TradeCode);
        snapshot.bankId = field(record->BankID);
        snapshot.bankBranchId = field(record->BankBranchID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.brokerBranchId = field(record->BrokerBranchID);
        snapshot.tradeDate = AsterDate::fromString(field(record->TradeDate));
        snapshot.tradeTime = AsterTime::fromString(field(record->TradeTime));
        snapshot.bankSerial = field(record->BankSerial);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.plateSerial = record->PlateSerial;
        snapshot.lastFragment = static_cast<AsterTd::Codes::LastFragment>(record->LastFragment);
        snapshot.sessionId = record->SessionID;
        snapshot.idCardType = static_cast<AsterTd::Codes::IdCardType>(record->IdCardType);
        snapshot.custType = static_cast<AsterTd::Codes::CustType>(record->CustType);
        snapshot.accountId = field(record->AccountID);
        snapshot.installId = record->InstallID;
        snapshot.futureSerial = record->FutureSerial;
        snapshot.userId = field(record->UserID);
        snapshot.verifyCertNoFlag = static_cast<AsterTd::Codes::YesNoIndicator>(record->VerifyCertNoFlag);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.tradeAmount = number(record->TradeAmount);
        snapshot.futureFetchAmount = number(record->FutureFetchAmount);
        snapshot.feePayFlag = static_cast<AsterTd::Codes::FeePayFlag>(record->FeePayFlag);
        snapshot.custFee = number(record->CustFee);
        snapshot.brokerFee = number(record->BrokerFee);
        snapshot.message = decode(record->Message);
        snapshot.bankAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankAccType);
        snapshot.deviceId = field(record->DeviceID);
        snapshot.bankSecuAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankSecuAccType);
        snapshot.brokerIdByBank = field(record->BrokerIDByBank);
        snapshot.bankPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->BankPwdFlag);
        snapshot.secuPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->SecuPwdFlag);
        snapshot.operNo = field(record->OperNo);
        snapshot.requestId = record->RequestID;
        snapshot.tId = record->TID;
        snapshot.transferStatus = static_cast<AsterTd::Codes::TransferStatus>(record->TransferStatus);
    }
    m_eventEngine->post(AsterTd::RspFromFutureToBankByFutureEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQueryBankAccountMoneyByFuture(
        CThostFtdcReqQueryAccountField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::ReqQueryAccount snapshot;
    if (record)
    {
        snapshot.tradeCode = field(record->TradeCode);
        snapshot.bankId = field(record->BankID);
        snapshot.bankBranchId = field(record->BankBranchID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.brokerBranchId = field(record->BrokerBranchID);
        snapshot.tradeDate = AsterDate::fromString(field(record->TradeDate));
        snapshot.tradeTime = AsterTime::fromString(field(record->TradeTime));
        snapshot.bankSerial = field(record->BankSerial);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.plateSerial = record->PlateSerial;
        snapshot.lastFragment = static_cast<AsterTd::Codes::LastFragment>(record->LastFragment);
        snapshot.sessionId = record->SessionID;
        snapshot.idCardType = static_cast<AsterTd::Codes::IdCardType>(record->IdCardType);
        snapshot.custType = static_cast<AsterTd::Codes::CustType>(record->CustType);
        snapshot.accountId = field(record->AccountID);
        snapshot.futureSerial = record->FutureSerial;
        snapshot.installId = record->InstallID;
        snapshot.userId = field(record->UserID);
        snapshot.verifyCertNoFlag = static_cast<AsterTd::Codes::YesNoIndicator>(record->VerifyCertNoFlag);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.bankAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankAccType);
        snapshot.deviceId = field(record->DeviceID);
        snapshot.bankSecuAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankSecuAccType);
        snapshot.brokerIdByBank = field(record->BrokerIDByBank);
        snapshot.bankPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->BankPwdFlag);
        snapshot.secuPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->SecuPwdFlag);
        snapshot.operNo = field(record->OperNo);
        snapshot.requestId = record->RequestID;
        snapshot.tId = record->TID;
    }
    m_eventEngine->post(AsterTd::RspQueryBankAccountMoneyByFutureEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRtnOpenAccountByBank(CThostFtdcOpenAccountField* record)
{
    AsterTd::OpenAccount snapshot;
    if (record)
    {
        snapshot.tradeCode = field(record->TradeCode);
        snapshot.bankId = field(record->BankID);
        snapshot.bankBranchId = field(record->BankBranchID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.brokerBranchId = field(record->BrokerBranchID);
        snapshot.tradeDate = AsterDate::fromString(field(record->TradeDate));
        snapshot.tradeTime = AsterTime::fromString(field(record->TradeTime));
        snapshot.bankSerial = field(record->BankSerial);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.plateSerial = record->PlateSerial;
        snapshot.lastFragment = static_cast<AsterTd::Codes::LastFragment>(record->LastFragment);
        snapshot.sessionId = record->SessionID;
        snapshot.idCardType = static_cast<AsterTd::Codes::IdCardType>(record->IdCardType);
        snapshot.gender = static_cast<AsterTd::Codes::Gender>(record->Gender);
        snapshot.countryCode = field(record->CountryCode);
        snapshot.custType = static_cast<AsterTd::Codes::CustType>(record->CustType);
        snapshot.zipCode = field(record->ZipCode);
        snapshot.moneyAccountStatus = static_cast<AsterTd::Codes::MoneyAccountStatus>(record->MoneyAccountStatus);
        snapshot.accountId = field(record->AccountID);
        snapshot.installId = record->InstallID;
        snapshot.verifyCertNoFlag = static_cast<AsterTd::Codes::YesNoIndicator>(record->VerifyCertNoFlag);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.cashExchangeCode = static_cast<AsterTd::Codes::CashExchangeCode>(record->CashExchangeCode);
        snapshot.bankAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankAccType);
        snapshot.deviceId = field(record->DeviceID);
        snapshot.bankSecuAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankSecuAccType);
        snapshot.brokerIdByBank = field(record->BrokerIDByBank);
        snapshot.bankPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->BankPwdFlag);
        snapshot.secuPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->SecuPwdFlag);
        snapshot.operNo = field(record->OperNo);
        snapshot.tId = record->TID;
        snapshot.userId = field(record->UserID);
        snapshot.errorId = record->ErrorID;
        snapshot.errorMsg = decode(record->ErrorMsg);
    }
    m_eventEngine->post(AsterTd::RtnOpenAccountByBankEvent(
        std::move(snapshot), record != nullptr));
}

void AsterTdApi::OnRtnCancelAccountByBank(CThostFtdcCancelAccountField* record)
{
    AsterTd::CancelAccount snapshot;
    if (record)
    {
        snapshot.tradeCode = field(record->TradeCode);
        snapshot.bankId = field(record->BankID);
        snapshot.bankBranchId = field(record->BankBranchID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.brokerBranchId = field(record->BrokerBranchID);
        snapshot.tradeDate = AsterDate::fromString(field(record->TradeDate));
        snapshot.tradeTime = AsterTime::fromString(field(record->TradeTime));
        snapshot.bankSerial = field(record->BankSerial);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.plateSerial = record->PlateSerial;
        snapshot.lastFragment = static_cast<AsterTd::Codes::LastFragment>(record->LastFragment);
        snapshot.sessionId = record->SessionID;
        snapshot.idCardType = static_cast<AsterTd::Codes::IdCardType>(record->IdCardType);
        snapshot.gender = static_cast<AsterTd::Codes::Gender>(record->Gender);
        snapshot.countryCode = field(record->CountryCode);
        snapshot.custType = static_cast<AsterTd::Codes::CustType>(record->CustType);
        snapshot.zipCode = field(record->ZipCode);
        snapshot.moneyAccountStatus = static_cast<AsterTd::Codes::MoneyAccountStatus>(record->MoneyAccountStatus);
        snapshot.accountId = field(record->AccountID);
        snapshot.installId = record->InstallID;
        snapshot.verifyCertNoFlag = static_cast<AsterTd::Codes::YesNoIndicator>(record->VerifyCertNoFlag);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.cashExchangeCode = static_cast<AsterTd::Codes::CashExchangeCode>(record->CashExchangeCode);
        snapshot.bankAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankAccType);
        snapshot.deviceId = field(record->DeviceID);
        snapshot.bankSecuAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankSecuAccType);
        snapshot.brokerIdByBank = field(record->BrokerIDByBank);
        snapshot.bankPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->BankPwdFlag);
        snapshot.secuPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->SecuPwdFlag);
        snapshot.operNo = field(record->OperNo);
        snapshot.tId = record->TID;
        snapshot.userId = field(record->UserID);
        snapshot.errorId = record->ErrorID;
        snapshot.errorMsg = decode(record->ErrorMsg);
    }
    m_eventEngine->post(AsterTd::RtnCancelAccountByBankEvent(
        std::move(snapshot), record != nullptr));
}

void AsterTdApi::OnRtnChangeAccountByBank(CThostFtdcChangeAccountField* record)
{
    AsterTd::ChangeAccount snapshot;
    if (record)
    {
        snapshot.tradeCode = field(record->TradeCode);
        snapshot.bankId = field(record->BankID);
        snapshot.bankBranchId = field(record->BankBranchID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.brokerBranchId = field(record->BrokerBranchID);
        snapshot.tradeDate = AsterDate::fromString(field(record->TradeDate));
        snapshot.tradeTime = AsterTime::fromString(field(record->TradeTime));
        snapshot.bankSerial = field(record->BankSerial);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.plateSerial = record->PlateSerial;
        snapshot.lastFragment = static_cast<AsterTd::Codes::LastFragment>(record->LastFragment);
        snapshot.sessionId = record->SessionID;
        snapshot.idCardType = static_cast<AsterTd::Codes::IdCardType>(record->IdCardType);
        snapshot.gender = static_cast<AsterTd::Codes::Gender>(record->Gender);
        snapshot.countryCode = field(record->CountryCode);
        snapshot.custType = static_cast<AsterTd::Codes::CustType>(record->CustType);
        snapshot.zipCode = field(record->ZipCode);
        snapshot.moneyAccountStatus = static_cast<AsterTd::Codes::MoneyAccountStatus>(record->MoneyAccountStatus);
        snapshot.accountId = field(record->AccountID);
        snapshot.bankAccType = static_cast<AsterTd::Codes::BankAccType>(record->BankAccType);
        snapshot.installId = record->InstallID;
        snapshot.verifyCertNoFlag = static_cast<AsterTd::Codes::YesNoIndicator>(record->VerifyCertNoFlag);
        snapshot.currencyId = field(record->CurrencyID);
        snapshot.brokerIdByBank = field(record->BrokerIDByBank);
        snapshot.bankPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->BankPwdFlag);
        snapshot.secuPwdFlag = static_cast<AsterTd::Codes::PwdFlag>(record->SecuPwdFlag);
        snapshot.tId = record->TID;
        snapshot.errorId = record->ErrorID;
        snapshot.errorMsg = decode(record->ErrorMsg);
    }
    m_eventEngine->post(AsterTd::RtnChangeAccountByBankEvent(
        std::move(snapshot), record != nullptr));
}

void AsterTdApi::OnRspQryClassifiedInstrument(
        CThostFtdcInstrumentField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::Instrument snapshot;
    if (record)
    {
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.instrumentName = decode(record->InstrumentName);
        snapshot.productClass = static_cast<AsterTd::Codes::ProductClass>(record->ProductClass);
        snapshot.deliveryYear = record->DeliveryYear;
        snapshot.deliveryMonth = record->DeliveryMonth;
        snapshot.maxMarketOrderVolume = record->MaxMarketOrderVolume;
        snapshot.minMarketOrderVolume = record->MinMarketOrderVolume;
        snapshot.maxLimitOrderVolume = record->MaxLimitOrderVolume;
        snapshot.minLimitOrderVolume = record->MinLimitOrderVolume;
        snapshot.volumeMultiple = record->VolumeMultiple;
        snapshot.priceTick = number(record->PriceTick);
        snapshot.createDate = AsterDate::fromString(field(record->CreateDate));
        snapshot.openDate = AsterDate::fromString(field(record->OpenDate));
        snapshot.expireDate = AsterDate::fromString(field(record->ExpireDate));
        snapshot.startDelivDate = AsterDate::fromString(field(record->StartDelivDate));
        snapshot.endDelivDate = AsterDate::fromString(field(record->EndDelivDate));
        snapshot.instLifePhase = static_cast<AsterTd::Codes::InstLifePhase>(record->InstLifePhase);
        snapshot.isTrading = record->IsTrading;
        snapshot.positionType = static_cast<AsterTd::Codes::PositionType>(record->PositionType);
        snapshot.positionDateType = static_cast<AsterTd::Codes::PositionDateType>(record->PositionDateType);
        snapshot.longMarginRatio = number(record->LongMarginRatio);
        snapshot.shortMarginRatio = number(record->ShortMarginRatio);
        snapshot.maxMarginSideAlgorithm = static_cast<AsterTd::Codes::MaxMarginSideAlgorithm>(record->MaxMarginSideAlgorithm);
        snapshot.strikePrice = number(record->StrikePrice);
        snapshot.optionsType = static_cast<AsterTd::Codes::OptionsType>(record->OptionsType);
        snapshot.underlyingMultiple = number(record->UnderlyingMultiple);
        snapshot.combinationType = static_cast<AsterTd::Codes::CombinationType>(record->CombinationType);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.exchangeInstId = field(record->ExchangeInstID);
        snapshot.productId = field(record->ProductID);
        snapshot.underlyingInstrId = field(record->UnderlyingInstrID);
    }
    m_eventEngine->post(AsterTd::RspQryClassifiedInstrumentEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryCombPromotionParam(
        CThostFtdcCombPromotionParamField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::CombPromotionParam snapshot;
    if (record)
    {
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.combHedgeFlag = field(record->CombHedgeFlag);
        snapshot.xparameter = number(record->Xparameter);
    }
    m_eventEngine->post(AsterTd::RspQryCombPromotionParamEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryRiskSettleInvstPosition(
        CThostFtdcRiskSettleInvstPositionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::RiskSettleInvstPosition snapshot;
    if (record)
    {
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.posiDirection = static_cast<AsterTd::Codes::PosiDirection>(record->PosiDirection);
        snapshot.hedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->HedgeFlag);
        snapshot.positionDate = static_cast<AsterTd::Codes::PositionDate>(record->PositionDate);
        snapshot.ydPosition = record->YdPosition;
        snapshot.position = record->Position;
        snapshot.longFrozen = record->LongFrozen;
        snapshot.shortFrozen = record->ShortFrozen;
        snapshot.longFrozenAmount = number(record->LongFrozenAmount);
        snapshot.shortFrozenAmount = number(record->ShortFrozenAmount);
        snapshot.openVolume = record->OpenVolume;
        snapshot.closeVolume = record->CloseVolume;
        snapshot.openAmount = number(record->OpenAmount);
        snapshot.closeAmount = number(record->CloseAmount);
        snapshot.positionCost = number(record->PositionCost);
        snapshot.preMargin = number(record->PreMargin);
        snapshot.useMargin = number(record->UseMargin);
        snapshot.frozenMargin = number(record->FrozenMargin);
        snapshot.frozenCash = number(record->FrozenCash);
        snapshot.frozenCommission = number(record->FrozenCommission);
        snapshot.cashIn = number(record->CashIn);
        snapshot.commission = number(record->Commission);
        snapshot.closeProfit = number(record->CloseProfit);
        snapshot.positionProfit = number(record->PositionProfit);
        snapshot.preSettlementPrice = number(record->PreSettlementPrice);
        snapshot.settlementPrice = number(record->SettlementPrice);
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.settlementId = record->SettlementID;
        snapshot.openCost = number(record->OpenCost);
        snapshot.exchangeMargin = number(record->ExchangeMargin);
        snapshot.combPosition = record->CombPosition;
        snapshot.combLongFrozen = record->CombLongFrozen;
        snapshot.combShortFrozen = record->CombShortFrozen;
        snapshot.closeProfitByDate = number(record->CloseProfitByDate);
        snapshot.closeProfitByTrade = number(record->CloseProfitByTrade);
        snapshot.todayPosition = record->TodayPosition;
        snapshot.marginRateByMoney = number(record->MarginRateByMoney);
        snapshot.marginRateByVolume = number(record->MarginRateByVolume);
        snapshot.strikeFrozen = record->StrikeFrozen;
        snapshot.strikeFrozenAmount = number(record->StrikeFrozenAmount);
        snapshot.abandonFrozen = record->AbandonFrozen;
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.ydStrikeFrozen = record->YdStrikeFrozen;
        snapshot.investUnitId = field(record->InvestUnitID);
        snapshot.positionCostOffset = number(record->PositionCostOffset);
        snapshot.tasPosition = record->TasPosition;
        snapshot.tasPositionCost = number(record->TasPositionCost);
    }
    m_eventEngine->post(AsterTd::RspQryRiskSettleInvstPositionEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryRiskSettleProductStatus(
        CThostFtdcRiskSettleProductStatusField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::RiskSettleProductStatus snapshot;
    if (record)
    {
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.productId = field(record->ProductID);
        snapshot.productStatus = static_cast<AsterTd::Codes::ProductStatus>(record->ProductStatus);
    }
    m_eventEngine->post(AsterTd::RspQryRiskSettleProductStatusEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQrySPBMFutureParameter(
        CThostFtdcSPBMFutureParameterField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::SPBMFutureParameter snapshot;
    if (record)
    {
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.prodFamilyCode = field(record->ProdFamilyCode);
        snapshot.cvf = record->Cvf;
        snapshot.timeRange = static_cast<AsterTd::Codes::TimeRange>(record->TimeRange);
        snapshot.marginRate = number(record->MarginRate);
        snapshot.lockRateX = number(record->LockRateX);
        snapshot.addOnRate = number(record->AddOnRate);
        snapshot.preSettlementPrice = number(record->PreSettlementPrice);
        snapshot.addOnLockRateX2 = number(record->AddOnLockRateX2);
    }
    m_eventEngine->post(AsterTd::RspQrySPBMFutureParameterEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQrySPBMOptionParameter(
        CThostFtdcSPBMOptionParameterField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::SPBMOptionParameter snapshot;
    if (record)
    {
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.prodFamilyCode = field(record->ProdFamilyCode);
        snapshot.cvf = record->Cvf;
        snapshot.downPrice = number(record->DownPrice);
        snapshot.delta = number(record->Delta);
        snapshot.slimiDelta = number(record->SlimiDelta);
        snapshot.preSettlementPrice = number(record->PreSettlementPrice);
    }
    m_eventEngine->post(AsterTd::RspQrySPBMOptionParameterEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQrySPBMIntraParameter(
        CThostFtdcSPBMIntraParameterField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::SPBMIntraParameter snapshot;
    if (record)
    {
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.prodFamilyCode = field(record->ProdFamilyCode);
        snapshot.intraRateY = number(record->IntraRateY);
        snapshot.addOnIntraRateY2 = number(record->AddOnIntraRateY2);
    }
    m_eventEngine->post(AsterTd::RspQrySPBMIntraParameterEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQrySPBMInterParameter(
        CThostFtdcSPBMInterParameterField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::SPBMInterParameter snapshot;
    if (record)
    {
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.spreadId = record->SpreadId;
        snapshot.interRateZ = number(record->InterRateZ);
        snapshot.leg1ProdFamilyCode = field(record->Leg1ProdFamilyCode);
        snapshot.leg2ProdFamilyCode = field(record->Leg2ProdFamilyCode);
    }
    m_eventEngine->post(AsterTd::RspQrySPBMInterParameterEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQrySPBMPortfDefinition(
        CThostFtdcSPBMPortfDefinitionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::SPBMPortfDefinition snapshot;
    if (record)
    {
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.portfolioDefId = record->PortfolioDefID;
        snapshot.prodFamilyCode = field(record->ProdFamilyCode);
        snapshot.isSPBM = record->IsSPBM;
    }
    m_eventEngine->post(AsterTd::RspQrySPBMPortfDefinitionEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQrySPBMInvestorPortfDef(
        CThostFtdcSPBMInvestorPortfDefField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::SPBMInvestorPortfDef snapshot;
    if (record)
    {
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.portfolioDefId = record->PortfolioDefID;
    }
    m_eventEngine->post(AsterTd::RspQrySPBMInvestorPortfDefEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryInvestorPortfMarginRatio(
        CThostFtdcInvestorPortfMarginRatioField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::InvestorPortfMarginRatio snapshot;
    if (record)
    {
        snapshot.investorRange = static_cast<AsterTd::Codes::InvestorRange>(record->InvestorRange);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.marginRatio = number(record->MarginRatio);
        snapshot.productGroupId = field(record->ProductGroupID);
    }
    m_eventEngine->post(AsterTd::RspQryInvestorPortfMarginRatioEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryInvestorProdSPBMDetail(
        CThostFtdcInvestorProdSPBMDetailField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::InvestorProdSPBMDetail snapshot;
    if (record)
    {
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.prodFamilyCode = field(record->ProdFamilyCode);
        snapshot.intraInstrMargin = number(record->IntraInstrMargin);
        snapshot.bCollectingMargin = number(record->BCollectingMargin);
        snapshot.sCollectingMargin = number(record->SCollectingMargin);
        snapshot.intraProdMargin = number(record->IntraProdMargin);
        snapshot.netMargin = number(record->NetMargin);
        snapshot.interProdMargin = number(record->InterProdMargin);
        snapshot.singleMargin = number(record->SingleMargin);
        snapshot.addOnMargin = number(record->AddOnMargin);
        snapshot.deliveryMargin = number(record->DeliveryMargin);
        snapshot.callOptionMinRisk = number(record->CallOptionMinRisk);
        snapshot.putOptionMinRisk = number(record->PutOptionMinRisk);
        snapshot.optionMinRisk = number(record->OptionMinRisk);
        snapshot.optionValueOffset = number(record->OptionValueOffset);
        snapshot.optionRoyalty = number(record->OptionRoyalty);
        snapshot.realOptionValueOffset = number(record->RealOptionValueOffset);
        snapshot.margin = number(record->Margin);
        snapshot.exchMargin = number(record->ExchMargin);
    }
    m_eventEngine->post(AsterTd::RspQryInvestorProdSPBMDetailEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryInvestorCommoditySPMMMargin(
        CThostFtdcInvestorCommoditySPMMMarginField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::InvestorCommoditySPMMMargin snapshot;
    if (record)
    {
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.commodityId = field(record->CommodityID);
        snapshot.marginBeforeDiscount = number(record->MarginBeforeDiscount);
        snapshot.marginNoDiscount = number(record->MarginNoDiscount);
        snapshot.longPosRisk = number(record->LongPosRisk);
        snapshot.longOpenFrozenRisk = number(record->LongOpenFrozenRisk);
        snapshot.longCloseFrozenRisk = number(record->LongCloseFrozenRisk);
        snapshot.shortPosRisk = number(record->ShortPosRisk);
        snapshot.shortOpenFrozenRisk = number(record->ShortOpenFrozenRisk);
        snapshot.shortCloseFrozenRisk = number(record->ShortCloseFrozenRisk);
        snapshot.intraCommodityRate = number(record->IntraCommodityRate);
        snapshot.optionDiscountRate = number(record->OptionDiscountRate);
        snapshot.posDiscount = number(record->PosDiscount);
        snapshot.openFrozenDiscount = number(record->OpenFrozenDiscount);
        snapshot.netRisk = number(record->NetRisk);
        snapshot.closeFrozenMargin = number(record->CloseFrozenMargin);
        snapshot.frozenCommission = number(record->FrozenCommission);
        snapshot.commission = number(record->Commission);
        snapshot.frozenCash = number(record->FrozenCash);
        snapshot.cashIn = number(record->CashIn);
        snapshot.strikeFrozenMargin = number(record->StrikeFrozenMargin);
    }
    m_eventEngine->post(AsterTd::RspQryInvestorCommoditySPMMMarginEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryInvestorCommodityGroupSPMMMargin(
        CThostFtdcInvestorCommodityGroupSPMMMarginField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::InvestorCommodityGroupSPMMMargin snapshot;
    if (record)
    {
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.commodityGroupId = field(record->CommodityGroupID);
        snapshot.marginBeforeDiscount = number(record->MarginBeforeDiscount);
        snapshot.marginNoDiscount = number(record->MarginNoDiscount);
        snapshot.longRisk = number(record->LongRisk);
        snapshot.shortRisk = number(record->ShortRisk);
        snapshot.closeFrozenMargin = number(record->CloseFrozenMargin);
        snapshot.interCommodityRate = number(record->InterCommodityRate);
        snapshot.miniMarginRatio = number(record->MiniMarginRatio);
        snapshot.adjustRatio = number(record->AdjustRatio);
        snapshot.intraCommodityDiscount = number(record->IntraCommodityDiscount);
        snapshot.interCommodityDiscount = number(record->InterCommodityDiscount);
        snapshot.exchMargin = number(record->ExchMargin);
        snapshot.investorMargin = number(record->InvestorMargin);
        snapshot.frozenCommission = number(record->FrozenCommission);
        snapshot.commission = number(record->Commission);
        snapshot.frozenCash = number(record->FrozenCash);
        snapshot.cashIn = number(record->CashIn);
        snapshot.strikeFrozenMargin = number(record->StrikeFrozenMargin);
    }
    m_eventEngine->post(AsterTd::RspQryInvestorCommodityGroupSPMMMarginEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQrySPMMInstParam(
        CThostFtdcSPMMInstParamField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::SPMMInstParam snapshot;
    if (record)
    {
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.instMarginCalId = static_cast<AsterTd::Codes::InstMarginCalID>(record->InstMarginCalID);
        snapshot.commodityId = field(record->CommodityID);
        snapshot.commodityGroupId = field(record->CommodityGroupID);
    }
    m_eventEngine->post(AsterTd::RspQrySPMMInstParamEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQrySPMMProductParam(
        CThostFtdcSPMMProductParamField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::SPMMProductParam snapshot;
    if (record)
    {
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.productId = field(record->ProductID);
        snapshot.commodityId = field(record->CommodityID);
        snapshot.commodityGroupId = field(record->CommodityGroupID);
    }
    m_eventEngine->post(AsterTd::RspQrySPMMProductParamEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQrySPBMAddOnInterParameter(
        CThostFtdcSPBMAddOnInterParameterField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::SPBMAddOnInterParameter snapshot;
    if (record)
    {
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.spreadId = record->SpreadId;
        snapshot.addOnInterRateZ2 = number(record->AddOnInterRateZ2);
        snapshot.leg1ProdFamilyCode = field(record->Leg1ProdFamilyCode);
        snapshot.leg2ProdFamilyCode = field(record->Leg2ProdFamilyCode);
    }
    m_eventEngine->post(AsterTd::RspQrySPBMAddOnInterParameterEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryRCAMSCombProductInfo(
        CThostFtdcRCAMSCombProductInfoField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::RCAMSCombProductInfo snapshot;
    if (record)
    {
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.productId = field(record->ProductID);
        snapshot.combProductId = field(record->CombProductID);
        snapshot.productGroupId = field(record->ProductGroupID);
    }
    m_eventEngine->post(AsterTd::RspQryRCAMSCombProductInfoEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryRCAMSInstrParameter(
        CThostFtdcRCAMSInstrParameterField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::RCAMSInstrParameter snapshot;
    if (record)
    {
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.productId = field(record->ProductID);
        snapshot.hedgeRate = number(record->HedgeRate);
    }
    m_eventEngine->post(AsterTd::RspQryRCAMSInstrParameterEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryRCAMSIntraParameter(
        CThostFtdcRCAMSIntraParameterField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::RCAMSIntraParameter snapshot;
    if (record)
    {
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.combProductId = field(record->CombProductID);
        snapshot.hedgeRate = number(record->HedgeRate);
    }
    m_eventEngine->post(AsterTd::RspQryRCAMSIntraParameterEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryRCAMSInterParameter(
        CThostFtdcRCAMSInterParameterField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::RCAMSInterParameter snapshot;
    if (record)
    {
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.productGroupId = field(record->ProductGroupID);
        snapshot.priority = record->Priority;
        snapshot.creditRate = number(record->CreditRate);
        snapshot.combProduct1 = field(record->CombProduct1);
        snapshot.combProduct2 = field(record->CombProduct2);
    }
    m_eventEngine->post(AsterTd::RspQryRCAMSInterParameterEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryRCAMSShortOptAdjustParam(
        CThostFtdcRCAMSShortOptAdjustParamField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::RCAMSShortOptAdjustParam snapshot;
    if (record)
    {
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.combProductId = field(record->CombProductID);
        snapshot.hedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->HedgeFlag);
        snapshot.adjustValue = number(record->AdjustValue);
    }
    m_eventEngine->post(AsterTd::RspQryRCAMSShortOptAdjustParamEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryRCAMSInvestorCombPosition(
        CThostFtdcRCAMSInvestorCombPositionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::RCAMSInvestorCombPosition snapshot;
    if (record)
    {
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.hedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->HedgeFlag);
        snapshot.posiDirection = static_cast<AsterTd::Codes::PosiDirection>(record->PosiDirection);
        snapshot.combInstrumentId = field(record->CombInstrumentID);
        snapshot.legId = record->LegID;
        snapshot.exchangeInstId = field(record->ExchangeInstID);
        snapshot.totalAmt = record->TotalAmt;
        snapshot.exchMargin = number(record->ExchMargin);
        snapshot.margin = number(record->Margin);
    }
    m_eventEngine->post(AsterTd::RspQryRCAMSInvestorCombPositionEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryInvestorProdRCAMSMargin(
        CThostFtdcInvestorProdRCAMSMarginField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::InvestorProdRCAMSMargin snapshot;
    if (record)
    {
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.combProductId = field(record->CombProductID);
        snapshot.hedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->HedgeFlag);
        snapshot.productGroupId = field(record->ProductGroupID);
        snapshot.riskBeforeDiscount = number(record->RiskBeforeDiscount);
        snapshot.intraInstrRisk = number(record->IntraInstrRisk);
        snapshot.bPosRisk = number(record->BPosRisk);
        snapshot.sPosRisk = number(record->SPosRisk);
        snapshot.intraProdRisk = number(record->IntraProdRisk);
        snapshot.netRisk = number(record->NetRisk);
        snapshot.interProdRisk = number(record->InterProdRisk);
        snapshot.shortOptRiskAdj = number(record->ShortOptRiskAdj);
        snapshot.optionRoyalty = number(record->OptionRoyalty);
        snapshot.mmsaCloseFrozenMargin = number(record->MMSACloseFrozenMargin);
        snapshot.closeCombFrozenMargin = number(record->CloseCombFrozenMargin);
        snapshot.closeFrozenMargin = number(record->CloseFrozenMargin);
        snapshot.mmsaOpenFrozenMargin = number(record->MMSAOpenFrozenMargin);
        snapshot.deliveryOpenFrozenMargin = number(record->DeliveryOpenFrozenMargin);
        snapshot.openFrozenMargin = number(record->OpenFrozenMargin);
        snapshot.useFrozenMargin = number(record->UseFrozenMargin);
        snapshot.mmsaExchMargin = number(record->MMSAExchMargin);
        snapshot.deliveryExchMargin = number(record->DeliveryExchMargin);
        snapshot.combExchMargin = number(record->CombExchMargin);
        snapshot.exchMargin = number(record->ExchMargin);
        snapshot.useMargin = number(record->UseMargin);
    }
    m_eventEngine->post(AsterTd::RspQryInvestorProdRCAMSMarginEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryRULEInstrParameter(
        CThostFtdcRULEInstrParameterField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::RULEInstrParameter snapshot;
    if (record)
    {
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.instrumentId = field(record->InstrumentID);
        snapshot.instrumentClass = static_cast<AsterTd::Codes::InstrumentClass>(record->InstrumentClass);
        snapshot.stdInstrumentId = field(record->StdInstrumentID);
        snapshot.bSpecRatio = number(record->BSpecRatio);
        snapshot.sSpecRatio = number(record->SSpecRatio);
        snapshot.bHedgeRatio = number(record->BHedgeRatio);
        snapshot.sHedgeRatio = number(record->SHedgeRatio);
        snapshot.bAddOnMargin = number(record->BAddOnMargin);
        snapshot.sAddOnMargin = number(record->SAddOnMargin);
        snapshot.commodityGroupId = record->CommodityGroupID;
    }
    m_eventEngine->post(AsterTd::RspQryRULEInstrParameterEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryRULEIntraParameter(
        CThostFtdcRULEIntraParameterField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::RULEIntraParameter snapshot;
    if (record)
    {
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.prodFamilyCode = field(record->ProdFamilyCode);
        snapshot.stdInstrumentId = field(record->StdInstrumentID);
        snapshot.stdInstrMargin = number(record->StdInstrMargin);
        snapshot.usualIntraRate = number(record->UsualIntraRate);
        snapshot.deliveryIntraRate = number(record->DeliveryIntraRate);
    }
    m_eventEngine->post(AsterTd::RspQryRULEIntraParameterEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryRULEInterParameter(
        CThostFtdcRULEInterParameterField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::RULEInterParameter snapshot;
    if (record)
    {
        snapshot.tradingDay = AsterDate::fromString(field(record->TradingDay));
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.spreadId = record->SpreadId;
        snapshot.interRate = number(record->InterRate);
        snapshot.leg1ProdFamilyCode = field(record->Leg1ProdFamilyCode);
        snapshot.leg2ProdFamilyCode = field(record->Leg2ProdFamilyCode);
        snapshot.leg1PropFactor = record->Leg1PropFactor;
        snapshot.leg2PropFactor = record->Leg2PropFactor;
        snapshot.commodityGroupId = record->CommodityGroupID;
        snapshot.commodityGroupName = decode(record->CommodityGroupName);
    }
    m_eventEngine->post(AsterTd::RspQryRULEInterParameterEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryInvestorProdRULEMargin(
        CThostFtdcInvestorProdRULEMarginField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::InvestorProdRULEMargin snapshot;
    if (record)
    {
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.prodFamilyCode = field(record->ProdFamilyCode);
        snapshot.instrumentClass = static_cast<AsterTd::Codes::InstrumentClass>(record->InstrumentClass);
        snapshot.commodityGroupId = record->CommodityGroupID;
        snapshot.bStdPosition = number(record->BStdPosition);
        snapshot.sStdPosition = number(record->SStdPosition);
        snapshot.bStdOpenFrozen = number(record->BStdOpenFrozen);
        snapshot.sStdOpenFrozen = number(record->SStdOpenFrozen);
        snapshot.bStdCloseFrozen = number(record->BStdCloseFrozen);
        snapshot.sStdCloseFrozen = number(record->SStdCloseFrozen);
        snapshot.intraProdStdPosition = number(record->IntraProdStdPosition);
        snapshot.netStdPosition = number(record->NetStdPosition);
        snapshot.interProdStdPosition = number(record->InterProdStdPosition);
        snapshot.singleStdPosition = number(record->SingleStdPosition);
        snapshot.intraProdMargin = number(record->IntraProdMargin);
        snapshot.interProdMargin = number(record->InterProdMargin);
        snapshot.singleMargin = number(record->SingleMargin);
        snapshot.nonCombMargin = number(record->NonCombMargin);
        snapshot.addOnMargin = number(record->AddOnMargin);
        snapshot.exchMargin = number(record->ExchMargin);
        snapshot.addOnFrozenMargin = number(record->AddOnFrozenMargin);
        snapshot.openFrozenMargin = number(record->OpenFrozenMargin);
        snapshot.closeFrozenMargin = number(record->CloseFrozenMargin);
        snapshot.margin = number(record->Margin);
        snapshot.frozenMargin = number(record->FrozenMargin);
    }
    m_eventEngine->post(AsterTd::RspQryInvestorProdRULEMarginEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}

void AsterTdApi::OnRspQryInvestorPortfSetting(
        CThostFtdcInvestorPortfSettingField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast)
{
    AsterTd::InvestorPortfSetting snapshot;
    if (record)
    {
        snapshot.exchangeId = field(record->ExchangeID);
        snapshot.brokerId = field(record->BrokerID);
        snapshot.investorId = field(record->InvestorID);
        snapshot.hedgeFlag = static_cast<AsterTd::Codes::HedgeFlag>(record->HedgeFlag);
        snapshot.usePortf = record->UsePortf;
    }
    m_eventEngine->post(AsterTd::RspQryInvestorPortfSettingEvent(
        std::move(snapshot), record != nullptr, responseError(info), requestId, isLast));
}
