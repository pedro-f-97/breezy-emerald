#ifndef GUARD_DEXNAV_H
#define GUARD_DEXNAV_H

#include "config/dexnav.h"

// GUI Info
enum RowGUIInfo
{
    ROW_WATER,
    ROW_LAND_TOP,
    ROW_LAND_BOT,
    ROWS_COUNT
};

#define ROW_WATER_ICON_X        25
#define ROW_WATER_ICON_Y        37

#define ROW_LAND_ICON_X         23
#define ROW_LAND_TOP_ICON_Y     74
#define ROW_LAND_BOT_ICON_Y     (ROW_LAND_TOP_ICON_Y + 28)

enum EncounterType
{
    ENCOUNTER_TYPE_LAND,
    ENCOUNTER_TYPE_WATER,
    ENCOUNTER_TYPE_HIDDEN // Get from species
};

#define COL_WATER_COUNT         5
#define COL_LAND_COUNT          6

#define COL_WATER_MAX           (COL_WATER_COUNT - 1)
#define COL_LAND_MAX            (COL_LAND_COUNT - 1)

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
