#include "entities/ObstacleManager.h"
#include "config/constants.h"
#include <algorithm>
#include <cstdlib>

ObstacleManager::ObstacleManager(int screenCols, int screenRows, int groundRow)
    : screenCols_(screenCols), screenRows_(screenRows), groundRow_(groundRow) {
    reset();
}

void ObstacleManager::update() {
    for (auto& c  : cacti_)  c.moveLeft();
    for (auto& cl : clouds_) cl.moveLeft();
    pruneOffScreen();
    spawnCactusIfDue();
    spawnCloudIfDue();
}

void ObstacleManager::reset() {
    cacti_.clear();
    clouds_.clear();
    scheduleNextCactus();
    scheduleNextCloud();
}

// ── Private ──────────────────────────────────────────────────────────────────

void ObstacleManager::spawnCactusIfDue() {
    if (--nextCactusIn_ > 0) return;

    const Cactus::Type type = (rand() % Constants::TALL_RATIO == 0)
        ? Cactus::Type::Tall
        : Cactus::Type::Small;
    cacti_.emplace_back(screenCols_ - 1, groundRow_, type);
    scheduleNextCactus();
}

void ObstacleManager::spawnCloudIfDue() {
    if (--nextCloudIn_ > 0) return;

    const int skyHeight = std::max(1, groundRow_ - Constants::DINO_H - 3);
    clouds_.emplace_back(screenCols_ - 1, 2 + rand() % skyHeight);
    scheduleNextCloud();
}

void ObstacleManager::pruneOffScreen() {
    cacti_.erase(
        std::remove_if(cacti_.begin(), cacti_.end(),
            [](const Cactus& c) { return c.isOffScreen(); }),
        cacti_.end());

    clouds_.erase(
        std::remove_if(clouds_.begin(), clouds_.end(),
            [](const Cloud& cl) { return cl.isOffScreen(); }),
        clouds_.end());
}

void ObstacleManager::scheduleNextCactus() {
    nextCactusIn_ = Constants::OBS_MIN_GAP + rand() % Constants::OBS_RAND;
}

void ObstacleManager::scheduleNextCloud() {
    nextCloudIn_ = Constants::CLOUD_MIN + rand() % Constants::CLOUD_RAND;
}
