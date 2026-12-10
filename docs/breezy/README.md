# Breezy Emerald — Documentation

This directory contains all project documentation for Breezy Emerald. The parent `docs/` directory belongs to pokeemerald-expansion and should not be modified.

## Structure

```
docs/breezy/
├── README.md        # This file
├── changelog.md     # Chronological record of significant changes
├── roadmap.md       # Approved objectives and current status
├── pending-tests.md # Implemented features awaiting in-game testing
├── pokemon.md       # Pokémon species, locations, encounters, evolution methods
├── trainers.md      # Added or modified trainers, teams, levels
├── moves.md         # Added or modified moves, availability, learnset changes
├── world.md         # Maps, routes, progression, events, world changes
└── gameplay.md      # Gameplay mechanics, systems, configuration changes
```

## Credits

Third-party resources used by Breezy Emerald, besides pokeemerald-expansion
(see the repository `README.md` and `CREDITS.md`):

- **Mudskip's main menu** (Team Aqua's Hideout, `TeamAquasHideout/pokeemerald`,
  branch `main_menu`) — continue screen graphics (`graphics/continue_menu/`):
  panels and buttons, scrolling background, party slot shadows and the
  Brendan and May mugshots. In that repository the graphics were added by
  TeamAquasHideout, and the female variants (`main_tiles_fem`,
  `icon_shadow_fem`) by mudskipper13. The individual artist of each image
  is not recorded there. The code is an original implementation. See
  "Continue screen" in `gameplay.md`.
- **RavePossum's "BW Summary Screen"** (Team Aqua's Hideout feature branch
  list, `ravepossum/pokeemerald-expansion`, branch
  `bw_summary_screen_expansion`) — the Generation V style summary screen
  (`src/bw_summary_screen.c`, `include/bw_summary_screen.h`,
  `graphics/summary_screen/bw/`, `graphics/types_bw/`), ported to expansion
  1.18 with small fixes. Credits listed by the author: Againsts (tiles),
  Sphericalice (grade sprites), Vexx (auto-format code), Buffelsaft (IV/EV
  code), Dizzyegg (nature colour code), Zeturic (wrapping summary screen),
  Greenphx9 (code referenced from their pokefirered version), Skeli (heart
  indicator graphic based on Unbound's), Zatsu (Tera type icons), Lhea
  (status icons). See "BW-style summary screen" in `gameplay.md`.
- **Kasen's "Use DNS in battles"** (Team Aqua's Hideout feature branch list,
  `Kasenn/pokeemerald-expansion-kasen`, branch `battle-dns`) — code for the
  day/night tint in battles, ported to expansion 1.18 with small fixes. See
  "Day/night tint in battles" in `gameplay.md`.

## Standards

- All documentation in English.
- Document only actual changes relative to base Emerald.
- Never invent information. Mark unknown or unverified details explicitly.
- Distinguish implemented, tested, and planned content clearly.
- Keep documentation consistent with the actual game implementation.
- Update documentation in the same task as the implementation.
- Update `changelog.md` for significant changes.
- Update `roadmap.md` when feature status changes.