#include "Card.hpp"

int Card::activeCardCount = 0;

Card::Card() 
    : cardName("Generic Card"), category("None"), isUsed(false) {
    ++activeCardCount;
}

Card::Card(const std::string& name, const std::string& cat, bool usedStatus) 
    : cardName(name), category(cat), isUsed(usedStatus) {
    ++activeCardCount;
}

// --- LATEST ADDITION: Incrementing the static counter when a card is cloned ---
Card::Card(const Card& other) 
    : cardName(other.cardName), category(other.category), isUsed(other.isUsed) {
    ++activeCardCount;
}

Card::~Card() {
    --activeCardCount;
}

std::string Card::getCardName() const {
    return cardName;
}

std::string Card::getCategory() const {
    return category;
}

bool Card::getIsUsed() const {
    return isUsed;
}

int Card::getActiveCardCount() {
    return activeCardCount;
}

void Card::markAsUsed() {
    isUsed = true;
}

int Card::getModifierValue() const {
    return 0;
}