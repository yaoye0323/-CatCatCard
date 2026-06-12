# 功能牌牌面对齐改造 — 开发阶段文档

> 日期：2026-06-08
> 目标：功能牌代码效果完全对齐 assets/images/function_cards/*.jpg 的牌面文字
> 依据：[FUNCTION_CARD_FACE_RULE_IMPLEMENTATION_PLAN.md](FUNCTION_CARD_FACE_RULE_IMPLEMENTATION_PLAN.md)
> 检查：[FUNCTION_CARD_TEXT_AUDIT.md](FUNCTION_CARD_TEXT_AUDIT.md)
> 总体状态：已完成全部 5 阶段，剩余分支状态/手牌交互 UI 待后续迭代

---

## 阶段 0：数据结构扩展（全局基础）

> 状态：✅ 已完成

在开始改造功能牌效果之前，先扩展全局数据结构和上下文，使后续各阶段可以直接使用新增字段。

### 变更清单

| 文件 | 变更 |
|------|------|
| `include/core/GameData.h` | 新增 `playerSkipNextNumberTurn` / `aiSkipNextNumberTurn`；新增 `recentFunctionCards` 历史队列 |
| `include/gameplay/Player.h` | 新增 `extraNumberPlaysThisTurn`；移除 `nextNumberCardDoubled` |
| `include/gameplay/Cup.h` | 以 `forcedCardValue` 替代 `shrink`；移除 `frozen`/`bankrupt` 废弃字段 |
| `include/gameplay/FunctionEffect.h` | `EffectContext` 新增 `Deck& numberDeck`、`FunctionDeck& functionDeck`、功能牌历史引用 |
| `include/core/GameState.h` | 新增 `ChainState::AwaitingDiscard`、`ChainState::AwaitingHandInspect` |
| `include/gameplay/FunctionCard.h` | `FunctionEffectTiming` 保持不变，运行时部分卡牌的时机改变 |
| `include/gameplay/Rules.h` | `CalculateScore` 增加 `forcedCardValue` 检查 |

### 设计决策

- `forcedCardValue` 为 `std::optional<int>`，设置后该杯位以 1 分计算基础分，格子倍率不受影响
- 功能牌历史 `recentFunctionCards` 使用 `std::deque<FunctionCard>`，固定容量 5 张
- 丢弃状态 `AwaitingDiscard` / 手牌查看状态 `AwaitingHandInspect` 先定义为链状态占位，UI 交互后续补齐

---

## 阶段 1：无 UI 多步依赖的即时牌

> 状态：✅ 已完成
> 范围：冰冻喵、发财喵、跳过喵、破产喵

### 1.1 冰冻喵（Freeze）

**牌面**：使对方下回合跳过功能牌阶段。
**改造**：从目标选择改为即时牌。

| 文件 | 变更 |
|------|------|
| `gameplay/FunctionCard.cpp` | timing 改为 Immediate；description 改为牌面文字 |
| `gameplay/FunctionEffect.cpp` | 不再操作杯位；改为设置 `ctx.opponentSkipNext = true` |
| `src/GameFunctionMode.cpp` | 从 `ConfirmFunctionCard` 目标列表移除 Freeze；从目标选择 list 移除 |
| `gameplay/AI.cpp` | `ChooseFunctionMove` 中 Freeze 不再选目标，impact 改为 5；`PickFunctionTarget` 移除 Freeze 的逻辑 |

### 1.2 发财喵（Fortune）

**牌面**：获得两张数字牌。
**改造**：从 +5 分改为摸 2 张数字牌。

| 文件 | 变更 |
|------|------|
| `gameplay/FunctionCard.cpp` | description 改为牌面文字 "获得两张数字牌" |
| `gameplay/FunctionEffect.cpp` | 不再加分；改为调用摸数字牌函数（EffectContext 新增 numberDeck 引用） |
| `src/GameFunctionCombat.cpp` | `ResolveFunctionChain` / `ResolveAIFunctionChain` 中加入摸牌动画触发 |
| `gameplay/AI.cpp` | `ChooseFunctionMove` 中 Fortune 的 impact 评估调整 |

注意事项：Fortune 效果需要在 `EffectContext` 中塞入数字牌堆和手牌引用。摸牌数量不足 2 张时按实际剩余摸取，不报错。

### 1.3 跳过喵（Skip）

**牌面**：使对方下回合跳过数字牌阶段。
**改造**：从跳过功能牌阶段改为跳过数字牌阶段。

| 文件 | 变更 |
|------|------|
| `include/core/GameData.h` | 新增 `playerSkipNextNumberTurn` / `aiSkipNextNumberTurn`（阶段 0 已做） |
| `gameplay/FunctionCard.cpp` | description 改为牌面文字 "使对方下回合跳过数字牌阶段" |
| `gameplay/FunctionEffect.cpp` | 改为设置 `ctx.opponentSkipNext = true`（对应 number skip 状态） |
| `src/GameFunctionMode.cpp` | `BeginAdvancedPhase` 中 PlayerNumber/AINumber 前检查对应 number skip 标志 |
| `src/Game.cpp` / 渲染 | 顶部提示用语区分 "跳过功能牌" / "跳过数字牌" |

设计决策：跳过喵保留在 Immediate 列表，不使用事件队列。响应链中使用时，AI/玩家的响应逻辑保持现有模式。

### 1.4 破产喵（Bankrupt）

**牌面**：双方丢弃所有数字牌。
**改造**：从目标杯位得分归零改为清空双方数字手牌。

| 文件 | 变更 |
|------|------|
| `gameplay/FunctionCard.cpp` | timing 改为 Immediate；description 改为牌面文字 |
| `gameplay/FunctionEffect.cpp` | 改为清空 `ctx.sourcePlayer.hand` 和 `ctx.opponentPlayer.hand` |
| `src/GameFunctionMode.cpp` | 从 `ConfirmFunctionCard` 目标列表移除 Bankrupt；从目标选择 list 移除 |
| `gameplay/AI.cpp` | 评估影响改为双方手牌数量差，玩家手牌越多越值得使用 |

注意事项：清空手牌后要确保数字牌阶段手牌为空时没有卡死路径。

---

## 阶段 2：目标型规则

> 状态：✅ 已完成
> 范围：拆迁喵、变小喵、变色喵

### 2.1 拆迁喵（Demolish）

**牌面**：拆掉并丢弃对方一个已放置的喵。
**改造**：增加目标归属限制为对方杯位，移除冻结保护检查。

| 文件 | 变更 |
|------|------|
| `src/GameFunctionMode.cpp` | `SelectFunctionTarget` 中 Demolish 增加 `owner == AI` 检查；移除 frozen 检查 |
| `gameplay/FunctionCard.cpp` | description 更新 |
| `gameplay/AI.cpp` | `PickFunctionTarget` 和 `ChooseFunctionMove` 中移除 Demolish 的 frozen 过滤 |

### 2.2 变小喵（Shrink）

**牌面**：使对方的一个已放置喵变为 1 分（当前格子效果维持不变）。
**改造**：从得分减半改为强制点数 1，目标限制为对方杯位。

| 文件 | 变更 |
|------|------|
| `include/gameplay/Cup.h` | 新增 `std::optional<int> forcedCardValue`；保留 `shrink` 兼容（后续废弃） |
| `include/gameplay/Rules.h` | `CalculateScore` 增加 forcedCardValue 检查 |
| `src/GameFunctionMode.cpp` | `SelectFunctionTarget` 中 Shrink 增加 `owner == AI` 检查 |
| `gameplay/FunctionEffect.cpp` | 改为设置 `cup.forcedCardValue = 1` |
| `gameplay/FunctionCard.cpp` | description 更新 |
| `gameplay/AI.cpp` | `ChooseFunctionMove` 和 `PickFunctionTarget` 中 target 限制为对方；impact 按得分差评估 |

设计决策：通过 `forcedCardValue` 实现 "基础分变 1，格子倍率照常"。白杯 1 分，同色 2 分，异色 0 分，与原牌面括号说明一致。

### 2.3 变色喵（Recolor）

**牌面**：指定一个格子，可以将其改为其他颜色（包括变成普通格）。
**改造**：目标从已占用杯位扩展到任意可放置格子；增加棕色选项。

| 文件 | 变更 |
|------|------|
| `src/GameFunctionMode.cpp` | `HitFunctionTargetCup` 变体函数允许空杯；`Recolor` 使用独立 hit-test 函数 |
| `include/core/Constants.h` / 渲染相关 | 调色板从 4 色扩展到 5 色（粉/绿/紫/棕/白） |
| `gameplay/FunctionEffect.cpp` | 空杯也能修改 `cup.color`；已占用时重算分 |
| `gameplay/FunctionCard.cpp` | description 更新 |
| `gameplay/AI.cpp` | `ChooseFunctionMove` 中 Recolor target 可选空杯；目标颜色改为 AI 自主决策（而非使用默认白色） |

---

## 阶段 3：数字牌阶段流

> 状态：🔄 已实现基础版本；分支状态 UI 和 AI 连续选牌待后续迭代
> 范围：兴奋喵

### 3.1 兴奋喵（Excite）

**牌面**：本回合可打出两张数字牌。
**改造**：从下一张数字牌得分翻倍改为本回合可额外放一张数字牌。

| 文件 | 变更 |
|------|------|
| `include/gameplay/Player.h` | 新增 `extraNumberPlaysThisTurn = 0`；移除 `nextNumberCardDoubled`（阶段 0 已做） |
| `src/GameMode.cpp` | `PlaceCardToCup` 成功后不再总是 `EndAdvancedNumberPhase`；改为检查 `extraNumberPlaysThisTurn` |
| `gameplay/FunctionEffect.cpp` | Excite 改为设置 `ctx.sourcePlayer.extraNumberPlaysThisTurn = 1` |
| `src/GameFunctionMode.cpp` | `IsAdvancedPlayerNumberPhase` 中处理额外出牌逻辑 |

设计决策：摸牌仍消耗回合（结束数字牌阶段），不享受额外出牌。额外出牌只在放置数字牌时消耗次数。

---

## 阶段 4：复杂手牌/历史交互

> 状态：🔄 基础数据结构与效果逻辑完成，分支状态 UI（丢弃选择面板/对手手牌查看）待渲染实现
> 范围：贪心喵、过河拆喵、顺手牵喵

### 4.1 贪心喵（Greed）

**牌面**：获得两张功能牌，之后从手牌（数字/功能）中选择一张丢弃。
**改造**：从 +8 分 + 跳过功能牌阶段改为摸 2 张功能牌 + 弃 1 张手牌。

| 文件 | 变更 |
|------|------|
| `gameplay/FunctionEffect.cpp` | 摸 2 张功能牌加入使用者手牌；之后触发丢弃状态 |
| `src/GameFunctionCombat.cpp` | `ResolveFunctionChain` / `ResolveAIFunctionChain` 中 Greed 结算后进入丢弃状态 |
| `gameplay/FunctionCard.cpp` | description 更新 |
| `gameplay/AI.cpp` | 评估改为 2 功能牌收益 - 最低丢弃代价 |

设计决策：贪心喵自身先消耗，再摸 2 张，最后从当前手牌弃 1 张。丢弃状态通过 `ChainState::AwaitingDiscard` 标记。AI 自动选择最低价值牌丢弃。

### 4.2 过河拆喵（Sabotage）

**牌面**：查看对手任意 3 张手牌后，选择其中一张丢弃。
**改造**：从移除杯位改为手牌查看 + 丢弃。

| 文件 | 变更 |
|------|------|
| `src/GameFunctionMode.cpp` | Sabotage 从目标选择列表移除；改为触发手牌查看状态 |
| `gameplay/FunctionEffect.cpp` | 改为展示对手手牌 + 丢弃逻辑 |
| `gameplay/FunctionCard.cpp` | description 更新；timing 从 RequiresTarget 改为 Immediate（手牌交互） |
| `gameplay/AI.cpp` | AI 使用时自动按威胁评分选牌丢弃 |

设计决策：对手手牌少于 3 张时查看全部。玩家使用时需进入查看状态（渲染层待实现）。AI 自动评估玩家手牌后按最大威胁丢弃。

### 4.3 顺手牵喵（Steal）

**牌面**：从双方打出的最近 5 张功能牌中随机抽走一张加入己方手牌。
**改造**：从夺取杯位改为从功能牌历史池随机抽牌。

| 文件 | 变更 |
|------|------|
| `include/core/GameData.h` | 新增 `recentFunctionCards` 队列（阶段 0 已做） |
| `src/GameFunctionCombat.cpp` | 所有功能牌消耗（结算/否决/丢弃）后统一写入历史 |
| `gameplay/FunctionEffect.cpp` | Steal 改为从历史池随机抽牌，从历史池移除，加入使用者手牌 |
| `gameplay/FunctionCard.cpp` | description 更新；timing 从 RequiresTarget 改为 Immediate |
| `gameplay/AI.cpp` | Steal 不再选目标，改为评估历史池中有价值的牌数 |

设计决策：顺手牵喵自身先结算（从旧历史抽取），结算完成后再将顺手牵喵加入历史，避免抽到刚打出的自己。历史池为空时提示无事发生。

---

## 阶段 5：否决喵同步 + 历史追踪

> 状态：✅ 已完成
> 范围：否决喵 description 更新、功能牌历史统一追踪

### 5.1 否决喵（Veto）

**牌面**：当对方宣称打出一张功能牌时，可以使用否决使该功能牌失效。
**现状**：双向响应链已实现，玩家手动选择，AI 自动决策。
**改造**：仅同步 `FunctionCard.cpp` 中的 description，去掉 "具体效果待定"。

### 5.2 功能牌历史统一追踪

所有功能牌在以下时机加入 `recentFunctionCards` 队列：
- 玩家主动打出并结算
- AI 主动打出并结算
- 被否决喵取消
- 被丢弃

队列采用 FIFO，最多保留 5 张。顺手牵喵从该队列随机抽取。

---

## 各阶段文件变更汇总

| 文件 | 阶段 0 | 阶段 1 | 阶段 2 | 阶段 3 | 阶段 4 | 阶段 5 |
|------|--------|--------|--------|--------|--------|--------|
| `include/core/GameData.h` | ✅ | | | | | |
| `include/core/GameState.h` | ✅ | | | | | |
| `include/gameplay/Player.h` | ✅ | | | | | |
| `include/gameplay/Cup.h` | ✅ | | | | | |
| `include/gameplay/Rules.h` | ✅ | | | | | |
| `include/gameplay/FunctionEffect.h` | ✅ | | | | | |
| `gameplay/FunctionCard.cpp` | | ✅ | ✅ | | ✅ | ✅ |
| `gameplay/FunctionEffect.cpp` | | ✅ | ✅ | | ✅ | |
| `gameplay/FunctionDeck.cpp` | | | | | ✅ | |
| `src/GameFunctionMode.cpp` | | ✅ | ✅ | ✅ | ✅ | |
| `src/GameFunctionCombat.cpp` | | ✅ | | | ✅ | ✅ |
| `src/GameMode.cpp` | | | | ✅ | | |
| `src/Game.cpp` | | ✅ | | | | |
| `include/core/Game.h` | ✅ | | | | ✅ | |
| `gameplay/AI.cpp` | | ✅ | ✅ | | ✅ | |

---

## 后续待办 / 已知限制

1. **阶段 4 UI 渲染**：贪心喵的丢弃选择面板、过河拆喵的对手手牌查看面板、顺手牵喵的抽牌动画目前使用文字提示 + 链状态标记，实际渲染组件待添加。
2. **兴奋喵 AI 连续出牌**：AI 数字牌阶段的 `ChooseMove` 目前一次调用即结束回合，不支持两次连续放置。完善后 AI 可在兴奋喵状态下连续放置两次数字牌。
3. **变色喵棕色材质**：需要棕色杯位/格子素材 `cup_brown.png` / `tile_brown.png`，当前依赖同色杯位素材是否存在。
4. **功能牌历史 UI 展示**：顺手牵喵使用时可展示历史池中的功能牌列表。
5. **测试覆盖**：各卡牌新效果对应的规则测试用例待补。
