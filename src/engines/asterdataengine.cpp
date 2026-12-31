#include <array>
#include <chrono>
#include <cmath>
#include <exception>
#include <functional>
#include <limits>
#include <stdexcept>

#include <drogon/HttpAppFramework.h>
#include <drogon/orm/Field.h>
#include <drogon/orm/Row.h>
#include <json/writer.h>
#include <trantor/net/EventLoop.h>

#include "asteraccountchangedevent.h"
#include "asterappstartevent.h"
#include "asterenginestatechangeevent.h"
#include "astereventengine.h"
#include "astersystemmessageevent.h"
#include "asterthreaddata.h"

#include "asterdataengine.h"

AsterDataEngine::AsterDataEngine(AsterObject* parent)
    : AsterObject(parent)
    , m_state(Aster::EngineState::Created)
    , m_database()
    , m_pendingOperations(0)
{
    if (!eventEngine())
    {
        throw std::logic_error("创建数据引擎前必须在当前线程创建事件引擎");
    }
    eventEngine()->addBroadcastReceiver(this);
}

AsterDataEngine::~AsterDataEngine()
{
    eventEngine()->removeBroadcastReceiver(this);
}

void AsterDataEngine::onOperationAborted()
{
    if (!threadData()->isCurrentThread())
    {
        // 在主循环接手前保留计数，防止应用提前退出并销毁引擎。
        drogon::app().getLoop()->queueInLoop(std::bind_front(&AsterDataEngine::onOperationAborted, this));
        return;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
}

void AsterDataEngine::appStartEvent(AsterAppStartEvent* event)
{
    const std::int64_t accountId = event->config().activeAccountId();
    m_database = drogon::app().getDbClient();
    setState(Aster::EngineState::Running);
    // 状态广播可能同步触发停止，返回后确认仍可提交账户查询。
    if (isAvailable() && accountId != 0)
    {
        queryActiveAccount(accountId);
    }
}

Aster::EngineState AsterDataEngine::state() const noexcept
{
    return m_state;
}

bool AsterDataEngine::isAvailable() const noexcept
{
    return m_state == Aster::EngineState::Running;
}

bool AsterDataEngine::isRunning() const noexcept
{
    return m_state != Aster::EngineState::Created && !isStopped();
}

bool AsterDataEngine::isStopped() const noexcept
{
    return m_state == Aster::EngineState::Stopped;
}

drogon::Task<bool> AsterDataEngine::saveExchanges(std::vector<AsterExchange> exchanges)
{
    bool success;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        co_return false;
    }
    ++m_pendingOperations;
    try
    {
        Json::Value rows(Json::arrayValue);
        for (const AsterExchange& exchange : exchanges)
        {
            Json::Value row(Json::objectValue);
            row["code"] = exchange.code();
            row["name"] = exchange.name();
            row["short_name"] = exchange.shortName();
            row["country_code"] = exchange.countryCode();
            row["country_name"] = exchange.countryName();
            row["timezone"] = exchange.timezone();
            row["website"] = exchange.website();
            row["address"] = exchange.address();
            row["phone"] = exchange.phone();
            row["email"] = exchange.email();
            row["description"] = exchange.description();
            rows.append(row);
        }
        const std::string sql =
            "INSERT INTO exchanges (code, name, short_name, country_code, country_name, timezone, website, address, phone, email, description) "
            "SELECT code, name, NULLIF(short_name, ''), country_code, country_name, timezone, NULLIF(website, ''), NULLIF(address, ''), "
            "NULLIF(phone, ''), NULLIF(email, ''), NULLIF(description, '') FROM jsonb_to_recordset($1::jsonb) "
            "AS x(code text, name text, short_name text, country_code text, country_name text, timezone text, "
            "website text, address text, phone text, email text, description text) "
            "ON CONFLICT (code) DO UPDATE SET name=EXCLUDED.name, short_name=EXCLUDED.short_name, "
            "country_code=EXCLUDED.country_code, country_name=EXCLUDED.country_name, timezone=EXCLUDED.timezone, "
            "website=EXCLUDED.website, address=EXCLUDED.address, phone=EXCLUDED.phone, email=EXCLUDED.email, description=EXCLUDED.description";
        co_await m_database->execSqlCoro(sql, Json::writeString(Json::StreamWriterBuilder(), rows));
        success = true;
    }
    catch (const std::exception&)
    {
        success = false;
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (!success)
        {
            error("数据库操作失败：saveExchanges");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    co_return success;
}

drogon::Task<std::vector<AsterExchange>> AsterDataEngine::queryExchanges(std::vector<std::string> codes)
{
    std::vector<AsterExchange> exchanges;
    std::exception_ptr failure;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        throw std::logic_error("数据引擎不可用");
    }
    ++m_pendingOperations;
    try
    {
        Json::Value values(Json::arrayValue);
        for (const std::string& code : codes)
        {
            values.append(code);
        }
        const std::string sql =
            "SELECT code, name, short_name, country_code, country_name, timezone, website, address, phone, email, description "
            "FROM exchanges WHERE jsonb_array_length($1::jsonb)=0 OR code IN "
            "(SELECT jsonb_array_elements_text($1::jsonb)) ORDER BY code";
        const drogon::orm::Result result = co_await m_database->execSqlCoro(sql, Json::writeString(Json::StreamWriterBuilder(), values));
        for (const drogon::orm::Row& row : result)
        {
            AsterExchange exchange(row["code"].as<std::string>());
            exchange.setName(row["name"].as<std::string>());
            exchange.setShortName(row["short_name"].as<std::string>());
            exchange.setCountryCode(row["country_code"].as<std::string>());
            exchange.setCountryName(row["country_name"].as<std::string>());
            exchange.setTimezone(row["timezone"].as<std::string>());
            exchange.setWebsite(row["website"].as<std::string>());
            exchange.setAddress(row["address"].as<std::string>());
            exchange.setPhone(row["phone"].as<std::string>());
            exchange.setEmail(row["email"].as<std::string>());
            exchange.setDescription(row["description"].as<std::string>());
            exchanges.push_back(exchange);
        }
    }
    catch (const std::exception&)
    {
        failure = std::current_exception();
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (failure)
        {
            error("数据库操作失败：queryExchanges");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    if (failure)
    {
        std::rethrow_exception(failure);
    }
    co_return exchanges;
}

drogon::Task<std::vector<AsterUser>> AsterDataEngine::queryUsers(std::vector<std::string> usernames)
{
    std::vector<AsterUser> users;
    std::exception_ptr failure;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        throw std::logic_error("数据引擎不可用");
    }
    ++m_pendingOperations;
    try
    {
        Json::Value values(Json::arrayValue);
        for (const std::string& value : usernames)
        {
            values.append(value);
        }
        const std::string sql =
            "SELECT \"id\", \"username\", \"display_name\", \"password_hash\", \"is_admin\", \"enabled\", \"email\", \"phone\", (EXTRACT(EPOCH "
            "FROM \"created_at\") * 1000000)::bigint AS \"created_at\", (EXTRACT(EPOCH FROM \"updated_at\") * 1000000)::bigint AS "
            "\"updated_at\", (EXTRACT(EPOCH FROM \"last_login_at\") * 1000000)::bigint AS \"last_login_at\", host(\"last_login_ip\") AS \"last_login_ip\" FROM users "
            "WHERE (jsonb_array_length($1::jsonb) = 0 OR \"username\" IN (SELECT value FROM jsonb_array_elements_text($1::jsonb) AS "
            "selected(value))) ORDER BY \"username\"";
        const drogon::orm::Result result = co_await m_database->execSqlCoro(sql, Json::writeString(Json::StreamWriterBuilder(), values));
        for (const drogon::orm::Row& row : result)
        {
            AsterUser item(row["username"].as<std::string>());
            item.setId(row["id"].as<std::int64_t>());
            item.setDisplayName(row["display_name"].as<std::string>());
            item.setPasswordHash(row["password_hash"].as<std::string>());
            item.setAdmin(row["is_admin"].as<bool>());
            item.setEnabled(row["enabled"].as<bool>());
            item.setEmail(row["email"].as<std::string>());
            item.setPhone(row["phone"].as<std::string>());
            item.setCreatedAt(AsterDateTime::fromMicrosecondsSinceEpoch(row["created_at"].as<std::int64_t>()));
            item.setUpdatedAt(AsterDateTime::fromMicrosecondsSinceEpoch(row["updated_at"].as<std::int64_t>()));
            item.setLastLoginAt(row["last_login_at"].isNull() ? AsterDateTime() : AsterDateTime::fromMicrosecondsSinceEpoch(row["last_login_at"].as<std::int64_t>()));
            item.setLastLoginIp(row["last_login_ip"].as<std::string>());
            users.push_back(item);
        }
    }
    catch (const std::exception&)
    {
        failure = std::current_exception();
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (failure)
        {
            error("数据库操作失败：queryUsers");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    if (failure)
    {
        std::rethrow_exception(failure);
    }
    co_return users;
}

drogon::Task<std::int64_t> AsterDataEngine::createUser(AsterUser user)
{
    std::int64_t id = 0;
    bool failed = false;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        co_return 0;
    }
    ++m_pendingOperations;
    try
    {
        const std::chrono::time_zone* utc = std::chrono::locate_zone("UTC");
        Json::Value rows(Json::arrayValue);
        Json::Value row(Json::objectValue);
        row["username"] = user.username();
        row["display_name"] = user.displayName();
        row["password_hash"] = user.passwordHash();
        row["is_admin"] = user.isAdmin();
        row["enabled"] = user.isEnabled();
        row["email"] = user.email();
        row["phone"] = user.phone();
        row["created_at"] = user.createdAt().toString(*utc) + "+00";
        row["updated_at"] = user.updatedAt().toString(*utc) + "+00";
        row["last_login_at"] = user.lastLoginAt().isValid() ? Json::Value(user.lastLoginAt().toString(*utc) + "+00") : Json::Value();
        row["last_login_ip"] = user.lastLoginIp();
        rows.append(row);
        const std::string sql =
            "INSERT INTO users (\"username\", \"display_name\", \"password_hash\", \"is_admin\", \"enabled\", \"email\", \"phone\", "
            "\"created_at\", \"updated_at\", \"last_login_at\", \"last_login_ip\") SELECT x.\"username\", x.\"display_name\", "
            "x.\"password_hash\", x.\"is_admin\", x.\"enabled\", NULLIF(x.\"email\", ''), NULLIF(x.\"phone\", ''), NULLIF(x.\"created_at\", "
            "'')::timestamptz, NULLIF(x.\"updated_at\", '')::timestamptz, NULLIF(x.\"last_login_at\", '')::timestamptz, "
            "NULLIF(x.\"last_login_ip\", '')::inet FROM jsonb_to_recordset($1::jsonb) AS x(\"username\" text, \"display_name\" text, "
            "\"password_hash\" text, \"is_admin\" boolean, \"enabled\" boolean, \"email\" text, \"phone\" text, \"created_at\" text, "
            "\"updated_at\" text, \"last_login_at\" text, \"last_login_ip\" text) RETURNING id";
        const drogon::orm::Result result = co_await m_database->execSqlCoro(sql, Json::writeString(Json::StreamWriterBuilder(), rows));
        id = result[0]["id"].as<std::int64_t>();
    }
    catch (const std::exception&)
    {
        failed = true;
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (failed)
        {
            error("数据库操作失败：createUser，用户编号：" + std::to_string(user.id()));
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    co_return id;
}

drogon::Task<bool> AsterDataEngine::updateUser(AsterUser user)
{
    bool success;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        co_return false;
    }
    ++m_pendingOperations;
    try
    {
        Json::Value rows(Json::arrayValue);
        Json::Value row(Json::objectValue);
        row["id"] = Json::Int64(user.id());
        row["display_name"] = user.displayName();
        row["is_admin"] = user.isAdmin();
        row["enabled"] = user.isEnabled();
        row["email"] = user.email();
        row["phone"] = user.phone();
        rows.append(row);
        const std::string sql =
            "UPDATE users AS target SET \"display_name\" = x.\"display_name\", \"is_admin\" = x.\"is_admin\", \"enabled\" = x.\"enabled\", "
            "\"email\" = NULLIF(x.\"email\", ''), \"phone\" = NULLIF(x.\"phone\", ''), updated_at = CURRENT_TIMESTAMP FROM "
            "jsonb_to_recordset($1::jsonb) AS x(\"id\" bigint, \"display_name\" text, \"is_admin\" boolean, \"enabled\" boolean, \"email\" "
            "text, \"phone\" text) WHERE target.\"id\" = x.\"id\"";
        co_await m_database->execSqlCoro(sql, Json::writeString(Json::StreamWriterBuilder(), rows));
        success = true;
    }
    catch (const std::exception&)
    {
        success = false;
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (!success)
        {
            error("数据库操作失败：updateUser，用户编号：" + std::to_string(user.id()));
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    co_return success;
}

drogon::Task<bool> AsterDataEngine::updateUserPasswordHash(AsterUser user)
{
    bool success;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        co_return false;
    }
    ++m_pendingOperations;
    try
    {
        Json::Value rows(Json::arrayValue);
        Json::Value row(Json::objectValue);
        row["id"] = Json::Int64(user.id());
        row["password_hash"] = user.passwordHash();
        rows.append(row);
        const std::string sql =
            "UPDATE users AS target SET \"password_hash\" = x.\"password_hash\", updated_at = CURRENT_TIMESTAMP FROM "
            "jsonb_to_recordset($1::jsonb) AS x(\"id\" bigint, \"password_hash\" text) WHERE target.\"id\" = x.\"id\"";
        co_await m_database->execSqlCoro(sql, Json::writeString(Json::StreamWriterBuilder(), rows));
        success = true;
    }
    catch (const std::exception&)
    {
        success = false;
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (!success)
        {
            error("数据库操作失败：updateUserPasswordHash，用户编号：" + std::to_string(user.id()));
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    co_return success;
}

drogon::Task<bool> AsterDataEngine::updateUserLogin(AsterUser user)
{
    bool success;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        co_return false;
    }
    ++m_pendingOperations;
    try
    {
        const std::chrono::time_zone* utc = std::chrono::locate_zone("UTC");
        Json::Value rows(Json::arrayValue);
        Json::Value row(Json::objectValue);
        row["id"] = Json::Int64(user.id());
        row["last_login_at"] = user.lastLoginAt().isValid() ? Json::Value(user.lastLoginAt().toString(*utc) + "+00") : Json::Value();
        row["last_login_ip"] = user.lastLoginIp();
        rows.append(row);
        const std::string sql =
            "UPDATE users AS target SET \"last_login_at\" = NULLIF(x.\"last_login_at\", '')::timestamptz, \"last_login_ip\" = "
            "NULLIF(x.\"last_login_ip\", '')::inet FROM jsonb_to_recordset($1::jsonb) AS x(\"id\" bigint, \"last_login_at\" text, "
            "\"last_login_ip\" text) WHERE target.\"id\" = x.\"id\"";
        co_await m_database->execSqlCoro(sql, Json::writeString(Json::StreamWriterBuilder(), rows));
        success = true;
    }
    catch (const std::exception&)
    {
        success = false;
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (!success)
        {
            error("数据库操作失败：updateUserLogin，用户编号：" + std::to_string(user.id()));
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    co_return success;
}

drogon::Task<std::vector<AsterAccount>> AsterDataEngine::queryAccounts(std::vector<std::int64_t> accountIds)
{
    std::vector<AsterAccount> accounts;
    std::exception_ptr failure;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        throw std::logic_error("数据引擎不可用");
    }
    ++m_pendingOperations;
    try
    {
        Json::Value values(Json::arrayValue);
        for (const std::int64_t& value : accountIds)
        {
            values.append(Json::Int64(value));
        }
        const std::string sql =
            "SELECT \"id\", \"name\", \"broker_code\", \"broker_name\", \"user_id\", \"investor_id\", \"account_id\", \"environment\", "
            "\"md_fronts\", \"td_fronts\", \"app_id\", \"product_info\", \"enabled\", \"description\" FROM accounts WHERE "
            "(jsonb_array_length($1::jsonb) = 0 OR \"id\" IN (SELECT value::bigint FROM jsonb_array_elements_text($1::jsonb) AS "
            "selected(value))) ORDER BY \"id\"";
        const drogon::orm::Result result = co_await m_database->execSqlCoro(sql, Json::writeString(Json::StreamWriterBuilder(), values));
        for (const drogon::orm::Row& row : result)
        {
            AsterAccount item(row["environment"].as<std::string>(), row["broker_code"].as<std::string>(), row["user_id"].as<std::string>());
            item.setId(row["id"].as<std::int64_t>());
            item.setName(row["name"].as<std::string>());
            item.setBrokerName(row["broker_name"].as<std::string>());
            item.setInvestorId(row["investor_id"].as<std::string>());
            item.setAccountId(row["account_id"].as<std::string>());
            std::vector<std::string> mdFronts;
            for (const std::shared_ptr<std::string>& address : row["md_fronts"].asArray<std::string>())
            {
                mdFronts.push_back(*address);
            }
            item.setMdFronts(mdFronts);
            std::vector<std::string> tdFronts;
            for (const std::shared_ptr<std::string>& address : row["td_fronts"].asArray<std::string>())
            {
                tdFronts.push_back(*address);
            }
            item.setTdFronts(tdFronts);
            item.setAppId(row["app_id"].as<std::string>());
            item.setProductInfo(row["product_info"].as<std::string>());
            item.setEnabled(row["enabled"].as<bool>());
            item.setDescription(row["description"].as<std::string>());
            accounts.push_back(item);
        }
    }
    catch (const std::exception&)
    {
        failure = std::current_exception();
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (failure)
        {
            error("数据库操作失败：queryAccounts");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    if (failure)
    {
        std::rethrow_exception(failure);
    }
    co_return accounts;
}

drogon::Task<std::int64_t> AsterDataEngine::createAccount(AsterAccount account)
{
    std::int64_t id = 0;
    bool failed = false;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        co_return 0;
    }
    ++m_pendingOperations;
    try
    {
        Json::Value rows(Json::arrayValue);
        Json::Value row(Json::objectValue);
        row["name"] = account.name();
        row["broker_code"] = account.brokerCode();
        row["broker_name"] = account.brokerName();
        row["user_id"] = account.userId();
        row["investor_id"] = account.investorId();
        row["account_id"] = account.accountId();
        row["environment"] = account.environment();
        row["md_fronts"] = Json::Value(Json::arrayValue);
        for (const std::string& address : account.mdFronts())
        {
            row["md_fronts"].append(address);
        }
        row["td_fronts"] = Json::Value(Json::arrayValue);
        for (const std::string& address : account.tdFronts())
        {
            row["td_fronts"].append(address);
        }
        row["app_id"] = account.appId();
        row["product_info"] = account.productInfo();
        row["enabled"] = account.isEnabled();
        row["description"] = account.description();
        rows.append(row);
        const std::string sql =
            "INSERT INTO accounts (\"name\", \"broker_code\", \"broker_name\", \"user_id\", \"investor_id\", \"account_id\", \"environment\", "
            "\"md_fronts\", \"td_fronts\", \"app_id\", \"product_info\", \"enabled\", \"description\") SELECT x.\"name\", x.\"broker_code\", "
            "NULLIF(x.\"broker_name\", ''), x.\"user_id\", NULLIF(x.\"investor_id\", ''), NULLIF(x.\"account_id\", ''), x.\"environment\", "
            "ARRAY(SELECT jsonb_array_elements_text(x.\"md_fronts\")), ARRAY(SELECT jsonb_array_elements_text(x.\"td_fronts\")), "
            "NULLIF(x.\"app_id\", ''), NULLIF(x.\"product_info\", ''), x.\"enabled\", NULLIF(x.\"description\", '') FROM "
            "jsonb_to_recordset($1::jsonb) AS x(\"name\" text, \"broker_code\" text, \"broker_name\" text, \"user_id\" text, "
            "\"investor_id\" text, \"account_id\" text, \"environment\" text, \"md_fronts\" jsonb, \"td_fronts\" jsonb, \"app_id\" text, "
            "\"product_info\" text, \"enabled\" boolean, \"description\" text) RETURNING id";
        const drogon::orm::Result result = co_await m_database->execSqlCoro(sql, Json::writeString(Json::StreamWriterBuilder(), rows));
        id = result[0]["id"].as<std::int64_t>();
    }
    catch (const std::exception&)
    {
        failed = true;
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (failed)
        {
            error("数据库操作失败：createAccount，账户编号：" + std::to_string(account.id()));
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    co_return id;
}

drogon::Task<bool> AsterDataEngine::updateAccount(AsterAccount account)
{
    bool success;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        co_return false;
    }
    ++m_pendingOperations;
    try
    {
        Json::Value rows(Json::arrayValue);
        Json::Value row(Json::objectValue);
        row["id"] = Json::Int64(account.id());
        row["name"] = account.name();
        row["broker_name"] = account.brokerName();
        row["investor_id"] = account.investorId();
        row["account_id"] = account.accountId();
        row["md_fronts"] = Json::Value(Json::arrayValue);
        for (const std::string& address : account.mdFronts())
        {
            row["md_fronts"].append(address);
        }
        row["td_fronts"] = Json::Value(Json::arrayValue);
        for (const std::string& address : account.tdFronts())
        {
            row["td_fronts"].append(address);
        }
        row["app_id"] = account.appId();
        row["product_info"] = account.productInfo();
        row["enabled"] = account.isEnabled();
        row["description"] = account.description();
        rows.append(row);
        const std::string sql =
            "UPDATE accounts AS target SET \"name\" = x.\"name\", \"broker_name\" = NULLIF(x.\"broker_name\", ''), \"investor_id\" = "
            "NULLIF(x.\"investor_id\", ''), \"account_id\" = NULLIF(x.\"account_id\", ''), \"md_fronts\" = ARRAY(SELECT "
            "jsonb_array_elements_text(x.\"md_fronts\")), \"td_fronts\" = ARRAY(SELECT jsonb_array_elements_text(x.\"td_fronts\")), "
            "\"app_id\" = NULLIF(x.\"app_id\", ''), \"product_info\" = NULLIF(x.\"product_info\", ''), \"enabled\" = x.\"enabled\", "
            "\"description\" = NULLIF(x.\"description\", '') FROM jsonb_to_recordset($1::jsonb) AS x(\"id\" bigint, \"name\" text, "
            "\"broker_name\" text, \"investor_id\" text, \"account_id\" text, \"md_fronts\" jsonb, \"td_fronts\" jsonb, \"app_id\" text, "
            "\"product_info\" text, \"enabled\" boolean, \"description\" text) WHERE target.\"id\" = x.\"id\"";
        co_await m_database->execSqlCoro(sql, Json::writeString(Json::StreamWriterBuilder(), rows));
        success = true;
    }
    catch (const std::exception&)
    {
        success = false;
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (!success)
        {
            error("数据库操作失败：updateAccount，账户编号：" + std::to_string(account.id()));
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    co_return success;
}

drogon::Task<bool> AsterDataEngine::saveProducts(std::vector<AsterProduct> products)
{
    bool success;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        co_return false;
    }
    ++m_pendingOperations;
    try
    {
        Json::Value rows(Json::arrayValue);
        for (const AsterProduct& item : products)
        {
            Json::Value row(Json::objectValue);
            row["exchange_code"] = item.exchangeCode();
            row["code"] = item.code();
            row["exchange_symbol"] = item.exchangeSymbol();
            row["name"] = item.name();
            row["type"] = item.type();
            row["category"] = item.category();
            row["multiplier"] = item.multiplier();
            row["price_tick"] = std::isnan(item.priceTick()) ? Json::Value() : Json::Value(item.priceTick());
            row["unit"] = item.unit();
            row["quote_unit"] = item.quoteUnit();
            row["currency"] = item.currency();
            row["min_market_volume"] = item.minMarketVolume();
            row["max_market_volume"] = item.maxMarketVolume();
            row["min_limit_volume"] = item.minLimitVolume();
            row["max_limit_volume"] = item.maxLimitVolume();
            row["position_type"] = item.positionType();
            row["position_date_type"] = item.positionDateType();
            row["close_type"] = item.closeType();
            row["description"] = item.description();
            row["origin"] = item.origin();
            row["uses"] = item.uses();
            row["seasonality"] = item.seasonality();
            row["delivery_unit"] = item.deliveryUnit();
            row["delivery_standard"] = item.deliveryStandard();
            row["delivery_method"] = item.deliveryMethod();
            rows.append(row);
        }
        const std::string sql =
            "INSERT INTO products (\"exchange_code\", \"code\", \"exchange_symbol\", \"name\", \"type\", \"category\", \"multiplier\", "
            "\"price_tick\", \"unit\", \"quote_unit\", \"currency\", \"min_market_volume\", \"max_market_volume\", \"min_limit_volume\", "
            "\"max_limit_volume\", \"position_type\", \"position_date_type\", \"close_type\", \"description\", \"origin\", \"uses\", "
            "\"seasonality\", \"delivery_unit\", \"delivery_standard\", \"delivery_method\") SELECT x.\"exchange_code\", x.\"code\", "
            "x.\"exchange_symbol\", x.\"name\", x.\"type\", NULLIF(x.\"category\", ''), NULLIF(x.\"multiplier\", -1), x.\"price_tick\", "
            "NULLIF(x.\"unit\", ''), NULLIF(x.\"quote_unit\", ''), NULLIF(x.\"currency\", ''), NULLIF(x.\"min_market_volume\", -1), "
            "NULLIF(x.\"max_market_volume\", -1), NULLIF(x.\"min_limit_volume\", -1), NULLIF(x.\"max_limit_volume\", -1), "
            "NULLIF(x.\"position_type\", ''), NULLIF(x.\"position_date_type\", ''), NULLIF(x.\"close_type\", ''), "
            "NULLIF(x.\"description\", ''), NULLIF(x.\"origin\", ''), NULLIF(x.\"uses\", ''), NULLIF(x.\"seasonality\", ''), "
            "NULLIF(x.\"delivery_unit\", ''), NULLIF(x.\"delivery_standard\", ''), NULLIF(x.\"delivery_method\", '') FROM "
            "jsonb_to_recordset($1::jsonb) AS x(\"exchange_code\" text, \"code\" text, \"exchange_symbol\" text, \"name\" text, \"type\" "
            "text, \"category\" text, \"multiplier\" integer, \"price_tick\" numeric, \"unit\" text, \"quote_unit\" text, \"currency\" text, "
            "\"min_market_volume\" integer, \"max_market_volume\" integer, \"min_limit_volume\" integer, \"max_limit_volume\" integer, "
            "\"position_type\" text, \"position_date_type\" text, \"close_type\" text, \"description\" text, \"origin\" text, \"uses\" text, "
            "\"seasonality\" text, \"delivery_unit\" text, \"delivery_standard\" text, \"delivery_method\" text) ON CONFLICT "
            "(\"exchange_code\", \"code\") DO UPDATE SET \"exchange_symbol\" = EXCLUDED.\"exchange_symbol\", \"name\" = EXCLUDED.\"name\", "
            "\"type\" = EXCLUDED.\"type\", \"category\" = EXCLUDED.\"category\", \"multiplier\" = EXCLUDED.\"multiplier\", \"price_tick\" = "
            "EXCLUDED.\"price_tick\", \"unit\" = EXCLUDED.\"unit\", \"quote_unit\" = EXCLUDED.\"quote_unit\", \"currency\" = "
            "EXCLUDED.\"currency\", \"min_market_volume\" = EXCLUDED.\"min_market_volume\", \"max_market_volume\" = "
            "EXCLUDED.\"max_market_volume\", \"min_limit_volume\" = EXCLUDED.\"min_limit_volume\", \"max_limit_volume\" = "
            "EXCLUDED.\"max_limit_volume\", \"position_type\" = EXCLUDED.\"position_type\", \"position_date_type\" = "
            "EXCLUDED.\"position_date_type\", \"close_type\" = EXCLUDED.\"close_type\", \"description\" = EXCLUDED.\"description\", "
            "\"origin\" = EXCLUDED.\"origin\", \"uses\" = EXCLUDED.\"uses\", \"seasonality\" = EXCLUDED.\"seasonality\", \"delivery_unit\" = "
            "EXCLUDED.\"delivery_unit\", \"delivery_standard\" = EXCLUDED.\"delivery_standard\", \"delivery_method\" = "
            "EXCLUDED.\"delivery_method\"";
        co_await m_database->execSqlCoro(sql, Json::writeString(Json::StreamWriterBuilder(), rows));
        success = true;
    }
    catch (const std::exception&)
    {
        success = false;
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (!success)
        {
            error("数据库操作失败：saveProducts");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    co_return success;
}

drogon::Task<std::vector<AsterProduct>> AsterDataEngine::queryProducts(std::string exchangeCode)
{
    std::vector<AsterProduct> products;
    std::exception_ptr failure;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        throw std::logic_error("数据引擎不可用");
    }
    ++m_pendingOperations;
    try
    {
        const std::string productsSql =
            "SELECT \"exchange_code\", \"code\", \"exchange_symbol\", \"name\", \"type\", \"category\", \"multiplier\", \"price_tick\", \"unit\", "
            "\"quote_unit\", \"currency\", \"min_market_volume\", \"max_market_volume\", \"min_limit_volume\", \"max_limit_volume\", "
            "\"position_type\", \"position_date_type\", \"close_type\", \"description\", \"origin\", \"uses\", \"seasonality\", "
            "\"delivery_unit\", \"delivery_standard\", \"delivery_method\" FROM products WHERE ($1 = '' OR exchange_code = $1) ORDER BY "
            "exchange_code, code";
        const drogon::orm::Result productsResult = co_await m_database->execSqlCoro(productsSql, exchangeCode);
        for (const drogon::orm::Row& row : productsResult)
        {
            AsterProduct item(row["exchange_code"].as<std::string>(), row["code"].as<std::string>());
            item.setExchangeSymbol(row["exchange_symbol"].as<std::string>());
            item.setName(row["name"].as<std::string>());
            item.setType(row["type"].as<std::string>());
            item.setCategory(row["category"].as<std::string>());
            item.setMultiplier(row["multiplier"].isNull() ? -1 : row["multiplier"].as<int>());
            item.setPriceTick(row["price_tick"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["price_tick"].as<double>());
            item.setUnit(row["unit"].as<std::string>());
            item.setQuoteUnit(row["quote_unit"].as<std::string>());
            item.setCurrency(row["currency"].as<std::string>());
            item.setMinMarketVolume(row["min_market_volume"].isNull() ? -1 : row["min_market_volume"].as<int>());
            item.setMaxMarketVolume(row["max_market_volume"].isNull() ? -1 : row["max_market_volume"].as<int>());
            item.setMinLimitVolume(row["min_limit_volume"].isNull() ? -1 : row["min_limit_volume"].as<int>());
            item.setMaxLimitVolume(row["max_limit_volume"].isNull() ? -1 : row["max_limit_volume"].as<int>());
            item.setPositionType(row["position_type"].as<std::string>());
            item.setPositionDateType(row["position_date_type"].as<std::string>());
            item.setCloseType(row["close_type"].as<std::string>());
            item.setDescription(row["description"].as<std::string>());
            item.setOrigin(row["origin"].as<std::string>());
            item.setUses(row["uses"].as<std::string>());
            item.setSeasonality(row["seasonality"].as<std::string>());
            item.setDeliveryUnit(row["delivery_unit"].as<std::string>());
            item.setDeliveryStandard(row["delivery_standard"].as<std::string>());
            item.setDeliveryMethod(row["delivery_method"].as<std::string>());
            products.push_back(item);
        }
    }
    catch (const std::exception&)
    {
        failure = std::current_exception();
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (failure)
        {
            error("数据库操作失败：queryProducts");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    if (failure)
    {
        std::rethrow_exception(failure);
    }
    co_return products;
}

drogon::Task<bool> AsterDataEngine::saveInstruments(std::vector<AsterInstrument> instruments)
{
    bool success;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        co_return false;
    }
    ++m_pendingOperations;
    try
    {
        Json::Value rows(Json::arrayValue);
        for (const AsterInstrument& item : instruments)
        {
            Json::Value row(Json::objectValue);
            row["exchange_code"] = item.exchangeCode();
            row["product_code"] = item.productCode();
            row["code"] = item.code();
            row["native_code"] = item.nativeCode();
            row["name"] = item.name();
            row["type"] = item.type();
            row["delivery_year"] = item.deliveryYear();
            row["delivery_month"] = item.deliveryMonth();
            row["multiplier"] = item.multiplier();
            row["price_tick"] = std::isnan(item.priceTick()) ? Json::Value() : Json::Value(item.priceTick());
            row["min_market_volume"] = item.minMarketVolume();
            row["max_market_volume"] = item.maxMarketVolume();
            row["min_limit_volume"] = item.minLimitVolume();
            row["max_limit_volume"] = item.maxLimitVolume();
            row["created_on"] = item.createdOn().toString();
            row["listed_on"] = item.listedOn().toString();
            row["expires_on"] = item.expiresOn().toString();
            row["delivery_start"] = item.deliveryStart().toString();
            row["delivery_end"] = item.deliveryEnd().toString();
            row["phase"] = item.phase();
            row["is_trading"] = item.isTrading();
            row["position_type"] = item.positionType();
            row["position_date_type"] = item.positionDateType();
            row["long_margin_ratio"] = std::isnan(item.longMarginRatio()) ? Json::Value() : Json::Value(item.longMarginRatio());
            row["short_margin_ratio"] = std::isnan(item.shortMarginRatio()) ? Json::Value() : Json::Value(item.shortMarginRatio());
            row["max_margin_side"] = item.maxMarginSide();
            row["underlying_code"] = item.underlyingCode();
            row["strike_price"] = std::isnan(item.strikePrice()) ? Json::Value() : Json::Value(item.strikePrice());
            row["option_type"] = item.optionType();
            row["underlying_multiplier"] = std::isnan(item.underlyingMultiplier()) ? Json::Value() : Json::Value(item.underlyingMultiplier());
            row["combination_type"] = item.combinationType();
            rows.append(row);
        }
        const std::string sql =
            "INSERT INTO instruments (\"exchange_code\", \"product_code\", \"code\", \"native_code\", \"name\", \"type\", \"delivery_year\", "
            "\"delivery_month\", \"multiplier\", \"price_tick\", \"min_market_volume\", \"max_market_volume\", \"min_limit_volume\", "
            "\"max_limit_volume\", \"created_on\", \"listed_on\", \"expires_on\", \"delivery_start\", \"delivery_end\", \"phase\", "
            "\"is_trading\", \"position_type\", \"position_date_type\", \"long_margin_ratio\", \"short_margin_ratio\", \"max_margin_side\", "
            "\"underlying_code\", \"strike_price\", \"option_type\", \"underlying_multiplier\", \"combination_type\") SELECT "
            "x.\"exchange_code\", x.\"product_code\", x.\"code\", x.\"native_code\", x.\"name\", x.\"type\", NULLIF(x.\"delivery_year\", -1), "
            "NULLIF(x.\"delivery_month\", -1), NULLIF(x.\"multiplier\", -1), x.\"price_tick\", NULLIF(x.\"min_market_volume\", -1), "
            "NULLIF(x.\"max_market_volume\", -1), NULLIF(x.\"min_limit_volume\", -1), NULLIF(x.\"max_limit_volume\", -1), "
            "NULLIF(x.\"created_on\", '')::date, NULLIF(x.\"listed_on\", '')::date, NULLIF(x.\"expires_on\", '')::date, "
            "NULLIF(x.\"delivery_start\", '')::date, NULLIF(x.\"delivery_end\", '')::date, NULLIF(x.\"phase\", ''), x.\"is_trading\", "
            "NULLIF(x.\"position_type\", ''), NULLIF(x.\"position_date_type\", ''), x.\"long_margin_ratio\", x.\"short_margin_ratio\", "
            "NULLIF(x.\"max_margin_side\", ''), NULLIF(x.\"underlying_code\", ''), x.\"strike_price\", NULLIF(x.\"option_type\", ''), "
            "x.\"underlying_multiplier\", NULLIF(x.\"combination_type\", '') FROM jsonb_to_recordset($1::jsonb) AS x(\"exchange_code\" "
            "text, \"product_code\" text, \"code\" text, \"native_code\" text, \"name\" text, \"type\" text, \"delivery_year\" integer, "
            "\"delivery_month\" integer, \"multiplier\" integer, \"price_tick\" numeric, \"min_market_volume\" integer, "
            "\"max_market_volume\" integer, \"min_limit_volume\" integer, \"max_limit_volume\" integer, \"created_on\" text, \"listed_on\" "
            "text, \"expires_on\" text, \"delivery_start\" text, \"delivery_end\" text, \"phase\" text, \"is_trading\" boolean, "
            "\"position_type\" text, \"position_date_type\" text, \"long_margin_ratio\" numeric, \"short_margin_ratio\" numeric, "
            "\"max_margin_side\" text, \"underlying_code\" text, \"strike_price\" numeric, \"option_type\" text, \"underlying_multiplier\" "
            "numeric, \"combination_type\" text) ON CONFLICT (\"exchange_code\", \"code\") DO UPDATE SET \"product_code\" = "
            "EXCLUDED.\"product_code\", \"native_code\" = EXCLUDED.\"native_code\", \"name\" = EXCLUDED.\"name\", \"type\" = EXCLUDED.\"type\", "
            "\"delivery_year\" = EXCLUDED.\"delivery_year\", \"delivery_month\" = EXCLUDED.\"delivery_month\", \"multiplier\" = "
            "EXCLUDED.\"multiplier\", \"price_tick\" = EXCLUDED.\"price_tick\", \"min_market_volume\" = EXCLUDED.\"min_market_volume\", "
            "\"max_market_volume\" = EXCLUDED.\"max_market_volume\", \"min_limit_volume\" = EXCLUDED.\"min_limit_volume\", "
            "\"max_limit_volume\" = EXCLUDED.\"max_limit_volume\", \"created_on\" = EXCLUDED.\"created_on\", \"listed_on\" = "
            "EXCLUDED.\"listed_on\", \"expires_on\" = EXCLUDED.\"expires_on\", \"delivery_start\" = EXCLUDED.\"delivery_start\", "
            "\"delivery_end\" = EXCLUDED.\"delivery_end\", \"phase\" = EXCLUDED.\"phase\", \"is_trading\" = EXCLUDED.\"is_trading\", "
            "\"position_type\" = EXCLUDED.\"position_type\", \"position_date_type\" = EXCLUDED.\"position_date_type\", "
            "\"long_margin_ratio\" = EXCLUDED.\"long_margin_ratio\", \"short_margin_ratio\" = EXCLUDED.\"short_margin_ratio\", "
            "\"max_margin_side\" = EXCLUDED.\"max_margin_side\", \"underlying_code\" = EXCLUDED.\"underlying_code\", \"strike_price\" = "
            "EXCLUDED.\"strike_price\", \"option_type\" = EXCLUDED.\"option_type\", \"underlying_multiplier\" = "
            "EXCLUDED.\"underlying_multiplier\", \"combination_type\" = EXCLUDED.\"combination_type\"";
        co_await m_database->execSqlCoro(sql, Json::writeString(Json::StreamWriterBuilder(), rows));
        success = true;
    }
    catch (const std::exception&)
    {
        success = false;
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (!success)
        {
            error("数据库操作失败：saveInstruments");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    co_return success;
}

drogon::Task<std::vector<AsterInstrument>> AsterDataEngine::queryInstruments(std::string exchangeCode, std::string productCode)
{
    std::vector<AsterInstrument> instruments;
    std::exception_ptr failure;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        throw std::logic_error("数据引擎不可用");
    }
    ++m_pendingOperations;
    try
    {
        const std::string instrumentsSql =
            "SELECT \"exchange_code\", \"product_code\", \"code\", \"native_code\", \"name\", \"type\", \"delivery_year\", \"delivery_month\", "
            "\"multiplier\", \"price_tick\", \"min_market_volume\", \"max_market_volume\", \"min_limit_volume\", \"max_limit_volume\", "
            "to_char(\"created_on\", 'YYYY-MM-DD') AS \"created_on\", to_char(\"listed_on\", 'YYYY-MM-DD') AS \"listed_on\", "
            "to_char(\"expires_on\", 'YYYY-MM-DD') AS \"expires_on\", to_char(\"delivery_start\", 'YYYY-MM-DD') AS \"delivery_start\", "
            "to_char(\"delivery_end\", 'YYYY-MM-DD') AS \"delivery_end\", \"phase\", \"is_trading\", \"position_type\", "
            "\"position_date_type\", \"long_margin_ratio\", \"short_margin_ratio\", \"max_margin_side\", \"underlying_code\", "
            "\"strike_price\", \"option_type\", \"underlying_multiplier\", \"combination_type\" FROM instruments WHERE ($1 = '' OR "
            "exchange_code = $1) AND ($2 = '' OR product_code = $2) ORDER BY exchange_code, code";
        const drogon::orm::Result instrumentsResult = co_await m_database->execSqlCoro(instrumentsSql, exchangeCode, productCode);
        for (const drogon::orm::Row& row : instrumentsResult)
        {
            AsterInstrument item(row["exchange_code"].as<std::string>(), row["product_code"].as<std::string>(), row["code"].as<std::string>());
            item.setNativeCode(row["native_code"].as<std::string>());
            item.setName(row["name"].as<std::string>());
            item.setType(row["type"].as<std::string>());
            item.setDeliveryYear(row["delivery_year"].isNull() ? -1 : row["delivery_year"].as<int>());
            item.setDeliveryMonth(row["delivery_month"].isNull() ? -1 : row["delivery_month"].as<int>());
            item.setMultiplier(row["multiplier"].isNull() ? -1 : row["multiplier"].as<int>());
            item.setPriceTick(row["price_tick"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["price_tick"].as<double>());
            item.setMinMarketVolume(row["min_market_volume"].isNull() ? -1 : row["min_market_volume"].as<int>());
            item.setMaxMarketVolume(row["max_market_volume"].isNull() ? -1 : row["max_market_volume"].as<int>());
            item.setMinLimitVolume(row["min_limit_volume"].isNull() ? -1 : row["min_limit_volume"].as<int>());
            item.setMaxLimitVolume(row["max_limit_volume"].isNull() ? -1 : row["max_limit_volume"].as<int>());
            item.setCreatedOn(row["created_on"].isNull() ? AsterDate() : AsterDate::fromString(row["created_on"].as<std::string>()));
            item.setListedOn(row["listed_on"].isNull() ? AsterDate() : AsterDate::fromString(row["listed_on"].as<std::string>()));
            item.setExpiresOn(row["expires_on"].isNull() ? AsterDate() : AsterDate::fromString(row["expires_on"].as<std::string>()));
            item.setDeliveryStart(row["delivery_start"].isNull() ? AsterDate() : AsterDate::fromString(row["delivery_start"].as<std::string>()));
            item.setDeliveryEnd(row["delivery_end"].isNull() ? AsterDate() : AsterDate::fromString(row["delivery_end"].as<std::string>()));
            item.setPhase(row["phase"].as<std::string>());
            item.setTrading(row["is_trading"].as<bool>());
            item.setPositionType(row["position_type"].as<std::string>());
            item.setPositionDateType(row["position_date_type"].as<std::string>());
            item.setLongMarginRatio(row["long_margin_ratio"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["long_margin_ratio"].as<double>());
            item.setShortMarginRatio(row["short_margin_ratio"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["short_margin_ratio"].as<double>());
            item.setMaxMarginSide(row["max_margin_side"].as<std::string>());
            item.setUnderlyingCode(row["underlying_code"].as<std::string>());
            item.setStrikePrice(row["strike_price"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["strike_price"].as<double>());
            item.setOptionType(row["option_type"].as<std::string>());
            item.setUnderlyingMultiplier(row["underlying_multiplier"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["underlying_multiplier"].as<double>());
            item.setCombinationType(row["combination_type"].as<std::string>());
            instruments.push_back(item);
        }
    }
    catch (const std::exception&)
    {
        failure = std::current_exception();
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (failure)
        {
            error("数据库操作失败：queryInstruments");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    if (failure)
    {
        std::rethrow_exception(failure);
    }
    co_return instruments;
}

drogon::Task<bool> AsterDataEngine::saveTradingDays(std::vector<AsterTradingDay> days)
{
    bool success;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        co_return false;
    }
    ++m_pendingOperations;
    try
    {
        const std::chrono::time_zone* utc = std::chrono::locate_zone("UTC");
        Json::Value rows(Json::arrayValue);
        for (const AsterTradingDay& item : days)
        {
            Json::Value row(Json::objectValue);
            row["exchange_code"] = item.exchangeCode();
            row["product_code"] = item.productCode();
            row["calendar_date"] = item.calendarDate().toString();
            row["is_trading_day"] = item.isTradingDay();
            row["night_auction_start"] = item.nightAuctionStart().isValid() ? Json::Value(item.nightAuctionStart().toString(*utc) + "+00") : Json::Value();
            row["night_auction_match"] = item.nightAuctionMatch().isValid() ? Json::Value(item.nightAuctionMatch().toString(*utc) + "+00") : Json::Value();
            row["night_open"] = item.nightOpen().isValid() ? Json::Value(item.nightOpen().toString(*utc) + "+00") : Json::Value();
            row["night_close"] = item.nightClose().isValid() ? Json::Value(item.nightClose().toString(*utc) + "+00") : Json::Value();
            row["day_auction_start"] = item.dayAuctionStart().isValid() ? Json::Value(item.dayAuctionStart().toString(*utc) + "+00") : Json::Value();
            row["day_auction_match"] = item.dayAuctionMatch().isValid() ? Json::Value(item.dayAuctionMatch().toString(*utc) + "+00") : Json::Value();
            row["morning_open"] = item.morningOpen().isValid() ? Json::Value(item.morningOpen().toString(*utc) + "+00") : Json::Value();
            row["morning_break_start"] = item.morningBreakStart().isValid() ? Json::Value(item.morningBreakStart().toString(*utc) + "+00") : Json::Value();
            row["morning_break_end"] = item.morningBreakEnd().isValid() ? Json::Value(item.morningBreakEnd().toString(*utc) + "+00") : Json::Value();
            row["lunch_start"] = item.lunchStart().isValid() ? Json::Value(item.lunchStart().toString(*utc) + "+00") : Json::Value();
            row["afternoon_open"] = item.afternoonOpen().isValid() ? Json::Value(item.afternoonOpen().toString(*utc) + "+00") : Json::Value();
            row["day_close"] = item.dayClose().isValid() ? Json::Value(item.dayClose().toString(*utc) + "+00") : Json::Value();
            rows.append(row);
        }
        const std::string sql =
            "INSERT INTO calendars (\"exchange_code\", \"product_code\", \"calendar_date\", \"is_trading_day\", \"night_auction_start\", "
            "\"night_auction_match\", \"night_open\", \"night_close\", \"day_auction_start\", \"day_auction_match\", \"morning_open\", "
            "\"morning_break_start\", \"morning_break_end\", \"lunch_start\", \"afternoon_open\", \"day_close\") SELECT x.\"exchange_code\", "
            "x.\"product_code\", NULLIF(x.\"calendar_date\", '')::date, x.\"is_trading_day\", NULLIF(x.\"night_auction_start\", "
            "'')::timestamptz, NULLIF(x.\"night_auction_match\", '')::timestamptz, NULLIF(x.\"night_open\", '')::timestamptz, "
            "NULLIF(x.\"night_close\", '')::timestamptz, NULLIF(x.\"day_auction_start\", '')::timestamptz, "
            "NULLIF(x.\"day_auction_match\", '')::timestamptz, NULLIF(x.\"morning_open\", '')::timestamptz, "
            "NULLIF(x.\"morning_break_start\", '')::timestamptz, NULLIF(x.\"morning_break_end\", '')::timestamptz, "
            "NULLIF(x.\"lunch_start\", '')::timestamptz, NULLIF(x.\"afternoon_open\", '')::timestamptz, NULLIF(x.\"day_close\", "
            "'')::timestamptz FROM jsonb_to_recordset($1::jsonb) AS x(\"exchange_code\" text, \"product_code\" text, \"calendar_date\" "
            "text, \"is_trading_day\" boolean, \"night_auction_start\" text, \"night_auction_match\" text, \"night_open\" text, "
            "\"night_close\" text, \"day_auction_start\" text, \"day_auction_match\" text, \"morning_open\" text, \"morning_break_start\" "
            "text, \"morning_break_end\" text, \"lunch_start\" text, \"afternoon_open\" text, \"day_close\" text) ON CONFLICT "
            "(\"exchange_code\", \"product_code\", \"calendar_date\") DO UPDATE SET \"is_trading_day\" = EXCLUDED.\"is_trading_day\", "
            "\"night_auction_start\" = EXCLUDED.\"night_auction_start\", \"night_auction_match\" = EXCLUDED.\"night_auction_match\", "
            "\"night_open\" = EXCLUDED.\"night_open\", \"night_close\" = EXCLUDED.\"night_close\", \"day_auction_start\" = "
            "EXCLUDED.\"day_auction_start\", \"day_auction_match\" = EXCLUDED.\"day_auction_match\", \"morning_open\" = "
            "EXCLUDED.\"morning_open\", \"morning_break_start\" = EXCLUDED.\"morning_break_start\", \"morning_break_end\" = "
            "EXCLUDED.\"morning_break_end\", \"lunch_start\" = EXCLUDED.\"lunch_start\", \"afternoon_open\" = EXCLUDED.\"afternoon_open\", "
            "\"day_close\" = EXCLUDED.\"day_close\"";
        co_await m_database->execSqlCoro(sql, Json::writeString(Json::StreamWriterBuilder(), rows));
        success = true;
    }
    catch (const std::exception&)
    {
        success = false;
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (!success)
        {
            error("数据库操作失败：saveTradingDays");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    co_return success;
}

drogon::Task<std::vector<AsterTradingDay>> AsterDataEngine::queryTradingDays(AsterTradingDayQuery query)
{
    std::vector<AsterTradingDay> days;
    std::exception_ptr failure;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        throw std::logic_error("数据引擎不可用");
    }
    ++m_pendingOperations;
    try
    {
        const std::string daysSql =
            "SELECT \"exchange_code\", \"product_code\", to_char(\"calendar_date\", 'YYYY-MM-DD') AS \"calendar_date\", \"is_trading_day\", "
            "(EXTRACT(EPOCH FROM \"night_auction_start\") * 1000000)::bigint AS \"night_auction_start\", (EXTRACT(EPOCH FROM "
            "\"night_auction_match\") * 1000000)::bigint AS \"night_auction_match\", (EXTRACT(EPOCH FROM \"night_open\") * "
            "1000000)::bigint AS \"night_open\", (EXTRACT(EPOCH FROM \"night_close\") * 1000000)::bigint AS \"night_close\", "
            "(EXTRACT(EPOCH FROM \"day_auction_start\") * 1000000)::bigint AS \"day_auction_start\", (EXTRACT(EPOCH FROM "
            "\"day_auction_match\") * 1000000)::bigint AS \"day_auction_match\", (EXTRACT(EPOCH FROM \"morning_open\") * "
            "1000000)::bigint AS \"morning_open\", (EXTRACT(EPOCH FROM \"morning_break_start\") * 1000000)::bigint AS "
            "\"morning_break_start\", (EXTRACT(EPOCH FROM \"morning_break_end\") * 1000000)::bigint AS \"morning_break_end\", "
            "(EXTRACT(EPOCH FROM \"lunch_start\") * 1000000)::bigint AS \"lunch_start\", (EXTRACT(EPOCH FROM \"afternoon_open\") * "
            "1000000)::bigint AS \"afternoon_open\", (EXTRACT(EPOCH FROM \"day_close\") * 1000000)::bigint AS \"day_close\" FROM "
            "calendars WHERE exchange_code = $1 AND product_code = $2 AND (NULLIF($3, '')::date IS NULL OR calendar_date >= "
            "NULLIF($3, '')::date) AND (NULLIF($4, '')::date IS NULL OR calendar_date <= NULLIF($4, '')::date) ORDER BY "
            "exchange_code, product_code, calendar_date";
        const drogon::orm::Result daysResult = co_await m_database->execSqlCoro(daysSql, query.exchangeCode(), query.productCode(), query.firstDay().toString(), query.lastDay().toString());
        for (const drogon::orm::Row& row : daysResult)
        {
            AsterTradingDay item(row["exchange_code"].as<std::string>(), row["product_code"].as<std::string>(), AsterDate::fromString(row["calendar_date"].as<std::string>()), row["is_trading_day"].as<bool>());
            item.setNightAuctionStart(row["night_auction_start"].isNull() ? AsterDateTime() : AsterDateTime::fromMicrosecondsSinceEpoch(row["night_auction_start"].as<std::int64_t>()));
            item.setNightAuctionMatch(row["night_auction_match"].isNull() ? AsterDateTime() : AsterDateTime::fromMicrosecondsSinceEpoch(row["night_auction_match"].as<std::int64_t>()));
            item.setNightOpen(row["night_open"].isNull() ? AsterDateTime() : AsterDateTime::fromMicrosecondsSinceEpoch(row["night_open"].as<std::int64_t>()));
            item.setNightClose(row["night_close"].isNull() ? AsterDateTime() : AsterDateTime::fromMicrosecondsSinceEpoch(row["night_close"].as<std::int64_t>()));
            item.setDayAuctionStart(row["day_auction_start"].isNull() ? AsterDateTime() : AsterDateTime::fromMicrosecondsSinceEpoch(row["day_auction_start"].as<std::int64_t>()));
            item.setDayAuctionMatch(row["day_auction_match"].isNull() ? AsterDateTime() : AsterDateTime::fromMicrosecondsSinceEpoch(row["day_auction_match"].as<std::int64_t>()));
            item.setMorningOpen(row["morning_open"].isNull() ? AsterDateTime() : AsterDateTime::fromMicrosecondsSinceEpoch(row["morning_open"].as<std::int64_t>()));
            item.setMorningBreakStart(row["morning_break_start"].isNull() ? AsterDateTime() : AsterDateTime::fromMicrosecondsSinceEpoch(row["morning_break_start"].as<std::int64_t>()));
            item.setMorningBreakEnd(row["morning_break_end"].isNull() ? AsterDateTime() : AsterDateTime::fromMicrosecondsSinceEpoch(row["morning_break_end"].as<std::int64_t>()));
            item.setLunchStart(row["lunch_start"].isNull() ? AsterDateTime() : AsterDateTime::fromMicrosecondsSinceEpoch(row["lunch_start"].as<std::int64_t>()));
            item.setAfternoonOpen(row["afternoon_open"].isNull() ? AsterDateTime() : AsterDateTime::fromMicrosecondsSinceEpoch(row["afternoon_open"].as<std::int64_t>()));
            item.setDayClose(row["day_close"].isNull() ? AsterDateTime() : AsterDateTime::fromMicrosecondsSinceEpoch(row["day_close"].as<std::int64_t>()));
            days.push_back(item);
        }
    }
    catch (const std::exception&)
    {
        failure = std::current_exception();
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (failure)
        {
            error("数据库操作失败：queryTradingDays");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    if (failure)
    {
        std::rethrow_exception(failure);
    }
    co_return days;
}

drogon::Task<bool> AsterDataEngine::createInterval(AsterInterval interval)
{
    bool success;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        co_return false;
    }
    ++m_pendingOperations;
    try
    {
        const std::array<std::string, 8> units{"second", "minute", "hour", "day", "week", "month", "quarter", "year"};
        Json::Value rows(Json::arrayValue);
        Json::Value row(Json::objectValue);
        row["code"] = interval.code();
        row["name"] = interval.name();
        row["unit"] = units.at(static_cast<std::size_t>(interval.unit()));
        row["multiplier"] = interval.multiplier();
        rows.append(row);
        const std::string sql =
            "INSERT INTO periods (\"code\", \"name\", \"unit\", \"multiplier\") SELECT x.\"code\", x.\"name\", x.\"unit\", x.\"multiplier\" FROM "
            "jsonb_to_recordset($1::jsonb) AS x(\"code\" text, \"name\" text, \"unit\" text, \"multiplier\" integer)";
        co_await m_database->execSqlCoro(sql, Json::writeString(Json::StreamWriterBuilder(), rows));
        success = true;
    }
    catch (const std::exception&)
    {
        success = false;
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (!success)
        {
            error("数据库操作失败：createInterval");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    co_return success;
}

drogon::Task<bool> AsterDataEngine::updateIntervalName(AsterInterval interval)
{
    bool success;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        co_return false;
    }
    ++m_pendingOperations;
    try
    {
        Json::Value rows(Json::arrayValue);
        Json::Value row(Json::objectValue);
        row["code"] = interval.code();
        row["name"] = interval.name();
        rows.append(row);
        const std::string sql =
            "UPDATE periods AS target SET \"name\" = x.\"name\" FROM jsonb_to_recordset($1::jsonb) AS x(\"code\" text, \"name\" text) "
            "WHERE target.\"code\" = x.\"code\"";
        co_await m_database->execSqlCoro(sql, Json::writeString(Json::StreamWriterBuilder(), rows));
        success = true;
    }
    catch (const std::exception&)
    {
        success = false;
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (!success)
        {
            error("数据库操作失败：updateIntervalName");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    co_return success;
}

drogon::Task<std::vector<AsterInterval>> AsterDataEngine::queryIntervals()
{
    std::vector<AsterInterval> intervals;
    std::exception_ptr failure;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        throw std::logic_error("数据引擎不可用");
    }
    ++m_pendingOperations;
    try
    {
        const std::string intervalsSql =
            "SELECT \"code\", \"name\", \"unit\", \"multiplier\", "
            "array_position(ARRAY['second','minute','hour','day','week','month','quarter','year'], unit) - 1 AS unit_index FROM "
            "periods ORDER BY code";
        const drogon::orm::Result intervalsResult = co_await m_database->execSqlCoro(intervalsSql);
        for (const drogon::orm::Row& row : intervalsResult)
        {
            AsterInterval item(row["code"].as<std::string>(), row["name"].as<std::string>(), static_cast<AsterInterval::Unit>(row["unit_index"].as<int>()), row["multiplier"].as<int>());
            intervals.push_back(item);
        }
    }
    catch (const std::exception&)
    {
        failure = std::current_exception();
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (failure)
        {
            error("数据库操作失败：queryIntervals");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    if (failure)
    {
        std::rethrow_exception(failure);
    }
    co_return intervals;
}

drogon::Task<bool> AsterDataEngine::saveTicks(std::vector<AsterTick> ticks)
{
    bool success;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        co_return false;
    }
    ++m_pendingOperations;
    try
    {
        const std::chrono::time_zone* utc = std::chrono::locate_zone("UTC");
        Json::Value rows(Json::arrayValue);
        for (const AsterTick& item : ticks)
        {
            Json::Value row(Json::objectValue);
            row["exchange_code"] = item.exchangeCode();
            row["instrument_code"] = item.instrumentCode();
            row["trading_day"] = item.tradingDay().toString();
            row["action_day"] = item.actionDay().toString();
            row["time"] = item.time().toString(*utc) + "+00";
            row["received_at"] = item.receivedAt().toString(*utc) + "+00";
            row["last_price"] = std::isnan(item.lastPrice()) ? Json::Value() : Json::Value(item.lastPrice());
            row["pre_settlement_price"] = std::isnan(item.preSettlementPrice()) ? Json::Value() : Json::Value(item.preSettlementPrice());
            row["pre_close_price"] = std::isnan(item.preClosePrice()) ? Json::Value() : Json::Value(item.preClosePrice());
            row["pre_open_interest"] = std::isnan(item.preOpenInterest()) ? Json::Value() : Json::Value(item.preOpenInterest());
            row["open_price"] = std::isnan(item.openPrice()) ? Json::Value() : Json::Value(item.openPrice());
            row["highest_price"] = std::isnan(item.highestPrice()) ? Json::Value() : Json::Value(item.highestPrice());
            row["lowest_price"] = std::isnan(item.lowestPrice()) ? Json::Value() : Json::Value(item.lowestPrice());
            row["volume"] = item.volume();
            row["turnover"] = std::isnan(item.turnover()) ? Json::Value() : Json::Value(item.turnover());
            row["open_interest"] = std::isnan(item.openInterest()) ? Json::Value() : Json::Value(item.openInterest());
            row["close_price"] = std::isnan(item.closePrice()) ? Json::Value() : Json::Value(item.closePrice());
            row["settlement_price"] = std::isnan(item.settlementPrice()) ? Json::Value() : Json::Value(item.settlementPrice());
            row["upper_limit_price"] = std::isnan(item.upperLimitPrice()) ? Json::Value() : Json::Value(item.upperLimitPrice());
            row["lower_limit_price"] = std::isnan(item.lowerLimitPrice()) ? Json::Value() : Json::Value(item.lowerLimitPrice());
            row["pre_delta"] = std::isnan(item.preDelta()) ? Json::Value() : Json::Value(item.preDelta());
            row["delta"] = std::isnan(item.delta()) ? Json::Value() : Json::Value(item.delta());
            row["average_price"] = std::isnan(item.averagePrice()) ? Json::Value() : Json::Value(item.averagePrice());
            row["banding_upper_price"] = std::isnan(item.bandingUpperPrice()) ? Json::Value() : Json::Value(item.bandingUpperPrice());
            row["banding_lower_price"] = std::isnan(item.bandingLowerPrice()) ? Json::Value() : Json::Value(item.bandingLowerPrice());
            row["bid_price1"] = std::isnan(item.orderBook().bid1().price()) ? Json::Value() : Json::Value(item.orderBook().bid1().price());
            row["bid_volume1"] = item.orderBook().bid1().volume();
            row["ask_price1"] = std::isnan(item.orderBook().ask1().price()) ? Json::Value() : Json::Value(item.orderBook().ask1().price());
            row["ask_volume1"] = item.orderBook().ask1().volume();
            row["bid_price2"] = std::isnan(item.orderBook().bid2().price()) ? Json::Value() : Json::Value(item.orderBook().bid2().price());
            row["bid_volume2"] = item.orderBook().bid2().volume();
            row["ask_price2"] = std::isnan(item.orderBook().ask2().price()) ? Json::Value() : Json::Value(item.orderBook().ask2().price());
            row["ask_volume2"] = item.orderBook().ask2().volume();
            row["bid_price3"] = std::isnan(item.orderBook().bid3().price()) ? Json::Value() : Json::Value(item.orderBook().bid3().price());
            row["bid_volume3"] = item.orderBook().bid3().volume();
            row["ask_price3"] = std::isnan(item.orderBook().ask3().price()) ? Json::Value() : Json::Value(item.orderBook().ask3().price());
            row["ask_volume3"] = item.orderBook().ask3().volume();
            row["bid_price4"] = std::isnan(item.orderBook().bid4().price()) ? Json::Value() : Json::Value(item.orderBook().bid4().price());
            row["bid_volume4"] = item.orderBook().bid4().volume();
            row["ask_price4"] = std::isnan(item.orderBook().ask4().price()) ? Json::Value() : Json::Value(item.orderBook().ask4().price());
            row["ask_volume4"] = item.orderBook().ask4().volume();
            row["bid_price5"] = std::isnan(item.orderBook().bid5().price()) ? Json::Value() : Json::Value(item.orderBook().bid5().price());
            row["bid_volume5"] = item.orderBook().bid5().volume();
            row["ask_price5"] = std::isnan(item.orderBook().ask5().price()) ? Json::Value() : Json::Value(item.orderBook().ask5().price());
            row["ask_volume5"] = item.orderBook().ask5().volume();
            rows.append(row);
        }
        const std::string sql =
            "INSERT INTO ticks (\"exchange_code\", \"instrument_code\", \"trading_day\", \"action_day\", \"time\", \"received_at\", "
            "\"last_price\", \"pre_settlement_price\", \"pre_close_price\", \"pre_open_interest\", \"open_price\", \"highest_price\", "
            "\"lowest_price\", \"volume\", \"turnover\", \"open_interest\", \"close_price\", \"settlement_price\", \"upper_limit_price\", "
            "\"lower_limit_price\", \"pre_delta\", \"delta\", \"average_price\", \"banding_upper_price\", \"banding_lower_price\", "
            "\"bid_price1\", \"bid_volume1\", \"ask_price1\", \"ask_volume1\", \"bid_price2\", \"bid_volume2\", \"ask_price2\", \"ask_volume2\", "
            "\"bid_price3\", \"bid_volume3\", \"ask_price3\", \"ask_volume3\", \"bid_price4\", \"bid_volume4\", \"ask_price4\", \"ask_volume4\", "
            "\"bid_price5\", \"bid_volume5\", \"ask_price5\", \"ask_volume5\") SELECT x.\"exchange_code\", x.\"instrument_code\", "
            "NULLIF(x.\"trading_day\", '')::date, NULLIF(x.\"action_day\", '')::date, NULLIF(x.\"time\", '')::timestamptz(3), "
            "NULLIF(x.\"received_at\", '')::timestamptz(6), x.\"last_price\", x.\"pre_settlement_price\", x.\"pre_close_price\", "
            "x.\"pre_open_interest\", x.\"open_price\", x.\"highest_price\", x.\"lowest_price\", NULLIF(x.\"volume\", -1), x.\"turnover\", "
            "x.\"open_interest\", x.\"close_price\", x.\"settlement_price\", x.\"upper_limit_price\", x.\"lower_limit_price\", "
            "x.\"pre_delta\", x.\"delta\", x.\"average_price\", x.\"banding_upper_price\", x.\"banding_lower_price\", x.\"bid_price1\", "
            "NULLIF(x.\"bid_volume1\", -1), x.\"ask_price1\", NULLIF(x.\"ask_volume1\", -1), x.\"bid_price2\", NULLIF(x.\"bid_volume2\", "
            "-1), x.\"ask_price2\", NULLIF(x.\"ask_volume2\", -1), x.\"bid_price3\", NULLIF(x.\"bid_volume3\", -1), x.\"ask_price3\", "
            "NULLIF(x.\"ask_volume3\", -1), x.\"bid_price4\", NULLIF(x.\"bid_volume4\", -1), x.\"ask_price4\", NULLIF(x.\"ask_volume4\", "
            "-1), x.\"bid_price5\", NULLIF(x.\"bid_volume5\", -1), x.\"ask_price5\", NULLIF(x.\"ask_volume5\", -1) FROM "
            "jsonb_to_recordset($1::jsonb) AS x(\"exchange_code\" text, \"instrument_code\" text, \"trading_day\" text, \"action_day\" "
            "text, \"time\" text, \"received_at\" text, \"last_price\" numeric, \"pre_settlement_price\" numeric, \"pre_close_price\" "
            "numeric, \"pre_open_interest\" numeric, \"open_price\" numeric, \"highest_price\" numeric, \"lowest_price\" numeric, "
            "\"volume\" integer, \"turnover\" numeric, \"open_interest\" numeric, \"close_price\" numeric, \"settlement_price\" numeric, "
            "\"upper_limit_price\" numeric, \"lower_limit_price\" numeric, \"pre_delta\" numeric, \"delta\" numeric, \"average_price\" "
            "numeric, \"banding_upper_price\" numeric, \"banding_lower_price\" numeric, \"bid_price1\" numeric, \"bid_volume1\" integer, "
            "\"ask_price1\" numeric, \"ask_volume1\" integer, \"bid_price2\" numeric, \"bid_volume2\" integer, \"ask_price2\" numeric, "
            "\"ask_volume2\" integer, \"bid_price3\" numeric, \"bid_volume3\" integer, \"ask_price3\" numeric, \"ask_volume3\" integer, "
            "\"bid_price4\" numeric, \"bid_volume4\" integer, \"ask_price4\" numeric, \"ask_volume4\" integer, \"bid_price5\" numeric, "
            "\"bid_volume5\" integer, \"ask_price5\" numeric, \"ask_volume5\" integer)";
        co_await m_database->execSqlCoro(sql, Json::writeString(Json::StreamWriterBuilder(), rows));
        success = true;
    }
    catch (const std::exception&)
    {
        success = false;
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (!success)
        {
            error("数据库操作失败：saveTicks");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    co_return success;
}

drogon::Task<std::vector<AsterTick>> AsterDataEngine::queryTicks(AsterTickQuery query)
{
    std::vector<AsterTick> ticks;
    std::exception_ptr failure;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        throw std::logic_error("数据引擎不可用");
    }
    ++m_pendingOperations;
    try
    {
        const std::chrono::time_zone* utc = std::chrono::locate_zone("UTC");
        const std::string begin = query.beginTime().isValid() ? query.beginTime().toString(*utc) + "+00" : std::string();
        const std::string end = query.endTime().isValid() ? query.endTime().toString(*utc) + "+00" : std::string();
        const std::string sql =
            "SELECT \"id\", \"exchange_code\", \"instrument_code\", to_char(\"trading_day\", 'YYYY-MM-DD') AS \"trading_day\", "
            "to_char(\"action_day\", 'YYYY-MM-DD') AS \"action_day\", (EXTRACT(EPOCH FROM \"time\") * 1000000)::bigint AS \"time\", "
            "(EXTRACT(EPOCH FROM \"received_at\") * 1000000)::bigint AS \"received_at\", \"last_price\", \"pre_settlement_price\", "
            "\"pre_close_price\", \"pre_open_interest\", \"open_price\", \"highest_price\", \"lowest_price\", \"volume\", \"turnover\", "
            "\"open_interest\", \"close_price\", \"settlement_price\", \"upper_limit_price\", \"lower_limit_price\", \"pre_delta\", \"delta\", "
            "\"average_price\", \"banding_upper_price\", \"banding_lower_price\", \"bid_price1\", \"bid_volume1\", \"ask_price1\", "
            "\"ask_volume1\", \"bid_price2\", \"bid_volume2\", \"ask_price2\", \"ask_volume2\", \"bid_price3\", \"bid_volume3\", \"ask_price3\", "
            "\"ask_volume3\", \"bid_price4\", \"bid_volume4\", \"ask_price4\", \"ask_volume4\", \"bid_price5\", \"bid_volume5\", \"ask_price5\", "
            "\"ask_volume5\" FROM ticks WHERE exchange_code = $1 AND instrument_code = $2 AND (NULLIF($3, '')::timestamptz IS NULL "
            "OR \"time\" >= NULLIF($3, '')::timestamptz) AND (NULLIF($4, '')::timestamptz IS NULL OR \"time\" < NULLIF($4, "
            "'')::timestamptz) ORDER BY \"time\", id LIMIT $5 OFFSET $6";
        const drogon::orm::Result result = co_await m_database->execSqlCoro(sql, query.exchangeCode(), query.instrumentCode(), begin, end, static_cast<std::int64_t>(query.limit()), static_cast<std::int64_t>(query.offset()));
        for (const drogon::orm::Row& row : result)
        {
            AsterTick item(row["exchange_code"].as<std::string>(), row["instrument_code"].as<std::string>());
            item.setTradingDay(AsterDate::fromString(row["trading_day"].as<std::string>()));
            item.setActionDay(row["action_day"].isNull() ? AsterDate() : AsterDate::fromString(row["action_day"].as<std::string>()));
            item.setTime(AsterDateTime::fromMicrosecondsSinceEpoch(row["time"].as<std::int64_t>()));
            item.setReceivedAt(AsterDateTime::fromMicrosecondsSinceEpoch(row["received_at"].as<std::int64_t>()));
            item.setLastPrice(row["last_price"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["last_price"].as<double>());
            item.setPreSettlementPrice(row["pre_settlement_price"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["pre_settlement_price"].as<double>());
            item.setPreClosePrice(row["pre_close_price"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["pre_close_price"].as<double>());
            item.setPreOpenInterest(row["pre_open_interest"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["pre_open_interest"].as<double>());
            item.setOpenPrice(row["open_price"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["open_price"].as<double>());
            item.setHighestPrice(row["highest_price"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["highest_price"].as<double>());
            item.setLowestPrice(row["lowest_price"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["lowest_price"].as<double>());
            item.setVolume(row["volume"].isNull() ? -1 : row["volume"].as<int>());
            item.setTurnover(row["turnover"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["turnover"].as<double>());
            item.setOpenInterest(row["open_interest"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["open_interest"].as<double>());
            item.setClosePrice(row["close_price"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["close_price"].as<double>());
            item.setSettlementPrice(row["settlement_price"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["settlement_price"].as<double>());
            item.setUpperLimitPrice(row["upper_limit_price"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["upper_limit_price"].as<double>());
            item.setLowerLimitPrice(row["lower_limit_price"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["lower_limit_price"].as<double>());
            item.setPreDelta(row["pre_delta"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["pre_delta"].as<double>());
            item.setDelta(row["delta"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["delta"].as<double>());
            item.setAveragePrice(row["average_price"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["average_price"].as<double>());
            item.setBandingUpperPrice(row["banding_upper_price"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["banding_upper_price"].as<double>());
            item.setBandingLowerPrice(row["banding_lower_price"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["banding_lower_price"].as<double>());
            AsterOrderBook orderBook;
            orderBook.setBid(1, AsterPriceLevel(row["bid_price1"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["bid_price1"].as<double>(), row["bid_volume1"].isNull() ? -1 : row["bid_volume1"].as<int>()));
            orderBook.setAsk(1, AsterPriceLevel(row["ask_price1"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["ask_price1"].as<double>(), row["ask_volume1"].isNull() ? -1 : row["ask_volume1"].as<int>()));
            orderBook.setBid(2, AsterPriceLevel(row["bid_price2"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["bid_price2"].as<double>(), row["bid_volume2"].isNull() ? -1 : row["bid_volume2"].as<int>()));
            orderBook.setAsk(2, AsterPriceLevel(row["ask_price2"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["ask_price2"].as<double>(), row["ask_volume2"].isNull() ? -1 : row["ask_volume2"].as<int>()));
            orderBook.setBid(3, AsterPriceLevel(row["bid_price3"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["bid_price3"].as<double>(), row["bid_volume3"].isNull() ? -1 : row["bid_volume3"].as<int>()));
            orderBook.setAsk(3, AsterPriceLevel(row["ask_price3"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["ask_price3"].as<double>(), row["ask_volume3"].isNull() ? -1 : row["ask_volume3"].as<int>()));
            orderBook.setBid(4, AsterPriceLevel(row["bid_price4"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["bid_price4"].as<double>(), row["bid_volume4"].isNull() ? -1 : row["bid_volume4"].as<int>()));
            orderBook.setAsk(4, AsterPriceLevel(row["ask_price4"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["ask_price4"].as<double>(), row["ask_volume4"].isNull() ? -1 : row["ask_volume4"].as<int>()));
            orderBook.setBid(5, AsterPriceLevel(row["bid_price5"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["bid_price5"].as<double>(), row["bid_volume5"].isNull() ? -1 : row["bid_volume5"].as<int>()));
            orderBook.setAsk(5, AsterPriceLevel(row["ask_price5"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["ask_price5"].as<double>(), row["ask_volume5"].isNull() ? -1 : row["ask_volume5"].as<int>()));
            item.setOrderBook(orderBook);
            ticks.push_back(item);
        }
    }
    catch (const std::exception&)
    {
        failure = std::current_exception();
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (failure)
        {
            error("数据库操作失败：queryTicks");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    if (failure)
    {
        std::rethrow_exception(failure);
    }
    co_return ticks;
}

drogon::Task<bool> AsterDataEngine::saveBars(std::vector<AsterBar> bars)
{
    bool success;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        co_return false;
    }
    ++m_pendingOperations;
    try
    {
        const std::chrono::time_zone* utc = std::chrono::locate_zone("UTC");
        Json::Value rows(Json::arrayValue);
        for (const AsterBar& item : bars)
        {
            Json::Value row(Json::objectValue);
            row["exchange_code"] = item.exchangeCode();
            row["instrument_code"] = item.instrumentCode();
            row["period_code"] = item.interval().code();
            row["begin_time"] = item.beginTime().toString(*utc) + "+00";
            row["end_time"] = item.endTime().toString(*utc) + "+00";
            row["trading_day"] = item.tradingDay().toString();
            row["open"] = item.open();
            row["high"] = item.high();
            row["low"] = item.low();
            row["close"] = item.close();
            row["volume"] = Json::Int64(item.volume());
            row["turnover"] = std::isnan(item.turnover()) ? Json::Value() : Json::Value(item.turnover());
            row["open_interest"] = std::isnan(item.openInterest()) ? Json::Value() : Json::Value(item.openInterest());
            row["is_closed"] = item.isClosed();
            rows.append(row);
        }
        const std::string sql =
            "INSERT INTO bars (\"exchange_code\", \"instrument_code\", \"period_code\", \"begin_time\", \"end_time\", \"trading_day\", "
            "\"open\", \"high\", \"low\", \"close\", \"volume\", \"turnover\", \"open_interest\", \"is_closed\") SELECT x.\"exchange_code\", "
            "x.\"instrument_code\", x.\"period_code\", NULLIF(x.\"begin_time\", '')::timestamptz(3), NULLIF(x.\"end_time\", "
            "'')::timestamptz(3), NULLIF(x.\"trading_day\", '')::date, x.\"open\", x.\"high\", x.\"low\", x.\"close\", NULLIF(x.\"volume\", "
            "-1), x.\"turnover\", x.\"open_interest\", x.\"is_closed\" FROM jsonb_to_recordset($1::jsonb) AS x(\"exchange_code\" text, "
            "\"instrument_code\" text, \"period_code\" text, \"begin_time\" text, \"end_time\" text, \"trading_day\" text, \"open\" numeric, "
            "\"high\" numeric, \"low\" numeric, \"close\" numeric, \"volume\" bigint, \"turnover\" numeric, \"open_interest\" numeric, "
            "\"is_closed\" boolean) ON CONFLICT (\"exchange_code\", \"instrument_code\", \"period_code\", \"begin_time\") DO UPDATE SET "
            "\"end_time\" = EXCLUDED.\"end_time\", \"trading_day\" = EXCLUDED.\"trading_day\", \"open\" = EXCLUDED.\"open\", \"high\" = "
            "EXCLUDED.\"high\", \"low\" = EXCLUDED.\"low\", \"close\" = EXCLUDED.\"close\", \"volume\" = EXCLUDED.\"volume\", \"turnover\" = "
            "EXCLUDED.\"turnover\", \"open_interest\" = EXCLUDED.\"open_interest\", \"is_closed\" = EXCLUDED.\"is_closed\" WHERE NOT "
            "bars.is_closed";
        co_await m_database->execSqlCoro(sql, Json::writeString(Json::StreamWriterBuilder(), rows));
        success = true;
    }
    catch (const std::exception&)
    {
        success = false;
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (!success)
        {
            error("数据库操作失败：saveBars");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    co_return success;
}

drogon::Task<std::vector<AsterBar>> AsterDataEngine::queryBars(AsterBarQuery query)
{
    std::vector<AsterBar> bars;
    std::exception_ptr failure;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        throw std::logic_error("数据引擎不可用");
    }
    ++m_pendingOperations;
    try
    {
        const std::chrono::time_zone* utc = std::chrono::locate_zone("UTC");
        const std::string begin = query.beginTime().isValid() ? query.beginTime().toString(*utc) + "+00" : std::string();
        const std::string end = query.endTime().isValid() ? query.endTime().toString(*utc) + "+00" : std::string();
        const std::string sql =
            "SELECT \"exchange_code\", \"instrument_code\", \"period_code\", (EXTRACT(EPOCH FROM \"begin_time\") * 1000000)::bigint AS "
            "\"begin_time\", (EXTRACT(EPOCH FROM \"end_time\") * 1000000)::bigint AS \"end_time\", to_char(\"trading_day\", 'YYYY-MM-DD') "
            "AS \"trading_day\", \"open\", \"high\", \"low\", \"close\", \"volume\", \"turnover\", \"open_interest\", \"is_closed\" FROM bars WHERE "
            "exchange_code = $1 AND instrument_code = $2 AND period_code = $3 AND (NULLIF($4, '')::timestamptz IS NULL OR "
            "\"begin_time\" >= NULLIF($4, '')::timestamptz) AND (NULLIF($5, '')::timestamptz IS NULL OR \"begin_time\" < NULLIF($5, "
            "'')::timestamptz) ORDER BY \"begin_time\" LIMIT $6 OFFSET $7";
        const drogon::orm::Result result = co_await m_database->execSqlCoro(sql, query.exchangeCode(), query.instrumentCode(), query.interval().code(), begin, end, static_cast<std::int64_t>(query.limit()), static_cast<std::int64_t>(query.offset()));
        for (const drogon::orm::Row& row : result)
        {
            AsterBar item(row["exchange_code"].as<std::string>(), row["instrument_code"].as<std::string>(), query.interval());
            item.setBeginTime(AsterDateTime::fromMicrosecondsSinceEpoch(row["begin_time"].as<std::int64_t>()));
            item.setEndTime(AsterDateTime::fromMicrosecondsSinceEpoch(row["end_time"].as<std::int64_t>()));
            item.setTradingDay(AsterDate::fromString(row["trading_day"].as<std::string>()));
            item.setOpen(row["open"].as<double>());
            item.setHigh(row["high"].as<double>());
            item.setLow(row["low"].as<double>());
            item.setClose(row["close"].as<double>());
            item.setVolume(row["volume"].isNull() ? -1 : row["volume"].as<std::int64_t>());
            item.setTurnover(row["turnover"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["turnover"].as<double>());
            item.setOpenInterest(row["open_interest"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["open_interest"].as<double>());
            item.setClosed(row["is_closed"].as<bool>());
            bars.push_back(item);
        }
    }
    catch (const std::exception&)
    {
        failure = std::current_exception();
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (failure)
        {
            error("数据库操作失败：queryBars");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    if (failure)
    {
        std::rethrow_exception(failure);
    }
    co_return bars;
}

drogon::Task<bool> AsterDataEngine::saveMainContractMappings(std::vector<AsterMainContractMapping> mappings)
{
    bool success;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        co_return false;
    }
    ++m_pendingOperations;
    try
    {
        Json::Value rows(Json::arrayValue);
        for (const AsterMainContractMapping& item : mappings)
        {
            Json::Value row(Json::objectValue);
            row["exchange_code"] = item.exchangeCode();
            row["product_code"] = item.productCode();
            row["trading_day"] = item.tradingDay().toString();
            row["from_code"] = item.fromCode();
            row["to_code"] = item.toCode();
            row["from_price"] = std::isnan(item.fromPrice()) ? Json::Value() : Json::Value(item.fromPrice());
            row["to_price"] = std::isnan(item.toPrice()) ? Json::Value() : Json::Value(item.toPrice());
            rows.append(row);
        }
        const std::string sql =
            "INSERT INTO main_contracts (\"exchange_code\", \"product_code\", \"trading_day\", \"from_code\", \"to_code\", \"from_price\", "
            "\"to_price\") SELECT x.\"exchange_code\", x.\"product_code\", NULLIF(x.\"trading_day\", '')::date, NULLIF(x.\"from_code\", "
            "''), x.\"to_code\", x.\"from_price\", x.\"to_price\" FROM jsonb_to_recordset($1::jsonb) AS x(\"exchange_code\" text, "
            "\"product_code\" text, \"trading_day\" text, \"from_code\" text, \"to_code\" text, \"from_price\" numeric, \"to_price\" numeric) "
            "ON CONFLICT (\"exchange_code\", \"product_code\", \"trading_day\") DO UPDATE SET \"from_code\" = EXCLUDED.\"from_code\", "
            "\"to_code\" = EXCLUDED.\"to_code\", \"from_price\" = EXCLUDED.\"from_price\", \"to_price\" = EXCLUDED.\"to_price\"";
        co_await m_database->execSqlCoro(sql, Json::writeString(Json::StreamWriterBuilder(), rows));
        success = true;
    }
    catch (const std::exception&)
    {
        success = false;
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (!success)
        {
            error("数据库操作失败：saveMainContractMappings");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    co_return success;
}

drogon::Task<std::vector<AsterMainContractMapping>> AsterDataEngine::queryMainContractMappings(AsterMainContractMappingQuery query)
{
    std::vector<AsterMainContractMapping> mappings;
    std::exception_ptr failure;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        throw std::logic_error("数据引擎不可用");
    }
    ++m_pendingOperations;
    try
    {
        const std::string sql =
            "SELECT \"exchange_code\", \"product_code\", to_char(\"trading_day\", 'YYYY-MM-DD') AS \"trading_day\", \"from_code\", "
            "\"to_code\", \"from_price\", \"to_price\" FROM main_contracts WHERE exchange_code = $1 AND product_code = $2 AND "
            "(NULLIF($3, '')::date IS NULL OR \"trading_day\" >= NULLIF($3, '')::date) AND (NULLIF($4, '')::date IS NULL OR "
            "\"trading_day\" <= NULLIF($4, '')::date) ORDER BY \"trading_day\"";
        const drogon::orm::Result result = co_await m_database->execSqlCoro(sql, query.exchangeCode(), query.productCode(), query.firstDay().toString(), query.lastDay().toString());
        for (const drogon::orm::Row& row : result)
        {
            AsterMainContractMapping item(row["exchange_code"].as<std::string>(), row["product_code"].as<std::string>());
            item.setTradingDay(AsterDate::fromString(row["trading_day"].as<std::string>()));
            item.setFromCode(row["from_code"].as<std::string>());
            item.setToCode(row["to_code"].as<std::string>());
            item.setFromPrice(row["from_price"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["from_price"].as<double>());
            item.setToPrice(row["to_price"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["to_price"].as<double>());
            mappings.push_back(item);
        }
    }
    catch (const std::exception&)
    {
        failure = std::current_exception();
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (failure)
        {
            error("数据库操作失败：queryMainContractMappings");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    if (failure)
    {
        std::rethrow_exception(failure);
    }
    co_return mappings;
}

drogon::Task<bool> AsterDataEngine::saveOrders(std::vector<AsterOrder> orders)
{
    bool success;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        co_return false;
    }
    ++m_pendingOperations;
    try
    {
        const std::chrono::time_zone* utc = std::chrono::locate_zone("UTC");
        Json::Value rows(Json::arrayValue);
        for (const AsterOrder& item : orders)
        {
            Json::Value row(Json::objectValue);
            row["id"] = Json::Int64(item.id());
            row["account_id"] = Json::Int64(item.accountId());
            row["exchange_code"] = item.exchangeCode();
            row["instrument_code"] = item.instrumentCode();
            row["trading_day"] = item.tradingDay().toString();
            row["front_id"] = item.frontId();
            row["session_id"] = item.sessionId();
            row["order_ref"] = item.orderRef();
            row["order_sys_id"] = item.orderSysId();
            row["order_local_id"] = item.orderLocalId();
            row["source"] = item.source();
            row["reference"] = item.reference();
            row["direction"] = item.direction();
            row["offset_flags"] = item.offsetFlags();
            row["hedge_flags"] = item.hedgeFlags();
            row["price_type"] = item.priceType();
            row["limit_price"] = std::isnan(item.limitPrice()) ? Json::Value() : Json::Value(item.limitPrice());
            row["volume"] = item.volume();
            row["time_condition"] = item.timeCondition();
            row["volume_condition"] = item.volumeCondition();
            row["min_volume"] = item.minVolume();
            row["force_close_reason"] = item.forceCloseReason();
            row["status"] = item.status();
            row["submit_status"] = item.submitStatus();
            row["status_msg"] = item.statusMsg();
            row["traded_volume"] = item.tradedVolume();
            row["remaining_volume"] = item.remainingVolume();
            row["insert_date"] = item.insertDate().toString();
            row["insert_time"] = item.insertTime().toString();
            row["update_time"] = item.updateTime().toString();
            row["cancel_time"] = item.cancelTime().toString();
            row["received_at"] = item.receivedAt().toString(*utc) + "+00";
            rows.append(row);
        }
        const std::string sql =
            "WITH incoming AS MATERIALIZED (SELECT x.\"id\" AS \"id\", x.\"account_id\" AS \"account_id\", x.\"exchange_code\" AS "
            "\"exchange_code\", x.\"instrument_code\" AS \"instrument_code\", NULLIF(x.\"trading_day\", '')::date AS \"trading_day\", "
            "NULLIF(x.\"front_id\", -1) AS \"front_id\", NULLIF(x.\"session_id\", -1) AS \"session_id\", NULLIF(x.\"order_ref\", '') AS "
            "\"order_ref\", NULLIF(x.\"order_sys_id\", '') AS \"order_sys_id\", NULLIF(x.\"order_local_id\", '') AS \"order_local_id\", "
            "NULLIF(x.\"source\", '') AS \"source\", NULLIF(x.\"reference\", '') AS \"reference\", x.\"direction\" AS \"direction\", "
            "x.\"offset_flags\" AS \"offset_flags\", x.\"hedge_flags\" AS \"hedge_flags\", x.\"price_type\" AS \"price_type\", "
            "x.\"limit_price\" AS \"limit_price\", x.\"volume\" AS \"volume\", x.\"time_condition\" AS \"time_condition\", "
            "x.\"volume_condition\" AS \"volume_condition\", NULLIF(x.\"min_volume\", -1) AS \"min_volume\", "
            "NULLIF(x.\"force_close_reason\", '') AS \"force_close_reason\", NULLIF(x.\"status\", '') AS \"status\", "
            "NULLIF(x.\"submit_status\", '') AS \"submit_status\", NULLIF(x.\"status_msg\", '') AS \"status_msg\", "
            "NULLIF(x.\"traded_volume\", -1) AS \"traded_volume\", NULLIF(x.\"remaining_volume\", -1) AS \"remaining_volume\", "
            "NULLIF(x.\"insert_date\", '')::date AS \"insert_date\", NULLIF(x.\"insert_time\", '')::time(0) AS \"insert_time\", "
            "NULLIF(x.\"update_time\", '')::time(0) AS \"update_time\", NULLIF(x.\"cancel_time\", '')::time(0) AS \"cancel_time\", "
            "NULLIF(x.\"received_at\", '')::timestamptz(6) AS \"received_at\" FROM jsonb_to_recordset($1::jsonb) AS x(\"id\" bigint, "
            "\"account_id\" bigint, \"exchange_code\" text, \"instrument_code\" text, \"trading_day\" text, \"front_id\" integer, "
            "\"session_id\" integer, \"order_ref\" text, \"order_sys_id\" text, \"order_local_id\" text, \"source\" text, \"reference\" text, "
            "\"direction\" text, \"offset_flags\" text, \"hedge_flags\" text, \"price_type\" text, \"limit_price\" numeric, \"volume\" "
            "integer, \"time_condition\" text, \"volume_condition\" text, \"min_volume\" integer, \"force_close_reason\" text, \"status\" "
            "text, \"submit_status\" text, \"status_msg\" text, \"traded_volume\" integer, \"remaining_volume\" integer, \"insert_date\" "
            "text, \"insert_time\" text, \"update_time\" text, \"cancel_time\" text, \"received_at\" text)), updated AS (UPDATE orders AS "
            "target SET \"account_id\" = x.\"account_id\", \"exchange_code\" = x.\"exchange_code\", \"instrument_code\" = "
            "x.\"instrument_code\", \"trading_day\" = x.\"trading_day\", \"front_id\" = x.\"front_id\", \"session_id\" = x.\"session_id\", "
            "\"order_ref\" = x.\"order_ref\", \"order_sys_id\" = x.\"order_sys_id\", \"order_local_id\" = x.\"order_local_id\", \"source\" = "
            "x.\"source\", \"reference\" = x.\"reference\", \"direction\" = x.\"direction\", \"offset_flags\" = x.\"offset_flags\", "
            "\"hedge_flags\" = x.\"hedge_flags\", \"price_type\" = x.\"price_type\", \"limit_price\" = x.\"limit_price\", \"volume\" = "
            "x.\"volume\", \"time_condition\" = x.\"time_condition\", \"volume_condition\" = x.\"volume_condition\", \"min_volume\" = "
            "x.\"min_volume\", \"force_close_reason\" = x.\"force_close_reason\", \"status\" = x.\"status\", \"submit_status\" = "
            "x.\"submit_status\", \"status_msg\" = x.\"status_msg\", \"traded_volume\" = x.\"traded_volume\", \"remaining_volume\" = "
            "x.\"remaining_volume\", \"insert_date\" = x.\"insert_date\", \"insert_time\" = x.\"insert_time\", \"update_time\" = "
            "x.\"update_time\", \"cancel_time\" = x.\"cancel_time\", \"received_at\" = x.\"received_at\" FROM incoming x WHERE (target.id = "
            "x.id OR (target.account_id = x.account_id AND target.trading_day = x.trading_day AND target.exchange_code = "
            "x.exchange_code AND target.order_sys_id = x.order_sys_id) OR (target.account_id = x.account_id AND "
            "target.trading_day = x.trading_day AND target.front_id = x.front_id AND target.session_id = x.session_id AND "
            "target.order_ref = x.order_ref)) RETURNING target.id), inserted AS (INSERT INTO orders (\"account_id\", "
            "\"exchange_code\", \"instrument_code\", \"trading_day\", \"front_id\", \"session_id\", \"order_ref\", \"order_sys_id\", "
            "\"order_local_id\", \"source\", \"reference\", \"direction\", \"offset_flags\", \"hedge_flags\", \"price_type\", \"limit_price\", "
            "\"volume\", \"time_condition\", \"volume_condition\", \"min_volume\", \"force_close_reason\", \"status\", \"submit_status\", "
            "\"status_msg\", \"traded_volume\", \"remaining_volume\", \"insert_date\", \"insert_time\", \"update_time\", \"cancel_time\", "
            "\"received_at\") SELECT x.\"account_id\", x.\"exchange_code\", x.\"instrument_code\", x.\"trading_day\", x.\"front_id\", "
            "x.\"session_id\", x.\"order_ref\", x.\"order_sys_id\", x.\"order_local_id\", x.\"source\", x.\"reference\", x.\"direction\", "
            "x.\"offset_flags\", x.\"hedge_flags\", x.\"price_type\", x.\"limit_price\", x.\"volume\", x.\"time_condition\", "
            "x.\"volume_condition\", x.\"min_volume\", x.\"force_close_reason\", x.\"status\", x.\"submit_status\", x.\"status_msg\", "
            "x.\"traded_volume\", x.\"remaining_volume\", x.\"insert_date\", x.\"insert_time\", x.\"update_time\", x.\"cancel_time\", "
            "x.\"received_at\" FROM incoming x WHERE NOT EXISTS (SELECT 1 FROM orders target WHERE (target.id = x.id OR "
            "(target.account_id = x.account_id AND target.trading_day = x.trading_day AND target.exchange_code = x.exchange_code "
            "AND target.order_sys_id = x.order_sys_id) OR (target.account_id = x.account_id AND target.trading_day = "
            "x.trading_day AND target.front_id = x.front_id AND target.session_id = x.session_id AND target.order_ref = "
            "x.order_ref))) RETURNING id) SELECT (SELECT count(*) FROM updated) + (SELECT count(*) FROM inserted) AS "
            "affected_rows";
        co_await m_database->execSqlCoro(sql, Json::writeString(Json::StreamWriterBuilder(), rows));
        success = true;
    }
    catch (const std::exception&)
    {
        success = false;
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (!success)
        {
            error("数据库操作失败：saveOrders");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    co_return success;
}

drogon::Task<std::vector<AsterOrder>> AsterDataEngine::queryOrders(AsterOrderQuery query)
{
    std::vector<AsterOrder> orders;
    std::exception_ptr failure;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        throw std::logic_error("数据引擎不可用");
    }
    ++m_pendingOperations;
    try
    {
        const std::string sql =
            "SELECT \"id\", \"account_id\", \"exchange_code\", \"instrument_code\", to_char(\"trading_day\", 'YYYY-MM-DD') AS "
            "\"trading_day\", \"front_id\", \"session_id\", \"order_ref\", \"order_sys_id\", \"order_local_id\", \"source\", \"reference\", "
            "\"direction\", \"offset_flags\", \"hedge_flags\", \"price_type\", \"limit_price\", \"volume\", \"time_condition\", "
            "\"volume_condition\", \"min_volume\", \"force_close_reason\", \"status\", \"submit_status\", \"status_msg\", \"traded_volume\", "
            "\"remaining_volume\", to_char(\"insert_date\", 'YYYY-MM-DD') AS \"insert_date\", to_char(\"insert_time\", 'HH24:MI:SS') AS "
            "\"insert_time\", to_char(\"update_time\", 'HH24:MI:SS') AS \"update_time\", to_char(\"cancel_time\", 'HH24:MI:SS') AS "
            "\"cancel_time\", (EXTRACT(EPOCH FROM \"received_at\") * 1000000)::bigint AS \"received_at\" FROM orders WHERE account_id = "
            "$1 AND (NULLIF($2, '')::date IS NULL OR \"trading_day\" >= NULLIF($2, '')::date) AND (NULLIF($3, '')::date IS NULL OR "
            "\"trading_day\" <= NULLIF($3, '')::date) ORDER BY \"trading_day\", id LIMIT $4 OFFSET $5";
        const drogon::orm::Result result = co_await m_database->execSqlCoro(sql, query.accountId(), query.firstDay().toString(), query.lastDay().toString(), static_cast<std::int64_t>(query.limit()), static_cast<std::int64_t>(query.offset()));
        for (const drogon::orm::Row& row : result)
        {
            AsterOrder item(row["account_id"].as<std::int64_t>(), row["exchange_code"].as<std::string>(), row["instrument_code"].as<std::string>());
            item.setId(row["id"].as<std::int64_t>());
            item.setTradingDay(AsterDate::fromString(row["trading_day"].as<std::string>()));
            item.setFrontId(row["front_id"].isNull() ? -1 : row["front_id"].as<int>());
            item.setSessionId(row["session_id"].isNull() ? -1 : row["session_id"].as<int>());
            item.setOrderRef(row["order_ref"].as<std::string>());
            item.setOrderSysId(row["order_sys_id"].as<std::string>());
            item.setOrderLocalId(row["order_local_id"].as<std::string>());
            item.setSource(row["source"].as<std::string>());
            item.setReference(row["reference"].as<std::string>());
            item.setDirection(row["direction"].as<std::string>());
            item.setOffsetFlags(row["offset_flags"].as<std::string>());
            item.setHedgeFlags(row["hedge_flags"].as<std::string>());
            item.setPriceType(row["price_type"].as<std::string>());
            item.setLimitPrice(row["limit_price"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["limit_price"].as<double>());
            item.setVolume(row["volume"].as<int>());
            item.setTimeCondition(row["time_condition"].as<std::string>());
            item.setVolumeCondition(row["volume_condition"].as<std::string>());
            item.setMinVolume(row["min_volume"].isNull() ? -1 : row["min_volume"].as<int>());
            item.setForceCloseReason(row["force_close_reason"].as<std::string>());
            item.setStatus(row["status"].as<std::string>());
            item.setSubmitStatus(row["submit_status"].as<std::string>());
            item.setStatusMsg(row["status_msg"].as<std::string>());
            item.setTradedVolume(row["traded_volume"].isNull() ? -1 : row["traded_volume"].as<int>());
            item.setRemainingVolume(row["remaining_volume"].isNull() ? -1 : row["remaining_volume"].as<int>());
            item.setInsertDate(row["insert_date"].isNull() ? AsterDate() : AsterDate::fromString(row["insert_date"].as<std::string>()));
            item.setInsertTime(row["insert_time"].isNull() ? AsterTime() : AsterTime::fromString(row["insert_time"].as<std::string>()));
            item.setUpdateTime(row["update_time"].isNull() ? AsterTime() : AsterTime::fromString(row["update_time"].as<std::string>()));
            item.setCancelTime(row["cancel_time"].isNull() ? AsterTime() : AsterTime::fromString(row["cancel_time"].as<std::string>()));
            item.setReceivedAt(AsterDateTime::fromMicrosecondsSinceEpoch(row["received_at"].as<std::int64_t>()));
            orders.push_back(item);
        }
    }
    catch (const std::exception&)
    {
        failure = std::current_exception();
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (failure)
        {
            error("数据库操作失败：queryOrders");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    if (failure)
    {
        std::rethrow_exception(failure);
    }
    co_return orders;
}

drogon::Task<bool> AsterDataEngine::saveTrades(std::vector<AsterTrade> trades)
{
    bool success;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        co_return false;
    }
    ++m_pendingOperations;
    try
    {
        const std::chrono::time_zone* utc = std::chrono::locate_zone("UTC");
        Json::Value rows(Json::arrayValue);
        for (const AsterTrade& item : trades)
        {
            Json::Value row(Json::objectValue);
            row["account_id"] = Json::Int64(item.accountId());
            row["order_id"] = Json::Int64(item.orderId());
            row["exchange_code"] = item.exchangeCode();
            row["instrument_code"] = item.instrumentCode();
            row["trading_day"] = item.tradingDay().toString();
            row["trade_id"] = item.tradeId();
            row["order_sys_id"] = item.orderSysId();
            row["order_ref"] = item.orderRef();
            row["order_local_id"] = item.orderLocalId();
            row["direction"] = item.direction();
            row["offset"] = item.offset();
            row["hedge"] = item.hedge();
            row["price"] = item.price();
            row["volume"] = item.volume();
            row["trade_date"] = item.tradeDate().toString();
            row["trade_time"] = item.tradeTime().toString();
            row["trade_type"] = item.tradeType();
            row["price_source"] = item.priceSource();
            row["received_at"] = item.receivedAt().toString(*utc) + "+00";
            rows.append(row);
        }
        const std::string sql =
            "INSERT INTO trades (\"account_id\", \"order_id\", \"exchange_code\", \"instrument_code\", \"trading_day\", \"trade_id\", "
            "\"order_sys_id\", \"order_ref\", \"order_local_id\", \"direction\", \"offset\", \"hedge\", \"price\", \"volume\", \"trade_date\", "
            "\"trade_time\", \"trade_type\", \"price_source\", \"received_at\") SELECT x.\"account_id\", NULLIF(x.\"order_id\", 0), "
            "x.\"exchange_code\", x.\"instrument_code\", NULLIF(x.\"trading_day\", '')::date, x.\"trade_id\", NULLIF(x.\"order_sys_id\", "
            "''), NULLIF(x.\"order_ref\", ''), NULLIF(x.\"order_local_id\", ''), x.\"direction\", x.\"offset\", x.\"hedge\", x.\"price\", "
            "x.\"volume\", NULLIF(x.\"trade_date\", '')::date, NULLIF(x.\"trade_time\", '')::time(0), NULLIF(x.\"trade_type\", ''), "
            "NULLIF(x.\"price_source\", ''), NULLIF(x.\"received_at\", '')::timestamptz(6) FROM jsonb_to_recordset($1::jsonb) AS "
            "x(\"account_id\" bigint, \"order_id\" bigint, \"exchange_code\" text, \"instrument_code\" text, \"trading_day\" text, "
            "\"trade_id\" text, \"order_sys_id\" text, \"order_ref\" text, \"order_local_id\" text, \"direction\" text, \"offset\" text, "
            "\"hedge\" text, \"price\" numeric, \"volume\" integer, \"trade_date\" text, \"trade_time\" text, \"trade_type\" text, "
            "\"price_source\" text, \"received_at\" text) ON CONFLICT (\"account_id\", \"trading_day\", \"exchange_code\", \"trade_id\", "
            "\"direction\") DO NOTHING";
        co_await m_database->execSqlCoro(sql, Json::writeString(Json::StreamWriterBuilder(), rows));
        success = true;
    }
    catch (const std::exception&)
    {
        success = false;
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (!success)
        {
            error("数据库操作失败：saveTrades");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    co_return success;
}

drogon::Task<std::vector<AsterTrade>> AsterDataEngine::queryTrades(AsterTradeQuery query)
{
    std::vector<AsterTrade> trades;
    std::exception_ptr failure;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        throw std::logic_error("数据引擎不可用");
    }
    ++m_pendingOperations;
    try
    {
        const std::string sql =
            "SELECT \"id\", \"account_id\", \"order_id\", \"exchange_code\", \"instrument_code\", to_char(\"trading_day\", 'YYYY-MM-DD') AS "
            "\"trading_day\", \"trade_id\", \"order_sys_id\", \"order_ref\", \"order_local_id\", \"direction\", \"offset\", \"hedge\", \"price\", "
            "\"volume\", to_char(\"trade_date\", 'YYYY-MM-DD') AS \"trade_date\", to_char(\"trade_time\", 'HH24:MI:SS') AS \"trade_time\", "
            "\"trade_type\", \"price_source\", (EXTRACT(EPOCH FROM \"received_at\") * 1000000)::bigint AS \"received_at\" FROM trades "
            "WHERE account_id = $1 AND (NULLIF($2, '')::date IS NULL OR \"trading_day\" >= NULLIF($2, '')::date) AND (NULLIF($3, "
            "'')::date IS NULL OR \"trading_day\" <= NULLIF($3, '')::date) ORDER BY \"trading_day\", id LIMIT $4 OFFSET $5";
        const drogon::orm::Result result = co_await m_database->execSqlCoro(sql, query.accountId(), query.firstDay().toString(), query.lastDay().toString(), static_cast<std::int64_t>(query.limit()), static_cast<std::int64_t>(query.offset()));
        for (const drogon::orm::Row& row : result)
        {
            AsterTrade item(row["account_id"].as<std::int64_t>(), row["exchange_code"].as<std::string>(), row["instrument_code"].as<std::string>());
            item.setId(row["id"].as<std::int64_t>());
            item.setOrderId(row["order_id"].isNull() ? 0 : row["order_id"].as<std::int64_t>());
            item.setTradingDay(AsterDate::fromString(row["trading_day"].as<std::string>()));
            item.setTradeId(row["trade_id"].as<std::string>());
            item.setOrderSysId(row["order_sys_id"].as<std::string>());
            item.setOrderRef(row["order_ref"].as<std::string>());
            item.setOrderLocalId(row["order_local_id"].as<std::string>());
            item.setDirection(row["direction"].as<std::string>());
            item.setOffset(row["offset"].as<std::string>());
            item.setHedge(row["hedge"].as<std::string>());
            item.setPrice(row["price"].as<double>());
            item.setVolume(row["volume"].as<int>());
            item.setTradeDate(AsterDate::fromString(row["trade_date"].as<std::string>()));
            item.setTradeTime(AsterTime::fromString(row["trade_time"].as<std::string>()));
            item.setTradeType(row["trade_type"].as<std::string>());
            item.setPriceSource(row["price_source"].as<std::string>());
            item.setReceivedAt(AsterDateTime::fromMicrosecondsSinceEpoch(row["received_at"].as<std::int64_t>()));
            trades.push_back(item);
        }
    }
    catch (const std::exception&)
    {
        failure = std::current_exception();
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (failure)
        {
            error("数据库操作失败：queryTrades");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    if (failure)
    {
        std::rethrow_exception(failure);
    }
    co_return trades;
}

drogon::Task<bool> AsterDataEngine::savePositionSnapshots(std::vector<AsterPositionSnapshot> snapshots)
{
    bool success;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        co_return false;
    }
    ++m_pendingOperations;
    try
    {
        const std::chrono::time_zone* utc = std::chrono::locate_zone("UTC");
        Json::Value rows(Json::arrayValue);
        for (const AsterPositionSnapshot& item : snapshots)
        {
            Json::Value row(Json::objectValue);
            row["account_id"] = Json::Int64(item.accountId());
            row["exchange_code"] = item.exchangeCode();
            row["instrument_code"] = item.instrumentCode();
            row["trading_day"] = item.tradingDay().toString();
            row["snapshot_at"] = item.snapshotAt().toString(*utc) + "+00";
            row["direction"] = item.direction();
            row["hedge"] = item.hedge();
            row["position_date"] = item.positionDate();
            row["position"] = item.position();
            row["today_position"] = item.todayPosition();
            row["yd_position"] = item.ydPosition();
            row["long_frozen"] = item.longFrozen();
            row["short_frozen"] = item.shortFrozen();
            row["open_volume"] = item.openVolume();
            row["close_volume"] = item.closeVolume();
            row["position_cost"] = std::isnan(item.positionCost()) ? Json::Value() : Json::Value(item.positionCost());
            row["open_cost"] = std::isnan(item.openCost()) ? Json::Value() : Json::Value(item.openCost());
            row["margin"] = std::isnan(item.margin()) ? Json::Value() : Json::Value(item.margin());
            row["frozen_margin"] = std::isnan(item.frozenMargin()) ? Json::Value() : Json::Value(item.frozenMargin());
            row["commission"] = std::isnan(item.commission()) ? Json::Value() : Json::Value(item.commission());
            row["close_profit"] = std::isnan(item.closeProfit()) ? Json::Value() : Json::Value(item.closeProfit());
            row["position_profit"] = std::isnan(item.positionProfit()) ? Json::Value() : Json::Value(item.positionProfit());
            row["pre_settlement_price"] = std::isnan(item.preSettlementPrice()) ? Json::Value() : Json::Value(item.preSettlementPrice());
            row["settlement_price"] = std::isnan(item.settlementPrice()) ? Json::Value() : Json::Value(item.settlementPrice());
            rows.append(row);
        }
        const std::string sql =
            "INSERT INTO position_snapshots (\"account_id\", \"exchange_code\", \"instrument_code\", \"trading_day\", \"snapshot_at\", "
            "\"direction\", \"hedge\", \"position_date\", \"position\", \"today_position\", \"yd_position\", \"long_frozen\", \"short_frozen\", "
            "\"open_volume\", \"close_volume\", \"position_cost\", \"open_cost\", \"margin\", \"frozen_margin\", \"commission\", "
            "\"close_profit\", \"position_profit\", \"pre_settlement_price\", \"settlement_price\") SELECT x.\"account_id\", "
            "x.\"exchange_code\", x.\"instrument_code\", NULLIF(x.\"trading_day\", '')::date, NULLIF(x.\"snapshot_at\", "
            "'')::timestamptz(6), x.\"direction\", x.\"hedge\", x.\"position_date\", x.\"position\", NULLIF(x.\"today_position\", -1), "
            "NULLIF(x.\"yd_position\", -1), NULLIF(x.\"long_frozen\", -1), NULLIF(x.\"short_frozen\", -1), NULLIF(x.\"open_volume\", -1), "
            "NULLIF(x.\"close_volume\", -1), x.\"position_cost\", x.\"open_cost\", x.\"margin\", x.\"frozen_margin\", x.\"commission\", "
            "x.\"close_profit\", x.\"position_profit\", x.\"pre_settlement_price\", x.\"settlement_price\" FROM "
            "jsonb_to_recordset($1::jsonb) AS x(\"account_id\" bigint, \"exchange_code\" text, \"instrument_code\" text, \"trading_day\" "
            "text, \"snapshot_at\" text, \"direction\" text, \"hedge\" text, \"position_date\" text, \"position\" integer, \"today_position\" "
            "integer, \"yd_position\" integer, \"long_frozen\" integer, \"short_frozen\" integer, \"open_volume\" integer, \"close_volume\" "
            "integer, \"position_cost\" numeric, \"open_cost\" numeric, \"margin\" numeric, \"frozen_margin\" numeric, \"commission\" "
            "numeric, \"close_profit\" numeric, \"position_profit\" numeric, \"pre_settlement_price\" numeric, \"settlement_price\" "
            "numeric) ON CONFLICT (\"account_id\", \"snapshot_at\", \"exchange_code\", \"instrument_code\", \"direction\", \"hedge\", "
            "\"position_date\") DO UPDATE SET \"trading_day\" = EXCLUDED.\"trading_day\", \"position\" = EXCLUDED.\"position\", "
            "\"today_position\" = EXCLUDED.\"today_position\", \"yd_position\" = EXCLUDED.\"yd_position\", \"long_frozen\" = "
            "EXCLUDED.\"long_frozen\", \"short_frozen\" = EXCLUDED.\"short_frozen\", \"open_volume\" = EXCLUDED.\"open_volume\", "
            "\"close_volume\" = EXCLUDED.\"close_volume\", \"position_cost\" = EXCLUDED.\"position_cost\", \"open_cost\" = "
            "EXCLUDED.\"open_cost\", \"margin\" = EXCLUDED.\"margin\", \"frozen_margin\" = EXCLUDED.\"frozen_margin\", \"commission\" = "
            "EXCLUDED.\"commission\", \"close_profit\" = EXCLUDED.\"close_profit\", \"position_profit\" = EXCLUDED.\"position_profit\", "
            "\"pre_settlement_price\" = EXCLUDED.\"pre_settlement_price\", \"settlement_price\" = EXCLUDED.\"settlement_price\"";
        co_await m_database->execSqlCoro(sql, Json::writeString(Json::StreamWriterBuilder(), rows));
        success = true;
    }
    catch (const std::exception&)
    {
        success = false;
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (!success)
        {
            error("数据库操作失败：savePositionSnapshots");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    co_return success;
}

drogon::Task<std::vector<AsterPositionSnapshot>> AsterDataEngine::queryPositionSnapshots(AsterPositionSnapshotQuery query)
{
    std::vector<AsterPositionSnapshot> snapshots;
    std::exception_ptr failure;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        throw std::logic_error("数据引擎不可用");
    }
    ++m_pendingOperations;
    try
    {
        const std::chrono::time_zone* utc = std::chrono::locate_zone("UTC");
        const std::string begin = query.beginTime().isValid() ? query.beginTime().toString(*utc) + "+00" : std::string();
        const std::string end = query.endTime().isValid() ? query.endTime().toString(*utc) + "+00" : std::string();
        const std::string sql =
            "SELECT \"id\", \"account_id\", \"exchange_code\", \"instrument_code\", to_char(\"trading_day\", 'YYYY-MM-DD') AS "
            "\"trading_day\", (EXTRACT(EPOCH FROM \"snapshot_at\") * 1000000)::bigint AS \"snapshot_at\", \"direction\", \"hedge\", "
            "\"position_date\", \"position\", \"today_position\", \"yd_position\", \"long_frozen\", \"short_frozen\", \"open_volume\", "
            "\"close_volume\", \"position_cost\", \"open_cost\", \"margin\", \"frozen_margin\", \"commission\", \"close_profit\", "
            "\"position_profit\", \"pre_settlement_price\", \"settlement_price\" FROM position_snapshots WHERE account_id = $1 AND "
            "(NULLIF($2, '')::timestamptz IS NULL OR \"snapshot_at\" >= NULLIF($2, '')::timestamptz) AND (NULLIF($3, "
            "'')::timestamptz IS NULL OR \"snapshot_at\" < NULLIF($3, '')::timestamptz) ORDER BY \"snapshot_at\", id LIMIT $4 OFFSET "
            "$5";
        const drogon::orm::Result result = co_await m_database->execSqlCoro(sql, query.accountId(), begin, end, static_cast<std::int64_t>(query.limit()), static_cast<std::int64_t>(query.offset()));
        for (const drogon::orm::Row& row : result)
        {
            AsterPositionSnapshot item(row["account_id"].as<std::int64_t>(), row["exchange_code"].as<std::string>(), row["instrument_code"].as<std::string>());
            item.setTradingDay(AsterDate::fromString(row["trading_day"].as<std::string>()));
            item.setSnapshotAt(AsterDateTime::fromMicrosecondsSinceEpoch(row["snapshot_at"].as<std::int64_t>()));
            item.setDirection(row["direction"].as<std::string>());
            item.setHedge(row["hedge"].as<std::string>());
            item.setPositionDate(row["position_date"].as<std::string>());
            item.setPosition(row["position"].as<int>());
            item.setTodayPosition(row["today_position"].isNull() ? -1 : row["today_position"].as<int>());
            item.setYdPosition(row["yd_position"].isNull() ? -1 : row["yd_position"].as<int>());
            item.setLongFrozen(row["long_frozen"].isNull() ? -1 : row["long_frozen"].as<int>());
            item.setShortFrozen(row["short_frozen"].isNull() ? -1 : row["short_frozen"].as<int>());
            item.setOpenVolume(row["open_volume"].isNull() ? -1 : row["open_volume"].as<int>());
            item.setCloseVolume(row["close_volume"].isNull() ? -1 : row["close_volume"].as<int>());
            item.setPositionCost(row["position_cost"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["position_cost"].as<double>());
            item.setOpenCost(row["open_cost"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["open_cost"].as<double>());
            item.setMargin(row["margin"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["margin"].as<double>());
            item.setFrozenMargin(row["frozen_margin"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["frozen_margin"].as<double>());
            item.setCommission(row["commission"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["commission"].as<double>());
            item.setCloseProfit(row["close_profit"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["close_profit"].as<double>());
            item.setPositionProfit(row["position_profit"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["position_profit"].as<double>());
            item.setPreSettlementPrice(row["pre_settlement_price"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["pre_settlement_price"].as<double>());
            item.setSettlementPrice(row["settlement_price"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["settlement_price"].as<double>());
            snapshots.push_back(item);
        }
    }
    catch (const std::exception&)
    {
        failure = std::current_exception();
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (failure)
        {
            error("数据库操作失败：queryPositionSnapshots");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    if (failure)
    {
        std::rethrow_exception(failure);
    }
    co_return snapshots;
}

drogon::Task<bool> AsterDataEngine::saveFundSnapshots(std::vector<AsterFundSnapshot> snapshots)
{
    bool success;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        co_return false;
    }
    ++m_pendingOperations;
    try
    {
        const std::chrono::time_zone* utc = std::chrono::locate_zone("UTC");
        Json::Value rows(Json::arrayValue);
        for (const AsterFundSnapshot& item : snapshots)
        {
            Json::Value row(Json::objectValue);
            row["account_id"] = Json::Int64(item.accountId());
            row["trading_day"] = item.tradingDay().toString();
            row["settlement_id"] = item.settlementId();
            row["currency"] = item.currency();
            row["biz_type"] = item.bizType();
            row["snapshot_at"] = item.snapshotAt().toString(*utc) + "+00";
            row["pre_balance"] = std::isnan(item.preBalance()) ? Json::Value() : Json::Value(item.preBalance());
            row["pre_margin"] = std::isnan(item.preMargin()) ? Json::Value() : Json::Value(item.preMargin());
            row["balance"] = std::isnan(item.balance()) ? Json::Value() : Json::Value(item.balance());
            row["available"] = std::isnan(item.available()) ? Json::Value() : Json::Value(item.available());
            row["withdraw_quota"] = std::isnan(item.withdrawQuota()) ? Json::Value() : Json::Value(item.withdrawQuota());
            row["margin"] = std::isnan(item.margin()) ? Json::Value() : Json::Value(item.margin());
            row["exchange_margin"] = std::isnan(item.exchangeMargin()) ? Json::Value() : Json::Value(item.exchangeMargin());
            row["delivery_margin"] = std::isnan(item.deliveryMargin()) ? Json::Value() : Json::Value(item.deliveryMargin());
            row["frozen_margin"] = std::isnan(item.frozenMargin()) ? Json::Value() : Json::Value(item.frozenMargin());
            row["frozen_cash"] = std::isnan(item.frozenCash()) ? Json::Value() : Json::Value(item.frozenCash());
            row["frozen_commission"] = std::isnan(item.frozenCommission()) ? Json::Value() : Json::Value(item.frozenCommission());
            row["commission"] = std::isnan(item.commission()) ? Json::Value() : Json::Value(item.commission());
            row["close_profit"] = std::isnan(item.closeProfit()) ? Json::Value() : Json::Value(item.closeProfit());
            row["position_profit"] = std::isnan(item.positionProfit()) ? Json::Value() : Json::Value(item.positionProfit());
            row["deposit"] = std::isnan(item.deposit()) ? Json::Value() : Json::Value(item.deposit());
            row["withdraw"] = std::isnan(item.withdraw()) ? Json::Value() : Json::Value(item.withdraw());
            row["cash_in"] = std::isnan(item.cashIn()) ? Json::Value() : Json::Value(item.cashIn());
            row["interest"] = std::isnan(item.interest()) ? Json::Value() : Json::Value(item.interest());
            row["reserve"] = std::isnan(item.reserve()) ? Json::Value() : Json::Value(item.reserve());
            rows.append(row);
        }
        const std::string sql =
            "INSERT INTO fund_snapshots (\"account_id\", \"trading_day\", \"settlement_id\", \"currency\", \"biz_type\", \"snapshot_at\", "
            "\"pre_balance\", \"pre_margin\", \"balance\", \"available\", \"withdraw_quota\", \"margin\", \"exchange_margin\", "
            "\"delivery_margin\", \"frozen_margin\", \"frozen_cash\", \"frozen_commission\", \"commission\", \"close_profit\", "
            "\"position_profit\", \"deposit\", \"withdraw\", \"cash_in\", \"interest\", \"reserve\") SELECT x.\"account_id\", "
            "NULLIF(x.\"trading_day\", '')::date, x.\"settlement_id\", x.\"currency\", x.\"biz_type\", NULLIF(x.\"snapshot_at\", "
            "'')::timestamptz(6), x.\"pre_balance\", x.\"pre_margin\", x.\"balance\", x.\"available\", x.\"withdraw_quota\", x.\"margin\", "
            "x.\"exchange_margin\", x.\"delivery_margin\", x.\"frozen_margin\", x.\"frozen_cash\", x.\"frozen_commission\", x.\"commission\", "
            "x.\"close_profit\", x.\"position_profit\", x.\"deposit\", x.\"withdraw\", x.\"cash_in\", x.\"interest\", x.\"reserve\" FROM "
            "jsonb_to_recordset($1::jsonb) AS x(\"account_id\" bigint, \"trading_day\" text, \"settlement_id\" integer, \"currency\" "
            "text, \"biz_type\" text, \"snapshot_at\" text, \"pre_balance\" numeric, \"pre_margin\" numeric, \"balance\" numeric, "
            "\"available\" numeric, \"withdraw_quota\" numeric, \"margin\" numeric, \"exchange_margin\" numeric, \"delivery_margin\" "
            "numeric, \"frozen_margin\" numeric, \"frozen_cash\" numeric, \"frozen_commission\" numeric, \"commission\" numeric, "
            "\"close_profit\" numeric, \"position_profit\" numeric, \"deposit\" numeric, \"withdraw\" numeric, \"cash_in\" numeric, "
            "\"interest\" numeric, \"reserve\" numeric) ON CONFLICT (\"account_id\", \"snapshot_at\", \"currency\", \"biz_type\") DO UPDATE "
            "SET \"trading_day\" = EXCLUDED.\"trading_day\", \"settlement_id\" = EXCLUDED.\"settlement_id\", \"pre_balance\" = "
            "EXCLUDED.\"pre_balance\", \"pre_margin\" = EXCLUDED.\"pre_margin\", \"balance\" = EXCLUDED.\"balance\", \"available\" = "
            "EXCLUDED.\"available\", \"withdraw_quota\" = EXCLUDED.\"withdraw_quota\", \"margin\" = EXCLUDED.\"margin\", \"exchange_margin\" "
            "= EXCLUDED.\"exchange_margin\", \"delivery_margin\" = EXCLUDED.\"delivery_margin\", \"frozen_margin\" = "
            "EXCLUDED.\"frozen_margin\", \"frozen_cash\" = EXCLUDED.\"frozen_cash\", \"frozen_commission\" = "
            "EXCLUDED.\"frozen_commission\", \"commission\" = EXCLUDED.\"commission\", \"close_profit\" = EXCLUDED.\"close_profit\", "
            "\"position_profit\" = EXCLUDED.\"position_profit\", \"deposit\" = EXCLUDED.\"deposit\", \"withdraw\" = EXCLUDED.\"withdraw\", "
            "\"cash_in\" = EXCLUDED.\"cash_in\", \"interest\" = EXCLUDED.\"interest\", \"reserve\" = EXCLUDED.\"reserve\"";
        co_await m_database->execSqlCoro(sql, Json::writeString(Json::StreamWriterBuilder(), rows));
        success = true;
    }
    catch (const std::exception&)
    {
        success = false;
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (!success)
        {
            error("数据库操作失败：saveFundSnapshots");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    co_return success;
}

drogon::Task<std::vector<AsterFundSnapshot>> AsterDataEngine::queryFundSnapshots(AsterFundSnapshotQuery query)
{
    std::vector<AsterFundSnapshot> snapshots;
    std::exception_ptr failure;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        throw std::logic_error("数据引擎不可用");
    }
    ++m_pendingOperations;
    try
    {
        const std::chrono::time_zone* utc = std::chrono::locate_zone("UTC");
        const std::string begin = query.beginTime().isValid() ? query.beginTime().toString(*utc) + "+00" : std::string();
        const std::string end = query.endTime().isValid() ? query.endTime().toString(*utc) + "+00" : std::string();
        const std::string sql =
            "SELECT \"id\", \"account_id\", to_char(\"trading_day\", 'YYYY-MM-DD') AS \"trading_day\", \"settlement_id\", \"currency\", "
            "\"biz_type\", (EXTRACT(EPOCH FROM \"snapshot_at\") * 1000000)::bigint AS \"snapshot_at\", \"pre_balance\", \"pre_margin\", "
            "\"balance\", \"available\", \"withdraw_quota\", \"margin\", \"exchange_margin\", \"delivery_margin\", \"frozen_margin\", "
            "\"frozen_cash\", \"frozen_commission\", \"commission\", \"close_profit\", \"position_profit\", \"deposit\", \"withdraw\", "
            "\"cash_in\", \"interest\", \"reserve\" FROM fund_snapshots WHERE account_id = $1 AND ($2 = '' OR currency = $2) AND "
            "(NULLIF($3, '')::timestamptz IS NULL OR \"snapshot_at\" >= NULLIF($3, '')::timestamptz) AND (NULLIF($4, "
            "'')::timestamptz IS NULL OR \"snapshot_at\" < NULLIF($4, '')::timestamptz) ORDER BY \"snapshot_at\", id LIMIT $5 OFFSET "
            "$6";
        const drogon::orm::Result result = co_await m_database->execSqlCoro(sql, query.accountId(), query.currency(), begin, end, static_cast<std::int64_t>(query.limit()), static_cast<std::int64_t>(query.offset()));
        for (const drogon::orm::Row& row : result)
        {
            AsterFundSnapshot item(row["account_id"].as<std::int64_t>(), row["currency"].as<std::string>(), row["biz_type"].as<std::string>());
            item.setTradingDay(AsterDate::fromString(row["trading_day"].as<std::string>()));
            item.setSettlementId(row["settlement_id"].as<int>());
            item.setSnapshotAt(AsterDateTime::fromMicrosecondsSinceEpoch(row["snapshot_at"].as<std::int64_t>()));
            item.setPreBalance(row["pre_balance"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["pre_balance"].as<double>());
            item.setPreMargin(row["pre_margin"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["pre_margin"].as<double>());
            item.setBalance(row["balance"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["balance"].as<double>());
            item.setAvailable(row["available"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["available"].as<double>());
            item.setWithdrawQuota(row["withdraw_quota"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["withdraw_quota"].as<double>());
            item.setMargin(row["margin"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["margin"].as<double>());
            item.setExchangeMargin(row["exchange_margin"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["exchange_margin"].as<double>());
            item.setDeliveryMargin(row["delivery_margin"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["delivery_margin"].as<double>());
            item.setFrozenMargin(row["frozen_margin"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["frozen_margin"].as<double>());
            item.setFrozenCash(row["frozen_cash"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["frozen_cash"].as<double>());
            item.setFrozenCommission(row["frozen_commission"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["frozen_commission"].as<double>());
            item.setCommission(row["commission"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["commission"].as<double>());
            item.setCloseProfit(row["close_profit"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["close_profit"].as<double>());
            item.setPositionProfit(row["position_profit"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["position_profit"].as<double>());
            item.setDeposit(row["deposit"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["deposit"].as<double>());
            item.setWithdraw(row["withdraw"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["withdraw"].as<double>());
            item.setCashIn(row["cash_in"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["cash_in"].as<double>());
            item.setInterest(row["interest"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["interest"].as<double>());
            item.setReserve(row["reserve"].isNull() ? std::numeric_limits<double>::quiet_NaN() : row["reserve"].as<double>());
            snapshots.push_back(item);
        }
    }
    catch (const std::exception&)
    {
        failure = std::current_exception();
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (failure)
        {
            error("数据库操作失败：queryFundSnapshots");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    if (failure)
    {
        std::rethrow_exception(failure);
    }
    co_return snapshots;
}

drogon::Task<bool> AsterDataEngine::clearTicks(AsterDate tradingDay)
{
    bool success;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        co_return false;
    }
    ++m_pendingOperations;
    try
    {
        const std::string sql =
            "DELETE FROM ticks WHERE trading_day = $1::date";
        co_await m_database->execSqlCoro(sql, tradingDay.toString());
        success = true;
    }
    catch (const std::exception&)
    {
        success = false;
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (!success)
        {
            error("数据库操作失败：clearTicks");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    co_return success;
}

drogon::Task<bool> AsterDataEngine::linkTradeOrder(AsterTrade trade)
{
    bool success;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        co_return false;
    }
    ++m_pendingOperations;
    try
    {
        const std::string sql =
            "UPDATE trades AS t SET order_id = o.id FROM orders o WHERE t.id = $1 AND o.id = $2 AND t.account_id = o.account_id "
            "AND t.exchange_code = o.exchange_code AND t.instrument_code = o.instrument_code AND t.trading_day = o.trading_day "
            "AND t.order_sys_id = o.order_sys_id AND (t.order_id IS NULL OR t.order_id = o.id)";
        co_await m_database->execSqlCoro(sql, trade.id(), trade.orderId());
        success = true;
    }
    catch (const std::exception&)
    {
        success = false;
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (!success)
        {
            error("数据库操作失败：linkTradeOrder");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    co_return success;
}

drogon::Task<bool> AsterDataEngine::saveSettlement(AsterSettlement settlement)
{
    bool success;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        co_return false;
    }
    ++m_pendingOperations;
    try
    {
        const std::chrono::time_zone* utc = std::chrono::locate_zone("UTC");
        Json::Value rows(Json::arrayValue);
        Json::Value row(Json::objectValue);
        row["account_id"] = Json::Int64(settlement.accountId());
        row["trading_day"] = settlement.tradingDay().toString();
        row["settlement_id"] = settlement.settlementId();
        row["currency"] = settlement.currency();
        row["content"] = settlement.content();
        row["received_at"] = settlement.receivedAt().toString(*utc) + "+00";
        rows.append(row);
        const std::string sql =
            "INSERT INTO settlements (\"account_id\", \"trading_day\", \"settlement_id\", \"currency\", \"content\", \"received_at\") SELECT "
            "x.\"account_id\", NULLIF(x.\"trading_day\", '')::date, x.\"settlement_id\", x.\"currency\", x.\"content\", "
            "NULLIF(x.\"received_at\", '')::timestamptz(6) FROM jsonb_to_recordset($1::jsonb) AS x(\"account_id\" bigint, "
            "\"trading_day\" text, \"settlement_id\" integer, \"currency\" text, \"content\" text, \"received_at\" text) ON CONFLICT "
            "(\"account_id\", \"trading_day\", \"currency\", \"settlement_id\") DO NOTHING";
        co_await m_database->execSqlCoro(sql, Json::writeString(Json::StreamWriterBuilder(), rows));
        success = true;
    }
    catch (const std::exception&)
    {
        success = false;
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (!success)
        {
            error("数据库操作失败：saveSettlement");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    co_return success;
}

drogon::Task<std::vector<AsterSettlement>> AsterDataEngine::querySettlements(AsterSettlementQuery query)
{
    std::vector<AsterSettlement> settlements;
    std::exception_ptr failure;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        throw std::logic_error("数据引擎不可用");
    }
    ++m_pendingOperations;
    try
    {
        const std::string sql =
            "SELECT \"id\", \"account_id\", to_char(\"trading_day\", 'YYYY-MM-DD') AS \"trading_day\", \"settlement_id\", \"currency\", "
            "\"content\", (EXTRACT(EPOCH FROM \"received_at\") * 1000000)::bigint AS \"received_at\", to_char(\"confirm_date\", "
            "'YYYY-MM-DD') AS \"confirm_date\", to_char(\"confirm_time\", 'HH24:MI:SS') AS \"confirm_time\" FROM settlements WHERE "
            "account_id = $1 AND ($2 = '' OR currency = $2) AND (NULLIF($3, '')::date IS NULL OR \"trading_day\" >= NULLIF($3, "
            "'')::date) AND (NULLIF($4, '')::date IS NULL OR \"trading_day\" <= NULLIF($4, '')::date) ORDER BY \"trading_day\", id "
            "LIMIT $5 OFFSET $6";
        const drogon::orm::Result result = co_await m_database->execSqlCoro(sql, query.accountId(), query.currency(), query.firstDay().toString(), query.lastDay().toString(), static_cast<std::int64_t>(query.limit()), static_cast<std::int64_t>(query.offset()));
        for (const drogon::orm::Row& row : result)
        {
            AsterSettlement item(row["account_id"].as<std::int64_t>(), row["currency"].as<std::string>());
            item.setTradingDay(AsterDate::fromString(row["trading_day"].as<std::string>()));
            item.setSettlementId(row["settlement_id"].as<int>());
            item.setContent(row["content"].as<std::string>());
            item.setReceivedAt(AsterDateTime::fromMicrosecondsSinceEpoch(row["received_at"].as<std::int64_t>()));
            item.setConfirmDate(row["confirm_date"].isNull() ? AsterDate() : AsterDate::fromString(row["confirm_date"].as<std::string>()));
            item.setConfirmTime(row["confirm_time"].isNull() ? AsterTime() : AsterTime::fromString(row["confirm_time"].as<std::string>()));
            settlements.push_back(item);
        }
    }
    catch (const std::exception&)
    {
        failure = std::current_exception();
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (failure)
        {
            error("数据库操作失败：querySettlements");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    if (failure)
    {
        std::rethrow_exception(failure);
    }
    co_return settlements;
}

drogon::Task<bool> AsterDataEngine::updateSettlementConfirmation(AsterSettlement settlement)
{
    bool success;
    if (!threadData()->isCurrentThread())
    {
        throw std::logic_error("请在数据引擎所属线程发起数据库操作");
    }
    if (!isAvailable())
    {
        error("数据引擎不可用");
        co_return false;
    }
    ++m_pendingOperations;
    try
    {
        Json::Value rows(Json::arrayValue);
        Json::Value row(Json::objectValue);
        row["account_id"] = Json::Int64(settlement.accountId());
        row["trading_day"] = settlement.tradingDay().toString();
        row["currency"] = settlement.currency();
        row["settlement_id"] = settlement.settlementId();
        row["confirm_date"] = settlement.confirmDate().toString();
        row["confirm_time"] = settlement.confirmTime().toString();
        rows.append(row);
        const std::string sql =
            "UPDATE settlements AS target SET \"confirm_date\" = NULLIF(x.\"confirm_date\", '')::date, \"confirm_time\" = "
            "NULLIF(x.\"confirm_time\", '')::time(0) FROM jsonb_to_recordset($1::jsonb) AS x(\"account_id\" bigint, \"trading_day\" "
            "text, \"currency\" text, \"settlement_id\" integer, \"confirm_date\" text, \"confirm_time\" text) WHERE target.\"account_id\" "
            "= x.\"account_id\" AND target.\"trading_day\" = NULLIF(x.\"trading_day\", '')::date AND target.\"currency\" = x.\"currency\" "
            "AND target.\"settlement_id\" = x.\"settlement_id\"";
        co_await m_database->execSqlCoro(sql, Json::writeString(Json::StreamWriterBuilder(), rows));
        success = true;
    }
    catch (const std::exception&)
    {
        success = false;
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    try
    {
        co_await drogon::switchThreadCoro(drogon::app().getLoop());
        if (!success)
        {
            error("数据库操作失败：updateSettlementConfirmation");
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
    co_return success;
}

void AsterDataEngine::setState(Aster::EngineState state, const AsterError& error)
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
    case Aster::EngineState::Available:
    case Aster::EngineState::Unavailable:
        break;
    case Aster::EngineState::Starting:
        allowed = m_state == Aster::EngineState::Created || isStopped();
        break;
    case Aster::EngineState::Running:
        allowed = m_state == Aster::EngineState::Starting;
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

    AsterEngineStateChangeEvent change(Aster::EngineType::Data, state, error);
    m_state = state;
    eventEngine()->broadcastEvent(&change);
}

void AsterDataEngine::error(const std::string& message) const
{
    AsterSystemMessageEvent event(AsterSystemMessageEvent::Level::Error, message);
    eventEngine()->broadcastEvent(&event);
}

drogon::AsyncTask AsterDataEngine::queryActiveAccount(std::int64_t accountId)
{
    ++m_pendingOperations;
    std::vector<AsterAccount> accounts;
    bool queried = false;
    try
    {
        accounts = co_await queryAccounts(std::vector<std::int64_t>{accountId});
        queried = true;
    }
    catch (const std::exception&)
    {
        // queryAccounts 已发布错误并切回主循环，本次启动不自动重试。
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }

    try
    {
        if (queried && isAvailable())
        {
            if (accounts.empty())
            {
                error("当前选用账户不存在，账户编号：" + std::to_string(accountId));
            }
            else if (!accounts.front().isEnabled())
            {
                error("当前选用账户未启用，账户编号：" + std::to_string(accountId));
            }
            else
            {
                AsterAccountChangedEvent changed(accounts.front());
                eventEngine()->broadcastEvent(&changed);
            }
        }
    }
    catch (...)
    {
        onOperationAborted();
        throw;
    }
    if (--m_pendingOperations == 0 && state() == Aster::EngineState::Stopping)
    {
        setState(Aster::EngineState::Stopped);
    }
}

bool AsterDataEngine::event(AsterEvent* event)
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
                appStartEvent(static_cast<AsterAppStartEvent*>(event));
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
                if (m_pendingOperations.load() == 0)
                {
                    setState(Aster::EngineState::Stopped);
                }
            }
        }
        return true;
    }
    default:
        return AsterObject::event(event);
    }
}
