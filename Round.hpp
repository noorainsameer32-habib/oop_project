#ifndef ROUND_HPP
#define ROUND_HPP

#include "RoundState.hpp"
#include "Player.hpp"
#include "ScoreBoard.hpp"
#include "ConsoleUI.hpp"

class Round {
private:
    int roundNumber;
    int targetNumber;
    int rolloverPot;
    int totalPot;
    bool playerAEliminated;
    bool playerBEliminated;
    bool roundFinished;
    Player* playerA;
    Player* playerB;
    ScoreBoard* scoreBoard;
    const ConsoleUI* ui;
    RoundState* currentState;

    static int totalRoundsPlayed;

public:
    Round();
    Round(int roundNum, int target, int initialRollover,
          Player* pA, Player* pB, ScoreBoard* board, const ConsoleUI* consoleUI);

    Round(const Round& other) = delete;
    Round& operator=(const Round& other) = delete;
    ~Round();

    int getRoundNumber() const;
    int getTargetNumber() const;
    int getRolloverPot() const;
    int getTotalPot() const;
    bool isPlayerAEliminated() const;
    bool isPlayerBEliminated() const;
    bool isRoundFinished() const;
    Player* getPlayerA() const;
    Player* getPlayerB() const;
    ScoreBoard* getScoreBoard() const;
    const ConsoleUI* getUI() const;
    static int getTotalRoundsPlayed();
    static void resetTotalRoundsPlayed();

    void setRolloverPot(int pot);
    void setTotalPot(int pot);
    void setPlayerAEliminated(bool status);
    void setPlayerBEliminated(bool status);
    void setRoundFinished(bool status);

    void play();
};

#endif