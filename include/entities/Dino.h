#pragma once

// Player dinosaur: position, jump physics, animation state.
// No ncurses dependency — exposes only geometry and sprite selection.

class Dino {
public:
    Dino() = default;

    void setBase(int col, int baseRow);

    // ── Actions ──────────────────────────────────────────────────────────────
    void jump();
    void update();
    void kill();
    void reset();

    // ── Queries ──────────────────────────────────────────────────────────────
    bool isJumping()   const noexcept { return jumping_;   }
    bool isDead()      const noexcept { return dead_;      }
    int  topRow()      const noexcept { return topRow_;    }
    int  leftCol()     const noexcept { return col_;       }
    int  animFrame()   const noexcept { return animFrame_; }

    // Shrunken hitbox for fair collision detection (sprite is 6 cols wide)
    int  hitLeft()     const noexcept { return col_    + 1;     }
    int  hitRight()    const noexcept { return col_    + 4;     }
    int  hitTop()      const noexcept { return topRow_ + 1;     }  // skip head row
    int  hitBottom()   const noexcept { return topRow_ + 2;     }

private:
    int  col_        = 0;
    int  baseRow_    = 0;
    int  topRow_     = 0;
    bool jumping_    = false;
    int  jumpFrame_  = 0;
    bool dead_       = false;
    int  animFrame_  = 0;
    int  frameTick_  = 0;

    static int jumpOffset(int frame) noexcept;
};
