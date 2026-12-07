
# Breezy Emerald — Project Instructions

## Project overview
Breezy Emerald is a Pokémon Emerald ROM hack built on pokeemerald-expansion.

The project aims to create a modern, challenging and polished reimagining of the original Hoenn adventure.

## Core design principles

- Preserve Hoenn's identity, geography, cities and overall atmosphere.
- Substantially redesign routes, wild encounters, trainers and progression.
- Use only official Pokémon and official forms.
- No fakemon, invented types or arbitrary Pokémon stat changes.
- Pokédex scope: Generations I–VI. Only the available Pokémon are limited; moves, abilities and mechanics stay up to date.
- Difficulty should be somewhat higher than the base game.
- Create difficulty through intelligent teams, movesets, abilities, held items and AI.
- Avoid excessive levels, grinding and restrictive team requirements.
- The story and characters may be rewritten (e.g. a story set some years after the original, new characters, removed teams), as long as Hoenn's identity is preserved.

## Documentation requirements

Documentation is a core part of Breezy Emerald, not an optional task.

Every gameplay, content or world change must be documented in the same task as its implementation.

### Documentation structure

Organize documentation under `docs/breezy/`:

- `docs/breezy/pokemon.md` — Pokémon locations, encounter conditions and evolution methods.
- `docs/breezy/trainers.md` — Added or modified trainers, locations, teams, levels and strategies.
- `docs/breezy/moves.md` — Added or modified moves, effects, learnsets and TM locations.
- `docs/breezy/gameplay.md` — Gameplay mechanics, systems and configuration changes.
- `docs/breezy/world.md` — Maps, routes, progression, events and world changes.
- `docs/breezy/changelog.md` — Chronological record of significant project changes.
- `docs/breezy/roadmap.md` — Planned, in-progress, completed and tested features.
- `docs/breezy/pending-tests.md` — Implemented features awaiting in-game testing, with test checklists.

### Documentation standards

- Record exact locations, conditions, requirements and relevant exceptions.
- Document both additions and modifications to existing content.
- When changing Pokémon encounters, record the species, location, encounter method and relevant conditions.
- When changing evolutions, record the original and new evolution methods.
- When adding or modifying trainers, record their map, identity, team, levels and relevant battle settings.
- When adding or modifying moves, record their properties and any changes to availability or learnsets.
- Distinguish clearly between implemented, tested and planned content.
- Never invent missing information. Mark unknown or unverified details explicitly.
- Keep documentation consistent with the actual game implementation.

### Development workflow

For every relevant change:

1. Inspect the existing implementation and documentation.
2. Implement the change.
3. Update all affected documentation.
4. Verify that the documentation matches the code.
5. Update the changelog when appropriate.
6. If the change affects wild encounters, items, TMs, gift Pokémon,
   trades, shops or other sources of Pokémon and items in the world,
   regenerate the world viewer (`python3 tools/breezy/world_viewer/generate.py`)
   and republish it, as described in `tools/breezy/world_viewer/README.md`.

Documentation must never claim that a feature or change is implemented unless it has actually been implemented.

## Project language

- All repository content must be written in English.
- This includes documentation, code comments, identifiers, filenames, commit messages and internal project text.
- All documentation under `docs/breezy/` must be written in English.

## Gameplay mechanics

Target features:

- Physical/special split.
- Fairy type.
- Latest moves and abilities (provided by pokeemerald-expansion).
- Hidden Abilities.
- IVs, EVs and natures.
- DexNav.
- Reusable TMs.
- Reduced HM restrictions.

Mega Evolution and Primal Reversion are restricted to legendary Pokémon. Until they are implemented, they remain unavailable.

Do not introduce Z-Moves, Dynamax or Terastallization.

## Development rules

- Understand the existing code before modifying it.
- Prefer small, focused changes.
- Avoid unnecessary refactoring.
- Follow the existing project's coding conventions.
- Reuse existing pokeemerald-expansion systems whenever possible.
- Do not duplicate functionality that already exists.
- Do not modify generated files unless explicitly necessary.
- Do not change gameplay configuration without explicit approval.
- Never assume a feature exists: verify it in the source code.

## Agent workflow

Before making changes:

1. Inspect the relevant files and existing implementation.
2. Explain the proposed changes briefly.
3. Identify potential side effects.

When implementing:

1. Make one logical change at a time.
2. Keep changes easy to review.
3. Build the project after meaningful changes.
4. Fix regressions before proceeding.

## Git commits

- Commit messages always in English.
- Format `type: short description`, imperative (add, fix, update...), no trailing period.
- Allowed types: feat, fix, docs, refactor, chore, style. Do not use `test` or invent other types.
- Never use `git add -A` or `git add .`; add each file individually.
- One commit per logical change; do not mix unrelated changes.
- Before committing, show `git diff --staged` and wait for confirmation.
- Never commit or push changes without explicit approval.

## Communication

- Explain technical decisions clearly and concisely.
- Ask before making decisions that affect game design.
- Do not invent requirements or silently change project scope.
