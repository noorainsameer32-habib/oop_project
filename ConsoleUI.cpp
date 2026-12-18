#include "ConsoleUI.hpp"
#include <iostream>

ConsoleUI::ConsoleUI() : clearLines(35) {}

ConsoleUI::ConsoleUI(int lines) : clearLines(lines > 0 ? lines : 35) {}

int ConsoleUI::getClearLines() const {
    return clearLines;
}

void ConsoleUI::clearScreen() const {
    for (int i = 0; i < clearLines; ++i) {
        std::cout << '\n';
    }
}

void ConsoleUI::waitForEnter(const std::string& prompt) const {
    std::cout << prompt;
    std::string dummy;
    std::getline(std::cin, dummy);
}

void ConsoleUI::displayWelcomeMenu() const {
    std::cout << "=========================================\n";
    std::cout << "            SNIPER'S GAMBIT              \n";
    std::cout << "=========================================\n";
    std::cout << "1. Start New Game (8 Rounds)\n";
    std::cout << "2. How to Play / Rules\n";
    std::cout << "3. Exit Game\n";
    std::cout << "-----------------------------------------\n";
}

void ConsoleUI::displayRules() const {
    std::cout << "\n================ GAME RULES ================\n";
    std::cout << "- Both players start with 50 chips over 8 rounds.\n";
    std::cout << "- Reaching 0 chips after any round is an instant loss.\n";
    std::cout << "- Each round rolls 3 dice for a Target Number (3 to 18).\n";
    std::cout << "- Wager sizes: 1-4 chips = SMALL | 5+ chips = BIG.\n";
    std::cout << "- Cards: Sniper (Big), Sniper (Small), Shield, +2, -2 (1 use each), Blank (Unlimited).\n";
    std::cout << "- Snipe Win: Matching your opponent's bet size bypasses math and steals the pot.\n";
    std::cout << "- Snipe Miss: Misreading your opponent's bet size eliminates your round score (0).\n";
    std::cout << "- Shield Block: Blocks an incoming Sniper and eliminates the attacker's round score (0).\n";
    std::cout << "  (If no one plays a Sniper, the Shield is wasted and discarded.)\n";
    std::cout << "- Snipe Clash: Both players sniping successfully cancels out; pot rolls over.\n";
    std::cout << "- Math Phase: Closest final score to Target without going over wins.\n";
    std::cout << "  Exceeding the Target is a BUST. Ties or double eliminations roll the pot over.\n";
    std::cout << "- Final Round Rollover: Any unclaimed pot after Round 8 splits 50/50.\n";
    std::cout << "============================================\n";
}

void ConsoleUI::displayTurnHeader(int roundNum, int targetNum, int rolloverPot,
                                  const Player& activePlayer, const std::string& opponentName) const {
    std::cout << "=== ROUND " << roundNum << " ===\n";
    std::cout << "Target Number: " << targetNum << "\n";
    std::cout << "Rollover Pot:  " << rolloverPot << " chips\n\n";
    std::cout << "[" << activePlayer.getName() << "'s Turn - " << opponentName << " look away]\n";
    std::cout << "Your Chips: " << activePlayer.getChipBalance() << "\n\n";
}

void ConsoleUI::displayMatchWinner(const Player& pA, const Player& pB, int totalRoundsPlayed) const {
    std::cout << "\n=========================================\n";
    std::cout << "               GAME OVER                 \n";
    std::cout << "=========================================\n";
    std::cout << "Rounds Completed: " << totalRoundsPlayed << "\n";
    std::cout << pA.getName() << " Final Chips: " << pA.getChipBalance() << "\n";
    std::cout << pB.getName() << " Final Chips: " << pB.getChipBalance() << "\n\n";

    if (pA == pB) {
        std::cout << "RESULT: THE MATCH ENDS IN A DRAW!\n";
    } else if (pA.getChipBalance() > pB.getChipBalance()) {
        std::cout << "RESULT: " << pA.getName() << " WINS THE MATCH!\n";
    } else {
        std::cout << "RESULT: " << pB.getName() << " WINS THE MATCH!\n";
    }
    std::cout << "=========================================\n";
}

int ConsoleUI::getValidatedInt(const std::string& prompt, int minVal, int maxVal) const {
    int choice = 0;
    while (true) {
        std::cout << prompt;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        std::cin.ignore(10000, '\n');
        if (choice < minVal || choice > maxVal) {
            std::cout << "Please enter a value between " << minVal << " and " << maxVal << ".\n";
            continue;
        }
        return choice;
    }
}

int ConsoleUI::getWagerChoice(const Player& player) const {
    int maxChips = player.getChipBalance();
    int wager = 0;
    while (true) {
        std::cout << "Enter wager (1-4 = Small, 5+ = Big, max " << maxChips << ", or -1 for All-In): ";
        if (!(std::cin >> wager)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input. Enter a valid integer.\n";
            continue;
        }
        std::cin.ignore(10000, '\n');
        if (wager == -1 || (wager >= 1 && wager <= maxChips)) {
            return wager;
        }
        std::cout << "Invalid wager. Must be between 1 and " << maxChips << " (or -1 for All-In).\n";
    }
}

std::string ConsoleUI::getPlayerName(const std::string& defaultName) const {
    std::cout << "Enter name for " << defaultName << " (press ENTER for default): ";
    std::string input;
    std::getline(std::cin, input);
    return input.empty() ? defaultName : input;
}