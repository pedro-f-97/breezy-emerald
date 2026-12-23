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
    MENU_COLOR_SHADOW = 3,
    MENU_COLOR_EDGE_LIGHT,
    MENU_COLOR_EDGE,
    MENU_COLOR_BAR,
    MENU_COLOR_BAR_SHADOW,
    MENU_COLOR_LABEL,
    MENU_COLOR_OUTLINE,
    MENU_COLOR_DIMMED = 12,
};

void LoadEmeraldBackground(u32 bg, u32 baseTile, u32 paletteNum);
void DrawItemScreen(void);
void HighlightItemScreenRow(u32 listWindowId, u32 row);
void FillItemScreenBar(u32 windowId);
void FillItemScreenDescription(u32 windowId);

#endif // GUARD_BREEZY_UI_H
