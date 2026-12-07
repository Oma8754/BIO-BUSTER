#include "Sprites.h"
#include <initializer_list>
#include <string>

namespace bb {

namespace {

Color mapChar(char ch) {
    switch (ch) {
    case '.': return Palette::Transparent;
    case 'k': return rgba(14, 16, 24);        // Deep outline black
    case 'D': return rgba(44, 52, 68);        // Dark steel
    case 's': return rgba(88, 102, 126);      // Mid steel
    case 'L': return rgba(168, 184, 208);     // Light steel / chrome
    case 'W': return rgba(236, 234, 224);     // Bone / bright highlight
    case 'b': return rgba(28, 96, 202);       // Robot armor blue
    case 'B': return rgba(64, 152, 248);      // Bright robot blue
    case 'd': return rgba(18, 50, 118);       // Dark robot blue
    case 'c': return rgba(64, 240, 255);      // Glowing cyan visor/core
    case 'C': return rgba(176, 252, 255);     // Core white-cyan
    case 'f': return rgba(124, 24, 38);       // Dark flesh / muscle shadow
    case 'F': return rgba(186, 44, 58);       // Mid raw flesh
    case 'p': return rgba(232, 114, 120);     // Bright sinew / stitched skin
    case 'S': return rgba(196, 158, 146);     // Pale grafted flesh
    case 'R': return rgba(255, 58, 72);       // Glowing red optic / plasma
    case 'O': return rgba(255, 146, 42);      // Orange energy
    case 'Y': return rgba(248, 212, 54);      // Hazard yellow / optic
    case 'G': return rgba(72, 226, 120);      // Bio-acid green
    case 'g': return rgba(28, 118, 62);       // Dark bio-green
    default:  return Palette::Transparent;
    }
}

Sprite makeSprite(std::initializer_list<const char*> rows) {
    Sprite spr;
    spr.height = static_cast<int>(rows.size());
    spr.width = spr.height > 0 ? static_cast<int>(std::string(*rows.begin()).size()) : 0;
    spr.pixels.resize(spr.width * spr.height, Palette::Transparent);
    int y = 0;
    for (const char* row : rows) {
        for (int x = 0; x < spr.width && row[x] != '\0'; ++x) {
            spr.pixels[y * spr.width + x] = mapChar(row[x]);
        }
        ++y;
    }
    return spr;
}

} // namespace

void SpriteBank::loadAll() {
    // =========================================================================
    // PLAYER: HUMANOID ROBOT (24x28 standing)
    // =========================================================================
    playerIdle = makeSprite({
        "........kkkkkk..........",
        ".......kBBBBBBk.........",
        "......kBBcCCcBBk........",
        "......kBbBBBBbBk........",
        ".....kBbkcccckbBk.......",
        ".....kBbkLLLLkbBk.......",
        ".....kDdkLkkLkdDk.......",
        "......kkDLLLLDkk........",
        ".....kBBBBBBBBBBk.......",
        "....kBBbBCCCCBbBBk......",
        "...kBsBkBbcCcbBkBsBk....",
        "...kLsDkBBBBBBBkDsLk....",
        "...kssDkBbbbbbbkDssLk...",
        "...kDDk.kbbbbbbk.kDDk...",
        "........kddbbddk........",
        "........kDDDDDDk........",
        ".......kbbk..kbbk.......",
        ".......kBBk..kBBk.......",
        ".......kbbk..kbbk.......",
        ".......kDDk..kDDk.......",
        ".......kss....ssk.......",
        ".......kbbk..kbbk.......",
        "......kBBBk..kBBBk......",
        "......kBBbk..kbBBk......",
        ".....kLLbbk..kbbLLk.....",
        ".....kDDDDk..kDDDDk.....",
        ".....kkkkkk..kkkkkk.....",
        "........................"
    });

    playerShootIdle = makeSprite({
        "........kkkkkk..........",
        ".......kBBBBBBk.........",
        "......kBBcCCcBBk........",
        "......kBbBBBBbBk........",
        ".....kBbkcccckbBk.......",
        ".....kBbkLLLLkbBk.......",
        ".....kDdkLkkLkdDk.......",
        "......kkDLLLLDkk........",
        ".....kBBBBBBBBBBk.......",
        "....kBBbBCCCCBbBBkkkk...",
        "...kBsBkBbcCcbBkBBBBsk..",
        "...kLsDkBBBBBBBkBCCCcCk.",
        "...kssDkBbbbbbbkBBBBsk..",
        "...kDDk.kbbbbbbkkkkkk...",
        "........kddbbddk........",
        "........kDDDDDDk........",
        ".......kbbk..kbbk.......",
        ".......kBBk..kBBk.......",
        ".......kbbk..kbbk.......",
        ".......kDDk..kDDk.......",
        ".......kss....ssk.......",
        ".......kbbk..kbbk.......",
        "......kBBBk..kBBBk......",
        "......kBBbk..kbBBk......",
        ".....kLLbbk..kbbLLk.....",
        ".....kDDDDk..kDDDDk.....",
        ".....kkkkkk..kkkkkk.....",
        "........................"
    });

    playerRun[0] = makeSprite({
        "........kkkkkk..........",
        ".......kBBBBBBk.........",
        "......kBBcCCcBBk........",
        "......kBbBBBBbBk........",
        ".....kBbkcccckbBk.......",
        ".....kBbkLLLLkbBk.......",
        ".....kDdkLkkLkdDk.......",
        "......kkDLLLLDkk........",
        ".....kBBBBBBBBBBk.......",
        "....kBBbBCCCCBbBBk......",
        "...kBsBkBbcCcbBkBsBk....",
        "...kLsDkBBBBBBBkDsLk....",
        "....kDDkBbbbbbbkDDk.....",
        ".......kddbbbbddk.......",
        "........kDDDDDDk........",
        "......kbbk....kbbk......",
        ".....kBBk......kBBk.....",
        "....kbbk........kbbk....",
        "....kDDk........kDDk....",
        "...ksssk........ksssk...",
        "..kBBbkk.........kbbBk..",
        "..kLLDk...........kDDk..",
        "..kkkk.............kkk..",
        "........................",
        "........................",
        "........................",
        "........................",
        "........................"
    });

    playerRun[1] = makeSprite({
        "........................",
        "........kkkkkk..........",
        ".......kBBBBBBk.........",
        "......kBBcCCcBBk........",
        "......kBbBBBBbBk........",
        ".....kBbkcccckbBk.......",
        ".....kBbkLLLLkbBk.......",
        ".....kDdkLkkLkdDk.......",
        "......kkDLLLLDkk........",
        ".....kBBBBBBBBBBk.......",
        "....kBBbBCCCCBbBBk......",
        "...kBsBkBbcCcbBkBsBk....",
        "....kDDkBBBBBBBkDDk.....",
        ".......kBbbbbbbk........",
        ".......kddbbbbddk.......",
        "........kDDDDDDk........",
        ".......kbbk..kbbk.......",
        ".......kBBk..kBBk.......",
        ".......kDDk..kDDk.......",
        "......kbbk....kbbk......",
        ".....kBBBk....kBBBk.....",
        ".....kLLDk....kDDk......",
        ".....kkkk.....kkk.......",
        "........................",
        "........................",
        "........................",
        "........................",
        "........................"
    });

    playerRun[2] = makeSprite({
        "........kkkkkk..........",
        ".......kBBBBBBk.........",
        "......kBBcCCcBBk........",
        "......kBbBBBBbBk........",
        ".....kBbkcccckbBk.......",
        ".....kBbkLLLLkbBk.......",
        ".....kDdkLkkLkdDk.......",
        "......kkDLLLLDkk........",
        ".....kBBBBBBBBBBk.......",
        "....kBBbBCCCCBbBBk......",
        "...kBsBkBbcCcbBkBsBk....",
        "....kDDkBBBBBBBkDsLk....",
        ".......kBbbbbbbkDDk.....",
        ".......kddbbbbddk.......",
        "........kDDDDDDk........",
        ".......kbbk..kbbk.......",
        "......kBBk....kBBk......",
        ".....kDDk......kDDk.....",
        "....ksssk......kbbk.....",
        "....kBBBk......kBBBk....",
        "....kDDk........kLLDk...",
        "....kkk..........kkkk...",
        "........................",
        "........................",
        "........................",
        "........................",
        "........................",
        "........................"
    });

    playerShootRun[0] = makeSprite({
        "........kkkkkk..........",
        ".......kBBBBBBk.........",
        "......kBBcCCcBBk........",
        "......kBbBBBBbBk........",
        ".....kBbkcccckbBk.......",
        ".....kBbkLLLLkbBk.......",
        ".....kDdkLkkLkdDk.......",
        "......kkDLLLLDkk........",
        ".....kBBBBBBBBBBk.......",
        "....kBBbBCCCCBbBBkkkk...",
        "...kBsBkBbcCcbBkBBBBsk..",
        "...kLsDkBBBBBBBkBCCCcCk.",
        "....kDDkBbbbbbbkBBBBsk..",
        ".......kddbbbbddkkkkk...",
        "........kDDDDDDk........",
        "......kbbk....kbbk......",
        ".....kBBk......kBBk.....",
        "....kbbk........kbbk....",
        "....kDDk........kDDk....",
        "...ksssk........ksssk...",
        "..kBBbkk.........kbbBk..",
        "..kLLDk...........kDDk..",
        "..kkkk.............kkk..",
        "........................",
        "........................",
        "........................",
        "........................",
        "........................"
    });

    playerShootRun[1] = makeSprite({
        "........................",
        "........kkkkkk..........",
        ".......kBBBBBBk.........",
        "......kBBcCCcBBk........",
        "......kBbBBBBbBk........",
        ".....kBbkcccckbBk.......",
        ".....kBbkLLLLkbBk.......",
        ".....kDdkLkkLkdDk.......",
        "......kkDLLLLDkk........",
        ".....kBBBBBBBBBBk.......",
        "....kBBbBCCCCBbBBkkkk...",
        "...kBsBkBbcCcbBkBBBBsk..",
        "....kDDkBBBBBBBkBCCCcCk.",
        ".......kBbbbbbbkBBBBsk..",
        ".......kddbbbbddkkkkk...",
        "........kDDDDDDk........",
        ".......kbbk..kbbk.......",
        ".......kBBk..kBBk.......",
        ".......kDDk..kDDk.......",
        "......kbbk....kbbk......",
        ".....kBBBk....kBBBk.....",
        ".....kLLDk....kDDk......",
        ".....kkkk.....kkk.......",
        "........................",
        "........................",
        "........................",
        "........................",
        "........................"
    });

    playerShootRun[2] = makeSprite({
        "........kkkkkk..........",
        ".......kBBBBBBk.........",
        "......kBBcCCcBBk........",
        "......kBbBBBBbBk........",
        ".....kBbkcccckbBk.......",
        ".....kBbkLLLLkbBk.......",
        ".....kDdkLkkLkdDk.......",
        "......kkDLLLLDkk........",
        ".....kBBBBBBBBBBk.......",
        "....kBBbBCCCCBbBBkkkk...",
        "...kBsBkBbcCcbBkBBBBsk..",
        "....kDDkBBBBBBBkBCCCcCk.",
        ".......kBbbbbbbkBBBBsk..",
        ".......kddbbbbddkkkkk...",
        "........kDDDDDDk........",
        ".......kbbk..kbbk.......",
        "......kBBk....kBBk......",
        ".....kDDk......kDDk.....",
        "....ksssk......kbbk.....",
        "....kBBBk......kBBBk....",
        "....kDDk........kLLDk...",
        "....kkk..........kkkk...",
        "........................",
        "........................",
        "........................",
        "........................",
        "........................",
        "........................"
    });

    playerJump = makeSprite({
        "........kkkkkk..........",
        ".......kBBBBBBk.........",
        "......kBBcCCcBBk........",
        "......kBbBBBBbBk........",
        ".....kBbkcccckbBk.......",
        ".....kBbkLLLLkbBk.......",
        ".....kDdkLkkLkdDk.......",
        "......kkDLLLLDkk........",
        "...kskkBBBBBBBBBBkksk...",
        "..kBBkBBbBCCCCBbBBkBBk..",
        "..kLLkBsBbcCcbBsBkLLk...",
        "...kk..kBBBBBBBBk..kk...",
        ".......kBbbbbbbBk.......",
        ".......kddbbbbddk.......",
        "......kDDkDDDDkDDk......",
        ".....kbbk......kbbk.....",
        "....kBBBk......kBBBk....",
        "....kDDk........kDDk....",
        "...kLLbk........kbLLk...",
        "...kDDDk........kDDDk...",
        "...kkkk..........kkkk...",
        "........................",
        "........................",
        "........................",
        "........................",
        "........................",
        "........................",
        "........................"
    });

    playerShootJump = makeSprite({
        "........kkkkkk..........",
        ".......kBBBBBBk.........",
        "......kBBcCCcBBk........",
        "......kBbBBBBbBk........",
        ".....kBbkcccckbBk.......",
        ".....kBbkLLLLkbBk.......",
        ".....kDdkLkkLkdDk.......",
        "......kkDLLLLDkk........",
        "...kskkBBBBBBBBBBk......",
        "..kBBkBBbBCCCCBbBBkkkk..",
        "..kLLkBsBbcCcbBkBBBBsk..",
        "...kk..kBBBBBBBkBCCCcCk.",
        ".......kBbbbbbbkBBBBsk..",
        ".......kddbbbbddkkkkk...",
        "......kDDkDDDDkDDk......",
        ".....kbbk......kbbk.....",
        "....kBBBk......kBBBk....",
        "....kDDk........kDDk....",
        "...kLLbk........kbLLk...",
        "...kDDDk........kDDDk...",
        "...kkkk..........kkkk...",
        "........................",
        "........................",
        "........................",
        "........................",
        "........................",
        "........................",
        "........................"
    });

    // Crouching Humanoid Robot (24x20)
    playerCrouch = makeSprite({
        "........kkkkkk..........",
        ".......kBBBBBBk.........",
        "......kBBcCCcBBk........",
        "......kBbBBBBbBk........",
        ".....kBbkcccckbBk.......",
        ".....kBbkLLLLkbBk.......",
        ".....kDdkLkkLkdDk.......",
        ".....kBBBBBBBBBBk.......",
        "....kBBbBCCCCBbBBk......",
        "...kBsBkBbcCcbBkBsBk....",
        "...kLsDkBBBBBBBkDsLk....",
        "....kDDkBbbbbbbkDDk.....",
        ".....kkddbbbbddkk.......",
        "....kbbkDDDDDDkbbk......",
        "...kBBBk......kBBBk.....",
        "...kDDk........kDDk.....",
        "..kLLbbk......kbbLLk....",
        "..kDDDDk......kDDDDk....",
        "..kkkkkk......kkkkkk....",
        "........................"
    });

    playerCrouchShoot = makeSprite({
        "........kkkkkk..........",
        ".......kBBBBBBk.........",
        "......kBBcCCcBBk........",
        "......kBbBBBBbBk........",
        ".....kBbkcccckbBk.......",
        ".....kBbkLLLLkbBk.......",
        ".....kDdkLkkLkdDk.......",
        ".....kBBBBBBBBBBk.......",
        "....kBBbBCCCCBbBBkkkk...",
        "...kBsBkBbcCcbBkBBBBsk..",
        "...kLsDkBBBBBBBkBCCCcCk.",
        "....kDDkBbbbbbbkBBBBsk..",
        ".....kkddbbbbddkkkkkk...",
        "....kbbkDDDDDDkbbk......",
        "...kBBBk......kBBBk.....",
        "...kDDk........kDDk.....",
        "..kLLbbk......kbbLLk....",
        "..kDDDDk......kDDDDk....",
        "..kkkkkk......kkkkkk....",
        "........................"
    });

    // =========================================================================
    // ENEMIES: ROBOTS WITH FLESH
    // =========================================================================
    // 1. BioWalker (22x26): Steel skull-jaw + stitched flesh head + raw muscle chest + steel legs
    bioWalker[0] = makeSprite({
        "......kkkkkkkk........",
        ".....kSSpFFpSSk.......",
        "....kSSpRRRRpSSk......",
        "....kSfpRkkRpSDk......",
        "....kDDLLLLLLDDk......",
        ".....kDWWkkWWDDk......",
        "....kffFFFFFFffk......",
        "...kFpFWfFFfWFpFk.....",
        "..kssFpFFFFFFpFsskk...",
        "..kDDkFfWWWFfFkFFssk..",
        "..ksskfFFFFFFfkFRRssk.",
        "...kk.kffFFffk.kkkk...",
        "......kDDDDDDk........",
        ".....kssskksssk.......",
        ".....kDDk..kDDk.......",
        ".....kFFk..kFFk.......",
        ".....kssk..kssk.......",
        "....kDDDk..kDDDk......",
        "....kLLsk..ksLLk......",
        "...kDDDDk..kDDDDk.....",
        "...kkkkkk..kkkkkk.....",
        "......................",
        "......................",
        "......................",
        "......................",
        "......................"
    });

    bioWalker[1] = makeSprite({
        "......kkkkkkkk........",
        ".....kSSpFFpSSk.......",
        "....kSSpRRRRpSSk......",
        "....kSfpRkkRpSDk......",
        "....kDDLLLLLLDDk......",
        ".....kDWWkkWWDDk......",
        "....kffFFFFFFffk......",
        "...kFpFWfFFfWFpFk.....",
        "..kssFpFFFFFFpFsskk...",
        "..kDDkFfWWWFfFkFFssk..",
        "..ksskfFFFFFFfkFRRssk.",
        "...kk.kffFFffk.kkkk...",
        "......kDDDDDDk........",
        "....ksssk..ksssk......",
        "...kDDk......kDDk.....",
        "...kFFk......kFFk.....",
        "..kssk........kssk....",
        "..kLLDk......kDLLk....",
        "..kDDDDk....kDDDDk....",
        "..kkkkkk....kkkkkk....",
        "......................",
        "......................",
        "......................",
        "......................",
        "......................",
        "......................"
    });

    // 2. SinewHopper (20x18): Pulsating fleshy brain-sac on steel cyber-spider legs
    sinewHopper[0] = makeSprite({
        ".....kkkkkkkkkk.....",
        "...kkFFppFFppFFkk...",
        "..kFpFFfFFFFfFFpFk..",
        "..kFFFFpWWWWpFFFFk..",
        ".kFfFFfYYkkYYfFFfFk.",
        ".kDDDDDDDDDDDDDDDDk.",
        ".kssskDDDDDDDDksssk.",
        "kDDk.kssFFFFssk.kDDk",
        "kLk..kDDk..kDDk..kLk",
        "kk..kDDk....kDDk..kk",
        "...kLLk......kLLk...",
        "...kkk........kkk...",
        "....................",
        "....................",
        "....................",
        "....................",
        "....................",
        "...................."
    });

    sinewHopper[1] = makeSprite({
        ".....kkkkkkkkkk.....",
        "...kkppFFppFFppkk...",
        "..kFFfFFpFFpFFfFFk..",
        "..kFpFFpWWWWpFFpFk..",
        ".kFfFFfRRkkRRfFFfFk.",
        ".kDDDDDDDDDDDDDDDDk.",
        "ksssk.kDDDDDDk.ksssk",
        "kDDk..kssFFssk..kDDk",
        "kLk...kDk..kDk...kLk",
        "kk....kLk..kLk....kk",
        "......kkk..kkk......",
        "....................",
        "....................",
        "....................",
        "....................",
        "....................",
        "....................",
        "...................."
    });

    // 3. MarrowTurret (22x28): Heavy flesh-column turret firing alternating high/low bolts
    marrowTurret[0] = makeSprite({
        "......kkkkkkkkkk......",
        ".....kDDDDLLDDDDk.....",
        "....kDDFFppFFppDDk....",
        "....kDFFfYYYYfFFDk....",
        "....kDFFfYkkYfFFDk....",
        "...kssFFFpFFpFFFsskk..",
        "...kDDFFWWWWWWFFDDssk.",
        "...kssFFfFFFFfFFssRRk.",
        "....kDDFFpFFpFFDDkkk..",
        "....kssFFFFFFFFssk....",
        "....kDDFFfFFfFFDDk....",
        "....kssFFWWWWFFssk....",
        "....kDDFFFFFFFFDDk....",
        "...kssskDDDDDDksssk...",
        "...kDDkFFFFFFFFkDDk...",
        "...ksskFFpFFpFFkssk...",
        "..kDDDDDDDDDDDDDDDDk..",
        "..kLLLLssDDDDssLLLLk..",
        ".kDDDDDDDDDDDDDDDDDDk.",
        ".kkkkkkkkkkkkkkkkkkkk.",
        "......................",
        "......................",
        "......................",
        "......................",
        "......................",
        "......................",
        "......................",
        "......................"
    });

    marrowTurret[1] = makeSprite({
        "......kkkkkkkkkk......",
        ".....kDDDDLLDDDDk.....",
        "....kDDppFFppFFDDk....",
        "....kDFFfRRRRfFFDk....",
        "....kDFFfRkkRfFFDk....",
        "...kssFFFpFFpFFFssk...",
        "...kDDFFWWWWWWFFDDk...",
        "...kssFFfFFFFfFFssk...",
        "....kDDFFpFFpFFDDk....",
        "....kssFFFFFFFFsskk...",
        "....kDDFFfFFfFFDDssk..",
        "....kssFFWWWWFFssRRk..",
        "....kDDFFFFFFFFDDkkk..",
        "...kssskDDDDDDksssk...",
        "...kDDkFFFFFFFFkDDk...",
        "...ksskFFpFFpFFkssk...",
        "..kDDDDDDDDDDDDDDDDk..",
        "..kLLLLssDDDDssLLLLk..",
        ".kDDDDDDDDDDDDDDDDDDk.",
        ".kkkkkkkkkkkkkkkkkkkk.",
        "......................",
        "......................",
        "......................",
        "......................",
        "......................",
        "......................",
        "......................",
        "......................"
    });

    // =========================================================================
    // BOSS: CARNAGE-UNIT OMEGA (44x52) - Towering Flesh + Steel Mech
    // =========================================================================
    bossIdle = makeSprite({
        "............kkkk..........kkkk..............",
        "...........kLLLLk........kLLLLk.............",
        "..........kLLDDLLkkkkkkkkLLDDLLk............",
        "..........kDDSSppFFFFFFFFppSSDDk............",
        ".........kSSpFFfFFRRRRRRFFfFFpSSk...........",
        ".........kSpFFkRRRRWkkWRRRRkFFpSk...........",
        ".........kDDfFkRRkkkkkkkkRRkFfDDk...........",
        ".........kDDLLkkWWWWkkWWWWkkLLDDk...........",
        "..........kkDDLLkkkkkkkkkkLLDDkk............",
        ".....kkkkkkkkDDDDFFFFFFFFDDDDkkkkkkkk.......",
        "...kkDDDDDDDDkFFpWWWWWWWWpFFkDDDDDDDDkk.....",
        "..kLLssDDDDDDkFpFWfRRRRfWFpFkDDDDDDssLLk....",
        ".kLLDDkFFFFFFkFFfFRRkkRRfFFFkFFFFFFkDDLLk...",
        ".kDDkFFFFFFFFkFFfFRRRRRRfFFFkFFFFFFFFkDDk...",
        "kssskFFpFFpFFkFFpWWWWWWWWpFFkFFpFFpFFksssk..",
        "kDDkFFfFFFFfFkDDDDFFFFFFFFDDkFFfFFFFfFkDDk..",
        "kLLkFFFFFFFFFkssskFFpFFpFFkssskFFFFFFFFkLLk.",
        "kDDkFFWWWWFFkDDkFFFFFFFFFkDDkFFWWWWFFkDDk...",
        "kssskFFFFFFkssskFFfFFFFfFkssskFFFFFFksssk...",
        ".kDDkDDDDDDkDDkDDDDDDDDDDkDDkDDDDDDkDDk.....",
        ".kLLksssssskLLkssDDDDDDsskLLksssssskLLk.....",
        ".kDDkDDFFDDk..kDDFFppFFDDk..kDDFFDDkDDk.....",
        "..kk.kDDDDk...kssFFFFFFssk...kDDDDk.kk......",
        ".....kssssk...kDDfFFFFfDDk...kssssk.........",
        ".....kLLLLk...kssDDDDDDssk...kLLLLk.........",
        "......kkkk....kDDDDkkDDDDk....kkkk..........",
        ".............kssssk..kssssk.................",
        "............kDDFFDk..kDFFDDk................",
        "............kssFFsk..ksFFssk................",
        "...........kDDDDDDk..kDDDDDDk...............",
        "...........kLLssLLk..kLLssLLk...............",
        "..........kDDDDDDDk..kDDDDDDDk..............",
        "..........kssDDsssk..ksssDDssk..............",
        ".........kDDDDDDDDk..kDDDDDDDDk.............",
        ".........kLLLLLLLLk..kLLLLLLLLk.............",
        "........kDDDDDDDDDk..kDDDDDDDDDk............",
        "........kkkkkkkkkkk..kkkkkkkkkkk............"
    });

    // Telegraph / crouch stance (coiled before leaping!)
    bossTelegraph = makeSprite({
        "............................................",
        "............................................",
        "............................................",
        "............................................",
        "............kkkk..........kkkk..............",
        "...........kYYYYk........kYYYYk.............",
        "..........kYYDDYYkkkkkkkkYYDDYYk............",
        "..........kDDSSppFFFFFFFFppSSDDk............",
        ".........kSSpFFfFFYYYYYYFFfFFpSSk...........",
        ".........kSpFFkYYYYWkkWYYYYkFFpSk...........",
        ".........kDDfFkYYkkkkkkkkYYkFfDDk...........",
        ".........kDDLLkkWWWWkkWWWWkkLLDDk...........",
        ".....kkkkkkkkDDDDFFFFFFFFDDDDkkkkkkkk.......",
        "...kkDDDDDDDDkFFpWWWWWWWWpFFkDDDDDDDDkk.....",
        "..kLLssDDDDDDkFpFWfYYYYfWFpFkDDDDDDssLLk....",
        ".kLLDDkFFFFFFkFFfFYYkkYYfFFFkFFFFFFkDDLLk...",
        ".kDDkFFFFFFFFkFFfFYYYYYYfFFFkFFFFFFFFkDDk...",
        "kssskFFpFFpFFkFFpWWWWWWWWpFFkFFpFFpFFksssk..",
        "kDDkFFfFFFFfFkDDDDFFFFFFFFDDkFFfFFFFfFkDDk..",
        "kLLkFFFFFFFFFkssskFFpFFpFFkssskFFFFFFFFkLLk.",
        "kDDkFFWWWWFFkDDkFFFFFFFFFkDDkFFWWWWFFkDDk...",
        ".kssskDDDDDDkssskDDDDDDDDkssskDDDDDDksssk...",
        "..kDDksssssskDDkssDDDDDDsskDDksssssskDDk....",
        "...kk.kDDFFDDk.kDDFFppFFDDk..kDDFFDDkkk.....",
        "......kssFFssk.kssFFFFFFssk..kssFFssk.......",
        ".....kDDDDDDk..kDDfFFFFfDDk...kDDDDDDk......",
        "....kLLssLLk..kssDDDDDDssk....kLLssLLk......",
        "...kDDDDDDDk.kDDDDk..kDDDDk...kDDDDDDDk.....",
        "...kssDDssskkssDDsk..ksDDssk..kssDDsssk.....",
        "..kDDDDDDDDkDDDDDDk..kDDDDDDk.kDDDDDDDDk....",
        "..kLLLLLLLLkLLLLLLk..kLLLLLLk.kLLLLLLLLk....",
        "..kDDDDDDDDkDDDDDDk..kDDDDDDk.kDDDDDDDDk....",
        "..kkkkkkkkkkkkkkkkk..kkkkkkkkkkkkkkkkkkk....",
        "............................................",
        "............................................",
        "............................................",
        "............................................"
    });

    bossShoot = makeSprite({
        "............kkkk..........kkkk..............",
        "...........kLLLLk........kLLLLk.............",
        "..........kLLDDLLkkkkkkkkLLDDLLk............",
        "..........kDDSSppFFFFFFFFppSSDDk............",
        ".........kSSpFFfFFRRRRRRFFfFFpSSk...........",
        ".........kSpFFkRRRRWkkWRRRRkFFpSk...........",
        ".........kDDfFkRRkkkkkkkkRRkFfDDk...........",
        ".........kDDLLkkWWWWkkWWWWkkLLDDk...........",
        "..........kkDDLLkkkkkkkkkkLLDDkk............",
        ".....kkkkkkkkDDDDFFFFFFFFDDDDkkkkkkkk.......",
        "...kkDDDDDDDDkFFpWWWWWWWWpFFkDDDDDDDDkk.....",
        "..kLLssDDDDDDkFpFWfRRRRfWFpFkDDDDDDssLLk....",
        ".kLLDDkFFFFFFkFFfFRRkkRRfFFFkFFFFFFkDDLLk...",
        ".kDDkFFFFFFFFkFFfFRRRRRRfFFFkFFFFFFFFkDDk...",
        "kssskFFpFFpFFkFFpWWWWWWWWpFFkFFpFFpFFksssk..",
        "kDDkFFfFFFFfFkDDDDFFFFFFFFDDkFFfFFFFfFkDDk..",
        "kLLkFFFFFFFFFkssskFFpFFpFFkssskFFFFFFFFkLLk.",
        "kDDkFFWWWWFFkDDkFFFFFFFFFkDDkFFWWWWFFkDDkkkk",
        "kssskFFFFFFkssskFFfFFFFfFkssskFFFFFkDDLLssRk",
        ".kDDkDDDDDDkDDkDDDDDDDDDDkDDkDDDDDDkDRROOWRk",
        ".kLLksssssskLLkssDDDDDDsskLLksssssskDDLLssRk",
        ".kDDkDDFFDDk..kDDFFppFFDDk..kDDFFDDkkkkkkkkk",
        "..kk.kDDDDk...kssFFFFFFssk...kDDDDk.........",
        ".....kssssk...kDDfFFFFfDDk...kssssk.........",
        ".....kLLLLk...kssDDDDDDssk...kLLLLk.........",
        "......kkkk....kDDDDkkDDDDk....kkkk..........",
        ".............kssssk..kssssk.................",
        "............kDDFFDk..kDFFDDk................",
        "............kssFFsk..ksFFssk................",
        "...........kDDDDDDk..kDDDDDDk...............",
        "...........kLLssLLk..kLLssLLk...............",
        "..........kDDDDDDDk..kDDDDDDDk..............",
        "..........kssDDsssk..ksssDDssk..............",
        ".........kDDDDDDDDk..kDDDDDDDDk.............",
        ".........kLLLLLLLLk..kLLLLLLLLk.............",
        "........kDDDDDDDDDk..kDDDDDDDDDk............",
        "........kkkkkkkkkkk..kkkkkkkkkkk............"
    });

    bossJump = bossIdle;

    // =========================================================================
    // TILES (16x16)
    // =========================================================================
    tileMetal = makeSprite({
        "LLLLLLLLLLLLLLLL",
        "LssssssssssssssD",
        "LsDDDDDDDDDDDDsD",
        "LsDsLLLLLLLLsDsD",
        "LsDsLssssssLsDsD",
        "LsDsLsDDDDsLsDsD",
        "LsDsLsDDDDsLsDsD",
        "LsDsLsDDDDsLsDsD",
        "LsDsLsDDDDsLsDsD",
        "LsDsLsDDDDsLsDsD",
        "LsDsLssssssLsDsD",
        "LsDsDDDDDDDDsDsD",
        "LsDDDDDDDDDDDDsD",
        "LssssssssssssssD",
        "DDDDDDDDDDDDDDDD",
        "kkkkkkkkkkkkkkkk"
    });

    tileGrate = makeSprite({
        "LLLLLLLLLLLLLLLL",
        "ssssssssssssssss",
        "DDkDDkDDkDDkDDkD",
        "DDkDDkDDkDDkDDkD",
        "ssssssssssssssss",
        "kkkkkkkkkkkkkkkk",
        "................",
        "................",
        "................",
        "................",
        "................",
        "................",
        "................",
        "................",
        "................",
        "................"
    });

    tileHazard = makeSprite({
        "YYYYkkkkYYYYkkkk",
        "YYYkkkkYYYYkkkkY",
        "YYkkkkYYYYkkkkYY",
        "YkkkkYYYYkkkkYYY",
        "LLLLLLLLLLLLLLLL",
        "DDDDDDDDDDDDDDDD",
        "sDDDDsDDDDsDDDDs",
        "sDDDDsDDDDsDDDDs",
        "sDDDDsDDDDsDDDDs",
        "sDDDDsDDDDsDDDDs",
        "sDDDDsDDDDsDDDDs",
        "sDDDDsDDDDsDDDDs",
        "DDDDDDDDDDDDDDDD",
        "LLLLLLLLLLLLLLLL",
        "DDDDDDDDDDDDDDDD",
        "kkkkkkkkkkkkkkkk"
    });

    tileFleshWall = makeSprite({
        "kDDDDDDDDDDDDDDk",
        "kDffFFFFFFppFFDk",
        "kDfFFFFFFFpFFpDk",
        "kDffFFFFfFFFFFFk",
        "kDFpFFfFFFFfFFDk",
        "kDFFFFFFFFFFpFDk",
        "kDssDDDDDDDDssDk",
        "kDffFFppFFFFFFDk",
        "kDFFFFFFpFFFfFDk",
        "kDfFFFfFFFFFFFDk",
        "kDFpFFFFfFFpFFDk",
        "kDFFFFFFFffFFFDk",
        "kDffFFFFFFFFfFDk",
        "kDDDDDDDDDDDDDDk",
        "kLLLLLLLLLLLLLLk",
        "kkkkkkkkkkkkkkkk"
    });

    tileBossGate = makeSprite({
        "kDDDDLLLLLLDDDDk",
        "kDDssRRRRRRssDDk",
        "kDsDDLLLLLLDDsDk",
        "kDsDRRRRRRRRsDsD",
        "kDsDDLLLLLLDDsDk",
        "kDDssDDDDDDssDDk",
        "kDDDDLLLLLLDDDDk",
        "kDDssRRRRRRssDDk",
        "kDsDDLLLLLLDDsDk",
        "kDsDRRRRRRRRsDsD",
        "kDsDDLLLLLLDDsDk",
        "kDDssDDDDDDssDDk",
        "kDDDDLLLLLLDDDDk",
        "kDDssRRRRRRssDDk",
        "kDDDDLLLLLLDDDDk",
        "kDDDDDDDDDDDDDDk"
    });

    tileSpike = makeSprite({
        ".......kk.......",
        "......kWWk......",
        "......kLLk......",
        ".....kLLssk.....",
        ".....kLLssk.....",
        "....kLLssDDk....",
        "....kLLssDDk....",
        "...kLLssDDkLL...",
        "...kLLssDDkLLk..",
        "..kLLssDDkkssDk.",
        "..kLLssDDkkssDk.",
        ".kLLssDDk.kssDDk",
        ".kLLssDDk.kssDDk",
        "kLLssDDk..kssDDk",
        "kDDDDDDk..kDDDDk",
        "kkkkkkkkkkkkkkkk"
    });

    // =========================================================================
    // PICKUPS & PROJECTILES
    // =========================================================================
    pickupHealth = makeSprite({
        "..kkkkkkkk..",
        ".kLLLLLLLLk.",
        "kLLWWGGWWLLk",
        "kLWGGGGGGWLk",
        "kLGGGWWGGGLk",
        "kLGWWWWWWGLk",
        "kLGGGWWGGGLk",
        "kLWGGGGGGWLk",
        "kLLWWGGWWLLk",
        ".kDDDDDDDDk.",
        "..kkkkkkkk.."
    });

    pickupEnergy = makeSprite({
        "...kkkkkk...",
        "..kBBBBBBk..",
        ".kBCCCCCCBk.",
        "kBCWWWWWWCBk",
        "kBCWCCCCWCBk",
        "kBCWWWWWWCBk",
        ".kBCCCCCCBk.",
        "..kDDDDDDk..",
        "...kkkkkk..."
    });

    shotPlayer = makeSprite({
        "..kkkkk...",
        ".kCCCCck..",
        "kCWWWWCck.",
        "kCWWWWCck.",
        ".kCCCCck..",
        "..kkkkk..."
    });

    shotCharge = makeSprite({
        "....kkkkkkk.....",
        "..kkCCCCCCCkk...",
        ".kCCWWWWWWWCCk..",
        "kCCWWWWWWWWWCCk.",
        "kCWWWWWWWWWWWCck",
        "kCWWWWWWWWWWWCck",
        "kCCWWWWWWWWWCCk.",
        ".kCCWWWWWWWCCk..",
        "..kkCCCCCCCkk...",
        "....kkkkkkk....."
    });

    shotEnemy = makeSprite({
        "..kkkk..",
        ".kORROk.",
        "kORWWROk",
        "kORWWROk",
        ".kORROk.",
        "..kkkk.."
    });

    shotBoss = makeSprite({
        "...kkkkk...",
        ".kkRRRRRkk.",
        "kRRROOORRRk",
        "kRROWWWORRk",
        "kRROWWWORRk",
        "kRRROOORRRk",
        ".kkRRRRRkk.",
        "...kkkkk..."
    });
}

const SpriteBank& getSprites() {
    static SpriteBank bank;
    static bool loaded = false;
    if (!loaded) {
        bank.loadAll();
        loaded = true;
    }
    return bank;
}

} // namespace bb
