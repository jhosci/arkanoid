#include "Menu.h"
#include <stdexcept>
#include <utility>

Menu::Menu(std::vector<MenuEntry> entries): entries_(std::move(entries)) {
    if (entries_.empty()) throw std::invalid_argument("Menu needs at least one entry");
}

// "+ size" first so that 0 - 1 does not underflow the unsigned index
void Menu::moveUp()   {selected_ = (selected_ + entries_.size() - 1) % entries_.size();}

void Menu::moveDown() {selected_ = (selected_ + 1) % entries_.size();}

MenuAction Menu::selectedAction() const {return entries_[selected_].action;}

std::size_t Menu::selectedIndex() const {return selected_;}

const std::vector<MenuEntry>& Menu::entries() const {return entries_;}