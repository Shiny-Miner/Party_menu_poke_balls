#include "../include/global.h"
#include "../include/constants/items.h"
#include "../include/decompress.h"
#include "../include/pokemon.h"
#include "../include/sprite.h"

#define PMBALL_TAG_POKE         1200
#define PMBALL_TAG_POKE_SMALL   1201

#define PMBALL_TAG_GREAT        1203
#define PMBALL_TAG_SAFARI       1204
#define PMBALL_TAG_ULTRA        1205
#define PMBALL_TAG_MASTER       1206
#define PMBALL_TAG_NET          1207
#define PMBALL_TAG_DIVE         1208
#define PMBALL_TAG_NEST         1209
#define PMBALL_TAG_REPEAT       1210
#define PMBALL_TAG_TIMER        1211
#define PMBALL_TAG_LUXURY       1212
#define PMBALL_TAG_PREMIER      1213

#define PMBALL_SPECIES_NONE     0

#define PMBALL_NO_TILES         0xFFFF  /* GetSpriteTileStartByTag: tag not loaded */
#define PMBALL_NO_PALETTE       0xFF    /* IndexOfSpritePaletteTag: tag not loaded */

enum
{
    PMBALL_POKE,
    PMBALL_GREAT,
    PMBALL_SAFARI,
    PMBALL_ULTRA,
    PMBALL_MASTER,
    PMBALL_NET,
    PMBALL_DIVE,
    PMBALL_NEST,
    PMBALL_REPEAT,
    PMBALL_TIMER,
    PMBALL_LUXURY,
    PMBALL_PREMIER,
    PMBALL_COUNT
};

struct PartyMenuBoxInfoRects;

struct PartyMenuBox
{
    const struct PartyMenuBoxInfoRects *infoRects;
    const u8 *spriteCoords;
    u8 windowId;
    u8 monSpriteId;
    u8 itemSpriteId;
    u8 pokeballSpriteId;
    u8 statusSpriteId;
};

extern const u8 PartyMenuBallPokeTiles[];
extern const u8 PartyMenuBallPokeSmallTiles[];
extern const u8 PartyMenuBallGreatTiles[];
extern const u8 PartyMenuBallSafariTiles[];
extern const u8 PartyMenuBallUltraTiles[];
extern const u8 PartyMenuBallMasterTiles[];
extern const u8 PartyMenuBallNetTiles[];
extern const u8 PartyMenuBallDiveTiles[];
extern const u8 PartyMenuBallNestTiles[];
extern const u8 PartyMenuBallRepeatTiles[];
extern const u8 PartyMenuBallTimerTiles[];
extern const u8 PartyMenuBallLuxuryTiles[];
extern const u8 PartyMenuBallPremierTiles[];

extern const u8 PartyMenuBallPokePal[];
extern const u8 PartyMenuBallMasterPal[];
extern const u8 PartyMenuBallSafariPal[];

static const struct OamData sOamData_PartyBall =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = 0,
    .mosaic = FALSE,
    .bpp = 0,
    .shape = SPRITE_SHAPE(32x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x32),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sAnim_PartyBallClosed[] =
{
    ANIMCMD_FRAME(0, 0),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PartyBallOpen[] =
{
    ANIMCMD_FRAME(16, 0),
    ANIMCMD_END
};

static const union AnimCmd *const sAnimTable_PartyBall[] =
{
    sAnim_PartyBallClosed,
    sAnim_PartyBallOpen,
};

static const struct CompressedSpriteSheet sBallSheets[PMBALL_COUNT] =
{
    [PMBALL_POKE]    = {PartyMenuBallPokeTiles,    0x400, PMBALL_TAG_POKE},
    [PMBALL_GREAT]   = {PartyMenuBallGreatTiles,   0x400, PMBALL_TAG_GREAT},
    [PMBALL_SAFARI]  = {PartyMenuBallSafariTiles,  0x400, PMBALL_TAG_SAFARI},
    [PMBALL_ULTRA]   = {PartyMenuBallUltraTiles,   0x400, PMBALL_TAG_ULTRA},
    [PMBALL_MASTER]  = {PartyMenuBallMasterTiles,  0x400, PMBALL_TAG_MASTER},
    [PMBALL_NET]     = {PartyMenuBallNetTiles,     0x400, PMBALL_TAG_NET},
    [PMBALL_DIVE]    = {PartyMenuBallDiveTiles,    0x400, PMBALL_TAG_DIVE},
    [PMBALL_NEST]    = {PartyMenuBallNestTiles,    0x400, PMBALL_TAG_NEST},
    [PMBALL_REPEAT]  = {PartyMenuBallRepeatTiles,  0x400, PMBALL_TAG_REPEAT},
    [PMBALL_TIMER]   = {PartyMenuBallTimerTiles,   0x400, PMBALL_TAG_TIMER},
    [PMBALL_LUXURY]  = {PartyMenuBallLuxuryTiles,  0x400, PMBALL_TAG_LUXURY},
    [PMBALL_PREMIER] = {PartyMenuBallPremierTiles, 0x400, PMBALL_TAG_PREMIER},
};

static const struct CompressedSpriteSheet sBallSheetSmall =
{
    PartyMenuBallPokeSmallTiles, 0x300, PMBALL_TAG_POKE_SMALL
};

static const struct CompressedSpritePalette sBallPalettes[PMBALL_COUNT] =
{
    [PMBALL_POKE]    = {PartyMenuBallPokePal,   PMBALL_TAG_POKE},
    [PMBALL_GREAT]   = {PartyMenuBallPokePal,   PMBALL_TAG_POKE},
    [PMBALL_SAFARI]  = {PartyMenuBallSafariPal, PMBALL_TAG_SAFARI},
    [PMBALL_ULTRA]   = {PartyMenuBallPokePal,   PMBALL_TAG_POKE},
    [PMBALL_MASTER]  = {PartyMenuBallMasterPal, PMBALL_TAG_MASTER},
    [PMBALL_NET]     = {PartyMenuBallPokePal,   PMBALL_TAG_POKE},
    [PMBALL_DIVE]    = {PartyMenuBallMasterPal, PMBALL_TAG_MASTER},
    [PMBALL_NEST]    = {PartyMenuBallSafariPal, PMBALL_TAG_SAFARI},
    [PMBALL_REPEAT]  = {PartyMenuBallPokePal,   PMBALL_TAG_POKE},
    [PMBALL_TIMER]   = {PartyMenuBallPokePal,   PMBALL_TAG_POKE},
    [PMBALL_LUXURY]  = {PartyMenuBallPokePal,   PMBALL_TAG_POKE},
    [PMBALL_PREMIER] = {PartyMenuBallPokePal,   PMBALL_TAG_POKE},
};

#define PARTY_BALL_TEMPLATE(tileTag_, palTag_)          \
    {                                                   \
        .tileTag = (tileTag_),                          \
        .paletteTag = (palTag_),                        \
        .oam = &sOamData_PartyBall,                     \
        .anims = sAnimTable_PartyBall,                  \
        .images = NULL,                                 \
        .affineAnims = gDummySpriteAffineAnimTable,     \
        .callback = SpriteCallbackDummy,                \
    }

static const struct SpriteTemplate sBallTemplates[PMBALL_COUNT] =
{
    [PMBALL_POKE]    = PARTY_BALL_TEMPLATE(PMBALL_TAG_POKE,    PMBALL_TAG_POKE),
    [PMBALL_GREAT]   = PARTY_BALL_TEMPLATE(PMBALL_TAG_GREAT,   PMBALL_TAG_POKE),
    [PMBALL_SAFARI]  = PARTY_BALL_TEMPLATE(PMBALL_TAG_SAFARI,  PMBALL_TAG_SAFARI),
    [PMBALL_ULTRA]   = PARTY_BALL_TEMPLATE(PMBALL_TAG_ULTRA,   PMBALL_TAG_POKE),
    [PMBALL_MASTER]  = PARTY_BALL_TEMPLATE(PMBALL_TAG_MASTER,  PMBALL_TAG_MASTER),
    [PMBALL_NET]     = PARTY_BALL_TEMPLATE(PMBALL_TAG_NET,     PMBALL_TAG_POKE),
    [PMBALL_DIVE]    = PARTY_BALL_TEMPLATE(PMBALL_TAG_DIVE,    PMBALL_TAG_MASTER),
    [PMBALL_NEST]    = PARTY_BALL_TEMPLATE(PMBALL_TAG_NEST,    PMBALL_TAG_SAFARI),
    [PMBALL_REPEAT]  = PARTY_BALL_TEMPLATE(PMBALL_TAG_REPEAT,  PMBALL_TAG_POKE),
    [PMBALL_TIMER]   = PARTY_BALL_TEMPLATE(PMBALL_TAG_TIMER,   PMBALL_TAG_POKE),
    [PMBALL_LUXURY]  = PARTY_BALL_TEMPLATE(PMBALL_TAG_LUXURY,  PMBALL_TAG_POKE),
    [PMBALL_PREMIER] = PARTY_BALL_TEMPLATE(PMBALL_TAG_PREMIER, PMBALL_TAG_POKE),
};

static const u8 sItemToBallId[ITEM_PREMIER_BALL - ITEM_MASTER_BALL + 1] =
{
    [ITEM_MASTER_BALL  - ITEM_MASTER_BALL] = PMBALL_MASTER,
    [ITEM_ULTRA_BALL   - ITEM_MASTER_BALL] = PMBALL_ULTRA,
    [ITEM_GREAT_BALL   - ITEM_MASTER_BALL] = PMBALL_GREAT,
    [ITEM_POKE_BALL    - ITEM_MASTER_BALL] = PMBALL_POKE,
    [ITEM_SAFARI_BALL  - ITEM_MASTER_BALL] = PMBALL_SAFARI,
    [ITEM_NET_BALL     - ITEM_MASTER_BALL] = PMBALL_NET,
    [ITEM_DIVE_BALL    - ITEM_MASTER_BALL] = PMBALL_DIVE,
    [ITEM_NEST_BALL    - ITEM_MASTER_BALL] = PMBALL_NEST,
    [ITEM_REPEAT_BALL  - ITEM_MASTER_BALL] = PMBALL_REPEAT,
    [ITEM_TIMER_BALL   - ITEM_MASTER_BALL] = PMBALL_TIMER,
    [ITEM_LUXURY_BALL  - ITEM_MASTER_BALL] = PMBALL_LUXURY,
    [ITEM_PREMIER_BALL - ITEM_MASTER_BALL] = PMBALL_PREMIER,
};

static u8 GetPartyBallId(u16 ballItem)
{
    if (ballItem < ITEM_MASTER_BALL || ballItem > ITEM_PREMIER_BALL)
        return PMBALL_POKE;

    return sItemToBallId[ballItem - ITEM_MASTER_BALL];
}

void PartyMenuBalls_LoadGfx(void)
{
    u8 i;
    u8 ballId;

    LoadCompressedSpriteSheet(&sBallSheets[PMBALL_POKE]);
    LoadCompressedSpriteSheet(&sBallSheetSmall);
    LoadCompressedSpritePalette(&sBallPalettes[PMBALL_POKE]);

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES, NULL) == PMBALL_SPECIES_NONE)
            continue;

        ballId = GetPartyBallId(GetMonData(&gPlayerParty[i], MON_DATA_POKEBALL, NULL));

        if (ballId == PMBALL_POKE
         || GetSpriteTileStartByTag(sBallSheets[ballId].tag) != PMBALL_NO_TILES)
            continue;

        LoadCompressedSpriteSheet(&sBallSheets[ballId]);
        if (IndexOfSpritePaletteTag(sBallPalettes[ballId].tag) == PMBALL_NO_PALETTE)
            LoadCompressedSpritePalette(&sBallPalettes[ballId]);
    }
}

void PartyMenuBalls_CreateMonBallSprite(struct Pokemon *mon, struct PartyMenuBox *menuBox)
{
    u8 ballId;

    if (GetMonData(mon, MON_DATA_SPECIES, NULL) == PMBALL_SPECIES_NONE)
        return;

    ballId = GetPartyBallId(GetMonData(mon, MON_DATA_POKEBALL, NULL));

    if (GetSpriteTileStartByTag(sBallSheets[ballId].tag) == PMBALL_NO_TILES
     || IndexOfSpritePaletteTag(sBallPalettes[ballId].tag) == PMBALL_NO_PALETTE)
        ballId = PMBALL_POKE;

    menuBox->pokeballSpriteId = CreateSprite(&sBallTemplates[ballId],
                                             menuBox->spriteCoords[6],
                                             menuBox->spriteCoords[7],
                                             8);
}
