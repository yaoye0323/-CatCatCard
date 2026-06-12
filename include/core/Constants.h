#pragma once

// UI 常量：窗口、布局坐标与尺寸。逻辑常量见 GameConstants.h（下方一并引入，
// 因此包含本文件的渲染/输入代码仍可直接使用 Constants::kGridColumns 等）。
#include "core/GameConstants.h"

namespace Constants
{
constexpr unsigned int kWindowWidth = 1179;
constexpr unsigned int kWindowHeight = 786;

constexpr float kCardWidth = 66.f;
constexpr float kCardHeight = 94.f;
constexpr float kTileSize = 150.f;
constexpr float kCupWidth = 116.f;
constexpr float kCupHeight = 98.f;
constexpr float kPlayerHandY = 642.f;
constexpr float kAiHandY = 32.f;
constexpr float kHandStartX = 384.f;
constexpr float kHandGap = 82.f;
constexpr float kBoardStartX = 365.f;
constexpr float kBoardStartY = 160.f;
constexpr float kDrawButtonX = 940.f;
constexpr float kDrawButtonY = 638.f;
constexpr float kDrawButtonW = 118.f;
constexpr float kDrawButtonH = 68.f;
constexpr float kNextButtonX = 850.f;
constexpr float kNextButtonY = 730.f;
constexpr float kNextButtonW = 180.f;
constexpr float kNextButtonH = 42.f;

constexpr float kControlButtonY = 18.f;
constexpr float kControlButtonW = 78.f;
constexpr float kControlButtonH = 36.f;
constexpr float kControlButtonGap = 10.f;
constexpr float kHomeControlX = 22.f;
constexpr float kPauseControlX = kHomeControlX + kControlButtonW + kControlButtonGap;
constexpr float kQuitControlX = kPauseControlX + kControlButtonW + kControlButtonGap;
constexpr float kPausePanelX = 409.f;
constexpr float kPausePanelY = 232.f;
constexpr float kPausePanelW = 360.f;
constexpr float kPausePanelH = 284.f;
constexpr float kPausePanelButtonW = 196.f;
constexpr float kPausePanelButtonH = 46.f;

constexpr float kHomeNormalModeX = 342.f;
constexpr float kHomeNormalModeY = 360.f;
constexpr float kHomeNormalModeW = 495.f;
constexpr float kHomeNormalModeH = 136.f;
constexpr float kHomeFunctionModeX = 342.f;
constexpr float kHomeFunctionModeY = 495.f;
constexpr float kHomeFunctionModeW = 495.f;
constexpr float kHomeFunctionModeH = 136.f;
constexpr float kHomeShopX = 452.f;
constexpr float kHomeShopY = 642.f;
constexpr float kHomeShopW = 275.f;
constexpr float kHomeShopH = 112.f;
constexpr float kHomeSettingsX = 13.f;
constexpr float kHomeSettingsY = 72.f;
constexpr float kHomeSettingsW = 208.f;
constexpr float kHomeSettingsH = 167.f;
constexpr float kHomeMusicX = 990.f;
constexpr float kHomeMusicY = 84.f;
constexpr float kHomeMusicW = 165.f;
constexpr float kHomeMusicH = 78.f;
constexpr float kHomeRulesX = 954.f;
constexpr float kHomeRulesY = 177.f;
constexpr float kHomeRulesW = 225.f;
constexpr float kHomeRulesH = 62.f;

constexpr float kShopExitX = 1022.f;
constexpr float kShopExitY = 56.f;
constexpr float kShopExitW = 124.f;
constexpr float kShopExitH = 50.f;
constexpr float kShopCharacterPanelX = 142.f;
constexpr float kShopCharacterPanelY = 182.f;
constexpr float kShopCharacterPanelW = 386.f;
constexpr float kShopCharacterPanelH = 492.f;
constexpr float kShopBackgroundPanelX = 651.f;
constexpr float kShopBackgroundPanelY = 182.f;
constexpr float kShopBackgroundPanelW = 386.f;
constexpr float kShopBackgroundPanelH = 492.f;
constexpr float kShopArrowW = 58.f;
constexpr float kShopArrowH = 58.f;
constexpr float kShopSelectW = 160.f;
constexpr float kShopSelectH = 48.f;

constexpr float kFunctionHandStartX = 42.f;
constexpr float kFunctionPlayerHandY = 664.f;
constexpr float kFunctionAiHandStartX = 42.f;
constexpr float kFunctionAiHandY = 388.f;
constexpr float kFunctionHandGap = 74.f;
constexpr float kFunctionCardWidth = kCardWidth;
constexpr float kFunctionCardHeight = kCardHeight;
constexpr float kUnifiedHandStartX = 36.f;
constexpr float kUnifiedHandMaxRight = 918.f;
constexpr float kUnifiedPlayerHandLabelY = 628.f;
constexpr float kUnifiedPlayerHandY = 656.f;
constexpr float kUnifiedHandCardWidth = 86.f;
constexpr float kUnifiedHandCardHeight = 122.f;
constexpr float kUnifiedHandPreferredGap = 96.f;
constexpr float kUnifiedHandMinGap = 46.f;
constexpr float kFunctionPanelX = 340.f;
constexpr float kFunctionPanelY = 146.f;
constexpr float kFunctionPanelW = 490.f;
constexpr float kFunctionPanelH = 474.f;
constexpr float kFunctionInspectorX = 850.f;
constexpr float kFunctionInspectorY = 142.f;
constexpr float kFunctionInspectorW = 290.f;
constexpr float kFunctionInspectorH = 250.f;
constexpr float kFunctionSkipX = 937.f;
constexpr float kFunctionSkipY = 344.f;
constexpr float kFunctionConfirmX = 874.f;
constexpr float kFunctionConfirmY = 296.f;
constexpr float kFunctionCancelX = 1002.f;
constexpr float kFunctionCancelY = 296.f;
constexpr float kFunctionActionW = 116.f;
constexpr float kFunctionActionH = 42.f;
constexpr float kFunctionDeckX = kBoardStartX + kTileSize;
constexpr float kFunctionDeckY = kBoardStartY + kTileSize;
constexpr float kFunctionDeckW = kTileSize;
constexpr float kFunctionDeckH = kTileSize;

// 玩家响应 AI 功能牌的「不响应」按钮（放在功能牌堆右侧，不覆盖面板）
constexpr float kDeclineResponseX = 690.f;
constexpr float kDeclineResponseY = 410.f;
constexpr float kDeclineResponseW = 156.f;
constexpr float kDeclineResponseH = 46.f;

// 变色喵调色板（放在棋盘下方，不遮挡牌堆和功能按钮）
constexpr float kRecolorPaletteY = 566.f;
constexpr float kRecolorPaletteStartX = 360.f;
constexpr float kRecolorPaletteGap = 108.f;
constexpr float kRecolorSwatchW = 96.f;
constexpr float kRecolorSwatchH = 54.f;
}
