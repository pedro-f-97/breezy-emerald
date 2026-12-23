#include "global.h"
#include "naming_screen.h"
#include "breezy_ui.h"
#include "malloc.h"
#include "palette.h"
#include "task.h"
#include "sprite.h"
#include "string_util.h"
#include "window.h"
#include "bg.h"
#include "gpu_regs.h"
#include "pokemon.h"
#include "field_specials.h"
#include "field_player_avatar.h"
#include "event_object_movement.h"
#include "event_data.h"
#include "pokemon_storage_system.h"
#include "graphics.h"
#include "international_string_util.h"
#include "sound.h"
#include "strings.h"
#include "pokemon_icon.h"
#include "menu.h"
#include "text.h"
#include "walda_phrase.h"
#include "main.h"
#include "constants/event_objects.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// A page in the emerald style (see breezy_ui.h): the icon and the name on top, the keyboard
// with its three pages on the left and the three buttons on the right.

#define KBROW_COUNT 4
#define KBCOL_COUNT 8

#define GFXTAG_RIVAL   255
#define PALTAG_RIVAL   255
#define PALTAG_PC_ICON 0

enum {
    WIN_BAR,
    WIN_PAGE,
};

// In the order that the pages are cycled in, which is also that of the tabs
enum {
    KBPAGE_LETTERS_UPPER,
    KBPAGE_LETTERS_LOWER,
    KBPAGE_SYMBOLS,
    KBPAGE_COUNT,
};

enum {
    BUTTON_PAGE,
    BUTTON_BACK,
    BUTTON_OK,
    BUTTON_COUNT,
};

// states for Task_NamingScreen
enum {
    STATE_FADE_IN,
    STATE_HANDLE_INPUT,
    STATE_EXIT,
};

#define PAGE_PALETTE_ID       0
#define BACKGROUND_PALETTE_ID 1

// Coordinates on the page
#define PANEL_X               1
#define PANEL_RIGHT           (DISPLAY_WIDTH - 1)
#define NAME_PANEL_Y          2
#define NAME_PANEL_HEIGHT     41
#define KEYS_PANEL_Y          (NAME_PANEL_Y + NAME_PANEL_HEIGHT + 3)
#define KEYS_PANEL_HEIGHT     97
#define KEYS_PANEL_WIDTH      170
#define BUTTONS_X             (PANEL_X + KEYS_PANEL_WIDTH + 2)
#define NAME_X                62
#define NAME_WIDTH            172
#define NAME_Y                13
#define NAME_LETTER_WIDTH     13 // narrower if they do not fit
#define GENDER_X              224
#define TAB_X                 7
#define TAB_WIDTH             51
#define TAB_Y                 48
#define KEY_X                 8
#define KEY_Y                 66
#define KEY_WIDTH             14
#define KEY_ROW_HEIGHT        18
#define BUTTON_X              (BUTTONS_X + 4)
#define BUTTON_WIDTH          58
#define BUTTON_Y              50
#define BUTTON_HEIGHT         28

// Center of the icon on the screen
#define ICON_X                25
#define ICON_Y                37

struct NamingScreenTemplate
{
    u8 copyExistingString;
    u8 maxChars;
    u8 addGenderIcon;
    void (*createIcon)(void);
    const u8 *title;
};

struct NamingScreenData
{
    u8 textBuffer[16];
    u8 state;
    u8 currentPage;
    s8 cursorX; // equal to the column count if on a button
    s8 cursorY;
    u8 keyRow; // to go back from the middle button
    const struct NamingScreenTemplate *template;
    u8 templateNum;
    u8 *destBuffer;
    enum Species monSpecies;
    u16 monGender;
    u32 monPersonality;
    MainCallback returnCallback;
};

EWRAM_DATA static struct NamingScreenData *sNamingScreen = NULL;

static const u8 sIconBackground_Gfx[] = INCGFX_U8("graphics/naming_screen/icon_bg.png", ".4bpp");
static const u8 sPCIconOff_Gfx[] = INCGFX_U8("graphics/naming_screen/pc_icon_off.png", ".4bpp");
static const u8 sPCIconOn_Gfx[] = INCGFX_U8("graphics/naming_screen/pc_icon_on.png", ".4bpp");
static const u16 sRival_Gfx[] = INCGFX_U16("graphics/naming_screen/rival.png", ".4bpp");
static const u16 sRival_Pal[] = INCGFX_U16("graphics/naming_screen/rival.pal", ".gbapal");

static const struct BgTemplate sBgTemplates[] =
{
    { .bg = 0, .charBaseIndex = 0, .mapBaseIndex = 30, .priority = 1 }, // page
    { .bg = 1, .charBaseIndex = 2, .mapBaseIndex = 31, .priority = 2 }, // background
};

static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_BAR] = PAGE_BAR_WINDOW(0, PAGE_PALETTE_ID),
    [WIN_PAGE] = PAGE_WINDOW(0, PAGE_PALETTE_ID),
    DUMMY_WIN_TEMPLATE
};

static const u8 sKeyboardChars[KBPAGE_COUNT][KBROW_COUNT][KBCOL_COUNT] = {
    [KBPAGE_LETTERS_LOWER] = {
        __("abcdef ."),
        __("ghijkl ,"),
        __("mnopqrs "),
        __("tuvwxyz "),
    },
    [KBPAGE_LETTERS_UPPER] = {
        __("ABCDEF ."),
        __("GHIJKL ,"),
        __("MNOPQRS "),
        __("TUVWXYZ "),
    },
    [KBPAGE_SYMBOLS] = {
        __("01234   "),
        __("56789   "),
        __("!?♂♀/-  "),
        __("…“”‘'   "),
    }
};

static const u8 sPageColumnCounts[KBPAGE_COUNT] = {
    [KBPAGE_LETTERS_LOWER] = KBCOL_COUNT,
    [KBPAGE_LETTERS_UPPER] = KBCOL_COUNT,
    [KBPAGE_SYMBOLS]       = 6
};

static const u8 sPageColumnXPos[KBPAGE_COUNT][KBCOL_COUNT] = {
    [KBPAGE_LETTERS_LOWER] = {0, 14, 28, 60, 74, 88, 102, 142},
    [KBPAGE_LETTERS_UPPER] = {0, 14, 28, 60, 74, 88, 102, 142},
    [KBPAGE_SYMBOLS]       = {6, 32, 58, 84, 110, 136}
};

static void CB2_LoadNamingScreen(void);
static void NamingScreen_Init(void);
static void NamingScreen_InitBGs(void);
static void Task_NamingScreen(u8 taskId);
static void HandleInput(void);
static void ExitNamingScreen(u8 taskId);
static void DrawPage(void);
static void DrawName(void);
static void DrawTabs(void);
static void DrawKeyboard(void);
static void DrawKey(u32 x, u32 y);
static void DrawButton(u32 button);
static void CB2_NamingScreen(void);
static void VBlankCB_NamingScreen(void);

static const struct NamingScreenTemplate *const sNamingScreenTemplates[];

void DoNamingScreen(u8 templateNum, u8 *destBuffer, u16 monSpeciesOrPlayerGender, u16 monGender, u32 monPersonality, MainCallback returnCallback)
{
    sNamingScreen = Alloc(sizeof(struct NamingScreenData));
    if (!sNamingScreen)
    {
        SetMainCallback2(returnCallback);
    }
    else
    {
        sNamingScreen->templateNum = templateNum;
        sNamingScreen->monSpecies = monSpeciesOrPlayerGender;
        sNamingScreen->monGender = monGender;
        sNamingScreen->monPersonality = monPersonality;
        sNamingScreen->destBuffer = destBuffer;
        sNamingScreen->returnCallback = returnCallback;

        if (templateNum == NAMING_SCREEN_PLAYER)
            StartTimer1();

        SetMainCallback2(CB2_LoadNamingScreen);
    }
}

static void CB2_LoadNamingScreen(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        SetHBlankCallback(NULL);
        NamingScreen_Init();
        gMain.state++;
        break;
    case 1:
        ResetPaletteFade();
        ResetSpriteData();
        FreeAllSpritePalettes();
        ResetTasks();
        NamingScreen_InitBGs();
        gMain.state++;
        break;
    case 2:
        DrawPage();
        sNamingScreen->template->createIcon();
        gMain.state++;
        break;
    default:
        if (IsDma3ManagerBusyWithBgCopy())
            break;
        BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        ShowBg(0);
        ShowBg(1);
        SetVBlankCallback(VBlankCB_NamingScreen);
        CreateTask(Task_NamingScreen, 2);
        SetMainCallback2(CB2_NamingScreen);
        break;
    }
}

static void NamingScreen_Init(void)
{
    sNamingScreen->state = STATE_FADE_IN;
    sNamingScreen->template = sNamingScreenTemplates[sNamingScreen->templateNum];
    sNamingScreen->currentPage = KBPAGE_LETTERS_UPPER;
    sNamingScreen->cursorX = 0;
    sNamingScreen->cursorY = 0;
    sNamingScreen->keyRow = 0;
    memset(sNamingScreen->textBuffer, EOS, sizeof(sNamingScreen->textBuffer));
    if (sNamingScreen->template->copyExistingString)
        StringCopy(sNamingScreen->textBuffer, sNamingScreen->destBuffer);
    gKeyRepeatStartDelay = 16;
}

static void NamingScreen_InitBGs(void)
{
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0);
    DmaClearLarge16(3, (void *)VRAM, VRAM_SIZE, 0x1000);
    DmaClear32(3, (void *)OAM, OAM_SIZE);
    DmaClear16(3, (void *)PLTT, PLTT_SIZE);

    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
    for (u32 bg = 0; bg < ARRAY_COUNT(sBgTemplates); bg++)
    {
        ChangeBgX(bg, 0, BG_COORD_SET);
        ChangeBgY(bg, 0, BG_COORD_SET);
    }
    LoadEmeraldBackground(1, 0, BACKGROUND_PALETTE_ID);
    LoadEmeraldPagePalette(PAGE_PALETTE_ID);
    InitWindows(sWindowTemplates);
    DeactivateAllTextPrinters();

    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
}

static void CB2_NamingScreen(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB_NamingScreen(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void Task_NamingScreen(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    switch (sNamingScreen->state)
    {
    case STATE_FADE_IN:
        sNamingScreen->state++;
        break;
    case STATE_HANDLE_INPUT:
        HandleInput();
        break;
    case STATE_EXIT:
        ExitNamingScreen(taskId);
        break;
    }
}

static void ExitNamingScreen(u8 taskId)
{
    if (sNamingScreen->templateNum == NAMING_SCREEN_PLAYER)
        SeedRngAndSetTrainerId();
    if (sNamingScreen->templateNum == NAMING_SCREEN_CAUGHT_MON
     && CalculatePlayerPartyCount() < PARTY_SIZE)
        SetMainCallback2(BattleMainCB2);
    else
        SetMainCallback2(sNamingScreen->returnCallback);
    DestroyTask(taskId);
    FreeAllWindowBuffers();
    FREE_AND_SET_NULL(sNamingScreen);
}

//--------------------------------------------------
// Cursor
//--------------------------------------------------

static u32 GetColumnCount(void)
{
    return sPageColumnCounts[sNamingScreen->currentPage];
}

static bool32 IsCursorOnButton(void)
{
    return sNamingScreen->cursorX == GetColumnCount();
}

static void SetCursorPos(s32 x, s32 y)
{
    s32 previousX = sNamingScreen->cursorX;
    s32 previousY = sNamingScreen->cursorY;
    bool32 wasOnButton = IsCursorOnButton();

    sNamingScreen->cursorX = x;
    sNamingScreen->cursorY = y;
    if (wasOnButton)
        DrawButton(previousY);
    else
        DrawKey(previousX, previousY);
    if (IsCursorOnButton())
        DrawButton(y);
    else
        DrawKey(x, y);
}

static void MoveCursorToOKButton(void)
{
    SetCursorPos(GetColumnCount(), BUTTON_OK);
}

static void MoveCursorHorizontally(s32 delta)
{
    static const u8 sKeyRowToButton[KBROW_COUNT] = {BUTTON_PAGE, BUTTON_BACK, BUTTON_BACK, BUTTON_OK};
    static const u8 sButtonToKeyRow[BUTTON_COUNT] = {0, 0, KBROW_COUNT - 1};
    s32 columns = GetColumnCount();
    s32 x = sNamingScreen->cursorX + delta;
    s32 y = sNamingScreen->cursorY;

    if (x < 0)
        x = columns;
    if (x > columns)
        x = 0;

    if (x == columns)
    {
        sNamingScreen->keyRow = y;
        y = sKeyRowToButton[y];
    }
    else if (IsCursorOnButton())
    {
        // From the middle button, go to the row that the cursor was on
        y = (y == BUTTON_BACK) ? sNamingScreen->keyRow : sButtonToKeyRow[y];
    }
    SetCursorPos(x, y);
}

static void MoveCursorVertically(s32 delta)
{
    s32 rows = IsCursorOnButton() ? BUTTON_COUNT : KBROW_COUNT;
    s32 y = (sNamingScreen->cursorY + delta + rows) % rows;

    if (IsCursorOnButton() && y != BUTTON_BACK)
        sNamingScreen->keyRow = (y == BUTTON_PAGE) ? 1 : 2;
    SetCursorPos(sNamingScreen->cursorX, y);
}

//--------------------------------------------------
// Text entry
//--------------------------------------------------

static u32 GetTextEntryPosition(void)
{
    u32 i;

    for (i = 0; i < sNamingScreen->template->maxChars - 1; i++)
    {
        if (sNamingScreen->textBuffer[i] == EOS)
            break;
    }
    return i;
}

static void DeleteTextCharacter(void)
{
    u32 i;

    for (i = sNamingScreen->template->maxChars - 1; i > 0; i--)
    {
        if (sNamingScreen->textBuffer[i] != EOS)
            break;
    }
    sNamingScreen->textBuffer[i] = EOS;
    DrawName();
    PlaySE(SE_BALL);
}

static void SwapKeyboardPage(void)
{
    bool32 onButton = IsCursorOnButton();

    sNamingScreen->currentPage = (sNamingScreen->currentPage + 1) % KBPAGE_COUNT;
    if (onButton)
        sNamingScreen->cursorX = GetColumnCount();
    else if (sNamingScreen->cursorX >= GetColumnCount())
        sNamingScreen->cursorX = GetColumnCount() - 1;
    DrawTabs();
    DrawKeyboard();
    PlaySE(SE_WIN_OPEN);
}

static void AddTextCharacter(void)
{
    sNamingScreen->textBuffer[GetTextEntryPosition()] = sKeyboardChars[sNamingScreen->currentPage][sNamingScreen->cursorY][sNamingScreen->cursorX];
    DrawName();
    PlaySE(SE_SELECT);

    if (AUTO_LOWERCASE_KEYBOARD >= GEN_6 && sNamingScreen->currentPage == KBPAGE_LETTERS_UPPER && GetTextEntryPosition() == 1)
        SwapKeyboardPage();
    if (sNamingScreen->textBuffer[sNamingScreen->template->maxChars - 1] != EOS)
        MoveCursorToOKButton();
}

static void SaveInputText(void)
{
    for (u32 i = 0; i < sNamingScreen->template->maxChars; i++)
    {
        // destBuffer contains the default text, we overwrite it only if the input/textBuffer contains a non blank character
        if (sNamingScreen->textBuffer[i] != CHAR_SPACE && sNamingScreen->textBuffer[i] != EOS)
        {
            StringCopyN(sNamingScreen->destBuffer, sNamingScreen->textBuffer, sNamingScreen->template->maxChars + 1);
            break;
        }
    }
}

static void PressButton(u32 button)
{
    switch (button)
    {
    case BUTTON_PAGE:
        SwapKeyboardPage();
        break;
    case BUTTON_BACK:
        DeleteTextCharacter();
        break;
    case BUTTON_OK:
        PlaySE(SE_SELECT);
        SaveInputText();
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        sNamingScreen->state = STATE_EXIT;
        break;
    }
}

static void HandleInput(void)
{
    if (JOY_NEW(A_BUTTON))
    {
        if (IsCursorOnButton())
            PressButton(sNamingScreen->cursorY);
        else
            AddTextCharacter();
    }
    else if (JOY_NEW(B_BUTTON))
        DeleteTextCharacter();
    else if (JOY_NEW(SELECT_BUTTON))
        SwapKeyboardPage();
    else if (JOY_NEW(START_BUTTON))
        MoveCursorToOKButton();
    else if (JOY_REPEAT(DPAD_RIGHT))
        MoveCursorHorizontally(1);
    else if (JOY_REPEAT(DPAD_LEFT))
        MoveCursorHorizontally(-1);
    else if (JOY_REPEAT(DPAD_DOWN))
        MoveCursorVertically(1);
    else if (JOY_REPEAT(DPAD_UP))
        MoveCursorVertically(-1);
    else
        return;
    CopyWindowToVram(WIN_PAGE, COPYWIN_GFX);
}

//--------------------------------------------------
// Drawing
//--------------------------------------------------

static void PrintOnGreen(u32 fontId, const u8 *text, u32 x, u32 y)
{
    static const u8 sColors[] = {TEXT_COLOR_TRANSPARENT, MENU_COLOR_PANEL, MENU_COLOR_OUTLINE};

    AddTextPrinterParameterized4(WIN_PAGE, fontId, x, y, 0, 0, sColors, TEXT_SKIP_DRAW, text);
}

static void DrawGenderSymbol(void)
{
    static const u8 sColors[] = {TEXT_COLOR_TRANSPARENT, MENU_COLOR_DIMMED, MENU_COLOR_SHADOW};
    const u8 *symbol = (sNamingScreen->monGender == MON_FEMALE) ? gText_FemaleSymbol : gText_MaleSymbol;

    LoadPageGenderColor(PAGE_PALETTE_ID, sNamingScreen->monGender);
    AddTextPrinterParameterized4(WIN_PAGE, FONT_NORMAL, GENDER_X, NAME_Y, 0, 0, sColors, TEXT_SKIP_DRAW, symbol);
}

static void DrawPage(void)
{
    u8 title[64];
    u8 *ptr = title;

    if (sNamingScreen->template->addGenderIcon)
        ptr = StringCopy(ptr, GetSpeciesName(sNamingScreen->monSpecies));
    StringCopy(ptr, sNamingScreen->template->title);
    DrawPageBarWithHelp(WIN_BAR, title, COMPOUND_STRING("{A_BUTTON}TYPE"));

    FillWindowPixelBuffer(WIN_PAGE, PIXEL_FILL(0));
    DrawPagePanel(WIN_PAGE, PANEL_X, NAME_PANEL_Y, PANEL_RIGHT - PANEL_X, NAME_PANEL_HEIGHT);
    DrawPagePanel(WIN_PAGE, PANEL_X, KEYS_PANEL_Y, KEYS_PANEL_WIDTH, KEYS_PANEL_HEIGHT);
    DrawPagePanel(WIN_PAGE, BUTTONS_X, KEYS_PANEL_Y, PANEL_RIGHT - BUTTONS_X, KEYS_PANEL_HEIGHT);
    BlitBitmapToWindow(WIN_PAGE, sIconBackground_Gfx, PANEL_X + 2, NAME_PANEL_Y + 2, 48, 40);

    DrawName();
    DrawTabs();
    DrawKeyboard();
    for (u32 i = 0; i < BUTTON_COUNT; i++)
        DrawButton(i);
    if (sNamingScreen->template->addGenderIcon && sNamingScreen->monGender != MON_GENDERLESS)
        DrawGenderSymbol();

    PutWindowTilemap(WIN_BAR);
    PutWindowTilemap(WIN_PAGE);
    CopyWindowToVram(WIN_BAR, COPYWIN_FULL);
    CopyWindowToVram(WIN_PAGE, COPYWIN_FULL);
}

static void DrawName(void)
{
    u32 maxChars = sNamingScreen->template->maxChars;
    u32 position = GetTextEntryPosition();
    u32 letterWidth = min(NAME_LETTER_WIDTH, NAME_WIDTH / maxChars);
    u32 lineWidth = letterWidth - 3;

    FillWindowPixelRect(WIN_PAGE, PIXEL_FILL(MENU_COLOR_PANEL), NAME_X, NAME_Y, letterWidth * maxChars, 18);
    for (u32 i = 0; i < maxChars; i++)
    {
        u32 x = NAME_X + i * letterWidth;
        u8 text[] = {sNamingScreen->textBuffer[i], EOS};

        PrintPageText(WIN_PAGE, FONT_NORMAL, text, x + GetStringCenterAlignXOffset(FONT_NORMAL, text, lineWidth), NAME_Y);
        FillWindowPixelRect(WIN_PAGE, i == position ? PIXEL_FILL(MENU_COLOR_LABEL) : PIXEL_FILL(MENU_COLOR_EDGE_LIGHT), x, NAME_Y + 16, lineWidth, 2);
    }
}

static void DrawTabs(void)
{
    static const u8 *const sTexts[KBPAGE_COUNT] =
    {
        [KBPAGE_LETTERS_UPPER] = COMPOUND_STRING("ABC"),
        [KBPAGE_LETTERS_LOWER] = COMPOUND_STRING("abc"),
        [KBPAGE_SYMBOLS]       = COMPOUND_STRING("123"),
    };

    for (u32 i = 0; i < KBPAGE_COUNT; i++)
        DrawPageLabel(WIN_PAGE, FONT_NARROW, sTexts[i], TAB_X + i * (TAB_WIDTH + 2), TAB_Y, TAB_WIDTH, i == sNamingScreen->currentPage);
}

static void DrawKeyboard(void)
{
    FillWindowPixelRect(WIN_PAGE, PIXEL_FILL(MENU_COLOR_PANEL), PANEL_X + 3, KEY_Y, KEYS_PANEL_WIDTH - 6, KBROW_COUNT * KEY_ROW_HEIGHT);
    for (u32 y = 0; y < KBROW_COUNT; y++)
    {
        for (u32 x = 0; x < GetColumnCount(); x++)
            DrawKey(x, y);
    }
}

static void DrawKey(u32 x, u32 y)
{
    u8 text[] = {sKeyboardChars[sNamingScreen->currentPage][y][x], EOS};
    u32 keyX = KEY_X + sPageColumnXPos[sNamingScreen->currentPage][x];
    u32 keyY = KEY_Y + y * KEY_ROW_HEIGHT;
    u32 textX = keyX + GetStringCenterAlignXOffset(FONT_NORMAL, text, KEY_WIDTH + 1);

    if (x == sNamingScreen->cursorX && y == sNamingScreen->cursorY)
    {
        FillWindowPixelRect(WIN_PAGE, PIXEL_FILL(MENU_COLOR_LABEL), keyX, keyY, KEY_WIDTH, 16);
        PrintOnGreen(FONT_NORMAL, text, textX, keyY);
    }
    else
    {
        FillWindowPixelRect(WIN_PAGE, PIXEL_FILL(MENU_COLOR_PANEL), keyX, keyY, KEY_WIDTH, 16);
        PrintPageText(WIN_PAGE, FONT_NORMAL, text, textX, keyY);
    }
}

static void DrawButton(u32 button)
{
    static const u8 *const sTexts[BUTTON_COUNT][2] =
    {
        [BUTTON_PAGE] = {COMPOUND_STRING("PAGE"), COMPOUND_STRING("SELECT")},
        [BUTTON_BACK] = {COMPOUND_STRING("DELETE"), COMPOUND_STRING("B")},
        [BUTTON_OK]   = {COMPOUND_STRING("OK"), COMPOUND_STRING("START")},
    };
    const u8 *text = sTexts[button][0];
    const u8 *key = sTexts[button][1];
    bool32 selected = IsCursorOnButton() && button == sNamingScreen->cursorY;
    u32 y = BUTTON_Y + button * (BUTTON_HEIGHT + 3);
    u32 textX = BUTTON_X + GetStringCenterAlignXOffset(FONT_NORMAL, text, BUTTON_WIDTH);
    u32 keyWidth = GetStringWidth(FONT_SMALL_NARROWER, key, 0) + 8;
    u32 keyX = BUTTON_X + (BUTTON_WIDTH - keyWidth) / 2;

    FillWindowPixelRect(WIN_PAGE, selected ? PIXEL_FILL(MENU_COLOR_LABEL) : PIXEL_FILL(MENU_COLOR_PALE), BUTTON_X, y, BUTTON_WIDTH, BUTTON_HEIGHT);
    FillWindowPixelRect(WIN_PAGE, selected ? PIXEL_FILL(MENU_COLOR_OUTLINE) : PIXEL_FILL(MENU_COLOR_LABEL), keyX, y + 15, keyWidth, 10);
    if (selected)
        PrintOnGreen(FONT_NORMAL, text, textX, y);
    else
        PrintPageText(WIN_PAGE, FONT_NORMAL, text, textX, y);
    PrintOnGreen(FONT_SMALL_NARROWER, key, keyX + 4, y + 13);
}

//--------------------------------------------------
// Icon creation (the thing you're naming or giving input to)
//--------------------------------------------------

/*
[0_]    16x24
[1+] <--Origin
[2_]
*/
static const struct Subsprite sSubsprites_PCIcon[] =
{
    {
        .x = -8,
        .y = -12,
        .shape = SPRITE_SHAPE(16x8),
        .size = SPRITE_SIZE(16x8),
        .tileOffset = 0,
        .priority = 0
    },
    {
        .x = -8,
        .y = -4,
        .shape = SPRITE_SHAPE(16x8),
        .size = SPRITE_SIZE(16x8),
        .tileOffset = 2,
        .priority = 0
    },
    {
        .x = -8,
        .y =  4,
        .shape = SPRITE_SHAPE(16x8),
        .size = SPRITE_SIZE(16x8),
        .tileOffset = 4,
        .priority = 0
    }
};

static const struct SubspriteTable sSubspriteTable_PCIcon[] =
{
    {ARRAY_COUNT(sSubsprites_PCIcon), sSubsprites_PCIcon}
};

static const struct SpriteFrameImage sImageTable_PCIcon[] =
{
    {sPCIconOff_Gfx, sizeof(sPCIconOff_Gfx)},
    {sPCIconOn_Gfx, sizeof(sPCIconOn_Gfx)},
};

static const union AnimCmd sAnim_PCIcon[] =
{
    ANIMCMD_FRAME(0, 2),
    ANIMCMD_FRAME(1, 2),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd *const sAnims_PCIcon[] =
{
    sAnim_PCIcon
};

static const struct OamData sOam_8x8 =
{
    .shape = SPRITE_SHAPE(8x8),
    .size = SPRITE_SIZE(8x8),
};

static const struct SpriteTemplate sSpriteTemplate_PCIcon =
{
    .tileTag = TAG_NONE,
    .paletteTag = PALTAG_PC_ICON,
    .oam = &sOam_8x8,
    .anims = sAnims_PCIcon,
    .images = sImageTable_PCIcon,
};

static void CreateObjectIcon(u32 graphicsId)
{
    u32 spriteId = CreateObjectGraphicsSprite(graphicsId, SpriteCallbackDummy, ICON_X, ICON_Y, 0);

    gSprites[spriteId].oam.priority = 0;
    StartSpriteAnim(&gSprites[spriteId], ANIM_STD_GO_SOUTH);
}

static void CreatePlayerIcon(void)
{
    CreateObjectIcon(GetRivalAvatarGraphicsIdByStateIdAndGender(PLAYER_AVATAR_STATE_NORMAL, (enum Gender)sNamingScreen->monSpecies));
}

static void CreatePCIcon(void)
{
    static const struct SpritePalette sPalette = {gNamingScreenMenu_Pal[0], PALTAG_PC_ICON};
    u32 spriteId;

    LoadSpritePalette(&sPalette);
    spriteId = CreateSprite(&sSpriteTemplate_PCIcon, ICON_X, ICON_Y + 1, 0);
    SetSubspriteTables(&gSprites[spriteId], sSubspriteTable_PCIcon);
}

static void CreateMonIconSprite(void)
{
    u32 spriteId;

    LoadMonIconPalettes();
    spriteId = CreateMonIcon(sNamingScreen->monSpecies, SpriteCallbackDummy, ICON_X, ICON_Y - 1, 0, sNamingScreen->monPersonality);
    gSprites[spriteId].oam.priority = 0;
}

static void CreateWaldaDadIcon(void)
{
    CreateObjectIcon(OBJ_EVENT_GFX_MAN_1);
}

static void CreateCodeIcon(void)
{
    u32 spriteId = CreateObjectGraphicsSprite(OBJ_EVENT_GFX_MYSTERY_GIFT_MAN, SpriteCallbackDummy, ICON_X, ICON_Y, 0);

    gSprites[spriteId].oam.priority = 0;
}

static const union AnimCmd sAnim_Rival[] =
{
    ANIMCMD_FRAME( 0, 10),
    ANIMCMD_FRAME(24, 10),
    ANIMCMD_FRAME( 0, 10),
    ANIMCMD_FRAME(32, 10),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd *const sAnims_Rival[] =
{
    sAnim_Rival
};

static void CreateRivalIcon(void)
{
    const struct SpriteSheet sheet = {
        sRival_Gfx, 0x900, GFXTAG_RIVAL
    };
    const struct SpritePalette palette = {
        sRival_Pal, PALTAG_RIVAL
    };
    struct SpriteTemplate template;
    const struct SubspriteTable * tables_p;
    u8 spriteId;

    CopyObjectGraphicsInfoToSpriteTemplate(OBJ_EVENT_GFX_RED_NORMAL, SpriteCallbackDummy, &template, &tables_p);

    template.tileTag = sheet.tag;
    template.paletteTag = palette.tag;
    template.anims = sAnims_Rival;
    LoadSpriteSheet(&sheet);
    LoadSpritePalette(&palette);
    spriteId = CreateSprite(&template, ICON_X, ICON_Y, 0);
    gSprites[spriteId].oam.priority = 0;
}

static const struct NamingScreenTemplate sPlayerNamingScreenTemplate =
{
    .maxChars = PLAYER_NAME_LENGTH,
    .createIcon = CreatePlayerIcon,
    .title = COMPOUND_STRING("YOUR NAME?"),
};

static const struct NamingScreenTemplate sPCBoxNamingTemplate =
{
    .maxChars = BOX_NAME_LENGTH,
    .createIcon = CreatePCIcon,
    .title = COMPOUND_STRING("BOX NAME?"),
};

static const struct NamingScreenTemplate sMonNamingScreenTemplate =
{
    .maxChars = POKEMON_NAME_LENGTH,
    .createIcon = CreateMonIconSprite,
    .addGenderIcon = TRUE,
    .title = COMPOUND_STRING("'s nickname?"), // after the name of the species
};

static const struct NamingScreenTemplate sWaldaWordsScreenTemplate =
{
    .copyExistingString = TRUE,
    .maxChars = WALDA_PHRASE_LENGTH,
    .createIcon = CreateWaldaDadIcon,
    .title = COMPOUND_STRING("Tell him the words."),
};

static const struct NamingScreenTemplate sCodeScreenTemplate =
{
    .maxChars = CODE_NAME_LENGTH,
    .createIcon = CreateCodeIcon,
    .title = COMPOUND_STRING("Enter code:"),
};

static const struct NamingScreenTemplate sRivalNamingScreenTemplate =
{
    .maxChars = PLAYER_NAME_LENGTH,
    .createIcon = CreateRivalIcon,
    .title = COMPOUND_STRING("RIVAL's NAME?"),
};

static const struct NamingScreenTemplate *const sNamingScreenTemplates[] =
{
    [NAMING_SCREEN_PLAYER]     = &sPlayerNamingScreenTemplate,
    [NAMING_SCREEN_BOX]        = &sPCBoxNamingTemplate,
    [NAMING_SCREEN_CAUGHT_MON] = &sMonNamingScreenTemplate,
    [NAMING_SCREEN_NICKNAME]   = &sMonNamingScreenTemplate,
    [NAMING_SCREEN_WALDA]      = &sWaldaWordsScreenTemplate,
    [NAMING_SCREEN_CODE]       = &sCodeScreenTemplate,
    [NAMING_SCREEN_RIVAL]      = &sRivalNamingScreenTemplate,
};
