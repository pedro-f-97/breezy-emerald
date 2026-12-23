#include "global.h"
#include "battle_main.h"
#include "bg.h"
#include "breezy_ui.h"
#include "gym_leader_rematch.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "party_menu.h"
#include "pokemon.h"
#include "pokenav.h"
#include "region_map.h"
#include "sound.h"
#include "string_util.h"
#include "strings.h"
#include "window.h"
#include "constants/battle.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Breezy Emerald: a page with the options on the right, a picture and facts about the selected one on the left,
// and its description at the bottom. The top bar belongs to pokenav_main_menu.c

#define PAGE_PALETTE_ID        1
#define COLOR_BOX_PALETTE_ID   2 // page palette with the condition colors in place of COLOR_BOX_COLORS
#define BACKGROUND_PALETTE_ID  3
#define COLOR_BOX_COLORS       2
#define ICON_COLOR             15
#define BACKGROUND_BASE_TILE   96

#define INFO_X                 1
#define INFO_WIDTH             104
#define LIST_X                 107
#define LIST_WIDTH             132
#define PANELS_Y               2
#define PANELS_HEIGHT          115
#define DESCRIPTION_Y          119
#define DESCRIPTION_HEIGHT     24

#define ROW_X                  (LIST_X + 3)
#define ROW_WIDTH              (LIST_WIDTH - 6)
#define ROWS_Y                 11
#define ROW_HEIGHT             20
#define SEARCH_ROWS_Y          12 // the color boxes are whole tiles, so the rows have to fit the tiles
#define SEARCH_ROW_HEIGHT      16
#define COLOR_BOX_TILE_X       16

#define ICON_SIZE              40
#define ICON_X                 (INFO_X + (INFO_WIDTH - ICON_SIZE) / 2)
#define ICON_Y                 10
#define ICON_ALONE_Y           39
#define FACTS_LINE_Y           59
#define FACTS_Y                66
#define FACTS_LINE_HEIGHT      18

enum {
    ICON_MAP,
    ICON_CONDITION,
    ICON_MATCH_CALL,
    ICON_RIBBONS,
    ICON_SWITCH_OFF,
};

struct Pokenav_MenuGfx
{
    u32 loopedTaskId;
    u16 windowId;
    u8 cursorPos;
    bool8 pokenavAlreadyOpen;
    bool8 rematchNearby;
    u32 numRegistered;
    ALIGNED(4) u8 bg1TilemapBuffer[BG_SCREEN_SIZE];
};

static bool32 OpenPokenavMenu(bool32 pokenavAlreadyOpen);
static u32 LoopedTask_OpenMenu(s32);
static u32 LoopedTask_MoveMenuCursor(s32);
static u32 LoopedTask_OpenSubmenu(s32);
static u32 LoopedTask_ReturnFromSubmenu(s32);
static u32 LoopedTask_SelectRibbonsNoWinners(s32);
static u32 LoopedTask_ReShowDescription(s32);
static u32 LoopedTask_OpenPokenavFeature(s32);
static void LoadMenuPalettes(void);
static void DrawMenuBar(void);
static void DrawMenuList(void);
static void DrawMenuRow(u32 cursorPos);
static void DrawMenuInfo(void);
static void DrawMenuDescription(const u8 *text);
static void DrawCurrentMenuDescription(void);

static const u8 sMenuIcons_Gfx[] = INCGFX_U8("graphics/pokenav/menu_icons.png", ".4bpp");

static const struct BgTemplate sPokenavMainMenuBgTemplates[] =
{
    {
        .bg = 1,
        .charBaseIndex = 1,
        .mapBaseIndex = 6,
        .priority = 1,
    },
    {
        .bg = 3,
        .charBaseIndex = 2,
        .mapBaseIndex = 7,
        .priority = 3,
    },
};

static const struct WindowTemplate sPageWindowTemplate = PAGE_WINDOW(1, PAGE_PALETTE_ID);

static const LoopedTask sMenuHandlerLoopTaskFuncs[] =
{
    [POKENAV_MENU_FUNC_NONE]                  = NULL,
    [POKENAV_MENU_FUNC_MOVE_CURSOR]           = LoopedTask_MoveMenuCursor,
    [POKENAV_MENU_FUNC_OPEN_CONDITION]        = LoopedTask_OpenSubmenu,
    [POKENAV_MENU_FUNC_RETURN_TO_MAIN]        = LoopedTask_ReturnFromSubmenu,
    [POKENAV_MENU_FUNC_OPEN_CONDITION_SEARCH] = LoopedTask_OpenSubmenu,
    [POKENAV_MENU_FUNC_RETURN_TO_CONDITION]   = LoopedTask_ReturnFromSubmenu,
    [POKENAV_MENU_FUNC_NO_RIBBON_WINNERS]     = LoopedTask_SelectRibbonsNoWinners,
    [POKENAV_MENU_FUNC_RESHOW_DESCRIPTION]    = LoopedTask_ReShowDescription,
    [POKENAV_MENU_FUNC_OPEN_FEATURE]          = LoopedTask_OpenPokenavFeature
};

static const u8 sText_Cool[] = _("COOL");
static const u8 sText_Beauty[] = _("BEAUTY");
static const u8 sText_Cute[] = _("CUTE");
static const u8 sText_Smart[] = _("SMART");
static const u8 sText_Tough[] = _("TOUGH");
static const u8 sText_Cancel[] = _("CANCEL");

static const struct
{
    const u8 *name;
    const u8 *description;
} sMenuOptions[] =
{
    [POKENAV_MENUITEM_MAP]                     = {COMPOUND_STRING("HOENN MAP"),  COMPOUND_STRING("Check the map of the HOENN region.")},
    [POKENAV_MENUITEM_CONDITION]               = {COMPOUND_STRING("CONDITION"),  COMPOUND_STRING("Check POKéMON in detail.")},
    [POKENAV_MENUITEM_MATCH_CALL]              = {COMPOUND_STRING("MATCH CALL"), COMPOUND_STRING("Call a registered TRAINER.")},
    [POKENAV_MENUITEM_RIBBONS]                 = {COMPOUND_STRING("RIBBONS"),    COMPOUND_STRING("Check obtained RIBBONS.")},
    [POKENAV_MENUITEM_SWITCH_OFF]              = {COMPOUND_STRING("SWITCH OFF"), COMPOUND_STRING("Put away the POKéNAV.")},
    [POKENAV_MENUITEM_CONDITION_PARTY]         = {COMPOUND_STRING("PARTY"),      COMPOUND_STRING("Check party POKéMON in detail.")},
    [POKENAV_MENUITEM_CONDITION_SEARCH]        = {COMPOUND_STRING("SEARCH"),     COMPOUND_STRING("Check all POKéMON in detail.")},
    [POKENAV_MENUITEM_CONDITION_CANCEL]        = {sText_Cancel,                  COMPOUND_STRING("Return to the POKéNAV menu.")},
    [POKENAV_MENUITEM_CONDITION_SEARCH_COOL]   = {sText_Cool,                    COMPOUND_STRING("Find cool POKéMON.")},
    [POKENAV_MENUITEM_CONDITION_SEARCH_BEAUTY] = {sText_Beauty,                  COMPOUND_STRING("Find beautiful POKéMON.")},
    [POKENAV_MENUITEM_CONDITION_SEARCH_CUTE]   = {sText_Cute,                    COMPOUND_STRING("Find cute POKéMON.")},
    [POKENAV_MENUITEM_CONDITION_SEARCH_SMART]  = {sText_Smart,                   COMPOUND_STRING("Find smart POKéMON.")},
    [POKENAV_MENUITEM_CONDITION_SEARCH_TOUGH]  = {sText_Tough,                   COMPOUND_STRING("Find tough POKéMON.")},
    [POKENAV_MENUITEM_CONDITION_SEARCH_CANCEL] = {sText_Cancel,                  COMPOUND_STRING("Return to the CONDITION menu.")},
};

static bool32 AreAnyTrainerRematchesNearby(void)
{
#if FREE_MATCH_CALL == FALSE
    s32 i;

    for (i = 0; i < REMATCH_TABLE_ENTRIES; i++)
    {
        if (GetMatchTableMapSectionId(i) == gMapHeader.regionMapSectionId
            && IsRematchEntryRegistered(i)
            && gSaveBlock1Ptr->trainerRematches[i])
            return TRUE;
    }
#endif //FREE_MATCH_CALL

    return FALSE;
}

bool32 OpenPokenavMenuInitial(void)
{
    return OpenPokenavMenu(FALSE);
}

bool32 OpenPokenavMenuNotInitial(void)
{
    return OpenPokenavMenu(TRUE);
}

static bool32 OpenPokenavMenu(bool32 pokenavAlreadyOpen)
{
    struct Pokenav_MenuGfx *gfx = AllocSubstruct(POKENAV_SUBSTRUCT_MENU_GFX, sizeof(struct Pokenav_MenuGfx));

    if (gfx == NULL)
        return FALSE;

    gfx->pokenavAlreadyOpen = pokenavAlreadyOpen;
    gfx->rematchNearby = AreAnyTrainerRematchesNearby();
    gfx->numRegistered = CountRegisteredMatchCalls();
    gfx->loopedTaskId = CreateLoopedTask(LoopedTask_OpenMenu, 1);
    return TRUE;
}

void CreateMenuHandlerLoopedTask(s32 ltIdx)
{
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);

    gfx->loopedTaskId = CreateLoopedTask(sMenuHandlerLoopTaskFuncs[ltIdx], 1);
}

bool32 IsMenuHandlerLoopedTaskActive(void)
{
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);

    return IsLoopedTaskActive(gfx->loopedTaskId);
}

void FreeMenuHandlerSubstruct2(void)
{
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);

    RemoveWindow(gfx->windowId);
    FreePokenavSubstruct(POKENAV_SUBSTRUCT_MENU_GFX);
}

static u32 LoopedTask_OpenMenu(s32 state)
{
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);

    switch (state)
    {
    case 0:
        HideBg(1);
        HideBg(2);
        HideBg(3);
        InitBgTemplates(sPokenavMainMenuBgTemplates, ARRAY_COUNT(sPokenavMainMenuBgTemplates));
        ChangeBgX(1, 0, BG_COORD_SET);
        ChangeBgY(1, 0, BG_COORD_SET);
        ChangeBgX(3, 0, BG_COORD_SET);
        ChangeBgY(3, 0, BG_COORD_SET);
        LoadEmeraldBackground(3, BACKGROUND_BASE_TILE, BACKGROUND_PALETTE_ID);
        LoadMenuPalettes();
        return LT_INC_AND_PAUSE;
    case 1:
        CpuFill16(0, gfx->bg1TilemapBuffer, sizeof(gfx->bg1TilemapBuffer));
        SetBgTilemapBuffer(1, gfx->bg1TilemapBuffer);
        gfx->windowId = AddWindow(&sPageWindowTemplate);
        FillWindowPixelBuffer(gfx->windowId, PIXEL_FILL(0));
        PutWindowTilemap(gfx->windowId);
        DrawPagePanel(gfx->windowId, INFO_X, PANELS_Y, INFO_WIDTH, PANELS_HEIGHT);
        DrawPagePanel(gfx->windowId, LIST_X, PANELS_Y, LIST_WIDTH, PANELS_HEIGHT);
        DrawPagePanel(gfx->windowId, INFO_X, DESCRIPTION_Y, LIST_X + LIST_WIDTH - INFO_X, DESCRIPTION_HEIGHT);
        DrawMenuBar();
        DrawMenuList();
        DrawMenuInfo();
        DrawCurrentMenuDescription();
        CopyWindowToVram(gfx->windowId, COPYWIN_FULL);
        return LT_INC_AND_PAUSE;
    case 2:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;
        if (gfx->pokenavAlreadyOpen)
        {
            FadeToBlackExceptPrimary();
            PokenavFadeScreen(POKENAV_FADE_FROM_BLACK);
        }
        else
        {
            BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
            PlaySE(SE_POKENAV_ON);
            PokenavFadeScreen(POKENAV_FADE_FROM_BLACK_ALL);
        }
        ShowBg(1);
        ShowBg(3);
        return LT_INC_AND_PAUSE;
    case 3:
        if (IsPaletteFadeActive())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

static u32 LoopedTask_MoveMenuCursor(s32 state)
{
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);
    u32 previousPos;

    switch (state)
    {
    case 0:
        PlaySE(SE_SELECT);
        previousPos = gfx->cursorPos;
        gfx->cursorPos = GetPokenavCursorPos();
        DrawMenuRow(previousPos);
        DrawMenuRow(gfx->cursorPos);
        DrawCurrentMenuDescription();
        if (GetPokenavMenuType() < POKENAV_MENU_TYPE_CONDITION)
            DrawMenuInfo();
        CopyWindowToVram(gfx->windowId, COPYWIN_GFX);
        return LT_INC_AND_PAUSE;
    case 1:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

static u32 LoopedTask_OpenSubmenu(s32 state)
{
    if (state == 0)
        PlaySE(SE_SELECT);
    return LoopedTask_ReturnFromSubmenu(state);
}

static u32 LoopedTask_ReturnFromSubmenu(s32 state)
{
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);

    switch (state)
    {
    case 0:
        DrawMenuBar();
        DrawMenuList();
        DrawMenuInfo();
        DrawCurrentMenuDescription();
        CopyWindowToVram(gfx->windowId, COPYWIN_FULL);
        return LT_INC_AND_PAUSE;
    case 1:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

static u32 LoopedTask_SelectRibbonsNoWinners(s32 state)
{
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);

    switch (state)
    {
    case 0:
        PlaySE(SE_FAILURE);
        DrawMenuDescription(COMPOUND_STRING("There are no RIBBON winners."));
        CopyWindowToVram(gfx->windowId, COPYWIN_GFX);
        return LT_INC_AND_PAUSE;
    case 1:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

// For redisplaying the Ribbons description to replace the No Ribbon Winners message
static u32 LoopedTask_ReShowDescription(s32 state)
{
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);

    switch (state)
    {
    case 0:
        PlaySE(SE_SELECT);
        DrawCurrentMenuDescription();
        CopyWindowToVram(gfx->windowId, COPYWIN_GFX);
        return LT_INC_AND_PAUSE;
    case 1:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

// For selecting a feature option from a menu, e.g. the Map, Match Call, Beauty search, etc.
// The map and Match Call keep the top bar, the other features still have the help bar at the bottom
static u32 LoopedTask_OpenPokenavFeature(s32 state)
{
    u32 item = GetCurrentMenuItemId();
    bool32 keepsBar = item == POKENAV_MENUITEM_MAP || item == POKENAV_MENUITEM_MATCH_CALL;

    switch (state)
    {
    case 0:
        PlaySE(SE_SELECT);
        if (!keepsBar)
            PrintHelpBarText(GetHelpBarTextId());
        if (GetPokenavMenuType() >= POKENAV_MENU_TYPE_CONDITION)
            LoadLeftHeaderGfxForIndex(POKENAV_GFX_CONDITION_MENU); // the condition pages only show it
        return LT_INC_AND_PAUSE;
    case 1:
        if (WaitForHelpBar())
            return LT_PAUSE;
        if (!keepsBar)
            SlideMenuHeaderUp();
        PokenavFadeScreen(POKENAV_FADE_TO_BLACK);
        return LT_INC_AND_PAUSE;
    case 2:
        if (IsPaletteFadeActive() || (!keepsBar && MainMenuLoopedTaskIsBusy()))
            return LT_PAUSE;
        HideBg(1);
        HideBg(3);
        break;
    }
    return LT_FINISH;
}

static void LoadMenuPalettes(void)
{
    static const u16 sIconColor = RGB(7, 23, 13);
    static const u16 sConditionColors[] =
    {
        RGB(31, 19, 11), // cool
        RGB(16, 19, 31), // beauty
        RGB(31, 21, 25), // cute
        RGB(14, 27, 14), // smart
        RGB(31, 29,  7), // tough
    };

    LoadEmeraldPagePalette(PAGE_PALETTE_ID);
    LoadPalette(&sIconColor, BG_PLTT_ID(PAGE_PALETTE_ID) + ICON_COLOR, sizeof(sIconColor));
    LoadEmeraldPagePalette(COLOR_BOX_PALETTE_ID);
    LoadPalette(sConditionColors, BG_PLTT_ID(COLOR_BOX_PALETTE_ID) + COLOR_BOX_COLORS, sizeof(sConditionColors));
}

static void DrawMenuBar(void)
{
    switch (GetPokenavMenuType())
    {
    case POKENAV_MENU_TYPE_CONDITION:
        DrawPokenavBar(sMenuOptions[POKENAV_MENUITEM_CONDITION].name, HELPBAR_SUBMENU);
        break;
    case POKENAV_MENU_TYPE_CONDITION_SEARCH:
        DrawPokenavBar(sMenuOptions[POKENAV_MENUITEM_CONDITION_SEARCH].name, HELPBAR_SUBMENU);
        break;
    default:
        DrawPokenavBar(gText_MenuPokenav, HELPBAR_MAIN_MENU);
        break;
    }
}

static void DrawMenuList(void)
{
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);
    u32 numRows = GetPokenavMenuItemCount();
    bool32 hasColors = GetPokenavMenuType() == POKENAV_MENU_TYPE_CONDITION_SEARCH;

    gfx->cursorPos = GetPokenavCursorPos();
    FillWindowPixelRect(gfx->windowId, PIXEL_FILL(MENU_COLOR_PANEL), ROW_X, PANELS_Y + 3, ROW_WIDTH, PANELS_HEIGHT - 6);
    for (u32 i = 0; i < numRows; i++)
        DrawMenuRow(i);

    // The boxes are drawn with the rows
    for (u32 i = 0; i < CONTEST_CATEGORIES_COUNT; i++)
        SetBgTilemapPalette(1, COLOR_BOX_TILE_X, 4 + i * 2, 1, 1, hasColors ? COLOR_BOX_PALETTE_ID : PAGE_PALETTE_ID);
}

static void DrawMenuRow(u32 cursorPos)
{
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);
    bool32 isSearch = GetPokenavMenuType() == POKENAV_MENU_TYPE_CONDITION_SEARCH;
    u32 item = GetPokenavMenuItem(cursorPos);
    u32 y = isSearch ? SEARCH_ROWS_Y + cursorPos * SEARCH_ROW_HEIGHT : ROWS_Y + cursorPos * ROW_HEIGHT;

    DrawPageRow(gfx->windowId, ROW_X, y, ROW_WIDTH, cursorPos == gfx->cursorPos);
    PrintPageText(gfx->windowId, FONT_NORMAL, sMenuOptions[item].name, isSearch ? COLOR_BOX_TILE_X * 8 + 13 : ROW_X + 11, y);
    if (item >= POKENAV_MENUITEM_CONDITION_SEARCH_COOL && item <= POKENAV_MENUITEM_CONDITION_SEARCH_TOUGH)
    {
        FillWindowPixelRect(gfx->windowId, PIXEL_FILL(MENU_COLOR_OUTLINE), COLOR_BOX_TILE_X * 8, y + 4, 8, 8);
        FillWindowPixelRect(gfx->windowId, PIXEL_FILL(COLOR_BOX_COLORS + item - POKENAV_MENUITEM_CONDITION_SEARCH_COOL), COLOR_BOX_TILE_X * 8 + 1, y + 5, 6, 6);
    }
    else if (item == POKENAV_MENUITEM_MATCH_CALL && gfx->rematchNearby)
    {
        PrintPageText(gfx->windowId, FONT_NORMAL, COMPOUND_STRING("!"), ROW_X + ROW_WIDTH - 9, y);
    }
}

static void PrintFact(u32 line, const u8 *text)
{
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);
    u32 fontId = GetFontIdToFit(text, FONT_NORMAL, 0, INFO_WIDTH - 10);
    u32 width = GetStringWidth(fontId, text, 0);

    PrintPageText(gfx->windowId, fontId, text, INFO_X + (INFO_WIDTH - width) / 2, FACTS_Y + line * FACTS_LINE_HEIGHT);
}

// The first Pokémon of the party and the best of its conditions
static void PrintConditionFacts(void)
{
    static const u8 *const sNames[CONTEST_CATEGORIES_COUNT] = {sText_Cool, sText_Beauty, sText_Cute, sText_Smart, sText_Tough};
    static const u32 sConditions[CONTEST_CATEGORIES_COUNT] = {MON_DATA_COOL, MON_DATA_BEAUTY, MON_DATA_CUTE, MON_DATA_SMART, MON_DATA_TOUGH};

    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        const u8 *best = COMPOUND_STRING("---");
        u32 highest = 0;

        if (!GetMonData(mon, MON_DATA_SANITY_HAS_SPECIES) || GetMonData(mon, MON_DATA_SANITY_IS_EGG))
            continue;

        for (u32 j = 0; j < CONTEST_CATEGORIES_COUNT; j++)
        {
            u32 value = GetMonData(mon, sConditions[j]);

            if (value > highest)
            {
                highest = value;
                best = sNames[j];
            }
        }
        GetMonNickname(mon, gStringVar1);
        PrintFact(0, gStringVar1);
        StringCopy(gStringVar1, best);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Best: {STR_VAR_1}"));
        PrintFact(1, gStringVar4);
        return;
    }
}

static void DrawMenuInfo(void)
{
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);
    u32 icon;

    FillWindowPixelRect(gfx->windowId, PIXEL_FILL(MENU_COLOR_PANEL), INFO_X + 3, PANELS_Y + 3, INFO_WIDTH - 6, PANELS_HEIGHT - 6);
    switch (GetCurrentMenuItemId())
    {
    case POKENAV_MENUITEM_MAP:
        icon = ICON_MAP;
        GetMapNameGeneric(gStringVar4, gMapHeader.regionMapSectionId);
        PrintFact(0, COMPOUND_STRING("You are in"));
        PrintFact(1, gStringVar4);
        break;
    case POKENAV_MENUITEM_MATCH_CALL:
        icon = ICON_MATCH_CALL;
        ConvertIntToDecimalStringN(gStringVar1, gfx->numRegistered, STR_CONV_MODE_LEFT_ALIGN, 3);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Registered: {STR_VAR_1}"));
        PrintFact(0, gStringVar4);
        if (gfx->rematchNearby)
            PrintFact(1, COMPOUND_STRING("Rematch here!"));
        break;
    case POKENAV_MENUITEM_RIBBONS:
        icon = ICON_RIBBONS;
        ConvertIntToDecimalStringN(gStringVar1, GetNumMonsWithRibbons(), STR_CONV_MODE_LEFT_ALIGN, 3);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1} POKéMON"));
        PrintFact(0, gStringVar4);
        PrintFact(1, COMPOUND_STRING("with RIBBONS"));
        break;
    case POKENAV_MENUITEM_SWITCH_OFF:
        icon = ICON_SWITCH_OFF;
        break;
    default:
        icon = ICON_CONDITION;
        PrintConditionFacts();
        break;
    }

    BlitBitmapRectToWindow(gfx->windowId, sMenuIcons_Gfx, 0, icon * ICON_SIZE, ICON_SIZE, ICON_SIZE * (ICON_SWITCH_OFF + 1),
                           ICON_X, icon == ICON_SWITCH_OFF ? ICON_ALONE_Y : ICON_Y, ICON_SIZE, ICON_SIZE);
    if (icon != ICON_SWITCH_OFF)
        FillWindowPixelRect(gfx->windowId, PIXEL_FILL(MENU_COLOR_PALE), INFO_X + 7, FACTS_LINE_Y, INFO_WIDTH - 14, 1);
}

static void DrawMenuDescription(const u8 *text)
{
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);

    FillWindowPixelRect(gfx->windowId, PIXEL_FILL(MENU_COLOR_PANEL), INFO_X + 3, DESCRIPTION_Y + 3, LIST_X + LIST_WIDTH - INFO_X - 6, DESCRIPTION_HEIGHT - 6);
    PrintPageText(gfx->windowId, FONT_NORMAL, text, INFO_X + 6, DESCRIPTION_Y + 3);
}

static void DrawCurrentMenuDescription(void)
{
    DrawMenuDescription(sMenuOptions[GetCurrentMenuItemId()].description);
}
