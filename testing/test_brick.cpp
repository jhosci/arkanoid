#include <catch2/catch_test_macros.hpp>
#include "Brick.h"
#include <stdexcept>

TEST_CASE("Brick tracks hit points and marks itself destroyed only when HP reaches zero", "[brick]") {
    SECTION("Brick with 3 HP survives two hits and is destroyed on the third") {
        Brick brick({100.f, 100.f}, {50.f, 20.f}, 3);

        brick.onHit();
        brick.onHit();
        REQUIRE_FALSE(brick.isDestroyed());

        brick.onHit();
        CHECK(brick.isDestroyed());
    }

    SECTION("Brick with 1 HP clamps HP at zero instead of going negative on extra hits") {
        Brick brick({100.f, 100.f}, {50.f, 20.f}, 1);

        brick.onHit();
        brick.onHit();

        CHECK(brick.getHp() == 0);
        CHECK(brick.isDestroyed());
    }
}

TEST_CASE("Brick rejects non-positive size, non-positive HP, or negative score at construction", "[brick]") {
    REQUIRE_THROWS_AS(Brick({0.f, 0.f}, {0.f, 20.f}, 1), std::invalid_argument);
    REQUIRE_THROWS_AS(Brick({0.f, 0.f}, {50.f, -10.f}, 1), std::invalid_argument);
    REQUIRE_THROWS_AS(Brick({0.f, 0.f}, {50.f, 20.f}, 0), std::invalid_argument);
    REQUIRE_THROWS_AS(Brick({0.f, 0.f}, {50.f, 20.f}, -2), std::invalid_argument);
    REQUIRE_THROWS_AS(Brick({0.f, 0.f}, {50.f, 20.f}, 1, -10), std::invalid_argument);
}

TEST_CASE("ArmoredBrick ignores damage on its armored side and takes damage from other sides", "[brick][armored]") {
    ArmoredBrick brick({100.f, 100.f}, {50.f, 20.f}, 2, HitSide::Bottom);

    brick.onHit(HitSide::Bottom);
    CHECK(brick.getHp() == 2);
    CHECK_FALSE(brick.isDestroyed());

    brick.onHit(HitSide::Top);
    CHECK(brick.getHp() == 1);

    brick.onHit(HitSide::Left);
    CHECK(brick.getHp() == 0);
    CHECK(brick.isDestroyed());
}