#include "Player.hpp"
#include "SniperCard.hpp"
#include "ShieldCard.hpp"
#include "ModifierCard.hpp"
#include "BlankCard.hpp"

void Player::initializeDefaultHand() {
    hand.push_back(new SniperCard("Sniper (Big)", true));
    hand.push_back(new SniperCard("Sniper (Small)", false));
    hand.push_back(new ShieldCard("Shield", true));
    hand.push_back(new ModifierCard("+2 Modifier", 2));
    hand.push_back(new ModifierCard("-2 Modifier", -2));
    hand.push_back(new BlankCard("Blank", true));
}

void Player::clearHand() {
    for (size_t i = 0; i < hand.size(); ++i) {
        delete hand[i];
    }
    hand.clear();
    selectedCard = nullptr;
}

Player::Player() 
    : name("Unknown"), chipBalance(50), currentWager(0), isTurn(false), selectedCard(nullptr) {
    initializeDefaultHand();
}

Player::Player(const std::string& playerName, int startingChips) 
    : name(playerName), 
      chipBalance(startingChips >= 0 ? startingChips : 50), 
      currentWager(0), 
      isTurn(false), 
      selectedCard(nullptr) {
    initializeDefaultHand();
}

Player::Player(const Player& other) 
    : name(other.name), 
      chipBalance(other.chipBalance), 
      currentWager(other.currentWager), 
      isTurn(other.isTurn), 
      selectedCard(nullptr) {
    for (size_t i = 0; i < other.hand.size(); ++i) {
        Card* cloned = other.hand[i]->clone();
        hand.push_back(cloned);
        if (other.selectedCard == other.hand[i]) {
            selectedCard = cloned;
        }
    }
}

Player& Player::operator=(const Player& other) {
    if (this != &other) {
        clearHand();
        name = other.name;
        chipBalance = other.chipBalance;
        currentWager = other.currentWager;
        isTurn = other.isTurn;

        for (size_t i = 0; i < other.hand.size(); ++i) {
            Card* cloned = other.hand[i]->clone();
            hand.push_back(cloned);
            if (other.selectedCard == other.hand[i]) {
                selectedCard = cloned;
            }
        }
    }
    return *this;
}

Player::~Player() {
    clearHand();
}

std::string Player::getName() const {
    return name;
}

int Player::getChipBalance() const {
    return chipBalance;
}

int Player::getCurrentWager() const {
    return currentWager;
}

bool Player::getIsTurn() const {
    return isTurn;
}

bool Player::isBigWager() const {
    return currentWager >= 5;
}

bool Player::isOutOfChips() const {
    return chipBalance <= 0;
}

Card* Player::getSelectedCard() const {
    return selectedCard;
}

int Player::getHandSize() const {
    return static_cast<int>(hand.size());
}

void Player::setTurn(bool turnStatus) {
    isTurn = turnStatus;
}

void Player::resetRoundState() {
    currentWager = 0;
    selectedCard = nullptr;
}

void Player::displayHand() const {
    std::cout << name << "'s Tactical Hand:\n";
    for (size_t i = 0; i < hand.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << hand[i]->getCardName() << " [" 
                  << (hand[i]->getIsUsed() ? "USED" : "AVAILABLE") << "]\n";
    }
}

bool Player::chooseCard(int index) {
    int actualIndex = index - 1;
    if (actualIndex < 0 || actualIndex >= static_cast<int>(hand.size())) {
        return false;
    }
    if (hand[actualIndex]->getIsUsed()) {
        return false;
    }
    selectedCard = hand[actualIndex];
    selectedCard->markAsUsed();
    return true;
}

bool Player::placeWager(int amount) {
    if (amount < 1 || amount > chipBalance) {
        return false;
    }
    chipBalance -= amount;
    currentWager = amount;
    return true;
}

bool Player::placeWager(bool goAllIn) {
    if (!goAllIn || chipBalance <= 0) {
        return false;
    }
    currentWager = chipBalance;
    chipBalance = 0;
    return true;
}

Player& Player::operator+=(int chipsWon) {
    if (chipsWon > 0) {
        chipBalance += chipsWon;
    }
    return *this;
}

bool Player::operator==(const Player& other) const {
    return this->chipBalance == other.chipBalance;
}

std::ostream& operator<<(std::ostream& os, const Player& player) {
    os << player.name << " | Chips: " << player.chipBalance 
       << " | Wager: " << player.currentWager;
    if (player.currentWager > 0) {
        os << (player.isBigWager() ? " (BIG)" : " (SMALL)");
    }
    if (player.selectedCard != nullptr) {
        os << " | Card: [" << player.selectedCard->getCardName() << "]";
    }
    return os;
}