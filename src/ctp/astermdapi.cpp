#include "astermdapi.h"

void AsterMdApi::OnFrontConnected()
{
}

void AsterMdApi::OnFrontDisconnected(int)
{
}

void AsterMdApi::OnHeartBeatWarning(int)
{
}

void AsterMdApi::OnRspUserLogin(CThostFtdcRspUserLoginField*, CThostFtdcRspInfoField*, int, bool)
{
}

void AsterMdApi::OnRspUserLogout(CThostFtdcUserLogoutField*, CThostFtdcRspInfoField*, int, bool)
{
}

void AsterMdApi::OnRspQryMulticastInstrument(CThostFtdcMulticastInstrumentField*, CThostFtdcRspInfoField*, int, bool)
{
}

void AsterMdApi::OnRspError(CThostFtdcRspInfoField*, int, bool)
{
}

void AsterMdApi::OnRspSubMarketData(CThostFtdcSpecificInstrumentField*, CThostFtdcRspInfoField*, int, bool)
{
}

void AsterMdApi::OnRspUnSubMarketData(CThostFtdcSpecificInstrumentField*, CThostFtdcRspInfoField*, int, bool)
{
}

void AsterMdApi::OnRspSubForQuoteRsp(CThostFtdcSpecificInstrumentField*, CThostFtdcRspInfoField*, int, bool)
{
}

void AsterMdApi::OnRspUnSubForQuoteRsp(CThostFtdcSpecificInstrumentField*, CThostFtdcRspInfoField*, int, bool)
{
}

void AsterMdApi::OnRtnDepthMarketData(CThostFtdcDepthMarketDataField*)
{
}

void AsterMdApi::OnRtnForQuoteRsp(CThostFtdcForQuoteRspField*)
{
}
