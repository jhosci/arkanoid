// CZY DAMY RADĘ?
// TAK, DAMY RADĘ!
#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include <stdexcept>
#include "LevelBuilder.h"

using Catch::Approx;

TEST_CASE("LevelBuilder constructs brick grid with calculated positions, HP, and scores", "[levelbuilder]") {
    const vector2d arenaSize{800.f, 600.f};
    const LevelBuilder builder(arenaSize);

    SECTION("Bricks tile the grid: a row spans the arena width and each cell follows the previous one") {
        Layout layout(COLUMNS * ROWS, 0);
        layout[0] = 1;
        layout[2 * COLUMNS + 1] = 1;

        const auto bricks = builder.build(layout);
        REQUIRE(bricks.size() == 2);

        const vector2d size = bricks[0]->getSize();
        const vector2d first = bricks[0]->getPosition();
        const vector2d second = bricks[1]->getPosition();

        CHECK(size.x * COLUMNS == Approx(arenaSize.x));
        CHECK(size.y * ROWS == Approx(arenaSize.y * 0.5f));
        CHECK(first.x == Approx(0.f));
        CHECK(first.y == Approx(arenaSize.y * 0.1f));
        CHECK(second.x == Approx(first.x + size.x));
        CHECK(second.y == Approx(first.y + 2.f * size.y));
    }

    SECTION("A cell's value becomes the brick's HP, and its score is 10 per HP") {
        Layout layout(COLUMNS * ROWS, 0);
        layout[2 * COLUMNS + 3] = 2;   // column 3, row 2

        const auto bricks = builder.build(layout);
        REQUIRE(bricks.size() == 1);

        // hand-computed: cell 800/12 wide, 37.5 high, top margin 60
        CHECK(bricks[0]->getPosition().x == Approx(200.f));
        CHECK(bricks[0]->getPosition().y == Approx(135.f));
        CHECK(bricks[0]->getHp() == 2);
        CHECK(bricks[0]->getScore() == 20);
    }

    SECTION("Returns an empty vector when all layout cells are zero") {
        CHECK(builder.build(Layout(COLUMNS * ROWS, 0)).empty());
    }
}

TEST_CASE("LevelBuilder rejects a layout of the wrong size", "[levelbuilder]") {
    const LevelBuilder builder({800.f, 600.f});

    REQUIRE_THROWS_AS(builder.build(Layout(COLUMNS * ROWS - 1, 1)), std::invalid_argument);
    REQUIRE_THROWS_AS(builder.build(Layout{}), std::invalid_argument);
}

TEST_CASE("LevelBuilder rejects non-positive arena dimensions", "[levelbuilder]") {
    REQUIRE_THROWS_AS(LevelBuilder({0.f, 600.f}), std::invalid_argument);
    REQUIRE_THROWS_AS(LevelBuilder({800.f, -1.f}), std::invalid_argument);
}