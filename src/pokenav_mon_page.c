#include "global.h"
#include "bg.h"
#include "breezy_ui.h"
#include "international_string_util.h"
#include "palette.h"
#include "pokenav.h"
#include "pokemon_storage_system.h"
#include "string_util.h"
#include "text.h"
#include "window.h"

// Breezy Emerald: what the pages of Condition and Ribbons share. The page is on BG 1, over the background, and BG 2
// is for what moves over the page: a list, the condition graph or the ribbons

#define BACKGROUND_PALETTE_ID 7
#define BACKGROUND_BASE_TILE  96 // after the page, that takes part of the tiles of BGs 2 and 3

#define PICTURE_BG_WIDTH      96
#define PICTURE_BG_HEIGHT     80
#define PICTURE_BG_ROWS       78

#define LEVEL_X               10 // from the gender symbol

static const u8 sPictureBackground_Gfx[] = INCGFX_U8("graphics/pokenav/condition/mon_bg.png", ".4bpp");

const struct BgTemplate gMonPageBgTemplates[MON_PAGE_BG_COUNT] =
{
    {
        .bg = 1,
        .charBaseIndex = 1,
        .mapBaseIndex = 6,
        .priority = 2,
    },
    {
        .bg = 2,
        .charBaseIndex = 2,
        .mapBaseIndex = 0x1F,
        .priority = 1,
    },
    {
        .bg = 3,
        .charBaseIndex = 2,
        .mapBaseIndex = 7,
        .priority = 3,
    },
};

static const struct WindowTemplate sPageWindowTemplate = PAGE_WINDOW(1, MON_PAGE_PALETTE_ID);

// Loads the background and an empty page. Returns the window of the page
u32 InitMonPage(u8 *tilemapBuffer)
{
    u32 windowId;

    HideBg(1);
    HideBg(2);
    HideBg(3);
    InitBgTemplates(gMonPageBgTemplates, ARRAY_COUNT(gMonPageBgTemplates));
    for (u32 i = 0; i < ARRAY_COUNT(gMonPageBgTemplates); i++)
    {
        ChangeBgX(gMonPageBgTemplates[i].bg, 0, BG_COORD_SET);
        ChangeBgY(gMonPageBgTemplates[i].bg, 0, BG_COORD_SET);
    }
    LoadEmeraldBackground(3, BACKGROUND_BASE_TILE, BACKGROUND_PALETTE_ID);
    LoadEmeraldPagePalette(MON_PAGE_PALETTE_ID);
    LoadPageGenderColors(MON_PAGE_PALETTE_ID);

    CpuFill16(0, tilemapBuffer, BG_SCREEN_SIZE);
    SetBgTilemapBuffer(1, tilemapBuffer);
    windowId = AddWindow(&sPageWindowTemplate);
    FillWindowPixelBuffer(windowId, PIXEL_FILL(0));
    PutWindowTilemap(windowId);
    return windowId;
}

// The panel at the top left, with a label and a number
void DrawMonPageNumber(u32 windowId, const u8 *label, const u8 *number)
{
    DrawPagePanel(windowId, MON_PAGE_LEFT_X, MON_PAGE_NUMBER_Y, MON_PAGE_LEFT_WIDTH, MON_PAGE_NUMBER_HEIGHT);
    DrawPageLabel(windowId, FONT_NARROW, label, MON_PAGE_LEFT_X + 4, MON_PAGE_NUMBER_Y + 2, 42, TRUE);
    PrintPageText(windowId, FONT_NARROW, number, MON_PAGE_LEFT_X + GetStringRightAlignXOffset(FONT_NARROW, number, MON_PAGE_LEFT_WIDTH - 6), MON_PAGE_NUMBER_Y + 2);
}

// The position in a list of Pokémon
void DrawMonPagePosition(u32 windowId, u32 position, u32 count)
{
    u8 text[8];
    u8 *str = ConvertIntToDecimalStringN(text, position, STR_CONV_MODE_LEFT_ALIGN, 3);

    *str++ = CHAR_SLASH;
    ConvertIntToDecimalStringN(str, count, STR_CONV_MODE_LEFT_ALIGN, 3);
    DrawMonPageNumber(windowId, COMPOUND_STRING("POKéMON"), text);
}

void CopyMonPageNumberToVram(u32 windowId)
{
    CopyWindowRectToVram(windowId, COPYWIN_GFX, 0, 0, 12, 3);
}

// The panel of the picture of the Pokémon, with a floor under it
void DrawMonPagePicture(u32 windowId, u32 y, u32 height)
{
    u32 rows = height - 4;
    u32 top = PICTURE_BG_ROWS - rows;

    DrawPagePanel(windowId, MON_PAGE_LEFT_X, y, MON_PAGE_LEFT_WIDTH, height);
    // The first row is shorter, for the corners of the panel
    BlitBitmapRectToWindow(windowId, sPictureBackground_Gfx, 1, top, PICTURE_BG_WIDTH, PICTURE_BG_HEIGHT,
                           MON_PAGE_LEFT_X + 3, y + 2, MON_PAGE_LEFT_WIDTH - 6, 1);
    BlitBitmapRectToWindow(windowId, sPictureBackground_Gfx, 0, top + 1, PICTURE_BG_WIDTH, PICTURE_BG_HEIGHT,
                           MON_PAGE_LEFT_X + 2, y + 3, MON_PAGE_LEFT_WIDTH - 4, rows - 1);
}

static u8 *CopySkip(u8 *dest, u32 x)
{
    *dest++ = EXT_CTRL_CODE_BEGIN;
    *dest++ = EXT_CTRL_CODE_SKIP;
    *dest++ = x;
    return dest;
}

// Gender symbol and level
u8 *CopyMonPageLevel(u8 *dest, u32 gender, u32 level)
{
    if (gender != MON_GENDERLESS)
        dest = CopySkip(CopyPageGenderSymbol(dest, gender), LEVEL_X);
    *dest++ = CHAR_EXTRA_SYMBOL;
    *dest++ = CHAR_LV_2;
    return ConvertIntToDecimalStringN(dest, level, STR_CONV_MODE_LEFT_ALIGN, 3);
}

// A row of a list of Pokémon: nickname, gender symbol at genderX and level
u8 *BufferMonPageListItem(u8 *dest, const struct PokenavMonListItem *item, u32 genderX)
{
    u32 gender, level;
    u8 *end;

    if (item->boxId == TOTAL_BOXES_COUNT)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][item->monId];
        gender = GetMonGender(mon);
        level = GetLevelFromMonExp(mon);
        GetMonData(mon, MON_DATA_NICKNAME, dest);
    }
    else
    {
        struct BoxPokemon *mon = GetBoxedMonPtr(item->boxId, item->monId);
        gender = GetBoxMonGender(mon);
        level = GetLevelFromBoxMonExp(mon);
        GetBoxMonData(mon, MON_DATA_NICKNAME, dest);
    }

    end = StringGet_Nickname(dest);
    dest = WrapFontIdToFit(dest, end, FONT_NORMAL, genderX - 4);
    dest = CopyPageGenderSymbol(CopySkip(dest, genderX), gender);
    dest = CopySkip(dest, genderX + LEVEL_X);
    *dest++ = CHAR_EXTRA_SYMBOL;
    *dest++ = CHAR_LV_2;
    return ConvertIntToDecimalStringN(dest, level, STR_CONV_MODE_LEFT_ALIGN, 3);
}
