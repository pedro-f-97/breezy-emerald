#include "global.h"
#include "bg.h"
#include "breezy_ui.h"
#include "decompress.h"
#include "graphics.h"
#include "menu.h"
#include "palette.h"
#include "pokemon.h"
#include "string_util.h"
#include "text.h"
#include "window.h"
#include "constants/rgb.h"

// Breezy Emerald: graphics shared by the menu screens

static const u32 sEmeraldBgTiles[] = INCGFX_U32("graphics/breezy_ui/emerald_bg.png", ".4bpp.smol");
static const u32 sEmeraldBgTilemap[] = INCGFX_U32("graphics/breezy_ui/emerald_bg.bin", ".smolTM");
static const u16 sEmeraldBgPal[] = INCGFX_U16("graphics/breezy_ui/emerald_bg.png", ".gbapal");
static const u8 sTrainerBackground_Gfx[] = INCGFX_U8("graphics/breezy_ui/trainer_bg.png", ".4bpp");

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

void LoadEmeraldPagePalette(u32 paletteNum)
{
    static const u16 sInactiveColors[] = {RGB(14, 19, 17), RGB(19, 27, 22)};

    LoadPalette(gShopMenu_Pal, BG_PLTT_ID(paletteNum), PLTT_SIZE_4BPP);
    LoadPalette(sInactiveColors, BG_PLTT_ID(paletteNum) + MENU_COLOR_INACTIVE, sizeof(sInactiveColors));
}

static const u16 sGenderColors[] = {RGB(7, 17, 28), RGB(28, 10, 11)};

void LoadPageGenderColors(u32 paletteNum)
{
    LoadPalette(sGenderColors, BG_PLTT_ID(paletteNum) + MENU_COLOR_MALE, sizeof(sGenderColors));
}

// For a page with a single gender and inactive text, which keeps its color
void LoadPageGenderColor(u32 paletteNum, u32 gender)
{
    LoadPalette(&sGenderColors[gender == MON_FEMALE], BG_PLTT_ID(paletteNum) + MENU_COLOR_DIMMED, sizeof(u16));
}

// Adds the gender symbol to a text of PrintPageText, with its color. Nothing if it has no gender
u8 *CopyPageGenderSymbol(u8 *dest, u32 gender)
{
    static const u8 sText_Male[] = _("{COLOR DYNAMIC_COLOR3}♂{COLOR DARK_GRAY}");
    static const u8 sText_Female[] = _("{COLOR DYNAMIC_COLOR4}♀{COLOR DARK_GRAY}");

    if (gender == MON_MALE)
        return StringCopy(dest, sText_Male);
    if (gender == MON_FEMALE)
        return StringCopy(dest, sText_Female);
    return dest;
}

void DrawPageBar(u32 windowId, const u8 *title)
{
    static const u8 sColors[] = {TEXT_COLOR_TRANSPARENT, MENU_COLOR_PANEL, MENU_COLOR_BAR_SHADOW};

    FillItemScreenBar(windowId);
    AddTextPrinterParameterized4(windowId, FONT_NORMAL, 6, 0, 0, 0, sColors, TEXT_SKIP_DRAW, title);
}

// With the controls of the page on the right
void DrawPageBarWithHelp(u32 windowId, const u8 *title, const u8 *help)
{
    static const u8 sColors[] = {TEXT_COLOR_TRANSPARENT, MENU_COLOR_PANEL, MENU_COLOR_BAR_SHADOW};
    u32 x = DISPLAY_WIDTH - 6 - GetStringWidth(FONT_NARROW, help, 0);

    DrawPageBar(windowId, title);
    AddTextPrinterParameterized4(windowId, FONT_NARROW, x, 0, 0, 0, sColors, TEXT_SKIP_DRAW, help);
}

// The background of the picture of a Trainer, with a floor under it, inside of the panel at x, y.
// The image is 89x115 pixels; srcX and srcY cut its left and top
void DrawPageTrainerBackground(u32 windowId, u32 x, u32 y, u32 srcX, u32 srcY, u32 width, u32 height)
{
    // The first and last rows are shorter, for the corners of the panel
    BlitBitmapRectToWindow(windowId, sTrainerBackground_Gfx, srcX + 1, srcY, 96, 120, x + 3, y + 2, width - 2, 1);
    BlitBitmapRectToWindow(windowId, sTrainerBackground_Gfx, srcX, srcY + 1, 96, 120, x + 2, y + 3, width, height - 2);
    BlitBitmapRectToWindow(windowId, sTrainerBackground_Gfx, srcX + 1, srcY + height - 1, 96, 120, x + 3, y + height + 1, width - 2, 1);
}

// A light panel with a thin frame and cut corners
void DrawPagePanel(u32 windowId, u32 x, u32 y, u32 width, u32 height)
{
    u32 right = x + width - 1;
    u32 bottom = y + height - 1;

    // Inside
    FillWindowPixelRect(windowId, PIXEL_FILL(MENU_COLOR_PANEL), x + 2, y + 2, width - 4, height - 4);

    // Sides, with the light from the top left
    FillWindowPixelRect(windowId, PIXEL_FILL(MENU_COLOR_OUTLINE), x + 3, y, width - 6, 1);
    FillWindowPixelRect(windowId, PIXEL_FILL(MENU_COLOR_OUTLINE), x + 3, bottom, width - 6, 1);
    FillWindowPixelRect(windowId, PIXEL_FILL(MENU_COLOR_OUTLINE), x, y + 3, 1, height - 6);
    FillWindowPixelRect(windowId, PIXEL_FILL(MENU_COLOR_OUTLINE), right, y + 3, 1, height - 6);
    FillWindowPixelRect(windowId, PIXEL_FILL(MENU_COLOR_EDGE_LIGHT), x + 3, y + 1, width - 6, 1);
    FillWindowPixelRect(windowId, PIXEL_FILL(MENU_COLOR_EDGE_LIGHT), x + 1, y + 3, 1, height - 6);
    FillWindowPixelRect(windowId, PIXEL_FILL(MENU_COLOR_EDGE), x + 3, bottom - 1, width - 6, 1);
    FillWindowPixelRect(windowId, PIXEL_FILL(MENU_COLOR_EDGE), right - 1, y + 3, 1, height - 6);

    // Corners
    for (u32 i = 0; i < 4; i++)
    {
        bool32 isRight = i & 1;
        bool32 isBottom = i & 2;
        u32 edge = (isRight && isBottom) ? PIXEL_FILL(MENU_COLOR_EDGE) : PIXEL_FILL(MENU_COLOR_EDGE_LIGHT);

        FillWindowPixelRect(windowId, PIXEL_FILL(MENU_COLOR_OUTLINE), isRight ? right - 2 : x + 2, isBottom ? bottom - 1 : y + 1, 1, 1);
        FillWindowPixelRect(windowId, PIXEL_FILL(MENU_COLOR_OUTLINE), isRight ? right - 1 : x + 1, isBottom ? bottom - 2 : y + 2, 1, 1);
        FillWindowPixelRect(windowId, edge, isRight ? right - 2 : x + 2, isBottom ? bottom - 2 : y + 2, 1, 1);
    }
}

// The background of a row of a list, with a highlight bar and an arrow if selected
void DrawPageRow(u32 windowId, u32 x, u32 y, u32 width, bool32 selected)
{
    FillWindowPixelRect(windowId, selected ? PIXEL_FILL(MENU_COLOR_SELECTED) : PIXEL_FILL(MENU_COLOR_PANEL), x, y, width, PAGE_LINE_HEIGHT);
    if (selected)
    {
        for (u32 i = 0; i < 5; i++)
            FillWindowPixelRect(windowId, PIXEL_FILL(MENU_COLOR_TEXT), x + 3 + i, y + 3 + i, 1, 9 - i * 2);
    }
}

void PrintPageText(u32 windowId, u32 fontId, const u8 *text, u32 x, u32 y)
{
    static const u8 sColors[] = {TEXT_COLOR_TRANSPARENT, MENU_COLOR_TEXT, MENU_COLOR_SHADOW};

    AddTextPrinterParameterized4(windowId, fontId, x, y, 0, 0, sColors, TEXT_SKIP_DRAW, text);
}

void PrintInactivePageText(u32 windowId, u32 fontId, const u8 *text, u32 x, u32 y, u32 shadow)
{
    const u8 colors[] = {TEXT_COLOR_TRANSPARENT, MENU_COLOR_INACTIVE, shadow};

    AddTextPrinterParameterized4(windowId, fontId, x, y, 0, 0, colors, TEXT_SKIP_DRAW, text);
}

// Centered text on a green block, pale if not active. y is the top of the text, one pixel above the block
void DrawPageLabel(u32 windowId, u32 fontId, const u8 *text, u32 x, u32 y, u32 width, bool32 active)
{
    static const u8 sColors[] = {TEXT_COLOR_TRANSPARENT, MENU_COLOR_PANEL, MENU_COLOR_OUTLINE};
    u32 textX = x + (width + 1 - GetStringWidth(fontId, text, 0)) / 2;

    FillWindowPixelRect(windowId, active ? PIXEL_FILL(MENU_COLOR_LABEL) : PIXEL_FILL(MENU_COLOR_PALE), x, y + 1, width, 13);
    if (active)
        AddTextPrinterParameterized4(windowId, fontId, textX, y, 0, 0, sColors, TEXT_SKIP_DRAW, text);
    else
        PrintInactivePageText(windowId, fontId, text, textX, y, MENU_COLOR_PALE);
}
