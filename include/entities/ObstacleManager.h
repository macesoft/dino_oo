#pragma once

#include "entities/Cactus.h"
#include "entities/Cloud.h"
#include <vector>

// Owns all in-flight obstacles and clouds.
// Handles spawn scheduling, movement, and off-screen pruning.
// All randomness is encapsulated here.

class ObstacleManager {
public:
    ObstacleManager(int screenCols, int screenRows, int groundRow);

    void update();
    void reset();

    const std::vector<Cactus>& cacti()  const noexcept { return cacti_;  }
    const std::vector<Cloud>&  clouds() const noexcept { return clouds_; }

private:
    int screenCols_;
    int screenRows_;
    int groundRow_;

    std::vector<Cactus> cacti_;
    std::vector<Cloud>  clouds_;

    int nextCactusIn_ = 0;
    int nextCloudIn_  = 0;

    void spawnCactusIfDue();
    void spawnCloudIfDue();
    void pruneOffScreen();
    void scheduleNextCactus();
    void scheduleNextCloud();
};
