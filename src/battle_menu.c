#include "global.h"
#include "battle.h"
#include "battle_menu.h"
#include "battle_message.h"
#include "breezy_ui.h"
#include "menu.h"
#include "palette.h"
#include "safari_zone.h"
#include "string_util.h"
#include "text.h"
#include "window.h"
#include "constants/battle.h"
#include "constants/rgb.h"

// Breezy Emerald: the buttons of the action and move menus, over the emerald background

// In the palette of the text box, the next to MENU_COLOR_*
#define COLOR_LOW_PP_SELECTED  10
#define COLOR_LOW_PP           11
#define COLOR_MOVE_TYPES       12 // one for each move slot

#define BUTTON_HEIGHT          22
#define ACTION_BUTTON_WIDTH    64
#define MOVE_BUTTON_WIDTH      117

#define MENU_BG_WIDTH          248 // the last column has the right edge of the panel next to the action menu
#define MENU_HEIGHT            48

#define ICON_SIZE              11
#define ICON_SHEET_WIDTH       96
#define ICON_SHEET_HEIGHT      32

enum ActionIcons
{
    ICON_BATTLE,
    ICON_BAG,
    ICON_BALL,
    ICON_RUN,
    ICON_POKEBLOCK,
    ICON_GO_NEAR,
};

struct ActionButton
{
    const u8 *text;
    enum ActionIcons icon;
};

static const u8 sMenuBg_Gfx[] = INCGFX_U8("graphics/battle_interface/menu_bg.png", ".4bpp");
static const u8 sActionIcons_Gfx[] = INCGFX_U8("graphics/battle_interface/action_icons.png", ".4bpp"); // the second row for a selected button

static const struct ActionButton sActionButtons[] =
{
    {COMPOUND_STRING("Battle"), ICON_BATTLE},
    {COMPOUND_STRING("Bag"), ICON_BAG},
    {COMPOUND_STRING("Pokémon"), ICON_BALL},
    {COMPOUND_STRING("Run"), ICON_RUN},
};

static const struct ActionButton sSafariButtons[][4] =
{
    [SAFARI_ACTIONS_RSE] =
    {
        {COMPOUND_STRING("Ball"), ICON_BALL},
        {COMPOUND_STRING("Pokéblock"), ICON_POKEBLOCK},
        {COMPOUND_STRING("Go Near"), ICON_GO_NEAR},
        {COMPOUND_STRING("Run"), ICON_RUN},
    },
    [SAFARI_ACTIONS_FRLG] =
    {
        {COMPOUND_STRING("Ball"), ICON_BALL},
        {COMPOUND_STRING("Bait"), ICON_POKEBLOCK},
        {COMPOUND_STRING("Rock"), ICON_GO_NEAR},
        {COMPOUND_STRING("Run"), ICON_RUN},
    },
};

// The colors of the type icons
static const u16 sTypeColors[NUMBER_OF_MON_TYPES] =
{
    [TYPE_NONE]     = RGB(13, 20, 18),
    [TYPE_NORMAL]   = RGB(21, 21, 15),
    [TYPE_FIGHTING] = RGB(24, 6, 5),
    [TYPE_FLYING]   = RGB(21, 18, 30),
    [TYPE_POISON]   = RGB(20, 8, 20),
    [TYPE_GROUND]   = RGB(28, 24, 13),
    [TYPE_ROCK]     = RGB(23, 20, 7),
    [TYPE_BUG]      = RGB(21, 23, 4),
    [TYPE_GHOST]    = RGB(14, 11, 19),
    [TYPE_STEEL]    = RGB(23, 23, 26),
    [TYPE_MYSTERY]  = RGB(13, 20, 18),
    [TYPE_FIRE]     = RGB(30, 16, 6),
    [TYPE_WATER]    = RGB(13, 18, 30),
    [TYPE_GRASS]    = RGB(15, 25, 10),
    [TYPE_ELECTRIC] = RGB(31, 26, 6),
    [TYPE_PSYCHIC]  = RGB(31, 11, 17),
    [TYPE_ICE]      = RGB(19, 27, 27),
    [TYPE_DRAGON]   = RGB(14, 7, 31),
    [TYPE_DARK]     = RGB(14, 11, 9),
    [TYPE_FAIRY]    = RGB(27, 16, 23),
    [TYPE_STELLAR]  = RGB(14, 7, 31),
};

static const u8 sButtonTextColors[][3] =
{
    {TEXT_COLOR_TRANSPARENT, MENU_COLOR_TEXT, MENU_COLOR_SHADOW},
    {TEXT_COLOR_TRANSPARENT, MENU_COLOR_PANEL, MENU_COLOR_OUTLINE}, // selected
};

static void DrawButton(u32 windowId, u32 x, u32 y, u32 width, bool32 selected)
{
    DrawPagePanel(windowId, x, y, width, BUTTON_HEIGHT);
    if (selected)
    {
        FillWindowPixelRect(windowId, PIXEL_FILL(MENU_COLOR_LABEL), x + 3, y + 2, width - 6, BUTTON_HEIGHT - 4);
        FillWindowPixelRect(windowId, PIXEL_FILL(MENU_COLOR_LABEL), x + 2, y + 3, width - 4, BUTTON_HEIGHT - 6);
    }
}

static void DrawActionButtonInWindow(u32 button, bool32 selected)
{
    const struct ActionButton *action = &sActionButtons[button];
    u32 x = 6 + (button & 1) * ACTION_BUTTON_WIDTH;
    u32 y = 2 + (button / 2) * BUTTON_HEIGHT;

    if (HasAnyBattleFlags(BATTLE_TYPE_SAFARI))
        action = &sSafariButtons[GetSafariActions()][button];

    DrawButton(B_WIN_ACTION_MENU, x, y, ACTION_BUTTON_WIDTH, selected);
    BlitBitmapRectToWindow(B_WIN_ACTION_MENU, sActionIcons_Gfx, action->icon * 16, selected ? 16 : 0, ICON_SHEET_WIDTH, ICON_SHEET_HEIGHT, x + 6, y + 5, ICON_SIZE, ICON_SIZE);
    AddTextPrinterParameterized4(B_WIN_ACTION_MENU, GetFontIdToFit(action->text, FONT_NARROW, 0, 40), x + 21, y + 3, 0, 0, sButtonTextColors[selected], TEXT_SKIP_DRAW, action->text);
}

void DrawActionMenu(u32 selectedButton)
{
    u32 width = WindowWidthPx(B_WIN_ACTION_MENU);

    BlitBitmapRectToWindow(B_WIN_ACTION_MENU, sMenuBg_Gfx, DISPLAY_WIDTH, 0, MENU_BG_WIDTH, MENU_HEIGHT, 0, 0, TILE_WIDTH, MENU_HEIGHT);
    BlitBitmapRectToWindow(B_WIN_ACTION_MENU, sMenuBg_Gfx, DISPLAY_WIDTH - width + TILE_WIDTH, 0, MENU_BG_WIDTH, MENU_HEIGHT, TILE_WIDTH, 0, width - TILE_WIDTH, MENU_HEIGHT);
    for (u32 i = 0; i < 4; i++)
        DrawActionButtonInWindow(i, i == selectedButton);
    PutWindowTilemap(B_WIN_ACTION_MENU);
    CopyWindowToVram(B_WIN_ACTION_MENU, COPYWIN_FULL);
}

void DrawActionButton(u32 button, bool32 selected)
{
    DrawActionButtonInWindow(button, selected);
    CopyWindowToVram(B_WIN_ACTION_MENU, COPYWIN_GFX);
}

void DrawMoveMenuBackground(void)
{
    BlitBitmapRectToWindow(B_WIN_MOVE_MENU, sMenuBg_Gfx, 0, 0, MENU_BG_WIDTH, MENU_HEIGHT, 0, 0, DISPLAY_WIDTH, MENU_HEIGHT);
    PutWindowTilemap(B_WIN_MOVE_MENU);
    CopyWindowToVram(B_WIN_MOVE_MENU, COPYWIN_FULL);
}

// The mark is the symbol of the type effectiveness, NULL for none. The PP are not shown if maxPP is 0
void DrawMoveButton(enum MoveSlot slot, bool32 selected, const u8 *name, enum Type type, const u8 *mark, u32 pp, u32 maxPP)
{
    u32 x = 2 + (slot & 1) * (MOVE_BUTTON_WIDTH + 2);
    u32 y = 2 + (slot / 2) * BUTTON_HEIGHT;
    u32 color = COLOR_MOVE_TYPES + slot;
    const u8 *textColors = sButtonTextColors[selected];

    DrawButton(B_WIN_MOVE_MENU, x, y, MOVE_BUTTON_WIDTH, selected);

    LoadPalette(&sTypeColors[type], BG_PLTT_ID(0) + color, sizeof(u16));
    FillWindowPixelRect(B_WIN_MOVE_MENU, PIXEL_FILL(color), x + 3, y + 2, 7, BUTTON_HEIGHT - 4);
    FillWindowPixelRect(B_WIN_MOVE_MENU, PIXEL_FILL(color), x + 2, y + 3, 1, BUTTON_HEIGHT - 6);

    AddTextPrinterParameterized4(B_WIN_MOVE_MENU, GetFontIdToFit(name, FONT_NARROW, 0, mark != NULL ? 60 : 69), x + 14, y + 3, 0, 0, textColors, TEXT_SKIP_DRAW, name);
    if (mark != NULL)
        AddTextPrinterParameterized4(B_WIN_MOVE_MENU, FONT_NARROW, x + 75, y + 3, 0, 0, textColors, TEXT_SKIP_DRAW, mark);

    if (maxPP != 0)
    {
        u8 text[8];
        u8 ppColors[] = {TEXT_COLOR_TRANSPARENT, MENU_COLOR_LABEL, textColors[2]};
        u8 *end = ConvertIntToDecimalStringN(text, pp, STR_CONV_MODE_LEFT_ALIGN, 2);

        if (pp <= maxPP / 4)
            ppColors[1] = selected ? COLOR_LOW_PP_SELECTED : COLOR_LOW_PP;
        else if (selected)
            ppColors[1] = textColors[1];

        *end++ = CHAR_SLASH;
        ConvertIntToDecimalStringN(end, maxPP, STR_CONV_MODE_LEFT_ALIGN, 2);
        AddTextPrinterParameterized4(B_WIN_MOVE_MENU, FONT_SMALL, x + 111 - GetStringWidth(FONT_SMALL, text, 0), y + 3, 0, 0, ppColors, TEXT_SKIP_DRAW, text);
    }

    CopyWindowToVram(B_WIN_MOVE_MENU, COPYWIN_GFX);
}

// In place of the lower buttons
void DrawMoveMenuText(const u8 *text)
{
    DrawPagePanel(B_WIN_MOVE_MENU, 2, 2 + BUTTON_HEIGHT, DISPLAY_WIDTH - 4, BUTTON_HEIGHT);
    PrintPageText(B_WIN_MOVE_MENU, FONT_NARROW, text, 9, 5 + BUTTON_HEIGHT);
    CopyWindowToVram(B_WIN_MOVE_MENU, COPYWIN_GFX);
}

static void DrawOptionArrow(u32 windowId, u32 option, u32 color)
{
    for (u32 i = 0; i < 5; i++)
        FillWindowPixelRect(windowId, PIXEL_FILL(color), 1 + i, option * 16 + 4 + i, 1, 9 - i * 2);
}

// For the small windows with an option on each line
void DrawBattleOptionCursor(u32 windowId, u32 option)
{
    HighlightWindowRow(windowId, option * 16 + 1, 16);
    DrawOptionArrow(windowId, option, MENU_COLOR_TEXT);
    CopyWindowToVram(windowId, COPYWIN_GFX);
}

void ClearBattleOptionCursor(u32 windowId, u32 option)
{
    HighlightWindowRow(windowId, 0, 0);
    DrawOptionArrow(windowId, option, MENU_COLOR_PANEL);
    CopyWindowToVram(windowId, COPYWIN_GFX);
}
