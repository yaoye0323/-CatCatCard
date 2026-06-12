# CatCatCard 项目架构文档

> 文档生成日期：2026-06-06  
> 技术栈：C++17 · SFML · CMake 3.28+  
> 平台：Windows  
> 窗口尺寸：1179 × 786 px（横向房间背景）

---

## 一、项目概述

CatCatCard 是一款双人回合制卡牌放置游戏。玩家与 AI 轮流将数字牌放入杯子，依照颜色匹配规则得分，先赢得 2 轮者获胜。游戏目前包含两种模式：

- **Normal Mode（普通模式）**：核心玩法，已完整实现
- **Function Mode（功能牌模式）**：引入 12 种特殊能力牌，当前为独立高级模式原型，部分效果已实现

---

## 二、目录结构

```
CatCatCard/
├── assets/                     # 运行时资源
│   ├── images/
│   │   ├── backgrounds/        # 5 种背景主题
│   │   ├── cards/              # 25 张数字牌正面 + 牌背
│   │   ├── cats/               # 4 色猫咪插图
│   │   ├── characters/         # 8 种玩家皮肤 + 1 个 AI 对手
│   │   ├── cups/               # 5 色杯子 + 3 种格位
│   │   ├── function_cards/     # 12 张功能牌正面 + 牌背
│   │   ├── placements/         # 20 张杯+猫组合图
│   │   └── ui/                 # 主页/商店/游戏控制 UI 精灵
│   └── fonts/                  # main.ttc（中文字体）
├── include/
│   ├── core/                   # Game.h · GameState.h · GameData.h
│   │                           # GameEvent.h · Constants.h · GameConstants.h
│   ├── gameplay/               # Card.h · Deck.h · Player.h · Cup.h
│   │                           # Rules.h · AI.h · FunctionCard.h
│   └── systems/                # RenderSystem.h · InputSystem.h · ResourceManager.h
├── src/
│   ├── main.cpp                # 程序入口
│   └── Game.cpp                # 主循环与状态机（约 970 行）
├── gameplay/
│   ├── Deck.cpp                # 数字牌堆管理
│   ├── FunctionCard.cpp        # 12 种功能牌定义
│   └── AI.cpp                  # AI 决策逻辑
├── systems/
│   ├── RenderSystem.cpp        # 渲染系统（约 1150 行）
│   ├── InputSystem.cpp         # 输入系统（约 330 行）
│   └── ResourceManager.cpp     # 纹理/字体缓存
├── tests/
│   └── rules_debug.cpp         # 规则单元测试
├── docs/                       # 项目文档
├── CMakeLists.txt
└── 素材/                        # 原始素材备份
```

---

## 三、整体架构

### 3.1 分层模型

```
┌─────────────────────────────────────────────────────┐
│                   main.cpp (入口)                    │
└──────────────────────┬──────────────────────────────┘
                       │
┌──────────────────────▼──────────────────────────────┐
│                    Game (核心层)                      │
│  · 主循环 Run()：ProcessEvents → Update → Render     │
│  · AppState / RoundState / TurnOwner 状态机          │
│  · 命令分发 HandleCommand()                          │
│  · 动画调度 UpdateAnimations()                       │
└─────┬────────────────┬────────────────┬─────────────┘
      │                │                │
┌─────▼──────┐  ┌──────▼──────┐  ┌─────▼──────────────┐
│InputSystem │  │RenderSystem │  │  Gameplay 模块       │
│ 事件→命令   │  │ 状态→画面   │  │  Deck / AI /        │
│ 碰撞检测   │  │ 动画渲染    │  │  FunctionCard /     │
└────────────┘  └─────────────┘  │  Rules              │
                                  └─────────────────────┘
                       │
               ┌───────▼──────────┐
               │ ResourceManager  │
               │ 纹理 / 字体缓存   │
               └──────────────────┘
```

### 3.2 数据流

```
SFML Event
    │
    ▼
InputSystem::Translate*()
    │  生成 InputCommand（enum）
    ▼
Game::HandleCommand()
    │  修改游戏状态数据
    ▼
Game::Update()          ←── AI::ChooseMove() / AI::ChooseFunctionCard()
    │  状态推进、动画入队
    ▼
RenderSystem::Draw*()   ←── ResourceManager::GetTexture()
    │  根据状态绘制画面
    ▼
SFML Window::display()
```

---

## 四、核心模块详解

### 4.1 状态机

**AppState**（应用级）

| 状态 | 说明 |
|------|------|
| `Home` | 主菜单 |
| `Shop` | 商店（皮肤/背景选择） |
| `Playing` | 普通模式对局中 |
| `FunctionMode` | 功能牌模式对局中 |

**RoundState**（轮次级，普通模式与功能牌高级模式共用）

| 状态 | 说明 |
|------|------|
| `Playing` | 当前轮进行中 |
| `Settled` | 本轮已结算，等待下一轮 |
| `MatchOver` | 整场结束（2 轮获胜） |

**AdvancedPhase**（功能牌高级模式阶段）

| 阶段 | 说明 |
|------|------|
| `PlayerFunction` | 玩家功能牌阶段：可使用功能牌或摸功能牌 |
| `PlayerNumber` | 玩家数字牌阶段：复用普通模式出牌/摸牌规则 |
| `AIFunction` | AI 功能牌阶段：当前自动摸功能牌占位 |
| `AINumber` | AI 数字牌阶段：复用普通 AI 贪心出牌规则 |

功能牌模式使用 `AppState::FunctionMode` + `AdvancedPhase` 推进完整高级回合流，并共用普通模式的三局两胜结算。

**TurnOwner**

| 值 | 说明 |
|----|------|
| `Player` | 玩家操作 |
| `AI` | AI 自动决策后行动 |

### 4.2 游戏规则（Rules.h）

```
白色杯：得分 = 卡牌数值
同色杯：得分 = 卡牌数值 × 2
异色杯：得分 = 0
```

9 个格位（3×3）中第 5 号为牌堆槽，其余 8 个为可放置杯位。先赢 2 轮者获胜整场。

### 4.3 AI 决策（AI.cpp）

当前策略：**贪心评分**

1. 枚举手牌 × 空杯的所有组合，计算 `Rules::Score(card, cup)` 得分
2. 选择得分最高的放置操作
3. 若所有放置均得 0 分，则执行抽牌

功能牌模式下 AI 分为两段：功能牌阶段当前选择跳过（存牌，不主动出功能牌）；AI 在响应连锁中可被动使用否决喵（100%）或跳过喵（20% 概率）反制玩家出牌（见 4.8）；数字牌阶段复用普通模式贪心 AI。主动评估并使用功能牌的 AI 尚未完成。

### 4.4 动画系统

`Game` 持有 `vector<CardFlightAnim>` 队列，每帧在 `UpdateAnimations()` 中推进：

- 动画时长：0.28 秒
- 进度：线性插值 `t = elapsed / duration`
- 位置：`start + (end - start) * t`
- 完成后由渲染系统以静态方式绘制目标位置

### 4.5 资源管理（ResourceManager）

- 懒加载纹理缓存（`map<string, sf::Texture>`）
- 字体从 `assets/fonts/main.ttc` 加载，支持中文 UTF-8 渲染
- 资产根路径在编译时通过 CMake 宏 `CATCATCARD_ASSET_DIR` 注入
- 背景图统一经 `RenderSystem::DrawBackground()` 绘制；对首页背景和房间背景源图自带的上下黑条做源区域裁剪，再铺满窗口，避免运行时出现黑边。

### 4.6 功能牌系统（FunctionCard.cpp）

12 种功能牌，按生效时机分三类：

| 类型 | 代表牌 | 状态 |
|------|--------|------|
| Immediate（立即生效） | 兴奋喵、发财喵、贪心喵 | 全部已实现 |
| RequiresTarget（需选目标） | 冰冻喵、变小喵、变色喵、拆迁喵、破产喵、过河拆喵、顺手牵喵 | 全部已实现 |
| Reaction（响应型） | 否决喵、跳过喵 | 跳过喵、否决喵已实现 |

> 冰冻喵与拆迁喵存在互动：冰冻喵给目标杯位置 `Cup::frozen`，被冻结的杯位无法被拆迁喵移除。
> 跳过喵与否决喵通过事件队列（见 4.7）协作：跳过喵发布 `FunctionCardUsed` 事件，对手若持否决喵则可在效果落地前取消。
> 功能牌使用不再直接消耗手牌，而是进入**响应连锁**（`ChainState::AwaitingResponse`）：AI 有机会用否决喵（100%）或跳过喵（20%）响应，之后 `ResolveFunctionChain()` 按顺序结算。
> 功能牌高级模式回合流为：玩家功能牌阶段 -> 玩家数字牌阶段 -> AI 功能牌阶段 -> AI 数字牌阶段。功能牌阶段九宫格中心显示功能牌牌堆，数字牌阶段同一位置切回普通牌堆；两者位置一致，区别仅在牌面/牌背样式。

### 4.7 事件队列（GameEvent）

`Game` 持有 `eventQueue_`，在功能牌使用等关键节点发布 `GameEvent`，由 `ProcessEventQueue()` 集中消费：

```
ConfirmFunctionCard()
   │ 发布 FunctionCardUsed 事件
   ▼
ProcessEventQueue()
   ├── TryVetoEvent()  ── 对手持否决喵 → 取消事件、消耗否决喵
   └── 未取消 → 效果落地（如挂"跳过下一回合"标志）
```

这是响应型/打断型功能牌的通用基础：新功能牌只需发布事件，即可获得被对手反应（如否决）的能力，无需在每个操作处手动检查。`GameEventType` 已预留 `CardPlaced` / `TurnEnded` / `RoundSettled` 等类型供后续扩展。

### 4.8 响应连锁（ChainState）— 双向

功能牌使用不再立即消耗手牌，而是进入响应连锁流程。该机制已实现**双向化**：玩家对 AI 和 AI 对玩家均通过同一套 `ChainState` 机制处理。

#### 玩家出牌 → AI 响应

```
玩家确认使用功能牌
   │
   ▼
BeginResponseWindow(cardIndex, cupTarget)
   │  cardIndex 保留在手牌中不消耗
   │  chainState_ = ChainState::AwaitingResponse
   │
   ▼
Update() 检测到 AwaitingResponse
   │  等待 AI_DELAY 秒后
   ▼
RunAIResponse()
   ├── AI 有否决喵 → 100% 使用，取消玩家功能牌（pendingCardIndex_ = -1）
   ├── AI 有跳过喵 → 20% 概率响应，给玩家挂跳过标记
   └── 否则 → 不做响应
   │
   ▼
ResolveFunctionChain()
   ├── 若 pendingCardIndex_ < 0 → 已被取消，直接结束
   ├── 否则 → 按类型应用效果（Skip/Demolish/Freeze）
   └── 消耗手牌 → EndFunctionPhase
```

架构层次：

| 层 | 职责 | 文件 |
|----|------|------|
| 状态 | `ChainState` 枚举 | `GameState.h` |
| 数据 | `chainState_`, `pendingCardIndex_`, `pendingTarget_` | `Game.h`（成员） |
| 驱动 | `Update()` → `RunAIResponse()` | `Game.cpp` |
| 结算 | `ResolveFunctionChain()` | `Game.cpp` |

#### AI 出牌 → 玩家响应

```
AI 功能牌阶段：AITryPlayFunctionCard()
   │  (70% 概率出牌，贪心选择目标)
   ▼
BeginPlayerResponseWindow(aiCardIndex, cupTarget)
   │  chainState_ = ChainState::AwaitingPlayerResponse
   │  
   ▼
HandleFunctionCommand() 检测到 AwaitingPlayerResponse
   ├── 点击否决喵 → 取消 AI 牌并消耗否决喵
   ├── 点击跳过喵 → 标记 aiSkipNextFunctionTurn + AI 牌仍结算
   └── 点击「不响应」→ ResolveAIFunctionChain()
   │
   ▼
ResolveAIFunctionChain()
   ├── 按 AI 牌类型应用效果（Demolish/Skip/Fortune/Recolor 等）
   └── 消耗 AI 手牌 → EndFunctionPhase
```

#### 架构总览

| 层 | 职责 | 文件 |
|----|------|------|
| 状态 | `ChainState` 枚举（含 `AwaitingResponse` / `AwaitingPlayerResponse`）| `GameState.h` |
| 数据 | `chainState_`, `pendingCardIndex_`, `pendingTarget_`, `aiPendingCardIndex_` | `Game.h`（成员） |
| AI 出牌 | `AITryPlayFunctionCard()` + `PickAIFunctionTarget()` | `Game.cpp` |
| 驱动 | `Update()` → `RunAIResponse()` / `HandleFunctionCommand()` | `Game.cpp` |
| 结算 | `ResolveFunctionChain()` / `ResolveAIFunctionChain()` | `Game.cpp` |

**设计要点**：
- 响应等待期间输入锁定（`HandleFunctionCommand` 先检查 `chainState_`）
- AI 响应通过 `std::rand()` 概率决策（否决100%，跳过20%）
- 目标型牌的杯位索引存入 `pendingTarget_`，在连锁结算时才真正写杯
- 玩家响应通过 UI 交互驱动（点击功能牌选择反制，或点击「不响应」按钮跳过）

---

## 五、关键文件速查

| 文件 | 行数 | 职责 |
|------|------|------|
| [src/Game.cpp](../src/Game.cpp) | ~970 | 主循环、状态机、命令处理、动画调度 |
| [systems/RenderSystem.cpp](../systems/RenderSystem.cpp) | ~1150 | 所有画面绘制逻辑 |
| [systems/InputSystem.cpp](../systems/InputSystem.cpp) | ~330 | 事件→命令翻译、碰撞检测 |
| [gameplay/AI.cpp](../gameplay/AI.cpp) | ~80 | AI 决策 |
| [gameplay/FunctionCard.cpp](../gameplay/FunctionCard.cpp) | ~120 | 功能牌定义与效果 |
| [include/core/Constants.h](../include/core/Constants.h) | — | UI 像素坐标常量（转引 GameConstants.h） |
| [include/core/GameConstants.h](../include/core/GameConstants.h) | — | 逻辑常量（牌值、杯数、AI 延迟） |
| [include/core/GameData.h](../include/core/GameData.h) | — | 对局模型数据聚合（可序列化状态） |
| [include/core/GameEvent.h](../include/core/GameEvent.h) | — | 游戏事件类型定义 |
| [include/gameplay/Rules.h](../include/gameplay/Rules.h) | — | 得分规则（纯函数） |
| [CMakeLists.txt](../CMakeLists.txt) | — | 构建配置 |

---

## 六、资产规模

| 类别 | 数量 |
|------|------|
| 背景主题 | 5 |
| 数字牌正面 | 25（4色 × 6值，部分共享） |
| 功能牌 | 12 + 牌背 |
| 角色皮肤 | 8 + AI 对手 1 |
| 杯+猫组合图 | 20 |
| 总图片资产 | 113+ |

---

## 七、构建说明

```bash
cmake -B build-local -S . -DCMAKE_BUILD_TYPE=Release
cmake --build build-local
# 产出：build-local/bin/CatCatCard.exe
#       build-local/bin/CatCatCardRulesTest.exe
```

---

## 八、开发进度摘要

### 已完成
- 完整普通模式对局流程（主菜单 → 商店 → 对局 → 回合结算 → 整场结束）
- 卡牌飞行动画、淡入结果显示
- 角色皮肤 / 背景主题选择
- 暂停 / 恢复机制
- 功能牌高级模式框架（功能牌阶段/数字牌阶段回合流、UI、摸牌、选牌、跳过喵、拆迁喵、否决喵、冰冻喵效果）

### 已完成
- 全部 12 种功能牌效果实现（含响应连锁和多步交互状态机）

### 已完成
- 响应连锁双向化（AI 主动出牌 + 玩家响应窗口）
- AI 主动出牌决策（贪心评估 + 目标选择）

### 进行中
- 功能牌 AI 升级（更智能的决策策略）

### 计划中
- 商店货币与持久化
- 设置页面（难度、显示选项）
- 规则/教程界面
- 音效与背景音乐
- 更流畅的动画曲线（缓动函数）
