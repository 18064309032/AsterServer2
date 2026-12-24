# AsterCtpEngine 柜台引擎设计稿

[架构设计](架构设计.md) · [产品需求](需求文档.md)

**状态：待审阅，未实施。** 本稿回调签名和流程沿用旧事件类。行情通知迁移以[事件设计](AsterEvent.md)为准，交易请求接口仍待定。 下列签名覆盖目标接口。第一阶段只接入已有 AsterMdApi。交易端 AsterTdApi、交易会话状态、请求与结果事件尚未实现，相关声明为第二阶段提案。第一阶段不提供空实现。

## 1　典型调用与职责

```cpp
// AsterServer 在所有必要接收者就绪后启动行情。
const AsterError error = m_ctpEngine.start(marketAddress);
if (error)
{
    return error;
}

// 用户明确开启交易后，服务端在独立的请求处理中调用。
return m_ctpEngine.openTrading(traderAddress, brokerId, userId, password);
```

柜台引擎管理行情与交易两路连接，调用其持有的 API。行情按服务生命周期运行，交易由用户主动开启。同一进程只允许一个活动柜台引擎。行情引擎决定订阅哪些合约，交易引擎负责交易请求归属、防重与风控流程，账户引擎负责核对。柜台引擎不缓存 K 线、管理策略或决定交易是否获准。

## 2　完整目标接口

```cpp
class AsterCtpEngine
{
public:
    AsterCtpEngine();
    ~AsterCtpEngine();

private:
    void onMarketConnected(const AsterMdConnectedEvent& event);
    void onMarketDisconnected(const AsterMdDisconnectedEvent& event);
    void onMarketResponse(const AsterMdSubscribeEvent& event);
    void onMarketRequest(const AsterMdRequestEvent& event);

    void onQueryRequest(const AsterCtpQueryEvent& event);
    void onSettlementRequest(const AsterCtpSettlementEvent& event);
    void onOrderRequest(const AsterCtpOrderEvent& event);
    void onCancelRequest(const AsterCtpCancelEvent& event);

public:
    AsterError start(const std::string& marketAddress);
    void stop();
    bool isRunning() const noexcept;

    Aster::CtpState marketState() const noexcept;
    bool isMarketConnected() const noexcept;
    bool isMarketLoggedIn() const noexcept;
    AsterDate marketTradingDate() const noexcept;

    AsterError openTrading(const std::string& traderAddress,
                           const std::string& brokerId,
                           const std::string& userId,
                           const std::string& password);
    AsterError closeTrading();

    Aster::TraderState traderState() const noexcept;
    bool isTraderConnected() const noexcept;
    bool isTraderLoggedIn() const noexcept;
    AsterDate traderTradingDate() const noexcept;

private:
    AsterCtpEngine(const AsterCtpEngine&) = delete;
    AsterCtpEngine& operator=(const AsterCtpEngine&) = delete;
    AsterCtpEngine(AsterCtpEngine&&) = delete;
    AsterCtpEngine& operator=(AsterCtpEngine&&) = delete;

private:
    AsterMdApi m_mdApi;
    AsterTdApi m_tdApi;
    bool m_running;
    std::uint64_t m_pendingSubscriptionId;
};
```

第一阶段包括构造、析构、启停、行情状态查询、前四个回调、行情订退批次编号及禁用复制移动。AsterMdRequestEvent 为拟新增的跨引擎请求。其余回调、交易接口与 m_tdApi 待交易接入阶段实现。拟新增的 Aster::TraderState 需要能区分未连接、连接中、已连接、认证中、已认证、登录中和已登录。现有 CtpState 尚未覆盖交易认证。认证参数来源见下方待定项。

| 接口 | 返回值与失败语义 |
|---|---|
| start | 仅在应用主线程调用。重复启动、订阅冲突、地址错误或 SDK 初始化失败返回 AsterError 并回滚。成功仅表示行情会话已启动。 |
| stop | 主线程幂等停止。服务应先完成业务停机协调。停止接单，关闭交易和行情，注销订阅。 |
| isRunning | 表示引擎已启动。意外断线等待重连时仍为真。 |
| marketState / traderState | 各自读取所属 API 的实时连接状态，互不覆盖。 |
| isMarketConnected / isTraderConnected | 网络已连接，可能仍在登录或认证。 |
| isMarketLoggedIn / isTraderLoggedIn | 对应会话已登录。交易登录不能替代账户同步、结算和风控准入。 |
| marketTradingDate / traderTradingDate | 各自返回已登录会话的交易日，未登录时返回无效日期。 |
| openTrading | 仅已认证服务入口使用。引擎未运行、已有会话、参数无效或启动失败时返回错误。成功仅表示开始连接。最终结果异步通知。 |
| closeTrading | 用户主动关闭，服务先检查业务准入。已关闭则成功。未完成必要协调时拒绝关闭。主动关闭后清除凭据并停止重登，不影响行情。 |

不公开绕过风控的直接报单入口。服务调用交易引擎提交手动订单。其他引擎按事件契约申请订阅、查询、报单和撤单。

## 3　受保护接口与私有行为

无受保护接口、友元、虚回调和静态辅助函数。SDK 的 SPI 留在各自的 API 内部。事件由应用主线程派发，不依赖不同订阅者的执行顺序。

| 私有回调 | 输入、行为与结果 |
|---|---|
| onMarketConnected | 仅在当前行情会话已连接且尚未登录时调用 m_mdApi.login()。同步失败由引擎投递一次登录失败结果。 |
| onMarketDisconnected | 结束旧连接上的在途批次并报告中断，重新登录后由行情引擎重建目标订阅。原始连接及登录结果不重复广播。 |
| onMarketResponse | 核对当前会话的逐条订退结果，在最后一条结束在途批次。批次结束不代表每个合约均成功。 |
| onMarketRequest | 接收操作、原生合约编码集合及关联编号。调用行情或询价的订阅、退订接口。提交失败返回关联错误，成功后等待柜台逐条响应。 |
| onQueryRequest | 校验交易会话及查询编号，提交资料、账户、持仓、明细、委托、成交、费率或结算查询。分段回报按请求关联，最后一条结束该批。 |
| onSettlementRequest | 仅按已确认的结算业务规则提交明确的确认请求，查询行为不触发确认。 |
| onOrderRequest | 仅消费交易引擎已获准提交的请求，核对会话和原生合约，向交易 API 提交一次。 |
| onCancelRequest | 使用对应委托标识和有效会话提交撤单，实际结果以委托回报及核对为准。 |

## 4　成员、所有权与线程

| 成员 | 初始值、读写方及有效期 |
|---|---|
| m_mdApi | 默认未连接。引擎独占至析构。API 自己持有前置地址并维护登录状态、请求号和交易日。 |
| m_tdApi | 拟默认未连接。交易会话负责交易认证、重连、会话代次和凭据的内存生命周期。认证参数另行确认，不在事件中携带密码。 |
| m_running | 初始 false，仅主线程启停流程修改，不重复保存 API 的连接状态。 |
| m_pendingSubscriptionId | 初始 0 表示空闲。主线程记录唯一在途批次的非零业务请求号，收到最后响应、明确提交失败、断线或停止时清零。 |

AsterServer 按值持有引擎。应用必须先创建、后销毁。引擎停止时先禁止接收新操作，停止 API 回调源，再由主线程退订。析构调用 stop()。API 与 SDK 之间的指针不能进入事件负载。交易 API 的凭据仅供当前交易会话使用，主动关闭、登录凭据无效、启动失败或进程退出时清理。

## 5　核心路径与实现前提

```text
start(address)
  校验未启动，逐项注册本阶段所需回调
  注册失败 → 撤销本次已建立的订阅并返回错误
  m_mdApi.connect(address)
  失败 → 释放已取得资源、退订、返回错误
  成功 → m_running = true，等待主循环派发连接通知

行情启动或重连
  连接事件 → 核对会话状态 → 提交无凭据行情登录
  登录结果 + 基础资料就绪 → 行情引擎投递目标订阅请求
  柜台引擎 → 调用 m_mdApi → SDK 响应转换为 AsterMdSubscribeEvent
  原始行情 → API 直接投递 AsterTickEvent → 行情引擎处理

openTrading(...)
  校验授权入口、引擎运行、无活动交易会话
  交易 API 接管本次凭据 → 连接 → 认证 → 登录
  登录结果 → 账户、交易等引擎重建状态 → 另行确认交易准入
  意外断开 → 会话失效、暂停自动交易 → 重新认证登录并核对
  主动关闭 → 停止重登并清除凭据，行情继续

stop()
  如果未运行则返回
  m_running = false → 停止交易会话 → 停止行情会话
  清除在途批次编号 → asterApp.unsubscribe(this)
```

**落地前必须核实的限制**

1. 现有行情订退响应只有操作、原生合约编码、错误和结束标记，没有可用的业务请求号。本稿约定每个会话同一时刻只允许一批在途订退，重叠请求返回忙。超时结果未知时先核对，不能猜测关联。API 逐条回报供行情引擎更新实际订阅集合，柜台引擎用在途编号发布批次结束或中断通知。
2. 现有连接和行情事件不带会话代次。退订可以跳过旧订阅的待派发回调，但不能过滤同一订阅内重连前的旧通知。需在 API 边界确定会话标识及过期过滤方案，单靠当前连接状态不足以解决。
3. 现有 post() 是无返回值的广播。交易请求落地前须验证唯一执行者、受理结果、防重、请求与柜台编号映射、在途核对和停止流程。柜台只处理已准入的执行命令，不能把普通策略信号当成报单指令。
4. 交易认证参数的配置来源、主动关闭条件、跨日结算确认、查询节流和失败恢复均待确认。5 分钟仅用于判断策略恢复是否需要人工确认，不决定柜台是否重连。

## 6　调用复核与测试计划

服务按第 1 节启动。关闭交易时调用 m_ctpEngine.closeTrading() 并检查返回值，停止服务时调用 m_ctpEngine.stop()。其他引擎只订阅事件。

- 重复启动返回错误且不影响已有会话。部分订阅失败、连接失败后能够重新启动。
- 不提供交易凭据也能完成行情登录。登录后资料尚未到达及相反顺序均只订阅一次。
- 模拟工作线程回报，验证原始 Tick 仅传递一次，订退失败和最后响应可辨别，旧会话事件不污染新会话。
- 关闭交易不影响行情。主动断开不重登，意外断开核对后再决定策略恢复。检查广播、日志、数据库无密码。
- 重复停止、停机在途请求、接收者销毁、两路重连互不干扰均需验证。这里列出的是拟验收行为，尚未运行引擎测试。
