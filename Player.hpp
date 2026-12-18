#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <string>
#include <vector>
#include <iostream>
#include "Card.hpp"

class Player {
private:
    std::string name;
    int chipBalance;
    int currentWager;
    bool isTurn;
    std::vector<Card*> hand;
    Card* selectedCard;

    void initializeDefaultHand();
    void clearHand();

public:
    Player();
    Player(const std::string& playerName, int startingChips);

    Player(const Player& other);
    Player& operator=(const Player& other);
    ~Player();

    std::string getName() const;
    int getChipBalance() const;
    int getCurrentWager() const;
    bool getIsTurn() const;
    bool isBigWager() const;
    bool isOutOfChips() const;
    Card* getSelectedCard() const;
    int getHandSize() const;

    void setTurn(bool turnStatus);
    void resetRoundState();
    void displayHand() const;
    bool chooseCard(int index);

    bool placeWager(int amount);
    bool placeWager(bool goAllIn);

    Player& operator+=(int chipsWon);
    bool operator==(const Player& other) const;
    friend std::ostream& operator<<(std::ostream& os, const Player& player);
};

#endif