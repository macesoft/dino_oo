#include "rendering/Renderer.h"
#include "config/sprites.h"
#include "config/constants.h"
#include "config/colors.h"
#include <ncurses.h>
#include <algorithm>
#include <string>

// ── Star field: fixed (row, col) positions scattered across a wide canvas ────
static const int STARS[][2] = {
    {2, 10}, {1, 24}, {3, 38}, {2, 52}, {4, 17},
    {1, 31}, {3, 45}, {2, 66}, {1, 79}, {3, 20},
    {2, 57}, {4, 71}, {1, 84}, {3, 33}, {2, 92},
};
static const int STAR_COUNT = static_cast<int>(sizeof(STARS) / sizeof(STARS[0]));

// ── Lifecycle ─────────────────────────────────────────────────────────────────

void Renderer::init() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(0);
    getmaxyx(stdscr, rows_, cols_);

    colorsEnabled_ = has_colors();
    if (colorsEnabled_) {
        start_color();
        init_pair(Colors::PAIR_HUD,      COLOR_YELLOW, COLOR_BLACK);
        init_pair(Colors::PAIR_CLAW,     COLOR_CYAN,   COLOR_BLACK);
        init_pair(Colors::PAIR_CACTUS,   COLOR_GREEN,  COLOR_BLACK);
        init_pair(Colors::PAIR_GROUND,   COLOR_YELLOW, COLOR_BLACK);
        init_pair(Colors::PAIR_CLOUD,    COLOR_WHITE,  COLOR_BLACK);
        init_pair(Colors::PAIR_GAMEOVER, COLOR_WHITE,  COLOR_RED);
        init_pair(Colors::PAIR_SUN,      COLOR_YELLOW, COLOR_BLACK);
        init_pair(Colors::PAIR_STARS,    COLOR_BLUE,   COLOR_BLACK);
    }
}

void Renderer::shutdown() {
    endwin();
}

// ── Main draw entry point ─────────────────────────────────────────────────────

void Renderer::drawFrame(const Dino&            dino,
                          const ObstacleManager& obstacles,
                          const GameState&       state,
                          int                    groundRow) const {
    clear();
    drawSky(groundRow, state.frame);
    drawHud(state);
    drawClouds(obstacles.clouds());
    drawGround(groundRow, state.frame);
    drawDino(dino);
    drawCacti(obstacles.cacti());
    if (state.dead) drawGameOver(state.score);
    refresh();
}

// ── Private layer helpers ─────────────────────────────────────────────────────

void Renderer::drawHud(const GameState& state) const {
    const std::string left  = "  CLAW  |  Score: " + std::to_string(state.score);
    const std::string right = std::to_string(state.delayMs) + "ms  [+/-]  X/ESC=salir  ";
    colorOn(Colors::PAIR_HUD, A_BOLD);
    mvprintw(0, 0, "%s", left.c_str());
    colorOff(Colors::PAIR_HUD, A_BOLD);
    colorOn(Colors::PAIR_HUD, 0);
    mvprintw(0, std::max(0, cols_ - static_cast<int>(right.size())), "%s", right.c_str());
    colorOff(Colors::PAIR_HUD, 0);
}

void Renderer::drawSky(int groundRow, int frame) const {
    // Sun in the upper-right corner
    colorOn(Colors::PAIR_SUN, A_BOLD);
    if (cols_ > 6)
        mvprintw(1, cols_ - 5, "%s", Sprites::SUN);
    colorOff(Colors::PAIR_SUN, A_BOLD);

    // Twinkling stars — alternate between '.' and '*' based on frame
    colorOn(Colors::PAIR_STARS, A_BOLD);
    for (int i = 0; i < STAR_COUNT; ++i) {
        const int row = STARS[i][0];
        const int col = STARS[i][1] % std::max(1, cols_);
        if (row < groundRow - 1) {
            const char glyph = ((frame / 12 + i) % 4 == 0) ? '*' : '.';
            mvaddch(row, col, glyph);
        }
    }
    colorOff(Colors::PAIR_STARS, A_BOLD);
}

void Renderer::drawGround(int groundRow, int frame) const {
    // Terrain line — slowly scrolling texture of dashes and underscores
    colorOn(Colors::PAIR_GROUND, A_BOLD);
    for (int x = 0; x < cols_; ++x) {
        const int phase = (x + frame / 3) % 10;
        const char c    = (phase < 1) ? '_' : '-';
        mvaddch(groundRow, x, c);
    }
    colorOff(Colors::PAIR_GROUND, A_BOLD);

    // Scattered ground pebbles on the row below
    colorOn(Colors::PAIR_GROUND, 0);
    for (int x = (frame % 8); x < cols_; x += 14)
        mvaddch(groundRow + 1, x, '\'');
    for (int x = (frame % 5) + 5; x < cols_; x += 20)
        mvaddch(groundRow + 1, x, ',');
    colorOff(Colors::PAIR_GROUND, 0);
}

void Renderer::drawDino(const Dino& dino) const {
    if (dino.isDead()) {
        colorOn(Colors::PAIR_CLAW, 0);
        drawSprite(dino.topRow(), dino.leftCol(), Sprites::DEAD, Constants::DINO_H);
        colorOff(Colors::PAIR_CLAW, 0);
    } else if (dino.isJumping()) {
        colorOn(Colors::PAIR_CLAW, A_BOLD);
        drawSprite(dino.topRow(), dino.leftCol(), Sprites::JUMP, Constants::DINO_H);
        colorOff(Colors::PAIR_CLAW, A_BOLD);
    } else {
        colorOn(Colors::PAIR_CLAW, A_BOLD);
        drawSprite(dino.topRow(), dino.leftCol(),
                   Sprites::RUN[dino.animFrame()], Constants::DINO_H);
        colorOff(Colors::PAIR_CLAW, A_BOLD);
    }
}

void Renderer::drawCacti(const std::vector<Cactus>& cacti) const {
    colorOn(Colors::PAIR_CACTUS, A_BOLD);
    for (const auto& c : cacti) {
        if (c.type() == Cactus::Type::Tall)
            drawSprite(c.topRow(), c.leftCol(), Sprites::CACT_TALL,  4);
        else
            drawSprite(c.topRow(), c.leftCol(), Sprites::CACT_SMALL, 3);
    }
    colorOff(Colors::PAIR_CACTUS, A_BOLD);
}

void Renderer::drawClouds(const std::vector<Cloud>& clouds) const {
    colorOn(Colors::PAIR_CLOUD, 0);
    for (const auto& cl : clouds)
        mvprintw(cl.y(), cl.x(), "%s", Sprites::CLOUD);
    colorOff(Colors::PAIR_CLOUD, 0);
}

void Renderer::drawGameOver(int score) const {
    const std::string msg =
        "  GAME OVER  |  Score: " + std::to_string(score) +
        "  |  ESPACIO = reiniciar    X/ESC = salir  ";
    const int col = std::max(0, (cols_ - static_cast<int>(msg.size())) / 2);
    colorOn(Colors::PAIR_GAMEOVER, A_BOLD);
    mvprintw(rows_ / 2, col, "%s", msg.c_str());
    colorOff(Colors::PAIR_GAMEOVER, A_BOLD);
}

// ── Color helpers ─────────────────────────────────────────────────────────────

void Renderer::colorOn(int pair, int attrs) const {
    if (colorsEnabled_) attron(COLOR_PAIR(pair) | attrs);
    else if (attrs)     attron(attrs);
}

void Renderer::colorOff(int pair, int attrs) const {
    if (colorsEnabled_) attroff(COLOR_PAIR(pair) | attrs);
    else if (attrs)     attroff(attrs);
}

// ── Static utilities ──────────────────────────────────────────────────────────

void Renderer::drawSprite(int row, int col,
                           const char* const* lines, int n) {
    for (int i = 0; i < n; ++i)
        mvprintw(row + i, col, "%s", lines[i]);
}
