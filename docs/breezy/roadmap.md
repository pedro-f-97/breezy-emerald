# Breezy Emerald — Roadmap

Approved objectives and current implementation status.

## Status Definitions

- **Planned** — Approved, not yet started
- **In Progress** — Currently being implemented
- **Implemented – Untested** — Code complete, not yet tested in-game (see `pending-tests.md`)
- **Implemented – Validated** — Code complete and verified working in-game, or provided by pokeemerald-expansion and trusted without project testing
- **Deferred** — Not planned for now; may be reconsidered later

---

## Core Gameplay Mechanics

| Feature | Status | Notes |
|---------|--------|-------|
| Physical/Special Split | Implemented – Validated | Provided by pokeemerald-expansion (`B_PHYSICAL_SPECIAL_SPLIT = GEN_LATEST`); no project changes; trusted without project testing |
| Fairy Type | Implemented – Validated | Provided by pokeemerald-expansion; no project changes; trusted without project testing |
| Latest Moves and Abilities | Implemented – Validated | Provided by pokeemerald-expansion (up to Generation IX); intentionally kept, including updated learnsets, stats and abilities (`GEN_LATEST`); trusted without project testing |
| Day/Night Cycle | Implemented – Validated | Provided by pokeemerald-expansion (`OW_ENABLE_DNS = TRUE`); overworld tint by time of day; trusted without project testing |
| RTC Clock Only (no wall clock setting) | Implemented – Untested | The player no longer sets the wall clock; the game uses the RTC/emulator clock with no offset. Entering the player's room completes the intro's clock step. A game-only clock (`OW_USE_FAKE_RTC`) was not adopted (see `gameplay.md`, `world.md`) |
| Time-Based Evolutions and Moves | Implemented – Validated | Provided by pokeemerald-expansion; trusted without project testing |
| Night Lighting Effects | Deferred | Lit windows, lamps and signs; revisit after the map redesign |
| Pokédex Limited to Generations I–VI | Implemented – Untested | Only the available Pokémon are limited; moves, abilities and other mechanics stay up to date. Regional forms excluded; later-generation evolutions of Gen I–VI species kept, evolution methods simplified (see `pokemon.md`). Unseen National Pokédex entries after #721 hidden (`P_HIDE_UNSEEN_LATER_GEN_ENTRIES`) |
| Trade Evolutions by Level | Implemented – Untested | Trade-only evolutions also evolve at level 36 (`P_TRADE_EVO_LEVEL`); held-item trade evolutions evolve by using the item from the Bag (`I_USE_EVO_HELD_ITEMS_FROM_BAG`, see `pokemon.md`) |
| Later-Generation Evolution Methods | Implemented – Untested | Ursaluna and Wyrdeer at level 36; Kingambit with the Leader's Crest used like a stone; Annihilape by leveling up knowing Rage Fist; Kleavor, Farigiraf and Dudunsparce unchanged (see `pokemon.md`) |
| Mandatory Set Battle Style | Implemented – Untested | `B_FORCE_SET_STYLE = TRUE`; Options menu locked to SET |
| Cheaper Move Reminder and Tutors | Implemented – Untested | Move Reminder: ¥500 per move, NPC only (summary-screen relearner disabled). Move Tutors: ¥250 per move, reusable |
| No Item Use in Trainer Battles | Implemented – Untested | Player: Bag disabled in trainer battles (`B_NO_BAG_AGAINST_TRAINERS = TRUE`); Bag still available in wild battles. Trainers: bag items disabled (`B_NO_TRAINER_ITEMS = TRUE`); held items unaffected |
| Following Pokémon | Planned | Optional; revisit after the world redesign |
| Hidden Abilities | Planned | Already obtainable through the DexNav (8%, caught species only); other sources not yet defined |
| IVs, EVs, Natures | Implemented – Validated | IVs/EVs display enabled on summary; Nature display already in base game; tested in-game |
| DexNav | Implemented – Untested | No search levels; fixed chances: egg move 25%, Hidden Ability 8%, IV potential 1★/2★/3★ = 12%/8%/3%. Search HUD shows generated bonuses without search levels; dynamic search-level value hidden (GUI row `--------`, line removed from hidden-search window); `SEARCH LEVEL`/`SEARCH 0` header labels remain as GUI art; `MOVE:` shows the first move (egg move when generated). Granted with the Pokédex at Birch's lab; detector mode not granted; save layout unchanged. Search rules relaxed: 60-second timeout, creeping (holding A) not required, Pokémon do not move in caves or on water; running/biking within 4 tiles still makes it flee. Rare level bonus reduced from +10 to +5 (4% chance; `DEXNAV_RARE_LEVEL_BONUS`) |
| Reusable TMs | Implemented – Validated | Tested in-game |
| Reduced HM Restrictions | Implemented – Untested | `P_CAN_FORGET_HIDDEN_MOVE` enabled; HMs can be replaced when learning moves. Overworld badge requirements intentionally unchanged, except Flash (now TM70, no badge needed) |
| Generation IV TM List | Implemented – Untested | TM01–TM92 with official Generation IV numbering; Flash is TM70, Rock Climb is HM05 (given by Scott in Dewford Town). TM/HM pocket enlarged to 100 slots (breaks old saves). TM51–TM91 (except TM70) have no source yet; TM92 Trick Room is the Trick House final reward (see `moves.md`) |
| Rock Climb in the Overworld | In Progress | Field move enabled and unlocked by the Knuckle Badge. Planned: create climbable-wall metatiles (`MB_ROCK_CLIMB`) and place them in the maps with Porymap |
| TM List up to Generation IX | Implemented – Untested | TM93–TM300: every move from the Generation V–IX TM lists and the Sword/Shield TRs not already a TM/HM, numbered by generation; Tera Blast excluded. Descriptions use the move's description. TM/HM pocket enlarged to 308 slots (breaks old saves). No source yet (see `moves.md`) |
| Bag Space and Organization | Implemented – Untested | Larger pockets (Items 150, Key Items 50, Poké Balls 30, Berries 70; TMs & HMs 308; breaks old saves). Items pocket always sorted by type and Poké Balls pocket always sorted by index (see `gameplay.md`) |
| Remove Items Out of Scope | Implemented – Untested | Removing items that do not fit the project, one category per commit, then renumbering item IDs. Done: Max Mushrooms, Balm Mushroom, Bottle Caps, EV feathers, Ability Capsule/Patch, Mints, Exp./Dynamax Candies, Relics, Pretty Feather, Mulch, Apricorns, non-Emerald Poké Balls, Mail (items and system); item IDs renumbered with no gaps. Second review done: Z-Move, Terastal and Dynamax items, Mochi, Legends: Arceus items and other items, Gems, Linking Cord, regional specialties from other regions, Oval/Catching/Exp. Charms, Poké Radar removed; modern competitive held items kept; items for Pokémon outside the Pokédex kept, unobtainable; non-legendary Mega Stones kept; item IDs renumbered again with no gaps (items 1–869; breaks old saves) (see `gameplay.md`) |
| New Bag Pockets (Medicine, Battle Items) | Planned | Not supported by pokeemerald-expansion out of the box: needs save, bag UI, battle bag and item data changes, plus new bag sprite frames for both player genders |
| Overworld Poison (Generation IV) | Implemented – Untested | `OW_POISON_DAMAGE = GEN_4`: 1 HP lost every 4 steps; cured at 1 HP, never faints |
| Easier Fishing | Implemented – Untested | `I_FISHING_MINIGAME = GEN_2`: no reaction minigame; custom bite chances Old/Good/Super Rod = 50%/75%/100% (previously 25%/50%/75%) |
| Exp. Share (Emerald behaviour) | Implemented – Validated | Held item (`I_EXP_SHARE_ITEM = GEN_5`, `I_EXP_SHARE_FLAG = 0`); no party-wide Exp. Share; trusted without project testing |
| Modern Experience Rules | Implemented – Validated | `B_SPLIT_EXP`, `B_SCALED_EXP`, `B_EXP_CATCH`, `B_TRAINER_EXP_MULTIPLIER` at `GEN_LATEST`; intentionally kept; trusted without project testing |
| Mega Evolution (legendaries, sub-legendaries and mythicals only) | Planned | Approved: legendaries, sub-legendaries and mythicals only (revised; mythicals were previously excluded); the other Mega Stones stay in the code, unobtainable; Primal Reversion included; legendaries without a default held item come with their Mega Stone/Orb; trainers may use it only with legendaries, sub-legendaries and mythicals. Mega Ring source not yet defined. Currently unavailable (no Mega Ring obtainable) |

## Content Redesign

| Area | Status | Notes |
|------|--------|-------|
| Wild Encounters (all routes/areas) | In Progress | Grass, cave and Rock Smash tables reviewed species by species in Hoenn Pokédex order (first pass up to Beldum, then a second pass); many tables are still temporary or have few species, and species from other generations are not placed yet. Water, fishing and Dive tables, legendaries, fossils, other-generation starters and the Safari Zone are deferred (see `pokemon.md`) |
| New Hoenn Regional Pokédex | Planned | Rebuild the Hoenn Pokédex with the Gen I–VI species available in Hoenn, numbered consecutively, as part of the wild encounter redesign. The National Pokédex keeps the official numbers |
| In-Game Trades and Fossils | Planned | Expanded to provide Pokémon from other generations |
| TM Availability (TM51–TM300) | Planned | Place the new TMs without a source (all except TM70 and TM92) in the world and in shops (locations not yet defined; to be decided while looking at the maps, spread out so they do not pile up) |
| Evolution Item Availability | Planned | 9 held-item evolution items, the Leader's Crest and the Black Augurite have no Hoenn source, and Metal Coat is wild-only (see `pokemon.md`). Plan: some placed in the world, the rest sold in a shop (locations not yet defined) |
| Hidden Items Made Visible | Implemented – Untested | 111 hidden items converted to visible items (Trick House Nugget kept hidden); non-Poké Ball ground items use Birch's bag sprite; Dowsing Machine no longer given on Route 110 |
| Secret Bases Removal | In Progress | Everything except the move Secret Power; decorations kept for the player's bedroom. Done: bases cannot be created (Secret Power hidden as a field move, 75 entrances removed); NPC dialogue adjusted; 3040 bytes of save data freed (`SECRET_BASES_COUNT` = 1, breaks old saves). Decoration sources without a use replaced or removed, except the Battle Frontier Exchange Service Corner poster (deferred, see `world.md`). Planned: replacing the former entrance tiles in Porymap |
| Time-of-Day Wild Encounters | Implemented – Untested | `OW_TIME_OF_DAY_ENCOUNTERS = TRUE`, with two periods: day (06:00–19:00, morning tables) and night (19:00–06:00, night tables); maps without a night table use the day table. Night tables so far on Routes 101 and 102 and in Meteor Falls (see `gameplay.md`, `pokemon.md`) |
| Route 104 North as a separate map (Rustboro Pond) | Implemented – Untested | The north part of Route 104 (the Pretty Petal Flower Shop and its pond) is now its own map, Rustboro Pond, with its own region map section and name; first experimental redesign drawn in Porymap (more grass and pond, three objects moved), tested in-game; the map split itself is still untested (see `world.md`) |
| Trainer Teams (all trainers) | Planned | Redesign teams, movesets, AI |
| World/Progression Changes | Planned | Route layouts, connections, gates |
| Story and Characters Rework | Planned | Being considered: the story takes place some years after the original Emerald story; the player is no longer the son or daughter of the Petalburg Gym Leader; the rival becomes a different character; Team Aqua and Team Magma no longer exist; other story and character changes to follow. Must keep the original story structure recognizable (see `AGENTS.md`). Details not yet defined |
| Easier Access to Essential Items | Planned | Give essential items earlier or more easily. Current sources: region map — part of the PokéNav, given by Mr. Stone (`RustboroCity_DevonCorp_3F`) after recovering the Devon Goods (the FRLG Town Map item exists in the code but has no Hoenn source); Running Shoes — Mom, when returning to Littleroot Town after visiting the Petalburg Gym (`VAR_LITTLEROOT_TOWN_STATE` = 3); Exp. Share — Mr. Stone, after delivering the letter to Steven (held item, `I_EXP_SHARE_ITEM = GEN_5`); Macho Brace — Winstrate family, Route 111. Decided: a beginner trainer pack from Mom at the start of the game with the Running Shoes, the PokéNav (region map) and the Exp. Share (held item version). Not yet defined: the exact moment Mom gives the pack, what replaces Mr. Stone's PokéNav and Exp. Share rewards, and the Macho Brace source |
| Access to Event-Only Areas | Planned | Make the areas that are normally reached only through events or rare conditions accessible in normal play, e.g. Mirage Island (on Route 130, shown only on days when a daily random value matches a party Pokémon; `IsMirageIslandPresent()` in `src/overworld.c`) and the islands reached by ship from Lilycove Harbor with event tickets (Southern Island, Birth Island, Faraway Island, Navel Rock). Access method decided: each area is reached through a normal route, with a path built to each place (no tickets, events or random conditions). Final list of areas and where each path starts not yet defined |

## Design Constraints (Approved)

- No Z-Moves, Dynamax, or Terastallization
- No fakemon or invented types
- No arbitrary Pokémon base stat changes
- Pokédex scope: Generations I–VI only
- Preserve Hoenn identity, geography, cities, and atmosphere