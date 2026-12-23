#include "global.h"
#include "bg.h"
#include "breezy_ui.h"
#include "decompress.h"
#include "graphics.h"
#include "menu.h"
#include "palette.h"
#include "window.h"

// Breezy Emerald: graphics shared by the menu screens

static const u32 sEmeraldBgTiles[] = INCGFX_U32("graphics/breezy_ui/emerald_bg.png", ".4bpp.smol");
static const u32 sEmeraldBgTilemap[] = INCGFX_U32("graphics/breezy_ui/emerald_bg.bin", ".smolTM");
static const u16 sEmeraldBgPal[] = INCGFX_U16("graphics/breezy_ui/emerald_bg.png", ".gbapal");

// Draws the background on a BG of its own, already initialized and without a tilemap buffer.
// Writes directly to VRAM, so call it while the screen is not shown. Needs 306 tiles from baseTile.
void LoadEmeraldBackground(u32 bg, u32 baseTile, u32 paletteNum)
{
    u8 *tiles = (u8 *)BG_CHAR_ADDR(GetBgAttribute(bg, BG_ATTR_CHARBASEINDEX)) + baseTile * TILE_SIZE_4BPP;
    u16 *tilemap = (u16 *)BG_SCREEN_ADDR(GetBgAttribute(bg, BG_ATTR_MAPBASEINDEX));
    u32 i;

    DecompressDataWithHeaderVram(sEmeraldBgTiles, tiles);
    DecompressDataWithHeaderVram(sEmeraldBgTilemap, tilemap);
    for (i = 0; i < BG_SCREEN_SIZE / sizeof(u16); i++)
        tilemap[i] += baseTile | (paletteNum << 12);
    LoadPalette(sEmeraldBgPal, BG_PLTT_ID(paletteNum), PLTT_SIZE_4BPP);
}

// Draws the item screen, without its windows, on the tilemap of BG 0. Tile 0 shows the map
void DrawItemScreen(void)
{
    u16 *tilemap = GetBgTilemapBuffer(0);

    DecompressDataWithHeaderWram(gShopMenu_Tilemap, tilemap);
    for (u32 i = 0; i < BG_SCREEN_SIZE / sizeof(u16); i++)
    {
        if (tilemap[i] != 0)
            tilemap[i] += ITEM_SCREEN_BASE_TILE | (ITEM_SCREEN_PALETTE_ID << 12);
    }
    ScheduleBgCopyTilemapToVram(0);
}

void HighlightItemScreenRow(u32 listWindowId, u32 row)
{
    HighlightWindowRow(listWindowId, row * 16, 16);
    for (u32 i = 0; i < ITEM_SCREEN_ROWS; i++)
    {
        u32 tile = ITEM_SCREEN_BASE_TILE + (i == row ? TILE_LIST_EDGES_SELECTED : TILE_LIST_EDGES);

        FillBgTilemapBufferRect(0, tile, 14, 3 + i * 2, 1, 2, ITEM_SCREEN_PALETTE_ID);
        FillBgTilemapBufferRect(0, tile + 1, 29, 3 + i * 2, 1, 2, ITEM_SCREEN_PALETTE_ID);
    }
    ScheduleBgCopyTilemapToVram(0);
}

// For a window that covers part of the top bar
void FillItemScreenBar(u32 windowId)
{
    u32 width = WindowWidthPx(windowId);

    FillWindowPixelBuffer(windowId, PIXEL_FILL(MENU_COLOR_BAR));
    FillWindowPixelRect(windowId, PIXEL_FILL(MENU_COLOR_EDGE_LIGHT), 0, 0, width, 1);
    FillWindowPixelRect(windowId, PIXEL_FILL(MENU_COLOR_EDGE), 0, 1, width, 1);
    FillWindowPixelRect(windowId, PIXEL_FILL(MENU_COLOR_BAR_SHADOW), 0, 14, width, 1);
    FillWindowPixelRect(windowId, PIXEL_FILL(MENU_COLOR_OUTLINE), 0, 15, width, 1);
}

// The description window covers its panel from side to side
void FillItemScreenDescription(u32 windowId)
{
    FillWindowPixelBuffer(windowId, PIXEL_FILL(MENU_COLOR_EDGE));
    FillWindowPixelRect(windowId, PIXEL_FILL(MENU_COLOR_OUTLINE), 1, 0, 110, 48);
    FillWindowPixelRect(windowId, PIXEL_FILL(MENU_COLOR_EDGE_LIGHT), 2, 0, 1, 48);
    FillWindowPixelRect(windowId, PIXEL_FILL(MENU_COLOR_EDGE), 109, 0, 1, 48);
    FillWindowPixelRect(windowId, PIXEL_FILL(MENU_COLOR_PANEL), 3, 0, 106, 48);
}
