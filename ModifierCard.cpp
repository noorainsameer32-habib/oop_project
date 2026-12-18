#include "ModifierCard.hpp"
#include <iostream>

ModifierCard::ModifierCard() 
    : Card("+2 Modifier", "Math", false), modifierValue(2) {}

ModifierCard::ModifierCard(const std::string& name, int modVal) 
    : Card(name, "Math", false), modifierValue(modVal) {}

ModifierCard::~ModifierCard() {}

int ModifierCard::getModifierValue() const {
    return modifierValue;
}

void ModifierCard::resolveEffect() const {
    std::cout << "[" << cardName << "] Adjusting final wager score by " 
              << (modifierValue > 0 ? "+" : "") << modifierValue << ".\n";
}

Card* ModifierCard::clone() const {
    return new ModifierCard(*this);
}