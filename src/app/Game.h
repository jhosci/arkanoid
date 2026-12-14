#pragma once
#include <SFML/Graphics.hpp>
#include <filesystem>
#include <optional>
#include "World.h"
#include "Controller.h"
#include "Renderer.h"
#include "Menu.h"
#include "SaveFile.h"


namespace {
constexpr unsigned windowWidth = 800;
constexpr unsigned windowHeight = 600;
constexpr float maxDt = 1.0f / 30.0f;

} // END namespace

enum class Screen {Menu, Playing};


class Game {
private:
    sf::RenderWindow window_;
    World world_;
    Controller controller_;
    Renderer renderer_;

    bool devMenuOpen_ = false;

    Screen screen_ = Screen::Menu;
    std::filesystem::path savePath_ = "savegame.txt";
    Menu menu_;



    void processEvents();
    void update(float dt);
    void render();

    Menu makeMenu() const;
    void openMenu();
    void handleMenuAction(std::optional<MenuAction> action);
    void startNewGame();
    void continueGame();
    void saveProgress() const;
    void quit();

public:
    Game();
    int run();
};