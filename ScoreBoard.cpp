#include "ScoreBoard.hpp"
#include <iostream>

ScoreBoard::ScoreBoard() 
    : playerAChips(50), playerBChips(50), currentPot(0) {}

ScoreBoard::ScoreBoard(int startChipsA, int startChipsB, int initialPot) 
    : playerAChips(startChipsA), playerBChips(startChipsB), currentPot(initialPot) {}

int ScoreBoard::getPlayerAChips() const {
    return playerAChips;
}

int ScoreBoard::getPlayerBChips() const {
    return playerBChips;
}

int ScoreBoard::getCurrentPot() const {
    return currentPot;
}

void ScoreBoard::syncBoard(const Player& pA, const Player& pB) {
    playerAChips = pA.getChipBalance();
    playerBChips = pB.getChipBalance();
    currentPot = pA.getCurrentWager() + pB.getCurrentWager();
}

void ScoreBoard::syncBoard(const Player& pA, const Player& pB, int rolloverPot) {
    playerAChips = pA.getChipBalance();
    playerBChips = pB.getChipBalance();
    currentPot = pA.getCurrentWager() + pB.getCurrentWager() + rolloverPot;
}

void ScoreBoard::displayStandings(const Player& pA, const Player& pB) const {
    std::cout << "\n--- Current Standings ---\n";
    std::cout << pA << "\n";
    std::cout << pB << "\n";
    std::cout << "Total Pot on Table: " << currentPot << " chips\n";
    std::cout << "-------------------------\n";
}