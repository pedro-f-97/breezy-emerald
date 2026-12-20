# Breezy Emerald — Trainer Documentation

The rules and level curve of the trainers that differ from base Emerald.
Teams, moves, positions and AI flags are not repeated here: they are in
`src/data/trainers.party` and the maps, and the world viewer's Trainers
mode shows them (`tools/breezy/world_viewer/README.md`). Status is in
`roadmap.md`; history is in git.

## Global Trainer Rules

- **No bag items**: opposing trainers never use items from their bag
  (`B_NO_TRAINER_ITEMS = TRUE`); the `Items:` lines in
  `trainers.party` are ignored. Held items still work.
- **Player Bag disabled** in trainer battles
  (`B_NO_BAG_AGAINST_TRAINERS = TRUE`); **Set style** is mandatory
  (`B_FORCE_SET_STYLE = TRUE`).
- **Team Aqua and Team Magma** use the species lines in "Team Aqua and
  Team Magma Rosters" (`roadmap.md`).
- **Rematches**: TBD.

### Trainer groups

Classes of the Battle Frontier facilities are not included: they use
fixed rules.

| Group | Classes |
|---|---|
| Novice | Youngster, Lass, School Kid, Tuber M/F, Twins, Camper, Picnicker, Sis and Bro |
| Themed | Bug Catcher, Bug Maniac, Bird Keeper, Fisherman, Swimmer M/F, Sailor, Triathlete, Hiker, Black Belt, Battle Girl, Kindler, Psychic, Hex Maniac, Ruin Maniac, Aroma Lady, Parasol Lady, Beauty, Lady, Gentleman, Rich Boy, Ninja Boy, Guitarist, Pokéfan, Pokémaniac, Collector, Pkmn Breeder, Interviewer, Young Couple, Old Couple, Sr and Jr, Team Aqua and Team Magma Grunts |
| Experienced | Cooltrainer, Expert, Dragon Tamer, Pkmn Ranger, Winstrate |
| Gym trainer | Every trainer inside a Gym, whatever their class |
| Boss | Gym Leaders, rivals, Aqua and Magma Admins and Leaders, Elite Four, Champion |

### Building teams

- **Variety**: trainers are irregular, not all alike. Novices are never
  optimized; themed trainers are casual, but on each route one or two
  themed or experienced trainers can be more optimized; experienced
  trainers, Gym trainers and bosses are always optimized.
- **Builds**: optimized trainers have coherent builds. The others have
  plausible but imperfect ones: neutral or mismatched natures,
  unconventional abilities or moves that fit the class and personality.
  Movesets, abilities and natures are chosen by hand.
- **Species**: chosen mainly by the class's theme. Novices use
  species from the area and adjacent zones; experienced trainers use
  more varied species. Gym trainers use the Gym's type,
  with no species repeated in the same battle.
- **Team size** grows with the story and the class's experience; novices
  have the smallest teams.
- **Moves**: level-up moves at or below the Pokémon's level (level 1 and
  evolution moves included).
  - Egg moves: never for novices; occasionally for themed and Gym
    trainers, from the third badge; allowed for experienced trainers and bosses.
  - TM and tutor moves: only experienced trainers and bosses. A Gym
    Leader and the Gym's trainers can also use the Gym's own TM.
- **Held items**: novices have none or a simple Berry; themed and Gym
  trainers Berries and simple items (e.g. type-boosting items); experienced
  trainers and bosses competitive items from the fifth badge, and before
  that only on a boss's ace.
- **Evolutions**: no Pokémon below the level at which it can evolve.
  - Level: the normal evolution level.
  - Trade: level 36 (`P_TRADE_EVO_LEVEL`).
  - Stone or other item: only once the player can obtain the item, and
    never below level 30.
  - Friendship: a baby into its basic form at any level; into a final
    form, never below level 30.
  - Other methods (e.g. a move known): from the level at which the
    condition can be met.

### IVs and EVs

Guide values, not fixed numbers:

| Stage | IVs (normal range) | EVs (maximum total) |
|---|---|---|
| Before the first badge | 0–10 | 0 |
| 1–2 badges | 6–14 | bosses only, up to 100 |
| 3–4 badges | 10–18 | up to 200 |
| 5–6 badges | 14–22 | up to 350 |
| 7–8 badges, Victory Road | 18–25 | up to 510 |
| Elite Four and Champion | 22–28 | up to 510 |

- Novices sit at the bottom of the range and experienced trainers at the
  top; Gym trainers go from the top of the range up to 3 above it; bosses
  are 3–5 above the range.
- IVs never go above 28 in a stat, except on a boss's ace, which can have
  some stats at 31, never all of them.
- IVs are uneven, like Pokémon caught in the wild: each Pokémon has one
  or two stats in the range for its trainer, and the rest clearly lower,
  at about half the range's top or less. Optimized trainers have the
  useful stats in the range; the others have them at random.
- EVs: at most 252 in a stat; the total can reach 510 but is spread
  unevenly, not in the classic 252/252/4 form. Novices have no EVs.

### AI levels

Every trainer uses one of four AI levels, by story position and role. None
uses Omniscient: the AI only knows the player's moves, abilities and items
it has seen, plus the guesses below.

| Level | Trainers | AI line |
|---|---|---|
| 1 | Route 102 and Route 104 trainers met before Petalburg Woods | Basic Trainer / HP Aware |
| 2 | Every other trainer, Grunts and rematches included | Basic Trainer / Assumptions / HP Aware |
| 3 | Gym Leaders, rivals (May, Brendan, Wally, Steven), Aqua and Magma Admins and Leaders, Tucker and Greta in Scott's challenges | Level 2 + Smart Switching / Ace Pokemon / PP Stall Prevention / Randomize Switchin |
| 4 | Elite Four, Champion and the Frontier Brain entries | Level 3 + Know Opponent Party |

Extra flags kept from vanilla: Risky (Winona) and Force Setup First Turn
(Sidney, some rival battles and a few others).

The flags are those of pokeemerald-expansion (`include/constants/battle_ai.h`).
The one change is that stat-lowering moves are used at most once per stat on
the same target, and not when the AI can KO in one or two hits (see "AI use
of stat-lowering moves" in `gameplay.md`).

Not affected: Battle Frontier facilities, Trainer Hill, e-Reader trainers
and Secret Bases use fixed flags in `GetAiFlags()`. Not used: Omniscient
and the prediction flags, which the engine recommends only with
Omniscient.

### Trainer slots

- `MAX_TRAINERS_COUNT_EMERALD` is 896 (vanilla 864), so the system flags
  start at 0x880: saves from before this change are not compatible.
- New trainers first reuse vanilla entries that nothing references
  (renamed); new IDs are used only when none is left.

## Level Curve

In story order:

| Stage | Trainers | Levels |
|---|---|---|
| Route 103 | Rival | 5 |
| Route 102 | Four route trainers | 5–6 |
| Petalburg City | Wally, required | 7 |
| Route 104 | Three route trainers | 7–8 |
| Petalburg Woods | Route trainers, the Devon scene Grunt, Twins Tia & Nia | 7–9 |
| Rustboro Pond | Six trainers | 9–10 |
| Route 116, Rusturf Tunnel | Ten route trainers and three Grunts | 12–14 |
| Rustboro Gym | Five trainers, all required | 13–15 |
| Roxanne | Four Pokémon | 15–18 |
| Rustboro rival | Three Pokémon, starter evolved | 16–18 |
| Scott's Battle Dome | Tucker, three battles | 15–17 |
| Petalburg Woods (Cut area) | Picnicker Hazel, the Deep Woods opening Grunt | 17–18 |
| Deep Petalburg Woods | Five Grunts, then Shelly | 17–19, 22 |
| Deep Petalburg Woods (after the event) | Bug Catchers Liam and Rory, Fisherman Miles, Hex Maniac Selene | 18–20 |
| Petalburg Gym | Seven trainers, then Norman | 20–21, 22–25 |
| Scott's Battle Palace | Spenser | 22–25 |
| Route 115 | South trainers, then the north forest | 23–24, 24–26 |
| Meteor Falls | Three Team Magma Grunts, then Tabitha | 25–27, 28–30 |
| Route 114 | Wally, required, four Pokémon | 28–29 |
| Route 114 | South trainers, then the centre and north | 26–27, 26–28 |
| Route 113 | Ten route trainers | 27–29 |
| Route 111 (north) | Six route trainers, the rival (required before the desert) | 28–30, 29–31 |
| Route 112 (north) | Kindler Bryant, Aroma Lady Shayla | 29–30 |
| Desert | Eight route trainers, north to south | 29–31 |
| Desert Passage | Four trainers: Hiker and Ruin Maniac on 1F, Pokémaniac and Expert on B1F | 29–31 |
| Rocky Canyon | Three trainers, south to north: Hiker, Black Belt, Bird Keeper | 30–32 |
| Fortree Gym | Six optional trainers, then Winona | 31–33, 36–40 |
| Scott's Battle Arena | Greta, three Pokémon | 38–39 |
| Route 119 | Wally, required, five Pokémon | 37–39 |
| Route 119 | Seventeen route trainers, north (Fortree City) to south | 35–38 |
| Route 118 | Seven route trainers, west (Mauville) to east | 36–38 |
| Route 117 | Nine route trainers with two to four Pokémon each | 35–37 |
| Rusturf Tunnel (Verdanturf side) | Hiker Mike, reached from Route 117 | 35–36 |
| New Mauville | Four Team Magma Grunts, then an Admin candidate with four Pokémon | 38–40, 43–45 |
| Route 111 (south, before Rock Smash) | Four route trainers and the Winstrate family (four in a row) | 36–37, 36–38 |
| Route 111 (south, past Rock Smash) | Two route trainers | 44–45 |
| Route 112 (south) | Four route trainers, reached after the Rock Smash rocks of Route 111; the first Trent battle only, his rematches keep their old levels | 44–45 |
| Mt. Chimney | Five route trainers with two to five Pokémon each, a little above Route 112 (south); their rematches keep their old levels | 46–47 |
| Jagged Pass | Five route trainers with two to five Pokémon each, level with Mt. Chimney; their rematches keep their old levels | 45–46 |
| Magma Hideout | Sixteen Team Magma Grunts with two or three Pokémon each, rising floor by floor; on the top floor Tabitha with five Pokémon in the Groudon scene (Maxie is not fought) | 42–45, 46–49 |
| Interviewers Gabby & Ty (Routes 111, 118, 120) | Double battle, six parties, one level more each time | 44–49 |
| Mauville Gym | Five trainers with three or four Pokémon, all Electric types, then Wattson with five | 39–40, 42–46 |
| Lavaridge Gym | Eight trainers with three Pokémon each, all Fire types (Lampent is Ghost/Fire), then Flannery with five and Drought on her ace | 42–44, 46–50 |
