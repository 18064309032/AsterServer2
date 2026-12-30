#include "astermaincontractmappingquery.h"

AsterMainContractMappingQuery::AsterMainContractMappingQuery(const std::string& exchangeCode, const std::string& productCode)
    : m_exchangeCode(exchangeCode),
      m_productCode(productCode),
      m_firstDay(),
      m_lastDay()
{
}

const std::string& AsterMainContractMappingQuery::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

const std::string& AsterMainContractMappingQuery::productCode() const noexcept
{
    return m_productCode;
}

const AsterDate& AsterMainContractMappingQuery::firstDay() const noexcept
{
    return m_firstDay;
}

const AsterDate& AsterMainContractMappingQuery::lastDay() const noexcept
{
    return m_lastDay;
}

void AsterMainContractMappingQuery::setFirstDay(const AsterDate& firstDay)
{
    m_firstDay = firstDay;
}

void AsterMainContractMappingQuery::setLastDay(const AsterDate& lastDay)
{
    m_lastDay = lastDay;
}
