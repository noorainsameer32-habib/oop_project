#include "RoundState.hpp"

RoundState::RoundState() : stateName("BaseState") {}

RoundState::RoundState(const std::string& name) : stateName(name) {}

RoundState::~RoundState() {}

std::string RoundState::getStateName() const {
    return stateName;
}