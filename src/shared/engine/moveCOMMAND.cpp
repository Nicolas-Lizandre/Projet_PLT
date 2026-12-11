//
// Created by nicol on 19/11/2026.
//
#include "Command.h"

#include <state/Board.h>
#include "moveCOMMAND.h"

#include <iostream>
#include <ostream>
#include <state/State.h>

using namespace engine;

moveCOMMAND::moveCOMMAND (int i, int j, state::State & gamecore) : i(i), j(j), Command(gamecore) {}

void moveCOMMAND::exec () {
    if(gamecore.getPhase() == state::MOVE) {

        std::shared_ptr<state::Player> & player = gamecore.getPlayers()[gamecore.getCurrentPlayer()];
        std::array<int, 2> player_pos = player->getPosition(); //chope position joueur

        for (auto available_pos : gamecore.getBoard().searchPath(player_pos[0], player_pos[1])) {
            std::cout <<  "player_pos   : " << player_pos[0] << " " << player_pos[1] << std::endl;
            std::cout <<  "available_pos: " << available_pos[0] << " " << available_pos[1] << std::endl;
            std::cout <<  "required_pos : " << i << " " << j << std::endl;
            std::cout << std::endl;

            if(available_pos == std::array<int, 2>{i , j}) {
                player->move(available_pos[0],available_pos[1]);
                gamecore.obtainTreasure(gamecore.getCurrentPlayer()); //Revoir ftment de la méth (mieux vaut la mettre dans player !)
                gamecore.advanceTurn();
                return;
            }
        }

    }

}

