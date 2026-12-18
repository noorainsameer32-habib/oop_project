#ifndef DICE_HPP
#define DICE_HPP

class Dice {
private:
    int faceValue;
    int sides;

public:
    Dice();
    Dice(int numSides, int initialValue);

    int getFaceValue() const;
    int getSides() const;

    int roll();
    int roll(int numOfDice);
};

#endif