# Breezy Emerald world viewer

A clickable Hoenn region map that shows, for every town, route, cave and
other place, the Pokémon and items found there (towns and routes are
clickable cells; caves and other places are round markers inside the
cell of the route they are on or on their own island, dark blue for
underwater areas), and three lists (Pokémon,
TMs & HMs, items) where everything already placed in the game is greyed
out and everything still missing stands out. It is a planning aid for
distributing Pokémon, TMs and items across the world.

A second mode, **Trainers** (switch at the top of the page), shows the
trainers of each place: clicking a place lists its trainers by map, with
their class and name, position (and sight range, or the trigger that
starts the battle), constant, AI, bag items and team (level, held item,
ability, nature, IVs, EVs and moves; default level-up moves are
computed and marked "default"), plus their rematch teams. Below the map,
every placed trainer is listed and can be searched by name, class,
Pokémon or move, or filtered by place.

A third mode, **Missing species**, lists the evolution lines that cannot
be obtained in any way, one entry per line (its base stage),
with filters for starters, legendary
and mythical species (the game's own flags) and fossils, and a button that
hides those three groups from the full list.

The page is generated from the game's own source files, so it always
shows the state of the commit it was generated from (shown in its
header).

## Generate

From the repository root, after a successful `make`:

    python3 tools/breezy/world_viewer/generate.py

Requires Python 3 with Pillow and `arm-none-eabi-cpp` (part of the build
toolchain). The output goes to `build/world_viewer/` (ignored by git):
`index.html`, `data.json`, `map.png`, `pokemon_icons.png` and
`item_icons.png`. To view it locally, serve that folder (for example
`python3 -m http.server` inside it) and open `index.html`; opening the
file directly does not work, because the page loads `data.json`.

## Build and view in one step

    tools/breezy/build_and_view.sh [port]

Builds the ROM (`make -j$(nproc)`), regenerates the viewer, serves
`build/world_viewer/` at `http://localhost:8765/` (or the given port)
and opens it in the browser (`explorer.exe` under WSL, `xdg-open`
elsewhere). It stops at the first error. The server runs until the
script is stopped; if the port is already in use, the script assumes an
earlier run is still serving the folder and only opens the browser.

On Windows with WSL, a `.bat` file can run it with a double click, for
example:

    wsl.exe -d Ubuntu --cd /path/to/breezy-emerald -- bash tools/breezy/build_and_view.sh
    if errorlevel 1 pause

## Published page

The page is published as a private claude.ai artifact (slug
`ab245a60-6ae7-4eb8-b202-802fcfc61f61`, title "Breezy Emerald World").
Republish all five files from `build/world_viewer/` after regenerating.

## What it reads

| Data | Source |
|---|---|
| Region map image | `graphics/pokenav/region_map/map.png` + `map.bin` |
| Map areas | `src/data/region_map/region_map_layout.h`, `region_map_sections.json` |
| Maps and their area | `data/maps/*/map.json` (Hoenn maps only) |
| Wild Pokémon | `src/data/wild_encounters.json` (`gWildMonHeaders`): grass, surfing, Rock Smash, honey trees, with summed slot rates; fishing is shown as the single Fishing Rod at levels 1–3, mixing the Old/Good/Super Rod slot groups with the chances of `sFishingRodGroupChances` in `src/wild_encounter.c`; night tables (`base_label` ending in `_Night` or `_Evening`) are shown separately, marked "night"; maps whose top rows use their own tables can be shown as two locations (`SPLIT_MAPS` in `generate.py`; none at the moment) |
| Items on the ground / hidden | `map.json` objects using `Common_EventScript_FindItem` (a `HIDDEN` flag marks hidden ones) and `hidden_item` background events |
| Berry trees | `map.json` berry tree objects + `setberrytree` in `data/scripts/new_game.inc` |
| Gifts, shops, trades, eggs, static encounters | `giveitem`, `finditem`, `giveitem_msg`, `pokemart` lists (with the `breezy_mart_balls`/`breezy_mart_items` macros from `asm/macros/event.inc` expanded, and the badges needed for each item from `sMartBadgeRequirements` in `src/shop_criteria.c` shown next to it), `givemon`, `giveegg`, `setwildbattle`, `seteventmon` and `ingame_trade` (`src/data/trade.h`) in each map's `scripts.inc`, plus shared scripts in `data/scripts/` attributed to the maps that call them |
| Other item sources | Pickup table (`src/battle_script_commands.c`), Battle Frontier exchange corner, wild held items of species found in the wild |
| Roaming Pokémon | `TryAddRoamer` in `src/roamer.c` |
| Pokédex, names, icons, evolutions | `src/pokemon.c` run through the C preprocessor, so only species enabled by the configuration are listed. Species aliases from `include/constants/species.h` (e.g. `SPECIES_SHELLOS` = `SPECIES_SHELLOS_WEST`) are resolved in encounter tables, trainer parties, gifts and trades |
| Items, TMs & HMs | `src/item.c` run through the C preprocessor, `include/constants/tms_hms.h`, `src/data/moves_info.h` |
| Trainers and where they battle | `trainerbattle*` and `setmultitrainerbattle` commands in each map's `scripts.inc`; position from the object or trigger (`map.json`) whose script reaches the battle through `goto`/`call` (up to five jumps) |
| Trainer teams | `src/data/trainers.party`; default moves from the level-up learnsets in `src/pokemon.c` run through the C preprocessor (the learnset generation set in the configuration) |
| Rematches | `gRematchTable` (`REMATCH(...)`) in `src/battle_setup.c` |

## Limits

- A Pokémon counts as obtainable when it, or a member of its evolution
  family, has a source: "by evolution" and "by breeding" are derived
  from the evolution data. Evolution items and breeding requirements
  (such as incenses) are not checked.
- Sources written in an unusual way (an item or species held in a
  variable, a special function, an event-only gift) are not detected.
  Shared-script sources with no calling map are listed in the page's
  footer.
- Debug, link (cable club), Mystery Gift and FRLG scripts are ignored.
- Battle Tents that no other map leads into are ignored, and so are the
  Marine and Terra Caves, which never open. Other maps with no way in are
  still listed.
- Trainers are only found in map scripts: battles started from shared
  scripts (Gabby & Ty, Trainer Hill, Battle Frontier) are not listed. A
  battle reached only from another map's script, or through a variable,
  is listed without a position.
