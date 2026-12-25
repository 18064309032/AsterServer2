# AsterTdApi 交易接口

[架构设计](架构设计.md) · [接口声明](../src/astertdapi.h) · [请求实现](../src/astertdapi.cpp) · [交易配置](../src/astertdconfig.h)

## 当前实现

`AsterTdApi` 负责 SDK 生命周期、请求编号、参数转换与同步提交。对象持有 SDK 指针、交易配置和请求编号。当前已注册原生 SPI，尚未重写交易回报回调。调用返回的 `AsterError` 只能判断本次提交结果，无法据此确认登录成功、报单受理或成交。

| 操作 | 调用方式及边界 |
|---|---|
| 初始化 | `init(address)` 使用单个前置，`init(config)` 使用完整配置。注册 SPI、前置或名字服务器，订阅公私有流后启动 SDK |
| 查询接口 | `isInitialized()` 检查是否持有实例，`frontInfo()` 返回前置信息，`version()` 查询 SDK 版本 |
| 认证 | `authenticate()` 使用接入配置中的认证字段。配置取自 `custom_config.trade`，普通登录前需提供认证所需的账户信息 |
| 普通登录 | `login(userId, password)` 按次传入账户和密码，提交成功后记录账户，密码不作为成员保存 |
| 验证登录 | `loginWithCaptcha()`、`loginWithSms()`、`loginWithOtp()` 按次传入验证码、短信码或动态口令 |
| 业务请求 | 查询、报撤单、报价、期权、组合及银期业务按对应方法提交。参数对象及签名见接口声明 |
| 退出 | `logout()` 提交登出请求，`release()` 注销 SPI 并释放实例 |

## 目标接入流程

交易由用户主动开启。计划由 `AsterTradeEngine` 持有交易 API，按异步回报推进认证、登录、结算确认和账户同步。交易引擎负责核对请求与回报、维护委托及持仓并发布业务事件。行情引擎独立运行。

当前离线测试覆盖配置和请求参数对象。交易回报、柜台联调和实盘流程仍待验证。
