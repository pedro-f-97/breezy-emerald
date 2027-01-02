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
  have the smallest teams. In a route or a Gym, no more than half of the
  trainers share the same team size.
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
  Applies to rematches and wild tables too.
  - Level: the normal evolution level.
  - Trade: level 36 (`P_TRADE_EVO_LEVEL`).
  - Stone or other item: never below level 30, unless the player can
    obtain the item already.
  - Friendship: a baby into its basic form at any level; into a final
    form, never below level 30.
  - Exception: a wild table may break the rule where the area explains it
    (a Sun Stone species beside Solrock).
  - Other methods (e.g. a move known): from the level at which the
    condition can be met.

### IVs and EVs

Guide values, not fixed numbers. Ranges are per stage, by the badges the
player has when the battle happens.

| Stage | IVs (normal range) | EVs (maximum total per Pokémon) |
|---|---|---|
| Before the first badge | 0–10 | 0 |
| 1–2 badges | 6–14 | bosses only, up to 100 |
| 3–4 badges | 10–18 | bosses and Gym trainers, up to 200 |
| 5–6 badges | 14–22 | bosses and Gym trainers, up to 350 |
| 7–8 badges, Victory Road | 18–25 | bosses and Gym trainers, up to 510 |
| Elite Four and Champion | 22–28 | up to 510 |

**IVs**

- Novices sit at the bottom of the range and experienced trainers at the
  top; Gym trainers go from the top of the range up to 3 above it; a
  boss's team goes up to 5 above it.
- IVs are uneven, like Pokémon caught in the wild: each Pokémon has one
  or two stats in the range for its trainer, and the rest clearly lower,
  at about half the range's top or less. Optimized trainers have the
  useful stats in the range; the others have them at random.
- IVs never go above 28 in a stat, except on a boss's ace, which can have
  some stats at 31, never all of them. An ace's best stat is 27 for the
  first two Gym Leaders and for any other boss up to the second badge,
  and 31 for the later Gym Leaders and from the third badge; it is never
  lower than an earlier boss's ace.
- No two trainers share an IV spread, and no two Pokémon of the same
  trainer do. Exceptions: May and Brendan, who repeat theirs on purpose,
  and the all-zero IVs of the earliest novices.

**EVs**

- Only bosses and Gym trainers have EVs (Gym trainers from the third
  badge). Novices, themed and experienced trainers have none.
- The total of a Pokémon never goes above the stage's maximum. A boss's
  ace reaches it and is never below an earlier boss's ace; the rest of
  the team sits at about half to three-quarters of it, and Gym trainers at
  50–60%.
- Spreads are "dirty", never the classic 252/252/4 and never two clean
  stats: four or five stats, the two main ones clearly the highest and
  the rest spent on stats the Pokémon does not use.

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

Tate and Liza use Double Ace Pokemon instead of Ace Pokemon: their last two
Pokémon are kept for the end.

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

Rules, checked whenever levels change:

- **Zone order**: the average level of a zone is never more than 1 below
  the previous zone's, except optional or side areas.
- **Reference**: the player's expected team level, that of an evenly
  levelled team that beat the trainers before the zone.
- **Route trainers**: a route's average is between 3 below and 1 above the
  expected level.
- **Gyms**: a Leader's average is up to 2 above the expected level, and above
  every route before that Gym. The Gym's trainers vary in team size.
- **Rematches**: never weaker than the first battle.
- **Evolutions**: see "Building teams"; wild tables follow it too.

In story order:

| Stage | Trainers | Levels |
|---|---|---|
| Route 103 | Required Youngster, then the rival | 4–5 |
| Route 102 | Four route trainers | 5–6 |
| Petalburg City | Wally, required | 7 |
| Route 104 | Five route trainers | 6–8 |
| Petalburg Woods | Route trainers, the Devon scene Grunt, Twins Tia & Nia | 7–9 |
| Rustboro Pond | Six trainers | 9–10 |
| Route 116, Rusturf Tunnel | Ten route trainers and three Grunts | 12–14 |
| Rustboro Gym | Five trainers, all required | 13–15 |
| Roxanne | Four Pokémon | 15–18 |
| Rustboro rival | Three Pokémon, starter evolved | 16–18 |
| Scott's Battle Dome | Tucker, three battles | 15–17 |
| Petalburg Woods (Cut area) | Picnicker Hazel, Aroma Lady Flora, Cooltrainer Nico, the Deep Woods opening Grunt | 16–17 |
| Deep Petalburg Woods | Five Grunts, then Shelly | 17–19, 20 |
| Deep Petalburg Woods (after the event) | Bug Catchers Liam and Rory, Fisherman Miles, Hex Maniac Selene | 17–19 |
| Petalburg Gym | Seven trainers, then Norman | 19–20, 20–23 |
| Scott's Battle Palace | Spenser | 22–24 |
| Route 115 | South trainers, then the north forest, with one to four Pokémon each | 22–25, 23–24 |
| Meteor Falls | Three Team Magma Grunts, then Tabitha | 23–25, 26–28 |
| Route 114 | Wally, required, four Pokémon | 27–28 |
| Route 114 | South trainers, then the centre and north | 25–26, 25–28 |
| Route 113 | Ten route trainers, and an optional Rich Boy by the Glass Workshop with five Pokémon | 27–29, 28–30 |
| Route 111 (north) | Six route trainers, the rival (required before the desert) with five Pokémon | 28–30, 30–33 |
| Route 112 (north) | Kindler Bryant, Aroma Lady Shayla | 29–30 |
| Desert | Eight route trainers, north to south | 29–31 |
| Desert Passage | Four trainers: Hiker and Ruin Maniac on 1F, Pokémaniac and Expert on B1F | 30–32 |
| Rocky Canyon | Five trainers, south to north: Ruin Maniac, Pkmn Breeder, Hiker, Black Belt, Bird Keeper | 30–33 |
| Fortree Gym | Six optional trainers, then Winona | 31–33, 34–37 |
| Scott's Battle Arena | Greta, three Pokémon | 38–39 |
| Route 119 | Wally, required, five Pokémon | 37–39 |
| Route 119 | Seventeen route trainers, north (Fortree City) to south | 33–37 |
| Route 118 | Seven route trainers, west (Mauville) to east | 36–38 |
| Route 117 | Nine route trainers with two to four Pokémon each | 35–37 |
| Rusturf Tunnel (Verdanturf side) | Hiker Mike, reached from Route 117 | 35–36 |
| New Mauville | Four Team Magma Grunts, then an Admin candidate with four Pokémon | 38–40, 43–45 |
| Route 111 (south, before Rock Smash) | Four route trainers and the Winstrate family (four in a row) | 36–37, 36–38 |
| Route 111 (south, past Rock Smash) | Two route trainers | 44–45 |
| Route 112 (south) | Four route trainers, reached after the Rock Smash rocks of Route 111; the first Trent battle only, his rematches keep their old levels | 44–45 |
| Mt. Chimney | Five route trainers with two to five Pokémon each, a little above Route 112 (south); their rematches keep their old levels | 46–47 |
| Jagged Pass | Five route trainers with two to five Pokémon each, level with Mt. Chimney; their rematches keep their old levels | 45–46 |
| Magma Hideout | Sixteen Team Magma Grunts with two or three Pokémon each, rising floor by floor; on the top floor Tabitha with five Pokémon in the Groudon scene (Maxie is not fought) | 45–48, 49–52 |
| Route 110 | The rival, required, with five Pokémon by Slateport City; fourteen route trainers with one to five Pokémon each, rising from Mauville City to Slateport City, open after the Groudon scene; Youngster Timmy is an exception to the novice rules, with a single optimized Aggron and a TM move; their rematches keep their old levels | 47–50, 50–53 |
| Route 103 (east) | Eight route trainers (nine people, one double) with two to four Pokémon each, reached from Route 110; their rematches keep their old levels | 49–52 |
| Route 109 | Nine battles with one to four Pokémon each: three on the beach by Slateport City, then six at sea, reached with Surf; the rematches of Lola and Ricky keep their old levels | 51–52, 52–53 |
| Routes 105 and 106 | Six battles with two or three Pokémon each, about half as many as in base Emerald; the rematches of Andres and Elliot keep their old levels | 53–54 |
| Route 135 | Four route trainers with two or three Pokémon each, level with the Dewford Gym trainers: two novices with the route's wild species, a Hiker with the Granite Cave lines and a Dragon Tamer with the island's dragons | 49–53 |
| Dewford Gym | Six trainers with two to four Pokémon each, all Fighting types, then Brawly with six | 49–53, 55–58 |
| Routes 107 and 108 | Six battles with two to four Pokémon each, half as many as in base Emerald; the rematches of Tony and Cory keep their old levels | 53–55 |
| Abandoned Ship | Five Team Aqua Grunts with one to three Pokémon each, two of them side by side, then Matt with five and Drizzle on his Pelipper | 53–54, 55–57 |
| Aqua Hideout | Eight Team Aqua Grunts with one to three Pokémon each, two pairs of them side by side, then Shelly with five | 54–55, 56–58 |
| Routes 132 to 134 | Thirteen route trainers with three to six Pokémon each, about half as many as in base Emerald; Cooltrainer Darcy, on Route 132, is the hardest, with six | 55–59 |
| Route 131 | Six battles with three to five Pokémon each; on the sandbanks, a Hex Maniac, a Ruin Maniac and the Expert Ambrose, the hardest, with five Dragons | 55–59 |
| Route 127 | Seven battles with two to five Pokémon each: one swimmer at sea and six trainers on the islands; Cooltrainer Athena is the hardest, with five; the rematches of Koji keep their old levels | 55–59 |
| Route 128 | Seven battles with two to five Pokémon each: two swimmers at sea (their rematches keep their old levels) and five trainers on the sandbanks; the Cooltrainers Alexa and Ruben, Ruben with Ice types, are the hardest, with five | 55–59 |
| Route 129 | A double battle of swimmers with two Pokémon each, and on the sandbank the Psychic Odette with four and Cooltrainer Vaughn, the hardest, with five Steel and Dark types | 55–59 |
| Route 130 and Mirage Island | Five battles on Route 130 with two to four Pokémon each, two of them on a sandbank; on Mirage Island the Pkmn Ranger Sierra, the hardest, with five | 55–59 |
| Seafloor Cavern | Eight Team Aqua Grunts with one to three Pokémon each, the last one the hardest, then Matt with six and Drizzle on his Pelipper (Archie is not fought) | 56–58, 58–60 |
| Interviewers Gabby & Ty (Routes 111, 118, 120) | Double battle, six parties, one level more each time | 44–49 |
| Mauville Gym | Five trainers with three or four Pokémon, all Electric types, then Wattson with five | 39–40, 42–46 |
| Mauville City | The rival, required, after Wattson, five Pokémon | 43–46 |
| Lavaridge Gym | Eight trainers with two to four Pokémon each, all Fire types (Lampent is Ghost/Fire), then Flannery with five and Drought on her Ninetales and her ace | 42–44, 46–50 |
| Lavaridge Town | Wally, after Flannery, five Pokémon | 47–51 |
| Mossdeep Gym | Eight trainers with two to four Pokémon each, all Psychic types with no species repeated in the Gym, then Tate and Liza with six in a double battle and two aces, Alakazam and Metagross | 57–59, 60–62 |
| Route 124 | Six battles with two to five Pokémon each: two of swimmers at sea (their rematches keep their old levels) and four trainers on the sandbanks and shallows; Cooltrainer Imogen is the hardest, with five | 57–60 |
| Route 125 | Six battles with two to five Pokémon each: one swimmer and five on the sandbanks and shallows, one of them a double battle; Expert Auron is the hardest, with five (Ernest's rematches keep their old levels) | 57–60 |
| Route 126 | Three battles at sea with two to four Pokémon each; Pablo is the hardest, with four (his rematches keep their old levels) | 57–59 |
| Lilycove City | Wally, after the Mind Badge, six Pokémon | 60–62 |
