#ifndef SHIELDCARD_HPP
#define SHIELDCARD_HPP

#include "Card.hpp"

class ShieldCard : public Card {
private:
    bool eliminatesAttacker;

public:
    ShieldCard();
    ShieldCard(const std::string& name, bool eliminates);
    ~ShieldCard() override;

    bool getEliminatesAttacker() const;

    void resolveEffect() const override;
    Card* clone() const override;
};

#endif