#pragma once

// ncurses color pair indices.
// Initialized in Renderer::init(); used exclusively in Renderer.cpp.

namespace Colors {

    inline constexpr int PAIR_HUD      = 1;  // yellow  — score / speed bar
    inline constexpr int PAIR_CLAW     = 2;  // cyan    — Claw sprite
    inline constexpr int PAIR_CACTUS   = 3;  // green   — obstacles
    inline constexpr int PAIR_GROUND   = 4;  // yellow  — terrain line
    inline constexpr int PAIR_CLOUD    = 5;  // white   — clouds
    inline constexpr int PAIR_GAMEOVER = 6;  // white on red — banner
    inline constexpr int PAIR_SUN      = 7;  // yellow bold — sun
    inline constexpr int PAIR_STARS    = 8;  // blue/white  — background stars

} // namespace Colors
