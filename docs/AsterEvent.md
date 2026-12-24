# AsterEvent 事件设计

[架构设计](架构设计.md) · [行情接入](AsterMdApi.md)

应用按静态事件标识订阅，回调直接接收业务参数。目前共有 46 个标识。

## 1　调用方式

```cpp
asterApp.subscribe(AsterEvent::MdTickReceived, this, &AsterMarketEngine::onTickReceived);
asterApp.publish(AsterEvent::MdTickReceived, std::move(tick));

// 行情引擎补齐合约信息并完成校验后发布
asterApp.post(AsterEvent::TickReceived, normalizedTick);

asterApp.unsubscribe(AsterEvent::MdTickReceived, this);
asterApp.unsubscribe(this);
```

行情引擎只订阅原始行情。指标、策略、推送等引擎按需订阅标准行情。两条通道共用 AsterTick，避免行情引擎再次消费自己的输出。

```cpp
asterApp.subscribe(AsterEvent::MdSubscribed, this, &AsterMarketEngine::onSubscribed);
asterApp.publish(AsterEvent::MdSubscribed, code, error, isLast);

void AsterMarketEngine::onSubscribed(
    const std::string& code, const AsterError& error, bool isLast);
```

四种订退响应可独立订阅。需要区分操作时分别绑定回调，共享的处理逻辑可以在引擎内部复用。

## 2　头文件与事件清单

目标文件为 `src/asterevent.h`。AsterEventKey 用模板参数记录负载签名，AsterEvent 集中声明静态常量。两者均无普通成员变量、受保护接口或运行时业务逻辑。以下为声明草案，构造权限见第 5 节。

```cpp
#pragma once

#include <string>

class AsterAccount;
class AsterCommissionRate;
class AsterDate;
class AsterExchange;
class AsterInstrument;
class AsterInvestor;
class AsterMarginRate;
class AsterOrder;
class AsterPosition;
class AsterPositionDetail;
class AsterProduct;
class AsterTrade;
class AsterBar;
class AsterError;
class AsterMarket;
class AsterMulticastInstrument;
class AsterTick;

template<typename... Args>
class AsterEventKey
{
public:
    constexpr AsterEventKey() noexcept = default;
    AsterEventKey(const AsterEventKey&) = delete;
    AsterEventKey& operator=(const AsterEventKey&) = delete;
    AsterEventKey(AsterEventKey&&) = delete;
    AsterEventKey& operator=(AsterEventKey&&) = delete;
};

class AsterEvent
{
public:
    inline static constexpr AsterEventKey<AsterMarket> MarketLoaded{}; ///< 完整市场基础资料已加载。
    inline static constexpr AsterEventKey<> MdConnected{}; ///< 行情前置已连接，尚需登录。
    inline static constexpr AsterEventKey<int> MdDisconnected{}; ///< 行情前置已断开，携带断开原因。
    inline static constexpr AsterEventKey<int> MdHeartbeatWarning{}; ///< 行情心跳告警，携带距上次接收数据的秒数。
    inline static constexpr AsterEventKey<AsterError> MdLoginFinished{}; ///< 行情登录结果，包含登录失败。
    inline static constexpr AsterEventKey<AsterError> MdLogoutFinished{}; ///< 行情登出结果。
    /// 组播合约快照、结果、请求编号、是否最后一条。
    inline static constexpr AsterEventKey<AsterMulticastInstrument, AsterError, int, bool> MdMulticastInstrumentQueried{};

    inline static constexpr AsterEventKey<std::string, AsterError, bool> MdSubscribed{}; ///< 行情订阅响应，依次为原生合约编码、结果、是否最后一条。
    inline static constexpr AsterEventKey<std::string, AsterError, bool> MdUnsubscribed{}; ///< 行情退订响应，依次为原生合约编码、结果、是否最后一条。
    inline static constexpr AsterEventKey<std::string, AsterError, bool> MdForQuoteSubscribed{}; ///< 询价订阅响应，依次为原生合约编码、结果、是否最后一条。
    inline static constexpr AsterEventKey<std::string, AsterError, bool> MdForQuoteUnsubscribed{}; ///< 询价退订响应，依次为原生合约编码、结果、是否最后一条。
    inline static constexpr AsterEventKey<std::string> MdForQuoteReceived{}; ///< 收到询价通知，携带原生合约编码。
    inline static constexpr AsterEventKey<AsterError, int, bool> MdError{}; ///< 行情错误，依次为错误、请求编号、是否最后一条。

    inline static constexpr AsterEventKey<AsterTick> MdTickReceived{}; ///< 柜台原始行情快照。
    inline static constexpr AsterEventKey<AsterTick> TickReceived{}; ///< 行情引擎处理后的标准行情快照。

    inline static constexpr AsterEventKey<AsterBar> BarStarted{}; ///< K 线开始时的快照。
    inline static constexpr AsterEventKey<AsterBar> BarUpdated{}; ///< K 线更新后的快照。
    inline static constexpr AsterEventKey<AsterBar> BarCompleted{}; ///< K 线完成时的快照。

    inline static constexpr AsterEventKey<> TdConnected{}; ///< 连接成功。
    inline static constexpr AsterEventKey<int> TdDisconnected{}; ///< 断线原因。
    inline static constexpr AsterEventKey<int> TdHeartbeatWarning{}; ///< 心跳超时秒数。
    inline static constexpr AsterEventKey<AsterError> TdAuthenticationFinished{}; ///< 认证结果。
    inline static constexpr AsterEventKey<AsterError> TdLoginFinished{}; ///< 登录结果。
    inline static constexpr AsterEventKey<AsterError> TdLogoutFinished{}; ///< 登出结果。
    inline static constexpr AsterEventKey<AsterError> TdPasswordUpdated{}; ///< 修改交易密码结果。
    inline static constexpr AsterEventKey<AsterError> TdSettlementConfirmed{}; ///< 确认结算结果。
    inline static constexpr AsterEventKey<AsterError, int, bool> TdError{}; ///< 错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<AsterExchange, AsterError, int, bool> TdExchangeQueried{}; ///< 交易所、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<AsterProduct, AsterError, int, bool> TdProductQueried{}; ///< 品种、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<AsterInstrument, AsterError, int, bool> TdInstrumentQueried{}; ///< 合约、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<AsterInvestor, AsterError, int, bool> TdInvestorQueried{}; ///< 投资者、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<AsterAccount, AsterError, int, bool> TdAccountQueried{}; ///< 资金账户、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<AsterPosition, AsterError, int, bool> TdPositionQueried{}; ///< 持仓、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<AsterPositionDetail, AsterError, int, bool> TdPositionDetailQueried{}; ///< 持仓明细、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<AsterOrder, AsterError, int, bool> TdOrderQueried{}; ///< 委托、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<AsterTrade, AsterError, int, bool> TdTradeQueried{}; ///< 成交、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<AsterMarginRate, AsterError, int, bool> TdMarginRateQueried{}; ///< 保证金率、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<AsterCommissionRate, AsterError, int, bool> TdCommissionRateQueried{}; ///< 手续费率、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<std::string, AsterError, int, bool> TdSettlementInfoQueried{}; ///< 结算单、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<AsterDate, AsterError, int, bool> TdSettlementConfirmationQueried{}; ///< 结算确认记录、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<int, AsterError, int, bool> TdMaxOrderVolumeQueried{}; ///< 最大报单数量、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<AsterOrder> TdOrderReceived{}; ///< 柜台委托回报。
    inline static constexpr AsterEventKey<AsterTrade> TdTradeReceived{}; ///< 柜台成交回报。
    inline static constexpr AsterEventKey<std::string, AsterError, int> TdOrderInsertFailed{}; ///< 报单引用、错误、请求编号。
    inline static constexpr AsterEventKey<int, AsterError, int> TdOrderActionFailed{}; ///< 操作引用、错误、请求编号。
    inline static constexpr AsterEventKey<std::string, std::string, std::string> TdInstrumentStatusChanged{}; ///< 交易所、原生合约编码、柜台状态代码。

private:
    AsterEvent() = delete;
    AsterEvent(const AsterEvent&) = delete;
    AsterEvent& operator=(const AsterEvent&) = delete;
    AsterEvent(AsterEvent&&) = delete;
    AsterEvent& operator=(AsterEvent&&) = delete;
};
```

| 事件 | 参数含义，按声明顺序 |
|---|---|
| MarketLoaded | 完整市场资料快照，初始化和更新共用，只在整批成功后投递 |
| MdConnected | 前置连接成功，无参数。登录结果另行通知 |
| MdDisconnected / MdHeartbeatWarning | 断开原因 / 距上次接收数据的秒数 |
| MdLoginFinished | 登录结果，含失败 |
| MdLogoutFinished | 登出结果，含失败 |
| MdMulticastInstrumentQueried | 组播合约快照、结果、请求编号、是否最后一条 |
| 四种订退响应 | 原生合约编码、操作结果、是否最后一条。事件名表示收到响应，成功与否看 error |
| MdForQuoteReceived | 原生合约编码 |
| MdError | 错误、请求编号、是否最后一条。原先省略后两项的调用显式传入 0 和 true |
| MdTickReceived / TickReceived | 柜台原始快照 / 标准化快照 |
| BarStarted / BarUpdated / BarCompleted | 新建、更新、完成时的 K 线快照 |

### 交易接口的事件约定

- AsterTdApi 启动后只连接。上层显式发起认证、登录、查询和交易操作。重连后重新登录，公共流和私有流均使用 QUICK 模式，历史委托和成交需主动查询核对。
- 会话操作和查询共用一个在途请求。查询事件依次携带数据、错误、请求编号和结束标志。空结果允许以默认值结束。结算单分片拼接后再转码。整批合约查询成功后才提交编码映射。
- 启动后接收 MarketLoaded，或通过查询期货合约建立编码映射。缺少映射时拒绝报撤单，无法匹配的委托和成交回报通过 TdError 报告。
- 报撤单提交成功只表示柜台接口受理请求。失败事件携带报单引用或操作引用、错误和请求编号。委托状态和成交分别由 TdOrderReceived、TdTradeReceived 通知。凭据不进入事件。

## 3　AsterApplication 目标接口

```cpp
template<typename... Args, typename T, typename... Params>
bool subscribe(const AsterEventKey<Args...>& event,
               T* object, void (T::*method)(Params...));

template<typename... Args, typename T>
bool unsubscribe(const AsterEventKey<Args...>& event, T* object);

std::size_t unsubscribe(const void* object);

template<typename... Args, typename... Values>
void post(const AsterEventKey<Args...>& event, Values&&... values);
```

- 同一对象对同一标识只注册一次，重复订阅返回 false。单项退订返回是否移除，全部退订返回移除数量。
- 上述签名省略约束。实现须在编译期检查参数数量和逐项类型。投递时去除顶层 cv 和引用后精确匹配，回调允许按值或常量左值引用接收，拒绝可写引用及隐式数值转换。
- post(event, ...) 异步广播事件。无订阅者时直接返回，不保证订阅者执行顺序。报单、撤单等执行请求须单独解决唯一执行者、关联、超时及重启核对。send 和 request 仍为候选接口。

## 4　派发与所有权

- post(session, task) 向主循环排队，任务只借用接收对象。主线程在接收对象销毁前结束会话，已失效的任务不会执行。
- publish(event, ...) 在主线程同步通知当时的订阅者。AsterMdApi 在同一条主循环任务中先确认会话并更新状态，再发布结果，避免后续断线抢先改变状态。订阅者可以在回调中停止引擎。
- 以下流程描述异步事件广播。

1. 主线程建立订阅。建议按静态常量地址查找通道，同一负载的不同标识拥有独立订阅表。仅按负载类型查找会混淆三个 Bar 事件。
2. 允许跨线程投递。取得订阅快照后，将参数按值复制或移动到本次投递持有的 std::tuple 中。不得保存 SDK 指针或调用栈引用。
3. 复用应用主循环。派发前检查订阅是否仍有效，通过 std::apply 展开只读参数，使用 std::invoke 调用成员函数。多个接收者共享本次快照。
4. 退订后跳过尚未执行的旧订阅，重新订阅不能收到旧队列中的通知。退订无法中断已开始的回调。接收对象由所属模块持有，销毁前须在主循环协调退订并等待在途访问结束。

## 5　迁移与待确认项

- **标识生命周期**　地址只在进程内使用，不可写入数据库或网络协议。公开构造允许创建局部标识，禁止复制仍不足以保证静态寿命。实施前在私有构造并授权 AsterEvent 与编译期唯一标识方案之间定稿。
- **单次投递信息**　静态标识无法表达每次投递的编号、时间、耗时或过期状态。拟取消旧事件实例的计时和比较接口，迁移前核对使用点。监控需要时在投递层采集，业务关联仍使用独立请求号或序号。
- **失败处理**　实现前明确入队失败、回调异常及停机时剩余通知的处置。交易凭据禁止广播。

## 6　验收

- 无参数、单参数、多参数均正确派发。错误类型、数量、可写引用在编译期拒绝。
- 三个 Bar 通道、两种 Tick 通道、四种订退响应互不串发。登录失败和分段响应保留完整参数。
- 验证多接收者、重复订阅、单项和全部退订、无人订阅、排队后退订再订阅。
- 从其他线程投递临时对象，确认主循环接收有效快照。验证接收者停止和销毁时无悬空访问。
