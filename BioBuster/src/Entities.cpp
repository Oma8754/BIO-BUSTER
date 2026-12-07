#include "Entities.h"
#include "Sprites.h"
#include <cmath>
#include <cstdlib>

namespace bb {

namespace {

float randRange(float lo, float hi) {
    float r = static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX);
    return lo + (hi - lo) * r;
}

// Generic swept/stepped tile collision for entities
void moveAndCollide(float& x, float& y, float& vx, float& vy, float w, float h,
                    bool& grounded, const Level& level, bool useOneWay) {
    // Horizontal move
    x += vx * FIXED_DT;
    Rect rx{x, y, w, h};
    if (level.overlapsSolid(rx)) {
        if (vx > 0.0f) {
            int tx = static_cast<int>(std::floor((rx.right() - 0.01f) / TILE_SIZE));
            x = static_cast<float>(tx * TILE_SIZE) - w;
        } else if (vx < 0.0f) {
            int tx = static_cast<int>(std::floor(rx.left() / TILE_SIZE));
            x = static_cast<float>((tx + 1) * TILE_SIZE);
        }
        vx = 0.0f;
    }

    // Vertical move
    float prevBottom = y + h;
    y += vy * FIXED_DT;
    grounded = false;
    Rect ry{x, y, w, h};

    if (level.overlapsSolid(ry)) {
        if (vy > 0.0f) {
            int ty = static_cast<int>(std::floor((ry.bottom() - 0.01f) / TILE_SIZE));
            y = static_cast<float>(ty * TILE_SIZE) - h;
            vy = 0.0f;
            grounded = true;
        } else if (vy < 0.0f) {
            int ty = static_cast<int>(std::floor(ry.top() / TILE_SIZE));
            y = static_cast<float>((ty + 1) * TILE_SIZE);
            vy = 0.0f;
        }
    }

    // One-way grate platforms (only collide when falling onto top surface)
    if (useOneWay && vy >= 0.0f) {
        int x0 = static_cast<int>(std::floor(x / TILE_SIZE));
        int x1 = static_cast<int>(std::floor((x + w - 0.01f) / TILE_SIZE));
        int ty = static_cast<int>(std::floor((y + h - 0.01f) / TILE_SIZE));
        float platTop = static_cast<float>(ty * TILE_SIZE);
        if (prevBottom <= platTop + 4.0f && (y + h) >= platTop) {
            for (int tx = x0; tx <= x1; ++tx) {
                if (level.isOneWay(tx, ty)) {
                    y = platTop - h;
                    vy = 0.0f;
                    grounded = true;
                    break;
                }
            }
        }
    }
}

} // namespace

void spawnExplosion(std::vector<Particle>& particles, float cx, float cy, int count, Color c1, Color c2) {
    for (int i = 0; i < count; ++i) {
        Particle p;
        p.x = cx + randRange(-4.0f, 4.0f);
        p.y = cy + randRange(-4.0f, 4.0f);
        float ang = randRange(0.0f, 6.28318f);
        float spd = randRange(35.0f, 165.0f);
        p.vx = std::cos(ang) * spd;
        p.vy = std::sin(ang) * spd - 35.0f;
        p.size = (i % 3 == 0) ? 3 : 2;
        p.color = (i % 2 == 0) ? c1 : c2;
        p.maxLife = randRange(0.22f, 0.55f);
        p.life = p.maxLife;
        p.gravityScale = 0.45f;
        particles.push_back(p);
    }
}

// =============================================================================
// PLAYER (HUMANOID ROBOT)
// =============================================================================

void Player::reset(Vec2 spawnPos, bool fullReset) {
    x = spawnPos.x;
    y = spawnPos.y;
    vx = 0.0f;
    vy = 0.0f;
    facingRight = true;
    grounded = false;
    wasGrounded = false;
    crouching = false;
    hp = maxHp;
    if (fullReset) score = 0;
    coyoteTimer = 0.0f;
    jumpBufferTimer = 0.0f;
    shootAnimTimer = 0.0f;
    shootCooldown = 0.0f;
    chargeTimer = 0.0f;
    invulnTimer = 0.0f;
    runAnimTimer = 0.0f;
    runFrame = 0;
}

void Player::update(float dt, const InputState& input, const Level& level,
                    std::vector<Projectile>& projectiles, std::vector<Particle>& particles, Audio& audio) {
    if (invulnTimer > 0.0f) invulnTimer = std::max(0.0f, invulnTimer - dt);
    if (shootAnimTimer > 0.0f) shootAnimTimer = std::max(0.0f, shootAnimTimer - dt);
    if (shootCooldown > 0.0f) shootCooldown = std::max(0.0f, shootCooldown - dt);

    // Determine crouch state (can stay crouched in low 1-tile vents!)
    bool wantsCrouch = input.down && grounded;
    if (wantsCrouch && !crouching) {
        y += (STAND_H - CROUCH_H);
        crouching = true;
    } else if (!wantsCrouch && crouching) {
        // Check headroom before standing back up
        Rect standingRect{x, y - (STAND_H - CROUCH_H), STAND_W, STAND_H};
        if (!level.overlapsSolid(standingRect)) {
            y -= (STAND_H - CROUCH_H);
            crouching = false;
        }
    }

    // Horizontal running / crouch-walking
    float moveDir = 0.0f;
    if (input.left) moveDir -= 1.0f;
    if (input.right) moveDir += 1.0f;

    if (moveDir != 0.0f) {
        facingRight = (moveDir > 0.0f);
    }

    float maxSpeed = crouching ? 78.0f : 138.0f;
    float accel = grounded ? 1200.0f : 780.0f;
    float targetVx = moveDir * maxSpeed;

    if (vx < targetVx) {
        vx = std::min(targetVx, vx + accel * dt);
    } else if (vx > targetVx) {
        vx = std::max(targetVx, vx - accel * dt);
    }

    // Coyote time & jump buffering for responsive Mega Man platforming
    if (grounded) {
        coyoteTimer = 0.09f;
    } else {
        coyoteTimer = std::max(0.0f, coyoteTimer - dt);
    }

    if (input.jumpPressed) {
        jumpBufferTimer = 0.10f;
    } else {
        jumpBufferTimer = std::max(0.0f, jumpBufferTimer - dt);
    }

    if (jumpBufferTimer > 0.0f && coyoteTimer > 0.0f) {
        // Stand up before jumping if headroom allows
        bool canJump = true;
        if (crouching) {
            Rect standingRect{x, y - (STAND_H - CROUCH_H), STAND_W, STAND_H};
            if (!level.overlapsSolid(standingRect)) {
                y -= (STAND_H - CROUCH_H);
                crouching = false;
            } else {
                canJump = false; // Under low ceiling vent
            }
        }
        if (canJump) {
            vy = -340.0f;
            grounded = false;
            coyoteTimer = 0.0f;
            jumpBufferTimer = 0.0f;
            audio.play(SoundId::Jump);
            for (int i = 0; i < 4; ++i) {
                Particle p;
                p.x = x + STAND_W * 0.5f + randRange(-4.0f, 4.0f);
                p.y = y + STAND_H - 1.0f;
                p.vx = randRange(-35.0f, 35.0f);
                p.vy = randRange(-25.0f, -5.0f);
                p.size = 2;
                p.color = Palette::RobotCyan;
                p.maxLife = 0.2f;
                p.life = 0.2f;
                p.gravityScale = 0.1f;
                particles.push_back(p);
            }
        }
    }

    // Variable jump height when releasing jump early
    if (!input.jump && vy < -120.0f) {
        vy *= 0.85f;
    }

    // Gravity
    vy = std::min(MAX_FALL_SPEED, vy + GRAVITY * dt);

    // Move and collide
    wasGrounded = grounded;
    float curH = crouching ? CROUCH_H : STAND_H;
    moveAndCollide(x, y, vx, vy, STAND_W, curH, grounded, level, !input.down);

    if (!wasGrounded && grounded) {
        audio.play(SoundId::Land);
    }

    // Run animation
    if (grounded && std::fabs(vx) > 15.0f) {
        runAnimTimer += dt * (crouching ? 7.0f : 11.0f);
        if (runAnimTimer >= 1.0f) {
            runAnimTimer -= 1.0f;
            runFrame = (runFrame + 1) % 3;
        }
    } else {
        runFrame = 0;
        runAnimTimer = 0.0f;
    }

    // Shooting & Charge Buster (works standing, running, jumping, AND crouching!)
    if (input.shoot) {
        chargeTimer += dt;
    }

    auto fireBolt = [&](bool charged) {
        Projectile p;
        p.fromPlayer = true;
        p.isCharged = charged;
        p.damage = charged ? 4 : 1;
        p.w = charged ? 15.0f : 9.0f;
        p.h = charged ? 10.0f : 6.0f;
        float speed = charged ? 370.0f : 320.0f;
        p.vx = facingRight ? speed : -speed;
        p.vy = 0.0f;

        float muzzleOffsetX = facingRight ? (STAND_W + 4.0f) : -(p.w + 4.0f);
        // Crouch shoot fires lower!
        float muzzleOffsetY = crouching ? 3.0f : 8.0f;
        if (charged) muzzleOffsetY -= 2.0f;

        p.x = x + muzzleOffsetX;
        p.y = y + muzzleOffsetY;
        projectiles.push_back(p);

        shootAnimTimer = 0.20f;
        shootCooldown = 0.14f;
        audio.play(charged ? SoundId::ChargeShoot : SoundId::Shoot);

        // Muzzle flash sparks
        for (int i = 0; i < (charged ? 7 : 3); ++i) {
            Particle sp;
            sp.x = p.x + (facingRight ? 0.0f : p.w);
            sp.y = p.y + p.h * 0.5f;
            sp.vx = (facingRight ? 1.0f : -1.0f) * randRange(40.0f, 110.0f);
            sp.vy = randRange(-40.0f, 40.0f);
            sp.size = charged ? 3 : 2;
            sp.color = (i % 2 == 0) ? Palette::White : Palette::RobotCyan;
            sp.maxLife = 0.15f;
            sp.life = 0.15f;
            sp.gravityScale = 0.0f;
            particles.push_back(sp);
        }
    };

    if (input.shootPressed && shootCooldown <= 0.0f) {
        fireBolt(false);
    } else if (input.shootReleased) {
        if (chargeTimer >= 0.70f) {
            fireBolt(true);
        }
        chargeTimer = 0.0f;
    } else if (!input.shoot) {
        chargeTimer = 0.0f;
    }
}

void Player::takeDamage(int dmg, float knockDirX, Audio& audio, std::vector<Particle>& particles, float& screenShake) {
    if (invulnTimer > 0.0f || hp <= 0) return;
    hp = std::max(0, hp - dmg);
    invulnTimer = 1.15f;
    vx = knockDirX * 145.0f;
    vy = -190.0f;
    grounded = false;
    screenShake = 0.22f;
    audio.play(SoundId::PlayerHurt);
    spawnExplosion(particles, x + STAND_W * 0.5f, y + (crouching ? CROUCH_H : STAND_H) * 0.5f,
                   10, Palette::RobotCyan, Palette::PlasmaRed);
}

void Player::render(Renderer& ren, float camX, float camY, float timeSec) const {
    // Blink during invulnerability frames
    if (invulnTimer > 0.0f && (static_cast<int>(invulnTimer * 20.0f) % 2 == 0)) {
        return;
    }

    const SpriteBank& sb = getSprites();
    bool shooting = (shootAnimTimer > 0.0f);
    const Sprite* spr = &sb.playerIdle;

    if (crouching) {
        spr = shooting ? &sb.playerCrouchShoot : &sb.playerCrouch;
    } else if (!grounded) {
        spr = shooting ? &sb.playerShootJump : &sb.playerJump;
    } else if (std::fabs(vx) > 15.0f) {
        spr = shooting ? &sb.playerShootRun[runFrame] : &sb.playerRun[runFrame];
    } else {
        spr = shooting ? &sb.playerShootIdle : &sb.playerIdle;
    }

    // Align sprite bottom-center to hitbox bottom-center
    int drawX = static_cast<int>(std::round(x - camX)) - 5;
    int drawY = static_cast<int>(std::round(y + (crouching ? CROUCH_H : STAND_H) - camY)) - spr->height;

    Color tint = 0;
    if (chargeTimer >= 0.70f && (static_cast<int>(timeSec * 18.0f) % 2 == 0)) {
        tint = rgba(120, 250, 255, 110);
    } else if (chargeTimer >= 0.25f && (static_cast<int>(timeSec * 12.0f) % 2 == 0)) {
        tint = rgba(64, 210, 255, 65);
    }

    ren.drawSprite(*spr, drawX, drawY, !facingRight, false, tint);
}

// =============================================================================
// ENEMIES (ROBOTS WITH FLESH)
// =============================================================================

Enemy Enemy::create(const EnemySpawn& sp) {
    Enemy e;
    e.kind = sp.kind;
    e.x = sp.x;
    e.y = sp.y;
    e.facingRight = false;
    e.alive = true;
    switch (sp.kind) {
    case EnemySpawn::Kind::BioWalker:
        e.w = 18.0f; e.h = 22.0f; e.hp = 3; e.maxHp = 3;
        e.vx = -42.0f;
        break;
    case EnemySpawn::Kind::SinewHopper:
        e.w = 18.0f; e.h = 13.0f; e.hp = 2; e.maxHp = 2;
        break;
    case EnemySpawn::Kind::MarrowTurret:
        e.w = 18.0f; e.h = 24.0f; e.hp = 5; e.maxHp = 5;
        break;
    }
    return e;
}

void Enemy::takeDamage(int dmg, Audio& audio, std::vector<Particle>& particles) {
    if (!alive) return;
    hp -= dmg;
    flashTimer = 0.09f;
    if (hp <= 0) {
        alive = false;
        audio.play(SoundId::Explosion);
        spawnExplosion(particles, x + w * 0.5f, y + h * 0.5f, 16, Palette::FleshMid, Palette::HazardYel);
    } else {
        audio.play(SoundId::EnemyHit);
        spawnExplosion(particles, x + w * 0.5f, y + h * 0.5f, 5, Palette::FleshLight, Palette::White);
    }
}

void Enemy::update(float dt, const Player& player, const Level& level,
                   std::vector<Projectile>& projectiles, std::vector<Particle>& /*particles*/, Audio& /*audio*/) {
    if (!alive) return;
    if (flashTimer > 0.0f) flashTimer = std::max(0.0f, flashTimer - dt);

    float distX = (player.x + player.STAND_W * 0.5f) - (x + w * 0.5f);
    float absDistX = std::fabs(distX);

    // Don't simulate far-off enemies
    if (absDistX > 420.0f) return;

    aiTimer += dt;
    animTimer += dt;

    switch (kind) {
    case EnemySpawn::Kind::BioWalker: {
        // Patrols back and forth, periodically pauses and fires chest-high shot (duckable!)
        if (aiTimer < 2.2f) {
            if (std::fabs(vx) < 10.0f) vx = facingRight ? 42.0f : -42.0f;
            // Turn at wall or ledge
            float probeX = facingRight ? (x + w + 2.0f) : (x - 2.0f);
            int tx = static_cast<int>(std::floor(probeX / TILE_SIZE));
            int tyWall = static_cast<int>(std::floor((y + h * 0.5f) / TILE_SIZE));
            int tyFloor = static_cast<int>(std::floor((y + h + 2.0f) / TILE_SIZE));
            if (level.isSolid(tx, tyWall) || (!level.isSolid(tx, tyFloor) && !level.isOneWay(tx, tyFloor))) {
                facingRight = !facingRight;
                vx = facingRight ? 42.0f : -42.0f;
            }
            if (animTimer >= 0.22f) {
                animTimer = 0.0f;
                animFrame = 1 - animFrame;
            }
        } else if (aiTimer < 2.9f) {
            vx = 0.0f;
            facingRight = (distX >= 0.0f);
            if (shootPhase == 0 && aiTimer >= 2.55f) {
                shootPhase = 1;
                Projectile p;
                p.fromPlayer = false;
                p.w = 6.0f; p.h = 6.0f;
                p.damage = 3;
                p.vx = facingRight ? 185.0f : -185.0f;
                p.x = x + (facingRight ? w : -6.0f);
                p.y = y + 4.0f; // High enough to crouch under!
                projectiles.push_back(p);
            }
        } else {
            aiTimer = 0.0f;
            shootPhase = 0;
            vx = facingRight ? 42.0f : -42.0f;
        }
        break;
    }
    case EnemySpawn::Kind::SinewHopper: {
        // Low-profile flesh spider that pounces toward the player
        if (grounded) {
            vx *= 0.75f;
            animFrame = 0;
            if (aiTimer >= 1.15f && absDistX < 220.0f) {
                aiTimer = 0.0f;
                facingRight = (distX >= 0.0f);
                vx = facingRight ? 115.0f : -115.0f;
                vy = -245.0f;
                grounded = false;
            }
        } else {
            animFrame = 1;
        }
        break;
    }
    case EnemySpawn::Kind::MarrowTurret: {
        vx = 0.0f;
        facingRight = (distX >= 0.0f);
        if (aiTimer >= 1.55f && absDistX < 280.0f) {
            aiTimer = 0.0f;
            shootPhase = 1 - shootPhase;
            animFrame = shootPhase;

            Projectile p;
            p.fromPlayer = false;
            p.w = 6.0f; p.h = 6.0f;
            p.damage = 3;
            p.vx = facingRight ? 195.0f : -195.0f;
            p.x = x + (facingRight ? w : -6.0f);
            // Alternates HIGH shot (crouch under!) and LOW shot (jump over!)
            p.y = (shootPhase == 0) ? (y + 3.0f) : (y + h - 8.0f);
            projectiles.push_back(p);
        }
        break;
    }
    }

    vy = std::min(MAX_FALL_SPEED, vy + GRAVITY * dt);
    moveAndCollide(x, y, vx, vy, w, h, grounded, level, true);
}

void Enemy::render(Renderer& ren, float camX, float camY) const {
    if (!alive) return;
    const SpriteBank& sb = getSprites();
    const Sprite* spr = nullptr;
    switch (kind) {
    case EnemySpawn::Kind::BioWalker:    spr = &sb.bioWalker[animFrame]; break;
    case EnemySpawn::Kind::SinewHopper:  spr = &sb.sinewHopper[animFrame]; break;
    case EnemySpawn::Kind::MarrowTurret: spr = &sb.marrowTurret[animFrame]; break;
    }
    int drawX = static_cast<int>(std::round(x - camX)) - (spr->width - static_cast<int>(w)) / 2;
    int drawY = static_cast<int>(std::round(y + h - camY)) - spr->height + 5;
    if (kind == EnemySpawn::Kind::SinewHopper) drawY += 2;
    if (kind == EnemySpawn::Kind::MarrowTurret) drawY += 3;
    ren.drawSprite(*spr, drawX, drawY, !facingRight, flashTimer > 0.0f);
}

// =============================================================================
// BOSS: CARNAGE-UNIT OMEGA
// =============================================================================

void Boss::init(Vec2 spawnPos) {
    x = spawnPos.x;
    y = spawnPos.y;
    vx = 0.0f;
    vy = 0.0f;
    hp = maxHp;
    displayHp = 0;
    facingRight = false;
    grounded = false;
    state = State::Dormant;
    stateTimer = 0.0f;
    flashTimer = 0.0f;
    animTimer = 0.0f;
    patternIndex = 0;
    burstStep = 0;
}

void Boss::takeDamage(int dmg, Audio& audio, std::vector<Particle>& particles) {
    if (!isActiveCombat()) return;
    hp = std::max(0, hp - dmg);
    displayHp = hp;
    flashTimer = 0.08f;
    if (hp <= 0) {
        state = State::Dying;
        stateTimer = 0.0f;
        vx = 0.0f;
        vy = 0.0f;
        audio.play(SoundId::BossRoar);
    } else {
        audio.play(SoundId::EnemyHit);
        spawnExplosion(particles, x + w * 0.5f, y + h * 0.45f, 5, Palette::FleshLight, Palette::White);
    }
}

void Boss::update(float dt, const Player& player, const Level& level,
                  std::vector<Projectile>& projectiles, std::vector<Particle>& particles,
                  Audio& audio, float& screenShake) {
    if (state == State::Dormant || state == State::Dead) return;
    if (flashTimer > 0.0f) flashTimer = std::max(0.0f, flashTimer - dt);
    animTimer += dt;

    float playerCx = player.x + player.STAND_W * 0.5f;
    float bossCx = x + w * 0.5f;

    if (state == State::Intro) {
        stateTimer += dt;
        // Fill health bar smoothly over 1.2s
        displayHp = std::min(maxHp, static_cast<int>((stateTimer / 1.2f) * maxHp));
        vy = std::min(MAX_FALL_SPEED, vy + GRAVITY * dt);
        moveAndCollide(x, y, vx, vy, w, h, grounded, level, false);
        if (stateTimer >= 1.35f) {
            displayHp = maxHp;
            state = State::Idle;
            stateTimer = 0.4f;
        }
        return;
    }

    if (state == State::Dying) {
        stateTimer += dt;
        if (static_cast<int>(stateTimer * 16.0f) != static_cast<int>((stateTimer - dt) * 16.0f)) {
            float ex = x + randRange(4.0f, w - 4.0f);
            float ey = y + randRange(4.0f, h - 4.0f);
            spawnExplosion(particles, ex, ey, 12, Palette::PlasmaOrg, Palette::FleshMid);
            screenShake = 0.15f;
            audio.play(SoundId::Explosion);
        }
        if (stateTimer >= 2.0f) {
            spawnExplosion(particles, x + w * 0.5f, y + h * 0.5f, 40, Palette::White, Palette::PlasmaRed);
            state = State::Dead;
        }
        return;
    }

    bool enraged = isEnraged();
    float speedMult = enraged ? 1.32f : 1.0f;

    switch (state) {
    case State::Idle: {
        facingRight = (playerCx > bossCx);
        vx = 0.0f;
        stateTimer -= dt;
        if (stateTimer <= 0.0f) {
            // Cycle patterns: HighLowShoot -> TelegraphLeap -> (EnragedSpread or HighLowShoot)
            int choice = patternIndex % 3;
            patternIndex++;
            if (choice == 0) {
                state = State::HighLowShoot;
                stateTimer = 0.0f;
                burstStep = 0;
            } else if (choice == 1) {
                state = State::TelegraphLeap;
                stateTimer = enraged ? 0.36f : 0.48f;
            } else {
                if (enraged) {
                    state = State::EnragedSpread;
                    stateTimer = 0.0f;
                    burstStep = 0;
                } else {
                    state = State::HighLowShoot;
                    stateTimer = 0.0f;
                    burstStep = 0;
                }
            }
        }
        break;
    }
    case State::HighLowShoot: {
        facingRight = (playerCx > bossCx);
        vx = 0.0f;
        stateTimer += dt;
        float interval = enraged ? 0.36f : 0.48f;
        int totalShots = enraged ? 4 : 3;
        if (burstStep < totalShots && stateTimer >= burstStep * interval) {
            bool highShot = (burstStep % 2 == 0);
            Projectile p;
            p.fromPlayer = false;
            p.isBoss = true;
            p.w = 10.0f; p.h = 8.0f;
            p.damage = 4;
            p.vx = (facingRight ? 215.0f : -215.0f) * speedMult;
            p.x = x + (facingRight ? w : -10.0f);
            // High shot passes over crouched player; low shot must be jumped!
            p.y = highShot ? (y + h - 25.0f) : (y + h - 10.0f);
            projectiles.push_back(p);
            audio.play(SoundId::ChargeShoot);
            burstStep++;
        }
        if (stateTimer >= totalShots * interval + 0.35f) {
            state = State::Idle;
            stateTimer = enraged ? 0.42f : 0.68f;
        }
        break;
    }
    case State::TelegraphLeap: {
        facingRight = (playerCx > bossCx);
        vx = 0.0f;
        stateTimer -= dt;
        if (stateTimer <= 0.0f && grounded) {
            state = State::Leaping;
            float dx = playerCx - bossCx;
            vx = std::max(-190.0f, std::min(190.0f, dx * 1.15f)) * speedMult;
            vy = -375.0f;
            grounded = false;
            audio.play(SoundId::BossRoar);
        }
        break;
    }
    case State::Leaping: {
        if (grounded) {
            // Heavy shockwave slam on landing!
            vx = 0.0f;
            screenShake = 0.25f;
            audio.play(SoundId::Explosion);
            spawnExplosion(particles, x + w * 0.5f, y + h, 14, Palette::PlasmaOrg, Palette::SteelLight);

            // Spawn left and right ground shockwave sparks
            for (int dir : {-1, 1}) {
                Projectile p;
                p.fromPlayer = false;
                p.isBoss = true;
                p.groundSkim = true;
                p.w = 10.0f; p.h = 8.0f;
                p.damage = 3;
                p.vx = dir * (165.0f * speedMult);
                p.x = x + w * 0.5f - 5.0f;
                p.y = y + h - 9.0f;
                projectiles.push_back(p);
            }
            state = State::Idle;
            stateTimer = enraged ? 0.45f : 0.72f;
        }
        break;
    }
    case State::EnragedSpread: {
        facingRight = (playerCx > bossCx);
        vx = 0.0f;
        stateTimer += dt;
        if (burstStep < 2 && stateTimer >= burstStep * 0.55f) {
            float dir = facingRight ? 1.0f : -1.0f;
            float angles[] = {-0.26f, 0.0f, 0.22f};
            for (float a : angles) {
                Projectile p;
                p.fromPlayer = false;
                p.isBoss = true;
                p.w = 9.0f; p.h = 8.0f;
                p.damage = 3;
                float spd = 215.0f;
                p.vx = dir * std::cos(a) * spd;
                p.vy = std::sin(a) * spd;
                p.x = x + (facingRight ? w : -9.0f);
                p.y = y + 14.0f;
                projectiles.push_back(p);
            }
            audio.play(SoundId::ChargeShoot);
            burstStep++;
        }
        if (stateTimer >= 1.25f) {
            state = State::Idle;
            stateTimer = 0.45f;
        }
        break;
    }
    default:
        break;
    }

    vy = std::min(MAX_FALL_SPEED, vy + GRAVITY * dt);
    moveAndCollide(x, y, vx, vy, w, h, grounded, level, false);

    // Keep boss inside arena walls
    if (x < level.bossArenaLeft() + 4.0f) {
        x = level.bossArenaLeft() + 4.0f;
        vx = 0.0f;
    }
    if (x + w > level.bossArenaRight() - 4.0f) {
        x = level.bossArenaRight() - 4.0f - w;
        vx = 0.0f;
    }
}

void Boss::render(Renderer& ren, float camX, float camY, float timeSec) const {
    if (state == State::Dead) return;
    const SpriteBank& sb = getSprites();
    const Sprite* spr = &sb.bossIdle;
    if (state == State::TelegraphLeap) {
        spr = &sb.bossTelegraph;
    } else if (state == State::HighLowShoot || state == State::EnragedSpread) {
        spr = &sb.bossShoot;
    } else if (state == State::Leaping) {
        spr = &sb.bossJump;
    }

    int drawX = static_cast<int>(std::round(x - camX)) - 2;
    int drawY = static_cast<int>(std::round(y - camY));

    Color tint = 0;
    if (isEnraged() && (static_cast<int>(timeSec * 10.0f) % 2 == 0)) {
        tint = rgba(255, 50, 60, 70);
    }

    ren.drawSprite(*spr, drawX, drawY, !facingRight, flashTimer > 0.0f, tint);
}

} // namespace bb
