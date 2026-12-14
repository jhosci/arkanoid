#include "SaveFile.h"
#include <fstream>
#include <map>
#include <stdexcept>
#include <string>
#include <system_error>

namespace {
constexpr const char* header = "arkanoid-save";
constexpr int formatVersion = 1;
}

bool SaveFile::save(const Player& player, const std::filesystem::path& path) {
    std::ofstream out(path);
    if (!out) return false;

    out << header << ' ' << formatVersion << '\n'
        << "lives " << player.getLives() << '\n'
        << "score " << player.getScore() << '\n'
        << "level " << player.getLevel() << '\n';

    out.close();
    return !out.fail();
}

std::optional<Player> SaveFile::load(const std::filesystem::path& path) {
    std::ifstream in(path);
    if (!in) return std::nullopt;

    std::string name;
    int version = 0;
    if (!(in >> name >> version) || name != header || version != formatVersion) return std::nullopt;

    // "key value" pairs, so a later version can add keys without breaking this reader
    std::map<std::string, int> values;
    std::string key;
    int value = 0;
    while (in >> key >> value) values[key] = value;

    if (!values.contains("lives") || !values.contains("score") || !values.contains("level"))
        return std::nullopt;

    try {
        return Player(values["lives"], values["score"], values["level"]);
    } catch (const std::invalid_argument&) {
        return std::nullopt;   // e.g. 0 lives or a negative score: the file was edited or damaged
    }
}

void SaveFile::remove(const std::filesystem::path& path) {
    std::error_code ignored;
    std::filesystem::remove(path, ignored);
}