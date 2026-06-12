#include "systems/RenderSystem.h"
#include "core/AssetPath.h"
#include "core/Constants.h"

void RenderSystem::DrawHome(sf::RenderWindow& window, std::optional<sf::Vector2f> mousePosition) const
{
    DrawBackground(window, "images/ui/home/background.jpg");
    DrawTexturedRect(window, "images/ui/home/title.png", {{221.f, 84.f}, {736.f, 309.f}});

    const auto hovered = [&](sf::FloatRect bounds) {
        return mousePosition && bounds.contains(*mousePosition);
    };

    DrawHomeButton(window,
                   "images/ui/home/button_normal_mode.png",
                   {{Constants::kHomeNormalModeX, Constants::kHomeNormalModeY}, {Constants::kHomeNormalModeW, Constants::kHomeNormalModeH}},
                   hovered({{Constants::kHomeNormalModeX, Constants::kHomeNormalModeY}, {Constants::kHomeNormalModeW, Constants::kHomeNormalModeH}}));
    DrawHomeButton(window,
                   "images/ui/home/button_function_mode.png",
                   {{Constants::kHomeFunctionModeX, Constants::kHomeFunctionModeY}, {Constants::kHomeFunctionModeW, Constants::kHomeFunctionModeH}},
                   hovered({{Constants::kHomeFunctionModeX, Constants::kHomeFunctionModeY}, {Constants::kHomeFunctionModeW, Constants::kHomeFunctionModeH}}));
    DrawHomeButton(window,
                   "images/ui/home/button_shop.png",
                   {{Constants::kHomeShopX, Constants::kHomeShopY}, {Constants::kHomeShopW, Constants::kHomeShopH}},
                   hovered({{Constants::kHomeShopX, Constants::kHomeShopY}, {Constants::kHomeShopW, Constants::kHomeShopH}}));
    DrawHomeButton(window,
                   "images/ui/home/button_settings.png",
                   {{Constants::kHomeSettingsX, Constants::kHomeSettingsY}, {Constants::kHomeSettingsW, Constants::kHomeSettingsH}},
                   hovered({{Constants::kHomeSettingsX, Constants::kHomeSettingsY}, {Constants::kHomeSettingsW, Constants::kHomeSettingsH}}));
    DrawHomeButton(window,
                   "images/ui/home/button_music.png",
                   {{Constants::kHomeMusicX, Constants::kHomeMusicY}, {Constants::kHomeMusicW, Constants::kHomeMusicH}},
                   hovered({{Constants::kHomeMusicX, Constants::kHomeMusicY}, {Constants::kHomeMusicW, Constants::kHomeMusicH}}));
    DrawHomeButton(window,
                   "images/ui/home/button_rules.png",
                   {{Constants::kHomeRulesX, Constants::kHomeRulesY}, {Constants::kHomeRulesW, Constants::kHomeRulesH}},
                   hovered({{Constants::kHomeRulesX, Constants::kHomeRulesY}, {Constants::kHomeRulesW, Constants::kHomeRulesH}}));
}

void RenderSystem::DrawHomeButton(sf::RenderWindow& window, const std::string& relativePath, sf::FloatRect bounds, bool hovered) const
{
    if (hovered)
    {
        sf::RectangleShape glow(bounds.size + sf::Vector2f(10.f, 10.f));
        glow.setPosition(bounds.position - sf::Vector2f(5.f, 5.f));
        glow.setFillColor(sf::Color(255, 243, 176, 72));
        window.draw(glow);
    }

    DrawTexturedRect(window, relativePath, bounds, hovered ? sf::Color(255, 255, 255, 255) : sf::Color(255, 255, 255, 238));
}

void RenderSystem::DrawRules(sf::RenderWindow& window, std::optional<sf::Vector2f> mousePosition) const
{
    // 背景
    sf::RectangleShape bg({static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y)});
    bg.setFillColor(sf::Color(246, 236, 220));
    window.draw(bg);

    // 主面板
    const sf::FloatRect panel({140.f, 50.f}, {900.f, 680.f});
    sf::RectangleShape panelShape(panel.size);
    panelShape.setPosition(panel.position);
    panelShape.setFillColor(sf::Color(255, 251, 242, 245));
    panelShape.setOutlineThickness(3.f);
    panelShape.setOutlineColor(sf::Color(208, 170, 150, 200));
    window.draw(panelShape);

    const float leftX = 180.f;
    const float textW = 780.f;
    float y = 90.f;
    const auto section = [&](const std::string& title) {
        DrawText(window, title, {leftX, y}, 26, sf::Color(142, 78, 78));
        y += 38.f;
    };
    const auto body = [&](const std::string& text) {
        DrawTextWrapped(window, text, {leftX, y}, 18, sf::Color(84, 60, 60), textW, 26.f);
        y += 26.f * (1.f + text.size() / 45.f);
    };

    section("🎯 游戏目标");
    body("与 AI 轮流将数字猫牌放入桌面杯位。所有杯位放满后结算，"
         "分数高者赢得本局。三局两胜，先赢两局者获胜。");

    section("📋 基本规则");
    body("• 每张猫牌有颜色（粉/绿/紫/棕）和点数（1-6）\n"
         "• 每回合可以选择出一张牌或摸一张牌\n"
         "• 先手玩家获 2 张初始牌，后手获 3 张\n"
         "• 普通模式先手为玩家，功能牌模式交替先手");

    section("📊 得分规则");
    body("• 白色杯子 → 获得牌面点数\n"
         "• 同色杯子 → 点数 × 2\n"
         "• 异色非白杯子 → 0 分\n"
         "• 被变小喵标记的杯位按 1 分计算，格子倍率照常");

    section("🃏 功能牌（高级模式）");
    body("功能牌阶段可使用。每回合自动获得 1 张，上限不限。\n"
         "对方出牌后可反制：否决喵（取消对方牌）、跳过喵（跳过对方数字牌阶段）\n"
         "即时型：冰冻喵（跳过对方功能牌）、发财喵（摸 2 数字牌）、破产喵（丢弃双方数字牌）\n"
         "        贪心喵（摸 2 功能牌并弃 1）、兴奋喵（本回合可打 2 张数字牌）\n"
         "        顺手牵喵（从历史随机牵牌）、过河拆喵（查看对手手牌并弃 1）\n"
         "目标型：拆迁喵（拆对方杯位）、变小喵（对方杯位变 1 分）、变色喵（改格子颜色）");

    section("🎮 操作说明");
    body("• 拖拽手牌到空杯位 → 出牌\n"
         "• 点击中央牌堆 → 摸牌\n"
         "• 右键功能牌 → 查看详情\n"
         "• ESC / P → 暂停  •  R → 重新开始");

    // 返回按钮
    const sf::FloatRect backBtn({840.f, 650.f}, {150.f, 42.f});
    const bool backHovered = mousePosition && backBtn.contains(*mousePosition);
    sf::RectangleShape backShape(backBtn.size);
    backShape.setPosition(backBtn.position);
    backShape.setFillColor(backHovered ? sf::Color(226, 128, 116, 235) : sf::Color(202, 96, 92, 222));
    backShape.setOutlineThickness(2.f);
    backShape.setOutlineColor(sf::Color(255, 239, 221, 230));
    window.draw(backShape);
    DrawText(window, "返回", {885.f, 658.f}, 22, sf::Color(255, 248, 236));
}
