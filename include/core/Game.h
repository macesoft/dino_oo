#pragma once

#include "rendering/Renderer.h"
#include "entities/Dino.h"
#include "entities/ObstacleManager.h"
#include "core/CollisionDetector.h"
#include "core/GameState.h"

// Owns the game loop and all subsystems.
// Responsibilities: ncurses lifecycle, input handling, per-tick coordination,
// and state transitions (alive → dead → reset).

class Game {
public:
    Game();
    ~Game();

    void run();

private:
    Renderer        renderer_;
    Dino            dino_;
    ObstacleManager obstacles_;
    GameState       state_;

    int  groundRow_ = 0;
    bool quit_      = false;

    void handleInput(int ch);
    void tick();
    void resetRound();
};
