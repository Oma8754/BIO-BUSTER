#pragma once
#include "Types.h"
#include "Renderer.h"
#include "Level.h"
#include "Audio.h"
#include <vector>

namespace bb {

struct Projectile {
    float x = 0.0f;
    float y = 0.0f;
    float vx = 0.0f;
    float vy = 0.0f;
    float w = 8.0f;
    float h = 6.0f;
    int damage = 1;
    bool fromPlayer = true;
    bool isCharged = false;
    bool isBoss = false;
    bool groundSkim = false; // Boss shockwave bolts hug the floor
    bool alive = true;
    float life = 2.5f;

    Rect hitbox() const { return {x, y, w, h}; }
};

struct Particle {
    float x = 0.0f;
    float y = 0.0f;
    float vx = 0.0f;
    float vy = 0.0f;
    int size = 2;
    Color color = Palette::White;
    float life = 0.3f;
    float maxLife = 0.3f;
    float gravityScale = 0.5f;
};

struct Pickup {
    PickupSpawn::Kind kind = PickupSpawn::Kind::Health;
    float x = 0.0f;
    float y = 0.0f;
    float vy = 0.0f;
    float bobTimer = 0.0f;
    bool alive = true;
    bool fromDrop = false;
    float life = 12.0f;

    Rect hitbox() const { return {x, y, 12.0f, 11.0f}; }
};

class Player {
public:
    static constexpr float STAND_W = 14.0f;
    static constexpr float STAND_H = 26.0f;
    static constexpr float CROUCH_H = 15.0f;

    float x = 0.0f;
    float y = 0.0f;
    float vx = 0.0f;
    float vy = 0.0f;
    bool facingRight = true;
    bool grounded = false;
    bool crouching = false;

    int hp = 24;
    int maxHp = 24;
    int score = 0;

    float coyoteTimer = 0.0f;
    float jumpBufferTimer = 0.0f;
    float shootAnimTimer = 0.0f;
    float shootCooldown = 0.0f;
    float chargeTimer = 0.0f;
    float invulnTimer = 0.0f;
    float runAnimTimer = 0.0f;
    int runFrame = 0;
    bool wasGrounded = false;

    void reset(Vec2 spawnPos, bool fullReset = true);
    Rect hitbox() const { return {x, y, STAND_W, crouching ? CROUCH_H : STAND_H}; }

    void update(float dt, const InputState& input, const Level& level,
                std::vector<Projectile>& projectiles, std::vector<Particle>& particles, Audio& audio);
    void takeDamage(int dmg, float knockDirX, Audio& audio, std::vector<Particle>& particles, float& screenShake);
    void render(Renderer& ren, float camX, float camY, float timeSec) const;
};

class Enemy {
public:
    EnemySpawn::Kind kind = EnemySpawn::Kind::BioWalker;
    float x = 0.0f;
    float y = 0.0f;
    float vx = 0.0f;
    float vy = 0.0f;
    float w = 18.0f;
    float h = 24.0f;
    int hp = 3;
    int maxHp = 3;
    bool facingRight = false;
    bool grounded = false;
    bool alive = true;

    float aiTimer = 0.0f;
    float animTimer = 0.0f;
    int animFrame = 0;
    float flashTimer = 0.0f;
    int shootPhase = 0;

    static Enemy create(const EnemySpawn& sp);
    Rect hitbox() const { return {x, y, w, h}; }

    void update(float dt, const Player& player, const Level& level,
                std::vector<Projectile>& projectiles, std::vector<Particle>& particles, Audio& audio);
    void takeDamage(int dmg, Audio& audio, std::vector<Particle>& particles);
    void render(Renderer& ren, float camX, float camY) const;
};

class Boss {
public:
    enum class State {
        Dormant,
        Intro,
        Idle,
        TelegraphLeap,
        Leaping,
        HighLowShoot,
        EnragedSpread,
        Dying,
        Dead
    };

    float x = 0.0f;
    float y = 0.0f;
    float vx = 0.0f;
    float vy = 0.0f;
    float w = 40.0f;
    float h = 37.0f;
    int hp = 40;
    int maxHp = 40;
    int displayHp = 0; // Animates up during Intro
    bool facingRight = false;
    bool grounded = false;
    State state = State::Dormant;

    float stateTimer = 0.0f;
    float flashTimer = 0.0f;
    float animTimer = 0.0f;
    int patternIndex = 0;
    int burstStep = 0;

    void init(Vec2 spawnPos);
    Rect hitbox() const { return {x, y, w, h}; }
    bool isEnraged() const { return hp <= maxHp / 2; }
    bool isActiveCombat() const {
        return state != State::Dormant && state != State::Intro &&
               state != State::Dying && state != State::Dead;
    }

    void update(float dt, const Player& player, const Level& level,
                std::vector<Projectile>& projectiles, std::vector<Particle>& particles,
                Audio& audio, float& screenShake);
    void takeDamage(int dmg, Audio& audio, std::vector<Particle>& particles);
    void render(Renderer& ren, float camX, float camY, float timeSec) const;
};

void spawnExplosion(std::vector<Particle>& particles, float cx, float cy, int count, Color c1, Color c2);

} // namespace bb
