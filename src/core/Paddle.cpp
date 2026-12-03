#include "Paddle.h"
#include <algorithm>
#include <stdexcept>

Paddle::Paddle(vector2d position, vector2d size, float velocity, float minimumX, float maximumX): position_(position), size_(size), velocity_(velocity), minimumX_(minimumX), maximumX_(maximumX) {
    if (size_.x <= 0 || size_.y <= 0) throw std::invalid_argument("Paddle size must be positive");
    if (velocity_ <= 0) throw std::invalid_argument("Paddle velocity must be positive (you tried to reverse it?)");
    if (minimumX_ >= maximumX_) throw std::invalid_argument("Right arena bound must be greater than left");
    if (size_.x > maximumX_ - minimumX_) throw std::invalid_argument("Paddle must not be wider than the arena it moves on");
    
}


void Paddle::moveLeft(float dt) {
    position_.x = std::clamp(position_.x -= velocity_ * dt, minimumX_, maximumX_-size_.x);

}

void Paddle::moveRight(float dt) {
    position_.x = std::clamp(position_.x += velocity_ * dt, minimumX_, maximumX_-size_.x);
}

vector2d Paddle::getPosition() const {return position_;}

vector2d Paddle::getSize() const {return size_;}

float Paddle::getVelocity() const {return velocity_;}