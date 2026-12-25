# AsterMdApi 行情接入

AsterMarketEngine 借用 AsterEventEngine，独占 AsterMdApi 和 AsterMarket。收到 `AsterStartEvent` 后从 `custom_config.market` 构造 `AsterMdConfig` 并调用 `init()`。失败时发布 `AsterMarketErrorEvent`，成功后按已加载的交易日历安排市场状态调度。收到 `AsterStopEvent` 后取消定时器、调用 `release()` 并清空会话订阅状态。通过 `market()` 只读访问市场。行情登录不授予交易权限。行情引擎负责连接、登录和订退。登录和资料就绪后，按登录交易日订阅挂牌且未到期的合约。重连登录后恢复订阅，资料更新时仅调整差异。

## 市场资料

行情引擎注册后，资料提供方通过 `post(&AsterMarketEngine::onMarketLoaded, market)` 定向投递整批校验通过的市场资料。初始加载与客户端授权后的更新使用相同入口。失败或部分完成时不投递。引擎保留匹配合约的行情缓存，交易时段或日历改变时重建对应的 K 线构建器。

## 市场状态与 K 线

1. 行情接口初始化成功且资料就绪后，行情引擎发布每个品种的初始状态。资料可以先于启动到达。运行中替换资料时取消旧定时器，比较新旧资料在同一时刻的状态，发布新增或状态改变的品种。
2. `AsterTradingHours::dayStart()` 获取最早日盘开盘时间。`sessions()` 根据交易日的夜盘日期和交易所时区生成按时间排序的左闭右开区间。周一交易日的夜盘可以从周五延续到周六凌晨。
3. `AsterMarket::nextStateChange(now)` 返回最近变化时间及同时变化的品种编码。没有后续变化时返回无效时间和空列表，行情引擎等待资料更新。
4. 全市场共用一个 `runAfter()`。任务按值保存生效时间和品种编码，到期才创建事件。若主循环延迟，按原定生效时间继续查找下一次变化，逐个补发跨过的边界。
5. 正常交易中由 Tick 推进 K 线。收到 `Break` 或 `Closed` 时，行情引擎对该品种的构建器调用 `finish(event.effectiveTime())`。只发布已到期的完成线，午休不会提前结束日线。盘中没有新 Tick 时，已到期的线等到下一笔有效 Tick 或休闭市事件才完成，不生成空线。

## 会话

- 在主线程使用 `AsterMdApi(eventEngine, this)` 构造，事件引擎和接收方必须覆盖排队任务的执行期。单前置调用 `init(address)`，完整配置调用 `init(config)`。`isInitialized()` 表示已持有 SDK 实例，连接和登录结果由回调确认。AsterMdConfig 按值保存地址、流文件目录、组播开关及可选的名字服务器和 AsterFensUserInfo。启动后可修改或销毁调用方配置，重新启动需重新传入配置。
- 至少提供一个有效前置，所有前置使用相同协议，由前置协议决定是否启用 UDP。直接接入时按去重后的配置顺序逐个调用 RegisterFront，全部注册后只调用一次 Init。注册顺序不保证实际连接或切换顺序。
- 配置名字服务器时只调用 RegisterNameServer 和可选的 RegisterFensUserInfo，不注册直接前置。未配置名字服务器时不能提供 FENS 信息。启动成功只表示初始化已发起，收到 AsterMdSpi::onConnected 后才能登录。
- 首次连接或重连成功时，行情接口定向投递 AsterMdSpi::onConnected。AsterMarketEngine 收到回调后调用无参数 login，使用空凭据登录。登录失败后可以显式调用 login 重试。logout 成功后保留连接并清空交易日，`release()` 释放 SDK。
- 单个或批量行情、询价订退直接调用对应的 CTP 接口。同步返回值表示提交结果，异步结果见[回调接口](../src/astermdspi.h)。
- `AsterMdSpi::onMulticastInstrumentQueried` 依次传递合约快照、错误、请求编号和结束标记。

## 线程与会话

实例接口由主线程串行调用。SDK 回调复制必要字段并投递到主循环，异步结果交给指定的 [AsterMdSpi](../src/astermdspi.h) 接收方。

停止时先注销 SPI 并释放 SDK。已通过 `AsterEventEngine::post` 投递的回调仍会在原接收方执行。接收方须存活到队列处理完毕，重启时应注意旧回调可能在新会话启动后到达。

## 行情数据

五档行情保留原生合约编码，无效日期时间保持无效，非有限值和 CTP 浮点缺省值转换为 NaN。AsterMarketEngine 负责合约映射、行情清洗及 K 线处理。

[接口声明](../src/astermdapi.h) · [架构设计](架构设计.md) · [历史合并方案](AsterCtpEngine.md)
