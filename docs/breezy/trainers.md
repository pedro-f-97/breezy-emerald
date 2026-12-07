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
