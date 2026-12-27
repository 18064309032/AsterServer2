# AsterServer 现有业务与 CTP 事件调整计划

**状态　待实施。** 本文记录调整范围和验收标准，不代表类或回调已完成迁移。以当前工作区的声明、投递点和订阅点为基线。涉及类的名称沿用项目命名，拟新增名称供实现时复核。

## 1　范围与结论

| 范围 | 当前情况 | 本轮目标 |
|---|---|---|
| 交易接入 | AsterTdApi 已有 155 个 On 实现，实际投递 AsterTd 命名空间下的 155 个过渡别名 | 逐条换成正式事件，核对正常、错误和空记录路径 |
| 行情接入 | AsterMdApi 有 13 个 On 实现，经 AsterMdSpi 定向交给接收者 | 先保留已运行的行情流程，列清全部出口。仅在切换接入方式时启用缺少的两个接入事件 |
| 正式事件 | src/events 下有 85 个具体事件类，另有 astertdevent.h 过渡模板。64 个类涉及交易回调，另外 21 个涉及现有系统、行情等业务 | 复用现有定义，合并重复的委托响应与错误，保留业务事实和操作结果的区别。类数不作为验收标准 |
| 现有业务 | 基础对象、行情、交易账簿和 CTP 接入已有代码，部分事件仍引用已删除的记录头 | 先调整负载及调用方，再移除过渡依赖。保持 AsterProductGroup 和 AsterTradingSession 两项已确认的业务设计 |

**本轮不扩展**未来的策略、风控、指标、网络、回测等事件体系。已有定义逐个说明去留，尚无生产者的事件不据此补造流程。暂不实现新的交易引擎、历史数据服务或保证金算法。

核对入口为 `src/astertdapi.cpp`、`src/astermdapi.cpp`、`src/astermarketengine.cpp`、`src/astereventengine.h`、`src/events/` 和 `thirdparty/ctp/ThostFtdcUserApiStruct.h`。架构中的交易引擎名称沿用 AsterTradeEngine。旧文档的事件计数不能替代源码清单。

## 2　业务对象、事件与引擎的分工

1. **业务对象**保存离开本次调用后仍有意义的事实，负责自身计算、有效性、状态和身份判断。先看业务能否复用，再决定是否抽类。没有独立规则的几个返回字段留在事件里。
2. **事件**说明发生的动作、来源、阶段、发生时间和必要的请求上下文。按分支只带一份实际业务负载。查询和推送可共享类型，接收方仍能区分用途。禁止把不同分支的空对象同时作为有效数据。
3. **API**持有原生接口，自己实现原生 SPI 并注册 this。回调期间完成字段复制与转换，使用事件引擎投递，不引用业务引擎、不增加 AsterTdSpi。跨线程传递拥有数据的快照，不传 SDK 指针、临时字符串或借用容器。
4. **引擎**协调订阅、请求批次和业务状态。交易账簿负责委托关联及数据集合，行情引擎负责时间归属、行情入库和 K 线合成。接收者不依赖其他订阅者的先后顺序。
5. **一次回调只走一条业务投递路径。** 同一请求可以先收到响应，再收到真实状态变化。两次回调是两件事实。Tick 推动 K 线变化也产生新的业务事实。禁止同时投递旧别名与正式事件，禁止业务失败再复制一份通用错误。
6. **缺失与错误明确表达。** 按实际回调保留 requestId、isLast、hasRecord、AsterError。查询最后一条允许无记录，有记录且同时返回错误也不得丢失。推送不伪造请求号。业务记录内的 RequestID、SessionReqSeq、原始业务编号与本次查询编号分别保存。零值不代表缺失，不引入 std::optional 或自定义兜底值。
7. **凭据和隐私**只在必要的定向流程使用。登录密码、银行和资金密码、验证码内容、密钥及令牌不进入广播、日志和持久化。银行、投资者查询按接收者最小需要保留身份信息。

## 3　现有业务类的调整

以下短名称统一省略 Aster 前缀。新增项与已有类放在同一行，便于同步删除原字段和重复逻辑。候选拆分必须有现有调用场景，不能只建立空壳。

### 3.1　基础资料、时间与行情

| 现有对象 | 调整及拟新增对象 | 迁移和验证 |
|---|---|---|
| Date、Time、DateTime、DateTimeRange、TimeRange、TimeZone、TimeZoneOffset、Interval、Error | 原样复用通用日期、时区、时间区间、周期和错误能力 | 交易日归属和可交易判断不放进通用时间类。保持时间区间左闭右开 |
| Exchange、Product、Instrument | 分清交易所、品种共性和具体合约规则。提取 InstrumentIdentity，统一标准代码、原生代码、交易所及交易所合约代码 | 保留合约价格、数量、每跳价值及成交金额校验。先解决 Instrument::code 对非期货返回空和 Market::addInstrument 限制期货的问题。未知映射报告缺失，不拼造代码 |
| Product、Market | **新增 ProductGroup**，按交易所及产品组编号管理品种集合，支持增删、判重和成员查询 | 每条 CTP 回调仅代表一条成员关系。按请求分批组装，成功完整后更新相应范围。失败批次不清空旧数据，不要求每个品种都有组 |
| Market、InstrumentQuery、MulticastInstrument | 保留合约查询条件和组播主题信息。将资料查询与行情存储分开，多个调用方共享时提取 InstrumentCatalog | 索引由资料管理方维护，避免 Product 与 ProductGroup 各存一份可独立修改的归属。按交易所隔离同名品种 |
| TradingHours、TradingDay、TradingCalendar | **新增 TradingSession**，含 TimeRange、日夜盘和时段类型。TradingHours 统一管理时段集合，替换两份日盘、夜盘容器 | 校验重叠、跨午夜、无夜盘、节假日。休市时段可查但不计连续交易时长。调整 contains、sessions、duration 及 K 线调用方，保留明确的集合竞价处理规则 |
| PriceLevel、Tick | 提取 OrderBook 管理买卖深度。盘口价差、中间价、深度和档位访问迁入盘口。Tick 管行情时间、累计量、持仓、涨跌及限制价 | 替换 bid1 至 ask5 的逐档访问，保留撤档和单边盘口语义。相邻快照差分要求同合约、同交易日且计数有效。无前值不能把累计量当本笔成交量 |
| Bar、BarBuilder、BarBuilderGroup | Bar 负责周期价量、完成状态和形态。Builder 负责周期定位和合成。Group 仅协调多周期 | 按实际调用删纯转发接口。Tick 涨跌基准为昨结算，Bar 当前为前收盘，不强行共用算法。保留 Tick 合成和已完成小周期合成两条路径 |
| Market、MarketEngine | Market 管最新行情和 K 线，提取 BarSeries 管同合约同周期序列、更新、时间查询和完成状态。引擎保留订阅、调度及合成协调 | 先核对原有 bar、bars、updateBar 调用。覆盖跨日、休市及重复收尾。暂不新增 TickSeries、OHLC 或单独的盘口事件 |
| 合约实际状态 | 用 InstrumentStatus 承载交易所状态、合约、进入时间、原因等 | 计划时段不能覆盖临时停牌等实际状态。风险结算产品状态单独处理 |

### 3.2　交易核心与费用

| 现有对象 | 调整及拟新增对象 | 迁移和验证 |
|---|---|---|
| Investor、InvestUnit、TradingCode、Account | 保留投资者、投资单元、交易编码和资金账户各自身份。账户按经纪公司、账号、币种及真实业务范围匹配，需要复用时提取 AccountIdentity | 复用 totalFrozen、totalProfit、netDeposit，区分柜台权益、可用资金与本地计算。普通和二级代理查询不串账 |
| BrokerTradingParams、ExchangeRate | 保留经纪公司参数、币种与品种汇率。算法配置可由 BrokerTradingAlgo 表达 | 算法编号不等于算法实现。检查换算方向、基准单位及缺失汇率 |
| CommissionRate、OrderFeeRate、MarginRate、MarginRateAdjustment | 提取 Rate、DirectionalRate、OrderFee、RateScope。区分按金额、按数量、多空、开平、平今、做市和相对调整 | 清理重复计算。零费率有效，相对调整可为负，按回调实际字段校验，不强制每类都有投资者范围和业务类型。修复仅按空标准代码匹配造成的覆盖 |
| OptionCostQuery | 请求保留。返回结果用 OptionTradeCost 表达，包含保证金、最低保证金、权利金及交易所口径 | 响应上下文留在事件，区分请求价格和返回成本 |
| OrderRequest、Order | 提取 OrderIdentity、OrderLeg、OrderCondition。请求表达意图，委托保存状态、提交结果、成交数量和时间 | 配对转换全部有效腿的开平与投保字段，删除重复数组及转发接口。状态允许撤单与能否组成有效撤单请求分别验证 |
| OrderAction、OrderActionReport、BatchOrderAction | 共用 ActionTarget 的会话和交易所定位规则，区分目标类型。操作引用、操作时间、操作状态与目标委托编号分开 | 保留改单价格和数量变化。批量撤单按范围定位，不虚构单笔目标。操作失败不直接改变原单为已撤 |
| 预埋业务 | ParkedOrder、ParkedOrderAction 复用报单条件与撤单目标，保留预埋编号、状态、来源及记录错误 | 删除回调可仅有编号，不能构造完整委托。预埋成功不代表已报入交易所 |
| Trade、TradingBook | 成交单独保存，按业务范围关联委托和成交标识，多笔成交可关联同一委托 | 处理查询与实时交错、重复成交、先成交后委托。成交额复用合约规则。API 只转换，不维护账簿 |
| Position、PositionDetail、CombinedPositionDetail | 提取 PositionIdentity。区分汇总、逐笔明细、组合腿。保留持仓方向、日期、投保、投资单元等实际维度 | 复用持仓均价、盈亏和冻结计算。组合明细保留成员及比例，不补造开仓价格。可平量按真实冻结口径计算 |
| InvestorProductGroupMargin、仓单折抵 | 前者保留，以交易所及组编号关联 ProductGroup，保留多空、交易所及折抵金额。仓单折抵用 EWarrantOffset | 汇总记录不回填成单合约保证金。区分风险结算持仓与普通持仓 |
| TradingBook | 保留统一交易状态访问，迁出各对象自己的身份匹配和计算。优先按现有集合拆出 RateBook、PositionBook | 先验证费率匹配、持仓查询和回报合并，再考虑独立的委托及资金集合类。本轮不新增相应管理事件 |

### 3.3　扩展交易、模型、银期与接入

| 现有对象 | 调整及拟新增对象 | 迁移和验证 |
|---|---|---|
| ExecOrderRequest、ExecOrder、ExecOrderAction | 保留行权、放弃及执行状态，抽出公共 ExecutionResult 枚举。撤销复用有目标类型的 ActionTarget | 回报保存实际业务条件及结果，移除整份请求复制。执行成功、提交成功和允许撤销分开 |
| OptionSelfCloseRequest、OptionSelfClose、OptionSelfCloseAction | 保留自对冲类型、数量、投保及结果，移除对 ExecOrder 内部枚举的依赖 | 与执行宣告撤销仅在字段、校验和调用完全一致时合为 CancelAction，验证后再删除旧类。禁止跨业务使用系统编号 |
| QuoteRequest、Quote、QuoteAction | 提取 QuoteSide，管理单边价量、开平、投保和关联报单。报价编号与两侧报单编号分别保存 | 请求按提交规则校验，回报允许实际存在的单边数据。保留报价撤销特有的客户编号、备注和会话请求序号 |
| 询价 | 主动询价用 ForQuote，市场询价通知保留实际合约、交易日、业务日、时间及询价系统编号 | 两者复用一个事件的不同分支，不用询价引用猜测通知关联 |
| CombinationRequest、CombinationAction | 申请保留组合、拆分等动作，结果改名 CombinationReport。安全系数、优惠参数区分 CombinationGuard 和 CombinationPromotion | 迁移查询、通知和错误分支，组合操作不当作普通委托撤单 |
| SpbmParameter、SpbmMarginDetail | 参数按期货、期权、品种内、品种间、附加品种间分开校验。明细独立。组合定义与投资者归属分别管理 | 参数分支迁移完后移除混合字段及 setKind。保持一个参数事件，不按五个回调复制五个事件 |
| SpmmCommodityMargin、SpmmGroupMargin | 商品与商品组保证金分别保留。合约和品种到商品的映射保留来源层级 | 不把商品组、产品组和组合合约混为一类 |
| RcamsParameter、RcamsCombinationPosition、RcamsProductMargin | 参数按合约、品种内、品种间、空头期权调整拆分。保留组合持仓、产品保证金及组合产品定义 | 避免混合参数切换类型残留数据。组合持仓不等同于逐腿明细 |
| RuleParameter、RuleProductMargin | 参数按合约、品种内、品种间拆分。产品保证金独立。投资组合比例与开关独立表达 | 各模型先核对实际字段、计量单位和作用范围，迁移后才删旧参数类。柜台结果原样保留，不推算缺失值 |
| BankTransferRequest、BankBalanceRequest、BankTransfer | 隔离带凭据请求。转账、冲正、余额、签约账户、银行资料分别由 BankTransfer、BankRepeal、BankBalance、BankAccount、TransferBank 承担 | 复用平台、银行及期货流水关联。将 Serial 从业务方向移至查询来源。保留原始与冲正流水、可用标记、状态和流水自身错误 |
| SettlementInfo、SettlementConfirm | 保留结算单和确认记录，SettlementBuilder 按请求、交易日、结算编号、账户及币种组装 | 顺序验证、去重、保留原始字节，完整后再解码。isLast 仅代表响应结束，空末条和缺片不生成虚假结算单 |
| CtpAddress、CtpConfig、MdConfig、TdConfig、FrontInfo、FensUserInfo、UserSystemInfo、LoginRequest、LoginResponse | 保留接入设置、终端和登录对象。仅投递可公开的会话结果，字段转换限制在 API 内部 | 不在事件中保存请求密码、原始设备凭据。登录失败、登出及断开分别表达 |
| Event、EventEngine、MdApi、MdSpi、TdApi、MarketEngine | 保留类型分发、定向投递和定时器。交易先切换正式事件。行情当前继续使用定向回调 | 行情迁移必须先解决 Tick 标准化及唯一投递点。所有调用方迁移并验证后才删除 MdSpi 和引擎旧继承关系 |

## 4　已有 21 个非交易回调事件

以下列出 64 个交易回调关联事件之外的全部现有具体事件。保留定义不表示已有业务引擎在生产或消费它。

| 现有事件 | 处理 | 对象、字段和投递边界 |
|---|---|---|
| AsterStartEvent、AsterStopEvent | 保留独立类型 | EventEngine 负责启动及退出分发，MarketEngine 已分别订阅。退出要先停事件源、处理在途任务再释放，不能改成普通排队通知 |
| AsterConfigEvent | 保留 | 仅可公开配置项及变更值，禁止广播完整接入配置 |
| AsterCalendarEvent、AsterTradingDayEvent | 分别保留 | TradingCalendar 更新与前后 TradingDay 切换分别表达，不因每次日历加载触发换日 |
| AsterMarketStateEvent | 扩充复用 | 保留交易所、品种、状态与生效时间。区分初始化与实际切换，必要时附前后 TradingSession，允许闭市无活动时段。沿用 onMarketState 在 Break、Closed 的收尾路径 |
| AsterMarketErrorEvent | 保留 | AsterError 和真实的行情操作上下文，区分行情接口与本地处理失败，已有专属响应的错误不再重复广播 |
| AsterMainInstrumentEvent | 保留 | 品种、前后合约标识、生效时间。初次建立与切换可辨识 |
| AsterBarEvent | 复用 | AsterBar 自带周期、时间与完成标记。跨周期时旧线完成和新线开始是两条不同事实，不另设完成事件 |
| AsterDataStateEvent、AsterDataErrorEvent | 保留 | 前后数据状态、AsterError。仅梳理现有字段 |
| AsterIndicatorEvent、AsterIndicatorStateEvent、AsterIndicatorErrorEvent | 保留 | 指标编号、合约、周期及输入序号，分别承载值、状态变化、错误 |
| AsterStrategyDecisionEvent、AsterStrategyPositionEvent、AsterStrategyStateEvent、AsterStrategyErrorEvent | 保留 | 策略及品种范围，分别承载决策依据、受管持仓、状态变化、错误。策略持仓与柜台持仓用途不同 |
| AsterRiskLimitEvent、AsterRiskStateEvent、AsterRiskErrorEvent | 保留 | 保留规则、账户、品种、动作、生效与原因，区分业务限制、运行状态及技术错误 |

**交易时段的决定**　暂不新增 AsterTradingSessionEvent。现有 MarketState 已按品种调度，并在休市和闭市触发 K 线收尾。切换时一次给出前后时段，不能再拆成结束和开始两次广播。相邻同状态时段也要能识别边界。交易所推送的 InstrumentStatus 仍独立。新增 ProductGroup 复用现有 ProductGroupEvent。

## 5　交易接入的 64 个现有事件与 155 个回调

**读表方式**　每行以现有事件为入口，列出所有对应原生回调。除单列说明外，沿用事件名。业务负载列是每个分支可选用的对象，斜杠表示按场景择一。直接字段表示无需新建中间记录类。公共响应约定见第 2 节。

**合并建议**　OrderResponseEvent 扩展为委托操作结果，接收录入、操作、批量操作的响应和对应异步失败。OrderErrorEvent 中的条件单错误携带委托快照，归入 OrderEvent 的条件失败分支，保留错误及已知业务关联。其余本地失败有具体操作时归入操作结果，无法归属的交易错误才使用 TradeErrorEvent。迁完生产者、订阅者和测试再删除 OrderErrorEvent。交易关联正式类型按此方案由 64 变为 63，回调覆盖仍为 155。

**保留区别**　TransferSerialEvent 表达历史流水查询，BankTransferEvent 表达转账、冲正流程。共用适用的业务属性，但查询结束、流水有效性与本次转账状态不同。各模型参数按业务分支复用事件，各层级结果不随参数合并。策略、行情、交易等错误也保留各自订阅范围。

### 5.1　接入、认证及通用错误

| 现有事件 | 业务负载 | 调整与分支 | CTP 回调 |
|---|---|---|---|
| AsterCtpStateEvent | AsterLoginResponse | 前置连接或断开、原因、认证或登录或登出、来源，认证的应用和用户标识 | `OnFrontConnected`<br>`OnFrontDisconnected`<br>`OnRspAuthenticate`<br>`OnRspUserLogin`<br>`OnRspUserLogout` |
| AsterHeartbeatWarningEvent | 直接字段 | elapsedSeconds、来源 | `OnHeartBeatWarning` |
| AsterPasswordUpdateEvent | 直接字段 | 用户或资金账户、经纪商、用户或账号、币种、处理结果 | `OnRspUserPasswordUpdate`<br>`OnRspTradingAccountPasswordUpdate` |
| AsterLoginVerificationEvent | 直接字段 | 验证阶段、可用认证方式位集、图片是否返回、短信序号、关联身份 | `OnRspUserAuthMethod`<br>`OnRspGenUserCaptcha`<br>`OnRspGenUserText` |
| AsterTradeErrorEvent | AsterError | 本地业务错误或柜台通用响应、实际请求关联和结束标志 | `OnRspError` |
| AsterCfmmcCredentialStatusEvent | 直接字段 | 密钥查询、令牌请求或令牌通知。仅保留经纪商、会员、账号、KeyID 或投资者和单元及返回状态 | `OnRspQryCFMMCTradingAccountKey`<br>`OnRtnCFMMCTradingAccountToken`<br>`OnRspQueryCFMMCTradingAccountToken` |

### 5.2　资料、行情与通知

| 现有事件 | 业务负载 | 调整与分支 | CTP 回调 |
|---|---|---|---|
| AsterExchangeEvent | AsterExchange | 本地更新或查询，去掉第二份 queryRecord | `OnRspQryExchange` |
| AsterProductEvent | AsterProduct | 本地更新或查询，去掉 queryRecord | `OnRspQryProduct` |
| AsterProductGroupEvent | AsterProductGroup | 每条只带一个成员的组片段，明确为成员关系，不能用单条回调覆盖整组 | `OnRspQryProductGroup` |
| AsterInstrumentEvent | AsterInstrument | 更新或查询、普通或分类查询，去掉 queryRecord | `OnRspQryInstrument`<br>`OnRspQryClassifiedInstrument` |
| AsterInstrumentStatusEvent | AsterInstrumentStatus | 交易所实际状态及状态原因。与按时段调度的品种市场状态分开 | `OnRtnInstrumentStatus` |
| AsterTickEvent | AsterTick | 实时或查询、来源与本次查询信息。交易所直接读 tick，无需重复存储 | `OnRspQryDepthMarketData` |
| AsterTraderOfferEvent | 直接字段 | 报盘机查询，附交易员、会员、连接状态、连接请求及最近回报时间、流水上限和撤单算法 | `OnRspQryTraderOffer` |
| AsterTradingNoticeEvent | 直接字段 | 通知、公告、交易通知按来源分支，保留内容、序号及有值的发布时间和范围 | `OnRspQryNotice`<br>`OnRtnBulletin`<br>`OnRtnTradingNotice`<br>`OnRspQryTradingNotice` |
| AsterExchangeRateEvent | AsterExchangeRate | 币种或品种汇率查询。分支在空末条仍有意义 | `OnRspQryExchangeRate`<br>`OnRspQryProductExchRate` |

### 5.3　委托与扩展交易

| 现有事件 | 业务负载 | 调整与分支 | CTP 回调 |
|---|---|---|---|
| AsterOrderResponseEvent | AsterOrderRequest / AsterOrderAction / AsterOrderActionReport / AsterBatchOrderAction | 扩充，区分提交响应和异步失败、录入和操作及批量。请求成功不代表已成交或已撤单 | `OnRspOrderInsert`<br>`OnRspOrderAction`<br>`OnRspBatchOrderAction` |
| AsterOrderErrorEvent | AsterOrderRequest / AsterOrderActionReport / AsterOrderAction / AsterBatchOrderAction / AsterOrder | 并入 OrderResponseEvent 的三种异步操作失败。条件单错误转 OrderEvent，保留 ErrorID、ErrorMsg 和完整委托事实 | `OnErrRtnOrderInsert`<br>`OnErrRtnOrderAction`<br>`OnRtnErrorConditionalOrder`<br>`OnErrRtnBatchOrderAction` |
| AsterOrderEvent | AsterOrder | 查询、通知和条件单失败分支。保留真实订单状态，不能用一次操作失败推断终态 | `OnRspQryOrder`<br>`OnRtnOrder` |
| AsterTradeEvent | AsterTrade | 查询或实时 | `OnRspQryTrade`<br>`OnRtnTrade` |
| AsterParkedOrderEvent | AsterParkedOrder / AsterParkedOrderAction | 录入、删除、查询，目标是预埋报单还是预埋撤单。删除时仅保留编号、归属与单元 | `OnRspParkedOrderInsert`<br>`OnRspParkedOrderAction`<br>`OnRspRemoveParkedOrder`<br>`OnRspRemoveParkedOrderAction`<br>`OnRspQryParkedOrder`<br>`OnRspQryParkedOrderAction` |
| AsterMaxOrderVolumeEvent | 直接字段 | 经纪商、投资者、投资单元、交易所、原生合约、买卖、开平、投保及最大手数 | `OnRspQryMaxOrderVolume` |
| AsterExecOrderEvent | AsterExecOrderRequest / AsterExecOrderAction / AsterExecOrder | 录入或操作响应、查询、实时、异步失败。操作错误补操作日期、时间、状态、本地操作号及说明 | `OnRspExecOrderInsert`<br>`OnRspExecOrderAction`<br>`OnRspQryExecOrder`<br>`OnRtnExecOrder`<br>`OnErrRtnExecOrderInsert`<br>`OnErrRtnExecOrderAction` |
| AsterForQuoteEvent | AsterForQuote | 主动申请、查询与发送失败用询价对象。市场通知直接携带交易日、业务日、时间、合约及询价系统编号 | `OnRspForQuoteInsert`<br>`OnRspQryForQuote`<br>`OnErrRtnForQuoteInsert`<br>`OnRtnForQuoteRsp` |
| AsterQuoteEvent | AsterQuoteRequest / AsterQuoteAction / AsterQuote | 录入或操作响应、查询、实时、异步错误。操作回报的时间、本地号、状态及说明只在该分支出现 | `OnRspQuoteInsert`<br>`OnRspQuoteAction`<br>`OnRspQryQuote`<br>`OnRtnQuote`<br>`OnErrRtnQuoteInsert`<br>`OnErrRtnQuoteAction` |
| AsterOptionSelfCloseEvent | AsterOptionSelfCloseRequest / AsterOptionSelfCloseAction / AsterOptionSelfClose | 录入、操作、查询、实时或异步错误。操作失败保留操作时间、状态和说明 | `OnRspOptionSelfCloseInsert`<br>`OnRspOptionSelfCloseAction`<br>`OnRspQryOptionSelfClose`<br>`OnRtnOptionSelfClose`<br>`OnErrRtnOptionSelfCloseInsert`<br>`OnErrRtnOptionSelfCloseAction` |
| AsterCombinationActionEvent | AsterCombinationRequest / AsterCombinationReport | 录入响应、查询、实时或错误 | `OnRspCombActionInsert`<br>`OnRspQryCombAction`<br>`OnRtnCombAction`<br>`OnErrRtnCombActionInsert` |

### 5.4　账户、投资者、持仓和费用

| 现有事件 | 业务负载 | 调整与分支 | CTP 回调 |
|---|---|---|---|
| AsterInvestorEvent | AsterInvestor | 查询上下文 | `OnRspQryInvestor` |
| AsterInvestUnitEvent | AsterInvestUnit | 查询上下文 | `OnRspQryInvestUnit` |
| AsterTradingCodeEvent | AsterTradingCode | 查询上下文 | `OnRspQryTradingCode` |
| AsterAccountEvent | AsterAccount | 更新或查询、普通或二级代理渠道。若分账要保留渠道上下文 | `OnRspQryTradingAccount`<br>`OnRspQrySecAgentTradingAccount` |
| AsterPositionEvent | AsterPosition | 更新或查询，普通或风险结算用途。用途随批次进入对应账本分区 | `OnRspQryInvestorPosition`<br>`OnRspQryRiskSettleInvstPosition` |
| AsterPositionDetailEvent | AsterPositionDetail | 更新或查询 | `OnRspQryInvestorPositionDetail` |
| AsterCombinedPositionDetailEvent | AsterCombinedPositionDetail | 组合明细查询 | `OnRspQryInvestorPositionCombineDetail` |
| AsterEWarrantOffsetEvent | AsterEWarrantOffset | 仓单折抵查询，带交易日、经纪商、投资者、单元、交易所、合约、方向、投保和数量 | `OnRspQryEWarrantOffset` |
| AsterInvestorProductGroupMarginEvent | AsterInvestorProductGroupMargin | 品种组保证金查询 | `OnRspQryInvestorProductGroupMargin` |
| AsterSecAgentAccountMapEvent | 直接字段 | 二级代理查询，带经纪商、操作员、账号、币种、代理编号 | `OnRspQrySecAgentACIDMap` |
| AsterSecAgentCheckModeEvent | 直接字段 | 经纪商、投资者、代理、币种和是否检查自有账户 | `OnRspQrySecAgentCheckMode` |
| AsterSecAgentTradeInfoEvent | 直接字段 | 代理交易关系查询，带经纪商、投资者与代理编号 | `OnRspQrySecAgentTradeInfo` |
| AsterMarginRateEvent | AsterMarginRate / AsterMarginRateAdjustment | 普通投资者、交易所基准或调整查询。无记录末条仍须能辨别查询类别 | `OnRspQryInstrumentMarginRate`<br>`OnRspQryExchangeMarginRate`<br>`OnRspQryExchangeMarginRateAdjust` |
| AsterCommissionRateEvent | AsterCommissionRate / AsterOrderFeeRate | 查询种类用于区分普通、做市、期权、报撤单，含空末条 | `OnRspQryInstrumentCommissionRate`<br>`OnRspQryMMInstrumentCommissionRate`<br>`OnRspQryMMOptionInstrCommRate`<br>`OnRspQryInstrumentOrderCommRate`<br>`OnRspQryOptionInstrCommRate` |
| AsterOptionInstrTradeCostEvent | AsterOptionTradeCost | 查询条件和结果关联，带经纪商、投资者、单元、交易所、合约、投保、固定及最低保证金、权利金、交易所对应值 | `OnRspQryOptionInstrTradeCost` |
| AsterBrokerTradingParamsEvent | AsterBrokerTradingParams | 查询上下文 | `OnRspQryBrokerTradingParams` |
| AsterBrokerTradingAlgosEvent | AsterBrokerTradingAlgo | 带经纪商、交易所、合约及持仓、保证金率查找、资金处理算法标识 | `OnRspQryBrokerTradingAlgos` |
| AsterCombinationMarginParameterEvent | AsterCombinationGuard / AsterCombinationPromotion | 安全系数或优惠参数查询 | `OnRspQryCombInstrumentGuard`<br>`OnRspQryCombPromotionParam` |

### 5.5　结算及银期

| 现有事件 | 业务负载 | 调整与分支 | CTP 回调 |
|---|---|---|---|
| AsterSettlementInfoEvent | AsterSettlementInfo | 每次只投递一片及片序，交由接收方组装。空末条不产生额外完成广播 | `OnRspQrySettlementInfo` |
| AsterSettlementConfirmEvent | AsterSettlementConfirm | 提交响应或查询 | `OnRspSettlementInfoConfirm`<br>`OnRspQrySettlementInfoConfirm` |
| AsterRiskSettleProductStatusEvent | 直接字段 | 交易所、品种和风险结算状态，仅作查询结果 | `OnRspQryRiskSettleProductStatus` |
| AsterTransferBankEvent | AsterTransferBank | 转账银行或签约银行，银行、分支、名称及实际返回的启用标记或经纪商 | `OnRspQryTransferBank`<br>`OnRspQryContractBank` |
| AsterBankAccountEvent | AsterBankAccount | 登记查询、开户、销户或变更，操作、关联流水和结果 | `OnRspQryAccountregister`<br>`OnRtnOpenAccountByBank`<br>`OnRtnCancelAccountByBank`<br>`OnRtnChangeAccountByBank` |
| AsterBankBalanceEvent | AsterBankBalance | 只有余额通知才带余额，响应和错误仅保留必要的关联及结果，不转发请求凭据 | `OnRtnQueryBankBalanceByFuture`<br>`OnErrRtnQueryBankBalanceByFuture`<br>`OnRspQueryBankAccountMoneyByFuture` |
| AsterTransferSerialEvent | AsterBankTransfer | 来源为流水查询，保留流水可用性及自身错误。查询错误独立保存 | `OnRspQryTransferSerial` |
| AsterBankTransferEvent | AsterBankTransfer / AsterBankRepeal | 响应、异步错误或通知，原回调标识、手工或自动冲正、传输分片及响应错误。可从对象转读方向和发起方 | `OnRtnFromBankToFutureByBank`<br>`OnRtnFromFutureToBankByBank`<br>`OnRtnRepealFromBankToFutureByBank`<br>`OnRtnRepealFromFutureToBankByBank`<br>`OnRtnFromBankToFutureByFuture`<br>`OnRtnFromFutureToBankByFuture`<br>`OnRtnRepealFromBankToFutureByFutureManual`<br>`OnRtnRepealFromFutureToBankByFutureManual`<br>`OnErrRtnBankToFutureByFuture`<br>`OnErrRtnFutureToBankByFuture`<br>`OnErrRtnRepealBankToFutureByFutureManual`<br>`OnErrRtnRepealFutureToBankByFutureManual`<br>`OnRtnRepealFromBankToFutureByFuture`<br>`OnRtnRepealFromFutureToBankByFuture`<br>`OnRspFromBankToFutureByFuture`<br>`OnRspFromFutureToBankByFuture` |

### 5.6　保证金模型

| 现有事件 | 业务负载 | 调整与分支 | CTP 回调 |
|---|---|---|---|
| AsterSpbmParameterEvent | Spbm 分项参数 | 查询期货、期权、品种内、跨品种或附加跨品种。空末条保留查询分支 | `OnRspQrySPBMFutureParameter`<br>`OnRspQrySPBMOptionParameter`<br>`OnRspQrySPBMIntraParameter`<br>`OnRspQrySPBMInterParameter`<br>`OnRspQrySPBMAddOnInterParameter` |
| AsterSpbmPortfolioEvent | AsterSpbmPortfolio / AsterSpbmInvestorPortfolio | 组合定义或投资者归属 | `OnRspQrySPBMPortfDefinition`<br>`OnRspQrySPBMInvestorPortfDef` |
| AsterInvestorPortfolioConfigEvent | AsterPortfolioMarginRatio / AsterPortfolioSetting | 保证金率或组合开关查询 | `OnRspQryInvestorPortfMarginRatio`<br>`OnRspQryInvestorPortfSetting` |
| AsterInvestorProdSpbmDetailEvent | AsterSpbmMarginDetail | 查询批次、必要时记录本地快照时点 | `OnRspQryInvestorProdSPBMDetail` |
| AsterSpmmMarginEvent | AsterSpmmCommodityMargin / AsterSpmmGroupMargin | 查询的商品或商品群层级。每条只持有对应对象 | `OnRspQryInvestorCommoditySPMMMargin`<br>`OnRspQryInvestorCommodityGroupSPMMMargin` |
| AsterSpmmCommodityMappingEvent | AsterSpmmCommodityMapping | 按合约或品种映射。仅在语义相同的情况下共用对象 | `OnRspQrySPMMInstParam`<br>`OnRspQrySPMMProductParam` |
| AsterRcamsCombProductInfoEvent | AsterRcamsCombinationProduct | 查询批次 | `OnRspQryRCAMSCombProductInfo` |
| AsterRcamsParameterEvent | Rcams 分项参数 | 合约、品种内、品种间、空头期权调整分支分别校验 | `OnRspQryRCAMSInstrParameter`<br>`OnRspQryRCAMSIntraParameter`<br>`OnRspQryRCAMSInterParameter`<br>`OnRspQryRCAMSShortOptAdjustParam` |
| AsterRcamsInvestorCombPositionEvent | AsterRcamsCombinationPosition | 组合持仓查询 | `OnRspQryRCAMSInvestorCombPosition` |
| AsterInvestorProdRcamsMarginEvent | AsterRcamsProductMargin | 品种保证金查询 | `OnRspQryInvestorProdRCAMSMargin` |
| AsterRuleParameterEvent | Rule 分项参数 | 合约、品种内、跨品种查询 | `OnRspQryRULEInstrParameter`<br>`OnRspQryRULEIntraParameter`<br>`OnRspQryRULEInterParameter` |
| AsterInvestorProdRuleMarginEvent | AsterRuleProductMargin | 产品保证金查询 | `OnRspQryInvestorProdRULEMargin` |

## 6　行情接入的 13 个回调

现有 MdApi 通过定向投递调用 MdSpi，MarketEngine 接收并标准化 Tick 后再广播。下表右栏是职责对应关系。交易迁移不要求先改行情。今后切换行情时，只有组播合约查询和订阅结果缺少对应正式类型，届时再引入这两个事件。

| 原生回调 | 当前定向接收方法 | 调整目标 |
|---|---|---|
| OnFrontConnected | onConnected | 复用 AsterCtpStateEvent，来源为行情 |
| OnFrontDisconnected | onDisconnected | 同上，保留断开原因 |
| OnHeartBeatWarning | onHeartbeat | 复用 AsterHeartbeatWarningEvent，注明来源与秒数 |
| OnRspUserLogin | onLogin | 复用 AsterCtpStateEvent，保留实际登录结果和回调上下文 |
| OnRspUserLogout | onLogout | 复用 AsterCtpStateEvent，区分登出和意外断开 |
| OnRspQryMulticastInstrument | onMulticastInstrumentQueried | 切换时新增 AsterMulticastInstrumentEvent，带 AsterMulticastInstrument 和查询上下文 |
| OnRspError | onError | 复用 AsterMarketErrorEvent，保留请求关联和结束标志 |
| OnRspSubMarketData | onSubscribed | 切换时新增 AsterSubscriptionEvent，行情订阅结果 |
| OnRspUnSubMarketData | onUnsubscribed | 复用同一订阅事件，行情退订结果 |
| OnRspSubForQuoteRsp | onForQuoteSubscribed | 同一订阅事件，询价订阅结果 |
| OnRspUnSubForQuoteRsp | onForQuoteUnsubscribed | 同一订阅事件，询价退订结果 |
| OnRtnDepthMarketData | onTick | 原始输入定向处理，标准化入库后只广播一次 AsterTickEvent。交易 API 查询行情走查询分支，不无条件推进实时 K 线 |
| OnRtnForQuoteRsp | onQuote | 复用 AsterForQuoteEvent 市场询价通知分支，保留来源与完整通知字段，不能只传合约字符串 |

订阅结果按行情或询价、订阅或退订、合约、真实请求信息、错误和末条表达。提交返回成功不能提前把全部合约标记为已订阅。若两个接入通道收到同一市场询价，由业务接收方按可验证的标识识别相同事实，不凭时间相近合并。

## 7　实施顺序与检查点

| 次序 | 改动范围 | 进入下一步前检查 |
|---|---|---|
| 1　基线 | 从 SDK、两份 API、事件声明和订阅点生成核对清单。核实记录头、CMakeLists.txt 和过渡事件依赖 | 每个回调明确来源、负载、投递点、接受者与空记录规则。记录当前构建障碍，不恢复已删除的 astertdrecords.h |
| 2　公共业务 | 合约身份、产品组、交易时段、费率与订单身份。逐组调整使用方 | 同名品种、跨夜时间、日历缺失、非期货合约、零费率与空标准代码都有明确结果 |
| 3　现有行情 | Tick、盘口、Bar、序列、合成与调度。保持现有 MdSpi 路径 | 实时行情只广播一次，休市和闭市收尾各周期 K 线不重复，状态初始化不误判时段变化 |
| 4　核心交易 | 请求、委托、操作、成交、账簿、持仓、账户和费率。先定负载，再按第 5 节逐组替换事件和投递点 | 验证多腿、提交响应、异步失败、条件单错误、部分成交、批量撤单及查询与实时交错 |
| 5　扩展业务 | 询价、报价、执行宣告、自对冲、组合、预埋、银行、结算和模型参数 | 单边报价、空末条、分片缺失、流水冲正、敏感字段过滤和不同模型分支逐项覆盖 |
| 6　接入收口 | 完成认证、通用错误和其余查询迁移，清理旧别名、过渡头、失效构建项及测试引用 | 155 个交易回调逐条验证唯一投递，正式事件不含 AsterTd 过渡指针。无引用后删除 astertdevent.h 及被替代的旧类，更新现有架构和进度文档 |
| 7　行情接入切换条件 | 单独确认后再迁移 13 个行情回调。先确定定向原始输入、标准行情广播及订阅结果的唯一出口 | 未满足条件继续使用当前定向路径。切换后验证登录、重连、部分订阅失败、停止及在途回调，再移除 MdSpi |

### 验收场景

- **查询批次**　两个请求交错，分别出现有记录末条、空末条和错误末条。请求独立结束，旧快照不会被失败批次清空。
- **交易操作**　录入成功后异步失败、撤单失败后原单成交、同一成交先通知再查到。每次回调只走一条路径，账簿只记一次成交。
- **产品组与时段**　同组多个成员、重复成员、同名跨所组、无夜盘、跨午夜和同状态相邻时段。组成员不丢失，状态与实际停牌不互相覆盖。
- **数据生命周期**　回调返回后修改或释放 SDK 缓冲区，消费者仍读到独立快照。无原始指针、凭据和敏感日志。
- **编译和测试**　按项目约定在获授权的实施阶段执行。复核既有 tests 中行情 API、市场引擎、事件分发和交易业务测试，再补足缺少的回调覆盖。本次只整理计划，不声称已通过编译或运行测试。

## 8　范围核对

| 检查项 | 基线 |
|---|---|
| 具体事件名称 | 第 4 节 21 个，第 5 节 64 个，共 85 个。AsterEvent 基类和过渡模板另计 |
| 交易回调 | 第 5 节列出 155 个不同的原生方法名，每个方法只归入一个现有事件入口 |
| 行情回调 | 第 6 节列出 13 个原生方法名，行情和交易的同名回调按所属 API 分开 |
| 未来扩展 | 不预先增加时段、盘口、序列、账簿、分模型参数或其他未来事件。本文提出的两项行情接入事件只对应已有 SDK 回调 |
