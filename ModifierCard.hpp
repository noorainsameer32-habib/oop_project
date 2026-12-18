#ifndef MODIFIERCARD_HPP
#define MODIFIERCARD_HPP
#include "Card.hpp"

class ModifierCard : public Card {
private:
    int modifierValue; 

public:
    ModifierCard();
    ModifierCard(const std::string& name, int modVal);
    ~ModifierCard() override;

    int getModifierValue() const override;

    void resolveEffect() const override;
    Card* clone() const override;
};

#endif