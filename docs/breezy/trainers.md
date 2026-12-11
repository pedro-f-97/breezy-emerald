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
- **Moves**: level-up moves at or below the Pokémon's level (level 1 and
  evolution moves included), plus TM moves where a section says so.
  Movesets are chosen by hand, with abilities and natures; ordinary
  trainers have plausible natures, not optimized ones.
- **Evolution levels**: no Pokémon below its normal evolution level, in
  first battles and rematches.
- **Teams**: usually two Pokémon for route trainers, more for Gym Leaders,
  rivals and Admins. Species come from the surrounding areas, or fit the
  trainer class (e.g. Hitmonlee for a Black Belt).
- **IVs by stage**: 5 (Route 102), 8 (Route 104 to Petalburg Woods and the
  Team Aqua Grunts), 10 (Rustboro Pond, Route 116), 12 (Scott's
  challenges, Route 115). Gym Leaders and Admins higher.
- **Rematches** start after five badges (`OW_REMATCH_BADGE_COUNT`), each
  stage unlocking the next. Reworked rematches keep the vanilla levels (to
  be reviewed with the Gym levels), use IVs 12, 15, 18 and 21, and add
  evolved forms and a third Pokémon over the stages.
- **Team Aqua** uses the species lines in "Team Aqua and Team Magma
  Rosters" (`roadmap.md`).

### AI levels

Every trainer uses one of four AI levels, by story position and role. None
uses Omniscient: the AI only knows the player's moves, abilities and items
it has seen, plus the guesses below.

| Level | Trainers | AI line |
|---|---|---|
| 1 | Route 102 and Route 104 trainers met before Petalburg Woods | Basic Trainer / HP Aware |
| 2 | Every other trainer, Grunts and rematches included | Basic Trainer / Assumptions / HP Aware |
| 3 | Gym Leaders, rivals (May, Brendan, Wally, Steven), Aqua and Magma Admins and Leaders, Tucker in Scott's challenge | Level 2 + Smart Switching / Ace Pokemon / PP Stall Prevention / Randomize Switchin |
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
  (renamed); new IDs are used only when none is left. 29 slots are free
  (`TRAINERS_COUNT_EMERALD` 867).

## Level Curve

In story order:

| Stage | Trainers | Levels |
|---|---|---|
| Route 103 | Rival (IVs 8) | 5 |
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
| Petalburg Gym | Seven trainers, then Norman | 20–21, 22–25 |
| Scott's Battle Palace | Spenser | 22–25 |
| Route 115 | South trainers, then the north forest | 20–21, 22–24 |

Open: more trainer battles before the Deep Petalburg Woods event, so
that these levels need no grinding (number and places not decided).

## Notes by Area

### Petalburg City

- Wally is a required battle at the west entrance on the first visit.
- Petalburg Gym: seven Normal-type trainers, one per room, required in
  order (Randall, Mary, Parker, Alexia, George, Jody, Berke), then Norman.
  Norman's rematches are vanilla.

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

### Rustboro Pond

- Haley, Winston, Gina & Mia and Ivan moved here with the map split;
  Fisherman Barrett and the Young Couple Ivy & Owen (double battle) are
  new.

### Rustboro City

- Rustboro Gym: five trainers, all required. With two usable Pokémon,
  Josh and Jade, and Slate and Tommy, are double battles. Roxanne's
  rematches are vanilla.
- The rival is a required battle at the south exit; May and Brendan use
  the same teams, by the player's starter.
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
