#pragma once
#include "Types.h"
#include "Renderer.h"
#include "Audio.h"
#include "Level.h"
#include "Entities.h"
#include <vector>

namespace bb {

class Game {
public:
    void init();
    void update(float dt, const InputState& input);
    void render(Renderer& ren) const;

    Audio& audio() { return m_audio; }

private:
    void startNewGame();
    void respawnAtCheckpoint();
    void updatePlaying(float dt, const InputState& input);
    void updateProjectiles(float dt);
    void updateParticles(float dt);
    void updatePickups(float dt);
    void renderHUD(Renderer& ren) const;
    void renderTitle(Renderer& ren) const;
    void renderOverlay(Renderer& ren, const std::string& title, const std::string& sub, Color accent) const;

    GameState m_state = GameState::Title;
    Level m_level;
    Player m_player;
    Boss m_boss;
    std::vector<Enemy> m_enemies;
    std::vector<Projectile> m_projectiles;
    std::vector<Particle> m_particles;
    std::vector<Pickup> m_pickups;
    Audio m_audio;

    int m_lives = 3;
    bool m_checkpointReached = false;
    bool m_paused = false;

    float m_camX = 0.0f;
    float m_camY = 0.0f;
    float m_screenShake = 0.0f;
    float m_timeSec = 0.0f;
    float m_stageTime = 0.0f;
    float m_stateTimer = 0.0f;
};

} // namespace bb
