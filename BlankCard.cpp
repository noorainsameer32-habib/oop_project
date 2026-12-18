#include "BlankCard.hpp"
#include <iostream>

BlankCard::BlankCard() 
    : Card("Blank", "Bluff", false), isUnlimited(true) {}

BlankCard::BlankCard(const std::string& name, bool unlimited) 
    : Card(name, "Bluff", false), isUnlimited(unlimited) {}

BlankCard::~BlankCard() {}

bool BlankCard::getIsUnlimited() const {
    return isUnlimited;
}

void BlankCard::markAsUsed() {
    if (!isUnlimited) {
        isUsed = true;
    }
}

void BlankCard::resolveEffect() const {
    std::cout << "[" << cardName << "] Bluff card played. No special effect triggered.\n";
}

Card* BlankCard::clone() const {
    return new BlankCard(*this);
}