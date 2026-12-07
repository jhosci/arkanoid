#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "LevelParameters.h"

using Catch::Approx;

TEST_CASE("forLevel starts gentle, grows, and saturates at its caps", "[levelparameters]") {
    SECTION("level 1") {
        const LevelParameters p = LevelParameters::forLevel(1);
        CHECK(p.fillRatio == Approx(0.35f));
        CHECK(p.maxHP == 1);
        CHECK(p.ballSpeed == Approx(400.f));
    }
    SECTION("level 3") {
        const LevelParameters p = LevelParameters::forLevel(3);
        CHECK(p.fillRatio == Approx(0.45f));
        CHECK(p.maxHP == 2);
        CHECK(p.ballSpeed == Approx(450.f));
    }
    SECTION("far levels sit exactly on the caps") {
        const LevelParameters p = LevelParameters::forLevel(1000);
        CHECK(p.fillRatio == Approx(0.85f));
        CHECK(p.maxHP == 5);
        CHECK(p.ballSpeed == Approx(700.f));
    }
    SECTION("level 0, the demo, gets level-1 values") {
        CHECK(LevelParameters::forLevel(0).maxHP == 1);
        CHECK(LevelParameters::forLevel(0).ballSpeed == Approx(400.f));
    }
    SECTION("no parameter ever decreases with level") {
        for (int level = 1; level < 200; ++level) {
            const LevelParameters a = LevelParameters::forLevel(level);
            const LevelParameters b = LevelParameters::forLevel(level + 1);
            CHECK(b.fillRatio >= a.fillRatio);
            CHECK(b.maxHP >= a.maxHP);
            CHECK(b.ballSpeed >= a.ballSpeed);
        }
    }
}