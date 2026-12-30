# Breezy Emerald — Pokémon Documentation

The rules for Pokémon availability, wild encounters and evolutions, and
what differs from base Emerald. The encounter tables are not repeated
here: they are in `src/data/wild_encounters.json`, and the world viewer
shows them per place and per rod level (`tools/breezy/world_viewer/README.md`).
Status is in `roadmap.md`; history is in git.

## Scope Rules

- **Generations I–VI only**, without regional forms (Alolan, Galarian,
  Hisuian and Paldean). See "Species Availability".
- **Later-generation evolutions of Generation I–VI species are included**
  (e.g. Annihilape, Kingambit, Farigiraf, Ursaluna, Dudunsparce), with
  simplified methods where the original one is impossible in Hoenn.
- **Trade evolutions without a held item** also happen at level 36
  (`P_TRADE_EVO_LEVEL`); **trade evolutions with a held item** also
  happen by using the item from the Bag. See "Evolution Changes".
- **Starters**: Treecko, Torchic and Mudkip, with a fixed Nature and good, but
  not perfect, IVs: no soft-resetting for a usable one, while perfect ones stay
  worth chasing.
- **In-game trades and fossils** will provide Pokémon from other
  generations (see "In-Game Trades and Fossils" in `roadmap.md`).

## Wild Encounters

The rules for choosing species, levels and zones are in
`wild-encounters.md`.

### Method rules

- **Fishing**: one Fishing Rod with three levels (see `gameplay.md`).
  "Old Rod", "Good Rod" and "Super Rod" name the slot groups of each
  fishing table: level 1 uses the Old Rod slots, level 2 mixes Old 40% /
  Good 60%, level 3 Old 20% / Good 30% / Super 50%.
- **Fishing levels** depend on the slot group, not on the map: Old Rod 4–8,
  Good Rod 25–35, Super Rod 30–50.
- **Good Rod slot rates** are 60/37/3 on every map (vanilla 60/20/20), to
  allow a rare slot (`fishing_mons` in `wild_encounters.json`).
- **Feebas** is fished with the Good Rod (3%) in Meteor Falls and on the
  Route 119 river; the Route 119 Feebas tiles are disabled
  (`WE_FEEBAS_SPOTS = FALSE`). Meteor Falls fishing has no Goldeen.
- **Surfing**: slot rates 60/30/5/4/1. Levels depend on when
  each coast is reached (see the curve below).
- **Rock Smash** tables are for a later visit: Rock Smash works in the
  field only with the Dynamo Badge.

### Level curve (grass)

Route 101 (2–3), Route 103 (2–4), Route 102 (4–5), Route 104 south (4–6),
Petalburg Woods (5–7), Rustboro Pond (6–8), Rustboro City (7–9),
Route 116 (8–11), Rusturf Tunnel (9–12), Deep Petalburg Woods (13–16),
Route 115 (17–20), Meteor Falls entrance room (18–21), Route 114 (20–24),
Desert Underpass (21–25, entered from Fallarbor Town), Route 113 (22–26),
Route 112 (25–28, reached early from the north of Route 111), Desert, Desert
Oasis and Desert Passage (25–28), Rocky Canyon (27–30), Route 119 (30–33), Route 118 (31–34), Route 117 (31–34), Mauville City (33–36),
New Mauville (33–37), Fiery Path (26–28, entered from the south after
Mauville City), Magma Hideout (37–40, one table for every floor), Jagged Pass (38–41),
Granite Cave (38–40, rising by floor to 40–42; the same levels with Rock
Smash), Route 135 (39–42, with a night table), Abandoned Ship (38–40; 40–42 on its hidden floor),
Seafloor Cavern (41–43), Sky Pillar (42–46, rising by floor),
Mirage Island (12–14, below the curve on purpose).
Surfing: Lv. 15–21 on the early coasts; Lv. 37–41 from Route 105 and
Dewford Town to Route 109 and Slateport City; Lv. 38–42 inside the
Abandoned Ship; Lv. 40–43 on Routes 127 to 134, at Mirage Island and in Pacifidlog
Town.

### Species notes

- **Forms**: Shellos is the West Sea form; Rattata and Meowth are the
  Kanto forms; wild Pumpkaboo is always the Average size.

- **Urban zones** (Rustboro City, Mauville City): tall grass with
  common city species. Mauville City uses Patrat, Purrloin, Glameow and
  Grimer plus the Pidove and Trubbish lines of Rustboro, each in the form
  its level allows; it has a night table.

## Fossils

- **Dome Fossil**: at the end of the underwater corridor below the Deep
  Petalburg Woods pond (needs Surf and Dive), revived into **Kabuto, Lv. 20**
  on Devon Corporation 2F. One fossil is revived at a time.
- **Skull Fossil**: given by Steven in the Meteor Falls Fossil Tunnel,
  revived into **Cranidos, Lv. 20**.
- **Jaw Fossil**: lies on Desert Passage B1F, in a sealed area reached only
  by diving in the lower pond and surfacing under the upper one. Revived on
  Devon Corporation 2F into **Tyrunt, Lv. 20** (Implemented – Untested).
- **Helix Fossil**: in the underwater cavern of Route 105 (needs Dive),
  revived into **Omanyte, Lv. 20**.
- **Plume Fossil**: on Route 111, in the upper level of the mountain area
  (needs Rock Climb and Rock Smash). Revived on Devon Corporation 2F into **Archen, Lv. 20**.
- **Root Fossil and Claw Fossil**: no longer a choice. The Root Fossil is the
  only fossil on Mirage Tower 4F (taking it still collapses the tower); the
  Claw Fossil is always in the Desert Underpass. Revived into **Lileep** and
  **Anorith**, Lv. 20.

## Species Availability

Set in `include/config/species_enabled.h`:

| Setting | Value | Effect |
|---|---|---|
| `P_GEN_7_POKEMON`, `P_GEN_8_POKEMON`, `P_GEN_9_POKEMON` | `FALSE` | Generation VII–IX families removed |
| `P_REGIONAL_FORMS` | `FALSE` | Regional forms and their evolutions removed |
| `P_GEN_8_CROSS_EVOS`, `P_GEN_9_CROSS_EVOS` | `TRUE` | Later-generation evolutions of Generation I–VI species kept |
| `P_GIGANTAMAX_FORMS`, `P_TERA_FORMS` | `FALSE` | Gigantamax and Tera forms removed |

- A generation is defined by the first member of a family, so a disabled
  generation removes the whole family.
- No wild table, trainer party, map script, in-game trade or Battle
  Frontier set uses a removed species or form. The expansion test build
  forces all species on (`include/config/test.h`).
- **National Pokédex**: 1019 entries, with official numbers (e.g.
  Kingambit #983); the list shows only seen species, without blank entries.
  Given
  with the Pokédex, not after the Champion; the Hoenn diploma still asks only
  for the original Hoenn list.

## Evolution Changes

### Trade evolutions at level 36

| Species | Evolves into | Original method | New method |
|---|---|---|---|
| Kadabra | Alakazam | Trade, or Linking Cord | Level 36 or trade |
| Machoke | Machamp | Trade, or Linking Cord | Level 36 or trade |
| Graveler | Golem | Trade, or Linking Cord | Level 36 or trade |
| Haunter | Gengar | Trade, or Linking Cord | Level 36 or trade |
| Boldore | Gigalith | Trade, or Linking Cord | Level 36 or trade |
| Gurdurr | Conkeldurr | Trade, or Linking Cord | Level 36 or trade |
| Karrablast | Escavalier | Trade for a Shelmet | Level 36 or trade |
| Shelmet | Accelgor | Trade for a Karrablast | Level 36 or trade |
| Phantump | Trevenant | Trade, or Linking Cord | Level 36 or trade |
| Pumpkaboo (all sizes) | Gourgeist (same size) | Trade, or Linking Cord | Level 36 or trade |

### Later-generation evolutions

The original methods are kept alongside the new ones unless stated.

| Species | Evolves into | Original method | New method |
|---|---|---|---|
| Ursaring | Ursaluna | Peat Block in Hisui at night | Level 36 (`P_TRADE_EVO_LEVEL`) |
| Stantler | Wyrdeer | Psyshield Bash 20 times (Stantler cannot learn it) | Level 36 (`P_TRADE_EVO_LEVEL`) |
| Bisharp | Kingambit | Level up after defeating 3 Bisharp holding a Leader's Crest | Use a Leader's Crest from the Bag |
| Primeape | Annihilape | Level up after using Rage Fist 20 times | Level up knowing Rage Fist (learned at 35); replaces the original |
| Scyther | Kleavor | Black Augurite | Unchanged |
| Girafarig | Farigiraf | Level up knowing Twin Beam | Unchanged |
| Dunsparce | Dudunsparce | Level up knowing Hyper Drill | Unchanged |

- The Leader's Crest is usable on a party Pokémon like an evolution stone
  (`src/data/items.h`). In Bisharp's evolution list it comes after the
  original entry, as `test/battle/evolution_tracker.c` expects.
- `P_TRADE_EVO_LEVEL` is shared with the trade evolutions.

### Trade evolutions with a held item

`I_USE_EVO_HELD_ITEMS_FROM_BAG = TRUE` (`include/config/item.h`): these
Pokémon also evolve by using the item from the Bag, like an evolution
stone: Politoed and Slowking (King's Rock), Steelix and Scizor (Metal
Coat), Rhyperior (Protector), Kingdra (Dragon Scale), Electivire
(Electirizer), Magmortar (Magmarizer), Porygon2 (Up-Grade), Porygon-Z
(Dubious Disc), Milotic (Prism Scale; also high Beauty), Dusknoir (Reaper
Cloth), Huntail and Gorebyss (Deep Sea Tooth and Scale), Aromatisse
(Sachet), Slurpuff (Whipped Dream). The level-up-while-holding items work
the same, with their time of day: Chansey (Oval Stone, day), Weavile
(Razor Claw, night), Gliscor (Razor Fang, night).

#### Evolution item sources in Hoenn

| Item | Evolution | Hoenn sources |
|---|---|---|
| King's Rock | Politoed, Slowking | Mossdeep City boy (one-time gift); Battle Frontier Exchange Service Corner (64 BP); wild Hariyama, Victory Road (5%) |
| Metal Coat | Steelix, Scizor | Item on the ground at the end of Granite Cave; wild Magnemite and Magneton, New Mauville; Skarmory, Route 113; Bronzor and Bronzong, Granite Cave (5%) |
| Deep Sea Tooth | Huntail | Captain Stern, Slateport Harbor (one-time choice with the Scale); wild Carvanha and Sharpedo (5%) |
| Deep Sea Scale | Gorebyss | Captain Stern (same choice); wild Chinchou and Relicanth, underwater Routes 124/126 (5%) |
| Dragon Scale | Kingdra | Held by Horsea "SEASOR", the Pacifidlog Town in-game trade; wild Horsea (5%) |
| Electirizer | Electivire | Wild Electabuzz, New Mauville (5%) |
| Magmarizer | Magmortar | Wild Magby, Fiery Path; Magmar, Magma Hideout (5%) |
| Fire, Water, Thunder, Leaf, Shiny, Dusk, Dawn, Ice Stones | Many | Slateport City market, unlimited |
| Razor Fang | Gliscor | Item on the ground on Route 135, reached with Rock Climb |
| Protector | Rhyperior | Item on the ground in Mt. Chimney |
| Prism Scale | Milotic | Lilycove Museum 2F curator, after all five contest paintings are on display |
| Up-Grade, Dubious Disc, Reaper Cloth, Sachet, Whipped Dream, Razor Claw, Oval Stone, Leader's Crest, Black Augurite | — | **Not obtainable** |

A wild Pokémon holds its `itemRare` item 5% of the time (20% with a lead
Pokémon whose ability boosts held items, such as Compound Eyes).

Open: place the unobtainable items in the world or in a shop, as part of
the world redesign (`roadmap.md`).
