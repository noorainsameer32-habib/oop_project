#ifndef SNIPERCARD_HPP
#define SNIPERCARD_HPP

#include "Card.hpp"

class SniperCard : public Card {
private:
    bool targetsBigBet; 

public:
    SniperCard();
    SniperCard(const std::string& name, bool targetsBig);
    ~SniperCard() override;

    bool getTargetsBigBet() const;
    bool checkSnipeSuccess(int opponentWager) const;

    void resolveEffect() const override;
    Card* clone() const override;
};

#endif