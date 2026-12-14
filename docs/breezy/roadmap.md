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
- **Deferred** — Not planned for now; may be reconsidered later

## Battle and Pokémon Mechanics

| Feature | Status | Summary |
|---|---|---|
| Physical/Special Split, Fairy Type, Latest Moves and Abilities | Implemented – Validated | Provided by pokeemerald-expansion (`GEN_LATEST`), trusted without project testing (`gameplay.md`) |
| IVs, EVs and Natures | Implemented – Validated | Exact IVs/EVs shown by the BW-style summary screen, plus the EV total (`gameplay.md`) |
| Hidden Abilities | Implemented – Validated | Only through the DexNav (8%, caught species); no other source, by decision (`gameplay.md`) |
| Modern Experience Rules | Implemented – Validated | Split, scaled and catch experience at `GEN_LATEST` (`gameplay.md`) |
| Exp. Share (Emerald behaviour) | Implemented – Validated | Held item; no party-wide Exp. Share (`gameplay.md`) |
| No Level Cap | Implemented – Validated | `LEVEL_CAP_NONE`, `EXP_CAP_NONE` (`gameplay.md`) |
| Obedience by Badge Count | Implemented – Untested | `gameplay.md` |
| Modern Breeding | Implemented – Validated | Everstone and Destiny Knot inheritance at `GEN_LATEST` (`gameplay.md`) |
| Vanilla Shiny Odds, No Shiny Charm | Implemented – Validated | 1/8192 (`gameplay.md`) |
| Mandatory Set Battle Style | Implemented – Validated | `B_FORCE_SET_STYLE = TRUE` (`gameplay.md`) |
| No Item Use in Trainer Battles | Implemented – Validated | No Bag for the player, no bag items for trainers; held items unaffected (`gameplay.md`) |
| Overworld Fog Without Battle Effect | Implemented – Validated | `B_OVERWORLD_FOG = GEN_3`: map fog only visual (`gameplay.md`) |
| Accuracy-Lowering Fog for Specific Situations | Planned | See Plans |
| Dynamax and Terastallization Disabled | Implemented – Untested | `gameplay.md` |
| Mega Evolution and Primal Reversion | Planned | Legendary, sub-legendary and mythical Pokémon only; unavailable until implemented (see Plans) |
| Faster Battle Pauses | Implemented – Untested | `B_WAIT_TIME_MULTIPLIER` 16 → 8 (`gameplay.md`) |
| Type Icons in Battle | Implemented – Untested | `B_SHOW_TYPES = SHOW_TYPES_SEEN` (`gameplay.md`) |
| Day/Night Tint in Battles | Implemented – Validated | Ported from Kasen's `battle-dns` (`gameplay.md`) |
| Battle Palace Style Battles | Implemented – Validated | Scripted battles where Pokémon pick moves by Nature (`gameplay.md`) |
| Battle Arena Style Battles | Implemented – Untested | Scripted one-on-one battles with the referee's judgment after three turns (`gameplay.md`) |
| AI Use of Stat-Lowering Moves | Implemented – Untested | No bonus once the stat is already lowered (`gameplay.md`) |
| Trainer AI Levels | Implemented – Untested | Four AI levels by trainer role (`trainers.md`, "Global Trainer Rules") |

## Overworld and Interface

| Feature | Status | Summary |
|---|---|---|
| Day/Night Cycle | Implemented – Validated | Provided by pokeemerald-expansion (`gameplay.md`) |
| RTC Clock Only | Implemented – Validated | No wall clock setting; the game uses the RTC/emulator clock (`gameplay.md`, `world.md`) |
| Time-Based Evolutions and Moves | Implemented – Validated | Provided by pokeemerald-expansion |
| Night Lighting Effects | Implemented – Validated | Glowing windows, night palettes, lamp and sign lights (`gameplay.md`, `world.md`) |
| Following Pokémon | Implemented – Validated | HGSS style; `FLAG_FOLLOWERS_DISABLED` hides it; no Options toggle (`gameplay.md`) |
| Wandering Overworld Pokémon | Implemented – Untested | `gameplay.md` |
| NPC Pokémon Outside Their Balls | Planned | See Plans |
| Running Indoors | Implemented – Validated | `OW_RUNNING_INDOORS = GEN_LATEST` (`gameplay.md`) |
| Auto-Run Option | Implemented – Validated | Replaces SOUND in the Options menu (`gameplay.md`) |
| Text Speed | Implemented – Validated | INSTANT by default; FAST or INSTANT only (`gameplay.md`) |
| Overworld Poison (Generation IV) | Implemented – Validated | Never faints outside battle (`gameplay.md`) |
| Reusable TMs | Implemented – Validated | `gameplay.md` |
| Reduced HM Restrictions | Implemented – Validated | HMs can be forgotten; badge requirements unchanged except Flash (TM70, no badge) (`gameplay.md`) |
| "Can Learn" Field Moves | Implemented – Untested | A party Pokémon that can learn the HM can use it, with the HM in the Bag (`gameplay.md`) |
| Automatic Field Moves | Implemented – Untested | Walking into an obstacle uses its field move; FIELD MOVES option AUTO/ASK (`gameplay.md`) |
| Rock Climb in the Overworld | In Progress | HM05 with the Knuckle Badge; four wall metatiles; one test wall on Route 116, tested in-game (`gameplay.md`). See Plans |
| Single Bike with Two Modes | Implemented – Untested | One BIKE, L switches Mach/Acro (`gameplay.md`, `world.md`) |
| Single Fishing Rod | Implemented – Untested | One rod with levels 1–3 from three fishermen (`gameplay.md`, `world.md`) |
| Easier Fishing | Implemented – Validated | No reaction minigame; higher bite chances (`gameplay.md`) |
| Good Rod Slot Rates | Implemented – Untested | 60/37/3 instead of 60/20/20 (`pokemon.md`) |
| DexNav | Implemented – Validated | No search levels, fixed bonus chances, relaxed search rules (`gameplay.md`). EV yield panel and level rule: Implemented – Untested |
| Quick Pokémon Center Healing | Implemented – Validated | `gameplay.md` |
| No Extra Save Confirmation | Implemented – Untested | `gameplay.md` |
| Continue Screen | Implemented – Validated | Graphics by Mudskip (`gameplay.md`) |
| BW-Style Summary Screen | Implemented – Validated | RavePossum's Generation V screen (`gameplay.md`) |
| Party Screen Redesign | Implemented – Untested | Summary screen look; Cancel/Confirm off the cursor, B and START hints (`gameplay.md`) |
| Smaller Menu Font | Implemented – Untested | `FONT_SHORT` in small menus (`gameplay.md`) |
| Registered Item List | Implemented – Untested | Up to 10 registered key items (`gameplay.md`) |
| Item Icon When Obtaining Items | Implemented – Untested | Description box the first time (`gameplay.md`) |
| "Use Another Repel?" Prompt | Implemented – Validated | `I_REPEL_LURE_MENU = TRUE` (`gameplay.md`) |
| Vanilla PC, Fly and Teleport | Implemented – Validated | No portable PC; Fly and Teleport unchanged (`gameplay.md`) |

## Items and Economy

| Feature | Status | Summary |
|---|---|---|
| Generation IV TM List | Implemented – Validated | TM01–TM92; Flash is TM70, Rock Climb is HM05 (`moves.md`) |
| TM List up to Generation IX | Implemented – Untested | TM93–TM300 (`moves.md`) |
| TM Availability | Planned | See Plans |
| Bag Space and Organization | Implemented – Untested | Larger pockets, auto-sorted Items, Medicine and Poké Balls pockets; breaks old saves (`gameplay.md`) |
| Medicine Pocket | Implemented – Validated | `gameplay.md` |
| Battle Items Pocket | Planned | See Plans |
| Remove Items Out of Scope | Implemented – Validated | Items 1–869 renumbered with no gaps (`gameplay.md`) |
| Keep EV Berries and Vitamins | Implemented – Validated | Vanilla sources kept (`gameplay.md`) |
| Consumable Escape Rope | Implemented – Untested | `I_KEY_ESCAPE_ROPE = GEN_7`, ¥550 (`gameplay.md`) |
| Cheaper Move Reminder and Tutors | Implemented – Untested | Reminder ¥500 per move (NPC only), Tutors ¥250 and reusable (`gameplay.md`, `world.md`) |
| Poké Mart Stock by Badge Count | Implemented – Untested | Common stock by badges plus special items per city (`gameplay.md`, `world.md`) |
| No X Items in the World | Implemented – Untested | `world.md` |
| Empty Shops and Counters | Planned | New use not yet defined for: Lilycove Department Store 3F right counter (X items), 5F poster and mat counters and Rooftop clear-out sale, Slateport market decoration stall, Fortree decoration shop (`world.md`) |
| Evolution Item Availability | Planned | See Plans |
| Hidden Items Made Visible | Implemented – Validated | 111 hidden items made visible; item ball sprite for all ground items (`world.md`) |
| Easier Access to Essential Items | In Progress | Beginner pack from Mom and Mr. Stone's TMs: Implemented – Validated (`world.md`). See Plans |

## Pokémon and Encounters

| Feature | Status | Summary |
|---|---|---|
| Pokédex Limited to Generations I–VI | Implemented – Untested | Regional forms excluded; later evolutions of Gen I–VI species kept (`pokemon.md`, `gameplay.md`) |
| Trade Evolutions by Level | Implemented – Untested | Level 36; held-item trade evolutions by using the item (`pokemon.md`) |
| Later-Generation Evolution Methods | Implemented – Untested | `pokemon.md` |
| Wild Encounters (all routes/areas) | In Progress | See Plans |
| Time-of-Day Wild Encounters | Implemented – Validated | Day 06:00–19:00, night 19:00–06:00 (`gameplay.md`, `pokemon.md`) |
| Urban Wild Encounters | In Progress | Rustboro City done (Implemented – Untested, `pokemon.md`); Mauville City planned (see Plans) |
| Feebas in Meteor Falls | Implemented – Untested | Random Route 119 spots removed; Good Rod 3% in Meteor Falls and on the Route 119 river (`pokemon.md`) |
| In-Game Trades and Fossils | In Progress | Dome Fossil in Deep Petalburg Woods and Skull Fossil from Steven in Meteor Falls (Implemented – Untested, `pokemon.md`); Petalburg City Tauros for Miltank trade (Implemented – Untested, `world.md`); see Plans |
| New Hoenn Regional Pokédex | Planned | See Plans |
| Honey Trees | Planned | See Plans |

## Trainers

| Feature | Status | Summary |
|---|---|---|
| Trainer Teams (all trainers) | In Progress | Reworked in story order so far up to Route 115, Meteor Falls, Route 114, Route 113, most of Route 111, the Desert, the Desert Passage, the Rocky Canyon, the north of Route 112, the Fortree Gym and Route 119 (the south of Route 112, after Mauville City, and the rematches of Routes 114, 111 and 112 and of Dusty, Winona's rematches and the rematches of Jackson and Catherine still vanilla) (`trainers.md`). Open: more trainer battles before the Deep Petalburg Woods event, so that its levels need no grinding (number and places not decided) |
| Roxanne's Level Check | Implemented – Untested | Rustboro Gym raised by 3 levels (`trainers.md`) |
| Team Aqua and Team Magma Rosters | Planned | Species lines agreed (see Plans); reworked Aqua trainers and the Meteor Falls Magma Grunts and Tabitha already follow them (`trainers.md`) |
| Gym Leader Rematches per Badge | Planned | See Plans |

## World, Progression and Story

| Feature | Status | Summary |
|---|---|---|
| Secret Bases Removal | In Progress | Bases cannot be created; save data freed. Remaining: former entrance tiles in Porymap (`world.md`). Deferred to the Battle Frontier rework: the Kiss Poster in the Exchange Service Corner. Unverified: whether TV shows and the Mauville Old Man's stories about Secret Bases or the Itemfinder can still appear |
| Rustboro Pond (Route 104 north as its own map) | Implemented – Validated | First redesign tested; second redesign, new trainers and the map split itself untested (`world.md`) |
| Route 101, 102, 103 (west), 104 beach and Petalburg City Map Changes | Implemented – Validated | `world.md` |
| Rustboro Gym Layout Redesign | Implemented – Validated | `world.md` |
| Petalburg Gym Sequential Rooms | Implemented – Untested | `world.md` |
| Early Surf Blockers (Routes 103 and 104) | Implemented – Untested | Psyducks and the Soothing Tea on Route 103; Team Aqua blockade on Route 104 (`world.md`). Open: when the player reaches Route 110 and when the blockade is removed |
| Fishing Rods Relocation | In Progress | Old Rod fisherman moved to Petalburg City (`world.md`); see Plans |
| Route Rework After Norman | In Progress | See Plans |
| World/Progression Changes | Planned | Route layouts, connections, gates |
| Story and Characters Rework | In Progress | See Plans |
| Access to Event-Only Areas | Planned | See Plans |

## Plans

Approved designs and open decisions of features not finished yet.

### Accuracy-Lowering Fog for Specific Situations

The Generation IV fog weather (accuracy × 0.6) is not used for map fog; it
may be used later for specific battles or events (where and how not yet
defined).

### Mega Evolution and Primal Reversion

Legendary, sub-legendary and mythical Pokémon only; the other Mega Stones
stay in the code, unobtainable. Legendaries without a default held item
come with their Mega Stone or Orb. Trainers may use it only with those
Pokémon. Mega Ring source not yet defined. Details in `gameplay.md`.

### NPC Pokémon Outside Their Balls

Idea only. A Pokémon object (`OBJ_EVENT_GFX_SPECIES`) next to a few
stationary trainers and NPCs: one of the trainer's battle team (ideally the
first), only 1–2 per route or city, never blocking paths or sight lines,
small sprites indoors, cry and a short line when talked to, stays after the
battle. Possible pilots (positions not checked): Tiana (Marill) and Allen
(Meowth) on Route 102, Cindy (Zigzagoon) on Route 104, Winston (Ponyta) on
Rustboro Pond, Dawson (Eevee), Sarah (Swirlix) and Clark (Onix) on Route
116. Not yet decided whether to do it, or where.

### Rock Climb in the Overworld

Place the walls in the maps with Porymap; add side walls and climbable
versions of secondary-tileset cliffs (General metatile `0x1B1` is free).

### TM Availability

Place every TM without a source (all except TM54, TM66, TM70, TM75, TM92 and
TM100) in the world and in shops, spread out; locations decided while
looking at the maps.

### Battle Items Pocket

Not supported by pokeemerald-expansion out of the box: needs save, Bag UI,
battle Bag and item data changes, plus new Bag sprite frames for both
player genders.

### Evolution Item Availability

Nine held-item evolution items, the Leader's Crest and the Black Augurite
have no Hoenn source, and Metal Coat is wild-only (`pokemon.md`). Some will
be placed in the world, the rest sold in a shop (locations not yet defined).

### Easier Access to Essential Items

Not yet defined: the Macho Brace source (still the Winstrate family on Route
111).

### Wild Encounters

Grass, cave and Rock Smash tables reviewed in Hoenn Pokédex order (two
passes); many tables are still temporary or have few species. Species from
other generations placed so far on Routes 101–103 and in Petalburg Woods and
Deep Petalburg Woods. Old Rod tables done for the early water areas (Routes
102–107, 110, 115, Dewford Town, Rustboro Pond); surfing tables done from
Route 103 to Slateport City. Deferred: the other surfing tables, Good Rod,
Super Rod and Dive, legendaries, fossils, other-generation starters and the
Safari Zone.
Open: a place for Tropius, which is not obtainable since it was removed
from Route 119.

### Urban Wild Encounters (Mauville City)

Tall grass not drawn yet; candidates Patrat, Purrloin, Grimer, Glameow;
levels and an optional night table not yet defined.

### In-Game Trades and Fossils

Expanded to provide Pokémon from other generations; the other fossils and
the trades are not yet defined.

### New Hoenn Regional Pokédex

Rebuild the Hoenn Pokédex with the Gen I–VI species available in Hoenn,
numbered consecutively, as part of the wild encounter redesign. The National
Pokédex keeps the official numbers.

### Honey Trees

To start after the former Secret Base entrance tiles are replaced in
Porymap (this frees the General metatiles `0x026`/`0x027`).
pokeemerald-expansion has no honey trees, only the Honey item (in the field
it works like Sweet Scent; today it comes from Honey Gather and wild held
items).

- Generation IV style trees without the waiting time: the player puts Honey
  on the tree ("You wait a few moments…") and a wild battle starts at once,
  so no tree state is kept in the save data.
- Trees drawn from the Secret Base tree metatiles with a honey mark as a
  top-layer overlay (the six primary palettes are all in use, so a full
  recolor is not practical).
- A new metatile behavior (e.g. `MB_HONEY_TREE`) checked in
  `src/field_control_avatar.c`, so one script serves every tree; the battle
  started with `setwildbattle`/`dowildbattle`.
- Not yet decided: species, levels and rarities (one table for all trees,
  per area or per tree), a Honey source in the world, whether an attempt can
  fail, and how the species show in the DexNav and the world viewer.

### Team Aqua and Team Magma Rosters

Design only; per-trainer teams, levels and movesets not yet defined. The
later vanilla Team Aqua trainers, Matt, Archie and all Team Magma trainers
must be revised in story order.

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

Idea only. Every Gym Leader already beaten can be fought again at a level
that fits the player's progress.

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

Whether the Route 118 and Mossdeep City fishermen (rod levels 2 and 3) move
is not yet decided.

### Route Rework After Norman

Approved direction, details not decided: with the way south blocked by Team
Aqua at the south of Route 104 (Implemented – Untested), the player goes
north after Norman (Route 115, Meteor Falls with Steven, Routes 114 and 113,
Fallarbor, Mt. Chimney) to Flannery as the third Gym; Wattson fourth
(Mauville Gym closed until an event) and Brawly fifth (Dewford Gym closed
until an event), with higher levels for both; more Team Aqua and Team Magma
events along the way. Not yet decided: when the blockade is removed, the Gym
closures, events, levels. Meteor Falls becomes
the first Team Magma encounter, without Team Aqua: three Grunts and
Tabitha's meteorite scene, then Steven receives the LETTER in a new Fossil
Tunnel (both Implemented – Untested, `world.md`).
The Desert Passage and the new Rocky Canyon (In Progress, `world.md`) lead
from the Desert towards the north of Route 119 and Fortree City; the
canyon's connection waits for the Route 119 redesign. The Fiery Path is closed between
its two doors by Team Magma and Strength boulders (Implemented – Untested,
`world.md`). Team Aqua no longer comes to the Weather Institute, where the
scientist gives Castform for the Pokédex (Implemented – Untested,
`world.md`).

### Story and Characters Rework

Same era as Emerald, improving the original story rather than replacing it,
with a bigger role for Scott. Implemented parts are described in `world.md`
(Littleroot Town, Petalburg City, Petalburg Woods, Rustboro City, Mr.
Briney's Cottage).

1. **Scott's challenge**: Scott follows the player and requires battles
   against strong trainers (candidates: Frontier Brains, stronger versions
   of named trainers, visitors from Kanto), e.g. blocking the next Gym until
   the challenge is done; at the end he invites the player to the Battle
   Frontier. Done: Tucker's Battle Dome challenge in Rustboro City and
   Spenser's Battle Palace challenge after Norman's Gym, and Greta's
   Battle Arena challenge after the Fortree Gym (Implemented –
   Untested).
2. **Teams Aqua and Magma** become more threatening: fewer repeated
   encounters, more escalation; Groudon and Kyogre awaken earlier, so more
   of the game is under heavy rain and droughts; Archie and Maxie may use
   Primal Reversion.
3. **Two arcs**: the main crisis (Groudon, Kyogre, Rayquaza) and a Deoxys
   arc caused by it, inspired by the Delta Episode (Zinnia has no sprite in
   the project). **Guest legendaries**: at some points a legendary joins the
   party temporarily and later leaves on its own; it stays registered as
   caught and cannot be caught again. Which ones and when, not yet decided.
   Earlier idea to revisit: catching legendaries only after becoming
   Champion.
4. **Opening and early game (decided)**: the player is not Norman's child
   and the father is never mentioned; the player moves to Littleroot because
   Mom wanted to leave the big city; the TV news reports the Aqua and Magma
   attacks; the Petalburg Gym is closed while Norman investigates and
   reopens after the Deep Petalburg Woods event, making Norman the second
   Gym (Balance Badge and Surf much earlier); Wally becomes a second rival
   (first battle in Petalburg City, no catching tutorial) and his
   Verdanturf arc stays; Brendan/May stays as the main rival; Mr. Briney's
   boat trips are removed; in Rustboro City the Devon robbery and Mr. Stone's
   request come before the Gym.
5. **Not yet defined**: the dozen remaining lines that treat the player as
   Norman's child (e.g. Wally's house, Oldale Town); whether the Trick House
   puzzle that needs the Balance Badge (now the second badge) should change;
   Wally's other appearances (beyond Petalburg City and Routes 114 and 119), Scott's trainer list and
   Gyms, how the weather effects work, which legendaries join as guests and
   how the guest is implemented.

### Access to Event-Only Areas

Areas normally reached only through events or rare conditions (e.g. Mirage
Island, shown only on some days by `IsMirageIslandPresent()` in
`src/overworld.c`; Southern Island, Birth Island, Faraway Island and Navel
Rock, reached with event tickets) become reachable in normal play, each
through a normal route with a path built to it (no tickets, events or random
conditions). Final list and where each path starts not yet defined.
