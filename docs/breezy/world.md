# Breezy Emerald — World Documentation

Records world changes: map layouts, route connections, progression gates, events, and item placements. Only documents changes relative to base Emerald.

## World Decisions (approved)

- **Contests**: kept.
- **Secret Bases**: removed, except the move Secret Power, which stays.
  Not yet implemented. The removal covers the bases themselves (map
  entrances, scripts and related features); the exact list will be
  recorded when implemented. Removing the `secretBases` save data
  (`include/global.h`, 20 bases, roughly 3 KB) frees save space for other
  features but changes the save layout, so old saves would no longer be
  compatible.
- **PC, Fly and Teleport**: unchanged from vanilla.
- **No hidden items**: every hidden item becomes a visible item on the
  ground (see "Hidden Items Made Visible" below).
- **No Itemfinder**: the Dowsing Machine (shown as ITEMFINDER) is no
  longer given (see "Route 110" below).

## Ground Item Sprites (all Hoenn)

- **Modified** — items on the ground that are not Poké Balls now use the
  bag sprite from Professor Birch's bag on Route 101
  (`OBJ_EVENT_GFX_BIRCHS_BAG`) instead of the item ball
  (`OBJ_EVENT_GFX_ITEM_BALL`). This covers 246 items in 91 Hoenn maps,
  both items that were always visible and former hidden items. Items in
  the Poké Balls pocket (27 on the ground: Poké, Great, Ultra, Net, Dive,
  Nest, Luxury, Master Ball...) keep the ball sprite. TM Shadow Ball is a
  TM, so it uses the bag.
- **Unchanged** — objects that only look like item balls keep the ball
  sprite: Voltorb/Electrode traps (New Mauville, Aqua Hideout B1F), Battle
  Pyramid items, the starter and Beldum Poké Balls, and the rival's Poké
  Ball. Because most ground items are now bags, a ball in New Mauville
  or the Aqua Hideout is more likely to be a Voltorb or Electrode.
- No code or new graphics were needed: only `graphics_id` in each
  `data/maps/*/map.json` changed. The Route 101 scene with Birch's bag is
  unaffected.

## Hidden Items Made Visible (all Hoenn)

- **Modified** — 111 hidden items in 39 Hoenn maps were converted from
  `hidden_item` background events into visible item objects
  (`OBJ_EVENT_GFX_ITEM_BALL` with `Common_EventScript_FindItem`) in each
  `data/maps/*/map.json`. Position, elevation, item and flag were kept,
  so items already picked up in an existing save stay picked up, and
  scripts that check those flags keep working (Abandoned Ship room keys,
  `FoundAbandonedShipRoom*Key()`; Route 116 Black Glasses,
  `FoundBlackGlasses()` in `src/field_specials.c`).
- **Exception** — the Nugget in the Trick House end room
  (`Route110_TrickHouseEnd`, `FLAG_HIDDEN_ITEM_TRICK_HOUSE_NUGGET`) stays
  hidden: its flag is set and reset by special scripts
  (`SetTrickHouseNuggetFlag`/`ResetTrickHouseNuggetFlag`) and it sits on
  the Trick Master's tile.
- **Notes** — items on impassable tiles (e.g. rocks) are now drawn on that
  tile and are still picked up by facing them. Some items now stand on
  narrow paths and block them until picked up; picking an item up always
  removes it. The list of these spots was generated during conversion:
  Abandoned Ship hidden rooms (Key to Room 1), Jagged Pass, Mt. Pyre
  Summit, Navel Rock top, Petalburg City, Petalburg Woods, Routes 105,
  116, 117, 120, 121 and 123, Safari Zone Northeast, Victory Road 1F and
  B2F.

## Route 110

- **Modified** — rival battle (`data/maps/Route110/scripts.inc`): after
  being defeated, May/Brendan no longer give the Dowsing Machine
  (ITEMFINDER), since there are no hidden items left to find. Their
  "take this" and ITEMFINDER explanation lines were merged into a single
  farewell message (`Route110_Text_MayFarewell`,
  `Route110_Text_BrendanFarewell`); the rest of the scene is unchanged.
- This was the only source of `ITEM_DOWSING_MACHINE` in Hoenn, so the
  item is now unobtainable. The item itself stays in the code.
- Related text: Professor Birch's Pokédex rating for 30–39 species no
  longer says one of his aides has an ITEMFINDER
  (`data/text/pokedex_rating.inc`, `PokedexRating_Text_LessThan40`).
- **Unchanged** — the TV show "Hoenn Treasure Investigators"
  (`data/text/tv.inc`) and the Mauville Old Man's trainer stories
  (`data/scripts/mauville_man.inc`) still mention ITEMFINDERS. Whether
  those can still trigger without the Dowsing Machine is unverified.

## Fallarbor Town

### Move Reminder's House (`FallarborTown_MoveRelearnersHouse`)

- **Modified** — Move Reminder NPC
  (`data/maps/FallarborTown_MoveRelearnersHouse/scripts.inc`):
  - Charges ¥500 per move instead of a Heart Scale. The money box is
    shown while the price is asked. If the player has less than ¥500,
    the NPC refuses. The money is removed only after a move is taught.
  - Introduces himself as "MOVE REMINDER" instead of "MOVE TUTOR".
  - New dialogue with a greedy personality ("I don't work for free, kid. Come back with some cash.").
  - Still teaches level-up moves only, to Pokémon in the party or PC.

## Move Tutors (all Hoenn)

- **Modified** — every Move Tutor charges ¥250 per move and can teach
  any number of times (previously free and once only). Their flavour
  dialogue is unchanged; a shared price question, a "not enough money"
  line and a payment message were added (`data/text/move_tutors.inc`).

| Move | Location | Script |
|---|---|---|
| Swagger | Slateport City — Pokémon Fan Club | `SlateportCity_PokemonFanClub_EventScript_SwaggerTutor` |
| Rollout | Mauville City | `MauvilleCity_EventScript_RolloutTutor` |
| Fury Cutter | Verdanturf Town — Pokémon Center 1F | `VerdanturfTown_PokemonCenter_1F_EventScript_FuryCutterTutor` |
| Mimic | Lavaridge Town — House | `LavaridgeTown_House_EventScript_MimicTutor` |
| Metronome | Fallarbor Town — Poké Mart | `FallarborTown_Mart_EventScript_MetronomeTutor` |
| Sleep Talk | Fortree City — House 2 | `FortreeCity_House2_EventScript_SleepTalkTutor` |
| Substitute | Lilycove City — Department Store Rooftop | `LilycoveCity_DepartmentStoreRooftop_EventScript_SubstituteTutor` |
| DynamicPunch | Mossdeep City | `MossdeepCity_EventScript_DynamicPunchTutor` |
| Double-Edge | Sootopolis City — Pokémon Center 1F | `SootopolisCity_PokemonCenter_1F_EventScript_DoubleEdgeTutor` |
| Explosion | Pacifidlog Town — Pokémon Center 1F | `PacifidlogTown_PokemonCenter_1F_EventScript_ExplosionTutor` |
