#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "Ball.h"
#include <stdexcept>

using Catch::Approx;

TEST_CASE("Ball updates position linearly based on velocity and delta time", "[ball]") { 

    Ball ball({0.f, 0.f}, {10.f, 5.f}, 10.f);
    ball.updatePosition(0.5f);

    CHECK(ball.getPosition().x == Approx(5.f));
    CHECK(ball.getPosition().y == Approx(2.5f));
}

TEST_CASE("Ball rejects non-positive radius at construction", "[ball]") {
    REQUIRE_THROWS_AS(Ball({0.f, 0.f}, {0.f, 0.f}, 0.f), std::invalid_argument);
    REQUIRE_THROWS_AS(Ball({0.f, 0.f}, {0.f, 0.f}, -5.f), std::invalid_argument);
}