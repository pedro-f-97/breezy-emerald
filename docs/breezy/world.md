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

## Move Tutors (all Hoenn)

- **Modified** — every Move Tutor charges ¥250 per move and can teach
  any number of times (previously free and once only). Their flavour
  dialogue is unchanged; a shared price question, a "not enough money"
  line and a payment message were added (`data/text/move_tutors.inc`).

| Move | Location | Script |
|---|---|---|
| Swagger | Slateport City — Pokémon Fan Club | `SlateportCity_PokemonFanClub_EventScript_SwaggerTutor` |
| Rollout | Mauville City | `MauvilleCity_EventScript_RolloutTutor` |
| Fury Cutter | Verdanturf Town — Pokémon Center 1F | `VerdanturfTown_PokemonCenter_1F_EventScript_FuryCutterTutor` |
| Mimic | Lavaridge Town — House | `LavaridgeTown_House_EventScript_MimicTutor` |
| Metronome | Fallarbor Town — Poké Mart | `FallarborTown_Mart_EventScript_MetronomeTutor` |
| Sleep Talk | Fortree City — House 2 | `FortreeCity_House2_EventScript_SleepTalkTutor` |
| Substitute | Lilycove City — Department Store Rooftop | `LilycoveCity_DepartmentStoreRooftop_EventScript_SubstituteTutor` |
| DynamicPunch | Mossdeep City | `MossdeepCity_EventScript_DynamicPunchTutor` |
| Double-Edge | Sootopolis City — Pokémon Center 1F | `SootopolisCity_PokemonCenter_1F_EventScript_DoubleEdgeTutor` |
| Explosion | Pacifidlog Town — Pokémon Center 1F | `PacifidlogTown_PokemonCenter_1F_EventScript_ExplosionTutor` |
