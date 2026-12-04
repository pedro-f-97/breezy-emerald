# Breezy Emerald — Changelog

Chronological record of significant project changes. Entries ordered newest first.

## Format

Each entry includes:
- **Date** (YYYY-MM-DD)
- **Category** (pokemon, trainers, moves, gameplay, world)
- **Change Type** (Added, Modified, Removed)
- **Description** of the change

---

## 2026-12-04

### Gameplay — Modified

- Enabled `P_CAN_FORGET_HIDDEN_MOVE` (`include/config/pokemon.h`), allowing
  HMs to be replaced when a Pokémon learns a new move through level-up,
  TM/HM use, evolution, battle learning or the Move Reminder/Tutor. The
  Move Deleter already allowed deleting HMs. Overworld HM use still requires
  the corresponding Gym Badge. Deleting Surf from the only Pokémon that
  knows it is no longer blocked.

## 2026-12-03

### Gameplay — Modified

- Enabled IVs and EVs display on the summary screen Skills page
  (`P_SUMMARY_SCREEN_IV_EV_INFO`, `P_SUMMARY_SCREEN_IV_EV_VALUES`,
  `P_SUMMARY_SCREEN_IV_EV_TILESET`). Players can cycle STATS → IVs → EVs
  with A in both the party and PC storage, with numeric IV/EV values.
  The enemy team sheet continues to hide IVs/EVs.