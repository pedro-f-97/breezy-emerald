# Breezy Emerald — Wild Encounter Guide

The rules that every change to `src/data/wild_encounters.json` follows.
They are guidelines, not fixed numbers: exceptions are decided case by
case. The method mechanics (fishing levels, slot rates) and the notes on
single species are in `pokemon.md`; the day and night periods are in
"Time-of-Day Wild Encounters" in `gameplay.md`.

## Zones

- **A zone is a geographic area**, independent of Gyms and story stages.
  A small route with two landscapes stays one zone.
- **Caves** are divided by depth: the deeper parts can be separate zones.
- **Revisit layers**: a zone can have tables for methods the player gets
  later (Rock Smash, Surf, Dive, better fishing), with their own levels.

## Species Choice

- **Habitat**: each zone has a defined, thematic habitat, and its species
  fit it, while keeping variety inside the theme.
- **Repetition**: avoid reusing a species across different habitat themes, so that as many distinct species as possible remain available. Reuse is acceptable—and expected—between zones that share the same thematic habitat: for example, coastal zones may keep the same core species with only small local differences. No fixed maximum is set; repetition should be justified by habitat similarity rather than convenience.
- **Kept for Dive**: the Chinchou line, Clamperl and Relicanth appear only
  underwater, not when surfing or fishing.
- **Table size**: no fixed template; each table is built for its zone.
- **Generation III species** have slight priority, ideally in a different
  place from vanilla Emerald, so that the game feels fresh to players who
  know it.
- **Coverage**: every Generation I–VI species is obtainable in some way:
  wild, gift, in-game trade, egg, static encounter, or evolution or
  breeding from an obtainable species.

## Levels and Rarity

- **Evolved forms** follow the evolution rule in `trainers.md`.
- **Baby Pokémon** appear in the wild sparingly, and only
  when their family is chosen for that zone; otherwise they are obtained
  by breeding.
- **Rare species**, pseudo-legendaries included, appear in the wild with
  low rates.
- **Night tables** are a bonus where they fit the zone; a zone without one
  uses its day table all day.

## Decided Separately

These do not take normal wild slots:
- Legendary and mythical Pokémon.
- Unique special Pokémon: Porygon, Rotom, Spiritomb, Unown and Castform.
- Fossils, as in base Emerald (see "Fossils" in `pokemon.md`).
- Starters from other generations (open).

DexNav hidden tables (`hidden_mons`) are not used.
