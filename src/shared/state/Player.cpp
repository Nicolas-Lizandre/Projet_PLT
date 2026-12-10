//
// Created by tompi on 20/11/2026.
//

#include "Player.h"
#include "State.h"

void state::Player::move(int i, int j) {
    position[0]=i;
    position[1]=j;
}

const std::array<int, 2> &state::Player::getStarting_position() const {
    return starting_position;
}


std::array<int, 2>  state::Player::getPosition () {
    return position;
}

state::Treasure state::Player::getCurrentTreasure() const {
    if (treasure_index >= static_cast<int>(treasure_list.size())) {
        return Treasure::NONE;
    }

    return treasure_list[treasure_index];
}

int state::Player::getTreasureIndex () {
    return treasure_index;
}

void state::Player::setTreasureList(const std::vector<state::Treasure> & treasures)
{
    treasure_list = treasures;
    treasure_index = 0;
}

void state::Player::advanceTreasure() {
    if (treasure_index < static_cast<int>(treasure_list.size())) {
        ++treasure_index;
    }
}

state::Player::Player(int i, int j) {
    position[0]=i;
    position[1]=j;
    starting_position[0]=i;
    starting_position[1]=j;
}

//To Modify - WIP
std::array<int,2> state::Player::chooseMovement (std::vector<std::array<int,2>> reachable, state::State & state) {
    return {0,0};
}
std::array<int,2> state::Player::chooseInsert (state::State & state) {
    return {0,0};
}
std::unique_ptr<state::Player> state::Player::clone () {
    return std::make_unique<state::Player>(0,0);
}