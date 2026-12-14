#include "Controller.h"

void Controller::handleEvent(const sf::Event& event, World& world) const {
    if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->code == launch_) world.launchBall();
        if (key->code == confirm_) {world.restart(); world.startNextLevel();} // they won't execute together anyways
    }
}

void Controller::update(World& world, float dt) const {
    if (sf::Keyboard::isKeyPressed(left_))  world.movePaddleLeft(dt);
    if (sf::Keyboard::isKeyPressed(right_)) world.movePaddleRight(dt);
}

void Controller::handleDevEvent(const sf::Event& event, World& world) const {
    const auto* key = event.getIf<sf::Event::KeyPressed>();
    if (!key) return;

    if (key->code == devNextLevel_)          world.jumpToLevel(world.player().getLevel() + 1);
    else if (key->code == devPreviousLevel_) world.jumpToLevel(world.player().getLevel() - 1);
    else if (key->code == devRestart_)       world.forceRestart();
    else if (key->code == devGameOver_)      world.forceGameOver();
    else if (key->code == devClear_)         world.forceClear();
}

std::optional<MenuAction> Controller::handleMenuEvent(const sf::Event& event, Menu& menu) const {
    const auto* key = event.getIf<sf::Event::KeyPressed>();
    if (!key) return std::nullopt;

    if (key->code == menuUp_)   menu.moveUp();
    if (key->code == menuDown_) menu.moveDown();
    if (key->code == confirm_)  return menu.selectedAction();

    return std::nullopt;
}