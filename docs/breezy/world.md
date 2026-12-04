# Breezy Emerald — World Documentation

Records world changes: map layouts, route connections, progression gates, events, and item placements. Only documents changes relative to base Emerald.

## World Decisions (approved)

- **Contests**: kept.
- **Secret Bases**: removed, except the move Secret Power, which stays.
  Not yet implemented. The removal covers the bases themselves (map
  entrances, scripts and related features); the exact list will be
  recorded when implemented. Removing the `secretBases` save data
  (`include/global.h`, 20 bases, roughly 3 KB) frees save space for other
  features but changes the save layout, so old saves would no longer be
  compatible.
- **PC, Fly and Teleport**: unchanged from vanilla.

## Fallarbor Town

### Move Reminder's House (`FallarborTown_MoveRelearnersHouse`)

- **Modified** — Move Reminder NPC
  (`data/maps/FallarborTown_MoveRelearnersHouse/scripts.inc`):
  - Charges ¥500 per move instead of a Heart Scale. The money box is
    shown while the price is asked. If the player has less than ¥500,
    the NPC refuses. The money is removed only after a move is taught.
  - Introduces himself as "MOVE REMINDER" instead of "MOVE TUTOR".
  - New dialogue with a greedy personality ("I don't work for free, kid. Come back with some cash.").
  - Still teaches level-up moves only, to Pokémon in the party or PC.