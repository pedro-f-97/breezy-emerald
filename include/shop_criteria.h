#ifndef GUARD_SHOP_CRITERIA_H
#define GUARD_SHOP_CRITERIA_H

void TryBuildDynamicShopItemList(const u16 **ogItemList, u16 *resultingTotal);
void TryFreeDynamicShopItemList(const u16 **ogItemList);

// Add new Criterias below!

bool32 ShopCriteria_BadgeCount(enum Item itemId); // Breezy Emerald: Poke Mart items by badge count

#endif // GUARD_SHOP_CRITERIA_H
