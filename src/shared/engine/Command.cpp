//
// Created by nicol on 12/11/2026.
//

#include "Command.h"

using namespace engine;

Command::Command(state::State & gamecore) : gamecore(gamecore){};

Command::~Command() = default;