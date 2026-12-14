#pragma once
#include "World.h"
#include "Menu.h"
#include <SFML/Window.hpp>
#include <optional>


class Controller {
    private:
        sf::Keyboard::Key left_ = sf::Keyboard::Key::Left;
        sf::Keyboard::Key right_ = sf::Keyboard::Key::Right;
        sf::Keyboard::Key launch_ = sf::Keyboard::Key::Space;
        sf::Keyboard::Key confirm_ = sf::Keyboard::Key::Enter;

        sf::Keyboard::Key menuUp_ = sf::Keyboard::Key::Up;
        sf::Keyboard::Key menuDown_ = sf::Keyboard::Key::Down;

        sf::Keyboard::Key devNextLevel_ = sf::Keyboard::Key::F2;
        sf::Keyboard::Key devPreviousLevel_ = sf::Keyboard::Key::F3;
        sf::Keyboard::Key devRestart_ = sf::Keyboard::Key::F4;
        sf::Keyboard::Key devGameOver_ = sf::Keyboard::Key::F5;
        sf::Keyboard::Key devClear_ = sf::Keyboard::Key::F6;

    public:
        // for events, like launching ball or restarting
        void handleEvent(const sf::Event& event, World& world) const;
        // dev menu keys
        void handleDevEvent(const sf::Event& event, World& world) const;
        // menu navigation; returns the chosen action when Enter is pressed
        std::optional<MenuAction> handleMenuEvent(const sf::Event& event, Menu& menu) const;
        // for moving the paddle
        void update(World& world, float dt) const;
};