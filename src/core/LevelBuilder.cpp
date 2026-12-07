#include "LevelBuilder.h"
#include <stdexcept>


LevelBuilder::LevelBuilder(vector2d arenaSize) {
    if (arenaSize.x <= 0.f || arenaSize.y <= 0.f)
        throw std::invalid_argument("Arena dimensions must be positive");

    // bricks will take 50% of verictal space, leaving 10% free space on top and rest on the bottom
    brickSize_ = {arenaSize.x / COLUMNS, arenaSize.y / ROWS * 0.5f};
    topMargin_ = arenaSize.y * 0.1f;
}

vector2d LevelBuilder::brickPosition(int column, int row) const {
    return {column * brickSize_.x, topMargin_ + row * brickSize_.y};
}

std::vector<std::unique_ptr<Brick>> LevelBuilder::demoLevel() const {
    Layout layout(COLUMNS * ROWS, 0);

    for (int row = 0; row < 6; ++row) {
    const int hp = 3 - row / 2;
        for (int column = 1; column < COLUMNS - 1; ++column) {
            layout[row * COLUMNS + column] = hp;
        }
    }
    return build(layout); 
}


std::vector<std::unique_ptr<Brick>> LevelBuilder::build(const Layout& layout) const {
    if (layout.size() != static_cast<std::size_t>(COLUMNS * ROWS)) throw std::invalid_argument("Layout must have COLUMNS * ROWS cells");

    std::vector<std::unique_ptr<Brick>> bricks;

    for (int i = 0; i < layout.size(); i++) {
        if (layout[i] <= 0) continue;

        const int column = static_cast<int>(i) % COLUMNS;
        const int row = static_cast<int>(i) / COLUMNS;

        bricks.push_back(std::make_unique<Brick>(
            brickPosition(column, row),
            brickSize_,
            layout[i],
            layout[i] * 10
            ));
    }
    return bricks;
}