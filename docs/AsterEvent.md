# AsterEvent 事件与投递

[架构设计](架构设计.md) · [行情接入](AsterMdApi.md) · [事件引擎](../src/astereventengine.h) · [具体事件](../src/events/)

## 广播业务变化

事件派生自 [AsterEvent](../src/asterevent.h)。订阅按回调参数的具体类型匹配，类别和名称只用于识别及展示。完整事件清单和发布方见[架构设计第 4 节](架构设计.md)。

```cpp
eventEngine->subscribe(this, &Receiver::onTick);
eventEngine->post(AsterTickEvent(tick));
eventEngine->unsubscribe<AsterTickEvent>(this);
```

接收方法签名为 `void onTick(const AsterTickEvent& event)`。事件按值保存业务快照，接收方在回调期间借用快照。退订会使排队中尚未派发的旧订阅失效。若在同一段代码中按上例连续执行三行，接收方不会收到该次通知。

## 定向调用

- 已知对象时使用 `post(object, method, args...)`。行情 SDK 回调经 [AsterMdSpi](../src/astermdspi.h) 交给指定接收方，主循环执行已入队的通知，停止或重启接口不会撤销它们。
- 已注册唯一对象时使用 `post(method, args...)`。例如 `eventEngine->post(&AsterMarketEngine::onMarketLoaded, market)` 返回是否入队，调用方应检查返回值。

两种调用都借用目标对象。注销和退订不会撤销已经排队的指定调用。事件引擎的生命周期须覆盖业务对象，业务对象须存活到所有指定调用结束。

## 行情边界

行情引擎清洗原始行情后发布 `AsterTickEvent`。K 线开始、更新和完成共用 `AsterBarEvent`，以 `event.bar().isCompleted()` 判断完成状态，同一合约和周期按起始时间区分不同 K 线。历史查询结果只返回请求方。

## 市场状态事件

| 事件 | 表达的状态 |
|---|---|
| `AsterCtpStateEvent` | 行情或交易接口连接、登录等会话状态 |
| `AsterMarketStateEvent` | 交易日历和品种交易时段确定的 `AsterMarket::State` |
| `AsterInstrumentStatusEvent` | 柜台返回的合约状态 |

`timestamp()` 记录事件创建时间，`effectiveTime()` 记录市场状态生效时间。首次发布状态时使用查询时刻。定时器延迟时，收线以原定生效时间为准。详见[行情接入](AsterMdApi.md)。

## 生命周期

主循环启动后广播 `AsterStartEvent`。运行中首次处理退出请求时派发 `AsterStopEvent`。需要异步等待的业务收尾应在退出主循环前完成。
