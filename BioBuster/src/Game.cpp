#include "Game.h"
#include "Sprites.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace bb {

void Game::init() {
    m_audio.init();
    getSprites(); // Pre-build sprite bank
    m_level.loadStageOne();
    m_state = GameState::Title;
}

void Game::startNewGame() {
    m_level.loadStageOne();
    m_lives = 3;
    m_checkpointReached = false;
    m_paused = false;
    m_stageTime = 0.0f;
    m_screenShake = 0.0f;

    m_player.reset(m_level.playerSpawn(), true);
    m_boss.init(m_level.bossSpawn());

    m_enemies.clear();
    for (const auto& sp : m_level.enemySpawns()) {
        m_enemies.push_back(Enemy::create(sp));
    }

    m_pickups.clear();
    for (const auto& ps : m_level.pickupSpawns()) {
        Pickup pk;
        pk.kind = ps.kind;
        pk.x = ps.x;
        pk.y = ps.y;
        m_pickups.push_back(pk);
    }

    m_projectiles.clear();
    m_particles.clear();
    m_camX = 0.0f;
    m_camY = 0.0f;
    m_state = GameState::Playing;
}

void Game::respawnAtCheckpoint() {
    Vec2 spawn = m_checkpointReached ? m_level.checkpointPos() : m_level.playerSpawn();
    m_player.reset(spawn, false);
    m_projectiles.clear();
    m_particles.clear();
    m_level.openBossGate(true);
    m_boss.init(m_level.bossSpawn());
    m_state = GameState::Playing;
}

void Game::update(float dt, const InputState& input) {
    m_timeSec += dt;
    if (m_screenShake > 0.0f) {
        m_screenShake = std::max(0.0f, m_screenShake - dt);
    }

    if (m_state == GameState::Title) {
        if (input.confirmPressed || input.jumpPressed) {
            m_audio.play(SoundId::Pickup);
            startNewGame();
        }
        return;
    }

    if (m_state == GameState::GameOver || m_state == GameState::StageClear) {
        updateParticles(dt);
        if (input.confirmPressed || input.restartPressed) {
            m_audio.play(SoundId::Pickup);
            startNewGame();
        }
        return;
    }

    if (input.restartPressed) {
        startNewGame();
        return;
    }

    if (input.pausePressed) {
        m_paused = !m_paused;
        return;
    }
    if (m_paused) return;

    m_stageTime += dt;
    updatePlaying(dt, input);
}

void Game::updatePlaying(float dt, const InputState& input) {
    if (m_state == GameState::BossIntro) {
        m_stateTimer += dt;
        // Lock camera smoothly onto the boss arena
        float targetCamX = m_level.pixelWidth() - SCREEN_W;
        m_camX += (targetCamX - m_camX) * std::min(1.0f, dt * 6.0f);
        m_boss.update(dt, m_player, m_level, m_projectiles, m_particles, m_audio, m_screenShake);
        updateParticles(dt);
        if (m_boss.isActiveCombat()) {
            m_state = GameState::BossFight;
        }
        return;
    }

    // Update Player
    m_player.update(dt, input, m_level, m_projectiles, m_particles, m_audio);

    // Checkpoint trigger
    if (!m_checkpointReached && m_player.x >= m_level.checkpointPos().x) {
        m_checkpointReached = true;
        m_audio.play(SoundId::Pickup);
    }

    // Spike / Pit hazard check
    Rect pBox = m_player.hitbox();
    if (m_level.overlapsHazard(pBox) || m_player.y > m_level.pixelHeight() + 16.0f) {
        m_player.takeDamage(8, m_player.facingRight ? -1.0f : 1.0f, m_audio, m_particles, m_screenShake);
        if (m_player.y > m_level.pixelHeight() + 16.0f) {
            m_player.hp = 0;
        }
    }

    // Boss Gate Trigger
    if (m_state == GameState::Playing && m_player.x >= m_level.bossTriggerX()) {
        m_level.openBossGate(false);
        m_boss.state = Boss::State::Intro;
        m_boss.stateTimer = 0.0f;
        m_projectiles.clear();
        m_stateTimer = 0.0f;
        m_state = GameState::BossIntro;
        m_audio.play(SoundId::BossRoar);
        return;
    }

    // Update Enemies
    for (auto& e : m_enemies) {
        if (!e.alive) continue;
        e.update(dt, m_player, m_level, m_projectiles, m_particles, m_audio);
        if (e.hitbox().overlaps(pBox)) {
            float dir = (pBox.x < e.x) ? -1.0f : 1.0f;
            m_player.takeDamage(4, dir, m_audio, m_particles, m_screenShake);
        }
    }

    // Update Boss during BossFight
    if (m_state == GameState::BossFight) {
        m_boss.update(dt, m_player, m_level, m_projectiles, m_particles, m_audio, m_screenShake);
        if (m_boss.isActiveCombat() && m_boss.hitbox().overlaps(pBox)) {
            float dir = (pBox.x < m_boss.x) ? -1.0f : 1.0f;
            m_player.takeDamage(5, dir, m_audio, m_particles, m_screenShake);
        }
        if (m_boss.state == Boss::State::Dead) {
            m_player.score += 5000;
            m_audio.play(SoundId::StageClear);
            m_state = GameState::StageClear;
            return;
        }
    }

    updateProjectiles(dt);
    updatePickups(dt);
    updateParticles(dt);

    // Check player death
    if (m_player.hp <= 0) {
        spawnExplosion(m_particles, m_player.x + 7.0f, m_player.y + 12.0f, 24, Palette::RobotCyan, Palette::White);
        m_audio.play(SoundId::Explosion);
        m_lives--;
        if (m_lives <= 0) {
            m_state = GameState::GameOver;
        } else {
            respawnAtCheckpoint();
        }
        return;
    }

    // Camera follow
    float targetCamX = m_player.x + Player::STAND_W * 0.5f - SCREEN_W * 0.42f;
    if (m_state == GameState::BossFight) {
        targetCamX = m_level.pixelWidth() - SCREEN_W;
    } else {
        targetCamX = std::max(0.0f, std::min(m_level.pixelWidth() - SCREEN_W, targetCamX));
    }
    m_camX += (targetCamX - m_camX) * std::min(1.0f, dt * 10.0f);
    m_camY = 0.0f;
}

void Game::updateProjectiles(float dt) {
    Rect pBox = m_player.hitbox();

    for (auto& pr : m_projectiles) {
        if (!pr.alive) continue;
        pr.x += pr.vx * dt;
        pr.y += pr.vy * dt;
        pr.life -= dt;
        if (pr.life <= 0.0f) {
            pr.alive = false;
            continue;
        }

        // Despawn if far off-screen
        if (pr.x < m_camX - 40.0f || pr.x > m_camX + SCREEN_W + 40.0f) {
            pr.alive = false;
            continue;
        }

        // Wall collision
        if (m_level.overlapsSolid(pr.hitbox())) {
            pr.alive = false;
            spawnExplosion(m_particles, pr.x + pr.w * 0.5f, pr.y + pr.h * 0.5f, 4,
                           pr.fromPlayer ? Palette::RobotCyan : Palette::PlasmaOrg, Palette::White);
            continue;
        }

        if (pr.fromPlayer) {
            // Check Enemies
            for (auto& e : m_enemies) {
                if (!e.alive) continue;
                if (pr.hitbox().overlaps(e.hitbox())) {
                    bool wasAlive = e.alive;
                    e.takeDamage(pr.damage, m_audio, m_particles);
                    if (wasAlive && !e.alive) {
                        m_player.score += 200;
                        // 35% chance to drop Health or Energy
                        if ((std::rand() % 100) < 35) {
                            Pickup drop;
                            drop.kind = ((std::rand() % 2) == 0) ? PickupSpawn::Kind::Health : PickupSpawn::Kind::Energy;
                            drop.x = e.x + 3.0f;
                            drop.y = e.y;
                            drop.vy = -120.0f;
                            drop.fromDrop = true;
                            m_pickups.push_back(drop);
                        }
                    }
                    if (!pr.isCharged || e.alive) {
                        pr.alive = false;
                        break;
                    }
                }
            }

            // Check Boss
            if (pr.alive && m_state == GameState::BossFight && m_boss.isActiveCombat()) {
                if (pr.hitbox().overlaps(m_boss.hitbox())) {
                    m_boss.takeDamage(pr.damage, m_audio, m_particles);
                    m_player.score += 50;
                    pr.alive = false;
                }
            }
        } else {
            // Enemy / Boss projectile vs Player
            if (pr.hitbox().overlaps(pBox)) {
                float knockDir = (pr.vx >= 0.0f) ? 1.0f : -1.0f;
                m_player.takeDamage(pr.damage, knockDir, m_audio, m_particles, m_screenShake);
                pr.alive = false;
            }
        }
    }

    m_projectiles.erase(
        std::remove_if(m_projectiles.begin(), m_projectiles.end(), [](const Projectile& p) { return !p.alive; }),
        m_projectiles.end());
}

void Game::updatePickups(float dt) {
    Rect pBox = m_player.hitbox();
    for (auto& pk : m_pickups) {
        if (!pk.alive) continue;
        pk.bobTimer += dt;
        if (pk.fromDrop) {
            pk.life -= dt;
            if (pk.life <= 0.0f) {
                pk.alive = false;
                continue;
            }
            pk.vy = std::min(MAX_FALL_SPEED, pk.vy + GRAVITY * dt);
            pk.y += pk.vy * dt;
            if (m_level.overlapsSolid(pk.hitbox())) {
                int ty = static_cast<int>(std::floor((pk.y + 11.0f) / TILE_SIZE));
                pk.y = ty * TILE_SIZE - 11.0f;
                pk.vy = 0.0f;
            }
        }

        if (pk.hitbox().overlaps(pBox)) {
            pk.alive = false;
            m_audio.play(SoundId::Pickup);
            if (pk.kind == PickupSpawn::Kind::Health) {
                m_player.hp = std::min(m_player.maxHp, m_player.hp + 8);
                m_player.score += 100;
                spawnExplosion(m_particles, pk.x + 6.0f, pk.y + 5.0f, 8, Palette::AcidGreen, Palette::White);
            } else {
                m_player.score += 300;
                spawnExplosion(m_particles, pk.x + 6.0f, pk.y + 5.0f, 8, Palette::RobotCyan, Palette::White);
            }
        }
    }

    m_pickups.erase(
        std::remove_if(m_pickups.begin(), m_pickups.end(), [](const Pickup& p) { return !p.alive; }),
        m_pickups.end());
}

void Game::updateParticles(float dt) {
    for (auto& pt : m_particles) {
        pt.x += pt.vx * dt;
        pt.y += pt.vy * dt;
        pt.vy += GRAVITY * pt.gravityScale * dt;
        pt.life -= dt;
    }
    m_particles.erase(
        std::remove_if(m_particles.begin(), m_particles.end(), [](const Particle& p) { return p.life <= 0.0f; }),
        m_particles.end());
}

void Game::render(Renderer& ren) const {
    if (m_state == GameState::Title) {
        renderTitle(ren);
        return;
    }

    float shakeX = 0.0f, shakeY = 0.0f;
    if (m_screenShake > 0.0f) {
        shakeX = static_cast<float>((std::rand() % 5) - 2);
        shakeY = static_cast<float>((std::rand() % 5) - 2);
    }
    float cx = m_camX + shakeX;
    float cy = m_camY + shakeY;

    m_level.renderBackground(ren, cx, cy, m_timeSec);
    m_level.renderTiles(ren, cx, cy);

    // Subtle in-world signposts for mechanics
    if (cx < 320.0f) {
        int tx = static_cast<int>(180.0f - cx);
        ren.drawText(tx, 168, "CROUCH SHOOT: DOWN + J/X", rgba(160, 230, 255, 180), 1);
    }
    if (cx > 980.0f && cx < 1450.0f) {
        int tx = static_cast<int>(1260.0f - cx);
        ren.drawText(tx, 186, "CROUCH VENT ->", rgba(245, 198, 48, 200), 1);
    }

    const SpriteBank& sb = getSprites();

    // Pickups
    for (const auto& pk : m_pickups) {
        if (!pk.alive) continue;
        int bob = static_cast<int>(std::sin(pk.bobTimer * 5.0f) * 2.0f);
        const Sprite& spr = (pk.kind == PickupSpawn::Kind::Health) ? sb.pickupHealth : sb.pickupEnergy;
        ren.drawSprite(spr, static_cast<int>(std::round(pk.x - cx)), static_cast<int>(std::round(pk.y - cy)) + bob);
    }

    // Enemies
    for (const auto& e : m_enemies) {
        e.render(ren, cx, cy);
    }

    // Boss
    m_boss.render(ren, cx, cy, m_timeSec);

    // Player
    m_player.render(ren, cx, cy, m_timeSec);

    // Projectiles
    for (const auto& pr : m_projectiles) {
        if (!pr.alive) continue;
        const Sprite* spr = &sb.shotEnemy;
        if (pr.fromPlayer) {
            spr = pr.isCharged ? &sb.shotCharge : &sb.shotPlayer;
        } else if (pr.isBoss) {
            spr = &sb.shotBoss;
        }
        ren.drawSprite(*spr, static_cast<int>(std::round(pr.x - cx)),
                       static_cast<int>(std::round(pr.y - cy)), pr.vx < 0.0f);
    }

    // Particles
    for (const auto& pt : m_particles) {
        ren.fillRect(static_cast<int>(std::round(pt.x - cx)),
                     static_cast<int>(std::round(pt.y - cy)), pt.size, pt.size, pt.color);
    }

    renderHUD(ren);

    if (m_state == GameState::BossIntro) {
        if (static_cast<int>(m_timeSec * 8.0f) % 2 == 0) {
            ren.fillRectAlpha(80, 108, SCREEN_W - 160, 40, rgba(40, 8, 12, 210));
            ren.drawRect(80, 108, SCREEN_W - 160, 40, Palette::PlasmaRed);
            ren.drawTextCentered(SCREEN_W / 2, 116, "WARNING: BIO-MECH DETECTED", Palette::HazardYel, 1);
            ren.drawTextCentered(SCREEN_W / 2, 130, "CARNAGE-UNIT OMEGA", Palette::White, 1);
        }
    }

    if (m_paused) {
        renderOverlay(ren, "PAUSED", "PRESS P OR ESC TO RESUME  |  R TO RESTART", Palette::RobotCyan);
    } else if (m_state == GameState::GameOver) {
        renderOverlay(ren, "SYSTEM CRITICAL - GAME OVER", "PRESS ENTER OR R TO RETRY", Palette::PlasmaRed);
    } else if (m_state == GameState::StageClear) {
        char buf[96];
        std::snprintf(buf, sizeof(buf), "SCORE: %06d   TIME: %.1FS   [ENTER/R: PLAY AGAIN]", m_player.score, m_stageTime);
        renderOverlay(ren, "MISSION COMPLETE!", buf, Palette::AcidGreen);
    }
}

void Game::renderHUD(Renderer& ren) const {
    // Classic Mega Man-style vertical segmented Player Health Bar
    ren.fillRectAlpha(10, 10, 16, 62, rgba(10, 14, 22, 200));
    ren.drawRect(10, 10, 16, 62, Palette::SteelLight);

    int segs = 12;
    int filled = (m_player.hp * segs + m_player.maxHp - 1) / m_player.maxHp;
    for (int i = 0; i < segs; ++i) {
        int segY = 67 - i * 5;
        Color c = (i < filled) ? (m_player.hp <= 6 ? Palette::PlasmaRed : Palette::RobotCyan) : rgba(28, 34, 48);
        ren.fillRect(13, segY, 10, 3, c);
    }
    ren.drawText(32, 12, "UNIT-01", Palette::RobotCyan, 1);

    char info[64];
    std::snprintf(info, sizeof(info), "LIVES:%d  SCORE:%06d", m_lives, m_player.score);
    ren.drawText(32, 23, info, Palette::White, 1);

    // Charge Buster Bar
    float chargeFrac = std::min(1.0f, m_player.chargeTimer / 0.70f);
    ren.fillRect(32, 35, 64, 5, rgba(24, 30, 44));
    ren.drawRect(32, 35, 64, 5, Palette::SteelMid);
    if (chargeFrac > 0.0f) {
        Color cc = (chargeFrac >= 1.0f) ? Palette::White : Palette::RobotCyan;
        ren.fillRect(33, 36, static_cast<int>(62 * chargeFrac), 3, cc);
    }
    if (m_checkpointReached) {
        ren.drawText(32, 44, "CHECKPOINT OK", Palette::AcidGreen, 1);
    }

    // Boss Health Bar on the right side during BossIntro / BossFight
    if (m_state == GameState::BossIntro || m_state == GameState::BossFight) {
        ren.fillRectAlpha(SCREEN_W - 26, 10, 16, 82, rgba(16, 10, 14, 210));
        ren.drawRect(SCREEN_W - 26, 10, 16, 82, Palette::FleshLight);

        int bSegs = 16;
        int bFilled = (m_boss.displayHp * bSegs + m_boss.maxHp - 1) / m_boss.maxHp;
        for (int i = 0; i < bSegs; ++i) {
            int segY = 87 - i * 5;
            Color c = (i < bFilled) ? (m_boss.isEnraged() ? Palette::PlasmaRed : Palette::PlasmaOrg) : rgba(38, 20, 26);
            ren.fillRect(SCREEN_W - 23, segY, 10, 3, c);
        }
        ren.drawText(SCREEN_W - 142, 12, "CARNAGE-UNIT OMEGA", Palette::FleshLight, 1);
    }
}

void Game::renderTitle(Renderer& ren) const {
    ren.clear(rgba(10, 13, 22));
    // Grid backdrop
    for (int x = 0; x < SCREEN_W; x += 24) {
        ren.drawLine(x, 0, x, SCREEN_H, rgba(20, 26, 42));
    }
    for (int y = 0; y < SCREEN_H; y += 24) {
        ren.drawLine(0, y, SCREEN_W, y, rgba(20, 26, 42));
    }

    ren.fillRectAlpha(28, 16, SCREEN_W - 56, SCREEN_H - 32, rgba(16, 20, 34, 220));
    ren.drawRect(28, 16, SCREEN_W - 56, SCREEN_H - 32, Palette::RobotCyan);

    ren.drawTextCentered(SCREEN_W / 2, 30, "BIO-BUSTER", Palette::RobotCyan, 3);
    ren.drawTextCentered(SCREEN_W / 2, 58, "HUMANOID ANDROID VS FLESH-MACHINES", Palette::FleshLight, 1);

    // Showcase sprites right on the title screen!
    const SpriteBank& sb = getSprites();
    int anim = static_cast<int>(m_timeSec * 4.0f) % 3;
    ren.drawSpriteScaled(sb.playerShootRun[anim], 82, 82, 2, false);
    ren.drawSpriteScaled(sb.bioWalker[anim % 2], 216, 86, 2, true);
    ren.drawSpriteScaled(sb.bossIdle, 314, 72, 2, true);

    // Controls panel
    ren.fillRectAlpha(56, 152, SCREEN_W - 112, 68, rgba(12, 16, 26, 230));
    ren.drawRect(56, 152, SCREEN_W - 112, 68, Palette::SteelMid);
    ren.drawTextCentered(SCREEN_W / 2, 160, "CONTROLS", Palette::HazardYel, 1);
    ren.drawText(72, 173, "RUN: A/D OR LEFT/RIGHT     JUMP: W / UP / SPACE", Palette::White, 1);
    ren.drawText(72, 185, "CROUCH & CROUCH-SHOOT: S / DOWN + J / X / F", Palette::White, 1);
    ren.drawText(72, 197, "SHOOT: J / X / F (HOLD FOR CHARGE SHOT)   M: MUTE", Palette::White, 1);

    if (static_cast<int>(m_timeSec * 2.5f) % 2 == 0) {
        ren.drawTextCentered(SCREEN_W / 2, 232, "PRESS ENTER OR SPACE TO DEPLOY", Palette::AcidGreen, 1);
    }
}

void Game::renderOverlay(Renderer& ren, const std::string& title, const std::string& sub, Color accent) const {
    ren.fillRectAlpha(0, 0, SCREEN_W, SCREEN_H, rgba(8, 10, 16, 165));
    ren.fillRectAlpha(48, 92, SCREEN_W - 96, 84, rgba(18, 22, 34, 240));
    ren.drawRect(48, 92, SCREEN_W - 96, 84, accent);
    ren.drawTextCentered(SCREEN_W / 2, 112, title, accent, 2);
    ren.drawTextCentered(SCREEN_W / 2, 146, sub, Palette::White, 1);
}

} // namespace bb
