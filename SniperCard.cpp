#include "SniperCard.hpp"
#include <iostream>

SniperCard::SniperCard() 
    : Card("Sniper (Big)", "Offense", false), targetsBigBet(true) {}

SniperCard::SniperCard(const std::string& name, bool targetsBig) 
    : Card(name, "Offense", false), targetsBigBet(targetsBig) {}

SniperCard::~SniperCard() {}

bool SniperCard::getTargetsBigBet() const {
    return targetsBigBet;
}

bool SniperCard::checkSnipeSuccess(int opponentWager) const {
    if (targetsBigBet) {
        return opponentWager >= 5;
    }
    return (opponentWager >= 1 && opponentWager <= 4);
}

void SniperCard::resolveEffect() const {
    std::cout << "[" << cardName << "] Attempting to snipe a " 
              << (targetsBigBet ? "BIG (5+)" : "SMALL (1-4)") << " wager!\n";
}

Card* SniperCard::clone() const {
    return new SniperCard(*this);
}