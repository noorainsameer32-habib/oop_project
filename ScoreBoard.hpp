#ifndef SCOREBOARD_HPP
#define SCOREBOARD_HPP

#include "Player.hpp"

class ScoreBoard {
private:
    int playerAChips;
    int playerBChips;
    int currentPot;

public:
    ScoreBoard();
    ScoreBoard(int startChipsA, int startChipsB, int initialPot);

    int getPlayerAChips() const;
    int getPlayerBChips() const;
    int getCurrentPot() const;

    void syncBoard(const Player& pA, const Player& pB);
    void syncBoard(const Player& pA, const Player& pB, int rolloverPot);

    void displayStandings(const Player& pA, const Player& pB) const;
};

#endif