#ifndef ROUNDSTATE_HPP
#define ROUNDSTATE_HPP

#include <string>

class Round; 

class RoundState {
protected:
    std::string stateName;

public:
    RoundState();
    RoundState(const std::string& name);
    virtual ~RoundState();

    std::string getStateName() const;

    virtual RoundState* handle(Round& round) = 0;
};

#endif