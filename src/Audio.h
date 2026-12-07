#pragma once
#include <cstdint>

namespace bb {

enum class SoundId {
    Shoot,
    ChargeShoot,
    Jump,
    Land,
    EnemyHit,
    PlayerHurt,
    Explosion,
    Pickup,
    BossRoar,
    StageClear
};

class Audio {
public:
    Audio();
    ~Audio();

    bool init();
    void shutdown();
    void play(SoundId id);
    void setMuted(bool muted);
    bool isMuted() const;

private:
    struct Impl;
    Impl* m_impl = nullptr;
};

} // namespace bb
