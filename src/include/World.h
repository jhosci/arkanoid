#pragma once
#include "Arena.h"
#include "Ball.h"
#include "Player.h"
#include "Paddle.h"
#include "Brick.h"
#include "LevelBuilder.h"
#include "LevelGenerator.h"
#include "LevelParameters.h"
#include <vector>
#include <memory>

// State machine
enum class GameState {Serving, Playing, GameOver, Cleared};

class World {
    private: 
        Ball ball_; //in future might need many balls
        Arena arena_;
        Player player_;
        Paddle paddle_;
        std::vector<std::unique_ptr<Brick>> bricks_;
        GameState state_; 
        Player initialPlayer_; // used to reset the game
        Player checkpoint_; // player as it was when the current level started, what save stores
        LevelBuilder levelBuilder_;
        LevelGenerator levelGenerator_;

        // one physicscs step of a Playing world; subtick
        void step(float dt);
        
        void beginLevel();
        void startNewGame();
        // put a ball on the paddle, for serving
        void createBallOnPaddle(); 
        void handleWalls();
        void handlePaddleHit();
        void handleBrickHit();
        // call std removing method of vector for bricks that have isDestroyed true
        void removeDestroyedBricks();
    public:
        // Builds its own level (what Game uses)
        World(Ball ball, Arena arena, Player player, Paddle paddle, GameState state = GameState::Serving);

        // Takes explicit bricks (what tests use)
        World(Ball ball, Arena arena, Player player, Paddle paddle, std::vector<std::unique_ptr<Brick>> bricks, GameState state);


        // core behavior

        void restart();
        void startNextLevel();
        // tick is the main game loop (under graphics, just core)

        // what to save: the player at the start of the current level (the next level, if this one is already cleared)
        Player checkpoint() const;
        // continue a saved game: starts the saved level with the saved stats
        void resumeFrom(const Player& saved);


        void tick(float dt);
    
        // controls

        void movePaddleLeft(float dt);
        void movePaddleRight(float dt);
        void launchBall();

        // getters for graphics layer to draw

        const Ball& ball() const { return ball_; }
        const Paddle& paddle() const { return paddle_; }
        const Player& player() const { return player_; }
        const std::vector<std::unique_ptr<Brick>>& bricks() const { return bricks_; }
        GameState state() const { return state_; }

        // dev tools (showcase): work in any game state
        void jumpToLevel(int level);
        void forceRestart();
        void forceGameOver();
        void forceClear();

    };