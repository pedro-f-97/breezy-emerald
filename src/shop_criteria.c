#include "global.h"
#include "item.h"
#include "script.h"
#include "event_data.h"
#include "malloc.h"
#include "shop_criteria.h"
#include "constants/items.h"
#include "constants/map_groups.h"

static EWRAM_DATA const u16 *sDynamicShopItemListRef = NULL;

// Remove the UNUSED if you'll use the functions!
static bool32 ShopCriteriaByBadgeCount(u32 count);
static UNUSED bool32 ShopCriteriaByFlag(u32 flagId);
static UNUSED bool32 ShopCriteriaByVar(u32 varId, u32 varValue);

void TryBuildDynamicShopItemList(const u16 **ogItemList, u16 *resultingTotal)
{
    sDynamicShopItemListRef = *ogItemList;

    u16 *list = AllocZeroed((*resultingTotal + 1) * sizeof(u16));
    u32 overallIdx = 0, idx = 0;

    while (idx < *resultingTotal)
    {
        enum Item item = sDynamicShopItemListRef[idx];

        if (IsItemShopCriteriaFulfilled(item))
        {
            list[overallIdx] = item;
            overallIdx++;
        }

        idx++;
    }

    list[overallIdx] = ITEM_NONE;

    *ogItemList = list;
    *resultingTotal = overallIdx;
}

void TryFreeDynamicShopItemList(const u16 **ogItemList)
{
    Free((u16 *)*ogItemList);
    *ogItemList = sDynamicShopItemListRef;
}

// Add new Criterias below!

static bool32 ShopCriteriaByBadgeCount(u32 count)
{
    u32 badgeCount = 0;

    for (u32 badgeFlag = FLAG_BADGE01_GET; badgeFlag < FLAG_BADGE01_GET + NUM_BADGES; badgeFlag++)
    {
        if (FlagGet(badgeFlag))
            badgeCount++;
    }

    if (badgeCount >= count)
        return TRUE;

    return FALSE;
}

// These two below are somewhat identical to ShopCriteriaByBadgeCount
// but uses only one specific event var/flag check. Useful if you need
// a specific badge flag instead of just the badge total.

static UNUSED bool32 ShopCriteriaByFlag(u32 flagId)
{
    if (FlagGet(flagId))
        return TRUE;

    return FALSE;
}

static UNUSED bool32 ShopCriteriaByVar(u32 varId, u32 varValue)
{
    if (VarGet(varId) >= varValue)
        return TRUE;

    return FALSE;
}

// Breezy Emerald: Poke Mart items unlocked by the number of badges owned.
// Items not listed here (and items without ShopCriteria_BadgeCount) are always sold.
// The common stock of the city Poke Marts is the breezy_mart_balls and
// breezy_mart_items macros (asm/macros/event.inc).
static const struct
{
    u16 itemId;
    u8 badges;
} sMartBadgeRequirements[] =
{
    { ITEM_GREAT_BALL,   1 },
    { ITEM_SUPER_POTION, 1 },
    { ITEM_REPEL,        1 },
    { ITEM_ESCAPE_ROPE,  1 },
    { ITEM_LURE,         1 },
    { ITEM_REVIVE,       3 },
    { ITEM_SUPER_REPEL,  3 },
    { ITEM_SUPER_LURE,   3 },
    { ITEM_ETHER,        3 },
    { ITEM_HYPER_POTION, 4 },
    { ITEM_ULTRA_BALL,   5 },
    { ITEM_FULL_HEAL,    5 },
    { ITEM_MAX_REPEL,    5 },
    { ITEM_MAX_LURE,     5 },
    { ITEM_ELIXIR,       6 },
    { ITEM_MAX_POTION,   7 },
    { ITEM_FULL_RESTORE, 8 },
};

bool32 ShopCriteria_BadgeCount(enum Item itemId)
{
    // Lavaridge Town's special: Revive is sold there whatever the badge count
    if (itemId == ITEM_REVIVE
     && gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_LAVARIDGE_TOWN_MART)
     && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_LAVARIDGE_TOWN_MART))
        return TRUE;

    for (u32 i = 0; i < ARRAY_COUNT(sMartBadgeRequirements); i++)
    {
        if (sMartBadgeRequirements[i].itemId == itemId)
            return ShopCriteriaByBadgeCount(sMartBadgeRequirements[i].badges);
    }
    return TRUE;
}
