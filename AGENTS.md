# Breezy Emerald — Project Instructions

Breezy Emerald is a Pokémon Emerald ROM hack built on pokeemerald-expansion:
a modern, challenging and polished reimagining of the original Hoenn
adventure. These instructions apply to anyone working on the repository,
people and coding agents alike.

## Design principles

- Preserve Hoenn's identity, geography, cities and atmosphere; routes, wild
  encounters, trainers, progression, story and characters may be redesigned.
- Official Pokémon and forms only: no fakemon, invented types or arbitrary
  stat changes.
- Pokédex scope: Generations I–VI. Only the available Pokémon are limited;
  moves, abilities and mechanics stay up to date.
- Difficulty somewhat above the base game, created through teams, movesets,
  abilities, held items and AI, not through high levels, grinding or
  restrictive team requirements.
- No Z-Moves, Dynamax or Terastallization. Mega Evolution and Primal
  Reversion only for legendary, sub-legendary and mythical Pokémon.
- The current direction, status and open decisions of every feature are in
  `docs/breezy/roadmap.md`.

## Working on the project

- Read the relevant code and documentation first; never assume a feature
  exists without checking the source.
- Before changing anything, explain the change briefly and its side effects.
- Ask before any decision that affects game design or gameplay
  configuration. Do not invent requirements or change the scope silently.
- Reuse pokeemerald-expansion systems; do not duplicate what exists.
- Small, focused changes, one logical change at a time; no unnecessary
  refactoring; follow the existing conventions.
- Do not edit generated files unless necessary.
- Build (`make -j$(nproc)`) after meaningful changes and fix regressions
  before continuing.

## Documentation

Documentation is part of every change: update it in the same task as the
implementation, and keep it consistent with the code. Files and their
contents are listed in `docs/breezy/README.md`.

- Document only what differs from base Emerald and pokeemerald-expansion.
- Record exact locations, conditions and exceptions: for encounters the
  rules, special conditions and exceptions (tables stay in
  `wild_encounters.json` and the world viewer); for evolutions the old and new
  method; for trainers the global rules, the level curve and short
  facts by area such as required battles, access and exceptions (teams
  stay in `trainers.party` and the world viewer, and design reasoning is
  not recorded); for moves the properties, availability and learnset changes.
- Mark status clearly (Planned, In Progress, Implemented – Untested,
  Implemented – Validated, Deferred; see `roadmap.md`) and update
  `roadmap.md` when a status changes. Never claim something is
  implemented or tested when it is not, and never invent missing
  information: mark unknown details as unverified.
- Keep `changelog.md` as short, player-facing release notes of the
  current game, grouped by area: add or edit a bullet for significant
  changes, and remove bullets that no longer apply. Add a checklist to
  `pending-tests.md` for anything that needs in-game testing.
- If the change affects wild encounters, items, TMs, gifts, trades, shops,
  other Pokémon or item sources, or trainers, regenerate the world viewer
  (`python3 tools/breezy/world_viewer/generate.py`) and republish it, as
  described in `tools/breezy/world_viewer/README.md`.

## Language

All repository content is in English: code, comments, identifiers, file
names, documentation and commit messages.

## Git

- Main development branch: `breezy-emerald`.
- Commit messages: `type: short description`, imperative mood (add, fix,
  update…), no trailing period. Types: feat, fix, docs, refactor, chore,
  style; do not use `test` or invent others.
- Add files one by one; never `git add -A` or `git add .`.
- One commit per logical change; do not mix unrelated changes.
- Show `git diff --staged` and wait for explicit approval before committing
  or pushing.
- Never force-push or rewrite history. If a push is rejected, fetch and
  merge (`git fetch origin breezy-emerald && git merge --no-edit FETCH_HEAD`)
  and ask before pushing again.
- Do not open pull requests unless asked.
