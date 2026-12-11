# Gameplay

This document records approved gameplay design decisions and their implementation status.
Status values follow the definitions in `roadmap.md`.

## Approved Features

| Feature | Intended Direction | Status |
|---|---|---|
| Physical/Special Split | Use move-based categories | Implemented – Validated |
| Fairy Type | Include the Fairy type | Implemented – Validated |
| Moves and Abilities | Use the latest moves and abilities | Implemented – Validated |
| Day/Night Cycle | Tint the overworld by time of day | Implemented – Validated |
| Time-Based Evolutions and Moves | Keep time-dependent evolutions and move effects | Implemented – Validated |
| Time-of-Day Wild Encounters | Two encounter periods: day (06:00–19:00) and night (19:00–06:00); a map without a night table uses its day table | Implemented – Validated |
| Night Lighting Effects | At night, windows of the city buildings glow, lamps glow and flicker, and Pokémon Center and Poké Mart signs light up; some city tilesets use night palettes. Upstream pokeemerald-expansion Hoenn adjustments applied to the current maps | Implemented – Validated |
| BW-Style Summary Screen | The Pokémon summary screen is replaced by RavePossum's Generation V (Black/White) style summary screen; exact IVs/EVs, friendship heart, contest moves page kept, no Tera type | Implemented – Validated |
| Type Icons in Battle | While choosing a move, the types of the Pokémon in battle are shown next to their HP bars; species not yet seen show "?" | Implemented – Untested |
| Day/Night Tint in Battles | On maps tinted by the day/night cycle, the battle background, the Pokémon, trainer and Poké Ball sprites and the healthbox shadow are tinted too. Ported from Kasen's `battle-dns` branch | Implemented – Validated |
| Pokédex Scope | Limit available Pokémon to Generations I–VI; regional forms removed; later-generation evolutions of Gen I–VI species kept (see `pokemon.md`) | Implemented – Untested |
| Hidden Abilities | Make Hidden Abilities available: obtainable through the DexNav (8%, caught species only); no other source | Implemented – Validated |
| IVs, EVs and Natures | Retain these systems | Implemented – Validated |
| DexNav | Include DexNav functionality | Implemented – Validated |
| Reusable TMs | TMs should be reusable | Implemented – Validated |
| Reduced HM Restrictions | HMs can be replaced when a Pokémon learns a new move; overworld badge requirements unchanged, except Flash (now TM70, no badge) | Implemented – Validated |
| "Can Learn" Field Moves | An HM field move can be used by a party Pokémon that can learn it (not only one that knows it) if the HM is in the Bag; badges still required | Implemented – Untested |
| Automatic Field Moves | Walking into a tree, rock, boulder, water, waterfall or climbable wall uses its field move without the question (animation only); FIELD MOVES option AUTO/ASK (default AUTO) replaces BATTLE STYLE | Implemented – Untested |
| Generation IV TM List | TM01–TM92 with official Generation IV numbering; Flash becomes TM70, Rock Climb becomes HM05 (see `moves.md`) | Implemented – Validated |
| Larger Bag Pockets | More slots per Bag pocket so items rarely need to be stored in the PC | Implemented – Untested |
| Medicine Pocket | New Bag pocket for healing items, vitamins and Rare Candy, between Items and Poké Balls (as in Generation IV+) | Implemented – Validated |
| Text Speed | INSTANT by default; the Options menu offers only FAST and INSTANT | Implemented – Validated |
| Faster Battle Pauses | Pauses after battle messages halved (`B_WAIT_TIME_MULTIPLIER` 16 → 8); weather indicator appears instantly | Implemented – Untested |
| No Extra Save Confirmation | Saving over your own game no longer asks a second time; the warning before overwriting a different game file stays | Implemented – Untested |
| Quick Pokémon Center Healing | Talking to the nurse heals at once: no question, healing animation kept, one short message | Implemented – Validated |
| Single Bike with Two Modes | Rydel gives one BIKE with a Mach mode and an Acro mode; L switches modes while riding (also with L=A); the last mode is remembered | Implemented – Untested |
| Continue Screen | With a saved game, the main menu shows a new screen: player mugshot, name, Pokédex and badge counts, saved location, play time and party icons, with CONTINUE, NEW GAME and OPTION buttons (no Mystery Gift / Mystery Events). Graphics by Mudskip | Implemented – Validated |
| Smaller Menu Font | Small option menus (START menu, YES/NO, script multichoices, party and Bag action menus, PC, shop and other option menus) use a slightly shorter font; the START menu also has closer rows, so the whole menu fits on screen | Implemented – Untested |
| Registered Item List | Up to 10 key items can be registered; SELECT uses the only one or opens a list of them, SELECT + L and SELECT + R use the two items given a shortcut in that list | Implemented – Untested |
| Running Indoors | Running is allowed on every map, indoors included (`OW_RUNNING_INDOORS = GEN_LATEST`, expansion default) | Implemented – Validated |
| Auto-Run Option | AUTO-RUN option in the Options menu (replaces SOUND, sound always stereo): run without holding B, hold B to walk | Implemented – Validated |
| Item Icon When Obtaining Items | Obtained items show their icon; the first time, also a box with the item's description (`OW_SHOW_ITEM_DESCRIPTIONS = OW_ITEM_DESCRIPTIONS_FIRST_TIME`) | Implemented – Untested |
| Auto-Sorted Bag Pockets | Items and Medicine pockets always grouped by type; Poké Balls pocket always in index order | Implemented – Untested |
| Rock Climb in the Overworld | HM05, usable with the Knuckle Badge; climbable-wall metatiles in the General tileset; only one test wall placed so far (Route 116), where climbing up and down and the badge check were tested in-game | In Progress |
| Overworld Poison | Generation IV behaviour: poison damages outside battle but never causes fainting | Implemented – Validated |
| Feebas Fishing Spots | Removed: the six random Route 119 fishing spots no longer give Feebas (`WE_FEEBAS_SPOTS = FALSE` in `include/config/wild_encounter.h`); Feebas is fished with the Good Rod in Meteor Falls (3% of the Good Rod slots, i.e. 1.8% of casts at Fishing Rod level 2 and 0.9% at level 3; see `pokemon.md`) | Implemented – Untested |
| Single Fishing Rod | One FISHING ROD (was the Old Rod) with three levels: the Route 118 and Mossdeep City fishermen give better baits instead of the Good and Super Rods. Each cast mixes the unlocked slot groups: level 1 Old 100%; level 2 Old 40% / Good 60%; level 3 Old 20% / Good 30% / Super 50% | Implemented – Untested |
| Good Rod Slot Rates | 60/37/3 instead of 60/20/20 for every map, so the third slot is a rare slot (`fishing_mons` field in `src/data/wild_encounters.json`) | Implemented – Untested |
| Easier Fishing | No reaction minigame when a Pokémon bites; higher bite chances | Implemented – Validated |
| Exp. Share | Held item, as in Emerald (no party-wide Exp. Share) | Implemented – Validated |
| Experience Gain | Keep modern experience rules | Implemented – Validated |
| Mega Evolution | Restricted to legendary, sub-legendary and mythical Pokémon (Primal Reversion included); disabled until implemented | Planned |
| Battle Palace Style Battles | Scripted trainer battles where every Pokémon picks its own move by Nature, as in the Battle Palace, without the other Battle Frontier rules (used in Scott's Battle Palace challenge) | Implemented – Untested |

## Design Constraints

- No Z-Moves, Dynamax or Terastallization.
- No arbitrary changes to Pokémon base stats.
- Difficulty should come from team composition, movesets,
  abilities, items and trainer strategies.

## Design Decisions

Approved decisions that are not tied to a single feature above. "Current
state" was verified in the code when the decision was recorded.

| Decision | Status | Current state / notes |
|---|---|---|
| No level cap | Implemented – Validated | `B_LEVEL_CAP_TYPE = LEVEL_CAP_NONE`, `B_EXP_CAP_TYPE = EXP_CAP_NONE` (`include/config/caps.h`) |
| Set battle style is mandatory | Implemented – Validated | New config `B_FORCE_SET_STYLE = TRUE` (`include/config/battle.h`); the BATTLE STYLE option is locked to SET |
| No item use in trainer battles (player and trainers) | Implemented – Validated | Player: `B_NO_BAG_AGAINST_TRAINERS = TRUE` (`include/config/battle.h`) disables the Bag in every trainer battle; wild battles keep the Bag (Poké Balls). Trainers: `B_NO_TRAINER_ITEMS = TRUE` stops opposing trainers from using their bag items; held items are unaffected |
| Overworld fog has no effect in battle | Implemented – Validated | `B_OVERWORLD_FOG = GEN_3` (`include/config/battle.h`; was `GEN_LATEST`). As in Emerald, the fog of a map (`WEATHER_FOG_HORIZONTAL` / `WEATHER_FOG_DIAGONAL`) is only visual. With `GEN_LATEST` it set Misty Terrain at the start of every battle on those maps (pink battle background through `B_TERRAIN_BG_CHANGE`; grounded Pokémon protected from status and confusion, Dragon moves against them halved): Rusturf Tunnel, Lavaridge Gym 1F and B1F, Mt. Pyre Summit, Seafloor Cavern Room 9, Cave of Origin B1F, Marine Cave and Terra Cave (end rooms). The Generation IV fog weather (`GEN_4`: accuracy of every move × 0.6, cleared by Defog) was not adopted for overworld fog; it is kept as an idea for specific situations (see `roadmap.md`) |
| Trainer AI level, trainer IVs/EVs | Not yet defined | To be decided with the trainer redesign |
| No Ability Capsule, Ability Patch, Mints or Bottle Caps | Implemented – Validated | No Hoenn map script or mart gives them. Correction: the Bottle Cap could be found with Pickup (level 71+) until it was removed. All of these items have now been removed from the game (see "Remove items out of scope" below) |
| Poké Mart Items by Badge Count | City Poké Marts share a common stock unlocked by the number of badges, plus special items per city (see "Poké Mart Stock by Badge Count" in `world.md`) | Implemented – Untested |
| No X items in the world | Implemented – Untested | X Attack, X Defense, X Speed, X Sp. Atk, X Sp. Def, X Accuracy, Dire Hit and Guard Spec. stay in the game but have no source: removed from shops, ground items and Battle Pyramid floor items, because the Bag only works in wild battles (see "X Items Removed" in `world.md`) |
| Remove items out of scope | Implemented – Validated | Items that do not fit the project are removed from the game (constants, item data, icons, code and tests), one category per commit; item IDs were then renumbered with no gaps. Done: Max Mushrooms, Balm Mushroom, Bottle Cap, Gold Bottle Cap, EV feathers, Ability Capsule and Patch, Mints, Exp. Candies, Dynamax Candy, Relics, Pretty Feather, Mulch, Apricorns, non-Emerald Poké Balls, Mail (items and the Mail system). Second review done: Z-Move, Terastal and Dynamax items, Mochi, Legends: Arceus items and other items, Gems, Linking Cord, regional specialties from other regions, Oval/Catching/Exp. Charms, Poké Radar done; items for Pokémon outside the Pokédex, non-legendary Mega Stones and modern competitive held items kept (see "Items kept although out of scope"); item IDs renumbered again with no gaps (items 1–869). See "Removed items" below |
| Keep EV-reducing Berries and EV items (Iron, Protein, etc.) | Implemented – Validated | Vanilla Emerald sources kept |
| Move Reminder and Move Tutors cost only money (a small amount) | Implemented – Untested | Move Reminder: ¥500 per move instead of a Heart Scale; the summary-screen relearner was disabled (`P_SUMMARY_SCREEN_MOVE_RELEARNER = FALSE` in `include/config/summary_screen.h`), so the NPC is the only Move Reminder. Move Tutors: ¥250 per move and reusable (previously free and single-use) |
| Modern breeding (Everstone, Destiny Knot) | Implemented – Validated | `P_NATURE_INHERITANCE` and `P_ABILITY_INHERITANCE` at `GEN_LATEST` (`include/config/pokemon.h`); provided by pokeemerald-expansion |
| Vanilla Shiny odds, no Shiny Charm | Implemented – Validated | `SHINY_ODDS = 8` (1/8192, `include/constants/pokemon.h`); `ITEM_SHINY_CHARM` is not obtainable in Hoenn. Keep it unobtainable |
| "Use another Repel?" prompt | Implemented – Validated | `I_REPEL_LURE_MENU = TRUE` (`include/config/item.h`): when a Repel runs out, the player can pick another one; provided by pokeemerald-expansion |
| Consumable Escape Rope | Implemented – Untested | `I_KEY_ESCAPE_ROPE = GEN_7` (`include/config/item.h`; was `GEN_LATEST`). The Escape Rope is a regular item again: Items pocket, used up on use, ¥550 as in Emerald (fixed in `src/data/items.h`; `I_PRICE = GEN_LATEST` would make it ¥1000). With the Gen 8+ setting it was a reusable Key Item that cost ¥0 in Poké Marts and showed SOLD OUT once owned. Existing sources (5 Poké Marts and 4 item balls) unchanged; one more item ball added in Deep Petalburg Woods (x 12, y 4, see `world.md`) |
| PC only in vanilla locations | Implemented – Validated | No portable PC added |
| Vanilla Fly and Teleport | Implemented – Validated | No changes |
| Following Pokémon | Implemented – Validated | `OW_FOLLOWERS_ENABLED = TRUE` (`include/config/overworld.h`; was `FALSE`): the first non-fainted party Pokémon follows the player, HGSS style. `B_FLAG_FOLLOWERS_DISABLED = FLAG_FOLLOWERS_DISABLED` (0x39, was `FLAG_UNUSED_0x039`) hides it while set; not used by any script yet. No option to turn it off in the Options menu. Scripted scenes must be tested with a follower. See "Following Pokémon" below |

## Implementation Notes

Record relevant implementation details only when a feature
is actually being developed or modified.

- **AI use of stat-lowering moves** (Implemented – Untested; approved):
  in pokeemerald-expansion, the Check Viability AI (part of "Basic
  Trainer") gave a move that lowers the target's Attack, Defense,
  Sp. Atk or Sp. Def +2 (`DECENT_EFFECT`) until the stat reached −3,
  while the best damaging move only got +1 (`BEST_DAMAGE_MOVE`). So a
  trainer such as Tucker's Quilava used Leer three times before
  attacking, even when it could KO in a few hits. `IncreaseStatDownScore`
  (`src/battle_ai_util.c`) now gives no bonus when:
  - that stat of the target is already lowered (each stat is lowered at
    most once; Speed keeps its own rule: only while the AI is slower);
  - the AI's best move KOs the target in one **or two** hits (was one;
    part of the expansion's own TODO in that function).

  The same rule applies to the stat-lowering secondary effects of
  damaging moves (e.g. Mud-Slap's accuracy drop), which use the same
  function. Accuracy and evasion drops (Sand Attack, Smokescreen) only
  had +1 and are limited the same way. Expansion AI tests
  (`make check TESTS="AI"`): 437 passed, none failed (5 known failing
  and 5 to-do, as before).

- **Battle Palace style battles** (Implemented – Untested): a script
  sets `FLAG_PALACE_STYLE_BATTLE` (alias of the temporary flag
  `FLAG_TEMP_10`, `include/constants/flags.h`) right before a trainer
  battle and clears it right after. While it is set,
  `IsPalaceStyleBattle()` (`src/battle_main.c`) is true, and the Battle
  Palace code paths that used to check `BATTLE_TYPE_PALACE` now check
  this function instead: move selection for the player
  (`src/battle_controller_player.c`) and the opponent
  (`src/battle_controller_opponent.c`), the AI move filter
  (`src/battle_ai_main.c`), action recording and the AI pre-pass in
  `src/battle_main.c`, the "can't use this move" handling
  (`src/battle_util.c`) and the low-HP move groups and Palace flavour
  text (`src/battle_script_commands.c`). Each Pokémon picks a move group
  (attack, defense or support) with its Nature's Battle Palace odds
  (different below half HP) and then a move of that group. The battle
  type flag `BATTLE_TYPE_PALACE` is not set, so the other Battle
  Frontier rules do not apply: experience is gained, the trainer's own
  data, music and battle background are used, and the battle ends as a
  normal trainer battle. The action menu stays, so the player can still
  switch. The flag only works in trainer battles, and being a temporary
  flag it is cleared on every warp even if a script fails to clear it.
  Used by Scott's Battle Palace challenge (see `world.md`).

- **Running indoors** (Implemented – Validated): `OW_RUNNING_INDOORS =
  GEN_LATEST` (`include/config/overworld.h`, the pokeemerald-expansion
  default, unchanged by the project): with the Running Shoes, the player
  can run on every map, also those whose header has `"allow_running":
  false` (houses, Pokémon Centers, caves, etc.; the header is only read
  with `GEN_3`). Running is still blocked on metatiles that forbid it
  (`MetatileBehavior_IsRunningDisallowed()`: `MB_NO_RUNNING`, long grass,
  hot springs, Pacifidlog logs) and underwater.

- **Auto-run option** (Implemented – Validated): the Options menu has a new
  AUTO-RUN option (OFF/ON) in place of SOUND (`src/option_menu.c`; the
  menu has no room for an eighth row). With AUTO-RUN on, the player runs
  without holding B and walks while holding B
  (`PlayerWantsToRun()` in `src/field_player_avatar.c`); holding A while
  searching with the DexNav still creeps. Running still needs the Running
  Shoes and follows the same rules as before (not underwater, not on
  metatiles that block running), so with AUTO-RUN on a DexNav Pokémon
  flees unless the player walks (B) or creeps (A). The setting is stored
  in `optionsAutoRun`, one of the spare bits after `regionMapZoom` in
  `struct SaveBlock2` (`include/global.h`), so save layout and size are
  unchanged; it defaults to OFF in `SetDefaultOptions()`
  (`src/new_game.c`), and existing saves read OFF (the bit was unused
  padding).
  - **Removed** — the SOUND option (MONO/STEREO). Despite its name,
    `SetPokemonCryStereo()` (`src/m4a.c`) sets the output mode of all
    game sound (music, sound effects and cries), not only cries. The sound
    is now always STEREO: `SetDefaultOptions()` sets `optionsSound` to
    `OPTIONS_SOUND_STEREO` (was MONO), and at boot and on soft reset
    (`src/intro.c`, `src/reload_save.c`) it is set to STEREO before being
    applied, so existing saves that were on MONO also switch to STEREO.
    The `optionsSound` field stays in the save.

- **Item icon and description when obtaining items** (Implemented –
  Untested): `OW_SHOW_ITEM_DESCRIPTIONS = OW_ITEM_DESCRIPTIONS_FIRST_TIME`
  in `include/config/overworld.h` (expansion feature, was OFF). The first
  time the player gets an item, a box at the top of the screen shows its
  icon and Bag description while the "put the … in the … POCKET" message
  is shown; every later time, only the icon is shown, at the right end of
  the message box (`ScriptShowItemDescription()` in `src/overworld.c`).
  - Covers every item obtained through the shared scripts in
    `data/scripts/obtain_item.inc`, so no map script needs changing:
    items given by NPCs (`giveitem`), items on the ground (`finditem`),
    hidden items, and Berries picked from Berry trees.
  - Not covered (they add the item with `additem` and their own message):
    the Mauville Game Corner TM prizes, the Lilycove Department Store
    rooftop vending machines, the Contest Pass and the Battle Frontier
    Exchange Service Corner. Decorations show no icon either.
  - The Mt. Chimney Lava Cookie seller and the Route 109 Seashore House
    Soda Pop already close the money box before giving the item, so it
    does not overlap the description box (expansion code).
  - Which items have been seen is stored in `itemFlags` (one bit per
    item, 109 bytes) in `struct SaveBlock3` (`include/global.h`), cleared
    on a new game. This changes the save layout: old saves are not
    supported, a new game is required.
- **Instant text speed by default, FAST or INSTANT only** (Implemented – Validated):
  `SetDefaultOptions()` (`src/new_game.c`) sets the text speed
  option to INSTANT (`OPTIONS_TEXT_SPEED_INSTANT`, an expansion speed
  that prints the whole text box at once; vanilla default MID, 4 frames
  per character). Text still waits for A/B to continue as before. The
  defaults are applied at boot only when there is no save (empty or
  corrupt; `CB2_InitCopyrightScreenAfterBootup()` in `src/intro.c`), so
  the Options menu and Birch's intro start on INSTANT. A save that
  already exists keeps its option, also when a new game is started over
  it.
  - The Options menu TEXT SPEED row offers only FAST (1 frame per
    character) and INSTANT (`src/option_menu.c`); SLOW and MID were
    removed. A save still on SLOW or MID shows FAST in the menu and is
    saved as FAST when the menu is closed.
  - Not changed: the per-speed modifiers in `include/config/text.h`
    (`TEXT_SPEED_INSTANT` stays FALSE, so the option is not forced), and
    the scenes where the game forces MID speed (`forceMidTextSpeed` in
    `src/text.c`).

- **Faster battle pauses** (Implemented – Untested): in
  `include/config/battle.h`, `B_WAIT_TIME_MULTIPLIER` is 8 (vanilla 16),
  so every fixed pause after a battle message is half as long
  (`B_WAIT_TIME_LONG` 64 → 32 frames, about 0.5 s; `MED`, `SHORT` and
  `SHORTEST` also halved; `include/constants/battle.h`).
  `B_INSTANT_WEATHER_INDICATORS` is TRUE (was FALSE): the weather
  indicator appears at once instead of sliding in.
  - Already as before: the "X used Y!" message has no pause after it
    (only the time to print it; two-turn moves keep a short pause), and
    the move animation starts right after it while the text stays in the
    box, so with INSTANT text the two appear together.
    `B_FAST_INTRO_PKMN_TEXT`, `B_FAST_HP_DRAIN` and `B_FAST_EXP_GROW`
    were already TRUE; the battle intro slide is kept
    (`B_FAST_INTRO_NO_SLIDE` stays FALSE).

- **No extra save confirmation** (Implemented – Untested):
  `SKIP_SAVE_CONFIRMATION = TRUE` in `include/config/save.h` (was
  FALSE). Saving over the player's own game file no longer asks the
  second question ("There is already a saved file. Is it okay to
  overwrite it?"): after "Would you like to save the game?" → YES, the
  game saves at once. Change in `SaveConfirmInputCallback()`
  (`src/start_menu.c`): the warning before overwriting a *different*
  game file (a new game started over an existing save) is still shown,
  with NO selected by default; the expansion option alone would have
  skipped it too.

- **Quick Pokémon Center healing** (Implemented – Validated): talking to
  a Pokémon Center nurse heals the party at once
  (`Common_EventScript_PkmnCenterNurse` in
  `data/scripts/pkmn_center_nurse.inc`, used by every Hoenn Pokémon
  Center). Removed: the "Would you like to rest your POKéMON?" question
  and the "Okay, I'll take your POKéMON for a few seconds." message.
  Kept: the healing machine animation and jingle, and the bow.
  The nurse then says one message, "Your POKéMON are fully healed. We
  hope to see you again!" (new `gText_PkmnHealedSeeYouAgain`,
  `data/text/pkmn_center_nurse.inc`; replaces "Thank you for waiting.
  We've restored your POKéMON to full health." and "We hope to see you
  again!"). Unchanged: the first Pokérus explanation and the Union Room
  reminder, which still follow the healing when they apply.
  - Gold Card (4 Trainer Card stars, `CountPlayerTrainerStars()`): the
    nurse still reacts, but without the YES/NO question and heals right
    after her line. First time (`FLAG_NURSE_MENTIONS_GOLD_CARD`): the
    original cut-short welcome, "!" and the "Th-that card… Could it be…
    The GOLD CARD?!" speech. Later times: "Oh, {PLAYER}! Welcome back!
    The usual? Coming right up!" (new `gText_TheUsualRight`; replaces
    "You want the usual, am I right?", which asked YES/NO). After healing
    she says "Thank you for waiting." and "We hope to see you again!", as
    before for the Gold Card.

- **Poké Mart items by badge count** (Implemented – Untested): uses the
  expansion's shop criteria (`shopCriteriaFunc` in the item data,
  checked by `TryBuildDynamicShopItemList()` in `src/shop_criteria.c`
  when a normal shop opens). New `ShopCriteria_BadgeCount()` hides an
  item until the player owns the number of badges given for it in
  `sMartBadgeRequirements` (same file); the 17 items of that table have
  `.shopCriteriaFunc = ShopCriteria_BadgeCount` in `src/data/items.h`.
  Exception: Revive is always sold in the Lavaridge Town Mart (checked
  by map). The common stock is written once as the assembler macros
  `breezy_mart_balls` and `breezy_mart_items` (`asm/macros/event.inc`),
  used in each city Mart's list together with its special items. The
  tiers, the special items and the shops affected are listed in
  `world.md`. The world viewer shows the badges needed next to each
  shop item.

- **Single Bike with two modes** (Implemented – Untested): Rydel gives
  one BIKE (`ITEM_BICYCLE`, Key Items) instead of a choice between the
  Mach Bike and the Acro Bike (see `world.md`, Mauville City Bike Shop).
  - Riding: using the BIKE mounts it in the last mode used
    (`ItemUseOnFieldCB_Bike()`, `src/item_use.c`). The mode is stored in
    `FLAG_BIKE_ACRO_MODE` (flag `0x3A`, was `FLAG_UNUSED_0x03A`): clear =
    Mach mode, set = Acro mode. A new game starts in Mach mode. Each mode
    behaves exactly like the original bike (Mach: speed, cracked floors,
    sandy slopes; Acro: wheelies, bunny hops, rails, bumpy slopes).
  - Switching: pressing L while riding switches between the two modes
    (`TrySwitchBikeMode()`, called at the start of `MovePlayerOnBike()`
    in `src/bike.c`) and plays the bike bell sound (`SE_BIKE_BELL`). The
    speed is reset to standing. It only works when the player is between
    steps, the BIKE is in the Bag and the Acro state is normal (not during
    a wheelie, a bunny hop, a jump or on a slope), and not while standing
    on a bumpy slope, a muddy slope, a cracked floor or a rail.
  - L=A button mode: while riding, L switches the mode and no longer acts
    as A (`FieldGetPlayerInput()`, `src/field_control_avatar.c`); a real A
    press still works. On foot, L stays A.
  - Sprite: both modes use the Acro Bike sprite. The player's Mach Bike
    graphics (`gObjectEventGraphicsInfo_BrendanMachBike` and
    `gObjectEventGraphicsInfo_MayMachBike` in
    `src/data/object_events/object_event_graphics_info.h`) now use the Acro
    Bike images and animation table; their graphics IDs stay separate, so
    the game still knows which mode the player is in. The rival's Mach
    Bike sprites are unchanged.
  - Item description: "A folding bicycle with Mach and Acro modes. L
    switches." (`src/data/items.h`; was "A folding bicycle that is faster
    than the Running Shoes.").
  - Not changed: the Mach Bike and Acro Bike items still exist (debug menu
    only) and keep their own behavior; bike checks read the current mode
    (`GetPlayerAvatarBike`), so the Cycling Road time challenge starts
    only when entering in Mach mode, as with the Mach Bike before; NPC lines that mention the MACH
    BIKE or ACRO BIKE (Route 110, Jagged Pass, a Match Call text) are
    unchanged.
  - SELECT + L is the registered item shortcut (see "Registered item
    list" below): while SELECT is held, L does not switch the mode.

- **Registered item list** (Implemented – Untested): replaces the single
  key item registered for SELECT with a list of up to 10 key items
  (`src/registered_items.c`, `include/registered_items.h`). Original
  implementation for this project, based on the idea of the Team Aqua's
  Hideout "register items in a list menu" feature (no code copied).
  - Registering: REGISTER in the Key Items pocket adds the item to the
    list; DESELECT removes it (and its shortcut). Every registered item
    shows the SELECT icon in the Bag. With 10 items registered, REGISTER
    shows "No more items can be registered. Deselect an item first."
    (`ItemMenu_Register()`, `src/item_menu.c`). Items no longer in the
    Bag are dropped from the list automatically.
  - SELECT in the overworld acts when the button is released: with no
    item registered, the usual "An item in the BAG can be registered to
    SELECT" message; with one item, the item is used at once; with two or
    more, a list of them opens at the top right of the screen.
  - The list: shows up to 6 items at once (scroll arrows above that) and
    a hint line at the bottom ("A USE, L R SHORTCUT, START MOVE, B
    EXIT"). A uses the highlighted item; L or R gives it the SELECT + L
    or SELECT + R shortcut (pressing the same button again removes it;
    each item has at most one shortcut and each shortcut one item), and
    the L or R icon is shown next to the item; START picks the item up
    (name shown in blue) and A or START drops it in the highlighted
    position, B cancels the move; B or SELECT closes the list. The order
    is kept.
  - Shortcuts: holding SELECT and pressing L or R uses the item with
    that shortcut; with no item assigned, a failure sound plays. Releasing
    SELECT after a shortcut does not open the list. While SELECT is held,
    R does not start a DexNav search and L does not switch the Bike mode
    or act as A (L=A button mode); in the list, L only acts as A with a
    real A press.
  - Not usable where the original registered item was not (Union Room,
    Battle Pyramid, Battle Pike, multi partner room).
  - Save data: the list and the two shortcuts are stored in SaveBlock3
    (`registeredItems[10]`, `registeredItemShortcuts[2]`, at the end of
    the block). The old `registeredItem` field in SaveBlock1 is no longer
    used (renamed `registeredItemUnused`), so an item registered in an
    older save must be registered again. Loading an older save has not
    been tested; a new game is recommended.
  - The `SwapRegisteredBike` special now swaps the Mach and Acro Bikes in
    the list and the shortcuts (not used by any script).

- **Smaller menu font** (Implemented – Untested): small option menus use
  `MENU_FONT` (`FONT_SHORT`, 14 pixels tall; was `FONT_NORMAL`, 16) and the
  Bag action menus use `MENU_FONT_NARROW` (`FONT_SHORT_NARROW`; was
  `FONT_NARROW`). Both constants are in `include/menu.h`. Letter widths are
  the same, so window widths do not change.
  - **START menu**: with the Pokédex, DexNav, Pokémon, PokéNav and the five
    fixed options (nine rows, ten in a debug build), the 16-pixel rows made
    the window 20 tiles tall below its top at tile row 1, so its bottom edge
    was off screen. Its rows are now 14 pixels (`START_MENU_ROW_HEIGHT`);
    the window is `(rows × 14 + 4) / 8` tiles tall, rounded up, with the
    text centred vertically: nine rows fit in 17 tiles, ten in 18 (the
    frame ends on the last screen row). `AddStartMenuWindow()`
    (`src/menu.c`), `PrintStartMenuActions()` and `InitStartMenuStep()`
    (`src/start_menu.c`). The PLAYER option is printed like the others (it
    used `PrintPlayerNameOnWindow()`, which always uses `FONT_NORMAL`).
  - **Other menus keep their 16-pixel rows** and window sizes; only the
    font changes. Shared helpers in `src/menu.c`: `CreateYesNoMenu()` (YES/NO
    boxes; a line spacing of 2 keeps NO on the second row),
    `PrintMenuTable()`, `PrintMenuActionTextsInUpperLeftCorner()`,
    `PrintMenuGridTable()`, and the cursor of `InitMenuInUpperLeftCorner()`
    and `InitMenuActionGrid()`. These cover the script multichoices, the
    Poké Mart menu, the player's PC, the Pokémon Storage System menus, the
    Pokéblock case, the decoration menu, the trade menu, the Secret Base
    registry and the gender menu.
  - Menus that print their options themselves were changed too: script
    multichoices with scrolling (`sScriptableListMenuTemplate`, 2 pixels of
    padding to keep 16-pixel rows), the PC choice, the S.S. Tidal
    destinations, the forced START menu and the Seagallop destinations
    (`src/script_menu.c`); the party menu action list and move list
    (`src/party_menu.c`); the Bag and Battle Pyramid Bag action menus; the
    registered item list (`src/registered_items.c`, 2 pixels of padding);
    the decoration category menu; the Trader, Storyteller and Apprentice
    menus; the Union Room chat YES/NO; and the Bring X Pick Y menu
    (`src/bxpy_interface.c`, line spacing 2).
  - Not changed: message boxes and dialogue, big list screens (Bag item
    lists, PC item lists, Move Reminder), the Options menu, the Safari Zone,
    Battle Pyramid and save info windows next to the START menu, and the
    FRLG-only intro menus (`src/oak_speech.c`).
- **Continue screen** (Implemented – Validated): new main menu screen
  for a saved game (`src/continue_menu.c`, `include/continue_menu.h`,
  graphics in `graphics/continue_menu/`). Original implementation for
  this project, based on Mudskip's main menu design; **graphics from
  Mudskip's main menu** (Team Aqua's Hideout; see "Credits" in
  `docs/breezy/README.md`) (panels, buttons, scrolling pattern, party slot shadows and
  the Brendan and May mugshots), used with credit. The Mystery Gift and
  Mystery Events buttons were removed from the panel tilemaps
  (`main_tiles.bin`, `main_tiles_fem.bin`, tile rows 16–19 blanked).
  - Layout: a large CONTINUE panel with the player's mugshot (Brendan or
    May by the saved gender, and blue or red panels), the player name,
    the Pokédex count (caught, National or Hoenn as in the classic menu;
    only once the Pokédex is obtained) and the badge count; the header
    bar shows the saved location and the play time; the right side
    shows the party icons over slot shadows (fainted Pokémon do not
    move). NEW GAME and OPTION buttons below. A diagonal pattern scrolls
    in the background.
  - Controls: the D-Pad moves between CONTINUE, NEW GAME and OPTION; the
    selected button is lit and the rest of the screen is darkened (GPU
    window 0 with the darken blend effect). A confirms; B returns to the
    title screen. NEW GAME goes straight to Professor Birch's speech
    (`CB2_NewGameBirchSpeechFromContinueMenu()`, `src/main_menu.c`);
    OPTION opens the Options menu and returns to the continue screen
    with OPTION selected.
  - When it is used (`InitMainMenu()`, `src/main_menu.c`): when the save
    file is valid and the clock works, the classic menu is skipped. When
    the save is corrupted (older save loaded) or the internal battery is
    dry, the classic menu shows its message first and then opens the
    continue screen. With no saved game the classic NEW GAME / OPTION
    menu is kept. Mystery Gift and Mystery Events are not reachable from
    this screen even if they are enabled in the save (they are not used
    by the project).

- **Obedience by badge count** (Implemented – Untested):
  `GetAttackerObedienceForAction()` (`src/battle_util.c`) now sets the
  obedience level from the number of badges owned, not from which
  badges: 10 with no badge, +10 per badge (20, 30, … 80 with seven),
  and every Pokémon obeys with all eight. Before, each badge flag gave a
  fixed level (Stone 20, Knuckle 30, Dynamo 40, Heat 50, Balance 60,
  Feather 70, Mind 80; Rain: always obeys). The change was needed
  because Norman's Balance Badge (`FLAG_BADGE05_GET`) is now the second
  badge, which would have raised the level to 60 after two Gyms. With
  `B_OBEDIENCE_MECHANICS = GEN_LATEST`, the limit also applies to the
  player's own Pokémon, by their met level, so it covers caught Pokémon
  too, not only traded ones. In the vanilla badge order the result is
  the same as before. The levels per badge may be raised later (30 with
  two badges may be too low for this level curve); kept for now.

- **Dynamax disabled** (Implemented – Untested): new option
  `B_DYNAMAX_ENABLED` in `include/config/battle.h`, set to `FALSE`.
  `CanDynamax()` (`src/battle_dynamax.c`) returns `FALSE` when it is off,
  so no battler can Dynamax or Gigantamax, player or AI. Before, the
  player was already blocked (no Dynamax Band, `B_FLAG_DYNAMAX_BATTLE` =
  0), but the AI could Dynamax any Pokémon not built from trainer party
  data (trainer data marks its Pokémon with `BLOCK_AI_DYNAMAX` unless a
  Dynamax Level is set), e.g. the Lv. 2 Zigzagoon of the early rival
  battle bug below. `include/config/test.h` sets the option to `TRUE`
  so the engine's Dynamax tests still run (`make check TESTS="Dynamax"`:
  90 passed, 4 to-do). The rest of the Dynamax code (Max Moves,
  Dynamax Level data, the unused Dynamax Candy handler, the debug menu's
  Dynamax Level field) is kept unused; Gigantamax forms were already off
  (`P_GIGANTAMAX_FORMS = FALSE`) and the Dynamax items were already
  removed.
- **Terastallization disabled** (Implemented – Untested): new option
  `B_TERA_ENABLED` in `include/config/battle.h`, set to `FALSE`, same
  approach as Dynamax. `CanTerastallize()` (`src/battle_terastal.c`)
  returns `FALSE` when it is off, so no battler can Terastallize, player
  or AI. Before, the player was already blocked (no Tera Orb), but the
  AI could Terastallize any Pokémon whose Tera Type was set, which
  includes Pokémon not built from trainer party data (trainer data sets
  an invalid Tera Type unless one is given). `include/config/test.h`
  sets the option to `TRUE` so the engine's tests still run
  (`make check TESTS="(TERA)"`: 50 passed, 2 skipped because they need
  Generation VII Pokémon). `ActivateTera()` has no other caller. Tera
  Blast and Tera Starstorm stay as ordinary moves; the Tera forms were
  already off (`P_TERA_FORMS`) and the Tera items already removed.
- **Early rival battle flags fix** (Implemented – Untested): in
  pokeemerald-expansion, `RIVAL_BATTLE_TUTORIAL` (3) includes the
  `RIVAL_BATTLE_HEAL_AFTER` bit (1), and `BattleSetup_StartTrainerBattle`
  (`src/battle_setup.c`) tested `flags & RIVAL_BATTLE_TUTORIAL`, so every
  `trainerbattle_earlyrival` battle with `RIVAL_BATTLE_HEAL_AFTER` was
  also marked as the tutorial battle (`BATTLE_TYPE_FIRST_BATTLE`). In
  Emerald that battle replaces the opponent with a Lv. 2 wild Zigzagoon
  (`src/battle_controllers.c`), which the AI could also Dynamax because
  it was not built from trainer data. The check now requires both bits
  (`== RIVAL_BATTLE_TUTORIAL`). The only `RIVAL_BATTLE_HEAL_AFTER`
  battles are Tucker's in Scott's challenge (Rustboro City); the FRLG
  tutorial battles (`RIVAL_BATTLE_TUTORIAL`) and the FRLG Route 22 rival
  (flags 0) are unaffected.

- **Features provided by pokeemerald-expansion**: the Physical/Special
  split (`B_PHYSICAL_SPECIAL_SPLIT = GEN_LATEST` in
  `include/config/battle.h`) and the Fairy type are part of the base
  project and required no Breezy Emerald changes. pokeemerald-expansion
  also includes moves and abilities up to Generation IX, with learnsets,
  base stats and abilities at their latest official values (`GEN_LATEST`
  in `include/config/pokemon.h`). These are intentionally kept: only the
  available Pokémon are limited to Generations I–VI. These features are
  trusted from the base project and are not tested separately.
- **Day/night cycle**: provided by pokeemerald-expansion and enabled by
  default (`OW_ENABLE_DNS = TRUE` in `include/config/overworld.h`). The
  overworld is tinted according to the time of day, read from the
  cartridge real-time clock (RTC); on an emulator, this is the
  emulator's (usually the computer's) clock. `OW_USE_FAKE_RTC` is
  `FALSE`. The player no longer sets the wall clock (Implemented –
  Untested, see "Wall clock" in `world.md`): a new game starts with no
  time offset (`ClearSav2`), so the in-game time is the RTC time. Saves
  from earlier builds keep the offset set on their wall clock. Time periods follow
  `OW_TIMES_OF_DAY = GEN_LATEST` (`include/constants/rtc.h`): morning
  06:00–10:00, day 10:00–19:00, evening 19:00–20:00, night 20:00–06:00.
  Trusted from the base project and not tested separately.
- **Time-based evolutions and moves**: evolutions with time conditions
  (`IF_TIME` / `IF_NOT_TIME` in the species data) use the same clock,
  e.g. Eevee evolves into Umbreon at night and into Espeon at any other
  time (both with high friendship). Time-dependent move effects follow
  `B_TIME_OF_DAY_HEALING_MOVES = GEN_LATEST` (`include/config/battle.h`).
  Trusted from the base project and not tested separately.
- **Time-of-day wild encounters**: enabled
  (`OW_TIME_OF_DAY_ENCOUNTERS = TRUE` in `include/config/overworld.h`).
  pokeemerald-expansion supports a table per time of day (morning, day,
  evening, night); Breezy Emerald uses only two periods, mapped by
  `GetEncounterPeriod` in `src/wild_encounter.c`:
  - **Day** (morning + day, 06:00–19:00) uses the morning tables. In
    `src/data/wild_encounters.json`, entries without a time suffix in
    `base_label` are morning tables (`OW_TIME_OF_DAY_FALLBACK =
    TIME_MORNING`), so every table without a suffix is a day table.
  - **Night** (evening + night, 19:00–06:00) uses the night tables:
    entries whose `base_label` ends in `_Night`.
  - Where a map has no night table for an encounter method, the day
    table is used at night (`OW_TIME_OF_DAY_DISABLE_FALLBACK = FALSE`).
    Night tables exist so far for grass on Routes 115 and 121 and in Deep
    Petalburg Woods and for grass and surfing in Meteor Falls (the Route 101 and 102 night tables were
    removed) (see "Wild Encounter Changes" in
    `pokemon.md`).
  - Everything that reads the encounter tables through
    `GetTimeOfDayForEncounters` follows the same periods: wild battles,
    DexNav, match call and the Pokédex. The Pokédex area screen still
    cycles through the four time-of-day labels, but shows the tables of
    the matching period (`GetAreaEncounterTypes` in
    `src/pokedex_area_screen.c`), including the day-table fallback.
  - The clock is the one described under "Day/night cycle" above.
    A game-only clock (`OW_USE_FAKE_RTC`) was considered and not adopted
    (decision: use only the RTC/emulator clock), so night tables are
    only seen when playing between 19:00 and 06:00 by that clock.
- **Night lighting effects** (Implemented – Validated): uses the
  day/night lighting system of pokeemerald-expansion
  (`docs/tutorials/dns.md`). Only visible at night by the game clock
  (19:00–06:00), like the night wild encounter tables. Three parts:
  - **Glowing windows (light-blended colours)**: a `.pla` file next to a
    tileset palette lists colour indices that blend towards yellow at
    night instead of darkening (`TimeMixPalettes()`, `src/palette.c`;
    the build sets the colour's high bit, `tools/gbagfx/jasc_pal.c`).
    19 `.pla` files added: general 04; Ever Grande 08; Fallarbor 07;
    Fortree 08; Lavaridge 06; Lilycove 06; Mauville 07, 10, 11; Mossdeep
    08; Pacifidlog 09; Petalburg 06, 07, 09; Rustboro 06; Slateport 06,
    12; Sootopolis 06, 10. A `.pla` change alone does not rebuild the
    palette: touch the `.pal` file or run a clean build.
  - **Night palettes**: `swapPalettes` in `src/data/tilesets/headers.h`
    blends a palette with its night version (stored in slot
    `(slot + 9) % 16`): General 4, Petalburg 9, Slateport 6, Fallarbor 7,
    Lilycove 6, Mossdeep 8, Ever Grande 8, Pacifidlog 9, Sootopolis 6.
  - **Lights (object events)**: `OBJ_EVENT_GFX_LIGHT_SPRITE` objects, type
    in the Sight Radius/Berry Tree ID field (`LIGHT_TYPE_BALL` lamps,
    which flicker; `LIGHT_TYPE_PKMN_CENTER_SIGN`;
    `LIGHT_TYPE_POKE_MART_SIGN`), invisible by day. 30 placed, listed in
    `world.md` ("Night lights").
  - Source: the tileset, palette and map adjustments of the upstream
    commit `a5b079d8` ("REVERT ME TO RESTORE HOENN MAP ADJUSTMENTS"),
    applied by hand to the current files, not by reverting the commit:
    - The general tileset (6 tiles, 8 metatiles and attributes, palettes
      04 and 13) and the Rustboro tileset (23 tiles, 15 metatiles,
      palettes 06 and 10) were merged with the project's own changes
      (Rock Climb metatiles 54, 55, 417, 425 and tiles 46, 47, 62, 63 in
      general; Deep Petalburg Woods metatiles 350–354 and tiles 108–111
      in Rustboro), which were kept unchanged. The upstream commit also
      added one Rustboro metatile (local 350) with no attributes and no
      use in any map; it was left out, so the project's metatiles keep
      their numbers.
    - The other tilesets (Dewford, Fallarbor, Fortree, Lavaridge,
      Lilycove, Mauville, Mossdeep, Pacifidlog, Petalburg, Slateport,
      Sootopolis, Ever Grande palettes) were taken as in the upstream
      adjustment; they had no project changes.
    - Metatile numbers are unchanged, so map layouts are not affected,
      except Lavaridge Town (`data/layouts/LavaridgeTown/map.bin`): the
      metatiles under the two hot spring old women are normal hot spring
      water (upstream fix for shadows), and the first old woman faces
      down and left.
- **Type icons in battle** (Implemented – Untested): `B_SHOW_TYPES` in
  `include/config/battle.h` is `SHOW_TYPES_SEEN` (was `SHOW_TYPES_NEVER`).
  While the player chooses a move, small type icons appear next to each
  Pokémon's HP bar (`src/type_icons.c`). A species the player has not seen
  yet shows "?" icons instead of its types; a species is marked as seen at
  the end of the battle in which it was sent out, so the "?" only shows in
  the first battle against a new species (the expansion's own system,
  unchanged). The icons show the current types (type changes, Illusion and
  Terastallization handled by the expansion).
- **Day/night tint in battles** (Implemented – Validated): battles take
  the time-of-day tint of the overworld. Only on maps with natural light
  (`MapHasNaturalLight()`: towns, cities, routes and ocean routes, with
  `OW_ENABLE_DNS = TRUE`); battles in buildings, caves and other maps are
  not tinted. Uses the same tint as the overworld for each period of the
  game clock (morning, evening, night; no tint by day).
  - **Settings** (new, `include/config/battle.h`, all at the defaults of
    the source branch): `B_APPLY_DNS_TO_BACKGROUND = TRUE` (battle
    background and healthbox shadow), `B_APPLY_DNS_TO_SPRITES = TRUE`
    (Pokémon, trainer and Poké Ball sprites; not vanilla behaviour),
    `B_SPRITE_BLEND_LEVEL = 100` (sprite tint strength, 0–100),
    `B_BLEND_UI_EDGES = TRUE` (also darkens the healthbox edges; meant for
    the vanilla battle UI, which the project uses).
  - **Code**: `TimeMixPalettes()` (`src/palette.c`) has a new
    `spriteBlendWeight` argument (256 = full tint, as before, for every
    existing caller). New functions in `src/palette.c`:
    `TimeMixBattleBgPalette()` (battle background, BG palettes 2–4; only
    palettes 2 and 3 are written back to the unfaded buffer, as in the
    source branch), `TimeMixBattleHealthboxPalette()` (healthbox colours 5
    and 6) and `TimeMixBattleSpritePalette()`. New helper
    `LoadSpritePaletteWithTagAndBattleTime()` (`src/battle_gfx_sfx_util.c`).
    Tinted at: battle background load (`src/battle_bg.c`), battler sprites
    and form/Transform changes (`src/battle_gfx_sfx_util.c`), extra Pokémon
    sprites of move animations (`src/battle_anim_mons.c`), trainer front
    and back pics (`src/battle_gfx_sfx_util.c`, `src/battle_controllers.c`,
    `src/reshow_battle_screen.c`), and Poké Balls in battle (`LoadBallGfx()`
    has a new `inBattle` argument; the summary screen ball is not tinted).
  - With `B_SPRITE_BLEND_LEVEL = 100`, the sprite tint strength follows
    `gTimeBlend.weight`, as in the source branch (the strength is computed
    from that weight, not fixed); not checked in-game yet.
  - **Source**: Kasen's "Use DNS in battles" feature branch (Team Aqua's
    Hideout feature branch list; `Kasenn/pokeemerald-expansion-kasen`,
    branch `battle-dns`, commit `0a3fba5e12`), written for
    pokeemerald-expansion 1.14.2. Ported by hand to 1.18 (not merged):
    - 1.18 loads trainer palettes by tag in different places, so the tint
      was applied at the new places; the source branch's change to the
      intro ball throw was not needed (1.18 no longer loads a palette
      there).
    - Changes from the source: the healthbox palette is found by its tag
      instead of assuming sprite palette slot 4; tagged palettes (trainers,
      Poké Balls, healthbox) are only tinted when freshly loaded, so they
      are never darkened twice; the background/healthbox check uses "or"
      (the source used "and", which darkened the healthbox shadow at night
      on maps without natural light, such as caves).
- **Hidden Abilities** (Implemented – Validated): obtainable through the
  DexNav (see the DexNav entry below). Decision: no other source.

- **IVs/EVs display (summary screen)**: now provided by the BW-style
  summary screen (`BW_SUMMARY_IV_EV_DISPLAY = BW_IV_EV_PRECISE`, see
  "BW-style summary screen" below): the Skills page cycles STATS → IVs →
  EVs with A and shows exact values, in the party and in PC storage.
  Stats raised or lowered by the Nature are coloured red/blue
  (`BW_SUMMARY_NATURE_COLORS`). The expansion settings
  `P_SUMMARY_SCREEN_IV_EV_INFO`, `P_SUMMARY_SCREEN_IV_EV_VALUES`,
  `P_SUMMARY_SCREEN_IV_EV_TILESET` and `P_SUMMARY_SCREEN_NATURE_COLORS`
  stay enabled but now only apply to the original summary screen, which
  is only used for the enemy team sheet of Bring X Pick Y battles (not
  used in any Breezy Emerald map). That team sheet continues to hide
  IVs/EVs through the `BXPY_OPEN_TEAM_SHEET_SHOW_ENEMY_STAT_*` configs,
  which were left unchanged.
- **BW-style summary screen** (Implemented – Validated): the summary screen
  (party, PC, battle, trades, evolution and move learning, Move Reminder,
  Move Deleter, Battle Factory) is RavePossum's Generation V style summary
  screen, `src/bw_summary_screen.c`, with its graphics in
  `graphics/summary_screen/bw/` and `graphics/types_bw/`.
  - **Settings** (`include/bw_summary_screen.h`): `BW_SUMMARY_SCREEN =
    TRUE`; `BW_SUMMARY_IV_EV_DISPLAY = BW_IV_EV_PRECISE` (changed: source
    default hidden); `BW_SUMMARY_SHOW_FRIENDSHIP = TRUE` (changed: source
    default FALSE) — a heart on the Info page that fills in six steps
    (friendship 44, 88, 132, 176, 220, 255), hidden for Eggs;
    `BW_SUMMARY_SHOW_TERA_TYPE = FALSE`; `BW_SUMMARY_SHOW_CONTEST_MOVES =
    TRUE` (also hidden if `C_HIDE_CONTEST_DATA` is TRUE, which it is not).
    Other settings at the source defaults: auto-formatted move
    descriptions, Nature colours (no arrows), damage category icons, Gen 5
    status and type icons, no decapitalisation, scrolling background,
    semi-transparent UI, idle animation every 300 frames, Pokémon shadow.
  - Rename (`P_SUMMARY_SCREEN_RENAME = TRUE`) works from the Info page, also
    for Pokémon in the PC. The summary-screen Move Reminder stays disabled
    (`P_SUMMARY_SCREEN_MOVE_RELEARNER = FALSE`). HM moves can still be
    replaced and Dive cannot be forgotten underwater by the last Pokémon
    that knows it (`CannotForgetMove()`, as in the original screen).
  - Hyper Training (31/S display) is not supported by this screen; it is
    not obtainable in Breezy Emerald.
  - The original summary screen stays in the game and is still used for
    the enemy team sheet of Bring X Pick Y battles (`SUMMARY_MODE_BXPY`),
    because the BW screen does not apply the rules that hide enemy data.
  - **Code**: `ShowPokemonSummaryScreen()` and
    `ShowSelectMovePokemonSummaryScreen()` (`src/pokemon_summary_screen.c`)
    open the BW screen when `BW_SUMMARY_SCREEN` is TRUE, so every caller
    uses it without changes; `GetMoveSlotToReplace()` and
    `SummaryScreen_SetAnimDelayTaskId()` forward to it. New font
    `FONT_BW_SUMMARY_SCREEN` added at the end of the font list
    (`include/text.h`, `src/text.c`). `PokemonSummaryDoMonAnimation()`
    (`src/pokemon.c`) has a new `isShadow` argument for the shadow sprite.
    Build rules for the BW type icons in `graphics_file_rules.mk`.
  - **Source**: RavePossum's "BW Summary Screen" (Team Aqua's Hideout
    feature branch list; `ravepossum/pokeemerald-expansion`, branch
    `bw_summary_screen_expansion`, commit `83ab2da05e`), written for
    pokeemerald-expansion 1.14.0. Ported by hand to 1.18 (not merged).
    Every function changed upstream between 1.14.0 and 1.18 in the
    original summary screen was compared with the BW screen and the
    changes were applied where they matter: Pokémon in the PC through
    `PC_MON_CHOSEN`, Move Reminder state (`CanBoxMonRelearnMoves`), renaming
    PC Pokémon, multi battles (`PlayerAndPartnerSharePartyMenu`, full
    partner party layouts), Pokérus helpers, species-specific Egg sprites,
    dynamic move types in battle (correct battler), `gSpecialVar_Result`
    after choosing a move to forget, `CannotForgetMove()`, graphics
    includes (`INCGFX`), Poké Ball data (`gPokeBalls`) and the party
    globals (`gParties`).
  - **Fixes to the source**: the damage category icon is now indexed by
    `enum DamageCategory` (`DAMAGE_CATEGORY_NONE` became 0 in expansion
    1.17, so the source would show the Special icon for physical moves);
    the caught Poké Ball no longer goes through `ItemIdToBallId()`
    (`MON_DATA_POKEBALL` is already a ball ID); the BW sprite list was
    renamed (`BW_SPRITE_ARR_ID_*`) because 1.18 moved the original list into
    `include/pokemon_summary_screen.h`; the font was added at the end of
    the list instead of before `FONT_SHORT_NARROWER`, so existing font IDs
    keep their values, and it has an entry in `sNarrowerFontIds`.
- **Reusable TMs**: `I_REUSABLE_TMS` is enabled in
  `include/config/item.h`. All TMs now have item importance 1, so they
  are not consumed when used. Because of this importance flag, TMs also
  behave like other important items: the bag does not show their
  quantity, they cannot be sold, deposited in the PC or flung (Fling),
  and Poké Marts show a TM as `SOLD OUT` once the player already owns it
  (`src/shop.c`).
- **HM replacement when learning moves**: `P_CAN_FORGET_HIDDEN_MOVE` is
  enabled in `include/config/pokemon.h`. HMs can now be selected when a
  Pokémon must replace a move to learn a new one, whether through
  level-up, TM/HM use, evolution, battle learning or the Move
  Reminder/Tutor. This does not add a standalone "forget move" action:
  the Move Deleter already allowed deleting HMs, and remains the only
  way to forget a move outside a move-learning prompt.
- **HM badge requirements**: overworld HM use is still gated by Gym
  Badges and is unaffected by `P_CAN_FORGET_HIDDEN_MOVE`. Field moves
  continue to check `IsFieldMoveUnlocked()`, which requires the badge
  mapped in `gFieldMoveInfo` (`src/field_move.c`).
- **"Can Learn" field moves** (Implemented – Untested): an HM field move
  can be used by a party Pokémon that does not know it, as long as its
  species can learn the move and the player has that HM in the Bag
  (`MonCanLearnFieldMove()` and `GetFieldMoveUserPartySlot()` in
  `src/field_move.c`). Idea taken from the "QoL Field Moves" feature of
  the PokemonSanFran pokeemerald fork; implemented on the expansion's own
  field move system, not merged from it.
  - Requirements: a Pokémon that knows the move works as before (badge
    only). A Pokémon that does not know it also needs: its species can
    learn the move from its TM/HM/tutor list (`CanLearnTeachableMove()`)
    or its level-up learnset (any level), it is not an Egg, and the HM
    item is in the Bag. The check uses the move itself, not the TM/HM
    number. Only HM moves (`IsMoveHM()`) use this rule: Cut, Fly, Surf,
    Strength, Rock Climb, Rock Smash, Waterfall and Dive. Flash (TM70)
    and the other field moves still need a Pokémon that knows them.
  - Badges are unchanged: `IsFieldMoveUnlocked()` is still checked as
    before.
  - Which Pokémon is used: the first party Pokémon that knows the move;
    if none, the first one that can learn it. That Pokémon is the one
    shown in the field move animation, and if it is the following
    Pokémon, it performs the move as before.
  - Where it applies: `checkfieldmove` (`src/scrcmd.c`), used by the
    Cut tree, Rock Smash rock, Strength boulder, Waterfall, Dive (down
    and up) and Rock Climb scripts, and `PartyHasMonWithSurf()`
    (`src/field_player_avatar.c`), used when facing water. No map script
    was changed.
  - Party menu: FLY is also listed for a Pokémon that can learn it while
    HM02 is in the Bag (`SetPartyMonFieldSelectionActions()` in
    `src/party_menu.c`); choosing it without the badge shows the usual
    badge message. It is not added when the Pokémon already lists four
    field moves (menu space). The other HM moves are not added to the
    party menu: they are used by interacting with the obstacle.
- **Automatic field moves** (Implemented – Untested): with the FIELD
  MOVES option on AUTO (default), holding a direction into an obstacle
  the player is already facing uses its field move at once, without the
  "Would you like to…?" question and without text; only the field move
  animation plays (`TryStartAutoFieldMoveScript()` in
  `src/field_control_avatar.c`, checked right after walking into a
  signpost). Idea taken from the PokemonSanFran "QoL Field Moves"
  feature; implemented on the expansion's field move system.
  - Obstacles: Cut tree, Rock Smash rock, Strength boulder (activates
    Strength; the boulder is pushed on the next step while the direction
    is held), surfable water (not fast currents), a waterfall while
    surfing north, and a climbable wall (Rock Climb). Dive is not
    automatic (still A on deep water / B underwater), nor are Fly, Flash
    and the other field moves.
  - It only happens if the move can be used: the badge
    (`IsFieldMoveUnlocked()`) and a party Pokémon that knows the move or
    can learn it with the HM in the Bag (`GetFieldMoveUserPartySlot()`).
    Otherwise the player just bumps into the obstacle, with no message;
    pressing A still shows the usual messages.
  - Only tree, rock and boulder objects that use the standard scripts
    (`EventScript_CutTree`, `EventScript_RockSmash`,
    `EventScript_StrengthBoulder`) are affected. Not active while
    searching with the DexNav or during forced movement.
  - Scripts: `EventScript_CutTreeAuto`, `EventScript_RockSmashAuto`,
    `EventScript_StrengthBoulderAuto`, `EventScript_UseWaterfallAuto`,
    `EventScript_UseRockClimbAuto` (`data/scripts/field_move_scripts.inc`)
    and `EventScript_UseSurfAuto` (`data/scripts/surf.inc`). They skip
    the question and the text and reuse the common part of each field
    move (animation, follower, Rock Smash encounters and items).
  - FIELD MOVES option: AUTO / ASK in the Options menu, in place of
    BATTLE STYLE (`src/option_menu.c`). ASK keeps the old behaviour
    (press A, answer the question). Stored in `optionsFieldMovesAsk`
    (0 = AUTO), a spare bit after `optionsAutoRun` in `struct SaveBlock2`
    (`include/global.h`), so the save layout is unchanged and existing
    saves read AUTO; `SetDefaultOptions()` (`src/new_game.c`) sets AUTO.
  - **Removed** — the BATTLE STYLE option. Battles were already always
    SET (`B_FORCE_SET_STYLE = TRUE` in `include/config/battle.h`, which
    also locked the option), and this is unchanged.
- **Generation IV TM list**: `FOREACH_TM` in
  `include/constants/tms_hms.h` now lists 92 TMs in the official
  Generation IV order (TM51 Roost … TM92 Trick Room); TM01–TM50 are
  unchanged. In `FOREACH_HM`, Flash was replaced by Rock Climb, so HM05
  is Rock Climb and Flash is TM70. The TM/HM pocket was enlarged from 64
  to 100 slots (`BAG_TMHM_COUNT` in `include/constants/global.h`) so it
  can hold every TM and HM. This changes the save layout and breaks
  saves from earlier builds. Item data: `src/data/items.h`
  (`ITEM_TM_ROOST` … `ITEM_TM_TRICK_ROOM`, `ITEM_HM_ROCK_CLIMB`). See
  `moves.md` for the full list.
- **TM list up to Generation IX**: `FOREACH_TM` continues after TM92 with
  208 moves from the Generation V–IX TM lists and the Sword/Shield TRs
  (TM93 Hone Claws … TM300 Upper Hand; see `moves.md`).
  - Items: pokeemerald-expansion only had item IDs up to TM100.
    `ITEM_TM101`–`ITEM_TM300` were added at the end of `enum Item`
    (`include/constants/items.h`; IDs 874–1073 when added, 784–983 after
    the first renumbering and 670–869 after the second, see "Removed
    items" below).
    `ITEMS_COUNT` was 1074 when they were added, which required the
    11-bit held item field (see "Raised engine limits" below). The
    `ITEM_TM_<MOVE>`/`ITEM_HM_<MOVE>` aliases were moved to the end of the
    enum, after `ITEM_FIELD_ARROW`, and the TM aliases use a 301-entry
    number list (`TM_NUMBERS_301`) and an extra recursion level
    (`RECURSIVELY_2(RECURSIVELY(...))`), because `NUMBERS_256` and a
    single `RECURSIVELY` stop at 255 entries.
  - Item data: TM93–TM300 entries in `src/data/items.h` (the placeholder
    TM93–TM100 entries were replaced), price ¥3000, reusable, with no
    `description`. `GetItemDescription()` (`src/item.c`) returns, for a
    TM/HM item without a description, the description of its move,
    rewrapped with `BreakStringAutomatic()` to 3 lines of 108 pixels (the
    item description boxes of the Bag, shops and PC). If it does not fit
    in the normal font, the narrow font is used, then the narrower font
    (a font control code is added at the start of the text). Based on the
    font glyph widths, 195 descriptions fit in the normal font, 12 need
    the narrow font and 1 (Uproar) needs the narrower font; this is an
    estimate until checked in-game. The "Item descriptions fit on Bag and
    Shop Screen" test (`test/text.c`) skips items without a description,
    since these are wrapped when shown.
  - The TM/HM pocket was enlarged from 100 to 308 slots
    (`BAG_TMHM_COUNT`), adding 832 bytes to `SaveBlock1`. Estimated
    `SaveBlock1` size before this change: 13308 of 15872 bytes (measured
    with a host compiler, not the GBA toolchain; the build checks the
    real size with a static assert in `src/save.c`). Breaks saves from
    earlier builds. Measured with the GBA toolchain after the Mail system
    was removed: 13524 bytes, the value now expected by the "SaveBlock1
    is backwards compatible" test (`T_SAVEBLOCK1_SIZE` in `test/save.c`,
    was the upstream 15568). The bag item list allocated when the Bag opens
    (`MAX_POCKET_ITEMS` in `src/item_menu.c`) grows to 309 entries
    (about 8 KB more heap).
  - The TM/HM pocket shows TM numbers with three digits (existing
    behavior of `GetItemNameFromPocket()` when there are 100 or more
    TMs).
  - Learnsets are generated at build time
    (`tools/learnset_helpers/make_teachables.py`); running the script
    with the new list produced learnsets for the new TMs (e.g. Poochyena
    can learn Fire Fang, Psychic Fangs and Lash Out by TM).
- **Flash without a badge**: `FIELD_MOVE_FLASH` uses `ALWAYS_UNLOCKED`
  in `src/field_move.c` (previously the Knuckle Badge).
- **Rock Climb as a field move**: `OW_ROCK_CLIMB_FIELD_MOVE = TRUE`
  (`include/config/overworld.h`). With it enabled, `FIELD_MOVE_ROCK_CLIMB`
  uses `BADGE_UNLOCK` with the Knuckle Badge (`FLAG_BADGE02_GET`) in
  `src/field_move.c`; the pokeemerald-expansion default was
  `ALWAYS_UNLOCKED`. The climbing field effect and the interaction check
  (`MB_ROCK_CLIMB` metatiles, `src/field_control_avatar.c`) come from
  pokeemerald-expansion.
- **Rock Climb walls (General tileset)**: four climbable-wall metatiles
  in `data/tilesets/primary/general/`. Each copies the bottom layer of a
  normal rock-cliff face and adds a top layer of small rounded
  handholds (Generation IV style) in the cliff's own colors, so they
  look like the normal cliffs with a few subtle bumps.
  Behavior `MB_ROCK_CLIMB`, layer type covered (both layers are drawn
  below the player).

  | Metatile | Label (`include/constants/metatile_labels.h`) | Copies | Use |
  |---|---|---|---|
  | `0x036` | `METATILE_General_RockClimb_RockBase` | `0x07C` | One-tile cliff face with rock below |
  | `0x037` | `METATILE_General_RockClimb_GrassBase` | `0x079` | One-tile cliff face with grass below |
  | `0x1A1` | `METATILE_General_RockClimb_TallTop` | `0x0A9` | Upper tile of a two-tile cliff face |
  | `0x1A9` | `METATILE_General_RockClimb_TallBase` | `0x091` | Lower tile of a two-tile cliff face, grass below |

  - The four metatiles and the handhold tiles were free because they belonged
    to the opened Secret Base entrances (vine `0x036`/`0x037`, red and
    yellow open caves `0x1A1`/`0x1A9`), which no map uses. The handholds
    are the primary tiles `0x2E`, `0x2F`, `0x3E` and `0x3F` (formerly
    the vine graphics, used only by `0x036`/`0x037`), palette 3: one
    4×4 rounded handhold per tile, color indices 11 (body), 10
    (highlight), 12 and 14 (shadow); the cliff face is mostly 13/14. No
    other metatile or tile of the General tileset changed, so no map
    looks different.
  - `0x1B1` (blue open cave) is still unused and free for another
    variant (e.g. side walls or another cliff base).
  - Only straight walls of these General rock cliffs are covered. Side
    walls (east/west climbing, which moves diagonally) and the cliffs of
    secondary tilesets (e.g. Fallarbor, Lavaridge, caves) have no
    climbable version yet.
  - **Rules for placing the walls (Porymap)**: set collision to
    impassable on every wall tile, otherwise the player can walk onto
    it without the HM. The player climbs in a straight line while the
    next tile is a Rock Climb wall, then jumps one more tile; that
    landing tile (at both ends) must be walkable and free of objects,
    because the code does not check it. Wall elevation still needs to be
    verified in game.
  - Only one wall is placed so far: the test wall on Route 116 (one
    `0x1A1` tile at (54, 8), see `world.md`). Climbing it up and down,
    the badge check and the look of the handholds were tested in game
    (2026-12-10).
- **Bag pocket capacities**: `enum BagCounts` in
  `include/constants/global.h`. Items 30 → 150, Key Items 30 → 50,
  Poké Balls 16 → 30, Berries 46 → 70; TMs & HMs were 100 at the time
  (now 308, see "TM list up to Generation IX"). Each slot
  is 4 bytes of save data, so the bag grows by 712 bytes in
  `SaveBlock1` (space freed by the Secret Base reduction; the build
  checks the save size with a static assert in `src/save.c`). Breaks
  saves from earlier builds. The PC item storage (`PC_ITEMS_COUNT`, 50)
  is unchanged. The bag item list is allocated on the heap when the bag
  opens and grows with the largest pocket (`MAX_POCKET_ITEMS` in
  `src/item_menu.c`).
- **Bag auto-sorting**: `UpdatePocketItemList()` in `src/item_menu.c`
  runs whenever a pocket's list is rebuilt: when the Bag opens, after an
  item message closes, and after an item is used, tossed, sold or
  removed. It now sorts the Items pocket by
  type (`SORT_BY_TYPE`: item `sortType` category, then alphabetically;
  category order is `enum ItemSortType` in `include/item.h`, unchanged)
  and the Poké Balls pocket by index (item ID order: Poké Ball, Great
  Ball, Ultra Ball, Master Ball, …). TMs/HMs and Berries were already
  sorted by index. `CompareItemsByIndex()` gained a Poké Balls case
  (it previously only handled TMs/HMs and Berries). Items and Poké Balls
  can no longer be reordered with SELECT (`CanSwapItems()`), as with TMs
  and Berries. The START sort menu is unchanged; a manual sort of these
  two pockets lasts until the list is next rebuilt.
- **Medicine pocket** (Implemented – Validated): a sixth Bag pocket,
  MEDICINE, between ITEMS and POKé BALLS (`POCKET_MEDICINE` in
  `enum Pocket`, `include/constants/item.h`). Pocket order with ←/→:
  Items, Medicine, Poké Balls, TMs & HMs, Berries, Key Items.
  - Capacity: `BAG_MEDICINE_COUNT` = 40 slots, taken from the Items
    pocket (`BAG_ITEMS_COUNT` 150 → 110; `include/constants/global.h`),
    so `struct Bag` (`include/global.h`, new `medicine` array after
    `items`) and the save keep the same size. The Items pocket was not
    cut to 100 because about 101 different Items-pocket items have a
    source in the game (world viewer data); 39 items use the Medicine
    pocket, so they all fit. The bag layout changes, so saves from
    earlier builds are not supported.
  - Items moved from Items to Medicine (`.pocket` in `src/data/items.h`,
    39 items, chosen by their sort type): health recovery (Potion, Super
    Potion, Hyper Potion, Max Potion, Full Restore, Revive, Max Revive,
    Fresh Water, Soda Pop, Lemonade, Moomoo Milk, Energy Powder, Energy
    Root, Revival Herb, Berry Juice, Sacred Ash, Sweet Heart), status
    recovery (Heal Powder, Antidote, Paralyze Heal, Burn Heal, Ice Heal,
    Awakening, Full Heal, Lava Cookie, Honey), PP recovery (Ether, Max
    Ether, Elixir, Max Elixir), vitamins and PP boosters (HP Up, Protein,
    Iron, Calcium, Zinc, Carbos, PP Up, PP Max) and Rare Candy. X items,
    flutes and Berries are unchanged.
  - Behaves like the Items pocket: same actions (Use, Give, Toss),
    always sorted by type, items cannot be swapped with SELECT
    (`src/item_menu.c`). The Bag picture reuses the Items pocket picture
    (`src/item_menu_icons.c`); the pocket name is "MEDICINE"
    (`gPocketNamesStringsTable`, `src/strings.c`), also used in the
    "put away in the … POCKET" message. The debug "give all items" option
    also fills the Medicine pocket (`src/debug.c`).
  - Item scripts: the pocket name used by `giveitem`, `finditem`,
    hidden items and `putitemaway` comes from `STDSTRING_MEDICINE`
    ("MEDICINE", `include/constants/script_menu.h`,
    `src/data/script_menu.h`), with a `POCKET_MEDICINE` case in both
    pocket switches of `data/scripts/obtain_item.inc`. Without it, a
    Medicine item ended the script early (no message; Poké Balls on the
    ground and hidden items were not picked up). The Lilycove Department
    Store rooftop vending machines (Fresh Water, Soda Pop, Lemonade) also
    name the MEDICINE pocket.
  - Not changed: the external-tool fields in `src/rom_header_gf.c` (no
    field for the new pocket; `bagCountItems` now reads 110), the PC
    item storage (50) and the Battle Pyramid bag.
- **Removed items**: removed items lose their constant
  (`include/constants/items.h`), their entry in `src/data/items.h`, their
  icon and palette (`src/data/graphics/items.h`, `include/graphics.h` and
  the files in `graphics/items/`) and every use in code and tests. After
  the last removal, every item ID in `enum Item`
  (`include/constants/items.h`) was renumbered in its existing order with
  no gaps: items 1–983 (Poké Ball = 1, Cheri Berry = 425, TM01 = 493,
  HM08 = 600, TM300 = 983), so `ITEMS_COUNT` is now 984 (was 1074). The
  order of the items, the contiguous TM/HM and Berry ranges and every
  alias are unchanged; only the numeric values moved. Breaks saves from
  earlier builds (items in the Bag, PC and held items are stored by ID).
  The 11-bit held item field is kept, so there is room for more items.
  A second review of out-of-scope items followed (its removals are
  listed below after Mail). After it, the item IDs were renumbered again
  the same way: items 1–869 (Poké Ball = 1, Cheri Berry = 360, TM01 =
  428, HM08 = 535, TM101 = 670, TM300 = 869), so `ITEMS_COUNT` is now
  870. This also breaks saves from earlier builds. The raw encrypted
  Pokémon data in `test/pokemon.c` still stores the old Oran Berry ID
  (520), which the test expects as is.
  - Max Mushrooms, Balm Mushroom, Bottle Cap, Gold Bottle Cap. The
    Pickup table (`sPickupTable` in `src/battle_script_commands.c`) had
    the Balm Mushroom (levels 21+) and the Bottle Cap (levels 71+); their
    shares were added to the Nugget and the Big Nugget so every level
    range still adds up to 100%. Nugget: 4/8/8/8/8/10/8/10% for levels
    21+ to 91+ (was 3/4/4/4/4/5/4/5%). Big Nugget: 1/1/1/1/4/6/5/6% (was
    1/1/1/1/4/5/4/5%). Tests that used Max Mushrooms were removed
    (`test/battle/ability/opportunist.c`, `test/battle/ability/contrary.c`,
    `test/battle/item_effect/increase_stat.c`); the item effect
    `EFFECT_ITEM_INCREASE_ALL_STATS` itself is unchanged.
  - EV feathers (Health, Muscle, Resist, Genius, Clever and Swift
    Feather), Ability Capsule, Ability Patch, the 21 Mints, Exp. Candy
    XS/S/M/L/XL and Dynamax Candy. None of them had a source in Hoenn or
    any other use in code or tests. The engine code they used is kept
    unused (their field-use functions in `src/item_use.c` and the feather
    item effects), because other items or future features may rely on it.
    The Rare Candy is kept.
  - Relics (Relic Copper, Silver, Gold, Vase, Band, Statue and Crown)
    and the Pretty Feather: items whose only use was to be sold. The
    Relics had no source in Hoenn. The Pretty Feather was the common
    wild held item (`itemCommon`) of Wingull and Pelipper
    (`src/data/pokemon/species_info/gen_3_families.h`); both now have no
    wild held item. The `ITEM_TYPE_RELIC` sort type (`include/item.h`)
    is kept unused.
  - Mulch (Growth, Damp, Stable, Gooey, Rich, Surprise, Boost and Amaze
    Mulch) and the Mulch system, keeping Emerald's Berry mechanics. Mulch
    was already unusable (`OW_BERRY_MULCH_USAGE` was `FALSE`) and had no
    source in Hoenn. Removed: the `OW_BERRY_MULCH_USAGE` option
    (`include/config/overworld.h`), every Mulch effect on Berry growth,
    soil drying, yield, regrowth and mutation chance (`src/berry.c`), the
    Mulch specials (`PlayerHasMulch`, `Bag_ChooseMulch`,
    `ObjectEventInteractionApplyMulch`) and their branches in
    `data/scripts/berry_tree.inc`, the Bag's Mulch selection mode
    (`ITEMMENULOCATION_BERRY_TREE_MULCH`, `src/item_menu.c`,
    `src/strings.c`) and the "FERTILIZE / PLANT BERRY" multichoice
    (`MULTI_BERRY_PLOT`). Berry trees behave exactly as before, since no
    tree could hold Mulch. The 4-bit `mulch` field of `struct BerryTree`
    (`include/global.berry.h`) is now `unused`, so the save layout does
    not change.
  - Apricorns (Red, Blue, Yellow, Green, Pink, White and Black
    Apricorn). They had no source and no use in Hoenn. Their entries were
    removed from `enum ApricornType` (`include/constants/apricorn_tree.h`).
    The expansion's apricorn tree feature itself is kept: it has no trees
    (`APRICORN_TREE_COUNT` is 0), uses no save space, and its trees can
    still give Berries if it is ever used. The disabled example tree in
    `src/data/apricorns.h` now gives an Oran Berry.
  - Poké Balls that are not in Emerald: Heal, Dusk, Quick, Level, Lure,
    Moon, Friend, Love, Fast, Heavy, Dream, Sport, Park, Beast, Cherish
    and Strange Ball. The 12 Emerald balls are kept (Poké, Great, Ultra,
    Master, Premier, Net, Nest, Dive, Timer, Repeat, Luxury and Safari
    Ball). None of the removed balls had a source in Hoenn. Only the
    items were removed: the engine's ball types (`enum PokeBall`), their
    sprites and catch-rate formulas are kept, so a Pokémon can still be
    shown in any ball (for example a trainer Pokémon with a `Ball:` set,
    or the Strange Ball used as fallback). In `gPokeBalls`
    (`src/pokeball.c`) these balls now have no item (`ITEM_NONE`), so
    `HasAtLeastOnePokeBall()` (`src/item.c`) and the debug menu's "fill
    Poké Balls pocket" option (`src/debug.c`) skip them. Tests that only
    covered removed balls were removed (Heavy Ball in
    `test/battle/move_effect/autotomize.c`,
    `test/battle/hold_effect/float_stone.c` and
    `test/battle/ability/light_metal.c`; Dream Ball in
    `test/battle/ability/comatose.c`); the Fast and Strange Ball cases
    were removed from `test/battle/ability/ball_fetch.c` and the Quick
    Ball cases from `test/battle/capture.c`, whose missing-badge malus
    test now throws an Ultra Ball (expected odds recalculated: 100, 80,
    64 and 51 instead of 250, 200, 160 and 128). The "ball data is
    properly set" test in the same file skips balls with no item.
  - Mail (the 12 Mail items: Orange, Harbor, Glitter, Mech, Wood, Wave,
    Bead, Shadow, Tropic, Dream, Fab and Retro Mail) and the whole Mail
    system. Every Mail source in the world had already been replaced (see
    "Mail Sources Replaced" in `world.md`). Removed:
    - the Mail screen and data (`src/mail.c`, `src/mail_data.c`,
      `include/mail.h`, `graphics/mail/`) and the Mail item icons;
    - the `ITEM_TYPE_MAIL` sort type and the Bag's CHECK action
      (`src/item_menu.c`). `ITEM_USE_MAIL` was renamed `ITEM_USE_NONE`
      (value 0, the Bag's use callbacks are indexed from 1);
    - the party menu's MAIL / READ / TAKE submenu, writing Mail when an
      item is given and the "MAIL must be removed" check
      (`src/party_menu.c`). Held items in the party menu and the trade
      screen always use the normal held item icon;
    - the PC's MAILBOX option (`src/player_pc.c`, `src/menu_specialized.c`):
      the PC menu now shows ITEM STORAGE, DECORATION (bedroom PC only)
      and TURN OFF;
    - Mail in trades (link trades, Union Room and in-game trades:
      `src/trade.c`, `src/data/trade.h`, `src/union_room.c`), in the Day
      Care (Mail kept with a deposited Pokémon, `src/daycare.c`,
      `data/scripts/day_care.inc`) and in Record Mixing
      (`src/record_mixing.c`);
    - the Mail Easy Chat screen (`src/easy_chat.c`). The Easy Chat word
      MAIL (`EC_WORD_MAIL`) is kept;
    - Mail handling in evolution (Shedinja), the battle check for items
      that cannot be swapped or stolen (`src/battle_util.c`), the Mystery
      Event script and the Pokémon storage system.
    The functions that convert species for the Trainer Card icons
    (`SpeciesToMailSpecies`, `MailSpeciesToSpecies`) were moved to
    `src/pokemon_icon.c`, unchanged. Save data: the Mail array in
    `SaveBlock1` (16 Mail), the Mail of each Day Care slot
    (`struct DaycareMon`) and the Mail index of party Pokémon
    (`struct Pokemon`, `MON_DATA_MAIL`) were removed. Breaks saves from
    earlier builds. Tests that only covered Mail were removed
    (`test/battle/move_effect/trick.c`,
    `test/battle/move_effect/bestow.c`, `test/battle/ai/ai_doubles.c`).
    The Easy Chat and party menu Mail strings were removed from
    `src/strings.c`.
  - Z-Move, Terastal and Dynamax items, since these mechanics are not
    part of the project: the 35 Z-Crystals, the Z-Power Ring, the 19 Tera
    Shards (including the Stellar Tera Shard), the Tera Orb, the Dynamax
    Band, the Wishing Piece, Armorite Ore and Dynite Ore. None had a
    source in Hoenn. The engine code for these mechanics is kept unused:
    - `HasPlayerUnlockedGimmick()` (`src/battle_gimmick.c`) now only
      unlocks Mega Evolution (Mega Ring), so the player can never use
      Ultra Burst, Z-Moves, Dynamax or Terastallization;
    - Dynamax and Terastallization are also blocked for the AI (see
      "Dynamax disabled" and "Terastallization disabled" in
      "Implementation Notes");
    - the signature Z-Move table was removed from `src/battle_z_move.c`
      (`GetSignatureZMove()` always returns `MOVE_NONE`), and Arceus no
      longer changes form when holding a Z-Crystal
      (`src/data/pokemon/form_change_tables.h`; the Plates still work).
      The Ultra Burst entries of Necrozma were removed from the same file
      (Necrozma is outside the Pokédex and only built in the tests);
    - commented-out Z-Crystal and Tera Shard references were removed from
      `src/data/types_info.h`.
    Tests that need Z-Crystals were removed: the files
    `test/battle/gimmick/zmove.c`, `test/battle/ai/gimmick_z_move.c`,
    `test/battle/form_change/ultra_burst.c`,
    `test/battle/ability/neuroforce.c` and
    `test/battle/move_effect/extreme_evoboost.c`, the Z-Move animation
    tests in `test/battle/move_animations/all_anims.c` (its gimmick form
    change animation test keeps Mega Evolution and Primal Reversion) and
    the Z-Move tests in other files (Trick, Bestow, Protect, Embargo,
    Grudge, Knock Off, Corrosive Gas, Red Card, Guardian of Alola, the
    -ate abilities, Normalize, Commander, Dazzling, Cursed Body,
    Illusion, Dancer, Pickpocket and the trainer slides). Tests of
    Terastallization and Dynamax that do not use these items are
    unchanged.
  - Mochi (Health, Muscle, Resist, Genius, Clever, Swift and Fresh-Start
    Mochi), the Legends: Arceus items (Jubilife Muffin, Remedy, Fine
    Remedy, Superb Remedy, Aux Evasion, Aux Guard, Aux Power, Aux
    Powerguard, Choice Dumpling, Swap Snack and Twice-Spiced Radish),
    items only meant to be sold (Pokéshi Doll, Big Bamboo Shoot, Tiny
    Bamboo Shoot and Strange Souvenir), the Glimmering Charm and Max
    Honey. None had a source in Hoenn. Their item effects in the engine
    are kept unused. Tests that only used them were removed (Jubilife
    Muffin in `test/battle/item_effect/cure_status.c` and
    `test/battle/hold_effect/berserk_gene.c`, Max Honey in
    `test/battle/item_effect/revive.c`).
  - Gems (the 18 type Gems, Normal Gem to Fairy Gem). None had a source
    in Hoenn; the Normal Gem was only listed in the Generation 6 Rock
    Smash item table (`src/data/rock_smash_items.h`), which is unused
    because `OW_ROCK_SMASH_ITEMS` is `GEN_3`, and was removed from it.
    The Gem hold effect (`HOLD_EFFECT_GEMS`) stays in the engine,
    unused. `test/battle/hold_effect/gems.c` and the tests that only
    covered Gems were removed (Acrobatics, spread moves, confusion self
    hit, damage formula, Symbiosis and Sticky Hold). Tests that only
    used a Gem incidentally were adapted: Splash and Future Sight no
    longer use one, Incinerate is only tested with a Berry, and the AI
    switching test "AI will switch out if all moves deal zero damage"
    now gives Mantine an Air Balloon instead of a Water Gem (the item
    is still removed on the first turn, so Poltergeist then fails).
  - Linking Cord. It had no source in Hoenn. Its evolution entries
    (`EVO_ITEM`) were removed from Kadabra, Machoke, Graveler (and
    Alolan Graveler, a disabled form), Haunter, Boldore, Gurdurr,
    Phantump and the 4 Pumpkaboo sizes; these species still evolve at
    level 36 or by trade (see `pokemon.md`).
  - Regional specialties from other regions (Pewter Crunchies, Rage
    Candy Bar, Old Gateau, Casteliacone, Lumiose Galette, Shalour Sable
    and Big Malasada; also the `ITEM_RAGECANDYBAR` alias). None had a
    source in Hoenn. The Lava Cookie, Hoenn's specialty, is kept. Their
    tests in `test/battle/item_effect/cure_status.c` were removed, and
    the confusion tests there and in
    `test/battle/hold_effect/berserk_gene.c` now only use Full Heal,
    Heal Powder and the Lava Cookie.
  - Oval Charm, Catching Charm and Exp. Charm. None had a source in
    Hoenn. Their effects were removed from the code: the Oval Charm's
    higher Day Care egg chance (`src/daycare.c`), the Catching Charm's
    doubled critical capture odds (`src/battle_script_commands.c`; the
    `B_CATCHING_CHARM_BOOST` config in `include/config/battle.h` was
    removed with it) and the Exp. Charm's 1.5x experience
    (`src/battle_script_commands.c`). The Shiny Charm is kept, unobtainable
    (see "Vanilla Shiny odds, no Shiny Charm").
  - Poké Radar. It had no source in Hoenn and was not implemented in
    pokeemerald-expansion (its field use only said it could not be
    used); the DexNav covers its purpose.
- **Items kept although out of scope**: items that only serve Pokémon
  outside the Generation I–VI Pokédex stay in the code, unobtainable,
  because removing them would mean editing the data of species that are
  disabled in the game (`P_GEN_7_POKEMON`, `P_GEN_8_POKEMON` and
  `P_GEN_9_POKEMON` are `FALSE`, but the expansion's test build enables
  them) and about 25 test files, with no effect on the game. They must
  not be given a source. They are: the evolution items of Generation
  VII–IX species (Sweet Apple, Tart Apple, Syrupy Apple, Cracked Pot,
  Chipped Pot, the 7 Sweets, Metal Alloy, Peat Block, Black Augurite,
  Auspicious Armor, Malicious Armor, Leader's Crest, Gimmighoul Coin,
  Unremarkable Teacup, Masterpiece Teacup, Scroll of Darkness, Scroll of
  Waters), the form items of Generation VII–IX species (the 17
  Memories, Rusted Sword, Rusted Shield, N-Solarizer, N-Lunarizer, Reins
  of Unity, the 3 Ogerpon masks, the 4 Nectars, Booster Energy) and the
  Generation VIII fossils (Fossilized Bird, Fish, Drake and Dino, and
  the Galarica Twig). The Galarica Cuff and Galarica Wreath are also
  kept: they only evolve Galarian Slowpoke, and regional forms are
  disabled (see `pokemon.md`).
- **Modern competitive held items kept**: the Ability Shield, Clear
  Amulet, Covert Cloak, Loaded Dice, Mirror Herb, Punching Glove, Fairy
  Feather and Berserk Gene stay in the game. They work, fit the goal of
  creating difficulty through held items, and may be given to trainers
  or placed as rewards later. None has a source in Hoenn yet.
- **Mega Stones of non-legendary Pokémon kept, unobtainable**: Mega
  Evolution is restricted to legendary, sub-legendary and mythical
  Pokémon (see "Mega Evolution" below), but the other 84 Mega Stones
  (Venusaurite to Glimmoranite, every `HOLD_EFFECT_MEGA_STONE` item
  except Mewtwonite X/Y, Latiasite, Latiosite, Heatranite, Darkranite,
  Diancite and Zygardite) stay in the code. Removing them would mean
  editing about 88 Mega form entries in
  `src/data/pokemon/form_change_tables.h` and deleting or rewriting
  110 tests (97 of them test Mega Evolution itself or Mega-only
  abilities such as Parental Bond and Aerilate), for about 24 KB of
  ROM; the Mega forms themselves would stay in the species data. None
  has a source in Hoenn. They must not be given a source, and trainers
  must not hold them.
- **Raised engine limits for a larger TM list**: preparation for more
  than 255 TMs/HMs and more than 1023 items; no gameplay change by
  itself.
  - The held item of a stored Pokémon (`heldItem` in
    `struct PokemonSubstruct0`, `include/pokemon.h`) uses 11 bits instead
    of 10 (item IDs up to 2047), taking one bit from the unused field
    right after it. The structure size is unchanged and existing saves
    stay compatible (the unused bits were always 0). This is the
    approach suggested by the comment above `sBoxPokemonConstantsFit` in
    `src/pokemon.c`.
  - Bag list counters that were 8-bit (maximum 255) are now 16-bit:
    `numItemStacks` and `numShownItems` in `struct BagMenu`
    (`include/item_menu.h`), the return value of `GetItemListPosition()`
    (`src/item_menu.c`), and the `totalItems` parameter of
    `SetCursorWithinListBounds()` and `SetCursorScrollWithinListBounds()`
    (`src/menu_helpers.c`).
  - Loops over a whole pocket or over all TMs/HMs that used an 8-bit
    counter, and would never end with more than 255 entries, now use a
    32-bit counter: `IsBagPocketNonEmpty()` (`src/item.c`) and
    `IsDomePopularMove()` (`src/battle_dome.c`).
  - The Game Freak ROM header (`src/rom_header_gf.c`) stores the TM/HM
    pocket size in an 8-bit field (`bagCountTMHMs`), so 308 did not fit
    and the build failed. The field now holds 255 when the pocket is
    larger. The header is only read by external software, not by the
    game, and its layout is unchanged.
- **Last Surf protection**: with `P_CAN_FORGET_HIDDEN_MOVE` enabled,
  `IsLastMonThatKnowsSurf()` (`src/party_menu.c`) no longer blocks the
  Move Deleter from deleting Surf from the only Pokémon that knows it.
  Players must therefore ensure they can re-teach Surf (the HM remains
  in the bag) or reach a Move Deleter again.
- **Dive softlock protection**: forgetting Dive while underwater on the
  only party Pokémon that knows it left the player unable to surface
  (found in testing). `CannotForgetMove()` in `src/pokemon.c` now returns
  `TRUE` for Dive when the current map is `MAP_TYPE_UNDERWATER` and at
  most one party Pokémon knows Dive, so the forget-move prompts (level-up
  in battle, evolution, TM/HM via the summary screen) show "HM moves
  can't be forgotten now." Every other case follows
  `P_CAN_FORGET_HIDDEN_MOVE`.
- **DexNav**: enabled in `include/config/dexnav.h`
  (`DEXNAV_ENABLED = TRUE`) with `USE_DEXNAV_SEARCH_LEVELS = FALSE`.
  Search level is therefore always 0 and the DexNav uses fixed level-0
  chances: 25% egg move, 8% Hidden Ability, and IV potential of 12% for
  1★, 8% for 2★ and 3% for 3★ (23% total for at least one perfect IV).
  Held items keep the existing level-0 formula; the `SEARCHLEVEL*_ITEM`
  values are unused and were left unchanged. The Hidden Ability chance
  only applies to species already caught. The DexNav is granted together
  with the Pokédex in Professor Birch's lab, right after the starter (see
  "Littleroot Town" in `world.md`):
  `LittlerootTown_ProfessorBirchsLab_EventScript_ReceivePokedex` sets
  `DN_FLAG_DEXNAV_GET` next to `FLAG_SYS_POKEDEX_GET`. Detector mode is
  not granted (no script sets `DN_FLAG_DETECTOR_MODE`). The DexNav
  flags/vars use `FLAG_UNUSED_0x881`, `FLAG_UNUSED_0x863`,
  `FLAG_UNUSED_0x883`, `VAR_UNUSED_0x40FE` and `VAR_UNUSED_0x40FF`.
  Because search levels are disabled, enabling the DexNav does not
  change the save layout. The search HUD shows the bonuses that were
  actually generated even though the internal search level is 0: the
  `MOVE:` line shows the Pokémon's first move (the egg move when one is
  generated), followed by the ability, the held item (when present) and
  the potential stars (when present). The dynamic search-level value is
  hidden: the hidden-search window omits its `SEARCH Lv. 0` line, and
  the GUI box that showed it now shows the EV yield (see below). The
  `SEARCH 0` header label remains visible because it is baked into the
  GUI art (`graphics/dexnav/gui_tiles.png` and `gui_tilemap.bin`), not
  drawn by code.
- **DexNav EV yield** (Implemented – Untested) — the
  "SEARCH LEVEL" box, which always showed "--------" because search
  levels are disabled, now shows the selected species' EV yield,
  labelled "EV YIELD". Shown as soon as the species is seen (like its
  name), "--------" otherwise. Format: amount and stat, e.g. "2 Atk",
  "1 Atk 1 SpA" (stats: HP, Atk, Def, SpA, SpD, Spe). Yields with
  three stats (e.g. Kingdra, Infernape, Mesprit) are too wide for the
  72 px window in the small font, so the narrower font is picked
  automatically (`GetFontIdToFit`). Code: `GetSpeciesEvYieldString`
  and the `USE_DEXNAV_SEARCH_LEVELS == FALSE` branch of
  `PrintCurrentSpeciesInfo` (`src/dexnav.c`). The label is part of
  the background graphics: the "SEARCH LEVEL" tiles in
  `graphics/dexnav/gui_tiles.png` (tiles 93–107) were redrawn with
  "EV YIELD" using letters from the other labels, and the bottom-left
  tile, which was shared with "SPECIES", now uses the free tile 167
  (`graphics/dexnav/gui_tilemap.bin`). If search levels are ever
  enabled, this box would show them again and the EV yield would need
  another place.
- **DexNav egg moves**: the generated egg move is picked only from the
  species' egg moves that the Pokémon does not already know
  (`GetRandomEggMove()` in `src/dexnav.c`). Previously it was picked from
  all egg moves and could duplicate a move already in the moveset (e.g. a
  Poochyena with Leer twice, since Leer is both an egg move and a
  level-13 move). If every egg move is already known, no egg move is
  given and the moveset stays unchanged. The egg move still replaces the
  first move slot, as in pokeemerald-expansion.
- **DexNav unregistering** (Implemented – Validated): in the DexNav GUI, pressing R on the species
  that is already registered (same species and same encounter type)
  unregisters it: the top bar shows `R TO REGISTER!` again and pressing R
  in the overworld does nothing until another species is registered, so
  the "not found nearby" message no longer appears for a species the
  player is no longer interested in. Pressing R on a different species
  (or the same species in another encounter type) registers it as before.
  Implemented in the R button handler of the DexNav GUI (`src/dexnav.c`);
  `DN_VAR_SPECIES` is set to 0, so the save layout is unchanged.
- **DexNav search rules**: approaching the Pokémon was made easier
  through `include/config/dexnav.h`. `DEXNAV_TIMEOUT` was raised from 15
  to 60 seconds. Two new configs, both `FALSE`, gate rules in
  `OnStep_DexNavSearch()` (`src/dexnav.c`):
  `DEXNAV_REQUIRE_CREEPING` (when `TRUE`, the Pokémon flees if the player
  is within `CREEPING_PROXIMITY` = 2 tiles without holding A to creep)
  and `DEXNAV_MONS_CAN_MOVE` (when `TRUE`, in caves and on water the
  Pokémon moves to a new spot up to 2 times as the player gets close, and
  flees if no spot is found). Holding A still makes the player creep, but
  it is no longer required. Unchanged rules: the Pokémon still flees if
  the player runs or bikes within `SNEAKING_PROXIMITY` = 4 tiles, if the
  search exceeds the timeout, and the signal is lost beyond
  `MAX_PROXIMITY` = 20 tiles.
- **DexNav Pokémon level** (Implemented – Untested): the level of a
  Pokémon found with the DexNav is computed in
  `DexNavTryGenerateMonLevel()` (`src/dexnav.c`). It starts from the
  species' level in the map's encounter table for that encounter type,
  adds 1 level for every 5 in the DexNav chain (`dexNavChain / 5`; the
  chain resets when changing maps and is capped at `DEXNAV_CHAIN_MAX` =
  100), and has a 4% chance of adding `DEXNAV_RARE_LEVEL_BONUS` levels.
  New config `DEXNAV_RARE_LEVEL_BONUS = 5` (`include/config/dexnav.h`)
  reduces that rare bonus from +10 (pokeemerald-expansion) to +5, so an
  early-game DexNav Pokémon is at most 5 levels above the map's
  encounters (plus the chain bonus). The level is capped at 100.
- **Overworld poison**: `OW_POISON_DAMAGE` set to `GEN_4` in
  `include/config/overworld.h` (previously `GEN_LATEST`, where poison
  deals no damage outside battle). Every 4 steps, each poisoned Pokémon
  in the party loses 1 HP and the screen flashes. When a Pokémon reaches
  1 HP, the poison is cured and the message "{Pokémon} survived the
  poisoning. The poison faded away!" is shown (`src/strings.c`). Pokémon
  never faint from overworld poison and lose no friendship. No damage is
  dealt inside Secret Bases. In-battle poison is unaffected.
- **Following Pokémon** (Implemented – Validated): `OW_FOLLOWERS_ENABLED`
  set to `TRUE` in `include/config/overworld.h` (was `FALSE`), using the
  pokeemerald-expansion implementation (`UpdateFollowingPokemon` in
  `src/event_object_movement.c`, `src/follower_helper.c`,
  `data/scripts/follower.inc`). Other follower settings unchanged:
  - The follower is the first non-fainted Pokémon in the party, with its
    form, shiny colours and gender; it comes out of the Poké Ball it was
    caught in (`OW_FOLLOWERS_POKEBALLS = TRUE`) and bobs while idle and
    walking (`OW_FOLLOWERS_BOBBING = TRUE`).
  - It is hidden while surfing, diving or cycling and on forced-movement
    tiles; indoors, Pokémon whose sprite is larger than 32×32 do not
    follow. It is also removed while a follower NPC walks with the player.
  - Talking to it shows a reaction based on the map, its type, the weather
    and friendship, with an emote; it can offer to use Fly.
  - In scripted scenes (`OW_FOLLOWERS_SCRIPT_MOVEMENT = TRUE`), it only
    goes back into its Poké Ball when a non-player object walks into it.
    Scripts can also use `hidefollower` and `updatefollowingmon`.
  - New flag `FLAG_FOLLOWERS_DISABLED` (0x39, was `FLAG_UNUSED_0x039`,
    `include/constants/flags.h`), assigned to `B_FLAG_FOLLOWERS_DISABLED`:
    while set, no follower is shown. It is meant for story scenes that do
    not work with a follower; no script sets it yet.
  - Not verified in-game: overworld sprites for every Generation I–VI
    species and form (the species data defines them, including forms such
    as Vivillon, Furfrou, Flabébé and Unown).
- **Wandering overworld Pokémon** (Implemented – Untested):
  `OW_MON_WANDER_WALK` set to `FALSE` in `include/config/overworld.h`
  (was `TRUE`). Pokémon object events with a wander movement type now
  stand still between steps instead of walking in place, which looked
  like "moonwalking". Currently only Mom's Delcatty and Persian use it.
- **Fishing**: `I_FISHING_MINIGAME` set to `GEN_2` in
  `include/config/fishing.h` (previously `GEN_3`). After casting, the
  dots appear as before, but pressing A during them no longer cancels the
  attempt. When a Pokémon bites ("Oh! A bite!"), there is no time limit
  and no extra rounds: pressing A at any moment hooks the Pokémon
  (`Fishing_APressNoMinigame()` in `src/fishing.c`). Base bite chances
  were raised through new configs in `include/config/fishing.h`:
  `I_FISHING_CUSTOM_BITE_ODDS = TRUE` makes the game ignore
  `I_FISHING_BITE_ODDS` and use `I_FISHING_OLD_ROD_ODDS` = 50%,
  `I_FISHING_GOOD_ROD_ODDS` = 75% and `I_FISHING_SUPER_ROD_ODDS` = 100%
  (previously 25%/50%/75% with `I_FISHING_BITE_ODDS = GEN_LATEST`).
  A lead Pokémon with Suction Cups or Sticky Hold still doubles the
  chance, capped at 100%. The other fishing boosts remain disabled.
  Since the single Fishing Rod (below), these chances belong to rod
  levels 1, 2 and 3.
- **Single Fishing Rod** (Implemented – Untested): the Old Rod item
  (`ITEM_OLD_ROD`) is renamed FISHING ROD (`src/data/items.h`; same
  description, Good Rod icon) and is the only rod given in the game.
  - Level: 1 at first; 2 after the Route 118 fisherman's GOOD BAIT
    (`FLAG_RECEIVED_GOOD_ROD`); 3 after the Mossdeep City fisherman's
    SUPER BAIT (`FLAG_RECEIVED_SUPER_ROD`). Read in `GetFishingRodLevel()`
    (`src/item_use.c`) when the rod is used. The baits are not items:
    only these flags are set (see "Fishing Rod baits" in `world.md`).
  - Encounters: each map keeps its fishing table with the Old Rod slots
    (0–1), Good Rod slots (2–4) and Super Rod slots (5–9). Each cast
    first picks one of the unlocked groups, then a slot inside it with
    the usual rates (`sFishingRodGroupChances` and
    `ChooseFishingRodGroup()` in `src/wild_encounter.c`):

    | Rod level | Old Rod slots | Good Rod slots | Super Rod slots |
    |---|---|---|---|
    | 1 | 100% | – | – |
    | 2 | 40% | 60% | – |
    | 3 | 20% | 30% | 50% |

    So the overall chance of a species is the group chance × its slot
    rate (e.g. a 70% Old Rod slot gives 28% at level 2 and 14% at level
    3). Lures still swap slots inside the chosen group.
  - Bite chance: that of the rod level (50% / 75% / 100%).
  - Not changed: the Good Rod and Super Rod items still exist (debug menu
    only, no source in the game) and fish at their own level with the
    same group mix.
- **Exp. Share**: intentionally kept as in Emerald. `I_EXP_SHARE_ITEM =
  GEN_5` and `I_EXP_SHARE_FLAG = 0` in `include/config/item.h`: the
  Exp. Share is a held item, and only the Pokémon holding it gains
  experience without battling. The Generation VI+ key item that gives
  experience to the whole party is not used. Provided by
  pokeemerald-expansion; trusted without project testing. Since
  2026-12-07 it is given by Mom at the start of the game (see
  "Littleroot Town" in `world.md`).
- **Experience gain**: intentionally kept at the modern rules provided by
  pokeemerald-expansion (`include/config/battle.h`, all `GEN_LATEST`):
  `B_SPLIT_EXP` (every participant gets full experience, not split),
  `B_SCALED_EXP` (experience weighted by the level difference),
  `B_EXP_CATCH` (experience is gained when catching a Pokémon) and
  `B_TRAINER_EXP_MULTIPLIER` (no 1.5x bonus in trainer battles). These
  reduce grinding, in line with the project's design principles. Trusted
  without project testing.
- **Mega Evolution**: approved design decisions, not implemented yet.
  - **Species**: legendary, sub-legendary and mythical Pokémon only
    (revised on 2026-12-05; mythical Pokémon were previously excluded).
    Within the Generation I–VI scope, the Mega Stones that exist for
    them are: Mewtwonite X and Y (Mewtwo), Latiasite (Latias), Latiosite
    (Latios), Heatranite (Heatran), Darkranite (Darkrai), Diancite
    (Diancie) and Zygardite (Zygarde). Rayquaza needs no stone.
  - **Primal Reversion**: included (Groudon with the Red Orb, Kyogre with
    the Blue Orb).
  - **Mega Ring**: how it is obtained is not yet defined.
  - **Mega Stones and Orbs**: when the legendary encounter has no held
    item by default, the legendary comes holding its Mega Stone or Orb.
    Rayquaza needs no stone: it Mega Evolves through Dragon Ascent. Sources
    for the remaining cases are not yet defined.
  - **Trainers**: may only use Mega Evolution with legendary,
    sub-legendary and mythical Pokémon.
    No trainer currently in use has a legendary.
  - **Current state** (verified in the code): Mega Evolution is
    unavailable to the player, because it requires `ITEM_MEGA_RING` in the
    bag (`src/battle_gimmick.c`) and no Hoenn script gives it. The Red
    and Blue Orbs are not obtainable in Hoenn maps. Kyogre (Marine Cave),
    Groudon (Terra Cave) and Rayquaza (Sky Pillar) are static encounters
    with no held item (`setwildbattle` without an item), and their
    species data define no wild held items. Latias and Latios roam
    Hoenn with no held item, but the Southern Island event version holds
    a Soul Dew (`seteventmon ... ITEM_SOUL_DEW`), so that version would
    not come with a Mega Stone under the rule above. Mewtwo has no
    Hoenn encounter. The only trainers with legendaries are the unused
    `TRAINER_BRENDAN_PLACEHOLDER` (Groudon) and
    `TRAINER_MAY_PLACEHOLDER` (Kyogre) in `src/data/trainers.party`.
- **Summary-screen Move Reminder disabled**:
  `P_SUMMARY_SCREEN_MOVE_RELEARNER` set to `FALSE` in
  `include/config/summary_screen.h` (previously `TRUE`). The moves page
  of the summary screen no longer offers to relearn moves
  (`ShouldShowMoveRelearner()` in `src/pokemon_summary_screen.c`). The
  Move Reminder NPC in Fallarbor Town is now the only way to relearn
  moves.
- **Move Reminder price**: the Fallarbor Town Move Reminder now charges
  ¥500 per move instead of a Heart Scale (see `world.md`). The money
  check happens before choosing a Pokémon, and the money is only taken
  after a move is actually taught. Heart Scales no longer have a use here.
- **Move Tutors**: the 10 Hoenn Move Tutors (see `world.md`) now charge
  ¥250 per move and can teach their move any number of times. Previously
  they were free but each could teach only once
  (`FLAG_MOVE_TUTOR_TAUGHT_*`). The `move_tutor` script macro
  (`asm/macros/event.inc`) gained an optional `price` argument: after the
  player accepts, the tutor asks "It'll cost you ¥… Is that okay?" with
  the money box visible, refuses if the player has too little money, and
  only takes the money after the move is taught. The price is set once in
  `data/scripts/move_tutors.inc` (`MOVE_TUTOR_PRICE`), and the tutors no
  longer pass their one-time flags. The flags remain defined but unused,
  so tutors already used in an old save become available again.
- **No Bag in trainer battles (player)**: new config
  `B_NO_BAG_AGAINST_TRAINERS = TRUE` in `include/config/battle.h`, checked
  first in `IsAllowedToUseBag()` (`src/battle_util.c`). In any trainer
  battle, choosing the Bag shows "Items can't be used now." Wild battles
  are unaffected, so Poké Balls and other items still work there. The
  existing `B_VAR_NO_BAG_USE` var was not used because it needs a save
  variable (not set in existing saves) and is reset to 0 after a
  whiteout (`Overworld_ResetBattleFlagsAndVars()` in `src/overworld.c`
  with `B_RESET_FLAGS_VARS_AFTER_WHITEOUT = TRUE`). The restriction is
  skipped in test builds (`TESTING`) so battle tests can still use items.
  Items can still be used from the Bag outside battle.
- **No item use by opposing trainers**: new config
  `B_NO_TRAINER_ITEMS = TRUE` in `include/config/battle.h`. When it is
  set, `BattleAI_SetupItems()` (`src/battle_ai_main.c`) no longer loads
  the trainer's bag items, so the AI never uses Potions, Full Restores,
  X items and similar items. This was previously the case for 141
  trainers with an `Items:` line in `src/data/trainers.party`; those lines
  were left in place but are ignored. Held items on trainer Pokémon (the
  `@ Item` part of each Pokémon) are unaffected. The restriction is
  skipped in test builds (`TESTING`) so AI item tests keep working.
- **Mandatory Set battle style**: new config `B_FORCE_SET_STYLE = TRUE`
  in `include/config/battle.h`. Battles always use the Set style
  (`src/battle_main.c`), so the player is not offered a free switch when
  an opposing Pokémon faints. A new game starts with SET
  (`src/new_game.c`), and the BATTLE STYLE option in the Options menu
  shows SET and cannot be changed (`src/option_menu.c`). Saves where the
  player had chosen SHIFT also use Set in battle.
- **National Pokédex without later-generation gaps**: new config
  `P_HIDE_UNSEEN_LATER_GEN_ENTRIES = TRUE` in `include/config/pokemon.h`,
  checked in `CreatePokedexList()` (`src/pokedex.c`). In the National
  Pokédex list in numerical order, unseen entries after Volcanion (#721)
  are skipped, so the numbers of disabled Generation VII–IX species do not
  appear as blank "-----" entries. The kept later-generation evolutions
  (e.g. Kingambit #983) appear, with their official number, once they
  have been seen. Unseen entries up to #721 still show as blanks, as in
  Emerald. The Hoenn Pokédex and the other sort orders, which only list
  seen or caught Pokémon, are not affected. A simple number check was
  chosen instead of looking up whether each species is enabled, because
  that lookup scans the whole species table for every entry and would
  slow down opening the Pokédex.
- **National Pokédex completion with disabled species**: `HasAllMons()`
  (`src/pokedex.c`) checks whether every National Pokédex entry has been
  caught (mythical Pokémon excepted). It now skips numbers with no enabled
  species (for example #722–#898), which would otherwise always count as
  missing and make the National Pokédex impossible to complete. In
  Emerald this decides whether the Diploma (`src/diploma.c`) shows
  "NATIONAL" instead of "HOENN"; it is also used by the FRLG-only
  Pokédex rating script and trainer card star.
