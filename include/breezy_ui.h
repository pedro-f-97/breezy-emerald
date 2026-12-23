#ifndef GUARD_BREEZY_UI_H
#define GUARD_BREEZY_UI_H

// The item screen of the shop and of the item storage, on BG 0: a list, a description and the map in a frame.
// Its palette has the colors of the standard menu palette used by the text, so its windows share it
#define ITEM_SCREEN_PALETTE_ID    15
#define ITEM_SCREEN_BASE_TILE     0x222
#define ITEM_SCREEN_ROWS          8
#define TILE_LIST_EDGES           1 // left and right edges of a panel, then those of the selected row
#define TILE_LIST_EDGES_SELECTED  3
#define TILE_PANEL                5
#define TILE_AROUND_PANELS        6
#define DESCRIPTION_TEXT_X        5
#define DESCRIPTION_TEXT_WIDTH    103

enum {
    MENU_COLOR_PANEL = 1,
    MENU_COLOR_TEXT,
    MENU_COLOR_SHADOW,
    MENU_COLOR_EDGE_LIGHT,
    MENU_COLOR_EDGE,
    MENU_COLOR_BAR,
    MENU_COLOR_BAR_SHADOW,
    MENU_COLOR_LABEL,
    MENU_COLOR_OUTLINE,
    MENU_COLOR_SELECTED, // MENU_HIGHLIGHT_COLOR
    MENU_COLOR_PALE,
    MENU_COLOR_DIMMED,
    MENU_COLOR_INACTIVE, // the last two are only loaded by LoadEmeraldPagePalette
    MENU_COLOR_INACTIVE_SHADOW,
};

// Loaded by LoadPageGenderColors, for pages without dimmed or inactive text
#define MENU_COLOR_MALE    MENU_COLOR_DIMMED
#define MENU_COLOR_FEMALE  MENU_COLOR_INACTIVE

// A page drawn pixel by pixel on two windows: the top bar and everything under it.
// Coordinates are those of the page window
#define PAGE_TOP          16
#define PAGE_LINE_HEIGHT  16
#define PAGE_BAR_TILE     1
#define PAGE_BASE_TILE    (PAGE_BAR_TILE + DISPLAY_TILE_WIDTH * 2)

#define PAGE_BAR_WINDOW(bgId, palette)          \
{                                               \
    .bg = bgId,                                 \
    .width = DISPLAY_TILE_WIDTH,                \
    .height = 2,                                \
    .paletteNum = palette,                      \
    .baseBlock = PAGE_BAR_TILE,                 \
}

#define PAGE_WINDOW(bgId, palette)              \
{                                               \
    .bg = bgId,                                 \
    .tilemapTop = 2,                            \
    .width = DISPLAY_TILE_WIDTH,                \
    .height = DISPLAY_TILE_HEIGHT - 2,          \
    .paletteNum = palette,                      \
    .baseBlock = PAGE_BASE_TILE,                \
}

void LoadEmeraldBackground(u32 bg, u32 baseTile, u32 paletteNum);
void DrawItemScreen(void);
void HighlightItemScreenRow(u32 listWindowId, u32 row);
void FillItemScreenBar(u32 windowId);
void FillItemScreenDescription(u32 windowId);
void LoadEmeraldPagePalette(u32 paletteNum);
void LoadPageGenderColors(u32 paletteNum);
void LoadPageGenderColor(u32 paletteNum, u32 gender);
u8 *CopyPageGenderSymbol(u8 *dest, u32 gender);
void DrawPageBar(u32 windowId, const u8 *title);
void DrawPageBarWithHelp(u32 windowId, const u8 *title, const u8 *help);
void DrawPageTrainerBackground(u32 windowId, u32 x, u32 y, u32 srcX, u32 srcY, u32 width, u32 height);
void DrawPagePanel(u32 windowId, u32 x, u32 y, u32 width, u32 height);
void DrawPageRow(u32 windowId, u32 x, u32 y, u32 width, bool32 selected);
void PrintPageText(u32 windowId, u32 fontId, const u8 *text, u32 x, u32 y);
void DrawPageLabel(u32 windowId, u32 fontId, const u8 *text, u32 x, u32 y, u32 width, bool32 active);
void PrintInactivePageText(u32 windowId, u32 fontId, const u8 *text, u32 x, u32 y, u32 shadow);

#endif // GUARD_BREEZY_UI_H
