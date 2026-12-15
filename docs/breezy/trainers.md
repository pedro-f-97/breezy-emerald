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
- **Species**: chosen by the class's theme, not by difficulty. Novices use
  species from the zone and the nearby zones; experienced trainers use
  more varied species from farther away. Gym trainers use the Gym's type,
  with no species repeated in the same battle.
- **Team size** grows with the story and the class's experience; novices
  have the smallest teams.
- **Moves**: level-up moves at or below the Pokémon's level (level 1 and
  evolution moves included).
  - Egg moves: never for novices; at most one for themed and Gym
    trainers, from the third badge; allowed for experienced trainers and bosses.
  - TM and tutor moves: only experienced trainers and bosses, and only
    those the player can already obtain at that point of the story. A Gym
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

What each part does (`include/constants/battle_ai.h`):
- **Basic Trainer**: avoids moves that fail, goes for KOs and rates every
  move. Stat-lowering moves are used at most once per stat on the same
  target, and not when the AI can KO in one or two hits (see "AI use of
  stat-lowering moves" in `gameplay.md`).
- **HP Aware** (`AI_HPAware`): avoids healing and setup moves when they
  make no sense for its HP or the target's, and favours moves that KO.
- **Assumptions**: assumes STAB moves and typical status moves of the
  species (`include/config/ai.h`), and guesses the most likely ability.
- **Smart Switching**, **Ace Pokemon** (the last Pokémon is kept for
  last), **PP Stall Prevention**, **Randomize Switchin** (random choice
  among good replacements).
- **Know Opponent Party**: knows the species in the player's party, but
  not their moves, items or abilities until seen.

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
| Deep Petalburg Woods (after the event) | Bug Catchers Liam and Rory | 18–20 |
| Deep Petalburg Woods (optional) | Fisherman Miles, Hex Maniac Selene | 18–20 |
| Petalburg Gym | Seven trainers, then Norman | 20–21, 22–25 |
| Scott's Battle Palace | Spenser | 22–25 |
| Route 115 | South trainers, then the north forest | 23–24, 24–26 |
| Meteor Falls | Three Team Magma Grunts, then Tabitha | 25–27, 28–30 |
| Route 114 | Wally, required, four Pokémon | 28–29 |
| Route 114 | South trainers, then the centre and north | 26–27, 26–28 |
| Route 113 | Ten route trainers | 27–29 |
| Route 111 (north) | Six route trainers, the rival (required before the desert) | 28–30, 29–31 |
| Route 111 (grass south of the desert) | Two route trainers | 29–30 |
| Route 112 (north) | Kindler Bryant, Aroma Lady Shayla | 29–30 |
| Desert | Eight route trainers, north to south | 29–31 |
| Desert Passage | Four trainers: Hiker and Ruin Maniac on 1F, Pokémaniac and Expert on B1F | 29–31 |
| Rocky Canyon | Three trainers, south to north: Hiker, Black Belt, Bird Keeper | 30–32 |
| Fortree Gym | Six optional trainers, then Winona | 31–33, 36–40 |
| Scott's Battle Arena | Greta, three Pokémon | 38–39 |
| Route 119 | Wally, required, five Pokémon | 37–39 |
| Route 119 | Seventeen route trainers, north (Fortree City) to south | 35–38 |

## Notes by Area

### Route 103

- The first rival battle keeps IVs 8 and default natures and moves, below
  the boss rule, because it is the first battle of the game.

### Petalburg City

- Wally is a required battle at the west entrance on the first visit.
- Petalburg Gym: seven Normal-type trainers, one per room, required in
  order (Randall, Mary, Parker, Alexia, George, Jody, Berke), then Norman.

### Petalburg Woods

- Hiker Eldon, by the cuttable trees, gives the Cutter hint after the
  battle.
- Twins Tia & Nia are a double battle on every path to the north exit.
- Picnicker Hazel and the Grunt at the Deep Petalburg Woods opening are
  in the south-east area, reached only with Cut.

### Deep Petalburg Woods

- Three Grunts are required and two guard dead ends; Shelly is fought
  right after the scene, with no heal. Matt is not fought.
- Bug Catchers Liam and Rory appear by the pond from the next visit after
  the event, with default level-up moves.
- Fisherman Miles (west shore of the pond, a Basculin of each form in the
  game's scope) and Hex Maniac Selene (by the entrance) are optional and
  always there. Selene's team comes from the night table, and her
  after-battle text hints that those Pokémon appear only at night.

### Rustboro Pond

- Haley, Winston, Gina & Mia and Ivan moved here with the map split;
  Fisherman Barrett and the Young Couple Ivy & Owen (double battle) are
  new.

### Rustboro City

- Rustboro Gym: five trainers, all required. With two usable Pokémon,
  Josh and Jade, and Slate and Tommy, are double battles.
- The rival is a required battle at the south exit; May and Brendan use
  the same teams, by the player's starter: Pidgey, Venipede (16) and the
  evolved starter (18, Sitrus Berry).
- Scott's challenges: Tucker (Battle Dome, three battles in a row, south
  exit) and Spenser (Battle Palace, after Norman, north exit). A loss does
  not white out and can be retried.

### Route 116 and Rusturf Tunnel

- Three Team Aqua Grunts: at the Rusturf Tunnel door, in the tunnel
  entrance, and the vanilla Grunt holding Peeko.
- Hiker Mike (`TRAINER_MIKE_2`, east side of the tunnel) is vanilla; he
  is reached later, from Verdanturf Town.

### Route 115

- South trainers come before the north forest trainers.
- Levels sit around Norman's, since the route comes after his Gym and
  Scott's Battle Palace.
- Cyndy uses Hariyama, as Makuhita evolves at level 24.

### Meteor Falls

- The player's first Team Magma battles: three required Grunts on the
  way from the Route 115 entrance to Prof. Cozmo.
- Grunts 1 and 2 are casual; Grunt 3, the last before Cozmo, is the
  optimized one.
- Tabitha is fought in the meteorite scene (`TRAINER_TABITHA_METEOR_FALLS`),
  with Marowak as the ace holding a Sitrus Berry; his later battles are
  separate entries.
- Drilbur has no strong Ground move yet (Dig comes at level 32 and the
  Ground TMs are not obtainable): it keeps Mud-Slap.

### Route 114

- Wally (`TRAINER_WALLY_ROUTE_114`) is a required battle by the Meteor
  Falls exit, after Tabitha. His new Roselia and Buneary join Swablu and
  Kirlia, his ace (level 29, below Gardevoir's evolution level).
- Wally's Ralts line has Trace in every battle (Petalburg City and
  Routes 114 and 119), as it is the same Pokémon.
- Route trainers come after Wally: south trainers at 26–27, centre and
  north trainers at 26–28.
- Sr. and Jr. Tyra & Ivy (double battle) no longer use Roselia, which is
  Wally's.
- The rematches of Lucas, Steve and Bernie are still vanilla.

### Route 113

- Ten route trainers at 27–29, after Route 114 and Fallarbor Town; none
  is required.
- Ninja Boy Lao uses fast Pokémon (Sneasel and Scyther) instead of
  Koffing; Parasol Lady Madeline uses a sun team (Cherrim and Larvesta)
  instead of Numel.
- The rematches of Lao and Madeline are still vanilla.

### Route 111

- Three new trainers in the north part, reached on foot since the muddy
  slopes were replaced: Hiker Grant (x 31, y 3), Kindler Rafael (x 36,
  y 16) and Battle Girl Noelle (x 19, y 36).
- Reworked: the north part (Grant, Rafael, Noelle, Daisuke, and
  Cooltrainers Wilton and Brooke with three Pokémon) and the grass south
  of the desert (Travis, Irene). The rematches of Wilton and Brooke are
  still vanilla.
- Still vanilla: the trainers of the south part by Mauville (Tyron,
  Celina, Bianca, Hayden), the Winstrate family and Gabby & Ty.
- The rival is a required battle before the desert
  (`TRAINER_MAY_ROUTE_111_*`, `TRAINER_BRENDAN_ROUTE_111_*`, the former
  Route 110 entries); May and Brendan use the same teams, by the player's
  starter: Pidgeotto, Whirlipede (29), a fourth member by starter
  (Floatzel 29, Houndour 29 or Clauncher 30) and the evolved starter
  (31, Sitrus Berry). The vanilla Route 110 rival battle was
  removed.
- The desert trainers (Drew, Heidi, Beau, Becky, Dusty, Bryan, Celia,
  Branden) are now on the Desert map, at the same places except Drew,
  now at (18, 22); Dusty's rematches use `MAP_DESERT` in
  `gRematchTable`.
- The eight desert trainers are reworked, at 29–31: two Pokémon each (Beau
  three), with the strongest, Branden's Skarmory (Lv. 31), at the south
  end. Dusty's rematches (`DUSTY_2`–`DUSTY_5`) are still vanilla.

### Route 112

- Only the north part is reworked: Kindler Bryant (x 31, y 7) and Aroma
  Lady Shayla (x 31, y 11), reached early from the north of Route 111,
  at 29–30 like the trainers there.
- The south part (Hiker Brice, Camper Larry, Picnicker Carol, Hiker
  Trent and Trent's rematches) is still vanilla: it is reached only after
  Mauville City in the planned story order, so its levels wait for the
  curve of Fortree City, Routes 119 and 118 and Mauville.
- Bryant uses local fire species (Growlithe from Route 112, Slugma from
  the Fiery Path); no Houndour, which evolves at 24.
- Shayla uses flower species from outside the area (Floette, and
  Bellossom at Lv. 30, the minimum for a stone evolution); Floette's
  Grassy Terrain helps Bellossom.

### Desert Passage

- Four trainers that spot the player (`TRAINER_ARLO`, `LEON`, `MARCUS`,
  `OSWALD`): Hiker Arlo (x 2, y 13) and Ruin Maniac Leon (x 12, y 19) on
  1F, Pokémaniac Marcus (x 3, y 12) and Expert Oswald (x 8, y 21) on B1F.
  Only Marcus is a required battle: his line of sight covers the only way
  from the north of B1F to the exit to the Rocky Canyon.
- Oswald, the last, has three Pokémon (Sandslash, Crobat, Gabite) and uses
  two TMs on his Sandslash (Swords Dance, Rock Tomb); Marcus and Oswald
  are the optimized ones.
- Arlo and Leon have plain classic lines; Marcus and Oswald mention a
  gorge that leads to the north of Route 119 and Fortree City (the Rocky
  Canyon, reached from B1F; its north door leads to Route 119).

### Rocky Canyon

- Three trainers that spot the player (`TRAINER_ROYCE`, `TETSUO`,
  `CORVIN`), all required battles: each one's line of sight covers the
  only way north. Hiker Royce (x 21, y 46), Black Belt Tetsuo (x 13,
  y 33) and Bird Keeper Corvin near the exit (x 21, y 10).
- Levels 30–32, just above the Desert Passage. Royce and Tetsuo use
  canyon species (Onix, Pupitar, a Tyrogue evolution) and Hariyama from
  the Jagged Pass line; no Machoke, which Daisuke and Lenny already use.
- Corvin is the optimized one: three birds of different types, a Sitrus
  Berry that triggers Hawlucha's Unburden, a Sharp Beak on Dodrio and one
  egg move (Tailwind on Fletchinder); no Gale Wings.

### Fortree City

- Fortree Gym is the third Gym. Its six trainers (Bird Keepers Jared,
  Edwardo, Humberto and Darius, Picnicker Ashley, Camper Flint) are
  optional: no script requires them (whether the layout lets the player
  avoid every one of them is unverified). Levels 31–33, two Pokémon each (Darius three).
- The Gym uses flying species from other generations; the trainers may
  repeat species of Winona's lines. Darius is the optimized one, with a
  Staravia, a Fletchinder and a Tropius @ Sitrus Berry.
- Winona (`TRAINER_WINONA_1`, AI level 3, Risky kept): Skarmory 36,
  Hawlucha 37, Staraptor 38, Talonflame 38 and her ace Altaria 40 @
  Leftovers. No Gligar or Gliscor. Her rematches (`WINONA_2`–`WINONA_5`)
  are still vanilla.
- Scott's Battle Arena challenge (west exit, after Winona): Greta
  (`TRAINER_GRETA_FORTREE`, reuses the unused
  `TRAINER_BRENDAN_ROUTE_119_TREECKO` entry, AI level 3) uses her
  Frontier lines at their original levels, without EVs: Heracross 38,
  Umbreon 38 and Gengar 39 @ Oran Berry. Required; a loss does not white
  out and can be retried. The Frontier entry `TRAINER_GRETA` is
  unchanged.

### Route 119

- Reached after the Fortree Gym, walking south towards Route 118 and
  Mauville City. The seventeen route trainers are reworked, at 35–38,
  rising from the north (35–36) to the bug trainers of the south (37–38);
  two Pokémon each, three for Fisherman Chris and the two Pkmn Rangers.
- Species from the route and its river (Croagunk, Kecleon, Scyther,
  Swalot, Weepinbell, Exeggcute, Floatzel, Masquerain, Golduck, Basculin,
  Crawdaunt, Beautifly, Dustox) and from earlier areas, by class.
- Pkmn Rangers Jackson and Catherine are the optimized ones. Doug's
  Ninjask can Baton Pass Agility to a Shedinja (Wonder Guard, approved);
  Rachel's Azumarill sets rain for Floatzel's Swift Swim.
- Weezing (Hideo) and Pyroar (Dayton) replace Koffing and Litleo, which
  evolve at 35. Donald's Vivillon has the Jungle pattern.
- Wally (`TRAINER_WALLY_ROUTE_119`, the former
  `TRAINER_BRENDAN_ROUTE_119_MUDKIP` entry) replaces the rival battle,
  since the last battle was against the rival on Route 111: Altaria (the
  Pokémon he flies away on), Roserade, Lopunny, Mismagius and Gardevoir
  (39, his ace, Twisted Spoon). Roserade and Mismagius are approved
  exceptions to the stone rule (the Shiny Stone and Dusk Stone are not
  obtainable). The six Route 119 rival entries are unused.
- Still vanilla: the rematches of Jackson and Catherine.
