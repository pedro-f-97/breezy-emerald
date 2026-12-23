#include "global.h"
#include "battle_anim.h"
#include "battle_pyramid.h"
#include "bg.h"
#include "breezy_ui.h"
#include "decompress.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "frontier_pass.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "menu_helpers.h"
#include "overworld.h"
#include "palette.h"
#include "recorded_battle.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "trainer_card.h"
#include "window.h"
#include "constants/battle_frontier.h"
#include "constants/event_object_movement.h"
#include "constants/region_map_sections.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Breezy Emerald: the pass and the map of the Battle Frontier are two pages of the emerald style (see breezy_ui.h).
// The areas of the pass are chosen with the D-pad

enum {
    WIN_BAR,
    WIN_PAGE,
};

enum {
    BG_PAGE,
    BG_EMERALD,
    BG_MAP, // the picture of the map, over the page
};

#define MAP_PALETTE_ID         1
#define BACKGROUND_PALETTE_ID  13
#define PAGE_PALETTE_ID        14

enum {
    AREA_MAP,
    AREA_CARD,
    AREA_SYMBOLS,
    AREA_RECORD = AREA_SYMBOLS + NUM_FRONTIER_FACILITIES,
    AREA_POINTS,
};

enum {
    TAG_MAP_INDICATOR,
    TAG_MEDAL_SILVER,
    TAG_MEDAL_GOLD,
    TAG_HEAD_MALE,
    TAG_HEAD_FEMALE,
};

// Coordinates on the page
#define LEFT_X                1
#define LEFT_WIDTH            118
#define RIGHT_X               (LEFT_X + LEFT_WIDTH + 2)
#define RIGHT_WIDTH           (DISPLAY_WIDTH - 1 - RIGHT_X)
#define FULL_WIDTH            (DISPLAY_WIDTH - 2 * LEFT_X)
#define PICTURES_Y            2
#define PICTURES_HEIGHT       69
#define SMALL_MAP_X           17
#define SMALL_MAP_Y           (PICTURES_Y + 11)
#define SMALL_MAP_WIDTH       86
#define SMALL_MAP_HEIGHT      47
#define SMALL_CARD_X          (RIGHT_X + 15)
#define SMALL_CARD_Y          (PICTURES_Y + 10)
#define SMALL_CARD_WIDTH      88
#define SMALL_CARD_HEIGHT     49
#define SYMBOLS_Y             (PICTURES_Y + PICTURES_HEIGHT + 2)
#define SYMBOLS_HEIGHT        27
#define SYMBOL_X(facility)    (13 + (facility) * 32)
#define SYMBOL_Y              (SYMBOLS_Y + 5)
#define RECORD_Y              (SYMBOLS_Y + SYMBOLS_HEIGHT + 2)
#define RECORD_HEIGHT         21
#define PASS_TEXT_Y           (RECORD_Y + RECORD_HEIGHT + 2)
#define PASS_TEXT_HEIGHT      18

#define MAP_PANEL_WIDTH       140
#define MAP_PANEL_HEIGHT      101
#define MAP_X                 7
#define MAP_Y                 9
#define MAP_WIDTH             128
#define MAP_HEIGHT            72
#define MAP_SYMBOL_X          10
#define MAP_SYMBOL_Y          84
#define NAMES_X               (LEFT_X + MAP_PANEL_WIDTH + 2)
#define NAMES_WIDTH           (DISPLAY_WIDTH - 1 - NAMES_X)
#define NAME_Y(facility)      (5 + (facility) * 13)
#define MAP_TEXT_Y            (PICTURES_Y + MAP_PANEL_HEIGHT + 2)
#define MAP_TEXT_HEIGHT       38

struct FrontierPassData
{
    MainCallback callback;
    MainCallback nextCallback; // after the fade out
    struct Sprite *indicatorSprite;
    struct Sprite *symbolSprite;
    u16 battlePoints;
    u8 area;
    u8 facility; // chosen on the map
    bool8 onMap;
    bool8 hasBattleRecord;
    u8 symbols[NUM_FRONTIER_FACILITIES]; // 0: no symbol, 1: silver, 2: gold
};

static EWRAM_DATA struct FrontierPassData *sPassData = NULL;
static EWRAM_DATA MainCallback sSavedCallback = NULL; // while a recorded battle is shown

static void CB2_InitFrontierPass(void);
static void CB2_FrontierPass(void);
static void InitPage(void);
static void ShowPage(void);
static void DrawPass(void);
static void DrawMap(void);
static void Task_FrontierPass(u8 taskId);
static void Task_FrontierMap(u8 taskId);

static const u8 sSmallCard_Gfx[]   = INCGFX_U8("graphics/frontier_pass/small_card.png", ".4bpp");
static const u32 sSmallMap_Gfx[]   = INCGFX_U32("graphics/frontier_pass/small_map.png", ".4bpp.smol");
static const u32 sMap_Gfx[]        = INCGFX_U32("graphics/frontier_pass/map.png", ".4bpp.smol");
static const u16 sMap_Pal[]        = INCGFX_U16("graphics/frontier_pass/map.png", ".gbapal");
static const u32 sMapCursor_Gfx[]  = INCGFX_U32("graphics/frontier_pass/map_cursor.png", ".4bpp.smol");
static const u16 sMapCursor_Pal[]  = INCGFX_U16("graphics/frontier_pass/map_cursor.png", ".gbapal");
static const u32 sMedals_Gfx[]     = INCGFX_U32("graphics/frontier_pass/medals.png", ".4bpp.smol");
static const u16 sMedalSilver_Pal[] = INCGFX_U16("graphics/frontier_pass/silver.pal", ".gbapal");
static const u16 sMedalGold_Pal[]  = INCGFX_U16("graphics/frontier_pass/gold.pal", ".gbapal");
static const u32 sHeads_Gfx[]      = INCGFX_U32("graphics/frontier_pass/map_heads.png", ".4bpp.smol");
static const u16 sMaleHead_Pal[]   = INCGFX_U16("graphics/frontier_pass/map_heads.png", ".gbapal");
static const u16 sFemaleHead_Pal[] = INCGFX_U16("graphics/frontier_pass/map_heads_female.pal", ".gbapal");

static const struct BgTemplate sBgTemplates[] =
{
    { .bg = BG_PAGE, .charBaseIndex = 0, .mapBaseIndex = 29, .priority = 1 },
    { .bg = BG_EMERALD, .charBaseIndex = 2, .mapBaseIndex = 30, .priority = 2 },
    { .bg = BG_MAP, .charBaseIndex = 3, .mapBaseIndex = 31, .priority = 0 },
};

static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_BAR] = PAGE_BAR_WINDOW(BG_PAGE, PAGE_PALETTE_ID),
    [WIN_PAGE] = PAGE_WINDOW(BG_PAGE, PAGE_PALETTE_ID),
    DUMMY_WIN_TEMPLATE
};

static const struct CompressedSpriteSheet sMapIndicatorSpriteSheet = {sMapCursor_Gfx, 0x400, TAG_MAP_INDICATOR};
static const struct CompressedSpriteSheet sMedalsSpriteSheet = {sMedals_Gfx, NUM_FRONTIER_FACILITIES * 0x80, TAG_MEDAL_SILVER};
static const struct CompressedSpriteSheet sHeadsSpriteSheet = {sHeads_Gfx, 0x100, TAG_HEAD_MALE};

static const struct SpritePalette sSpritePalettes[] =
{
    {sMapCursor_Pal,   TAG_MAP_INDICATOR},
    {sMedalSilver_Pal, TAG_MEDAL_SILVER},
    {sMedalGold_Pal,   TAG_MEDAL_GOLD},
    {sMaleHead_Pal,    TAG_HEAD_MALE},
    {sFemaleHead_Pal,  TAG_HEAD_FEMALE},
    {}
};

enum {
    MAP_INDICATOR_RECTANGLE,
    MAP_INDICATOR_SQUARE,
};

static const union AnimCmd sAnim_MapIndicator_Rectangle[] =
{
    ANIMCMD_FRAME(0, 45),
    ANIMCMD_FRAME(8, 45),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd sAnim_MapIndicator_Square[] =
{
    ANIMCMD_FRAME(16, 45),
    ANIMCMD_FRAME(24, 45),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd *const sAnims_MapIndicator[] =
{
    [MAP_INDICATOR_RECTANGLE] = sAnim_MapIndicator_Rectangle,
    [MAP_INDICATOR_SQUARE]    = sAnim_MapIndicator_Square
};

static const struct SpriteTemplate sSpriteTemplate_MapIndicator =
{
    .tileTag = TAG_MAP_INDICATOR,
    .paletteTag = TAG_MAP_INDICATOR,
    .oam = &gOamData_AffineOff_ObjNormal_32x16,
    .anims = sAnims_MapIndicator,
};

static const struct SpriteTemplate sSpriteTemplate_Medal =
{
    .tileTag = TAG_MEDAL_SILVER,
    .paletteTag = TAG_MEDAL_SILVER,
    .oam = &gOamData_AffineOff_ObjNormal_16x16,
};

static const struct SpriteTemplate sSpriteTemplate_PlayerHead =
{
    .tileTag = TAG_HEAD_MALE,
    .paletteTag = TAG_HEAD_MALE,
    .oam = &gOamData_AffineOff_ObjNormal_16x16,
};

struct
{
    const u8 *name;
    const u8 *symbol;
    const u8 *description;
    u8 x; // center of the building on the map, in pixels
    u8 y;
    u8 indicator;
} static const sFacilities[NUM_FRONTIER_FACILITIES] =
{
    [FRONTIER_FACILITY_TOWER]   = {gText_BattleTower3,   COMPOUND_STRING("ABILITY SYMBOL"),   gText_BattleTowerDesc,    73,  8, MAP_INDICATOR_SQUARE},
    [FRONTIER_FACILITY_DOME]    = {gText_BattleDome2,    COMPOUND_STRING("TACTICS SYMBOL"),   gText_BattleDomeDesc,     17, 10, MAP_INDICATOR_SQUARE},
    [FRONTIER_FACILITY_PALACE]  = {gText_BattlePalace2,  COMPOUND_STRING("SPIRITS SYMBOL"),   gText_BattlePalaceDesc,  104, 54, MAP_INDICATOR_RECTANGLE},
    [FRONTIER_FACILITY_ARENA]   = {gText_BattleArena2,   COMPOUND_STRING("GUTS SYMBOL"),      gText_BattleArenaDesc,    98, 27, MAP_INDICATOR_RECTANGLE},
    [FRONTIER_FACILITY_FACTORY] = {gText_BattleFactory2, COMPOUND_STRING("KNOWLEDGE SYMBOL"), gText_BattleFactoryDesc,   9, 35, MAP_INDICATOR_RECTANGLE},
    [FRONTIER_FACILITY_PIKE]    = {gText_BattlePike2,    COMPOUND_STRING("LUCK SYMBOL"),      gText_BattlePikeDesc,     41, 25, MAP_INDICATOR_SQUARE},
    [FRONTIER_FACILITY_PYRAMID] = {gText_BattlePyramid2, COMPOUND_STRING("BRAVE SYMBOL"),     gText_BattlePyramidDesc, 118,  9, MAP_INDICATOR_SQUARE},
};

static bool32 IsPlayerInFrontier(void)
{
    mapsec_u8_t mapSec = GetCurrentRegionMapSectionId();

    return mapSec == MAPSEC_BATTLE_FRONTIER || mapSec == MAPSEC_ARTISAN_CAVE;
}

static void AllocateFrontierPassData(MainCallback callback)
{
    sPassData = AllocZeroed(sizeof(*sPassData));
    sPassData->callback = callback;
    sPassData->area = IsPlayerInFrontier() ? AREA_MAP : AREA_CARD;
    sPassData->battlePoints = gSaveBlock2Ptr->frontier.battlePoints;
    sPassData->hasBattleRecord = CanCopyRecordedBattleSaveData();
    for (u32 i = 0; i < NUM_FRONTIER_FACILITIES; i++)
        sPassData->symbols[i] = FlagGet(FLAG_SYS_TOWER_SILVER + i * 2) + FlagGet(FLAG_SYS_TOWER_GOLD + i * 2);
}

void ShowFrontierPass(MainCallback callback)
{
    AllocateFrontierPassData(callback);
    SetMainCallback2(CB2_InitFrontierPass);
}

static void CB2_LeaveFrontierPass(void)
{
    SetMainCallback2(sPassData->callback);
    FREE_AND_SET_NULL(sPassData);
}

static void CB2_ShowTrainerCard(void)
{
    ShowPlayerTrainerCard(CB2_InitFrontierPass);
}

static void CB2_ReturnFromRecord(void)
{
    AllocateFrontierPassData(sSavedCallback);
    sPassData->area = AREA_RECORD;
    switch (CurrentBattlePyramidLocation())
    {
    case PYRAMID_LOCATION_FLOOR:
        PlayBGM(MUS_B_PYRAMID);
        break;
    case PYRAMID_LOCATION_TOP:
        PlayBGM(MUS_B_PYRAMID_TOP);
        break;
    default:
        Overworld_PlaySpecialMapMusic();
        break;
    }

    SetMainCallback2(CB2_InitFrontierPass);
}

static void CB2_ShowRecord(void)
{
    sSavedCallback = sPassData->callback;
    FREE_AND_SET_NULL(sPassData);
    PlayRecordedBattle(CB2_ReturnFromRecord);
}

static void VBlankCB_FrontierPass(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_FrontierPass(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void CB2_InitFrontierPass(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankHBlankCallbacksToNull();
        ScanlineEffect_Stop();
        ResetVramOamAndBgCntRegs();
        ResetTasks();
        ResetSpriteData();
        FreeAllSpritePalettes();
        ResetPaletteFade();
        InitPage();
        gMain.state++;
        break;
    case 1:
        if (sPassData->onMap)
            DrawMap();
        else
            DrawPass();
        CopyWindowToVram(WIN_BAR, COPYWIN_FULL);
        CopyWindowToVram(WIN_PAGE, COPYWIN_FULL);
        gMain.state++;
        break;
    default:
        if (IsDma3ManagerBusyWithBgCopy())
            break;
        ShowPage();
        CreateTask(sPassData->onMap ? Task_FrontierMap : Task_FrontierPass, 0);
        SetMainCallback2(CB2_FrontierPass);
        break;
    }
}

static void InitPage(void)
{
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
    ResetAllBgsCoordinates();
    LoadEmeraldBackground(BG_EMERALD, 0, BACKGROUND_PALETTE_ID);
    LoadEmeraldPagePalette(PAGE_PALETTE_ID);
    InitWindows(sWindowTemplates);
    DeactivateAllTextPrinters();
    PutWindowTilemap(WIN_BAR);
    PutWindowTilemap(WIN_PAGE);
    FillWindowPixelBuffer(WIN_PAGE, PIXEL_FILL(0));
    LoadSpritePalettes(sSpritePalettes);
    LoadCompressedSpriteSheet(&sMedalsSpriteSheet);
}

static void ShowPage(void)
{
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    ShowBg(BG_PAGE);
    ShowBg(BG_EMERALD);
    ShowBg(BG_MAP);
    BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    SetVBlankCallback(VBlankCB_FrontierPass);
}

static void Task_ClosePage(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    DestroyTask(taskId);
    FreeAllWindowBuffers();
    SetMainCallback2(sPassData->nextCallback);
}

static void ClosePage(u8 taskId, MainCallback nextCallback)
{
    sPassData->nextCallback = nextCallback;
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_ClosePage;
}

// A picture of the map with a thin outline, at x, y of the page. Writes directly to VRAM
static void DrawMapPicture(const u32 *gfx, u32 x, u32 y, u32 width, u32 height)
{
    u16 *tilemap = (u16 *)BG_SCREEN_ADDR(GetBgAttribute(BG_MAP, BG_ATTR_MAPBASEINDEX));
    u32 tile = 1;

    FillWindowPixelRect(WIN_PAGE, PIXEL_FILL(MENU_COLOR_OUTLINE), x - 1, y - 1, width + 2, height + 2);
    DecompressDataWithHeaderVram(gfx, (u8 *)BG_CHAR_ADDR(GetBgAttribute(BG_MAP, BG_ATTR_CHARBASEINDEX)) + TILE_SIZE_4BPP);
    LoadPalette(sMap_Pal, BG_PLTT_ID(MAP_PALETTE_ID), PLTT_SIZE_4BPP);
    for (u32 row = 0; row < (height + 7) / 8; row++)
    {
        for (u32 column = 0; column < (width + 7) / 8; column++)
            tilemap[row * 32 + column] = tile++ | (MAP_PALETTE_ID << 12);
    }
    ChangeBgX(BG_MAP, -(x << 8), BG_COORD_SET);
    ChangeBgY(BG_MAP, -((y + PAGE_TOP) << 8), BG_COORD_SET);
}

static void SetMedal(struct Sprite *sprite, u32 facility)
{
    u32 symbol = sPassData->symbols[facility];

    sprite->invisible = (symbol == 0);
    sprite->oam.tileNum = sprite->sheetTileStart + facility * 4;
    sprite->oam.paletteNum = IndexOfSpritePaletteTag(symbol == 2 ? TAG_MEDAL_GOLD : TAG_MEDAL_SILVER);
}

// x, y are those of the page
static struct Sprite *CreateMedal(u32 facility, u32 x, u32 y)
{
    struct Sprite *sprite = &gSprites[CreateSprite(&sSpriteTemplate_Medal, x + 8, y + PAGE_TOP + 8, 0)];

    sprite->oam.priority = 0;
    SetMedal(sprite, facility);
    return sprite;
}

// Shown in place of the medal of a symbol not earned yet
static void DrawEmptyMedal(u32 x, u32 y)
{
    static const u8 sMargins[] = {5, 3, 2, 2, 1, 1, 1, 1, 1, 1, 2, 2, 3, 5};

    for (u32 i = 0; i < ARRAY_COUNT(sMargins); i++)
        FillWindowPixelRect(WIN_PAGE, PIXEL_FILL(MENU_COLOR_PALE), x + sMargins[i], y + 1 + i, 16 - sMargins[i] * 2, 1);
}

static void DrawArrow(u32 x, u32 y)
{
    for (u32 i = 0; i < 5; i++)
        FillWindowPixelRect(WIN_PAGE, PIXEL_FILL(MENU_COLOR_TEXT), x + i, y + i, 1, 9 - i * 2);
}

static void DrawSelection(u32 x, u32 y, u32 width, u32 height, bool32 selected)
{
    FillWindowPixelRect(WIN_PAGE, selected ? PIXEL_FILL(MENU_COLOR_SELECTED) : PIXEL_FILL(MENU_COLOR_PANEL), x, y, width, height);
}

static void DrawArea(u32 area)
{
    static const u8 sPointsColors[] = {TEXT_COLOR_TRANSPARENT, MENU_COLOR_LABEL, MENU_COLOR_PALE};
    bool32 selected = (sPassData->area == area);
    u8 text[8];

    switch (area)
    {
    case AREA_MAP:
        DrawSelection(LEFT_X + 3, PICTURES_Y + 3, LEFT_WIDTH - 6, PICTURES_HEIGHT - 6, selected);
        FillWindowPixelRect(WIN_PAGE, PIXEL_FILL(MENU_COLOR_OUTLINE), SMALL_MAP_X - 1, SMALL_MAP_Y - 1, SMALL_MAP_WIDTH + 2, SMALL_MAP_HEIGHT + 2);
        break;
    case AREA_CARD:
        DrawSelection(RIGHT_X + 3, PICTURES_Y + 3, RIGHT_WIDTH - 6, PICTURES_HEIGHT - 6, selected);
        BlitBitmapToWindow(WIN_PAGE, sSmallCard_Gfx, SMALL_CARD_X, SMALL_CARD_Y, SMALL_CARD_WIDTH, SMALL_CARD_HEIGHT);
        break;
    case AREA_RECORD:
        DrawSelection(LEFT_X + 3, RECORD_Y + 3, LEFT_WIDTH - 6, RECORD_HEIGHT - 6, selected);
        if (selected)
            DrawArrow(LEFT_X + 6, RECORD_Y + 6);
        if (sPassData->hasBattleRecord)
            PrintPageText(WIN_PAGE, FONT_NORMAL, gText_BattleRecord, LEFT_X + 16, RECORD_Y + 2);
        else
            PrintInactivePageText(WIN_PAGE, FONT_NORMAL, gText_BattleRecord, LEFT_X + 16, RECORD_Y + 2, MENU_COLOR_PALE);
        break;
    case AREA_POINTS:
        DrawSelection(RIGHT_X + 3, RECORD_Y + 3, RIGHT_WIDTH - 6, RECORD_HEIGHT - 6, selected);
        PrintPageText(WIN_PAGE, FONT_NORMAL, gText_BattlePoints, RIGHT_X + 6, RECORD_Y + 2);
        ConvertIntToDecimalStringN(text, sPassData->battlePoints, STR_CONV_MODE_LEFT_ALIGN, 5);
        AddTextPrinterParameterized4(WIN_PAGE, FONT_NORMAL, RIGHT_X + RIGHT_WIDTH - 6 - GetStringWidth(FONT_NORMAL, text, 0),
                                     RECORD_Y + 2, 0, 0, sPointsColors, TEXT_SKIP_DRAW, text);
        break;
    default:
        area -= AREA_SYMBOLS;
        DrawSelection(SYMBOL_X(area) - 7, SYMBOLS_Y + 3, 30, SYMBOLS_HEIGHT - 6, selected);
        if (!sPassData->symbols[area])
            DrawEmptyMedal(SYMBOL_X(area), SYMBOL_Y);
        break;
    }
}

static void PrintAreaDescription(void)
{
    const u8 *text;
    u32 facility = sPassData->area - AREA_SYMBOLS;

    switch (sPassData->area)
    {
    case AREA_MAP:
        text = gText_CheckFrontierMap;
        break;
    case AREA_CARD:
        text = gText_CheckTrainerCard;
        break;
    case AREA_RECORD:
        text = sPassData->hasBattleRecord ? gText_ViewRecordedBattle : gText_ThereIsNoBattleRecord;
        break;
    case AREA_POINTS:
        text = gText_CurrentBattlePoints;
        break;
    default:
        StringCopy(gStringVar4, sFacilities[facility].name);
        StringAppend(gStringVar4, COMPOUND_STRING(": "));
        StringAppend(gStringVar4, sPassData->symbols[facility] ? sFacilities[facility].symbol : COMPOUND_STRING("SYMBOL NOT EARNED"));
        text = gStringVar4;
        break;
    }

    FillWindowPixelRect(WIN_PAGE, PIXEL_FILL(MENU_COLOR_PANEL), LEFT_X + 3, PASS_TEXT_Y + 2, FULL_WIDTH - 6, PASS_TEXT_HEIGHT - 4);
    PrintPageText(WIN_PAGE, FONT_NORMAL, text, LEFT_X + 6, PASS_TEXT_Y + 1);
}

static void DrawPass(void)
{
    u32 graphicsId = GetPlayerAvatarGraphicsIdByStateIdAndGender(PLAYER_AVATAR_STATE_NORMAL, gSaveBlock2Ptr->playerGender);
    u32 spriteId;

    DrawPageBarWithHelp(WIN_BAR, COMPOUND_STRING("FRONTIER PASS"), COMPOUND_STRING("{A_BUTTON}OK  {B_BUTTON}EXIT"));
    DrawPagePanel(WIN_PAGE, LEFT_X, PICTURES_Y, LEFT_WIDTH, PICTURES_HEIGHT);
    DrawPagePanel(WIN_PAGE, RIGHT_X, PICTURES_Y, RIGHT_WIDTH, PICTURES_HEIGHT);
    DrawPagePanel(WIN_PAGE, LEFT_X, SYMBOLS_Y, FULL_WIDTH, SYMBOLS_HEIGHT);
    DrawPagePanel(WIN_PAGE, LEFT_X, RECORD_Y, LEFT_WIDTH, RECORD_HEIGHT);
    DrawPagePanel(WIN_PAGE, RIGHT_X, RECORD_Y, RIGHT_WIDTH, RECORD_HEIGHT);
    DrawPagePanel(WIN_PAGE, LEFT_X, PASS_TEXT_Y, FULL_WIDTH, PASS_TEXT_HEIGHT);
    for (u32 area = 0; area <= AREA_POINTS; area++)
        DrawArea(area);
    PrintAreaDescription();

    DrawMapPicture(sSmallMap_Gfx, SMALL_MAP_X, SMALL_MAP_Y, SMALL_MAP_WIDTH, SMALL_MAP_HEIGHT);
    for (u32 i = 0; i < NUM_FRONTIER_FACILITIES; i++)
        CreateMedal(i, SYMBOL_X(i), SYMBOL_Y);
    spriteId = CreateObjectGraphicsSprite(graphicsId, SpriteCallbackDummy, SMALL_CARD_X + 16, SMALL_CARD_Y + PAGE_TOP + 29, 0);
    gSprites[spriteId].oam.priority = 0;
    StartSpriteAnim(&gSprites[spriteId], ANIM_STD_GO_SOUTH);
}

static u32 GetNextArea(u32 area)
{
    bool32 isSymbol = (area >= AREA_SYMBOLS && area < AREA_RECORD);
    bool32 isRight = isSymbol ? area - AREA_SYMBOLS > NUM_FRONTIER_FACILITIES / 2 : area == AREA_CARD || area == AREA_POINTS;

    if (JOY_REPEAT(DPAD_LEFT) && area != AREA_MAP && area != AREA_SYMBOLS && area != AREA_RECORD)
        return area - 1;
    if (JOY_REPEAT(DPAD_RIGHT) && area != AREA_CARD && area != AREA_RECORD - 1 && area != AREA_POINTS)
        return area + 1;
    if (JOY_REPEAT(DPAD_UP) && area >= AREA_RECORD)
        return AREA_SYMBOLS + (isRight ? 5 : 1);
    if (JOY_REPEAT(DPAD_DOWN) && area < AREA_SYMBOLS)
        return AREA_SYMBOLS + (isRight ? 5 : 1);
    if (JOY_REPEAT(DPAD_UP) && isSymbol)
        return isRight ? AREA_CARD : AREA_MAP;
    if (JOY_REPEAT(DPAD_DOWN) && isSymbol)
        return isRight ? AREA_POINTS : AREA_RECORD;
    return area;
}

static void Task_FrontierPass(u8 taskId)
{
    u32 oldArea = sPassData->area;

    if (gPaletteFade.active)
        return;

    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_PC_OFF);
        ClosePage(taskId, CB2_LeaveFrontierPass);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        switch (sPassData->area)
        {
        case AREA_MAP:
            sPassData->onMap = TRUE;
            ClosePage(taskId, CB2_InitFrontierPass);
            break;
        case AREA_CARD:
            ClosePage(taskId, CB2_ShowTrainerCard);
            break;
        case AREA_RECORD:
            if (!sPassData->hasBattleRecord)
                return;
            ClosePage(taskId, CB2_ShowRecord);
            break;
        default:
            return;
        }
        PlaySE(SE_SELECT);
    }
    else
    {
        sPassData->area = GetNextArea(oldArea);
        if (sPassData->area == oldArea)
            return;
        PlaySE(SE_SELECT);
        DrawArea(oldArea);
        DrawArea(sPassData->area);
        PrintAreaDescription();
        CopyWindowToVram(WIN_PAGE, COPYWIN_GFX);
    }
}

static u8 MapNumToFrontierFacilityId(u16 mapNum) // id + 1, zero means not a frontier map number
{
    // In Battle Tower
    if ((mapNum >= MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY) && mapNum <= MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_TOWER_BATTLE_ROOM))
     || (mapNum >= MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_TOWER_MULTI_PARTNER_ROOM) && mapNum <= MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_TOWER_MULTI_BATTLE_ROOM)))
        return FRONTIER_FACILITY_TOWER + 1;

    // In Battle Dome
    else if (mapNum == MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_DOME_LOBBY)
             || mapNum == MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_DOME_CORRIDOR)
             || mapNum == MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_DOME_PRE_BATTLE_ROOM)
             || mapNum == MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_DOME_BATTLE_ROOM))
        return FRONTIER_FACILITY_DOME + 1;

    // In Battle Palace
    else if (mapNum == MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_PALACE_LOBBY)
        || mapNum == MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_PALACE_CORRIDOR)
        || mapNum == MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_PALACE_BATTLE_ROOM))
        return FRONTIER_FACILITY_PALACE + 1;

    // In Battle Arena
    else if (mapNum == MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_ARENA_LOBBY)
        || mapNum == MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_ARENA_CORRIDOR)
        || mapNum == MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_ARENA_BATTLE_ROOM))
        return FRONTIER_FACILITY_ARENA + 1;

    // In Battle Factory
    else if (mapNum == MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_FACTORY_LOBBY)
        || mapNum == MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_FACTORY_PRE_BATTLE_ROOM)
        || mapNum == MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_FACTORY_BATTLE_ROOM))
        return FRONTIER_FACILITY_FACTORY + 1;

    // In Battle Pike
    else if (mapNum == MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_PIKE_LOBBY)
             || mapNum == MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_PIKE_CORRIDOR)
             || mapNum == MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_PIKE_THREE_PATH_ROOM)
             || mapNum == MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_PIKE_ROOM_NORMAL)
             || mapNum == MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_PIKE_ROOM_FINAL)
             || mapNum == MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_PIKE_ROOM_WILD_MONS))
        return FRONTIER_FACILITY_PIKE + 1;

    // In Battle Pyramid
    else if (mapNum == MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_PYRAMID_LOBBY)
        || mapNum == MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_PYRAMID_FLOOR)
        || mapNum == MAP_NUM(MAP_BATTLE_FRONTIER_BATTLE_PYRAMID_TOP))
        return FRONTIER_FACILITY_PYRAMID + 1;

    else
        return 0;
}

static void CreatePlayerHead(void)
{
    struct SpriteTemplate template = sSpriteTemplate_PlayerHead;
    u32 mapNum = gSaveBlock1Ptr->location.mapNum;
    s32 x = gSaveBlock1Ptr->pos.x;
    s32 y = gSaveBlock1Ptr->pos.y;
    u32 facility;

    if (!IsPlayerInFrontier())
        return;

    facility = MapNumToFrontierFacilityId(mapNum);
    if (facility != 0)
    {
        x = sFacilities[facility - 1].x;
        y = sFacilities[facility - 1].y;
    }
    else
    {
        // In a building or cave, the head is at its entrance
        if (mapNum != MAP_NUM(MAP_BATTLE_FRONTIER_OUTSIDE_WEST) && mapNum != MAP_NUM(MAP_BATTLE_FRONTIER_OUTSIDE_EAST))
        {
            mapNum = gSaveBlock1Ptr->escapeWarp.mapNum;
            x = gSaveBlock1Ptr->escapeWarp.x;
            y = gSaveBlock1Ptr->escapeWarp.y;
        }
        if (mapNum == MAP_NUM(MAP_BATTLE_FRONTIER_OUTSIDE_EAST))
            x += 55;
        // Eight metatiles of the maps are eight pixels
        x = x / 8 * 8 + 4;
        y = y / 8 * 8 + 4;
    }

    LoadCompressedSpriteSheet(&sHeadsSpriteSheet);
    if (gSaveBlock2Ptr->playerGender != MALE)
        template.paletteTag = TAG_HEAD_FEMALE;
    u32 spriteId = CreateSprite(&template, MAP_X + x, PAGE_TOP + MAP_Y + y, 0);
    gSprites[spriteId].oam.priority = 0;
    if (gSaveBlock2Ptr->playerGender != MALE)
        gSprites[spriteId].oam.tileNum += 4;
}

static void DrawFacility(void)
{
    u32 facility = sPassData->facility;

    for (u32 i = 0; i < NUM_FRONTIER_FACILITIES; i++)
    {
        DrawSelection(NAMES_X + 3, NAME_Y(i) + 1, NAMES_WIDTH - 6, 13, i == facility);
        PrintPageText(WIN_PAGE, FONT_NARROW, sFacilities[i].name, NAMES_X + 15, NAME_Y(i) - 1);
    }
    DrawArrow(NAMES_X + 5, NAME_Y(facility) + 3);

    FillWindowPixelRect(WIN_PAGE, PIXEL_FILL(MENU_COLOR_PANEL), MAP_SYMBOL_X, MAP_SYMBOL_Y, LEFT_X + MAP_PANEL_WIDTH - 3 - MAP_SYMBOL_X, 16);
    if (sPassData->symbols[facility])
    {
        PrintPageText(WIN_PAGE, FONT_NARROW, sFacilities[facility].symbol, MAP_SYMBOL_X + 21, MAP_SYMBOL_Y);
    }
    else
    {
        DrawEmptyMedal(MAP_SYMBOL_X, MAP_SYMBOL_Y);
        PrintInactivePageText(WIN_PAGE, FONT_NARROW, sFacilities[facility].symbol, MAP_SYMBOL_X + 21, MAP_SYMBOL_Y, MENU_COLOR_PALE);
    }

    FillWindowPixelRect(WIN_PAGE, PIXEL_FILL(MENU_COLOR_PANEL), LEFT_X + 3, MAP_TEXT_Y + 2, FULL_WIDTH - 6, MAP_TEXT_HEIGHT - 4);
    PrintPageText(WIN_PAGE, FONT_NORMAL, sFacilities[facility].description, LEFT_X + 7, MAP_TEXT_Y + 2);
}

static void MoveMapIndicator(void)
{
    struct Sprite *sprite = sPassData->indicatorSprite;

    sprite->x = MAP_X + sFacilities[sPassData->facility].x;
    sprite->y = PAGE_TOP + MAP_Y + sFacilities[sPassData->facility].y;
    StartSpriteAnim(sprite, sFacilities[sPassData->facility].indicator);
}

static void DrawMap(void)
{
    DrawPageBarWithHelp(WIN_BAR, COMPOUND_STRING("BATTLE FRONTIER"), COMPOUND_STRING("{B_BUTTON}BACK"));
    DrawPagePanel(WIN_PAGE, LEFT_X, PICTURES_Y, MAP_PANEL_WIDTH, MAP_PANEL_HEIGHT);
    DrawPagePanel(WIN_PAGE, NAMES_X, PICTURES_Y, NAMES_WIDTH, MAP_PANEL_HEIGHT);
    DrawPagePanel(WIN_PAGE, LEFT_X, MAP_TEXT_Y, FULL_WIDTH, MAP_TEXT_HEIGHT);
    DrawFacility();
    DrawMapPicture(sMap_Gfx, MAP_X, MAP_Y, MAP_WIDTH, MAP_HEIGHT);

    CreatePlayerHead();
    LoadCompressedSpriteSheet(&sMapIndicatorSpriteSheet);
    sPassData->indicatorSprite = &gSprites[CreateSprite(&sSpriteTemplate_MapIndicator, 0, 0, 1)];
    sPassData->indicatorSprite->oam.priority = 0;
    MoveMapIndicator();
    sPassData->symbolSprite = CreateMedal(sPassData->facility, MAP_SYMBOL_X, MAP_SYMBOL_Y);
}

static void Task_FrontierMap(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_PC_OFF);
        sPassData->onMap = FALSE;
        ClosePage(taskId, CB2_InitFrontierPass);
        return;
    }

    if (JOY_REPEAT(DPAD_DOWN))
        sPassData->facility = (sPassData->facility + 1) % NUM_FRONTIER_FACILITIES;
    else if (JOY_REPEAT(DPAD_UP))
        sPassData->facility = (sPassData->facility + NUM_FRONTIER_FACILITIES - 1) % NUM_FRONTIER_FACILITIES;
    else
        return;

    PlaySE(SE_DEX_SCROLL);
    DrawFacility();
    CopyWindowToVram(WIN_PAGE, COPYWIN_GFX);
    MoveMapIndicator();
    SetMedal(sPassData->symbolSprite, sPassData->facility);
}
