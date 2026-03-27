#pragma once

#include "entities/Dino.h"
#include "entities/ObstacleManager.h"
#include "core/GameState.h"

// Owns every ncurses draw call.
// No other class in the project calls mvprintw, mvaddch, attron, or refresh.

class Renderer {
public:
    void init();
    void shutdown();

    void drawFrame(const Dino&            dino,
                   const ObstacleManager& obstacles,
                   const GameState&       state,
                   int                    groundRow) const;

    int  rows() const noexcept { return rows_; }
    int  cols() const noexcept { return cols_; }

private:
    int  rows_          = 0;
    int  cols_          = 0;
    bool colorsEnabled_ = false;

    // ── Layer draw helpers ────────────────────────────────────────────────────
    void drawHud      (const GameState& state)            const;
    void drawSky      (int groundRow, int frame)          const;
    void drawClouds   (const std::vector<Cloud>& clouds)  const;
    void drawGround   (int groundRow, int frame)          const;
    void drawDino     (const Dino& dino)                  const;
    void drawCacti    (const std::vector<Cactus>& cacti)  const;
    void drawGameOver (int score)                         const;

    // ── Color helpers ─────────────────────────────────────────────────────────
    void colorOn (int pair, int attrs = 0) const;
    void colorOff(int pair, int attrs = 0) const;

    static void drawSprite(int row, int col, const char* const* lines, int n);
};
