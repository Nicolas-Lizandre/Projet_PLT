#include "Engine.h"
#include "Command.h"
#include <iostream>
#include <shared_mutex>
#include <thread>

using namespace engine;

Engine::Engine(std::mutex & mutex, bool & running) : mutex(mutex), running(running) {
    //rules = RulesAPI();
}

Engine::~Engine() {
    std::cout <<"ListCommands destroyed"<< std::endl;

}

const std::vector<std::unique_ptr<Command>> & Engine::getListCommands()  {
    return list_commands;
}

void Engine::exeAll () {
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
        std::unique_lock<std::mutex> lock(mutex);
        exeAll(); //Needs protection
        lock.unlock();
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}

