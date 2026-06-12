#include "systems/RenderSystem.h"
#include "core/AssetPath.h"
#include "core/Constants.h"

#include <algorithm>
#include <array>

namespace
{
std::string AdvancedPhaseText(AdvancedPhase phase)
{
    switch (phase)
    {
    case AdvancedPhase::PlayerFunction:
        return "玩家功能牌阶段";
    case AdvancedPhase::PlayerNumber:
        return "玩家数字牌阶段";
    case AdvancedPhase::AIFunction:
        return "AI 功能牌阶段";
    case AdvancedPhase::AINumber:
        return "AI 数字牌阶段";
    }
    return "高级模式";
}

bool IsFunctionPhase(AdvancedPhase phase)
{
    return phase == AdvancedPhase::PlayerFunction || phase == AdvancedPhase::AIFunction;
}
}

RenderSystem::RenderSystem(const ResourceManager& resources)
    : resources_(resources)
{
}

void RenderSystem::DrawFunctionMode(sf::RenderWindow& window, const RenderParams& params) const
{
    const bool functionPhase = IsFunctionPhase(params.advancedPhase);
    DrawTable(window, params, false);
    DrawCharacters(window, *params.playerTexture);
    DrawCups(window, *params.cups, functionPhase ? params.functionDeckCount : params.deckCount, params.selectedCardIndex >= 0, params.mousePosition, !functionPhase);
    DrawFunctionModeHands(window, params);
    DrawCardAnimations(window, *params.cardAnimations);
    DrawGameplayControls(window, params.mousePosition, params.paused);

    sf::RectangleShape phaseBadge({320.f, 72.f});
    phaseBadge.setPosition({430.f, 30.f});
    phaseBadge.setFillColor(sf::Color(255, 246, 236, 168));
    phaseBadge.setOutlineThickness(2.f);
    phaseBadge.setOutlineColor(sf::Color(216, 142, 146, 150));
    window.draw(phaseBadge);
    DrawText(window, "功能牌模式", {526.f, 38.f}, 26, sf::Color(124, 72, 92));
    DrawText(window, AdvancedPhaseText(params.advancedPhase), {502.f, 74.f}, 19, sf::Color(104, 78, 82));
    sf::RectangleShape phaseHint({560.f, 34.f});
    phaseHint.setPosition({310.f, 110.f});
    phaseHint.setFillColor(sf::Color(255, 246, 236, 188));
    phaseHint.setOutlineThickness(2.f);
    phaseHint.setOutlineColor(sf::Color(216, 142, 146, 128));
    window.draw(phaseHint);
    DrawText(window, params.functionModeMessage, {330.f, 116.f}, 19, sf::Color(124, 72, 92));
    if (params.playerSkipNextFunctionTurn)
        DrawText(window, "玩家功能待跳过", {160.f, 82.f}, 18, sf::Color(231, 84, 90));
    if (params.aiSkipNextFunctionTurn)
        DrawText(window, "AI 功能待跳过", {830.f, 82.f}, 18, sf::Color(231, 84, 90));
    if (params.playerSkipNextNumberTurn)
        DrawText(window, "玩家数字待跳过", {160.f, 104.f}, 16, sf::Color(100, 180, 230));
    if (params.aiSkipNextNumberTurn)
        DrawText(window, "AI 数字待跳过", {830.f, 104.f}, 16, sf::Color(100, 180, 230));

    // 变小喵标记：强制点数 1 的杯位叠加紫色 + "1"角标
    for (int index = 0; index < static_cast<int>(params.cups->size()); ++index)
    {
        if (index == Constants::kDeckSlotIndex || !(*params.cups)[index].forcedCardValue)
            continue;

        const sf::FloatRect bounds = CupBounds(index);
        sf::RectangleShape shrinkOverlay(bounds.size);
        shrinkOverlay.setPosition(bounds.position);
        shrinkOverlay.setFillColor(sf::Color(170, 120, 220, 55));
        shrinkOverlay.setOutlineThickness(3.f);
        shrinkOverlay.setOutlineColor(sf::Color(150, 90, 200, 215));
        window.draw(shrinkOverlay);
        DrawText(window, "1", {bounds.position.x + 6.f, bounds.position.y + bounds.size.y - 26.f}, 20, sf::Color(130, 70, 180));
    }

    if (params.waitingForFunctionTarget)
    {
        for (int index = 0; index < static_cast<int>(params.cups->size()); ++index)
        {
            if (index == Constants::kDeckSlotIndex || !(*params.cups)[index].occupied)
                continue;

            const sf::FloatRect bounds = CupBounds(index);
            sf::RectangleShape outline(bounds.size);
            outline.setPosition(bounds.position);
            outline.setFillColor(sf::Color(255, 230, 92, 46));
            outline.setOutlineThickness(5.f);
            outline.setOutlineColor(sf::Color(255, 222, 80, 235));
            window.draw(outline);
        }
    }

    // 变色喵调色板（5 色：粉/绿/紫/棕/白）
    if (params.waitingForRecolorColor)
    {
        constexpr std::array<CardColor, 5> colors = {CardColor::Pink, CardColor::Green, CardColor::Purple, CardColor::Brown, CardColor::White};
        constexpr const char* labels[] = {"粉", "绿", "紫", "棕", "白"};
        for (int i = 0; i < 5; ++i)
        {
            const sf::FloatRect bounds(
                {Constants::kRecolorPaletteStartX + i * Constants::kRecolorPaletteGap, Constants::kRecolorPaletteY},
                {Constants::kRecolorSwatchW, Constants::kRecolorSwatchH});
            sf::RectangleShape swatch(bounds.size);
            swatch.setPosition(bounds.position);
            swatch.setFillColor(ToSfColor(colors[i]));
            swatch.setOutlineThickness(3.f);
            swatch.setOutlineColor(sf::Color(100, 100, 100, 200));
            window.draw(swatch);
            DrawText(window, labels[i],
                    {bounds.position.x + (Constants::kRecolorSwatchW - 20.f) / 2.f,
                     bounds.position.y + (Constants::kRecolorSwatchH - 20.f) / 2.f},
                    20, colors[i] == CardColor::White ? sf::Color(80, 80, 80) : sf::Color::White);
        }
    }

    // 玩家响应 AI 功能牌时的「不响应」按钮
    if (params.isPlayerResponseActive)
    {
        const sf::FloatRect declineBounds({Constants::kDeclineResponseX, Constants::kDeclineResponseY},
                                           {Constants::kDeclineResponseW, Constants::kDeclineResponseH});
        const bool declineHovered = params.mousePosition && declineBounds.contains(*params.mousePosition);
        DrawControlButton(window, declineBounds, "放弃响应", declineHovered, true);
    }

    if (functionPhase)
    {
        const sf::FloatRect functionDeckBounds({Constants::kFunctionDeckX, Constants::kFunctionDeckY},
                                               {Constants::kFunctionDeckW, Constants::kFunctionDeckH});
        const bool deckHovered = params.mousePosition && functionDeckBounds.contains(*params.mousePosition);
        if (deckHovered)
        {
            sf::RectangleShape deckHighlight(functionDeckBounds.size);
            deckHighlight.setPosition(functionDeckBounds.position);
            deckHighlight.setFillColor(sf::Color(255, 230, 92, 42));
            deckHighlight.setOutlineThickness(4.f);
            deckHighlight.setOutlineColor(sf::Color(255, 222, 80, 235));
            window.draw(deckHighlight);
        }
        DrawText(window, "功能牌牌堆", {Constants::kFunctionDeckX + 26.f, Constants::kFunctionDeckY + 24.f}, 20, sf::Color(124, 72, 92));
        DrawFunctionCardBack(window, {Constants::kFunctionDeckX + 42.f, Constants::kFunctionDeckY + 42.f});
        DrawText(window, "剩余", {Constants::kFunctionDeckX + 96.f, Constants::kFunctionDeckY + 72.f}, 18, sf::Color(116, 83, 72));
        DrawNumberSprites(window, params.functionDeckCount, {Constants::kFunctionDeckX + 92.f, Constants::kFunctionDeckY + 90.f}, 0.24f, sf::Color(255, 255, 255), -5.f);
        DrawFunctionCardInspector(window, *params.playerFunctionHand, params.selectedFunctionCardIndex, params.functionModeMessage, params.mousePosition);

        // 跳过按钮：仅玩家功能牌阶段显示
        if (!params.waitingForFunctionTarget && params.advancedPhase == AdvancedPhase::PlayerFunction)
        {
            const sf::FloatRect skipBounds({Constants::kFunctionSkipX, Constants::kFunctionSkipY},
                                            {Constants::kFunctionActionW, Constants::kFunctionActionH});
            const bool skipHovered = params.mousePosition && skipBounds.contains(*params.mousePosition);
            DrawControlButton(window, skipBounds, "跳过阶段", skipHovered, true);
        }

        DrawText(window, "AI 功能牌", {Constants::kFunctionAiHandStartX, Constants::kFunctionAiHandY - 26.f}, 20, sf::Color(108, 82, 82));
        for (int index = 0; index < static_cast<int>(params.aiFunctionHand->size()); ++index)
            DrawFunctionCardBack(window, {Constants::kFunctionAiHandStartX + index * Constants::kFunctionHandGap, Constants::kFunctionAiHandY}, 235.f);
    }

    if (params.roundState == RoundState::Settled || params.roundState == RoundState::MatchOver)
    {
        const bool hoveringNext = params.mousePosition && NextButtonBounds().contains(*params.mousePosition);
        DrawRoundResult(window, params.roundState, params.playerScore, params.aiScore, params.roundResultFade);
        DrawNextRoundButton(window, params.roundState, hoveringNext, params.roundResultFade);
    }
    if (params.paused)
        DrawPauseOverlay(window, params.mousePosition);
}

void RenderSystem::Draw(sf::RenderWindow& window, const RenderParams& params) const
{
    DrawTable(window, params);
    DrawCharacters(window, *params.playerTexture);
    DrawCups(window, *params.cups, params.deckCount, params.selectedCardIndex >= 0, params.mousePosition);
    DrawHands(window, *params.player, *params.aiPlayer, params.selectedCardIndex, params.dragPosition);
    DrawCardAnimations(window, *params.cardAnimations);
    DrawGameplayControls(window, params.mousePosition, params.paused);
    if (params.roundState == RoundState::Settled || params.roundState == RoundState::MatchOver)
    {
        const bool hoveringNext = params.mousePosition && NextButtonBounds().contains(*params.mousePosition);
        DrawRoundResult(window, params.roundState, params.playerScore, params.aiScore, params.roundResultFade);
        DrawNextRoundButton(window, params.roundState, hoveringNext, params.roundResultFade);
    }
    if (params.paused)
        DrawPauseOverlay(window, params.mousePosition);
}

int RenderSystem::HitCup(sf::Vector2f position, const std::vector<Cup>& cups) const
{
    for (int index = 0; index < static_cast<int>(cups.size()); ++index)
    {
        if (!cups[index].occupied && CupBounds(index).contains(position))
            return index;
    }
    return -1;
}

void RenderSystem::DrawCharacters(sf::RenderWindow& window, const std::string& playerTexture) const
{
    DrawTexturedFit(window, AssetPath::kOpponent, {{50.f, 132.f}, {196.f, 236.f}});
    DrawTexturedFit(window, playerTexture, {{920.f, 394.f}, {218.f, 270.f}});
}
