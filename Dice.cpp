#include "Dice.hpp"
#include <cstdlib>

Dice::Dice() : faceValue(1), sides(6) {}

Dice::Dice(int numSides, int initialValue) 
    : faceValue(initialValue), sides(numSides > 0 ? numSides : 6) {}

int Dice::getFaceValue() const {
    return faceValue;
}

int Dice::getSides() const {
    return sides;
}

int Dice::roll() {
    faceValue = (std::rand() % sides) + 1;
    return faceValue;
}

int Dice::roll(int numOfDice) {
    int total = 0;
    for (int i = 0; i < numOfDice; ++i) {
        total += roll();
    }
    return total;
}