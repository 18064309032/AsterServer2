#pragma once

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include <drogon/orm/DbClient.h>
#include <drogon/utils/coroutine.h>

#include "asteraccount.h"
#include "asterbar.h"
#include "asterbarquery.h"
#include "asterdate.h"
#include "astererror.h"
#include "asterexchange.h"
#include "asterfundsnapshot.h"
#include "asterfundsnapshotquery.h"
#include "asterinstrument.h"
#include "asterinterval.h"
#include "astermaincontractmapping.h"
#include "astermaincontractmappingquery.h"
#include "asterobject.h"
#include "asterorder.h"
#include "asterorderquery.h"
#include "asterpositionsnapshot.h"
#include "asterpositionsnapshotquery.h"
#include "asterproduct.h"
#include "astersettlement.h"
#include "astersettlementquery.h"
#include "astertick.h"
#include "astertickquery.h"
#include "astertrade.h"
#include "astertradequery.h"
#include "astertradingday.h"
#include "astertradingdayquery.h"
#include "astertypedef.h"
#include "asteruser.h"

class AsterAppStartEvent;

/**
 * @brief 数据服务，直接组装参数、执行 SQL 并向等待方返回业务结果。
 * 输入按值保存在协程中；调用及返回均在主循环，数据库等待不阻塞线程。
 * 数据引擎和主循环须存活至全部在途协程结束，停止期间不再接收新操作。
 */
class AsterDataEngine : public AsterObject
{
public:
    /**
     * @brief 创建数据引擎，并登记为广播接收对象。
     *
     * @param parent 拥有数据引擎的父对象。
     */
    explicit AsterDataEngine(AsterObject* parent = nullptr);

    /**
     * @brief 所有在途操作结束后销毁，不在析构中启动异步工作。
     */
    ~AsterDataEngine() override;

private:
    /**
     * @brief 在所属线程完成异常中断操作的计数清理和停止通知。
     */
    void onOperationAborted();

    /**
     * @brief 在应用启动时获取数据库客户端并进入 Running，选用账户编号非零时直接发起异步查询。
     *
     * @param event 应用启动事件。
     */
    void appStartEvent(AsterAppStartEvent* event);

public:
    /**
     * @brief 读取当前生命周期状态。
     *
     * @return 所属线程维护的引擎状态。
     */
    Aster::EngineState state() const noexcept;

    /**
     * @brief 查询引擎是否可接受业务操作。
     *
     * @return 状态为 Running 时返回真，仅表示允许提交操作，不代表数据库已连接。
     */
    bool isAvailable() const noexcept;

    /**
     * @brief 查询引擎是否已经启动且尚未停止。
     *
     * @return 状态既非 Created 也非 Stopped 时返回真。
     */
    bool isRunning() const noexcept;

    /**
     * @brief 查询引擎是否完成停止。
     *
     * @return 状态为 Stopped 时返回真。
     */
    bool isStopped() const noexcept;

    /**
     * @brief 按交易所编码批量新增或更新完整资料，可选空文本写为 NULL。
     *
     * @param exchanges 完整交易所资料。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveExchanges(std::vector<AsterExchange> exchanges);

    /**
     * @brief 按交易所编码集合查询资料，空集合查询全部交易所。
     *
     * @param codes 编码集合，空集合查询全部。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterExchange>> queryExchanges(std::vector<std::string> codes = {});

    /**
     * @brief 按登录名集合查询内部用户资料，结果包含密码哈希，不得直接向客户端输出。
     *
     * @param usernames 登录名集合，空集合查询全部，仅供内部认证及管理。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterUser>> queryUsers(std::vector<std::string> usernames = {});

    /**
     * @brief 新增系统用户并返回本地主键，不执行密码哈希生成或身份认证。
     *
     * @param user 用户资料，修改操作只使用对应职责的字段。
     *
     * @return 生成的本地主键，失败发布错误消息并返回 0。
     */
    drogon::Task<std::int64_t> createUser(AsterUser user);

    /**
     * @brief 更新用户显示资料、管理员和启用标志，不修改登录名、密码哈希或登录记录。
     *
     * @param user 用户资料，修改操作只使用对应职责的字段。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> updateUser(AsterUser user);

    /**
     * @brief 按用户本地主键更新密码哈希，不修改其他用户资料。
     *
     * @param user 用户资料，修改操作只使用对应职责的字段。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> updateUserPasswordHash(AsterUser user);

    /**
     * @brief 按用户本地主键更新最近成功登录时间和 IP。
     *
     * @param user 用户资料，修改操作只使用对应职责的字段。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> updateUserLogin(AsterUser user);

    /**
     * @brief 按本地账户编号集合查询接入资料，空集合查询全部账户，不包含交易凭据。
     *
     * @param accountIds 本地账户编号，空集合查询全部。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterAccount>> queryAccounts(std::vector<std::int64_t> accountIds = {});

    /**
     * @brief 新增交易账户接入资料并返回本地主键，不连接柜台或保存交易凭据。
     *
     * @param account 账户资料，不保存交易凭据。
     *
     * @return 生成的本地主键，失败发布错误消息并返回 0。
     */
    drogon::Task<std::int64_t> createAccount(AsterAccount account);

    /**
     * @brief 更新账户显示及接入资料，不修改环境、经纪公司代码和登录账号。
     *
     * @param account 账户资料，不保存交易凭据。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> updateAccount(AsterAccount account);

    /**
     * @brief 按交易所和品种编码批量新增或更新品种资料。
     *
     * @param products 完整品种资料。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveProducts(std::vector<AsterProduct> products);

    /**
     * @brief 按交易所查询品种资料，交易所编码为空时查询全部品种。
     *
     * @param exchangeCode 交易所编码，空字符串查询全部。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterProduct>> queryProducts(std::string exchangeCode = {});

    /**
     * @brief 按交易所和自定义合约编码批量新增或更新合约资料。
     *
     * @param instruments 完整合约资料。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveInstruments(std::vector<AsterInstrument> instruments);

    /**
     * @brief 按交易所和品种筛选合约，空编码不参与筛选。
     *
     * @param exchangeCode 交易所编码，空字符串不筛选。
     * @param productCode 品种编码，空字符串不筛选。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterInstrument>> queryInstruments(std::string exchangeCode = {}, std::string productCode = {});

    /**
     * @brief 按交易所、品种和日历日期批量新增或更新每日交易安排。
     *
     * @param days 每日交易安排。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveTradingDays(std::vector<AsterTradingDay> days);

    /**
     * @brief 查询指定品种在包含首末日期的范围内的每日交易安排。
     *
     * @param query 交易所、品种及日历日期范围。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterTradingDay>> queryTradingDays(AsterTradingDayQuery query);

    /**
     * @brief 新增 K 线周期定义，不覆盖已有周期的单位和倍数。
     *
     * @param interval 完整周期定义。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> createInterval(AsterInterval interval);

    /**
     * @brief 按周期编码修改显示名称，不改变周期单位和倍数。
     *
     * @param interval 只使用周期编码和名称。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> updateIntervalName(AsterInterval interval);

    /**
     * @brief 查询全部 K 线周期定义，不计算 K 线窗口。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterInterval>> queryIntervals();

    /**
     * @brief 批量追加 Tick 快照，保留累计量和各档盘口的独立缺失值。
     *
     * @param ticks 要保存的业务对象集合。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveTicks(std::vector<AsterTick> ticks);

    /**
     * @brief 按合约和左闭右开的实际时间范围分页查询 Tick，不触发实时行情处理。
     *
     * @param query 已设置的查询条件，按值保存。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterTick>> queryTicks(AsterTickQuery query);

    /**
     * @brief 批量新增或更新 K 线，已结束的记录不再被后续写入覆盖。
     *
     * @param bars 要保存的业务对象集合。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveBars(std::vector<AsterBar> bars);

    /**
     * @brief 按合约、周期和左闭右开的开始时间范围分页查询 K 线。
     *
     * @param query 已设置的查询条件，按值保存。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterBar>> queryBars(AsterBarQuery query);

    /**
     * @brief 批量保存主力切换记录，不执行主力选择、行情拼接或移仓。
     *
     * @param mappings 要保存的业务对象集合。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveMainContractMappings(std::vector<AsterMainContractMapping> mappings);

    /**
     * @brief 查询生效交易日在指定范围内的主力切换记录，不补查范围之前的有效映射。
     *
     * @param query 已设置的查询条件，按值保存。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterMainContractMapping>> queryMainContractMappings(AsterMainContractMappingQuery query);

    /**
     * @brief 按本地编号或柜台委托身份保存委托记录，不执行报撤单或成交记账。
     *
     * @param orders 要保存的业务对象集合。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveOrders(std::vector<AsterOrder> orders);

    /**
     * @brief 按本地账户及交易日范围分页查询委托记录。
     *
     * @param query 已设置的查询条件，按值保存。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterOrder>> queryOrders(AsterOrderQuery query);

    /**
     * @brief 批量保存成交事实，重复键不覆盖首次事实及接收时间，冲突由调用流程核对。
     *
     * @param trades 要保存的业务对象集合。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveTrades(std::vector<AsterTrade> trades);

    /**
     * @brief 按本地账户及交易日范围分页查询成交记录，不重复入账。
     *
     * @param query 已设置的查询条件，按值保存。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterTrade>> queryTrades(AsterTradeQuery query);

    /**
     * @brief 整批保存已完成查询的持仓汇总快照，不计算实时可平量或冻结。
     *
     * @param snapshots 要保存的业务对象集合。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> savePositionSnapshots(std::vector<AsterPositionSnapshot> snapshots);

    /**
     * @brief 按本地账户和左闭右开的快照时间范围分页查询持仓快照，分页不保证完整账户批次。
     *
     * @param query 已设置的查询条件，按值保存。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterPositionSnapshot>> queryPositionSnapshots(AsterPositionSnapshotQuery query);

    /**
     * @brief 整批保存已完成查询的分币种资金快照，不重算柜台金额或跨币种求和。
     *
     * @param snapshots 要保存的业务对象集合。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveFundSnapshots(std::vector<AsterFundSnapshot> snapshots);

    /**
     * @brief 按本地账户、币种和左闭右开的快照时间范围分页查询资金快照。
     *
     * @param query 已设置的查询条件，按值保存。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterFundSnapshot>> queryFundSnapshots(AsterFundSnapshotQuery query);

    /**
     * @brief 清理指定交易日的 Tick，调用方须先确认必要 K 线已持久化。
     *
     * @param tradingDay 要清理的业务交易日。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> clearTicks(AsterDate tradingDay);

    /**
     * @brief 按本地成交和委托编号补齐成交关联，不修改成交事实或重复入账。
     *
     * @param trade 使用本地成交编号和本地委托编号。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> linkTradeOrder(AsterTrade trade);

    /**
     * @brief 保存完整结算单，重复键保留首次内容及接收时间，内容差异由调用流程核对。
     *
     * @param settlement 完整结算单，保留文本格式。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveSettlement(AsterSettlement settlement);

    /**
     * @brief 按本地账户、币种及交易日范围分页查询完整结算单，仅供授权调用方使用。
     *
     * @param query 账户、币种、日期范围及分页条件。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterSettlement>> querySettlements(AsterSettlementQuery query);

    /**
     * @brief 按账单身份保存明确的柜台确认日期和时刻，不向柜台发送确认请求。
     *
     * @param settlement 只使用账单身份及明确确认日期时刻。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> updateSettlementConfirmation(AsterSettlement settlement);

private:
    /**
     * @brief 在所属线程按启动、运行和停止流程更新状态，仅在状态变化时同步广播。
     *
     * @param state 新的引擎状态。
     * @param error 状态变化附带的错误，省略时表示没有错误。
     *
     * @throws std::logic_error 调用线程不符或状态转换非法。
     */
    void setState(Aster::EngineState state, const AsterError& error = AsterError());

    /**
     * @brief 通过现有系统消息事件广播操作错误。
     *
     * @param message 不含敏感信息的错误说明。
     */
    void error(const std::string& message) const;

    /**
     * @brief 查询当前选用账户并广播账户变化，整个流程计入在途操作；查询失败不自动重试。
     * @note 仅在所属线程、引擎处于 Running 且账户编号非零时调用。停止后不再发布账户变化。
     *
     * @param accountId 本次查询的账户编号，按值保存在协程中。
     */
    drogon::AsyncTask queryActiveAccount(std::int64_t accountId);

public:
    /**
     * @brief 处理应用启停事件，其余事件交给对象基类分发。
     *
     * @param event 当前分发期间借用的事件。
     *
     * @return 已识别的事件返回真，其余事件返回对象基类的处理结果。
     */
    bool event(AsterEvent* event) override;

private:
    AsterDataEngine(const AsterDataEngine&) = delete;
    AsterDataEngine& operator=(const AsterDataEngine&) = delete;
    AsterDataEngine(AsterDataEngine&&) = delete;
    AsterDataEngine& operator=(AsterDataEngine&&) = delete;

private:
    Aster::EngineState m_state; ///< 所属线程维护的生命周期状态。

    std::shared_ptr<drogon::orm::DbClient> m_database; ///< 引擎统一持有的客户端，停止时保留至析构或下次启动。
    std::atomic_size_t m_pendingOperations; ///< 已接收但尚未完成收尾的操作数量。
};
