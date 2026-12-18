#include "GameMatch.hpp"
#include "Round.hpp"
#include <iostream>

GameMatch::GameMatch()
    : playerA("Player A", 50),
      playerB("Player B", 50),
      dice(6, 1),
      scoreBoard(50, 50, 0),
      ui(35),
      maxRounds(8),
      startingChips(50) {}

GameMatch::GameMatch(const std::string& nameA, const std::string& nameB, int rounds, int startChips)
    : playerA(nameA, startChips),
      playerB(nameB, startChips),
      dice(6, 1),
      scoreBoard(startChips, startChips, 0),
      ui(35),
      maxRounds(rounds > 0 ? rounds : 8),
      startingChips(startChips > 0 ? startChips : 50) {}

int GameMatch::getMaxRounds() const {
    return maxRounds;
}

int GameMatch::getStartingChips() const {
    return startingChips;
}

void GameMatch::playMatch() {
    ui.clearScreen();
    std::cout << "=== MATCH SETUP ===\n";
    std::string nameA = ui.getPlayerName("Player A");
    std::string nameB = ui.getPlayerName("Player B");

    playerA = Player(nameA, startingChips);
    playerB = Player(nameB, startingChips);
    scoreBoard = ScoreBoard(startingChips, startingChips, 0);
    Round::resetTotalRoundsPlayed();

    std::cout << "\nInitializing match... Giving " << startingChips << " chips to "
              << playerA.getName() << " and " << playerB.getName() << ".\n";
    std::cout << "Dealing 5 tactical cards + unlimited Blank card to each player...\n";
    ui.waitForEnter("Press ENTER to start Round 1...");

    int rolloverPot = 0;

    for (int r = 1; r <= maxRounds; ++r) {
        int targetNumber = dice.roll(3);

        Round currentRound(r, targetNumber, rolloverPot, &playerA, &playerB, &scoreBoard, &ui);
        currentRound.play();

        rolloverPot = currentRound.getRolloverPot();
        playerA.resetRoundState();
        playerB.resetRoundState();

        scoreBoard.syncBoard(playerA, playerB, rolloverPot);
        scoreBoard.displayStandings(playerA, playerB);

        if (playerA.isOutOfChips() && playerB.isOutOfChips()) {
            std::cout << "\nBoth players have run out of chips! Match ending early.\n";
            break;
        } else if (playerA.isOutOfChips()) {
            std::cout << "\n" << playerA.getName() << " reached 0 chips and is knocked out!\n";
            break;
        } else if (playerB.isOutOfChips()) {
            std::cout << "\n" << playerB.getName() << " reached 0 chips and is knocked out!\n";
            break;
        }

        if (r < maxRounds) {
            ui.waitForEnter("\nPress ENTER for Round " + std::to_string(r + 1) + "...");
        } else {
            ui.waitForEnter("\nFinal round complete. Press ENTER for Final Standings...");
        }
    }

    if (rolloverPot > 0) {
        if (playerA.isOutOfChips() && !playerB.isOutOfChips()) {
            std::cout << "\nUnclaimed rollover pot (" << rolloverPot << " chips) awarded to "
                      << playerB.getName() << " by knockout.\n";
            playerB += rolloverPot;
        } else if (playerB.isOutOfChips() && !playerA.isOutOfChips()) {
            std::cout << "\nUnclaimed rollover pot (" << rolloverPot << " chips) awarded to "
                      << playerA.getName() << " by knockout.\n";
            playerA += rolloverPot;
        } else {
            int splitShare = rolloverPot / 2;
            playerA += splitShare;
            playerB += splitShare;
            std::cout << "\nUnclaimed rollover pot (" << rolloverPot << " chips) split 50/50: +"
                      << splitShare << " chips to each player";
            if (rolloverPot % 2 != 0) {
                std::cout << " (1 odd chip forfeited)";
            }
            std::cout << ".\n";
        }
        rolloverPot = 0;
        scoreBoard.syncBoard(playerA, playerB, 0);
    }

    ui.displayMatchWinner(playerA, playerB, Round::getTotalRoundsPlayed());
    ui.waitForEnter("\nPress ENTER to return to the Main Menu...");
}

void GameMatch::run() {
    bool running = true;
    while (running) {
        ui.clearScreen();
        ui.displayWelcomeMenu();
        int option = ui.getValidatedInt("Select an option (1-3): ", 1, 3);

        if (option == 1) {
            playMatch();
        } else if (option == 2) {
            ui.displayRules();
            ui.waitForEnter("\nPress ENTER to return to the Main Menu...");
        } else {
            std::cout << "\nThanks for playing Sniper's Gambit!\n";
            running = false;
        }
    }
}