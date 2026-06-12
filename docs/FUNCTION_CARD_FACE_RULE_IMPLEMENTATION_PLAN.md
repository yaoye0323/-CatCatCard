# 按牌面文字重做功能牌效果的实现建议

> 日期：2026-06-08
> 原则：功能牌效果必须服从当前 `assets/images/function_cards/*.jpg` 的牌面文字。代码、开发文档和 UI 说明均应向牌面文字对齐。

## 总体改造原则

上一份检查文档指出：当前代码效果与牌面文字大面积不一致。本方案反向处理：不改牌面文字，而是把功能牌系统改成牌面规则。

建议先做一层规则状态扩展，再逐张迁移：

1. 在 `GameData` 增加阶段跳过状态：
   - `playerSkipNextFunctionTurn` / `aiSkipNextFunctionTurn` 保留给「冰冻喵」。
   - 新增 `playerSkipNextNumberTurn` / `aiSkipNextNumberTurn` 给「跳过喵」。

2. 在 `Player` 增加数字牌阶段临时状态：
   - `extraNumberPlaysThisTurn` 或 `numberPlaysRemaining`，用于「兴奋喵」本回合打出两张数字牌。
   - 不再用 `nextNumberCardDoubled` 表达兴奋喵。

3. 在 `GameData` 或 `Game` 增加功能牌弃牌/打出历史：
   - `recentFunctionDiscards` 或 `recentFunctionPlayedCards`，用于「顺手牵喵」从最近 5 张功能牌中随机抽取。
   - 功能牌被消耗、被弃掉、被否决后都要统一进入该历史队列。

4. 增加多步 UI 状态：
   - 「贪心喵」：摸 2 张功能牌后，从自己的数字/功能手牌中选 1 张丢弃。
   - 「过河拆喵」：查看对手任意 3 张手牌后，选择其中 1 张丢弃。
   - 「破产喵」：双方丢弃所有数字牌。

5. `FunctionCard.cpp` 的 `description` 必须同步牌面文字，右键放大、选中说明、调试信息都使用同一套规则描述。

## 逐牌实现建议

### 兴奋喵 / `excite.jpg`

牌面文字：本回合可打出两张数字牌。

当前实现：下一张数字牌得分翻倍。

建议实现：

- 删除或停用 `Player::nextNumberCardDoubled` 在兴奋喵中的使用。
- 给当前使用者设置“本回合数字牌可额外放置 1 张”的状态，例如 `extraNumberPlaysThisTurn = 1`。
- 进入数字牌阶段后，玩家每成功放置 1 张数字牌就扣 1 次行动次数；次数未用完时不结束数字牌阶段。
- 摸数字牌是否消耗行动次数需要明确。建议按当前牌面“打出两张数字牌”理解：摸牌仍结束数字牌阶段，不享受额外出牌。
- AI 数字牌阶段也要支持连续放置两次，否则 AI 使用兴奋喵无效。

涉及文件建议：

- `include/gameplay/Player.h`：新增额外出牌状态。
- `src/GameMode.cpp`：`PlaceCardToCup` 成功后不要总是立刻 `EndAdvancedNumberPhase()`。
- `src/GameFunctionCombat.cpp` / `gameplay/FunctionEffect.cpp`：兴奋喵效果改为设置额外出牌状态。
- `gameplay/AI.cpp`：数字牌 AI 支持一次阶段内重复选牌。

### 冰冻喵 / `freeze.jpg`

牌面文字：使对方下回合跳过功能牌阶段。

当前实现：冻结一个杯位。

建议实现：

- 将冰冻喵改为无目标即时牌，不再进入杯位目标选择。
- 使用后设置 `opponentSkipNextFunctionTurn = true`。
- 保留 `Cup::frozen` 也可以，但不再由冰冻喵产生；如果没有别的功能使用，后续可以删除冻结相关状态和角标。
- 与「跳过喵」区分：冰冻跳过功能牌阶段，跳过喵跳过数字牌阶段。

涉及文件建议：

- `src/GameFunctionMode.cpp`：`ConfirmFunctionCard` 中将 Freeze 从目标牌列表移除，加入 Immediate 白名单。
- `gameplay/FunctionEffect.cpp`：Freeze 改为设置对方跳过功能牌阶段。
- `include/gameplay/Cup.h` / 渲染：冻结杯位标记按需废弃。
- `gameplay/AI.cpp`：Freeze 不再选目标，影响分按跳过对手功能牌阶段评估。

### 发财喵 / `fortune.jpg`

牌面文字：获得两张数字牌。

当前实现：立即获得 5 点额外分数。

建议实现：

- 发财喵改为无目标即时牌：从数字牌堆摸 2 张加入使用者数字手牌。
- 牌堆不足 2 张时按剩余数量摸牌，不报错。
- 该效果只改变手牌，不直接加分。
- 使用后仍走响应链；被否决则不摸牌。

涉及文件建议：

- `gameplay/FunctionEffect.cpp` 当前没有 `Deck` 引用，无法摸数字牌。建议把摸牌类效果放回 `Game` 层处理，或扩展 `EffectContext` 加入 `Deck& numberDeck`。
- `src/GameFunctionCombat.cpp`：结算 Fortune 时调用统一摸数字牌函数，并加摸牌动画。
- `gameplay/FunctionCard.cpp`：更新描述为“获得两张数字牌”。

### 变小喵 / `shrink.jpg`

牌面文字：使对方的一个已放置喵变为 1 分（当前格子效果维持不变）。

当前实现：目标杯位结算分减半。

建议实现：

- 目标限制改为“对方已占用杯位”。
- 效果不改变杯位颜色，也不改变格子倍率/颜色逻辑；只把已放置数字牌的基础点数视为 1。
- 推荐新增 `Cup::forcedCardValue = std::optional<int>`，结算时先把 `placedCard.value` 临时视作 1，再继续套用当前杯位效果：
  - 白杯：1 分。
  - 同色杯：2 分。
  - 异色杯：0 分。
- 若牌面文字里的“变为 1 分”要严格理解为最终分数 1，则和“当前格子效果维持不变”冲突。建议按“卡牌点数变为 1，格子效果照常”实现，更符合括号说明。

涉及文件建议：

- `include/gameplay/Cup.h`：用 `forcedCardValue` 替代或扩展 `shrink`。
- `include/gameplay/Rules.h`：计算时读取强制点数。
- `src/GameFunctionMode.cpp`：Shrink 目标限制为对方杯位。
- `gameplay/AI.cpp`：Shrink 目标按对方高点数/同色高收益杯位优先。

### 变色喵 / `recolor.jpg`

牌面文字：指定一个格子，可以将其改为其他颜色（包括变成普通格）。

当前实现：只能选已占用杯位，再从粉/绿/紫/白中选色。

建议实现：

- 目标从“已占用杯位”改为“任意可放置格子”，空格也允许变色。
- 颜色选项应包含所有格子颜色：粉、绿、紫、棕、白/普通。当前 UI 缺少棕色选项，需要补齐。
- 变色后，如果该格已放置数字牌，要立即重算分数；如果为空，只改变后续放置规则。
- “其他颜色”建议禁止选择当前颜色，避免无效操作。

涉及文件建议：

- `src/GameFunctionMode.cpp`：Recolor 使用独立 hit-test，不再复用 `HitFunctionTargetCup` 的 occupied 限制。
- `include/core/Constants.h` / `RenderSystem`：调色板从 4 个扩展到 5 个颜色按钮。
- `gameplay/FunctionEffect.cpp`：空杯也能修改 `cup.color`，已占用时重算分。
- `gameplay/AI.cpp`：AI 变色应选择目标颜色，而不是使用 `recolorSelectedColor_` 默认值。

### 否决喵 / `veto.jpg`

牌面文字：当对方宣称打出一张功能牌时，可以使用否决使该功能牌失效。

当前实现：基本对应。

建议实现：

- 保留响应型机制。
- 玩家响应 AI 时已经是手动选择，符合牌面。
- AI 响应玩家时当前是自动决策，也可接受；如果要严格模拟“可以使用”，后续可以让 AI 策略决定是否使用。
- 被否决的功能牌应进入功能牌弃牌/最近打出历史，供顺手牵喵使用。

涉及文件建议：

- `src/GameFunctionCombat.cpp`：确认被否决牌也进入功能牌弃牌历史。
- `gameplay/FunctionCard.cpp`：去掉“具体效果待定”。

### 拆迁喵 / `demolish.jpg`

牌面文字：拆掉并丢弃对方一个已放置的喵。

当前实现：玩家可以拆任意已占用杯位，AI 通常拆玩家杯位。

建议实现：

- 目标限制改为“对方已占用杯位”。
- 只丢弃该杯位的数字牌，并清空杯位占有状态。
- 如果保留冻结状态，按新牌面没有冻结保护说明，建议取消“冻结阻止拆迁”的限制；但若冰冻喵按牌面重做后不再冻结杯位，这个限制自然消失。

涉及文件建议：

- `src/GameFunctionMode.cpp`：Demolish 目标限制为对方杯位。
- `gameplay/AI.cpp`：保持目标为玩家杯位即可。
- `gameplay/FunctionEffect.cpp`：清空杯位后，可把被拆的数字牌加入弃牌记录，如后续需要弃牌堆。

### 破产喵 / `bankrupt.jpg`

牌面文字：双方丢弃所有数字牌。

当前实现：选择一个杯位，使其得分为 0。

建议实现：

- 改为无目标即时牌。
- 效果：双方手牌中的数字牌全部清空。
- 已经放在杯位上的数字牌是否丢弃？牌面写“数字牌”，但结合“手牌”语境不明确。建议按“双方手牌中的所有数字牌”实现，避免直接清空棋盘造成过大破坏；如果美术/规则文档后续明确是全场数字牌，再扩展。
- 因为会清空双方数字手牌，要确保数字牌阶段手牌为空时允许摸牌或结束，不要卡死。

涉及文件建议：

- `src/GameFunctionMode.cpp`：Bankrupt 从目标牌列表移除，加入 Immediate 白名单。
- `gameplay/FunctionEffect.cpp` 或 `Game` 层：清空 `data_.player.hand` 和 `data_.aiPlayer.hand`。
- `gameplay/AI.cpp`：评估双方手牌数量差，玩家手牌越多越值得使用。

### 贪心喵 / `greed.jpg`

牌面文字：获得两张功能牌，之后从手牌（数字/功能）中选择一张丢弃。

当前实现：获得 8 点额外分数，并跳过自己下一个功能牌阶段。

建议实现：

- 无目标即时牌。
- 使用者从功能牌堆摸 2 张功能牌。
- 然后进入“选择 1 张手牌丢弃”的强制状态，候选范围包括自己的数字牌手牌和功能牌手牌。
- 注意：贪心喵自身应先消耗，再摸 2 张，再从当前手牌中弃 1 张，避免玩家把已打出的贪心喵再弃掉。
- AI 使用时需要自动选择代价最低的牌丢弃：
  - 数字牌：低点数、当前难以得分颜色优先丢。
  - 功能牌：低影响评分牌优先丢。

涉及文件建议：

- `Game` 增加 `DiscardChoiceState`，记录当前要丢弃的玩家和候选类型。
- `InputSystem` / `RenderSystem`：支持在丢弃状态点击数字牌或功能牌。
- `src/GameFunctionCombat.cpp`：Greed 结算后不要直接回普通功能牌阶段，先进入丢弃状态。
- `gameplay/AI.cpp`：增加 `ChooseDiscardAfterGreed`。

### 跳过喵 / `skip.jpg`

牌面文字：使对方下回合跳过数字牌阶段。

当前实现：跳过对方下一个功能牌阶段。

建议实现：

- 跳过喵仍可作为主动牌和响应牌，但状态应改为 `opponentSkipNextNumberTurn = true`。
- `BeginAdvancedPhase(PlayerNumber/AINumber)` 时检查对应标志：
  - 如果玩家数字牌阶段被跳过，直接进入 AI 功能牌阶段。
  - 如果 AI 数字牌阶段被跳过，直接进入玩家功能牌阶段。
- 响应使用时不取消原功能牌，只挂数字牌阶段跳过，和当前响应设计保持一致。

涉及文件建议：

- `include/core/GameData.h`：新增跳过数字牌阶段状态。
- `src/GameFunctionMode.cpp`：`BeginAdvancedPhase` 增加 PlayerNumber/AINumber 跳过检查。
- `gameplay/FunctionEffect.cpp`：Skip 改写到 number skip 状态。
- `RenderSystem`：顶部提示从“待跳过功能牌”拆成“待跳过功能牌/数字牌”。

### 过河拆喵 / `sabotage.jpg`

牌面文字：查看对手任意 3 张手牌后，选择其中一张丢弃。

当前实现：移除对方一个已占用杯位。

建议实现：

- 改为手牌交互牌，不再选择杯位。
- “对手任意 3 张手牌”需要先定义手牌范围。建议包括对手数字牌和功能牌，因为牌面只写“手牌”，未限定类型。
- 如果对手总手牌数小于 3，则查看全部。
- 玩家使用时：
  - 进入查看状态，显示对手手牌背面或正面。
  - 玩家最多选择 3 张要查看。
  - 展示这 3 张正面，玩家选择其中 1 张丢弃。
- AI 使用时：
  - 直接从玩家全部手牌中按威胁评分抽取最多 3 张候选，再丢弃其中最高威胁牌。
  - 如果需要模拟“任意 3 张”，AI 可以优先查看最可能高价值的牌。

涉及文件建议：

- `Game` 增加 `HandInspectState`，记录被查看方、候选手牌、已选查看牌、待丢弃牌。
- `InputSystem`：支持点击对手手牌区域。
- `RenderSystem`：查看阶段显示被选中的 3 张手牌正面。
- `gameplay/AI.cpp`：增加对数字牌/功能牌统一估值函数。

### 顺手牵喵 / `steal.jpg`

牌面文字：从双方打出的最近 5 张功能牌中随机抽走一张加入己方手牌。

当前实现：夺取对方一个杯位的占有权。

建议实现：

- 改为无目标即时牌。
- 维护双方最近打出/丢弃的功能牌历史，最多保留 5 张可被抽取的功能牌。
- 使用后，从这个历史池随机抽 1 张加入使用者功能牌手牌，并从历史池移除该牌。
- 如果历史池为空，效果可以无事发生并提示“没有可牵走的功能牌”。
- 顺手牵喵自身是否先进入历史再抽取要明确。建议不允许抽到刚打出的自己，流程为：先结算效果，从旧历史抽取；结算完成后再把顺手牵喵加入历史。

涉及文件建议：

- `include/core/GameData.h`：新增 `std::deque<FunctionCard> recentFunctionCards` 或等价结构。
- `FunctionDeck` 或新建弃牌区工具：提供历史入队、随机抽取、容量裁剪。
- `src/GameFunctionCombat.cpp`：所有功能牌结算、被否决、被丢弃时统一记录历史。
- `gameplay/FunctionEffect.cpp`：Steal 改为从历史池抽牌。

## 推荐迁移顺序

1. 先修无 UI 多步依赖的即时牌：冰冻喵、发财喵、跳过喵、破产喵。
2. 再修目标型规则：拆迁喵、变小喵、变色喵。
3. 再修数字牌阶段流：兴奋喵。
4. 最后做复杂手牌/历史交互：贪心喵、过河拆喵、顺手牵喵。
5. 否决喵保留现有逻辑，只同步描述和弃牌历史记录。

这个顺序能先让多数牌面与效果对齐，同时把新增 UI 状态的风险集中到最后三张复杂牌。
