#ifndef BETTINGSTATE_HPP
#define BETTINGSTATE_HPP

#include <string>
#include "RoundState.hpp"

class Player;

class BettingState : public RoundState {
private:
    void takePlayerTurn(Round& round, Player* activePlayer, const std::string& opponentName) const;

public:
    BettingState();
    BettingState(const std::string& name);
    ~BettingState() override;

    RoundState* handle(Round& round) override;
};

#endif