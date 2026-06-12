#include "core/GameConstants.h"
#include "gameplay/AI.h"
#include "gameplay/Deck.h"
#include "gameplay/FunctionCard.h"
#include "gameplay/Rules.h"

#include <iostream>
#include <string>
#include <vector>

namespace
{
bool Expect(bool condition, const std::string& message)
{
    if (condition)
        return true;

    std::cerr << "FAILED: " << message << '\n';
    return false;
}

std::vector<Cup> MakeBoard()
{
    std::vector<Cup> cups(Constants::kCupCount);
    cups[0].color = CardColor::White;
    cups[1].color = CardColor::Pink;
    cups[2].color = CardColor::Green;
    cups[3].color = CardColor::Purple;
    cups[Constants::kDeckSlotIndex].occupied = true;
    cups[5].color = CardColor::White;
    cups[6].color = CardColor::Pink;
    cups[7].color = CardColor::Green;
    cups[8].color = CardColor::Purple;
    return cups;
}
}

int main()
{
    bool ok = true;

    Deck deck;
    const int expectedDeckCount = 4 * (Constants::kCardMaxValue - Constants::kCardMinValue + 1) * Constants::kCardCopies;
    ok &= Expect(deck.Count() == expectedDeckCount,
                 "deck should contain 4 colors * 6 values * 2 copies, actual=" + std::to_string(deck.Count()));
    const auto firstDraw = deck.Draw();
    ok &= Expect(firstDraw.has_value(), "deck draw should return a card");
    ok &= Expect(deck.Count() == expectedDeckCount - 1,
                 "deck count should decrease after draw, actual=" + std::to_string(deck.Count()));

    FunctionDeck functionDeck;
    ok &= Expect(static_cast<int>(AllFunctionCardTypes().size()) == 12, "function mode should define 12 function card types");
    ok &= Expect(functionDeck.Count() == 12, "function deck should start with 12 cards, actual=" + std::to_string(functionDeck.Count()));
    const auto firstFunctionDraw = functionDeck.Draw();
    ok &= Expect(firstFunctionDraw.has_value(), "function deck draw should return a card");
    ok &= Expect(functionDeck.Count() == 11,
                 "function deck count should decrease after draw, actual=" + std::to_string(functionDeck.Count()));
    ok &= Expect(!FunctionCardDefinition(FunctionCardType::Skip).texturePath.empty(), "function card definitions should expose texture paths");
    FunctionDeck targetedFunctionDeck;
    const auto skipCard = targetedFunctionDeck.Take(FunctionCardType::Skip);
    ok &= Expect(skipCard.has_value(), "function deck should allow taking a specific function card");
    ok &= Expect(skipCard && skipCard->type == FunctionCardType::Skip, "taken function card should be skip");
    ok &= Expect(targetedFunctionDeck.Count() == 11,
                 "function deck count should decrease after taking a specific card, actual=" + std::to_string(targetedFunctionDeck.Count()));
    ok &= Expect(FunctionCardDefinition(FunctionCardType::Demolish).timing == FunctionEffectTiming::RequiresTarget,
                 "demolish should require target selection");
    ok &= Expect(FunctionCardDefinition(FunctionCardType::Freeze).timing == FunctionEffectTiming::Immediate,
                 "freeze should be immediate (no target selection)");
    Cup defaultCup;
    ok &= Expect(!defaultCup.forcedCardValue.has_value(), "cup should default to no forcedCardValue");

    Cup whiteCup;
    whiteCup.color = CardColor::White;
    Cup greenCup;
    greenCup.color = CardColor::Green;
    Cup purpleCup;
    purpleCup.color = CardColor::Purple;
    const NumberCard greenFour{CardColor::Green, 4};
    ok &= Expect(Rules::CalculateScore(greenFour, whiteCup) == 4, "white cup should score face value");
    ok &= Expect(Rules::CalculateScore(greenFour, greenCup) == 8, "same color cup should score double");
    ok &= Expect(Rules::CalculateScore(greenFour, purpleCup) == 0, "different non-white cup should score zero");

    AI ai;
    std::vector<Cup> cups = MakeBoard();
    const std::vector<NumberCard> hand = {{CardColor::Green, 6}, {CardColor::Purple, 1}};
    const AIMove move = ai.ChooseMove(hand, cups, true);
    ok &= Expect(!move.drawCard, "AI should play when a positive score move exists");
    ok &= Expect(move.cardIndex == 0, "AI should choose the highest value green card");
    ok &= Expect(move.cupIndex != Constants::kDeckSlotIndex, "AI should never choose the center deck slot");
    ok &= Expect(!cups[Constants::kDeckSlotIndex].placedCard.has_value(), "deck slot should not hold a card");

    std::vector<Cup> zeroScoreCups = MakeBoard();
    for (Cup& cup : zeroScoreCups)
    {
        if (!cup.occupied)
            cup.color = CardColor::Purple;
    }
    const AIMove drawMove = ai.ChooseMove({{CardColor::Green, 3}}, zeroScoreCups, true);
    ok &= Expect(drawMove.drawCard, "AI should draw when every placement scores zero and deck is available");

    if (ok)
        std::cout << "All CatCatCard rule checks passed.\n";

    return ok ? 0 : 1;
}
