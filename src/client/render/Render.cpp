#include <SFML/Window/Event.hpp>
#include "Render.h"

#include <iostream>

#include "render/TitleScreen.h"
#include <memory>
#include <thread>

#include "ArialFont.h"
#include "GameModeScreen.h"
#include "GameScreen.h"
#include "VictoryScreen.h"
#include "render/completeSprite.h"
#include "render/completeText.h"

#define MAX_FRAME_RATE 60
#define VIDEO_MODE_SIZE sf::Vector2u(800, 600)

render::Render::Render (state::State & gamecore, engine::Engine & engine, std::mutex & mutex) : engine(engine), gamecore(gamecore), mutex(mutex){ //La liste d'init est bien car elle permet d'éviter les copies
    try {ArialFont::font = sf::Font("../assets/arial.ttf");} //Revoir décla arial.ttf
    catch (...) {std::cout << "Error loading arial.ttf" << std::endl;
        throw std::runtime_error("Error loading arial.ttf");}

    window = sf::RenderWindow(sf::VideoMode(VIDEO_MODE_SIZE), "MEILLEUR JEU",sf::Style::Default,
    sf::State::Windowed);
    //Je vais devoir push et demander aux autres de tester
    window.setVerticalSyncEnabled(true);
    window.setFramerateLimit(MAX_FRAME_RATE);
    current_screen_state = std::make_unique<TitleScreen>(window);
}

render::Render::~Render() {
    std::cout << std::endl << "Render destroyed" << std::endl;
}

void render::Render::run() {
    std::unique_lock<std::mutex> lock(mutex);
    lock.unlock();
    while (window.isOpen()) {
        while (auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            lock.lock();
            manageGUI_Event(*event); //Needs protection
            lock.unlock();
        }

        if (!window.isOpen())
            break;

        std::this_thread::sleep_for(
            std::chrono::milliseconds(40));

        lock.lock();
        manageDraw(); //Needs protection
        lock.unlock();

        seekDemandNewScreen(); //Doesn't need protection (doesn't modify engine and state)

    }
}

void render::Render::manageGUI_Event (sf::Event &event) {
    current_screen_state->handleEvents(event);
}
void render::Render::manageDraw() {
    current_screen_state->drawablesUpdate();
    window.clear();
    const std::vector<completeSprite> & sprites = current_screen_state->getSprites();
    for(const auto & sprite : sprites) {
        if(sprite.visible == true)
            window.draw(*(sprite.sprite));
    }

    for(const completeText & complete_text : current_screen_state->getTexts()){
        if(complete_text.visible == true)
            window.draw(*complete_text.text);
    }
    window.display();
}
// Reads current_screen_state of New ScreenStateQuerried
void render::Render::seekDemandNewScreen () {
    if(current_screen_state->getDemandScreenChange() != NO_QUERY) {
        if(current_screen_state->getDemandScreenChange() == TITLESCREEN) {
            current_screen_state = std::make_unique<TitleScreen>(window);
        }
        else if(current_screen_state->getDemandScreenChange() == GAMEMODESCREEN) {
            current_screen_state = std::make_unique<GameModeScreen>(window,gamecore,engine);
        }
        else if(current_screen_state->getDemandScreenChange() == GAMESCREEN) {
            current_screen_state = std::make_unique<GameScreen>(window,gamecore,engine);
        }
        else if(current_screen_state->getDemandScreenChange() == VICTORYSCREEN) {
            current_screen_state = std::make_unique<VictoryScreen>(window, gamecore);
        }

    }

}


