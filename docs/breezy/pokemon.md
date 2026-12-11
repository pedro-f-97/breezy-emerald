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

## Wild Encounter Distribution Guidelines (approved)

Guidelines for the wild encounter redesign. They guide every change to
`src/data/wild_encounters.json` but are not strict: exceptions are
decided case by case (see "Wild Encounter Changes" below).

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

## Wild Encounter Changes (Implemented – Untested)

Changes to `src/data/wild_encounters.json`, in review order. Rates are
the summed slot rates of a table. "Day" is 06:00–19:00 and "night" is
19:00–06:00 (see `gameplay.md`); a table without a night version is used
all day. All the changes below are grass (`land_mons`) tables.

Where a species is removed and its replacement is not chosen yet, its
slots are temporarily given to the species already in the table that
have at least 10%, in turn from the most common, keeping each slot's
levels. These temporary rates will change when the location is
redesigned.

### Poochyena and Mightyena

- **Poochyena** only on Routes 101 and 102, more common at night.
  Removed from Routes 103 (60%), 104 (40%), 110 (20%), 116 (28%),
  117 (30%), 120 (20%), 121 (20%) and 123 (20%) and from Petalburg
  Woods (30%).
- **Mightyena** no longer found in the wild for now; obtainable by
  evolving Poochyena (level 18). Removed from Routes 120 (30%),
  121 (20%) and 123 (20%).
- Changed again: the Poochyena line moved to Route 121 as Mightyena
  (see "Third pass").

### Zigzagoon and Linoone

- **Zigzagoon** only on Routes 101 and 102, more common during the day.
  Removed from Routes 103 (50% after the Poochyena change), 118 (30%)
  and 119 (30%).
- **Linoone** no longer found in the wild for now; obtainable by
  evolving Zigzagoon (level 20). Removed from Routes 118 (10%) and
  119 (30%).

### Wurmple

- **Wurmple** only in Petalburg Woods (45%, unchanged). Removed from
  Route 101 (35% day, 25% night after the changes above), Route 102
  (30% day, 25% night) and Route 104 (40%).
- **Silcoon and Cascoon** kept in Petalburg Woods (10% each). Beautifly
  and Dustox are not found in the wild (unchanged).
- Routes 101 and 102 were rebalanced by hand, keeping Poochyena more
  common at night and Zigzagoon more common during the day.

### Lotad

- **Lotad** moved from Route 102 (30% day, 25% night) to Route 103
  (30%, Lv. 3–4, all day). Kept on Route 114 (30%, unchanged).
- **Lombre** kept on Route 114 (20%, unchanged), in the same table as
  Lotad (an approved exception to guideline 4). Ludicolo is not found in
  the wild (unchanged).
- Changed again: Lotad removed from Route 103; the Lotad line is now
  only on Route 114 (see "Third pass").

### Seedot

- **Seedot** takes Lotad's former place on Route 102: 30% during the
  day and 25% at night (was 1%). Removed from Route 117 (1%) and
  Route 120 (1%); both slots went to Oddish.
- **Nuzleaf** on Route 114 raised from 1% to 20%, like Lombre (Lv. 16).
  Swablu went from 40% to 21% to make room (Nuzleaf 30% after the Swablu
  change, see below). Shiftry is not found in the
  wild (unchanged).
- Changed again: the Seedot line moved to Route 121 (see "Second
  pass").

### Taillow

- **Taillow** only on Route 104 (40%) and Route 116 (24%), unchanged
  there. Removed from Petalburg Woods (5%) and Route 115 (40%).
- **Swellow** kept alone on Route 115 (10%, Lv. 25); Taillow's slots
  there went to Swablu and Jigglypuff.
- Changed again: Taillow removed from Route 116; only on Route 104
  south now (see "Route 116 and Abra (fourth pass)").
- Changed again: Swellow removed from Route 115 (approved), so it is no
  longer found in the wild; it is obtained by evolving Taillow (see
  "Route 115 day and night tables").

### Wingull and Pelipper

Wingull is treated as a seagull: it stays only on grass next to the
sea, and no longer appears while surfing.

- **Wingull** (grass) only on Route 104 (10%), Route 110 (8%) and
  Route 115 (10%), unchanged there. Removed from Route 103 (70%, treated
  as a river route; its slots went to Lotad), Route 118 (29%),
  Route 121 (9%), Route 123 (9%) and Mt. Pyre exterior (10%).
- **Wingull** (surfing) removed from every surf table (31 tables, 35%
  in most of them; 95% with Pelipper on Route 104).
- **Pelipper** (surfing) only in the coastal waters next to Wingull's
  grass: Routes 104, 110 and 115 (5%, Lv. 25–30, unchanged). Removed
  from the other 28 surf tables (5%; 4% on Route 129).
- Temporary: Tentacool takes all the freed surf slots, so 27 surf
  tables are Tentacool 100%; Routes 104, 110 and 115 are Tentacool 95%,
  Pelipper 5%; Route 129 is Tentacool 99%, Wailord 1%. Surf tables will
  be redesigned with species from other generations.
- **Changed again** (first surf pass, approved): Wingull is back on
  surfing in the early coastal waters (Routes 103, 104, 106, 109,
  Dewford Town, Slateport City; on the open-sea Routes 105, 107 and 108
  Skrelp takes its place), and Pelipper was removed from Route 104 surfing
  because those levels (Lv. 15–21) are below its evolution level (25).
  See "Surfing (first pass)".
- **Changed again** (Route 115): Wingull is 30% of the Route 115 grass by
  day and does not appear there at night (see "Route 115 day and night
  tables").

### Slakoth and Vigoroth

- **Slakoth** removed from Petalburg Woods (5%); its slots went to
  Wurmple and Shroomish. No longer found in the wild for now.
- **Vigoroth** added to Route 119 (10%, Lv. 24–27), in place of Oddish
  slots. Slaking is not found in the wild (unchanged).

### Abra

- **Abra** only on Route 116 (10%, unchanged). Removed from Granite
  Cave (10% on 1F, B1F, B2F and Steven's room, Lv. 8–10); each slot
  went to the most common species of its floor, keeping the level:
  Makuhita on 1F and in Steven's room, Aron on B1F and B2F.
- Granite Cave after the change: 1F Makuhita 60%, Zubat 30%,
  Geodude 10% (Lv. 6–10); B1F Aron 50%, Zubat 30%, Makuhita 10%,
  Sableye 10% (Lv. 9–11); B2F Aron 50%, Zubat 30%, Sableye 15%,
  Bagon 5% (Lv. 10–12); Steven's room Makuhita 60%, Zubat 30%,
  Aron 10% (Lv. 6–10).
- Kadabra and Alakazam are not found in the wild in Hoenn (unchanged).
- Granite Cave and Route 116 changed again (Makuhita and Nincada
  removed, see "Second pass").
- Changed again: Abra moved from Route 116 to Route 113 (see "Route 116
  and Abra (fourth pass)").

### Surskit (Route 104 north)

Surskit had no wild source in Emerald (only trainers use it).
Route 104 north is now its own map, **Rustboro Pond** (see `world.md`);
the notes below keep the old name.

- **Route 104 north** now has its own encounter tables (see
  "Route 104 → Wild encounter areas" in `world.md`): the part north of
  Petalburg Woods, with the Pretty Petal Flower Shop and its pond. The
  south part keeps the existing Route 104 tables.
- **Surskit** (grass) on Route 104 north: 45%, Lv. 4–6, all day.
- **Surskit** (surfing) on Route 104 north's pond: 64%, Lv. 10–30.
- Route 104 north grass: Surskit 45%, Oddish 30%, Taillow 25%
  (Lv. 4–6). No Wingull (approved). Marill was 30% until the Marill
  review; Oddish was added in the Oddish review. Surskit went to 35%
  when Skitty was added (see "Second pass").
- Route 104 north surfing: Surskit 64%, Marill 36% (levels of the Route
  104 surf slots, Lv. 10–30). No Tentacool or Pelipper: the pond is
  fresh water.
- Route 104 north fishing: was the same table as the rest of Route 104
  (Magikarp 100%). Old Rod changed again in the Old Rod pass (now
  Rustboro Pond, Goldeen 70%, Magikarp 30%; see "Old Rod (first fishing
  pass)").
- Masquerain is not found in the wild.

### Whismur and Loudred

- **Whismur** only in Rusturf Tunnel (70%, Lv. 8–11; was 100%,
  Lv. 5–8; see "Noibat" below). Removed from
  Route 116 (40%), Desert Underpass (34%) and Victory Road 1F (5%).
- **Loudred** no longer found in the wild for now; obtainable by
  evolving Whismur (level 20). Removed from Desert Underpass (16%) and
  Victory Road 1F (10%). Exploud is not found in the wild (unchanged).

### Noibat (Implemented – Untested)

- **Noibat** added to Rusturf Tunnel (cave, all day, 30%, Lv. 8–11), in
  three 10% slots (Lv. 8, 9 and 10–11) that were Whismur. Noibat was not
  found in the wild before. Noivern is obtained by evolving Noibat
  (level 48).
- Whismur levels raised in the same table: now Lv. 8–11 (was Lv. 5–8).

### Marill

- **Marill** (grass) only on Route 117 (10%) and Route 120 (35%),
  unchanged there (changed again: removed from Route 120 and 22% on
  Route 117, see "Second pass"). Removed from Route 104 south (50%), Route 104 north
  (30%) and Route 112 (25%).
- Marill's surf tables are unchanged for now (Routes 102, 111, 114,
  117, 120, Petalburg City, Safari Zone Southeast and Route 104 north);
  they will be reviewed with the surf redesign. Azurill and Azumarill
  are not found in the wild (unchanged).

### Geodude and Graveler

- **Geodude** in Granite Cave (grass 10% on 1F, Rock Smash 70% on B2F)
  and Rock Smash on Routes 111 and 114 (100%), unchanged. Also kept in
  Safari Zone North (Rock Smash 100%) until the Safari Zone is
  redesigned, so that its Rock Smash table is not left empty. Removed
  from Victory Road B1F (Rock Smash 30%) and Magma Hideout (grass 55%
  on every floor).
- **Graveler** replaces Geodude in those two places (same slots and
  levels; Graveler evolves at level 25): Victory Road B1F Rock Smash
  Graveler 100% (Lv. 30–40), Magma Hideout grass Graveler 70%
  (Lv. 27–33). Golem is not found in the wild (unchanged).

### Zubat and Golbat

- **Zubat** only in Granite Cave (30% on every floor) and Altering Cave
  (100%), unchanged. Removed from Meteor Falls 1F first room (grass 80%,
  surfing 90%), Victory Road 1F (10%), Seafloor Cavern (grass 90% in
  every room, surfing 35%), Cave of Origin (90% at the entrance, 60% on
  1F) and Shoal Cave (grass 40–45%, surfing 30%).
- **Golbat** only in Victory Road (grass 35–45% on 1F, B1F and B2F,
  surfing 100% on B2F) and Sky Pillar (30%), unchanged. Removed from
  Meteor Falls (grass 50–65%, surfing 90% in the inner rooms and
  Steven's cave), Seafloor Cavern (grass 10%, surfing 5%), Cave of
  Origin (10%) and Shoal Cave (5%).
- Crobat is not found in the wild (unchanged).
- Temporary results:
  - **No grass encounters** in Seafloor Cavern (Rooms 1–8) and at the
    Cave of Origin entrance: their tables had only Zubat and Golbat.
  - Meteor Falls (every room, grass and surfing, Steven's cave): Solrock
    100%, except B1F second room grass: Bagon 50%, Solrock 50%.
  - Cave of Origin 1F: Sableye 100%.
  - Shoal Cave (low tide rooms): Spheal 100%; ice room Spheal 76%,
    Snorunt 24%; surfing Tentacool 90%, Spheal 10%.
  - Seafloor Cavern surfing: Tentacool 100%.
  - Victory Road 1F: Golbat 45%, Hariyama 29%, Lairon 11%, Makuhita 10%,
    Aron 5% (changed again, see "Aron and Lairon").

### Aron and Lairon

- **Aron** only in Granite Cave (50% on B1F and B2F, 10% in Steven's
  room; 40% before the Abra change). Removed from Victory Road 1F (5%).
- **Lairon** no longer found in the wild for now; obtainable by evolving
  Aron (level 32). Removed from Victory Road 1F (11%), B1F (25%) and
  B2F (25%). Aggron is not found in the wild (unchanged).
- Victory Road after the change: 1F Golbat 56%, Hariyama 33%,
  Makuhita 11% (Lv. 36–40); B1F Golbat 49%, Hariyama 46%, Mawile 5%
  (Lv. 38–42); B2F Golbat 49%, Sableye 46%, Mawile 5% (Lv. 40–44).
  Temporary.

### Sableye

- **Sableye** only in Granite Cave (10% on B1F, 15% on B2F, later 10%
  to make room for Nosepass, see "Second pass") and Cave of
  Origin 1F (100%, temporary). Removed from Victory Road B2F (35%) and
  Sky Pillar 1F, 3F and 5F (30%).

### Machop

- **Machop** only on Jagged Pass (25%), unchanged. Removed from Fiery
  Path (15%).
- Makuhita later moved to Jagged Pass too (see "Second pass").

### Meditite and Medicham

Neither was found in the wild before.

- **Meditite** added to Route 113 (20%, Lv. 15, all day), in a Spinda
  slot; 30% after Slugma's removal (see below).
- **Medicham** added to Victory Road at 5% on every floor (1F Lv. 38,
  B1F Lv. 42, B2F Lv. 44), in a Golbat slot. Medicham evolves at
  level 37.

### Electrike and Manectric

- **Electrike** only on Route 110 (50%), unchanged. Removed from Route
  118 (69%).
- **Manectric** no longer found in the wild for now; obtainable by
  evolving Electrike (level 26). Removed from Route 118 (30%).
- Route 118 grass is temporarily Kecleon 100% (Lv. 24–27): Kecleon was
  the only species left.
- Changed again: Electrike added to Route 116 (20%, Lv. 9–10), a place
  where it is not found in vanilla; still on Route 110 (see "Route 116
  and Abra (fourth pass)").

### Plusle and Minun

- **Plusle** and **Minun** moved from Route 110 (Plusle 2%, Minun 15%)
  to Route 101: 10% each during the day and at night (Lv. 2–3).
  Raised to 25% each later (see "Second pass").

### Oddish and Gloom

- **Oddish** only on Route 104: south 30% (Lv. 4–5) and north 30%
  (Lv. 4–6), all day. Removed from Routes 110, 117, 119, 120, 121 and
  123 and from the Safari Zone (South, Southwest, North and Northwest).
- **Gloom** no longer found in the wild for now; obtainable by evolving
  Oddish (level 21). Removed from Routes 121 and 123 and from the Safari
  Zone. Vileplume and Bellossom are not found in the wild (unchanged).
- Changed again: Oddish removed from Route 104 south; now only in
  Rustboro Pond (former Route 104 north, 20%). See "Third pass".

### Budew and Roselia

Neither was found in the wild before.

- **Roselia** (30%) and **Budew** (31%) added to Route 117 (Lv. 13–14,
  all day), in Oddish's former slots. Budew evolves into Roselia with
  high friendship during the day. Roserade needs a Shiny Stone, which
  has no source in Hoenn yet.
- Changed again: Budew 25%, Roselia 5% (see "Second pass").

### Gulpin and Swalot

- **Gulpin** moved from Route 110 (15%) to Route 119 (70%, Lv. 24–27).
- **Swalot** added to Route 119 (10%, Lv. 26); it was not found in the
  wild before. Swalot evolves at level 26.
- Oddish (80%) removed from Route 119 to make room.

### Slugma (Route 113)

- **Slugma** removed from Route 113 (25%); still on Fiery Path (10%).

### Swablu

- **Swablu** moved from Route 114 (21%) and Route 115 (50%) to Route 123
  (40%, Lv. 26–28, all day). Altaria stays on Sky Pillar 5F (6%).
- Route 114's Swablu slots went to Nuzleaf and Lotad; Route 115's went
  to Jigglypuff and Wingull.

### Zangoose

Not found in the wild before.

- **Zangoose** added to Route 114 (10%, Lv. 15–17 like Seviper, all
  day), in a Lotad slot, next to its rival Seviper (9%).

### Lunatone

Not found in the wild before.

- **Lunatone** replaces Solrock at night in Meteor Falls: new night
  tables (`_Night`) for 1F first and second rooms, B1F first and second
  rooms and Steven's cave, copies of the day tables with Solrock changed
  to Lunatone (grass and surfing, same slots and levels). Solrock stays
  in the day tables. Fishing uses the day table at all times.

### Absol

- **Absol** moved from Route 120 (8%) to Mt. Pyre exterior (8%,
  Lv. 27), in a Shuppet slot and a Vulpix slot.

### Kecleon

- **Kecleon** only on Route 119 (10%, Lv. 27) and Route 120 (10%,
  Lv. 26), raised from 1%. Removed from Routes 121 and 123 (1%) and from
  Route 118 (100%, temporary): **Route 118 has no grass encounters**
  for now.

### Feebas

- The vanilla Feebas mechanism (six random fishing spots on Route 119,
  50% chance per cast there, Lv. 20–25, spots chosen from Dewford's
  trendy phrase) is disabled: new config `WE_FEEBAS_SPOTS = FALSE` in
  `include/config/wild_encounter.h`, checked at the start of
  `CheckFeebasAtCoords` (`src/wild_encounter.c`).
- **Feebas** is fished in Meteor Falls with the Good Rod: 3%, Lv. 20–25,
  in every room with fishing (1F first and second rooms, B1F first and
  second rooms), in the Good Rod's third slot (was Barboach 20%;
  Barboach stays in the Super Rod there).
- To allow a 3% slot, the Good Rod slot rates were changed for every map
  from 60/20/20 to **60/37/3** (`fishing_mons` field in
  `src/data/wild_encounters.json`): in every other fishing table, the
  species in the second Good Rod slot goes from 20% to 37% and the one
  in the third slot (usually Barboach, Carvanha, Wailmer or Corphish)
  from 20% to 3%, until the fishing redesign. With a Lure active, the
  game sometimes swaps the first and third Good Rod slots; Lures have no
  source in Hoenn.
- With the single Fishing Rod, the Good Rod slots are picked in 60% of
  casts at rod level 2 and 30% at level 3, so Feebas is 1.8% / 0.9% of
  casts in Meteor Falls (see `gameplay.md`).

### Chingling

Not obtainable before: Chimecho is wild, but breeding Chingling needs a
Pure Incense, which has no source in Hoenn.

- **Chingling** added to Mt. Pyre summit (5%, Lv. 24), in a Shuppet
  slot, next to Chimecho (2%).

### Bagon

- **Bagon** moved from Meteor Falls B1F second room (50%, Lv. 25–38) to
  Granite Cave B2F (5%, Lv. 10), the cave's lowest floor, in a Sableye
  slot (guideline 6: pseudo-legendaries use rare slots). Meteor Falls
  B1F second room is now Solrock 100% during the day and Lunatone 100%
  at night (temporary).

### Wobbuffet

- **Wobbuffet** added to Route 118 grass (100%, Lv. 24–27, temporary
  until the route is redesigned), which had no grass encounters after
  the Kecleon change. It stays in the Safari Zone (South and Southwest,
  10%).

### Beldum

- Beldum stays the gift in Steven's house (Mossdeep City). Placing it
  in the world is postponed until new areas are added.

### Second pass (Nincada, Shroomish, Shuppet, Makuhita, Seedot, Plusle, Minun, Skitty, Nosepass, Route 117 and Marill)

Decided after the first pass through the Hoenn Pokédex. Freed slots
follow the temporary rule above (keeping each slot's level), except in
Petalburg Woods, where Silcoon and Cascoon are kept equal. All rates
are provisional and will be reviewed.

- **Nincada line** moved from Route 116 to Route 120, where it appears
  as **Ninjask** (30%, Lv. 25, in two Marill slots; Nincada evolves at
  level 20). Nincada is obtained by breeding Ninjask, and Shedinja by
  evolving Nincada. Route 116: Nincada's 44% went to Taillow (now 74%)
  and Abra (now 24%).
- **Shuppet** only in Mt. Pyre (every floor, exterior and summit,
  unchanged). Removed from Route 121 (100%) and Route 123 (60%).
- **Shroomish line** moved from Petalburg Woods (Shroomish 27%) to
  Route 123, where it appears as **Breloom** (60%, Lv. 25–28, in the
  former Shuppet slots; Shroomish evolves at level 23). Shroomish is
  obtained by breeding Breloom. Petalburg Woods is now Wurmple 60%,
  Silcoon 20%, Cascoon 20%.
- **Makuhita** only on Jagged Pass (20%, Lv. 21, in a Numel slot), the
  only Hoenn location with Machop. Removed from Granite Cave 1F (60%),
  B1F (10%) and Steven's room (60%) and from Victory Road 1F (11%).
  Hariyama stays in Victory Road (1F 34%, B1F 46%).
- **Seedot line** moved to Route 121, where it appears as **Nuzleaf**
  (100%, Lv. 25–28, temporarily the only species; Seedot evolves at
  level 14). Removed: Seedot from Route 102 (30% day, 25% night),
  Nuzleaf from Route 114 (30%). Seedot is obtained by breeding Nuzleaf;
  Shiftry by evolving Nuzleaf with a Leaf Stone.
- **Plusle and Minun** on Route 101 raised from 10% to 25% each, during
  the day (taking Zigzagoon and Poochyena slots) and at night (taking
  Poochyena and Zigzagoon slots).
- **Skitty** only on Route 104 north (10%, Lv. 6, in a Surskit slot;
  Surskit now 35%). Removed from Route 116 (2%), whose slots went to
  Taillow (now 75%) and Abra (now 25%). Delcatty is not found in the
  wild (unchanged).
- **Nosepass** added to Granite Cave B2F grass (5%, Lv. 11, in a
  Sableye slot; Sableye now 10%). It stays in the B2F Rock Smash table
  (30%, unchanged).
- **Route 117** rebalanced so its species have about the same chance,
  with Volbeat equal to Illumise and Roselia rare: Budew 25%,
  Illumise 24%, Volbeat 24% (was 1%), Marill 22%, Roselia 5% (was 30%).
- **Marill** removed from Route 120 grass (60%); its slots went in turn
  to Ninjask (now 70%) and Kecleon (now 30%). Marill's grass source is
  now only Route 117; its surf tables are unchanged.
- Results (see the table below): Route 102 has three species left
  (Zigzagoon, Poochyena, Ralts); Granite Cave 1F and Steven's room,
  Route 116 and Route 120 have two; Route 121 has one.

### Combee (Implemented – Untested)

- **Combee** added to Petalburg Woods (grass, all day, 30%, Lv. 5–6),
  in the second Wurmple slot (20%, Lv. 5) and the second Silcoon slot
  (10%, Lv. 5). The second Cascoon slot (10%, Lv. 5) went to Wurmple.
  Petalburg Woods goes from Wurmple 60%, Silcoon 20%, Cascoon 20% to
  Wurmple 50%, Combee 30%, Silcoon 10%, Cascoon 10% (Silcoon and
  Cascoon stay equal). Combee was not found in the wild before. Vespiquen is obtained
  by evolving a female Combee (level 21; only 12.5% of Combee are
  female). Part of the Deep Petalburg Woods event (see `world.md`).

### Dwebble (Implemented – Untested)

- **Dwebble** added to Petalburg Woods (Rock Smash, all day, 100%,
  Lv. 18–22, encounter rate 20 as the other Rock Smash tables). Petalburg
  Woods had no Rock Smash table before; five breakable rocks were added
  to the map for it (positions in `world.md`). Dwebble was not found in
  the wild before. Crustle is obtained by evolving Dwebble (level 34,
  unchanged).
- Rock Smash (HM06, Mauville City) is needed, and it works in the
  field only with the Dynamo Badge, so these rocks are for a later
  visit to the woods.

### Third pass (Routes 101–103, Rustboro Pond, Petalburg Woods, Deep Petalburg Woods, Routes 121 and 123) (Implemented – Untested)

Grass (`land_mons`) tables, encounter rate 20 as before. New species
for these locations come from other generations (all Generation I–VI).

- **Poochyena line** moved from Routes 101 and 102 to **Route 121**,
  where it appears as **Mightyena** (Lv. 25–28; Poochyena evolves at
  level 18): 40% during the day, 60% at night (new night table
  `gRoute121_Night`), next to Nuzleaf (60% day, 40% night). Removed:
  Poochyena from Route 101 (10% day, 40% night) and Route 102 (36% day,
  75% night). Poochyena is obtained by breeding Mightyena. Team Aqua
  trainers still use Poochyena (trainer parties are unchanged).
- **Route 101 and Route 102 night tables removed**
  (`gRoute101_Night`, `gRoute102_Night`): they only existed to make
  Poochyena more common at night. Both routes now use the same table
  all day.
- **Lotad line** only on Route 114 (Lotad 51%, Lombre 30%, unchanged).
  Removed: Lotad from Route 103 (100%).
- **Route 101** (Lv. 2–3): Zigzagoon 20% (was 40% day, 10% night),
  **Sentret** 20% (new), **Lillipup** 20% (new), Plusle 15% and Minun
  15% (were 25% each), **Farfetch'd** 10% (new).
- **Route 102** (Lv. 4–5, was Lv. 3–4): Zigzagoon 35% (was 60% day,
  21% night), **Lillipup** 35% (new), **Mareep** 20% (new), **Tauros**
  5% (new, rare: strong for the start of the game), **Ponyta** 5% (new,
  in Ralts' former slots). Ralts removed (was 4%).
- **Route 103** (Lv. 2–4): **Hoppip** 30%, **Farfetch'd** 30%,
  **Slowpoke** 19%, **Buizel** 19% (all new; Lotad removed), **Psyduck**
  2% (rare, Lv. 4, in the last two slots, which were Slowpoke 1% and
  Buizel 1%; added with the Route 103 Psyduck event, see `world.md`).
- **Petalburg Woods** (Lv. 5–7, was Lv. 5–6; each slot's maximum
  raised by 1): Wurmple 30% (was 50%), **Caterpie**
  20% (new), **Sewaddle** 20% (new), Combee 20% (was 30%), Silcoon 5%
  and Cascoon 5% (were 10% each, kept equal).
- **Deep Petalburg Woods** (new table `gDeepPetalburgWoods`, all day,
  Lv. 13–16): **Venipede** 45%, **Spinarak** 45%, **Beedrill** 10%. The
  map had no encounter table before. The Weedle line follows its
  evolution levels (Kakuna at 7, Beedrill at 10), so at these levels it
  appears as Beedrill, in rare slots (guideline 4); Weedle and Kakuna
  are obtained by breeding Beedrill. Venipede and Spinarak evolve at
  level 22.
- None of the new species was found in Hoenn before (Ponyta included),
  except Spinarak
  and Mareep, which are also in the Safari Zone (Southeast, unchanged);
  Mareep is also in Altering Cave (unchanged).
- **Ralts line** moved from Route 102 to **Route 123**, where it
  appears as **Kirlia** (20%, Lv. 26–28, in three former Breloom slots;
  Ralts evolves at level 20, Kirlia at 30). Route 123 is now Breloom
  40% (was 60%), Swablu 40%, Kirlia 20%. Ralts is obtained by breeding
  Kirlia; Gardevoir and Gallade by evolving Kirlia. Wally's Ralts is
  unchanged.
- **Route 104** (south): **Shellos** 20% (new, West Sea form,
  `SPECIES_SHELLOS`, Lv. 5–6) in a Taillow slot (10%) and a Wingull slot
  (10%): Taillow 30% (was 40%), Wingull 20% (was 30%). **Pidgey** 30%
  (new) in Oddish's former slots (Lv. 5–6); Oddish removed there (30%),
  it stays in Rustboro Pond. Shellos and Pidgey were not found in Hoenn
  before; Gastrodon is obtained by evolving Shellos (level 30), Pidgeotto
  and Pidgeot by evolving Pidgey.
- **Binacle** on Route 104 (Rock Smash, all day, 100%, Lv. 18–22,
  encounter rate 20, as Dwebble in Petalburg Woods). Route 104 had no
  Rock Smash table before; four breakable rocks were added to the beach
  for it (positions in `world.md`). Binacle was not found in Hoenn
  before; Barbaracle is obtained by evolving it (level 39).
- **Rustboro Pond** (former Route 104 north): grass levels raised by 2
  in every slot (Lv. 6–8, was Lv. 4–6). **Ducklett** 25% (new) in
  Taillow's former slots; Taillow removed there (25%). **Meowth** 15%
  (new). Surskit 25% (was 35%), Oddish 20% (was 30%), Skitty 15% (was
  10%); the slots were reassigned to reach these rates, keeping each
  slot's level. Taillow stays on Route 104 south (40%) and Route 116 (75%).
  Ducklett and Meowth were not found in Hoenn before; Persian is
  obtained by evolving Meowth.
- **Level progression** of the early areas, raised by 1 in every slot
  (grass only; surfing, fishing and Rock Smash unchanged):
  Route 104 south Lv. 4–6 (was 3–5), Route 116 Lv. 7–9 (was 6–8).
  Order: Route 101 (2–3), Route 103 (2–4), Route 102 (4–5), Route 104
  south (4–6), Petalburg Woods (5–7), Rustboro Pond (6–8), Route 116
  (7–9), Rusturf Tunnel (8–11), Deep Petalburg Woods (13–16).
- Not yet checked: whether the DexNav shows the new species correctly
  on these maps.

### Old Rod (first fishing pass) (Implemented – Untested)

Since the single Fishing Rod (see `gameplay.md`), "Old Rod", "Good Rod"
and "Super Rod" in this file name the slot groups of each fishing table:
level 1 of the rod uses only the Old Rod slots, level 2 mixes Old 40% /
Good 60%, level 3 Old 20% / Good 30% / Super 50%. The tables themselves
are unchanged.

Only the two Old Rod slots (70% and 30%) of `fishing_mons` were changed;
levels stay Lv. 5–10 as before. Good Rod and Super Rod slots are
unchanged. The Old Rod is given by the fisherman in Petalburg City.

| Location | Old Rod (Lv. 5–10) | Before |
|---|---|---|
| Route 102 | Magikarp 70%, Poliwag 30% | Magikarp 70%, Goldeen 30% |
| Rustboro Pond | Goldeen 70%, Magikarp 30% | Magikarp 100% |
| Routes 103, 104 (south), 110 | Tentacool 70%, Krabby 30% | Route 103 and 110: Magikarp 70%, Tentacool 30%; Route 104: Magikarp 100% |
| Dewford Town, Routes 105, 106, 107 | Tentacool 70%, Finneon 30% | Magikarp 70%, Tentacool 30% |
| Route 115 | Tentacool 70%, Remoraid 30% | Magikarp 70%, Tentacool 30% |
| Deep Petalburg Woods pond (new fishing table) | Magikarp 100% (Good and Super Rod: see below) | No fishing table |

- Poliwag, Krabby, Finneon and Remoraid were not found in Hoenn before
  (Poliwag, Krabby and Remoraid only in the Safari Zone or the Kanto
  and Sevii maps; Finneon nowhere). Their evolutions (Poliwhirl,
  Poliwrath, Politoed, Kingler, Lumineon, Octillery) are obtained by
  evolving them.
- Unchanged for now: Petalburg City and Route 117 (Magikarp 70%,
  Goldeen 30%) and every other fishing table.
- Deep Petalburg Woods had no fishing table; one was added (encounter
  rate 30, the same as Rustboro Pond), with the Rustboro Pond slot
  levels (kept until the Good and Super Rod sources are decided):
  - Old Rod: Magikarp 100% (Lv. 5–10).
  - Good Rod: Magikarp 60% (Lv. 10–30), **Basculin** Red-Striped 37%
    (Lv. 10–30), Basculin Blue-Striped 3% (Lv. 10–30).
  - Super Rod: Basculin Red-Striped 40% (Lv. 25–30), Basculin
    Blue-Striped 40% (Lv. 30–35), Magikarp 15% (Lv. 20–25), Gyarados 4%
    (Lv. 35–40), Gyarados 1% (Lv. 40–45).
  - Basculin was not found in Hoenn before. White-Striped Basculin
    (Hisuian form) stays excluded. The Good Rod (Route 118) and the
    Super Rod (Mossdeep City) are obtained later, so Basculin is caught
    when the player comes back.
  - Surfing there still has no table.

### Surfing (first pass) (Implemented – Untested)

Surf slots are 60/30/5/4/1. Surf is obtained after Norman's Gym (after
Deep Petalburg Woods, Lv. 13–16), so levels now rise along the sea path
to Slateport City (every slot has the full range of its area). Before,
these tables were Tentacool 100% (Route 104: Tentacool 95%, Pelipper
5%) with the vanilla levels (Lv. 5–35).

| Location | Surfing | Levels |
|---|---|---|
| Routes 103, 104 (south) | Tentacool 60%, Wingull 30%, Mantyke 10% | Lv. 15–18 |
| Route 106, Dewford Town | Tentacool 60%, Wingull 30%, Mantyke 10% | Lv. 16–19 |
| Route 105 (open sea) | Tentacool 60%, Skrelp 30%, Mantyke 10% | Lv. 16–19 |
| Routes 107, 108 (open sea) | Tentacool 60%, Frillish 30%, Skrelp 10% | Lv. 18–21 |
| Route 109, Slateport City | Tentacool 60%, Wingull 30%, Mantyke 10% | Lv. 18–21 |

- Wingull is coastal: it is on the surf tables next to the coast
  (Routes 103, 104, 106, 109, Dewford Town, Slateport City); on the
  open-sea routes (105, 107, 108) Skrelp takes its place.
- No Pelipper on these tables: the levels are below Wingull's
  evolution level (25). Pelipper stays on Routes 110 and 115 surfing
  (5%, Lv. 25–30).
- Mantyke, Frillish and Skrelp were not found in Hoenn before. Skrelp
  evolves into Dragalge at Lv. 48 (unchanged). Mantyke evolves
  into Mantine by leveling up with a Remoraid in the party (unchanged;
  Remoraid: Route 115 Old Rod). Frillish evolves into Jellicent at
  Lv. 40 (unchanged).
- Rustboro Pond, Routes 110 and 115 and the other surf tables are
  unchanged for now.

### Fishing species (deferred)

Goldeen, Seaking, Magikarp and Gyarados are only found by fishing.
The Good Rod, Super Rod and surfing tables are unchanged for now and
will be reviewed with the fishing redesign.

### Route 116 and Abra (fourth pass) (Implemented – Untested)

Grass (`land_mons`) only; Route 116 and Route 113 have no night table,
so both tables apply all day. Route 113 slot levels are unchanged.

- **Route 116** (Lv. 8–11; was Lv. 7–9, raised with the Rustboro City
  encounters), was Taillow 75%, Abra 25%:

  | Species | Rate | Levels | Slots |
  |---|---|---|---|
  | Shinx | 30% | 8–9 | 20% + 10% |
  | Buneary | 30% | 8–10 | 20% + 10% |
  | Bunnelby | 18% | 9–11 | 5% + 5% + 4% + 4% |
  | Electrike | 20% | 9–10 | 10% + 10% |
  | Eevee | 2% | 10–11 | 1% + 1% (rare) |

  - **Taillow** removed from Route 116 (75%); still on Route 104 south.
  - **Abra** removed from Route 116 (25%), moved to Route 113 (below).
  - Shinx, Buneary, Bunnelby and Eevee were not found in Hoenn before.
    Their evolutions use the pokeemerald-expansion methods, unchanged:
    Luxio at level 15 and Luxray at 30; Lopunny by friendship;
    Diggersby at level 20; Eevee by stone (Fire, Water, Thunder, Leaf,
    Ice), by friendship (Espeon by day, Umbreon at night, Sylveon with a
    Fairy-type move), and Leafeon or Glaceon also by levelling up in
    Petalburg Woods or in Shoal Cave's ice room.
  - **Electrike** is now also on Route 116, outside its vanilla
    locations (Routes 110 and 118); it stays on Route 110 (92%).
- **Route 113** (Lv. 14–16): **Abra** 20% (Lv. 14, two 10% slots that
  were Spinda). Spinda 45% (was 65%), Meditite 30% and Skarmory 5%
  unchanged. Abra is now only found on Route 113; Kadabra and Alakazam
  are still not found in the wild.
- **Rusturf Tunnel** (raised with Route 116): every slot one level
  higher, Lv. 9–12 (was 8–11); Whismur 70% and Noibat 30% unchanged.
  Order of the early areas now: Rustboro Pond (6–8), Rustboro City
  (7–9), Route 116 (8–11), Rusturf Tunnel (9–12).

### Rustboro City (urban encounters) (Implemented – Untested)

First part of the planned "Urban Wild Encounters" (see `roadmap.md`).
Rustboro City had no wild encounters; it now has tall grass (positions
in `world.md`) and a grass table, `gRustboroCity` (`land_mons`,
encounter rate 20, all day, no night table), Lv. 7–9 (Rustboro Pond is
6–8, Route 116 8–11):

| Species | Rate | Levels | Slots |
|---|---|---|---|
| Rattata | 30% | 7 | 20% + 10% |
| Pidove | 30% | 7–8 | 20% + 10% |
| Trubbish | 20% | 7–8 | 10% + 10% |
| Meowth | 20% | 8–9 | 5% + 5% + 4% + 4% + 1% + 1% |

- Rattata, Pidove and Trubbish were not found in Hoenn before; Meowth
  is also on Rustboro Pond, next to the city. Regional forms are
  disabled, so Rattata and Meowth are the Kanto forms. Raticate,
  Tranquill, Unfezant, Garbodor and Persian are obtained by evolution
  (expansion methods, unchanged).
- Split between the two cities (approved for Rustboro): Rustboro takes
  Rattata, Pidove, Trubbish and Meowth; the other candidates (Patrat,
  Purrloin, Grimer, Glameow) are left for Mauville City (not yet
  implemented).

### Deep Petalburg Woods night table (Implemented – Untested)

New night table `gDeepPetalburgWoods_Night` (tall grass, `land_mons`,
encounter rate 20, used from 19:00 to 06:00; the day table
`gDeepPetalburgWoods` is unchanged). Fishing has no night table, so the
pond uses the day fishing table at night. Every slot is Lv. 13–16, the
level range of the day table.

| Species | Rate | Slots |
|---|---|---|
| Spinarak | 30% | 20% + 10% |
| Phantump | 20% | 20% |
| Venipede | 20% | 10% + 10% |
| Pumpkaboo | 19% | 10% + 5% + 4% |
| Carnivine | 11% | 5% + 4% + 1% + 1% |

- **Phantump**, **Pumpkaboo** and **Carnivine** were not found in Hoenn
  before and appear only here, only at night. Beedrill does not appear
  at night.
- Pumpkaboo is always the Average size (`SPECIES_PUMPKABOO`); the other
  sizes are not obtainable in the wild (wild Pumpkaboo sizes are not
  randomized).
- Evolutions: Phantump → Trevenant and Pumpkaboo → Gourgeist (same
  size) at level 36, or by trade (see "Trade evolutions → level 36");
  Carnivine does not evolve.

### Route 115 day and night tables (Implemented – Untested)

The Clefairy, Elgyem and Misdreavus lines were added to the Route 115
grass (approved), with a new night table `gRoute115_Night` (`land_mons`,
encounter rate 20, used from 19:00 to 06:00). Swellow was removed from
Route 115 and Wingull appears there only by day. Levels lowered from
Lv. 23–26 to Lv. 19–23 and then to Lv. 17–20 (approved; slots at
Lv. 17–19, 18–20 and 19–20), below the reworked north trainers
(Lv. 22–24) and close to Route 114 (Lv. 15–18) and Meteor Falls 1F
(Lv. 14–20). Norman's Gym, which comes before Route 115 in the new
order, is Lv. 22–25. Surfing and fishing are unchanged and have
no night table.

| Species | Day (`gRoute115`) | Night (`gRoute115_Night`) |
|---|---|---|
| Jigglypuff | 30% (20% + 10%) | 21% (10% + 10% + 1%) |
| Wingull | 30% (20% + 10%) | — |
| Clefairy | 19% (10% + 5% + 4%) | 25% (20% + 5%) |
| Elgyem | 19% (10% + 5% + 4%) | 24% (10% + 10% + 4%) |
| Cleffa | 2% (1% + 1%) | 5% (4% + 1%) |
| Misdreavus | — | 25% (20% + 5%) |
| Swellow (removed) | — (was 10%) | — |

- Previous table (all day): Jigglypuff 60%, Wingull 30%, Swellow 10% (Lv. 23–26).
- **Clefairy**, **Cleffa**, **Elgyem** and **Misdreavus** were not found
  in the Hoenn wild before; Route 115 is their only location. Misdreavus
  appears only at night. Cleffa is rare (2% by day, 5% at night).
- Evolutions (expansion methods, unchanged): Cleffa → Clefairy by
  friendship; Clefairy → Clefable with a Moon Stone; Elgyem → Beheeyem at
  level 42; Misdreavus → Mismagius with a Dusk Stone. Where the Moon Stone
  and the Dusk Stone can be found was not checked for this change.
- Swellow is no longer found in the wild anywhere (Taillow is only on
  Route 104 south).

### Current tables of the changed locations

| Location | Period | Table (levels) | Note |
|---|---|---|---|
| Route 101 | All day | Zigzagoon 20%, Sentret 20%, Lillipup 20%, Plusle 15%, Minun 15%, Farfetch'd 10% (Lv. 2–3) | Night table removed |
| Route 102 | All day | Zigzagoon 35%, Lillipup 35%, Mareep 20%, Tauros 5%, Ponyta 5% (Lv. 4–5) | Night table removed |
| Route 103 | All day | Hoppip 30%, Farfetch'd 30%, Slowpoke 19%, Buizel 19% (Lv. 2–4), Psyduck 2% (Lv. 4) | |
| Route 104 (south) | All day | Taillow 30%, Pidgey 30%, Wingull 20%, Shellos 20% (Lv. 4–6) | |
| Rock Smash, Route 104 (new) | All day | Binacle 100% (Lv. 18–22) | |
| Rustboro City (new) | All day | Rattata 30%, Pidove 30%, Trubbish 20%, Meowth 20% (Lv. 7–9) | `gRustboroCity` |
| Rustboro Pond (former Route 104 north) | All day | Surskit 25%, Ducklett 25%, Oddish 20%, Meowth 15%, Skitty 15% (Lv. 6–8) | `gRustboroPond` |
| Surf, Rustboro Pond | All day | Surskit 64%, Marill 36% (Lv. 10–30) | `gRustboroPond` |
| Old Rod, Route 102 | All day | Magikarp 70%, Poliwag 30% (Lv. 5–10) | |
| Old Rod, Rustboro Pond | All day | Goldeen 70%, Magikarp 30% (Lv. 5–10) | |
| Old Rod, Routes 103, 104 (south), 110 | All day | Tentacool 70%, Krabby 30% (Lv. 5–10) | |
| Old Rod, Dewford Town, Routes 105–107 | All day | Tentacool 70%, Finneon 30% (Lv. 5–10) | |
| Old Rod, Route 115 | All day | Tentacool 70%, Remoraid 30% (Lv. 5–10) | |
| Fishing, Deep Petalburg Woods (new) | All day | Old Rod: Magikarp 100%. Good Rod: Magikarp 60%, Basculin Red-Striped 37%, Blue-Striped 3%. Super Rod: Basculin Red-Striped 40%, Blue-Striped 40%, Magikarp 15%, Gyarados 5% | `gDeepPetalburgWoods` |
| Petalburg Woods | All day | Wurmple 30%, Caterpie 20%, Sewaddle 20%, Combee 20%, Silcoon 5%, Cascoon 5% (Lv. 5–7) | |
| Deep Petalburg Woods (new) | Day | Venipede 45%, Spinarak 45%, Beedrill 10% (Lv. 13–16) | `gDeepPetalburgWoods` |
| Deep Petalburg Woods | Night (new) | Spinarak 30%, Phantump 20%, Venipede 20%, Pumpkaboo 19%, Carnivine 11% (Lv. 13–16) | `gDeepPetalburgWoods_Night` |
| Rock Smash, Petalburg Woods (new) | All day | Dwebble 100% (Lv. 18–22) | |
| Route 116 | All day | Shinx 30%, Buneary 30%, Electrike 20%, Bunnelby 18%, Eevee 2% (Lv. 8–11) | |
| Rusturf Tunnel | All day | Whismur 70%, Noibat 30% (Lv. 9–12) | |
| Route 110 | All day | Electrike 92%, Wingull 8% (Lv. 12–13) | Temporary |
| Route 117 | All day | Budew 25%, Illumise 24%, Volbeat 24%, Marill 22%, Roselia 5% (Lv. 13–14) | |
| Route 118 | All day | Wobbuffet 100% (Lv. 24–27) | Temporary; only one species |
| Route 114 | All day | Lotad 51%, Lombre 30%, Zangoose 10%, Seviper 9% (Lv. 15–18) | Temporary |
| Route 115 | Day | Jigglypuff 30%, Wingull 30%, Clefairy 19%, Elgyem 19%, Cleffa 2% (Lv. 17–20) | |
| Route 115 | Night (new) | Clefairy 25%, Misdreavus 25%, Elgyem 24%, Jigglypuff 21%, Cleffa 5% (Lv. 17–20) | `gRoute115_Night` |
| Route 119 | All day | Gulpin 60%, Kecleon 10%, Swalot 10%, Vigoroth 10%, Tropius 10% (Lv. 24–27) | |
| Route 120 | All day | Ninjask 70%, Kecleon 30% (Lv. 25–27) | Temporary; only two species |
| Route 121 | Day | Nuzleaf 60%, Mightyena 40% (Lv. 25–28) | |
| Route 121 | Night (new) | Mightyena 60%, Nuzleaf 40% (Lv. 25–28) | `gRoute121_Night` |
| Route 123 | All day | Breloom 40%, Swablu 40%, Kirlia 20% (Lv. 25–28) | Temporary |
| Desert Underpass | All day | Ditto 100% (Lv. 35–45) | Temporary; only one species left |
| Victory Road 1F | All day | Golbat 61%, Hariyama 34%, Medicham 5% (Lv. 36–40) | Temporary |
| Victory Road B1F | All day | Hariyama 46%, Golbat 44%, Medicham 5%, Mawile 5% (Lv. 38–42) | Temporary |
| Victory Road B2F | All day | Golbat 90%, Medicham 5%, Mawile 5% (Lv. 40–44) | Temporary |
| Meteor Falls | Day | Solrock 100% | Temporary |
| Meteor Falls | Night (new) | Lunatone 100% | Temporary |
| Seafloor Cavern, Cave of Origin, Shoal Cave | All day | See "Zubat and Golbat" above | Temporary |
| Route 112 | All day | Numel 100% (Lv. 14–16) | Temporary; only one species left |
| Magma Hideout (all floors) | All day | Graveler 70%, Torkoal 30% (Lv. 27–33) | |
| Rock Smash, Victory Road B1F | All day | Graveler 100% (Lv. 30–40) | |
| Route 113 | All day | Spinda 45%, Meditite 30%, Abra 20%, Skarmory 5% (Lv. 14–16) | Temporary |
| Fiery Path | All day | Numel 40%, Koffing 30%, Torkoal 18%, Slugma 10%, Grimer 2% (Lv. 14–16) | Temporary |
| Sky Pillar 1F, 3F | All day | Golbat 50%, Claydol 35%, Banette 15% (Lv. 33–38) | Temporary |
| Sky Pillar 5F | All day | Golbat 50%, Claydol 29%, Banette 15%, Altaria 6% (Lv. 33–39) | Temporary |
| Safari Zone South, Southwest | All day | Girafarig 40%, Natu 30%, Doduo 15%, Wobbuffet 10%, Pikachu 5% (Lv. 25–29) | Temporary |
| Safari Zone North | All day | Phanpy 60%, Natu 30%, Xatu 5%, Heracross 5% (Lv. 27–31) | Temporary |
| Safari Zone Northwest | All day | Rhyhorn 60%, Doduo 30%, Dodrio 5%, Pinsir 5% (Lv. 27–31) | Temporary |
| Granite Cave 1F | All day | Zubat 65%, Geodude 35% (Lv. 6–10) | Temporary |
| Granite Cave B1F | All day | Aron 55%, Zubat 35%, Sableye 10% (Lv. 9–11) | |
| Granite Cave B2F | All day | Aron 50%, Zubat 30%, Sableye 10%, Bagon 5%, Nosepass 5% (Lv. 10–12) | |
| Granite Cave, Steven's room | All day | Zubat 65%, Aron 35% (Lv. 6–10) | Temporary |
| Jagged Pass | All day | Numel 35%, Machop 25%, Makuhita 20%, Spoink 20% (Lv. 20–22) | |
| Mt. Pyre summit | All day | Shuppet 80%, Duskull 13%, Chingling 5%, Chimecho 2% (Lv. 24–30) | |
| Mt. Pyre exterior | All day | Shuppet 61%, Vulpix 31%, Absol 8% (Lv. 25–29) | |
| Surf, Routes 103, 104 (south) | All day | Tentacool 60%, Wingull 30%, Mantyke 10% (Lv. 15–18) | |
| Surf, Route 106, Dewford Town | All day | Tentacool 60%, Wingull 30%, Mantyke 10% (Lv. 16–19) | |
| Surf, Route 105 | All day | Tentacool 60%, Skrelp 30%, Mantyke 10% (Lv. 16–19) | |
| Surf, Routes 107, 108 | All day | Tentacool 60%, Frillish 30%, Skrelp 10% (Lv. 18–21) | |
| Surf, Route 109, Slateport City | All day | Tentacool 60%, Wingull 30%, Mantyke 10% (Lv. 18–21) | |
| Surf, other Hoenn locations (22 tables) | All day | Tentacool 100% | Temporary; see "Wingull and Pelipper" |
| Surf, Routes 110, 115 | All day | Tentacool 95%, Pelipper 5% | Temporary |
| Surf, Route 129 | All day | Tentacool 99%, Wailord 1% | Temporary |

## Fossils

### Kabuto (Dome Fossil) — Added (Implemented – Untested)

- **Source**: the Dome Fossil lies at the end of the underwater corridor
  below the Deep Petalburg Woods pond (Underwater Deep Petalburg Woods,
  x 43, y 22; see `world.md`). Reaching it needs Surf and Dive.
- **Revival**: the researcher on Devon Corporation 2F (Rustboro City)
  now also revives the Dome Fossil into **Kabuto, Lv. 20**, like the
  vanilla Root and Claw Fossils (Lileep and Anorith, Lv. 20, unchanged).
  If the player carries the Dome Fossil, the researcher offers it first;
  only one fossil is revived at a time (`VAR_WHICH_FOSSIL_REVIVED` 3 =
  Kabuto).
- Kabutops: unchanged evolution (Kabuto at level 40).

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