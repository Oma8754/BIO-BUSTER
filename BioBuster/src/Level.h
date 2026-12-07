#pragma once
#include "Types.h"
#include "Renderer.h"
#include <vector>
#include <string>

namespace bb {

enum class TileType : uint8_t {
    Empty = 0,
    Metal,      // '#' Solid industrial metal block
    Grate,      // '-' One-way platform (stand on top, jump up through)
    Hazard,     // '=' Solid hazard stripe block
    FleshWall,  // '%' Solid biomechanical flesh-steel wall
    Spike,      // '^' Instant damage hazard spikes
    BossGate    // 'G' Boss shutter gate (opens/closes dynamically)
};

struct EnemySpawn {
    enum class Kind { BioWalker, SinewHopper, MarrowTurret } kind;
    float x = 0.0f;
    float y = 0.0f;
};

struct PickupSpawn {
    enum class Kind { Health, Energy } kind;
    float x = 0.0f;
    float y = 0.0f;
};

class Level {
public:
    void loadStageOne();

    int widthTiles() const { return m_width; }
    int heightTiles() const { return m_height; }
    float pixelWidth() const { return static_cast<float>(m_width * TILE_SIZE); }
    float pixelHeight() const { return static_cast<float>(m_height * TILE_SIZE); }

    TileType getTile(int tx, int ty) const;
    void setTile(int tx, int ty, TileType t);
    bool isSolid(int tx, int ty) const;
    bool isOneWay(int tx, int ty) const;

    // AABB collision helpers
    bool overlapsSolid(const Rect& r) const;
    bool overlapsHazard(const Rect& r) const;

    void openBossGate(bool open);
    bool isBossGateClosed() const { return m_gateClosed; }

    void renderBackground(Renderer& ren, float camX, float camY, float timeSec) const;
    void renderTiles(Renderer& ren, float camX, float camY) const;

    Vec2 playerSpawn() const { return m_playerSpawn; }
    Vec2 checkpointPos() const { return m_checkpointPos; }
    Vec2 bossSpawn() const { return m_bossSpawn; }
    float bossTriggerX() const { return m_bossTriggerX; }
    float bossArenaLeft() const { return m_bossArenaLeft; }
    float bossArenaRight() const { return m_bossArenaRight; }

    const std::vector<EnemySpawn>& enemySpawns() const { return m_enemySpawns; }
    const std::vector<PickupSpawn>& pickupSpawns() const { return m_pickupSpawns; }

private:
    int m_width = 0;
    int m_height = 0;
    std::vector<TileType> m_tiles;
    std::vector<std::pair<int, int>> m_gateCoords;
    bool m_gateClosed = false;

    Vec2 m_playerSpawn{};
    Vec2 m_checkpointPos{};
    Vec2 m_bossSpawn{};
    float m_bossTriggerX = 0.0f;
    float m_bossArenaLeft = 0.0f;
    float m_bossArenaRight = 0.0f;

    std::vector<EnemySpawn> m_enemySpawns;
    std::vector<PickupSpawn> m_pickupSpawns;
};

} // namespace bb
