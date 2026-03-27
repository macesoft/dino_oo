#pragma once

namespace Constants {

    // ── Dino geometry ────────────────────────────────────────────────────────
    inline constexpr int DINO_COL    = 8;
    inline constexpr int DINO_W      = 6;   // Claw sprite is 6 cols wide
    inline constexpr int DINO_H      = 3;

    // ── Screen layout ────────────────────────────────────────────────────────
    inline constexpr int GROUND_OFF  = 3;

    // ── Speed ────────────────────────────────────────────────────────────────
    inline constexpr int INIT_DELAY  = 80;
    inline constexpr int MIN_DELAY   = 20;
    inline constexpr int MAX_DELAY   = 200;
    inline constexpr int SPEED_STEP  = 10;

    // ── Jump physics ─────────────────────────────────────────────────────────
    inline constexpr int JUMP_PEAK   = 6;
    inline constexpr int JUMP_TOTAL  = 16;

    // ── Obstacles ────────────────────────────────────────────────────────────
    inline constexpr int OBS_MIN_GAP = 30;
    inline constexpr int OBS_RAND    = 50;
    inline constexpr int TALL_RATIO  = 3;

    // ── Clouds ───────────────────────────────────────────────────────────────
    inline constexpr int CLOUD_W     = 5;
    inline constexpr int CLOUD_MIN   = 15;
    inline constexpr int CLOUD_RAND  = 25;

} // namespace Constants
