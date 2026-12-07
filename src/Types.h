#pragma once
#include <cstdint>
#include <algorithm>
#include <cmath>

namespace bb {

// Internal retro pixel-art resolution (16:9 widescreen, crisp integer scaling)
constexpr int SCREEN_W = 480;
constexpr int SCREEN_H = 270;
constexpr int TILE_SIZE = 16;

// Physics constants (units in pixels and seconds)
constexpr float FIXED_DT = 1.0f / 60.0f;
constexpr float GRAVITY = 980.0f;
constexpr float MAX_FALL_SPEED = 420.0f;

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;

    Vec2 operator+(const Vec2& o) const { return {x + o.x, y + o.y}; }
    Vec2 operator-(const Vec2& o) const { return {x - o.x, y - o.y}; }
    Vec2 operator*(float s) const { return {x * s, y * s}; }
};

struct Rect {
    float x = 0.0f;
    float y = 0.0f;
    float w = 0.0f;
    float h = 0.0f;

    float left() const { return x; }
    float right() const { return x + w; }
    float top() const { return y; }
    float bottom() const { return y + h; }

    bool overlaps(const Rect& o) const {
        return x < o.x + o.w && x + w > o.x &&
               y < o.y + o.h && y + h > o.y;
    }
};

// 32-bit 0xAARRGGBB color
using Color = uint32_t;

constexpr Color rgba(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255) {
    return (uint32_t(a) << 24) | (uint32_t(r) << 16) | (uint32_t(g) << 8) | uint32_t(b);
}

namespace Palette {
    constexpr Color Transparent = 0x00000000;
    constexpr Color Black       = rgba(10, 12, 18);
    constexpr Color White       = rgba(245, 248, 255);
    constexpr Color DarkBg      = rgba(14, 18, 28);
    constexpr Color SteelDark   = rgba(40, 48, 64);
    constexpr Color SteelMid    = rgba(84, 98, 122);
    constexpr Color SteelLight  = rgba(154, 172, 198);
    constexpr Color RobotBlue   = rgba(36, 118, 224);
    constexpr Color RobotDark   = rgba(20, 64, 142);
    constexpr Color RobotCyan   = rgba(64, 232, 255);
    constexpr Color FleshDark   = rgba(108, 22, 34);
    constexpr Color FleshMid    = rgba(176, 44, 58);
    constexpr Color FleshLight  = rgba(226, 108, 114);
    constexpr Color FleshBone   = rgba(228, 212, 188);
    constexpr Color HazardYel   = rgba(245, 198, 48);
    constexpr Color AcidGreen   = rgba(78, 224, 118);
    constexpr Color PlasmaRed   = rgba(255, 68, 84);
    constexpr Color PlasmaOrg   = rgba(255, 148, 48);
}

enum class GameState {
    Title,
    Playing,
    BossIntro,
    BossFight,
    StageClear,
    GameOver
};

struct InputState {
    bool left = false;
    bool right = false;
    bool up = false;
    bool down = false;      // Crouch
    bool jump = false;      // Held
    bool jumpPressed = false;
    bool shoot = false;     // Held
    bool shootPressed = false;
    bool shootReleased = false;
    bool confirmPressed = false;
    bool pausePressed = false;
    bool restartPressed = false;
};

} // namespace bb
