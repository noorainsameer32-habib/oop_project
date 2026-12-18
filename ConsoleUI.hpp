#ifndef CONSOLEUI_HPP
#define CONSOLEUI_HPP

#include <string>
#include "Player.hpp"
#include "ScoreBoard.hpp"

class ConsoleUI {
private:
    int clearLines;

public:
    ConsoleUI();
    ConsoleUI(int lines);

    int getClearLines() const;

    void clearScreen() const;
    void waitForEnter(const std::string& prompt) const;
    void displayWelcomeMenu() const;
    void displayRules() const;
    void displayTurnHeader(int roundNum, int targetNum, int rolloverPot,
                           const Player& activePlayer, const std::string& opponentName) const;
    void displayMatchWinner(const Player& pA, const Player& pB, int totalRoundsPlayed) const;

    int getValidatedInt(const std::string& prompt, int minVal, int maxVal) const;
    int getWagerChoice(const Player& player) const;
    std::string getPlayerName(const std::string& defaultName) const;
};

#endif