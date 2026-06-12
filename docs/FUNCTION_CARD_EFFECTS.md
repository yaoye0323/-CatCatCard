# 功能牌效果与素材需求

> 最后更新：2026-06-07
> 本文档记录每张功能牌的效果语义、实现状态，以及实现/打磨该效果所需的美术与音效素材。
> 开发新功能牌时，请在此同步：先定义效果语义，再列出需要的素材，最后标记实现状态。

牌面底图素材已全部就位（见 [ASSET_MANIFEST.md](ASSET_MANIFEST.md) 的 Function Cards 一节，`assets/images/function_cards/{name}.jpg`）。本文档关注的是**效果表现素材**——触发动画、状态标记、音效——这些目前大多缺失，效果暂用程序绘制的图元占位。

当前功能牌模式已接入规则对齐的回合流：玩家功能牌阶段（自动发放 1 张 + 选择使用/跳过存牌）→ 玩家数字牌阶段 → AI 功能牌阶段（自动发放 + 跳过存牌）→ AI 数字牌阶段 → 结算。

**响应连锁机制（双向）**：
- **玩家 → AI**：玩家使用功能牌后进入 `ChainState::AwaitingResponse`，AI 延迟后可用否决喵(100%)/跳过喵(20%)反制
- **AI → 玩家**：AI 在功能牌阶段有 70% 概率主动出牌，进入 `ChainState::AwaitingPlayerResponse`，玩家可用手中否决喵/跳过喵反制，或点击「不响应」跳过

连锁结算在响应后统一执行（`ResolveFunctionChain` / `ResolveAIFunctionChain`），期间输入锁定。详情见架构文档 4.8 节。

## 素材命名约定（建议）

为后续接入统一规划，效果表现素材建议按如下路径组织：

- 状态标记图标：`assets/images/effects/marker_{effect}.png`（如 `marker_freeze.png`）
- 触发动画帧/序列：`assets/images/effects/anim_{effect}/`（或单张 spritesheet）
- 音效：`assets/audio/sfx/{effect}.ogg`

以上为提案路径，接入时如有调整请回填本文档与 ASSET_MANIFEST。

---

## 已实现效果

### 破产喵 / Bankrupt
- **时机**：RequiresTarget
- **效果**：选择一个已占用杯位，使其结算得分为 0（`Cup::bankrupt = true` → `Rules::CalculateScore` 直接返回 0）。
- **实现**：`Cup::bankrupt` 标志位；`Rules::CalculateScore` 最先检查 `cup.bankrupt`，优先级高于 shrink 和颜色匹配。
- **素材现状**：程序绘制的深灰半透明叠加 + 红色"破"角标。
- **建议补充素材**：
  - `marker_bankrupt.png`：破碎/归零图标。
  - `sfx/bankrupt.ogg`：破产音效。

### 发财喵 / Fortune
- **时机**：Immediate（立即生效，无需选择目标）
- **效果**：立即获得 5 点额外分数。该分数计入 `Player::functionBonusScore`，随回合重置清零。
- **实现**：`Player` 新增 `functionBonusScore` 字段；`CalculateTotalScore` 追加奖励分；效果走响应连锁（AI 可否决/跳过）。
- **素材现状**：纯文字消息通知，无专属视觉标记。
- **建议补充素材**：
  - 金币/加分飘字特效（可复用 shop 的 `coin.png` 资源路径）。
  - `sfx/fortune.ogg`：发财音效。

### 贪心喵 / Greed
- **时机**：Immediate（立即生效，无需选择目标）
- **效果**：获得 8 点额外分数，但下回合功能牌阶段被跳过。高回报、高代价。
- **实现**：组合 `functionBonusScore += 8` 与 `playerSkipNextFunctionTurn = true`；走响应连锁（AI 可否决/跳过）。
- **素材现状**：纯文字消息通知，无专属视觉标记。
- **建议补充素材**：
  - 收益 + 代价的双段提示特效（加分飘字 + 跳过标记联动）。
  - `sfx/greed.ogg`：贪心音效。

### 兴奋喵 / Excite
- **时机**：Immediate（立即生效，无需选择目标）
- **效果**：本回合下一张数字牌得分翻倍（`Player::nextNumberCardDoubled = true` → `PlaceCardToCup` 中翻倍后自动清除）。
- **实现**：`Player` 新增 `nextNumberCardDoubled` 字段；`PlaceCardToCup` 检查该标志，得分 `*= 2` 后复位；走响应连锁（AI 可否决/跳过）。
- **素材现状**：纯文字消息通知，无专属视觉标记。
- **建议补充素材**：
  - `marker_excite.png`：增益光环/上升箭头，提示玩家处于翻倍状态。
  - `sfx/excite.ogg`：兴奋音效。

### 顺手牵喵 / Steal
- **时机**：RequiresTarget
- **效果**：选择一个对方已占用杯位，将其占有者改为己方（牌和杯位不变，但结算分数归自己）。
- **实现**：`SelectFunctionTarget` 中检查 `owner == TurnOwner::AI`（只限对方杯位）和 `frozen` 保护；`ResolveFunctionChain` 中 `cup.owner = TurnOwner::Player`。
- **素材现状**：无专属视觉标记。
- **建议补充素材**：
  - `anim_steal/`：卡牌从对方杯位移向己方区域的动画（尽管实际不移动位置，视觉反馈可增强手感）。
  - `sfx/steal.ogg`：偷取音效。

### 过河拆喵 / Sabotage
- **时机**：RequiresTarget
- **效果**：选择一个对方已占用杯位，移除其中的卡牌（杯位恢复空置）。被冻结的杯位无法被拆除。
- **实现**：与 Steal 共享目标选择检查（`owner == AI`、`frozen` 保护）；`ResolveFunctionChain` 中执行与 Demolish 相同的清空逻辑。
- **素材现状**：无专属动画，杯位直接清空。
- **建议补充素材**：
  - `anim_sabotage/`：破坏特效。
  - `sfx/sabotage.ogg`：拆除音效。

### 变小喵 / Shrink
- **时机**：RequiresTarget
- **效果**：选择一个已占用杯位，将该杯位的结算得分减半（向下取整）。白杯 5→2，同色双倍 10→5，低分牌影响较小。
- **实现**：`Cup::shrink` 标志位；`Rules::CalculateScore` 中若 `cup.shrink` 则 `score /= 2`；功能牌模式渲染时给被削弱杯位绘制紫色半透明叠加 + "缩"角标。
- **素材现状**：程序绘制的紫色叠加和文字"缩"，为临时占位。
- **建议补充素材**：
  - `marker_shrink.png`：缩小/向下箭头标记，叠在被削弱杯位上。
  - `sfx/shrink.ogg`。

### 跳过喵 / Skip
- **时机**：Reaction（经事件队列发布 `FunctionCardUsed`）
- **效果**：跳过对方下一个功能牌回合。
- **实现**：状态标志 `data_.aiSkipNextFunctionTurn` / `playerSkipNextFunctionTurn`；顶部用文字"AI 待跳过 / 玩家待跳过"提示。
- **素材现状**：纯文字占位。
- **建议补充素材**：
  - `marker_skip.png`：挂在被跳过一方头像旁的"暂停/禁止"图标，替代文字。
  - `sfx/skip.ogg`：使用音效。

### 拆迁喵 / Demolish
- **时机**：RequiresTarget
- **效果**：选择一个已占用杯位并移除其卡牌（杯位恢复空置）。被冻结的杯位无法移除。
- **实现**：`SelectFunctionTarget` 清空目标杯位；目标选择期用黄色描边高亮可选杯位。
- **素材现状**：无专属动画，杯位直接清空。
- **建议补充素材**：
  - `anim_demolish/`：卡牌被移除时的碎裂/拆除动画序列。
  - `sfx/demolish.ogg`：拆除音效。

### 否决喵 / Veto
- **时机**：Reaction
- **效果**：对手使用功能牌时，自动消耗手中的否决喵取消该效果（当前为自动触发，未来可改为玩家手动选择时机）。
- **实现**：`TryVetoEvent` 在事件落地前检查对手手牌并取消事件。
- **素材现状**：纯文字提示"使用否决喵取消了……"。
- **建议补充素材**：
  - `anim_veto/`：打断/驳回的弹出特效，叠在被否决的功能牌上。
  - `sfx/veto.ogg`：否决音效。

### 冰冻喵 / Freeze
- **时机**：RequiresTarget
- **效果**：选择一个已占用杯位将其冻结（`Cup::frozen = true`）。被冻结的杯位无法被拆迁喵移除。
- **实现**：`SelectFunctionTarget` 置 `frozen` 标志；功能牌模式渲染时给冻结杯位绘制冰蓝半透明描边 + "冻"角标。
- **素材现状**：程序绘制的冰蓝描边和文字"冻"，为临时占位。
- **建议补充素材**：
  - `marker_freeze.png`：冰晶/霜冻覆盖图，叠在冻结杯位上，替代程序描边。**优先级最高**——目前占位最明显。
  - `anim_freeze/`：施加冻结时的结冰动画（可选，提升手感）。
  - `sfx/freeze.ogg`：结冰音效。

### 变色喵 / Recolor
- **时机**：RequiresTarget（两步交互：选杯位 → 选颜色）
- **效果**：选择一个已占用杯位，然后从调色板（粉/绿/紫/白）中选择目标颜色，杯位颜色变为该色，并重新计算得分。
- **实现**：`waitingForFunctionTarget_`（第一步）→ `waitingForRecolorColor_` + `recolorTargetCup_`（第二步）；`ResolveFunctionChain` 中 `cup.color = selectedColor` 并重新计分；走响应连锁。
- **素材现状**：程序绘制的 4 个颜色色块按钮，文字标签。
- **建议补充素材**：
  - `ui/recolor_palette.png`：颜色选择面板 UI 素材（替换程序色块）。
  - `anim_recolor/`：变色过渡动画。
  - `sfx/recolor.ogg`。

---

## 素材需求汇总（供美术/音效参考）

| 优先级 | 素材 | 用途 | 关联牌 |
|--------|------|------|--------|
| 高 | `effects/marker_freeze.png` | 替代冻结杯位的程序占位标记 | 冰冻喵 |
| 中 | `effects/marker_shrink.png` | 削弱标记 | 变小喵 |
| 中 | `effects/marker_bankrupt.png` | 归零标记 | 破产喵 |
| 中 | `effects/marker_skip.png` | 被跳过一方的状态图标 | 跳过喵 |
| 中 | `effects/marker_excite.png` | 增益光环/翻倍提示 | 兴奋喵 |
| 中 | `audio/sfx/{skip,demolish,veto,freeze,shrink,bankrupt,fortune,greed,excite,steal,sabotage,recolor}.ogg` | 已实现效果的音效 | 已实现 12 张 |
| 低 | `effects/anim_{demolish,veto,steal,sabotage,recolor}/` | 触发动画 | 多张 |

> 注：当前所有"已实现效果"在无对应素材时均有程序绘制的图元/文字占位，不会因缺素材而崩溃；补充素材属于打磨项。
