#include "LevelGenerator.h"
#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include <algorithm>
#include <cmath>
#include <iostream>

using Catch::Approx;
using Values = LevelGenerator::CellValues;

namespace {
Values emptyValues() { return Values(COLUMNS * ROWS, 0.f); }
}

TEST_CASE("sample normalizes a field to [0,1]") {
    const auto values = LevelGenerator::sample({[](int col, int) { return static_cast<float>(col); }});

    CHECK(values[0] == Approx(0.f));
    CHECK(values[5] == Approx(5.f / 11.f));
    CHECK(values[COLUMNS - 1] == Approx(1.f));
}

TEST_CASE("mirror copies the left half onto the right and leaves the left alone") {
    Values values = emptyValues();
    for (std::size_t i = 0; i < values.size(); ++i) values[i] = static_cast<float>(i);

    LevelGenerator::mirror(values);

    CHECK(values[11] == 0.f);                    // row 0, col 11 <- col 0
    CHECK(values[1 * COLUMNS + 10] == 13.f);     // row 1, col 10 <- row 1, col 1
    CHECK(values[5] == 5.f);                     // left half untouched
}

TEST_CASE("toLayout keeps the strongest cells and maps value to HP") {
    Values values = emptyValues();
    values[0] = 1.0f; values[1] = 0.9f; values[2] = 0.8f; values[3] = 0.7f; values[4] = 0.6f;

    // 0.05 * 96 cells = 4.8 -> 5 bricks, threshold = 0.6
    const Layout layout = LevelGenerator::toLayout(values, {0.05f, 3, 400.f});

    CHECK(layout[0] == 3);
    CHECK(layout[1] == 3);
    CHECK(layout[2] == 2);
    CHECK(layout[3] == 1);
    CHECK(layout[4] == 1);
    CHECK(std::ranges::count_if(layout, [](int c) { return c > 0; }) == 5);
}

TEST_CASE("toLayout keeps every cell tied at the cut, so mirrored twins stay together") {
    Values values = emptyValues();
    values[0] = 1.0f; values[1] = 0.9f; values[2] = 0.8f; values[3] = 0.7f;
    values[4] = 0.6f; values[5] = 0.6f;   // tie straddles the 5-brick cut

    const Layout layout = LevelGenerator::toLayout(values, {0.05f, 3, 400.f});

    CHECK(std::ranges::count_if(layout, [](int c) { return c > 0; }) == 6);
}

TEST_CASE("toLayout never returns an empty level") {
    Values values = emptyValues();
    values[7] = 1.f;

    const Layout layout = LevelGenerator::toLayout(values, {0.f, 1, 400.f});

    CHECK(layout[7] == 1);
    CHECK(std::ranges::count_if(layout, [](int c) { return c > 0; }) == 1);
}

TEST_CASE("generate yields valid, symmetric, deterministic layouts for any level") {
    const LevelGenerator generator;

    for (int level = 1; level <= 50; ++level) {
        const Layout layout = generator.generate(level);
        const LevelParameters parameters = LevelParameters::forLevel(level);
        INFO("level " << level);

        REQUIRE(layout.size() == static_cast<std::size_t>(COLUMNS * ROWS));
        CHECK(layout == generator.generate(level));

        int bricks = 0;
        for (int cell : layout) {
            CHECK(cell >= 0);
            CHECK(cell <= parameters.maxHP);
            if (cell > 0) ++bricks;
        }
        CHECK(bricks >= std::lround(parameters.fillRatio * layout.size()));

        for (int row = 0; row < ROWS; ++row)
            for (int col = 0; col < COLUMNS / 2; ++col)
                CHECK(layout[row * COLUMNS + col] == layout[row * COLUMNS + COLUMNS - 1 - col]);
    }
}

TEST_CASE("print generated levels", "[.print]") {
    const LevelGenerator generator;
    for (int level : {1, 2, 3, 4, 5, 6, 12, 20, 40, 100}) {
        const Layout layout = generator.generate(level);
        std::cout << "level " << level << "\n";
        for (int row = 0; row < ROWS; ++row) {
            for (int col = 0; col < COLUMNS; ++col) {
                const int cell = layout[row * COLUMNS + col];
                std::cout << (cell == 0 ? '.' : static_cast<char>('0' + cell)) << ' ';
            }
            std::cout << "\n";
        }
    }
}