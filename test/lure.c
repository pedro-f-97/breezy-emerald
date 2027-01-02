#include "global.h"
#include "event_data.h"
#include "item.h"
#include "pokemon.h"
#include "wild_encounter.h"
#include "constants/item.h"
#include "constants/items.h"
#include "test/test.h"

#define LURE_TEST_MONS 400

TEST("Lures swap the rarest and most common slots and guarantee perfect IVs by type")
{
    static const struct WildPokemon sMons[] =
    {
        { 10, 10, SPECIES_WOBBUFFET }, // 60%
        { 10, 10, SPECIES_WYNAUT },
        { 10, 10, SPECIES_WYNAUT },
        { 10, 10, SPECIES_WYNAUT },
        { 10, 10, SPECIES_CATERPIE },  // 1%
    };
    static const struct WildPokemonInfo sInfo = { 20, sMons };
    enum Item lure;
    u32 i, j, minRare, maxRare, perfectIVs, rare = 0, minPerfect = NUM_STATS;

    // 1% becomes 15.75%, 21.65% and 30.5%
    PARAMETRIZE { lure = ITEM_NONE;       minRare = 0;  maxRare = 3;  perfectIVs = 0; }
    PARAMETRIZE { lure = ITEM_LURE;       minRare = 10; maxRare = 21; perfectIVs = 0; }
    PARAMETRIZE { lure = ITEM_SUPER_LURE; minRare = 15; maxRare = 28; perfectIVs = 1; }
    PARAMETRIZE { lure = ITEM_MAX_LURE;   minRare = 24; maxRare = 37; perfectIVs = 2; }

    VarSet(VAR_REPEL_STEP_COUNT, lure == ITEM_NONE ? 0 : LURE_VAR_VALUE(lure));
    EXPECT_EQ(LURE_STEP_COUNT, lure == ITEM_NONE ? 0 : GetItemHoldEffectParam(lure));
    EXPECT_EQ(REPEL_STEP_COUNT, 0);

    for (i = 0; i < LURE_TEST_MONS; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
        u32 perfect = 0;

        TryGenerateWildMon(&sInfo, WILD_AREA_WATER, 0);
        if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_CATERPIE)
            rare++;
        for (j = 0; j < NUM_STATS; j++)
            perfect += (GetMonData(mon, MON_DATA_HP_IV + j) == MAX_PER_STAT_IVS);
        minPerfect = min(minPerfect, perfect);
    }

    EXPECT_GE(rare * 100, minRare * LURE_TEST_MONS);
    EXPECT_LE(rare * 100, maxRare * LURE_TEST_MONS);
    EXPECT_EQ(minPerfect, perfectIVs);

    VarSet(VAR_REPEL_STEP_COUNT, 0);
}

TEST("Lures keep their type while the steps run out")
{
    u32 i, steps = GetItemHoldEffectParam(ITEM_MAX_LURE);

    VarSet(VAR_REPEL_STEP_COUNT, LURE_VAR_VALUE(ITEM_MAX_LURE));
    for (i = 1; i < steps; i++)
    {
        EXPECT_EQ(UpdateRepelCounter(), FALSE);
        EXPECT_EQ(LURE_STEP_COUNT, steps - i);
        EXPECT_EQ(LURE_TIER(VarGet(VAR_REPEL_STEP_COUNT)), 2);
    }
    VarSet(VAR_REPEL_STEP_COUNT, 0);
}
