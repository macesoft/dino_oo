#include "core/Game.h"
#include "config/constants.h"
#include <ncurses.h>
#include <algorithm>
#include <cstdlib>
#include <ctime>

Game::Game()
    : obstacles_(0, 0, 0)   // placeholder — overwritten after renderer_.init()
{
    srand(static_cast<unsigned>(time(nullptr)));

    renderer_.init();

    groundRow_ = renderer_.rows() - Constants::GROUND_OFF;

    obstacles_ = ObstacleManager(renderer_.cols(),
                                 renderer_.rows(),
                                 groundRow_);

    dino_.setBase(Constants::DINO_COL, groundRow_ - Constants::DINO_H);
}

Game::~Game() {
    renderer_.shutdown();
}

void Game::run() {
    while (!quit_) {
        handleInput(getch());
        if (quit_) break;

        if (!state_.dead) tick();

        renderer_.drawFrame(dino_, obstacles_, state_, groundRow_);
        napms(state_.delayMs);
    }
}

// ── Private ──────────────────────────────────────────────────────────────────

void Game::handleInput(int ch) {
    switch (ch) {
        case 'x': case 'X': case 27 /* ESC */:
            quit_ = true;
            break;

        case '+': case '=':
            state_.delayMs = std::max(Constants::MIN_DELAY,
                                      state_.delayMs - Constants::SPEED_STEP);
            break;

        case '-': case '_':
            state_.delayMs = std::min(Constants::MAX_DELAY,
                                      state_.delayMs + Constants::SPEED_STEP);
            break;

        case ' ': case KEY_UP:
            if (state_.dead) resetRound();
            else             dino_.jump();
            break;

        default: break;
    }
}

void Game::tick() {
    dino_.update();
    obstacles_.update();

    if (CollisionDetector::check(dino_, obstacles_.cacti())) {
        state_.dead = true;
        dino_.kill();
        return;
    }

    ++state_.frame;
    state_.score = state_.frame / 5;
}

void Game::resetRound() {
    dino_.reset();
    obstacles_.reset();
    state_.score = 0;
    state_.frame = 0;
    state_.dead  = false;
}
