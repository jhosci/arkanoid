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
    renderer_("assets/font.ttf"),
    menu_(makeMenu())
    {
        window_.setFramerateLimit(60);
        window_.setKeyRepeatEnabled(false);
    }

void Game::processEvents() {
    while (const auto event = window_.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            quit();
            continue;
        }

        const auto* key = event->getIf<sf::Event::KeyPressed>();
        if (key && key->code == sf::Keyboard::Key::Escape) {
            if (screen_ == Screen::Playing) openMenu();
            else quit();
            continue;
        }

        if (screen_ == Screen::Menu) {
            handleMenuAction(controller_.handleMenuEvent(*event, menu_));
        } else {
            if (key && key->code == sf::Keyboard::Key::F1) devMenuOpen_ = !devMenuOpen_;

            controller_.handleEvent(*event, world_);
            if (devMenuOpen_) controller_.handleDevEvent(*event, world_);
        }
    }
}

void Game::update(float dt) {
    if (screen_ != Screen::Playing) return;

    if (window_.hasFocus()) {
        controller_.update(world_, dt);
    }
    world_.tick(dt);
}

void Game::render() {
    window_.clear(sf::Color(20, 20, 20));

    if (screen_ == Screen::Menu) {
        renderer_.drawMenu(window_, menu_);
    } else {
        renderer_.drawAll(window_, world_);
        if (devMenuOpen_) renderer_.drawDevMenu(window_, world_);
    }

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

Menu Game::makeMenu() const {
    std::vector<MenuEntry> entries;
    if (SaveFile::load(savePath_)) entries.push_back({MenuAction::Continue, "Continue"});
    entries.push_back({MenuAction::NewGame, "New game"});
    entries.push_back({MenuAction::Exit, "Exit"});
    return Menu(std::move(entries));
}

void Game::openMenu() {
    saveProgress();
    devMenuOpen_ = false;
    screen_ = Screen::Menu;
    menu_ = makeMenu();   // rebuilt, so Continue shows up right after the first save
}

void Game::handleMenuAction(std::optional<MenuAction> action) {
    if (!action) return;

    switch (*action) {
        case MenuAction::Continue: continueGame(); break;
        case MenuAction::NewGame:  startNewGame(); break;
        case MenuAction::Exit:     quit();         break;
    }
}

void Game::startNewGame() {
    world_ = createNewWorld();
    devMenuOpen_ = false;
    screen_ = Screen::Playing;
}

void Game::continueGame() {
    const auto saved = SaveFile::load(savePath_);
    if (!saved) return;   // vanished or got damaged since the menu was built

    world_ = createNewWorld();
    world_.resumeFrom(*saved);
    devMenuOpen_ = false;
    screen_ = Screen::Playing;
}

// game over deletes the save, anything else stores the level-start checkpoint
void Game::saveProgress() const {
    if (world_.state() == GameState::GameOver) SaveFile::remove(savePath_);
    else SaveFile::save(world_.checkpoint(), savePath_);
}

void Game::quit() {
    if (screen_ == Screen::Playing) saveProgress();
    window_.close();
}