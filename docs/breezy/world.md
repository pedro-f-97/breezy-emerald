# Breezy Emerald — World Documentation

Records world changes: map layouts, route connections, progression gates, events, and item placements. Only documents changes relative to base Emerald.

## World Decisions (approved)

- **Contests**: kept.
- **Secret Bases**: removed, except the move Secret Power, which stays.
  Decorations are kept for the player's bedroom in Littleroot (approved:
  option A). In progress, see "Secret Bases (all Hoenn)" below.
- **PC, Fly and Teleport**: unchanged from vanilla.
- **No hidden items**: every hidden item becomes a visible item on the
  ground (see "Hidden Items Made Visible" below).
- **No Itemfinder**: the Dowsing Machine (shown as ITEMFINDER) is no
  longer given (see "Route 110" below).
- **No Mail**: Mail and the Mail system were removed from the game (see
  "Removed items" in `gameplay.md`). Every Mail source in the world was
  replaced first (see "Mail Sources Replaced" below). The player's PC no
  longer has a MAILBOX option.

## Mail Sources Replaced (all maps)

Implemented – Untested. Every place that gave or sold Mail now gives
another item or nothing. The Mail items and the Mail system were removed
afterwards (see "Removed items" in `gameplay.md`).

- **Ground items** — same position and flag value; the flag was renamed
  after the new item (`include/constants/flags.h`, with the matching
  placeholder in `include/constants/flags_frlg.h`):

  | Map | Was | Now | Flag |
  |---|---|---|---|
  | Trick House Puzzle 1 (`Route110_TrickHousePuzzle1`) | Orange Mail | Super Potion | `FLAG_ITEM_TRICK_HOUSE_PUZZLE_1_SUPER_POTION` (0x424) |
  | Trick House Puzzle 2 (`Route110_TrickHousePuzzle2`) | Wave Mail | Great Ball | `FLAG_ITEM_TRICK_HOUSE_PUZZLE_2_GREAT_BALL` (0x426) |
  | Trick House Puzzle 2 (`Route110_TrickHousePuzzle2`) | Harbor Mail | Super Repel | `FLAG_ITEM_TRICK_HOUSE_PUZZLE_2_SUPER_REPEL` (0x425) |
  | Trick House Puzzle 3 (`Route110_TrickHousePuzzle3`) | Wood Mail | Hyper Potion | `FLAG_ITEM_TRICK_HOUSE_PUZZLE_3_HYPER_POTION` (0x428) |
  | Trick House Puzzle 3 (`Route110_TrickHousePuzzle3`) | Shadow Mail | Revive | `FLAG_ITEM_TRICK_HOUSE_PUZZLE_3_REVIVE` (0x427) |
  | Trick House Puzzle 4 (`Route110_TrickHousePuzzle4`) | Mech Mail | Ultra Ball | `FLAG_ITEM_TRICK_HOUSE_PUZZLE_4_ULTRA_BALL` (0x429) |
  | Trick House Puzzle 6 (`Route110_TrickHousePuzzle6`) | Glitter Mail | Full Heal | `FLAG_ITEM_TRICK_HOUSE_PUZZLE_6_FULL_HEAL` (0x42B) |
  | Trick House Puzzle 7 (`Route110_TrickHousePuzzle7`) | Tropic Mail | Max Repel | `FLAG_ITEM_TRICK_HOUSE_PUZZLE_7_MAX_REPEL` (0x42C) |
  | Trick House Puzzle 8 (`Route110_TrickHousePuzzle8`) | Bead Mail | Max Revive | `FLAG_ITEM_TRICK_HOUSE_PUZZLE_8_MAX_REVIVE` (0x42D) |
  | Abandoned Ship Rooms 1F (`AbandonedShip_Rooms_1F`) | Harbor Mail | Super Potion | `FLAG_ITEM_ABANDONED_SHIP_ROOMS_1F_SUPER_POTION` (0x447) |

- **Poké Marts** — Mail removed from the stock (nothing added in its
  place): Petalburg City (Orange Mail, both the normal and the expanded
  list), Slateport City (Harbor Mail), Fortree City (Wood Mail),
  Sootopolis City (Shadow Mail), Lilycove Department Store 2F (Wave Mail
  and Mech Mail). Also the FRLG maps assembled in the build: Celadon
  Department Store 4F (Retro Mail) and Six Island Mart (Dream Mail).
- **Lilycove Pokémon Center, Quiz Lady** (`src/data/lilycove_lady.h`) —
  prizes of her three preset quizzes: question 1 (answer POKéDEX) Glitter
  Mail → PP Up; question 2 (answer DARK) Bead Mail → Nugget; question 3
  (answer LEVEL) Tropic Mail → Ultra Ball. The other preset prizes are
  unchanged.
- **In-game trades** (`src/data/trade.h`) — held item of the received
  Pokémon, and no Mail message (the trade Mail data was later removed
  with the Mail system):
  - Plusle "PLUSES" (Fortree City, `FortreeCity_House1`): Wood Mail →
    Magnet.
  - Horsea "SEASOR" (Pacifidlog Town, `PacifidlogTown_House3`): Wave
    Mail → Dragon Scale (Seadra evolves into Kingdra by using it from the
    Bag; see `pokemon.md`).
  - Meowth "MEOWOW" (Battle Frontier, `BattleFrontier_Lounge6`): Retro
    Mail → Amulet Coin.
  - Jynx "ZYNX" (FRLG, `CeruleanCity_House3_Frlg`): Fab Mail → no item.
- **Mauville City, House 2** (`MauvilleCity_House2`) — the woman no longer
  asks for Harbor Mail in exchange for the **Coin Case**: she gives it
  the first time the player talks to her (she got it as a present and
  never goes to the Game Corner). If the bag is full, the usual full-bag
  message is shown and she gives it on a later talk.
  `FLAG_RECEIVED_COIN_CASE` is still used; her texts about Harbor Mail
  and the declined trade were removed.
- **Trick House Puzzle 5 quiz** (`Route110_TrickHousePuzzle5`) —
  Mechadoll 3's first question was "Three HARBOR MAILS or one BURN
  HEAL?" (answer BURN HEAL). It is now "Two BURN HEALS or one SUPER
  POTION?" with the choices BURN HEAL / SUPER POTION / Same price
  (`MULTI_MECHADOLL3_Q1` in `src/data/script_menu.h`); the correct answer
  is SUPER POTION (2 × ¥200 against ¥700; Super Potion costs more with
  every `I_PRICE` setting).
- **Unchanged** — NPC dialogue that only mentions Mail as part of the
  world (for example Mossdeep City House 2 and the e-mail signs).

## X Items Removed (all Hoenn)

Implemented – Untested. The battle items X Attack, X Defense, X Speed,
X Sp. Atk, X Sp. Def, X Accuracy, Dire Hit and Guard Spec. are only usable
in wild battles (the Bag is disabled in trainer battles, see
`gameplay.md`), so they no longer have any source in the world. The items
themselves stay in the game (data unchanged).

- **Ground items** — same position and flag value; the flag was renamed
  after the new item (`include/constants/flags.h`, with the matching
  placeholder in `include/constants/flags_frlg.h`):

  | Map | Position | Was | Now | Flag |
  |---|---|---|---|---|
  | Route 103 (`Route103`) | (50, 5) | Guard Spec. | Super Potion | `FLAG_ITEM_ROUTE_103_SUPER_POTION` (0x45A) |
  | Petalburg Woods (`PetalburgWoods`) | (37, 22) | X Attack | Honey | `FLAG_ITEM_PETALBURG_WOODS_HONEY` (0x41F) |
  | Rustboro Pond (`RustboroPond`) | (37, 22) | X Accuracy | Ether | `FLAG_ITEM_ROUTE_104_ETHER` (0x45B) |
  | Rustboro City (`RustboroCity`) | (36, 51) | X Defense | Super Potion | `FLAG_ITEM_RUSTBORO_CITY_SUPER_POTION` (0x411) |
  | Route 116 (`Route116`) | (55, 12) | X Sp. Atk | Great Ball | `FLAG_ITEM_ROUTE_116_GREAT_BALL` (0x3E9) |
  | Mauville City (`MauvilleCity`) | (28, 19) | X Speed | Revive | `FLAG_ITEM_MAUVILLE_CITY_REVIVE` (0x45C) |
  | Route 110 (`Route110`) | (30, 69) | Dire Hit | Elixir | `FLAG_ITEM_ROUTE_110_ELIXIR_2` (0x3EF; Route 110 already had an Elixir, `FLAG_ITEM_ROUTE_110_ELIXIR`) |

- **Poké Marts** — X items removed from the stock (nothing added in their
  place in this step): Petalburg City and Rustboro City (normal and
  expanded lists), Mauville City, Verdanturf Town, Fallarbor Town,
  Lavaridge Town, Mossdeep City and Sootopolis City.
- **Lilycove Department Store 3F** — the right clerk sold only X items;
  that counter is now empty: the clerk says "I'm sorry, this counter is
  being restocked. Please come back another time!" (new
  `LilycoveCity_DepartmentStore_3F_Text_CounterRestocking`). Its future
  use is not yet defined (see `roadmap.md`). The left clerk (vitamins) is
  unchanged.
- **Trainer Hill** (`TrainerHill_Entrance`) — X items removed from both
  lists; the shop keeps Super Potion, Antidote, Paralyze Heal and
  Awakening (before the game is cleared) or Hyper Potion, Max Potion,
  Full Restore, Full Heal and Revive (after).
- **Battle Pyramid** — random floor items (`sPickupItemsLvl50` and
  `sPickupItemsLvlOpen` in `src/battle_pyramid.c`): the X items in the
  second column were replaced: Dire Hit → Full Heal, X Attack → Super
  Potion, X Defense → Burn Heal, X Speed → Paralyze Heal, X Accuracy →
  Awakening, X Sp. Atk → Ice Heal, Guard Spec. → Antidote.
- **NPC lines** that recommended X items were rewritten:
  - Lavaridge Town Mart, Expert (`LavaridgeTown_Mart_Text_XSpeedFirstStrike`):
    "In battles against other TRAINERS, you can't use items from your
    BAG. You have to trust your POKéMON and your strategy!"
  - Mauville City Mart, Expert
    (`MauvilleCity_Mart_Text_ItemsToTemporarilyElevateStats`): "In
    TRAINER battles, there's no time to rummage through your BAG. Let
    your POKéMON hold an item instead. It works all on its own!"
  - Verdanturf Town Mart, Boy (`VerdanturfTown_Mart_Text_XSpecialIsCrucial`):
    "A POKéMON holding the right BERRY can heal itself in battle. Even
    when you can't use your BAG, you can count on that!"
- **Unchanged** — Pickup (`sPickupTable`) never had X items; the Favor
  Lady in Lilycove still accepts X items as gifts (not a source); FRLG
  maps assembled in the build are unchanged.

## Poké Mart Stock by Badge Count (all Hoenn)

Implemented – Untested. The city Poké Marts share one common stock whose
items appear as the player earns badges (any badges, counted with
`NUM_BADGES` badge flags), plus the city's own special items, always on
sale. How it works: see "Poké Mart items by badge count" in
`gameplay.md`. Prices are unchanged.

- **Common stock** (`breezy_mart_balls` and `breezy_mart_items` in
  `asm/macros/event.inc`; badges in `sMartBadgeRequirements`,
  `src/shop_criteria.c`):

  | Badges | Items added |
  |---|---|
  | 0 | Poké Ball, Potion, Antidote, Paralyze Heal, Awakening, Burn Heal, Ice Heal |
  | 1 | Great Ball, Super Potion, Repel, Escape Rope, Lure |
  | 3 | Revive, Super Repel, Super Lure, Ether |
  | 4 | Hyper Potion |
  | 5 | Ultra Ball, Full Heal, Max Repel, Max Lure |
  | 6 | Elixir |
  | 7 | Max Potion |
  | 8 | Full Restore |

- **Special items** per Mart (always on sale there):

  | Poké Mart | Special items |
  |---|---|
  | Oldale Town (`OldaleTown_Mart`) | none; before the adventure starts (`FLAG_ADVENTURE_STARTED`) the common stock is sold without Poké Balls, as before |
  | Petalburg City (`PetalburgCity_Mart`) | Poké Doll, Honey |
  | Rustboro City (`RustboroCity_Mart`) | Timer Ball, Repeat Ball, Honey |
  | Slateport City (`SlateportCity_Mart`) | Net Ball |
  | Mauville City (`MauvilleCity_Mart`) | Luxury Ball, Poké Doll |
  | Verdanturf Town (`VerdanturfTown_Mart`) | Nest Ball, Fluffy Tail |
  | Fallarbor Town (`FallarborTown_Mart`) | none |
  | Lavaridge Town (`LavaridgeTown_Mart`) | Revive with any number of badges |
  | Fortree City (`FortreeCity_Mart`) | Nest Ball, Honey |
  | Mossdeep City (`MossdeepCity_Mart`) | Dive Ball |
  | Sootopolis City (`SootopolisCity_Mart`) | Dive Ball, Max Ether |
  | Pokémon League (`EverGrandeCity_PokemonLeague_1F`) | Max Ether, Max Elixir |

- **Removed** — the story conditions of the Petalburg City Mart
  (`FLAG_PETALBURG_MART_EXPANDED_ITEMS`, still set by the Gym script but
  no longer read) and the Rustboro City Mart (`FLAG_MET_DEVON_EMPLOYEE`
  for Timer and Repeat Balls); the old fixed lists of every Mart above.
- **Other shops** — the badge requirements belong to the items, so they
  also apply where the same items are sold in other normal shops:
  Lilycove Department Store 2F, Battle Frontier Mart and Trainer Hill
  (for example, Max Potion needs 7 badges there too). Their lists are
  unchanged. Decoration shops are not affected.
- **Honey** is sold where there are forests nearby: Petalburg and
  Rustboro (Petalburg Woods) and Fortree (the jungle of Routes 119 and
  120). Honey trees are still planned (see `roadmap.md`).

## Night Lights (Implemented – Validated)

- **Added** — light object events (`OBJ_EVENT_GFX_LIGHT_SPRITE`), visible
  only at night (see "Night lighting effects" in `gameplay.md`). Taken
  from the upstream pokeemerald-expansion Hoenn adjustments and checked
  against the project's maps (coordinates are map tiles):

| Map | Lights | Type and position |
|---|---|---|
| Dewford Town | 1 | Pokémon Center sign: (4,10) |
| Ever Grande City | 1 | Pokémon Center sign: (29,48) |
| Lilycove City | 1 | Pokémon Center sign: (26,14) |
| Mauville City | 2 | Pokémon Center sign: (24,5); Poké Mart sign: (25,14) |
| Mossdeep City | 2 | Pokémon Center sign: (30,16); Poké Mart sign: (39,18) |
| Pacifidlog Town | 1 | Pokémon Center sign: (10,15) |
| Petalburg City | 2 | Pokémon Center sign: (22,16); Poké Mart sign: (27,16) |
| Route 102 | 1 | Poké Mart sign: (-3,6) |
| Rustboro City | 15 | lamp: (19,37), (22,37), (19,30), (22,30), (19,23), (22,23), (22,44), (19,44), (29,48), (14,19), (14,16), (19,15), (22,15), (14,54), (17,54) |
| Slateport City | 2 | Pokémon Center sign: (21,19); Poké Mart sign: (15,26) |
| Verdanturf Town | 2 | Pokémon Center sign: (18,3); Poké Mart sign: (14,3) |

- Changes from the upstream positions, because of project map edits:
  Petalburg City Poké Mart sign moved from (27,12) to (27,16) with the
  Mart (and its copy on Route 102 from (-3,2) to (-3,6)); Rustboro City lamp at (15,17) moved to (14,16) where that lamp
  now is; the Rustboro City lamps at (8,17) and (9,19) were left out
  because those lamps are no longer on the map.
- The Route 102 light at (-3,6) is the Petalburg City Poké Mart sign seen
  from Route 102 (outside the map's own area: Petalburg City is joined
  to the west with offset 10). Upstream it was at (-3,2), the old Mart
  position; moved with the Mart.
- Lit windows need no objects: they come from the tileset palettes.
- Lavaridge Town: the metatiles under the two hot spring old women are
  now normal hot spring water and the first old woman faces down and
  left (upstream adjustment for object shadows).

## Secret Bases (all Hoenn)

- **Modified** — Secret Bases can no longer be created:
  - Secret Power is no longer a field move: new config
    `OW_SECRET_POWER_FIELD_MOVE = FALSE` in `include/config/overworld.h`
    makes it `CANT_UNLOCK` with `hideIfLocked` in `src/field_move.c`, so
    it is not listed in the party menu. The battle move is unchanged.
  - All 75 Secret Base entrances (`secret_base` bg_events) were removed
    from the Hoenn maps: Route 110 (2), 111 (8), 113 (1), 114 (7), 115
    (11), 116 (4), 118 (5), 119 (13), 120 (8), 121 (4), 123 (3), 125 (4)
    and 127 (5). Without them, interacting with an indent, tree or shrub
    does nothing. The tiles themselves are unchanged and still look like
    possible entrances (approved: they will be replaced manually in
    Porymap; see "Former Secret Base entrances" below).
- **Modified** — NPC dialogue that talked about Secret Bases:
  - Route 111, Secret Power man (`data/scripts/secret_power_tm.inc`):
    still gives TM Secret Power (and still makes the Slateport TM
    salesman appear), but now explains that the move's added effect
    depends on where you battle (sleep in tall grass, flinch in caves).
  - Route 119: the boy in the tall grass now talks about Secret Power
    causing sleep in tall grass; the TRAINER TIPS sign about decorations
    now says that DOLLS and CUSHIONS can be placed in the player's room
    with the PC there.
  - Mossdeep City, house with the ninja boy (`MossdeepCity_House4`): the
    woman says her brother likes to hide like a ninja (after the Hall of
    Fame: he wants to battle the player someday); the ninja boy says
    nobody can find him. The boy no longer checks the player's Secret
    Base (`CheckPlayerHasSecretBase` / `GetSecretBaseNearbyMapName` are
    no longer called).
  - Fortree City decoration shop: the girl buying a desk now talks about
    decorating her room instead of her Secret Base.
- **Unchanged** — TV shows about Secret Bases (`data/text/tv.inc`) and
  the Mauville Old Man's stories that mention them are only generated by
  Secret Base activity, so they should no longer appear (unverified).
  The 24 Secret Base interior maps (`SecretBase_*`) and
  `src/secret_base.c` stay in the project but can no longer be reached.
- **Modified** — the General tileset metatiles of the opened tree
  (vine, `0x036`/`0x037`) and the opened red and yellow caves
  (`0x1A1`/`0x1A9`) are now Rock Climb walls (see `gameplay.md`). In
  `sSecretBaseEntranceMetatiles` (`src/secret_base.c`), the tree, red
  cave and yellow cave entrances now "open" into their own closed
  metatile, so the unreachable Secret Base code can never turn an
  entrance into a climbable wall or a wall into an entrance. The closed
  entrance tiles in the maps are unchanged.
- **Modified** — save data: `SECRET_BASES_COUNT` in
  `include/constants/global.h` changed from 20 to 1. Only slot 0 (the
  player's own base) is kept, because other code still reads it directly
  (`src/decoration.c`, `src/tv.c`, `src/secret_base.c`). Each base takes
  160 bytes, so 3040 bytes of `SaveBlock1` are freed. The record mixing
  records (`src/record_mixing.c`) shrink by the same amount, so record
  mixing is only compatible with other cartridges of this build.
  Verified: every loop over the bases either starts at slot 1 (so it does
  nothing) or covers only slot 0, and the code that uses other slots only
  runs inside a Secret Base. This changes the save layout: saves from
  earlier builds are not compatible.

### Decorations without a use (approved: option 3, decided case by case)

Only DOLLS and CUSHIONS can be placed in the player's room
(`src/decoration.c`); all other categories (desks, chairs, plants,
ornaments, mats, posters) could only be placed in Secret Bases and now
have no use. These sources still give or sell them and will be replaced
one by one (decision pending for each):

| Source | Decorations without a use | Usable (DOLL/CUSHION) | Decision |
|---|---|---|---|
| Fortree City decoration shop (`FortreeCity_DecorationShop`) | 8 desks, 8 chairs | none | Implemented – Untested: no longer sells anything, generic dialogue (see "Fortree City" below) |
| Route 113 Glass Workshop (`Route113_GlassWorkshop`) | Pretty Chair, Pretty Desk | none | Implemented – Untested: both removed without replacement (see "Route 113" below) |
| Route 104 Pretty Petal Flower Shop | 6 plants | none | Implemented – Untested: sells 14 Berries instead (see "Route 104" below) |
| Slateport City market decoration clerk (`SlateportCity_EventScript_DecorClerk`) | 6 ornaments (bricks, balloons), 8 mats | none (the separate doll clerk sells 3 dolls) | Implemented – Untested: no longer sells anything, generic dialogue (see "Slateport City" below) |
| Slateport City girl (`SlateportCity_Text_BuyBricksSoDecorWontGetDirty`) | Talks about buying bricks for decorations | — | Implemented – Untested: always uses her default line (see "Slateport City" below) |
| Lilycove Department Store 5F | 9 posters, 10 mats | 12 dolls, 9 cushions | Implemented – Untested: poster and mat counters no longer sell anything; dolls and cushions kept (see "Lilycove City" below) |
| Lilycove Department Store Rooftop | 12 ornaments | 2 dolls | Implemented – Untested: clear-out sale no longer sells anything, generic dialogue (see "Lilycove City" below) |
| Trick House final reward (`Route110_TrickHouseEnd`, `Route110_TrickHouseEntrance`) | Red Tent or Blue Tent (player chooses one) | none | Implemented – Untested: replaced by TM92 Trick Room (see "Route 110" below) |
| Lilycove Museum 2F reward (`LilycoveCity_LilycoveMuseum_2F`) | Glass Ornament | none | Implemented – Untested: replaced by a Prism Scale (see "Lilycove City" below) |
| Battle Frontier, Scott's House (`BattleFrontier_ScottsHouse`) | Silver Shield, Gold Shield | none | Implemented – Untested: replaced by a Pearl String and a Big Nugget (see "Battle Frontier" below) |
| Battle Frontier Exchange Service Corner | 1 poster (Kiss Poster, 16 BP) | 13 dolls, 1 cushion | Deferred (approved): no change for now; to be revisited with the Battle Frontier and BP rewards. Removing the poster needs four places kept in sync (`src/field_specials.c`, `src/data/battle_frontier/battle_frontier_exchange_corner.h`, the map script's `switch` and the poster script) |
| Mauville Game Corner, Lanette's House, Sootopolis House 6 | none | 24 dolls in total | No change needed |

Counts are the decoration constants referenced in each map's scripts.
Other code that handles decorations (Lilycove trader `src/trader.c`, TV)
was not reviewed.

### Former Secret Base entrances (to replace in Porymap)

Tile of each removed entrance (cave indent, tree or shrub), to be
replaced with the surrounding normal wall, tree or shrub metatile:

| Map | Coordinates (x, y) |
|---|---|
| Route 110 | (16, 25), (17, 25) |
| Route 111 | (24, 36), (34, 50), (33, 34), (35, 1), (35, 31), (27, 27), (14, 19), (13, 19) |
| Route 113 | (49, 8) |
| Route 114 | (9, 47), (30, 51), (11, 62), (19, 70), (11, 27), (12, 27), (32, 57) |
| Route 115 | (32, 6), (21, 18), (8, 30), (32, 39), (26, 15), (23, 8), (32, 46), (7, 20), (8, 20), (25, 24), (20, 53) — replaced (see "Route 115") |
| Route 116 | (71, 4), (79, 11), (56, 6), (55, 15) — replaced in the Porymap redraw (see "Route 116") |
| Route 118 | (47, 14), (67, 6), (29, 5), (47, 5), (46, 5) |
| Route 119 | (5, 2), (4, 89), (5, 15), (7, 101), (34, 24), (31, 73), (16, 81), (16, 28), (26, 81), (19, 76), (18, 76), (4, 15), (6, 2) |
| Route 120 | (28, 62), (30, 62), (26, 10), (29, 85), (18, 12), (38, 54), (31, 23), (5, 76) |
| Route 121 | (40, 11), (18, 13), (43, 7), (42, 7) |
| Route 123 | (47, 3), (49, 3), (57, 5) |
| Route 125 | (53, 10), (55, 11), (7, 25), (24, 32) |
| Route 127 | (59, 67), (59, 72), (67, 63), (61, 21), (45, 24) |


## Ground Item Sprites (all Hoenn)

- **Reverted** — all items on the ground use the vanilla item ball
  sprite (`OBJ_EVENT_GFX_ITEM_BALL`) again. For a while, the 246 ground
  items that are not Poké Balls (in 92 Hoenn maps, including former
  hidden items) used Professor Birch's bag sprite
  (`OBJ_EVENT_GFX_BIRCHS_BAG`); it did not look right, so every
  `Common_EventScript_FindItem` object with that sprite was switched
  back. Only `graphics_id` in each `data/maps/*/map.json` changed. The
  Route 101 scene with Birch's bag (`Route101_EventScript_BirchsBag`)
  keeps the bag sprite.

## Hidden Items Made Visible (all Hoenn) (Implemented – Validated)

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

## Littleroot Town

### Wall clock (`data/scripts/players_house.inc`) (Implemented – Validated)

- **Modified** — the player no longer sets the wall clock in their room;
  the game uses the RTC (on an emulator, the emulator's clock) with no
  offset (see "Day/night cycle" in `gameplay.md`).
- Entering the room for the first time (intro state 4,
  `PlayersHouse_2F_EventScript_BlockStairsUntilClockIsSet`, called on
  transition into both players' 2F) now does what setting the clock
  did: sets `VAR_LITTLEROOT_INTRO_STATE` to 6, starts the time-based
  events (new script special `InitTimeBasedEvents` in
  `data/specials.inc`, which sets `FLAG_SYS_CLOCK_SET`, the berry
  update time and `VAR_DAYS`), and sets `FLAG_SET_WALL_CLOCK` and the
  flags hiding the movers' Vigoroth. Intro state 5 ("entered 2F to set
  clock") is no longer used.
- Removed as a result: the clock-setting screen and Mom's visit to the
  room after setting the clock ("how do you like your new room?").
  Going downstairs starts the TV news scene (since 2026-12-07 a report
  on the Team Magma and Team Aqua attacks, see below).
- Mom's line when entering the house ends at "Go check it out, dear!";
  the lines about Dad's new clock and setting it were removed
  (`PlayersHouse_1F_Text_MoversPokemonGoSetClock`).
- Unchanged: checking the wall clock afterwards shows the current time
  (`Special_ViewWallClock`); the debug menu's "Set wall clock…" option;
  the title screen clock reset (B+Select+Left), which needs
  `FLAG_SYS_RESET_RTC_ENABLE` and `VAR_RESET_RTC_ENABLE`, not set
  during normal play. `PlayersHouse_1F_Text_GoSetTheClock` and the
  clock-setting part of `PlayersHouse_2F_EventScript_WallClock` are
  kept but can no longer be reached in a new game.

### Opening without Dad, and Mom (Implemented – Untested)

Part of the story rework (see "Story and Characters Rework" in
`roadmap.md`): the player is no longer Norman's child; Mom moved to
Littleroot Town because she wanted to leave the big city; the father is
never mentioned. Mom is protective: she prepares a beginner trainer
pack, asks the player to come home and give news, and reacts to each
Gym Badge.

- **Truck** (`LittlerootTown_Text_OurNewHomeLetsGoInside`) — **Modified**:
  Mom adds that the town is peaceful after years in the big city.
- **TV news when going downstairs**
  (`PlayersHouse_1F_EventScript_PetalburgGymReportMale/Female`, scene
  unchanged) — **Modified**: instead of the Petalburg Gym report
  ("Maybe DAD will be on!"), the TV reports the recent Team Magma and
  Team Aqua attacks across Hoenn (`PlayersHouse_1F_Text_ItsTheNewsAgain`,
  `_NewsReportOnTeamAttacks`, `_SuchScaryNews`); Mom introduces Prof.
  Birch as the neighbour, not as Dad's friend
  (`_GoIntroduceYourselfNextDoor`).
- **Beginner trainer pack** (`LittlerootTown_EventScript_GiveRunningShoes`,
  the existing Running Shoes scene at the north exit of Littleroot
  Town, `VAR_LITTLEROOT_TOWN_STATE` = 3) — **Modified**: the scene now
  happens the first time the player leaves town after receiving the
  starter and the Pokédex (before, after the Route 103 rival battle and
  the return to the lab). Mom gives, in this order: the Running Shoes
  (`FLAG_SYS_B_DASH`, as before), the PokéNav (`FLAG_SYS_POKENAV_GET`;
  region map, Condition and Match Call), and the Exp. Share (held item).
  She registers herself in the PokéNav (`FLAG_ENABLE_MOM_MATCH_CALL`)
  and asks the player to come home and tell her how they are doing.
  Lines about "your father" were removed.
- **Match Call from the start** (Implemented – Untested) — **Modified**:
  the PokéNav from Mom already has Match Call (`FLAG_HAS_MATCH_CALL`
  and `FLAG_ADDED_MATCH_CALL_TO_POKENAV` are set right after
  `FLAG_SYS_POKENAV_GET`), and Mom explains it in
  `LittlerootTown_Text_ExplainPokenav`. Before, the Devon scientist added
  it in Rustboro City after the visit to Mr. Stone (that scene was
  removed, see "Devon Corporation 3F" below). Effects:
  - Trainers with a rematch entry (e.g. Calvin on Route 102, James in
    Petalburg Woods, Haley and Winston on Rustboro Pond) register in
    Match Call after the first battle, from the start of the game, and
    can call the player.
  - Rematches still need 5 badges (`OW_REMATCH_BADGE_COUNT = 5`,
    unchanged), so registering early does not give early rematches.
  - Prof. Birch registers himself the next time the player talks to him
    in the lab (vanilla behavior when the player has Match Call, line
    `MatchCall_Text_BirchRegisterCall`).
  - Mr. Stone is listed in Match Call only after meeting him in Devon
    Corporation 3F (`sMrStoneMatchCallHeader` in
    `src/pokenav_match_call_data.c`: flag `FLAG_RECEIVED_POKENAV`
    instead of always). His first call (`MatchCall_Text_MrStone1`) now
    says he registered his number while the player was in his office,
    instead of thanking the player for testing Devon's new feature.
- **Talking to Mom at home** (`PlayersHouse_1F_EventScript_Mom`) —
  **Added**: after the player has rescued Prof. Birch, Mom reacts once to
  each Gym Badge obtained since the last talk, one line per badge
  (`PlayersHouse_1F_EventScript_MomReactToBadges`, texts
  `PlayersHouse_1F_Text_MomReact*Badge`; new flags
  `FLAG_MOM_REACTED_BADGE01`–`08`, former `FLAG_UNUSED_0x020`–`0x027`),
  then heals the party as before. With the Balance Badge she still gives
  the Amulet Coin, now with a line that does not mention Dad
  (`PlayersHouse_1F_Text_HeresSomethingFromMom`). The fallback that
  registers Mom when the player has Match Call but Mom is not registered
  (only reachable with older saves) no longer mentions Devon.
- **Mom's Match Call lines** (`data/text/match_call.inc`) —
  **Modified**: `MatchCall_Text_Mom1` (asks if the player is eating and
  sleeping well, and to come home sometime) and `MatchCall_Text_Mom2`
  (after the Petalburg Gym: proud that the player beat Norman) no longer
  mention the player's father. `MatchCall_Text_Mom3` is unchanged.
- **S.S. Ticket after the Hall of Fame**
  (`PlayersHouse_1F_EventScript_GetSSTicketAndSeeLatiTV`) — **Modified**:
  Mom, not Dad, welcomes the Champion home and gives the S.S. Ticket from
  Mr. Briney. Dad no longer appears (`FLAG_HIDE_PLAYERS_HOUSE_DAD` is no
  longer cleared in `data/scripts/hall_of_fame.inc`), and his scenes and
  lines were removed. The Latios/Latias news and roaming Pokémon that
  follow are unchanged.
- **Mom's Pokémon** (`PlayersHouse_1F_EventScript_Delcatty`,
  `_Persian`) — **Added**: a Delcatty and a Persian keep Mom company on
  the ground floor of the player's house. They wander one tile around
  their spot (`MOVEMENT_TYPE_WANDER_AROUND`, range 1); talking to them
  plays their cry and a short line. Delcatty starts next to Mom (x 0,
  y 7 in Brendan's house; x 10, y 7 in May's house) and Persian near
  the table (x 6, y 8; x 4, y 8). Both use Mom's hide flag, so they
  appear only in the player's house, never in the rival's. They are
  decorative: they cannot be battled or obtained.

### Professor Birch's Lab (`LittlerootTown_ProfessorBirchsLab`) (Implemented – Untested)

- **Modified** — the Pokédex (and with it the DexNav) is given right
  after the starter, in the same scene
  (`LittlerootTown_ProfessorBirchsLab_EventScript_GivePokedexWithStarter`),
  before Birch asks the player to go and see the rival on Route 103.
- **Modified** — in the same scene, right after the Pokédex, Birch also
  gives 5 Poké Balls (`LittlerootTown_ProfessorBirchsLab_Text_TakeThesePokeBalls`).
  Before, the rival gave them after the Route 103 battle, so the player
  had to face the rival's type-advantage starter with only their own
  starter. Now the player can catch Pokémon on Route 101 and Route 103
  first.
  Leaving that scene sets `VAR_LITTLEROOT_TOWN_STATE` to 3, so Mom
  waits at the exit with the beginner pack.
- Birch's lines no longer mention the player's father (he heard from
  Mom that the player just moved from the big city). Talking to him
  before the Route 103 battle says the rival is out on Route 103.
- The old scene where Birch gives the Pokédex after the Route 103
  battle (`VAR_BIRCH_LAB_STATE` = 4) is kept in the script but is no
  longer reached in a new game.

### Route 103 rival battle (`Route103`) (Implemented – Untested)

- **Modified** — after the battle, the rival (May or Brendan) no longer
  sends the player back to the lab: they notice the player has a
  Pokédex too. They no longer give the 5 Poké Balls (Birch now gives
  them in the lab with the Pokédex); their lines about giving something
  were removed.
- The battle still opens the way west of Oldale Town to Route 102
  (`FLAG_ADVENTURE_STARTED`, now set at the end of this battle instead
  of in the lab), so it remains required. `VAR_BIRCH_LAB_STATE` goes
  straight to 5 and `VAR_LITTLEROOT_RIVAL_STATE` to 4.
- **Removed** — the short rival scene in Oldale Town on the way back to
  the lab (`VAR_OLDALE_RIVAL_STATE` is no longer set to 1).

### Not yet changed: other references to the player's father

About a dozen lines elsewhere still treat the player as Norman's child
(for example in Wally's house and Oldale Town; the Petalburg Gym lines
that can still be reached were rewritten, see "Petalburg Gym"). They
belong to the Norman and Wally part of the story rework, still planned
(see `roadmap.md`).

## Route 101 (`Route101`)

### Map changes (Implemented – Validated)

- **Modified** — layout edited in Porymap
  (`data/layouts/Route101/map.bin`; same size, 20 × 20, same tilesets;
  objects, warps, signs, trigger tiles and connections unchanged):
  - Five small trees added (top / trunk, both tiles blocked): (4, 10) /
    (4, 11), (10, 7) / (10, 8), (11, 14) / (11, 15), (19, 11) /
    (19, 12) and (7, 16) / (7, 17).
  - The west part of the ledge between the northern tall grass and the
    route sign area (vanilla (2–6, 7)) was replaced with trees; the rest
    of the ledge, (6–10, 6), still lets the player jump south. The
    northern tall grass can no longer be left southwards on the west
    side.
  - A few tall grass and tree-edge tiles around the new trees were
    redrawn ((4, 5), (5, 5), (2, 6), (3, 6), (17, 10), (19, 10),
    (17, 11), (18, 11)); the tall grass keeps its tall grass behavior,
    so wild encounters are unchanged.

### Birch rescue scene (`data/maps/Route101/scripts.inc`) (Implemented – Untested)

- **Modified** — the scene's movements were adapted to the new trees:
  - `Route101_Movement_EnterScene`: the player walks 3 steps up
    instead of 4 and stops at (10, 16) or (11, 16) (the scene starts on
    (10, 19) or (11, 19)), because a tree now stands at (11, 15).
  - `Route101_Movement_BirchRunInCircles` and
    `Route101_Movement_ZigzagoonChaseInCircles`: Birch runs three laps
    around x 4–7, y 12–13 (vanilla: x 4–7, y 11–13), with the
    Zigzagoon one step behind, because a tree now stands at (4, 11).
    Both have 24 steps (vanilla 30).
- Unchanged: start positions ((0, 15) and (0, 16)), the first run to
  (4, 13) and (4, 14), the end positions (Birch at (4, 13), Zigzagoon
  at (5, 13), facing each other), the bag at (7, 14), the "don't leave"
  trigger tiles and everything after the player opens the bag.

## Route 102 (`Route102`)

### Map changes (Implemented – Validated)

- **Modified** — layout edited in Porymap
  (`data/layouts/Route102/map.bin`; same size, 50 × 20, same tilesets;
  warps, signs and connections unchanged):
  - New pond (L-shaped, 18 water tiles): x 29–33, y 4–6, and x 31–33,
    y 7. It uses Route 102's existing surfing and fishing tables.
  - Trees removed to open the middle of the route: new walkable ground
    at x 26–30, y 7, x 31–33, y 8, x 26–29, y 9, x 26–28, y 10,
    x 26–27, y 11–12, x 35, y 10–13, and a new passage at x 12–17,
    y 14–15 (south-west, towards the Potion at x 11, y 15).
  - Tall grass added: x 2–5, y 2–3; x 16–19, y 7; x 16–17, y 8;
    (16, 9); (33, 14); and a new patch at x 28–34, y 9–13 (where there
    were trees).
  - Ledges: the vanilla ledge at x 20–25, y 6 was removed; new ledges
    jumping south at x 16–19, y 6 and x 25–30, y 8; new ledges jumping
    east at x 18, y 12–15 and x 28, y 15–18 (x 34, y 4–7 and
    x 8–11, y 13 unchanged).
  - New trees (blocked): x 16–17, y 12–13; x 25–27, y 13–14; x 28,
    y 13–14.
- **Modified** — NPC positions (x, y, facing, sight):

| NPC | New position | Vanilla position |
|---|---|---|
| Little Boy (`Route102_EventScript_LittleBoy`) | (19, 9), looks around | (18, 11) |
| Youngster Calvin | (35, 8), down, sight 3 | (33, 14), down |
| Bug Catcher Rick | (25, 12), up, sight 2 | (25, 15), up |
| Lass Tiana | (13, 6), up, sight 3 | (8, 7), down and right |
| Youngster Allen | (25, 9), down, sight 3 | (19, 4), down |

- All four trainers can be avoided; the route can be crossed both ways
  without battling. Allen and Rick face each other: both see (25, 10)
  and (25, 11), so stepping there with at least two usable Pokémon
  starts a double battle against both (see "Gym (`RustboroCity_Gym`)"
  for how this works).
- **Added** — two items on the ground (`Common_EventScript_FindItem`):

| Item | Position | Flag |
|---|---|---|
| Poké Ball | (30, 7), in the inner corner of the new pond | `FLAG_ITEM_ROUTE_102_POKE_BALL` (0x479, was `FLAG_UNUSED_0x479`) |
| Potion | (27, 15), below the tree south of Bug Catcher Rick, next to the ledge at x 28 | `FLAG_ITEM_ROUTE_102_POTION_2` (0x493, was `FLAG_UNUSED_0x493`) |

  The vanilla Potion at (11, 15) (`FLAG_ITEM_ROUTE_102_POTION`) stays.

## Route 103 (`Route103`)

### Map changes, west part (Implemented – Validated)

- **Modified** — layout edited in Porymap
  (`data/layouts/Route103/map.bin`; same size, 80 × 22, same tilesets;
  objects, warps, signs, trigger tiles and connections unchanged). All
  changes are in x 4–23 (the area between Oldale Town and the water):
  - Tall grass added: (4, 3), (4–6, 4), (9–11, 6), (9–10, 7), (18, 11),
    (4–6, 13), (10, 13), (19–22, 13), (5–6, 14), (10, 14), (5–6, 15),
    (11, 15), (6, 16), (11, 16), (6, 17). It uses the normal tall grass
    behavior, so it uses the existing Route 103 grass table.
  - The ledge below the northern tall grass now runs along row 5 from
    x 6 to x 13 (still jumpable south). Its old lower part, (13–19, 6),
    and the tall grass at (14–17, 5) were replaced with a row of small
    trees ((14–19, 5–6)); (13, 6) is now walkable grass.
  - Two large rocks (2 × 2, blocked): (20–21, 6–7) and (19–20, 11–12).
  - Small trees (blocked): (23, 12) / (23, 13) and (4, 14) / (4, 15).
  - South exit to Oldale Town: rows 17–18 widened to x 6–11; rows
    19–21 keep the path at x 8–11, matching Oldale Town's north edge
    (connection offset 0), with two small trees side by side at x 6
    and x 7 on the left.
- Unchanged: the rival scene at (10, 3). Both exit paths of the rival
  stay clear; the tiles it lands on after jumping the ledge ((9, 6) or
  (10, 6), then down) are now tall grass, which does not affect the
  scene. Surfing east can still start at (21, 10)–(22, 12) (see "Early
  Surf Blockers" in `roadmap.md`); now blocked by the Psyducks below.

### Psyducks with headaches (surf blocker) (Implemented – Untested)

- **Added**: nine Psyducks (`OBJ_EVENT_GFX_SPECIES(PSYDUCK)`, local IDs
  `LOCALID_ROUTE103_PSYDUCK_1`–`_9`, elevation 3) on the west beach,
  so the sea cannot be surfed from Oldale Town's side of the route to
  the east part and Route 110 (or the other way round), even after
  Surf is unlocked by Norman's badge.
  - Blockers, on every land tile next to the west side of the sea:
    (21, 8) facing west, (21, 9) facing south, (21, 10) facing west,
    (21, 11) facing north, (22, 12) facing west.
  - For the look of a group, only on their own tiles (no other tile
    becomes unreachable): (20, 8) facing east, (21, 12) facing south,
    (22, 13) facing north, (19, 10) facing south.
  - Wild Psyducks are also found, rarely, in the Route 103 grass
    (see `pokemon.md`).
- **Talking to any of them** (`Route103_EventScript_Psyduck`): Psyduck
  cry and a message saying it holds its head in pain and won't move.
  If the player has the **Soothing Tea** key item, they are asked to
  give it; on yes the Soothing Tea is taken, the screen fades, all nine
  Psyducks are removed and `FLAG_HIDE_ROUTE_103_PSYDUCKS` (0x497,
  former `FLAG_UNUSED_0x497`) is set, so they stay gone. No reward.
- **Soothing Tea** (`ITEM_SOOTHING_TEA`, 870, new; given by the old
  woman below): key item, price 0,
  cannot be used from the bag, Tea icon (`gItemIcon_Tea`); description
  "A soothing tea said to ease even bad headaches."
- **Old woman** (added) at (44, 7), the tip of the sand spit on the
  east side, facing west across the sea
  (`Route103_EventScript_OldWoman`, `OBJ_EVENT_GFX_OLD_WOMAN`). She
  brewed a Soothing Tea for the Psyducks' headaches, but they swam
  across the sea and she cannot follow, so she asks the player to give
  it to them and gives the **Soothing Tea** (`FLAG_RECEIVED_SOOTHING_TEA`,
  0x498, former `FLAG_UNUSED_0x498`). Afterwards she reminds the player
  where they are; once they are cured she thanks the player. The east
  side of Route 103 can only be reached on foot from Route 110, so the
  blocker can only be removed after reaching Route 110 (when that
  happens in the progression is not yet decided).
- Checked: with the Psyducks in place, no water tile can be entered
  from the land reached from Oldale Town; nothing else on the west part
  becomes unreachable; the old woman blocks no path. The Man at
  (49, 12) still says crossing the sea
  is a shortcut to Oldale Town, which is only true once they are gone.

## Petalburg City

### Map changes (`PetalburgCity`) (Implemented – Validated)

- **Modified** — layout edited in Porymap
  (`data/layouts/PetalburgCity/map.bin`; same size, 30 × 30, same
  tilesets; connections unchanged):
  - **Poké Mart moved** from the north-east corner (door at (25, 12))
    to the right of the Pokémon Center: building at x 23–27,
    y 13–16, door at (25, 16) (warp 5, `MAP_PETALBURG_CITY_MART`; the
    Mart's exit warps still point to warp 5, so they now lead to
    (25, 16)); the two Mart signs moved from (26, 12) and (27, 12) to
    (26, 16) and (27, 16).
  - The old Mart site (x 24–27, y 9–12) is now open ground with
    flowers, and a strip east of the north-east pond (x 26–27,
    y 2–9) was opened (a dead end); the pond lost one tile at (25, 8).
  - New hedges/fences (blocked): x 18, y 13–16 (between the Gym path
    and the Pokémon Center), x 23, y 13–16 (between the Pokémon Center
    and the Mart), and around the house at (10, 19): x 9–14, y 16 and
    x 13–14, y 17–19.
  - Paths and flower beds redrawn around the town centre and the south
    houses (walkable either way).
- Unchanged: all NPCs, items, other warps and signs, trigger tiles and
  the Fly landing tile (20, 17). Wally's first battle, Scott's scene and
  the walk to Wally's house after the Gym were checked against the new
  layout: none of their paths crosses a newly blocked tile. Every warp,
  NPC and sign can still be reached (the Gym door stays blocked by the
  Gym boy until Norman returns, as before).

### Wally's first battle (`PetalburgCity`) (Implemented – Untested)

- **Fixed** — the fade after the battle (and the in-place fades in the
  Deep Petalburg Woods event and at the end of Scott's challenge in
  Rustboro City) now use `fadescreenswapbuffers` instead of
  `fadescreen`. With the day/night cycle, `fadescreen` fading out and
  back in on the same map applied the time-of-day tint twice, so the
  screen stayed darker until the next map change. The vanilla scripts
  were already converted by pokeemerald-expansion.

Part of the story rework (point 4 in `roadmap.md`).

- **Removed** — the Gym boy leading the player to the Gym on the first
  visit, the talk with Norman, and Wally's catching tutorial on Route 102
  (with the borrowed Zigzagoon). Their scripts and texts were deleted
  from `PetalburgCity` and `Route102`; the Gym's own tutorial scenes
  (`PetalburgCity_Gym`) are still in the file but can no longer be
  reached.
- **Added** — while `VAR_PETALBURG_CITY_STATE` is 0, Wally waits at the
  west entrance of the city (x 5, y 11). When the player walks west
  (the same four trigger tiles at x 8, y 10–13 that started the Gym
  boy scene), he notices the player, walks up and asks for a battle
  before he moves to Verdanturf Town (`PetalburgCity_EventScript_WallyBattle`,
  trainer `TRAINER_WALLY_PETALBURG`, see `trainers.md`). The battle is
  required: the west exit to Route 104 stays closed until the player
  wins. If the player loses, the scene starts again next time.
- After the battle the screen fades, Wally leaves, and the same state
  changes as after the old tutorial are made: `VAR_PETALBURG_CITY_STATE`
  = 3, `VAR_PETALBURG_GYM_STATE` = 2 (the other Gyms still count badges
  from here), Wally's mother leaves the city, the rival leaves Prof.
  Birch's lab and Prof. Birch's daily location cycle starts
  (`InitBirchState`).
- Wally's parents (`PetalburgCity_WallysHouse`) now thank the player for
  battling Wally instead of helping him catch a Pokémon.

### Gym closed while Norman is away (Implemented – Validated; reopening untested)

- **Added** — the Gym boy (`LOCALID_GYM_BOY`) now stands in front of the
  Gym door (x 15, y 9) and blocks it, explaining that Norman left to look
  into the Team Magma and Team Aqua attacks and nobody knows when he
  will be back (`PetalburgCity_Text_GymIsClosed`).
- This lasts while `FLAG_NORMAN_RETURNED` (new, former
  `FLAG_UNUSED_0x028`) is not set. It is set at the end of the Deep
  Petalburg Woods event (see "Petalburg Woods and Deep Petalburg Woods").
  Once the flag is set, the Gym boy goes back to his old spot (x 12,
  y 15) and his old line.
- **Consequence**: once Norman is back, his Gym is ready for battle (see
  "Petalburg Gym" below); the Balance Badge and HM03 Surf (given by
  Wally's father after Norman) can now be obtained.

### Old Rod fisherman (Implemented – Untested)

- **Moved** — the fisherman who gives the **Old Rod** stands by the
  city's west pond (x 7, y 20, facing west), instead of Dewford Town
  (x 12, y 14). Same character, script and texts (renamed
  `PetalburgCity_EventScript_OldRodFisherman`; `FLAG_RECEIVED_OLD_ROD`
  unchanged), except his first line: "This pond is a great fishing
  spot." instead of "This is a renowned fishing spot." He is there from
  the start of the game. He no longer appears in Dewford Town.
- Since the single Fishing Rod, the item he gives is named FISHING
  ROD (`ITEM_OLD_ROD`, renamed); his texts already said "ROD".

### Fishing Rod baits (Route 118, Mossdeep City) (Implemented – Untested)

- **Modified** — the Good Rod fisherman (Route 118,
  `Route118_EventScript_GoodRodFisherman`) and the Super Rod fisherman
  (Mossdeep City house, `MossdeepCity_House3_EventScript_SuperRodFisherman`)
  no longer give the Good Rod and the Super Rod. They fix a GOOD BAIT /
  SUPER BAIT on the player's FISHING ROD ("{PLAYER}'s FISHING ROD got a
  GOOD BAIT!" / "...a SUPER BAIT!", with the item jingle), which raises
  the rod to level 2 / level 3 (see "Single Fishing Rod" in
  `gameplay.md`). Same flags as before (`FLAG_RECEIVED_GOOD_ROD`,
  `FLAG_RECEIVED_SUPER_ROD`) and same YES/NO question.
- If the player never got the rod from the Petalburg City fisherman, they
  first give the FISHING ROD ("You don't even have a ROD? Then take this
  one first!" / "You don't have a ROD? Then take this one, too!") and set
  `FLAG_RECEIVED_OLD_ROD`.
- Texts changed: "GOOD ROD" → "GOOD BAIT" and "SUPER ROD" → "SUPER BAIT"
  in their lines; Route 118: "Let me fix a GOOD BAIT on your ROD!" and
  "Other POKéMON will bite now, too."; Mossdeep: "this baby can lure
  POKéMON off the seafloor!" and "A SUPER BAIT is really super!".

### Petalburg Gym (`PetalburgCity_Gym`) — Norman as the second Gym (Implemented – Untested)

- **Modified** — the Gym is ready for Norman's battle as soon as Norman
  is back (`FLAG_NORMAN_RETURNED`, end of the Deep Petalburg Woods
  event), instead of after four badges.
  `PetalburgCity_EventScript_ReadyGymAfterNormanReturned` (Petalburg
  City `OnTransition`) sets `VAR_PETALBURG_GYM_STATE` to 6 (battle ready)
  and runs `Common_EventScript_ReadyPetalburgGymForBattle` (Gym guide
  shown, `FLAG_PETALBURG_MART_EXPANDED_ITEMS`, which the Mart no longer
  reads: see "Poké Mart Stock by Badge Count") the first time the city is
  entered with the flag set, if the state is below 6. This also fixes
  saves where the event was already done.
- The other Gyms no longer add 1 to `VAR_PETALBURG_GYM_STATE` (Dewford,
  Mauville, Lavaridge; Rustboro still does, before Norman returns):
  otherwise, once Norman is beaten (state 7), the next badge would set
  the state to 8, Norman's rematch state.
- With state 6 on entry, Norman stands in the Leader's room at the back
  (x 4, y 2) and the room doors open as their trainers are beaten
  (see "Sequential rooms" below). The badge-count lines (states 2–5) and Wally's catching
  tutorial in the Gym (states 0–1) can no longer be reached; their
  scripts and texts are still in the file.
- **Badge**: still the Balance Badge (`FLAG_BADGE05_GET`), so Surf keeps
  working with it. The trainer card shows it in the fifth slot.
  Obedience now depends on the number of badges, not on which ones (see
  "Obedience by badge count" in `gameplay.md`), so two badges give
  level 30 as expected.
- **Other checks tied to the Balance Badge flag** (unchanged, so they now
  happen after the second Gym): Mom's Amulet Coin and her Balance Badge
  line (`data/scripts/players_house.inc`), and the Trick House puzzle
  that needs the Balance Badge (`Route110_TrickHouseEntrance`). To be
  reviewed.
- **Texts** — Norman no longer treats the player as his child: his
  intro (he recognises the player from the fight against Team Aqua and
  Shelly; his theme is balance), defeat, badge and TM42 Facade lines,
  his post-battle and rematch lines, Wally's father's line ("Let me
  borrow {PLAYER}"), and the Gym guide's, George's, Berke's and Jody's
  lines that called the player "the Leader's kid" or mentioned "your
  father". The Balance Badge line no longer mentions a Defense boost
  (badges do not boost stats, `B_BADGE_BOOST = GEN_LATEST`).
- **After the battle** (unchanged): TM42 Facade, then Wally's father
  takes the player to his house and gives HM03 Surf. His house texts
  (`PetalburgCity_WallysHouse`, Implemented – Untested) were rewritten:
  before the gift he thanks the player for standing up to Team Aqua
  with Norman and mentions that Wally has been getting stronger (no
  more Verdanturf recovery story or "battle when Wally left town");
  after it he explains that a Pokémon that knows Surf can carry the
  player across the water, and that there is a lot of sea to explore
  (it avoids implying that Mr. Briney's boat was the only way to
  cross water).
- **Removed from the victory script**: `EventScript_HideMrBriney` (Mr.
  Briney stays in his cottage; his boat trips were already removed) and
  the Wattson flags, which now move to Wattson's own victory in the
  Mauville Gym (`FLAG_HIDE_MAUVILLE_GYM_WATTSON` set,
  `FLAG_HIDE_MAUVILLE_CITY_WATTSON` cleared), because Wattson is now
  battled after Norman.
- Trainers and Norman's team: see `trainers.md` ("Petalburg Gym").
- **Sequential rooms** (Implemented – Untested) — **Modified**: in
  vanilla the player picks one of two doors in most rooms and only has
  to beat three of the seven trainers. Now every room is mandatory, in
  this order: Lobby → Speed Room (Randall) → Accuracy Room (Mary) →
  Confusion Room (Parker) → Defense Room (Alexia) → Recovery Room
  (George) → Strength Room (Jody) → One-Hit KO Room (Berke) → Norman.
  - Each room's door(s) open when its trainer is beaten (the lobby
    doors once the Gym is ready, state 6), with the vanilla sliding
    animation (`PetalburgGymSlideOpenRoomDoors`, unchanged).
  - **Decoy doors**: the four rooms with two doors keep both, but one
    is a decoy that warps the player back to where they came in: Lobby
    right door (7, 105) → Gym entrance (4, 111); Speed Room left door
    (1, 79) → (7, 85); Accuracy Room right door (7, 92) → (1, 98);
    Defense Room left door (1, 53) → (1, 59).
  - Real doors: Lobby left (1, 105) → Speed Room (7, 85); Speed Room
    right (7, 79) → Accuracy Room (1, 98); Accuracy Room left (1, 92)
    → Confusion Room (7, 46); Confusion Room (7, 40) → Defense Room
    (1, 59); Defense Room right (7, 53) → Recovery Room (1, 72);
    Recovery Room (1, 66) → Strength Room (7, 20); Strength Room
    (7, 14) → One-Hit KO Room (1, 33); One-Hit KO Room (1, 27) →
    Norman (7, 7). The way back out of each room returns to the real
    door of the previous room (`warp_events` in `map.json`).
  - Door signs no longer name the room behind them: every door only
    asks "Do you want to go through?". Door scripts renamed after their
    position (e.g. `PetalburgCity_Gym_EventScript_SpeedRoomRightDoor`).
  - The entrance arches no longer reached (Defense Room right, Strength
    Room left, One-Hit KO Room right, Norman's room left) stay closed;
    they are only decoration.
  - Gym guide's advice rewritten: every trainer must be beaten, and not
    every door leads where you want to go.
  - Map layout itself unchanged (vanilla rooms, no Porymap edits).

## Petalburg Woods and Deep Petalburg Woods

### Deep Petalburg Woods (`DeepPetalburgWoods`) — sketch (Implemented – Untested)

New map (`MAP_DEEP_PETALBURG_WOODS`, group `gMapGroup_Dungeons`, layout
`LAYOUT_DEEP_PETALBURG_WOODS`, 40 × 31, tilesets General + Rustboro,
region map section and name popup shared with Petalburg Woods
(`MAPSEC_PETALBURG_WOODS`), music `MUS_PETALBURG_WOODS`, weather
`WEATHER_SHADE`, map type Route).

- **Layout**: first generated as a sketch from the Petalburg Woods
  metatiles, then redrawn in Porymap (first version, still experimental):
  tall grass with narrow paths and dead ends, boulders, and a pond in
  the south-east (x 28–34, y 20–26), walked around on land and drawn
  with the General tileset's rocky-shore water (0x170, rims
  0x188–0x19A), with the shoreline tile 0x002 under its south edge.
  Grunt 3 moved to (31, 14), Grunt 4 to (13, 18), Grunt 5 to (27, 24)
  and the Silver Powder to (17, 25); all are on walkable tiles.
- **Small Porymap adjustments and tree collision fix** (Implemented –
  Untested): 30 metatiles changed in Porymap (a tree added at
  x 22–23, y 16–17, with a boulder at x 23, y 15; some grass tiles in
  the pond area turned into tall grass). Collision fixed on the whole
  map: the 51 left trunk tiles of trees standing on tall grass
  (metatile 0x1E4) had no collision, while the right ones (0x1E5) did,
  so the player could walk into the left half of those trees; they
  now block. The four canopy-edge tiles over tall grass at x 0–3, y 19
  (0x1C6/0x1C7, walkable everywhere else on the map) were blocked; they
  are now walkable, like row 16 above the entrance.
- **Further small Porymap fixes** (Implemented – Untested): the boulder
  next to the new tree moved from x 23, y 15 to x 24, y 15 (x 23, y 15 is
  now walkable grass), and 10 canopy-edge tiles (0x1C6/0x1C7, walkable)
  were added under trees around the pond: x 36–37, y 25; x 26–27 and
  x 34–35, y 27; x 28–29 and x 32–33, y 29. Checked: every object and
  the scene trigger are still reachable, the Grunts' sight lines are
  unchanged, and Grunts 1 and 3 are still on every path to the pond.
- **Entrance and exit (the only one)**: a two-tile opening in the east
  wall of Petalburg Woods (x 46, y 14–15), in the right-hand column
  reached after the first ledge of the Cut route, drawn in Porymap as a
  light forest exit (metatile 0x362) framed by a fence (x 46, y 12–13
  and 16–17). Stepping on it and walking east warps the player
  (Petalburg Woods warps 6–7) to Deep Petalburg Woods warps 0–1, at its
  west edge (x 0, y 17–18, light forest exit, metatile 0x361); walking
  west on them leads back (each tile to the matching one). These are
  normal arrow warps, as at Petalburg Woods' north and south exits (the
  former trigger scripts were removed). Column x 47 behind the opening
  is drawn as walkable ground but cannot be reached, because the
  opening warps first.
- **Side entrance metatiles** (added to the Rustboro tileset,
  `data/tilesets/secondary/rustboro/`, after the last existing metatile,
  so no existing metatile changed; usable in Porymap on any map with
  this tileset):
  - 0x35E: side forest entrance, darker toward the east
    (`MB_EAST_ARROW_WARP`); its art is the vertical entrance 0x30E
    rotated 90° (4 new tiles at 0x26C–0x26F, which were empty, unused
    and outside the tileset's animated tiles).
  - 0x35F: the same, mirrored, darker toward the west
    (`MB_WEST_ARROW_WARP`).
  - 0x360: plain dark forest floor (as 0x316 without the tree tops), for
    the tile beyond a side entrance.
  - 0x361 / 0x362: light forest exit, as 0x203 (Petalburg Woods' exits),
    with `MB_WEST_ARROW_WARP` / `MB_EAST_ARROW_WARP`.
- **Darker than Petalburg Woods**: on this map only, every color is
  scaled to 11/16 after the shade color map and after the time-of-day
  tint, so the extra darkness also applies at night
  (`IsDeepShadeActive` and `DEEP_SHADE_BRIGHTNESS` in
  `src/field_weather.c`). Other shaded maps are unchanged.
- **Fog** (Implemented – Untested): on this map only, the shade also
  shows the horizontal fog sprites drifting over the map, as in
  `WEATHER_FOG_HORIZONTAL` (same sprites, scroll and blend 12/8; object
  shadows turn grey as in fog). The map weather stays `WEATHER_SHADE`,
  because the game allows one weather per map and the extra darkness
  only works with the shade; the fog is added in `Shade_InitVars`,
  `Shade_Main`, `Shade_InitAll` and `Shade_Finish`
  (`src/field_weather_effect.c`, map check
  `IsCurrentMapDeepPetalburgWoods` in `src/field_weather.c`). The fog
  sprites are darkened with the rest of the map. No battle effect (the
  weather is not fog, and overworld fog has none either, see
  `gameplay.md`).
- **Diving spot**: drawn as the sea's dive spots are: a dark cross in
  the middle of the pond (x 31, y 22; x 30–32, y 23; x 31, y 24;
  General metatile 0x14F) with a ring of intermediate shade around it
  (the 14 surrounding water tiles, x 29–33, y 21–25; 0x14E). Both are
  `MB_DEEP_WATER`, so Dive works on the whole area. The map has a dive
  connection to
  Underwater Deep Petalburg Woods (see below). Reaching it needs Surf
  (the pond is surfable from its shore) and Dive.
- **Wild encounters** (Implemented – Untested): tall grass table
  `gDeepPetalburgWoods`, Venipede 45%, Spinarak 45%, Beedrill 10%
  (Lv. 13–16); see "Third pass" in `pokemon.md`. At night (19:00–06:00,
  Implemented – Untested) the grass uses `gDeepPetalburgWoods_Night`:
  Spinarak 30%, Phantump 20%, Venipede 20%, Pumpkaboo 19%, Carnivine
  11% (Lv. 13–16; no Beedrill); see "Deep Petalburg Woods night table"
  in `pokemon.md`. Fishing in the pond:
  Old Rod Magikarp only; Good and Super Rod Basculin (Red- and
  Blue-Striped), Magikarp and Gyarados (see "Old Rod (first fishing pass)" in
  `pokemon.md`). Not yet implemented:
  a surfing table for the pond (Bug or Water types, without repeating
  Surskit).

### Underwater Deep Petalburg Woods (`Underwater_DeepPetalburgWoods`) (Implemented – Untested)

New map (`MAP_UNDERWATER_DEEP_PETALBURG_WOODS`, group
`gMapGroup_Dungeons`, layout `LAYOUT_UNDERWATER_DEEP_PETALBURG_WOODS`,
48 × 31, tilesets General + Underwater, region map section
`MAPSEC_PETALBURG_WOODS` without a name popup, music `MUS_UNDERWATER`,
weather `WEATHER_UNDERWATER_BUBBLES`, map type Underwater), reached by
diving from the Deep Petalburg Woods pond (dive and emerge connections;
the coordinates match those of the pond).

- **Layout**: redrawn in Porymap. Below the diving spot, an open area
  whose floor allows surfacing on every tile under the pond's deep
  water (x 30–31, y 21; x 29–32, y 22–23; x 29–33, y 24; x 30–32,
  y 25). The corridor's first tile, x 33, y 23, is under the ring too,
  so diving there works but surfacing does not.
  A small walled-off room north of it (open floor at x 28–31, y 16–18,
  walls at x 27–32, y 15–19) is decoration only: it has no opening and
  cannot be reached.
  From the open area, a small corridor leads east and keeps getting narrower: two
  tiles wide (x 34–38, y 22–23), then one tile wide (x 39–43, y 22). The
  corridor floor does not allow surfacing (`MB_NO_SURFACING`); the rest
  is rock. The corridor lies under the forest, so the map is wider than
  Deep Petalburg Woods.
- **Dome Fossil** at the end of the corridor (x 43, y 22), shown with the
  vanilla fossil sprite (`OBJ_EVENT_GFX_FOSSIL`), picked up once
  (`Common_EventScript_FindItem`,
  `FLAG_ITEM_UNDERWATER_DEEP_PETALBURG_WOODS_DOME_FOSSIL`, former
  `FLAG_UNUSED_0x472`). It can be revived into Kabuto on Devon
  Corporation 2F (see `pokemon.md`).
- No wild encounters.

### Petalburg Woods events (Implemented – Untested)

- **Combee swarm** — from Mr. Stone's request (Devon Corporation 3F,
  when he gives TM54 False Swipe, `FLAG_HIDE_PETALBURG_WOODS_COMBEE_SWARM`
  cleared; new flag, former `FLAG_UNUSED_0x029`, set at the start of a new
  game), three Combee and a Vespiquen fill the central corridor (Combee
  at x 26–27, y 20 and x 27, y 22; Vespiquen at x 26, y 21). Stepping on
  the tile above (x 26–27, y 19) or below (x 26–27, y 24) the corridor,
  or talking to them, plays Vespiquen's cry and "You don't dare get any
  closer…", and the player steps back. The only way south is then the
  Cut route (trees at x 19, y 10–11) and its ledges. The swarm leaves at
  the end of the Deep Petalburg Woods event (see below).
- **Cut hint** — Hiker Eldon (x 17, y 9, always present, facing west,
  sight 5) next to the cuttable trees is a trainer (see `trainers.md`).
  After his battle he says that the Cutter in Rustboro City gives HM01
  Cut. Before, he was an NPC facing down who gave the hint when talked
  to.
- **Devon researcher** — the vanilla Devon employee now asks whether
  the player has seen a Combee instead of a Shroomish (Shroomish is not
  found in Petalburg Woods). Only the text changed
  (`PetalburgWoods_Text_HaveYouSeenCombee`).
- **Miracle Seed girl** — the vanilla girl who gives the Miracle Seed
  no longer mentions the Rustboro Gym Badge, since the player can reach
  her before Roxanne. She now says "Your POKéMON look really strong!"
  instead (`PetalburgWoods_Text_TryUsingThisItem`). Same item, flag and
  position.
- **Team Aqua Grunt** — from the same point, a Grunt
  (`TRAINER_GRUNT_PETALBURG_WOODS_2`, see `trainers.md`) stands at the
  opening (x 45, y 14, facing west) and battles the player on sight.
  After losing he says he must warn the Admins, runs into the opening
  and disappears (`FLAG_HIDE_PETALBURG_WOODS_DEEP_GRUNT`, new flag,
  former `FLAG_UNUSED_0x02A`). No text reminds the player of Norman:
  following the Grunt is the player's own choice.
- The opening can be entered at any time, also before Mr. Stone's
  request. Its Grunts, Matt and Shelly are there from the start, so the
  whole event can be done before Mr. Stone's request; in that case Mr.
  Stone no longer brings out the swarm and the opening Grunt
  (`RustboroCity_DevonCorp_3F_EventScript_StartPetalburgWoodsEvent`,
  called only while `FLAG_NORMAN_RETURNED` is unset).
- **Combee** as a wild Pokémon in Petalburg Woods (see `pokemon.md`).
- **Breakable rocks** — five Rock Smash rocks (`EventScript_RockSmash`,
  temporary flags `FLAG_TEMP_13`–`FLAG_TEMP_17`, so they come back when
  the map is entered again) on open ground, away from the narrow
  passages, so they block no path: x 6, y 8 (north-west); x 18, y 25
  (centre); x 31, y 17 (north of the swarm corridor); x 35, y 31 (east
  corridor); x 37, y 4 (north-east). Positions changed in the Porymap
  redraw below. Smashing them can start a wild battle with Dwebble (see
  `pokemon.md`).
- **Porymap redraw to prevent getting stuck** (Implemented – Untested):
  the layout was redrawn in Porymap so that the Cut route no longer
  traps the player. Only two ledges remain, both one-way south: x 14–18,
  y 14 and x 41–45, y 8. Walking north through the Cut trees (x 19,
  y 10–11) and the east side of the map now leads back to the north
  exit, so a player south of the Combee swarm can always return north
  (this fixes the former known issue with the Cut route's ledges). Two
  new cuttable trees at x 31, y 34–35 (`EventScript_CutTree`, temporary
  flags `FLAG_TEMP_18` and `FLAG_TEMP_19`) separate the south-west part
  of the woods from the south-east part. Objects moved: the X Attack ball (now Honey, see "X Items Removed") to
  x 37, y 22; the girl NPC to x 32, y 15; the five breakable rocks (see
  above). Checked with a script on the map data: from every tile the
  player can reach, with or without Cut and with or without the swarm,
  a map exit is still reachable; the breakable rocks block no path.
  Without Cut, the south-west entrance (x 16–17, y 38) still leads to
  the north exit (x 14–15, y 5) while the swarm is absent; the
  south-east entrance (x 36–37, y 38) leads only to the Deep Petalburg
  Woods opening.
- **New trainers** (Implemented – Untested, teams in `trainers.md`):
  - Twins Tia & Nia (double battle) at x 12–13, y 24, facing south,
    sight 3 (x 12–13, y 25–27). Every path from the south-west entrance
    to the north exit crosses their line of sight. As with every double
    battle trainer, a player with a single Pokémon is not stopped.
  - Picnicker Hazel at x 32, y 29, facing east, sight 3 (x 33–35,
    y 29): the full width of the corridor between the south-east
    entrance and the Deep Petalburg Woods opening.

### Petalburg Woods missing boulder collisions (Implemented – Untested)

- **Fixed** in Porymap (`data/layouts/PetalburgWoods/map.bin`): three
  large 2 × 2 boulders could be walked through. Their 12 tiles now have
  collision: (32–33, 4–5), (34–35, 20–21) and (26–27, 28–29). Same
  metatiles; elevation 3 → 0 with the collision. No other tile became
  unreachable, no object stands on them, and the scripted scenes and
  trainer lines of sight are not affected.

### Deep Petalburg Woods event (Implemented – Validated)

Trainers and teams in `trainers.md` ("Deep Petalburg Woods").

- **Grunts** (Team Aqua, battle on sight). Sight lines checked against
  the current collision (Implemented – Untested); each sight value
  covers the whole line the Grunt watches, up to the first obstacle:
  - Required (every path to the pond crosses their line of sight):
    Grunt 1 at x 10, y 13 (facing east, sight 1: x 11, y 13, the free
    half of the two-tile path) and Grunt 3 at x 31, y 14 (facing east,
    sight 4, was 1: x 32–35, y 14, the full width of the x 33–35
    corridor that leads to the pond).
  - Optional (not on the only path since the Porymap redraw): Grunt 2
    at x 20, y 16 (facing north, sight 2, was 1: x 20, y 14–15, the
    entrance of the side pocket at x 20–21, y 14–17); Grunt 4 at x 13,
    y 18 (facing west, was south; sight 4, was 1: x 9–12, y 18, the
    one-tile-high corridor from the entrance towards the Silver Powder
    area); Grunt 5 at x 27, y 24 (facing west, sight 5, was 4: x 22–26,
    y 24, the full width of that row north of the Super Potion).
  - Items: **Silver Powder** at x 17, y 25 (moved from x 36, y 17;
    `FLAG_ITEM_DEEP_PETALBURG_WOODS_SILVER_POWDER`, former
    `FLAG_UNUSED_0x470`) and **Super Potion** at x 24, y 26
    (`FLAG_ITEM_DEEP_PETALBURG_WOODS_SUPER_POTION`, former
    `FLAG_UNUSED_0x468`). Neither is in a true dead end: the Silver
    Powder area can also be entered from x 4–5, y 19–21 (its only
    chokepoint is x 15–16, y 23), and the Super Potion from the pond's
    south shore, so Grunts 4 and 5 can be avoided.
  - **Escape Rope** (added, Implemented – Untested) at x 12, y 4, in the
    tall grass nook in the north-west, a dead end off the way to the
    pond and out of every Grunt's sight (`Common_EventScript_FindItem`,
    `FLAG_ITEM_DEEP_PETALBURG_WOODS_ESCAPE_ROPE`, 0x495, former
    `FLAG_UNUSED_0x495`).
- **Matt and Shelly** stand in the pond's north-east corner (Matt x 33,
  y 20; Shelly x 34, y 20), searching for the Blue Orb and not finding
  it (Mt. Pyre is unchanged). It is implied, not shown, that Team Aqua
  stirred up the Combee hive.
- **Scene**: stepping on x 35–36, y 23 (while
  `VAR_DEEP_PETALBURG_WOODS_STATE`, former `VAR_UNUSED_0x4083`, is 0)
  walks the player to x 34, y 21, in front of Shelly. The Admins talk,
  notice the player and challenge them together; Norman speaks from
  off-screen, walks in from the south (from x 29, y 27) and stops at
  x 35, y 21, next to the player. He introduces himself as the Petalburg
  City Gym Leader, who has been following Team Aqua through the woods,
  and challenges Matt. Norman and Matt stay on screen, facing each other
  (their battle is simulated, not fought); the variable becomes 1.
- **Battle against Shelly** (a single battle, instead of the first plan
  of a multi battle with Norman as the partner: Norman has no battle
  back sprite): it starts right away, with no question and no heal.
  Losing whites out as usual; on return, Norman and Matt are still
  facing each other (set on map load while the variable is 1, in
  `DeepPetalburgWoods_OnTransition`) and talking to Shelly starts the
  battle again. Talking to Norman or Matt only gives a line.
- **Afterwards**: Shelly says it is not over and Matt says they are
  pulling out; both leave (`FLAG_HIDE_DEEP_PETALBURG_WOODS_SHELLY`,
  former `FLAG_UNUSED_0x02B`, and `FLAG_HIDE_DEEP_PETALBURG_WOODS_MATT`,
  former `FLAG_UNUSED_0x02D`). Norman says the swarm will calm down,
  that he is going back to Petalburg and that his Gym is open again,
  then leaves (`FLAG_HIDE_DEEP_PETALBURG_WOODS_NORMAN`, former
  `FLAG_UNUSED_0x02C`, set at the start of a new game). The Combee swarm
  and the opening Grunt are hidden, `FLAG_NORMAN_RETURNED` is set (the
  Gym boy leaves the Petalburg Gym door) and the variable becomes 2.
- **Norman's reward**: before he leaves, Norman thanks the player and
  gives **TM102 Echoed Voice** (`ITEM_TM_ECHOED_VOICE`; once, as part of
  the one-time scene), then explains the move and says he is going back
  to his Gym.
- **Grunts leave**: all five Grunts (beaten or not) are removed during
  the fade in which Shelly and Matt leave, and never come back
  (`FLAG_HIDE_DEEP_PETALBURG_WOODS_GRUNTS`, former `FLAG_UNUSED_0x030`).
- **Bug Catchers**: from the next visit after the event (the map must
  be left and entered again), Bug Catchers Liam (x 33, y 20) and Rory
  (x 37, y 24) stand by the pond (`trainers.md`). They are hidden by
  `FLAG_HIDE_DEEP_PETALBURG_WOODS_BUG_CATCHERS` (former
  `FLAG_UNUSED_0x031`), which `DeepPetalburgWoods_OnTransition` sets on
  every map load while the variable is not 2 and clears once it is 2.
- **Petalburg Gym**: ready for Norman's battle once he is back (see
  "Petalburg Gym" under "Petalburg City"). The scene's movements follow the sketch: if the
  Porymap redraw moves the pond corner, the trigger tiles, positions and
  movements must be updated.

## Rustboro Pond (former Route 104 north)

### Separate map (Implemented – Validated)

The part of Route 104 north of Petalburg Woods (the Pretty Petal Flower
Shop and its pond), reachable only through Petalburg Woods or from
Rustboro City, is now a map of its own, **Rustboro Pond**. The split is
technical: the tiles, events and wild encounters are the same as before;
redesigning the map is a separate step.

- **Maps and layouts:** new map `MAP_RUSTBORO_POND`
  (`data/maps/RustboroPond/`, appended to `gMapGroup_TownsAndRoutes`)
  with layout `LAYOUT_RUSTBORO_POND` (40×34, appended to
  `data/layouts/layouts.json`): rows 0–33 of the old Route 104 layout.
  Route 104 (`MAP_ROUTE104`, `LAYOUT_ROUTE104`) keeps rows 34–79
  (40×46), so every south coordinate moved up by 34 rows. Same tilesets,
  music (`MUS_ROUTE104`) and weather.
- **Connections:** Rustboro City ↔ Rustboro Pond (was Route 104);
  Rustboro Pond ↔ Route 104 (full width, so the view across the border
  looks as before); Route 104 ↔ Route 105 (unchanged); Route 104 ↔
  Petalburg City offset 16 (was 50; −16 from Petalburg City).
- **Warps:** Rustboro Pond has the flower shop door (warp 0) and
  Petalburg Woods' north entrance (warps 1–2); Route 104 keeps Mr.
  Briney's cottage (warp 0) and Petalburg Woods' south entrances
  (warps 1–4). The warps of Petalburg Woods and of the flower shop point
  to the new ids. Mr. Briney's cottage exit after sailing back
  (`warp MAP_ROUTE104, 13, 17`, was 13, 51) and the rival's position
  (`setobjectxyperm LOCALID_ROUTE104_RIVAL, 17, 18`, was 17, 52) were
  moved up by 34 rows.
- **Events moved to Rustboro Pond** (scripts moved from
  `data/maps/Route104/scripts.inc` to `data/maps/RustboroPond/scripts.inc`
  and renamed from `Route104_` to `RustboroPond_`; trainer and berry
  texts in `data/text/` keep their `Route104_Text_` names): trainers
  Haley, Winston, Gina & Mia and Ivan; the Chesto Berry woman, the
  White Herb florist (shown/hidden by Rustboro Pond's
  `OnTransition`) and the TM09 Bullet Seed boy; the north berry trees
  and items; the Rustboro route sign, the flower shop sign and the
  double battle trainer tips sign. Haley's and Winston's rematches are
  now tied to `MAP_RUSTBORO_POND` (`src/battle_setup.c`).
- **Region map:** new section `MAPSEC_RUSTBORO_POND`, name
  "RUSTBORO POND", appended after `MAPSEC_TRAINER_HILL` in
  `src/data/region_map/region_map_sections.json` (no existing section
  is renumbered), on the cell next to Rustboro City (x 0, y 7); Route 104
  keeps the two cells below (y 8–9). Added to the region map layout,
  `sMapHealLocations` in `src/region_map.c` (used by Fly; no heal location), the map name popup
  themes (`src/map_name_popup.c`, wood) and the landmarks
  (`src/landmark.c`: the flower shop is a Rustboro Pond landmark;
  Petalburg Woods and Mr. Briney's cottage stay on Route 104). The
  Pretty Petal Flower Shop interior uses the new section. Map name
  popup, region map, Pokédex area screen and met location show
  "RUSTBORO POND".
- **Wild encounters:** the table formerly called `gRoute104_North` is
  now `gRustboroPond`, assigned to `MAP_RUSTBORO_POND`. The special case
  in `GetCurrentMapWildMonHeaderId` (`src/wild_encounter.c`,
  `ROUTE104_NORTH_MAX_Y`) was removed. Tables: see "Current tables" in
  `pokemon.md`.
- **World viewer:** Rustboro Pond is a normal map now; the viewer's
  `SPLIT_MAPS` is empty.
- **Saves** from earlier builds standing on Route 104 load at the old
  coordinates of the shortened map; a new game is recommended.

### Map redesign, first experimental version (Implemented – Validated)

Drawn in Porymap; experimental, may still change after in-game testing.

- **Tiles:** 292 metatiles changed in rows 0–24
  (`data/layouts/RustboroPond/map.bin`); rows 25–33, around Petalburg
  Woods' north entrance, are unchanged. Tall grass went from 37 to 53
  tiles and pond water from 261 to 280; the 19 puddle tiles were removed
  and bridge reflection tiles went from 38 to 26.
- **Rustboro City border:** row 0 is walkable on the same columns as
  before (10–33), so the connection is unchanged; the tiles in columns
  10–11 and 15–16 only look different.
- **Objects moved:** Haley from (31, 24) to (17, 4); Ivan (fisherman)
  from (29, 8) to (25, 10); the PP Up item from (39, 15) to (39, 11).
  All are on walkable tiles.
- Wild encounter tables unchanged (`gRustboroPond`); the larger grass
  area only changes where they can happen.

### Map redesign, second version (Implemented – Untested)

Drawn in Porymap on top of the first version.

- **Tiles:** 112 metatiles changed (`data/layouts/RustboroPond/map.bin`),
  in two areas: north-east of the pond (x 25–37, y 3–9: the path east of
  the north pier and the berry patch) and south-east of the pond
  (x 24–32, y 15–26: the south pier and the shore). Pond water went
  from 280 to 301 tiles and bridge reflection tiles from 26 to 8; tall
  grass is unchanged. Row 0 (Rustboro City border) and the bottom row
  are unchanged.
- **Objects moved:**

| Object | First version | Now |
|---|---|---|
| Lass Haley | (17, 4) | (16, 11) |
| Berry trees (Cheri, soil, Leppa) | (34, 6), (35, 6), (36, 6) | (33, 5), (33, 6), (33, 7) |
| Chesto Berry woman (Expert F) | (37, 8) | (31, 4) |
| Twins Gina & Mia | (27, 15), (28, 15) | (12, 2), (13, 2) |
| Rich Boy Winston | (21, 25) | (15, 23) |

  The berry trees stand on soil tiles (collision set, as in vanilla);
  the other objects stand on walkable tiles.
- **New trainers** (teams in `trainers.md`, "Rustboro Pond"):
  - Fisherman Barrett (`TRAINER_BARRETT`) at the end of the south pier,
    (24, 20), facing up (towards the pond), sight 0: battle only when
    talked to, like Ivan on the north pier.
  - Young Couple Ivy & Owen (`TRAINER_IVY_AND_OWEN`, double battle)
    south of the Pretty Petal Flower Shop, below its east flower beds:
    Ivy (`OBJ_EVENT_GFX_WOMAN_4`) at (9, 22) and Owen
    (`OBJ_EVENT_GFX_MAN_4`) at (10, 22), side by side, both facing down,
    sight 2. Each sees two tiles down, (9 or 10, 23–24), so a player
    walking along the dirt path (row 24) is spotted. Talking to either
    starts the battle. With only one Pokémon, they refuse to battle.
  - Scripts and texts in `data/maps/RustboroPond/scripts.inc`
    (`RustboroPond_EventScript_Barrett`, `_Ivy`, `_Owen`).
- **Fence collision fixed** (Implemented – Untested): the fence on the
  east side of the flower shop yard (corner at x 10, y 14 and vertical
  fence at x 10, y 15–19; metatiles 0x13A and 0x142) had no collision,
  so the player could walk through it; collision is now set on those six
  tiles. The yard is still reachable from the south (x 9–10, y 20, the
  flower beds). The other fences of the map (y 14 north of the shop,
  y 27–28 along Petalburg Woods) already had collision.
- **Grass collision fixed** (Implemented – Untested): the plain grass
  tile at (27, 22), on the shore just east of the south pier (metatile
  0x002, no special behavior), had collision set by mistake; it is now
  walkable. Only this tile changed.

### Pretty Petal Flower Shop (`Route104_PrettyPetalFlowerShop`)

- **Modified** — the shop owner now sells Berries instead of 6 plant
  decorations (which can only be placed in Secret Bases).
- **Modified** — the shop is open from the start of the game: the third
  Gym Badge (`FLAG_BADGE03_GET`) is no longer required. The first time
  the player talks to the owner, she introduces the shop and offers to
  explain Berries, then opens the shop menu right away; afterwards she
  stands at the counter and opens it directly.
  Stock (regular `pokemart`, item prices from `src/data/items.h`: ¥20
  each with `I_BERRY_PRICE = GEN_7` in `include/config/item.h`):
  - Status-healing: Cheri, Chesto, Pecha, Rawst, Aspear, Persim.
  - Basic recovery: Oran (HP), Leppa (PP).
  - EV-reducing: Pomeg (HP), Kelpsy (Attack), Qualot (Defense), Hondew
    (Sp. Atk), Grepa (Sp. Def), Tamato (Speed).
- Sitrus, Lum, pinch Berries and other battle Berries are deliberately
  not sold (approved), so they stay rewards and are not cheap to stock
  up on.
- **Unchanged** — the Berry explanation, the Wailmer Pail girl and the
  daily random Berry girl. The White Herb florist outside the shop on
  Rustboro Pond still appears only after the third Gym Badge.

## Route 113

### Glass Workshop (`Route113_GlassWorkshop`)

- **Modified** — the glassblower no longer makes the Pretty Chair (6000
  steps of ash) and the Pretty Desk (8000 steps of ash), which can only
  be placed in Secret Bases. They were removed without replacement
  (approved):
  - `src/field_specials.c`: removed from the
    `SCROLL_MULTI_GLASS_WORKSHOP_VENDOR` list (8 → 6 entries).
  - Map script: their menu cases, scripts, prices and the code that gave
    decorations (including the "no room in your PC" message) were
    removed; "Exit" moved from position 7 to 5. The flutes keep their
    positions.
- **Unchanged** — the five flutes and their ash costs (Blue 250, Yellow
  500, Red 500, White 1000, Black 1000).

## Lilycove City

### Department Store 5F (`LilycoveCity_DepartmentStore_5F`)

- **Modified** — the poster clerk (`ClerkMidRight`, 9 posters) and the
  mat clerk (`ClerkFarRight`, 10 mats) no longer sell anything; posters
  and mats can only be placed in Secret Bases. The poster clerk says the
  counter is closed and points to the doll and cushion counters; the mat
  clerk says the counter is being rearranged. **Note:** both counters are
  free for a future use; not yet defined.
- **Modified** — the woman by the rooftop stairs now talks about the
  cushions instead of the mats (her line during the Kyogre/Groudon
  weather is unchanged).
- **Unchanged** — the doll clerk (12 dolls) and the cushion clerk (9
  cushions). The store directory on 1F already calls 5F the
  "POKé DOLL FLOOR".

### Department Store Rooftop (`LilycoveCity_DepartmentStoreRooftop`)

- **Modified** — the clear-out sale woman no longer sells anything (she
  sold 12 ornaments, which can only be placed in Secret Bases, plus the
  Wailmer and Rhydon dolls). She still appears only while the Lilycove
  clear-out sale PokéNews is active on TV, and now says that everything
  has already sold out. **Note:** this TV-driven sale is free for a
  future use (for example selling items on sale days); not yet defined.
- **Unchanged** — the man who talks about the clear-out sale, the TV
  PokéNews announcing it and the drink vending machine. The Wailmer doll
  is still given in Sootopolis City (House 6); the Rhydon doll had no
  other source and is no longer obtainable.

### Lilycove Museum 2F (`LilycoveCity_LilycoveMuseum_2F`)

- **Modified** — when all five contest paintings are on display, the
  curator gives a **Prism Scale** instead of the Glass Ornament
  decoration (`LilycoveCity_LilycoveMuseum_2F_EventScript_GiveGlassOrnament`).
  His dialogue is unchanged.
- If the bag is full, the usual full-bag message is shown and he keeps
  the Prism Scale until the player talks to him again (same flow as
  before). The flag `FLAG_RECEIVED_GLASS_ORNAMENT` is still used.

## Slateport City

### Market (`data/maps/SlateportCity/scripts.inc`)

- **Modified** — the decoration clerk (`SlateportCity_EventScript_DecorClerk`)
  no longer sells anything (he sold 3 bricks, 3 balloons and 8 note mats,
  which can only be placed in Secret Bases) and no longer requires TM
  Secret Power. He now says his stall is empty while he waits for new
  goods to arrive by ship. **Note:** the stall is free for a future use;
  not yet defined.
- **Modified** — the girl near the market no longer talks about buying
  bricks for her decorations after the player has TM Secret Power; she
  always says her default line ("SLATEPORT is such a wonderful place!").
- **Unchanged** — the doll clerk (3 dolls) and the TM clerk (TM Hidden
  Power and TM Secret Power). The shared text
  `gText_ComeBackWithSecretPower` (`data/event_scripts.s`) is no longer
  used but was left in place.

## Fortree City

### Decoration Shop (`FortreeCity_DecorationShop`)

- **Modified** — the shop no longer sells anything (it sold 8 desks and
  8 chairs, which can only be placed in Secret Bases). Its four NPCs now
  have generic dialogue:
  - Desk clerk: the shop is restocking.
  - Chair clerk: business has been slow.
  - Pokéfan: living in the trees and the breeze.
  - Girl: likes the view from the treehouses (replaces her line about
    buying a desk for her dolls).
- The map, its name and the NPCs are unchanged. **Note:** the building is
  free for a future use (for example a shop or an in-game trade); not yet
  defined.

## Mauville City

### Bike Shop (`MauvilleCity_BikeShop`) — Rydel gives one Bike (Implemented – Untested)

- Rydel (`MauvilleCity_BikeShop_EventScript_Rydel`) keeps his greeting
  and the question "Did you come from far away?".
  - YES: his original "That's ridiculously far!" lines, then he gives
    the BIKE (`ITEM_BICYCLE`).
  - NO: he jokes that shoes don't get that filthy from a stroll around
    the block, says the player must have come from Littleroot, and gives
    the BIKE anyway (was: "Then, I guess you have no need for any of my
    BIKES." and no bike until talked to again). `FLAG_DECLINED_BIKE` is
    still set on this path.
  - After the gift he explains the two modes (MACH and ACRO) and that L
    switches them while riding; `FLAG_RECEIVED_BIKE` is set once the
    BIKE is given. Talking to him again gives a short reminder about L.
- Removed: the choice between the Mach Bike and the Acro Bike, the bike
  exchange, and the `SwapRegisteredBike` call. The Mach Bike and Acro
  Bike handbooks at the back of the shop are unchanged.
- How the BIKE works: see `gameplay.md` (Single Bike with two modes).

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

### Trick House (`Route110_TrickHouseEnd`, `Route110_TrickHouseEntrance`)

- **Modified** — after the eighth (final) puzzle, the Trick Master gives
  **TM92 Trick Room** instead of letting the player choose a Red Tent or
  Blue Tent decoration. He then explains Trick Room
  (`Route110_TrickHouseEnd_Text_ExplainTrickRoom`) before his usual
  farewell.
- If the bag is full, the existing "reward will be with me till later"
  handling is used (`VAR_TRICK_HOUSE_PRIZE_PICKUP`); Mechadoll 5 at the
  entrance then gives TM92 (was: the tent choice). If the bag is still
  full, it says "YOUR BAG STATUS: FULL AGAIN."
- The rewards for puzzles 1–7 are unchanged.
- The `MULTI_TENT` multichoice is no longer used but was left in place.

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

## Dewford Town

### Scott (`data/maps/DewfordTown`)

- **Added** — Scott stands outside the Dewford Gym at (10, 18), facing
  left, after Brawly is defeated. He congratulates the player on
  defeating a second Gym (and mentions Tucker, from the Rustboro City
  challenge), gives **HM05 Rock Climb**
  (`DewfordTown_EventScript_Scott`), explains it, then walks away and
  does not return.
- Visibility: new flag `FLAG_HIDE_DEWFORD_TOWN_SCOTT` (was
  `FLAG_UNUSED_0x264`), set at the start of a new game
  (`data/scripts/new_game.inc`) and cleared in Brawly's victory script
  (`DewfordTown_Gym_EventScript_BrawlyDefeated`). It is set again after
  Scott gives the HM.
- If the bag is full, Scott keeps standing there and gives the HM when
  the player talks to him again.
- This encounter does not increase `VAR_SCOTT_STATE`, so the Battle
  Point reward at Scott's House in the Battle Frontier is unchanged.

### Gym (`DewfordTown_Gym`)

- **Modified** — after the Knuckle Badge, Brawly says the badge allows
  using the HM move ROCK CLIMB outside of battle (was FLASH).

## Route 104 (`Route104`)

### Breakable rocks on the beach (Implemented – Untested)

- **Added** — four Rock Smash rocks (`OBJ_EVENT_GFX_BREAKABLE_ROCK`,
  `EventScript_RockSmash`, temporary flags `FLAG_TEMP_11`–`FLAG_TEMP_14`,
  so they come back when the map is entered again) on the sand beach
  south of Mr. Briney's Cottage (object elevation 3; the sand is elevation 2 since the collision fix). They were appended to the
  end of the object list, so the existing local IDs are unchanged.
  Positions since the beach redesign below: x 14, y 28; x 14, y 31;
  x 18, y 39; x 20, y 40 (were x 20, y 28; x 23, y 31; x 24, y 35;
  x 24, y 40).
- Placed on open sand, away from the trainers and hidden items; a
  walkability check confirmed that every tile reachable before is
  still reachable, so they block no path.
- Smashing them can start a wild battle with Binacle (new Rock Smash
  table, see `pokemon.md`). Rock Smash (HM06, Mauville City) works in
  the field only with the Dynamo Badge, so they are for a later visit.

### Beach redesign and Full Heal (Implemented – Validated)

> **Collision fix (2026-12-10, retest pending):** in-game testing found wrong
> collisions on the redesigned beach; they were fixed in Porymap (only
> collision and elevation bits changed, plus two sand edge tiles at (21, 35)
> and (18, 36)):
> - The sand of the cape and the lower beach (x 14–30, y 21–40) is now
>   elevation 2 (was 3); the shore water tiles at its west edge (x 21,
>   y 32–34; x 18, y 35) are elevation 1. The object events on the sand keep
>   elevation 3 in `map.json`; objects take the elevation of their tile at
>   run time, so this does not affect them.
> - The trees south of the cliff (x 22–31, y 42–44) and the tiles at (24, 40)
>   and (21, 41) now block movement (they could be walked through); the
>   tree tops at (22–24, 41) and the cliff top at x 25–31, y 40 can now be
>   walked on (elevation 3, part of the grassy area). From the sand
>   (elevation 2) the cliff top and the grassy area cannot be entered.
> - Other tiles changed only from elevation 3 to 0: blocking trees at
>   x 32–38, y 25–44, and the walkable ground tiles at (16–17, 20) and
>   (28–29, 33) (elevation 0 can be entered from any elevation).
> - A walkability check (collision and elevation) confirmed that every NPC,
>   item and Rock Smash rock is still reachable.

- **Modified** — the beach south of Mr. Briney's Cottage was redrawn in
  Porymap (`data/layouts/Route104/map.bin`, x 6–33, y 29–45; same size,
  40 × 46, same tilesets; warps and connections unchanged):
  - A water inlet (x 14–23, y 29–32) now separates a sandy cape
    (x 14–19, y 25–31, with the Heart Scale at (16, 30)) from the lower
    beach.
  - The lower beach (x 16–30, y 32–40) was reshaped and ends in a cliff
    along y 40; south of it there is a new grassy area with trees and
    tall grass (x 22–33, y 40–44), reached by a corridor at x 32–33,
    y 33–39. Its tall grass uses the existing Route 104 grass table.
  - New sea rocks at x 5–14, y 42–45 narrow the sea at the south of the
    route: the only way south to Route 105 by water is now a channel at
    x 15–20, y 43–44 (the strip of water at x 0–4 is not connected to
    it). Team Aqua blocks this channel (see "Team Aqua boat blockade"
    below).
- **Modified** — NPCs: Youngster Billy moved from (18, 33) (walking a
  down-right-up-left loop) to (30, 34), facing left, sight 2 (sees
  (29, 34) and (28, 34)). The girl `Route104_EventScript_Girl2` (not a
  trainer) moved from (28, 40), facing up, to (16, 36) on the beach,
  facing left.
- **Added** — **Full Heal** at (22, 41), on the grassy point at the
  west end of the cliff (`Common_EventScript_FindItem`,
  `FLAG_ITEM_ROUTE_104_FULL_HEAL`, 0x494, was `FLAG_UNUSED_0x494`). The
  ball is picked up from (23, 41) on the grass (since the collision fix;
  was (21, 41) or (22, 42)); from the sand at (22, 40) it cannot be
  reached, because the sand is elevation 2 and the ball elevation 3.
- A walkability check from the Petalburg City side confirmed that every
  NPC and item can be reached, and that the Rock Smash rocks do not
  close off any area.

### Team Aqua boat blockade (Implemented – Untested)

- **Added** — Team Aqua blocks the narrow channel at the south of
  Route 104 (x 15–20, y 43–44) with Mr. Briney's stolen boat, so the
  player cannot surf from Route 104 to Route 105 (and on to Route 106
  and Dewford Town). Part of the planned route rework after Norman (see
  `roadmap.md`, "Route Rework After Norman"). **Moved** from Route 105,
  where it was first placed (boat at x 16, y 3, a Grunt at x 16, y 2
  and 27 triggers on y 1; all removed from `Route105`, which is back to
  its previous state).
- **Object** (appended, existing local IDs unchanged): Mr. Briney's
  boat (`OBJ_EVENT_GFX_MR_BRINEYS_BOAT`, x 17, y 44, facing left,
  elevation 1, `Route104_EventScript_AquaBlockadeBoat`: "It's Mr.
  Briney's boat!"). No Grunt is shown (one standing on the boat did not
  look right); the Team Aqua member speaks from inside the boat. No
  battle.
- **Triggers**: a row of 10 trigger tiles on y 42, x 11–20 (every water
  tile of that row that leads to the channel, elevation 1). Stepping on
  one shows a warning shouted from the boat ("A voice shouts from MR.
  BRINEY's boat…", then the Team Aqua warning;
  `Route104_EventScript_AquaBlockade`)
  and moves the player one tile back: north if they were heading south,
  south otherwise (for a player coming up from Route 105 later). A
  check confirmed that the south edge cannot be reached by water
  without crossing the row.
- **Flag**: `FLAG_ROUTE104_AQUA_BLOCKADE_GONE` (0x36, former
  `FLAG_UNUSED_0x036`; renamed from `FLAG_ROUTE105_AQUA_BLOCKADE_GONE`)
  hides the boat and turns the triggers off. Nothing sets
  it yet: when and how the blockade is
  removed is not yet decided (planned: after the Slateport City and
  Dewford Town events).
- **Other ways**: surfing east on Route 103 to Route 110 is blocked by
  the Psyducks on the Route 103 west beach (see "Route 103"), so the
  blockade and the Psyducks together close the early sea routes (see
  "Early Surf Blockers" in `roadmap.md`).

## Mr. Briney's Cottage (`Route104_MrBrineysHouse`)

### No more boat trips (Implemented – Untested)

- **Modified** — Team Aqua stole Mr. Briney's boat when they took
  Peeko, so he no longer sails (the boat trips were to be removed, see
  `roadmap.md`). The first time the player talks to him after rescuing
  Peeko (he is home from Mr. Stone's request, as before), he thanks the
  player and gives a **Macho Brace** (`FLAG_RECEIVED_MACHO_BRACE_FROM_BRINEY`,
  former `FLAG_UNUSED_0x035`), explains it, and says Team Aqua stole his
  boat. Afterwards he only says his boat was stolen. If the bag is full,
  the gift is offered again next time.
- **Boat no longer docked** (Implemented – Untested): the boat by the
  cottage on Route 104 (x 12, y 20) is hidden from the start
  (`FLAG_HIDE_ROUTE_104_MR_BRINEY_BOAT` set at new game and on every
  entry to Route 104 in `Route104_OnTransition`, which also covers old
  saves and the vanilla whiteout script that clears it). Team Aqua uses
  it to block the way to Route 105 (see "Team Aqua boat blockade" in
  "Route 104").
- The sailing scripts (`Route104_MrBrineysHouse_EventScript_SailingIntro`
  and the "Sail…" scripts, the Route 104 boat scene) are still in the
  files but can no longer be reached. The cottage no longer hides the
  Rustboro rival on entry (`Route104_MrBrineysHouse_OnTransition`; it
  hid him once Mr. Stone's request was done, which would now skip the
  rival battle).
- **Consequence**: Dewford Town, Slateport City and the sea routes are
  reached only by Surf, after Norman (see "Petalburg Woods and Deep
  Petalburg Woods"); Surf is given after Norman's Gym (Implemented –
  Untested).

## Rustboro City

### Layout update and tall grass (`RustboroCity`) (Implemented – Untested)

Drawn in Porymap (271 metatiles changed in `data/layouts/RustboroCity/map.bin`,
x 3–35, y 16–54).

- **Tall grass** (new; the city had none): 58 tiles in four patches,
  all walkable and reachable:
  - west of the Devon Corporation yard: x 8–9, y 18–21;
  - east side, by the houses: x 33–34, y 27–29 and y 33–36;
  - west strip next to the flats: x 4–5, y 43–51;
  - south, above the exit: x 21–29, y 51–52.

  Wild encounters in `gRustboroCity` (see `pokemon.md`, "Rustboro City
  (urban encounters)").
- **Buildings and doors moved** (warp indexes unchanged, so the
  interiors' exits still lead to the right door): Cutter's house door
  from (9, 38) to (10, 38), its sign from (12, 38) to (13, 38); the flat
  in the south-west (`RustboroCity_Flat2_1F`) door from (5, 51) to
  (9, 51).
- **NPCs moved**: the boy (`RustboroCity_EventScript_Boy2`) from
  (12, 45) to (11, 41); the little boy and little girl from (24, 51) and
  (25, 51) to (23, 49) and (24, 49), still facing each other.
- **Rival scene adjusted**: the south-west flat now covers (12, 51) and
  (13, 51), which the rival walked through when the player stepped on
  the rival triggers at (12, 53) or (13, 53). In those two cases
  (`RustboroCity_Movement_RivalApproachPlayer0` and `1`) he now walks
  down to row 52 first, then left, and turns to face the player (same
  final tile as before). The other six cases are unchanged.
- Checked: every door, NPC, sign and grass patch can be reached; no
  trigger stands on a blocked tile; the robbery scene still cannot be
  bypassed on the way to the Gym; the Grunt's and the Devon employee's
  escape paths only cross tiles whose look changed (no collision); the
  Scott scenes (y 57–58) are in an unchanged area; the simulated rival
  paths no longer cross blocked tiles.

### Team Aqua robbery before the Gym (`RustboroCity`, `Route116`, `RusturfTunnel`) (Implemented – Untested)

The vanilla order is reversed: the player has to deal with the Team Aqua
robbery of the Devon Corporation before the Rustboro Gym opens.

- **Police** (new; `OBJ_EVENT_GFX_POLICEMAN`, the FRLG police officer
  sprite): three officers stand in Rustboro City from the start of the
  game. **Fixed**: they were invisible in game (they could still be
  talked to), because pokeemerald-expansion only builds the FRLG
  object graphics when `IS_FRLG` is set, so the Emerald build had no
  graphics for `OBJ_EVENT_GFX_POLICEMAN`. The policeman's picture, frame
  table, graphics info and pointer entry were moved out of the
  `#if IS_FRLG` blocks (`src/data/object_events/object_event_graphics.h`,
  `object_event_pic_tables.h`, `object_event_graphics_info.h`,
  `object_event_graphics_info_pointers.h`), so the sprite is built in
  both games. It uses the FRLG NPC blue palette
  (`OBJ_EVENT_PAL_TAG_NPC_BLUE`, `graphics/object_events/palettes/npc_blue.pal`,
  the same colours as the sprite's own palette). **Fixed** (2026-12-10):
  the officers were then drawn all black, because that palette was also
  only built and listed for FRLG; `gObjectEventPal_NpcBlue` and its entry
  in `sObjectEventSpritePalettes` (`src/event_object_movement.c`) were
  moved out of the `#if IS_FRLG` blocks too. Rustboro City is the only non-FRLG map
  that uses an FRLG-only sprite. Officers:
  - at the Gym door (x 27, y 20, facing south): he **blocks the door**
    (the only tile that leads to it). He says the police are on alert
    all over Rustboro because criminal activity has been on the rise
    lately, and the Gym is closed until the city is safe again;
  - next to the Devon Corporation door (x 13, y 16, facing south; the
    door tiles x 11–12, y 15 stay free), on alert because of the rising
    crime, guarding Devon's research;
  - next to the Pokémon School door (x 28, y 35, facing south; the door
    at x 27, y 34 stays free), on alert because of the crime, keeping
    the children safe.

  Before the robbery none of them names Team Aqua (they only mention
  the rising crime).

  Their lines change once the Devon Goods are stolen
  (`FLAG_DEVON_GOODS_STOLEN`; the Gym officer says the thief ran toward
  Route 116) and once they are recovered (`FLAG_RECOVERED_DEVON_GOODS`:
  "return it to the man from Devon"). All three leave when the goods are
  returned to the Devon employee (`FLAG_HIDE_RUSTBORO_CITY_POLICE`, former
  `FLAG_UNUSED_0x032`, set in `RustboroCity_EventScript_ReturnGoods`),
  which opens the Gym. To explain why they leave, the employee now says
  he will tell the police the goods are back so they can stand down,
  before asking the player to come with him
  (`RustboroCity_Text_PleaseComeWithMe`).
- **Robbery**: the vanilla stolen goods scene (the Grunt runs off with
  the Devon Goods, the Devon employee chases him) now plays the first
  time the player walks across x 18–23, y 25 (the top of the central
  street coming from the south, 6 new triggers; they reuse
  `RustboroCity_EventScript_StolenGoodsTrigger0`, since the scene does
  not depend on the trigger) while `VAR_RUSTBORO_CITY_STATE` is 0. The
  original triggers at x 23, y 20–24 (the only way into the Gym's area,
  right next to the Gym) are kept as a fallback: the city can also be
  crossed by the x 7–8 street or the west edge (x 0–2), and a player
  coming that way still sees the scene before reaching the Gym. The
  scene used to start at state 1 (set before
  when Roxanne was beaten; `RustboroCity_Gym_EventScript_RoxanneDefeated`
  no longer changes the variable). The rest of the vanilla chain is
  unchanged: the employee asks for help (state 2–3), the player recovers
  the goods in Rusturf Tunnel (state 4), returns them (state 5, warp to
  Mr. Stone) and Mr. Stone's request follows. Mr. Stone's request now
  comes before Roxanne and sets the variable to **6** (it was 7). The
  rival battle and Scott's challenge at the south exit still come after
  the Stone Badge: beating Roxanne while the variable is 6
  (`RustboroCity_Gym_EventScript_StartRivalBattle`) shows the rival
  (`FLAG_HIDE_RUSTBORO_CITY_RIVAL` cleared, moved here from Mr. Stone's
  scene), sets `VAR_ROUTE104_STATE` to 1 (also moved from Mr. Stone)
  and sets the variable to 7. Between Mr. Stone and Roxanne the south
  exit is open; Mr. Briney no longer sails (see "Mr. Briney's cottage"
  below), so Dewford Town cannot be reached early.
- **Route 116 Grunt** (new): from the robbery, a Team Aqua Grunt
  (`TRAINER_GRUNT_ROUTE_116`, see `trainers.md`) stands directly in
  front of the Rusturf Tunnel entrance: on x 47, y 9, the tile right
  below the tunnel door (x 47, y 8), which is the only tile the door can
  be entered from. He faces south, sight 3 (x 47, y 10–12). After losing he
  says the others inside will deal with the player, walks into the
  tunnel and disappears (`FLAG_HIDE_ROUTE_116_AQUA_GRUNT`, former
  `FLAG_UNUSED_0x033`, set at new game, cleared by the robbery and set
  again after his defeat). Mr. Briney's scene (stepping on x 47, y 9)
  can only play after that.
- **Rusturf Tunnel Grunt** (new): from the robbery, a second Grunt
  (`TRAINER_GRUNT_RUSTURF_TUNNEL_2`) stands in the entrance room from
  Route 116, at x 5, y 7, facing west, sight 2: the player has to cross
  x 4, y 7 to reach the passage north (x 4, y 6), so she cannot be
  avoided. She does not block the path. She leaves together with the
  Grunt holding Peeko, at the end of his scene
  (`FLAG_HIDE_RUSTURF_TUNNEL_AQUA_GRUNT_2`, former `FLAG_UNUSED_0x034`,
  set at new game and cleared by the robbery).
- The Grunt holding Peeko and his scene are vanilla; only his team
  changed (see `trainers.md`).
- Not yet reviewed: whether other NPC lines elsewhere assume the Stone
  Badge comes before the robbery (none found in the Rustboro City, Gym,
  Route 116 and Rusturf Tunnel scripts).

### Gym (`RustboroCity_Gym`) (Implemented – Untested)

The layout redesign is Implemented – Validated (tested in-game); the
trainers and teams are still untested.

- **Added** — two trainers: Picnicker Jade
  (`RustboroCity_Gym_EventScript_Jade`) and Ruin Maniac Slate (Hiker
  sprite, `RustboroCity_Gym_EventScript_Slate`). Teams and the other Gym
  trainers' new teams in `trainers.md`.
- **Modified** — layout redrawn in Porymap
  (`data/layouts/RustboroCity_Gym/map.bin`; same size, 11 × 20, same
  tilesets, entrance warps and statues). The side paths of the vanilla
  Gym were closed: a single corridor now leads from the entrance hall
  up to Roxanne, through two narrow points where two trainers face each
  other. All five trainers are required. Trainer positions
  (x, y, facing, sight):

| Trainer | Position | Facing | Sight | Vanilla position |
|---|---|---|---|---|
| Youngster Josh | (4, 14) | Right | 2 | (5, 13), down |
| Picnicker Jade | (8, 14) | Left | 3 | — (added) |
| Hiker Marc | (6, 13) | Left | 3 | (1, 6), down |
| Ruin Maniac Slate | (2, 8) | Right | 3 | — (added; earlier at (4, 5), left) |
| Youngster Tommy | (8, 8) | Left | 3 | (3, 9), left |

- Route through the Gym: from the entrance hall the player goes up
  column 5 and enters the lower corridor (row 14) at (5, 14), seen by
  both Josh and Jade; then (5, 13), seen by Marc; then up column 5 to
  (5, 8), seen by both Slate and Tommy; then through (5, 7) and (5, 6)
  to Roxanne's room. There is no other way up.
- **Double battles**: when two trainers spot the player at the same
  time and the player has at least two usable Pokémon, the game starts
  a double battle against both (`TrySecondTrainerApproach` in
  `src/trainer_see.c`); with only one usable Pokémon, the trainers
  battle one at a time. So with two or more Pokémon, Josh and Jade at
  (5, 14) and Slate and Tommy at (5, 8) are fought as two double
  battles. Kept on purpose.

### Rival battle, south exit (`RustboroCity`) (Implemented – Untested)

- **Modified** — the rival now appears only after the Stone Badge
  (before, after Mr. Stone's request; see "Team Aqua robbery before the
  Gym"). The battle is mandatory. The rival still waits at the vanilla spot (x 16, y 50,
  visible from `VAR_RUSTBORO_CITY_STATE` 7) and still comes to the
  player when the player walks past on row 53 (x 12–19). The Yes/No
  question was removed: the rival goes straight to the battle.
- `VAR_RUSTBORO_CITY_STATE` is set to 8 only after the rival is defeated
  (it was set on the first meeting), so the row 53 triggers keep
  stopping the player until the battle is won. A loss is a normal
  whiteout; the rival is waiting again afterwards.
- Texts: the first-meeting lines end with "Let's have a little battle!"
  (May) and "Let's have a battle to test how far you've progressed!"
  (Brendan); the later lines (`RustboroCity_Text_MayWantToBattle`,
  `RustboroCity_Text_BrendanWantToBattle`) are now rematch lines. The
  "decline" texts were removed. Teams in `trainers.md`.
- After the win (`RustboroCity_EventScript_DefeatedRival`), Scott and
  Tucker appear at the south exit (see below).

### Scott's Battle Dome challenge (`RustboroCity`) (Implemented – Untested)

- **Added** — after the rival battle, Scott and Tucker (Dome Ace of the
  Battle Frontier, "scouting" with weaker Pokémon) stand at the south
  exit: Scott at (15, 58), Tucker at (16, 58), facing north. They are
  hidden by `FLAG_HIDE_RUSTBORO_CITY_SCOTT_CHALLENGE` (set at new game,
  cleared when the rival is defeated).
- **Blocking**: eight triggers on row 57 (x 12–19), active while
  `VAR_RUSTBORO_SCOTT_CHALLENGE_STATE` is 1, stop the player. The player
  then walks along row 57 to stand right in front of Scott (x 15, coming
  from x 12–14) or Tucker (x 16, coming from x 17–19) and faces south,
  so the scene is not played from a distance. The first
  time, Scott greets the player (they met in Petalburg City, where he
  did not ask the player's name; he asks it here), introduces
  Tucker and explains the challenge
  (`FLAG_RUSTBORO_SCOTT_CHALLENGE_EXPLAINED`). Then he asks if the
  player is ready; "No" makes the player step back north (to row 56).
  Talking to Scott or Tucker runs the same script. The south exit (to
  Rustboro Pond and Route 104) stays closed until the challenge is
  done. The pocket east of the trees (x 21–33, rows 55–58) can only be
  reached from the south, so it is not a way around.
- **The challenge**: three battles against Tucker, in order
  (`VAR_RUSTBORO_SCOTT_CHALLENGE_ROUND`, 0–3 battles won). Before each
  battle Scott heals the party (`Common_EventScript_OutOfCenterPartyHeal`),
  Tucker names his two Pokémon one at a time while a box shows each
  one's front picture (`showmonpic`), and the player chooses one or two
  Pokémon in the party menu (`choosepartyforbattle 2`; cancelling goes
  back to the "ready?" question). Only the chosen Pokémon battle;
  afterwards they are written back to the party (experience, levels and
  evolutions are kept) using the same steps as the Battle Frontier multi
  battles. Teams in `trainers.md`.
- **Losing**: no whiteout (`trainerbattle_earlyrival` with
  `RIVAL_BATTLE_HEAL_AFTER`): the party is healed, Scott encourages the
  player and offers to retry the same battle at once; "No" steps the
  player back, and the battles already won are kept. Because
  `trainerbattle_earlyrival` sets the trainer flag even after a loss,
  each round runs `cleartrainerflag` on its Tucker trainer right before
  the battle, so a retry (at once or later) always starts the battle.
- **Reward**: after the third win, Tucker and Scott congratulate the
  player and Scott gives **TM100 Low Sweep**. Then they leave
  (`FLAG_HIDE_RUSTBORO_CITY_SCOTT_CHALLENGE` set,
  `VAR_RUSTBORO_SCOTT_CHALLENGE_STATE` 2). If the TM could not be given
  (full pocket), the reward is given the next time the player talks to
  them.
- Not a real Battle Dome: no level limits, no tournament, the player is
  not limited to three Pokémon; only "see the two foes, pick two" is
  simulated.

### Scott's Battle Palace challenge (`RustboroCity`) (Implemented – Untested)

- **Added** — after Norman's Gym (the Balance Badge), Scott and Spenser
  (Palace Maven of the Battle Frontier, "scouting" with weaker Pokémon)
  stand on the road at the north exit to Route 115: Scott at (21, 2),
  Spenser at (22, 2), facing south. They are hidden by
  `FLAG_HIDE_RUSTBORO_CITY_SCOTT_PALACE` (set at new game, cleared by
  Norman's victory script in `PetalburgCity_Gym`, which also sets
  `VAR_RUSTBORO_SCOTT_CHALLENGE_STATE` to 3). Before Norman's Gym nothing
  blocks the north exit, by design: the player is expected to need Surf
  (from Norman) to get far on Route 115 (not verified on the map).
- **Blocking**: five triggers on row 3 (x 19–23, the whole width of the
  road; the only way north on foot), active while
  `VAR_RUSTBORO_SCOTT_CHALLENGE_STATE` is 3. The player walks along
  row 3 to stand in front of Scott (x 21, from x 19–20) or Spenser
  (x 22, from x 23) and faces north. The first time, Scott congratulates
  the player on beating Norman, introduces Spenser, Spenser explains the
  Battle Palace and Scott explains the rules
  (`FLAG_RUSTBORO_SCOTT_PALACE_EXPLAINED`). "No" to the "ready?"
  question makes the player step back south (to row 4). Talking to Scott
  or Spenser runs the same script. The west strip of water along the
  north edge (x 2–9) also touches Route 115, but it cannot be reached
  from Rustboro City, even with Surf (checked on the collision map).
- **The challenge**: one battle against Spenser
  (`TRAINER_SPENSER_RUSTBORO`). Scott heals the party, then the player
  chooses three Pokémon in the party menu (`choosepartyforbattle 3`;
  cancelling goes back to the "ready?" question). Spenser's team is not
  shown beforehand. The battle is a **Battle Palace style battle**: the
  script sets `FLAG_PALACE_STYLE_BATTLE` right before it and clears it
  right after, and while it is set each Pokémon (the player's and
  Spenser's) picks its own move according to its Nature (see
  `gameplay.md`). The action menu stays: the player still chooses FIGHT
  (the move is then picked automatically) or switches Pokémon. The
  chosen Pokémon are written back to the party afterwards (experience,
  levels and evolutions kept), with the same steps as Tucker's challenge.
- **Losing**: no whiteout (`trainerbattle_earlyrival` with
  `RIVAL_BATTLE_HEAL_AFTER`): the party is healed, Scott encourages the
  player and offers a retry at once; "No" steps the player back. The
  trainer flag is cleared before each attempt, as for Tucker.
- **Reward**: after the win (`VAR_RUSTBORO_SCOTT_CHALLENGE_ROUND` 4),
  Spenser invites the player to the Battle Palace and Scott gives
  **TM75 Swords Dance**. Then they leave
  (`FLAG_HIDE_RUSTBORO_CITY_SCOTT_PALACE` set,
  `VAR_RUSTBORO_SCOTT_CHALLENGE_STATE` 4) and the road north is free. If
  the TM could not be given (full pocket), the reward is given the next
  time the player talks to them.
- Not a real Battle Palace: no level limits, no streak, the player still
  controls switching; only the move selection by Nature is used.

### Devon Corporation 3F, Mr. Stone (`RustboroCity_DevonCorp_3F`) (Implemented – Untested)

- **Modified** — when Mr. Stone asks the player to deliver the letter to
  Steven, he gives TM54 False Swipe instead of the PokéNav, and explains
  it (the PokéNav now comes from Mom). `FLAG_RECEIVED_POKENAV` is still
  set here, because other scripts use it to mark this point of the story.
- **Modified** — after the letter is delivered, he gives TM66 Payback
  instead of the Exp. Share ("my way of paying you back").
  `FLAG_RECEIVED_EXP_SHARE` still marks this reward (it also unlocks his
  fourth Match Call line).
- **Removed** — the Devon scientist scene outside the building, which
  added Match Call to the PokéNav and opened the PokéNav tutorial (Match
  Call now comes from Mom, see "Littleroot Town"). Mr. Stone's scene now
  sets `VAR_RUSTBORO_CITY_STATE` to 6, which now means "request done,
  Gym not yet beaten"; Roxanne's victory sets it to 7 (the rival battle
  at the south exit), shows the rival and sets `VAR_ROUTE104_STATE` to 1
  (see "Team Aqua robbery before the Gym"). Removed from `data/maps/RustboroCity/`: the scientist
  object (`LOCALID_RUSTBORO_SCIENTIST`), the `OnFrame` trigger, the
  state 6 code in `OnTransition`, the scene script with its movements
  and its four texts. `FLAG_HIDE_RUSTBORO_CITY_SCIENTIST` is still set
  at new game but no longer used.

## Route 115

### Secret Base entrances replaced and Cut trees (Implemented – Untested)

- **Former Secret Base entrances** replaced in Porymap by the user
  (2026-12-11; `data/layouts/Route115/map.bin`): the seven brown cave
  spots (23, 8), (26, 15), (21, 18), (25, 24), (32, 39), (32, 46) and
  (32, 6) became rock-cliff metatiles `0x265`/`0x264` (`(32, 6)`, missed
  in Porymap, was set to `0x265` by hand); the yellow and red cave spots
  (8, 30) and (20, 53) became cliff metatile `0x07C`; the tree spot at
  (7–8, 19–20) became trees and grass, leaving (7, 19) and (7, 20) as
  walkable grass next to (7, 21). Collision and elevation follow the
  surrounding tiles. No Secret Base spot is left on Route 115.
- **Cut trees** (`OBJ_EVENT_GFX_CUTTABLE_TREE`, `EventScript_CutTree`,
  come back after leaving the map), in the north forest, each on a
  one-tile corridor with another way around:

| Position | Flag | Effect |
|---|---|---|
| (13, 10) | `FLAG_TEMP_12` | Shortcut north to the Berry trees, Alix and Helene; without Cut, through the tall grass to the west |
| (17, 18) | `FLAG_TEMP_13` | East corridor to Koichi and the stairs up the mountain; without Cut, through the middle corridor |
| (13, 27) | `FLAG_TEMP_14` | East corridor at the south entrance of the forest; without Cut, through the west corridor |

- Trainers of the north forest reworked (see "Route 115" in
  `trainers.md`); wild levels lowered to Lv. 17–20 (see "Route 115 day
  and night tables" in `pokemon.md`).

## Route 116

### Porymap redraw, Rock Climb test wall and Revive (Implemented – Untested)

- **Layout** redrawn in Porymap (84 metatiles changed in
  `data/layouts/Route116/map.bin`, x 4–79), mostly in the west part
  (x 4–36). The four former Secret Base entrances (71, 4), (79, 11),
  (56, 6) and (55, 15) were replaced. The east part reached from Rusturf
  Tunnel's east exit and the Terra Cave entrances is unchanged.
- **Tall grass added** (2026-12-10): 16 plain ground tiles around Hiker
  Devan became tall grass (metatile 0x00D, same collision and elevation):
  (20, 14), (21, 15), (18–20, 16), (15–16, 17), (20–21, 17), (18, 18),
  (20–21, 18), (13, 19), (15–16, 19) and (19, 19). They use the existing
  Route 116 grass table.
- **Rock Climb wall** (for testing): one Rock Climb tile at (54, 8)
  (metatile 0x1A1, behavior `MB_ROCK_CLIMB`), climbed from (54, 9). It
  leads to a new platform at x 53–56, y 7 (elevation 5), which can only
  be reached by Rock Climb. Rock Climb is a field move
  (`OW_ROCK_CLIMB_FIELD_MOVE = TRUE`) unlocked by the Dewford Gym badge
  (`src/field_move.c`), so the platform is for later in the game.
- **Revive** (added) at (56, 7), the east end of the platform, away
  from the landing tile (54, 7) (`Common_EventScript_FindItem`,
  `FLAG_ITEM_ROUTE_116_REVIVE`, 0x496, former `FLAG_UNUSED_0x496`;
  object elevation 5, as the platform).
- **Objects moved** (teams in `trainers.md`):

| Object | Before | Now |
|---|---|---|
| Youngster Joey | (12, 7), facing up and right | (22, 3), facing left, sight 3 (the nook with the four Berry trees; was (3, 11), rotating clockwise, before 2026-12-10) |
| Bug Catcher Jose | (13, 17), rotating | (36, 13), facing down, sight 3 (was 2 before 2026-12-10) |
| Lass Janice | (26, 6), facing right | (11, 9), facing up, sight 5 (was 2 before 2026-12-10) |
| School Kid Karen | (22, 16), facing down and up | (22, 19), facing up, sight 5 (was 3 before 2026-12-10) |
| Lady Sarah | (33, 8) | (12, 19), facing up, sight 4 (was 1 before 2026-12-10) |
| Rich Boy Dawson | (33, 5) | (15, 4), facing down, sight 4 (was 2 before 2026-12-10) |
| Youngster Johnson | (36, 22), facing down and right | (22, 13), facing down, sight 5 |
| Hiker Devan | (42, 13) | (18, 17), facing left, sight 5 (was (18, 16) before 2026-12-10) |
| Ether (item) | (19, 6) | (25, 4) |
| Potion (item) | (34, 7) | (14, 2) |
| Cut trees | (21, 6), (32, 10), (28, 11) | (25, 5), (28, 5), (16, 2) |

- **Double battles** (intentional): two pairs of trainers now see the same tiles, so
  with at least two usable Pokémon they battle together: Jose (36, 13)
  and Clark (36, 17) on (36, 14)–(36, 16); Karen (22, 19) and Johnson
  (22, 13) on (22, 14)–(22, 18) (since the sight changes of 2026-12-10;
  no other trainers share sight tiles).
- Checked: every trainer, NPC, sign and item can be reached; the Ether
  (25, 4), the Potion (14, 2) and the Super Potion (22, 9) need Cut
  (Stone Badge), so they are picked up when coming back after Roxanne.

## Granite Cave

### 1F Hiker (`GraniteCave_1F`)

- **Modified** — gives **TM70 Flash** instead of HM05 Flash. His
  explanation no longer calls it a hidden move and says no Gym Badge is
  needed to use it. Uses the same flag as before
  (`FLAG_RECEIVED_HM_FLASH`).

## Battle Frontier

### Scott's House (`BattleFrontier_ScottsHouse`)

- **Modified** — Scott's rewards for Battle Tower win streaks (singles,
  Level 50 or Open Level) are items instead of decorations:
  - 50 wins in a row: **Pearl String** (was the Silver Shield).
  - 100 wins in a row: **Big Nugget** (was the Gold Shield).
- His dialogue is unchanged (it does not name the reward). If the bag is
  full, he asks the player to come back later, as before. The flags
  `FLAG_RECEIVED_SILVER_SHIELD` and `FLAG_RECEIVED_GOLD_SHIELD` are still
  used.
- Before this change, the Pearl String had no source in Hoenn; the Big
  Nugget could only be found with the Pickup ability (Pokémon at level
  21 or higher, `sPickupTable` in `src/battle_script_commands.c`).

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
