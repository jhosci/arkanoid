#pragma once
#include <cstddef>
#include <string>
#include <vector>

enum class MenuAction {Continue, NewGame, Exit};

struct MenuEntry {
    MenuAction action;
    std::string label;
};

class Menu {
    private:
        std::vector<MenuEntry> entries_;
        std::size_t selected_ = 0;

    public:
        Menu(std::vector<MenuEntry> entries);

        void moveUp();
        void moveDown();

        MenuAction selectedAction() const;
        std::size_t selectedIndex() const;
        const std::vector<MenuEntry>& entries() const;
};