#include "entities/Cloud.h"

Cloud::Cloud(int x, int y) : x_(x), y_(y) {}

void Cloud::moveLeft()    noexcept { --x_; }
bool Cloud::isOffScreen() const noexcept { return x_ + Constants::CLOUD_W < 0; }
