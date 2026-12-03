# Gameplay

This document records approved gameplay design decisions and their implementation status.

## Approved Features

| Feature | Intended Direction | Status |
|---|---|---|
| Physical/Special Split | Use move-based categories | Planned |
| Fairy Type | Include the Fairy type | Planned |
| Moves and Abilities | Support content through Generation VI | Planned |
| Hidden Abilities | Make Hidden Abilities available | Planned |
| IVs, EVs and Natures | Retain these systems | Implemented (IVs/EVs display) |
| DexNav | Include DexNav functionality | Planned |
| Reusable TMs | TMs should be reusable | Planned |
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