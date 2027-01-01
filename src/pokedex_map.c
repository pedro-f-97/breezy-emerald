#include "global.h"
#include "bg.h"
#include "breezy_ui.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "item.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "menu_helpers.h"
#include "overworld.h"
#include "palette.h"
#include "pokedex.h"
#include "pokedex_area_screen.h"
#include "pokedex_map.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "region_map.h"
#include "rtc.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "wild_encounter.h"
#include "window.h"
#include "constants/items.h"
#include "constants/region_map_sections.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Breezy Emerald: the region map of the Pokédex. The panel of the zoomed view shows the wild species of the
// place under the cursor, one page per method. In full view the panel slides down until only its title shows

#define MAX_MAPS            200
#define MAX_PAGES           20
#define MAX_PAGE_SPECIES    48 // species of a method in a place, in one or more pages
#define MAX_CELL_SPECIES    96
#define ICON_COLS           4
#define ICONS_PER_PAGE      12

#define ICON_X              143
#define ICON_Y              67
#define ICON_X_STEP         26
#define ICON_Y_STEP         26

#define PALETTE_PANEL       14
#define PALETTE_BAR         15
#define PANEL_COLOR_METHOD  15 // the color of the page's method, after those of LoadEmeraldPagePalette

// The same panel as the map of the PokéNav
#define PANEL_TILE_X        15
#define PANEL_TILE_Y        2
#define PANEL_TILE_WIDTH    15
#define PANEL_TILE_HEIGHT   18
#define PANEL_MARGIN        4 // px of the window that show the map, to the left of the panel
#define PANEL_WIDTH         (PANEL_TILE_WIDTH * 8 - PANEL_MARGIN - 2)
#define PANEL_HEIGHT        (PANEL_TILE_HEIGHT * 8 - 3)
#define TEXT_X              (PANEL_MARGIN + 6)
#define TEXT_WIDTH          (PANEL_WIDTH - 10)
#define TITLE_Y             6
#define LINE_Y              23
#define METHOD_Y            26
#define NEXT_PAGE_Y         126
#define LABEL_HEIGHT        11
#define FULL_VIEW_SCROLL    (-121 * 256)
#define FULL_VIEW_SPEED     0x5A0

enum {
    WIN_BAR,
    WIN_PANEL,
};

enum {
    TAG_MAP_PLAYER_ICON = 1000,
    TAG_MAP_CURSOR,
};

enum MapMethod {
    METHOD_LAND,
    METHOD_WATER,
    METHOD_FISHING,
    METHOD_ROCK_SMASH,
    METHOD_HONEY,
    METHOD_COUNT,
};

struct WildMap
{
    u16 headerId;
    mapsec_u16_t mapSecId;
    mapsec_u16_t cellMapSecId; // the place of the region map it is shown in, such as the route of a cave
};

struct MapPage
{
    mapsec_u16_t mapSecId;
    u8 method;
    u8 firstSpecies;
};

struct PokedexMap
{
    struct RegionMap regionMap;
    void (*callback)(void);
    struct WildMap maps[MAX_MAPS];
    u16 mapCount;
    mapsec_u16_t cellMapSecId;
    struct MapPage pages[MAX_PAGES];
    u8 pageCount;
    u8 page;
    u8 preferredMethod; // the last one chosen by the player, kept when the cursor moves
    bool8 panelRising;
    u8 iconSpriteIds[ICONS_PER_PAGE];
    u16 species[MAX_CELL_SPECIES];
    u8 ALIGNED(4) barTilemap[BG_SCREEN_SIZE];
    u8 ALIGNED(4) panelTilemap[BG_SCREEN_SIZE * 2];
};

static EWRAM_DATA struct PokedexMap *sPokedexMap = NULL;

static const struct BgTemplate sBgTemplates[] =
{
    {.bg = 0, .charBaseIndex = 0, .mapBaseIndex = 14, .priority = 0},
    // Tall, so that the panel does not wrap around when it slides down
    {.bg = 1, .charBaseIndex = 0, .mapBaseIndex = 12, .screenSize = 2, .priority = 1},
    {.bg = 2, .charBaseIndex = 2, .mapBaseIndex = 28, .screenSize = 2, .paletteMode = 1, .priority = 2},
};

static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_BAR] =
    {
        .bg = 0,
        .width = DISPLAY_TILE_WIDTH,
        .height = 2,
        .paletteNum = PALETTE_BAR,
        .baseBlock = 1,
    },
    [WIN_PANEL] =
    {
        .bg = 1,
        .tilemapLeft = PANEL_TILE_X,
        .tilemapTop = PANEL_TILE_Y,
        .width = PANEL_TILE_WIDTH,
        .height = PANEL_TILE_HEIGHT,
        .paletteNum = PALETTE_PANEL,
        .baseBlock = 1 + DISPLAY_TILE_WIDTH * 2,
    },
    DUMMY_WIN_TEMPLATE
};

static const struct
{
    const u8 *name;
    u16 color;
} sMethods[METHOD_COUNT] =
{
    [METHOD_LAND]       = {COMPOUND_STRING("LAND"),       RGB(7, 22, 13)},
    [METHOD_WATER]      = {COMPOUND_STRING("WATER"),      RGB(6, 16, 26)},
    [METHOD_FISHING]    = {COMPOUND_STRING("FISHING"),    RGB(8, 13, 24)},
    [METHOD_ROCK_SMASH] = {COMPOUND_STRING("ROCK SMASH"), RGB(17, 13, 9)},
    [METHOD_HONEY]      = {COMPOUND_STRING("HONEY"),      RGB(25, 16, 3)},
};

static const u8 sText_Title[] = _("POKéDEX MAP");
static const u8 sText_HelpFull[] = _("{A_BUTTON}ZOOM  {B_BUTTON}BACK");
static const u8 sText_HelpZoomed[] = _("{A_BUTTON}FULL  {B_BUTTON}BACK");
static const u8 sText_Caught[] = _("CAUGHT ");
static const u8 sText_NoWildMons[] = _("No wild POKéMON.");

static void CB2_PokedexMap(void);
static void VBlankCB_PokedexMap(void);
static void MapCB_WaitFadeIn(void);
static void MapCB_HandleInput(void);
static void MapCB_Zoom(void);
static void MapCB_Exit(void);

// The maps with wild Pokémon of this region and the place of the region map that shows each one
static void LoadWildMaps(void)
{
    enum RegionMapType regionMapType = GetRegionMapType(gMapHeader.regionMapSectionId);
    u32 alteringCaveId = VarGet(VAR_ALTERING_CAVE_WILD_SET);
    u32 alteringCaveCount = 0;

    if (alteringCaveId >= NUM_ALTERING_CAVE_TABLES)
        alteringCaveId = 0;

    for (u32 i = 0; gWildMonHeaders[i].mapGroup != MAP_GROUP(MAP_UNDEFINED) && sPokedexMap->mapCount < MAX_MAPS; i++)
    {
        mapsec_u16_t mapSecId = Overworld_GetMapHeaderByGroupAndId(gWildMonHeaders[i].mapGroup, gWildMonHeaders[i].mapNum)->regionMapSectionId;
        mapsec_u16_t cellMapSecId = MAPSEC_NONE;
        struct WildMap *map = &sPokedexMap->maps[sPokedexMap->mapCount];

        if (GetRegionMapType(mapSecId) != regionMapType || IsUndiscoveredLandmark(mapSecId))
            continue;
        if (mapSecId == MAPSEC_ALTERING_CAVE && alteringCaveCount++ != alteringCaveId)
            continue;

        // A place without cells of its own, such as a cave, belongs to those at its coordinates
        for (u32 y = MAPCURSOR_Y_MIN; y <= MAPCURSOR_Y_MAX && cellMapSecId != mapSecId; y++)
        {
            for (u32 x = MAPCURSOR_X_MIN; x <= MAPCURSOR_X_MAX && cellMapSecId != mapSecId; x++)
            {
                if (GetRegionMapSecIdAt(x, y) == mapSecId)
                    cellMapSecId = mapSecId;
            }
        }
        if (cellMapSecId != mapSecId)
            cellMapSecId = GetRegionMapSecIdAt(gRegionMapEntries[mapSecId].x + MAPCURSOR_X_MIN, gRegionMapEntries[mapSecId].y + MAPCURSOR_Y_MIN);

        map->headerId = i;
        map->mapSecId = mapSecId;
        map->cellMapSecId = cellMapSecId;
        sPokedexMap->mapCount++;
    }
}

// Appends the species of the slots without repeating any. Returns the new count
static u32 AddSpecies(u16 *list, u32 count, u32 max, const struct WildPokemon *slots, u32 slotCount)
{
    for (u32 i = 0; i < slotCount; i++)
    {
        enum Species species = slots[i].species;
        u32 j;

        if (species == SPECIES_NONE)
            continue;
        for (j = 0; j < count; j++)
        {
            if (SpeciesToNationalPokedexNum(list[j]) == SpeciesToNationalPokedexNum(species))
                break;
        }
        if (j == count && count < max)
            list[count++] = species;
    }
    return count;
}

// The species that the map has at this time of the day. When fishing, only those of the rods in the Bag
static u32 AddMapSpecies(u16 *list, u32 count, u32 max, u32 headerId, enum MapMethod method)
{
    static const struct
    {
        u16 rod;
        u16 slotCount;
    } sRods[] =
    {
        {ITEM_OLD_ROD,   NUM_FISHING_MONS_OLD_ROD_ENCOUNTER_SLOTS},
        {ITEM_GOOD_ROD,  NUM_FISHING_MONS_GOOD_ROD_ENCOUNTER_SLOTS},
        {ITEM_SUPER_ROD, NUM_FISHING_MONS_SUPER_ROD_ENCOUNTER_SLOTS},
    };
    const struct WildEncounterTypes *types = gWildMonHeaders[headerId].encounterTypes;
    const struct WildPokemonInfo *info;
    const struct WildPokemon *slots;

    switch (method)
    {
    case METHOD_LAND:
        info = types[GetTimeOfDayForEncounters(headerId, WILD_AREA_LAND)].landMonsInfo;
        return info == NULL ? count : AddSpecies(list, count, max, info->wildPokemon, NUM_LAND_MONS_ENCOUNTER_SLOTS);
    case METHOD_WATER:
        info = types[GetTimeOfDayForEncounters(headerId, WILD_AREA_WATER)].waterMonsInfo;
        return info == NULL ? count : AddSpecies(list, count, max, info->wildPokemon, NUM_WATER_MONS_ENCOUNTER_SLOTS);
    case METHOD_ROCK_SMASH:
        info = types[GetTimeOfDayForEncounters(headerId, WILD_AREA_ROCKS)].rockSmashMonsInfo;
        return info == NULL ? count : AddSpecies(list, count, max, info->wildPokemon, NUM_ROCK_SMASH_MONS_ENCOUNTER_SLOTS);
    case METHOD_HONEY:
        info = types[GetTimeOfDayForEncounters(headerId, WILD_AREA_HONEY)].honeyMonsInfo;
        return info == NULL ? count : AddSpecies(list, count, max, info->wildPokemon, NUM_HONEY_MONS_ENCOUNTER_SLOTS);
    case METHOD_FISHING:
        info = types[GetTimeOfDayForEncounters(headerId, WILD_AREA_FISHING)].fishingMonsInfo;
        if (info == NULL)
            return count;
        slots = info->wildPokemon;
        for (u32 i = 0; i < ARRAY_COUNT(sRods); i++)
        {
            if (CheckBagHasItem(sRods[i].rod, 1))
                count = AddSpecies(list, count, max, slots, sRods[i].slotCount);
            slots += sRods[i].slotCount;
        }
        return count;
    default:
        return count;
    }
}

// The species of a method in every map of a place, such as the floors of a cave
static u32 GetPlaceSpecies(mapsec_u16_t mapSecId, enum MapMethod method)
{
    u32 count = 0;

    for (u32 i = 0; i < sPokedexMap->mapCount; i++)
    {
        if (sPokedexMap->maps[i].mapSecId == mapSecId)
            count = AddMapSpecies(sPokedexMap->species, count, MAX_PAGE_SPECIES, sPokedexMap->maps[i].headerId, method);
    }
    return count;
}

static u32 GetCellSpecies(void)
{
    u32 count = 0;

    for (u32 i = 0; i < sPokedexMap->mapCount; i++)
    {
        if (sPokedexMap->maps[i].cellMapSecId != sPokedexMap->cellMapSecId)
            continue;
        for (u32 method = 0; method < METHOD_COUNT; method++)
            count = AddMapSpecies(sPokedexMap->species, count, MAX_CELL_SPECIES, sPokedexMap->maps[i].headerId, method);
    }
    return count;
}

static u32 CountCaught(u32 speciesCount)
{
    u32 caught = 0;

    for (u32 i = 0; i < speciesCount; i++)
    {
        if (GetSetPokedexFlag(SpeciesToNationalPokedexNum(sPokedexMap->species[i]), FLAG_GET_CAUGHT))
            caught++;
    }
    return caught;
}

static void AddPlacePages(mapsec_u16_t mapSecId)
{
    for (u32 i = 0; i < sPokedexMap->pageCount; i++)
    {
        if (sPokedexMap->pages[i].mapSecId == mapSecId)
            return;
    }

    for (u32 method = 0; method < METHOD_COUNT; method++)
    {
        u32 count = GetPlaceSpecies(mapSecId, method);

        for (u32 first = 0; first < count && sPokedexMap->pageCount < MAX_PAGES; first += ICONS_PER_PAGE)
        {
            struct MapPage *page = &sPokedexMap->pages[sPokedexMap->pageCount++];

            page->mapSecId = mapSecId;
            page->method = method;
            page->firstSpecies = first;
        }
    }
}

static void LoadPages(void)
{
    const struct RegionMap *regionMap = &sPokedexMap->regionMap;
    u32 x = regionMap->zoomed ? regionMap->zoomedCursorPosX : regionMap->cursorPosX;
    u32 y = regionMap->zoomed ? regionMap->zoomedCursorPosY : regionMap->cursorPosY;

    sPokedexMap->cellMapSecId = regionMap->mapSecType == MAPSECTYPE_NONE ? MAPSEC_NONE : GetRegionMapSecIdAt(x, y);
    sPokedexMap->pageCount = 0;
    sPokedexMap->page = 0;
    if (sPokedexMap->cellMapSecId == MAPSEC_NONE)
        return;

    // The place itself first, then the caves and woods in it
    AddPlacePages(sPokedexMap->cellMapSecId);
    for (u32 i = 0; i < sPokedexMap->mapCount; i++)
    {
        if (sPokedexMap->maps[i].cellMapSecId == sPokedexMap->cellMapSecId)
            AddPlacePages(sPokedexMap->maps[i].mapSecId);
    }

    for (u32 i = 0; i < sPokedexMap->pageCount && sPokedexMap->pages[i].mapSecId == sPokedexMap->pages[0].mapSecId; i++)
    {
        if (sPokedexMap->pages[i].method == sPokedexMap->preferredMethod)
        {
            sPokedexMap->page = i;
            break;
        }
    }
}

// On opening, the page of the cave or woods that the player is in
static void SelectPlayerPlacePage(void)
{
    for (u32 i = 0; i < sPokedexMap->pageCount; i++)
    {
        if (sPokedexMap->pages[i].mapSecId == gMapHeader.regionMapSectionId)
        {
            sPokedexMap->page = i;
            return;
        }
    }
}

static void SpriteCB_MapMonIcon(struct Sprite *sprite)
{
    UpdateMonIconFrame(sprite);
    sprite->y2 = -(GetBgY(1) >> 8); // slides with the panel
}

static void DestroyIcons(void)
{
    for (u32 i = 0; i < ICONS_PER_PAGE; i++)
    {
        if (sPokedexMap->iconSpriteIds[i] != SPRITE_NONE)
            FreeAndDestroyMonIconSprite(&gSprites[sPokedexMap->iconSpriteIds[i]]);
        sPokedexMap->iconSpriteIds[i] = SPRITE_NONE;
    }
}

static void CreateIcons(u32 first, u32 count)
{
    for (u32 i = 0; i < ICONS_PER_PAGE && first + i < count; i++)
    {
        enum Species species = sPokedexMap->species[first + i];

        if (!GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_SEEN))
            species = SPECIES_NONE; // question mark
        sPokedexMap->iconSpriteIds[i] = CreateMonIcon(species, SpriteCB_MapMonIcon, ICON_X + ICON_X_STEP * (i % ICON_COLS),
                                                      ICON_Y + ICON_Y_STEP * (i / ICON_COLS), 4 - i / ICON_COLS, 0xFFFFFFFF);
    }
}

// Returns the width of the text
static u32 PrintRight(u32 y, const u8 *text)
{
    u32 width = GetStringWidth(FONT_SMALL, text, 0);

    PrintPageText(WIN_PANEL, FONT_SMALL, text, TEXT_X + TEXT_WIDTH - width, y);
    return width;
}

static u8 *BufferCaught(u8 *dest, u32 speciesCount)
{
    dest = ConvertIntToDecimalStringN(dest, CountCaught(speciesCount), STR_CONV_MODE_LEFT_ALIGN, 2);
    *dest++ = CHAR_SLASH;
    return ConvertIntToDecimalStringN(dest, speciesCount, STR_CONV_MODE_LEFT_ALIGN, 2);
}

static void DrawLabelBox(u32 y, u32 width, u32 color)
{
    FillWindowPixelRect(WIN_PANEL, PIXEL_FILL(color), TEXT_X, y, width - 2, LABEL_HEIGHT);
    FillWindowPixelRect(WIN_PANEL, PIXEL_FILL(color), TEXT_X - 1, y + 1, width, LABEL_HEIGHT - 2);
}

static void DrawTitle(mapsec_u16_t mapSecId, u32 width)
{
    GetMapNameGeneric(gStringVar1, mapSecId);
    PrintPageText(WIN_PANEL, GetFontIdToFit(gStringVar1, FONT_NORMAL, 0, width), gStringVar1, TEXT_X, TITLE_Y);
    FillWindowPixelRect(WIN_PANEL, PIXEL_FILL(MENU_COLOR_PALE), TEXT_X - 1, LINE_Y, TEXT_WIDTH, 1);
}

static void DrawPage(void)
{
    static const u8 sColors[] = {TEXT_COLOR_TRANSPARENT, MENU_COLOR_PANEL, MENU_COLOR_OUTLINE};
    const struct MapPage *page = &sPokedexMap->pages[sPokedexMap->page];
    const struct MapPage *next = &sPokedexMap->pages[(sPokedexMap->page + 1) % sPokedexMap->pageCount];
    u32 count = GetPlaceSpecies(page->mapSecId, page->method);
    const u8 *text = sMethods[page->method].name;

    DrawTitle(page->mapSecId, TEXT_WIDTH);

    LoadPalette(&sMethods[page->method].color, BG_PLTT_ID(PALETTE_PANEL) + PANEL_COLOR_METHOD, sizeof(u16));
    DrawLabelBox(METHOD_Y + 1, GetStringWidth(FONT_SMALL, text, 0) + 8, PANEL_COLOR_METHOD);
    AddTextPrinterParameterized4(WIN_PANEL, FONT_SMALL, TEXT_X + 3, METHOD_Y - 1, 0, 0, sColors, TEXT_SKIP_DRAW, text);
    BufferCaught(StringCopy(gStringVar4, sText_Caught), count);
    PrintRight(METHOD_Y - 1, gStringVar4);

    if (sPokedexMap->pageCount > 1)
    {
        text = sMethods[next->method].name;
        if (next->mapSecId != page->mapSecId)
        {
            GetMapNameGeneric(gStringVar1, next->mapSecId);
            text = gStringVar1;
        }
        DrawLabelBox(NEXT_PAGE_Y, TEXT_WIDTH, MENU_COLOR_LABEL);
        DrawKeypadIcon(WIN_PANEL, CHAR_SELECT_BUTTON, TEXT_X + 1, NEXT_PAGE_Y - 1);
        AddTextPrinterParameterized4(WIN_PANEL, FONT_SMALL, TEXT_X + TEXT_WIDTH - 5 - GetStringWidth(FONT_SMALL, text, 0), NEXT_PAGE_Y - 2, 0, 0, sColors, TEXT_SKIP_DRAW, text);
    }
    CreateIcons(page->firstSpecies, count);
}

// The title with the species of the whole place, for the full view
static void DrawSummary(void)
{
    u32 count = GetCellSpecies();
    u32 width = 0;

    if (count != 0)
    {
        BufferCaught(gStringVar4, count);
        width = PrintRight(TITLE_Y + 1, gStringVar4) + 4;
    }
    DrawTitle(sPokedexMap->cellMapSecId, TEXT_WIDTH - width);
}

static void DrawPanel(bool32 showPage)
{
    DestroyIcons();
    FillWindowPixelRect(WIN_PANEL, PIXEL_FILL(MENU_COLOR_PANEL), PANEL_MARGIN + 4, 5, PANEL_WIDTH - 6, PANEL_HEIGHT - 6);
    if (sPokedexMap->cellMapSecId != MAPSEC_NONE)
    {
        if (!showPage)
        {
            DrawSummary();
        }
        else if (sPokedexMap->pageCount != 0)
        {
            DrawPage();
        }
        else
        {
            DrawTitle(sPokedexMap->cellMapSecId, TEXT_WIDTH);
            PrintPageText(WIN_PANEL, FONT_SMALL, sText_NoWildMons, TEXT_X, METHOD_Y);
        }
    }
    CopyWindowToVram(WIN_PANEL, COPYWIN_GFX);
}

static void DrawBar(void)
{
    DrawPageBarWithHelp(WIN_BAR, sText_Title, sPokedexMap->regionMap.zoomed ? sText_HelpZoomed : sText_HelpFull);
    CopyWindowToVram(WIN_BAR, COPYWIN_GFX);
}

static void InitPanel(void)
{
    LoadEmeraldPagePalette(PALETTE_BAR);
    LoadEmeraldPagePalette(PALETTE_PANEL);
    PutWindowTilemap(WIN_BAR);
    PutWindowTilemap(WIN_PANEL);
    FillWindowPixelBuffer(WIN_PANEL, PIXEL_FILL(MENU_COLOR_EDGE));
    FillWindowPixelRect(WIN_PANEL, PIXEL_FILL(0), 0, 0, PANEL_MARGIN, PANEL_TILE_HEIGHT * 8);
    DrawPagePanel(WIN_PANEL, PANEL_MARGIN + 1, 2, PANEL_WIDTH, PANEL_HEIGHT);
    CopyBgTilemapBufferToVram(0);
    CopyBgTilemapBufferToVram(1);
}

// The top bar touches the first row of the map. The zoom makes a new cursor
static void ShowCursorOverBar(void)
{
    sPokedexMap->regionMap.cursorSprite->oam.priority = 0;
}

void CB2_OpenPokedexMap(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        ResetVramOamAndBgCntRegs();
        ResetAllBgsCoordinates();
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        ScanlineEffect_Stop();
        ResetTasks();
        ResetPaletteFade();
        ResetSpriteData();
        FreeAllSpritePalettes();
        gReservedSpritePaletteCount = 0;
        sPokedexMap = AllocZeroed(sizeof(*sPokedexMap));
        if (sPokedexMap == NULL)
        {
            SetMainCallback2(CB2_OpenPokedex);
            return;
        }
        for (u32 i = 0; i < ICONS_PER_PAGE; i++)
            sPokedexMap->iconSpriteIds[i] = SPRITE_NONE;
        gMain.state++;
        break;
    case 1:
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(1, sBgTemplates, ARRAY_COUNT(sBgTemplates));
        SetBgTilemapBuffer(0, sPokedexMap->barTilemap);
        SetBgTilemapBuffer(1, sPokedexMap->panelTilemap);
        InitWindows(sWindowTemplates);
        DeactivateAllTextPrinters();
        gMain.state++;
        break;
    case 2:
        InitRegionMap(&sPokedexMap->regionMap, TRUE);
        CreateRegionMapPlayerIcon(TAG_MAP_PLAYER_ICON, TAG_MAP_PLAYER_ICON);
        CreateRegionMapCursor(TAG_MAP_CURSOR, TAG_MAP_CURSOR);
        ShowCursorOverBar();
        TrySetPlayerIconBlink();
        LoadMonIconPalettes();
        gMain.state++;
        break;
    case 3:
        LoadWildMaps();
        gMain.state++;
        break;
    case 4:
        InitPanel();
        LoadPages();
        SelectPlayerPlacePage();
        DrawPanel(TRUE);
        DrawBar();
        gMain.state++;
        break;
    case 5:
        if (IsDma3ManagerBusyWithBgCopy())
            break;
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        SetVBlankCallback(VBlankCB_PokedexMap);
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
        ShowBg(0);
        ShowBg(1);
        ShowBg(2);
        sPokedexMap->callback = MapCB_WaitFadeIn;
        SetMainCallback2(CB2_PokedexMap);
        break;
    }
}

static void CB2_PokedexMap(void)
{
    sPokedexMap->callback();
    if (sPokedexMap == NULL)
        return;
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB_PokedexMap(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    UpdateRegionMapVideoRegs();
}

static void MapCB_WaitFadeIn(void)
{
    if (!gPaletteFade.active)
        sPokedexMap->callback = MapCB_HandleInput;
}

static void MapCB_HandleInput(void)
{
    bool32 zoomed = IsRegionMapZoomed();
    mapsec_u16_t previousMapSecId = sPokedexMap->cellMapSecId;

    switch (DoRegionMapInputCallback())
    {
    case MAP_INPUT_MOVE_END:
        LoadPages();
        if (sPokedexMap->cellMapSecId != previousMapSecId)
            DrawPanel(zoomed);
        break;
    case MAP_INPUT_A_BUTTON:
        PlaySE(SE_SELECT);
        if (!zoomed)
            DrawPanel(TRUE);
        sPokedexMap->panelRising = !zoomed;
        SetRegionMapDataForZoom();
        sPokedexMap->callback = MapCB_Zoom;
        break;
    case MAP_INPUT_B_BUTTON:
    case MAP_INPUT_R_BUTTON:
        PlaySE(SE_SELECT);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        sPokedexMap->callback = MapCB_Exit;
        break;
    case MAP_INPUT_NONE:
        if (JOY_NEW(SELECT_BUTTON) && zoomed && sPokedexMap->pageCount > 1)
        {
            PlaySE(SE_SELECT);
            sPokedexMap->page = (sPokedexMap->page + 1) % sPokedexMap->pageCount;
            sPokedexMap->preferredMethod = sPokedexMap->pages[sPokedexMap->page].method;
            DrawPanel(TRUE);
        }
        break;
    }
}

static void MapCB_Zoom(void)
{
    bool32 isZooming = UpdateRegionMapZoom();
    bool32 isSliding = TRUE;

    if (sPokedexMap->panelRising)
    {
        if (ChangeBgY(1, FULL_VIEW_SPEED, BG_COORD_ADD) >= 0)
        {
            ChangeBgY(1, 0, BG_COORD_SET);
            isSliding = FALSE;
        }
    }
    else if (ChangeBgY(1, FULL_VIEW_SPEED, BG_COORD_SUB) <= FULL_VIEW_SCROLL)
    {
        ChangeBgY(1, FULL_VIEW_SCROLL, BG_COORD_SET);
        isSliding = FALSE;
    }

    if (isZooming || isSliding)
        return;

    ShowCursorOverBar();
    DrawBar();
    if (!sPokedexMap->panelRising)
        DrawPanel(FALSE);
    sPokedexMap->callback = MapCB_HandleInput;
}

static void MapCB_Exit(void)
{
    if (gPaletteFade.active)
        return;

    SetVBlankCallback(NULL);
    DestroyIcons();
    FreeMonIconPalettes();
    FreeRegionMapIconResources();
    FreeAllWindowBuffers();
    UnsetBgTilemapBuffer(0);
    UnsetBgTilemapBuffer(1);
    ResetAllBgsCoordinates();
    FREE_AND_SET_NULL(sPokedexMap);
    SetMainCallback2(CB2_OpenPokedex);
}
