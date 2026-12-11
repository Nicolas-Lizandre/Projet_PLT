//
// Created by tompi on 08/10/2026.
//
#include "Player.h"
#include "Board.h"
#include "State.h"

#include <iostream>
#include <ostream>

using namespace std;
using namespace state;


Player::Player(int i, int j){
    position[0]=i;
    position[1]=j;
    starting_position[0]=i;
    starting_position[1]=j;
    }

array<int, 2> Player::chooseInsert(State &state) {
    auto &board = state.getBoard();
    bool temp = true;
    string s;
    array<int, 2> mov;
    while (temp) {
        cout << " Masterplate: ";
        board.displayMasterplate();
        cout << " \n Do you want to turn the plate? (y/n)";
        cin >> s;

        if (s == "y") {
            board.turnMasterplate();
        } else if (s == "n") {
            temp = false;
        }
    }

    cout << "insert plate where? (write xy)";
    cin >> s;

    while (s.size() != 2) {
        cout << "Incorrect message length" << endl;
        cout << "insert plate where? (write xy)";
        cin >> s;
    }

    mov[0] = s[0] - '0';
    mov[1] = s[1] - '0';
    return mov;
}

array<int, 2> Player::chooseMovement(std::vector<std::array<int, 2> > reachable, State &state) {
    string s;
    std::array<int, 2> mov;

    cout << "move to? (write xy)";
    cin >> s;
    while (s.size() != 2) {
        cout << "Incorrect message length" << endl;
        cout << "move to? (write xy)";
        cin >> s;
    }

    mov[0] = s[0] - '0';
    mov[1] = s[1] - '0';
    return mov;
}

std::unique_ptr<Player> Player::clone() {
    return std::make_unique<Player>(*this);
}


void Player::move(int i, int j) {
    position[0]=i;
    position[1]=j;
}

const std::array<int, 2> &Player::getStarting_position() const {
    return starting_position;
}


std::array<int, 2> Player::getPosition () {
    return position;
}

Treasure Player::getCurrentTreasure() const {
    if (treasure_index >= static_cast<int>(treasure_list.size())) {
        return NONE;
    }

    return treasure_list[treasure_index];
}

int Player::getTreasureIndex () {
    return treasure_index;
}

std::vector<Treasure> Player::getTreasureList() {
    return treasure_list;
}

void Player::setTreasureList(const std::vector<Treasure> & treasures)
{
    treasure_list = treasures;
    treasure_index = 0;
}

void Player::advanceTreasure() {
    if (treasure_index < static_cast<int>(treasure_list.size())) {
        ++treasure_index;
    }
}