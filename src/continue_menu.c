// Title menu screen, shown by the main menu, in the emerald style (see breezy_ui.h).
// With a saved game it shows the player's mugshot, name, Pokédex and badge
// counts, the saved location, the play time and the party, with the Continue
// option on top and New Game and Option under it. Without one only the New Game
// and Option buttons are shown. The build ID is printed in the bottom left corner.
//
// Mugshots from Mudskip's main menu (TeamAquasHideout/pokeemerald, branch
// main_menu), used with credit. See the Credits section of docs/breezy/README.md.

#include "global.h"
#include "bg.h"
#include "breezy_ui.h"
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
    WIN_BAR,
    WIN_PAGE,
};

#define TAG_MUGSHOT             0x5A10

#define BACKGROUND_PALETTE_ID   1

// Coordinates on the page
#define PANEL_X                 1
#define PANEL_WIDTH             (DISPLAY_WIDTH - 2 * PANEL_X)
#define BUTTON_HEIGHT           22
#define SAVE_Y                  2
#define SAVE_HEIGHT             99
#define SAVE_BUTTONS_Y          (SAVE_Y + SAVE_HEIGHT + 3)
#define SAVE_BUTTON_WIDTH       117
#define NO_SAVE_BUTTON_Y(row)   (2 + (row) * (BUTTON_HEIGHT + 3))
#define LOCATION_X              84
#define LOCATION_WIDTH          110
#define VALUES_RIGHT            231
#define MUGSHOT_X               4
#define MUGSHOT_Y               23
#define MUGSHOT_WIDTH           74
#define MUGSHOT_HEIGHT          74
#define INFO_X                  84
#define INFO_LABEL_WIDTH        41
#define INFO_RIGHT              150
#define NAME_Y                  26
#define INFO_ROW_Y(row)         (46 + (row) * 19)
#define BUILD_ID_Y              130

// Centers of the party icons on the screen
#define MON_X(slot)             (167 + (slot) % 3 * 27)
#define MON_Y(slot)             (55 + (slot) / 3 * 34)

struct ContinueMenu
{
    MainCallback exitCallback;
    u8 button;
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

static const u32 sMugshotGfxMale[] = INCGFX_U32("graphics/continue_menu/brendan_mugshot.png", ".4bpp.smol");
static const u16 sMugshotPalMale[] = INCGFX_U16("graphics/continue_menu/brendan_mugshot.png", ".gbapal");
static const u32 sMugshotGfxFemale[] = INCGFX_U32("graphics/continue_menu/may_mugshot.png", ".4bpp.smol");
static const u16 sMugshotPalFemale[] = INCGFX_U16("graphics/continue_menu/may_mugshot.png", ".gbapal");

static const struct BgTemplate sBgTemplates[] =
{
    { .bg = 0, .charBaseIndex = 0, .mapBaseIndex = 30, .priority = 1 }, // page
    { .bg = 1, .charBaseIndex = 2, .mapBaseIndex = 31, .priority = 2 }, // background
};

static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_BAR] = PAGE_BAR_WINDOW(0, 0),
    [WIN_PAGE] = PAGE_WINDOW(0, 0),
    DUMMY_WIN_TEMPLATE
};

static const u8 sText_BuildId[] = _(BUILD_ID);

static const struct OamData sOam_64x64 =
{
    .shape = SPRITE_SHAPE(64x64),
    .size = SPRITE_SIZE(64x64),
    .priority = 0,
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

static void InitBackgrounds(void)
{
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
    ChangeBgX(0, 0, BG_COORD_SET);
    ChangeBgY(0, 0, BG_COORD_SET);
    ChangeBgX(1, 0, BG_COORD_SET);
    ChangeBgY(1, 0, BG_COORD_SET);
    LoadEmeraldBackground(1, 0, BACKGROUND_PALETTE_ID);
    LoadEmeraldPagePalette(0);
    InitWindows(sWindowTemplates);
    DeactivateAllTextPrinters();
}

static void CreateMenuSprites(void)
{
    bool32 isFemale = (gSaveBlock2Ptr->playerGender != MALE);
    struct CompressedSpriteSheet sheet =
    {
        .data = isFemale ? sMugshotGfxFemale : sMugshotGfxMale,
        .size = 64 * 64 / 2,
        .tag = TAG_MUGSHOT,
    };
    struct SpritePalette palette =
    {
        .data = isFemale ? sMugshotPalFemale : sMugshotPalMale,
        .tag = TAG_MUGSHOT,
    };

    LoadCompressedSpriteSheet(&sheet);
    LoadSpritePalette(&palette);
    // At the bottom of its frame
    CreateSprite(&sSpriteTemplate_Mugshot, MUGSHOT_X + MUGSHOT_WIDTH / 2, PAGE_TOP + MUGSHOT_Y + MUGSHOT_HEIGHT - 1 - 32, 0);

    LoadMonIconPalettes();
    for (u32 i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        u32 spriteId = CreateMonIcon(GetMonData(mon, MON_DATA_SPECIES_OR_EGG), SpriteCB_MonIcon,
                                     MON_X(i), MON_Y(i), 0, GetMonData(mon, MON_DATA_PERSONALITY));

        gSprites[spriteId].oam.priority = 0;
        // Fainted party members stay still.
        if (!GetMonData(mon, MON_DATA_IS_EGG) && GetMonData(mon, MON_DATA_HP) == 0)
            gSprites[spriteId].callback = SpriteCallbackDummy;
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

static void PrintRightAligned(const u8 *text, u32 right, u32 y)
{
    PrintPageText(WIN_PAGE, FONT_NORMAL, text, GetStringRightAlignXOffset(FONT_NORMAL, text, right), y);
}

static void DrawButton(u32 button)
{
    static const u8 *const sTexts[BUTTON_COUNT] =
    {
        [BUTTON_CONTINUE] = COMPOUND_STRING("CONTINUE"),
        [BUTTON_NEW_GAME] = COMPOUND_STRING("NEW GAME"),
        [BUTTON_OPTION]   = COMPOUND_STRING("OPTION"),
    };
    u32 x = PANEL_X + 3;
    u32 y = SAVE_Y + 3;
    u32 width = PANEL_WIDTH - 6;

    if (button != BUTTON_CONTINUE)
    {
        u32 column = button - BUTTON_NEW_GAME;

        if (sHasSave)
        {
            x += column * (PANEL_WIDTH - SAVE_BUTTON_WIDTH);
            y = SAVE_BUTTONS_Y + 3;
            width = SAVE_BUTTON_WIDTH - 6;
        }
        else
        {
            y = NO_SAVE_BUTTON_Y(column) + 3;
        }
    }

    DrawPageRow(WIN_PAGE, x, y, width, button == sMenu->button);
    PrintPageText(WIN_PAGE, FONT_NORMAL, sTexts[button], x + 12, y);
    if (button == BUTTON_CONTINUE)
    {
        u8 text[32];
        u8 *ptr;
        u32 fontId;

        // Saved location, centered between the option and the play time
        GetMapName(text, GetCurrentRegionMapSectionId(), 0);
        fontId = GetFontIdToFit(text, FONT_NORMAL, 0, LOCATION_WIDTH);
        PrintPageText(WIN_PAGE, fontId, text, LOCATION_X + GetStringCenterAlignXOffset(fontId, text, LOCATION_WIDTH), y);

        ptr = ConvertIntToDecimalStringN(text, gSaveBlock2Ptr->playTimeHours, STR_CONV_MODE_LEFT_ALIGN, 3);
        *ptr++ = CHAR_COLON;
        ConvertIntToDecimalStringN(ptr, gSaveBlock2Ptr->playTimeMinutes, STR_CONV_MODE_LEADING_ZEROS, 2);
        PrintRightAligned(text, VALUES_RIGHT, y);
    }
}

static void PrintInfo(u32 row, const u8 *label, u32 number)
{
    DrawPageLabel(WIN_PAGE, FONT_NARROW, label, INFO_X, INFO_ROW_Y(row), INFO_LABEL_WIDTH, TRUE);
    ConvertIntToDecimalStringN(gStringVar1, number, STR_CONV_MODE_LEFT_ALIGN, 4);
    PrintRightAligned(gStringVar1, INFO_RIGHT, INFO_ROW_Y(row));
}

static void DrawMonFloor(u32 slot)
{
    static const u8 sHalfWidths[] = {6, 10, 12, 13, 13, 12, 10, 6};

    for (u32 i = 0; i < ARRAY_COUNT(sHalfWidths); i++)
        FillWindowPixelRect(WIN_PAGE, PIXEL_FILL(MENU_COLOR_SELECTED), MON_X(slot) - sHalfWidths[i],
                            MON_Y(slot) - PAGE_TOP + 9 + i, sHalfWidths[i] * 2, 1);
}

static void DrawSaveInfo(void)
{
    FillWindowPixelRect(WIN_PAGE, PIXEL_FILL(MENU_COLOR_SELECTED), MUGSHOT_X, MUGSHOT_Y, MUGSHOT_WIDTH, MUGSHOT_HEIGHT);
    DrawPageTrainerBackground(WIN_PAGE, MUGSHOT_X - 1, MUGSHOT_Y - 1, 8, 28, MUGSHOT_WIDTH - 2, MUGSHOT_HEIGHT - 2);

    PrintPageText(WIN_PAGE, FONT_NORMAL, gSaveBlock2Ptr->playerName, INFO_X, NAME_Y);
    PrintInfo(0, COMPOUND_STRING("BADGES"), CountBadges());
    if (FlagGet(FLAG_SYS_POKEDEX_GET))
        PrintInfo(1, COMPOUND_STRING("POKéDEX"), IsNationalPokedexEnabled() ? GetNationalPokedexCount(FLAG_GET_CAUGHT)
                                                                            : GetRegionalPokedexCount(FLAG_GET_CAUGHT));
    for (u32 i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
        DrawMonFloor(i);
}

static void DrawPage(void)
{
    static const u8 sBuildIdColors[] = {TEXT_COLOR_TRANSPARENT, MENU_COLOR_EDGE_LIGHT, MENU_COLOR_BAR};

    DrawPageBarWithHelp(WIN_BAR, COMPOUND_STRING("BREEZY EMERALD"), COMPOUND_STRING("{A_BUTTON}OK  {B_BUTTON}BACK"));
    FillWindowPixelBuffer(WIN_PAGE, PIXEL_FILL(0));
    if (sHasSave)
    {
        DrawPagePanel(WIN_PAGE, PANEL_X, SAVE_Y, PANEL_WIDTH, SAVE_HEIGHT);
        DrawPagePanel(WIN_PAGE, PANEL_X, SAVE_BUTTONS_Y, SAVE_BUTTON_WIDTH, BUTTON_HEIGHT);
        DrawPagePanel(WIN_PAGE, PANEL_X + PANEL_WIDTH - SAVE_BUTTON_WIDTH, SAVE_BUTTONS_Y, SAVE_BUTTON_WIDTH, BUTTON_HEIGHT);
        DrawButton(BUTTON_CONTINUE);
        DrawSaveInfo();
    }
    else
    {
        DrawPagePanel(WIN_PAGE, PANEL_X, NO_SAVE_BUTTON_Y(0), PANEL_WIDTH, BUTTON_HEIGHT);
        DrawPagePanel(WIN_PAGE, PANEL_X, NO_SAVE_BUTTON_Y(1), PANEL_WIDTH, BUTTON_HEIGHT);
    }
    DrawButton(BUTTON_NEW_GAME);
    DrawButton(BUTTON_OPTION);
    AddTextPrinterParameterized4(WIN_PAGE, FONT_SMALL_NARROW, PANEL_X + 3, BUILD_ID_Y, 0, 0, sBuildIdColors, TEXT_SKIP_DRAW, sText_BuildId);

    PutWindowTilemap(WIN_BAR);
    PutWindowTilemap(WIN_PAGE);
    CopyWindowToVram(WIN_BAR, COPYWIN_FULL);
    CopyWindowToVram(WIN_PAGE, COPYWIN_FULL);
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
        InitBackgrounds();
        gMain.state++;
        break;
    case 2:
        DrawPage();
        if (sHasSave)
            CreateMenuSprites();
        gMain.state++;
        break;
    case 3:
        if (IsDma3ManagerBusyWithBgCopy())
            break;
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, sReturningFromOptions ? RGB_BLACK : RGB_WHITEALPHA);
        SetVBlankCallback(VBlankCB_ContinueMenu);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
        ShowBg(0);
        ShowBg(1);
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
        DrawButton(previous);
        DrawButton(sMenu->button);
        CopyWindowToVram(WIN_PAGE, COPYWIN_GFX);
    }
}

static void Task_ContinueMenu_Exit(u8 taskId)
{
    MainCallback callback;

    if (gPaletteFade.active)
        return;

    callback = sMenu->exitCallback;
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetVBlankCallback(NULL);
    FreeAllWindowBuffers();
    FreeAllSpritePalettes();
    ResetSpriteData();
    TRY_FREE_AND_SET_NULL(sMenu);
    DestroyTask(taskId);
    SetMainCallback2(callback);
}
