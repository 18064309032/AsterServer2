#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include <drogon/orm/DbClient.h>
#include <drogon/utils/coroutine.h>

#include "asteraccount.h"
#include "asterbar.h"
#include "asterdate.h"
#include "asterexchange.h"
#include "asterfundsnapshot.h"
#include "asterinstrument.h"
#include "asterinterval.h"
#include "astermaincontractmapping.h"
#include "asterorder.h"
#include "asterpositionsnapshot.h"
#include "asterproduct.h"
#include "astersettlement.h"
#include "astertick.h"
#include "astertrade.h"
#include "astertradingday.h"
#include "asteruser.h"
#include "astertickquery.h"
#include "asterbarquery.h"
#include "astermaincontractmappingquery.h"
#include "asterorderquery.h"
#include "astertradequery.h"
#include "asterpositionsnapshotquery.h"
#include "asterfundsnapshotquery.h"
#include "astersettlementquery.h"
#include "astertradingdayquery.h"

class AsterEvent;
class AsterEventEngine;
class AsterStartEvent;
class AsterStopEvent;

/**
 * @brief 数据服务，直接组装参数、执行 SQL 并向等待方返回业务结果。
 * 输入按值保存在协程中；调用及返回均在主循环，数据库等待不阻塞线程。
 * 外部保证本对象和事件引擎存活至全部操作完成；接口不自动排空在途操作。
 */
class AsterDataEngine
{
public:
    /**
     * @brief 登记系统启动和停止通知，不登记数据库操作事件。
     *
     * @param eventEngine 非拥有的有效事件引擎指针，外部负责生命周期。
     */
    explicit AsterDataEngine(AsterEventEngine* eventEngine);

    /**
     * @brief 所有在途操作结束后销毁，不在析构中启动异步工作。
     */
    ~AsterDataEngine();

private:
    /**
     * @brief 接收客户端并发布就绪或不可用通知；不探测数据库健康状态。
     *
     * @param event 系统启动事件，空客户端表示尚未配置数据库。
     */
    void onAsterStarted(const AsterStartEvent& event);

    /**
     * @brief 发布不可用通知，要求调用方不再发起新操作。
     *
     * @param event 系统停止事件，不表示在途操作已被取消。
     */
    void onAsterStopped(const AsterStopEvent& event);

public:
    /**
     * @brief 执行数据库写入操作。
     *
     * @param exchanges 完整交易所资料。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveExchanges(std::vector<AsterExchange> exchanges);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param codes 编码集合，空集合查询全部。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterExchange>> queryExchanges(std::vector<std::string> codes = {});

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param usernames 登录名集合，空集合查询全部，仅供内部认证及管理。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterUser>> queryUsers(std::vector<std::string> usernames = {});

    /**
     * @brief 执行数据库写入操作。
     *
     * @param user 用户资料，修改操作只使用对应职责的字段。
     *
     * @return 生成的本地主键，失败发布错误消息并返回 0。
     */
    drogon::Task<std::int64_t> createUser(AsterUser user);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param user 用户资料，修改操作只使用对应职责的字段。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> updateUser(AsterUser user);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param user 用户资料，修改操作只使用对应职责的字段。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> updateUserPasswordHash(AsterUser user);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param user 用户资料，修改操作只使用对应职责的字段。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> updateUserLogin(AsterUser user);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param accountIds 本地账户编号，空集合查询全部。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterAccount>> queryAccounts(std::vector<std::int64_t> accountIds = {});

    /**
     * @brief 执行数据库写入操作。
     *
     * @param account 账户资料，不保存交易凭据。
     *
     * @return 生成的本地主键，失败发布错误消息并返回 0。
     */
    drogon::Task<std::int64_t> createAccount(AsterAccount account);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param account 账户资料，不保存交易凭据。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> updateAccount(AsterAccount account);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param products 完整品种资料。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveProducts(std::vector<AsterProduct> products);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param exchangeCode 交易所编码，空字符串查询全部。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterProduct>> queryProducts(std::string exchangeCode = {});

    /**
     * @brief 执行数据库写入操作。
     *
     * @param instruments 完整合约资料。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveInstruments(std::vector<AsterInstrument> instruments);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param exchangeCode 交易所编码，空字符串不筛选。
     * @param productCode 品种编码，空字符串不筛选。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterInstrument>> queryInstruments(std::string exchangeCode = {}, std::string productCode = {});

    /**
     * @brief 执行数据库写入操作。
     *
     * @param days 每日交易安排。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveTradingDays(std::vector<AsterTradingDay> days);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param query 交易所、品种及日历日期范围。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterTradingDay>> queryTradingDays(AsterTradingDayQuery query);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param interval 完整周期定义。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> createInterval(AsterInterval interval);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param interval 只使用周期编码和名称。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> updateIntervalName(AsterInterval interval);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterInterval>> queryIntervals();

    /**
     * @brief 执行数据库写入操作。
     *
     * @param ticks 要保存的业务对象集合。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveTicks(std::vector<AsterTick> ticks);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param query 已设置的查询条件，按值保存。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterTick>> queryTicks(AsterTickQuery query);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param bars 要保存的业务对象集合。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveBars(std::vector<AsterBar> bars);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param query 已设置的查询条件，按值保存。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterBar>> queryBars(AsterBarQuery query);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param mappings 要保存的业务对象集合。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveMainContractMappings(std::vector<AsterMainContractMapping> mappings);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param query 已设置的查询条件，按值保存。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterMainContractMapping>> queryMainContractMappings(AsterMainContractMappingQuery query);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param orders 要保存的业务对象集合。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveOrders(std::vector<AsterOrder> orders);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param query 已设置的查询条件，按值保存。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterOrder>> queryOrders(AsterOrderQuery query);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param trades 要保存的业务对象集合。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveTrades(std::vector<AsterTrade> trades);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param query 已设置的查询条件，按值保存。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterTrade>> queryTrades(AsterTradeQuery query);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param snapshots 要保存的业务对象集合。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> savePositionSnapshots(std::vector<AsterPositionSnapshot> snapshots);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param query 已设置的查询条件，按值保存。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterPositionSnapshot>> queryPositionSnapshots(AsterPositionSnapshotQuery query);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param snapshots 要保存的业务对象集合。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveFundSnapshots(std::vector<AsterFundSnapshot> snapshots);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param query 已设置的查询条件，按值保存。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterFundSnapshot>> queryFundSnapshots(AsterFundSnapshotQuery query);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param tradingDay 要清理的业务交易日。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> clearTicks(AsterDate tradingDay);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param trade 使用本地成交编号和本地委托编号。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> linkTradeOrder(AsterTrade trade);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param settlement 完整结算单，保留文本格式。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveSettlement(AsterSettlement settlement);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param query 账户、币种、日期范围及分页条件。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterSettlement>> querySettlements(AsterSettlementQuery query);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param settlement 只使用账单身份及明确确认日期时刻。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> updateSettlementConfirmation(AsterSettlement settlement);

private:
    /**
     * @brief 将现有事件引擎的基类回调适配为具体系统通知。
     *
     * @param event 已登记的系统启动或停止事件。
     */
    void dispatchEvent(const AsterEvent& event);

private:
    AsterDataEngine(const AsterDataEngine&) = delete;
    AsterDataEngine& operator=(const AsterDataEngine&) = delete;
    AsterDataEngine(AsterDataEngine&&) = delete;
    AsterDataEngine& operator=(AsterDataEngine&&) = delete;

private:
    AsterEventEngine* m_eventEngine; ///< 非拥有，用于生命周期通知和运行消息
    std::shared_ptr<drogon::orm::DbClient> m_database; ///< 直接使用启动事件提供的客户端
};
