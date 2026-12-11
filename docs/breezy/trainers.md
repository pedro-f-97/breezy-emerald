# Breezy Emerald — Trainer Documentation

Records trainer changes: identity, location, team composition, levels, and notable strategy changes. Only documents changes relative to base Emerald.

## Global Trainer Rules

- **No bag items**: opposing trainers never use items from their bag
  (`B_NO_TRAINER_ITEMS = TRUE` in `include/config/battle.h`). The
  `Items:` lines still present in `src/data/trainers.party` are ignored.
  Held items on trainer Pokémon still work.
- **Player Bag disabled**: the player cannot use the Bag in trainer
  battles (`B_NO_BAG_AGAINST_TRAINERS = TRUE`).
- **Battle style**: Set style is mandatory (`B_FORCE_SET_STYLE = TRUE`):
  the player is not offered a switch when an opposing Pokémon faints.

- **AI levels** (Implemented – Untested): every trainer in
  `src/data/trainers.party` (866 entries, all but `TRAINER_NONE`) uses
  one of four levels, by story position and role. None of them uses
  Omniscient: the AI only knows the player's moves, abilities and items
  it has seen, plus the guesses below.

  | Level | Trainers | AI line |
  |---|---|---|
  | 1 | Route 102 and Route 104 trainers met before Petalburg Woods (Calvin, Rick, Tiana, Allen, Cindy, Billy, Darian; 7 entries) | Basic Trainer / HP Aware |
  | 2 | Every other trainer: all later route, cave and city trainers, Team Aqua and Team Magma Grunts, rematches, the Route 103 east trainers (reached with Surf) and the Battle Tent/Trainer Hill style entries in the file (753 entries) | Basic Trainer / Assumptions / HP Aware |
  | 3 | Gym Leaders (and rematches), rivals (May, Brendan, Wally, Steven), Aqua and Magma Admins and Leaders, Tucker in Scott's challenge (`TRAINER_TUCKER_RUSTBORO_1`–`_3`) (94 entries) | Basic Trainer / Smart Switching / Ace Pokemon / Assumptions / HP Aware / PP Stall Prevention / Randomize Switchin |
  | 4 | Elite Four, Champion and the Frontier Brain entries (Anabel, Tucker, Spenser, Greta, Noland, Lucy, Brandon, including `TRAINER_SPENSER_RUSTBORO`) (12 entries) | Level 3 + Know Opponent Party |

  Extra flags that entries already had were kept: Risky (Winona) and
  Force Setup First Turn (Sidney, some rival battles and 11 vanilla
  trainers). Before, 578 vanilla trainers used only "Check Bad Move" and
  12 had no AI line (Dianne, Jani, Lao 1–5, Lung, Mariela, Alvaro,
  Everett), which now get level 2.

  What each part does (`include/constants/battle_ai.h`):
  - **Basic Trainer**: avoids moves that fail, goes for KOs and rates
    every move (Check Bad Move, Try To Faint, Check Viability).
  - **HP Aware** (`AI_HPAware` in `src/battle_ai_main.c`, −2 to a move's
    score in each case): above 70% HP the AI avoids healing moves
    (Recover, Rest, Roost, Synthesis…), Endure, Destiny Bond, Flail,
    Memento, Grudge and explosions; at 30–70% it avoids stat-raising and
    stat-lowering moves, Reflect, Light Screen, Safeguard, Focus Energy,
    Belly Drum and explosions, and below 30% also Lock-On, Psych Up,
    Counter-type moves and weather moves; against a target at 30–70% HP
    it avoids stat-changing moves, Pain Split, Perish Song, Safeguard and
    poisoning; a move that can KO the target gets a bonus.
  - **Assumptions** (`AI_FLAG_ASSUMPTIONS`): Assume STAB (the AI assumes
    the player's Pokémon has moves of its own types), Assume Status Moves
    (it may expect typical status moves of the species: 90% for very
    likely ones such as Spore, 70% for moves like Protect, 40% for niche
    ones, plus Fake Out and Super Fang; `include/config/ai.h`) and Weigh
    Ability Prediction (it guesses the most likely ability instead of
    knowing it).
  - **Smart Switching**: switches out of bad matchups and picks better
    replacements. **Ace Pokemon**: the last Pokémon is kept for last.
  - **PP Stall Prevention**: notices when the player keeps switching in a
    Pokémon immune to the chosen move and stops falling for it.
  - **Randomize Switchin**: picks randomly among the good replacements
    instead of always the same one.
  - **Know Opponent Party**: knows the species in the player's party (like
    a team preview), but not their moves, items or abilities until seen.

  Not changed: battles inside the Battle Frontier facilities, the
  Trainer Hill, e-Reader trainers and Secret Bases use fixed flags in
  `GetAiFlags()` (`src/battle_ai_main.c`: Check Bad Move, Check
  Viability, Try To Faint), not the `trainers.party` AI line, so the
  Frontier Brain levels above only apply where those entries are battled
  as normal trainers (e.g. Scott's challenges). Not used: Omniscient and
  the prediction flags (Predict Switch/Move), which the engine recommends
  only together with Omniscient. The AI lines quoted in the sections
  below are those set when each section was written; the levels above
  replace them.
  - **Stat-lowering moves** (Implemented – Untested; see "AI use of
    stat-lowering moves" in `gameplay.md`): AIs with "Basic Trainer"
    (the rate-moves part, Check Viability) now use a move like Leer,
    Growl or Tail Whip at most once per stat on the same target, and not
    at all when they can already KO the target in one or two hits. Before,
    they used it up to three times before attacking.

### Trainer slots (`MAX_TRAINERS_COUNT_EMERALD`) — Modified (Implemented – Untested)

- `MAX_TRAINERS_COUNT_EMERALD` raised from 864 to 896
  (`include/constants/opponents.h`), because every free slot and every
  unused vanilla entry had been used. Each trainer has a "defeated"
  flag, so the trainer flags now take 0x500–0x87F and the system flags
  start at 0x880 instead of 0x860 (`include/constants/flags.h`).
  **Saves made before this change are not compatible** (badges and other
  system flags would be read from the wrong place): a new game is needed.
- `TRAINERS_COUNT_EMERALD` is 867 (IDs 864–865 used by the Route 116 and
  Rusturf Tunnel Grunts, ID 866 by Spenser in Scott's Battle Palace
  challenge), so 29 slots are free.

## Route 103

### Rival, first battle (`TRAINER_MAY_ROUTE_103_*`, `TRAINER_BRENDAN_ROUTE_103_*`) — Modified (Implemented – Validated)

- All six versions (May or Brendan, with Treecko, Torchic or Mudkip):
  IVs raised from 0 to 8 in every stat. Team (one starter, Lv. 5),
  moves and AI unchanged.

## Route 102

### Route 102 trainers (`TRAINER_CALVIN_1`–`_5`, `TRAINER_RICK`, `TRAINER_TIANA`, `TRAINER_ALLEN`) — Modified (Implemented – Untested)

Lv. 5–6 (were Lv. 3–5, one or two Pokémon), IVs 5 (were 0), as a warm-up
before Wally (Lv. 7) in Petalburg City. Species from Route 102 and from
areas met later (Petalburg Woods, Deep Petalburg Woods, Rustboro Pond).
All entries now use AI "Basic Trainer" (were "Check Bad Move"); class,
sprite, music and the `Items:` lines (ignored) unchanged. Moves are
level-up moves at or below each level (level 1 moves included in the
rematches), so some early Pokémon have only two or three moves.

| Trainer | Pokémon | Level | Ability | Nature | Moves |
|---|---|---|---|---|---|
| Youngster Calvin | Lillipup | 5 | Vital Spirit | Adamant | Tackle, Leer, Work Up |
| | Poochyena | 6 | Quick Feet | Jolly | Tackle, Howl |
| Bug Catcher Rick | Spinarak | 5 | Swarm | Modest | Poison Sting, String Shot, Absorb |
| | Venipede | 6 | Poison Point | Impish | Poison Sting, Defense Curl, Rollout |
| Lass Tiana | Hoppip | 5 | Chlorophyll | Timid | Tackle, Tail Whip |
| | Marill | 6 | Thick Fat | Bold | Water Gun, Bubble Beam, Defense Curl, Rollout |
| Youngster Allen | Taillow | 5 | Guts | Jolly | Peck, Growl, Focus Energy |
| | Meowth | 6 | Technician | Jolly | Fake Out, Feint, Growl |

Map positions changed with the Route 102 map changes (Calvin (35, 8),
Rick (25, 12), Tiana (13, 6), Allen (25, 9)); see "Route 102" in
`world.md`.

Vanilla teams: Calvin Poochyena 5; Rick Wurmple 4 ×2; Tiana Zigzagoon 4,
Shroomish 4; Allen Zigzagoon 4, Taillow 3.

**Calvin's rematches** (`TRAINER_CALVIN_2`–`_5`, same map; rematches
only start after five badges, `OW_REMATCH_BADGE_COUNT`, and each stage
unlocks the next). Levels kept from vanilla (27–36), to be reviewed with
the Gym levels. Intimidate on Herdier, Stoutland and Mightyena (Adamant),
Guts on Swellow (Jolly).

| Entry | IVs | Team |
|---|---|---|
| `_2` | 12 | Herdier 26 (Play Rough, Bite, Retaliate, Work Up), Mightyena 27 (Crunch, Fire Fang, Assurance, Howl) |
| `_3` | 15 | Swellow 28 (Aerial Ace, Quick Attack, Pluck, Double Team), Herdier 28 (as `_2`), Mightyena 30 (Crunch, Fire Fang, Assurance, Scary Face) |
| `_4` | 18 | Swellow 31 (as `_3`), Stoutland 32 (Crunch, Play Rough, Retaliate, Work Up), Mightyena 33 (Crunch, Fire Fang, Thunder Fang, Assurance) |
| `_5` | 21 | Swellow 34 (Brave Bird, Aerial Ace, Quick Attack, Agility), Stoutland 35 (Crunch, Play Rough, Ice Fang, Work Up), Mightyena 36 (Crunch, Fire Fang, Thunder Fang, Taunt) |

Vanilla rematches: Mightyena 27; Swellow 28, Mightyena 30; Swellow 31,
Linoone 29, Mightyena 33; Swellow 34, Linoone 32, Mightyena 36.

## Petalburg City

### Wally (`TRAINER_WALLY_PETALBURG`) — Added (Implemented – Validated)

- **Map**: Petalburg City, west entrance (first visit, required battle;
  see "Petalburg City" in `world.md`).
- **Class / sprite**: Rival, Wally. Single battle, AI "Basic Trainer",
  no held items.
- **Team** (IVs 8 in every stat, no EVs; moves chosen by hand among
  those each species learns by level-up at or below its level):

| Pokémon | Level | Ability | Nature | Moves |
|---|---|---|---|---|
| Ralts | 7 | Synchronize | Modest | Confusion, Disarming Voice, Double Team, Growl |
| Swablu | 7 | Natural Cure | Hasty | Peck, Disarming Voice, Growl |

- Swablu has only three moves: at Lv. 7 it has learned no other move.
- New trainer entry for this battle, ID 855 (`TRAINERS_COUNT_EMERALD`
  855 → 856; 8 free trainer slots left before
  `MAX_TRAINERS_COUNT_EMERALD`, 864). Wally's other battles keep their
  own entries: Mauville City (`TRAINER_WALLY_MAUVILLE`) and Victory Road
  (`TRAINER_WALLY_VR_1`; `_VR_2` to `_VR_5` are the post-game battle and
  its rematches).
- For comparison: the Route 102 trainers are at Lv. 5–6 and the rival on
  Route 103 at Lv. 5.

### Petalburg Gym (`TRAINER_NORMAN_1` and the seven Gym trainers) — Modified (Implemented – Untested)

Norman is now the second Gym (see "Petalburg Gym" in `world.md`), right
after the Deep Petalburg Woods event (Shelly Lv. 22), so his Gym was
brought down from the vanilla fourth-Gym levels and every team was
widened. All seven trainers are Normal-type specialists (one per room,
all mandatory, in the order Randall, Mary, Parker, Alexia, George, Jody,
Berke; see "Sequential rooms" in `world.md`);
moves are level-up moves at or below each level, or TM moves. Class,
music, AI and the `Items:` lines (ignored) unchanged. Rematch entries
(`TRAINER_NORMAN_2`–`_5`) unchanged.

**Norman** (`TRAINER_NORMAN_1`): five Pokémon instead of four, IVs 24
(ace 28; vanilla 24/30). AI "Basic Trainer / Smart Switching / Ace
Pokemon" (unchanged).

| Pokémon | Level | Ability | Nature | Item | Moves |
|---|---|---|---|---|---|
| Tauros | 22 | Intimidate | Jolly | — | Horn Attack, Payback, Rock Tomb (TM), Work Up |
| Cinccino | 23 | Skill Link | Jolly | — | Tail Slap, Rock Blast, Bullet Seed, Encore |
| Linoone | 23 | Gluttony | Adamant | Sitrus Berry | Slash, Headbutt, Hone Claws, Seed Bomb (TM) |
| Munchlax | 24 | Thick Fat | Careful | Eviolite | Body Slam (TM), Bite, Stockpile, Swallow |
| Vigoroth (ace) | 25 | Vital Spirit | Adamant | Silk Scarf | Slash, Facade (TM), Shadow Claw (TM), Bulk Up (TM) |

- Vanilla team: Spinda 27, Vigoroth 27, Linoone 29, Slaking 31 (Sitrus
  Berry). Slaking was removed (approved): no Pokémon below its
  evolution level; Vigoroth is the ace instead. Munchlax (Snorlax line)
  is the bulky member; Cinccino (Shiny Stone evolution, no level) is
  a fast, frail attacker. Cinccino's moves are all level 1 moves.

**Gym trainers**: two Pokémon each instead of one, Lv. 20–21 (vanilla:
one Pokémon, Lv. 26), IVs 16 (vanilla 31), no held items except
George's Slakoth (Sitrus Berry, unchanged).

| Trainer (room) | Pokémon (level, ability: moves) | Vanilla |
|---|---|---|
| Randall (Speed) | Linoone 20: Slash, Headbutt, Fury Swipes, Sand Attack · Aipom 20: Fury Swipes, Astonish, Baton Pass, Sand Attack | Swellow 26 |
| Mary (Accuracy) | Pidgeotto 20, Keen Eye: Aerial Ace (TM), Quick Attack, Gust, Sand Attack · Furret 20, Keen Eye: Swift (TM), Fury Swipes, Quick Attack, Agility | Delcatty 26 |
| Parker (Confusion) | Spinda 20, Own Tempo: Psybeam, Hypnosis, Copycat, Tackle · Girafarig 21: Psybeam, Stomp, Assurance, Confusion | Spinda 26 |
| Alexia (Defense) | Lickitung 20: Rollout, Defense Curl, Supersonic, Wrap · Dunsparce 20, Serene Grace: Ancient Power, Glare, Rollout, Defense Curl | Wigglytuff 26 |
| George (Recovery) | Slakoth 20 @ Sitrus Berry: Slack Off, Headbutt, Yawn, Encore · Audino 21, Regenerator: Disarming Voice, Zen Headbutt, Play Nice, Baby-Doll Eyes | Slakoth 26 |
| Jody (Strength) | Herdier 20, Intimidate: Retaliate, Bite, Work Up, Rock Tomb (TM) · Diggersby 21, Cheek Pouch: Mud Shot, Double Kick, Quick Attack, Flail | Zangoose 26 |
| Berke (One-hit KO / critical hits) | Zangoose 21: Slash, Night Slash, Hone Claws, Quick Attack · Stantler 21, Intimidate: Take Down, Stomp, Hypnosis, Astonish | Vigoroth 26 |

- Diggersby uses Cheek Pouch, not its Hidden Ability Huge Power (too
  strong at this point); Jody has no Vigoroth so that it stays Norman's ace.

## Route 104

### Route 104 trainers (`TRAINER_CINDY_1`, `_3`–`_6`, `TRAINER_BILLY`, `TRAINER_DARIAN`) — Modified (Implemented – Untested)

Lv. 7–8, IVs 8 (were 0), between Wally (Lv. 7) and the Petalburg Woods
trainers (Lv. 7–9). Species from Route 104 and from areas met later
(Petalburg Woods, Rustboro Pond, Route 105 surfing).
All entries now use AI "Basic Trainer" (were "Check Bad Move"); class,
sprite, music and the `Items:` lines (ignored) unchanged. Moves are
level-up moves at or below each level (level 1 moves included in the
rematches), so some early Pokémon have only two or three moves.

| Trainer | Pokémon | Level | Ability | Nature | Moves |
|---|---|---|---|---|---|
| Lady Cindy | Ducklett | 7 | Keen Eye | Modest | Water Gun, Defog |
| | Zigzagoon @ Nugget | 8 | Pickup | Jolly | Tackle, Growl, Sand Attack, Tail Whip |
| Youngster Billy | Surskit | 7 | Swift Swim | Timid | Water Gun, Quick Attack |
| | Sewaddle | 8 | Swarm | Adamant | Tackle, String Shot, Bug Bite |
| Fisherman Darian | Krabby | 7 | Hyper Cutter | Adamant | Water Gun, Leer, Harden |
| | Skrelp | 8 | Poison Point | Modest | Tackle, Smokescreen, Acid |

Billy's map position changed with the Route 104 beach redesign: (30, 34),
facing left, sight 2 (see "Route 104" in `world.md`).

Vanilla teams: Cindy Zigzagoon 7 @ Nugget; Billy Zigzagoon 5, Seedot 7;
Darian Magikarp 9.

**Cindy's rematches** (`TRAINER_CINDY_3`–`_6`; there is no `_2`, the
rematch table uses `_1`, `_3`, `_4`, `_5`, `_6`). Same rules as Calvin's
rematches (five badges, levels kept from vanilla, 27–36). Swanna: Keen
Eye, Modest. Delcatty: Normalize (all its moves become Normal-type with
a 1.2× boost), Adamant. Linoone: Pickup, Adamant, always holding the
Nugget.

| Entry | IVs | Team |
|---|---|---|
| `_3` | 12 | Swanna 26 (Water Pulse, Aerial Ace, Aqua Ring, Feather Dance), Linoone 27 (Slash, Headbutt, Fury Swipes, Hone Claws) |
| `_4` | 15 | Swanna 29 (Air Slash, Water Pulse, Aqua Ring, Feather Dance), Delcatty 29 (Fake Out, Double-Edge, Sing, Charm), Linoone 30 (Slash, Take Down, Headbutt, Hone Claws) |
| `_5` | 18 | Swanna 32 (Air Slash, Water Pulse, Roost, Feather Dance), Delcatty 32 (as `_4`), Linoone 33 (Slash, Take Down, Hone Claws, Rest) |
| `_6` | 21 | Swanna 35, Delcatty 35, Linoone 36 (as `_5`) |

Vanilla rematches: Linoone @ Nugget only, Lv. 27, 30, 33 and 36.

## Petalburg Woods

### Team Aqua Grunt (`TRAINER_GRUNT_PETALBURG_WOODS_2`) — Added (Implemented – Untested)

- **Map**: Petalburg Woods, at the Deep Petalburg Woods opening (x 45,
  y 14, facing west, sight 4), visible from Mr. Stone's request
  (`FLAG_HIDE_PETALBURG_WOODS_DEEP_GRUNT`). After losing he runs into
  the opening and disappears (see `world.md`).
- **Entry**: reuses the unused vanilla entry `TRAINER_GRUNT_UNUSED`
  (ID 568, renamed), so no new trainer slot is used. Its old team
  (female Team Magma grunt with Wailmer and Zubat, Lv. 31) was replaced.
- **Class / sprite**: Team Aqua, Aqua Grunt M, Aqua music. Single
  battle, AI "Basic Trainer" (was "Check Bad Move"), no held items.
- **Team** (moves chosen by hand, level-up moves at or below the level;
  Poochyena replaced by Corphish when the Team Aqua species lines were
  applied, see `roadmap.md`):

| Pokémon | Level | IVs | Ability | Nature | Moves |
|---|---|---|---|---|---|
| Corphish | 18 | 8 in every stat | Hyper Cutter | Adamant | Knock Off, Bubble Beam, Taunt, Harden |
| Carvanha | 18 | 8 in every stat | Rough Skin | Adamant | Bite, Aqua Jet, Poison Fang, Scary Face |

- **Levels raised** to 18 (were 13; Corphish: Bubble Beam, Taunt, Water
  Gun, Harden · Carvanha: Aqua Jet, Poison Fang, Scary Face, Focus
  Energy): he stands in the south-east area of the woods, reached only
  with Cut (Stone Badge), so he is met after Roxanne and the rival, like
  Picnicker Hazel. New moves: Knock Off (Corphish, level 16) and Bite
  (Carvanha, level 16). The Deep Petalburg Woods Grunts (Lv. 17–19) and
  Shelly (Lv. 22) are unchanged.

- For comparison (when the team was set): Roxanne's Geodude is Lv. 15 (was 12); the Grunt of the Devon
  researcher scene has Tentacool 8 and Carvanha 9.
- Previous team: Poochyena 13 (Quick Feet, Adamant; Bite, Tackle, Howl,
  Sand Attack) and the same Carvanha.

### Hiker Eldon (`TRAINER_ELDON`) — Added (Implemented – Untested)

- **Map**: Petalburg Woods, x 17, y 9, next to the cuttable trees
  (x 19, y 10–11), facing west, sight 5. This is the former Cut hint
  Hiker (an NPC), now a trainer. Facing west he watches row 9 between
  x 12 and x 16, which a player coming south from the north exit
  (x 14–15, y 5) has to cross.
- **Entry**: reuses the unused vanilla entry `TRAINER_DUDLEY` (ID 173,
  renamed to `TRAINER_ELDON`), so no new trainer slot is used. Its old
  team (Swimmer M with Tentacool, Wingull and Tentacruel, Lv. 33) was
  replaced.
- **Class / sprite**: Hiker, Hiker music. Single battle, AI "Basic
  Trainer", no held items.
- **Team** — Modified: Rock-type, fitting a Hiker (was Wurmple 7 and
  Combee 8, IVs 0, default moves). Dwebble is found by smashing rocks in
  Petalburg Woods. Mud-Slap is a TM move (Geodude learns no Rock or
  Ground move by level-up at Lv. 8); the other moves are level-up moves.

| Pokémon | Level | IVs | Ability | Nature | Moves |
|---|---|---|---|---|---|
| Dwebble | 7 | 8 in every stat | Sturdy | Impish | Fury Cutter, Sand Attack, Withdraw |
| Geodude | 8 | 8 in every stat | Sturdy | Adamant | Tackle, Defense Curl, Rock Polish, Mud-Slap |

- **After the battle**: right after winning, and whenever the player
  talks to him later, he says that Pokémon can cut the small trees and
  that the Cutter in Rustboro City gives HM Cut.
- For comparison: Bug Catcher Lyle (Lv. 7–8) and Bug Catcher James
  (Lv. 8), see below.

### Picnicker Hazel (`TRAINER_HAZEL`) and Twins Tia & Nia (`TRAINER_TIA_AND_NIA`) — Added (Implemented – Untested)

- **Entries**: reuse the unused entries `TRAINER_BRENDAN_PLACEHOLDER`
  (ID 853, now `TRAINER_HAZEL`) and `TRAINER_MAY_PLACEHOLDER` (ID 854,
  now `TRAINER_TIA_AND_NIA`), which no script referenced, so no new
  trainer slot is used.
- **Picnicker Hazel**: Petalburg Woods, x 32, y 29, facing east,
  sight 3; on the only path between the south-east entrance and the
  Deep Petalburg Woods opening. Picnicker sprite, Girl encounter music,
  single battle, AI "Basic Trainer" (was "Check Bad Move"), no held
  items.

| Pokémon | Level | Ability | IVs | Moves |
|---|---|---|---|---|
| Oddish | 17 | Chlorophyll | 10 in every stat | Mega Drain, Acid, Stun Spore, Poison Powder |
| Skitty | 18 | Cute Charm | 10 in every stat | Fake Out, Disarming Voice, Fury Swipes, Sing |

- **Hazel's levels raised** (were Oddish 8, Skitty 9: Absorb, Acid,
  Sweet Scent, Growth · Fake Out, Tackle, Sing, Tail Whip): her area
  (the south-east part of the woods, with the Deep Petalburg Woods
  opening) is only reached with Cut, which needs the Stone Badge, so the
  player meets her after Roxanne (Lv. 15–18) and the Rustboro rival
  (Lv. 16–18). Moves updated to level-up moves at or below the new
  levels (Oddish: Mega Drain 12, Poison Powder 14, Stun Spore 16;
  Skitty: Disarming Voice 13, Fury Swipes 16).

- **Twins Tia & Nia**: Petalburg Woods, x 12 and x 13, y 24 (two
  `OBJ_EVENT_GFX_TWIN` objects sharing one script), both facing south,
  sight 3; on every path from the south-west entrance to the north
  exit. Twins sprite and music, double battle, AI "Basic Trainer" (was
  "Check Bad Move"), no held items. Four Pokémon (Volbeat and Illumise
  added, one more for each twin; another matching pair).
- **Twins rebalanced (2026-12-11)**: the battle was too hard in testing
  (paralysis from Nuzzle, Thunder Wave and two Sparks on the first turn,
  Helping Hand boosting Spark, Volbeat's Double Team). Plusle and Minun
  Lv. 8 → 7 with a neutral nature, Illumise Lv. 8 → 7, IVs 10 → 8 (the
  Petalburg Woods value). Only Plusle has Spark and only Minun
  paralyzes (Nuzzle); Thunder Wave and Double Team removed. Volbeat stays
  Lv. 8 to keep Confuse Ray. Plus and Minus only boost special moves,
  and none of their moves are special, so the abilities have no effect
  here. AI unchanged.

| Pokémon | Level | Ability | IVs | Nature | Moves |
|---|---|---|---|---|---|
| Plusle | 7 | Plus | 8 in every stat | Hardy | Spark, Quick Attack, Growl, Helping Hand |
| Minun | 7 | Minus | 8 in every stat | Hardy | Nuzzle, Quick Attack, Play Nice, Helping Hand |
| Volbeat | 8 | Swarm | 8 in every stat | Bold | Tackle, Confuse Ray |
| Illumise | 7 | Tinted Lens | 8 in every stat | Calm | Tackle, Play Nice, Sweet Scent |

Previous team (until 2026-12-11): Plusle Lv. 8 (Spark, Nuzzle, Helping
Hand, Quick Attack; no nature set), Minun Lv. 8 (Spark, Thunder Wave,
Helping Hand, Quick Attack; no nature set), Volbeat Lv. 8 (Tackle,
Double Team, Confuse Ray), Illumise Lv. 8 (Tackle, Play Nice, Sweet
Scent), all with IVs 10.

- Species come from the surrounding areas: Oddish (Route 104, Rustboro
  Pond), Skitty (Rustboro Pond), Plusle and Minun (Route 101); Volbeat
  and Illumise are not found in the wild nearby.
- All moves are level-up moves at or below the Pokémon's level
  (Hazel's Oddish and Skitty: see above; Plusle and Minun: Nuzzle 1,
  Quick Attack 1, Play Nice 1, Growl 1, Helping Hand 4, Spark 7;
  Volbeat: Tackle 1, Confuse Ray 8; Illumise: Tackle 1, Play Nice 1,
  Sweet Scent 5).
- Tia & Nia's levels sit between the other Petalburg Woods trainers
  (Lv. 7–9) and Roxanne (Lv. 12–13 when they were set; her team is now
  Lv. 15–18); Hazel comes after Roxanne (see above). Not registered for
  Match Call, no rematches.

### Vanilla Petalburg Woods trainers (`TRAINER_LYLE`, `TRAINER_JAMES_1`–`_5`, `TRAINER_GRUNT_PETALBURG_WOODS`) — Modified (Implemented – Untested)

Lv. 7–9 (were Lv. 3–9), IVs 8 (were 0), AI "Basic Trainer" (was "Check
Bad Move"). Moves are level-up moves at or below each level (level 1
moves included in the rematches).

| Trainer | Pokémon | Level | Ability | Nature | Moves |
|---|---|---|---|---|---|
| Bug Catcher Lyle | Caterpie | 7 | Shield Dust | Adamant | Tackle, String Shot |
| | Weedle | 7 | Shield Dust | Adamant | Poison Sting, String Shot |
| | Wurmple | 8 | Shield Dust | Adamant | Tackle, Poison Sting, String Shot |
| Bug Catcher James | Nincada | 8 | Compound Eyes | Adamant | Scratch, Sand Attack, Harden |
| | Wurmple | 8 | Shield Dust | Adamant | Tackle, Poison Sting, String Shot |
| Team Aqua Grunt (Devon researcher scene) | Tentacool | 8 | Clear Body | Modest | Poison Sting, Water Gun, Acid, Wrap |
| | Carvanha | 9 | Rough Skin | Adamant | Aqua Jet, Poison Fang, Leer, Focus Energy |

Vanilla teams: Lyle Wurmple 3 ×4; James Nincada 6 ×2; Grunt Poochyena 9.
The Grunt's Poochyena 8 was replaced by Tentacool 8 when the Team Aqua
species lines were applied.
Weedle is not found in the wild nearby (Beedrill is, in Deep Petalburg
Woods).

**James's rematches** (rematches start after five badges, levels kept
from vanilla). Dustox: Shield Dust, Bold. Ninjask: Speed Boost, Jolly.
Masquerain: Intimidate, Modest. Shedinja: Wonder Guard, Adamant.

| Entry | IVs | Team |
|---|---|---|
| `_2` | 12 | Dustox 26 (Psybeam, Venoshock, Moonlight, Poison Powder), Ninjask 27 (Aerial Ace, Fury Cutter, Dig, Double Team) |
| `_3` | 15 | Masquerain 28 (Air Cutter, Water Gun, Stun Spore, Scary Face), Dustox 29 (Psybeam, Venoshock, Moonlight, Light Screen), Ninjask 29 (Bug Bite, Aerial Ace, Dig, Double Team) |
| `_4` | 18 | As `_3`, Lv. 31, 31 and 32 |
| `_5` | 21 | Masquerain 33 (Air Slash, Stun Spore, Scary Face, Quick Attack), Dustox 33 (Psybeam, Venoshock, Toxic, Moonlight), Shedinja 32 (Shadow Sneak, Shadow Claw, Confuse Ray, Grudge), Ninjask 34 (as `_3`) |

Vanilla rematches: Ninjask 27; Dustox 29, Ninjask 29; Surskit 31, Dustox
31, Ninjask 31; Surskit 33, Ninjask 33, Dustox 33, Ninjask 33.

## Deep Petalburg Woods

Event and positions in `world.md` ("Deep Petalburg Woods event"). New
entries `TRAINER_GRUNT_DEEP_PETALBURG_WOODS_1`–`_5` and
`TRAINER_SHELLY_DEEP_PETALBURG_WOODS` (IDs 856–861;
`TRAINERS_COUNT_EMERALD` became 862; Bug Catchers Liam and Rory
later took IDs 862–863, so it is now 864, equal to
`MAX_TRAINERS_COUNT_EMERALD`). The vanilla Matt and Shelly entries
are unchanged. Matt has no battle here: Norman battles him (simulated, not fought).

Levels are deliberately above the next vanilla Gym (Brawly's ace is
Lv. 19): the project raises the mid-game level curve with more battles.
Planned (after in-game testing): add more trainer battles before this
event (number and places not yet decided) so that reaching these levels
does not need grinding.
No Pokémon is below its normal evolution level. The Grunt and Shelly
teams follow the agreed Team Aqua species lines (see `roadmap.md`):
Zubat, Poochyena, Purrloin, Krabby and Lombre were replaced.

### Team Aqua Grunts (`TRAINER_GRUNT_DEEP_PETALBURG_WOODS_1`–`_5`) — Added (Implemented – Untested)

Team Aqua class, Aqua Grunt M/F sprites, Aqua music, single battles,
AI "Basic Trainer" (was "Check Bad Move"), IVs 8 in every stat, no held
items. Abilities and natures are set on the Pokémon that were replaced
by the Team Aqua species lines (Grunts 1, 3, 4 and 5); Grunt 2's team
keeps no abilities or natures (only its AI changed). Moves are level-up
moves at or below each level.

| Grunt | Where | Pokémon (level, ability, nature: moves) |
|---|---|---|
| 1 (M) | Required, first | Qwilfish 17, Poison Point, Adamant: Fell Stinger, Poison Sting, Water Gun, Harden · Staryu 17, Natural Cure, Modest: Water Gun, Confuse Ray, Rapid Spin, Harden |
| 2 (F) | Required, second | Wingull 17: Wing Attack, Water Gun, Quick Attack, Supersonic · Carvanha 18: Bite, Poison Fang, Aqua Jet, Scary Face (unchanged) |
| 3 (M) | Required, pond entrance | Tentacool 18, Clear Body, Modest: Water Pulse, Acid, Wrap, Supersonic · Chinchou 18, Volt Absorb, Modest: Bubble Beam, Confuse Ray, Thunder Wave, Supersonic · Remoraid 18, Hustle, Modest: Water Pulse, Psybeam, Aurora Beam, Focus Energy |
| 4 (F) | Dead end (Silver Powder) | Slowpoke 19, Oblivious, Bold: Water Pulse, Confusion, Yawn, Disable · Corphish 19, Hyper Cutter, Adamant: Knock Off, Bubble Beam, Taunt, Harden |
| 5 (M) | Dead end (Super Potion) | Seel 19, Thick Fat, Calm: Icy Wind, Ice Shard, Headbutt, Encore · Mantyke 19, Water Absorb, Modest: Water Pulse, Wing Attack, Supersonic, Water Gun |

Previous teams: Grunt 1 Zubat 17, Poochyena 17; Grunt 3 Tentacool 18,
Zubat 18, Poochyena 18; Grunt 4 Purrloin 19 (Fake Out, Fury Swipes,
Torment, Sand Attack), Corphish 19; Grunt 5 Krabby 19 (Metal Claw, Mud
Shot, Water Gun, Protect), Zubat 19. AI was "Check Bad Move".

### Shelly (`TRAINER_SHELLY_DEEP_PETALBURG_WOODS`) — Added (Implemented – Untested)

Single battle, started right after the scene with no heal (Norman battles Matt meanwhile; see `world.md`). Aqua Admin
class, Aqua Admin F sprite, Aqua music, AI "Basic Trainer", IVs 20 in
every stat. Her team plays in rain (Rain Dance is a TM move; trainers
may use TM moves).

| Pokémon | Level | Ability | Nature | Item | Moves |
|---|---|---|---|---|---|
| Wingull | 22 | Hydration | Modest | Damp Rock | Rain Dance (TM), Water Pulse, Wing Attack, Supersonic |
| Carvanha | 22 | Speed Boost (Hidden) | Adamant | — | Bite, Ice Fang, Poison Fang, Aqua Jet |
| Mantyke | 22 | Swift Swim | Modest | Oran Berry | Water Pulse, Wing Attack, Agility, Supersonic |

Mantyke replaced Lombre (Swift Swim, Modest, Oran Berry; Fake Out, Mega
Drain, Water Gun, Knock Off) because Lombre is not in the Team Aqua
species lines; Mantyke keeps the Swift Swim rain partner role.

### Bug Catchers Liam and Rory (`TRAINER_LIAM`, `TRAINER_RORY`) — Added (Implemented – Untested)

- **Map**: Deep Petalburg Woods, by the pond, only after the event
  (from the next visit after Shelly is beaten; see `world.md`). Liam at
  x 33, y 20 (Matt's old spot), facing east, sight 2; Rory at x 37,
  y 24, facing west, sight 2 (over the east path to the pond).
- **Entries**: new IDs 862 (`TRAINER_LIAM`) and 863 (`TRAINER_RORY`),
  the last two free slots below the old maximum (864; no unused vanilla
  entry was left either). The maximum was raised to 896 afterwards (see
  "Trainer slots" under "Global Trainer Rules").
- **Class / sprite**: Bug Catcher, "Male" encounter music. Single
  battles, AI "Check Bad Move", IVs 8 in every stat (as the Grunts), no
  natures, abilities or held items set. Levels 18–20, at the Grunts'
  level. Moves are the default level-up moves.

| Trainer | Pokémon (level: default moves) |
|---|---|
| Liam | Dustox 18: Bug Bite, Confusion, Poison Powder, Moonlight · Nincada 19: Scratch, Harden, False Swipe, Mud-Slap · Volbeat 19: Confuse Ray, Quick Attack, Struggle Bug, Moonlight |
| Rory | Beautifly 19: Bug Bite, Absorb, Stun Spore, Morning Sun · Surskit 19: Quick Attack, Sweet Scent, Soak, Bubble Beam · Paras 20: Stun Spore, Poison Powder, Absorb, Fury Cutter |

Default moves were read from the Generation IX level-up learnsets
(`P_LVL_UP_LEARNSETS` = `GEN_LATEST`); not yet checked in game.

## Rustboro Pond

Map positions: "Rustboro Pond" in `world.md`. All trainers here use AI
"Basic Trainer" (were "Check Bad Move").

### Vanilla trainers moved from Route 104 (`TRAINER_HALEY_1`–`_5`, `TRAINER_WINSTON_1`–`_5`, `TRAINER_GINA_AND_MIA_1`, `TRAINER_IVAN`) — Modified (Implemented – Untested)

Lv. 9–10 (were Lv. 5–7), IVs 10 (were 0), as Barrett and Ivy & Owen.
Moves are level-up moves at or below each level (level 1 moves included
in the rematches).

| Trainer | Pokémon | Level | Ability | Nature | Moves |
|---|---|---|---|---|---|
| Lass Haley | Lotad | 9 | Swift Swim | Modest | Water Gun, Absorb, Astonish, Growl |
| | Shroomish | 10 | Effect Spore | Careful | Tackle, Absorb, Stun Spore, Leech Seed |
| Rich Boy Winston | Meowth | 9 | Technician | Jolly | Fake Out, Feint, Scratch, Growl |
| | Ponyta @ Nugget | 10 | Flash Fire | Jolly | Ember, Tackle, Tail Whip, Growl |
| Twins Gina & Mia (double) | Lotad | 9 | Own Tempo | Modest | Water Gun, Absorb, Mist, Astonish |
| | Surskit | 9 | Swift Swim | Timid | Water Gun, Quick Attack, Sweet Scent |
| Fisherman Ivan | Poliwag | 9 | Water Absorb | Modest | Water Gun, Hypnosis, Pound |
| | Finneon | 10 | Swift Swim | Timid | Water Gun, Pound |

Vanilla teams: Haley Lotad 6, Shroomish 6; Winston Zigzagoon 7 @ Nugget;
Gina & Mia Seedot 6, Lotad 6; Ivan Magikarp 5, 6, 7.

**Rematches** (start after five badges, levels kept from vanilla, IVs
12, 15, 18 and 21). Haley: Lombre and Ludicolo Swift Swim, Modest;
Breloom Technician, Adamant; Swellow Guts, Jolly. Winston: Persian
Technician, Jolly; Furfrou Fur Coat, Adamant; Rapidash Flash Fire,
Jolly, holding the Nugget.

| Entry | Haley | Winston |
|---|---|---|
| `_2` | Lombre 26 (Bubble Beam, Mega Drain, Fake Out, Knock Off), Breloom 27 (Mach Punch, Headbutt, Stun Spore, Mega Drain) | Persian 26 (Fake Out, Bite, Pay Day, Assurance), Rapidash 27 (Flame Wheel, Flame Charge, Smart Strike, Agility) |
| `_3` | Swellow 28 (Aerial Ace, Quick Attack, Pluck, Double Team), Lombre 29 (as `_2`), Breloom 30 (Force Palm, Mach Punch, Stun Spore, Mega Drain) | Persian 29 (as `_2`), Furfrou 29 (Headbutt, Bite, Baby-Doll Eyes, Tail Whip), Rapidash 30 (Flame Wheel, Stomp, Smart Strike, Agility) |
| `_4` | Swellow 31 (as `_3`), Ludicolo 32 (Bubble Beam, Energy Ball, Fake Out, Rain Dance), Breloom 33 (as `_3`) | Persian 32 (Fake Out, Fury Swipes, Bite, Taunt), Furfrou 32 (Retaliate, Headbutt, Bite, Baby-Doll Eyes), Rapidash 33 (as `_3`) |
| `_5` | Swellow 34 (Brave Bird, Aerial Ace, Quick Attack, Agility), Ludicolo 34 (as `_4`), Breloom 35 (Mach Punch, Force Palm, Spore, Mega Drain) | Persian 35 (as `_4`), Furfrou 35 (Take Down, Retaliate, Bite, Baby-Doll Eyes), Rapidash 36 (as `_3`) |

Vanilla rematches: Haley Lombre and Shroomish/Breloom Lv. 26–32, plus
Swellow at Lv. 34; Winston Linoone @ Nugget only, Lv. 27, 30, 33, 36.

### Fisherman Barrett and Young Couple Ivy & Owen — Added (Implemented – Untested)

- **Entries**: reuse the last two vanilla entries that nothing
  referenced, renamed: `TRAINER_AMY_AND_LIV_3` (ID 485) →
  `TRAINER_BARRETT`, `TRAINER_GINA_AND_MIA_2` (ID 486) →
  `TRAINER_IVY_AND_OWEN`. Their old teams (Twins: Plusle and Minun
  Lv. 9; Duskull and Shroomish Lv. 10) were replaced. No new trainer
  slot is used.
- AI "Basic Trainer" (was "Check Bad Move"), IVs 10 in every stat, no
  held items, no natures set. Moves are level-up moves at or below each
  level.
- Levels sit between the Petalburg Woods trainers (Lv. 7–9) and the
  Rustboro Gym trainers (Lv. 10–12 when they were set; now Lv. 13–15).

| Trainer | Class / battle | Pokémon (level, ability: moves) |
|---|---|---|
| Barrett (`TRAINER_BARRETT`) | Fisherman (Hiker music), single | Barboach 9, Oblivious: Water Gun, Mud-Slap, Rest, Snore · Goldeen 10, Swift Swim: Water Pulse, Supersonic, Peck, Tail Whip |
| Ivy & Owen (`TRAINER_IVY_AND_OWEN`) | Young Couple (Girl music), double | Hoppip 10, Chlorophyll: Fairy Wind, Absorb, Stun Spore, Poison Powder · Exeggcute 10, Chlorophyll: Hypnosis, Leech Seed, Reflect, Absorb |

- Ivy & Owen: a status pair. Hoppip paralyzes or poisons, Exeggcute puts
  a target to sleep, sets Leech Seed and Reflect. Exeggcute knows every
  move it learns by Lv. 10 (four in all). Chlorophyll has no effect
  without sun; it is the default ability of both.
- Ivy & Owen's lines: the pond is their favorite date spot (Owen asked
  Ivy out there; they walk around the pond and stop by the flower shop).
  Barrett mentions Ivan after the battle.

## Rustboro City

### Roxanne, Rustboro Gym (`TRAINER_ROXANNE_1`) — Modified (Implemented – Untested)

- First Gym battle. Class, music and reward unchanged; AI as in "AI
  levels" above. Her `Items:` line (2 Potions) is still ignored (no trainer
  bag items). Rematch entries (`TRAINER_ROXANNE_2`–`_5`) unchanged.
- Now four Pokémon instead of three: one of the two Geodude was
  replaced by Cranidos and Dwebble was added. IVs raised from 12 to 16
  (Geodude, Dwebble, Cranidos) and from 24 to 28 (Nosepass). Rock Tomb
  is a TM move (TM39, her own reward).
- **Levels raised by 3** after in-game testing (the player reached her
  overleveled, see "Roxanne's Level Check" in `roadmap.md`): Lv. 15–18,
  were 12–15. Moves unchanged (still level-up moves at or below each
  level, plus the TM).

| Pokémon | Level | Ability | Nature | Item | Moves | Vanilla |
|---|---|---|---|---|---|---|
| Geodude | 15 | (default) | (default) | — | Tackle, Defense Curl, Rock Throw, Rock Tomb | Unchanged except IVs |
| Dwebble | 16 | Sturdy | Impish | — | Smack Down, Bug Bite, Withdraw, Sand Attack | Added |
| Cranidos | 16 | Mold Breaker | Adamant | — | Headbutt, Rock Tomb (TM), Rock Smash, Focus Energy | Replaces the second Geodude (Lv. 12) |
| Nosepass | 18 | (default) | (default) | Oran Berry | Block, Harden, Tackle, Rock Tomb | Unchanged except IVs |

### Rustboro Gym trainers — Modified, Added (Implemented – Untested)

- The three vanilla trainers only had Geodude (five in all). Their teams
  were replaced and two trainers were added, so the Gym now has five
  trainers before Roxanne. Only partly or fully Rock-type species are
  used; the two new trainers reuse species of the other three. Moves
  are level-up moves at or below each level. AI "Check Bad Move" (the
  regular-trainer level), no held items, no natures set.
- **New entries** reuse vanilla entries that nothing referenced, renamed:
  `TRAINER_CINDY_2` (ID 117) → `TRAINER_JADE`, `TRAINER_LUCAS_2`
  (ID 633) → `TRAINER_SLATE`. No new trainer slot is used.
- Map positions: `RustboroCity_Gym` (see `world.md`).
- **Levels raised by 3** with Roxanne's: Lv. 13–15, were 10–12. Moves
  unchanged.

| Trainer | Class | Position (facing, sight) | Pokémon (level, ability: moves) | Vanilla team |
|---|---|---|---|---|
| Josh (`TRAINER_JOSH`) | Youngster | (4, 14) (right, 2) | Roggenrola 13, Sturdy: Tackle, Stealth Rock, Harden, Sand Attack · Bonsly 13, Sturdy: Rock Throw, Flail, Fake Tears, Copycat (IVs 12) | Geodude 10 |
| Tommy (`TRAINER_TOMMY`) | Youngster | (8, 8) (left, 3) | Binacle 13, Tough Claws: Water Gun, Mud-Slap, Scratch, Withdraw · Geodude 14, Sturdy: Rollout, Defense Curl, Rock Polish, Tackle (IVs 13) | Geodude 8, Geodude 8 |
| Marc (`TRAINER_MARC`) | Hiker | (6, 13) (left, 3) | Onix 14, Sturdy: Smack Down, Rock Throw, Bind, Harden · Rhyhorn 14, Rock Head: Smack Down, Bulldoze, Tail Whip, Tackle (IVs 14) | Geodude 8, Geodude 8 |
| Jade (`TRAINER_JADE`) — Added | Picnicker | (8, 14) (left, 3) | Bonsly 14, Sturdy (moves as Josh's) · Binacle 14, Tough Claws (moves as Tommy's) (IVs 13) | — |
| Slate (`TRAINER_SLATE`) — Added | Ruin Maniac (Hiker sprite) | (2, 8) (right, 3) | Rhyhorn 15, Rock Head (moves as Marc's) · Roggenrola 15, Sturdy: Tackle, Mud-Slap, Stealth Rock, Harden (IVs 14) | — |

- Roggenrola learns no Rock-type attack by level 12 (when its moves were chosen) in its current
  learnset; it was kept for Sturdy and Stealth Rock.
- Since the layout redesign (see "Gym (`RustboroCity_Gym`)" in
  `world.md`) all five trainers are required. With at least two usable
  Pokémon, Josh and Jade are fought together as a double battle, and so
  are Slate and Tommy, because each pair spots the player at the same
  time; with one usable Pokémon, they battle one at a time.

### Rival (`TRAINER_MAY_RUSTBORO_*`, `TRAINER_BRENDAN_RUSTBORO_*`) — Modified (Implemented – Untested)

- Now a required battle (see "Rival battle, south exit" in `world.md`).
- All six versions have three Pokémon instead of two, IVs 8 in every
  stat (were 3 and 6), moves set by hand from the moves each species
  learns by level-up at or below its level. Class, music and AI
  unchanged. The entries are named after the player's starter; May and
  Brendan use the same teams.
- The rival's starter is now evolved at Lv. 16 (its normal evolution
  level). Combusken's Flamethrower and Grovyle's Energy Ball are
  level 1 moves in their current learnsets (`gen_9.h`), so they are
  legal at Lv. 16.
- **Levels raised to match Roxanne** (after her Gym went up by 3,
  Lv. 15–18): the two support Pokémon are Lv. 16 (were 15) and the
  starter Lv. 18 (was 16). Moves unchanged.

| Player's starter | Pokémon (level: moves) | Vanilla team |
|---|---|---|
| Treecko | Wingull 16: Wing Attack, Water Gun, Quick Attack, Supersonic · Lotad 16: Mega Drain, Water Gun, Astonish, Growl · Combusken 18: Double Kick, Flamethrower, Quick Attack, Sand Attack | Lotad 13, Torchic 15 |
| Torchic | Wingull 16 (as above) · Slugma 16: Ember, Rock Throw, Yawn, Harden · Marshtomp 18: Mud Shot, Water Gun, Rock Throw, Protect | May: Torkoal 13, Mudkip 15; Brendan: Slugma 13, Mudkip 15 |
| Mudkip | Wingull 16 (as above) · Slugma 16 (as above) · Grovyle 18: Energy Ball, Fury Cutter, Quick Attack, Detect | Wingull 13, Treecko 15 |

### Tucker, Scott's challenge (`TRAINER_TUCKER_RUSTBORO_1`–`_3`) — Added (Implemented – Untested)

- **Map**: Rustboro City, south exit (see "Scott's Battle Dome
  challenge" in `world.md`). Three battles in a row; a loss does not
  white out and the battle can be retried.
- **Entries**: reuse three vanilla entries that nothing referenced,
  renamed: `TRAINER_KAYLEE` (ID 462) → `TRAINER_TUCKER_RUSTBORO_1`,
  `TRAINER_TERRY` (ID 581) → `_2`, `TRAINER_MIKE_1` (ID 634) → `_3`. Their
  old teams were replaced; no new trainer slot is used (still two free
  slots). The vanilla `TRAINER_TUCKER` (Battle Frontier) is unchanged.
- **Class / sprite**: Dome Ace, Dome Ace Tucker (Frontier Brain battle
  music, from the class). Single battles, AI "Basic Trainer", IVs 12 in
  every stat, no held items. Tucker is "scouting", so these are not his
  Battle Frontier Pokémon.
- Low Sweep and Bulk Up on Tyrogue are TM moves.

| Battle | Pokémon | Level | Ability | Nature | Moves |
|---|---|---|---|---|---|
| 1 | Clauncher | 15 | Mega Launcher | Adamant | Vise Grip, Aqua Jet, Water Gun, Flail |
| 1 | Quilava | 15 | Blaze | Modest | Ember, Quick Attack, Smokescreen, Leer |
| 2 | Tynamo | 16 | Levitate | Modest | Spark, Charge Beam, Thunder Wave, Tackle |
| 2 | Diglett | 16 | Arena Trap | Jolly | Bulldoze, Mud-Slap, Astonish, Sand Attack |
| 3 | Seviper | 17 | Shed Skin | Adamant | Poison Tail, Bite, Wrap, Screech |
| 3 | Tyrogue | 17 | Guts | Adamant | Fake Out, Low Sweep (TM), Bulk Up (TM), Tackle |

### Spenser, Scott's Battle Palace challenge (`TRAINER_SPENSER_RUSTBORO`) — Added (Implemented – Untested)

- **Map**: Rustboro City, north exit, after Norman's Gym (see "Scott's
  Battle Palace challenge" in `world.md`). One battle; a loss does not
  white out and the battle can be retried. The player chooses three
  Pokémon, and every Pokémon picks its own moves by Nature (Battle
  Palace style battle, see `gameplay.md`).
- **Entry**: new ID 866 (`TRAINERS_COUNT_EMERALD` 867). The vanilla
  `TRAINER_SPENSER` (Battle Frontier) is unchanged.
- **Class / sprite**: Palace Maven, Palace Maven Spenser. Single battle,
  AI "Basic Trainer" (in this battle the Nature decides the move group;
  the AI only picks among the moves of that group), IVs 12 in every
  stat, no held items. Levels at Norman's (Lv. 22–25), because the
  battle is partly luck. Spenser is "scouting", so these are not his
  Battle Frontier Pokémon (Crobat, Slaking, Lapras); Golbat previews his
  Crobat. Moves are level-up moves at or below each level, except
  Delibird's Protect (TM): at Lv. 23 Delibird only knows Present by
  level-up, so it has two moves.

| Pokémon | Level | Ability | Nature | Moves |
|---|---|---|---|---|
| Golbat | 22 | Inner Focus | Jolly | Poison Fang, Astonish, Supersonic, Screech |
| Delibird | 23 | Vital Spirit | Hasty | Present, Protect (TM) |
| Durant | 25 | Swarm | Jolly | Metal Claw, Bug Bite, Bite, Agility |

Truant (Durant's Hidden Ability) is avoided.

## Route 116 and Rusturf Tunnel

Event in `world.md` ("Team Aqua robbery before the Gym"). All three
Grunts: Team Aqua class, Aqua music, single battles, AI "Basic Trainer"
(was "Check Bad Move"), IVs 8 in every stat, no held items; abilities,
natures and moves chosen by hand (level-up moves at or below each
level). Levels were set between the Rustboro Gym trainers (then
Lv. 10–12, now 13–15) and Roxanne, who now comes after them. Species are provisional (Team Aqua
roster still to be defined).

### Route 116 trainers (`TRAINER_JOEY`, `TRAINER_JOSE`, `TRAINER_JERRY_1`–`_5`, `TRAINER_KAREN_1`–`_5`, `TRAINER_JANICE`, `TRAINER_CLARK`, `TRAINER_DEVAN`, `TRAINER_JOHNSON`, `TRAINER_DAWSON`, `TRAINER_SARAH`) — Modified (Implemented – Untested)

Route 116 now comes before Roxanne (in vanilla, after her). Lv. 12–13
(were Lv. 8–9 in vanilla, one or two Pokémon; first set to 10–11, then
raised by 2 so they sit above the Route 116 wild Pokémon, Lv. 8–11, and
below the Rustboro Gym, Lv. 13–15), IVs 10 (were 0–6), AI "Basic
Trainer" (was "Check Bad Move"). Species from Route 116, Rusturf Tunnel
and nearby areas (Petalburg Woods, Rustboro Pond, Route 104), plus a few
not found in the wild nearby (Machop, Drilbur, Jigglypuff, Snubbull,
Eevee, Spritzee, Swirlix, Swablu, Ralts; Beautifly evolves from the
Petalburg Woods Silcoon). Moves are
level-up moves at or below each level (level 1 moves included).

| Trainer | Pokémon | Level | Ability | Nature | Moves |
|---|---|---|---|---|---|
| Youngster Joey | Machop | 12 | Guts | Adamant | Low Kick, Revenge, Low Sweep, Focus Energy |
| | Pidgey | 13 | Keen Eye | Jolly | Gust, Quick Attack, Tackle, Sand Attack |
| Bug Catcher Jose | Combee | 12 | Hustle | Adamant | Bug Bite, Gust, Struggle Bug, Sweet Scent |
| | Beautifly | 13 | Swarm | Modest | Gust, Bug Bite, Poison Sting, Absorb |
| School Kid Jerry | Ralts | 12 | Synchronize | Modest | Confusion, Disarming Voice, Hypnosis, Draining Kiss |
| | Oddish | 13 | Chlorophyll | Modest | Mega Drain, Acid, Sweet Scent, Growth |
| School Kid Karen | Whismur | 12 | Soundproof | Modest | Echoed Voice, Pound, Astonish, Howl |
| | Swablu | 13 | Natural Cure | Modest | Disarming Voice, Peck, Fury Attack, Mist |
| Lass Janice | Jigglypuff | 12 | Cute Charm | Modest | Sing, Echoed Voice, Disarming Voice, Defense Curl |
| | Snubbull | 13 | Intimidate | Adamant | Bite, Fire Fang, Charm, Scary Face |
| Hiker Clark | Roggenrola | 12 | Sturdy | Impish | Tackle, Mud-Slap, Harden, Stealth Rock |
| | Onix | 13 | Sturdy | Impish | Rock Throw, Smack Down, Dragon Breath, Rock Polish |
| Hiker Devan | Drilbur | 12 | Sand Rush | Adamant | Mud-Slap, Fury Swipes, Rapid Spin, Hone Claws |
| | Dwebble | 13 | Sturdy | Impish | Smack Down, Bug Bite, Withdraw, Sand Attack |
| Youngster Johnson | Taillow | 12 | Guts | Jolly | Peck, Quick Attack, Growl, Focus Energy |
| | Noibat | 13 | Infiltrator | Timid | Gust, Absorb, Supersonic, Tackle |
| Rich Boy Dawson | Skitty | 12 | Cute Charm | Jolly | Fake Out, Tackle, Sing, Attract |
| | Eevee @ Nugget | 13 | Adaptability | Jolly | Quick Attack, Tackle, Sand Attack, Tail Whip |
| Lady Sarah | Spritzee | 12 | Healer | Calm | Fairy Wind, Draining Kiss, Sweet Kiss, Sweet Scent |
| | Swirlix @ Nugget | 13 | Sweet Veil | Bold | Fairy Wind, Draining Kiss, Play Nice, Aromatherapy |

Moves changed with the level raise (new level-up moves at or below the
new levels): Machop Low Sweep (12) for Leer; Pidgey Quick Attack (13)
added; Beautifly Absorb (12) for String Shot; Ralts Draining Kiss (12)
for Double Team; Oddish Mega Drain (12) for Absorb; Swablu Fury Attack
(12) for Growl; Roggenrola Mud-Slap (12) for Sand Attack; Onix Dragon
Breath (12) for Bind; Drilbur Fury Swipes (12) for Scratch; Dwebble Bug
Bite (12) for Fury Cutter; Spritzee Draining Kiss (12) for Echoed Voice;
Swirlix Draining Kiss (12) for Tackle. The other Pokémon learn nothing
more useful by the new level and keep their moves.

Vanilla teams: Joey Machop 9; Jose Wurmple 8, Nincada 8; Jerry Ralts 9;
Karen Shroomish 9; Janice Marill 9; Clark Geodude 8; Devan Geodude 8 ×2;
Johnson Shroomish 8, Lotad 8; Dawson Zigzagoon 8 @ Nugget, Poochyena 8;
Sarah Lotad 8, Zigzagoon 8 @ Nugget. Clark's Roggenrola and Onix repeat
species of the Rustboro Gym trainers (Josh, Marc).

**Rematches** (start after five badges, levels kept from vanilla, IVs
12, 15, 18 and 21). Forms respect evolution levels, so the vanilla
Medicham (Lv. 37), Exploud (Lv. 40) and Banette (Lv. 37) are gone.
Jerry: Kirlia and Gardevoir Synchronize, Modest; Gloom and Vileplume
Chlorophyll, Modest; Sableye Keen Eye, Impish. Karen: Loudred
Soundproof, Adamant; Swablu and Altaria Natural Cure, Modest; Floette
(Red Flower) Flower Veil, Modest.

| Entry | Jerry | Karen |
|---|---|---|
| `_2` | Kirlia 26 (Psybeam, Draining Kiss, Hypnosis, Life Dew), Gloom 27 (Giga Drain, Acid, Sleep Powder, Poison Powder) | Loudred 26 (Stomp, Bite, Echoed Voice, Howl), Swablu 27 (Dragon Breath, Disarming Voice, Round, Mist) |
| `_3` | Sableye 28 (Knock Off, Shadow Sneak, Fake Out, Night Shade), Kirlia 29 (Psybeam, Draining Kiss, Hypnosis, Charm), Gloom 29 (Giga Drain, Acid, Sleep Powder, Toxic) | Floette 28 (Magical Leaf, Fairy Wind, Wish, Safeguard), Loudred 29 (as `_2`), Swablu 30 (Dragon Breath, Disarming Voice, Sing, Round) |
| `_4` | Sableye 31 (as `_3`), Gardevoir 32 (Psybeam, Draining Kiss, Mystical Fire, Wish), Vileplume 32 (Giga Drain, Moonblast, Sleep Powder, Toxic) | Floette 31 (as `_3`), Loudred 32 (as `_2`), Swablu 33 (Dragon Breath, Disarming Voice, Sing, Cotton Guard) |
| `_5` | Sableye 34 (Shadow Claw, Knock Off, Fake Out, Night Shade), Gardevoir 35 (Dazzling Gleam, Psybeam, Mystical Fire, Calm Mind), Vileplume 35 (as `_4`) | Floette 34 (Magical Leaf, Fairy Wind, Wish, Petal Blizzard), Loudred 35 (as `_2`), Altaria 36 (Dragon Pulse, Disarming Voice, Sing, Cotton Guard) |

Vanilla rematches: Jerry Ralts/Kirlia with Meditite/Medicham (Lv. 26–32),
plus Banette at Lv. 34; Karen Shroomish/Breloom with Whismur, Loudred and
Exploud (Lv. 26–35).

Hiker Mike (`TRAINER_MIKE_2`, Rusturf Tunnel, east side) is unchanged:
he is only reached later, from Verdanturf Town; to be reviewed with
that part of the route.

### Team Aqua Grunt, Route 116 (`TRAINER_GRUNT_ROUTE_116`) — Added (Implemented – Untested)

New ID 864. Aqua Grunt M sprite, at the Rusturf Tunnel door (x 47, y 9),
facing south, sight 3.

| Pokémon | Level | Ability | Nature | Moves |
|---|---|---|---|---|
| Remoraid | 13 | Hustle | Modest | Water Gun, Water Pulse, Psybeam, Focus Energy |
| Wingull | 14 | Keen Eye | Modest | Water Gun, Quick Attack, Supersonic, Growl |

Remoraid replaced Poochyena 11 (Quick Feet, Adamant; Bite, Tackle,
Howl, Sand Attack). Levels raised by 2 (were Remoraid 11, Wingull 12)
with the Route 116 trainers; Remoraid gained Psybeam (level 12) as its
fourth move (it had only three at Lv. 11).

### Team Aqua Grunt, Rusturf Tunnel entrance (`TRAINER_GRUNT_RUSTURF_TUNNEL_2`) — Added (Implemented – Untested)

New ID 865. Aqua Grunt F sprite, x 5, y 7, facing west, sight 2.

| Pokémon | Level | Ability | Nature | Moves |
|---|---|---|---|---|
| Seel | 12 | Thick Fat | Calm | Icy Wind, Charm, Headbutt, Growl |
| Tentacool | 12 | Clear Body | Modest | Acid, Water Gun, Wrap, Supersonic |
| Qwilfish | 13 | Poison Point | Adamant | Fell Stinger, Poison Sting, Water Gun, Harden |

Seel replaced Zubat 12 (Inner Focus, Jolly) and Qwilfish replaced
Poochyena 13 (Quick Feet, Adamant).

### Team Aqua Grunt with Peeko (`TRAINER_GRUNT_RUSTURF_TUNNEL`) — Modified (Implemented – Untested)

Vanilla entry and scene (he holds Peeko and the Devon Goods). Team
changed from Poochyena Lv. 11 (IVs 0) to three Pokémon, IVs 8:

| Pokémon | Level | Ability | Nature | Moves |
|---|---|---|---|---|
| Chinchou | 13 | Volt Absorb | Modest | Bubble Beam, Thunder Wave, Water Gun, Supersonic |
| Wingull | 13 | Keen Eye | Modest | Water Gun, Quick Attack, Supersonic, Growl |
| Carvanha | 14 | Rough Skin | Adamant | Aqua Jet, Poison Fang, Scary Face, Focus Energy |

Chinchou replaced Poochyena 13 (Quick Feet, Adamant) when the Team Aqua
species lines were applied.

## Route 115

### Route 115 north trainers (`TRAINER_ALIX`, `TRAINER_HELENE`, `TRAINER_JAIDEN`, `TRAINER_KYRA`, `TRAINER_KOICHI`, `TRAINER_TIMOTHY_1`–`_5`) — Modified (Implemented – Untested)

The six trainers of the forest in the north part of Route 115 (x 5–19,
y 7–15). In the new order Route 115 comes after Norman's Gym (Lv. 22–25)
and Scott's Battle Palace challenge (Spenser, Lv. 22–25), before
Flannery (vanilla, Lv. 24–29). Levels lowered from the vanilla 24–28 to
Lv. 22–24, IVs 12 in every stat (as Spenser). AI unchanged ("Basic
Trainer / Assumptions / HP Aware"); class, sprite, music and positions
unchanged. No held items. Every move is a level-up move at or below the
Pokémon's level (level 1 and evolution moves included); no TM moves.
Species come from Route 115 (Elgyem, Misdreavus), Meteor Falls
(Lunatone, Solrock), Route 113 (Abra line, Meditite), Route 116
(Buneary, Electrike), Rustboro City (Pidove line) and Jagged Pass
(Machop); Ninjask (Ninja Boy) and Hitmonlee (Black Belt) are class
choices (approved) and are not found in the wild. Speed Boost (Ninjask)
and Pure Power (Meditite) were avoided.

| Trainer | Pokémon | Level | Ability | Nature | Moves |
|---|---|---|---|---|---|
| Psychic Alix (10, 7) | Elgyem | 22 | Analytic | Modest | Psybeam, Confusion, Growl |
| | Kadabra | 23 | Synchronize | Timid | Psybeam, Disable, Reflect, Kinesis |
| Battle Girl Helene (15, 7) | Meditite | 22 | Telepathy | Naive | Force Palm, Psybeam, Feint, Detect |
| | Buneary | 23 | Limber | Jolly | Double Kick, Quick Attack, Pound, Baby-Doll Eyes |
| Ninja Boy Jaiden (11, 12) | Ninjask | 22 | Infiltrator | Jolly | Fury Cutter, Aerial Ace, Double Team, Screech |
| | Misdreavus | 23 | Levitate | Timid | Hex, Astonish, Confuse Ray, Mean Look |
| Triathlete Kyra (10, 15) | Electrike | 22 | Static | Timid | Shock Wave, Bite, Quick Attack, Thunder Wave |
| | Tranquill | 22 | Super Luck | Jolly | Air Cutter, Quick Attack, Taunt, Swagger |
| Black Belt Koichi (19, 15) | Machop | 22 | Guts | Adamant | Low Sweep, Knock Off, Revenge, Scary Face |
| | Hitmonlee | 23 | Limber | Adamant | Brick Break, Double Kick, Sucker Punch, Fake Out |
| Expert Timothy (5, 15) | Lunatone | 23 | Levitate | Modest | Psyshock, Rock Slide, Hypnosis, Moonlight |
| | Solrock | 24 | Levitate | Adamant | Zen Headbutt, Rock Slide, Rock Polish, Morning Sun |

- Lunatone's Moonblast and Solrock's Flare Blitz (level 1 moves) are
  kept for the rematches. Hitmonlee's Brick Break is its evolution move.
- Vanilla teams (default moves, no IVs set except where noted): Alix
  Kadabra 26, Kirlia 26; Helene Meditite 26, Makuhita 26; Jaiden
  Ninjask 26, Gulpin 26; Kyra Doduo 26, Dodrio 26; Koichi Machop 24
  (IVs 12), Machoke 28 (IVs 18); Timothy Hariyama 27 (IVs 24).

**Timothy's rematches** (`TRAINER_TIMOTHY_2`–`_5`, Route 115, after
five badges): vanilla levels kept, the first battle's lines continued,
Hariyama (his vanilla Pokémon) added from the third rematch.

| Entry | IVs | Team |
|---|---|---|
| `_2` | 12 | Lunatone 33 (Modest: Psychic, Rock Slide, Hypnosis, Cosmic Power), Solrock 33 (Adamant: Zen Headbutt, Rock Slide, Cosmic Power, Morning Sun) |
| `_3` | 15 | Lunatone 36 (Psychic, Moonblast, Stone Edge, Hypnosis), Solrock 36 (Zen Headbutt, Flare Blitz, Stone Edge, Morning Sun) |
| `_4` | 18 | Lunatone 39, Solrock 39 (moves as `_3`), Hariyama 39 (Thick Fat, Adamant: Force Palm, Knock Off, Bulk Up, Fake Out) |
| `_5` | 21 | Lunatone 42, Solrock 42 (moves as `_3`), Hariyama 42 (Thick Fat, Adamant: Force Palm, Knock Off, Belly Drum, Fake Out) |

All Lunatone and Solrock have Levitate (their only ability).
Vanilla rematches: Hariyama 33, 36, 39, 42 (IVs 25–29).

### Route 115 south trainers (`TRAINER_CYNDY_1`–`_5`, `TRAINER_NOB_1`–`_5`, `TRAINER_HECTOR`, `TRAINER_MARLENE`) — Modified (Implemented – Untested)

The four trainers between Rustboro City and the beach, met before the
north forest. Levels raised from the vanilla 18–19 to Lv. 20–21 (below
the north trainers, Lv. 22–24), IVs 12 in every stat. AI, class,
sprite, music and positions unchanged; no held items. Every move is a
level-up move at or below the level (evolution moves included); no TM
moves. Repeats with the north trainers are allowed (approved). Natures
are plausible, not optimized (approved: ordinary trainers should not be
min-maxed). Hitmonchan (Black Belt) is a class choice and is not found
in the wild; Spoink comes from Jagged Pass, Zangoose and Seviper from
Route 114, Elgyem from Route 115.

| Trainer | Pokémon | Level | Ability | Nature | Moves |
|---|---|---|---|---|---|
| Battle Girl Cyndy (15, 50) | Meditite | 20 | Telepathy | Naive | Force Palm, Psybeam, Feint, Detect |
| | Makuhita | 21 | Thick Fat | Adamant | Arm Thrust, Knock Off, Fake Out, Force Palm |
| Black Belt Nob (27, 53) | Machop | 20 | Guts | Adamant | Low Sweep, Knock Off, Revenge, Focus Energy |
| | Hitmonchan | 21 | Iron Fist | Adamant | Drain Punch, Mach Punch, Bullet Punch, Detect |
| Collector Hector (24, 62) | Zangoose | 20 | Immunity | Jolly | Slash, Metal Claw, Quick Attack, Hone Claws |
| | Seviper | 21 | Shed Skin | Naughty | Poison Fang, Bite, Glare, Poison Tail |
| Psychic Marlene (28, 62) | Spoink | 20 | Thick Fat | Modest | Psybeam, Confusion, Psych Up, Growl |
| | Elgyem | 21 | Analytic | Modest | Psybeam, Confusion, Growl |

- Vanilla teams (default moves): Cyndy Meditite 18, Makuhita 18 (IVs
  12); Nob Machop 19 (IVs 12, one Pokémon); Hector Zangoose 18,
  Seviper 18; Marlene Meditite 18, Spoink 18.

**Rematches** (after five badges): vanilla levels kept, the first
battle's lines continued. Vanilla forms that broke the evolution levels
were replaced: Medicham (evolves at 37) in Cyndy's `_4`/`_5`, Machoke
(28) in Nob's `_2`, Machamp (trade evolution, level 36 here) in Nob's
`_5`.

| Entry | IVs | Cyndy | Nob |
|---|---|---|---|
| `_2` | 12 | Meditite 26 (Naive: Force Palm, Zen Headbutt, Psybeam, Detect), Makuhita 26 (Adamant: Arm Thrust, Knock Off, Bulk Up, Fake Out) | Machop 27 (Adamant: Vital Throw, Knock Off, Low Sweep, Scary Face), Hitmonchan 27 (Adamant: Drain Punch, Mach Punch, Bullet Punch, Thunder Punch) |
| `_3` | 15 | Meditite 29 (Naive: High Jump Kick, Zen Headbutt, Calm Mind, Detect), Hariyama 29 (Thick Fat, Adamant: Force Palm, Knock Off, Bulk Up, Fake Out) | Machoke 29 (Guts, Adamant: Vital Throw, Knock Off, Low Sweep, Scary Face), Hitmonchan 29 (Iron Fist, Adamant: Drain Punch, Fire Punch, Ice Punch, Thunder Punch) |
| `_4` | 18 | Meditite 32, Hariyama 32 (as `_3`), Lopunny 32 (Cute Charm, Jolly: Headbutt, Double Kick, Quick Attack, Charm) | Machoke 31, Hitmonchan 31 (as `_3`), Hariyama 31 (Thick Fat, Adamant: Force Palm, Knock Off, Bulk Up, Fake Out) |
| `_5` | 21 | Meditite 35 (as `_3`), Hariyama 35 (Belly Drum instead of Bulk Up), Lopunny 35 (as `_4`) | Machoke 33 @ Black Belt (Strength instead of Scary Face), Hitmonchan 33 (as `_3`), Hariyama 33 (Belly Drum instead of Bulk Up) |

Vanilla rematches: Cyndy Meditite and Makuhita 26, 29, then Medicham
and Hariyama 32, 35 (IVs 13–17); Nob Machoke 27; Machop and Machoke 29;
Machop and two Machoke 31; Machop, two Machoke and Machamp @ Black Belt
33 (IVs 13–17).
