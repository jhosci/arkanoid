#include <catch2/catch_test_macros.hpp>
#include "Player.h"
#include <stdexcept>

TEST_CASE("Player manages lives, game-over state", "[player]") {
    SECTION("New player starts with 3 lives, 0 score, level 0, and active game state") {
        Player player;

        CHECK(player.getLives() == 3);
        CHECK(player.getScore() == 0);
        CHECK(player.getLevel() == 0);
        CHECK_FALSE(player.gameOver());
    }

    SECTION("Player triggers game over only when all lives are lost") {
        Player player(2);

        player.loseLife();
        CHECK_FALSE(player.gameOver());

        player.loseLife();
        CHECK(player.gameOver());
    }

    SECTION("Player lives clamp at zero after losing more lives than available") {
        Player player(1);

        player.loseLife();
        player.loseLife();

        CHECK(player.getLives() == 0);
    }
}

TEST_CASE("Player rejects negative lives, negative score, or level below 0 at construction", "[player]") {
    REQUIRE_THROWS_AS(Player(-1, 0, 1), std::invalid_argument);
    REQUIRE_THROWS_AS(Player(3, -10, 1), std::invalid_argument);
    REQUIRE_THROWS_AS(Player(3, 0, -1), std::invalid_argument);
}