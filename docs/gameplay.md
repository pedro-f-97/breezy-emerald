# Gameplay

This document records approved gameplay design decisions and their implementation status.

## Approved Features

| Feature | Intended Direction | Status |
|---|---|---|
| Physical/Special Split | Use move-based categories | Implemented |
| Fairy Type | Include the Fairy type | Implemented |
| Moves and Abilities | Support content through Generation VI | Planned |
| Hidden Abilities | Make Hidden Abilities available | Planned |
| IVs, EVs and Natures | Retain these systems | Implemented (IVs/EVs display) |
| DexNav | Include DexNav functionality | Planned |
| Reusable TMs | TMs should be reusable | Planned |
| HM Replacement when Learning Moves | HMs can be replaced when a Pokémon learns a new move | Implemented (awaiting in-game test) |
| HM Restrictions | Reduce mandatory HM requirements | Planned |
| Mega Evolution | Disabled initially | TBD |

## Design Constraints

- No Z-Moves, Dynamax or Terastallization.
- No arbitrary changes to Pokémon base stats.
- Difficulty should come from team composition, movesets,
  abilities, items and trainer strategies.

## Implementation Notes

Record relevant implementation details only when a feature
is actually being developed or modified.

- **IVs/EVs display (summary screen)**: `P_SUMMARY_SCREEN_IV_EV_INFO`,
  `P_SUMMARY_SCREEN_IV_EV_VALUES` and `P_SUMMARY_SCREEN_IV_EV_TILESET`
  are enabled. The Skills page cycles STATS → IVs → EVs with A and shows
  numeric IVs/EVs. This works in both the party and PC storage. Nature is
  already shown in the Info page memo, and stats are coloured by nature
  (`P_SUMMARY_SCREEN_NATURE_COLORS`). The enemy team sheet continues to
  hide IVs/EVs through the `BXPY_OPEN_TEAM_SHEET_SHOW_ENEMY_STAT_*`
  configs, which were left unchanged.
- **HM replacement when learning moves**: `P_CAN_FORGET_HIDDEN_MOVE` is
  enabled in `include/config/pokemon.h`. HMs can now be selected when a
  Pokémon must replace a move to learn a new one, whether through
  level-up, TM/HM use, evolution, battle learning or the Move
  Reminder/Tutor. This does not add a standalone "forget move" action:
  the Move Deleter already allowed deleting HMs, and remains the only
  way to forget a move outside a move-learning prompt.
- **HM badge requirements**: overworld HM use is still gated by Gym
  Badges and is unaffected by `P_CAN_FORGET_HIDDEN_MOVE`. Field moves
  continue to check `IsFieldMoveUnlocked()`, which requires the badge
  mapped in `gFieldMoveInfo` (`src/field_move.c`).
- **Last Surf protection**: with `P_CAN_FORGET_HIDDEN_MOVE` enabled,
  `IsLastMonThatKnowsSurf()` (`src/party_menu.c`) no longer blocks the
  Move Deleter from deleting Surf from the only Pokémon that knows it.
  Players must therefore ensure they can re-teach Surf (the HM remains
  in the bag) or reach a Move Deleter again.
