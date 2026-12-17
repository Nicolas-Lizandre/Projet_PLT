//
// Created by tompi on 08/10/2026.
//
#include "State.h"

#include <algorithm>
#include <iostream>
#include <random>

#include "Player.h"


using namespace state;

#define BOARD_SIZE 7
#define FIRST_COLUMN 0
#define FIRST_LINE 0
#define LAST_COLUMN 6
#define LAST_LINE 6
#define STEP_FORWARD 1
#define STEP_BACKWARD (BOARD_SIZE - 1)

State::State(std::mutex & mutex): mutex(mutex), board(Board()), players({std::shared_ptr<Player>()}) {

}

Board& State::getBoard(){
    return board;
}

std::vector<std::shared_ptr<Player>>& State::getPlayers()  {
    return players;
}


bool State::verifyMovementValidity(int i, int j,std::vector<std::array<int, 2>> legal_moves ) {
    for ( auto& pos : legal_moves) {
        if (pos[0] == i && pos[1] == j) {
            return true;
        }
    }
    return false;
}

bool State::verifyInsertValidity(int i, int j) {
    for ( auto& insert : board.legal_inserts) {
        if (insert[0] == i && insert[1] == j && (forbiddenInsert[0] != i || forbiddenInsert[1] != j)) {
            return true;
        }
    }
    return false;
}

std::vector<std::array<int, 2> > State::getAuthorizedInserts() {
    std::vector<std::array<int, 2> > authorizedInserts;
    for ( auto& insert : board.legal_inserts) {
        if (insert[0]!= forbiddenInsert[0] || insert[1]!= forbiddenInsert[1]) {
            authorizedInserts.push_back(insert);
        }
    }
    return authorizedInserts;
}

bool State::applyInsertion(int i, int j) {
    if (!verifyInsertValidity(i,j)) {
        return false;
    }
    // Insert the plate before moving the players
    board.insertPlate(i, j);
    switch(i) {
        case FIRST_LINE:
            forbiddenInsert={LAST_LINE,j};
        case LAST_LINE:
            forbiddenInsert={FIRST_LINE,j};
    }
    switch (j) {
        case FIRST_COLUMN:
            forbiddenInsert={i,LAST_COLUMN};
        case LAST_COLUMN:
            forbiddenInsert={i,FIRST_COLUMN};
    }
    movePlayers(i, j);
    return true;
}

void State::movePlayers(int i, int j) {
    for (auto &player : players) {
        std::array<int, 2> p = player->getPosition();

        if (i == 0 || i == 6) {
            // Shift players on column j
            if (p[1] == j) {
                player->move(
                    (p[0] + (i == 0 ? 1 : 6)) % 7,
                    j
                );
            }
        } else {
            // Shift players on row i
            if (p[0] == i) {
                player->move(
                    i,
                    (p[1] + (j == 0 ? 1 : 6)) % 7
                );
            }
        }
    }
}

bool State::obtainTreasure(int playerIndex) {
    if (playerIndex < 0 ||
        playerIndex >= static_cast<int>(players.size())) {
        return false;
    }

    Player &player = *players[playerIndex];
    std::array<int, 2> position = player.getPosition();

    if (!board.hasTreasureAt(position[0], position[1],
                            player.getCurrentTreasure())) {
        return false;
    }

    player.advanceTreasure();
    return true;
}


State::State(State& other)
    : mutex(other.mutex), board(other.board), players(other.players),currentPlayer(other.currentPlayer),forbiddenInsert(other.forbiddenInsert)
{
    for (int i = 0; i < static_cast<int>(players.size()); i++) {
        if (other.players[i]) {
            players[i] = other.players[i]->clone();
        }
    }
}


TurnPhase State::getPhase () {
    return phase;
}



int State::getCurrentPlayer() {
    return currentPlayer;
}

void state::State::advanceTurn () {
    if (phase == INSERT_PIECE) {
        phase = MOVE;
        return;
    }

    if (phase == MOVE) {
        currentPlayer = static_cast<int>((currentPlayer + 1) % players.size());
        phase = INSERT_PIECE;
        //return; <- If the next turn is for CPUs it will be done immediatly
    }
}



void State::dealTreasures() {
    //Répartition initiale des trésors
    std::array<Treasure,TOTAL_AMOUNT_OF_TREASURES>  treasures{}; //TOTAL_AMOUNT_OF_TREASURES
    for (int k = 0; k < static_cast<int>(treasures.size()); ++k) {
        treasures[k] = static_cast<Treasure>(k + 1);
    }

    std::mt19937 generator(std::random_device{}());
    shuffle(treasures.begin(), treasures.end(), generator);

    int treasures_per_player = TOTAL_AMOUNT_OF_TREASURES/players.size();
    std::cout<< "treasures_per_player : "<< treasures_per_player<<std::endl;
    for (int p = 0; p < players.size(); ++p) {
        std::vector<Treasure> objectives(treasures_per_player); //static_cast<int>(24/players.size()) makes the calculus done in compilation
        std::copy_n(treasures.begin() + p * treasures_per_player, treasures_per_player, objectives.begin());
        //Il faut modifier tous les std::array<Treasure, 12> en std::vector<Treasure>
        players[p]->setTreasureList(objectives); //Problème dedans !!!!!!!!!!!!!!!!!!!!
    }
}

void State::setCurrentPlayer (int turn) {
    currentPlayer=turn;
}