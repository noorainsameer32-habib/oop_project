#ifndef BLANKCARD_HPP
#define BLANKCARD_HPP

#include "Card.hpp"

class BlankCard : public Card {
private:
    bool isUnlimited;

public:
    BlankCard();
    BlankCard(const std::string& name, bool unlimited);
    ~BlankCard() override;

    bool getIsUnlimited() const;

    void markAsUsed() override;
    void resolveEffect() const override;
    Card* clone() const override;
};

#endif