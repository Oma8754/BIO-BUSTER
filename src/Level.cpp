#include "Level.h"
#include "Sprites.h"
#include <cmath>

namespace bb {

void Level::loadStageOne() {
    // 17 rows x 150 columns (16px tiles => 2400 x 272 px)
    // Legend:
    //   '.' = Empty
    //   '#' = Metal solid block
    //   '-' = One-way grate platform
    //   '=' = Hazard stripe solid block
    //   '%' = Biomechanical flesh-steel wall
    //   '^' = Spikes
    //   'G' = Boss Gate
    //   'P' = Player Spawn
    //   'C' = Mid-level Checkpoint
    //   'W' = BioWalker enemy
    //   'H' = SinewHopper enemy
    //   'T' = MarrowTurret enemy
    //   'M' = Health Med-Pod pickup
    //   'E' = Energy Cell pickup
    //   'B' = Boss Spawn (Carnage-Unit Omega)

    static const char* MAP[] = {
        "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%",
        "%................................................................................................................................%...................%",
        "%................................................................................................................................%...................%",
        "%................................................................................................................................%...................%",
        "%...............................................E....................................................M...........................%...................%",
        "%.............................................------................................................---..........................%...................%",
        "%........................E...................................................E...................................................%...................%",
        "%......................-----..........W....................---.............-----..........W......................................%...................%",
        "%...................................======...............................%..........%...======...................................%...................%",
        "%...............----...........................................T.........%..........%..................-----..............---....%...................%",
        "%..................................H...............H........======.......%.....W....%............................................%........E..........%",
        "%..P.......W.........T..........=====...........=====....................%..======..%........T................H.....T............G.....---.......B...%",
        "%.......======....======.............................................M...%..........%.....======...........===============.......G...................%",
        "%..................................................................=====.........................................................G...................%",
        "%#####################################..^^^^..######################################%############################################%###################%",
        "%###################################################################################%################################################################%",
        "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%"
    };

    // Wait: let's inspect the low crouch-tunnel and platform heights carefully!
    // Row 14 is ground (y = 224). Standing player is 26px tall, crouching is 17px tall.
    // A 2-tile gap (32px) fits standing, a 1-tile gap (16px) is too tight for 17px crouch!
    // Let's make sure every tunnel/passage is >= 2 tiles high (32px) or placed cleanly,
    // and let's add a fun crouch-shoot section where MarrowTurrets shoot at standing head height
    // and low ceiling beams force jumping or crouching!
    m_height = 17;
    m_width = static_cast<int>(std::string(MAP[0]).size());
    m_tiles.assign(m_width * m_height, TileType::Empty);
    m_enemySpawns.clear();
    m_pickupSpawns.clear();
    m_gateCoords.clear();
    m_gateClosed = false;

    for (int ty = 0; ty < m_height; ++ty) {
        const char* row = MAP[ty];
        for (int tx = 0; tx < m_width; ++tx) {
            char ch = row[tx];
            float wx = static_cast<float>(tx * TILE_SIZE);
            float wy = static_cast<float>(ty * TILE_SIZE);
            TileType tt = TileType::Empty;

            switch (ch) {
            case '#': tt = TileType::Metal; break;
            case '-': tt = TileType::Grate; break;
            case '=': tt = TileType::Hazard; break;
            case '%': tt = TileType::FleshWall; break;
            case '^': tt = TileType::Spike; break;
            case 'G':
                tt = TileType::Empty; // Gate starts open until player enters boss arena
                m_gateCoords.push_back({tx, ty});
                break;
            case 'P':
                m_playerSpawn = {wx, wy + TILE_SIZE - 26.0f};
                break;
            case 'C':
                m_checkpointPos = {wx, wy + TILE_SIZE - 26.0f};
                break;
            case 'W':
                m_enemySpawns.push_back({EnemySpawn::Kind::BioWalker, wx, wy + TILE_SIZE - 26.0f});
                break;
            case 'H':
                m_enemySpawns.push_back({EnemySpawn::Kind::SinewHopper, wx, wy + TILE_SIZE - 16.0f});
                break;
            case 'T':
                m_enemySpawns.push_back({EnemySpawn::Kind::MarrowTurret, wx, wy + TILE_SIZE - 26.0f});
                break;
            case 'M':
                m_pickupSpawns.push_back({PickupSpawn::Kind::Health, wx + 2.0f, wy + 4.0f});
                break;
            case 'E':
                m_pickupSpawns.push_back({PickupSpawn::Kind::Energy, wx + 3.0f, wy + 5.0f});
                break;
            case 'B':
                m_bossSpawn = {wx - 16.0f, wy + TILE_SIZE - 37.0f};
                break;
            default:
                break;
            }
            m_tiles[ty * m_width + tx] = tt;
        }
    }

    // Set checkpoint halfway through the bio-foundry (around col 68)
    m_checkpointPos = {68.0f * TILE_SIZE, 12.0f * TILE_SIZE - 26.0f};

    // Boss arena spans from the Boss Gate (col 129) to right wall (col 149)
    // Wait: 149 - 129 = 20 tiles = 320px? Let's make the boss arena 30 tiles (480px = full screen!)
    // Actually cols 129..149 is 20 tiles = 320px, or we can center the 480px camera on the arena!
    // Even better: let's lock camera at (m_width * TILE_SIZE - SCREEN_W), which shows cols 120..150,
    // and trigger boss gate at col 130 so the player is cleanly inside!
    m_bossArenaLeft = 129.0f * TILE_SIZE + TILE_SIZE; // Inside edge after gate at col 129
    m_bossArenaRight = 149.0f * TILE_SIZE;
    m_bossTriggerX = 131.5f * TILE_SIZE;
}

TileType Level::getTile(int tx, int ty) const {
    if (tx < 0 || tx >= m_width || ty < 0 || ty >= m_height) {
        return TileType::FleshWall;
    }
    return m_tiles[ty * m_width + tx];
}

void Level::setTile(int tx, int ty, TileType t) {
    if (tx >= 0 && tx < m_width && ty >= 0 && ty < m_height) {
        m_tiles[ty * m_width + tx] = t;
    }
}

bool Level::isSolid(int tx, int ty) const {
    TileType t = getTile(tx, ty);
    return t == TileType::Metal || t == TileType::Hazard ||
           t == TileType::FleshWall || t == TileType::BossGate;
}

bool Level::isOneWay(int tx, int ty) const {
    return getTile(tx, ty) == TileType::Grate;
}

bool Level::overlapsSolid(const Rect& r) const {
    int x0 = static_cast<int>(std::floor(r.left() / TILE_SIZE));
    int x1 = static_cast<int>(std::floor((r.right() - 0.01f) / TILE_SIZE));
    int y0 = static_cast<int>(std::floor(r.top() / TILE_SIZE));
    int y1 = static_cast<int>(std::floor((r.bottom() - 0.01f) / TILE_SIZE));
    for (int ty = y0; ty <= y1; ++ty) {
        for (int tx = x0; tx <= x1; ++tx) {
            if (isSolid(tx, ty)) return true;
        }
    }
    return false;
}

bool Level::overlapsHazard(const Rect& r) const {
    int x0 = static_cast<int>(std::floor(r.left() / TILE_SIZE));
    int x1 = static_cast<int>(std::floor((r.right() - 0.01f) / TILE_SIZE));
    int y0 = static_cast<int>(std::floor(r.top() / TILE_SIZE));
    int y1 = static_cast<int>(std::floor((r.bottom() - 0.01f) / TILE_SIZE));
    for (int ty = y0; ty <= y1; ++ty) {
        for (int tx = x0; tx <= x1; ++tx) {
            if (getTile(tx, ty) == TileType::Spike) return true;
        }
    }
    return false;
}

void Level::openBossGate(bool open) {
    m_gateClosed = !open;
    TileType tt = open ? TileType::Empty : TileType::BossGate;
    for (const auto& coord : m_gateCoords) {
        setTile(coord.first, coord.second, tt);
    }
}

void Level::renderBackground(Renderer& ren, float camX, float /*camY*/, float timeSec) const {
    // Deep biomechanical foundry gradient sky/backdrop
    ren.clear(rgba(12, 14, 24));
    ren.fillRect(0, 0, SCREEN_W, 90, rgba(16, 18, 30));
    ren.fillRect(0, 90, SCREEN_W, 90, rgba(20, 18, 28));
    ren.fillRect(0, 180, SCREEN_W, 90, rgba(26, 18, 24));

    // Parallax Layer 1: Distant steel girders & glowing bio-vats
    int p1 = static_cast<int>(camX * 0.25f);
    for (int i = -1; i < 6; ++i) {
        int bx = i * 110 - (p1 % 110);
        // Steel column
        ren.fillRect(bx, 16, 18, SCREEN_H - 32, rgba(24, 28, 42));
        ren.fillRect(bx + 2, 16, 2, SCREEN_H - 32, rgba(36, 42, 62));

        // Bio-containment vat with pulsing fleshy silhouette inside
        int vx = bx + 38;
        int vy = 56;
        ren.fillRect(vx, vy, 36, 110, rgba(18, 42, 38));
        ren.drawRect(vx, vy, 36, 110, rgba(46, 86, 82));
        float pulse = 0.5f + 0.5f * std::sin(timeSec * 2.4f + i * 1.3f);
        uint8_t fleshR = static_cast<uint8_t>(110 + 45 * pulse);
        ren.fillRect(vx + 8, vy + 24, 20, 62, rgba(fleshR, 28, 42, 160));
        ren.fillCircle(vx + 18, vy + 34, 8, rgba(fleshR + 25, 48, 56, 180));
        // Bubbles rising inside vat
        int bubY = vy + 96 - (static_cast<int>(timeSec * 22.0f + i * 29) % 84);
        ren.fillRect(vx + 12, bubY, 3, 3, rgba(108, 235, 160, 150));
        ren.fillRect(vx + 22, vy + 96 - ((static_cast<int>(timeSec * 17.0f + i * 47)) % 84), 2, 2, rgba(108, 235, 160, 130));
    }

    // Parallax Layer 2: Overhead pipes & fleshy cables
    int p2 = static_cast<int>(camX * 0.5f);
    ren.fillRect(0, 26, SCREEN_W, 8, rgba(32, 38, 54));
    ren.fillRect(0, 34, SCREEN_W, 3, rgba(58, 22, 32));
    for (int i = -1; i < 10; ++i) {
        int px = i * 64 - (p2 % 64);
        ren.fillRect(px, 24, 10, 14, rgba(54, 64, 84));
        ren.fillRect(px + 28, 36, 4, 18, rgba(96, 26, 36));
    }
}

void Level::renderTiles(Renderer& ren, float camX, float camY) const {
    const SpriteBank& sp = getSprites();
    int startX = std::max(0, static_cast<int>(std::floor(camX / TILE_SIZE)));
    int endX = std::min(m_width - 1, static_cast<int>(std::floor((camX + SCREEN_W) / TILE_SIZE)) + 1);
    int startY = std::max(0, static_cast<int>(std::floor(camY / TILE_SIZE)));
    int endY = std::min(m_height - 1, static_cast<int>(std::floor((camY + SCREEN_H) / TILE_SIZE)) + 1);

    for (int ty = startY; ty <= endY; ++ty) {
        for (int tx = startX; tx <= endX; ++tx) {
            TileType t = getTile(tx, ty);
            if (t == TileType::Empty) continue;
            int sx = tx * TILE_SIZE - static_cast<int>(std::round(camX));
            int sy = ty * TILE_SIZE - static_cast<int>(std::round(camY));
            switch (t) {
            case TileType::Metal:     ren.drawSprite(sp.tileMetal, sx, sy); break;
            case TileType::Grate:     ren.drawSprite(sp.tileGrate, sx, sy); break;
            case TileType::Hazard:    ren.drawSprite(sp.tileHazard, sx, sy); break;
            case TileType::FleshWall: ren.drawSprite(sp.tileFleshWall, sx, sy); break;
            case TileType::BossGate:  ren.drawSprite(sp.tileBossGate, sx, sy); break;
            case TileType::Spike:     ren.drawSprite(sp.tileSpike, sx, sy); break;
            default: break;
            }
        }
    }
}

} // namespace bb
