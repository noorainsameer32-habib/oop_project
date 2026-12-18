#include "BettingState.hpp"
#include "RevealState.hpp"
#include "Round.hpp"
#include "Player.hpp"
#include "ScoreBoard.hpp"
#include "ConsoleUI.hpp"
#include <iostream>

BettingState::BettingState() : RoundState("BettingState") {}

BettingState::BettingState(const std::string& name) : RoundState(name) {}

BettingState::~BettingState() {}

void BettingState::takePlayerTurn(Round& round, Player* activePlayer, const std::string& opponentName) const {
    const ConsoleUI* ui = round.getUI();
    activePlayer->setTurn(true);

    ui->clearScreen();
    ui->displayTurnHeader(round.getRoundNumber(), round.getTargetNumber(),
                          round.getRolloverPot(), *activePlayer, opponentName);

    int wagerChoice = ui->getWagerChoice(*activePlayer);
    if (wagerChoice == -1) {
        activePlayer->placeWager(true);
        std::cout << "ALL-IN! Wagered " << activePlayer->getCurrentWager() << " chips.\n\n";
    } else {
        activePlayer->placeWager(wagerChoice);
    }

    activePlayer->displayHand();
    while (true) {
        int cardIdx = ui->getValidatedInt("Pick your card (1-" + std::to_string(activePlayer->getHandSize()) + "): ",
                                          1, activePlayer->getHandSize());
        if (activePlayer->chooseCard(cardIdx)) {
            break;
        }
        std::cout << "That card has already been used! Choose an available card.\n";
    }

    activePlayer->setTurn(false);
    ui->waitForEnter("\nInput saved. Press ENTER to clear the screen for " + opponentName + "...");
    ui->clearScreen();
}

RoundState* BettingState::handle(Round& round) {
    Player* pA = round.getPlayerA();
    Player* pB = round.getPlayerB();
    ScoreBoard* board = round.getScoreBoard();

    takePlayerTurn(round, pA, pB->getName());
    takePlayerTurn(round, pB, pA->getName());

    board->syncBoard(*pA, *pB, round.getRolloverPot());
    round.setTotalPot(board->getCurrentPot());

    return new RevealState();
}