#include "Round.hpp"
#include "BettingState.hpp"

int Round::totalRoundsPlayed = 0;

Round::Round()
    : roundNumber(0),
      targetNumber(10),
      rolloverPot(0),
      totalPot(0),
      playerAEliminated(false),
      playerBEliminated(false),
      roundFinished(false),
      playerA(nullptr),
      playerB(nullptr),
      scoreBoard(nullptr),
      ui(nullptr),
      currentState(nullptr) {}

Round::Round(int roundNum, int target, int initialRollover,
             Player* pA, Player* pB, ScoreBoard* board, const ConsoleUI* consoleUI)
    : roundNumber(roundNum),
      targetNumber(target),
      rolloverPot(initialRollover),
      totalPot(initialRollover),
      playerAEliminated(false),
      playerBEliminated(false),
      roundFinished(false),
      playerA(pA),
      playerB(pB),
      scoreBoard(board),
      ui(consoleUI),
      currentState(new BettingState()) {
    ++totalRoundsPlayed;
}

Round::~Round() {
    delete currentState;
    currentState = nullptr;
}

int Round::getRoundNumber() const {
    return roundNumber;
}

int Round::getTargetNumber() const {
    return targetNumber;
}

int Round::getRolloverPot() const {
    return rolloverPot;
}

int Round::getTotalPot() const {
    return totalPot;
}

bool Round::isPlayerAEliminated() const {
    return playerAEliminated;
}

bool Round::isPlayerBEliminated() const {
    return playerBEliminated;
}

bool Round::isRoundFinished() const {
    return roundFinished;
}

Player* Round::getPlayerA() const {
    return playerA;
}

Player* Round::getPlayerB() const {
    return playerB;
}

ScoreBoard* Round::getScoreBoard() const {
    return scoreBoard;
}

const ConsoleUI* Round::getUI() const {
    return ui;
}

int Round::getTotalRoundsPlayed() {
    return totalRoundsPlayed;
}

void Round::resetTotalRoundsPlayed() {
    totalRoundsPlayed = 0;
}

void Round::setRolloverPot(int pot) {
    rolloverPot = pot;
}

void Round::setTotalPot(int pot) {
    totalPot = pot;
}

void Round::setPlayerAEliminated(bool status) {
    playerAEliminated = status;
}

void Round::setPlayerBEliminated(bool status) {
    playerBEliminated = status;
}

void Round::setRoundFinished(bool status) {
    roundFinished = status;
}

void Round::play() {
    if (playerA == nullptr || playerB == nullptr || scoreBoard == nullptr || ui == nullptr) {
        return;
    }

    while (currentState != nullptr && !roundFinished) {
        RoundState* nextState = currentState->handle(*this);
        if (nextState != currentState) {
            delete currentState;
            currentState = nextState;
        }
    }
}