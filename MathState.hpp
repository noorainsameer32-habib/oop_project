#ifndef MATHSTATE_HPP
#define MATHSTATE_HPP

#include <string>
#include "RoundState.hpp"

class MathState : public RoundState {
public:
    MathState();
    MathState(const std::string& name);
    ~MathState() override;

    RoundState* handle(Round& round) override;
};

#endif