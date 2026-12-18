#ifndef CARD_HPP
#define CARD_HPP

#include <string>

class Card {
protected:
    std::string cardName;
    std::string category;
    bool isUsed;

private:
    static int activeCardCount;

public:
    Card();
    Card(const std::string& name, const std::string& cat, bool usedStatus);
    
    Card(const Card& other); 
    
    virtual ~Card();

    std::string getCardName() const;
    std::string getCategory() const;
    bool getIsUsed() const;
    static int getActiveCardCount();

    virtual void markAsUsed();
    virtual int getModifierValue() const;

    virtual void resolveEffect() const = 0;
    virtual Card* clone() const = 0;
};

#endif