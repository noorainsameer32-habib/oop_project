#include <cstdlib>
#include <ctime>
#include "GameMatch.hpp"

const int MAX_ROUNDS = 8;
const int STARTING_CHIPS = 50;

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    GameMatch match("Player A", "Player B", MAX_ROUNDS, STARTING_CHIPS);
    match.run();

    return 0;
}