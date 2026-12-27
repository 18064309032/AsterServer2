# AsterTdApi 交易接口

[架构设计](架构设计.md) · [接口声明](../src/astertdapi.h) · [请求实现](../src/astertdapi.cpp) · [交易配置](../src/astertdconfig.h)

## 当前实现

`AsterTdApi` 负责 SDK 生命周期、请求编号、参数转换与同步提交。对象持有 SDK 指针、交易配置和请求编号，向 CTP 注册自身并重写仓库 SDK 的全部 155 个原生回调。调用返回的 `AsterError` 只能判断本次提交结果，无法据此确认登录成功、报单受理或成交。

| 操作 | 调用方式及边界 |
|---|---|
| 初始化 | `init(address)` 使用单个前置，`init(config)` 使用完整配置。注册 SPI、前置或名字服务器，订阅公私有流后启动 SDK |
| 查询接口 | `isInitialized()` 检查是否持有实例，`frontInfo()` 返回前置信息，`version()` 查询 SDK 版本 |
| 认证 | `authenticate()` 使用接入配置中的认证字段。配置取自 `custom_config.trade`，普通登录前需提供认证所需的账户信息 |
| 普通登录 | `login(userId, password)` 按次传入账户和密码，提交成功后记录账户，密码不作为成员保存 |
| 验证登录 | `loginWithCaptcha()`、`loginWithSms()`、`loginWithOtp()` 按次传入验证码、短信码或动态口令 |
| 业务请求 | 查询、报撤单、报价、期权、组合及银期业务按对应方法提交。参数对象及签名见接口声明 |
| 退出 | `logout()` 提交登出请求，`release()` 注销 SPI 并释放实例 |

## 接收交易回报

构造接口时传入事件引擎。接收方在主线程订阅所需的[交易接入事件](../src/events/trade/astertdevent.h)，再启动接口。停止时先关闭回调源，再退订。未订阅的事件不会入队，退订会使旧订阅的排队任务失效。行情接口仍采用原有定向投递。

```cpp
AsterTdApi api(&engine);
const bool subscribed = engine.subscribe(&receiver, &Receiver::onOrder);
```

上例中处理函数的签名为 `void Receiver::onOrder(const AsterTd::RtnOrderEvent& event)`。只有订阅成功后才能按流程启动。委托查询使用 `AsterTd::RspQryOrderEvent`，与实时通知独立订阅。交易引擎核对后再发布 `AsterOrderEvent`。

- 每个原生回调的事件名由去掉 On 的函数名加 Event 构成。所有类型共用一个模板。记录、错误、请求号和结束标志分别通过 `record()`、`error()`、`requestId()` 和 `isLast()` 获取。
- `hasRecord()` 表示事件是否携带记录或标量。即使最后一条为空，也要结束查询。认证、登出和通用错误只传响应元数据。无请求号的通知不参与请求匹配。
- [扩展回报](../src/astertdrecords.h)按值保存柜台字段。合约编码保持原始值。交易引擎负责合约映射和会话核对。结算单按原始字节分片传递。
- 事件不携带密码、摘要、监管密钥、令牌原文、银行账号和个人证件号码。监管相关回报只用于识别请求或通知，不提供凭据提取功能。账户及资金等回报仅供服务内部订阅，不直接向客户端转发。

## 目标接入流程

交易由用户主动开启。计划由 `AsterTradeEngine` 持有交易 API，按异步回报推进认证、登录、结算确认和账户同步。交易引擎负责核对请求与回报、维护委托及持仓并发布业务事件。行情引擎独立运行。

[离线回调测试](../tests/astertdapicallbacktest.cpp)从工作线程触发 155 个回调，检查主循环中的事件类型、顺序、数据及订阅清理。测试不初始化柜台。测试运行、柜台联调和实盘流程仍待验证。
