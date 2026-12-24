# AsterEvent 事件设计

[架构设计](架构设计.md) · [柜台引擎设计稿](AsterCtpEngine.md)

**状态为设计稿，尚未实施。** 当前应用按事件类的 C++ 类型订阅，9 个派生类承载 14 种事件。目标方案按静态事件标识订阅，回调直接接收业务参数。拆分原始与标准行情后共有 15 个标识。

## 1　调用方式

```cpp
asterApp.subscribe(AsterEvent::MdTickReceived, this, &AsterMarketEngine::onTick);
asterApp.post(AsterEvent::MdTickReceived, tick);

// 行情引擎补齐合约信息并完成校验后发布
asterApp.post(AsterEvent::TickReceived, normalizedTick);

asterApp.unsubscribe(AsterEvent::MdTickReceived, this);
asterApp.unsubscribe(this);
```

行情引擎只订阅原始行情。指标、策略、推送等引擎按需订阅标准行情。两条通道共用 AsterTick，避免行情引擎再次消费自己的输出。

```cpp
asterApp.subscribe(AsterEvent::MdSubscribed, this, &AsterCtpEngine::onSubscribed);
asterApp.post(AsterEvent::MdSubscribed, code, error, isLast);

void AsterCtpEngine::onSubscribed(
    const std::string& code, const AsterError& error, bool isLast);
```

四种订退响应可独立订阅。需要区分操作时分别绑定回调，共享的处理逻辑可以在引擎内部复用。

## 2　头文件与事件清单

目标文件为 `src/asterevent.h`。AsterEventKey 用模板参数记录负载签名，AsterEvent 集中声明静态常量。两者均无普通成员变量、受保护接口或运行时业务逻辑。以下为声明草案，构造权限见第 5 节。

```cpp
#pragma once

#include <string>

class AsterBar;
class AsterError;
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
    AsterEvent() = delete;

    inline static constexpr AsterEventKey<> MdConnected{};
    inline static constexpr AsterEventKey<int> MdDisconnected{};
    inline static constexpr AsterEventKey<int> MdHeartbeatWarning{};
    inline static constexpr AsterEventKey<AsterError> MdLoginFinished{};

    inline static constexpr AsterEventKey<std::string, AsterError, bool> MdSubscribed{};
    inline static constexpr AsterEventKey<std::string, AsterError, bool> MdUnsubscribed{};
    inline static constexpr AsterEventKey<std::string, AsterError, bool> MdForQuoteSubscribed{};
    inline static constexpr AsterEventKey<std::string, AsterError, bool> MdForQuoteUnsubscribed{};
    inline static constexpr AsterEventKey<std::string> MdForQuoteReceived{};
    inline static constexpr AsterEventKey<AsterError, int, bool> MdError{};

    inline static constexpr AsterEventKey<AsterTick> MdTickReceived{};
    inline static constexpr AsterEventKey<AsterTick> TickReceived{};
    inline static constexpr AsterEventKey<AsterBar> BarStarted{};
    inline static constexpr AsterEventKey<AsterBar> BarUpdated{};
    inline static constexpr AsterEventKey<AsterBar> BarCompleted{};
};
```

| 事件 | 参数含义，按声明顺序 |
|---|---|
| MdConnected | 前置连接成功，无参数。登录结果另行通知 |
| MdDisconnected / MdHeartbeatWarning | 断开原因 / 距上次接收数据的秒数 |
| MdLoginFinished | 登录结果，含失败 |
| 四种订退响应 | 原生合约编码、操作结果、是否最后一条。事件名表示收到响应，成功与否看 error |
| MdForQuoteReceived | 原生合约编码 |
| MdError | 错误、请求编号、是否最后一条。原先省略后两项的调用显式传入 0 和 true |
| MdTickReceived / TickReceived | 柜台原始快照 / 标准化快照 |
| BarStarted / BarUpdated / BarCompleted | 新建、更新、完成时的 K 线快照 |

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
- post 用于通知。无订阅者时直接返回，不保证订阅者执行顺序。报单、撤单等执行请求须单独解决唯一执行者、关联、超时及重启核对。send 和 request 仍为候选接口。

## 4　派发与所有权

1. 主线程建立订阅。建议按静态常量地址查找通道，同一负载的不同标识拥有独立订阅表。仅按负载类型查找会混淆三个 Bar 事件。
2. 允许跨线程投递。取得订阅快照后，将参数按值复制或移动到本次投递持有的 std::tuple 中。不得保存 SDK 指针或调用栈引用。
3. 复用应用主循环。派发前检查订阅是否仍有效，通过 std::apply 展开只读参数，使用 std::invoke 调用成员函数。多个接收者共享本次快照。
4. 退订后跳过尚未执行的旧订阅，重新订阅不能收到旧队列中的通知。退订无法中断已开始的回调。接收对象由所属模块持有，销毁前须在主循环协调退订并等待在途访问结束。

## 5　迁移与待确认项

- 迁移时同步调整 AsterApplication、AsterMdApi、CMake 和测试，移除旧 events 目录、事件派生类、asterevent.cpp 和 Aster::EventType。当前文档提交不改变现有实现。
- **标识生命周期**　地址只在进程内使用，不可写入数据库或网络协议。公开构造允许创建局部标识，禁止复制仍不足以保证静态寿命。实施前在私有构造并授权 AsterEvent 与编译期唯一标识方案之间定稿。
- **单次投递信息**　静态标识无法表达每次投递的编号、时间、耗时或过期状态。拟取消旧事件实例的计时和比较接口，迁移前核对使用点。监控需要时在投递层采集，业务关联仍使用独立请求号或序号。
- **失败处理**　实现前明确入队失败、回调异常及停机时剩余通知的处置。交易凭据禁止广播。

## 6　验收

- 无参数、单参数、多参数均正确派发。错误类型、数量、可写引用在编译期拒绝。
- 三个 Bar 通道、两种 Tick 通道、四种订退响应互不串发。登录失败和分段响应保留完整参数。
- 验证多接收者、重复订阅、单项和全部退订、无人订阅、排队后退订再订阅。
- 从其他线程投递临时对象，确认主循环接收有效快照。验证接收者停止和销毁时无悬空访问。
