#pragma once

// A single cactus obstacle. Owns its position and type; derives geometry from both.

class Cactus {
public:
    enum class Type { Small, Tall };

    Cactus(int startX, int groundRow, Type type);

    void moveLeft()       noexcept;
    bool isOffScreen()    const noexcept;

    // Sprite position
    int  leftCol()        const noexcept { return x_;                  }
    int  topRow()         const noexcept { return groundRow_ - height(); }
    int  width()          const noexcept;
    int  height()         const noexcept;
    Type type()           const noexcept { return type_;               }

    // Shrunken hitbox for fair collision detection
    int  hitLeft()        const noexcept { return x_ + 1;              }
    int  hitRight()       const noexcept { return x_ + width()  - 2;   }
    int  hitTop()         const noexcept { return groundRow_ - height(); }
    int  hitBottom()      const noexcept { return groundRow_ - 1;       }

private:
    int  x_;
    int  groundRow_;
    Type type_;
};
