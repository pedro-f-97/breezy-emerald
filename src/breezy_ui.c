#include "global.h"
#include "bg.h"
#include "breezy_ui.h"
#include "decompress.h"
#include "palette.h"

// Breezy Emerald: the cut emerald background shared by the menu screens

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
