#pragma once

#include "entities/Dino.h"
#include "entities/Cactus.h"
#include <vector>

// Stateless AABB collision check.
// Kept separate so neither Dino nor Cactus depends on the other.

class CollisionDetector {
public:
    static bool check(const Dino& dino, const std::vector<Cactus>& cacti) noexcept;

private:
    CollisionDetector() = delete;
};
