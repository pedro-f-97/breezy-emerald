#include "global.h"
#include "option_menu.h"
#include "bg.h"
#include "breezy_ui.h"
#include "gpu_regs.h"
#include "main.h"
#include "menu.h"
#include "palette.h"
#include "scanline_effect.h"
#include "sprite.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/rgb.h"

enum
{
    MENUITEM_TEXTSPEED,
    MENUITEM_BATTLESCENE,
    MENUITEM_FIELDMOVES, // Breezy Emerald: replaces BATTLE STYLE (locked to SET by B_FORCE_SET_STYLE)
    MENUITEM_AUTORUN, // Breezy Emerald: replaces SOUND
    MENUITEM_BUTTONMODE,
    MENUITEM_CANCEL,
    MENUITEM_COUNT,
};

enum
{
    WIN_BAR,
    WIN_PAGE
};

#define tMenuSelection data[0]
#define tChoices       (&data[1]) // the choice of each option, in the order of the menu

#define MAX_CHOICES        3
#define PALETTE_PAGE       15
#define PALETTE_BG         2
#define OPTIONS_Y          (21 - PAGE_TOP)
#define CHOICES_X          102
#define CHOICES_WIDTH      132
#define DESCRIPTION_Y      (123 - PAGE_TOP)

static void Task_OptionMenuFadeIn(u8 taskId);
static void Task_OptionMenuProcessInput(u8 taskId);
static void Task_OptionMenuSave(u8 taskId);
static void Task_OptionMenuFadeOut(u8 taskId);
static void DrawOption(u32 item, u32 choice, bool32 selected);
static void DrawDescription(u32 item);

struct Option
{
    const u8 *name;
    const u8 *description;
    const u8 *choices[MAX_CHOICES];
};

static const struct Option sOptions[MENUITEM_COUNT] =
{
    [MENUITEM_TEXTSPEED] =
    {
        .name = COMPOUND_STRING("TEXT SPEED"),
        .description = COMPOUND_STRING("How fast the text of messages appears."),
        .choices = {COMPOUND_STRING("FAST"), COMPOUND_STRING("INSTANT")}, // Breezy Emerald: SLOW and MID removed
    },
    [MENUITEM_BATTLESCENE] =
    {
        .name = COMPOUND_STRING("BATTLE SCENE"),
        .description = COMPOUND_STRING("Show or skip the animations of moves\nin battle."),
        .choices = {COMPOUND_STRING("ON"), COMPOUND_STRING("OFF")},
    },
    [MENUITEM_FIELDMOVES] =
    {
        .name = COMPOUND_STRING("FIELD MOVES"),
        .description = COMPOUND_STRING("Use HM moves at once, or ask first.\nDive always asks."),
        .choices = {COMPOUND_STRING("AUTO"), COMPOUND_STRING("ASK")},
    },
    [MENUITEM_AUTORUN] =
    {
        .name = COMPOUND_STRING("AUTO-RUN"),
        .description = COMPOUND_STRING("Run without holding the B Button.\nHold it to walk."),
        .choices = {COMPOUND_STRING("OFF"), COMPOUND_STRING("ON")},
    },
    [MENUITEM_BUTTONMODE] =
    {
        .name = COMPOUND_STRING("BUTTON MODE"),
        .description = COMPOUND_STRING("LR: L and R also change pages.\nL=A: L also works as the A Button."),
        .choices = {COMPOUND_STRING("NORMAL"), COMPOUND_STRING("LR"), COMPOUND_STRING("L=A")},
    },
    [MENUITEM_CANCEL] =
    {
        .name = COMPOUND_STRING("CANCEL"),
        .description = COMPOUND_STRING("Save the options and go back."),
    },
};

static const struct WindowTemplate sOptionMenuWinTemplates[] =
{
    [WIN_BAR] = PAGE_BAR_WINDOW(0, PALETTE_PAGE),
    [WIN_PAGE] = PAGE_WINDOW(0, PALETTE_PAGE),
    DUMMY_WIN_TEMPLATE
};

static const struct BgTemplate sOptionMenuBgTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .priority = 0,
    },
    {
        .bg = 3,
        .charBaseIndex = 2,
        .mapBaseIndex = 30,
        .priority = 3,
    }
};

static void MainCB2(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

void CB2_InitOptionMenu(void)
{
    switch (gMain.state)
    {
    default:
    case 0:
        SetVBlankCallback(NULL);
        gMain.state++;
        break;
    case 1:
        DmaClearLarge16(3, (void *)(VRAM), VRAM_SIZE, 0x1000);
        DmaClear32(3, OAM, OAM_SIZE);
        DmaClear16(3, PLTT, PLTT_SIZE);
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sOptionMenuBgTemplates, ARRAY_COUNT(sOptionMenuBgTemplates));
        ChangeBgX(0, 0, BG_COORD_SET);
        ChangeBgY(0, 0, BG_COORD_SET);
        ChangeBgX(3, 0, BG_COORD_SET);
        ChangeBgY(3, 0, BG_COORD_SET);
        InitWindows(sOptionMenuWinTemplates);
        DeactivateAllTextPrinters();
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
        gMain.state++;
        break;
    case 2:
        ResetPaletteFade();
        ScanlineEffect_Stop();
        ResetTasks();
        ResetSpriteData();
        gMain.state++;
        break;
    case 3:
        LoadEmeraldBackground(3, 0, PALETTE_BG);
        LoadEmeraldPagePalette(PALETTE_PAGE);
        gMain.state++;
        break;
    case 4:
        DrawPageBar(WIN_BAR, COMPOUND_STRING("OPTION"));
        FillWindowPixelBuffer(WIN_PAGE, PIXEL_FILL(0));
        DrawPagePanel(WIN_PAGE, 1, 18 - PAGE_TOP, 238, 103);
        DrawPagePanel(WIN_PAGE, 1, DESCRIPTION_Y, 238, 36);
        gMain.state++;
        break;
    case 5:
    {
        s16 *data = gTasks[CreateTask(Task_OptionMenuFadeIn, 0)].data;

        tMenuSelection = 0;
        tChoices[MENUITEM_TEXTSPEED] = (gSaveBlock2Ptr->optionsTextSpeed == OPTIONS_TEXT_SPEED_INSTANT); // Breezy Emerald: SLOW and MID are shown and saved as FAST
        tChoices[MENUITEM_BATTLESCENE] = gSaveBlock2Ptr->optionsBattleSceneOff;
        tChoices[MENUITEM_FIELDMOVES] = gSaveBlock2Ptr->optionsFieldMovesAsk;
        tChoices[MENUITEM_AUTORUN] = gSaveBlock2Ptr->optionsAutoRun;
        tChoices[MENUITEM_BUTTONMODE] = gSaveBlock2Ptr->optionsButtonMode;

        for (u32 i = 0; i < MENUITEM_COUNT; i++)
            DrawOption(i, tChoices[i], i == tMenuSelection);
        DrawDescription(tMenuSelection);

        PutWindowTilemap(WIN_BAR);
        PutWindowTilemap(WIN_PAGE);
        CopyWindowToVram(WIN_BAR, COPYWIN_GFX);
        CopyWindowToVram(WIN_PAGE, COPYWIN_FULL);
        ShowBg(0);
        ShowBg(3);
        gMain.state++;
        break;
    }
    case 6:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        SetVBlankCallback(VBlankCB);
        SetMainCallback2(MainCB2);
        return;
    }
}

static void Task_OptionMenuFadeIn(u8 taskId)
{
    if (!gPaletteFade.active)
        gTasks[taskId].func = Task_OptionMenuProcessInput;
}

static u32 CountChoices(u32 item)
{
    u32 count = 0;

    while (count < MAX_CHOICES && sOptions[item].choices[count] != NULL)
        count++;
    return count;
}

static void Task_OptionMenuProcessInput(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 previous = tMenuSelection;
    u32 numChoices = CountChoices(previous);

    if (JOY_NEW(B_BUTTON) || (JOY_NEW(A_BUTTON) && previous == MENUITEM_CANCEL))
    {
        gTasks[taskId].func = Task_OptionMenuSave;
    }
    else if (JOY_NEW(DPAD_UP | DPAD_DOWN))
    {
        tMenuSelection = (previous + (JOY_NEW(DPAD_UP) ? MENUITEM_COUNT - 1 : 1)) % MENUITEM_COUNT;
        DrawOption(previous, tChoices[previous], FALSE);
        DrawOption(tMenuSelection, tChoices[tMenuSelection], TRUE);
        DrawDescription(tMenuSelection);
        CopyWindowToVram(WIN_PAGE, COPYWIN_GFX);
    }
    else if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT) && numChoices != 0)
    {
        tChoices[previous] = (tChoices[previous] + (JOY_NEW(DPAD_LEFT) ? numChoices - 1 : 1)) % numChoices;
        DrawOption(previous, tChoices[previous], TRUE);
        CopyWindowToVram(WIN_PAGE, COPYWIN_GFX);
    }
}

static void Task_OptionMenuSave(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    gSaveBlock2Ptr->optionsTextSpeed = tChoices[MENUITEM_TEXTSPEED] ? OPTIONS_TEXT_SPEED_INSTANT : OPTIONS_TEXT_SPEED_FAST;
    gSaveBlock2Ptr->optionsBattleSceneOff = tChoices[MENUITEM_BATTLESCENE];
    gSaveBlock2Ptr->optionsFieldMovesAsk = tChoices[MENUITEM_FIELDMOVES];
    gSaveBlock2Ptr->optionsAutoRun = tChoices[MENUITEM_AUTORUN];
    gSaveBlock2Ptr->optionsButtonMode = tChoices[MENUITEM_BUTTONMODE];

    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_OptionMenuFadeOut;
}

static void Task_OptionMenuFadeOut(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DestroyTask(taskId);
        FreeAllWindowBuffers();
        SetMainCallback2(gMain.savedCallback);
    }
}

static void DrawOption(u32 item, u32 choice, bool32 selected)
{
    u32 y = OPTIONS_Y + item * PAGE_LINE_HEIGHT;
    u32 numChoices = CountChoices(item);

    FillWindowPixelRect(WIN_PAGE, selected ? PIXEL_FILL(MENU_COLOR_SELECTED) : PIXEL_FILL(MENU_COLOR_PANEL), 4, y, 232, PAGE_LINE_HEIGHT);
    if (selected)
    {
        for (u32 i = 0; i < 5; i++)
            FillWindowPixelRect(WIN_PAGE, PIXEL_FILL(MENU_COLOR_TEXT), 7 + i, y + 3 + i, 1, 9 - i * 2);
    }
    PrintPageText(WIN_PAGE, FONT_NORMAL, sOptions[item].name, 15, y);

    for (u32 i = 0; i < numChoices; i++)
    {
        const u8 *text = sOptions[item].choices[i];
        u32 width = CHOICES_WIDTH / numChoices;
        u32 x = CHOICES_X + i * width;

        if (i == choice)
            DrawPageLabel(WIN_PAGE, FONT_NORMAL, text, x, y, width - 2, TRUE);
        else
            PrintInactivePageText(WIN_PAGE, FONT_NORMAL, text, x + (width - 1 - GetStringWidth(FONT_NORMAL, text, 0)) / 2, y,
                                  selected ? MENU_COLOR_INACTIVE_SHADOW : MENU_COLOR_PALE);
    }
}

static void DrawDescription(u32 item)
{
    FillWindowPixelRect(WIN_PAGE, PIXEL_FILL(MENU_COLOR_PANEL), 4, DESCRIPTION_Y + 3, 232, 30);
    PrintPageText(WIN_PAGE, FONT_NORMAL, sOptions[item].description, 7, DESCRIPTION_Y + 1);
}
