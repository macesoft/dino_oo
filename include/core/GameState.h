#pragma once

#include "config/constants.h"

// Plain data aggregate shared between Game (writer) and Renderer (reader).
struct GameState {
    int  score   = 0;
    int  frame   = 0;
    int  delayMs = Constants::INIT_DELAY;
    bool dead    = false;
};
