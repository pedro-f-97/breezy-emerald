// Title menu screen, shown by the main menu.
// With a saved game it shows the player's mugshot, name, Pokédex and badge
// counts, the saved location, the play time and the party, above the
// Continue / New Game / Option buttons. Without one only the New Game and
// Option buttons are shown. The selected button is
// highlighted with GPU window 0 while everything else is darkened. The build
// ID is printed in the bottom right corner.
//
// Graphics from Mudskip's main menu (TeamAquasHideout/pokeemerald, branch
// main_menu; female variants by mudskipper13), used with credit. See the
// Credits section of docs/breezy/README.md.

#include "global.h"
#include "bg.h"
#include "continue_menu.h"
#include "decompress.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "international_string_util.h"
#include "main.h"
#include "main_menu.h"
#include "malloc.h"
#include "menu.h"
#include "option_menu.h"
#include "overworld.h"
#include "palette.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "region_map.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "title_screen.h"
#include "window.h"
#include "build_version.h"
#include "constants/rgb.h"
#include "constants/songs.h"

enum ContinueMenuButton
{
    BUTTON_CONTINUE,
    BUTTON_NEW_GAME,
    BUTTON_OPTION,
    BUTTON_COUNT,
};

enum ContinueMenuWindow
{
    WIN_LOCATION_TIME,
    WIN_TRAINER_INFO,
    WIN_BUILD_ID,
};

#define TAG_MUGSHOT     0x5A10
#define TAG_MON_SLOT    0x5A11

#define MON_SLOT_X      144
#define MON_SLOT_Y      38
#define MON_SLOT_GAP    32

#define DARKEN_LEVEL    7

// Without a save the buttons move up by this many pixels, to where the
// Continue panel is; the panel itself ends up below the screen.
#define NO_SAVE_SCROLL          96

struct ContinueMenu
{
    MainCallback exitCallback;
    u8 loadState;
    u8 button;
    u8 mugshotSpriteId;
    u8 slotSpriteIds[PARTY_SIZE];
    u8 iconSpriteIds[PARTY_SIZE];
    u16 bg1Tilemap[0x400];
    u16 bg2Tilemap[0x400];
};

struct ButtonArea
{
    u8 left, right, top, bottom;
};

static EWRAM_DATA struct ContinueMenu *sMenu = NULL;
static EWRAM_DATA bool8 sReturningFromOptions = FALSE;
static EWRAM_DATA bool8 sHasSave = FALSE;

static void CB2_SetupContinueMenu(void);
static void CB2_ContinueMenu(void);
static void VBlankCB_ContinueMenu(void);
static void Task_ContinueMenu_WaitFadeIn(u8 taskId);
static void Task_ContinueMenu_HandleInput(u8 taskId);
static void Task_ContinueMenu_Exit(u8 taskId);

static const u32 sMainTilesMale[] = INCGFX_U32("graphics/continue_menu/main_tiles.png", ".4bpp.smol");
static const u32 sMainTilemapMale[] = INCGFX_U32("graphics/continue_menu/main_tiles.bin", ".smolTM");
static const u16 sMainPalMale[] = INCGFX_U16("graphics/continue_menu/main_tiles.png", ".gbapal");
static const u32 sMainTilesFemale[] = INCGFX_U32("graphics/continue_menu/main_tiles_fem.png", ".4bpp.smol");
static const u32 sMainTilemapFemale[] = INCGFX_U32("graphics/continue_menu/main_tiles_fem.bin", ".smolTM");
static const u16 sMainPalFemale[] = INCGFX_U16("graphics/continue_menu/main_tiles_fem.png", ".gbapal");

static const u32 sScrollTiles[] = INCGFX_U32("graphics/continue_menu/scroll_tiles.png", ".4bpp.smol");
static const u32 sScrollTilemap[] = INCGFX_U32("graphics/continue_menu/scroll_tiles.bin", ".smolTM");
static const u16 sScrollPal[] = INCGFX_U16("graphics/continue_menu/scroll_tiles.png", ".gbapal");

static const u32 sMonSlotGfxMale[] = INCGFX_U32("graphics/continue_menu/icon_shadow.png", ".4bpp.smol");
static const u16 sMonSlotPalMale[] = INCGFX_U16("graphics/continue_menu/icon_shadow.png", ".gbapal");
static const u32 sMonSlotGfxFemale[] = INCGFX_U32("graphics/continue_menu/icon_shadow_fem.png", ".4bpp.smol");
static const u16 sMonSlotPalFemale[] = INCGFX_U16("graphics/continue_menu/icon_shadow_fem.png", ".gbapal");

static const u32 sMugshotGfxMale[] = INCGFX_U32("graphics/continue_menu/brendan_mugshot.png", ".4bpp.smol");
static const u16 sMugshotPalMale[] = INCGFX_U16("graphics/continue_menu/brendan_mugshot.png", ".gbapal");
static const u32 sMugshotGfxFemale[] = INCGFX_U32("graphics/continue_menu/may_mugshot.png", ".4bpp.smol");
static const u16 sMugshotPalFemale[] = INCGFX_U16("graphics/continue_menu/may_mugshot.png", ".gbapal");

static const struct BgTemplate sBgTemplates[] =
{
    { .bg = 0, .charBaseIndex = 0, .mapBaseIndex = 31, .priority = 0 }, // text
    { .bg = 1, .charBaseIndex = 3, .mapBaseIndex = 30, .priority = 1 }, // panels and buttons
    { .bg = 2, .charBaseIndex = 2, .mapBaseIndex = 28, .priority = 2 }, // scrolling pattern
};

static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_LOCATION_TIME] =
    {
        .bg = 0,
        .tilemapLeft = 10,
        .tilemapTop = 1,
        .width = 18,
        .height = 2,
        .paletteNum = 0,
        .baseBlock = 1,
    },
    [WIN_TRAINER_INFO] =
    {
        .bg = 0,
        .tilemapLeft = 8,
        .tilemapTop = 4,
        .width = 10,
        .height = 7,
        .paletteNum = 0,
        .baseBlock = 1 + 18 * 2,
    },
    [WIN_BUILD_ID] =
    {
        .bg = 0,
        .tilemapLeft = 18,
        .tilemapTop = 18,
        .width = 12,
        .height = 2,
        .paletteNum = 0,
        .baseBlock = 1 + 18 * 2 + 10 * 7,
    },
    DUMMY_WIN_TEMPLATE
};

// Screen areas (in pixels) of the buttons baked into the panel tilemap.
static const struct ButtonArea sButtonAreas[BUTTON_COUNT] =
{
    [BUTTON_CONTINUE] = { .left = 7,   .right = 233, .top = 7,   .bottom = 89 },
    [BUTTON_NEW_GAME] = { .left = 7,   .right = 113, .top = 103, .bottom = 122 },
    [BUTTON_OPTION]   = { .left = 126, .right = 233, .top = 103, .bottom = 122 },
};

// Text uses the panel palette: transparent background, white text, dark shadow.
static const u8 sTextColors[] = {TEXT_COLOR_TRANSPARENT, 2, 5};

static const u8 sText_Pokedex[] = _("Pokédex {STR_VAR_1}");
static const u8 sText_Badges[] = _("Badges {STR_VAR_1}");
static const u8 sText_BuildId[] = _(BUILD_ID);

static const struct OamData sOam_64x64 =
{
    .shape = SPRITE_SHAPE(64x64),
    .size = SPRITE_SIZE(64x64),
    .priority = 0,
};

static const struct OamData sOam_32x32 =
{
    .shape = SPRITE_SHAPE(32x32),
    .size = SPRITE_SIZE(32x32),
    .priority = 1,
};

static const struct SpriteTemplate sSpriteTemplate_Mugshot =
{
    .tileTag = TAG_MUGSHOT,
    .paletteTag = TAG_MUGSHOT,
    .oam = &sOam_64x64,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sSpriteTemplate_MonSlot =
{
    .tileTag = TAG_MON_SLOT,
    .paletteTag = TAG_MON_SLOT,
    .oam = &sOam_32x32,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

void StartContinueMenu(bool32 returningFromOptions, bool32 hasSave)
{
    sReturningFromOptions = returningFromOptions;
    sHasSave = hasSave;
    gMain.state = 0;
    SetMainCallback2(CB2_SetupContinueMenu);
}

static void ResetDisplay(void)
{
    SetVBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_WIN0H, 0);
    SetGpuReg(REG_OFFSET_WIN0V, 0);
    SetGpuReg(REG_OFFSET_WININ, 0);
    SetGpuReg(REG_OFFSET_WINOUT, 0);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
    DmaFill16(3, 0, (void *)VRAM, VRAM_SIZE);
    DmaFill32(3, 0, (void *)OAM, OAM_SIZE);
    DmaFill16(3, 0, (void *)PLTT, PLTT_SIZE);
    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();
    ResetPaletteFade();
    FreeAllSpritePalettes();
}

static void LoadBackgrounds(void)
{
    bool32 isFemale = (gSaveBlock2Ptr->playerGender != MALE);

    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
    SetBgTilemapBuffer(1, sMenu->bg1Tilemap);
    SetBgTilemapBuffer(2, sMenu->bg2Tilemap);
    ChangeBgX(0, 0, BG_COORD_SET);
    ChangeBgY(0, 0, BG_COORD_SET);
    ChangeBgX(1, 0, BG_COORD_SET);
    ChangeBgY(1, 0, BG_COORD_SET);
    ChangeBgX(2, 0, BG_COORD_SET);
    ChangeBgY(2, 0, BG_COORD_SET);

    ResetTempTileDataBuffers();
    DecompressAndCopyTileDataToVram(1, isFemale ? sMainTilesFemale : sMainTilesMale, 0, 0, 0);
    DecompressAndCopyTileDataToVram(2, sScrollTiles, 0, 0, 0);
    DecompressDataWithHeaderWram(isFemale ? sMainTilemapFemale : sMainTilemapMale, sMenu->bg1Tilemap);
    DecompressDataWithHeaderWram(sScrollTilemap, sMenu->bg2Tilemap);
    if (!sHasSave)
    {
        // Bring the two buttons to the top, where the Continue panel is.
        ChangeBgY(1, NO_SAVE_SCROLL << 8, BG_COORD_SET);
    }
    LoadPalette(isFemale ? sMainPalFemale : sMainPalMale, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
    LoadPalette(sScrollPal, BG_PLTT_ID(1), PLTT_SIZE_4BPP);
}

static void LoadSprites(void)
{
    bool32 isFemale = (gSaveBlock2Ptr->playerGender != MALE);
    struct CompressedSpriteSheet sheet;
    struct SpritePalette palette;

    sheet.data = isFemale ? sMugshotGfxFemale : sMugshotGfxMale;
    sheet.size = 64 * 64 / 2;
    sheet.tag = TAG_MUGSHOT;
    LoadCompressedSpriteSheet(&sheet);
    palette.data = isFemale ? sMugshotPalFemale : sMugshotPalMale;
    palette.tag = TAG_MUGSHOT;
    LoadSpritePalette(&palette);

    sheet.data = isFemale ? sMonSlotGfxFemale : sMonSlotGfxMale;
    sheet.size = 32 * 32 / 2;
    sheet.tag = TAG_MON_SLOT;
    LoadCompressedSpriteSheet(&sheet);
    palette.data = isFemale ? sMonSlotPalFemale : sMonSlotPalMale;
    palette.tag = TAG_MON_SLOT;
    LoadSpritePalette(&palette);

    LoadMonIconPalettes();
}

static void CreateMenuSprites(void)
{
    u32 i;

    sMenu->mugshotSpriteId = CreateSprite(&sSpriteTemplate_Mugshot, 48, 56, 0);

    for (i = 0; i < PARTY_SIZE; i++)
    {
        s16 x = MON_SLOT_X + MON_SLOT_GAP * (i % 3);
        s16 y = MON_SLOT_Y + MON_SLOT_GAP * (i / 3);
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];

        sMenu->slotSpriteIds[i] = SPRITE_NONE;
        sMenu->iconSpriteIds[i] = SPRITE_NONE;
        if (i >= gPartiesCount[B_TRAINER_PLAYER])
            continue;

        sMenu->slotSpriteIds[i] = CreateSprite(&sSpriteTemplate_MonSlot, x, y, 2);
        sMenu->iconSpriteIds[i] = CreateMonIcon(GetMonData(mon, MON_DATA_SPECIES_OR_EGG), SpriteCB_MonIcon,
                                                x, y - 2, 0, GetMonData(mon, MON_DATA_PERSONALITY));
        gSprites[sMenu->iconSpriteIds[i]].oam.priority = 0;

        // Fainted party members stay still.
        if (!GetMonData(mon, MON_DATA_IS_EGG) && GetMonData(mon, MON_DATA_HP) == 0)
            gSprites[sMenu->iconSpriteIds[i]].callback = SpriteCallbackDummy;
    }
}

static u32 CountBadges(void)
{
    u32 i, count = 0;

    for (i = FLAG_BADGE01_GET; i < FLAG_BADGE01_GET + NUM_BADGES; i++)
    {
        if (FlagGet(i))
            count++;
    }
    return count;
}

static void PrintSaveInfo(void)
{
    u8 mapName[32];
    u8 playTime[16];
    u8 *ptr;

    FillWindowPixelBuffer(WIN_LOCATION_TIME, PIXEL_FILL(TEXT_COLOR_TRANSPARENT));
    FillWindowPixelBuffer(WIN_TRAINER_INFO, PIXEL_FILL(TEXT_COLOR_TRANSPARENT));

    // Saved location, centred in the left part of the header bar.
    GetMapName(mapName, GetCurrentRegionMapSectionId(), 0);
    AddTextPrinterParameterized4(WIN_LOCATION_TIME, FONT_NARROW, GetStringCenterAlignXOffset(FONT_NARROW, mapName, 88),
                                 1, 0, 0, sTextColors, TEXT_SKIP_DRAW, mapName);

    // Play time, right-aligned in the header bar.
    ptr = ConvertIntToDecimalStringN(playTime, gSaveBlock2Ptr->playTimeHours, STR_CONV_MODE_LEFT_ALIGN, 3);
    *ptr++ = CHAR_COLON;
    ConvertIntToDecimalStringN(ptr, gSaveBlock2Ptr->playTimeMinutes, STR_CONV_MODE_LEADING_ZEROS, 2);
    AddTextPrinterParameterized4(WIN_LOCATION_TIME, FONT_NORMAL, GetStringRightAlignXOffset(FONT_NORMAL, playTime, 18 * 8 - 4),
                                 1, 0, 0, sTextColors, TEXT_SKIP_DRAW, playTime);

    AddTextPrinterParameterized4(WIN_TRAINER_INFO, FONT_NORMAL, 16, 2, 0, 0, sTextColors, TEXT_SKIP_DRAW,
                                 gSaveBlock2Ptr->playerName);

    if (FlagGet(FLAG_SYS_POKEDEX_GET))
    {
        u32 dexCount = IsNationalPokedexEnabled() ? GetNationalPokedexCount(FLAG_GET_CAUGHT)
                                                  : GetRegionalPokedexCount(FLAG_GET_CAUGHT);
        ConvertIntToDecimalStringN(gStringVar1, dexCount, STR_CONV_MODE_LEFT_ALIGN, 4);
        StringExpandPlaceholders(gStringVar4, sText_Pokedex);
        AddTextPrinterParameterized4(WIN_TRAINER_INFO, FONT_NORMAL, 16, 18, 0, 0, sTextColors, TEXT_SKIP_DRAW, gStringVar4);
    }

    ConvertIntToDecimalStringN(gStringVar1, CountBadges(), STR_CONV_MODE_LEFT_ALIGN, 1);
    StringExpandPlaceholders(gStringVar4, sText_Badges);
    AddTextPrinterParameterized4(WIN_TRAINER_INFO, FONT_NORMAL, 16, 34, 0, 0, sTextColors, TEXT_SKIP_DRAW, gStringVar4);

    PutWindowTilemap(WIN_LOCATION_TIME);
    PutWindowTilemap(WIN_TRAINER_INFO);
    CopyWindowToVram(WIN_LOCATION_TIME, COPYWIN_FULL);
    CopyWindowToVram(WIN_TRAINER_INFO, COPYWIN_FULL);
}

// Build ID, small and right-aligned in the bottom right corner.
static void PrintBuildId(void)
{
    FillWindowPixelBuffer(WIN_BUILD_ID, PIXEL_FILL(TEXT_COLOR_TRANSPARENT));
    AddTextPrinterParameterized4(WIN_BUILD_ID, FONT_SMALL_NARROW, GetStringRightAlignXOffset(FONT_SMALL_NARROW, sText_BuildId, 12 * 8 - 4),
                                 4, 0, 0, sTextColors, TEXT_SKIP_DRAW, sText_BuildId);
    PutWindowTilemap(WIN_BUILD_ID);
    CopyWindowToVram(WIN_BUILD_ID, COPYWIN_FULL);
}

static void PrintMenuText(void)
{
    InitWindows(sWindowTemplates);
    DeactivateAllTextPrinters();
    if (sHasSave)
        PrintSaveInfo();
    PrintBuildId();
}

static void HighlightButton(void)
{
    const struct ButtonArea *area = &sButtonAreas[sMenu->button];
    u32 scroll = sHasSave ? 0 : NO_SAVE_SCROLL;

    SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(area->left, area->right));
    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(area->top - scroll, area->bottom - scroll));
}

static void SetupHighlight(void)
{
    // Inside window 0 nothing is darkened; outside it, the text, the panels
    // and the sprites are darkened. The scrolling pattern is never darkened.
    SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_BG_ALL | WININ_WIN0_OBJ);
    SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_ALL);
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_EFFECT_DARKEN | BLDCNT_TGT1_BG0 | BLDCNT_TGT1_BG1 | BLDCNT_TGT1_OBJ);
    SetGpuReg(REG_OFFSET_BLDY, DARKEN_LEVEL);
    HighlightButton();
}

static void CB2_SetupContinueMenu(void)
{
    switch (gMain.state)
    {
    case 0:
        ResetDisplay();
        sMenu = AllocZeroed(sizeof(*sMenu));
        if (sReturningFromOptions)
            sMenu->button = BUTTON_OPTION;
        else
            sMenu->button = sHasSave ? BUTTON_CONTINUE : BUTTON_NEW_GAME;
        gMain.state++;
        break;
    case 1:
        LoadBackgrounds();
        gMain.state++;
        break;
    case 2:
        if (FreeTempTileDataBuffersIfPossible())
            break;
        CopyBgTilemapBufferToVram(1);
        CopyBgTilemapBufferToVram(2);
        gMain.state++;
        break;
    case 3:
        if (sHasSave)
        {
            LoadSprites();
            CreateMenuSprites();
        }
        PrintMenuText();
        gMain.state++;
        break;
    case 4:
        SetupHighlight();
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, sReturningFromOptions ? RGB_BLACK : RGB_WHITEALPHA);
        SetVBlankCallback(VBlankCB_ContinueMenu);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP | DISPCNT_WIN0_ON);
        ShowBg(0);
        ShowBg(1);
        ShowBg(2);
        CreateTask(Task_ContinueMenu_WaitFadeIn, 0);
        SetMainCallback2(CB2_ContinueMenu);
        gMain.state = 0;
        break;
    }
}

static void CB2_ContinueMenu(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static void VBlankCB_ContinueMenu(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    // Scroll the background pattern diagonally.
    ChangeBgX(2, 64, BG_COORD_ADD);
    ChangeBgY(2, 64, BG_COORD_ADD);
}

static void Task_ContinueMenu_WaitFadeIn(u8 taskId)
{
    if (!gPaletteFade.active)
        gTasks[taskId].func = Task_ContinueMenu_HandleInput;
}

static void ExitContinueMenu(u8 taskId, MainCallback callback)
{
    sMenu->exitCallback = callback;
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_ContinueMenu_Exit;
}

static void Task_ContinueMenu_HandleInput(u8 taskId)
{
    u8 previous = sMenu->button;

    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        switch (sMenu->button)
        {
        case BUTTON_CONTINUE:
            ExitContinueMenu(taskId, CB2_ContinueSavedGame);
            break;
        case BUTTON_NEW_GAME:
            ExitContinueMenu(taskId, CB2_NewGameBirchSpeechFromContinueMenu);
            break;
        case BUTTON_OPTION:
            gMain.savedCallback = CB2_ReinitMainMenu;
            ExitContinueMenu(taskId, CB2_InitOptionMenu);
            break;
        }
        return;
    }

    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_PC_OFF);
        ExitContinueMenu(taskId, CB2_InitTitleScreen);
        return;
    }

    if (!sHasSave)
    {
        if (JOY_NEW(DPAD_ANY))
            sMenu->button = (sMenu->button == BUTTON_NEW_GAME) ? BUTTON_OPTION : BUTTON_NEW_GAME;
    }
    else if (JOY_NEW(DPAD_UP | DPAD_DOWN))
        sMenu->button = (sMenu->button == BUTTON_CONTINUE) ? BUTTON_NEW_GAME : BUTTON_CONTINUE;
    else if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT) && sMenu->button != BUTTON_CONTINUE)
        sMenu->button = (sMenu->button == BUTTON_NEW_GAME) ? BUTTON_OPTION : BUTTON_NEW_GAME;

    if (sMenu->button != previous)
    {
        PlaySE(SE_SELECT);
        HighlightButton();
    }
}

static void Task_ContinueMenu_Exit(u8 taskId)
{
    MainCallback callback;

    if (gPaletteFade.active)
        return;

    callback = sMenu->exitCallback;
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_WIN0H, 0);
    SetGpuReg(REG_OFFSET_WIN0V, 0);
    SetGpuReg(REG_OFFSET_WININ, 0);
    SetGpuReg(REG_OFFSET_WINOUT, 0);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
    ChangeBgY(1, 0, BG_COORD_SET);
    ChangeBgX(2, 0, BG_COORD_SET);
    ChangeBgY(2, 0, BG_COORD_SET);
    SetVBlankCallback(NULL);
    FreeAllWindowBuffers();
    UnsetBgTilemapBuffer(1);
    UnsetBgTilemapBuffer(2);
    FreeAllSpritePalettes();
    ResetSpriteData();
    TRY_FREE_AND_SET_NULL(sMenu);
    DestroyTask(taskId);
    SetMainCallback2(callback);
}
