#include "World.h"
#include "Geometry.h"
#include <algorithm>
#include <cmath>

namespace { 
// namespaces are cool, unnamed ones narrow the scope to fit to current file
// which we should be doing to avoid names mismatches

// Func calculates bounce angle of ball and Paddle, sits here bc neither of these classes should know abt eachother
// Takes a reference to ball and Paddle, returns new velocity of ball
vector2d calculateBounce(const Ball &ball, const Paddle &paddle) {
    float halfWidth = paddle.getSize().x / 2.0f;
    float paddleCenter = paddle.getPosition().x + halfWidth;

    //how far is the ball from the center of the paddle, cast on [-1,1]
    float offset = std::clamp((ball.getPosition().x - paddleCenter) / halfWidth, -1.0f, 1.0f);
    
    float maxAngleRad = radians(75.0f);
    float angle = offset * maxAngleRad;

    float speed = std::hypot(ball.getVelocity().x, ball.getVelocity().y);
    vector2d newVelocity = {speed * std::sin(angle), speed * std::cos(angle) * -1};

    return newVelocity;
}
}

World::World(Ball ball, Arena arena, Player player, Paddle paddle, std::vector<std::unique_ptr<Brick>> bricks, GameState state):
    ball_(ball),
    arena_(arena),
    player_(player),
    paddle_(paddle),
    bricks_(std::move(bricks)),
    state_(state),
    initialPlayer_(player),
    checkpoint_(player),
    levelBuilder_(arena_.getSize())
    {if (state_ == GameState::Serving) createBallOnPaddle();}

World::World(Ball ball, Arena arena, Player player, Paddle paddle, GameState state):
    World(ball, arena, player, paddle, {}, state)
    {if (state_ == GameState::Serving) beginLevel();}

void World::beginLevel() {
    checkpoint_ = player_;
    const int level = player_.getLevel();

    bricks_ = (level == 0) ? levelBuilder_.demoLevel() : levelBuilder_.build(levelGenerator_.generate(level));

    state_ = GameState::Serving;
    createBallOnPaddle();
}

void World::startNewGame() {
    // a restart never replays the demo: level 0 is only the first-run intro
    player_ = Player(initialPlayer_.getLives(), initialPlayer_.getScore(),
                     std::max(initialPlayer_.getLevel(), 1));
    beginLevel();
}

void World::restart() {
    if (state_ != GameState::GameOver) return;

    startNewGame();
}

void World::startNextLevel() {
    if (state_ != GameState::Cleared) return;

    player_.nextLevel();
    beginLevel();
}    

Player World::checkpoint() const {
    if (state_ != GameState::Cleared) return checkpoint_;

    Player next = player_;
    next.nextLevel();
    return next;
}

void World::resumeFrom(const Player& saved) {
    player_ = saved;
    beginLevel();
}

// check ball collision with arena walls
void World::handleWalls() {
    switch (arena_.checkWallHit(ball_))
    {
    case WallContact::Floor:
        player_.loseLife();
        if (player_.gameOver()) {
            state_ = GameState::GameOver;
        } else {
            state_ = GameState::Serving;
            createBallOnPaddle();
        }
        break;

    case WallContact::Ceiling:
        ball_.bounceY();
        break;

    case WallContact::SideWall:
        ball_.bounceX();
        break;

    case WallContact::None:
        break;
    }
}

void World::handlePaddleHit() {
    if (ball_.getVelocity().y <= 0) return; //don't do if alr going up
    
    HitSide side = circleHitRectangle(ball_.getPosition(), ball_.getRadius(),paddle_.getPosition(), paddle_.getSize());

    if (side != HitSide::Top) return;

    ball_.setVelocity(calculateBounce(ball_, paddle_));
}

void World::handleBrickHit() {
    for (auto& brick : bricks_) { 
        if (brick->isDestroyed()) continue;

        const HitSide side = circleHitRectangle(ball_.getPosition(), ball_.getRadius(),
                                                brick->getPosition(), brick->getSize());
        const vector2d v = ball_.getVelocity();

        switch (side) {
            // if the ball alr moving right direction, don't bounce it again
            case HitSide::Left:   if (v.x <= 0.0f) continue; ball_.bounceX(); break;
            case HitSide::Right:  if (v.x >= 0.0f) continue; ball_.bounceX(); break;
            case HitSide::Top:    if (v.y <= 0.0f) continue; ball_.bounceY(); break;
            case HitSide::Bottom: if (v.y >= 0.0f) continue; ball_.bounceY(); break;
            case HitSide::None:   continue;
        }

        brick->onHit(side);
        if (brick->isDestroyed()) player_.raiseScore(brick->getScore());
        return;
    }
}

void World::removeDestroyedBricks() {
    std::erase_if(bricks_, [](const auto& brick) { return brick->isDestroyed(); });

}

void World::createBallOnPaddle() {
    vector2d ballLocation = {paddle_.getPosition().x + paddle_.getSize().x / 2.0f,
        paddle_.getPosition().y - ball_.getRadius()};
    
    ball_ = Ball(ballLocation, {0.0f, 0.0f}, ball_.getRadius());
}

void World::movePaddleLeft(float dt) {paddle_.moveLeft(dt);}

void World::movePaddleRight(float dt) {paddle_.moveRight(dt);}

void World::launchBall() {
    if (state_ != GameState::Serving) return;

    const float netVelocity = LevelParameters::forLevel(player_.getLevel()).ballSpeed;
    float angle = radians(15); //might later randomize it
    float velocityX = netVelocity * std::sin(angle);
    float velocityY = netVelocity * std::cos(angle) * -1;

    ball_.setVelocity({velocityX, velocityY});
    state_ = GameState::Playing;
}

void World::tick(float dt) {
    switch (state_)
    {
    case GameState::Serving:
        createBallOnPaddle();
        return;

    case GameState::Cleared:
        return;

    case GameState::GameOver:
        return;

    case GameState::Playing:
        break;
    }

    // 700 px/s (speed cap) * 1/30 s (Game's maxDt) / 4 = 5.8 px per step,
    // under the ball radius (8 px).
    constexpr int substeps = 4;
    for (int i = 0; i < substeps && state_ == GameState::Playing; ++i) step(dt / substeps);
}

void World::step(float dt) {
    ball_.updatePosition(dt);

    handleWalls();
    if (state_ != GameState::Playing) return;

    handlePaddleHit();
    handleBrickHit();
    removeDestroyedBricks();

    if (bricks_.empty()) state_ = GameState::Cleared;
}

// dev tools

void World::jumpToLevel(int level) {
    // a dead player gets the starting lives back, otherwise the world would be
    // Serving with 0 lives
    const int lives = player_.gameOver() ? initialPlayer_.getLives() : player_.getLives();
    player_ = Player(lives, player_.getScore(), std::max(level, 0));
    beginLevel();
}

void World::forceRestart() {startNewGame();}

void World::forceGameOver() {
    while (!player_.gameOver()) player_.loseLife();
    state_ = GameState::GameOver;
}

void World::forceClear() {
    bricks_.clear();
    state_ = GameState::Cleared;
}