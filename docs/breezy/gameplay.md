# Gameplay

Engine-side reference for the gameplay changes: configuration that differs
from pokeemerald-expansion, the systems written for the project, and the
rules to follow when touching them. What the player sees is summarised in
`changelog.md`; fishing and encounters are in `pokemon.md`, trainer battle
rules in `trainers.md`, shops and places in `world.md`. Many code changes
carry a `Breezy Emerald:` comment.

## Configuration

Values that differ from the pokeemerald-expansion defaults.

| Config | Value | Effect |
|---|---|---|
| `B_NO_BAG_AGAINST_TRAINERS` (battle.h) | `TRUE` | No Bag in trainer battles (new; skipped in test builds) |
| `B_NO_TRAINER_ITEMS` (battle.h) | `TRUE` | Trainers never use bag items; `Items:` lines ignored (new; skipped in test builds) |
| `B_FORCE_SET_STYLE` (battle.h) | `TRUE` | Set battle style always (new) |
| `B_DYNAMAX_ENABLED`, `B_TERA_ENABLED` (battle.h) | `FALSE` | Nobody can Dynamax or Terastallize, AI included (new) |
| `B_OVERWORLD_FOG` (battle.h) | `GEN_3` | Map fog has no battle effect |
| `B_WAIT_TIME_MULTIPLIER` (battle.h) | `8` | Battle message pauses halved |
| `B_INSTANT_WEATHER_INDICATORS` (battle.h) | `TRUE` | Weather indicator does not slide in |
| `B_SHOW_TYPES` (battle.h) | `SHOW_TYPES_SEEN` | Type icons in battle for seen species |
| `B_APPLY_DNS_TO_BACKGROUND`, `B_APPLY_DNS_TO_SPRITES`, `B_BLEND_UI_EDGES` (battle.h) | `TRUE` | Day/night tint in battles on maps with natural light (new) |
| `B_SPRITE_BLEND_LEVEL` (battle.h) | `100` | Strength of the battle sprite tint (new) |
| `P_CAN_FORGET_HIDDEN_MOVE` (pokemon.h) | `TRUE` | HMs can be replaced |
| `P_TRADE_EVO_LEVEL` (pokemon.h) | `36` | Trade evolutions also at level 36 (new) |
| `P_HIDE_UNSEEN_LATER_GEN_ENTRIES` (pokemon.h) | `TRUE` | National Pokédex hides unseen entries after #721 (new) |
| `P_GEN_7/8/9_POKEMON`, `P_REGIONAL_FORMS`, `P_GIGANTAMAX_FORMS`, `P_TERA_FORMS` (species_enabled.h) | `FALSE` | Generations I–VI only (see `pokemon.md`) |
| `P_SUMMARY_SCREEN_MOVE_RELEARNER` (summary_screen.h) | `FALSE` | Only the Fallarbor NPC relearns moves |
| `I_REUSABLE_TMS` (item.h) | `TRUE` | TMs are not consumed |
| `I_USE_EVO_HELD_ITEMS_FROM_BAG` (item.h) | `TRUE` | Held-item evolutions by using the item |
| `I_KEY_ESCAPE_ROPE` (item.h) | `GEN_7` | Consumable Escape Rope (¥550 set in `src/data/items.h`) |
| `I_FISHING_MINIGAME` (fishing.h) | `GEN_2` | No fishing reaction minigame |
| `I_FISHING_CUSTOM_BITE_ODDS` (fishing.h) | `TRUE` | Bite chances 50 / 75 / 100% by rod level (new) |
| `OW_SHOW_ITEM_DESCRIPTIONS` (overworld.h) | `OW_ITEM_DESCRIPTIONS_FIRST_TIME` | Item icon, and description the first time |
| `OW_ROCK_CLIMB_FIELD_MOVE` (overworld.h) | `TRUE` | Rock Climb field move, Knuckle Badge (`src/field_move.c`) |
| `OW_SECRET_POWER_FIELD_MOVE` (overworld.h) | `FALSE` | No Secret Bases |
| `OW_FOLLOWERS_ENABLED` (overworld.h) | `TRUE` | Following Pokémon |
| `OW_MON_WANDER_WALK` (overworld.h) | `FALSE` | Wandering Pokémon objects stand still between steps |
| `OW_POISON_DAMAGE` (overworld.h) | `GEN_4` | Overworld poison stops at 1 HP |
| `OW_TIME_OF_DAY_ENCOUNTERS` (overworld.h) | `TRUE` | Day and night encounter tables |
| `WE_FEEBAS_SPOTS` (wild_encounter.h) | `FALSE` | No Route 119 Feebas tiles (new) |
| `SKIP_SAVE_CONFIRMATION` (save.h) | `TRUE` | One save question; the warning for a different game file is kept |
| `DEXNAV_ENABLED` (dexnav.h) | `TRUE` | DexNav |
| `USE_DEXNAV_SEARCH_LEVELS` (dexnav.h) | `FALSE` | Fixed chances: egg move 25%, Hidden Ability 8%, IV stars 12 / 8 / 3% |
| `DEXNAV_TIMEOUT` (dexnav.h) | `60` | Search lasts 60 seconds |
| `DEXNAV_REQUIRE_CREEPING`, `DEXNAV_MONS_CAN_MOVE` (dexnav.h) | `FALSE` | No creeping needed; Pokémon do not move in caves or on water (new) |
| `DEXNAV_RARE_LEVEL_BONUS` (dexnav.h) | `5` | Rare DexNav level bonus +5 instead of +10 (new) |
| `SECRET_BASES_COUNT` | `1` | Secret Base save data reduced |
| `BW_SUMMARY_SCREEN` (`include/bw_summary_screen.h`) | `TRUE` | Black/White summary screen; `BW_IV_EV_PRECISE`, friendship heart on, Tera type off |

`include/config/test.h` sets `B_DYNAMAX_ENABLED` and `B_TERA_ENABLED` to
`TRUE`, and the test build enables every species, so the engine tests
still run.

## Custom Systems

Systems written or changed for the project, with their main code.

- **Obedience by badge count**: 10 + 10 per badge owned, all obey with
  eight (`GetAttackerObedienceForAction()`, `src/battle_util.c`).
- **AI use of stat-lowering moves**: no bonus when the stat is already
  lowered or the AI can KO in one or two hits (`IncreaseStatDownScore`,
  `src/battle_ai_util.c`).
- **Battle Palace style battles**: `FLAG_PALACE_STYLE_BATTLE` (alias of
  `FLAG_TEMP_10`) set by a script right before a trainer battle makes
  `IsPalaceStyleBattle()` true: Nature-based move choice without the other
  Battle Frontier rules. Trainer battles only.
- **Battle Arena style battles**: `FLAG_ARENA_STYLE_BATTLE` (alias of
  `FLAG_TEMP_F`) set by a script right before a trainer battle makes
  `IsArenaStyleBattle()` true (`src/battle_main.c`): one-on-one in the
  chosen order, no switching (moves, items and abilities that switch
  fail), and the referee's judgment after three turns (Mind, Skill,
  Body; the loser faints). The other Battle Frontier rules (no
  experience, Frontier trainer data, Frontier battle end) are not
  applied. Every former `BATTLE_TYPE_ARENA` check uses the helper; in
  battle scripts, `jumpifarenastylebattle`. Trainer battles only.
- **Early rival battles**: only `RIVAL_BATTLE_TUTORIAL` exactly marks the
  tutorial battle (`BattleSetup_StartTrainerBattle`, `src/battle_setup.c`).
- **Day/night tint in battles**: `TimeMixBattleBgPalette()`,
  `TimeMixBattleHealthboxPalette()`, `TimeMixBattleSpritePalette()`
  (`src/palette.c`); tagged palettes are tinted only when freshly loaded.
- **BW-style summary screen**: `src/bw_summary_screen.c`, opened by
  `ShowPokemonSummaryScreen()`. The original screen is kept only for the
  Bring X Pick Y enemy team sheet (`SUMMARY_MODE_BXPY`). In the EV view of
  the skills page, `ShowEvTotal()` replaces the EXP rows with the EV total
  out of `MAX_TOTAL_EVS` (510), the "EVS" labels (tiles 0x109–0x10F and 0x119 of
  `graphics/summary_screen/bw/tiles.png`) and an orange EV bar (BG palette 9).
- **Party screen**: background and slot art in `graphics/party_menu/bg.png`
  and the `slot_*.bin` tilemaps (box state colours in its palettes 3–10).
  Cancel and Confirm are no longer cursor positions: the cursor wraps
  around the party, B cancels and, in `PARTY_MENU_TYPE_CHOOSE_NUMBER`,
  START runs the confirm check (`Task_HandleChooseMonInput()`,
  `src/party_menu.c`). `CreateButtonHintWindow()` draws the B CANCEL and
  START CONFIRM hints; none where B cannot cancel (send-out after a
  faint, showcase). The default message box is 20 tiles wide instead of
  21 to make room (`sDefaultPartyMsgWindowTemplate`), and the "Do what
  with this Pokémon?" box 20 instead of 16, up to the action menu. Party menu windows
  use their own frame (`graphics/party_menu/window_frame.png`,
  `LoadPartyMenuWindowFrame()`) and grey text colours, not the frame
  chosen in the options; the short prompts (`DisplayPartyMenuStdMessage()`)
  and the action menus (`DisplaySelectionWindow()`) use
  `FONT_SMALL_NARROWER`, like the hints; the action menu is as narrow as
  its longest option, but never narrower than the hints panel.
- **TM list**: TM01–TM300 (`FOREACH_TM`, `include/constants/tms_hms.h`;
  list in `moves.md`); HM05 is Rock Climb, Flash is TM70 with no badge.
  TM93–TM300 have no item description: `GetItemDescription()`
  (`src/item.c`) shows the move's, rewrapped. The ROM header's 8-bit
  `bagCountTMHMs` holds 255 (`src/rom_header_gf.c`).
- **Dive protection**: underwater, the only party Pokémon that knows Dive
  cannot forget it (`CannotForgetMove()`, `src/pokemon.c`).
- **Move Tutors and Move Reminder prices**: `price` argument of the
  `move_tutor` macro (`MOVE_TUTOR_PRICE` = ¥250,
  `data/scripts/move_tutors.inc`); the Move Reminder costs ¥500.
- **Bag**: pockets Items 110, Medicine 40, Poké Balls 30, TMs & HMs 308,
  Berries 70, Key Items 50 (`enum BagCounts`). `POCKET_MEDICINE` has a case
  in `data/scripts/obtain_item.inc` (`STDSTRING_MEDICINE`). Items, Medicine
  and Poké Balls are auto-sorted (`UpdatePocketItemList()`,
  `src/item_menu.c`).
- **Registered item list**: up to 10 key items with SELECT + L/R shortcuts
  (`src/registered_items.c`; saved in SaveBlock3).
- **Single Bike**: `ITEM_BICYCLE`; L switches modes (`TrySwitchBikeMode()`,
  `src/bike.c`); the mode is `FLAG_BIKE_ACRO_MODE` (0x3A).
- **Single Fishing Rod**: rod level from `GetFishingRodLevel()`
  (`src/item_use.c`), slot group from `ChooseFishingRodGroup()`
  (`src/wild_encounter.c`); see `pokemon.md`.
- **Poké Mart items by badge count**: `ShopCriteria_BadgeCount()` and
  `sMartBadgeRequirements` (`src/shop_criteria.c`); common stock in the
  `breezy_mart_balls` and `breezy_mart_items` macros
  (`asm/macros/event.inc`). Tiers and special items in the world viewer.
- **"Can Learn" and automatic field moves**: `MonCanLearnFieldMove()`,
  `GetFieldMoveUserPartySlot()` (`src/field_move.c`),
  `TryStartAutoFieldMoveScript()` (`src/field_control_avatar.c`) and the
  `*Auto` scripts (`data/scripts/field_move_scripts.inc`, `surf.inc`).
  HM moves only; Dive is not automatic.
- **Options**: AUTO-RUN replaces SOUND (sound always stereo) and FIELD
  MOVES (AUTO/ASK) replaces BATTLE STYLE; spare bits `optionsAutoRun` and
  `optionsFieldMovesAsk` in SaveBlock2. Text speed offers only FAST and
  INSTANT, INSTANT by default (`src/option_menu.c`, `src/new_game.c`).
- **Smaller menu font**: `MENU_FONT` and `MENU_FONT_NARROW`
  (`include/menu.h`); START menu rows 14 pixels (`START_MENU_ROW_HEIGHT`).
- **Continue screen**: `src/continue_menu.c`, used when the save is valid
  (`InitMainMenu()`, `src/main_menu.c`).
- **Quick Pokémon Center healing**: `Common_EventScript_PkmnCenterNurse`
  (`data/scripts/pkmn_center_nurse.inc`).
- **DexNav**: given with the Pokédex (`DN_FLAG_DEXNAV_GET`); R in the GUI
  unregisters a species. The info panel (`src/dexnav.c`, background in
  `graphics/dexnav/gui_tiles.png`) shows species, type and EV yield (it
  replaces the search level), then the Hidden Ability, always, and the
  held items with their chances, counted from the same roll the search
  uses (`DexNavPickHeldItem()`). The Hidden row and the SEARCH button
  were removed; an "A SEARCH" prompt in the top bar replaces the map name.
  No Match Call starts during a search (`IsDexNavSearchActive()` in
  `TryStartMatchCall()`), and Repel and Lure steps pause
  (`UpdateRepelCounter()`), so neither can interrupt it.
- **Ledge landing check**: the player does not jump a ledge when an
  object stands on the landing tile (`CheckForObjectEventCollision()`,
  `src/field_player_avatar.c`); the player bumps instead. While surfing,
  ledges are never jumped and block like a wall (a ledge next to water,
  as on the Route 102 pond, dropped the player on land still surfing).
- **National Pokédex**: `HasAllMons()` skips numbers with no enabled
  species, so it can be completed.
- **Time-of-Day Wild Encounters**: two periods (`GetEncounterPeriod`,
  `src/wild_encounter.c`): day 06:00–19:00 uses tables without a suffix,
  night 19:00–06:00 tables ending in `_Night`, falling back to the day
  table.
- **Day/night cycle**: real-time clock only (`OW_USE_FAKE_RTC = FALSE`);
  no wall clock setting, a new game starts with no time offset.
- **Night lighting effects**: expansion system (`docs/tutorials/dns.md`):
  `.pla` files for glowing windows, `swapPalettes` in
  `src/data/tilesets/headers.h`, and `OBJ_EVENT_GFX_LIGHT_SPRITE` objects
  in each map.
- **Deep Petalburg Woods shade and fog**: on that map only, colours are
  scaled after the shade and the time-of-day tint (`IsDeepShadeActive`,
  `DEEP_SHADE_BRIGHTNESS`, `src/field_weather.c`), and `WEATHER_SHADE`
  also shows the horizontal fog sprites (`Shade_*` in
  `src/field_weather_effect.c`).
- **Removed items**: Max Mushrooms, Balm Mushroom, Bottle Caps, EV
  feathers, Ability Capsule and Patch, Mints, Exp. Candies, Dynamax Candy,
  Relics, Pretty Feather, Mulch and the Mulch system, Apricorns, Gems,
  Linking Cord, other regions' specialties, Oval, Catching and Exp.
  Charms, Poké Radar, Mochi, Legends: Arceus items, sell-only items,
  Glimmering Charm, Max Honey, non-Emerald Poké Balls (ball types kept
  with `ITEM_NONE`), Mail and the Mail system, Z, Tera and Dynamax items.
  Item IDs have no gaps (1–869); the held item field is 11 bits.

## Fixed pokeemerald-expansion Bugs

Bugs of pokeemerald-expansion itself, fixed here and not reported to the
project; the first two were still in its `master` and `upcoming` branches
after version 1.18.1.

- **DexNav duplicate egg move**: the egg move given to a DexNav Pokémon
  could be a move it already knew, so it had the same move twice. Fix:
  `GetRandomEggMove()` (`src/dexnav.c`) picks only among egg moves the
  Pokémon does not know, and gives none if there is no such move.
- **Battle freeze after replacing a fainted Pokémon**: with
  `B_ANIMATE_MON_AFTER_KO`, the opponent's KO animation raises
  `battlerKOAnimsRunning`; if the party menu opens before it ends, the menu
  resets all tasks, the counter never returns to 0 and the next
  `waitanimation` (the first move of the next turn) waits forever. Fix:
  `ReshowBattleScreenAfterMenu()` (`src/reshow_battle_screen.c`) sets the
  counter to 0.
- **No experience from the second trainer in two-trainer battles**: the
  bits of opponent Pokémon that already gave experience
  (`gBattleStruct->givenExpMons[2]`) were indexed by
  `GetBattlerTrainer() & BIT_FLANK`, which is 2 for the second trainer
  (`B_TRAINER_OPPONENT_B`, 3): its bits were written past the array, into
  `expSentInMons` (the player's Pokémon sent in). When one of its Pokémon
  fainted, it was skipped if the bit of its party slot happened to be set
  there, so it gave no experience. Fix: `givenExpMons` has one entry per
  trainer (`MAX_BATTLE_TRAINERS`) and is indexed by `GetBattlerTrainer()`
  (`include/battle.h`, `src/battle_main.c`, `src/battle_script_commands.c`,
  `src/battle_util.c`). This one was checked in the `upcoming` branch on
  2026-12-15 (the `master` branch has different code there, not checked).
  Regression test: "Each opposing trainer has its own given-exp entry in a
  two-trainer battle" (`test/battle/exp.c`) checks that both opposing
  trainers' indexes fit in `givenExpMons`; it fails with the old array.
  Test battles against trainers never give experience (they run as
  recorded link battles), so the experience itself is not checked there.

## Maintenance Rules

- **Rock Climb walls** (General tileset): `0x036` RockBase, `0x037`
  GrassBase, `0x1A1` TallTop, `0x1A9` TallBase
  (`METATILE_General_RockClimb_*`). Every wall tile must be impassable,
  and the tile after each end must be walkable and free of objects: the
  player jumps one tile past the wall and the code does not check it.
  `0x1B1` is free for another variant.
- **In-place fades**: a script that fades out and back in on the same map
  uses `fadescreenswapbuffers`; `fadescreen` applies the time-of-day tint
  twice.
- **FRLG police sprite**: `OBJ_EVENT_GFX_POLICEMAN` and the NPC blue
  palette are built outside the `#if IS_FRLG` blocks (object event
  graphics files and `sObjectEventSpritePalettes`), for Rustboro City.
- **Side forest entrances** (Rustboro tileset): `0x35E`/`0x35F` side
  entrance (east/west arrow warp), `0x360` dark floor beyond it,
  `0x361`/`0x362` light exit (west/east arrow warp).
- **Rocky Canyon metatiles** (Fortree tileset, `0x318`–`0x325`): built
  from General graphics. `0x31D` is the mountain ground `0x071` with
  `MB_CAVE`, and `0x322`/`0x31E` are the pebble grounds `0x076`/`0x077`
  with `MB_CAVE`; on these tiles land encounters happen without grass.
  `0x320` (NW), `0x323` (N), `0x325` (NE), `0x321` (W), `0x31C` (E),
  `0x324` (SW) and `0x31F` (SE) are the mountain edges `0x068`–`0x07A`
  over the rock ground instead of grass, and `0x318`–`0x31B` are the
  boulder `0x093`/`0x094`/`0x09B`/`0x09C` over sand (`0x121`). Existing
  Fortree metatiles are unchanged.
- **Secret Base entrance metatiles**: in `sSecretBaseEntranceMetatiles`
  the tree and the red and yellow caves open into their own closed
  metatile, because their open metatiles are now Rock Climb walls.
- **Night palettes**: a `.pla` change alone does not rebuild the palette:
  touch the `.pal` file or do a clean build.
- **Unobtainable on purpose**: never give a source to the Mega Stones of
  non-legendary Pokémon, the evolution and form items of Generation VII–IX
  species, the Galar fossils or the Galarica items. The modern competitive
  held items (Ability Shield, Clear Amulet, Covert Cloak, Loaded Dice,
  Mirror Herb, Punching Glove, Fairy Feather, Berserk Gene) may be given
  later. Mega Evolution needs `ITEM_MEGA_RING`, which nothing gives yet
  (design in `roadmap.md`).
- **Save layout**: the Bag sizes, the Medicine pocket, the TM list, the
  registered item list, the seen-item flags and the item renumbering
  changed the save layout; saves from earlier builds are not supported.
  The DexNav without search levels, the new options and
  `FLAG_FOLLOWERS_DISABLED` (0x39) use spare space.
- **Reused flags and vars**: `FLAG_FOLLOWERS_DISABLED` 0x39 (story scenes
  that need no follower; unused so far), `FLAG_BIKE_ACRO_MODE` 0x3A,
  `FLAG_PALACE_STYLE_BATTLE` = `FLAG_TEMP_10`, `FLAG_ARENA_STYLE_BATTLE` =
  `FLAG_TEMP_F`, and the DexNav's
  `FLAG_UNUSED_0x881`, `0x863`, `0x883`, `VAR_UNUSED_0x40FE`, `0x40FF`.
