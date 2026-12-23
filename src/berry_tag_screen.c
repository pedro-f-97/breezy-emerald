#include "global.h"
#include "berry_tag_screen.h"
#include "berry.h"
#include "event_object_movement.h"
#include "item_menu.h"
#include "item.h"
#include "item_use.h"
#include "main.h"
#include "menu.h"
#include "text.h"
#include "window.h"
#include "task.h"
#include "menu_helpers.h"
#include "palette.h"
#include "overworld.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "bg.h"
#include "breezy_ui.h"
#include "malloc.h"
#include "scanline_effect.h"
#include "gpu_regs.h"
#include "item_menu_icons.h"
#include "constants/items.h"
#include "constants/rgb.h"
#include "constants/songs.h"

enum
{
    WIN_BAR,
    WIN_PAGE
};

#define PALETTE_PAGE       15
#define PALETTE_BG         2
#define BERRY_X            40
#define BERRY_Y            58
#define DATA_X             86
#define DATA_Y             (22 - PAGE_TOP)
#define DATA_ROW_HEIGHT    19
#define DESCRIPTION_Y      (123 - PAGE_TOP)

struct BerryTagScreenStruct
{
    u16 berryId;
    u16 currentSpriteBerryId;
    u8 berrySpriteId;
};

// EWRAM vars
static EWRAM_DATA struct BerryTagScreenStruct *sBerryTag = NULL;

// const rom data
static const struct BgTemplate sBackgroundTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .priority = 0,
    },
    {
        .bg = 1,
        .charBaseIndex = 0,
        .mapBaseIndex = 28,
        .screenSize = 2, // twice as tall, to slide the page out of the screen
        .priority = 1,
    },
    {
        .bg = 3,
        .charBaseIndex = 2,
        .mapBaseIndex = 30,
        .priority = 3,
    }
};

static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_BAR] = PAGE_BAR_WINDOW(0, PALETTE_PAGE),
    [WIN_PAGE] = PAGE_WINDOW(1, PALETTE_PAGE),
    DUMMY_WIN_TEMPLATE
};

static const u8 *const sBerryFirmnessStrings[] =
{
    [BERRY_FIRMNESS_UNKNOWN]    = COMPOUND_STRING("???"),
    [BERRY_FIRMNESS_VERY_SOFT]  = COMPOUND_STRING("Very soft"),
    [BERRY_FIRMNESS_SOFT]       = COMPOUND_STRING("Soft"),
    [BERRY_FIRMNESS_HARD]       = COMPOUND_STRING("Hard"),
    [BERRY_FIRMNESS_VERY_HARD]  = COMPOUND_STRING("Very hard"),
    [BERRY_FIRMNESS_SUPER_HARD] = COMPOUND_STRING("Super hard")
};

static const u8 *const sFlavorNames[FLAVOR_COUNT] =
{
    [FLAVOR_SPICY]  = COMPOUND_STRING("SPICY"),
    [FLAVOR_DRY]    = COMPOUND_STRING("DRY"),
    [FLAVOR_SWEET]  = COMPOUND_STRING("SWEET"),
    [FLAVOR_BITTER] = COMPOUND_STRING("BITTER"),
    [FLAVOR_SOUR]   = COMPOUND_STRING("SOUR"),
};

// this file's functions
static void CB2_InitBerryTagScreen(void);
static void HandleInitBackgrounds(void);
static void DrawBerryPage(void);
static void DrawBerryData(void);
static void CreateBerrySprite(void);
static bool8 InitBerryTagScreen(void);
static void Task_HandleInput(u8 taskId);
static void Task_CloseBerryTagScreen(u8 taskId);
static void Task_DisplayAnotherBerry(u8 taskId);
static void TryChangeDisplayedBerry(u8 taskId, s8 toMove);
static void HandleBagCursorPositionChange(s8 toMove);

// code
void DoBerryTagScreen(void)
{
    sBerryTag = AllocZeroed(sizeof(*sBerryTag));
    sBerryTag->berryId = ItemIdToBerryType(gSpecialVar_ItemId);
    SetMainCallback2(CB2_InitBerryTagScreen);
}

static void CB2_BerryTagScreen(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static void VblankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_InitBerryTagScreen(void)
{
    while (1)
    {
        if (MenuHelpers_ShouldWaitForLinkRecv() == TRUE)
            break;
        if (InitBerryTagScreen() == TRUE)
            break;
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

static bool8 InitBerryTagScreen(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankHBlankCallbacksToNull();
        ResetVramOamAndBgCntRegs();
        ClearScheduledBgCopiesToVram();
        gMain.state++;
        break;
    case 1:
        ScanlineEffect_Stop();
        gMain.state++;
        break;
    case 2:
        ResetPaletteFade();
        gPaletteFade.bufferTransferDisabled = 1;
        gMain.state++;
        break;
    case 3:
        ResetSpriteData();
        gMain.state++;
        break;
    case 4:
        FreeAllSpritePalettes();
        gMain.state++;
        break;
    case 5:
        if (!MenuHelpers_IsLinkActive())
            ResetTasks();
        gMain.state++;
        break;
    case 6:
        HandleInitBackgrounds();
        gMain.state++;
        break;
    case 7:
        InitWindows(sWindowTemplates);
        DeactivateAllTextPrinters();
        DrawPageBar(WIN_BAR, COMPOUND_STRING("BERRY TAG"));
        PutWindowTilemap(WIN_BAR);
        CopyWindowToVram(WIN_BAR, COPYWIN_FULL);
        gMain.state++;
        break;
    case 8:
        DrawBerryPage();
        PutWindowTilemap(WIN_PAGE);
        CopyWindowToVram(WIN_PAGE, COPYWIN_FULL);
        gMain.state++;
        break;
    case 9:
        CreateBerrySprite();
        gMain.state++;
        break;
    case 10:
        CreateTask(Task_HandleInput, 0);
        gMain.state++;
        break;
    case 11:
        BlendPalettes(PALETTES_ALL, 0x10, RGB_BLACK);
        gMain.state++;
        break;
    case 12:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0x10, 0, RGB_BLACK);
        gPaletteFade.bufferTransferDisabled = 0;
        gMain.state++;
        break;
    default: // done
        SetVBlankCallback(VblankCB);
        SetMainCallback2(CB2_BerryTagScreen);
        return TRUE;
    }

    return FALSE;
}

static void HandleInitBackgrounds(void)
{
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBackgroundTemplates, ARRAY_COUNT(sBackgroundTemplates));
    ResetAllBgsCoordinates();
    LoadEmeraldBackground(3, 0, PALETTE_BG);
    LoadEmeraldPagePalette(PALETTE_PAGE);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    ShowBg(0);
    ShowBg(1);
    ShowBg(3);
}

static bool32 HasBerryAt(s32 offset)
{
    u32 position = gBagPosition.scrollPosition[POCKET_BERRIES] + gBagPosition.cursorPosition[POCKET_BERRIES] + offset;

    return position < NUM_BERRIES && GetBagItemId(POCKET_BERRIES, position) != ITEM_NONE;
}

static void DrawBerryArrow(u32 y, bool32 up, bool32 visible)
{
    for (u32 i = 0; i < 4; i++)
        FillWindowPixelRect(WIN_PAGE, visible ? PIXEL_FILL(MENU_COLOR_LABEL) : PIXEL_FILL(MENU_COLOR_PANEL), BERRY_X - i, up ? y + i : y + 3 - i, i * 2 + 1, 1);
}

static const u8 *GetBerrySizeString(const struct BerryInfo *berryInfo)
{
    u32 inches, fraction;

    if (berryInfo->size == 0)
        return COMPOUND_STRING("???");

    inches = 1000 * berryInfo->size / 254;
    if (inches % 10 > 4)
        inches += 10;
    fraction = (inches % 100) / 10;
    inches /= 100;

    ConvertIntToDecimalStringN(gStringVar1, inches, STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar2, fraction, STR_CONV_MODE_LEFT_ALIGN, 2);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1}.{STR_VAR_2}”"));
    return gStringVar4;
}

static void DrawBerryPage(void)
{
    static const u8 *const sLabels[] =
    {
        COMPOUND_STRING("NAME"),
        COMPOUND_STRING("{NO}"),
        COMPOUND_STRING("SIZE"),
        COMPOUND_STRING("FIRM"),
    };

    FillWindowPixelBuffer(WIN_PAGE, PIXEL_FILL(0));
    DrawPagePanel(WIN_PAGE, 1, 18 - PAGE_TOP, 78, 81);
    DrawPagePanel(WIN_PAGE, 81, 18 - PAGE_TOP, 158, 81);
    DrawPagePanel(WIN_PAGE, 1, 101 - PAGE_TOP, 238, 20);
    DrawPagePanel(WIN_PAGE, 1, DESCRIPTION_Y, 238, 36);

    for (u32 i = 0; i < ARRAY_COUNT(sLabels); i++)
    {
        DrawPageLabel(WIN_PAGE, FONT_NARROW, sLabels[i], DATA_X, DATA_Y + i * DATA_ROW_HEIGHT, 39, TRUE);
        if (i != 0)
            FillWindowPixelRect(WIN_PAGE, PIXEL_FILL(MENU_COLOR_PALE), DATA_X - 1, DATA_Y + i * DATA_ROW_HEIGHT - 3, 150, 1);
    }
    DrawBerryData();
}

static void PrintBerryValue(u32 row, const u8 *value)
{
    u32 y = DATA_Y + row * DATA_ROW_HEIGHT;

    FillWindowPixelRect(WIN_PAGE, PIXEL_FILL(MENU_COLOR_PANEL), DATA_X + 46, y, 100, PAGE_LINE_HEIGHT);
    PrintPageText(WIN_PAGE, FONT_NORMAL, value, DATA_X + 46, y);
}

// What changes from one Berry to another
static void DrawBerryData(void)
{
    const struct BerryInfo *berryInfo = GetBerryInfo(sBerryTag->berryId);
    const u8 flavors[FLAVOR_COUNT] =
    {
        [FLAVOR_SPICY]  = berryInfo->spicy,
        [FLAVOR_DRY]    = berryInfo->dry,
        [FLAVOR_SWEET]  = berryInfo->sweet,
        [FLAVOR_BITTER] = berryInfo->bitter,
        [FLAVOR_SOUR]   = berryInfo->sour,
    };

    DrawBerryArrow(22 - PAGE_TOP, TRUE, HasBerryAt(-1));
    DrawBerryArrow(91 - PAGE_TOP, FALSE, HasBerryAt(1));

    PrintBerryValue(0, berryInfo->name);
    ConvertIntToDecimalStringN(gStringVar1, sBerryTag->berryId, STR_CONV_MODE_LEADING_ZEROS, 2);
    PrintBerryValue(1, gStringVar1);
    PrintBerryValue(2, GetBerrySizeString(berryInfo));
    PrintBerryValue(3, sBerryFirmnessStrings[berryInfo->firmness]);

    for (u32 i = 0; i < FLAVOR_COUNT; i++)
        DrawPageLabel(WIN_PAGE, FONT_NARROW, sFlavorNames[i], 6 + i * 46, 103 - PAGE_TOP, 44, flavors[i] != 0);

    FillWindowPixelRect(WIN_PAGE, PIXEL_FILL(MENU_COLOR_PANEL), 4, DESCRIPTION_Y + 2, 232, 31);
    PrintPageText(WIN_PAGE, FONT_NORMAL, berryInfo->description1, 7, DESCRIPTION_Y + 1);
    PrintPageText(WIN_PAGE, FONT_NORMAL, berryInfo->description2, 7, DESCRIPTION_Y + 1 + PAGE_LINE_HEIGHT);
}

static void CreateBerrySprite(void)
{
    sBerryTag->currentSpriteBerryId = sBerryTag->berryId;
    sBerryTag->berrySpriteId = CreateBerryTagSprite(sBerryTag->currentSpriteBerryId, BERRY_X, BERRY_Y);
}

static void DestroyBerrySprite(void)
{
    DestroyBerryIconSprite(sBerryTag->berrySpriteId, sBerryTag->currentSpriteBerryId, TRUE);
}

static void PrepareToCloseBerryTagScreen(u8 taskId)
{
    PlaySE(SE_SELECT);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 0x10, RGB_BLACK);
    gTasks[taskId].func = Task_CloseBerryTagScreen;
}

static void Task_CloseBerryTagScreen(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DestroyBerrySprite();
        Free(sBerryTag);
        FreeAllWindowBuffers();
        SetMainCallback2(CB2_ReturnToBagMenuPocket);
        DestroyTask(taskId);
    }
}

static void Task_HandleInput(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        u16 arrowKeys = JOY_REPEAT(DPAD_ANY);
        if (arrowKeys == DPAD_UP)
            TryChangeDisplayedBerry(taskId, -1);
        else if (arrowKeys == DPAD_DOWN)
            TryChangeDisplayedBerry(taskId, 1);
        else if (JOY_NEW(A_BUTTON | B_BUTTON))
            PrepareToCloseBerryTagScreen(taskId);
    }
}

#define tOffset    data[0]
#define tDirection data[1]
#define tRedrawn   data[2]

static void TryChangeDisplayedBerry(u8 taskId, s8 toMove)
{
    s16 *data = gTasks[taskId].data;

    if (HasBerryAt(toMove))
    {
        tOffset = 0;
        tDirection = toMove;
        tRedrawn = FALSE;
        PlaySE(SE_SELECT);
        HandleBagCursorPositionChange(toMove);
        gTasks[taskId].func = Task_DisplayAnotherBerry;
    }
}

static void HandleBagCursorPositionChange(s8 toMove)
{
    u16 *scrollPos = &gBagPosition.scrollPosition[POCKET_BERRIES];
    u16 *cursorPos = &gBagPosition.cursorPosition[POCKET_BERRIES];
    if (toMove > 0)
    {
        if (*cursorPos < 4 || GetBagItemId(POCKET_BERRIES, *scrollPos + 8) == 0)
            *cursorPos += toMove;
        else
            *scrollPos += toMove;
    }
    else
    {
        if (*cursorPos > 3 || *scrollPos == 0)
            *cursorPos += toMove;
        else
            *scrollPos += toMove;
    }

    sBerryTag->berryId = ItemIdToBerryType(GetBagItemId(POCKET_BERRIES, *scrollPos + *cursorPos));
}

#define DISPLAY_SPEED 24
#define PAGE_HEIGHT   (DISPLAY_HEIGHT - PAGE_TOP) // hides the whole page, a multiple of the speed

// Slides the page out of the screen, draws the other Berry on it and slides it in from the other side
static void Task_DisplayAnotherBerry(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (IsDma3ManagerBusyWithBgCopy())
        return;

    // Sprites are drawn one frame later than the background, which moves here to where the Berry is now
    ChangeBgY(1, tOffset * 256, BG_COORD_SET);
    if (tRedrawn && tOffset == 0)
    {
        gTasks[taskId].func = Task_HandleInput;
        return;
    }

    tOffset += tDirection * DISPLAY_SPEED;
    if (!tRedrawn && abs(tOffset) > PAGE_HEIGHT)
    {
        tRedrawn = TRUE;
        tOffset = -tDirection * PAGE_HEIGHT;
        DestroyBerrySprite();
        CreateBerrySprite();
        DrawBerryData();
        CopyWindowToVram(WIN_PAGE, COPYWIN_GFX);
    }

    gSprites[sBerryTag->berrySpriteId].y2 = -tOffset;
    gSprites[sBerryTag->berrySpriteId].invisible = (tOffset > BERRY_Y + 32); // above the screen it would wrap around
}
