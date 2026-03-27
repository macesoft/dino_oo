#pragma once

#include "config/constants.h"

// Decorative cloud. Moves left each frame; no collision.

class Cloud {
public:
    Cloud(int x, int y);

    void moveLeft()    noexcept;
    bool isOffScreen() const noexcept;

    int x() const noexcept { return x_; }
    int y() const noexcept { return y_; }

private:
    int x_, y_;
};
