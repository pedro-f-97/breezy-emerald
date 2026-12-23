#include "global.h"
#include "bg.h"
#include "breezy_ui.h"
#include "contest_util.h"
#include "decompress.h"
#include "easy_chat.h"
#include "event_data.h"
#include "frontier_pass.h"
#include "gpu_regs.h"
#include "international_string_util.h"
#include "link.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "money.h"
#include "overworld.h"
#include "palette.h"
#include "pokedex.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "trainer_card.h"
#include "trainer_pokemon_sprites.h"
#include "window.h"
#include "constants/battle_frontier.h"
#include "constants/game_stat.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/trainers.h"
#include "constants/union_room.h"

// Breezy Emerald: the card is a page of the emerald style (see breezy_ui.h). The page and what is over it, the picture
// and the badges, turn over under the top bar

enum {
    WIN_BAR,
    WIN_MSG,
    WIN_FRONT, // both sides of the card share the same tiles, so only one is shown
    WIN_BACK,
    WIN_TRAINER_PIC,
};

enum {
    BG_BAR,
    BG_PAGE,
    BG_EMERALD,
    BG_PICTURES,
};

#define BADGES_PALETTE_ID      3
#define PICTURE_PALETTE_ID     8
#define BACKGROUND_PALETTE_ID  13
#define PAGE_PALETTE_ID        14

// The bar and the pictures share their tiles
#define TILE_BAR               1
#define TILE_MSG               (TILE_BAR + DISPLAY_TILE_WIDTH * 2)
#define TILE_MSG_FRAME         (TILE_MSG + 27 * 4)
#define TILE_BADGES            (TILE_MSG_FRAME + 0x20)
#define TILE_PICTURE           (TILE_BADGES + NUM_BADGES * 4)
#define TILE_PAGE              1  // in the tiles of the page
#define TILE_BACKGROUND        32 // after the end of the page

// Moves the picture and the badges to their place on the page
#define PICTURES_OFFSET_X      4
#define PICTURES_OFFSET_Y      2

#define COLOR_STAR             15

// Coordinates on the page
#define PAGE_HEIGHT            (DISPLAY_HEIGHT - PAGE_TOP)
#define PANEL_Y                2
#define PANEL_BOTTOM           (PAGE_HEIGHT - 1)
#define LEFT_X                 1
#define LEFT_WIDTH             86
#define PICTURE_HEIGHT         100
#define NAME_Y                 (PANEL_Y + PICTURE_HEIGHT + 3)
#define ID_Y                   (NAME_Y + 17)
#define RIGHT_X                (LEFT_X + LEFT_WIDTH + 2)
#define RIGHT_WIDTH            (DISPLAY_WIDTH - 1 - RIGHT_X)
#define INFO_HEIGHT            89
#define STARS_X                (RIGHT_X + 7)
#define STARS_Y                9
#define INFO_ROW_Y(row)        (27 + (row) * 20)
#define INFO_LABEL_X           (RIGHT_X + 6)
#define INFO_LABEL_WIDTH       49
#define INFO_VALUE_RIGHT       (RIGHT_X + RIGHT_WIDTH - 7)
#define BADGES_Y               (PANEL_Y + INFO_HEIGHT + 2)
#define BADGES_COLUMNS         4
#define PHRASE_Y               (BADGES_Y + 9)
#define RECORD_ROW_Y(row)      (6 + (row) * 22)
#define RECORDS_COUNT          6
#define RECORD_NAME_X          10
#define RECORD_VALUE_RIGHT     230

enum {
    INFO_MONEY,
    INFO_POKEDEX,
    INFO_TIME,
};

struct TrainerCardData
{
    u8 mainState;
    u8 drawState;
    bool8 isLink;
    bool8 onBack;
    bool8 isBackDrawn;
    bool8 allowDMACopy;
    u8 timeColonBlinkTimer;
    bool8 timeColonInvisible;
    bool8 timeColonNeedDraw;
    u8 easyChatProfile[TRAINER_CARD_PROFILE_LENGTH][13];
    u8 cardType;
    u8 language;
    u16 blendColor;
    MainCallback callback2;
    struct TrainerCard trainerCard;
};

// EWRAM
EWRAM_DATA struct TrainerCard gTrainerCards[4] = {0};
EWRAM_DATA static struct TrainerCardData *sData = NULL;

//this file's functions
static void VblankCb_TrainerCard(void);
static void HblankCb_TrainerCard(void);
static void BlinkTimeColon(void);
static void CB2_TrainerCard(void);
static void CloseTrainerCard(u8 task);
static bool32 DrawCard(bool32 back);
static void DrawBar(void);
static void DrawTrainerPicture(void);
static void PrintTimeOnCard(void);
static void ShowCard(bool32 back);
static void FlipTrainerCard(void);
static bool8 IsCardFlipTaskActive(void);
static void CB2_InitTrainerCard(void);
static u32 GetCappedGameStat(u8 statId, u32 maxValue);
static bool8 HasAllFrontierSymbols(void);
static u16 GetCaughtMonsCount(void);
static void SetPlayerCardData(struct TrainerCard *, u8);
static void TrainerCard_GenerateCardForPlayer(struct TrainerCard *);
static u8 VersionToCardType(enum GameVersion);
static void InitGpuRegs(void);
static void ResetGpuRegs(void);
static void InitBgsAndWindows(void);
static void InitTrainerCardData(void);
static void Task_DoCardFlipTask(u8);
static bool8 Task_BeginCardFlip(struct Task *task);
static bool8 Task_AnimateCardFlipDown(struct Task *task);
static bool8 Task_DrawFlippedCardSide(struct Task *task);
static bool8 Task_SetCardFlipped(struct Task *task);
static bool8 Task_AnimateCardFlipUp(struct Task *task);
static bool8 Task_EndCardFlip(struct Task *task);

static const u16 sBadges_Pal[] = INCGFX_U16("graphics/trainer_card/badges.png", ".gbapal");
static const u32 sBadges_Gfx[] = INCGFX_U32("graphics/trainer_card/badges.png", ".4bpp.smol");
static const u8 sStars_Gfx[] = INCGFX_U8("graphics/trainer_card/stars.png", ".4bpp");

static const struct BgTemplate sTrainerCardBgTemplates[] =
{
    {
        .bg = BG_BAR,
        .charBaseIndex = 0,
        .mapBaseIndex = 28,
        .priority = 0,
    },
    {
        .bg = BG_PAGE,
        .charBaseIndex = 1,
        .mapBaseIndex = 29,
        .priority = 2,
    },
    {
        .bg = BG_EMERALD,
        .charBaseIndex = 2,
        .mapBaseIndex = 30,
        .priority = 3,
    },
    {
        .bg = BG_PICTURES,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .priority = 1,
    },
};

#define CARD_WINDOW                                 \
{                                                   \
    .bg = BG_PAGE,                                  \
    .tilemapTop = PAGE_TOP / 8,                     \
    .width = DISPLAY_TILE_WIDTH,                    \
    .height = DISPLAY_TILE_HEIGHT - PAGE_TOP / 8,   \
    .paletteNum = PAGE_PALETTE_ID,                  \
    .baseBlock = TILE_PAGE,                         \
}

static const struct WindowTemplate sTrainerCardWindowTemplates[] =
{
    [WIN_BAR] = PAGE_BAR_WINDOW(BG_BAR, PAGE_PALETTE_ID),
    [WIN_MSG] = {
        .bg = BG_BAR,
        .tilemapLeft = 2,
        .tilemapTop = 15,
        .width = 27,
        .height = 4,
        .paletteNum = DLG_WINDOW_PALETTE_NUM,
        .baseBlock = TILE_MSG,
    },
    [WIN_FRONT] = CARD_WINDOW,
    [WIN_BACK] = CARD_WINDOW,
    [WIN_TRAINER_PIC] = {
        .bg = BG_PICTURES,
        .tilemapLeft = 1,
        .tilemapTop = 5,
        .width = 8,
        .height = 8,
        .paletteNum = PICTURE_PALETTE_ID,
        .baseBlock = TILE_PICTURE,
    },
    DUMMY_WIN_TEMPLATE
};

static const u8 sTrainerPicFacilityClass[][GENDER_COUNT] =
{
    [CARD_TYPE_FRLG] =
    {
        [MALE]   = FACILITY_CLASS_RED,
        [FEMALE] = FACILITY_CLASS_LEAF
    },
    [CARD_TYPE_RS] =
    {
        [MALE]   = FACILITY_CLASS_RS_BRENDAN,
        [FEMALE] = FACILITY_CLASS_RS_MAY
    },
    [CARD_TYPE_EMERALD] =
    {
        [MALE]   = FACILITY_CLASS_BRENDAN,
        [FEMALE] = FACILITY_CLASS_MAY
    }
};

static bool8 (*const sTrainerCardFlipTasks[])(struct Task *) =
{
    Task_BeginCardFlip,
    Task_AnimateCardFlipDown,
    Task_DrawFlippedCardSide,
    Task_SetCardFlipped,
    Task_AnimateCardFlipUp,
    Task_EndCardFlip,
};

static void VblankCb_TrainerCard(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    BlinkTimeColon();
    if (sData->allowDMACopy)
        DmaCopy16(3, &gScanlineEffectRegBuffers[0], &gScanlineEffectRegBuffers[1], 0x140);
}

static void HblankCb_TrainerCard(void)
{
    u16 backup;
    u16 bgVOffset;

    backup = REG_IME;
    REG_IME = 0;
    bgVOffset = gScanlineEffectRegBuffers[1][REG_VCOUNT & 0xFF];
    REG_BG1VOFS = bgVOffset;
    REG_BG3VOFS = bgVOffset - PICTURES_OFFSET_Y;
    REG_IME = backup;
}

static void CB2_TrainerCard(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void CloseTrainerCard(u8 taskId)
{
    SetMainCallback2(sData->callback2);
    FreeAllWindowBuffers();
    FREE_AND_SET_NULL(sData);
    DestroyTask(taskId);
}

enum {
    STATE_DRAW_CARD,
    STATE_FADE_IN,
    STATE_WAIT_FADE_IN,
    STATE_HANDLE_INPUT,
    STATE_WAIT_FLIP,
    STATE_WAIT_LINK_PARTNER,
    STATE_CLOSE_CARD_LINK,
    STATE_CLOSE_CARD,
};

static void Task_TrainerCard(u8 taskId)
{
    switch (sData->mainState)
    {
    case STATE_DRAW_CARD:
        if (!IsDma3ManagerBusyWithBgCopy() && DrawCard(FALSE))
        {
            ShowCard(FALSE);
            sData->mainState++;
        }
        break;
    case STATE_FADE_IN:
        if (IsDma3ManagerBusyWithBgCopy())
            break;
        if (gWirelessCommType == 1 && gReceivedRemoteLinkPlayers == TRUE)
        {
            LoadWirelessStatusIndicatorSpriteGfx();
            CreateWirelessStatusIndicatorSprite(DISPLAY_WIDTH - 10, DISPLAY_HEIGHT - 10);
        }
        BlendPalettes(PALETTES_ALL, 16, sData->blendColor);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, sData->blendColor);
        SetVBlankCallback(VblankCb_TrainerCard);
        InitGpuRegs();
        sData->mainState++;
        break;
    case STATE_WAIT_FADE_IN:
        if (!UpdatePaletteFade())
        {
            PlaySE(SE_RG_CARD_OPEN);
            sData->mainState = STATE_HANDLE_INPUT;
        }
        break;
    case STATE_HANDLE_INPUT:
        // Ready for the card to turn over
        if (!sData->isBackDrawn)
            sData->isBackDrawn = DrawCard(TRUE);
        // Blink the : in play time
        if (!sData->onBack && !gReceivedRemoteLinkPlayers && sData->timeColonNeedDraw)
        {
            PrintTimeOnCard();
            CopyWindowRectToVram(WIN_FRONT, COPYWIN_GFX, INFO_VALUE_RIGHT / 8 - 5, INFO_ROW_Y(INFO_TIME) / 8, 7, 3);
            sData->timeColonNeedDraw = FALSE;
        }
        if (JOY_NEW(A_BUTTON))
        {
            FlipTrainerCard();
            PlaySE(SE_RG_CARD_FLIP);
            sData->mainState = STATE_WAIT_FLIP;
        }
        else if (JOY_NEW(B_BUTTON))
        {
            if (gReceivedRemoteLinkPlayers && sData->isLink && InUnionRoom() == TRUE)
            {
                sData->mainState = STATE_WAIT_LINK_PARTNER;
            }
            else
            {
                BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, sData->blendColor);
                sData->mainState = STATE_CLOSE_CARD;
            }
        }
        break;
    case STATE_WAIT_FLIP:
        if (IsCardFlipTaskActive() && Overworld_IsRecvQueueAtMax() != TRUE)
        {
            PlaySE(SE_RG_CARD_OPEN);
            sData->mainState = STATE_HANDLE_INPUT;
        }
        break;
    case STATE_WAIT_LINK_PARTNER:
        SetCloseLinkCallback();
        LoadMessageBoxGfx(WIN_MSG, TILE_MSG_FRAME, BG_PLTT_ID(DLG_WINDOW_PALETTE_NUM));
        DrawDialogFrameWithCustomTileAndPalette(WIN_MSG, TRUE, TILE_MSG_FRAME, DLG_WINDOW_PALETTE_NUM);
        AddTextPrinterParameterized(WIN_MSG, FONT_NORMAL, gText_WaitingTrainerFinishReading, 0, 1, 255, 0);
        CopyWindowToVram(WIN_MSG, COPYWIN_FULL);
        sData->mainState = STATE_CLOSE_CARD_LINK;
        break;
    case STATE_CLOSE_CARD_LINK:
        if (!gReceivedRemoteLinkPlayers)
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, sData->blendColor);
            sData->mainState = STATE_CLOSE_CARD;
        }
        break;
    case STATE_CLOSE_CARD:
        if (!UpdatePaletteFade())
            CloseTrainerCard(taskId);
        break;
    }
}

static void CB2_InitTrainerCard(void)
{
    switch (gMain.state)
    {
    case 0:
        ResetGpuRegs();
        ResetTasks();
        ScanlineEffect_Stop();
        InitTrainerCardData();
        CreateTask(Task_TrainerCard, 0);
        gMain.state++;
        break;
    case 1:
        DmaClear32(3, (void *)OAM, OAM_SIZE);
        DmaClearLarge16(3, (void *)VRAM, VRAM_SIZE, 0x1000);
        gMain.state++;
        break;
    case 2:
        if (!sData->blendColor)
            DmaClear16(3, (void *)PLTT, PLTT_SIZE);
        gMain.state++;
        break;
    case 3:
        ResetSpriteData();
        FreeAllSpritePalettes();
        ResetPaletteFade();
        InitBgsAndWindows();
        gMain.state++;
        break;
    case 4:
        LoadEmeraldBackground(BG_EMERALD, TILE_BACKGROUND, BACKGROUND_PALETTE_ID);
        LoadEmeraldPagePalette(PAGE_PALETTE_ID);
        LoadPalette(&(const u16){RGB(30, 23, 5)}, BG_PLTT_ID(PAGE_PALETTE_ID) + COLOR_STAR, sizeof(u16));
        DecompressDataWithHeaderVram(sBadges_Gfx, (void *)BG_CHAR_ADDR(0) + TILE_OFFSET_4BPP(TILE_BADGES));
        LoadPalette(sBadges_Pal, BG_PLTT_ID(BADGES_PALETTE_ID), PLTT_SIZE_4BPP);
        gMain.state++;
        break;
    case 5:
        DrawTrainerPicture();
        gMain.state++;
        break;
    default:
        SetMainCallback2(CB2_TrainerCard);
        break;
    }
}

static u32 GetCappedGameStat(u8 statId, u32 maxValue)
{
    u32 statValue = GetGameStat(statId);

    return min(maxValue, statValue);
}

static bool8 HasAllFrontierSymbols(void)
{
    u8 i;
    for (i = 0; i < NUM_FRONTIER_FACILITIES; i++)
    {
        if (!FlagGet(FLAG_SYS_TOWER_SILVER + 2 * i) || !FlagGet(FLAG_SYS_TOWER_GOLD + 2 * i))
            return FALSE;
    }
    return TRUE;
}

u32 CountPlayerTrainerStars(void)
{
    u8 stars = 0;

    if (GetGameStat(GAME_STAT_ENTERED_HOF))
        stars++;
    if (HasAllRegionalMons())
        stars++;

    if (IS_FRLG)
    {
        if (HasAllMons())
            stars++;
#if FREE_POKEMON_JUMP == FALSE
        if (gSaveBlock2Ptr->berryPick.berriesPicked >= 200 && gSaveBlock2Ptr->pokeJump.jumpsInRow >= 200)
            stars++;
#endif // FREE_POKEMON_JUMP
    }
    else
    {
        if (CountPlayerMuseumPaintings() >= CONTEST_CATEGORIES_COUNT)
            stars++;
        if (HasAllFrontierSymbols())
            stars++;
    }

    return stars;
}

static void SetPlayerCardData(struct TrainerCard *trainerCard, u8 cardType)
{
    u32 playTime;
    u8 i;

    trainerCard->gender = gSaveBlock2Ptr->playerGender;
    trainerCard->playTimeHours = gSaveBlock2Ptr->playTimeHours;
    trainerCard->playTimeMinutes = gSaveBlock2Ptr->playTimeMinutes;

    playTime = GetGameStat(GAME_STAT_FIRST_HOF_PLAY_TIME);
    if (!GetGameStat(GAME_STAT_ENTERED_HOF))
        playTime = 0;

    trainerCard->hofDebutHours = playTime >> 16;
    trainerCard->hofDebutMinutes = (playTime >> 8) & 0xFF;
    trainerCard->hofDebutSeconds = playTime & 0xFF;
    if ((playTime >> 16) > 999)
    {
        trainerCard->hofDebutHours = 999;
        trainerCard->hofDebutMinutes = 59;
        trainerCard->hofDebutSeconds = 59;
    }

    trainerCard->hasPokedex = FlagGet(FLAG_SYS_POKEDEX_GET);
    trainerCard->caughtAllHoenn = HasAllRegionalMons();
    trainerCard->caughtMonsCount = GetCaughtMonsCount();

    trainerCard->trainerId = (gSaveBlock2Ptr->playerTrainerId[1] << 8) | gSaveBlock2Ptr->playerTrainerId[0];

    trainerCard->linkBattleWins = GetCappedGameStat(GAME_STAT_LINK_BATTLE_WINS, 9999);
    trainerCard->linkBattleLosses = GetCappedGameStat(GAME_STAT_LINK_BATTLE_LOSSES, 9999);

    trainerCard->pokemonTrades = GetCappedGameStat(GAME_STAT_POKEMON_TRADES, 0xFFFF);

    trainerCard->money = GetMoney(&gSaveBlock1Ptr->money);
    trainerCard->stars = CountPlayerTrainerStars();

    for (i = 0; i < TRAINER_CARD_PROFILE_LENGTH; i++)
        trainerCard->easyChatProfile[i] = gSaveBlock1Ptr->easyChatProfile[i];

    StringCopy(trainerCard->playerName, gSaveBlock2Ptr->playerName);

    switch (cardType)
    {
    case CARD_TYPE_EMERALD:
        trainerCard->battleTowerWins = 0;
        trainerCard->battleTowerStraightWins = 0;
        trainerCard->contestsWithFriends = GetCappedGameStat(GAME_STAT_WON_LINK_CONTEST, 999);
        trainerCard->pokeblocksWithFriends = GetCappedGameStat(GAME_STAT_POKEBLOCKS_WITH_FRIENDS, 0xFFFF);
        if (CountPlayerMuseumPaintings() >= CONTEST_CATEGORIES_COUNT)
            trainerCard->hasAllPaintings = TRUE;
        break;
    case CARD_TYPE_FRLG:
        trainerCard->battleTowerWins = 0;
        trainerCard->battleTowerStraightWins = 0;
        trainerCard->contestsWithFriends = 0;
        trainerCard->pokeblocksWithFriends = 0;
        trainerCard->hasAllPaintings = 0;
        trainerCard->linkPoints.berryCrush = GetCappedGameStat(GAME_STAT_PLAYED_BERRY_CRUSH, 0xFFFF);
        trainerCard->unionRoomNum = GetCappedGameStat(GAME_STAT_NUM_UNION_ROOM_BATTLES, 0xFFFF);
        trainerCard->shouldDrawStickers = TRUE;
        trainerCard->stickers[0] = VarGet(VAR_HOF_BRAG_STATE);
        trainerCard->stickers[1] = VarGet(VAR_EGG_BRAG_STATE);
        trainerCard->stickers[2] = VarGet(VAR_LINK_WIN_BRAG_STATE);

        trainerCard->monIconTint = VarGet(VAR_TRAINER_CARD_MON_ICON_TINT_IDX);

        trainerCard->monSpecies[0] = VarGet(VAR_TRAINER_CARD_MON_ICON_1);
        trainerCard->monSpecies[1] = VarGet(VAR_TRAINER_CARD_MON_ICON_2);
        trainerCard->monSpecies[2] = VarGet(VAR_TRAINER_CARD_MON_ICON_3);
        trainerCard->monSpecies[3] = VarGet(VAR_TRAINER_CARD_MON_ICON_4);
        trainerCard->monSpecies[4] = VarGet(VAR_TRAINER_CARD_MON_ICON_5);
        trainerCard->monSpecies[5] = VarGet(VAR_TRAINER_CARD_MON_ICON_6);
        break;
    }
}

static void TrainerCard_GenerateCardForPlayer(struct TrainerCard *trainerCard)
{
    memset(trainerCard, 0, sizeof(struct TrainerCard));
    trainerCard->version = GAME_VERSION;
    SetPlayerCardData(trainerCard, VersionToCardType(GAME_VERSION));

    if (!IS_FRLG)
    {
        trainerCard->hasAllFrontierSymbols = HasAllFrontierSymbols();
        trainerCard->frontierBP = gSaveBlock2Ptr->frontier.cardBattlePoints;
    }

    if (trainerCard->gender == FEMALE)
        trainerCard->unionRoomClass = gUnionRoomFacilityClasses[(trainerCard->trainerId % NUM_UNION_ROOM_CLASSES) + NUM_UNION_ROOM_CLASSES];
    else
        trainerCard->unionRoomClass = gUnionRoomFacilityClasses[trainerCard->trainerId % NUM_UNION_ROOM_CLASSES];

#if IS_FRLG
    trainerCard->monSpecies[0] = VarGet(VAR_TRAINER_CARD_MON_ICON_1);
    trainerCard->monSpecies[1] = VarGet(VAR_TRAINER_CARD_MON_ICON_2);
    trainerCard->monSpecies[2] = VarGet(VAR_TRAINER_CARD_MON_ICON_3);
    trainerCard->monSpecies[3] = VarGet(VAR_TRAINER_CARD_MON_ICON_4);
    trainerCard->monSpecies[4] = VarGet(VAR_TRAINER_CARD_MON_ICON_5);
    trainerCard->monSpecies[5] = VarGet(VAR_TRAINER_CARD_MON_ICON_6);
    trainerCard->monIconTint = VarGet(VAR_TRAINER_CARD_MON_ICON_TINT_IDX);
#endif
}

void TrainerCard_GenerateCardForLinkPlayer(struct TrainerCard *trainerCard)
{
    memset(trainerCard, 0, 0x60);
    trainerCard->version = GAME_VERSION;
    SetPlayerCardData(trainerCard, VersionToCardType(GAME_VERSION));

    if (!IS_FRLG)
    {
        trainerCard->linkHasAllFrontierSymbols = HasAllFrontierSymbols();
        *((u16 *)&trainerCard->linkPoints.frontier) = gSaveBlock2Ptr->frontier.cardBattlePoints;
    }

    if (trainerCard->gender == FEMALE)
        trainerCard->unionRoomClass = gUnionRoomFacilityClasses[(trainerCard->trainerId % NUM_UNION_ROOM_CLASSES) + NUM_UNION_ROOM_CLASSES];
    else
        trainerCard->unionRoomClass = gUnionRoomFacilityClasses[trainerCard->trainerId % NUM_UNION_ROOM_CLASSES];
}

void CopyTrainerCardData(struct TrainerCard *dst, struct TrainerCard *src, u8 gameVersion)
{
    memset(dst, 0, sizeof(struct TrainerCard));
    dst->version = gameVersion;

    switch (VersionToCardType(gameVersion))
    {
    case CARD_TYPE_FRLG:
        memcpy(dst, src, 0x60);
        break;
    case CARD_TYPE_RS:
        memcpy(dst, src, 0x38);
        break;
    case CARD_TYPE_EMERALD:
        memcpy(dst, src, 0x60);
        dst->linkPoints.frontier = 0;
        dst->hasAllFrontierSymbols = src->linkHasAllFrontierSymbols;
        dst->frontierBP = *((u16 *)&src->linkPoints.frontier);
        break;
    }
}

static void InitGpuRegs(void)
{
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    ShowBg(BG_BAR);
    ShowBg(BG_PAGE);
    ShowBg(BG_EMERALD);
    ShowBg(BG_PICTURES);
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG1 | BLDCNT_TGT1_BG3 | BLDCNT_EFFECT_DARKEN);
    SetGpuReg(REG_OFFSET_BLDY, 0);
    if (gReceivedRemoteLinkPlayers)
        EnableInterrupts(INTR_FLAG_VBLANK | INTR_FLAG_HBLANK | INTR_FLAG_VCOUNT | INTR_FLAG_TIMER3 | INTR_FLAG_SERIAL);
    else
        EnableInterrupts(INTR_FLAG_VBLANK | INTR_FLAG_HBLANK);
}

static void ResetGpuRegs(void)
{
    SetVBlankCallback(NULL);
    SetHBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_BG0CNT, 0);
    SetGpuReg(REG_OFFSET_BG1CNT, 0);
    SetGpuReg(REG_OFFSET_BG2CNT, 0);
    SetGpuReg(REG_OFFSET_BG3CNT, 0);
}

static void InitBgsAndWindows(void)
{
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sTrainerCardBgTemplates, ARRAY_COUNT(sTrainerCardBgTemplates));
    for (u32 i = 0; i < ARRAY_COUNT(sTrainerCardBgTemplates); i++)
    {
        ChangeBgX(i, 0, BG_COORD_SET);
        ChangeBgY(i, 0, BG_COORD_SET);
    }
    ChangeBgX(BG_PICTURES, PICTURES_OFFSET_X << 8, BG_COORD_SUB);
    ChangeBgY(BG_PICTURES, PICTURES_OFFSET_Y << 8, BG_COORD_SUB);
    InitWindows(sTrainerCardWindowTemplates);
    DeactivateAllTextPrinters();
}

static void DrawBar(void)
{
    if (sData->onBack)
    {
        StringCopy(gStringVar1, sData->trainerCard.playerName);
        ConvertInternationalString(gStringVar1, sData->language);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1}'s RECORDS"));
        DrawPageBarWithHelp(WIN_BAR, gStringVar4, COMPOUND_STRING("{A_BUTTON}FRONT  {B_BUTTON}EXIT"));
    }
    else
    {
        DrawPageBarWithHelp(WIN_BAR, COMPOUND_STRING("TRAINER CARD"), COMPOUND_STRING("{A_BUTTON}RECORDS  {B_BUTTON}EXIT"));
    }
    PutWindowTilemap(WIN_BAR);
    CopyWindowToVram(WIN_BAR, COPYWIN_FULL);
}

static void DrawPageLine(u32 windowId, u32 x, u32 y, u32 width)
{
    FillWindowPixelRect(windowId, PIXEL_FILL(MENU_COLOR_PALE), x, y, width, 1);
}

static void DrawPicturePanel(void)
{
    DrawPagePanel(WIN_FRONT, LEFT_X, PANEL_Y, LEFT_WIDTH, PANEL_BOTTOM - PANEL_Y);
    DrawPageTrainerBackground(WIN_FRONT, LEFT_X, PANEL_Y, 3, 5, LEFT_WIDTH - 4, PICTURE_HEIGHT);
    DrawPageLine(WIN_FRONT, LEFT_X + 2, PANEL_Y + PICTURE_HEIGHT + 1, LEFT_WIDTH - 4);
}

static void PrintNameAndId(void)
{
    u8 text[32];

    StringCopy(text, sData->trainerCard.playerName);
    ConvertInternationalString(text, sData->language);
    PrintPageText(WIN_FRONT, FONT_NORMAL, text, LEFT_X + 7, NAME_Y);

    ConvertIntToDecimalStringN(StringCopy(text, gText_TrainerCardIDNo), sData->trainerCard.trainerId, STR_CONV_MODE_LEADING_ZEROS, 5);
    PrintInactivePageText(WIN_FRONT, FONT_NARROW, text, LEFT_X + 7, ID_Y, MENU_COLOR_INACTIVE_SHADOW);
}

static void DrawInfoPanel(void)
{
    DrawPagePanel(WIN_FRONT, RIGHT_X, PANEL_Y, RIGHT_WIDTH, INFO_HEIGHT);
    for (u32 i = 0; i < 4; i++)
        BlitBitmapRectToWindow(WIN_FRONT, sStars_Gfx, i < sData->trainerCard.stars ? 0 : 16, 0, 32, 16, STARS_X + i * 13, STARS_Y, 9, 9);
    for (u32 i = 0; i < 3; i++)
        DrawPageLine(WIN_FRONT, RIGHT_X + 4, INFO_ROW_Y(i) - 4, RIGHT_WIDTH - 8);
}

static void PrintInfo(u32 row, const u8 *label, const u8 *value)
{
    DrawPageLabel(WIN_FRONT, FONT_NARROW, label, INFO_LABEL_X, INFO_ROW_Y(row), INFO_LABEL_WIDTH, TRUE);
    PrintPageText(WIN_FRONT, FONT_NORMAL, value, GetStringRightAlignXOffset(FONT_NORMAL, value, INFO_VALUE_RIGHT), INFO_ROW_Y(row));
}

static void PrintInfoOnCard(void)
{
    ConvertIntToDecimalStringN(gStringVar1, sData->trainerCard.money, STR_CONV_MODE_LEFT_ALIGN, MAX_MONEY_DIGITS);
    StringExpandPlaceholders(gStringVar4, gText_PokedollarVar1);
    PrintInfo(INFO_MONEY, gText_TrainerCardMoney, gStringVar4);

    if (sData->trainerCard.hasPokedex)
    {
        ConvertIntToDecimalStringN(gStringVar4, sData->trainerCard.caughtMonsCount, STR_CONV_MODE_LEFT_ALIGN, 4);
        PrintInfo(INFO_POKEDEX, gText_TrainerCardPokedex, gStringVar4);
    }

    PrintInfo(INFO_TIME, gText_TrainerCardTime, gText_EmptyString6);
    PrintTimeOnCard();
}

static void DrawBadgesPanel(void)
{
    DrawPagePanel(WIN_FRONT, RIGHT_X, BADGES_Y, RIGHT_WIDTH, PANEL_BOTTOM - BADGES_Y);
    if (sData->isLink)
    {
        for (u32 i = 0; i < 2; i++)
        {
            u8 *end = StringCopy(gStringVar4, sData->easyChatProfile[i * 2]);

            *end++ = CHAR_SPACE;
            StringCopy(end, sData->easyChatProfile[i * 2 + 1]);
            PrintPageText(WIN_FRONT, FONT_NARROW, gStringVar4, RIGHT_X + 7, PHRASE_Y + i * PAGE_LINE_HEIGHT);
        }
    }
    else
    {
        for (u32 i = 0; i < NUM_BADGES; i++)
        {
            u32 color = FlagGet(FLAG_BADGE01_GET + i) ? MENU_COLOR_SELECTED : MENU_COLOR_PALE;

            FillWindowPixelRect(WIN_FRONT, PIXEL_FILL(color), RIGHT_X + 13 + i % BADGES_COLUMNS * 32, BADGES_Y + 3 + i / BADGES_COLUMNS * 24, 28, 20);
        }
    }
}

static void ShowBadges(void)
{
    for (u32 i = 0; i < NUM_BADGES; i++)
    {
        u32 tile = TILE_BADGES + i * 2;
        u32 x = 13 + i % BADGES_COLUMNS * 4;
        u32 y = 14 + i / BADGES_COLUMNS * 3;

        if (FlagGet(FLAG_BADGE01_GET + i))
        {
            WriteSequenceToBgTilemapBuffer(BG_PICTURES, tile, x, y, 2, 1, BADGES_PALETTE_ID, 1);
            WriteSequenceToBgTilemapBuffer(BG_PICTURES, tile + NUM_BADGES * 2, x, y + 1, 2, 1, BADGES_PALETTE_ID, 1);
        }
    }
}

static void DrawRecord(u32 row, const u8 *name, const u8 *value)
{
    static const u8 sColors[] = {TEXT_COLOR_TRANSPARENT, MENU_COLOR_LABEL, MENU_COLOR_PALE};

    PrintPageText(WIN_BACK, FONT_NORMAL, name, RECORD_NAME_X, RECORD_ROW_Y(row));
    AddTextPrinterParameterized4(WIN_BACK, FONT_NORMAL, GetStringRightAlignXOffset(FONT_NORMAL, value, RECORD_VALUE_RIGHT), RECORD_ROW_Y(row),
                                 0, 0, sColors, TEXT_SKIP_DRAW, value);
    if (row != RECORDS_COUNT - 1)
        DrawPageLine(WIN_BACK, RECORD_NAME_X - 4, RECORD_ROW_Y(row) + 18, DISPLAY_WIDTH - 2 * (RECORD_NAME_X - 4));
}

static void DrawNumberRecord(u32 row, const u8 *name, u32 number)
{
    ConvertIntToDecimalStringN(gStringVar4, number, STR_CONV_MODE_LEFT_ALIGN, 5);
    DrawRecord(row, name, gStringVar4);
}

static void PrintRecordOnCard(u32 row)
{
    struct TrainerCard *card = &sData->trainerCard;

    switch (row)
    {
    case 0:
        if (card->hofDebutHours || card->hofDebutMinutes || card->hofDebutSeconds)
        {
            ConvertIntToDecimalStringN(gStringVar1, card->hofDebutHours, STR_CONV_MODE_LEFT_ALIGN, 3);
            ConvertIntToDecimalStringN(gStringVar2, card->hofDebutMinutes, STR_CONV_MODE_LEADING_ZEROS, 2);
            ConvertIntToDecimalStringN(gStringVar3, card->hofDebutSeconds, STR_CONV_MODE_LEADING_ZEROS, 2);
            StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1}:{STR_VAR_2}:{STR_VAR_3}"));
        }
        else
        {
            StringCopy(gStringVar4, COMPOUND_STRING("---"));
        }
        DrawRecord(row, gText_HallOfFameDebut, gStringVar4);
        break;
    case 1:
        ConvertIntToDecimalStringN(gStringVar1, card->linkBattleWins, STR_CONV_MODE_LEFT_ALIGN, 4);
        ConvertIntToDecimalStringN(gStringVar2, card->linkBattleLosses, STR_CONV_MODE_LEFT_ALIGN, 4);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("W: {STR_VAR_1}   L: {STR_VAR_2}"));
        DrawRecord(row, gText_LinkBattles, gStringVar4);
        break;
    case 2:
        DrawNumberRecord(row, gText_PokemonTrades, card->pokemonTrades);
        break;
    case 3:
        if (sData->cardType == CARD_TYPE_FRLG)
            DrawNumberRecord(row, gText_UnionTradesAndBattles, card->unionRoomNum);
        else
            DrawNumberRecord(row, gText_PokeblocksWithFriends, card->pokeblocksWithFriends);
        break;
    case 4:
        if (sData->cardType == CARD_TYPE_FRLG)
            DrawNumberRecord(row, gText_BerryCrush, card->linkPoints.berryCrush);
        else
            DrawNumberRecord(row, gText_WonContestsWFriends, card->contestsWithFriends);
        break;
    case 5:
        if (sData->cardType == CARD_TYPE_EMERALD)
            DrawNumberRecord(row, gText_BattlePtsWon, card->frontierBP);
        break;
    }
}

// Draws one part of a side of the card for each call. Returns TRUE when finished
static bool32 DrawCard(bool32 back)
{
    u32 state = sData->drawState++;

    if (state == 0)
    {
        FillWindowPixelBuffer(back ? WIN_BACK : WIN_FRONT, PIXEL_FILL(0));
        return FALSE;
    }

    if (back)
    {
        if (state == 1)
        {
            DrawPagePanel(WIN_BACK, LEFT_X, PANEL_Y, DISPLAY_WIDTH - 2 * LEFT_X, PANEL_BOTTOM - PANEL_Y);
            return FALSE;
        }
        if (state - 2 < RECORDS_COUNT)
        {
            PrintRecordOnCard(state - 2);
            return FALSE;
        }
    }
    else
    {
        switch (state)
        {
        case 1:
            DrawPicturePanel();
            return FALSE;
        case 2:
            PrintNameAndId();
            return FALSE;
        case 3:
            DrawInfoPanel();
            return FALSE;
        case 4:
            PrintInfoOnCard();
            return FALSE;
        case 5:
            DrawBadgesPanel();
            return FALSE;
        }
    }

    sData->drawState = 0;
    return TRUE;
}

static void ShowCard(bool32 back)
{
    sData->onBack = back;
    DrawBar();
    PutWindowTilemap(back ? WIN_BACK : WIN_FRONT);
    CopyWindowToVram(back ? WIN_BACK : WIN_FRONT, COPYWIN_FULL);

    FillBgTilemapBufferRect_Palette0(BG_PICTURES, 0, 0, 0, 32, 32);
    if (!back)
    {
        PutWindowTilemap(WIN_TRAINER_PIC);
        if (!sData->isLink)
            ShowBadges();
    }
    CopyBgTilemapBufferToVram(BG_PICTURES);
}

static u16 GetCaughtMonsCount(void)
{
    if (IsNationalPokedexEnabled())
        return GetNationalPokedexCount(FLAG_GET_CAUGHT);
    else
        return GetRegionalPokedexCount(FLAG_GET_CAUGHT);
}

static void PrintTimeOnCard(void)
{
    u32 hours = sData->isLink ? sData->trainerCard.playTimeHours : gSaveBlock2Ptr->playTimeHours;
    u32 minutes = sData->isLink ? sData->trainerCard.playTimeMinutes : gSaveBlock2Ptr->playTimeMinutes;
    u32 y = INFO_ROW_Y(INFO_TIME);
    u32 x = INFO_VALUE_RIGHT;

    FillWindowPixelRect(WIN_FRONT, PIXEL_FILL(MENU_COLOR_PANEL), INFO_VALUE_RIGHT - 36, y, 36, PAGE_LINE_HEIGHT);
    ConvertIntToDecimalStringN(gStringVar4, min(minutes, 59), STR_CONV_MODE_LEADING_ZEROS, 2);
    x -= GetStringWidth(FONT_NORMAL, gStringVar4, 0);
    PrintPageText(WIN_FRONT, FONT_NORMAL, gStringVar4, x, y);
    x -= GetStringWidth(FONT_NORMAL, gText_Colon2, 0);
    if (!sData->timeColonInvisible)
        PrintPageText(WIN_FRONT, FONT_NORMAL, gText_Colon2, x, y);
    ConvertIntToDecimalStringN(gStringVar4, min(hours, 999), STR_CONV_MODE_LEFT_ALIGN, 3);
    x -= GetStringWidth(FONT_NORMAL, gStringVar4, 0);
    PrintPageText(WIN_FRONT, FONT_NORMAL, gStringVar4, x, y);
}

static void BlinkTimeColon(void)
{
    if (++sData->timeColonBlinkTimer > 60)
    {
        sData->timeColonBlinkTimer = 0;
        sData->timeColonInvisible ^= 1;
        sData->timeColonNeedDraw = TRUE;
    }
}

u8 GetTrainerCardStars(u8 cardId)
{
    struct TrainerCard *trainerCards = gTrainerCards;
    return trainerCards[cardId].stars;
}

#define tFlipState data[0]
#define tInset     data[1]

static void FlipTrainerCard(void)
{
    u8 taskId = CreateTask(Task_DoCardFlipTask, 0);
    Task_DoCardFlipTask(taskId);
    SetHBlankCallback(HblankCb_TrainerCard);
}

static bool8 IsCardFlipTaskActive(void)
{
    if (FindTaskIdByFunc(Task_DoCardFlipTask) == TASK_NONE)
        return TRUE;
    else
        return FALSE;
}

static void Task_DoCardFlipTask(u8 taskId)
{
    while (sTrainerCardFlipTasks[gTasks[taskId].tFlipState](&gTasks[taskId]))
        ;
}

static bool8 Task_BeginCardFlip(struct Task *task)
{
    ScanlineEffect_Stop();
    ScanlineEffect_Clear();
    task->tFlipState++;
    return FALSE;
}

#define MAX_FLIP_INSET (PAGE_HEIGHT / 2 - 1)

// Squeezes the page to its middle, by inset pixels on its top and bottom
static void SqueezeCard(u32 inset)
{
    u32 top = PAGE_TOP + inset;
    u32 height = PAGE_HEIGHT - inset * 2;
    u32 step = (PAGE_HEIGHT << 8) / height;

    sData->allowDMACopy = FALSE;
    for (u32 i = 0; i < DISPLAY_HEIGHT; i++)
    {
        u32 row = i - top;

        if (row < height)
            gScanlineEffectRegBuffers[0][i] = PAGE_TOP + ((row * step) >> 8) - i;
        else
            gScanlineEffectRegBuffers[0][i] = DISPLAY_HEIGHT + 32 - i; // an empty row
    }
    SetGpuReg(REG_OFFSET_BLDY, inset * 10 / MAX_FLIP_INSET);
    sData->allowDMACopy = TRUE;
}

static bool8 Task_AnimateCardFlipDown(struct Task *task)
{
    task->tInset = min(task->tInset + 7, MAX_FLIP_INSET);
    SqueezeCard(task->tInset);
    if (task->tInset == MAX_FLIP_INSET)
        task->tFlipState++;
    return FALSE;
}

static bool8 Task_DrawFlippedCardSide(struct Task *task)
{
    if (Overworld_IsRecvQueueAtMax() == TRUE)
        return FALSE;
    if (!sData->isBackDrawn)
        sData->isBackDrawn = DrawCard(TRUE);
    if (sData->isBackDrawn)
    {
        ShowCard(!sData->onBack);
        PlaySE(SE_RG_CARD_FLIPPING);
        task->tFlipState++;
    }
    return FALSE;
}

static bool8 Task_SetCardFlipped(struct Task *task)
{
    if (!IsDma3ManagerBusyWithBgCopy())
        task->tFlipState++;
    return FALSE;
}

static bool8 Task_AnimateCardFlipUp(struct Task *task)
{
    task->tInset = max(task->tInset - 5, 0);
    SqueezeCard(task->tInset);
    if (task->tInset == 0)
        task->tFlipState++;
    return FALSE;
}

static bool8 Task_EndCardFlip(struct Task *task)
{
    SetHBlankCallback(NULL);
    DestroyTask(FindTaskIdByFunc(Task_DoCardFlipTask));
    return FALSE;
}

void ShowPlayerTrainerCard(void (*callback)(void))
{
    sData = AllocZeroed(sizeof(*sData));
    sData->callback2 = callback;
    if (callback == CB2_ReshowFrontierPass)
        sData->blendColor = RGB_WHITE;
    else
        sData->blendColor = RGB_BLACK;

    if (InUnionRoom() == TRUE)
        sData->isLink = TRUE;
    else
        sData->isLink = FALSE;

    sData->language = GAME_LANGUAGE;
    TrainerCard_GenerateCardForPlayer(&sData->trainerCard);
    SetMainCallback2(CB2_InitTrainerCard);
}

void ShowTrainerCardInLink(u8 cardId, void (*callback)(void))
{
    sData = AllocZeroed(sizeof(*sData));
    sData->callback2 = callback;
    sData->isLink = TRUE;
    sData->trainerCard = gTrainerCards[cardId];
    sData->language = gLinkPlayers[cardId].language;
    SetMainCallback2(CB2_InitTrainerCard);
}

static void InitTrainerCardData(void)
{
    sData->timeColonBlinkTimer = gSaveBlock2Ptr->playTimeVBlanks;
    sData->cardType = VersionToCardType(sData->trainerCard.version);
    for (u32 i = 0; i < TRAINER_CARD_PROFILE_LENGTH; i++)
        CopyEasyChatWord(sData->easyChatProfile[i], sData->trainerCard.easyChatProfile[i]);
}

static u8 VersionToCardType(enum GameVersion version)
{
    if (version == VERSION_FIRE_RED || version == VERSION_LEAF_GREEN)
        return CARD_TYPE_FRLG;
    else if (version == VERSION_EMERALD)
        return CARD_TYPE_EMERALD;
    else
        return CARD_TYPE_RS;
}

static void DrawTrainerPicture(void)
{
    u32 facilityClass = sTrainerPicFacilityClass[sData->cardType][sData->trainerCard.gender];

    if (InUnionRoom() == TRUE && gReceivedRemoteLinkPlayers)
        facilityClass = sData->trainerCard.unionRoomClass;
    FillWindowPixelBuffer(WIN_TRAINER_PIC, PIXEL_FILL(0));
    CreateTrainerCardTrainerPicSprite(FacilityClassToPicIndex(facilityClass), TRUE, 0, 0, PICTURE_PALETTE_ID, WIN_TRAINER_PIC);
    CopyWindowToVram(WIN_TRAINER_PIC, COPYWIN_GFX);
}
