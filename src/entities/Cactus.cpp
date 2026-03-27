#include "entities/Cactus.h"

Cactus::Cactus(int startX, int groundRow, Type type)
    : x_(startX), groundRow_(groundRow), type_(type) {}

void Cactus::moveLeft() noexcept { --x_; }

bool Cactus::isOffScreen() const noexcept { return x_ + width() < 0; }

int Cactus::height() const noexcept { return type_ == Type::Tall ? 4 : 3; }
int Cactus::width()  const noexcept { return type_ == Type::Tall ? 5 : 4; }
