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
- **Starters**: Treecko, Torchic and Mudkip.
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
- **Good Rod slot rates** are 60/37/3 on every map (vanilla 60/20/20), to
  allow a rare slot (`fishing_mons` in `wild_encounters.json`).
- **Feebas** is fished with the Good Rod (3%, Lv. 20–25) in Meteor Falls
  (every room with fishing) and on Route 119 (anywhere on the river). Meteor Falls fishing has no Goldeen: Barboach
  takes its Old Rod and Good Rod slots, next to Magikarp. The Route 119 Feebas tiles are disabled
  (`WE_FEEBAS_SPOTS = FALSE` in `include/config/wild_encounter.h`).
- **Surfing**: slot rates 60/30/5/4/1. Surf comes after Norman's Gym, so
  the early sea levels rise along the path to Slateport City.
- **Rock Smash** tables on the Route 104 and Route 115 beaches (Binacle),
  in Petalburg Woods (Dwebble), on Route 114 and in the Meteor Falls
  Fossil Tunnel (Roggenrola Lv. 20–24, rarely Boldore Lv. 25–26) are for
  a later visit: Rock Smash works in the field only with the Dynamo Badge.

### Level curve (grass)

Route 101 (2–3), Route 103 (2–4), Route 102 (4–5), Route 104 south (4–6),
Petalburg Woods (5–7), Rustboro Pond (6–8), Rustboro City (7–9),
Route 116 (8–11), Rusturf Tunnel (9–12), Deep Petalburg Woods (13–16),
Route 115 (17–20), Meteor Falls entrance room (18–21), Route 114 (20–24),
Desert Underpass (21–25, entered from Fallarbor Town), Route 113 (23–27),
Route 112 (25–28, reached early from the north of Route 111), Desert and
Desert Passage (26–28), Rocky Canyon (28–30), Route 119 (31–34), Fiery Path (26–28, entered
from the south after Mauville City).
Early surfing: Lv. 15–21.

### Species notes

- **Forms**: Shellos is the West Sea form; Rattata and Meowth are the
  Kanto forms; wild Pumpkaboo is always the Average size.
- **Petalburg Woods and Deep Petalburg Woods**: Kricketot (14%, Lv. 5–7)
  lives in Petalburg Woods and Foongus (15% by day, Lv. 15–16, and 10% at
  night, Lv. 13–16) in Deep Petalburg Woods; Kricketot evolves at Lv. 10
  and Foongus at Lv. 39.
- **Night only**: Phantump, Pumpkaboo and Carnivine (Deep Petalburg
  Woods), Misdreavus (Route 115), Lunatone (Meteor Falls, in place of
  Solrock), Murkrow (Route 114, in place of Yanma).
- **Day only**: Helioptile and Heliolisk (Route 115), Yanma (Route 114).
- **Hawlucha** is rare on Route 114 (2%, Lv. 22–24, day and night).
- **Heliolisk** (Lv. 20, 1%) and **Fletchinder** (Lv. 19–20, 1% by day,
  2% at night) are rare on Route 115; Heliolisk is wild although it
  evolves by stone, as the nearby Solrock can hold Sun Stones.
- **Meteor Falls entrance room** (1F_1R): Clefairy and Elgyem with
  Solrock by day and Lunatone at night; Elgyem is more common by day and
  Clefairy at night. Carbink is rare there (5%, Lv. 19–21, day and night).
  Surfing there gives Tympole (90%, Lv. 18–22; Palpitoad only from
  level 25) and Solrock by day or Lunatone at night (10%, Lv. 19–23).
- **Desert Underpass**: Woobat (35%, Lv. 21–25), Ditto (35%, Lv. 21–25),
  Zubat (20%, Lv. 21–22) and Golbat (10%, Lv. 23–25), day and night.
  Swoobat and Crobat are not wild (friendship evolutions).
- **Desert** (grass, day and night alike): Sandile and Trapinch (20% each,
  Lv. 26), Hippopotas (20%, Lv. 26 and 28), Maractus and Cacnea (15%
  each, Lv. 27–28), and rarely Stunfisk and Vullaby (5% each, Lv. 27–28).
  No Sandshrew or Baltoy (Baltoy lives in the Mirage Tower). Rock Smash
  (five rocks, `world.md`): only Shuckle (60% Lv. 26, 30% Lv. 27, 5%
  Lv. 27, 4% and 1% Lv. 28).
- **Desert Passage** (cave floor, day and night alike, Lv. 26–28): 1F has
  Woobat (30%), Skorupi (25%), Sandslash (21%), Cubone (15%) and Dugtrio
  (9%); B1F has Dugtrio (30%), Skorupi (25%), Woobat (14%), Cubone (10%),
  Sandslash (10%), Marowak (6%) and Gabite (5%). Dugtrio is wild at
  Lv. 26 or more (Diglett evolves at 26), Cubone only up to Lv. 27
  (Marowak at 28) and Swoobat is not wild. Gabite is the only form of the
  Garchomp line found here (Gible evolves at 24); Gible comes only by
  breeding and Garchomp only by evolution (Lv. 48).
- **Route 112** (grass, Lv. 25–28): one table for the north and south
  grass, at the level of the north part, which is reached early from the
  north of Route 111. Litleo (34%), Growlithe by day or Vulpix at night
  (34%), Heatmor (16%) and Durant (16%). No Numel.
- **Fiery Path** (cave floor, day and night alike, Lv. 26–28): Slugma
  (34%), Torkoal (34%), Numel (20%), Houndoom (10%) and rarely Magby (2%,
  Lv. 27–28; an exception to the rule that baby Pokémon are wild only on
  the first routes). The small room by the north door is reached early
  (the way south is blocked, `world.md`) but has the same table. Houndour
  is not wild here (it evolves at 24), nor Camerupt (Numel evolves at 33)
  or Magmar (Magby evolves at 30).
- **Route 119** (grass, Lv. 31–34): Weepinbell (30%), Exeggcute (30%),
  Swalot (14%), Beautifly by day or Dustox at night (10%, Lv. 31–32),
  Croagunk (5%), Scyther (5%), Vigoroth (4%) and rarely Kecleon (2%,
  Lv. 33–34). Only evolved forms of the Wurmple line (Silcoon and Cascoon
  evolve at 10), Weepinbell (Bellsprout evolves at 21) and Swalot (Gulpin
  evolves at 26). No Tropius: it is not obtainable for now (place not
  decided).
- **Route 119 water** (river, the same day and night): surfing gives
  Floatzel (60%) and Bibarel (30%), Lv. 31–33, then Masquerain (5%,
  Lv. 32–34) and Golduck (5%, Lv. 33–34). Old Rod: Magikarp only. Good
  Rod: Basculin Red-Striped (60%), Corphish (37%, Lv. 10–29, below
  Crawdaunt's level) and Feebas (3%). Super Rod: Basculin Red-Striped
  (40%), Crawdaunt (40%), Basculin Blue-Striped (19%) and Gyarados (1%).
  No Tentacool, Carvanha or Sharpedo (sea species). Bidoof is not wild:
  it is obtained by breeding from Bibarel.
- **Mirage Tower** (1F–4F, day and night alike, Lv. 26–28): 1F and 2F have
  Baltoy (40%), Bronzor (25%), Yamask (20%) and Golett (15%); 3F and 4F
  have Golett (30%), Bronzor (25%), Yamask (25%), Baltoy (15%) and
  Sigilyph (5%, Lv. 27–28). Only first stages are wild (Baltoy evolves at
  36, Bronzor at 33, Yamask at 34, Golett at 43). Sandshrew and Trapinch
  no longer appear there.
- **Route 113**: Spinda (30%), Meditite (25%), Kadabra (14%), Drowzee
  (10%, Lv. 23–25), Hypno (5%, Lv. 26), Larvesta by day or Gligar at
  night (11%) and Skarmory (5%), Lv. 23–27.
- **Route 114 surfing**: Poliwag (60%) and Tympole (30%), Lv. 20–24;
  rarely Poliwhirl (6%) and Palpitoad (4%), Lv. 25–27.
- **Obtained only by breeding** from a wild evolved form: Poochyena
  (Mightyena, Route 121), Bidoof (Bibarel, Route 119), Seedot (Nuzleaf, Routes 114 and 121), Lotad
  (Lombre, Route 114), Shroomish (Breloom,
  Route 123), Ralts (Kirlia, Route 123), Nincada (Ninjask, Route 120),
  Weedle and Kakuna (Beedrill, Deep Petalburg Woods), Abra (Kadabra,
  Route 113).
- **Not found in the Hoenn wild** (obtained by evolution or breeding):
  Linoone, Loudred, Lairon, Manectric, Gloom, Swellow, Slakoth.
- **Beldum** stays the gift in Steven's house.
- **Zangoose and Seviper** (removed from Route 114) share the same slots
  in the Route 111 grass: Zangoose by day, Seviper at night.

### Temporary tables

These tables are placeholders until their area is redesigned: Routes
110, 118, 120 and 123, Route 114 fishing,
Granite Cave 1F and Steven's room, Meteor Falls, Victory Road, Sky
Pillar, the Safari Zone, Seafloor Cavern, Cave of Origin and Shoal Cave.
In particular:
- Route 118 grass is Wobbuffet only; Route 120
  has two species.
- The other Meteor Falls rooms are Solrock by day and Lunatone at night
  only, on grass and surfing.
- No grass encounters in Seafloor Cavern and at the Cave of Origin
  entrance; Cave of Origin 1F is Sableye only; Shoal Cave is Spheal and
  Snorunt.
- Most surf tables outside the early sea routes are Tentacool only
  (Routes 110 and 115 with Pelipper 5%, Route 129 with Wailord 1%).
- Good Rod and Super Rod tables, and Old Rod tables outside the early
  routes, are vanilla apart from the slot rates. Exception: the Good Rod
  slots of Routes 104 and 115 are Clauncher (60%), Krabby and Remoraid
  (37% for the species not on the route's Old Rod, 3% for the other, so
  that with the GOOD BAIT the species are close in frequency), below
  Kingler's and Octillery's evolution levels.

Open: Mauville City urban encounters (Patrat, Purrloin, Grimer, Glameow
as candidates; see "Urban Wild Encounters" in `roadmap.md`).

## Fossils

- **Dome Fossil**: at the end of the underwater corridor below the Deep
  Petalburg Woods pond (Underwater Deep Petalburg Woods, x 43, y 22; needs
  Surf and Dive; see `world.md`).
- The researcher on Devon Corporation 2F revives it into **Kabuto,
  Lv. 20**, like the Root and Claw Fossils. Only one fossil is revived at
  a time; the Dome Fossil is offered first (`VAR_WHICH_FOSSIL_REVIVED` 3 =
  Kabuto).
- **Skull Fossil**: given by Steven in the Meteor Falls Fossil Tunnel (see
  `world.md`). The same researcher revives it into **Cranidos, Lv. 20**,
  offered after the Dome Fossil (`VAR_WHICH_FOSSIL_REVIVED` 4 = Cranidos).
  It replaced the Jaw Fossil (Tyrunt), too strong this early; Tyrunt has
  no source for now.
- **Root Fossil and Claw Fossil**: no longer a choice. The Root Fossil is
  the only fossil on Mirage Tower 4F (taking it still makes the tower
  collapse, but no second fossil sinks into the sand); the Claw Fossil is
  always in the Desert Underpass, from the start. Revived on Devon
  Corporation 2F into **Lileep** and **Anorith**, Lv. 20, after the Dome
  and Skull Fossils.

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
- **Later-generation evolutions kept**: Kleavor, Wyrdeer, Ursaluna,
  Annihilape, Farigiraf, Dudunsparce, Kingambit. Ursaluna Bloodmoon stays
  in the code but is not obtainable.
- **Excluded as a side effect**: Basculegion; Dipplin, Hydrapple and
  Archaludon; Sirfetch'd, Obstagoon, Perrserker, Mr. Rime, Cursola,
  Runerigus, Sneasler, Overqwil and Clodsire.
- No wild table, trainer party, map script, in-game trade or Battle
  Frontier set uses a removed species or form. The expansion test build
  forces all species on (`include/config/test.h`).
- **National Pokédex**: 1019 entries, with official numbers (e.g.
  Kingambit #983); unseen entries after #721 are hidden
  (`P_HIDE_UNSEEN_LATER_GEN_ENTRIES`). A Hoenn
  Regional Pokédex with consecutive numbers is planned (`roadmap.md`).

## Evolution Changes

### Trade evolutions at level 36

A level-up evolution at `P_TRADE_EVO_LEVEL` (36) is the first entry of
each evolution list; the trade method is kept. The Linking Cord was
removed (see `gameplay.md`).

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
| Metal Coat | Steelix, Scizor | Wild only: Magnemite and Magneton, New Mauville; Skarmory, Route 113 (5%) |
| Deep Sea Tooth | Huntail | Captain Stern, Slateport Harbor (one-time choice with the Scale); wild Carvanha and Sharpedo (5%) |
| Deep Sea Scale | Gorebyss | Captain Stern (same choice); wild Chinchou and Relicanth, underwater Routes 124/126 (5%) |
| Dragon Scale | Kingdra | Held by Horsea "SEASOR", the Pacifidlog Town in-game trade |
| Prism Scale | Milotic | Lilycove Museum 2F curator, after all five contest paintings are on display |
| Electirizer, Magmarizer, Protector, Up-Grade, Dubious Disc, Reaper Cloth, Sachet, Whipped Dream, Leader's Crest, Black Augurite | — | **Not obtainable** |

A wild Pokémon holds its `itemRare` item 5% of the time (20% with a lead
Pokémon whose ability boosts held items, such as Compound Eyes).

Open: place the unobtainable items in the world or in a shop, as part of
the world redesign (`roadmap.md`).
