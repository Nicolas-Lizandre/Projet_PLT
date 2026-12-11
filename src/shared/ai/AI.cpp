//
// Created by tompi on 04/12/2026.
//

#include "AI.h"
using namespace ai;
using namespace state;

AI::AI() {
}

std::array<int,2> AI::chooseMovement (std::vector<std::array<int,2>> reachable, State & state) {
    return {0,0};
}
std::array<int,2> AI::chooseInsert (State & state) {
    return {0,0};
}