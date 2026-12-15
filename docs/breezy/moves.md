# Breezy Emerald — Moves Documentation

Moves, TMs and HMs that differ from base Emerald. The full TM list is
`FOREACH_TM` in `include/constants/tms_hms.h`; which Pokémon can learn each
TM is generated at build time from official learnset data
(`tools/learnset_helpers/make_teachables.py`), so no learnset was edited by
hand.

## TM and HM List

**Status:** Implemented – Untested.

- TM01–TM50 are identical to Emerald, with their vanilla locations.
- TM51–TM92 follow the official Generation IV numbering; TM93–TM300 add
  every move of the Generation V–IX TM and TR lists that is not already a
  TM or HM, numbered by the generation of the first list that has it (Tera
  Blast is excluded, as Terastallization is not part of Breezy Emerald).
- New TMs cost ¥3000 and are reusable (`I_REUSABLE_TMS`). TM51–TM92 have
  bag descriptions written for this project; TM93–TM300 show the
  description of their move.
- With more than 99 TMs the TM/HM pocket shows three-digit numbers
  (TM001–TM300); item names in messages keep the short form (e.g. "TM70").

### HM changes

| HM | Base Emerald | Breezy Emerald | Source | Badge for field use |
|---|---|---|---|---|
| HM05 | Flash | Rock Climb | Scott, Dewford Town, after Brawly | Knuckle Badge |

Flash is now TM70 and works in the field without a badge. The other HMs are
unchanged.

### TM sources

Every TM not listed here has no source yet and is not obtainable; placing
them in the world and in shops is planned (`roadmap.md`, "TM Availability").

| TM | Move | Source |
|---|---|---|
| TM54 | False Swipe | Mr. Stone, Devon Corporation 3F, when he asks the player to deliver the letter to Steven (replaces the PokéNav) |
| TM66 | Payback | Mr. Stone, after the letter is delivered (replaces the Exp. Share) |
| TM70 | Flash | Granite Cave 1F Hiker (replaces HM05 Flash) |
| TM75 | Swords Dance | Scott, Rustboro City north exit, after Spenser (Battle Palace challenge) |
| TM86 | Grass Knot | Fortree City west exit, after Greta (Battle Arena challenge) |
| TM92 | Trick Room | Route 110 Trick House, final puzzle reward |
| TM100 | Low Sweep | Scott, Rustboro City south exit, after Tucker's three battles (Battle Dome challenge) |
| TM102 | Echoed Voice | Norman, at the end of the Deep Petalburg Woods event |

### Move Tutors

The tutors are unchanged except for their price (`gameplay.md`). Some of
their moves are now also TMs: Explosion (TM64, Pacifidlog Town), Sleep Talk
(TM82, Fortree City), Swagger (TM87, Slateport City), Substitute (TM90,
Lilycove City), Metronome (TM187, Fallarbor Town Poké Mart), Double-Edge
(TM282, Sootopolis City Pokémon Center), and Mega Punch (TM127), Mega Kick
(TM128), Fire Punch (TM130), Ice Punch (TM131), Thunder Punch (TM132), Snore
(TM139), Icy Wind (TM141), Swift (TM145), Body Slam (TM182) and Mud-Slap
(TM241) at the Battle Frontier (Lounge 7).
