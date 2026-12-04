# Breezy Emerald — Roadmap

Approved objectives and current implementation status.

## Status Definitions

- **Planned** — Approved, not yet started
- **In Progress** — Currently being implemented
- **Implemented** — Code complete, awaiting testing
- **Tested** — Verified working in-game

---

## Core Gameplay Mechanics

| Feature | Status | Notes |
|---------|--------|-------|
| Physical/Special Split | Implemented | |
| Fairy Type | Implemented | |
| Generation VI Moves | Planned | |
| Generation VI Abilities | Planned | |
| Hidden Abilities | Planned | |
| IVs, EVs, Natures | Implemented | IVs/EVs display enabled on summary; Nature display already in base game; awaiting in-game test |
| DexNav | Implemented (awaiting in-game test) | No search levels; fixed chances: egg move 25%, Hidden Ability 8%, IV potential 1★/2★/3★ = 12%/8%/3%. Search HUD shows generated bonuses without search levels; dynamic search-level value hidden (GUI row `--------`, line removed from hidden-search window); `SEARCH LEVEL`/`SEARCH 0` header labels remain as GUI art; `MOVE:` shows the first move (egg move when generated). Granted with the Pokédex at Birch's lab; detector mode not granted; save layout unchanged |
| Reusable TMs | Implemented | Code complete, awaiting in-game test |
| Reduced HM Restrictions | Implemented (awaiting in-game test) | `P_CAN_FORGET_HIDDEN_MOVE` enabled; HMs can be replaced when learning moves. Overworld badge requirements unchanged |
| Mega Evolution | Deferred | Initially disabled |

## Content Redesign

| Area | Status | Notes |
|------|--------|-------|
| Wild Encounters (all routes/areas) | Planned | Redesign encounter tables |
| Trainer Teams (all trainers) | Planned | Redesign teams, movesets, AI |
| World/Progression Changes | Planned | Route layouts, connections, gates |

## Design Constraints (Approved)

- No Z-Moves, Dynamax, or Terastallization
- No fakemon or invented types
- No arbitrary Pokémon base stat changes
- Pokédex scope: Generations I–VI only
- Preserve Hoenn identity, geography, cities, and atmosphere