#include "entities/Dino.h"
#include "config/constants.h"

void Dino::setBase(int col, int baseRow) {
    col_     = col;
    baseRow_ = baseRow;
    topRow_  = baseRow;
}

void Dino::jump() {
    if (!jumping_ && !dead_) {
        jumping_   = true;
        jumpFrame_ = 0;
    }
}

void Dino::update() {
    if (dead_) return;

    if (jumping_) {
        topRow_ = baseRow_ - jumpOffset(++jumpFrame_);
        if (jumpFrame_ >= Constants::JUMP_TOTAL) {
            jumping_ = false;
            topRow_  = baseRow_;
        }
    }

    ++frameTick_;
    if (!jumping_ && frameTick_ % 5 == 0)
        animFrame_ ^= 1;
}

void Dino::kill()  { dead_ = true; }

void Dino::reset() {
    topRow_    = baseRow_;
    jumping_   = false;
    jumpFrame_ = 0;
    dead_      = false;
    animFrame_ = 0;
    frameTick_ = 0;
}

// Parabolic arc: 0 at f=0, JUMP_PEAK at midpoint, 0 at f=JUMP_TOTAL
int Dino::jumpOffset(int frame) noexcept {
    const float t = static_cast<float>(frame) / Constants::JUMP_TOTAL;
    return static_cast<int>(Constants::JUMP_PEAK * 4.0f * t * (1.0f - t));
}
