#pragma once
#include <SFML/Graphics.hpp>
#include "World.h"
#include "Controller.h"
#include "Renderer.h"


namespace {
constexpr unsigned windowWidth = 800;
constexpr unsigned windowHeight = 600;
constexpr float maxDt = 1.0f / 30.0f;



} // END namespace


class Game {
private:
    sf::RenderWindow window_;
    World world_;
    Controller controller_;
    Renderer renderer_;

    bool devMenuOpen_ = false;

    void processEvents();
    void update(float dt);
    void render();

public:
    Game();
    int run();
};