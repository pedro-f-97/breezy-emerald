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

## Wild Encounter Distribution Rules (approved)

Rules for the wild encounter redesign. They guide every change to
`src/data/wild_encounters.json`; none of the vanilla tables has been
changed yet.

1. **Repetition**: a species appears in at most 3 locations per
   encounter method (grass, surfing, each rod, Rock Smash). A cave with
   several floors or rooms counts as one location. Very common water
   species may appear in up to about 5 locations.
2. **Table sizes**, per time period: grass and caves 4–6 species;
   surfing 2–4; each rod 1–3; Rock Smash 1–3.
3. **Habitat**: each location has a coherent habitat theme (for example
   forest, coast, mountain, marsh or cave), and its species fit it.
4. **Evolved forms** appear only in areas whose levels are near or above
   their evolution level, and at low rates. A base form and its
   evolution should not share a table, except late in the game.
5. **Coverage**: every Generation I–VI species is obtainable in some
   way: wild, gift, in-game trade, egg, static encounter, or evolution
   or breeding from an obtainable species.
6. **Rare species and pseudo-legendaries** use 1–5% slots or appear only
   at night. The DexNav-only hidden tables are also an option.
7. **Time of day**: night tables are used where they add variety; not
   every table needs a night version. See "Time-of-Day Wild Encounters"
   in `gameplay.md`.
8. **Separate decisions**: legendary and mythical Pokémon, starters from
   other generations and fossils are decided separately.

Workflow: the vanilla tables are reviewed species by species in Hoenn
Pokédex order (starting with Poochyena), reducing repetition to make
room for species from other generations. Each change is recorded in
this document with the species, location, method and conditions.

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
  and Kingambit (Bisharp). Their evolution methods were simplified where
  needed (see "Later-generation evolutions" under "Evolution Changes").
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
entry of each evolution list. The trade method was kept. The Linking
Cord method was removed together with the item (see `gameplay.md`); it
was never obtainable in Hoenn.

| Species | Evolves into | Original method | New method |
|---|---|---|---|
| Kadabra | Alakazam | Trade, or Linking Cord | Level 36 (trade kept; Linking Cord removed) |
| Machoke | Machamp | Trade, or Linking Cord | Level 36 (trade kept; Linking Cord removed) |
| Graveler | Golem | Trade, or Linking Cord | Level 36 (trade kept; Linking Cord removed) |
| Haunter | Gengar | Trade, or Linking Cord | Level 36 (trade kept; Linking Cord removed) |
| Boldore | Gigalith | Trade, or Linking Cord | Level 36 (trade kept; Linking Cord removed) |
| Gurdurr | Conkeldurr | Trade, or Linking Cord | Level 36 (trade kept; Linking Cord removed) |
| Karrablast | Escavalier | Trade for a Shelmet | Level 36 (trade kept) |
| Shelmet | Accelgor | Trade for a Karrablast | Level 36 (trade kept) |
| Phantump | Trevenant | Trade, or Linking Cord | Level 36 (trade kept; Linking Cord removed) |
| Pumpkaboo (all 4 sizes) | Gourgeist (same size) | Trade, or Linking Cord | Level 36 (trade kept; Linking Cord removed) |

Graveler's Alolan form is not changed (regional forms are disabled).

### Later-generation evolutions (Implemented – Untested)

Evolution methods of the later-generation evolutions kept for Generation
I–VI species. The original methods were kept alongside the new ones
unless stated otherwise.

| Species | Evolves into | Original method | New method |
|---|---|---|---|
| Ursaring | Ursaluna | Use a Peat Block in the Hisui region at night (impossible in Hoenn) | Level 36 (`P_TRADE_EVO_LEVEL`); Peat Block method kept |
| Stantler | Wyrdeer | Use Psyshield Bash 20 times in battle (impossible: Stantler cannot learn Psyshield Bash) | Level 36 (`P_TRADE_EVO_LEVEL`); original method kept |
| Bisharp | Kingambit | Level up after defeating 3 Bisharp holding a Leader's Crest | Use a Leader's Crest from the Bag, like an evolution stone; original method kept |
| Primeape | Annihilape | Level up after using Rage Fist 20 times in battle | Level up while knowing Rage Fist (replaces the original method). Primeape learns Rage Fist at level 35 |
| Scyther | Kleavor | Use a Black Augurite from the Bag | Unchanged |
| Girafarig | Farigiraf | Level up while knowing Twin Beam (learned at level 32) | Unchanged |
| Dunsparce | Dudunsparce | Level up while knowing Hyper Drill (learned at level 32); 1% chance of the Three-Segment form, based on personality value | Unchanged |

- **Leader's Crest** (`src/data/items.h`): changed from an item that
  cannot be used (`ItemUseOutOfBattle_CannotUse`, `ITEM_USE_BAG_MENU`)
  to an evolution item used on a party Pokémon
  (`ItemUseOutOfBattle_EvolutionStone`, `ITEM_USE_PARTY_MENU`). Its
  description is unchanged.
- In Bisharp's evolution list the new Leader's Crest entry comes after
  the original one, because the expansion test
  `test/battle/evolution_tracker.c` expects the original condition first.
- `P_TRADE_EVO_LEVEL` (`include/config/pokemon.h`) is shared with the
  trade evolutions: changing it also changes Ursaluna and Wyrdeer.
- Leader's Crest and Black Augurite are not yet obtainable in Hoenn (see
  the item table below).

### Trade evolutions with a held item (Implemented – Untested)

`I_USE_EVO_HELD_ITEMS_FROM_BAG = TRUE` (`include/config/item.h`; was
`FALSE`). These Pokémon now evolve by using the item from the Bag on
them, like an evolution stone, in addition to trading while holding it.
The item-use evolution entries already existed in the species data, but
with the config off the items could not be used from the Bag, so these
evolutions required a trade: Poliwhirl → Politoed and Slowpoke → Slowking
(King's Rock), Onix → Steelix and Scyther → Scizor (Metal Coat),
Rhydon → Rhyperior (Protector), Seadra → Kingdra (Dragon Scale),
Electabuzz → Electivire (Electirizer), Magmar → Magmortar (Magmarizer),
Porygon → Porygon2 (Up-Grade), Porygon2 → Porygon-Z (Dubious Disc),
Feebas → Milotic (Prism Scale; also high Beauty), Dusclops → Dusknoir
(Reaper Cloth), Clamperl → Huntail / Gorebyss (Deep Sea Tooth / Deep Sea
Scale), Spritzee → Aromatisse (Sachet) and Swirlix → Slurpuff (Whipped
Dream).

The same config also lets these level-up-while-holding items be used
from the Bag, with the same time-of-day condition: Happiny → Chansey
(Oval Stone, day), Sneasel → Weavile (Razor Claw, night) and Gligar →
Gliscor (Razor Fang, night). The items can still be given to a Pokémon
to hold.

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
| Dragon Scale | Kingdra | Held by Horsea "SEASOR", the in-game trade in Pacifidlog Town (`PacifidlogTown_House3`, one-time, for a Bagon; was Wave Mail, see `world.md`) |
| Electirizer | Electivire | **Not obtainable** (only Kanto sources) |
| Magmarizer | Magmortar | **Not obtainable** (only Kanto sources) |
| Protector | Rhyperior | **Not obtainable** |
| Up-Grade | Porygon2 | **Not obtainable** |
| Dubious Disc | Porygon-Z | **Not obtainable** |
| Prism Scale | Milotic | Lilycove Museum 2F curator, once, after all five contest paintings are on display (Feebas can also evolve with high Beauty) |
| Reaper Cloth | Dusknoir | **Not obtainable** |
| Sachet | Aromatisse | **Not obtainable** |
| Whipped Dream | Slurpuff | **Not obtainable** |
| Leader's Crest | Kingambit | **Not obtainable** (Bisharp holds it as `itemRare`, but has no Hoenn encounter) |
| Black Augurite | Kleavor | **Not obtainable** |

Eight of the fourteen held-item trade evolution items have no Hoenn source,
and Metal Coat is only available as a rare wild held item. The Leader's
Crest and Black Augurite, used by later-generation evolutions, have no
Hoenn source either. Plan: place some of them in the world
and sell the rest in a shop (locations not yet defined), as part of the
world redesign (`roadmap.md`).

*No species entries recorded yet.*