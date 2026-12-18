#ifndef REVEALSTATE_HPP
#define REVEALSTATE_HPP

#include <string>
#include "RoundState.hpp"

class RevealState : public RoundState {
public:
    RevealState();
    RevealState(const std::string& name);
    ~RevealState() override;

    RoundState* handle(Round& round) override;
};

#endif