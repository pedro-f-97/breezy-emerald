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
| `B_AFFECTION_MECHANICS` (battle.h) | `FALSE` | High friendship gives no battle bonus and no extra experience |
| `B_DYNAMAX_ENABLED`, `B_TERA_ENABLED` (battle.h) | `FALSE` | Nobody can Dynamax or Terastallize, AI included (new) |
| `B_OVERWORLD_FOG` (battle.h) | `GEN_3` | Map fog has no battle effect |
| `B_OVERWORLD_WEATHER_OVERRIDE` (battle.h) | `GEN_8` | Moves and abilities can replace the map's weather in battle for their normal duration |
| `B_WAIT_TIME_MULTIPLIER` (battle.h) | `8` | Battle message pauses halved |
| `B_INSTANT_WEATHER_INDICATORS` (battle.h) | `TRUE` | Weather indicator does not slide in |
| `B_SHOW_TYPES` (battle.h) | `SHOW_TYPES_SEEN` | Type icons in battle for seen species |
| `B_APPLY_DNS_TO_BACKGROUND`, `B_APPLY_DNS_TO_SPRITES` (battle.h) | `TRUE` | Day/night tint in battles on maps with natural light (new) |
| `B_SPRITE_BLEND_LEVEL` (battle.h) | `100` | Strength of the battle sprite tint (new) |
| `P_CAN_FORGET_HIDDEN_MOVE` (pokemon.h) | `TRUE` | HMs can be replaced |
| `P_TRADE_EVO_LEVEL` (pokemon.h) | `36` | Trade evolutions also at level 36 (new) |
| `P_GEN_7/8/9_POKEMON`, `P_REGIONAL_FORMS`, `P_GIGANTAMAX_FORMS`, `P_TERA_FORMS` (species_enabled.h) | `FALSE` | Generations I–VI only (see `pokemon.md`) |
| `P_SUMMARY_SCREEN_MOVE_RELEARNER` (summary_screen.h) | `FALSE` | Only the Fallarbor NPC relearns moves |
| `I_REUSABLE_TMS` (item.h) | `TRUE` | TMs are not consumed |
| `I_USE_EVO_HELD_ITEMS_FROM_BAG` (item.h) | `TRUE` | Held-item evolutions by using the item |
| `I_KEY_ESCAPE_ROPE` (item.h) | `GEN_7` | Consumable Escape Rope (¥550 set in `src/data/items.h`) |
| `I_FISHING_MINIGAME` (fishing.h) | `GEN_2` | No fishing reaction minigame |
| `I_FISHING_CUSTOM_BITE_ODDS` (fishing.h) | `TRUE` | Bite chances 50 / 75 / 100% by rod (new) |
| `OW_SHOW_ITEM_DESCRIPTIONS` (overworld.h) | `OW_ITEM_DESCRIPTIONS_FIRST_TIME` | Item icon, and description the first time |
| `OW_ROCK_CLIMB_FIELD_MOVE` (overworld.h) | `TRUE` | Rock Climb field move, Mind Badge (`src/field_move.c`) |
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
| `FREE_TRAINER_HILL` (save.h) | `TRUE` | Trainer Hill save data freed (28 bytes; the Trainer Hill maps stay in the ROM, unreachable) |
| `BW_SUMMARY_SCREEN` (`include/bw_summary_screen.h`) | `TRUE` | Black/White summary screen; `BW_IV_EV_PRECISE`, friendship heart on, Tera type off |

`include/config/test.h` sets `B_DYNAMAX_ENABLED` and `B_TERA_ENABLED` to
`TRUE`, and the test build enables every species, so the engine tests
still run.

## Custom Systems

Systems written or changed for the project, with their main code.

- **Obedience by badge count**: only Pokémon from another Trainer can
  disobey (`B_OBEDIENCE_MECHANICS` is `GEN_7`); their limit is 10 + 10 per
  badge owned, and all obey with eight (`GetAttackerObedienceForAction()`,
  `src/battle_util.c`).
- **Berries taken in battle**: a Berry that a Trainer steals or knocks off
  returns after the battle, like any other item; an eaten one does not
  (`TryRestoreHeldItems()`, `src/battle_util.c`). The player keeps an
  item stolen by a Pokémon that held none.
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
  the skills page, `ShowEvTotal()` shows the EV total out of 510.
- **Party screen**: Cancel and Confirm are no longer cursor positions: the
  cursor wraps, B cancels and, in `PARTY_MENU_TYPE_CHOOSE_NUMBER`, START
  confirms (`Task_HandleChooseMonInput()`, `src/party_menu.c`).
  `CreateButtonHintWindow()` draws the hints.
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
- **TM tutors**: the move relearner in TM mode with the group set by the
  `settmtutorgroup` command (`gTmTutorGroup`, `IsTmAvailable()`,
  `src/move_relearner.c`; groups in `src/data/tm_tutor_groups.h`; scripts in
  `data/scripts/tm_tutors.inc`). With a group set, the list ignores the Bag.
  `MAX_RELEARNER_MOVES` is 300 so a Pokémon compatible with every TM fits.
- **Bag**: pockets Items 110, Medicine 40, Poké Balls 30, TMs & HMs 308,
  Berries 70, Key Items 50 (`enum BagCounts`). `POCKET_MEDICINE` has a case
  in `data/scripts/obtain_item.inc` (`STDSTRING_MEDICINE`). Items, Medicine
  and Poké Balls are auto-sorted (`UpdatePocketItemList()`,
  `src/item_menu.c`). Each pocket has a tab in the top bar
  (`DrawPocketTabs()`); only the current one shows when the pocket cannot be
  changed. The Battle Pyramid's Bag shares its tiles and highlight bar.
- **Single Bike**: `ITEM_BICYCLE`; L switches modes (`TrySwitchBikeMode()`,
  `src/bike.c`); the mode is `FLAG_BIKE_ACRO_MODE` (0x3A).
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
  INSTANT, INSTANT by default (`src/option_menu.c`, `src/new_game.c`). The
  screen describes the selected option.
- **Emerald style**: every window has the same frame
  (`graphics/text_window/1.png`; `message_box.png` for dialogue) and the
  FRAME option was removed. Menus built with `src/menu.c` draw a highlight
  bar behind the selected option when the window's palette has
  `MENU_HIGHLIGHT_COLOR` (`include/menu.h`); scrolling lists with an opaque
  window can use `HighlightWindowRow()`. The windows and text use light
  backgrounds and dark green text; other colors only where they carry
  information. Menu screens draw the cut emerald background with
  `LoadEmeraldBackground()` (`src/breezy_ui.c`), except the shop and the PC's
  item storage: they share a screen that includes it (`DrawItemScreen()`),
  because the map takes the other backgrounds. Pages drawn on windows (options,
  Berry tag, the PokéNav, the Trainer Card, the Frontier Pass, the
  continue screen, the naming screen and the word selection screen) use
  `DrawPageBar()`, `DrawPagePanel()`, `DrawPageLabel()` and `DrawPageRow()`; the Condition and Ribbons pages share
  `src/pokenav_mon_page.c`. The save window and the map name popup draw the
  frame inside of the window (`DrawFramedWindow()`, `src/text_window.c`); the
  popup looks the same in every map.
- **Battle menus** (`src/battle_menu.c`): the actions and the moves are
  buttons, and each move shows its type color, PP and, for damaging moves, the
  effectiveness mark, which follows the chosen target in double battles. The
  referee of Arena-style battles speaks in the normal text box.
- **HP boxes** (`src/battle_interface.c`): the same box for both sides, with
  the status condition to the left of the HP bar; the day/night tint does not
  change its colors. The type icons are always beside the box.
- **Battle status screen** (`src/battle_info.c`): the description of the
  selected effect shows under its row, in a smaller font if it is long.
  Fainted Pokémon have no card.
- **Vs. screen of link battles** (`src/battle_bg.c`): the Poké Balls are red
  for healthy Pokémon, yellow for Eggs and Pokémon with a status condition, and
  gray for fainted ones.
- **PokéNav menus**: a panel shows a fact about the selected option (current
  place, best condition of the first Pokémon, registered Trainers, Pokémon
  with Ribbons). When a registered Trainer on the current map wants a
  rematch, MATCH CALL has a "!", in place of the blue light
  (`src/pokenav_menu_handler_gfx.c`).
- **Ribbons page**: the selected Ribbon's description always shows, also before
  pressing A (`src/pokenav_ribbons_summary.c`).
- **Trainer Card**: always green, with its stars in gold instead of a color for
  each star; the back lists every record, also those at zero. A turns the card
  over and B closes it from both sides (`src/trainer_card.c`).
- **Birch's introduction**: he shows a Zigzagoon instead of Lotad
  (`src/main_menu.c`).
- **Frontier Pass** (`src/frontier_pass.c`): the D-pad moves between its areas,
  with no pointer. The map also shows the Symbol of the selected facility.
- **Shop screen**: the quantity in the Bag always shows, except for
  decorations (`src/shop.c`).
- **Quantity box for scripts**: `ChooseQuantityToBuy()` and
  `PayForChosenQuantity()` (`src/field_specials.c`) let an NPC outside the
  shops sell several of an item at its own price; used by the Lava Cookie
  lady on Mt. Chimney.
- **PC boxes**: every box looks the same and WALLPAPER was removed from the
  box menu (`src/pokemon_storage_system.c`); the save still has its fields.
- **Smaller menu font**: `MENU_FONT` and `MENU_FONT_NARROW`
  (`include/menu.h`); START menu rows 14 pixels (`START_MENU_ROW_HEIGHT`).
- **Continue screen**: `src/continue_menu.c`, used when the save is valid
  (`InitMainMenu()`, `src/main_menu.c`). With no save it shows only NEW GAME
  and OPTION, in the same style, at the top; save or clock errors still go through the
  classic menu first. The build ID (short commit hash, `-dirty` with
  uncommitted changes to tracked files) is printed small in the bottom left
  corner of both; the `Makefile` generates `include/build_version.h`.
- **Quick Pokémon Center healing**: `Common_EventScript_PkmnCenterNurse`
  (`data/scripts/pkmn_center_nurse.inc`).
- **DexNav**: given with the Pokédex; the info panel is in `src/dexnav.c`
  (held items counted from the same roll the search uses,
  `DexNavPickHeldItem()`; it shows the species' EV yield in place of the
  search level). An egg move takes an empty move slot; with four moves it
  replaces the oldest, but never the only one that deals damage
  (`GetEggMoveSlot()`). SELECT opens a view-only page with the map's fishing
  species (only those of the rods in the Bag)
  and honey tree species. No Match Call starts during a search
  (`IsDexNavSearchActive()` in `TryStartMatchCall()`), and Repel and Lure
  steps pause (`UpdateRepelCounter()`). Outdoors, ground other than grass and
  sand shows the cave dust, which lasts the whole search.
- **Pokédex**: every screen is redrawn in the DexNav style
  (`BREEZY_POKEDEX_LIST` in `src/pokedex.c`). The entry page is the Info tab:
  left and right move between Info, Area, Cry and Size, and B goes back. It
  no longer shows the footprint.
- **Pokédex map** (`src/pokedex_map.c`): R on the Pokédex list opens the
  region map. The zoomed view lists the wild species of the place under the
  cursor, and SELECT changes the method and then goes on to the caves and
  woods of that place; unseen species are question marks. It shows the current
  time's tables and, for fishing, only the rods in the Bag. The full view
  shows the caught and total species. Places with a landmark flag in the Area
  tab stay hidden until they are discovered.
- **Ledge landing check**: the player does not jump a ledge when an
  object stands on the landing tile (`CheckForObjectEventCollision()`,
  `src/field_player_avatar.c`); the player bumps instead. While surfing,
  ledges are never jumped and block like a wall (a ledge next to water,
  as on the Route 102 pond, dropped the player on land still surfing).
- **National Pokédex**: `HasAllMons()` skips numbers with no enabled
  species, so it can be completed.
- **Lures by type**: a Lure, Super Lure or Max Lure swaps the rarest slots
  with the most common ones 25 / 35 / 50% of the time (not on honey trees)
  and guarantees 0 / 1 / 2 perfect IVs, except in DexNav searches
  (`sLureEffects`, `src/wild_encounter.c`).
- **Honey trees**: pressing A facing an `MB_HONEY_TREE` metatile runs
  `EventScript_HoneyTree` (`data/scripts/honey_tree.inc`). With Honey in the
  Bag, a yes/no prompt spends one and a wild battle starts at once from the
  map's `honey_mons` table (`StartHoneyTreeBattle`, `src/wild_encounter.c`):
  the same slots and rates as the grass, the same ability effects, Repel
  ignored, no tree state saved. Without Honey, or on a map with no table,
  only a message shows.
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

Bugs inherited from the pokeemerald-expansion project, fixed here:

- **DexNav duplicate egg move**: `GetRandomEggMove()` (`src/dexnav.c`) now
  picks only moves the Pokémon does not know.
- **Battle freeze after replacing a fainted Pokémon**:
  `ReshowBattleScreenAfterMenu()` (`src/reshow_battle_screen.c`) resets
  `battlerKOAnimsRunning`.
- **Battle freeze after opening a menu during an ability pop-up**: the same
  function clears `activeAbilityPopUps`.
- **No experience from the second trainer in two-trainer battles**:
  `givenExpMons` (`include/battle.h`) has one entry per trainer and is
  indexed by `GetBattlerTrainer()`. Regression test in `test/battle/exp.c`
  (it checks the indexes; test trainer battles never give experience).

## Maintenance Rules

- **Rock Climb walls** (General tileset): `0x036` RockBase, `0x037`
  GrassBase, `0x1A1` TallTop, `0x1A9` TallBase
  (`METATILE_General_RockClimb_*`). Every wall tile must be impassable,
  and the tile after each end must be walkable and free of objects: the
  player jumps one tile past the wall and the code does not check it.
  `0x1B1` is free for another variant.
- **Lavaridge Gym tileset**: the cave and lava metatiles `0x23D`–`0x24D`
  are copies of Lavaridge tileset metatiles, with their tiles and palettes
  (gym palettes 10–12). The lava bubble tiles are animated with the
  Lavaridge lava frames (`InitTilesetAnim_LavaridgeGym`,
  `src/tileset_anims.c`); they must stay the first four new tiles.
  `0x260`/`0x261` are a ledge jumped southwards, placed side by side in
  alternation with collision 1.
- **In-place fades**: a script that fades out and back in on the same map
  uses `fadescreenswapbuffers`; `fadescreen` applies the time-of-day tint
  twice.
- **FRLG police sprite**: `OBJ_EVENT_GFX_POLICEMAN` and the NPC blue
  palette are built outside the `#if IS_FRLG` blocks (object event
  graphics files and `sObjectEventSpritePalettes`), for Rustboro City.
- **Side forest entrances** (Rustboro tileset): `0x35E`/`0x35F` side
  entrance (east/west arrow warp), `0x360` dark floor beyond it,
  `0x361`/`0x362` light exit (west/east arrow warp).
- **Rocky Canyon metatiles** (Fortree tileset, `0x318`–`0x33E`): built
  from General graphics. `0x31D` is the mountain ground `0x071` with
  `MB_CAVE`, and `0x322`/`0x31E` are the pebble grounds `0x076`/`0x077`
  with `MB_CAVE`; on these tiles land encounters happen without grass.
  `0x320` (NW), `0x323` (N), `0x325` (NE), `0x321` (W), `0x31C` (E),
  `0x324` (SW) and `0x31F` (SE) are the mountain edges `0x068`–`0x07A`
  over the rock ground instead of grass, and `0x318`–`0x31B` are the
  boulder `0x093`/`0x094`/`0x09B`/`0x09C` over sand (`0x121`).
  `0x326`–`0x32B` are the house edges `0x008`, `0x00A`, `0x018`, `0x01A`,
  `0x020` and `0x022` over the rock ground instead of grass.
  `0x32C`–`0x32E`, `0x334`–`0x336` and `0x33C`–`0x33E` are the Desert
  Underpass sand patch (Cave tileset, `0x298`–`0x2AA`) over the rock ground,
  also with `MB_CAVE`; the slots between them are empty. Existing
  Fortree metatiles are unchanged.
- **Inn furniture** (Mossdeep Game Corner tileset, `0x235`–`0x24A`): bed,
  cabinet, drawers and plant copied from the Generic Building tileset, and
  the tables and counter with food and drinks. It uses palettes 10–12 and
  the free colours of palette 7. Existing metatiles are unchanged.
- **Gray house** (Mauville tileset): the Rustboro City gray house, copied
  into 17 unused metatile slots (door `METATILE_Mauville_Door_GrayHouse`).
  It uses palette 12, the only free Mauville palette, and 35 of the 38
  unused tiles, so three remain. Its door animation has its own graphic
  (`graphics/door_anims/mauville_gray_house.png`).
- **Secret Base entrance metatiles**: in `sSecretBaseEntranceMetatiles`
  the red and yellow caves open into their own closed metatile, because
  their open metatiles are now Rock Climb walls; the tree entrance
  metatiles are now honey trees.
- **Honey tree metatiles** (General tileset): `0x026` canopy in a tree
  line, `0x027` isolated canopy, `0x02E` trunk
  (`METATILE_General_HoneyTree_*`, all `MB_HONEY_TREE`). The tree is the
  common 1x2 tree in pink, with white flowers and fallen petals: the front
  tree is drawn on the top layer with palette 3 over the original green
  tiles, so the tree behind and the shadow stay green. Its eight tiles are
  `0x1A`, `0x1F`, `0x2A`, `0x2C`, `0x2D`, `0x3A`, `0x3C` and `0x3D`.
- **Objects at a map connection**: the game only creates the objects of the
  map the player is on. An object that blocks a passage must not stand on
  the first tile past the border, and the other map needs a `clone` object
  to show it (Desert south opening).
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
  seen-item flags and the item renumbering changed the save layout; saves from earlier builds are not supported.
  The DexNav without search levels, the new options and
  `FLAG_FOLLOWERS_DISABLED` (0x39) use spare space.
- **Reused flags and vars**: `FLAG_FOLLOWERS_DISABLED` 0x39 (story scenes
  that need no follower; unused so far), `FLAG_BIKE_ACRO_MODE` 0x3A,
  `FLAG_PALACE_STYLE_BATTLE` = `FLAG_TEMP_10`, `FLAG_ARENA_STYLE_BATTLE` =
  `FLAG_TEMP_F`, and the DexNav's
  `FLAG_UNUSED_0x881`, `0x863`, `0x883`, `VAR_UNUSED_0x40FE`, `0x40FF`.
