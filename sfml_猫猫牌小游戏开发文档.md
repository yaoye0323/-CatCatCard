# SFML 猫猫牌小游戏开发文档（已同步）

> 最后同步时间：2026-06-08
> 当前代码状态：**大幅超越原始七阶段计划**，已进入产品完善期。

---

## 1. 项目概述

### 1.1 项目名称

**猫猫牌小游戏（CatCatCard）**

### 1.2 项目类型

基于 **C++17 + SFML 图形库** 开发的双人回合制卡牌对战游戏（玩家 vs AI）。

### 1.3 编译要求

- CMake 3.28+
- C++17 编译器（MSVC / GCC / Clang）
- SFML（通过 FetchContent 自动拉取，需有本地缓存加速）
- 支持中文显示的字体文件（已内置于 `assets/fonts/main.ttc`）

---

## 2. 当前实现功能清单

### 2.1 基础游戏系统 ✅

| 功能 | 状态 | 说明 |
|------|------|------|
| 游戏主循环 | ✅ | `Game::Run()` 事件处理→更新→渲染 |
| 窗口创建 | ✅ | 动态尺寸，根据背景图决定，默认 1179×786 |
| 帧率限制 | ✅ | 60 FPS |
| 游戏状态机 | ✅ | `AppState` + `RoundState` + `ChainState` |
| 普通模式 | ✅ | 玩家 vs AI，三局两胜 |
| 功能牌高级模式 | ✅ | 先功能牌阶段→再数字牌阶段 |
| 暂停 | ✅ | 暂停面板含继续/返回首页/退出 |

### 2.2 核心数据结构 ✅

| 结构 | 文件 | 说明 |
|------|------|------|
| `NumberCard` | `Card.h` | 颜色 + 点数（1-6） |
| `Cup` | `Cup.h` | 颜色、占用、归属、得分、状态标记 |
| `Player` | `Player.h` | 手牌、胜场、功能牌加分 |
| `Deck` | `Deck.h/.cpp` | 4 色 × 6 点数 × 2 张 = 48 张 |
| `FunctionDeck` | `FunctionCard.h/.cpp` | 12 种功能牌各 1 张 |
| `GameData` | `GameData.h` | 对局模型数据，与 UI 交互态分离 |

### 2.3 得分规则 ✅

| 条件 | 得分 |
|------|------|
| 白色杯子 | 牌面点数 |
| 同色杯子 | 点数 × 2 |
| 异色非白杯子 | 0 分 |
| 被破产喵标记 | 永远 0 分 |
| 被变小喵标记 | 得分减半（向下取整） |
| 兴奋喵效果 | 下一张数字牌得分翻倍 |

### 2.4 玩家交互 ✅

| 交互 | 说明 |
|------|------|
| 点击选择手牌 | 选中卡牌上移 16px 并加金色边框 |
| 拖拽手牌 | 卡牌跟随鼠标移动 |
| 释放到空杯 | 出牌成功，触发飞牌动画 |
| 点击牌堆 | 摸一张牌到玩家手牌 |
| 右键查看功能牌 | 显示功能牌大图预览 |
| 左键/右键切换 | 数字牌阶段左键拖拽；功能牌阶段右键预览 |
| 快捷键 | Esc/P 暂停，R 重新开始 |

### 2.5 AI 系统 ✅

| 功能 | 说明 |
|------|------|
| 普通模式 AI | 贪心策略：遍历手牌×空杯取最高分 |
| 功能牌模式 AI 数字牌阶段 | 同贪心策略 |
| 功能牌模式 AI 功能牌阶段 | 动态出牌概率 + 威胁评估 + 目标选择 |
| AI 响应连锁 | 对玩家功能牌判断威胁等级，决定使用否决喵/跳过喵 |
| AI 延迟 | 0.55 秒等待，避免瞬间行动 |

### 2.6 功能牌系统 ✅（全部 12 种）

| 功能牌 | 类型 | 时机 | 效果 |
|--------|------|------|------|
| 兴奋喵 | 数字牌增幅 | 立即 | 本回合下一张数字牌得分翻倍 |
| 冰冻喵 | 控制 | 选目标 | 冻结目标杯位，无法被拆迁喵移除 |
| 发财喵 | 得分 | 立即 | 立即获得 5 点额外分数 |
| 变小喵 | 削弱 | 选目标 | 目标杯位得分减半 |
| 变色喵 | 控制 | 选目标→选颜色 | 改变目标杯位颜色 |
| 否决喵 | 响应 | 反应 | 取消对方一张功能牌效果 |
| 拆迁喵 | 移除 | 选目标 | 移除一个已占用杯位（不可拆冻结） |
| 破产喵 | 摧毁 | 选目标 | 目标杯位得分为 0 |
| 贪心喵 | 得分 | 立即 | 获得 8 分但下回合跳过功能牌 |
| 跳过喵 | 控制 | 立即 | 跳过对方下一回合功能牌阶段 |
| 过河拆喵 | 移除 | 选目标 | 移除对方一个已占用杯位 |
| 顺手牵喵 | 窃取 | 选目标 | 将对方杯位占为己有 |

**响应连锁机制：**
- 玩家出功能牌 → 进入响应窗口 → AI 可用否决喵/跳过喵反制 → 玩家牌生效或取消
- AI 出功能牌 → 进入响应窗口 → 玩家可用否决喵/跳过喵反制 → AI 牌生效或取消
- 不响应则对方牌正常生效

### 2.7 商店与皮肤系统 ✅

| 功能 | 说明 |
|------|------|
| 角色皮肤 | 8 种（玩家自选） |
| 背景皮肤 | 5 种（可切换） |
| 预览机制 | 左右箭头切换 + 选择按钮确认 |
| 已选择标记 | 绿色选中状态 |
| 光标悬停效果 | 发光边框反馈 |

### 2.8 界面渲染 ✅

| 功能 | 文件 | 说明 |
|------|------|------|
| 主界面 | `RenderSystemHome.cpp` | 标题图 + 6 个按钮（普通/功能/商店/设置/音乐/规则） |
| 商店界面 | `RenderSystemShop.cpp` | 双面板：角色皮肤 + 背景皮肤 |
| 桌面渲染 | `RenderSystemTable.cpp` | 背景、桌面网格、杯子、牌堆位 |
| 卡牌渲染 | `RenderSystemCards.cpp` | 手牌、卡背、动画、数字绘制 |
| UI 渲染 | `RenderSystemUI.cpp` | 控制按钮、暂停面板、结算弹窗、文字系统 |
| 七段数码管 | `RenderSystemUI.cpp` | 分数、牌数等数字显示 |
| 杯位状态标记 | `RenderSystem.cpp` | 冻结/缩小/破产半透明叠加 |
| 飞牌动画 | `RenderSystemCards.cpp` | Bezier 缓动+上扬曲线 |

### 2.9 动画系统 ✅

| 动画 | 说明 |
|------|------|
| 出牌飞牌 | 从手牌/牌堆飞往目标杯位，ease-out 缓动 + 上扬弧线 |
| 摸牌飞牌 | 从牌堆飞到玩家手牌位置 |
| 结算淡入 | 0.32 秒 alpha 过渡 |
| 按钮悬停 | 发光 + 颜色变化 |
| 出牌目标高亮 | 拖牌时空杯高亮 |
| 功能牌大图预览 | 右键查看，全屏遮罩 |

### 2.10 资源管理 ✅

| 功能 | 说明 |
|------|------|
| 延迟加载 | `ResourceManager` 按需加载 + LRU 纹理缓存 |
| 字体加载 | 主字体 `main.ttc`，支持中文 |
| 材质回退 | 图片缺失时自动降级为纯色矩形绘制 |

### 2.11 输入系统 ✅

| 功能 | 说明 |
|------|------|
| `InputSystem` | 统一事件→命令翻译 |
| `InputCommand` | 行为 + 位置 + 索引 三元组 |
| 命中检测 | 手牌/按钮/杯位热区检测 |
| 右键/左键复用 | 不同模式下复用鼠标按键 |

### 2.12 测试 ✅

| 测试文件 | 测试内容 |
|----------|----------|
| `tests/rules_debug.cpp` | 牌堆生成、摸牌、得分规则、AI 决策、杯位逻辑 |

---

## 3. 游戏状态机（当前实现）

### 3.1 状态枚举

```cpp
enum class AppState { Home, Shop, FunctionMode, Playing };
enum class RoundState { Playing, Settled, MatchOver };
enum class AdvancedPhase { PlayerFunction, PlayerNumber, AIFunction, AINumber };
enum class ChainState { None, AwaitingResponse, AwaitingPlayerResponse };
```

### 3.2 普通模式状态流

```
Home → Playing (InitMatch → InitRound)
          ↓
    PlayerTurn (拖拽出牌 / 摸牌)
          ↓
    AITurn (贪心决策)
          ↓
    RoundOver? → 未结束: 切换回合
          ↓
    已结束: SettleRound → 判断 MatchOver
          ↓
    MatchOver / 下一局
```

### 3.3 功能牌模式状态流

```
Home → FunctionMode (InitFunctionMode → InitAdvancedRound)
          ↓
    PlayerFunction (选择+确认功能牌)
          ↓  └→ AI 响应窗口
    PlayerNumber (拖拽数字牌 / 摸牌)
          ↓
    AIFunction (AI 自动选择功能牌)
          ↓  └→ 玩家响应窗口
    AINumber (AI 贪心数字牌)
          ↓
    RoundOver → Settle → MatchOver
```

---

## 4. 项目文件结构（当前）

```
CatCatCard/
├── CMakeLists.txt                # CMake 构建配置
├── main.cpp → src/main.cpp
│
├── src/
│   ├── main.cpp                  # 入口，异常处理
│   └── Game.cpp                  # 主游戏类（全部逻辑实现）
│
├── include/
│   ├── core/
│   │   ├── Game.h                # Game 类声明
│   │   ├── GameState.h           # 状态枚举定义
│   │   ├── GameConstants.h       # 游戏逻辑常量（kCupCount 等）
│   │   ├── Constants.h           # UI 布局常量（窗口/坐标/尺寸）
│   │   ├── GameData.h            # 对局模型数据
│   │   └── GameEvent.h           # 游戏事件系统
│   ├── gameplay/
│   │   ├── Card.h                # CardColor + NumberCard
│   │   ├── Cup.h                 # Cup 结构（含状态标记）
│   │   ├── Deck.h                # 数字牌堆
│   │   ├── Player.h              # Player 结构
│   │   ├── Rules.h               # 得分规则（纯函数）
│   │   ├── FunctionCard.h        # 功能牌定义 + FunctionDeck
│   │   └── AI.h                  # AI 接口
│   └── systems/
│       ├── ResourceManager.h     # 纹理/字体缓存
│       ├── InputSystem.h         # 输入事件翻译
│       └── RenderSystem.h        # 渲染接口
│
├── gameplay/
│   ├── Deck.cpp                  # 牌堆实现
│   ├── FunctionCard.cpp          # 功能牌定义 + 牌堆
│   └── AI.cpp                    # AI 贪心决策
│
├── systems/
│   ├── ResourceManager.cpp       # 资源加载
│   ├── InputSystem.cpp           # 输入翻译
│   ├── RenderSystem.cpp          # 渲染派发 + 功能牌模式渲染
│   ├── RenderSystemHome.cpp      # 主界面渲染
│   ├── RenderSystemShop.cpp      # 商店界面渲染
│   ├── RenderSystemTable.cpp     # 桌面/杯子/牌堆渲染
│   ├── RenderSystemCards.cpp     # 手牌/卡背/动画渲染
│   └── RenderSystemUI.cpp        # UI控件/暂停/结算/文字渲染
│
├── tests/
│   └── rules_debug.cpp           # 规则与 AI 测试
│
├── assets/
│   ├── fonts/main.ttc            # 中文字体
│   ├── images/
│   │   ├── cards/                # 数字牌图片（4色×6点数）
│   │   ├── cats/                 # 猫咪头像图片
│   │   ├── cups/                 # 杯子图片
│   │   ├── tiles/                # 桌面格子图片
│   │   ├── placements/           # 卡牌+杯子组合图
│   │   ├── characters/           # 角色皮肤
│   │   ├── backgrounds/          # 背景皮肤
│   │   ├── badges/               # 归属/颜色标记
│   │   ├── function_cards/       # 功能牌图片
│   │   └── ui/                   # UI 元素（home/shop/common）
│   └── sounds/                   # （预留，尚未实现）
│
└── 素材/                         # 原始素材备份
```

---

## 5. 各阶段完成度对照原始计划

| 阶段 | 原始目标 | 当前状态 | 备注 |
|------|----------|----------|------|
| 一：基础框架 | SFML 窗口正常运行 | ✅ **已完成** | 还增加了动态窗口尺寸 |
| 二：数据逻辑 | 核心规则 | ✅ **已完成** | 还增加了 GameData 模型层 |
| 三：基础界面 | 显示游戏对象 | ✅ **已完成** | 还增加了图片渲染回退 |
| 四：玩家操作 | 拖拽/摸牌 | ✅ **已完成** | 还增加了飞牌动画 |
| 五：AI 对战 | 贪心决策 | ✅ **已完成** | 还增加了功能牌 AI + 响应连锁 |
| 六：结算完整流程 | 三局两胜 | ✅ **已完成** | 还增加了 MatchOver 判断 |
| 七：美化与扩展 | 图片/动画/音效/功能牌 | ✅ **超额完成** | 11种功能牌+商店+动画全实现 |

**未完成（原始文档中的内容）：**
- 音效系统（`assets/sounds/` 目录预留但未实现）
- 规则说明界面（按钮布局已有，但未接入）
- 设置界面（已预留按钮和 InputAction）
- AI 难度选择（目前只有贪心）
- 存档系统
- 本地双人模式

---

## 6. 架构设计亮点

### 6.1 模型-UI 分离

`GameData` 仅存储对局模型数据，UI 交互态（选中索引、拖拽位置、动画）放在 `Game` 类中，为后续存档序列化奠定基础。

### 6.2 逻辑常量与 UI 常量分离

- `GameConstants.h`：游戏规则常量（杯数、牌数、初始手牌等）
- `Constants.h`：窗口尺寸、坐标布局、UI 元素位置（包含 `GameConstants.h`）

`gameplay/` 模块只需包含 `GameConstants.h`，完全不依赖 UI 坐标。

### 6.3 事件系统

`GameEvent` + 事件队列 + 响应连锁机制，使否决喵等功能牌可以在效果生效前插队处理，避免深层嵌套回调。

### 6.4 渲染模块拆分

`RenderSystem` 按领域拆分为 6 个 `.cpp` 文件，避免单个文件过长，同时保持类接口统一。

### 6.5 输入命令模式

`InputSystem` 将原始 SFML 事件翻译为 `InputCommand`（行为+位置+索引），`Game` 逻辑层仅需处理命令，不直接依赖 SFML 事件类型。

### 6.6 功能牌插拔式定义

通过 `FunctionCardDefinition()` 集中管理所有功能牌的属性（名称、描述、时机、贴图），新增功能牌只需在数组中添加一条定义。

---

## 7. 已知问题与待优化

### 7.1 未实现功能

| 功能 | 说明 |
|------|------|
| 音效系统 | `InputAction::ToggleMusic` 已定义但无对应逻辑 |
| 规则说明界面 | `InputAction::OpenRules` 已定义但未处理 |
| 设置界面 | `InputAction::OpenSettings` 已定义但未处理 |
| AI 难度选择 | 目前仅支持贪心，已规划简单/普通/困难三级 |
| 存档系统 | 无皮肤/设置持久化 |

### 7.2 代码质量

| 问题 | 文件 | 说明 |
|------|------|------|
| Game.cpp 过大 | `src/Game.cpp` | 约 1800 行，函数数量过多，可拆分为多个子模块 |
| RenderSystem 参数膨胀 | `RenderSystem.h` | `DrawFunctionMode` 约 20+ 个参数，可封装为参数对象 |
| 硬编码路径 | `RenderSystemUI.cpp` | 按钮纹理路径 `button_wide_*.png` 等硬编码 |
| 魔法数字 | `RenderSystemCards.cpp` | 猫咪头像坐标、卡牌元素偏移等 |
| AI 功能牌策略简单 | `Game.cpp` | 基于随机数概率，缺乏稳定策略 |
| 无单元测试框架 | `tests/` | 仅有单一 `rules_debug.cpp`，无 Google Test 等框架 |

---

## 8. 开发路线（建议优先级）

### P0 - 体验完善
1. 音效系统（点击/出牌/结算/背景音乐）
2. 规则说明界面
3. AI 难度选择

### P1 - 架构优化
4. `Game.cpp` 拆分（逻辑按领域分文件）
5. 渲染参数对象化（减少函数参数数量）
6. 引入测试框架（Google Test）

### P2 - 功能扩展
7. 存档系统（皮肤/设置持久化）
8. 设置界面（音量/难度/分辨率）
9. 本地双人模式

### P3 - 内容增强
10. 更多功能牌设计
11. 动画增强（粒子特效、牌桌动画）
12. 联机对战（远期）
