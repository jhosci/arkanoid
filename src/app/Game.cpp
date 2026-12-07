#include "Game.h"
#include <algorithm>

namespace {

World createNewWorld() {
const vector2d arenaSize{windowWidth, windowHeight};

return World(Ball({0.f, 0.f}, {0.f, 0.f}, 8.f),           
            Arena(arenaSize),
            Player(),
            Paddle({350.f, windowHeight * .95f}, {100.f, 10.f}, 600.f, 0.f, arenaSize.x)
        );
    }
}

Game::Game():
    window_(sf::VideoMode({windowWidth, windowHeight}), "Arkanoid"),
    world_(createNewWorld()),
    renderer_("assets/font.ttf")
    {window_.setFramerateLimit(60);}

void Game::processEvents() {
    while (const auto event = window_.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window_.close();
            }
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) window_.close();
                if (key->code == sf::Keyboard::Key::F1) devMenuOpen_ = !devMenuOpen_;
            }

            controller_.handleEvent(*event, world_);
            if (devMenuOpen_) controller_.handleDevEvent(*event, world_);
        }
}

void Game::update(float dt) {
    if (window_.hasFocus()) {
        controller_.update(world_, dt);
    }
    world_.tick(dt);
}

void Game::render() {
    window_.clear(sf::Color(20, 20, 20));
    renderer_.drawAll(window_, world_);
    if (devMenuOpen_) renderer_.drawDevMenu(window_, world_);
    
    window_.display();
}

int Game::run() {
    sf::Clock clock;

    while (window_.isOpen()) {
        const float dt = std::min(clock.restart().asSeconds(), maxDt);

        processEvents();
        update(dt);
        render();
    }

    return 0;
}