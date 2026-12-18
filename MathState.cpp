#include "MathState.hpp"
#include "Round.hpp"
#include "Player.hpp"
#include "Card.hpp"
#include <iostream>

MathState::MathState() : RoundState("MathState") {}

MathState::MathState(const std::string& name) : RoundState(name) {}

MathState::~MathState() {}

RoundState* MathState::handle(Round& round) {
    Player* pA = round.getPlayerA();
    Player* pB = round.getPlayerB();
    int target = round.getTargetNumber();

    int modA = pA->getSelectedCard()->getModifierValue();
    int modB = pB->getSelectedCard()->getModifierValue();

    int scoreA = round.isPlayerAEliminated() ? 0 : (pA->getCurrentWager() + modA);
    int scoreB = round.isPlayerBEliminated() ? 0 : (pB->getCurrentWager() + modB);

    std::cout << "\n--- Resolving Math (Target: " << target << ") ---\n";

    std::cout << pA->getName() << " Final Score: " << scoreA;
    if (round.isPlayerAEliminated()) {
        std::cout << " (Eliminated)";
    } else if (modA != 0) {
        std::cout << " (" << pA->getCurrentWager() << (modA > 0 ? " + " : " - ")
                  << (modA > 0 ? modA : -modA) << " modifier)";
    }
    if (!round.isPlayerAEliminated() && scoreA > target) {
        std::cout << " [BUST!]";
    }
    std::cout << "\n";

    std::cout << pB->getName() << " Final Score: " << scoreB;
    if (round.isPlayerBEliminated()) {
        std::cout << " (Eliminated)";
    } else if (modB != 0) {
        std::cout << " (" << pB->getCurrentWager() << (modB > 0 ? " + " : " - ")
                  << (modB > 0 ? modB : -modB) << " modifier)";
    }
    if (!round.isPlayerBEliminated() && scoreB > target) {
        std::cout << " [BUST!]";
    }
    std::cout << "\n\n";

    bool aValid = !round.isPlayerAEliminated() && (scoreA <= target);
    bool bValid = !round.isPlayerBEliminated() && (scoreB <= target);

    if (!aValid && !bValid) {
        std::cout << "Neither player survived the round! The round is a DRAW.\n";
        std::cout << "Pot of " << round.getTotalPot() << " chips rolls over to the next round.\n";
        round.setRolloverPot(round.getTotalPot());
    } else if (aValid && !bValid) {
        std::cout << pA->getName() << " survives and wins the pot of " << round.getTotalPot() << " chips!\n";
        *pA += round.getTotalPot();
        round.setRolloverPot(0);
    } else if (!aValid && bValid) {
        std::cout << pB->getName() << " survives and wins the pot of " << round.getTotalPot() << " chips!\n";
        *pB += round.getTotalPot();
        round.setRolloverPot(0);
    } else {
        if (scoreA > scoreB) {
            std::cout << pA->getName() << " is closest to " << target << " and wins "
                      << round.getTotalPot() << " chips!\n";
            *pA += round.getTotalPot();
            round.setRolloverPot(0);
        } else if (scoreB > scoreA) {
            std::cout << pB->getName() << " is closest to " << target << " and wins "
                      << round.getTotalPot() << " chips!\n";
            *pB += round.getTotalPot();
            round.setRolloverPot(0);
        } else {
            std::cout << "Exact score tie at " << scoreA << "! The round is a DRAW.\n";
            std::cout << "Pot of " << round.getTotalPot() << " chips rolls over to the next round.\n";
            round.setRolloverPot(round.getTotalPot());
        }
    }

    round.setRoundFinished(true);
    return nullptr;
}