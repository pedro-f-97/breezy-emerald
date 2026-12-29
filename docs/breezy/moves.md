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
| HM04 | Strength | Strength | Wally, Lavaridge Town, after Flannery | Heat Badge |
| HM05 | Flash | Rock Climb | Steven, at his house in Mossdeep City | Mind Badge |
| HM08 | Dive | Dive | Wally, Slateport City, after the Aqua Hideout | Knuckle Badge |

Flash is now TM70 and works in the field without a badge. The other HMs are
unchanged.

### TM sources

The TMs of the Gym Leaders are as in Emerald. Every other TM is taught by the
TM tutors (below), except the TMs of the Move Tutors (next section).

| TM | Move | Source |
|---|---|---|
| TM54 | False Swipe | Mr. Stone, Devon Corporation 3F, when he asks the player to deliver the letter to Steven (replaces the PokéNav) |
| TM70 | Flash | Hiker by the Desert Passage entrance (replaces HM05 Flash) |
| TM92 | Trick Room | Route 110 Trick House, final puzzle reward |

### TM Tutors

**Status:** Implemented – Untested.

Four tutors, one in each Pokémon Center, teach TMs without the item. After
choosing a Pokémon, the list shows only the moves of the tutor's group that
it can learn and does not know; HMs and the TMs of Gym Leaders, of the table
above and of the Move Tutors are in no group.

| Tutor | Group | Price per move |
|---|---|---|
| Rustboro City | Beginner | ¥500 |
| Mauville City | Mid-game | ¥1250 |
| Dewford Town | Mid-to-late | ¥1500 |
| Sootopolis City | Late game | ¥2250 |

Attacks are grouped by base power: up to 65 beginner, 70–95 mid-game, 100 or
more late game; variable-power attacks are mid-game. Moves whose power
depends on a condition or on repetition are mid-game or later, and the
mid-game moves with the best competitive use are taught in Dewford Town.
Status moves were grouped by hand, as were a few exceptions (the group of each move is in
`src/data/tm_tutor_groups.h`).

### Move Tutors

The tutors are unchanged except for their price (`gameplay.md`). Some of
their moves are now also TMs: Explosion (TM64, Pacifidlog Town), Sleep Talk
(TM82, Fortree City), Swagger (TM87, Slateport City), Substitute (TM90,
Lilycove City), Metronome (TM187, Fallarbor Town Poké Mart), Double-Edge
(TM282, Sootopolis City Pokémon Center), and Mega Punch (TM127), Mega Kick
(TM128), Fire Punch (TM130), Ice Punch (TM131), Thunder Punch (TM132), Snore
(TM139), Icy Wind (TM141), Swift (TM145), Body Slam (TM182) and Mud-Slap
(TM241) at the Battle Frontier (Lounge 7).
