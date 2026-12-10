//
// Created by nicol on 11/11/2026.
//
#include "InsertPlateCOMMAND.h"

#include <iostream>
#include <ostream>
#include <state/Board.h>
#include <state/State.h>
using namespace engine;


InsertPlateCOMMAND::InsertPlateCOMMAND (int i, int j, state::State & gamecore) : Command(gamecore), i(i), j(j) {}
void InsertPlateCOMMAND::exec() {
    if(gamecore.getPhase() == state::INSERT_PIECE) {
        if(gamecore.applyInsertion(i,j)) { //true if it's legal
            gamecore.advanceTurn();
        }
    } // verify à l'intérieur

}
