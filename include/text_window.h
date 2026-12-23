#ifndef GUARD_TEXT_WINDOW_H
#define GUARD_TEXT_WINDOW_H

struct TilesPal
{
    const u8 *tiles;
    const u16 *pal;
};

// Colors of the palette of the window frame, for the text of DrawFramedWindow
enum {
    FRAME_COLOR_OUTLINE = 1,
    FRAME_COLOR_GREEN,
    FRAME_COLOR_GREEN_SHADOW = 6,
    FRAME_COLOR_TEXT = 8,
    FRAME_COLOR_TEXT_SHADOW,
    FRAME_COLOR_WHITE = 14,
};

extern const u8 gTextWindowFrame1_Gfx[];
extern const u16 gTextWindowFrame1_Pal[];

const struct TilesPal *GetWindowFrameTilesPal(void);
void LoadMessageBoxGfx(u8 windowId, u16 destOffset, u8 palOffset);
void LoadStdWindowGfx(u8 windowId, u16 tileStart, u8 palette);
void LoadSignBoxGfx(u8 windowId, u16 destOffset, u8 palOffset);
void LoadUserWindowBorderGfx(u8 windowId, u16 destOffset, u8 palOffset);
void LoadUserWindowBorderGfx_(u8 windowId, u16 destOffset, u8 palOffset);
void LoadUserWindowBorderGfxOnBg(u8 bg, u16 destOffset, u8 palOffset);
void DrawFramedWindow(u32 windowId, u32 x, u32 y, u32 width, u32 height);
void DrawTextBorderOuter(u8 windowId, u16 tileNum, u8 palNum);
void DrawTextBorderInner(u8 windowId, u16 tileNum, u8 palNum);
void rbox_fill_rectangle(u8 windowId);
const u16 *GetTextWindowPalette(u8 id);
const u16 *GetOverworldTextboxPalettePtr(void);
void LoadSignPostWindowFrameGfx(void);
void LoadDexNavWindowGfx(u8 windowId, u16 destOffset, u8 palOffset);

#endif // GUARD_TEXT_WINDOW_H
