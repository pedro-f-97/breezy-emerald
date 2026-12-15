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

Documentation is a guide to what differs from base Emerald, not a record
of how it was done. The code, the data files, the world viewer and git
already hold the details and the history; if one of them answers the
question, do not copy the answer into the docs. Write only the essential,
and when in doubt leave it out.

- Document only what differs from base Emerald and pokeemerald-expansion.
- Record rules, conditions and exceptions, not data: for encounters the
  rules and special conditions; for evolutions the old and new method; for
  trainers the global rules and the level curve; for moves the properties,
  availability and learnset changes. Tables, teams, species lists, levels
  and item locations stay in `wild_encounters.json`, `trainers.party`, the
  map files and the world viewer.
- Never record coordinates, elevations, flag and variable names, script or
  event IDs, how a map was redrawn, why a bug happened, design reasoning or
  test results.
- Each document has one role, so a feature is described in one place. The
  topic documents (`world.md`, `trainers.md`, `pokemon.md`, `moves.md`,
  `gameplay.md`) are the only place that describes what exists; the others
  point to them instead of retelling it.
- Mark status clearly (Planned, In Progress, Implemented – Untested,
  Implemented – Validated; see `roadmap.md`) and update `roadmap.md` when
  a status changes. Something no longer planned is deleted, not recorded.
  Never claim something is implemented or tested when it is not, and never
  invent missing information: mark unknown details as unverified.
- `roadmap.md`: status and plans only. A row of something implemented gives
  its status and points to the topic document; it does not describe it.
  A row has one status: if parts of a feature are in different states,
  split the row. Planned means approved; an idea not yet approved is asked
  about first and is not recorded as a row. Every Implemented – Untested row
  has a check in `pending-tests.md`, added in the same change.
- `changelog.md`: player-facing highlights of the current game, grouped by
  area, one line per change, with no scenes, coordinates or place-by-place
  lists. Edit or remove a bullet that a later change replaces; never stack a
  new one.
- `pending-tests.md`: only what still has to be tested, as the behaviour to
  check. It does not retell how the feature works (the topic document does)
  and never copies data from the viewer or the JSON. Checks that apply to every
  area go in "Checks for every area". When a check passes, delete it and set
  the roadmap status; keep no results, dates or "validated" notes (git history
  has them). A check that fails becomes a fix, not a note.
- If the change affects wild encounters, items, TMs, gifts, trades, shops,
  other Pokémon or item sources, or trainers, regenerate the world viewer
  (`python3 tools/breezy/world_viewer/generate.py`) and republish it, as
  described in `tools/breezy/world_viewer/README.md`.
- Before finishing a task, check that nothing written repeats the code,
  the viewer or another document, and cut it; and that what it states does
  not contradict another document (the roadmap against the topic documents,
  for example the order of the Gyms).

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
