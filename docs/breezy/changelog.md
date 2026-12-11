# Breezy Emerald — Changelog

Chronological record of significant project changes. Entries ordered newest first.

## Format

Each entry includes:
- **Date** (YYYY-MM-DD)
- **Category** (pokemon, trainers, moves, gameplay, world, tools)
- **Change Type** (Added, Modified, Removed)
- **Description** of the change

---

## 2026-12-11

### Trainers — Modified (Twins Tia & Nia, Petalburg Woods)

- Rebalanced after testing found the battle too hard: Plusle and Minun
  Lv. 8 → 7, Illumise Lv. 8 → 7, IVs 10 → 8; Minun loses Spark and
  Thunder Wave, Plusle loses Nuzzle, Volbeat loses Double Team (see
  `trainers.md`).

### Trainers, World — Modified (Route 115)

- Route 115: the remaining former Secret Base spots replaced (Porymap,
  plus (32, 6) by hand); three Cut trees in the north forest at
  (13, 10), (17, 18) and (13, 27).
- North forest trainers reworked: Alix, Helene, Jaiden, Kyra, Koichi and
  Timothy (Lv. 22–24, IVs 12, local species, Hitmonlee for Koichi);
  Timothy's rematches use Lunatone and Solrock, with Hariyama from the
  third rematch. Route 115 wild levels lowered to Lv. 17–20. See
  `trainers.md`, `world.md` and `pokemon.md`.
- South trainers reworked: Cyndy, Nob (now two Pokémon, with
  Hitmonchan), Hector and Marlene at Lv. 20–21, IVs 12; Cyndy's and
  Nob's rematches widened, without Medicham, Machamp or an early
  Machoke.

### Pokémon — Modified (Route 115 day and night tables)

- Route 115 grass: Clefairy, Cleffa (rare) and Elgyem added; new night
  table `gRoute115_Night` with Misdreavus (night only); Swellow removed
  (no longer found in the wild); Wingull only by day. Levels lowered
  from Lv. 23–26 to Lv. 19–23.
  See "Route 115 day and night tables" in `pokemon.md`.

## 2026-12-10

### Gameplay — Modified (smaller menu font)

- Small option menus (START menu, YES/NO, script multichoices, party and
  Bag action menus, PC, shop and other option menus) use `FONT_SHORT`
  instead of `FONT_NORMAL` (the Bag action menus `FONT_SHORT_NARROW`
  instead of `FONT_NARROW`). The START menu also uses 14-pixel rows, so
  with every option unlocked it no longer goes off the bottom of the
  screen. See "Smaller menu font" in `gameplay.md`.

### Gameplay — Modified (type icons in battle)

- `B_SHOW_TYPES` set to `SHOW_TYPES_SEEN`: while choosing a move, type
  icons are shown next to the HP bars; species never seen before show "?"
  until the end of the first battle against them. See `gameplay.md`.

### Trainers — Modified (Route 116 trainers and grass)

- Route 116: Youngster Joey moved from (3, 11) to (22, 3), facing left
  (sight 3), by the Berry trees; Hiker Devan moved from (18, 16) to
  (18, 17); longer sight for Sarah (1 → 4), Jose (2 → 3), Janice (2 → 5),
  Karen (3 → 5) and Dawson (2 → 4). The two double battles (Jose and
  Clark, Karen and Johnson) now start from more tiles; no new ones.
  16 tiles of tall grass added around Devan. See "Route 116" in
  `world.md`.

### World — Fixed (Rustboro City police colours)

- The three Rustboro City police officers were drawn all black: their FRLG
  palette (`OBJ_EVENT_PAL_TAG_NPC_BLUE`) was only built for FRLG. It is now
  also built and loaded in Emerald. See "Rustboro City" in `world.md`.

### World — Fixed (Route 104 beach collisions)

- Fixed the wrong collisions on the redesigned Route 104 beach found in
  testing: the beach sand is now elevation 2, the trees south of the cliff
  block movement, and the Full Heal is picked up from (23, 41).
  Retest pending. See "Route 104" in `world.md`.

### Gameplay — Modified (BW-style summary screen)

- The Pokémon summary screen is replaced by RavePossum's Generation V
  (Black/White) style summary screen: exact IVs and EVs on the Skills page
  (A cycles stats, IVs and EVs), a friendship heart on the Info page,
  contest moves page kept, no Tera type, Gen 5 type and status icons,
  scrolling background, Pokémon shadow and idle animations. Rename works
  for party and PC Pokémon; the summary-screen Move Reminder stays off.
  Ported by hand from expansion 1.14 to 1.18, with fixes (damage category
  icons, caught Poké Ball, hearts hidden for Eggs). The original screen is
  kept for the Bring X Pick Y enemy team sheet. See `gameplay.md`.

### Gameplay — Added (Day/night tint in battles)

- On maps tinted by the day/night cycle (towns, cities, routes and ocean
  routes), battles now take the same time-of-day tint: the battle
  background, the Pokémon, trainer and Poké Ball sprites and the healthbox
  shadow. Battles indoors and in caves are not tinted. New settings
  `B_APPLY_DNS_TO_BACKGROUND`, `B_APPLY_DNS_TO_SPRITES`,
  `B_SPRITE_BLEND_LEVEL` and `B_BLEND_UI_EDGES` in
  `include/config/battle.h`. Ported by hand to expansion 1.18 from Kasen's
  "Use DNS in battles" feature branch, with fixes (see `gameplay.md`).

### Pokémon — Added (Deep Petalburg Woods at night)

- New night table for the Deep Petalburg Woods grass: Spinarak 30%,
  Phantump 20%, Venipede 20%, Pumpkaboo 19%, Carnivine 11% (Lv. 13–16;
  no Beedrill at night). Phantump, Pumpkaboo and Carnivine are new to Hoenn and
  appear only there at night. See `pokemon.md`.

### Gameplay — Added (Continue screen)

- With a saved game, the main menu shows a new continue screen with the
  player's mugshot, name, Pokédex and badge counts, saved location, play
  time and party icons, and CONTINUE, NEW GAME and OPTION buttons. The
  Mystery Gift and Mystery Events buttons are not included. Graphics from
  Mudskip's main menu (Team Aqua's Hideout), used with credit; original code for this project.

### World — Added (Night lighting)

- At night, city windows glow, Rustboro City street lamps glow and
  flicker, and Pokémon Center and Poké Mart signs light up; several city
  tilesets blend into night palettes. Uses the pokeemerald-expansion
  day/night lighting and its Hoenn tileset adjustments, merged with the
  project's tileset changes (Rock Climb walls, Deep Petalburg Woods) and
  adapted to the moved Petalburg Mart and the redrawn parts of Rustboro.

### Gameplay — Modified (Fishing Rod)

- One FISHING ROD (the Old Rod, renamed) replaces the three rods. The
  Route 118 and Mossdeep City fishermen give a GOOD BAIT and a SUPER
  BAIT (rod levels 2 and 3) instead of the Good Rod and the Super Rod.
  Each cast mixes the unlocked slot groups of the map's fishing table
  (level 2: Old 40% / Good 60%; level 3: Old 20% / Good 30% / Super
  50%). The world viewer shows the fishing table of each rod level.

### Gameplay — Added (Registered item list)

- Up to 10 key items can be registered. SELECT uses the only registered
  item or opens a list of them; in the list, L and R assign the
  SELECT + L and SELECT + R shortcuts and START changes the order. While
  SELECT is held, L no longer switches the Bike mode and R no longer
  starts a DexNav search. Stored in SaveBlock3; a registered item from an
  older save must be registered again.

### World — Modified (Poké Marts)

- City Poké Marts sell a common stock unlocked by the number of badges
  (now including Lures, Ether and Elixir) plus special items per city
  (Honey near forests); the old fixed lists and the Petalburg/Rustboro
  story conditions were replaced. The world viewer shows the badges
  needed for each shop item.

### World — Removed (X items)

- X items, Dire Hit and Guard Spec. no longer have any source: removed
  from Poké Marts, Lilycove Department Store 3F (right counter now empty)
  and Trainer Hill; the 7 ground items replaced with useful items; Battle
  Pyramid floor items replaced with healing items; three NPC lines that
  recommended them rewritten. The items stay in the game.

### Gameplay — Modified (Bike)

- Rydel gives one BIKE with a Mach mode and an Acro mode instead of a
  choice between the Mach Bike and the Acro Bike. L switches modes while
  riding (also with BUTTON MODE L=A), with a sound and the same sprite;
  the last mode is remembered. If the player says they did not come from
  far away, Rydel sees through it and gives the BIKE anyway.

### Gameplay — Modified (Pokémon Center nurse)

- Talking to a Pokémon Center nurse heals at once: no "Would you like to
  rest your POKéMON?" question; the healing animation and jingle stay,
  followed by one short message. With a Gold Card the nurse says a short
  line first (her long reaction only the first time) and heals without
  asking.

### Gameplay — Modified (save confirmation)

- Saving over your own game file no longer asks a second confirmation
  (`SKIP_SAVE_CONFIRMATION = TRUE`); the warning before overwriting a
  different game file is kept.

### Gameplay — Added (automatic field moves)

- Walking into a Cut tree, Rock Smash rock, Strength boulder, surfable
  water, a waterfall (surfing north) or a climbable wall uses its field
  move without the question and without text, when the move can be used.
  New FIELD MOVES option (AUTO/ASK, default AUTO) in place of BATTLE
  STYLE, which was already locked to SET.

### Gameplay — Added ("Can Learn" field moves)

- HM field moves (Cut, Fly, Surf, Strength, Rock Climb, Rock Smash,
  Waterfall, Dive) can be used by a party Pokémon that can learn the
  move, without knowing it, if the HM is in the Bag; badges are still
  required. FLY is listed in the party menu for such Pokémon.

### Gameplay — Modified (battle pace)

- Pauses after battle messages are half as long
  (`B_WAIT_TIME_MULTIPLIER` 16 → 8) and the battle weather indicator no
  longer slides in (`B_INSTANT_WEATHER_INDICATORS = TRUE`).

### Gameplay — Modified (text speed)

- With no save, the text speed option now starts on INSTANT (was FAST).
  The Options menu TEXT SPEED row only offers FAST and INSTANT (SLOW and
  MID removed; a save on SLOW or MID is shown and saved as FAST).

### Gameplay — Added (item icon and description)

- Getting an item shows its icon; the first time, a box at the top of the
  screen also shows its description (`OW_SHOW_ITEM_DESCRIPTIONS =
  OW_ITEM_DESCRIPTIONS_FIRST_TIME`). Works for items from NPCs, item
  balls, hidden items and Berry trees through the shared item scripts.
  Changes the save layout (seen items stored in SaveBlock3): new game
  required.

### Gameplay — Fixed (Medicine pocket item scripts)

- Getting a Medicine item from an NPC (`giveitem`), an item ball
  (`finditem`), a hidden item or `putitemaway` no longer ends the script
  early: `data/scripts/obtain_item.inc` now has a `POCKET_MEDICINE` case
  and the new `STDSTRING_MEDICINE` pocket name. The Lilycove rooftop
  vending machines now say the drinks go to the MEDICINE pocket.

### Trainers — Modified (AI levels)

- Every trainer now uses one of four AI levels (none omniscient):
  level 1 (Route 102 and 104 trainers) Basic Trainer + HP Aware; level 2
  (every other trainer, Grunts included) adds Assumptions; level 3 (Gym
  Leaders, rivals, Admins, team leaders, Tucker) adds Smart Switching,
  Ace Pokemon, PP Stall Prevention and Randomize Switchin; level 4 (Elite
  Four, Champion, Frontier Brain entries) adds Know Opponent Party. Before,
  578 vanilla trainers used only Check Bad Move. Details in `trainers.md`.

### Gameplay — Added (Medicine pocket)

- New MEDICINE Bag pocket between Items and Poké Balls with 39 items
  (potions, status healers, Revives, PP items, vitamins, Rare Candy).
  Items pocket 150 → 110, Medicine 40, so the save size is unchanged;
  saves from earlier builds are not supported. Details in `gameplay.md`.

### Gameplay — Added (auto-run option)

- New AUTO-RUN option in the Options menu, replacing SOUND: when on, the
  player runs without holding B and walks while holding B. The sound is
  now always stereo (the game's default was mono). Running
  indoors (already allowed by `OW_RUNNING_INDOORS = GEN_LATEST`) is now
  documented. Details in `gameplay.md`.

### Gameplay — Added (following Pokémon)

- The first Pokémon in the party now follows the player
  (`OW_FOLLOWERS_ENABLED = TRUE`), with a new flag,
  `FLAG_FOLLOWERS_DISABLED`, to hide it in story scenes if needed.
  Details in `gameplay.md`.

### World — Modified (Pretty Petal Flower Shop)

- The Rustboro Pond flower shop sells its Berries from the start; the
  third Gym Badge is no longer required. Details in `world.md`.

### World — Modified (starting Poké Balls)

- Professor Birch now gives the 5 starting Poké Balls in the lab, right
  after the Pokédex, so the player can catch Pokémon before the Route 103
  rival battle. The rival no longer gives them after that battle.
  Details in `world.md`.

## 2026-12-09

### Gameplay — Modified (default text speed)

- With no save, the text speed option now starts on FAST (was MID);
  existing saves keep theirs. Details in `gameplay.md`.

### Docs — Modified (Early Surf Blockers)

- Route 115 is no longer going to be blocked; the early surf blockers
  are Route 103 (Psyducks) and Route 104 (Team Aqua blockade). Roadmap
  and `world.md` updated.

### World — Added (Route 103 Psyduck surf blocker and Soothing Tea)

- Nine Psyducks with headaches on the Route 103 west beach block
  surfing between Oldale Town's side and the east part of the route.
  Giving them the new **Soothing Tea** key item (`ITEM_SOOTHING_TEA`,
  Tea icon) makes them leave (`FLAG_HIDE_ROUTE_103_PSYDUCKS`, 0x497).
  An old woman on the east side of the route, reached from Route 110,
  gives the Soothing Tea (`FLAG_RECEIVED_SOOTHING_TEA`, 0x498).
  Details in `world.md`.
- Psyduck added to the Route 103 grass as a rare encounter (2%, Lv. 4);
  Slowpoke and Buizel 20% → 19%. Details in `pokemon.md`.

### World — Fixed (Petalburg Woods boulder collisions)

- Three large boulders in Petalburg Woods that could be walked through now have
  collision (12 tiles). Details in `world.md`.

### Trainers — Modified (Route 116 levels)

- The ten Route 116 trainers raised to Lv. 12–13 (were 10–11) and the
  Route 116 Team Aqua Grunt to Lv. 13–14 (was 11–12), with new level-up
  moves where useful. Details in `trainers.md`.

### World — Modified (Route 116 redraw, Rock Climb test wall and Revive)

- Route 116 redrawn in Porymap: trainers, items and Cut trees moved,
  former Secret Base entrances replaced, a Rock Climb test wall at
  (54, 8) leading to a platform with a new **Revive** at (56, 7), new
  flag `FLAG_ITEM_ROUTE_116_REVIVE` (0x496). Details in `world.md`.

### World — Added (Escape Rope in Deep Petalburg Woods)

- Escape Rope on the ground in Deep Petalburg Woods (x 12, y 4, the
  north-west nook), new flag `FLAG_ITEM_DEEP_PETALBURG_WOODS_ESCAPE_ROPE`
  (0x495). Details in `world.md`.

### Trainers — Modified (Petalburg Woods entrance Grunt levels)

- The Team Aqua Grunt at the Deep Petalburg Woods opening
  (`TRAINER_GRUNT_PETALBURG_WOODS_2`) now has Corphish 18 and Carvanha 18
  (were 13), with Knock Off and Bite. Details in `trainers.md`.

### Trainers — Modified (Picnicker Hazel levels)

- Picnicker Hazel (Petalburg Woods, south-east area reached with Cut)
  now has Oddish 17 and Skitty 18 (were 8 and 9), with moves for those
  levels, since Cut needs the Stone Badge. Details in `trainers.md`.

### Gameplay — Modified (AI use of stat-lowering moves)

- Trainers with the "Basic Trainer" AI use stat-lowering moves (Leer,
  Growl, Tail Whip, Sand Attack…) at most once per stat on the same
  target, and not when they can KO in one or two hits (before: up to
  three times before attacking). `IncreaseStatDownScore` in
  `src/battle_ai_util.c`. Details in `gameplay.md`.

### Trainers — Modified (Rustboro rival levels)

- The Rustboro rival now matches Roxanne's levels: support Pokémon
  Lv. 16 (were 15), starter Lv. 18 (was 16), all six versions. Teams
  and moves unchanged. Details in `trainers.md`.

### Trainers — Modified (Rustboro Gym levels)

- After testing Roxanne in game, the whole Rustboro Gym was raised by 3
  levels: Roxanne Lv. 15–18 (was 12–15), her five Gym trainers Lv. 13–15
  (was 10–12). Teams and moves unchanged. Details in `trainers.md`.

### World / Pokémon — Modified (Rustboro City layout and urban encounters)

- Rustboro City redrawn in Porymap: four tall grass patches (58 tiles),
  Cutter's house and the south-west flat moved, three NPCs moved.
- New grass table `gRustboroCity`: Rattata 30%, Pidove 30%, Trubbish 20%,
  Meowth 20% (Lv. 7–9). Route 116 grass raised to Lv. 8–11 (was 7–9)
  and Rusturf Tunnel to Lv. 9–12 (was 8–11).
  Details in `world.md` and `pokemon.md`.

### Pokémon — Modified (Route 116 and Route 113 grass)

- Route 116: Shinx 30%, Buneary 30%, Electrike 20%, Bunnelby 18% and
  Eevee 2% (Lv. 7–9) replace Taillow and Abra. Route 113: Abra added
  (20%, Lv. 14) in Spinda slots. Details in `pokemon.md`.

### World — Fixed (Rustboro City police, robbery trigger and lines)

- The three Rustboro City police officers were invisible: the FRLG
  policeman sprite was only built for FireRed/LeafGreen. Its graphics
  are now built in the Emerald game too.
- The Team Aqua robbery scene now starts at x 18–23, y 25, further from
  the Gym; the old triggers at x 23, y 20–24 stay as a fallback.
- The officers' lines before the robbery now say they are on alert
  because of rising crime, and the Devon employee says he will tell the
  police when the goods are returned (why the officers leave).
  Details in `world.md`.

### World — Modified (Route 104 beach, Full Heal and Team Aqua blockade)

- Route 104 beach south of Mr. Briney's Cottage redrawn in Porymap: a
  water inlet now cuts off a sandy cape, the lower beach ends in a
  cliff with a new grassy area south of it, and new sea rocks narrow
  the sea to a channel at x 15–20; Billy, a girl and the four Rock
  Smash rocks moved. Added a Full Heal at (22, 41), new flag
  `FLAG_ITEM_ROUTE_104_FULL_HEAL` (0x494).
- Team Aqua's boat blockade moved from Route 105 to that channel
  (boat at x 17, y 44, triggers on y 42); the Grunt standing on the boat
  was removed and the warning is now shouted from the boat; the flag was
  renamed `FLAG_ROUTE104_AQUA_BLOCKADE_GONE` (same value, 0x36).
  Details in `world.md`.

### World — Modified (Petalburg City map)

- Petalburg City layout edited in Porymap: the Poké Mart moved from the
  north-east corner to the right of the Pokémon Center (door (25, 16)),
  its old site and a strip east of the pond opened up, and new hedges
  were added around the Pokémon Center, the Mart and the house at
  (10, 19). Details in `world.md`.

### World — Modified (Route 102 map, NPCs and items)

- Route 102 layout edited in Porymap: a new pond in the middle, more
  open ground and tall grass where there were trees, new ledges and
  trees; the four trainers and the Little Boy moved. Two items added on
  the ground: a Poké Ball at the pond's corner (30, 7) and a Potion near
  the ledge below Bug Catcher Rick (27, 15), with new flags
  `FLAG_ITEM_ROUTE_102_POKE_BALL` (0x479) and
  `FLAG_ITEM_ROUTE_102_POTION_2` (0x493). Details in `world.md`.

### World — Modified (Route 103 map, west part)

- Route 103 layout edited in Porymap between Oldale Town and the water:
  more tall grass, the ledge below the northern grass shortened to one
  row with a row of small trees below it, two large rocks and a few
  small trees; the south exit was widened and still lines up with
  Oldale Town (x 8–11). Rival scene unchanged. Details in `world.md`.

### World — Modified (Route 101 map and Birch rescue scene)

- Route 101 layout edited in Porymap: five small trees added and the
  west part of the ledge below the northern tall grass replaced with
  trees. The Birch rescue scene was adapted: the player stops one tile
  lower, and Birch and the Zigzagoon run around x 4–7, y 12–13 instead
  of x 4–7, y 11–13, so nobody walks through the new trees. Details in
  `world.md`.

### World / Trainers — Modified (Rustboro Gym layout redesign)

- The Rustboro Gym (`RustboroCity_Gym`) layout was redrawn in Porymap:
  a single corridor now leads to Roxanne and all five Gym trainers are
  required. Josh, Marc, Slate and Tommy moved to new positions (Jade
  stays at (8, 14)). Josh and Jade, and Slate and Tommy, spot the player
  at the same time, so they are fought as double battles when the
  player has at least two usable Pokémon (kept on purpose). Details in
  `world.md` and `trainers.md`.

### World / Trainers / Gameplay — Added (Scott's Battle Palace challenge)

- After Norman's Gym, Scott and Spenser (Palace Maven) block the
  Rustboro City north exit to Route 115. The player chooses three
  Pokémon and battles Spenser (Golbat 22, Delibird 23, Durant 25) in a
  Battle Palace style battle: every Pokémon picks its own moves by
  Nature, and the player can still switch. No whiteout on a loss; the
  battle can be retried. Reward: TM75 Swords Dance.
- New battle mode: `FLAG_PALACE_STYLE_BATTLE` makes a scripted trainer
  battle use the Battle Palace move selection without the other Battle
  Frontier rules (see `gameplay.md`).
- New trainer `TRAINER_SPENSER_RUSTBORO` (ID 866); new flags
  `FLAG_HIDE_RUSTBORO_CITY_SCOTT_PALACE` (0x37) and
  `FLAG_RUSTBORO_SCOTT_PALACE_EXPLAINED` (0x38);
  `VAR_RUSTBORO_SCOTT_CHALLENGE_STATE` gains values 3 and 4. Details in
  `world.md` and `trainers.md`.

### World — Modified (Wally's father's Surf texts)

- The texts of Wally's father in Wally's house (Petalburg City), before
  and after he gives HM03 Surf, were rewritten to fit the new story
  (Norman and the player stood up to Team Aqua; Wally is getting
  stronger; Surf as a way to explore the sea). Details in `world.md`.

### Trainers — Modified (Team Aqua teams follow the species lines)

- Eleven existing Team Aqua trainers now use the agreed Team Aqua species
  lines (see `roadmap.md`): the Devon researcher scene Grunt and Grunt 2
  in Petalburg Woods, the five Deep Petalburg Woods Grunts, the Route 116
  Grunt, both Rusturf Tunnel Grunts and Shelly. Zubat and Poochyena were
  removed; Purrloin, Krabby and Lombre were replaced.
- The Deep Petalburg Woods Grunts now use the AI "Basic Trainer" (was
  "Check Bad Move"). Levels, IVs and unchanged Pokémon are kept. Shelly's
  Lombre became Mantyke (Swift Swim, rain partner). Details in
  `trainers.md`. Team Magma trainers and the later vanilla Team Aqua
  trainers are not changed yet.

### Gameplay — Added (Rock Climb walls)

- Four climbable-wall metatiles (`MB_ROCK_CLIMB`) in the General
  tileset: normal rock-cliff faces with subtle Generation IV style
  rounded handholds, reusing the unused opened Secret Base entrance metatiles and
  vine tiles (see `gameplay.md`). Not placed in any map yet.

### World — Removed (ground item sprites)

- Ground items that are not Poké Balls (246 in 92 maps) use the item
  ball sprite again; the Birch's bag sprite was reverted (see
  `world.md`).

### Gameplay — Modified (DexNav)

- The DexNav info panel shows the species' EV yield (e.g. "2 Atk",
  "1 Atk 1 SpA") in the former "SEARCH LEVEL" box, now labelled "EV
  YIELD", once the species is seen (see `gameplay.md`).

### Trainers — Modified (Route 116 and Rusturf Tunnel)

- Route 116: ten trainers with two Pokémon each, Lv. 10–11, IVs 10 (see
  `trainers.md`); Jerry's and Karen's rematches redone (forms respect
  evolution levels). The three Team Aqua Grunts get hand-picked moves,
  abilities and natures. All use AI "Basic Trainer". Hiker Mike
  (Rusturf Tunnel, east side) left for later.

### Trainers — Planned

- Check Roxanne's levels in game, now that Route 116 and the Grunts come
  before her (see `roadmap.md`).

### Trainers — Modified (Petalburg Woods and Rustboro Pond)

- Petalburg Woods: Lyle (Caterpie 7, Weedle 7, Wurmple 8), James
  (Nincada 8, Wurmple 8) and the Devon scene Grunt (Poochyena 8,
  Carvanha 9), IVs 8; Hiker Eldon now Dwebble 7 and Geodude 8; Twins
  Tia & Nia gain Volbeat and Illumise; the Deep Woods opening Grunt gets
  hand-picked moves.
- Rustboro Pond: Haley (Lotad 9, Shroomish 10), Winston (Meowth 9,
  Ponyta 10 @ Nugget), Gina & Mia (Lotad 9, Surskit 9), Ivan (Poliwag 9,
  Finneon 10), IVs 10.
- James's, Haley's and Winston's rematches widened (vanilla levels
  kept). Every trainer in both places now uses AI "Basic Trainer" (see
  `trainers.md`).

### Trainers — Modified (Routes 102 and 104)

- Route 102 (Calvin, Rick, Tiana, Allen): two Pokémon each, Lv. 5–6,
  IVs 5. Route 104 (Cindy, Billy, Darian): two Pokémon each, Lv. 7–8,
  IVs 8. Species include Pokémon from Petalburg Woods, Deep Petalburg
  Woods and Rustboro Pond. Calvin's and Cindy's rematches widened to
  two or three Pokémon (vanilla levels kept). All use AI "Basic
  Trainer" (see `trainers.md`).

### World — Modified (Petalburg Gym rooms)

- Norman's Gym rooms are now sequential and all seven trainers are
  mandatory (Randall, Mary, Parker, Alexia, George, Jody, Berke, then
  Norman). Rooms with two doors keep one decoy door that warps back to
  the room entrance; door signs no longer name the next room; Gym
  guide's advice rewritten (see `world.md`).

### World — Planned

- Rustboro Gym layout redesign in Porymap (see `roadmap.md`).
- Urban wild encounters (tall grass) in Rustboro City and Mauville City
  (see `roadmap.md`).

### World — Added

- Route 105: Team Aqua blocks the way south with Mr. Briney's stolen
  boat (row of triggers on y 1, new `FLAG_ROUTE105_AQUA_BLOCKADE_GONE`,
  not set yet). The boat is no longer docked on Route 104. First step of
  the route rework after Norman (see `world.md`, `roadmap.md`).

### World / Trainers — Modified (Petalburg Gym)

- Norman's Gym is now the second Gym: ready for battle once Norman is
  back from the Deep Petalburg Woods event (no longer needs four
  badges); other Gyms no longer add to `VAR_PETALBURG_GYM_STATE`.
  Reachable texts no longer treat the player as Norman's child. Mr.
  Briney is no longer hidden after the Balance Badge; Wattson moves to
  Mauville City after his own Gym (see `world.md`).
- Norman: Tauros 22, Cinccino 23, Linoone 23, Munchlax 24, Vigoroth 25
  (ace); Slaking removed. Seven Gym trainers: two Normal-type Pokémon
  each, Lv. 20–21 (were one Pokémon, Lv. 26) (see `trainers.md`).

### Gameplay — Modified

- Obedience level now depends on the number of badges (10 + 10 per
  badge, all obey with eight) instead of on specific badges, since the
  Balance Badge is now the second badge (see `gameplay.md`).

### Pokémon — Modified (surfing)

- Surfing tables, first pass: Routes 103, 104, 106, 109, Dewford Town
  and Slateport City Tentacool/Wingull/Mantyke; Route 105
  Tentacool/Skrelp/Mantyke; Routes 107 and 108 Tentacool/Frillish/Skrelp
  (60/30/10). Wingull is coastal; Skrelp on the open sea. Levels Lv. 15–18 (103, 104),
  16–19 (105, 106, Dewford), 18–21 (107–109, Slateport). Wingull back on
  surfing on the coastal tables; Pelipper removed from Route 104 surfing.
  Mantyke, Frillish and Skrelp new to Hoenn (see `pokemon.md`).

### Pokémon — Modified

- Old Rod tables (first fishing pass): Route 102 Magikarp/Poliwag,
  Rustboro Pond Goldeen/Magikarp, Routes 103, 104 and 110
  Tentacool/Krabby, Dewford Town and Routes 105–107 Tentacool/Finneon,
  Route 115 Tentacool/Remoraid (70%/30%, Lv. 5–10). New fishing table
  in Deep Petalburg Woods: Old Rod Magikarp; Good and Super Rod with
  Basculin (Red- and Blue-Striped, new to Hoenn), Magikarp and Gyarados. Good Rod, Super Rod
  and surfing unchanged (see `pokemon.md`).

### World — Planned

- Route 103 water blocker (rapids or similar) to stop the player from
  surfing to Route 110 after Norman's Gym (see `roadmap.md`).
- Route 115 also needs a blocker against early surfing (see `roadmap.md`).

### Tools — Fixed

- World viewer: species written with an alias constant (e.g.
  `SPECIES_SHELLOS` on Route 104, an alias of `SPECIES_SHELLOS_WEST`)
  showed the raw constant instead of the name. The generator now
  resolves the aliases in `include/constants/species.h`. The game was
  not affected.

### Pokémon — Added

- Shellos (West Sea, 20%) and Pidgey (30%, replacing Oddish) on
  Route 104 south (Lv. 5–6). See "Third pass" in `pokemon.md`.
- Binacle on Route 104 (Rock Smash, 100%, Lv. 18–22), with four new
  breakable rocks on the beach. See `pokemon.md` and `world.md`.

### Pokémon — Modified

- Wild encounters, third pass (see "Third pass" in `pokemon.md`):
  Poochyena line moved from Routes 101–102 to Route 121 (as Mightyena,
  with a new night table); Lotad removed from Route 103 (Lotad line
  only on Route 114); Ralts line moved from Route 102 to Route 123 (as
  Kirlia); Route 101 and 102 night tables removed.
- Added: Sentret, Lillipup and Farfetch'd (Route 101); Lillipup, Mareep,
  rare Tauros and rare Ponyta (Route 102, now Lv. 4–5); Hoppip, Farfetch'd, Slowpoke and Buizel
  (Route 103); Ducklett, replacing Taillow, and Meowth (Rustboro Pond); Caterpie and Sewaddle (Petalburg Woods); new Deep
  Petalburg Woods table with Venipede, Spinarak and Beedrill.
- Grass levels raised: Route 104 south Lv. 4–6, Petalburg Woods
  Lv. 5–7, Rustboro Pond Lv. 6–8, Route 116 Lv. 7–9.

### World — Fixed

- Scott's challenge (Rustboro City): after losing to Tucker, retrying
  the same battle skipped it and showed the loss text again, blocking
  progress. `trainerbattle_earlyrival` sets the trainer flag even when
  the player loses; each round now clears its Tucker trainer flag right
  before the battle. Also fixes saves already in that state. See
  `world.md`.

## 2026-12-08

### Gameplay — Fixed

- Tucker (Scott's challenge, Rustboro City) used a Lv. 2 Zigzagoon,
  which could Dynamax, instead of his team: an engine bug marked every
  early rival battle that heals afterwards as the tutorial battle. See
  "Implementation Notes" in `gameplay.md`.

### Pokémon — Added

- Noibat in Rusturf Tunnel (30%, Lv. 8–11); Whismur there now
  Lv. 8–11 (was Lv. 5–8). See `pokemon.md`.
- Dwebble in Petalburg Woods: Rock Smash, 100%, Lv. 18–22 (new Rock
  Smash table). See `pokemon.md`.

### Trainers — Added

- Route 116 and Rusturf Tunnel: two new Team Aqua Grunts (Lv. 11–13,
  two and three Pokémon), at the tunnel door and in its entrance room.
  See `trainers.md`.

- Deep Petalburg Woods: Bug Catchers Liam and Rory (Lv. 18–20, three
  bug Pokémon each) stand by the pond from the next visit after the
  event; they use the last two free trainer slots
  (IDs 862–863). See `trainers.md`.

- Petalburg Woods: Picnicker Hazel (Oddish and Skitty) and Twins Tia &
  Nia (double battle, Plusle and Minun), reusing the unused
  `TRAINER_BRENDAN_PLACEHOLDER` and `TRAINER_MAY_PLACEHOLDER` entries.
  See `trainers.md` and `world.md`.

- Rustboro Pond: Fisherman Barrett (Barboach Lv. 9, Goldeen Lv. 10) on
  the south pier and Young Couple Ivy & Owen (double battle; Hoppip
  and Exeggcute, Lv. 10) next to the Pretty Petal Flower Shop. They reuse
  the unused `TRAINER_AMY_AND_LIV_3` and `TRAINER_GINA_AND_MIA_2`
  entries. See `trainers.md`.

### World — Modified

- Rustboro City: the Team Aqua robbery of Devon now happens before the
  Gym. The robbery plays on the first visit, police officers guard the
  city (one blocks the Gym door) until the Devon Goods are returned, and
  Grunts guard the Rusturf Tunnel door on Route 116 and its entrance
  room. Mr. Stone's request now comes before the Gym; the rival battle
  and Scott's challenge still come after it. See "Team Aqua robbery
  before the Gym" in `world.md`.
- Mr. Briney no longer sails: Team Aqua stole his boat. He gives a
  Macho Brace for rescuing Peeko instead. See "Mr. Briney's Cottage" in
  `world.md`.
- Petalburg Woods: the Miracle Seed girl no longer mentions the
  Rustboro Gym Badge, which the player may not have yet. See `world.md`.
- Deep Petalburg Woods event: Norman now gives TM102 Echoed Voice
  before leaving, and all five Team Aqua Grunts leave the map with
  Shelly and Matt. See `world.md` and `moves.md`.
- Scott's challenge (Rustboro City): when the row 57 trigger stops the
  player, the player first walks to stand right in front of Scott or
  Tucker. See `world.md`.
- Match Call from the start: the PokéNav Mom gives in Littleroot Town
  already has Match Call, so compatible trainers register from the first
  routes (rematches still need 5 badges). The Devon scientist scene in
  Rustboro City that added it was removed; Mr. Stone is listed in Match
  Call only after meeting him. See "Littleroot Town" and "Rustboro City"
  in `world.md`.
- Rustboro Pond: second Porymap redesign (pond water and the two piers
  around the east side of the pond); Haley, Gina & Mia, Winston, the
  Chesto Berry woman and three berry trees moved. See `world.md`.
- Deep Petalburg Woods: horizontal fog drifts over the map, on top of
  its darker shade. See `world.md`.
- Petalburg Woods: five breakable rocks (Rock Smash) added on open
  ground, blocking no path. See `world.md`.
- Petalburg Woods: the Devon researcher asks about Combee instead of
  Shroomish, which is not found in the woods. See `world.md`.
- Underwater Deep Petalburg Woods: redrawn in Porymap (rock edges
  polished, a decorative walled-off room added north of the diving
  area). Surfacing tiles, corridor and Dome Fossil position are
  unchanged. See "Underwater Deep Petalburg Woods" in `world.md`.

### Trainers — Modified

- Rusturf Tunnel: the Grunt holding Peeko now has Poochyena, Wingull
  (Lv. 13) and Carvanha (Lv. 14) instead of Poochyena Lv. 11.
- `MAX_TRAINERS_COUNT_EMERALD` raised from 864 to 896: the system flags
  moved, so older saves are not compatible. See `trainers.md`.
- Petalburg Woods: the Cut hint Hiker is now a trainer, Hiker Eldon
  (Wurmple Lv. 7, Combee Lv. 8; reuses the unused `TRAINER_DUDLEY`
  entry). He faces the north exit path and gives the Cutter hint after
  the battle. See `trainers.md`.
- AI levels: Gym Leaders and notable trainers (rival, Wally, Steven,
  Team Aqua and Team Magma Admins and Leaders, Elite Four, Champion,
  Tucker in Scott's challenge) now use "Basic Trainer / Smart Switching
  / Ace Pokemon" (99 entries). See "Global Trainer Rules" in
  `trainers.md`.
- Roxanne (Rustboro Gym): Cranidos (Lv. 13) replaces one Geodude,
  Dwebble (Lv. 13) is added (four Pokémon), and IVs are higher (16, and
  28 for Nosepass). See `trainers.md`.
- Rustboro Gym trainers: Josh, Tommy and Marc have new teams
  (Roggenrola, Bonsly, Binacle, Geodude, Onix, Rhyhorn; Lv. 10–11
  instead of only Geodude), and two trainers were added, Picnicker Jade
  and Ruin Maniac Slate (Lv. 11–12). See `trainers.md`.

### World — Fixed

- Petalburg Woods: redrawn in Porymap so the Cut route's ledges can no
  longer leave the player stuck south of the Combee swarm; two new
  cuttable trees, and some items, NPCs and breakable rocks moved. The
  two new cuttable trees use their own temporary flags (they shared
  `FLAG_TEMP_11` with the first Cut tree). See `world.md`.

- Deep Petalburg Woods: trees on tall grass can no longer be walked into
  (51 trunk tiles had no collision), four walkable-looking tiles at the
  entrance are no longer blocked, and the Grunts' sight lines were fixed
  (Grunt 3 now covers the whole corridor to the pond; Grunts 2, 4 and 5
  see their whole corridor; Grunt 4 faces west). See `world.md`.

- Rustboro Pond: the fence on the east side of the flower shop yard can
  no longer be walked through (collision added). See `world.md`.

- The screen no longer stays darker after the fade at the end of Wally's
  battle in Petalburg City; the same fix was applied to the Deep
  Petalburg Woods event and the end of Scott's challenge in Rustboro
  City (`fadescreenswapbuffers` instead of `fadescreen`). Wally's team
  was confirmed in-game. See "Wally's first battle" in `world.md`.

### Gameplay — Modified

- Dynamax is disabled for every battler, including the AI
  (`B_DYNAMAX_ENABLED = FALSE`, new option). See "Implementation Notes"
  in `gameplay.md`.
- Terastallization is disabled for every battler, including the AI
  (`B_TERA_ENABLED = FALSE`, new option). See "Implementation Notes" in
  `gameplay.md`.
- Overworld fog no longer affects battles (`B_OVERWORLD_FOG = GEN_3`,
  was `GEN_LATEST`). Before, it set Misty Terrain, with a pink battle
  background, in every battle on foggy maps (e.g. Rusturf Tunnel,
  Lavaridge Gym). See `gameplay.md`.
- `OW_MON_WANDER_WALK` disabled: wandering overworld Pokémon (Mom's
  Delcatty and Persian) no longer walk in place between steps. See
  "Wandering overworld Pokémon" in `gameplay.md`.

### Tools — Added

- World viewer: a second mode, "Trainers", lists the trainers of each
  place (position, sight, AI, items, full team with moves, rematch
  teams) and all placed trainers in a searchable list. See
  `tools/breezy/world_viewer/README.md`.

### Docs

- Test results recorded: the new opening, Mom's beginner pack, the
  first rival battle and the closed Petalburg Gym work as expected.

## 2026-12-07

### World — Modified

- Deep Petalburg Woods: first Porymap redraw (experimental) of the map
  and its pond, with Grunts 3–5 and the Silver Powder moved; the dive
  spot is now a dark cross with an intermediate-shade ring, as at sea
  (0x14F and 0x14E), and the underwater open area was widened to match. See "Petalburg Woods and Deep Petalburg Woods" in `world.md`.
- Petalburg Woods ↔ Deep Petalburg Woods: the opening is now a fenced
  two-tile forest exit with normal arrow warps (new side-entrance and
  forest-exit metatiles 0x35E–0x362 in the Rustboro tileset), instead of
  trigger scripts.
- Scott's dialogue made consistent: in Rustboro City he now reminds the
  player that they met in Petalburg City, and in Dewford Town he no
  longer introduces himself again and mentions Tucker.

### World, Trainers — Added, Modified

- Rustboro City: the rival battle after Mr. Stone's request is now
  mandatory (no Yes/No; the rival keeps stopping the player at the south
  exit until defeated) and the rival has three Pokémon (Lv. 15–16,
  starter evolved at Lv. 16). Afterwards Scott blocks the south exit
  with his Battle Dome challenge: three battles against Tucker (Dome
  Ace, Lv. 15–17, two Pokémon each), the player sees Tucker's two
  Pokémon and chooses two, Scott heals before each battle and a loss
  can be retried without whiteout. Reward: TM100 Low Sweep. Tucker's
  entries reuse three unused vanilla trainer entries. See "Rustboro
  City" in `world.md` and `trainers.md`.

### World — Modified

- The Old Rod fisherman moved from Dewford Town to the west pond of
  Petalburg City, so the Old Rod is available from the start. See "Old
  Rod fisherman" in `world.md`.

### World, Pokémon — Added

- Diving spot in the Deep Petalburg Woods pond, leading to a new small
  underwater map whose corridor gets narrower and ends at a Dome Fossil.
  The Devon Corporation 2F researcher now also revives the Dome Fossil
  into Kabuto (Lv. 20). See "Underwater Deep Petalburg Woods" in
  `world.md` and "Fossils" in `pokemon.md`.

### World, Trainers — Added

- Deep Petalburg Woods event: five Team Aqua Grunts (three required,
  two in dead ends guarding a Silver Powder and a Super Potion, Lv.
  17–19), and Matt and Shelly by the pond. Norman arrives and battles
  Matt (simulated) while the player battles Shelly alone (Lv. 22, three
  Pokémon). Afterwards the Combee swarm leaves Petalburg Woods
  and Norman returns (`FLAG_NORMAN_RETURNED`). The map sketch was
  changed so the pond is reached and walked around one way. If the
  event is done before Mr. Stone's request, he no longer brings out the
  swarm. See "Deep Petalburg Woods event" in `world.md` and "Deep
  Petalburg Woods" in `trainers.md`.

### Gameplay — Modified

- DexNav: the rare higher-level bonus (4% chance) was reduced from +10 to
  +5 levels, through the new config `DEXNAV_RARE_LEVEL_BONUS`
  (`include/config/dexnav.h`). The chain bonus (+1 level per 5 in the
  chain) is unchanged. See "DexNav Pokémon level" in `gameplay.md`.

### World — Modified

- New opening without the player's father (story rework, part of
  point 4): the truck and TV lines changed (the TV now reports Team
  Magma and Team Aqua attacks), Prof. Birch gives the Pokédex right
  after the starter, Mom gives a beginner pack (Running Shoes, PokéNav,
  Exp. Share) the first time the player leaves Littleroot Town, and the
  rival gives the 5 Poké Balls on Route 103. Route 102 still opens only
  after the Route 103 rival battle. The Oldale Town rival scene was
  removed. See "Opening without Dad, and Mom" in `world.md`.
- Mom reacts once to each Gym Badge when talked to at home (new flags
  `FLAG_MOM_REACTED_BADGE01`–`08`), and gives the S.S. Ticket after the
  Hall of Fame instead of Dad, who no longer appears.
- Mom's Match Call lines no longer mention the player's father.
- Mom now has a Delcatty and a Persian that wander around the player's
  house (decorative).

### World — Modified

- Petalburg City: Wally's catching tutorial and the Gym boy's scene
  were replaced by a required battle against Wally at the west
  entrance; the Petalburg Gym is closed (the Gym boy blocks the door)
  until Norman returns, which is not implemented yet (new flag
  `FLAG_NORMAN_RETURNED`). See "Petalburg City" in `world.md`.

- New map Deep Petalburg Woods (first sketch, no events yet), entered
  through a new opening on the east side of Petalburg Woods; it is darker
  than other shaded maps, also at night (`src/field_weather.c`).

- Petalburg Woods: from Mr. Stone's request, a Combee swarm with a
  Vespiquen blocks the central corridor, a Hiker near the cuttable trees
  points to the Cutter, and a Team Aqua Grunt at the Deep Petalburg
  Woods opening battles the player and runs inside.

### Pokémon — Modified

- Combee added to Petalburg Woods (30%, Lv. 5–6); the table is now
  Wurmple 50%, Combee 30%, Silcoon 10%, Cascoon 10%.

### Trainers — Added

- `TRAINER_WALLY_PETALBURG`: Wally with Ralts Lv. 7 and Swablu Lv. 7
  (IVs 8, hand-picked moves, abilities and natures).

### Trainers — Modified

- Rival on Route 103 (all six versions): IVs raised from 0 to 8.
- `TRAINER_GRUNT_UNUSED` renamed `TRAINER_GRUNT_PETALBURG_WOODS_2`
  and given a new team (Team Aqua Grunt with Poochyena and Carvanha,
  Lv. 13) for the Deep Petalburg Woods opening.

### Moves — Modified

- Mr. Stone (Devon Corporation 3F) gives TM54 False Swipe instead of
  the PokéNav and TM66 Payback instead of the Exp. Share.

## 2026-12-06

### World — Added

- Rustboro Pond: the north part of Route 104 (the Pretty Petal Flower
  Shop and its pond) is now a map of its own, with its own region map
  section and name ("RUSTBORO POND"); tiles, events and wild encounters
  unchanged. Route 104 keeps the south part. See "Rustboro Pond" in
  `world.md`.
- Rustboro Pond: first experimental redesign drawn in Porymap (more tall
  grass and pond water, puddles removed, Haley, Ivan and the PP Up item
  moved). See "Rustboro Pond" in `world.md`.

### Pokémon — Modified

- Wild Poochyena only on Routes 101 and 102, more common at night (new
  night tables); removed from nine other locations. Wild Mightyena
  removed for now.
- Wild Zigzagoon only on Routes 101 and 102, more common during the
  day; removed from Routes 103, 118 and 119. Wild Linoone removed for
  now.
- Wild Wurmple only in Petalburg Woods; removed from Routes 101, 102
  and 104. Silcoon and Cascoon kept in Petalburg Woods.
- Wild Lotad moved from Route 102 to Route 103 (30%); kept on Route
  114 with Lombre.
- Wild Seedot on Route 102 raised to 30% (day) and 25% (night); removed
  from Routes 117 and 120. Wild Nuzleaf on Route 114 raised to 20%.
- Wild Taillow only on Routes 104 and 116; removed from Petalburg Woods
  and Route 115, where Swellow stays.
- Wild Wingull only on grass next to the sea (Routes 104, 110 and 115)
  and no longer while surfing; Pelipper only while surfing on Routes
  104, 110 and 115. Most surf tables are temporarily Tentacool only.
- Wild Slakoth removed from Petalburg Woods; Vigoroth added to Route 119
  (10%).
- Wild Whismur only in Rusturf Tunnel; wild Loudred removed for now.
- Wild Marill on grass only on Routes 117 and 120 (surf unchanged).
- Wild Geodude removed from Victory Road and Magma Hideout, where
  Graveler takes its slots.
- Wild Zubat only in Granite Cave and Altering Cave; wild Golbat only in
  Victory Road and Sky Pillar. Seafloor Cavern and the Cave of Origin
  entrance temporarily have no grass encounters.
- Wild Aron and Lairon removed from Victory Road (Aron stays in Granite
  Cave; Lairon not found in the wild for now).
- Wild Sableye only in Granite Cave and Cave of Origin; wild Machop
  removed from Fiery Path.
- Meditite added to Route 113 (20%) and Medicham to every Victory Road
  floor (5%); neither was found in the wild before.
- Wild Electrike only on Route 110; wild Manectric removed for now.
  Route 118 grass is temporarily Kecleon only.
- Plusle and Minun moved to Route 101; Gulpin moved to Route 119 with
  Swalot; Budew and Roselia added to Route 117; Oddish only on Route
  104 (north and south); wild Gloom removed; Slugma removed from Route
  113.
- Wild Swablu only on Route 123 (40%).
- Zangoose added to Route 114 (10%); Lunatone added to Meteor Falls at
  night (new night tables), where Solrock stays during the day.
- Absol moved to Mt. Pyre exterior; Kecleon only on Routes 119 and 120
  (10% each).
- Chingling added to Mt. Pyre summit (5%); Bagon moved to Granite Cave
  B2F (5%); Wobbuffet added to Route 118 (temporarily the only
  species).
- Wild Abra removed from Granite Cave (every floor); it stays on Route
  116 (10%).
- Second pass: the Nincada line moved from Route 116 to Route 120
  (Ninjask 30%); the Shroomish line moved from Petalburg Woods to
  Route 123 (Breloom 60%); the Seedot line moved from Routes 102 and
  114 to Route 121 (Nuzleaf 100%); Shuppet only in Mt. Pyre; Makuhita
  only on Jagged Pass (20%); Plusle and Minun on Route 101 raised to
  25% each; Skitty only on Route 104 north (10%); Nosepass added to
  Granite Cave B2F grass (5%); Route 117 rebalanced (Volbeat equal to
  Illumise, Roselia 5%); Marill removed from Route 120 grass. See
  "Second pass" in `pokemon.md`.

### Gameplay — Removed

- Wall clock setting at the start of the game: the game uses the
  RTC/emulator clock with no offset; entering the player's room
  completes the intro's clock step, and Mom's visit to the room is
  skipped. See "Littleroot Town" in `world.md` and "Day/night cycle"
  in `gameplay.md`.

- The Route 119 Feebas fishing spots: `WE_FEEBAS_SPOTS = FALSE`
  (`include/config/wild_encounter.h`). Feebas is now fished in Meteor
  Falls with the Good Rod (3%). See `gameplay.md` and `pokemon.md`.

### Gameplay — Modified (fishing)

- Good Rod slot rates changed from 60/20/20 to 60/37/3 for every map, to
  allow a rare Good Rod slot. See `gameplay.md`.
- Route 104 north (the flower shop and its pond) has its own wild
  encounter tables; Surskit added there (grass 65%, surfing 64%). See
  `world.md` and "Wild Encounter Changes"
  in `pokemon.md`.

### Gameplay — Modified

- Time-of-day wild encounters enabled with two periods: day
  (06:00–19:00) and night (19:00–06:00). A map without a night table
  uses its day table, so encounters do not change until night tables
  are added. The Pokédex area screen and the world viewer follow the
  same periods. See `gameplay.md`.

### Tools — Modified

- World viewer: caves and other places are shown as markers on the
  region map; night tables are listed separately; Route 104's north
  part is shown as its own location, "Route 104 North", on its own
  cell.

### Tools — Added

- `tools/breezy/build_and_view.sh`: builds the ROM, regenerates the
  world viewer and opens it in the browser through a local web server.
  See `tools/breezy/world_viewer/README.md`.
- World viewer: `tools/breezy/world_viewer/generate.py` builds a
  clickable Hoenn region map with the Pokémon and items of every place,
  and lists of Pokémon, TMs & HMs and items showing which are placed and
  which are still missing, from the game's source files. See
  `tools/breezy/world_viewer/README.md`.

## 2026-12-05

### Moves — Added

- TM93–TM300: every move from the official Generation V–IX TM lists and
  the Sword/Shield TRs that was not already a TM or HM (208 moves,
  numbered by generation; Tera Blast excluded). They have no source yet.
  The TM/HM pocket holds 308 slots and shows three-digit TM numbers.
  Breaks saves from earlier builds. See `moves.md` and `gameplay.md`.

### Moves — Modified

- The bag descriptions of TM54, TM74, TM76, TM77, TM78 and TM92 were
  reworded so that they fit the description box. See `moves.md`.

### Gameplay — Removed

- Max Mushrooms, Balm Mushroom, Bottle Cap and Gold Bottle Cap were
  removed from the game. Pickup no longer finds the Balm Mushroom and the
  Bottle Cap; their chances went to the Nugget and the Big Nugget. See
  `gameplay.md`.
- EV feathers, Ability Capsule, Ability Patch, Mints, Exp. Candies and
  the Dynamax Candy were removed from the game (none had a source in
  Hoenn). See `gameplay.md`.
- Relics and the Pretty Feather were removed from the game. Wild Wingull
  and Pelipper no longer hold Pretty Feathers. See `gameplay.md`.
- Mulch and the Mulch system (already disabled) were removed, keeping
  Emerald's Berry mechanics. Berry trees are unchanged. See
  `gameplay.md`.
- Apricorns were removed from the game (they had no source in Hoenn).
  See `gameplay.md`.
- Poké Balls that are not in Emerald (Heal, Dusk, Quick, Level, Lure,
  Moon, Friend, Love, Fast, Heavy, Dream, Sport, Park, Beast, Cherish and
  Strange Ball) were removed as items; the 12 Emerald balls remain. See
  `gameplay.md`.
- Mail and the Mail system were removed: the 12 Mail items, the Mail
  screen, the party menu's Mail options, the PC's MAILBOX, and Mail in
  trades, the Day Care, Record Mixing and Easy Chat. Breaks saves from
  earlier builds. See `gameplay.md`.
- Item IDs were renumbered with no gaps after the removals (983 items,
  same order). Breaks saves from earlier builds. See `gameplay.md`.
- Z-Move, Terastal and Dynamax items were removed (Z-Crystals, Z-Power
  Ring, Tera Shards, Tera Orb, Dynamax Band, Wishing Piece, Armorite Ore
  and Dynite Ore). The player can no longer unlock these mechanics. See
  `gameplay.md`.
- Mochi, the Legends: Arceus items (Jubilife Muffin, Remedies, Aux
  items, Choice Dumpling, Swap Snack, Twice-Spiced Radish), sell-only
  items (Pokéshi Doll, Bamboo Shoots, Strange Souvenir), the Glimmering
  Charm and Max Honey were removed. See `gameplay.md`.
- The 18 type Gems were removed. See `gameplay.md`.
- The Linking Cord was removed, with its evolution method; the affected
  species still evolve at level 36 or by trade. See `pokemon.md`.
- The regional specialties from other regions (Pewter Crunchies, Rage
  Candy Bar, Old Gateau, Casteliacone, Lumiose Galette, Shalour Sable,
  Big Malasada) were removed; the Lava Cookie is kept. See
  `gameplay.md`.
- The Oval Charm, Catching Charm and Exp. Charm were removed, with
  their effects; the Shiny Charm is kept. See `gameplay.md`.
- The Poké Radar, which was not implemented, was removed. See
  `gameplay.md`.
- Item IDs were renumbered again with no gaps after the second review
  (869 items, same order). Breaks saves from earlier builds. See
  `gameplay.md`.

### World — Modified

- Every Mail source was replaced: Trick House and Abandoned Ship ground
  Mail now give other items, Mail is no longer sold in marts, the Quiz
  Lady's preset prizes and the in-game trade held items no longer use
  Mail, and the Mauville City woman gives the Coin Case without asking
  for Harbor Mail. See `world.md`.
- The Trick House Puzzle 5 quiz question about Harbor Mail now asks
  "Two BURN HEALS or one SUPER POTION?" (answer SUPER POTION). See
  `world.md`.

### Gameplay — Modified

- The Escape Rope is a consumable item again (Items pocket, ¥550)
  instead of a free reusable Key Item. See `gameplay.md`.
- Dive can no longer be forgotten underwater by the only party Pokémon
  that knows it, which left the player stuck underwater. See
  `gameplay.md`.
- DexNav egg moves no longer duplicate a move the Pokémon already
  knows. See `gameplay.md`.
- The registered DexNav species can be unregistered by pressing R on it
  again in the DexNav GUI. See `gameplay.md`.
- Fixed a build error caused by the 308-slot TM/HM pocket: the ROM
  header's 8-bit pocket size field now holds 255. See `gameplay.md`.
- Mega Evolution design: now planned for legendary, sub-legendary and
  mythical Pokémon (mythicals were previously excluded). The Mega Stones
  of other Pokémon stay in the code, unobtainable. See `gameplay.md`.

## 2026-12-04

### World — Modified

- Battle Frontier, Scott's House: the 50-win and 100-win Battle Tower
  rewards are a Pearl String and a Big Nugget instead of the Silver and
  Gold Shield decorations. See `world.md`.
- Lilycove Museum 2F curator gives a Prism Scale instead of the Glass
  Ornament decoration. The Prism Scale had no Hoenn source before. See
  `world.md` and `pokemon.md`.
- Route 110 Trick House: the final reward is TM92 Trick Room instead of
  the Red Tent or Blue Tent decoration. See `world.md`.
- Dewford Town: Scott appears outside the Gym after Brawly is defeated
  and gives HM05 Rock Climb. Brawly's badge text mentions Rock Climb
  instead of Flash. See `world.md`.
- Granite Cave 1F Hiker gives TM70 Flash instead of HM05 Flash. See
  `world.md`.
- Route 113 Glass Workshop no longer makes the Pretty Chair and Pretty
  Desk; only the five flutes remain. See `world.md`.
- Route 104 Pretty Petal Flower Shop sells 14 Berries (status-healing,
  Oran, Leppa and the six EV-reducing Berries) instead of plant
  decorations. See `world.md`.
- Lilycove Department Store Rooftop clear-out sale no longer sells
  anything; the sale woman says everything has sold out. See `world.md`.
- Lilycove Department Store 5F no longer sells posters and mats; dolls
  and cushions are still sold. See `world.md`.
- Slateport City market decoration clerk no longer sells bricks, balloons
  and mats; the girl who talked about bricks uses her default line. See
  `world.md`.
- Fortree City Decoration Shop no longer sells desks and chairs; its NPCs
  have generic dialogue. See `world.md`.
- Secret Base save data reduced from 20 bases to 1 (`SECRET_BASES_COUNT`),
  freeing 3040 bytes. Breaks saves from earlier builds. See `world.md`.
- NPC dialogue about Secret Bases adjusted: Route 111 Secret Power man,
  Route 119 boy and Trainer Tips sign, Mossdeep City ninja boy's house
  and Fortree City decoration shop. See `world.md`.
- Secret Bases can no longer be created: Secret Power is hidden as a
  field move (`OW_SECRET_POWER_FIELD_MOVE = FALSE`) and the 75 Secret Base
  entrances were removed from the Hoenn maps. See `world.md`.
- The rival no longer gives the Dowsing Machine (ITEMFINDER) on Route
  110; their dialogue and Birch's 30–39 species Pokédex rating were
  adjusted. See `world.md`.
- Ground items that are not Poké Balls (246 in 91 maps) now use the
  Birch's bag sprite instead of the item ball. See `world.md`.
- All Hoenn hidden items (111 in 39 maps) are now visible items on the
  ground, keeping their position, item and flag. The Trick House Nugget
  stays hidden. See `world.md`.

### Pokémon — Modified

- Held-item trade evolution items (King's Rock, Metal Coat, Dragon Scale,
  Up-Grade, Dubious Disc, Protector, Electirizer, Magmarizer, Reaper
  Cloth, Prism Scale, Deep Sea Tooth/Scale, Sachet, Whipped Dream) and
  the Oval Stone, Razor Claw and Razor Fang can be used from the Bag to
  evolve (`I_USE_EVO_HELD_ITEMS_FROM_BAG = TRUE`). Before, these
  evolutions needed a trade. See `pokemon.md`.
- Later-generation evolutions simplified: Ursaluna and Wyrdeer also
  evolve at level 36; Kingambit also evolves by using a Leader's Crest
  (now usable from the Bag); Annihilape evolves by leveling up while
  knowing Rage Fist. See `pokemon.md`.
- Gigantamax and Tera forms disabled (`P_GIGANTAMAX_FORMS`,
  `P_TERA_FORMS` = `FALSE`), since Dynamax and Terastallization are
  excluded. See `pokemon.md`.
- Available Pokémon limited to Generations I–VI: `P_GEN_7_POKEMON`,
  `P_GEN_8_POKEMON`, `P_GEN_9_POKEMON` and `P_REGIONAL_FORMS` set to
  `FALSE`. Later-generation evolutions of Gen I–VI species (Kleavor,
  Wyrdeer, Ursaluna, Annihilape, Farigiraf, Dudunsparce, Kingambit) are
  kept. Breaks saves from earlier builds. See `pokemon.md`.
- Trade evolutions without a held item now also happen at level 36
  (`P_TRADE_EVO_LEVEL` in `include/config/pokemon.h`): Kadabra, Machoke,
  Graveler, Haunter, Boldore, Gurdurr, Karrablast, Shelmet, Phantump and
  Pumpkaboo. Trade and Linking Cord methods were kept. See `pokemon.md`.

### Gameplay — Modified

- The Bag keeps the Items pocket sorted by type and the Poké Balls
  pocket sorted by index; these two pockets can no longer be reordered
  with SELECT. See `gameplay.md`.
- Bag pockets enlarged: Items 150, Key Items 50, Poké Balls 30, Berries
  70 (were 30/30/16/46). Breaks saves from earlier builds. See
  `gameplay.md`.
- Rock Climb enabled as a field move (`OW_ROCK_CLIMB_FIELD_MOVE`),
  unlocked by the Knuckle Badge. No map has climbable walls yet. See
  `gameplay.md`.
- TM list expanded to TM01–TM92 with official Generation IV numbering;
  Flash is now TM70 (no badge needed) and Rock Climb takes its place as
  HM05 (not obtainable yet). TM/HM pocket enlarged to 100 slots; breaks
  saves from earlier builds. See `moves.md` and `gameplay.md`.
- The National Pokédex can be completed again: `HasAllMons()` skips
  numbers of disabled species. See `gameplay.md`.
- The National Pokédex list no longer shows blank entries for the
  numbers of disabled Generation VII–IX species: unseen entries after
  #721 are hidden (`P_HIDE_UNSEEN_LATER_GEN_ENTRIES`). See `gameplay.md`.
- The Set battle style is now mandatory (new config
  `B_FORCE_SET_STYLE = TRUE`). The BATTLE STYLE option is locked to SET
  (`src/battle_main.c`, `src/new_game.c`, `src/option_menu.c`).
- Opposing trainers no longer use items from their bag (new config
  `B_NO_TRAINER_ITEMS = TRUE`, `src/battle_ai_main.c`). Held items on
  their Pokémon are unaffected.
- The player can no longer use the Bag in trainer battles (new config
  `B_NO_BAG_AGAINST_TRAINERS = TRUE`, `src/battle_util.c`). Wild battles
  are unaffected.
- The 10 Hoenn Move Tutors now charge ¥250 per move and are reusable
  (previously free and single-use). `move_tutor` macro gained an optional
  `price` argument (`asm/macros/event.inc`, `data/scripts/move_tutors.inc`,
  `data/text/move_tutors.inc`).
- The Fallarbor Town Move Reminder now charges ¥500 per move instead of
  a Heart Scale, is renamed from "MOVE TUTOR" to "MOVE REMINDER" and has
  new, greedier dialogue
  (`data/maps/FallarborTown_MoveRelearnersHouse/scripts.inc`).
- Disabled the summary-screen Move Reminder
  (`P_SUMMARY_SCREEN_MOVE_RELEARNER = FALSE` in
  `include/config/summary_screen.h`, previously `TRUE`). Moves can now
  only be relearned through the Move Reminder NPC in Fallarbor Town.
- Fishing no longer has a reaction minigame (`I_FISHING_MINIGAME = GEN_2`
  in `include/config/fishing.h`, previously `GEN_3`): after a bite,
  pressing A at any time hooks the Pokémon. Base bite chances raised to
  50% (Old Rod), 75% (Good Rod) and 100% (Super Rod), previously
  25%/50%/75%, through the new `I_FISHING_CUSTOM_BITE_ODDS` config.
- Overworld poison now follows Generation IV (`OW_POISON_DAMAGE = GEN_4`
  in `include/config/overworld.h`, previously `GEN_LATEST`): poisoned
  Pokémon lose 1 HP every 4 steps outside battle, and the poison is cured
  when they reach 1 HP, so they never faint from it.
- Relaxed DexNav search rules (`include/config/dexnav.h`,
  `src/dexnav.c`): `DEXNAV_TIMEOUT` raised from 15 to 60 seconds; new
  configs `DEXNAV_REQUIRE_CREEPING = FALSE` (holding A to creep near the
  Pokémon is no longer required) and `DEXNAV_MONS_CAN_MOVE = FALSE`
  (Pokémon no longer move to a new spot, or flee, in caves and on water).
  Running or biking within 4 tiles still makes the Pokémon flee.

### Gameplay — Added

- Enabled DexNav (`DEXNAV_ENABLED = TRUE`) without search levels
  (`USE_DEXNAV_SEARCH_LEVELS = FALSE`). Fixed level-0 bonus chances:
  egg move 25%, Hidden Ability 8%, and IV potential 1★/2★/3★ =
  12%/8%/3%. The DexNav is granted together with the Pokédex in
  Professor Birch's lab (`LittlerootTown_ProfessorBirchsLab_EventScript_ReceivePokedex`
  sets `DN_FLAG_DEXNAV_GET`). Detector mode is not granted, and the
  save layout is unchanged.

### Gameplay — Modified

- DexNav search HUD now shows the generated egg move/first move, ability,
  held item and potential stars when search levels are disabled. The
  dynamic search-level value is hidden (`--------` in the GUI
  `SEARCH LEVEL` row, line removed from the hidden-search window). The
  `SEARCH LEVEL`/`SEARCH 0` header labels remain because they are part of
  the GUI art.
- Enabled `P_CAN_FORGET_HIDDEN_MOVE` (`include/config/pokemon.h`), allowing
  HMs to be replaced when a Pokémon learns a new move through level-up,
  TM/HM use, evolution, battle learning or the Move Reminder/Tutor. The
  Move Deleter already allowed deleting HMs. Overworld HM use still requires
  the corresponding Gym Badge. Deleting Surf from the only Pokémon that
  knows it is no longer blocked.

## 2026-12-03

### Gameplay — Modified

- Enabled reusable TMs (`I_REUSABLE_TMS`, `include/config/item.h`). TMs
  are no longer consumed when used. As important items, they cannot be
  sold, deposited in the PC or flung, and Poké Marts show already-owned
  TMs as `SOLD OUT`.

- Enabled IVs and EVs display on the summary screen Skills page
  (`P_SUMMARY_SCREEN_IV_EV_INFO`, `P_SUMMARY_SCREEN_IV_EV_VALUES`,
  `P_SUMMARY_SCREEN_IV_EV_TILESET`). Players can cycle STATS → IVs → EVs
  with A in both the party and PC storage, with numeric IV/EV values.
  The enemy team sheet continues to hide IVs/EVs.