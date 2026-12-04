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

## Standards

- All documentation in English.
- Document only actual changes relative to base Emerald.
- Never invent information. Mark unknown or unverified details explicitly.
- Distinguish implemented, tested, and planned content clearly.
- Keep documentation consistent with the actual game implementation.
- Update documentation in the same task as the implementation.
- Update `changelog.md` for significant changes.
- Update `roadmap.md` when feature status changes.