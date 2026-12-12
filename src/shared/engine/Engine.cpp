#include "Engine.h"
#include "Command.h"
#include <iostream>
#include <shared_mutex>
#include <thread>
#include <ai/easyAI.h>
#include <ai/hardAI.h>
#include <ai/heuristicAI.h>

#include "EntityQUERIED.h"
#include "InsertPlateCOMMAND.h"
#include "moveCOMMAND.h"
#include "setEntitiesCOMMAND.h"

using namespace engine;

Engine::Engine(std::mutex & mutex, bool & running, state::State & gamecore)
: mutex(mutex), running(running), gamecore(gamecore) {
    //rules = RulesAPI();
}

Engine::~Engine() {
    std::cout <<"Engine destroyed"<< std::endl;

}

const std::vector<std::unique_ptr<Command>> & Engine::getListCommands()  {
    return list_commands;
}

void Engine::exeAll () { //Should be way more reduced

    //AI RESOLUTION

    //ChooseMovement has to be redone ! Either chooseMovement(int current_Player or State & state)
    //the choose must use the engine to launch their commands !

    // { is used to force the player ref to not reach HUMAN Resolution else it causes conflits (ref modified while its modification)!!
    {
    state::Board &board = gamecore.getBoard();
    int current_player = gamecore.getCurrentPlayer();
    std::shared_ptr<state::Player> & player = gamecore.getPlayers().at(current_player);
    //AIs could be static methods

    //needed because handle event (which has the victory Screen) is only called by "a human event" else the AI does whatever
    if (gamecore.getPlayers().size() >= 2) {
        if(player->getTreasureIndex() == static_cast<int>(state::State::TOTAL_AMOUNT_OF_TREASURES/entity_list.size())
                    && player->getStarting_position() == player->getPosition()) {
            return; //waits for the events to process
        }
    }

    if (entity_list[current_player] != nullptr) {
        if(gamecore.getPhase() == state::INSERT_PIECE) {
            std::array<int, 2> insert_coord = entity_list[current_player]->chooseInsert(gamecore);
            InsertPlateCOMMAND(insert_coord[0],insert_coord[1],gamecore).exec();
            list_commands.clear();
        }
        else {
            std::array<int, 2> mov_coord = entity_list[current_player]->chooseMovement(board.searchPath(player->getPosition()[0],player->getPosition()[1]),gamecore);
            std::cout << mov_coord[0] << mov_coord[1] << std::endl;
            moveCOMMAND(mov_coord[0],mov_coord[1],gamecore).exec();
            list_commands.clear();
        }
    }
}
    //HUMAN resolution
    for (auto & command : list_commands) {
        command->exec();
    }
    list_commands.clear(); //On vide les commandes exécutées
}

void Engine::add (std::unique_ptr<Command> command) {
    list_commands.push_back(std::move(command));
}

void Engine::run() {
    while(running) {
        //if the first player is a CPU - we need to do an advance turn immediately
        std::unique_lock<std::mutex> lock(mutex);
        exeAll(); //Needs protection
        lock.unlock();
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}


//To rework : setEntitiesCOMMAND recould place him or be included
void Engine::setEntityList(std::array<EntityQUERIED, 4> toogle_list) { //Receive GameModeScreen toogle_list
    entity_list.clear();
    //We need entity list to carry the player's position and if it's an AI or not
    //We will indicate if it's an AI or not with nullptr (cheesy)
    for (auto & entity : toogle_list) {
        if(entity != NONE) {
            switch (entity) {
                case HUMAN: entity_list.push_back(nullptr); break;
                case EASY_AI: entity_list.push_back(std::make_unique<ai::easyAI>()); break;
                case HEURISTIC_AI: entity_list.push_back(std::make_unique<ai::heuristicAI>()); break;
                case HARD_AI: entity_list.push_back(std::make_unique<ai::hardAI>()); break;
                default: break;
            }
        }
    }

    std::cout<<"Entity list size: "<<entity_list.size()<<std::endl;
    setEntitiesCOMMAND(toogle_list,gamecore).exec();

}


//Resolution of the CPU by the Engine

