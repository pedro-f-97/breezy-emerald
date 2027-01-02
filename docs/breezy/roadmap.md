# Breezy Emerald — Roadmap

The single place for the status of every feature. Details of what is
implemented are in the topic documents (linked in each row); designs and
open decisions of features not finished yet are under "Plans" below.
Design principles are in the repository's `AGENTS.md`.

## Status Definitions

- **Planned** — Approved, not yet started
- **In Progress** — Currently being implemented
- **Implemented – Untested** — Code complete, not yet tested in-game (see `pending-tests.md`)
- **Implemented – Validated** — Code complete and verified working in-game, or provided by pokeemerald-expansion and trusted without project testing

## Battle and Pokémon Mechanics

| Feature | Status | Summary |
|---|---|---|
| Base Pokémon rules | Implemented – Validated | Provided by pokeemerald-expansion or set by a config value: Physical/Special Split, Fairy Type, latest moves and abilities, modern experience and breeding, Exp. Share as in Emerald, no level cap, vanilla shiny odds (`gameplay.md`) |
| IVs, EVs and Natures | Implemented – Validated | `gameplay.md` |
| Hidden Abilities | Implemented – Validated | Only through the DexNav (8%, caught species); no other source, by decision (`gameplay.md`) |
| Fixed Starter Nature and IVs | Implemented – Untested | `pokemon.md` |
| Obedience by Badge Count | Implemented – Untested | `gameplay.md` |
| No Friendship Bonuses in Battle | Implemented – Untested | `gameplay.md` |
| Berries Taken by Trainers Return after Battle | Implemented – Untested | `gameplay.md` |
| Mandatory Set Battle Style | Implemented – Validated | `gameplay.md` |
| No Item Use in Trainer Battles | Implemented – Validated | `gameplay.md` |
| Overworld Fog Without Battle Effect | Implemented – Validated | `gameplay.md` |
| Dynamax and Terastallization Disabled | Implemented – Validated | `gameplay.md` |
| Mega Evolution and Primal Reversion | Planned | Legendary, sub-legendary and mythical Pokémon only; unavailable until implemented (see Plans) |
| Faster Battle Pauses | Implemented – Validated | `gameplay.md` |
| Type Icons in Battle | Implemented – Validated | `gameplay.md` |
| Day/Night Tint in Battles | Implemented – Validated | `gameplay.md` |
| Battle Palace Style Battles | Implemented – Validated | `gameplay.md` |
| Battle Arena Style Battles | Implemented – Untested | `gameplay.md` |
| AI Use of Stat-Lowering Moves | Implemented – Untested | `gameplay.md` |
| Trainer AI Levels | Implemented – Untested | `trainers.md` |

## Overworld and Interface

| Feature | Status | Summary |
|---|---|---|
| Day/Night Cycle | Implemented – Validated | `gameplay.md` |
| RTC Clock Only | Implemented – Validated | `gameplay.md`, `world.md` |
| Time-Based Evolutions and Moves | Implemented – Validated | Provided by pokeemerald-expansion |
| Night Lighting Effects | Implemented – Validated | `gameplay.md`, `world.md` |
| Following Pokémon | Implemented – Validated | `gameplay.md` |
| Wandering Overworld Pokémon | Implemented – Validated | `gameplay.md` |
| NPC Pokémon Outside Their Balls | Planned | See Plans |
| Running Indoors | Implemented – Validated | `gameplay.md` |
| Auto-Run Option | Implemented – Validated | `gameplay.md` |
| Text Speed | Implemented – Validated | `gameplay.md` |
| Overworld Poison (Generation IV) | Implemented – Validated | `gameplay.md` |
| Reusable TMs | Implemented – Validated | `gameplay.md` |
| Reduced HM Restrictions | Implemented – Validated | `gameplay.md` |
| "Can Learn" Field Moves | Implemented – Untested | `gameplay.md` |
| Automatic Field Moves | Implemented – Validated | `gameplay.md` |
| Rock Climb in the Overworld | In Progress | HM05 with the Mind Badge; four wall metatiles, tested in-game (`gameplay.md`). Walls being placed in the maps. See Plans |
| Single Bike with Two Modes | Implemented – Untested | `gameplay.md`, `world.md` |
| Easier Fishing | Implemented – Validated | `gameplay.md` |
| Good Rod Slot Rates | Implemented – Untested | `pokemon.md` |
| DexNav | Implemented – Validated | No search levels, fixed bonus chances, relaxed search rules, EV yield in the info panel (`gameplay.md`) |
| DexNav egg move slot | Implemented – Untested | `gameplay.md` |
| Birch Explains the DexNav | Implemented – Untested | `world.md` |
| DexNav fishing and honey page | Implemented – Untested | `gameplay.md` |
| Pokédex in the DexNav style | Implemented – Untested | `gameplay.md` |
| Pokédex Map | Implemented – Untested | `gameplay.md` |
| Quick Pokémon Center Healing | Implemented – Validated | `gameplay.md` |
| No Extra Save Confirmation | Implemented – Validated | `gameplay.md` |
| Continue Screen | Implemented – Validated | `gameplay.md` |
| Title Menu Without a Save and Build ID | Implemented – Untested | `gameplay.md` |
| BW-Style Summary Screen | Implemented – Validated | `gameplay.md` |
| Party Screen Redesign | Implemented – Validated | `gameplay.md` |
| Smaller Menu Font | Implemented – Validated | `gameplay.md` |
| Emerald Style: Windows, Dialogue and START Menu | Implemented – Untested | `gameplay.md` |
| Emerald Style: Pokédex and DexNav | Implemented – Untested | `gameplay.md` |
| Emerald Style: Party and Summary | Implemented – Untested | `gameplay.md` |
| Emerald Style: Bag | Implemented – Untested | `gameplay.md` |
| Emerald Style: Shop | Implemented – Untested | `gameplay.md` |
| Emerald Style: PC | Implemented – Untested | `gameplay.md` |
| Emerald Style: Options and Berry Tag | Implemented – Untested | `gameplay.md` |
| Emerald Style: PokéNav Menus and Map | Implemented – Untested | `gameplay.md` |
| Emerald Style: Match Call | Implemented – Untested | `gameplay.md` |
| Emerald Style: Condition and Ribbons | Implemented – Untested | `gameplay.md` |
| Emerald Style: Trainer Card | Implemented – Untested | `gameplay.md` |
| Emerald Style: Continue Screen | Implemented – Untested | `gameplay.md` |
| Emerald Style: Naming Screen | Implemented – Untested | `gameplay.md` |
| Emerald Style: Word Selection Screen | Implemented – Untested | `gameplay.md` |
| Emerald Style: Save and Map Name Popup | Implemented – Untested | `gameplay.md` |
| Emerald Style: Battle Text and Menus | Implemented – Untested | `gameplay.md` |
| Emerald Style: Battle HP Boxes and Tabs | Implemented – Untested | `gameplay.md` |
| Emerald Style: Battle Status Screen | Implemented – Untested | `gameplay.md` |
| Emerald Style: Link Battle Vs. Screen | Implemented – Untested | `gameplay.md` |
| Emerald Style: Birch's Introduction | Implemented – Untested | `gameplay.md` |
| Emerald Style: Frontier Pass | Implemented – Untested | `gameplay.md` |
| Item Icon When Obtaining Items | Implemented – Validated | `gameplay.md` |
| "Use Another Repel?" Prompt | Implemented – Validated | `gameplay.md` |
| Vanilla PC, Fly and Teleport | Implemented – Validated | `gameplay.md` |

## Items and Economy

| Feature | Status | Summary |
|---|---|---|
| Generation IV TM List | Implemented – Validated | `moves.md` |
| TM List up to Generation IX | Implemented – Untested | `moves.md` |
| TM Availability | Implemented – Untested | `moves.md` |
| Bag Space and Organization | Implemented – Validated | `gameplay.md` |
| Medicine Pocket | Implemented – Validated | `gameplay.md` |
| Battle Items Pocket | Planned | See Plans |
| Remove Items Out of Scope | Implemented – Validated | `gameplay.md` |
| Keep EV Berries and Vitamins | Implemented – Validated | `gameplay.md` |
| Consumable Escape Rope | Implemented – Validated | `gameplay.md` |
| Cheaper Move Reminder and Tutors | Implemented – Untested | `gameplay.md`, `world.md` |
| Poké Mart Stock by Badge Count | Implemented – Validated | `gameplay.md`, `world.md` |
| Lures by Type | Implemented – Untested | `gameplay.md` |
| Lava Cookies in Chosen Quantities | Implemented – Untested | `gameplay.md` |
| No X Items in the World | Implemented – Validated | `world.md` |
| Empty Shops and Counters | Planned | New use not yet defined for: Lilycove Department Store 3F right counter (X items), 5F poster and mat counters and Rooftop clear-out sale, Fortree decoration shop (`world.md`) |
| Evolution Stones at the Slateport Market | Implemented – Untested | `world.md` |
| Evolution Item Availability | Planned | See Plans |
| Route 135 Berry Trees (Passho, Occa) | Implemented – Untested | `world.md` |
| Lilycove City Berry Trees (Yache) | Implemented – Untested | `world.md` |
| Mauville City Berry Trees (Cheri, Shuca) | Implemented – Untested | `world.md` |
| Mossdeep City Berry Trees (Chople) | Implemented – Untested | `world.md` |
| Route 135 House: Daily Damage-Reducing Berries | Implemented – Untested | `world.md` |
| WREN in Lanette's House: Daily Damage-Reducing Berry | Implemented – Untested | `world.md` |
| More Berry Soil with Damage-Reducing Berries | Planned | More plantable soil around the world, growing the Berries that halve a super-effective hit; Route 135, Lilycove City, Mauville City and Mossdeep City have the first. Open: the other maps and which Berries grow in each |
| Hidden Items Made Visible | Implemented – Validated | `world.md` |
| Beginner Pack, False Swipe and Macho Brace | Implemented – Validated | Mom's pack, Mr. Stone's False Swipe, Mr. Briney's Macho Brace (`world.md`) |
| Great Balls from Mr. Stone | Implemented – Untested | `world.md` |

## Pokémon and Encounters

| Feature | Status | Summary |
|---|---|---|
| Pokédex Limited to Generations I–VI | Implemented – Untested | `pokemon.md`, `gameplay.md` |
| Trade Evolutions by Level | Implemented – Untested | `pokemon.md` |
| Later-Generation Evolution Methods | Implemented – Untested | `pokemon.md` |
| Wild Encounters (all routes/areas) | In Progress | See Plans |
| Time-of-Day Wild Encounters | Implemented – Validated | `gameplay.md`, `pokemon.md` |
| Urban Wild Encounters (Rustboro City) | Implemented – Validated | `pokemon.md` |
| Urban Wild Encounters (Mauville City) | Implemented – Untested | `pokemon.md` |
| Urban Wild Encounters (Mossdeep City) | Implemented – Untested | `pokemon.md` |
| Simpler Feebas | Implemented – Untested | `pokemon.md` |
| Dome, Skull, Jaw and Plume Fossils, Miltank Trade | Implemented – Untested | `pokemon.md`, `world.md` |
| Audino Trade in Fortree City | Implemented – Untested | `world.md` |
| More In-Game Trades and Fossils | Planned | See Plans |
| National Pokédex from the start | Implemented – Untested | `pokemon.md` |
| Honey Trees | In Progress | See Plans |

## Trainers

| Feature | Status | Summary |
|---|---|---|
| Trainer Teams (all trainers) | In Progress | Reworked in story order up to the Fortree Gym, Route 119, Route 118, Route 117, New Mauville, the Mauville Gym, the Lavaridge Gym, Route 110, the east of Route 103, Routes 105 to 109, Routes 124 to 134, Mirage Island, Route 135, the Dewford Gym, the Abandoned Ship, the Aqua Hideout, the Seafloor Cavern and the Mossdeep Gym (`trainers.md`); several rematches are still vanilla. Open: more trainer battles before the Deep Petalburg Woods event, so that its levels need no grinding (number and places not decided) |
| Route 103 Required Youngster | Implemented – Untested | `trainers.md` |
| Route 104 Grass Trainers | Implemented – Untested | `trainers.md` |
| Petalburg Woods Cut Path Trainers | Implemented – Untested | `trainers.md` |
| Seashore House without Battles | Implemented – Untested | `world.md` |
| Roxanne's Level Check | Implemented – Validated | `trainers.md` |
| Team Aqua and Team Magma Rosters | In Progress | Species lines decided (see Plans); the reworked Aqua trainers and the Meteor Falls and Magma Hideout Magma trainers already follow them; the later vanilla Aqua trainers and the battles with Archie and Maxie are still to be revised in story order (`trainers.md`). Open: where Archie and Maxie are fought; their Seafloor Cavern and Magma Hideout teams are kept unused |
| Gym Leader Rematches per Badge | Planned | See Plans |

## World, Progression and Story

| Feature | Status | Summary |
|---|---|---|
| Secret Bases Removal | In Progress | Bases cannot be created; save data freed. Remaining: former entrance tiles in Porymap (`world.md`). To do with the Battle Frontier rework: the Kiss Poster in the Exchange Service Corner. Unverified: whether TV shows and the Mauville Old Man's stories about Secret Bases or the Itemfinder can still appear |
| Mauville Game Corner Removal and New Mauville Entrance | Implemented – Untested | `world.md` |
| Team Magma in New Mauville (Mauville Gym closed until it is beaten) | Implemented – Untested | `world.md` |
| Route 110 Closed for a Bicycle Race (until Groudon awakens) | Implemented – Untested | `world.md` |
| Cable Car Closed by the Police (until Groudon awakens) | Implemented – Untested | `world.md` |
| Route 110 Rival Battle | Implemented – Untested | `world.md` |
| Mauville City Rival Battle | Implemented – Untested | `world.md` |
| Slateport City and Oceanic Museum without Team Aqua and Scott | Implemented – Untested | `world.md` |
| Steven and the Rival at the Oceanic Museum | Implemented – Untested | `world.md` |
| Team Aqua Steals the Submarine in Slateport City | Implemented – Untested | `world.md` |
| Aqua Hideout Entrance on Route 108 | Implemented – Untested | `world.md` |
| Route 108 Blockade (until Matt is beaten in the Abandoned Ship) | Implemented – Untested | `world.md` |
| Team Aqua in the Abandoned Ship | Implemented – Untested | `world.md` |
| Team Aqua and Shelly in the Aqua Hideout | Implemented – Untested | `world.md`, `trainers.md` |
| Lilycove City without Team Aqua Grunts | Implemented – Untested | `world.md` |
| Lilycove City East Side with Stairs | Implemented – Untested | `world.md` |
| TM46 Thief from the Petalburg Woods Grunt | Implemented – Untested | `world.md` |
| Scott's Match Call Registration after the Battle Dome | Implemented – Untested | `world.md` |
| Groudon Awakening in the Magma Hideout | Implemented – Untested | `world.md` |
| Groudon's Drought on Outdoor Maps | Implemented – Untested | `world.md` |
| Rustboro Pond (Route 104 north as its own map) | Implemented – Validated | `world.md` |
| Route 135 (centre of Dewford Island, south of Dewford Town) | In Progress | Map created and linked to Dewford Town; grass encounters with a night table; four trainers (`trainers.md`); its own name and region map cell, west of Dewford Town; open: its design |
| Desert Oasis | Implemented – Untested | `world.md` |
| Route 101, 102, 103 (west), 104 beach and Petalburg City Map Changes | Implemented – Validated | `world.md` |
| Rustboro Gym Layout Redesign | Implemented – Validated | `world.md` |
| Petalburg Gym Sequential Rooms | Implemented – Validated | `world.md` |
| Petalburg Gym Single Centred Doors | Implemented – Untested | `world.md` |
| Wally's Father Gives Surf outside the Petalburg Gym | Implemented – Untested | `world.md` |
| Lavaridge Gym Single-Floor Lava Cave | Implemented – Untested | `world.md` |
| Wally in Lavaridge Town (HM04 Strength) | Implemented – Untested | `world.md` |
| Early Surf Blockers (Routes 103 and 104) | Implemented – Validated | Psyducks and the Soothing Tea on Route 103; Team Aqua blockade on Route 104 (`world.md`). Open: when the player reaches Route 110 |
| Route 104 Blockade Removed after the Submarine Theft | Implemented – Untested | `world.md` |
| Routes 132 to 134 without Sea Currents | Implemented – Untested | `world.md` |
| Wailmer Blockade on Route 134 | Implemented – Untested | `world.md` |
| Route 120 Bridge and Lilycove Wailmer Open after Tate and Liza | Implemented – Untested | `world.md` |
| Mirage Island as a Permanent Map north of Route 130 | Implemented – Untested | `world.md` |
| Sky Pillar Region Map Cell | Implemented – Untested | `world.md` |
| Steven's Call after the Aqua Hideout | Implemented – Untested | `world.md` |
| Route 105 Underwater Cavern and Helix Fossil | Implemented – Untested | `world.md`, `pokemon.md` |
| Route 108 Underwater Rift | Implemented – Untested | `world.md` |
| Seafloor Cavern Entrance on Route 130 | Implemented – Untested | `world.md` |
| Team Aqua and Matt in the Seafloor Cavern | Implemented – Untested | `world.md`, `trainers.md` |
| Kyogre Scene with Archie and Meeting on Route 130 | Implemented – Untested | `world.md` |
| Prof. Birch's Call after the Groudon Scene | Implemented – Untested | `world.md` |
| Meeting at Steven's House in Mossdeep City | Implemented – Untested | `world.md` |
| Mossdeep City without Team Magma | Implemented – Untested | `world.md` |
| Wally in Lilycove City | Implemented – Untested | `world.md` |
| Pillar Key at the Mt. Pyre Summit and Sky Pillar Door | Implemented – Untested | `world.md` |
| Mt. Pyre Summit Reached Only with Rock Climb | Planned | Map change |
| Sky Pillar with Steven and Rayquaza | Planned | See Plans |
| Abnormal Weather after the Hall of Fame Removed | Implemented – Untested | `world.md` |
| Fishing Rods Relocation | In Progress | Old Rod fisherman moved to Petalburg City and Super Rod fisherman to Dewford Town (`world.md`); see Plans |
| Story Order After Route 119 | Planned | See Plans |
| Story and Characters Rework | In Progress | See Plans |
| Access to Event-Only Areas | Planned | See Plans |
| Rare Candy from Walda's Father | Implemented – Untested | `world.md` |
| Day Care in Rustboro City | Implemented – Untested | `world.md` |

## Plans

Approved designs and open decisions of features not finished yet.

### Mega Evolution and Primal Reversion

Legendary, sub-legendary and mythical Pokémon only; the other Mega Stones
stay in the code, unobtainable. Legendaries without a default held item
come with their Mega Stone or Orb. Trainers may use it only with those
Pokémon. Mega Ring source not yet defined. Details in `gameplay.md`.

### NPC Pokémon Outside Their Balls

Approved, low priority. A Pokémon object (`OBJ_EVENT_GFX_SPECIES`) next to
a few stationary trainers and NPCs: one of the trainer's battle team (ideally the
first), only 1–2 per route or city, never blocking paths or sight lines,
small sprites indoors, cry and a short line when talked to, stays after the
battle. Possible pilots (positions not checked): Tiana (Marill) and Allen
(Meowth) on Route 102, Cindy (Zigzagoon) on Route 104, Winston (Ponyta) on
Rustboro Pond, Dawson (Eevee), Sarah (Swirlix) and Clark (Onix) on Route
116. Where not yet decided.

### Rock Climb in the Overworld

Place the walls in the maps with Porymap; add side walls and climbable
versions of secondary-tileset cliffs (General metatile `0x1B1` is free).

### Battle Items Pocket

Not supported by pokeemerald-expansion out of the box: needs save, Bag UI,
battle Bag and item data changes, plus new Bag sprite frames for both
player genders.

### Evolution Item Availability

Several evolution items still have no Hoenn source (`pokemon.md`). Some will
be placed in the world, the rest sold in a shop (locations not yet defined).

### Wild Encounters

Many tables are still temporary or have few species. Still to do: surfing
tables after Slateport City, Good Rod, Super Rod and Dive tables, legendaries,
fossils, other-generation starters and the Safari Zone. 

### More In-Game Trades and Fossils

Expanded to provide Pokémon from other generations; the other fossils and
the trades are not yet defined.

### Honey Trees

In progress: the tree metatiles, the interaction and the battle exist
("Honey trees" and "Honey tree metatiles" in `gameplay.md`); three trees
are placed, in Petalburg Woods and on Routes 117 and 135, each with its table
(Implemented – Untested), and an Aroma Lady in Petalburg Woods introduces them
(Implemented – Untested); no other tree or table yet.

- One `honey_mons` table per map, with the same slots as the grass; each
  tree is placed and each table defined one at a time.

### Team Aqua and Team Magma Rosters

Decided; to apply when the later Team Aqua and Team Magma encounters are
reworked, in story order.

- **Team Aqua**: Water types, mostly dual-typed (Water/Dark, Water/Poison,
  Water/Flying, Water/Psychic…); pure Water allowed; no Water/Ground (kept
  for Magma).
- **Team Magma**: Ground types, mostly dual-typed (Ground/Dark,
  Ground/Flying, Ground/Steel, Ground/Dragon, Ground/Ghost, Ground/Psychic,
  Ground/Poison); pure Ground allowed. The only Fire exceptions are the
  Numel line and Torkoal, so the two teams have close battles.
- **No overlap**: the Zubat and Poochyena lines are used by neither team.
- **Access by whole evolution line** (the level decides the form). The
  strongest lines are reserved for the Admins and the Leader; Grunts get
  difficulty from level, moveset, ability and held item.
- **Aqua lines** — common: Carvanha, Corphish, Tentacool, Qwilfish, Wingull,
  Mantyke, Staryu, Slowpoke (Slowbro/Slowking), Seel, Chinchou, Remoraid,
  Wailmer; reserved: Magikarp, Horsea, Lapras, Frillish, Shellder.
  Excluded: Toxapex (Gen VII), Skrelp line, Water/Ground lines.
- **Magma lines** — common: Numel, Sandile, Golett, Baltoy, Nidoran♀,
  Nidoran♂, Geodude, Rhyhorn, Onix, Diglett, Sandshrew, Phanpy, Cubone,
  Hippopotas (never with Sand Stream); reserved: Trapinch, Drilbur (Mold
  Breaker or Sand Force), Gligar, Swinub, Torkoal. Excluded: Gible line,
  Turtwig line, Water/Ground lines, Stunfisk, Ninetales.
- **Suggested reserved pairings**: Flygon–Kingdra, Excadrill–Gyarados,
  Gliscor–Cloyster, Mamoswine–Lapras, Torkoal–Jellicent (to revisit with
  the Leaders).
- **Weather, sparingly and never for Grunts**: Aqua uses rain (Drizzle only
  on Admins and Archie); Magma uses sun (Drought only through Torkoal, Admins
  and Maxie). No sandstorm team weather.

### Gym Leader Rematches per Badge

Approved, to start once the full story order is done. Every Gym Leader
already beaten can be fought again at a level that fits the player's
progress.

- **Trigger (decided)**: each new badge makes every Leader already beaten
  call on Match Call for a rematch, spaced out (an interval, e.g. steps) so
  the calls do not come in a row.
- **Story (decided)**: the Leaders battle each other; one who hears the
  player beat another Leader wants to test themselves too.
- **Place (decided)**: the Leader's own Gym.
- **Existing base**: rematch entries `_2`–`_5` in `src/data/trainers.party`
  and `gRematchTable` (`src/battle_setup.c`). Not verified: how vanilla
  unlocks Leader rematches and whether its Match Call system can be reused.
- **Not yet defined**: the interval, the number of stages (up to 7 for
  Roxanne, while each Leader has 4 entries), levels and IVs, texts, rewards,
  and whether a missed rematch carries over.

### Fishing Rods Relocation

Whether the Route 118 fisherman (Good Rod) moves is not yet decided.

### Story Order After Route 119

The path up to Fortree City and Route 119 is done (`world.md`). Approved
next: Wattson fourth, then Flannery, then Brawly with the Dewford Gym closed
until an event; higher levels along the way and more Team Aqua and Team
Magma events. Not yet decided: the place of the other Gyms (Juan; Tate and
Liza), the Mauville Gym closure, the events and the levels.

### Story and Characters Rework

Same era as Emerald, mixing up the original story rather than replacing it. The implemented opening and early game are in
`world.md`.

1. **Scott's challenge**: Scott follows the player and requires battles
   against strong trainers (candidates: Frontier Brains, stronger versions
   of named trainers, visitors from Kanto), e.g. blocking the next Gym until
   the challenge is done; at the end he invites the player to the Battle
   Frontier. Three challenges are done (`world.md`).
2. **Teams Aqua and Magma** become more threatening: fewer repeated
   encounters, more escalation; Groudon and Kyogre awaken earlier, so more
   of the game is under heavy rain and droughts; Archie and Maxie may use
   Primal Reversion. Groudon's and Kyogre's awakenings are done (`world.md`).
   Still to do: the Sky Pillar, where Steven waits, with Rayquaza, and when
   the clash in Sootopolis City starts.
3. **Two arcs**: the main crisis (Groudon, Kyogre, Rayquaza) and a Deoxys
   arc caused by it, inspired by the Delta Episode (Zinnia has no sprite in
   the project). **Guest legendaries**: at some points a legendary joins the
   party temporarily and later leaves on its own; it stays registered as
   caught and cannot be caught again. Which ones and when, not yet decided.
   Earlier idea to revisit: catching legendaries only after becoming
   Champion.
4. **Not yet defined**: the dozen remaining lines that treat the player as
   Norman's child (e.g. Wally's house, Oldale Town); whether the Trick House
   puzzle that needs the Balance Badge (now the second badge) should change;
   Wally's other appearances (beyond Petalburg City, Routes 114 and 119 and Lavaridge Town), Scott's trainer list and
   Gyms, how the weather effects work, which legendaries join as guests and
   how the guest is implemented.

### Access to Event-Only Areas

Approved, each when the story reaches the matching area. Areas normally
reached only through events or rare conditions (e.g. Southern Island, Birth Island, Faraway Island and Navel
Rock, reached with event tickets) become reachable in normal play, each
through a normal route with a path built to it (no tickets, events or random
conditions). Final list and where each path starts not yet defined.
