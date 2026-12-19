//
// Created by tompi on 20/11/2026.
//
#include "easyAI.h"

#include <iostream>
#include <ostream>
#include <random>

#include "state.h"
using namespace state;

ai::easyAI::easyAI() {
}

std::array<int, 2> ai::easyAI::chooseInsert(State &state) {
    auto &board = state.getBoard();
    std::random_device randomDevice; // seed
    std::mt19937 generator(randomDevice()); //Mersenne Twister
    std::array<int, 2> insert;
    int insertnumber;
    int rotation = 0;

    std::uniform_int_distribution<int> rotationDistribution(0, 3); // uniform distribution for rotation
    rotation = rotationDistribution(generator);
    for (int i = 0; i < rotation; i++) {
        board.turnMasterplate();
    }
    auto authorizedInserts = state.getAuthorizedInserts();
    std::uniform_int_distribution<int> distribution(0,authorizedInserts.size()-1);
    insertnumber = distribution(generator);
    insert[0] = authorizedInserts[insertnumber][0];
    insert[1] = authorizedInserts[insertnumber][1];
    return insert;
}

std::array<int, 2> ai::easyAI::chooseMovement( State &state) {
    auto &board = state.getBoard();
    auto &player = state.getPlayers()[state.getCurrentPlayer()];
    auto position = player->getPosition();
    std::array<int, 2> mov;
    std::vector<std::array<int, 2> > reachable=board.searchPath(position[0],position[1]);
    int movenumber;
    const auto &playground = std::move(board.getPlayground());
    auto treasure_index = player->getTreasureIndex();
    auto treasure_list = player->getTreasureList();
    if (treasure_index < treasure_list.size()){
        for (std::array<int, 2> reach : reachable) {
            if (playground[reach[0]][reach[1]]->hasTreasure(treasure_list[treasure_index]) ) {
                return reach;
            }
        }
    }

    std::random_device randomDevice; // seed
    std::mt19937 generator(randomDevice()); //Mersenne Twister
    std::uniform_int_distribution<int> distribution(0,reachable.size()-1);
    movenumber = distribution(generator);
    mov =reachable[movenumber];
    return mov;
}


