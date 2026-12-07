#pragma once
#include "Renderer.h"

namespace bb {

struct SpriteBank {
    // Player: Humanoid Robot (24x28 standing, 24x20 crouching)
    Sprite playerIdle;
    Sprite playerRun[3];
    Sprite playerJump;
    Sprite playerShootIdle;
    Sprite playerShootRun[3];
    Sprite playerShootJump;
    Sprite playerCrouch;
    Sprite playerCrouchShoot;

    // Enemies: Robots with Flesh
    Sprite bioWalker[2];
    Sprite sinewHopper[2];
    Sprite marrowTurret[2];

    // Boss: Carnage-Unit Omega (Flesh-Mech Colossus)
    Sprite bossIdle;
    Sprite bossTelegraph;
    Sprite bossJump;
    Sprite bossShoot;

    // Tiles (16x16)
    Sprite tileMetal;
    Sprite tileGrate;
    Sprite tileHazard;
    Sprite tileFleshWall;
    Sprite tileBossGate;
    Sprite tileSpike;

    // Pickups & Projectiles
    Sprite pickupHealth;
    Sprite pickupEnergy;
    Sprite shotPlayer;
    Sprite shotCharge;
    Sprite shotEnemy;
    Sprite shotBoss;

    void loadAll();
};

const SpriteBank& getSprites();

} // namespace bb
