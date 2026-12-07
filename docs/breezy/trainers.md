# Breezy Emerald — Trainer Documentation

Records trainer changes: identity, location, team composition, levels, and notable strategy changes. Only documents changes relative to base Emerald.

## Global Trainer Rules

- **No bag items**: opposing trainers never use items from their bag
  (`B_NO_TRAINER_ITEMS = TRUE` in `include/config/battle.h`). The
  `Items:` lines still present in `src/data/trainers.party` are ignored.
  Held items on trainer Pokémon still work.
- **Player Bag disabled**: the player cannot use the Bag in trainer
  battles (`B_NO_BAG_AGAINST_TRAINERS = TRUE`).
- **Battle style**: Set style is mandatory (`B_FORCE_SET_STYLE = TRUE`):
  the player is not offered a switch when an opposing Pokémon faints.

## Route 103

### Rival, first battle (`TRAINER_MAY_ROUTE_103_*`, `TRAINER_BRENDAN_ROUTE_103_*`) — Modified (Implemented – Untested)

- All six versions (May or Brendan, with Treecko, Torchic or Mudkip):
  IVs raised from 0 to 8 in every stat. Team (one starter, Lv. 5),
  moves and AI unchanged.

## Petalburg City

### Wally (`TRAINER_WALLY_PETALBURG`) — Added (Implemented – Untested)

- **Map**: Petalburg City, west entrance (first visit, required battle;
  see "Petalburg City" in `world.md`).
- **Class / sprite**: Rival, Wally. Single battle, AI "Basic Trainer",
  no held items.
- **Team** (IVs 8 in every stat, no EVs; moves chosen by hand among
  those each species learns by level-up at or below its level):

| Pokémon | Level | Ability | Nature | Moves |
|---|---|---|---|---|
| Ralts | 7 | Synchronize | Modest | Confusion, Disarming Voice, Double Team, Growl |
| Swablu | 7 | Natural Cure | Hasty | Peck, Disarming Voice, Growl |

- Swablu has only three moves: at Lv. 7 it has learned no other move.
- New trainer entry for this battle, ID 855 (`TRAINERS_COUNT_EMERALD`
  855 → 856; 8 free trainer slots left before
  `MAX_TRAINERS_COUNT_EMERALD`, 864). Wally's other battles keep their
  own entries: Mauville City (`TRAINER_WALLY_MAUVILLE`) and Victory Road
  (`TRAINER_WALLY_VR_1`; `_VR_2` to `_VR_5` are the post-game battle and
  its rematches).
- For comparison: the Route 102 trainers are at Lv. 3–5 and the rival on
  Route 103 at Lv. 5.

## Petalburg Woods

### Team Aqua Grunt (`TRAINER_GRUNT_PETALBURG_WOODS_2`) — Added (Implemented – Untested)

- **Map**: Petalburg Woods, at the Deep Petalburg Woods opening (x 45,
  y 14, facing west, sight 4), visible from Mr. Stone's request
  (`FLAG_HIDE_PETALBURG_WOODS_DEEP_GRUNT`). After losing he runs into
  the opening and disappears (see `world.md`).
- **Entry**: reuses the unused vanilla entry `TRAINER_GRUNT_UNUSED`
  (ID 568, renamed), so no new trainer slot is used. Its old team
  (female Team Magma grunt with Wailmer and Zubat, Lv. 31) was replaced.
- **Class / sprite**: Team Aqua, Aqua Grunt M, Aqua music. Single
  battle, AI "Check Bad Move" (as the vanilla Petalburg Woods grunt),
  no held items.
- **Team (provisional)**:

| Pokémon | Level | IVs | Moves |
|---|---|---|---|
| Poochyena | 13 | 8 in every stat | Default level-up moves |
| Carvanha | 13 | 8 in every stat | Default level-up moves |

- For comparison: Roxanne's Geodude is Lv. 12; the vanilla Petalburg
  Woods grunt has a Lv. 9 Poochyena.

## Deep Petalburg Woods

Event and positions in `world.md` ("Deep Petalburg Woods event"). New
entries `TRAINER_GRUNT_DEEP_PETALBURG_WOODS_1`–`_5` and
`TRAINER_SHELLY_DEEP_PETALBURG_WOODS` (IDs 856–861;
`TRAINERS_COUNT_EMERALD` is now 862, leaving two free slots below
`MAX_TRAINERS_COUNT_EMERALD` 864). The vanilla Matt and Shelly entries
are unchanged. Matt has no battle here: Norman battles him (simulated, not fought).

Levels are deliberately above the next vanilla Gym (Brawly's ace is
Lv. 19): the project raises the mid-game level curve with more battles.
Planned (after in-game testing): add more trainer battles before this
event (number and places not yet decided) so that reaching these levels
does not need grinding.
No Pokémon is below its normal evolution level. The Grunt species are
provisional: the Team Aqua and Team Magma rosters are still to be
defined with the expanded Pokédex (see `roadmap.md`).

### Team Aqua Grunts (`TRAINER_GRUNT_DEEP_PETALBURG_WOODS_1`–`_5`) — Added (Implemented – Untested)

Team Aqua class, Aqua Grunt M/F sprites, Aqua music, single battles,
AI "Check Bad Move", IVs 8 in every stat, no natures, abilities or held
items set.

| Grunt | Where | Pokémon (level: moves) |
|---|---|---|
| 1 (M) | Required, first | Zubat 17: Poison Fang, Astonish, Supersonic, Absorb · Poochyena 17: Bite, Howl, Sand Attack, Leer |
| 2 (F) | Required, second | Wingull 17: Wing Attack, Water Gun, Quick Attack, Supersonic · Carvanha 18: Bite, Poison Fang, Aqua Jet, Scary Face |
| 3 (M) | Required, pond entrance | Tentacool 18: Water Pulse, Acid, Wrap, Supersonic · Zubat 18: Poison Fang, Astonish, Supersonic, Mean Look · Poochyena 18: Bite, Roar, Howl, Sand Attack |
| 4 (F) | Dead end (Silver Powder) | Purrloin 19: Fake Out, Fury Swipes, Torment, Sand Attack · Corphish 19: Knock Off, Bubble Beam, Taunt, Harden |
| 5 (M) | Dead end (Super Potion) | Krabby 19: Metal Claw, Mud Shot, Water Gun, Protect · Zubat 19: Poison Fang, Astonish, Supersonic, Mean Look |

### Shelly (`TRAINER_SHELLY_DEEP_PETALBURG_WOODS`) — Added (Implemented – Untested)

Single battle, started right after the scene with no heal (Norman battles Matt meanwhile; see `world.md`). Aqua Admin
class, Aqua Admin F sprite, Aqua music, AI "Basic Trainer", IVs 20 in
every stat. Her team plays in rain (Rain Dance is a TM move; trainers
may use TM moves).

| Pokémon | Level | Ability | Nature | Item | Moves |
|---|---|---|---|---|---|
| Wingull | 22 | Hydration | Modest | Damp Rock | Rain Dance (TM), Water Pulse, Wing Attack, Supersonic |
| Carvanha | 22 | Speed Boost (Hidden) | Adamant | — | Bite, Ice Fang, Poison Fang, Aqua Jet |
| Lombre | 22 | Swift Swim | Modest | Oran Berry | Fake Out, Mega Drain, Water Gun, Knock Off |
