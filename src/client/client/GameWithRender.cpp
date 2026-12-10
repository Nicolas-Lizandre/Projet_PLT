//
// Created by nicol on 12/11/2026.
//
#include "GameWithRender.h"

#include <iostream>
#include <array>
#include <vector>
#include <string>
#include <algorithm>
#include <random>
#include <thread>

using namespace client;

bool running = false;

GameWithRender::GameWithRender() :
gamecore(state::State(mutex)), engine(engine::Engine(mutex,running)), render(render::Render(gamecore,engine,mutex)) {
    gamecore.getBoard().shuffle();
}

GameWithRender::~GameWithRender() = default;

void GameWithRender::run(){
    running = true;
    std::thread engine_task(&engine::Engine::run, &engine);
    render.run(); //le SFML doit être dans le thread principal
    running = false;
    engine_task.join(); //Attente de la fin du render
    std::cout << "ergr" << std::endl;
}



