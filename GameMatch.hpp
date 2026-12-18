#ifndef GAMEMATCH_HPP
#define GAMEMATCH_HPP

#include <string>
#include "Player.hpp"
#include "Dice.hpp"
#include "ScoreBoard.hpp"
#include "ConsoleUI.hpp"

class GameMatch {
private:
    Player playerA;
    Player playerB;
    Dice dice;
    ScoreBoard scoreBoard;
    ConsoleUI ui;
    int maxRounds;
    int startingChips;

    void playMatch();

public:
    GameMatch();
    GameMatch(const std::string& nameA, const std::string& nameB, int rounds, int startChips);

    int getMaxRounds() const;
    int getStartingChips() const;

    void run();
};

#endif