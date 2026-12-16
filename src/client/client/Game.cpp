//
// Created by tompi on 16/10/2026.
//

#include "Game.h"
#include <iostream>
#include <array>
#include <vector>
#include <string>
#include <thread>
#include <SFML/Window/Touch.hpp>
#include <ai/heuristicAI.h>
#include <engine/InsertPlateCOMMAND.h>
#include <engine/moveCOMMAND.h>

#include "state/Player.h"
#include "ai/easyAI.h"
#include "ai/hardAI.h"

using namespace std;
using namespace state;
using namespace ai;


enum Player_Level {HUMAN, EASY, NORMAL, HARD};
#define NUMBER_OF_TYPES_OF_TREASURES 25 //State::NUMBER_OF_TREASURES + 1

client::Game::Game() : state(State(mutex)) {
}

void client::Game::run() {

    int PlayerTurn = 0;
    Board &board = state.getBoard();
    board.shuffle();
    state.getPlayers().clear();
    state.getPlayers().push_back(std::make_unique<Player>(0,0)); //Player0
    state.getPlayers().push_back(std::make_unique<Player>(6,6)); //Player1
    std::array<int,2> Player_type={NORMAL,HARD};
    std::vector<std::unique_ptr<AI>> ai_list;
    for (auto type: Player_type) {
        if (type==HUMAN) {
            ai_list.push_back(NULL);
        }
        else if (type==EASY) {
            ai_list.push_back(std::make_unique<easyAI>());
        }
        else if (type==NORMAL) {
            ai_list.push_back(std::make_unique<heuristicAI>());
        }
        else if (type==HARD) {
            ai_list.push_back(std::make_unique<hardAI>());
        }
    }
    std::vector<std::shared_ptr<Player>> & players = state.getPlayers();

    string s;
    std::array<int, 2> mov;

    state.dealTreasures();
    const vector<array<int,2>> startingPositions = {
        players[0]->getPosition(),
        players[1]->getPosition()
    };

    array<int, 2> obtainedTreasures{};

    auto treasureName = [](Treasure treasure) {
        constexpr array<const char*, NUMBER_OF_TYPES_OF_TREASURES> names = {
            "NONE", "BAT", "BEETLE", "BOOK", "CANDLEHOLDER",
            "CAT", "CROWN", "CUP", "DAGGER",
            "DRAGON", "ENSEA", "GEM", "GENIE", "GHOST",
            "GNOME", "HELMET", "KEY", "LIZARD", "OWL",
            "POTION", "PURSE", "RAT", "RING", "SPIDER", "UNICORN"
        };

        return names[static_cast<int>(treasure)];
    };

    // Collect the current player positions
    auto getPositions = [&players]() {
        vector<array<int,2>> positions;

        for (auto &player : players) {
            positions.push_back(player->getPosition()); //corr getPosition
        }

        return positions;
    };

    while (true) {
        cout << "Player" << PlayerTurn << "'s turn" << endl;

        Treasure currentTreasure =
            players[PlayerTurn]->getCurrentTreasure();

        board.display({}, getPositions(), currentTreasure);

        cout << "Tresors obtenus : "
             << obtainedTreasures[PlayerTurn] << "/12" << endl;

        if (currentTreasure != NONE) {
            cout << "Objectif : \033[1;35m"
                 << treasureName(currentTreasure) << " ["
                 << (static_cast<int>(currentTreasure) < 10 ? "0" : "")
                 << static_cast<int>(currentTreasure)
                 << "]\033[0m" << endl;
        } else {
            cout << "Tous tes tresors sont obtenus ! Retourne en ("
                 << startingPositions[PlayerTurn][0] << ","
                 << startingPositions[PlayerTurn][1] << ")." << endl;
        }

        if (Player_type[PlayerTurn]==HUMAN) {
            mov = players[PlayerTurn]->chooseInsert(state);
        }
        else {
            mov = ai_list[PlayerTurn]->chooseInsert(state);
        }
        // Update tiles and players together
        if (!state.applyInsertion(mov[0], mov[1])) {
            cout << "Illegal insertion" << endl;
            continue;
        }

        // Read the position after the insertion
        std::array<int,2> position =
            players[PlayerTurn]->getPosition();

        vector<array<int, 2>> atteignables =
            board.searchPath(position[0], position[1]);

        board.display(atteignables, getPositions(), currentTreasure);

        cout << "Cases atteignables depuis   "
             << position[0] << position[1] << endl;

        for (const auto &c : atteignables) {
            cout << "(" << c[0] << "," << c[1] << ") ";
            cout << "\n";
        }


        if (Player_type[PlayerTurn]==HUMAN) {
            mov = players[PlayerTurn]->chooseMovement(atteignables,state);
        }
        else {
            mov = ai_list[PlayerTurn]->chooseMovement(atteignables,state);
        }

        if (state.verifyMovementValidity(mov[0], mov[1], atteignables)) {
            players[PlayerTurn]->move(mov[0], mov[1]);

            // Validate the active player's objective
            if (state.obtainTreasure(PlayerTurn)) {
                ++obtainedTreasures[PlayerTurn];

                cout << "\033[1;35mPlayer" << PlayerTurn
                     << " : tresor obtenu : "
                     << treasureName(currentTreasure)
                     << " !\033[0m" << endl;
            }

            if (players[PlayerTurn]->getCurrentTreasure() == NONE &&
                players[PlayerTurn]->getPosition() ==
                    startingPositions[PlayerTurn]) {
                board.display({}, getPositions(), NONE);

                cout << "Victoire du Player" << PlayerTurn
                     << " ! Les 12 tresors sont obtenus "
                     << "et tu es revenu au depart." << endl;
                break;
            }
        }
        else {
            std::cout << "You cheated" <<endl;
        }

        PlayerTurn = (PlayerTurn + 1) % 2;
        state.setCurrentPlayer(PlayerTurn);
        cout << endl;
    }
}


//This version is added to demonstrate how to use engine for the Console - don't hesitate to rewrite it yourself to understand

void client::Game::runWithEngine() {
    state.setCurrentPlayer(0);
    Board &board = state.getBoard();
    board.shuffle();

    std::mutex mutex;
    bool running = true;
    engine::Engine engine = engine::Engine(mutex,running,state);
    engine.setEntityList({engine::HEURISTIC_AI,engine::EASY_AI,engine::EASY_AI});

    std::vector<std::shared_ptr<Player>> players = state.getPlayers();

    auto treasureName = [](Treasure treasure) {
        constexpr array<const char*, NUMBER_OF_TYPES_OF_TREASURES> names = {
            "NONE", "BAT", "BEETLE", "BOOK", "CANDLEHOLDER",
            "CAT", "CROWN", "CUP", "DAGGER",
            "DRAGON", "ENSEA", "GEM", "GENIE", "GHOST",
            "GNOME", "HELMET", "KEY", "LIZARD", "OWL",
            "POTION", "PURSE", "RAT", "RING", "SPIDER", "UNICORN"
        };
        return names[static_cast<int>(treasure)];
    };

    auto getPositions = [&players]() {
        vector<array<int,2>> positions;

        for (auto &player : players) {
            positions.push_back(player->getPosition());
        }

        return positions;
    };

    while (true) {

        int PlayerTurn = state.getCurrentPlayer();
        Player & player = *players[PlayerTurn];
        cout << "Player" << PlayerTurn << "'s turn" << endl;

        Treasure currentTreasure = player.getCurrentTreasure();

        board.display({}, getPositions(), currentTreasure);

        cout << "Tresors obtenus : "
             << player.getTreasureIndex() << "/"
             << State::TOTAL_AMOUNT_OF_TREASURES/state.getPlayers().size()
             << endl;

        if (currentTreasure != NONE) {
            cout << "Objectif : \033[1;35m"
                 << treasureName(currentTreasure) << " ["
                 << (static_cast<int>(currentTreasure) < 10 ? "0" : "")
                 << static_cast<int>(currentTreasure)
                 << "]\033[0m" << endl;
        } else {
            cout << "Tous tes tresors sont obtenus ! Retourne en ("
                 << player.getStarting_position()[0] << ","
                 << player.getStarting_position()[1] << ")." << endl;
        }

        engine.exeAll();

        while(state.getPhase() == INSERT_PIECE) {
            std::array<int, 2> mov = player.chooseInsert(state);
            engine::InsertPlateCOMMAND(mov[0],mov[1],state).exec();
        }

        //atteignables calculus (should be inside chooseMovement) but keep it for text - atteignables to rename to reacheable
        vector<array<int, 2>> reachable = board.searchPath(player.getPosition()[0], player.getPosition()[1]);
        board.display(reachable, getPositions(), currentTreasure);
        cout << "Cases atteignables depuis   "<< player.getPosition()[0] << player.getPosition()[1] << endl;
        for (const auto &c : reachable) {
            cout << "(" << c[0] << "," << c[1] << ") ";
            cout << "\n";
        }

        engine.exeAll();
        while(state.getPhase() == MOVE) {
            std::array<int, 2>mov = players[PlayerTurn]->chooseMovement(reachable,state);
            engine::moveCOMMAND(mov[0],mov[1],state).exec(); //Treasure collection is done inside
            //advanceTurn() inside the COMMAND
        }

        // Validate the active player's objective
        if (state.obtainTreasure(PlayerTurn)) {
            cout << "\033[1;35mPlayer" << PlayerTurn
                 << " : tresor obtenu : "
                 << treasureName(currentTreasure)
                 << " !\033[0m" << endl;
        }

        if (player.getCurrentTreasure() == NONE && player.getPosition() == player.getStarting_position()) {
            board.display({}, getPositions(), NONE);

            cout << "Victoire du Player" << PlayerTurn
                 << " ! Les " << State::TOTAL_AMOUNT_OF_TREASURES/state.getPlayers().size()
                 <<" tresors sont obtenus "
                 << "et tu es revenu au depart." << endl;
            break;
        }
    }
}
