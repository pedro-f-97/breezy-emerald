#ifndef GUARD_ITEM_CONSTANTS_H
#define GUARD_ITEM_CONSTANTS_H

enum Pocket
{
    POCKET_ITEMS,
    POCKET_MEDICINE, // Breezy Emerald: new pocket
    POCKET_POKE_BALLS,
    POCKET_TM_HM,
    POCKET_BERRIES,
    POCKET_KEY_ITEMS,
    POCKETS_COUNT,
    POCKET_DUMMY = POCKETS_COUNT,
};

#define REPEL_LURE_MASK         (1 << 15)
#define IS_LAST_USED_LURE(var)  (var & REPEL_LURE_MASK)
// Breezy Emerald: bits 13-14 hold the type of Lure (0 Lure, 1 Super Lure, 2 Max Lure)
#define LURE_TIER_SHIFT         13
#define LURE_TIER(var)          (((var) >> LURE_TIER_SHIFT) & 3)
#define LURE_VAR_VALUE(item)    (GetItemHoldEffectParam(item) | (((item) - ITEM_LURE) << LURE_TIER_SHIFT) | REPEL_LURE_MASK)
#define REPEL_LURE_STEPS(var)   (var & ((1 << LURE_TIER_SHIFT) - 1))
#define LURE_STEP_COUNT         (IS_LAST_USED_LURE(VarGet(VAR_REPEL_STEP_COUNT)) ? REPEL_LURE_STEPS(VarGet(VAR_REPEL_STEP_COUNT)) : 0)
#define REPEL_STEP_COUNT        (!IS_LAST_USED_LURE(VarGet(VAR_REPEL_STEP_COUNT)) ? REPEL_LURE_STEPS(VarGet(VAR_REPEL_STEP_COUNT)) : 0)

#define ITEM_SELL_FACTOR ((I_SELL_VALUE_FRACTION >= GEN_9) ? 4 : 2)

#endif // GUARD_ITEM_CONSTANTS_H
