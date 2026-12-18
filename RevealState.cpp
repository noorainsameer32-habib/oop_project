#include "RevealState.hpp"
#include "MathState.hpp"
#include "Round.hpp"
#include "Player.hpp"
#include "Card.hpp"
#include "SniperCard.hpp"
#include "ShieldCard.hpp"
#include "ConsoleUI.hpp"
#include <iostream>

RevealState::RevealState() : RoundState("RevealState") {}

RevealState::RevealState(const std::string& name) : RoundState(name) {}

RevealState::~RevealState() {}

RoundState* RevealState::handle(Round& round) {
    Player* pA = round.getPlayerA();
    Player* pB = round.getPlayerB();
    const ConsoleUI* ui = round.getUI();

    ui->clearScreen();
    std::cout << "=== ROUND " << round.getRoundNumber() << " REVEAL ===\n";
    std::cout << "Target Number: " << round.getTargetNumber() << "\n";
    if (round.getRolloverPot() > 0) {
        std::cout << "Rollover Pot:  " << round.getRolloverPot() << " chips\n";
    }
    std::cout << "Total Pot:     " << round.getTotalPot() << " chips ("
              << pA->getName() << ": " << pA->getCurrentWager() << " | "
              << pB->getName() << ": " << pB->getCurrentWager() << ")\n\n";

    Card* cardA = pA->getSelectedCard();
    Card* cardB = pB->getSelectedCard();

    std::cout << pA->getName() << " played: ";
    cardA->resolveEffect(); 
    std::cout << pB->getName() << " played: ";
    cardB->resolveEffect(); 

    std::cout << "\n--- Resolving Cards ---\n";

    const SniperCard* sniperA = dynamic_cast<const SniperCard*>(cardA);
    const SniperCard* sniperB = dynamic_cast<const SniperCard*>(cardB);
    const ShieldCard* shieldA = dynamic_cast<const ShieldCard*>(cardA);
    const ShieldCard* shieldB = dynamic_cast<const ShieldCard*>(cardB);

    bool aSnipeHit = (sniperA != nullptr) && sniperA->checkSnipeSuccess(pB->getCurrentWager());
    bool bSnipeHit = (sniperB != nullptr) && sniperB->checkSnipeSuccess(pA->getCurrentWager());


    if (sniperA != nullptr && sniperB != nullptr) {
        if (aSnipeHit && bSnipeHit) {
            std::cout << "SNIPE CLASH! Both attacks hit and cancel each other out.\n";
            std::cout << "The round is a DRAW. Pot of " << round.getTotalPot()
                      << " chips rolls over to the next round.\n";
            round.setRolloverPot(round.getTotalPot());
            round.setRoundFinished(true);
            return nullptr;
        } else if (aSnipeHit) {
            std::cout << "SNIPE SUCCESS! " << pA->getName() << " bypasses the dice and steals the pot!\n";
            *pA += round.getTotalPot();
            round.setRolloverPot(0);
            round.setRoundFinished(true);
            return nullptr;
        } else if (bSnipeHit) {
            std::cout << "SNIPE SUCCESS! " << pB->getName() << " bypasses the dice and steals the pot!\n";
            *pB += round.getTotalPot();
            round.setRolloverPot(0);
            round.setRoundFinished(true);
            return nullptr;
        } else {
            std::cout << "BOTH SNIPES MISSED! Both players' round scores are eliminated (0).\n";
            round.setPlayerAEliminated(true);
            round.setPlayerBEliminated(true);
            return new MathState();
        }
    }

    if (sniperA != nullptr && shieldB != nullptr) {
        std::cout << pB->getName() << "'s SHIELD blocks " << pA->getName()
                  << "'s Snipe! " << pA->getName() << "'s score is eliminated for this round.\n";
        round.setPlayerAEliminated(true);
        return new MathState();
    }

    if (sniperB != nullptr && shieldA != nullptr) {
        std::cout << pA->getName() << "'s SHIELD blocks " << pB->getName()
                  << "'s Snipe! " << pB->getName() << "'s score is eliminated for this round.\n";
        round.setPlayerBEliminated(true);
        return new MathState();
    }

    if (sniperA != nullptr) {
        if (aSnipeHit) {
            std::cout << "SNIPE SUCCESS! " << pA->getName() << " predicted " << pB->getName()
                      << "'s wager size and steals the pot of " << round.getTotalPot() << " chips!\n";
            *pA += round.getTotalPot();
            round.setRolloverPot(0);
            round.setRoundFinished(true);
            return nullptr;
        } else {
            std::cout << "SNIPE MISSED! " << pA->getName() << " misread " << pB->getName()
                      << "'s wager size. " << pA->getName() << "'s score is eliminated for this round!\n";
            round.setPlayerAEliminated(true);
            return new MathState();
        }
    }

    if (sniperB != nullptr) {
        if (bSnipeHit) {
            std::cout << "SNIPE SUCCESS! " << pB->getName() << " predicted " << pA->getName()
                      << "'s wager size and steals the pot of " << round.getTotalPot() << " chips!\n";
            *pB += round.getTotalPot();
            round.setRolloverPot(0);
            round.setRoundFinished(true);
            return nullptr;
        } else {
            std::cout << "SNIPE MISSED! " << pB->getName() << " misread " << pA->getName()
                      << "'s wager size. " << pB->getName() << "'s score is eliminated for this round!\n";
            round.setPlayerBEliminated(true);
            return new MathState();
        }
    }

    if (shieldA != nullptr) {
        std::cout << pA->getName() << "'s Shield had no Snipe to block and is wasted.\n";
    }
    if (shieldB != nullptr) {
        std::cout << pB->getName() << "'s Shield had no Snipe to block and is wasted.\n";
    }
    if (shieldA == nullptr && shieldB == nullptr) {
        std::cout << "No Snipes or Shields played. Proceeding to math.\n";
    }

    return new MathState();
}