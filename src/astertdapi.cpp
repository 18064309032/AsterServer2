#include <cmath>
#include <cstring>
#include <vector>

#include "astertdapi.h"

AsterTdApi::AsterTdApi()
    : m_api(nullptr)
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
