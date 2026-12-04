//
// Created by tompi on 20/11/2026.
//
#include "Entity.h"

#include "Player.h"
#include "State.h"
using namespace state;

void Entity::move(int i, int j) {
    position[0]=i;
    position[1]=j;
}

const std::array<int, 2> &Entity::getStarting_position() const {
    return starting_position;
}


std::array<int, 2> Entity::getPosition () {
    return position;
}

Treasure Entity::getCurrentTreasure() const {
    if (treasure_index >= static_cast<int>(treasure_list.size())) {
        return NONE;
    }

    return treasure_list[treasure_index];
}

int Entity::getTreasureIndex () {
    return treasure_index;
}

std::vector<Treasure> Entity::getTreasureList() {
    return treasure_list;
}

void Entity::setTreasureList(const std::vector<Treasure> & treasures)
{
    treasure_list = treasures;
    treasure_index = 0;
}

void Entity::advanceTreasure() {
    if (treasure_index < static_cast<int>(treasure_list.size())) {
        ++treasure_index;
    }
}

Entity::Entity(int i, int j) {
    position[0]=i;
    position[1]=j;
    starting_position[0]=i;
    starting_position[1]=j;
}

//To Modify - WIP
std::array<int,2> Entity::chooseMovement (std::vector<std::array<int,2>> reachable, State & state) {
    return {0,0};
}
std::array<int,2> Entity::chooseInsert (State & state) {
    return {0,0};
}
std::unique_ptr<Entity> Entity::clone () {
    return std::make_unique<Player>(0,0);
}