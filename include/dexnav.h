#ifndef GUARD_DEXNAV_H
#define GUARD_DEXNAV_H

#include "config/dexnav.h"

// GUI Info
// Breezy Emerald: two pages, each with two sections of 6x2 icons.
// Page 1 is Water / Land, page 2 (SELECT, view only) is Fishing / Honey.
enum DexNavPage
{
    DEXNAV_PAGE_MAIN,
    DEXNAV_PAGE_EXTRA,
    DEXNAV_PAGE_COUNT
};

enum DexNavSection
{
    DEXNAV_SECTION_TOP,     // Water or Fishing
    DEXNAV_SECTION_BOTTOM,  // Land or Honey
    DEXNAV_SECTION_COUNT
};

enum RowGUIInfo
{
    ROW_TOP_FIRST,
    ROW_TOP_SECOND,
    ROW_BOTTOM_FIRST,
    ROW_BOTTOM_SECOND,
    ROWS_COUNT
};

#define DEXNAV_COLS             6
#define DEXNAV_ROWS_PER_SECTION 2
#define DEXNAV_SECTION_SLOTS    (DEXNAV_COLS * DEXNAV_ROWS_PER_SECTION)

#define DEXNAV_ICON_X           21
#define DEXNAV_ICON_X_STEP      24
#define DEXNAV_TOP_ICON_Y       32
#define DEXNAV_BOTTOM_ICON_Y    84
#define DEXNAV_ICON_Y_STEP      20

enum EncounterType
{
    ENCOUNTER_TYPE_LAND,
    ENCOUNTER_TYPE_WATER,
    ENCOUNTER_TYPE_HIDDEN // Get from species
};

// SEARCH INFO
#define SCANSTART_X             0
#define SCANSTART_Y             0
#define SCANSIZE_X              12
#define SCANSIZE_Y              12

// Breezy Emerald: info panel layout. WINDOW_INFO (right column) starts at x 160, y 16 and
// WINDOW_DETAILS (bottom strip) at x 0, y 120; the pill labels and boxes are in gui_tiles.png
#define INFO_SLOT_Y(n)          ((n) == 0 ? 1 : (n) == 1 ? 36 : 75)   // top of the n-th label pill in WINDOW_INFO
#define INFO_LABEL_X            12
#define INFO_LABEL_Y            -1
#define INFO_LABEL_WIDTH        58
#define INFO_VALUE_X            6
#define INFO_VALUE_Y            11
#define INFO_VALUE_WIDTH        68
#define TYPE_ICONS_Y            64

#define DETAILS_LABEL_Y         0
#define DETAILS_VALUE_Y         13
#define DETAILS_LINE_H          12
#define DETAILS_ABILITY_X       4
#define DETAILS_ABILITY_WIDTH   100
#define DETAILS_ITEM_X          110
#define DETAILS_ITEM_WIDTH      126

#define MON_LEVEL_NONEXISTENT   255 // If mon not in area GetEncounterLevel returns this to exit the search

// GUI tags
#define ICON_PAL_TAG            56000
#define ICON_GFX_TAG            55130
#define SELECTION_CURSOR_TAG    0x4005
#define CAPTURED_ALL_TAG        0x4002

// Search tags
#define OWNED_ICON_TAG          0x4003
#define HIDDEN_SEARCH_TAG       SELECTION_CURSOR_TAG
#define HIDDEN_MON_ICON_TAG     0x4006
#define LIT_STAR_TILE_TAG       0x4010
#define HELD_ITEM_TAG           0xd750

// DexNav search variable
#define DEXNAV_MASK_SPECIES         0x3FFF  // First 14 bits
#define DEXNAV_MASK_ENVIRONMENT     0xC000  // Last two bit

void EndDexNavSearch(void);
void Task_OpenDexNavFromStartMenu(u8 taskId);
bool32 TryStartDexNavSearch(void);
void TryIncrementSpeciesSearchLevel(void);
void ResetDexNavSearch(void);
bool32 TryFindHiddenPokemon(void);
u32 CalculateDexNavShinyRolls(void);
void IncrementDexNavChain(void);
bool32 OnStep_DexNavSearch(void);
bool32 IsDexNavSearchActive(void); // Breezy Emerald

extern enum Species gDexNavSpecies;

#endif // GUARD_DEXNAV_H
