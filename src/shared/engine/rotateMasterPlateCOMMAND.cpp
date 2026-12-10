//
// Created by nicol on 11/11/2026.
//

#include <state/Board.h>
#include <state/State.h>

#include "rotateMasterplateCOMMAND.h"

using namespace engine;

rotateMasterplateCOMMAND::rotateMasterplateCOMMAND (state::State & gamecore) : Command(gamecore) {
}

void rotateMasterplateCOMMAND::exec () {
    gamecore.getBoard().turnMasterplate();//Rotation TRIGO
}
