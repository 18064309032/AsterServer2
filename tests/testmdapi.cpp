#include "testmdapi.h"

TestMdApi::TestMdApi()
    : m_spi(nullptr)
    , m_requestId(0)
    , m_loginStatus(0)
    , m_released(false)
    , m_requests()
{
}

CThostFtdcMdSpi& TestMdApi::spi() const
{
    return *m_spi;
}

int TestMdApi::requestId() const
{
    return m_requestId;
}

void TestMdApi::setLoginStatus(int status)
{
    m_loginStatus = status;
}

bool TestMdApi::released() const
{
    return m_released;
}

const std::string& TestMdApi::requests() const
{
    return m_requests;
}

TestMdApi& TestMdApi::instance()
{
    static TestMdApi session;
    return session;
}

void TestMdApi::Release()
{
    m_released = m_spi == nullptr;
}

void TestMdApi::Init()
{
    m_released = false;
}

int TestMdApi::Join()
{
    return 0;
}

const char* TestMdApi::GetTradingDay()
{
    return "";
}

void TestMdApi::RegisterFront(char*)
{
}

void TestMdApi::RegisterNameServer(char*)
{
}

void TestMdApi::RegisterFensUserInfo(CThostFtdcFensUserInfoField*)
{
}

void TestMdApi::RegisterSpi(CThostFtdcMdSpi* spi)
{
    m_spi = spi;
}

int TestMdApi::SubscribeMarketData(char** codes, int count)
{
    return record('S', codes, count);
}

int TestMdApi::UnSubscribeMarketData(char** codes, int count)
{
    return record('T', codes, count);
}

int TestMdApi::SubscribeForQuoteRsp(char** codes, int count)
{
    return record('Q', codes, count);
}

int TestMdApi::UnSubscribeForQuoteRsp(char** codes, int count)
{
    return record('U', codes, count);
}

int TestMdApi::ReqUserLogin(CThostFtdcReqUserLoginField* request, int requestId)
{
    m_requestId = requestId;
    if (request->UserID[0] == '\0')
    {
        return !request->BrokerID[0] && !request->Password[0] ? m_loginStatus : -1;
    }
    return std::string(request->BrokerID) == "9999" && std::string(request->UserID) == "user" &&
        std::string(request->Password) == "test" ? 0 : -2;
}

int TestMdApi::ReqUserLogout(CThostFtdcUserLogoutField*, int)
{
    return -1;
}

int TestMdApi::ReqQryMulticastInstrument(CThostFtdcQryMulticastInstrumentField*, int)
{
    return -1;
}

int TestMdApi::record(char operation, char** codes, int count)
{
    m_requests += operation;
    for (int index = 0; index < count; ++index)
    {
        m_requests += codes[index];
    }
    return operation == 'U' ? -3 : 0;
}

/**
 * @brief 仅测试目标提供 SDK 工厂实现。
 *
 * @return 离线会话。
 */
CThostFtdcMdApi* CThostFtdcMdApi::CreateFtdcMdApi(const char*, bool, bool)
{
    return &TestMdApi::instance();
}

/**
 * @brief 提供离线版本标识。
 *
 * @return 测试版本。
 */
const char* CThostFtdcMdApi::GetApiVersion()
{
    return "offline";
}
