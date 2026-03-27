#pragma once

// All ASCII art used by the game.
// Only Renderer reads these; no game-logic class depends on this header.
//
// Sprite widths (displayable chars):
//   Claw       : 6 cols × 3 rows
//   Cactus small: 4 cols × 3 rows
//   Cactus tall : 5 cols × 4 rows
//   Cloud       : 5 cols × 1 row

namespace Sprites {

    // ── Claw  (Claude Code mascot)  6 cols × 3 rows ──────────────────────────
    //
    //  /~~\       head with raised claws
    // <o..o>      face — eyes made of 'o' suggest lenses/visor
    // /    \      legs spread  (run frame 0)
    //   /\        legs together (run frame 1 / jump / dead pose)

    inline constexpr const char* RUN[2][3] = {
        { " /~~\\ ", "<o..o>", "/    \\" },   // frame 0 — stride open
        { " /~~\\ ", "<o..o>", "  /\\  " },   // frame 1 — stride closed
    };
    inline constexpr const char* JUMP[3] = { " /~~\\ ", "<o..o>", "  /\\  " };
    inline constexpr const char* DEAD[3] = { " /~~\\ ", "<x..x>", "/    \\" };

    // ── Small cactus   4 cols × 3 rows ───────────────────────────────────────
    //
    //  /\      rounded tip
    // _||_     wide trunk
    //  ||      base
    inline constexpr const char* CACT_SMALL[3] = { " /\\ ", "_||_", " || " };

    // ── Tall cactus    5 cols × 4 rows ───────────────────────────────────────
    //
    //   |       tip
    // ,-|-,     lateral arms with thorns
    // | | |     trunk with arm bases
    //   |       base
    inline constexpr const char* CACT_TALL[4] = {
        "  |  ",
        ",-|-,",
        "| | |",
        "  |  ",
    };

    // ── Cloud   5 cols × 1 row ────────────────────────────────────────────────
    inline constexpr const char* CLOUD = "(~-~)";

    // ── Sun    3 cols × 1 row ─────────────────────────────────────────────────
    inline constexpr const char* SUN = "(o)";

} // namespace Sprites
