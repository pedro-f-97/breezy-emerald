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

*No trainer entries recorded yet.*