//
// Created by nicol on 27/11/2026.
//
#include "setEntitiesCOMMAND.h"

#include <iostream>
#include <ostream>
#include <SFML/System/Vector2.hpp>

#include <state/Player.h>
#include <state/State.h>

inline const std::array<std::array<int, 2>, 4> initial_positions{{
    {0, 0},
    {6, 6},
    {6, 0},
    {0, 6}
}};


using namespace engine;

setEntitiesCOMMAND::setEntitiesCOMMAND (std::array<EntityQUERIED,4> demand_entity_list,state::State & gamecore) :
Command(gamecore), demand_entity_list(demand_entity_list) {
}

//Could either be implemented in setEnties of Engine OR include the setEnties - To rework
void setEntitiesCOMMAND::exec () {
    std::vector<std::shared_ptr<state::Player>> & players = gamecore.getPlayers();
    //This is added for making Terminal and Mine version compatible
    players.clear(); //Dois être std::vector

    //Cannot FAIL
    for(int i = 0; i < demand_entity_list.size(); i++) {
        if(demand_entity_list[i] != NONE) {
            players.emplace_back(std::make_unique<state::Player>(initial_positions[i][0],initial_positions[i][1]));
        }
    }
    //Treasures need to be dealt with "literally"
    gamecore.dealTreasures();

}

//Set Entity gives to someone ?? (server?/client? but not gamecore)