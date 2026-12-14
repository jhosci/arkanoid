#pragma once
#include "Player.h"
#include <filesystem>
#include <optional>

/*
Reads and writes the player's progress (lives, score, level) as a small text file.
Levels are generated from their number, so these three numbers
are enough to rebuild the exact level the player was on.
*/
class SaveFile {
    public:
        static bool save(const Player& player, const std::filesystem::path& path);
        static std::optional<Player> load(const std::filesystem::path& path);
        static void remove(const std::filesystem::path& path);
};