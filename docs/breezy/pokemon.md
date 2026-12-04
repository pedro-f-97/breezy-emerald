# Breezy Emerald — Pokémon Documentation

Records Pokémon species changes: availability, encounter locations/methods, special conditions, and evolution methods. Only documents changes relative to base Emerald.

## Scope Rules (approved)

- **Generations I–VI only.** Not yet implemented: Generations VII–IX are
  still enabled (`P_GEN_7_POKEMON`, `P_GEN_8_POKEMON`, `P_GEN_9_POKEMON`
  = `TRUE` in `include/config/species_enabled.h`).
- **Regional forms excluded**: Alolan, Galarian, Hisuian and Paldean
  forms are not available.
- **Later-generation evolutions of Generation I–VI species are included**
  (e.g. Annihilape, Kingambit, Farigiraf, Ursaluna, Dudunsparce). Their
  evolution methods will be simplified case by case; each change must be
  recorded here with the original and new method.
- **Trade evolutions without a held item become level-up evolutions** at
  a single global level: 36 (`P_TRADE_EVO_LEVEL` in
  `include/config/pokemon.h`). See "Evolution Changes" below.
- **Trade evolutions with a held item** keep their existing alternative:
  using the item on the Pokémon from the Bag (`EVO_ITEM`, already
  provided by pokeemerald-expansion). No level-up method is added,
  because several of them are branches (Poliwhirl, Slowpoke, Clamperl).
  The items must be made obtainable during the world redesign.
- **Starters unchanged**: Treecko, Torchic and Mudkip.
- **In-game trades and fossils** will be expanded to provide Pokémon from
  other generations. Details not yet defined.

## Evolution Changes

### Trade evolutions → level 36 (Implemented – Untested)

A level-up evolution at `P_TRADE_EVO_LEVEL` (36) was added as the first
entry of each evolution list. The original methods (trade, and the
Linking Cord where it existed) were kept; the Linking Cord is not
obtainable in Hoenn.

| Species | Evolves into | Original method | New method |
|---|---|---|---|
| Kadabra | Alakazam | Trade, or Linking Cord | Level 36 (trade and Linking Cord kept) |
| Machoke | Machamp | Trade, or Linking Cord | Level 36 (trade and Linking Cord kept) |
| Graveler | Golem | Trade, or Linking Cord | Level 36 (trade and Linking Cord kept) |
| Haunter | Gengar | Trade, or Linking Cord | Level 36 (trade and Linking Cord kept) |
| Boldore | Gigalith | Trade, or Linking Cord | Level 36 (trade and Linking Cord kept) |
| Gurdurr | Conkeldurr | Trade, or Linking Cord | Level 36 (trade and Linking Cord kept) |
| Karrablast | Escavalier | Trade for a Shelmet | Level 36 (trade kept) |
| Shelmet | Accelgor | Trade for a Karrablast | Level 36 (trade kept) |
| Phantump | Trevenant | Trade, or Linking Cord | Level 36 (trade and Linking Cord kept) |
| Pumpkaboo (all 4 sizes) | Gourgeist (same size) | Trade, or Linking Cord | Level 36 (trade and Linking Cord kept) |

Graveler's Alolan form is not changed (regional forms are excluded).

### Trade evolutions with a held item (unchanged)

These already evolve by using the item from the Bag, in addition to
trading while holding it: Poliwhirl → Politoed and Slowpoke → Slowking
(King's Rock), Onix → Steelix and Scyther → Scizor (Metal Coat),
Rhydon → Rhyperior (Protector), Seadra → Kingdra (Dragon Scale),
Electabuzz → Electivire (Electirizer), Magmar → Magmortar (Magmarizer),
Porygon → Porygon2 (Up-Grade), Porygon2 → Porygon-Z (Dubious Disc),
Feebas → Milotic (Prism Scale; also high Beauty), Dusclops → Dusknoir
(Reaper Cloth), Clamperl → Huntail / Gorebyss (Deep Sea Tooth / Deep Sea
Scale), Spritzee → Aromatisse (Sachet) and Swirlix → Slurpuff (Whipped
Dream).

#### Item availability in Hoenn (verified in the code)

Sources checked: map scripts, item balls and hidden items in Hoenn maps
(Kanto/FRLG maps excluded), Poké Marts, the Battle Frontier Exchange
Service Corner, and wild held items (`itemRare` in the species data) for
species with Hoenn wild encounters. A wild Pokémon holds its `itemRare`
item 5% of the time (20% with a lead Pokémon whose ability boosts held
items, such as Compound Eyes; `src/pokemon.c`).

| Item | Evolution | Hoenn sources |
|---|---|---|
| King's Rock | Politoed, Slowking | Mossdeep City boy (one-time gift, `MossdeepCity_EventScript_KingsRockBoy`); Battle Frontier Exchange Service Corner (64 BP); wild Hariyama, Victory Road (5%) |
| Metal Coat | Steelix, Scizor | Wild only: Magnemite and Magneton, New Mauville; Skarmory, Route 113 (5%) |
| Deep Sea Tooth | Huntail | Captain Stern, Slateport Harbor (one-time, choose Tooth **or** Scale for the Scanner); wild Carvanha and Sharpedo (5%) |
| Deep Sea Scale | Gorebyss | Captain Stern, Slateport Harbor (same one-time choice); wild Chinchou and Relicanth, underwater Routes 124/126 (5%) |
| Dragon Scale | Kingdra | **Not obtainable** (only Kanto sources) |
| Electirizer | Electivire | **Not obtainable** (only Kanto sources) |
| Magmarizer | Magmortar | **Not obtainable** (only Kanto sources) |
| Protector | Rhyperior | **Not obtainable** |
| Up-Grade | Porygon2 | **Not obtainable** |
| Dubious Disc | Porygon-Z | **Not obtainable** |
| Prism Scale | Milotic | **Not obtainable** (Feebas can still evolve with high Beauty) |
| Reaper Cloth | Dusknoir | **Not obtainable** |
| Sachet | Aromatisse | **Not obtainable** |
| Whipped Dream | Slurpuff | **Not obtainable** |

Ten of the fourteen items have no Hoenn source, and Metal Coat is only
available as a rare wild held item. Plan: place some of them in the world
and sell the rest in a shop (locations not yet defined), as part of the
world redesign (`roadmap.md`).

*No species entries recorded yet.*