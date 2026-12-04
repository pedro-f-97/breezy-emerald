# Breezy Emerald — Moves Documentation

Records move changes: added/modified moves, availability (TM/Tutor locations), and relevant learnset changes. Only documents changes relative to base Emerald.

## TM and HM List (Generation IV numbering)

**Status:** Implemented – Untested.

The TM list follows the official Generation IV numbering (TM01–TM92).
TM01–TM50 are identical to Emerald and keep their vanilla locations.
TM51–TM92 were added (`FOREACH_TM` in `include/constants/tms_hms.h`).
New TMs use the default price (¥3000) and are reusable
(`I_REUSABLE_TMS`). Their bag descriptions were written for this project
(`src/data/items.h`). Which Pokémon can learn each TM/HM is generated at
build time from official learnset data
(`tools/learnset_helpers/make_teachables.py`), so no learnset was edited
by hand.

### HM changes

| HM | Base Emerald | Breezy Emerald | Source | Badge for field use |
|---|---|---|---|---|
| HM05 | Flash (Granite Cave 1F Hiker) | Rock Climb | Scott, Dewford Town, after Brawly is defeated | Knuckle Badge (Dewford Gym) |

Flash is now TM70 and can be used in the field without any badge. Rock
Climb has no overworld use yet: no Hoenn map has climbable walls (see
`world.md` and `gameplay.md`). The other HMs (HM01–HM04, HM06–HM08) are
unchanged.

### New TMs (TM51–TM92)

| TM | Move | Source |
|---|---|---|
| TM51 | Roost | None yet |
| TM52 | Focus Blast | None yet |
| TM53 | Energy Ball | None yet |
| TM54 | False Swipe | None yet |
| TM55 | Brine | None yet |
| TM56 | Fling | None yet |
| TM57 | Charge Beam | None yet |
| TM58 | Endure | None yet |
| TM59 | Dragon Pulse | None yet |
| TM60 | Drain Punch | None yet |
| TM61 | Will-O-Wisp | None yet |
| TM62 | Silver Wind | None yet |
| TM63 | Embargo | None yet |
| TM64 | Explosion | None yet |
| TM65 | Shadow Claw | None yet |
| TM66 | Payback | None yet |
| TM67 | Recycle | None yet |
| TM68 | Giga Impact | None yet |
| TM69 | Rock Polish | None yet |
| TM70 | Flash | Granite Cave 1F — Hiker (replaces HM05 Flash) |
| TM71 | Stone Edge | None yet |
| TM72 | Avalanche | None yet |
| TM73 | Thunder Wave | None yet |
| TM74 | Gyro Ball | None yet |
| TM75 | Swords Dance | None yet |
| TM76 | Stealth Rock | None yet |
| TM77 | Psych Up | None yet |
| TM78 | Captivate | None yet |
| TM79 | Dark Pulse | None yet |
| TM80 | Rock Slide | None yet |
| TM81 | X-Scissor | None yet |
| TM82 | Sleep Talk | None yet |
| TM83 | Natural Gift | None yet |
| TM84 | Poison Jab | None yet |
| TM85 | Dream Eater | None yet |
| TM86 | Grass Knot | None yet |
| TM87 | Swagger | None yet |
| TM88 | Pluck | None yet |
| TM89 | U-turn | None yet |
| TM90 | Substitute | None yet |
| TM91 | Flash Cannon | None yet |
| TM92 | Trick Room | Route 110 Trick House — final puzzle reward |

Sources marked "None yet" are not obtainable. Their placement in the
world and in shops is planned (see `roadmap.md`).

Some new TMs teach moves that a Move Tutor also teaches: Explosion
(TM64, Pacifidlog Town), Sleep Talk (TM82, Fortree City), Swagger (TM87,
Slateport City) and Substitute (TM90, Lilycove City). The tutors are
unchanged.
