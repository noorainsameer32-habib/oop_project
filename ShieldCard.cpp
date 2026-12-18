#include "ShieldCard.hpp"
#include <iostream>

ShieldCard::ShieldCard() 
    : Card("Shield", "Defense", false), eliminatesAttacker(true) {}

ShieldCard::ShieldCard(const std::string& name, bool eliminates) 
    : Card(name, "Defense", false), eliminatesAttacker(eliminates) {}

ShieldCard::~ShieldCard() {}

bool ShieldCard::getEliminatesAttacker() const {
    return eliminatesAttacker;
}

void ShieldCard::resolveEffect() const {
    std::cout << "[" << cardName << "] Defensive barrier raised against incoming Snipes!\n";
}

Card* ShieldCard::clone() const {
    return new ShieldCard(*this);
}