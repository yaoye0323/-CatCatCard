# CatCatCard 开发进度

## 当前目标

基于 `sfml_猫猫牌小游戏开发文档.md` 继续完善 SFML 版本 CatCatCard。普通模式已形成”首页 -> 商城 -> 普通对战 -> 三局两胜结算”的闭环；功能牌模式已实现全部 12 种功能牌效果、双向响应连锁、智能 AI 出牌与反制策略。当前重点转向商城持久化、首页完整化、音效和体验打磨。

## 已完成

- 创建 CMake + SFML 本地源码工程，不从远程拉取 SFML；优先复用 `../s061cmake-sfml-test/build/_deps/sfml-src`，其次复用 `../Minesweeper/build/_deps/sfml-src`。
- 建立 `Game` 主循环，支持窗口关闭、`Esc` 退出、`R` 重开一局。
- 定义普通模式数据结构：`NumberCard`、`Cup`、`Player`、`Deck`、`AIMove`。
- 实现数字牌堆：4 种颜色、1-6 点、每点 2 张、洗牌、摸牌。
- 实现杯子规则：九宫格中 8 个可放置杯子，中心格为牌堆，不参与放置和得分；白杯按点数得分，同色双倍，异色 0 分。
- 实现玩家操作：点击手牌选择，拖拽释放到空杯子，点击牌堆摸牌。
- 实现 AI 初版：遍历手牌和空杯，优先选择最高得分动作；无正收益且牌堆未空时摸牌。
- 实现基础渲染：AI 手牌背面、玩家手牌、杯子、已放置卡牌、分数、牌堆按钮、当前回合区域高亮。
- 将茶杯/方格素材复制到 `assets/images/cups/` 并改为 ASCII 文件名。
- 接入新 PNG 素材：`cup_red/green/purple/brown/white.png` 和 `tile_red/blue/white.png`。
- 将窗口和棋盘改为参考图方向的竖屏九宫格布局，格子先绘制方块贴图，8 个可放置格叠加茶杯贴图，中心格绘制牌堆。
- 在 CMake 中注入 `CATCATCARD_ASSET_DIR`，运行时从项目 `assets` 目录加载素材，避免依赖工作目录。
- 接入字体资源 `assets/fonts/main.ttc`，使用 `sf::Text` 显示中文状态提示、分数标签和结算信息。
- 完善普通模式交互反馈：鼠标悬停中心牌堆会高亮；拖拽手牌时，可放置的空杯格会出现高亮提示。
- 完成本局结算流程：8 个可放置杯子填满后进入结算态，显示玩家胜、AI 胜或平局，并提供“下一局”按钮。
- 结算态下禁止继续出牌和摸牌，仍保留 `R` 快捷键重开。
- 实现三局两胜：每局胜负累计到 `Player::roundsWon`，任一方先胜 2 局后进入整场结束状态。
- 增加整场结束界面：显示整场胜负，结算按钮切换为“重新开始”，`R` 会重置整场胜场。
- 新增 `ResourceManager`，统一管理贴图和字体加载，`RenderSystem` 不再直接 `loadFromFile`。
- 增加房间背景尺寸适配机制：如果存在 `assets/images/backgrounds/room.jpg`，窗口会按该图片尺寸创建；当前默认背景尺寸为 1179x786。
- 接入房间背景素材：`本体.jpg` 作为默认 `room.jpg`，同时归档 `rain/night/sunset/christmas.jpg` 主题背景供后续切换。
- 接入人物形象素材：`对面的形象.png` 作为 AI 头像，`安娜猫.png` 作为玩家头像，并归档其他角色到 `assets/images/characters/`。
- 根据横向房间背景调整棋盘、手牌区、头像区、分数和结算面板坐标。
- 整理新增素材到运行期 `assets/`：猫牌、牌背、单独猫咪、杯中猫组合图、主界面 UI、商城 UI 均已复制为稳定英文路径。
- 新增 `docs/ASSET_MANIFEST.md`，记录运行期素材目录、命名规则和颜色映射注意事项。
- 解析 `素材/首页.svg`，提取 11 个内嵌位图到 `assets/images/ui/home/`，并复制为稳定命名的首页背景、标题和按钮资源。
- 新增 `AppState::Home`，程序启动先进入首页；点击“开始游戏”后进入当前三局两胜对战界面。
- 首页按 SVG 坐标复刻背景、标题、开始游戏、皮肤商城、设置、音乐和规则介绍按钮；当前仅“开始游戏”接入实际功能，其余先作为视觉入口占位。
- 从 `首页.svg` 补充整理模式入口素材：`button_normal_mode.png`、`button_function_mode.png` 和 `panel_mode.png`，用于后续拆分普通牌模式与功能牌模式。
- 抽出 `gameplay/Rules.h`，让 `Game`、`AI` 和测试共用同一份得分规则。
- 增加独立规则测试目标 `CatCatCardRulesTest`，覆盖牌堆数量、摸牌、得分、AI 决策和中心牌堆不可放置。
- 接入猫咪牌面和牌背素材：玩家手牌、AI 手牌背面、中心牌堆均优先使用 `assets/images/cards/`。
- 接入杯中猫组合图：非白杯杯位被放置后优先使用 `assets/images/placements/` 的 `{cup_color}_{cat_color}.png`，白杯因暂无对应组合图，使用白杯本体加单独猫咪素材回退。
- 接入商城按钮：点击首页“皮肤商城”进入 `Shop` 状态，`Esc` 或退出按钮返回首页。
- 搭建商城预览界面：使用 `assets/images/ui/shop/` 的商城背景、左右面板、箭头、退出按钮，分为人物形象和房间背景两栏。
- 接入背景主题切换：可预览并选择 `room/rain/night/sunset/christmas`，进入对战界面后使用已选背景。
- 接入玩家人物切换：可预览并选择 `player/kitty/mermaid/cinderella/elsa/hero/belle/wild`，进入对战界面后替换玩家头像，AI 头像暂时固定。
- 微调对战场景布局：棋盘略微缩小并重新居中，手牌区上提，人物形象收窄，棋盘底板改为跟随布局常量生成，减少硬编码错位。
- 增加轻量动画系统：出牌时手牌飞向杯位，摸牌时中心牌堆飞向手牌区，结算面板和按钮淡入显示。
- 增加对战内交互按钮：左上角提供“返回”“暂停/继续”“退出”，暂停时显示中央操作面板。
- 接入暂停状态：暂停期间冻结 AI、动画和出牌/摸牌输入，只保留继续、返回首页、退出游戏等控制操作；`Esc` 和 `P` 可切换暂停。
- 整理功能牌素材到运行期目录 `assets/images/function_cards/`，包括 12 张功能牌牌面和 1 张功能牌卡背，并在素材清单中记录中英文命名映射。
- 首页改为双模式入口：“普通牌模式”进入现有三局两胜对战，“功能牌模式”进入独立功能牌模式原型。
- 新增独立 `AppState::FunctionMode`，功能牌模式不复用普通牌模式的出牌/放杯状态。
- 新增功能牌数据结构：`FunctionCardType`、`FunctionCard`、`FunctionEffectTiming` 和 `FunctionDeck`，当前定义 12 种功能牌并维护独立牌堆。
- 功能牌模式会初始化双方各 3 张功能牌手牌，并显示功能牌牌堆、玩家功能牌手牌和 AI 功能牌背面。
- 规则测试补充功能牌牌堆基础检查：类型数量、初始牌数、抽牌递减和素材路径定义。
- 接入功能牌选择链路：点击玩家功能牌可选中，中央面板显示名称、说明和触发时机，并提供“确认使用 / 取消”按钮。
- 接入 `skip` 功能牌首个真实效果：使用“跳过喵”后给 AI 挂“跳过下一回合”状态，AI 功能牌回合到来时消耗该状态并直接回到玩家回合。
- 功能牌模式新增最小功能牌回合：玩家功能牌阶段可使用功能牌或摸功能牌，AI 功能牌阶段当前为占位逻辑，未被跳过时会摸一张功能牌。
- 功能牌模式原型中玩家初始手牌固定包含一张“跳过喵”，便于测试首个功能牌效果；同时 `FunctionDeck::Take` 支持从牌堆取出指定类型并避免重复。
- 接入 `demolish` 目标型功能牌：使用“拆迁喵”后进入目标选择状态，点击已占用杯位会移除该杯位放置并消耗功能牌，取消会保留手牌。
- 规则测试补充 `demolish` 的效果时机检查，确保它保持为需要目标选择的功能牌。
- 架构重构（2026-06-06）：拆分 `Game::HandleCommand()` 为按状态的子方法；抽出 `GameData` 聚合对局模型数据；分离 `GameConstants.h`（逻辑常量）与 `Constants.h`（UI 坐标）。
- 接入游戏事件队列 `GameEvent`：跳过喵改走事件流，并据此实现否决喵——对手持否决喵时可消耗它取消本次功能牌效果。
- 接入冰冻喵（Freeze，2026-06-06）：`Cup` 新增 `frozen` 标志，选中已占用杯位将其冻结；被冻结杯位无法被拆迁喵移除（拆迁会被挡下并保留卡牌）。
- 背景黑边处理（2026-06-06）：确认首页背景和房间背景源图自带上下黑条；新增背景绘制裁剪逻辑，运行时裁掉黑边后铺满窗口，不改动原素材文件。
- 功能牌牌堆交互修正（2026-06-06）：功能牌牌堆和普通牌堆统一使用九宫格中心格，区别仅在牌面/牌背样式；玩家点击中心功能牌牌堆可摸取 1 张功能牌并结束功能牌回合，AI 回合仍保留自动摸牌占位逻辑。
- 功能牌显示布局调整（2026-06-06）：功能牌牌面尺寸回到普通牌大小；功能牌牌堆和普通牌堆统一使用九宫格中心格，但功能牌模式不再叠画普通牌背；AI 功能牌显示在 AI 形象下方，玩家功能牌下移到棋盘外。
- 高级模式完整回合流（2026-06-06）：新增 `AdvancedPhase`，功能牌模式从独立演示升级为”玩家功能牌阶段 -> 玩家数字牌阶段 -> AI 功能牌阶段 -> AI 数字牌阶段 -> 结算”。数字牌阶段复用普通模式的放置、摸牌、AI 贪心决策、动画和三局两胜结算。
- 阶段 A 规则对齐（2026-06-07）：修正初始手牌（双方各 1 张随机功能牌 + 数字牌先 2 后 3）；每回合开始自动发放 1 张功能牌（`BeginAdvancedPhase` 自动摸牌，无需手动）；新增「跳过阶段」按钮允许玩家存牌；实现响应连锁机制（`ChainState::AwaitingResponse` → `RunAIResponse()` → `ResolveFunctionChain()`），AI 可用否决喵 100% 反制或 20% 概率用跳过喵响应；AI 功能牌阶段改为跳过（存牌积累）。
- 变小喵（Shrink，2026-06-07）：`Cup` 新增 `shrink` 字段；`Rules::CalculateScore` 在被缩小杯位上得分减半；目标选择 + 响应连锁集成；渲染紫色叠加 + "缩"角标。
- 破产喵（Bankrupt，2026-06-07）：`Cup` 新增 `bankrupt` 字段；`Rules::CalculateScore` 优先检查破产标志并返回 0；目标选择 + 响应连锁集成；渲染深灰叠加 + 红色"破"角标。
- 发财喵（Fortune，2026-06-07）：`Player` 新增 `functionBonusScore`；`CalculateTotalScore` 追加奖励分；Immediate 类型走响应连锁；无目标选择，使用后立即获得 +5 分。
- 贪心喵（Greed，2026-06-07）：Immediate 类型，+8 分但自挂 `playerSkipNextFunctionTurn`；组合现有 Fortune + Skip 机制，验证"收益 + 代价"双段效果。
- 兴奋喵（Excite，2026-06-07）：Immediate 类型，设置 `Player::nextNumberCardDoubled`；`PlaceCardToCup` 检查标志后翻倍并清除；走响应连锁。
- 顺手牵喵（Steal，2026-06-07）：RequiresTarget 类型，只限对方杯位且受冻结保护；`ResolveFunctionChain` 中改 `cup.owner`。
- 过河拆喵（Sabotage，2026-06-07）：RequiresTarget 类型，只限对方杯位且受冻结保护；共享 Steal 目标选择逻辑；`ResolveFunctionChain` 执行 Demolish 同款清空。
- 变色喵（Recolor，2026-06-07）：最后一张功能牌；两步交互状态机（`waitingForFunctionTarget_` → `waitingForRecolorColor_` + `recolorTargetCup_`）；4 色按钮渲染；`ResolveFunctionChain` 改 `cup.color` 并重新计分。
- 响应连锁双向化（2026-06-07）：AI 主动出牌（`AITryPlayFunctionCard`，70% 概率，含目标选择）；新增 `ChainState::AwaitingPlayerResponse`；玩家可用否决喵/跳过喵反制 AI，也可点击「不响应」跳过；新增 `ResolveAIFunctionChain` 处理所有 AI 功能牌效果。
- AI 功能牌策略升级（2026-06-07）：`PickAIFunctionTarget` 按每类牌最优指标选目标；`AITryPlayFunctionCard` 改用影响评分制；`RunAIResponse` 引入威胁评估；AI Recolor 遍历4色选最差颜色。
- RenderSystem 拆分（2026-06-07）：1328 行 -> 6 文件（RenderSystem.cpp / Home / Shop / Table / Cards / UI）。
- **功能牌牌面对齐改造（2026-06-08）**：全部 12 张功能牌效果按牌面 JPG 文字重做：
  - 数据结构扩展：GameData 新增 `playerSkipNextNumberTurn` / `aiSkipNextNumberTurn` 和 `recentFunctionCards` 历史队列；Player 以 `extraNumberPlaysThisTurn` 替换 `nextNumberCardDoubled`；Cup 以 `forcedCardValue` 替换 `shrink`/`frozen`/`bankrupt`；EffectContext 新增牌堆/历史引用。
  - 冰冻喵 ✅：从冻结杯位改为即时牌，设置对方跳过下回合功能牌阶段。
  - 发财喵 ✅：从 +5 分改为从数字牌堆摸 2 张数字牌。
  - 跳过喵 ✅：从跳过功能牌阶段改为跳过对方数字牌阶段。
  - 破产喵 ✅：从目标杯位归零改为即时牌，双方丢弃所有数字手牌。
  - 拆迁喵 ✅：目标限制为对方杯位（移除冻结保护检查）。
  - 变小喵 ✅：从得分减半改为 `forcedCardValue=1`（格子倍率照常），目标限对方杯位。
  - 变色喵 ✅：目标扩展为任意格子（含空格），调色板增加棕色选项。
  - 兴奋喵 ✅：从下一张数字牌翻倍改为本回合可打出两张数字牌。
  - 贪心喵 ✅：从 +8 分 + 跳过改为摸 2 张功能牌 + 从手牌选择 1 张丢弃。
  - 过河拆喵 ✅：从移除杯位改为查看对手手牌并选择丢弃。
  - 顺手牵喵 ✅：从夺取杯位改为从近期 5 张功能牌历史中随机抽取。
  - 否决喵 ✅：同步 description，去掉"具体效果待定"。
- 渲染更新（2026-06-08）：`RenderSystem.cpp` 移除废弃的冻结/破产杯位渲染，变小喵标记改为紫色叠加 + "1"角标；功能牌跳过提示区分功能/数字阶段。
- 规则帮助页更新（2026-06-08）：`RenderSystemHome.cpp` 功能牌说明与得分规则同步新效果。

## 暂未完成

- 12 种功能牌效果已全部实现 ✅
- 功能牌牌面对齐改造已完成 ✅（2026-06-08）
- 响应连锁已双向化 ✅
- 功能牌 AI 已升级（影响评分 + 智能目标选择 + 威胁感知响应）✅
- RenderSystem.cpp 已按模块拆分 ✅
- 贪心喵丢弃选择 UI / 过河拆喵手牌查看 UI：当前使用 `ChainState` 标记 + 文字提示，正式的丢弃面板和对手手牌查看渲染组件待后续迭代。
- 兴奋喵 AI 数字牌连续放置：AI 在 `extraNumberPlaysThisTurn > 0` 时的循环逻辑已实现，但可能因空手或无可放置杯位提前退出。
- 变色喵棕色杯位素材：需要确认 `cup_brown.png` / `tile_brown.png` 是否存在以完整渲染。
- 功能牌历史池 UI 展示：顺手牵喵抽取时可展示历史池中的功能牌列表。
- 首页的设置、音乐和规则按钮尚未接入对应功能页面。
- 商城当前只做本次会话内预览和选择，尚未实现购买、锁定、存档和金币消耗。
- 当前动画为视觉叠加（缓动曲线已实现），但不阻塞规则状态推进；后续可增加等待队列和音效同步。
- 暂停、返回、退出按钮目前使用文字按钮，后续可替换为正式 UI 图标素材。

## 下一步建议

1. **贪心喵/过河拆喵 UI 交互面板** — 实现丢弃选择面板和对手手牌查看面板的完整渲染，替代当前的文字提示。
2. **功能牌历史池 UI** — 顺手牵喵使用时展示可抽取的历史牌列表。
3. **商城购买/存档持久化** — 当前商城只能在会话内预览和选择，退出后选择丢失。接入简单的 JSON/文件存档，记录已购买/已选择的皮肤和背景。
4. **首页占位按钮接入** — 设置页面、音乐开关、规则介绍页面的基础 UI 和交互。
5. **普通模式 AI 升级** — 当前贪心 AI 只选最高分，可加入基本的防御/进攻权重（如优先填满同色杯位获取 2x 分）。
6. **音效接入** — 为出牌、摸牌、功能牌效果触发等关键事件添加 `sf::Sound` 播放。
7. **体验打磨** — 更多动画缓动效果、功能牌使用特效（飘字/闪屏）、UI 图标替换文字按钮。

---

## 架构优化方向

> 记录于 2026-06-06，来源：代码审查。以下条目均为技术债改善，不影响现有功能，建议在功能牌模式完成后集中处理。

### 优先级 1 — 重构（低风险，立竿见影）

> 状态：✅ 已于 2026-06-06 完成，构建通过、规则测试全绿。

**1. 拆分 `Game::HandleCommand()`** ✅

原 223 行单一 switch 已拆为分发器 + 子方法：`HandleHomeCommand()` / `HandleShopCommand()` / `HandlePlayingCommand()` / `HandleFunctionCommand()`，并抽出 `HandleGlobalCommand()` 统一处理暂停/返回首页。冗长的全枚举 case 列表改为 `default: break;`。

**2. 提取 `GameData` 结构体** ✅

新增 `include/core/GameData.h`，聚合对局模型数据（deck / player / aiPlayer / cups / currentTurn / roundState / functionDeck / 双方功能牌手牌 / 跳过标志）。`Game` 通过 `data_` 成员访问。UI 交互态（选中、拖拽、动画）与应用导航态（appState / paused）仍留在 `Game`，因语义不同（前者属"对局存档"，后者属"会话视图"）。后续存档/读档只需序列化 `GameData`。

**3. 分离 UI 常量与逻辑常量** ✅

新增 `include/core/GameConstants.h` 存放逻辑常量（牌值范围、杯数、网格、AI 延迟等），`Constants.h` 引入它并仅保留像素坐标。`gameplay/Deck.cpp` 与 `tests/rules_debug.cpp` 改为只包含 `GameConstants.h`，不再拉入任何 UI 坐标；渲染/输入代码因 `Constants.h` 转引 `GameConstants.h`，调用点零改动。

### 优先级 2 — 功能牌完整化的前置工作

**4. 引入游戏事件队列** ✅（已于 2026-06-06 接入）

新增 `include/core/GameEvent.h`（`GameEventType` + `GameEvent`）。`Game` 持有 `eventQueue_`，并实现 `PublishEvent()` / `ProcessEventQueue()` / `TryVetoEvent()`：

- 跳过喵的使用现在走事件流：`ConfirmFunctionCard()` 发布 `FunctionCardUsed` 事件 → `ProcessEventQueue()` 先给反应钩子插队机会 → 未被取消才落地。
- **否决喵（Veto）已借此变为可用效果**：对手持有否决喵时，`TryVetoEvent()` 会消耗它并取消本次功能牌，原本"效果待接入"的 Veto 现已生效。
- 队列在各初始化点（`InitRound` / `InitFunctionMode` / `ReturnToHome`）随动画一并清空。

这是否决/打断类效果的通用基础，后续新功能牌只需发布事件即可获得被反应的能力。

**5. 功能牌剩余效果实现优先顺序**

| 牌名 | 难度 | 前置依赖 | 建议顺序 | 状态 |
|------|------|----------|----------|------|
| 否决喵（Veto） | 高 | 事件队列（第4条） | — | ✅ 已实现 |
| 冰冻喵（Freeze） | 低 | 无 | ① | ✅ 已实现 |
| 变小喵（Shrink） | 低 | 无 | ② | ✅ 已实现 |
| 破产喵（Bankrupt） | 低 | 无 | ③ | ✅ 已实现 |
| 发财喵（Fortune） | 低 | 无 | ④ | ✅ 已实现 |
| 贪心喵（Greed） | 中 | 无 | ⑤ | ✅ 已实现 |
| 兴奋喵（Excite） | 中 | 无 | ⑥ | ✅ 已实现 |
| 顺手牵喵（Steal） | 中 | 无 | ⑦ | ✅ 已实现 |
| 过河拆喵（Sabotage） | 中 | 无 | ⑧ | ✅ 已实现 |
| 变色喵（Recolor） | 高 | 多步目标选择 | ⑨ | ✅ 已实现 |

> 每张牌的效果语义、实现状态与所需的表现素材（状态标记 / 触发动画 / 音效）记录在 [FUNCTION_CARD_EFFECTS.md](FUNCTION_CARD_EFFECTS.md)。开发新功能牌时请同步该文档：先定义效果语义，再列出素材需求，最后标记实现状态。

### 优先级 3 — 体验提升（可随时插入）

**6. 动画缓动函数**

`UpdateAnimations()` 当前用线性插值，卡牌"匀速滑行"手感偏机械。一行改动即可明显改善：

```cpp
// 在 Game::UpdateAnimations() 中替换 t 的计算
float easedT = 1.0f - (1.0f - t) * (1.0f - t); // ease-out quad
```

**7. AI 升级（功能牌模式后期）**

普通模式的贪心 AI 已够用。功能牌模式引入博弈后建议改为 minimax（深度 2-3 层），或加入对手手牌的预测权重；否则功能牌 AI 会显得完全随机，破坏对战体验。
