#include "core/CollisionDetector.h"

bool CollisionDetector::check(const Dino&                dino,
                               const std::vector<Cactus>& cacti) noexcept {
    for (const auto& c : cacti) {
        const bool xOverlap = dino.hitRight() >= c.hitLeft()
                           && dino.hitLeft()  <= c.hitRight();
        const bool yOverlap = dino.hitBottom() >= c.hitTop()
                           && dino.hitTop()    <= c.hitBottom();
        if (xOverlap && yOverlap) return true;
    }
    return false;
}
