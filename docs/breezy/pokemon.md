# Breezy Emerald — Pokémon Documentation

Records Pokémon species changes: availability, encounter locations/methods, special conditions, and evolution methods. Only documents changes relative to base Emerald.

## Scope Rules (approved)

- **Generations I–VI only** (Implemented – Untested). See "Species
  Availability" below.
- **Regional forms excluded** (Implemented – Untested): Alolan, Galarian,
  Hisuian and Paldean forms are not available.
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

## Species Availability (Implemented – Untested)

Set in `include/config/species_enabled.h`:

| Setting | Value | Effect |
|---|---|---|
| `P_GEN_7_POKEMON` | `FALSE` (was `TRUE`) | Generation VII species removed |
| `P_GEN_8_POKEMON` | `FALSE` (was `TRUE`) | Generation VIII species removed |
| `P_GEN_9_POKEMON` | `FALSE` (was `TRUE`) | Generation IX species removed |
| `P_REGIONAL_FORMS` | `FALSE` (was `TRUE`) | Alolan, Galarian, Hisuian and Paldean forms removed, including their regional evolutions |
| `P_GEN_8_CROSS_EVOS`, `P_GEN_9_CROSS_EVOS` | `TRUE` (unchanged) | Later-generation evolutions of Generation I–VI species kept |
| `P_GIGANTAMAX_FORMS` | `FALSE` (was `TRUE`) | Gigantamax forms removed (Dynamax is excluded from the project) |
| `P_TERA_FORMS` | `FALSE` (was `TRUE`) | Tera forms removed (Terastallization is excluded; these forms belong to Generation IX species, which are already disabled) |

- A generation is defined by the first member of a family, so a disabled
  generation removes the whole family.
- **Later-generation evolutions kept** (Generation I–VI families):
  Kleavor (Scyther), Wyrdeer (Stantler), Ursaluna (Teddiursa line),
  Annihilape (Primeape), Farigiraf (Girafarig), Dudunsparce (Dunsparce)
  and Kingambit (Bisharp). Their evolution methods are still the original
  ones and are planned to be simplified; some cannot currently be met in
  Hoenn (e.g. Ursaluna requires the Hisui region).
- **Ursaluna Bloodmoon** (a Generation IX form) stays in the code; it has
  no evolution method and is not obtainable.
- **Excluded as a side effect**: Basculegion (evolves from Hisuian
  Basculin); Dipplin, Hydrapple and Archaludon (Generation VIII
  families); Sirfetch'd, Obstagoon, Perrserker, Mr. Rime, Cursola,
  Runerigus, Sneasler, Overqwil and Clodsire (regional evolutions).
- Verified: no wild encounter table, trainer party, map script, in-game
  trade or Battle Frontier set uses a removed species or regional form.
  The expansion test build forces all species on (`include/config/test.h`),
  so tests are not affected.
- **National Pokédex**: the count is now 1019 (Hydrapple, set by
  `P_GEN_9_CROSS_EVOS` in `include/constants/pokedex.h`) instead of 1025.
  Kept evolutions keep their official numbers (e.g. Kingambit #983).
  The National Pokédex keeps official numbers on purpose (approved);
  consecutive numbering will come from a new Hoenn Regional Pokédex (Planned, see
  `roadmap.md`).
  Unseen entries after #721 are hidden from the National Pokédex list
  (see "National Pokédex without later-generation gaps" in
  `gameplay.md`).
- **Save compatibility**: the Pokédex seen/caught flags shrink by one byte
  each, which changes the save layout. Saves from earlier builds are not
  compatible; a new game is required.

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

Graveler's Alolan form is not changed (regional forms are disabled).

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