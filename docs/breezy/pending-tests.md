# Pending Tests

Features that are implemented and committed but not yet fully tested in-game.
Only open checks are listed: passed checks are removed, and their history
stays in git and `changelog.md`.

## Legend

- `[ ]` — Not tested yet
- ✅ — Tested, works as expected
- ❌ — Tested, does not work as expected (add a short note describing the problem)

When a check passes, remove it. When every check of a feature has passed,
remove the feature and mark it **Implemented – Validated** in
`roadmap.md`. When a check is ❌, keep it with a short note until it is
fixed and retested.

## Features

- [ ] **Experience in battles against two trainers** (fix of a pokeemerald-expansion bug) — not tested in-game: the emulator test with the current save could not start the Rustboro Gym double battle, and the automated test runner gives no experience in trainer battles at all (they run as recorded link battles), so its regression test in `test/battle/exp.c` only checks the array indexes, not the experience. Pending:
  - [ ] Rustboro Gym, Josh and Jade together: every one of their four Pokémon gives experience when it faints, Bonsly included.
  - [ ] Another two-trainer battle (e.g. Rustboro Gym, Slate and Tommy): the same.

- [ ] **Wild encounters, third pass** (Routes 101–104, Rustboro Pond, Rustboro City, Petalburg Woods, Deep Petalburg Woods, Route 115, Routes 119, 121 and 123) — in-game testing pending.
  - [ ] Route 101: Zigzagoon, Sentret, Lillipup, Plusle and Minun (Lv. 2–3), the same at night; no Poochyena.
  - [ ] Route 102: Lillipup, Mareep, Skiddo, Ponyta and rare Tauros (Lv. 4–5), the same at night; no Zigzagoon.
  - [ ] Route 103: Hoppip, Chatot, Slowpoke, Buizel and rare Psyduck (Lv. 2–4); no Lotad and no Farfetch'd.
  - [ ] Rustboro Pond grass: Surskit, Oddish, Ducklett and Emolga (Lv. 6–8); no Meowth and no Skitty.
  - [ ] Petalburg Woods: Caterpie, Cherubi, Sewaddle, Kricketot, Combee and Burmy (Plant Cloak), Lv. 5–7; no Foongus, Wurmple, Silcoon or Cascoon.
  - [ ] Route 104 grass: Taillow, Pidgey, Wingull, Farfetch'd and Shellos (West Sea form), Lv. 4–6.
  - [ ] Route 116 grass is Lv. 7–9.
  - [ ] Route 104 beach: four breakable rocks (x 14 y 28, x 14 y 31, x 18 y 39, x 20 y 40) can be smashed with Rock Smash (Dynamo Badge), can start a battle with Binacle (Lv. 18–22), come back after leaving the map, and block no path or trainer.
  - [ ] Route 115 beaches: four breakable rocks (x 14 y 48, x 17 y 52, x 10 y 63, x 8 y 69) can be smashed with Rock Smash (Dynamo Badge), can start a battle with Binacle (Lv. 18–22, day and night), come back after leaving the map, and block no path or trainer.
  - [ ] Deep Petalburg Woods tall grass by day: Venipede, Spinarak, Foongus (Lv. 15–16), rare Beedrill and rare Tangela (Lv. 13–16).
  - [ ] Deep Petalburg Woods tall grass at night: Foongus (10%, Lv. 13–16) appears alongside Spinarak, Phantump, Venipede, Pumpkaboo and Carnivine.
  - [ ] Route 123: Breloom, Swablu and Kirlia (Lv. 25–28).
  - [ ] Route 119 grass also gives Wurmple, Silcoon and Cascoon (Lv. 25–26).
  - [ ] Route 121: Nuzleaf and Mightyena (Lv. 25–28), Mightyena more common at night.
  - [ ] DexNav and the Pokédex area screen show the new species on these maps.

- [ ] **Old Rod tables** (first fishing pass) — in-game testing pending.
  - [ ] Route 102: Magikarp and Poliwag (Lv. 5–10).
  - [ ] Rustboro Pond: Goldeen and Magikarp (Lv. 5–10).
  - [ ] Routes 103, 104 and 110: Tentacool and Krabby (Lv. 5–10).
  - [ ] Dewford Town and Routes 105–107: Tentacool and Finneon (Lv. 5–10).
  - [ ] Route 115: Tentacool and Remoraid (Lv. 5–10).
  - [ ] Deep Petalburg Woods pond: Old Rod gives only Magikarp; Good Rod gives Magikarp and Basculin (Red-Striped common, Blue-Striped rare); Super Rod gives both Basculin forms, Magikarp and rare Gyarados.
  - [ ] Good Rod and Super Rod tables on these maps are unchanged.

- [ ] **Surfing tables, first pass** (Routes 103–109, Dewford Town, Slateport City) — in-game testing pending.
  - [ ] Routes 103 and 104: Tentacool, Wingull and Mantyke (Lv. 15–18); no Pelipper on Route 104.
  - [ ] Route 106 and Dewford Town: Tentacool, Wingull and Mantyke (Lv. 16–19).
  - [ ] Route 105: Tentacool, Skrelp and Mantyke (Lv. 16–19); no Wingull.
  - [ ] Routes 107 and 108: Tentacool, Frillish and Skrelp (Lv. 18–21); no Wingull.
  - [ ] Route 109 and Slateport City: Tentacool, Wingull and Mantyke (Lv. 18–21).

- [ ] **Route 116 and Rusturf Tunnel trainers** — in-game testing pending.
  - [ ] The Route 116 trainers and the three Grunts have the teams, natures and held items shown in the world viewer (Trainers mode); Sarah no longer uses a Full Restore.
  - [ ] Later (five badges): Jerry's and Karen's rematches show the new teams.

- [ ] **Petalburg Woods and Rustboro Pond trainers** — in-game testing pending.
  - [ ] Petalburg Woods: Lyle (Caterpie 7, Weedle 7, Wurmple 8), James (Nincada 8, Combee 8), Devon scene Grunt (Tentacool 8, Carvanha 9), Eldon (Dwebble 7 with Cut, Geodude 8 with an Oran Berry), Tia & Nia (Plusle 7 and Minun 7 with Oran Berries, Volbeat 8, Illumise 7; the double battle sends the next two after the first pair faints), Deep Woods opening Grunt (new moves).
  - [ ] Rustboro Pond: Haley (Lotad 9, Shroomish 10), Winston (Meowth 9, Ponyta 10 @ Nugget), Gina & Mia (Lotad 9, Surskit 9), Ivan (Poliwag 9, Finneon 10).
  - [ ] Teams, moves, abilities and natures match the world viewer (Trainers mode).
  - [ ] Later (five badges): James's, Haley's and Winston's rematches show the new teams.

- [ ] **Route 102 and Route 104 trainers** — tested in-game (2026-12-10) except the rematches, which need five badges.
  - [ ] Route 102 after the rule review: Calvin has Lillipup 5 and Zigzagoon 6 (no Poochyena); Allen's Meowth has Pickup; natures and IVs match the world viewer.
  - [ ] Route 104 after the rule review: Cindy's Ducklett holds Mystic Water (its Water Gun hits harder than expected) and her Zigzagoon still holds the Nugget; Billy's and Darian's natures and IVs match the world viewer.
  - [ ] Later (five badges): Calvin's and Cindy's rematches show the new teams.

- [ ] **Norman's Gym as the second Gym** — in-game testing pending.
  - [ ] After the Deep Petalburg Woods event, entering Petalburg City opens the Gym; inside, Norman waits in the Leader's room at the back and the Gym guide is at the entrance.
  - [ ] Room doors open as each trainer is beaten; each trainer has the new two-Pokémon team (Lv. 20–21) with the natures and abilities shown in the world viewer; none uses a Hyper Potion; Mary's Pidgeotto and Furret use Facade.
  - [ ] Sequential rooms: Lobby → Randall → Mary → Parker → Alexia → George → Jody → Berke → Norman; no room can be skipped.
  - [ ] Decoy doors (Lobby right, Randall's left, Mary's right, Alexia's left) open with the real one and warp back to the Gym entrance / room entrance.
  - [ ] Walking back out of each room returns to the real door of the previous room.
  - [ ] Every door only asks "Do you want to go through?"; the Gym guide's new advice shows.
  - [ ] Leaving and re-entering the Gym midway keeps the beaten trainers' doors and the next room's entrance open; after Norman, all doors are open.
  - [ ] Norman's battle: Tauros, Miltank, Linoone, Munchlax and Vigoroth (Lv. 22–25), with the new texts (no "DAD"); he uses no Hyper Potions, and the IVs, EVs, moves and held items match the world viewer.
  - [ ] Balance Badge, TM42 Facade, then Wally's father takes the player home and gives HM03 Surf; Surf works in the field. His new texts before and after the gift (Team Aqua, Wally getting stronger, "a lot of sea to explore") fit in the text box and read correctly.
  - [ ] No line in the reachable Gym texts calls the player Norman's child.
  - [ ] Wally's father comes into the Leader's room through its right door (the only one) and leaves through it with the player, whether the player stands below, left or right of Norman (validated in the emulator with the battle skipped).
  - [ ] Wattson is still in the Mauville Gym until beaten; afterwards he is in Mauville City.
  - [ ] Later badges (Dewford, Mauville, Lavaridge) do not start Norman's rematch.
  - [ ] An old save that finished the Deep Woods event before this change: the Gym opens on entering Petalburg City.
  - [ ] Obedience after the Stone and Balance Badges is level 30: a traded Pokémon (or one met above level 30) may disobey, one at or below level 30 obeys.

- [ ] **Route 104 beach elevation fix** — validated in the emulator (2026-12-12): Surf starts from the west beach sand and ends back on it; from the sand at (27, 39) the cliff cannot be climbed; the corridor at x 32–33 leads into the grassy area and its tall grass gives encounters.
  - [ ] Surfing from and onto the lower beach (south of Billy) also works.
  - [ ] The Full Heal at (22, 41) is still picked up from (23, 41), not from the sand at (22, 40).

- [ ] **Team Aqua boat blockade** (moved from Route 105 to the south of Route 104) — in-game testing pending.
  - [ ] Surfing south on Route 104 towards the channel at x 15–20: on row y 42 (x 11–20) the warning shouted from the boat shows and the player is moved back north, on every tile of the row.
  - [ ] Mr. Briney's boat is visible at x 17, y 44, looks right in the channel and can be talked to ("It's MR. BRINEY's boat!"); no Grunt is shown.
  - [ ] Route 105 no longer has the boat, the Grunt or the warning on its first row.
  - [ ] The warning text fits in the boxes.
  - [ ] The surf blob follows the player when pushed back.

- [ ] **Rustboro Pond redesign, second version, and new trainers** — in-game testing pending.
  - [ ] The changed areas (north-east and south-east of the pond) have no walls, water or grass in the wrong place; both piers can be walked on.
  - [ ] The fence east of the flower shop yard (x 10, y 14–19) blocks the player; the yard is still reachable from the flower beds to the south.
  - [ ] The grass tile at (27, 22), on the shore east of the south pier, can be walked on.
  - [ ] The three water tiles in the north-east corner of the pond (x 35–37, y 8) cannot be walked on; they can be surfed, and Surf ends back on the shore above them.
  - [ ] Haley (16, 11), Gina & Mia (12, 2)/(13, 2) and Winston (15, 23) can be reached and still see and battle the player; the Chesto Berry woman (31, 4) and the berry trees (33, 5–7) can be reached and used.
  - [ ] Fisherman Barrett at the end of the south pier (24, 20) battles when talked to (Barboach Lv. 9, Goldeen Lv. 10) and gives his line afterwards.
  - [ ] Walking along the dirt path south of the flower shop (row 24, below x 9–10), Ivy or Owen (at (9, 22) and (10, 22)) spots the player and Ivy & Owen start a double battle (Hoppip and Exeggcute, Lv. 10); talking to Ivy also starts it.
  - [ ] With only one Pokémon, Ivy & Owen refuse to battle; after winning, both give their post-battle lines and no longer battle.

- [ ] **Deep Petalburg Woods small fixes** — in-game testing pending.
  - [ ] The boulder at x 24, y 15 blocks the player and x 23, y 15 can be walked on; the new tree edges around the pond look right and can be walked under.

- [ ] **AI levels** — in-game testing pending.
  - [ ] An opponent at full HP that knows a healing move (Recover, Roost, Synthesis…) attacks instead of healing.
  - [ ] An opponent at half HP or less stops using stat moves (Growl, Leer, Swords Dance…) and attacks.
  - [ ] Level 2 and up: opponents avoid moves the player's Pokémon is immune to by type, and use Protect or status moves sensibly against an unseen moveset.
  - [ ] Gym Leaders and rivals switch out of bad matchups, keep their ace for last and do not keep using a move into a Pokémon switched in that is immune to it.
  - [ ] Battles against level 1–4 trainers (e.g. Calvin, a Petalburg Woods trainer, Roxanne, an Elite Four member via debug) show no errors or freezes, and the AI does not take noticeably long to choose.

- [ ] **Item icon and description when obtaining items** (new game required) — in-game testing pending.
  - [ ] The first time an item is picked up from the ground (e.g. a Potion on Route 102), a box at the top shows its icon and description during the "put away" message, and it closes afterwards.
  - [ ] Getting the same item again shows only its icon at the right of the message box, with no top box.
  - [ ] It also works for items given by NPCs (e.g. the Poké Balls from Prof. Birch), hidden items, TMs and Berries from Berry trees.
  - [ ] Buying a Lava Cookie (Mt. Chimney) or a Soda Pop (Route 109 Seashore House): the money box closes before the item box appears, with no overlap.
  - [ ] In a dark cave that needs Flash, the icon is still visible.
  - [ ] Seen items are remembered after saving and reloading.

- [ ] **Starting Poké Balls from Birch** (new game required) — in-game testing pending.
  - [ ] In the starter scene, after the Pokédex, Birch gives 5 Poké Balls with his new line; the text fits in the boxes.
  - [ ] Wild Pokémon on Route 101 and Route 103 can be caught before the rival battle.
  - [ ] After the Route 103 battle, the rival's lines no longer mention giving anything and no Poké Balls are given.

- [ ] **Type icons in battle** — "?" for unseen species tested in-game (2026-12-10); the other checks are pending.
  - [ ] While choosing a move, type icons appear next to the HP bars of the player's and the opponent's Pokémon (single and double battles) and hide again after choosing.
  - [ ] Dual-type Pokémon show two icons, single-type Pokémon one; a type change in battle (e.g. Soak, Roost) shows on the icons.
  - [ ] The icons do not overlap other parts of the battle interface.

- [ ] **Smaller menu font** — in-game testing pending.
  - [ ] START menu: with every option unlocked (Pokédex, DexNav, Pokémon, Bag, PokéNav, Player, Save, Option, Exit), the whole menu and its frame are on screen; in a debug build the DEBUG option fits too; the text is centred in the window and the player's name shows on the PLAYER option.
  - [ ] START menu: early in the game (fewer options) the menu is shorter and looks right; returning to it after Save, the Bag or the Options menu redraws it correctly; the Safari Zone and Battle Pyramid menus look right.
  - [ ] YES/NO boxes (e.g. when saving, or an NPC question): both options use the smaller font, NO is on the second row and the cursor points at each option.
  - [ ] Script multichoices (e.g. the Poké Mart BUY/SELL/QUIT, a PC's choice of PC, the PC menu) and a scrolling multichoice: smaller font, cursor aligned, no leftovers when moving the cursor.
  - [ ] Party menu: the action list (SUMMARY, SWITCH, ITEM, field moves in their colour) and the move list (e.g. using an Ether) use the smaller font and fit.
  - [ ] Bag: the action menu (USE, GIVE, TOSS, REGISTER…) in the one-column and the grid layout uses the smaller narrow font and fits.
  - [ ] Registered item list (SELECT): smaller font, 16-pixel rows, L/R markers aligned, scrolling and reordering still work.
  - [ ] Pokémon Storage System and the player's PC menus, the decoration menus, the Bring X Pick Y menu and the Storyteller menu: smaller font, cursor aligned.
  - [ ] Message boxes and dialogue still use the normal font.

- [ ] **Route 114 grass (day and night), surfing and Rock Smash** — in-game testing pending.
  - [ ] By day (06:00–19:00), the Route 114 grass gives Lombre, Nuzleaf, Pancham and Yanma (Lv. 20–24), rarely Hawlucha; never Lotad, Zangoose or Seviper.
  - [ ] At night (19:00–06:00), Murkrow appears in place of Yanma; the other species are the same.
  - [ ] The DexNav and the Pokédex area screen show the new species on Route 114 (Yanma only by day, Murkrow only at night).
  - [ ] Surfing on Route 114 gives Poliwag and Tympole (Lv. 20–24), rarely Poliwhirl or Palpitoad (Lv. 25–27); never Marill or Goldeen.
  - [ ] With the Dynamo Badge, smashing the rocks on Route 114 and in the Meteor Falls Fossil Tunnel can start a battle with Roggenrola (Lv. 20–24) or, rarely, Boldore (Lv. 25–26); never Geodude.

- [ ] **Route 115 day and night tables** — in-game testing pending.
  - [ ] By day (06:00–19:00), the Route 115 grass gives Jigglypuff, Wingull, Fletchling, Helioptile and Natu (Lv. 17–20), rarely Fletchinder or Heliolisk; never Clefairy, Elgyem or Misdreavus.
  - [ ] At night (19:00–06:00), it gives Jigglypuff, Natu, Misdreavus and Fletchling (Lv. 17–20), rarely Fletchinder; never Helioptile, Heliolisk or Wingull.
  - [ ] Surfing and fishing on Route 115 are the same by day and at night.
  - [ ] The DexNav and the Pokédex area screen show the new species on Route 115 (Misdreavus only at night, Helioptile and Heliolisk only by day).
  - [ ] Meteor Falls entrance room (1F_1R) grass, Lv. 18–21: Solrock, Elgyem and Clefairy by day; Lunatone, Clefairy and Elgyem at night; rarely Carbink (Lv. 19–21) at any time. Surfing there: mostly Tympole (Lv. 18–22), sometimes Solrock by day or Lunatone at night (Lv. 19–23).
  - [ ] Fishing in Meteor Falls (any room) gives Magikarp and Barboach with the Fishing Rod, rarely Feebas with the GOOD BAIT; never Goldeen.

- [ ] **Route 115: Secret Base spots, Cut trees and trainers** — in-game testing pending.
  - [ ] The replaced Secret Base spots ((26, 15), (21, 18), (25, 24), (32, 39), (32, 6) on the mountain top, (8, 30), (20, 53) and (7–8, 19–20)) look like the surrounding cliffs and trees; (7, 19) and (7, 20) can be walked on.
  - [ ] The Cut trees at (13, 10), (17, 18) and (13, 27) block their corridors, can be cut (also with the automatic field moves) and come back after leaving the map; every area is still reachable without cutting.
  - [ ] North forest trainers (Alix, Helene, Jaiden, Kyra, Koichi, Timothy): teams match the world viewer (Trainers mode).
  - [ ] Difficulty feels right after Norman and before Flannery.
  - [ ] Later (five badges): Timothy's rematches show the new teams.
  - [ ] South trainers (Cyndy, Nob, Hector, Marlene): teams match the world viewer (Trainers mode).
  - [ ] Later (five badges): Cyndy's and Nob's rematches show the new teams (Cyndy uses Hariyama from the first battle on; no Medicham, Machamp or Machoke below level 28).
  - [ ] Levels: south trainers 23–24, north forest trainers 24–26 (Timothy's Solrock 26).

- [ ] **Route 115: redrawn south part and Meteor Falls entrance** — in-game testing pending.
  - [ ] Walking north from Rustboro City (x 17–23) leads onto the meadow through the step at y 77, and walking back south into Rustboro works.
  - [ ] The stairs at x 10–11, y 70 link the meadow and the west beach both ways; no invisible walls on the meadow or on the north beaches (flowers and grass by the trees can be walked on).
  - [ ] Without Surf the player cannot leave the south part; with Surf the north beaches, the trainers and Meteor Falls are reached.
  - [ ] The Woman, the Rustboro sign (x 16, y 64), the Super Potion (x 24, y 60) and the PP Up (x 30, y 61) can be reached and used.
  - [ ] On the meadow the player walks behind the tree tops, not over them (validated in the emulator, 2026-12-14, with the thin tree at x 14, y 64–65; the meadow was elevation 4, now 5); the same on the Route 104 grassy area south of the cliff.
  - [ ] The two berry trees on the meadow (x 31, y 64–65) can be used from the tiles beside them: picking (validated in the emulator, 2026-12-14), planting and watering (fixed on 2026-12-14: their soil was one elevation below the meadow).
  - [ ] The Meteor Falls entrance at x 24, y 8 leads into Meteor Falls 1F, and leaving Meteor Falls that way puts the player back in front of it; the sign at x 22, y 9 reads.
  - [ ] Nob (x 19, y 46), Hector (x 16, y 31) and Marlene (x 29, y 46) spot the player and block no path after their battles; the Great Ball (x 32, y 55) can be picked up.
  - [ ] Later (post-game): the abnormal weather event never picks Route 115, and Route 115 shows no cave entrance or harsh sunlight.

- [ ] **Routes 104 and 115 Good Rod slots** — in-game testing pending.
  - [ ] With the GOOD BAIT (rod level 2), fishing on Route 104 gives Clauncher (Lv. 10–30), Remoraid (Lv. 10–24) and Krabby (Lv. 10–27), besides the Old Rod species; no Magikarp from the Good Rod slots.
  - [ ] On Route 115 it gives Clauncher, Krabby and Remoraid, besides the Old Rod species; no Magikarp or Wailmer from the Good Rod slots.

- [ ] **Meteor Falls Team Magma Grunts and meteorite scene** — in-game testing pending.
  - [ ] Entering from Route 115, the three Grunts (south passage, the turn to the west, the step up to Cozmo's room) spot the player and cannot be walked past without a battle.
  - [ ] Teams match the world viewer (Trainers mode); the battles use the Team Magma music and texts.
  - [ ] After the battles the Grunts do not block the way; after Tabitha's battle they are gone with him.
  - [ ] Stepping up into Cozmo's room starts the scene: the Grunt runs off with the METEORITE over the bridge, Tabitha walks to the player and battles (Gligar 28, Drilbur 29, Marowak 30 @ Sitrus Berry); no Team Aqua.
  - [ ] Beaten, Tabitha says it is too late (Mt. Chimney) and leaves over the bridge; Cozmo's text no longer mentions Team Aqua; the way to Route 114 is open.
  - [ ] Losing to Tabitha: on return he is still by Cozmo, the Grunt is gone, and the step into the room (or talking to him) starts the battle again.

- [ ] **Meteor Falls ground items** — the Super Potion at (16, 36) was validated in the emulator (2026-12-13); the other Super Potion and the Revive were then moved. Pending in a real playthrough:
  - [ ] Each ball is reachable on the normal way through the cave and stays picked up after leaving the map: Super Potion at (16, 36) south by Grunt 1, Super Potion at (16, 28) and Revive at (1, 32), in the two dead ends off the east and west ends of the corridor at y 30.

- [ ] **Meteor Falls entrance room, redrawn south-west** — in-game testing pending.
  - [ ] The south-west rooms between the Route 115 entrance and Cozmo's room have no ledges: every part can be walked both ways, with no invisible walls.
  - [ ] Grunt 1 (now at x 14, y 32), Grunt 2 and Grunt 3 still cannot be walked past without a battle.

- [ ] **Wally's battle on Route 114** — partly validated in the emulator (2026-12-13): with `VAR_METEOR_FALLS_STATE` 2 he stands at the top of the stairs, both trigger tiles start the scene (approach, texts fit, battle with Swablu 28), and with the battle skipped he walks up the stairs, fades out and does not return. Pending in a real playthrough:
  - [ ] Wally is not on Route 114 before Tabitha's battle, and appears at the stairs after it, in sight of the Meteor Falls exit.
  - [ ] The battle: Swablu 28, Roselia 28, Buneary 28, Kirlia 29 @ Twisted Spoon (Trace), Wally's music; hard but fair after Tabitha.
  - [ ] Losing to Wally: on return he is back at the stairs and the battle starts again; after winning he leaves and the way north is open.
  - [ ] Wally's Ralts in Petalburg City has Trace.

- [ ] **Route 114: replaced Secret Base spots and west path** — in-game testing pending.
  - [ ] The former Secret Base spots ((11, 27), (12, 27), (9, 47), (30, 51), (32, 57), (11, 62), (19, 70)) look like the surrounding cliffs and trees.
  - [ ] Coming out of Meteor Falls, the only way on is the stairs with Wally's battle; the rock at (11, 64) blocks the west path.
  - [ ] Later (Rock Smash): the rocks at (11, 64), (12, 60) and (7, 54) open the west path to the stair at (8, 49) and back, with no invisible walls.
  - [ ] Later (post-game): the abnormal weather event never picks Route 114; Route 114 shows no cave entrance or harsh sunlight, and Terra Cave appears only on Routes 116 and 118.
  - [ ] Lenny (x 25, y 65, facing left), Shane (x 17, y 49) and Tyra & Ivy (x 23–24, y 42) spot the player and block no path after their battles; the Lanette's House sign (x 25, y 37) reads.

- [ ] **Route 113: redrawn middle and east** — in-game testing pending.
  - [ ] Route 113 can be crossed both ways between Fallarbor Town and Route 111, with no invisible walls on the new ash grass and paths; the ledges (x 27, y 6; x 29, y 9; x 51, y 9–12; x 60–67, y 10) jump the right way and nowhere traps the player.
  - [ ] The former Secret Base spot (x 49, y 8) looks like the surrounding rock wall.
  - [ ] The moved trainers spot the player and can be fought: Madeline (x 54, y 5), Wyatt (x 83, y 11, facing up); the Ninja Boy (x 77, y 9) wanders without getting stuck.
  - [ ] The Super Repel (x 79, y 3) and the Nugget (x 63, y 12) can be picked up.

- [ ] **Route 111: redrawn north part** — in-game testing pending.
  - [ ] Coming from Route 113, the north part can be walked down to the desert and back, with no invisible walls and no tall grass; the narrow path on the west (x 8–10, y 13–21) and the open ground at x 22–29, y 19–23 can be walked.
  - [ ] The plateau at x 27–31, y 7–8 is reached by the steps at x 28–29 (y 6 and y 9) and links the berry area to the path below.
  - [ ] The cuttable tree (now at x 9, y 21) only closes a shortcut between the west path and the path below: nothing needs Cut.
  - [ ] The former Secret Base spots ((35, 1), (13, 19), (14, 19), (27, 27), (35, 31), (33, 34), (24, 36), (34, 50)) look like the surrounding wall; the passage at x 17, y 36–37 is closed.

- [ ] **Route 111 trainers** — in-game testing pending.
  - [ ] Hiker Grant (x 31, y 3, facing down), Kindler Rafael (x 36, y 16, facing left) and Battle Girl Noelle (x 19, y 36) spot the player and their texts fit the boxes; after the battle they block no path.
  - [ ] North part: Grant, Rafael, Noelle and Daisuke have two Pokémon at 28–29; Cooltrainers Wilton and Brooke have three at 29–30. Grass south of the desert: Travis and Irene have two at 29–30. Teams, moves, abilities and natures match the world viewer (Trainers mode).
  - [ ] Grant's Hippopotas starts a sandstorm when it comes out.
  - [ ] Later (five badges): the rematches of Wilton and Brooke (still vanilla) start correctly.

- [ ] **Desert split from Route 111** (new save recommended) — in-game testing pending.
  - [ ] Route 111's former desert area is open ground with tall grass and a pond, with no invisible walls; the grass and the pond use Route 111's tables (see "Route 111 wild encounters").
  - [ ] Walking through either opening on Route 111's east edge (x 39, y 39–41 and y 57–58) enters the Desert seamlessly: sandstorm and desert music start, the map name popup shows DESERT; walking back restores Route 111's weather and music.
  - [ ] Without the Go-Goggles, stepping on an opening shows the sandstorm message and pushes the player back; with them the player passes.
  - [ ] The south opening is blocked by the Rock Smash rocks at (39, 57) and (38, 58) (a third at (38, 60)); each breaks and comes back after leaving the route.
  - [ ] Desert wild Pokémon (Lv. 26–28, day and night): Sandile and Trapinch (20% each), Hippopotas (20%), Maractus and Cacnea (15% each), rarely Stunfisk and Vullaby; no Sandshrew or Baltoy; the DexNav and the Pokédex area screen show them on the Desert.
  - [ ] The five Rock Smash rocks on the Desert (at (10, 16), (20, 21), (21, 13), (22, 45) and (22, 60)) can be reached, none blocks a path, and smashing one can give a Shuckle (Lv. 26–28); each rock is back after leaving and re-entering the map.
  - [ ] The desert trainers (Drew, Heidi, Beau, Becky, Dusty, Bryan, Celia, Branden), the Hiker and the items are in the same places as before (except Drew, now at (18, 22), and the Protein, now at (19, 9)), with the new teams (Lv. 29–31, two Pokémon each, Beau three; Branden's Skarmory is the strongest) as in the world viewer (Trainers mode); Dusty registers in the PokéNav and his rematch works on the Desert.
  - [ ] Mirage Tower: on days it is visible it can be entered and left (warp in front of the tower); on other days the sand is there instead; the Mirage Tower landmark shows on the top Desert cell of the PokéNav map and the Desert Ruins on the bottom one. Inside the tower the PokéNav map shows DESERT (checked in the emulator); the Pokédex area screen of a tower Pokémon (e.g. Baltoy) marks the top Desert cell, not Route 111.
  - [ ] Region map (Pokédex area, PokéNav, Fly map): the Desert is drawn as a route beside Route 111 (x 9, y 2–4); the cursor shows DESERT on all three cells and the player icon follows the Desert's position.
  - [ ] Desert Ruins: the entrance is closed until the Regi doors are opened, and leaving the ruins puts the player back in front of the entrance on the Desert.
  - [ ] Route 111's Winstrate house, Old Lady's Rest Stop and Trainer Hill doors still lead in and out correctly.

- [ ] **Route 111: rival battle and Go-Goggles** (new save recommended) — in-game testing pending.
  - [ ] Walking east towards the Desert's north entrance (x 31, any of y 35–43) without the Go-Goggles: the rival's music plays, the rival comes from the right (off-screen), stops next to the player and the battle starts; the texts fit the boxes (May with a male player, Brendan with a female one).
  - [ ] The team matches the player's starter (world viewer, Trainers mode: `MAY_ROUTE_111_*` / `BRENDAN_ROUTE_111_*`): Pidgeotto and Whirlipede at 29, Floatzel 29 (player chose Treecko), Houndour 29 (Torchic) or Clauncher 30 (Mudkip), evolved starter at 31 with a Sitrus Berry.
  - [ ] After a win the rival gives the Go-Goggles, walks back to the right into the Desert and disappears; the scene never repeats and the Desert can be entered.
  - [ ] After a loss the player wakes up at the Pokémon Center; walking down the path again repeats the scene.
  - [ ] Route 110 has no rival battle (the Birch Match Call scene still works) and Lavaridge Town shows no rival after Flannery.

- [ ] **Route 111 wild encounters** — in-game testing pending.
  - [ ] By day the tall grass gives Nidoran♀ and Nidoran♂ (Lv. 24–25), Phanpy, Blitzle, Doduo, Zangoose and Girafarig (Lv. 24–26), rarely Nidorina and Nidorino (Lv. 26–27) and very rarely Donphan (Lv. 27); at night Seviper instead of Zangoose.
  - [ ] Surfing on the pond gives Wooper and Psyduck (Lv. 24–27), rarely Quagsire (Lv. 27–29); no Marill.
  - [ ] Fishing: Magikarp and Goldeen at rod level 1; Goldeen and Barboach at level 2; Barboach, Goldeen, Whiscash and Seaking at level 3; no Barboach above Lv. 29.
  - [ ] The DexNav and the Pokédex area screen show the new species on Route 111, by day and at night; the sand species are shown on the Desert, not on Route 111.

- [ ] **Route 113 wild encounters** — in-game testing pending.
  - [ ] By day the ash grass gives Spinda, Meditite, Kadabra, Drowzee (up to Lv. 25), Hypno (Lv. 26), Larvesta and Skarmory (Lv. 23–27); at night Gligar instead of Larvesta; no Abra.
  - [ ] The DexNav and the Pokédex area screen show the new species on Route 113, by day and at night.

- [ ] **Desert Passage trainers** — partly validated in the emulator (2026-12-14): Arlo and Oswald spot the player, the texts fit the box and the battles open with Nosepass 29 and Sandslash 30. Pending:
  - [ ] Arlo (1F, x 2, y 13) and Leon (1F, x 12, y 19), Marcus (B1F, x 3, y 12) and Oswald (B1F, x 8, y 21) each spot the player on their row (Marcus cannot be walked around; the others can), block no path afterwards and are not fought again after the win.
  - [ ] Teams match the world viewer (Trainers mode): Nosepass 29 and Graveler 30; Marowak 29 and Golbat 30; Swoobat 30 @ Sitrus Berry and Dugtrio 30; Sandslash 30, Crobat 31 and Gabite 31 @ Sitrus Berry.
  - [ ] Their lines read well; Marcus's and Oswald's post-battle lines mention a gorge towards Fortree City (the Rocky Canyon).

- [ ] **Rocky Canyon trainers** — partly validated in the emulator (2026-12-14): Corvin spots the player, his intro fits the box and the battle starts with three Pokémon. Pending:
  - [ ] Royce (x 21, y 46), Tetsuo (x 13, y 33) and Corvin (x 21, y 10) each spot the player in their line of sight, none can be walked around (all three are required), none blocks the way afterwards, and they are not fought again after the win.
  - [ ] Teams match the world viewer (Trainers mode); Corvin's Hawlucha speeds up (Unburden) once its Sitrus Berry is eaten.
  - [ ] Their intro, defeat and post-battle lines read well.

- [ ] **Route 112 (north) trainers** — partly validated in the emulator (2026-12-14): Shayla spots the player and her battle starts with Floette (Lv. 29), which uses Grassy Terrain and Magical Leaf. Pending:
  - [ ] Bryant (x 31, y 7) and Shayla (x 31, y 11) spot the player and are not fought again after the win.
  - [ ] Teams match the world viewer (Trainers mode).

- [ ] **Fortree Gym trainers** — partly validated in the emulator (2026-12-14): Winona's battle starts with Skarmory (Lv. 36), which uses Steel Wing and Drill Peck. Pending:
  - [ ] Jared, Flint, Ashley, Edwardo, Humberto and Darius spot the player, can all be avoided on the way to Winona, and are not fought again after the win.
  - [ ] Teams match the world viewer (Trainers mode); Winona's Altaria (Lv. 40) holds Leftovers.
  - [ ] Beating Winona gives the Feather Badge and TM Aerial Ace.

- [ ] **Route 119 trainers** — partly validated in the emulator (2026-12-14): Donald's battle starts with a Vivillon (Jungle pattern, Lv. 37) that uses Bug Buzz. Pending:
  - [ ] The seventeen route trainers spot the player as before and are not fought again after the win.
  - [ ] Teams match the world viewer (Trainers mode); Shedinja's Wonder Guard works and Doug's Ninjask can Baton Pass to it.
  - [ ] Jackson's and Catherine's rematches (still vanilla) still trigger after five badges.

- [ ] **Desert Passage wild Pokémon** — partly validated in the emulator (2026-12-14): B1F gives wild encounters (a Cubone Lv. 27). Pending:
  - [ ] 1F (Lv. 26–28): Woobat and Skorupi most often, then Sandslash and Cubone (up to Lv. 27), rarely Dugtrio; the DexNav and the Pokédex area screen show them.
  - [ ] B1F (Lv. 26–28): Dugtrio and Skorupi most often, then Woobat, Cubone and Sandslash, rarely Marowak (Lv. 28) and Gabite; never Gible, Garchomp or Swoobat.

- [ ] **Mirage Tower wild Pokémon** — in-game testing pending:
  - [ ] 1F and 2F (Lv. 26–28): Baltoy most often, then Bronzor, Yamask and Golett; no Sigilyph, Sandshrew or Trapinch.
  - [ ] 3F and 4F (Lv. 26–28): Golett most often, then Bronzor, Yamask and Baltoy, rarely Sigilyph (Lv. 27–28); the DexNav and the Pokédex area screen show them.

- [ ] **Desert Passage, maps and entrance** — partly validated in the emulator (2026-12-14): the door, then at (5, 2), leads into 1F, the ladders link the floors, and both floors can be walked. Pending in a real playthrough:
  - [ ] The cave door in the Desert's north cliff, now at (19, 1), looks right and works from the sand below it; arriving on 1F, the player steps out of the door at (5, 4); walking back into it puts the player back in front of the Desert door.
  - [ ] Both floors can be walked everywhere with no invisible walls or gaps in the cave walls, and the ladders work both ways.
  - [ ] All six item balls can be reached and picked up once (1F: Hyper Potion, Escape Rope, Ether; B1F: Revive, Full Heal, Soft Sand), and none of them blocks a path or sits in a trainer's line of sight.

- [ ] **Rocky Canyon map** (`MAP_DESERT_CANYON`) — partly validated in the emulator (2026-12-14): the B1F mat at (17, 24) leads to the canyon door at (10, 60), the canyon floor, walls and sand plateau look right, the grass path reaches the east edge, and on entering, the popup and the PokéNav map show ROCKY CANYON (player icon at x 10, between the Desert and Route 119). Pending:
  - [ ] The Pokédex area screen and the DexNav show the canyon Pokémon on the ROCKY CANYON cells; a Pokémon caught there shows ROCKY CANYON as its met location; the Fly map cursor names the three cells (x 10, y 0–2) ROCKY CANYON and they are not a Fly point; the three cells are drawn as a route between the Desert and the north tip of Route 119 (seen in the PokéNav full and zoom views in the emulator) and look right on the Pokédex area and Fly maps.
  - [ ] The whole canyon can be walked with no invisible walls or gaps; walls, the sand plateau and the trees cannot be entered; the boulder and the small rocks on the floor block only their own tiles.
  - [ ] Entering the door at (10, 60) returns to the B1F mat; the map is darker at night like other routes.
  - [ ] Wild Pokémon appear anywhere on the canyon floor (a wild Machoke Lv. 29 was met near the door in the emulator) but not on the grass path: Machoke and Tyrogue most often, then Onix and Rhyhorn (Lv. 28–30), rarely Larvitar (Lv. 28–29) and very rarely Pupitar (Lv. 30); the DexNav and the Pokédex area screen show them on the canyon.
  - [ ] In Porymap, the Fortree metatiles `0x318`–`0x325` look like their General originals, and Route 119 and Fortree City look unchanged.

- [ ] **Fiery Path blockade** — partly validated in the emulator (2026-12-14): before the Mt. Chimney event the drilling machine and the Magma Grunt stand below the three boulders and the grunt's line fits the box; with `FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY` set (forced in a test build), the grunt and the machine are gone, the floor looks normal and the boulders still block. Pending:
  - [ ] Before the event, the machine's four tiles cannot be entered and the corridor cannot be passed from the south; from the north door, the boulders cannot be moved without Strength.
  - [ ] After the real Mt. Chimney event the grunt and the machine are gone; with the Heat Badge the middle boulder can be pushed and the way to the north door is open in both directions.
  - [ ] The Toxic TM branch (y 15) and the Fire Stone are reached from the south door as before.

- [ ] **Route 112 and Fiery Path wild Pokémon** — partly validated in the emulator (2026-12-14): a wild Durant Lv. 28 in the south grass of Route 112 and a wild Numel Lv. 26 in the Fiery Path. Pending:
  - [ ] Route 112 grass (north and south parts): Litleo, Heatmor and Durant, with Growlithe by day and Vulpix at night, Lv. 25–28; no Numel.
  - [ ] Fiery Path (including the small room by the north door): Slugma, Torkoal and Numel, sometimes Houndoom, very rarely Magby (Lv. 27–28), Lv. 26–28, day and night alike; no Camerupt or Magmar.
  - [ ] The DexNav and the Pokédex area screen show them on Route 112 and the Fiery Path.

- [ ] **Fortree City: Steven and the Devon Scope** — partly validated in the emulator (2026-12-14): entering from Route 119 on row 8, Steven walks up, his lines fit the box, the Devon Scope is received and Steven flies away. Pending:
  - [ ] Entering on rows 7, 9 and 10, Steven stops next to the player, facing them; the scene does not repeat.
  - [ ] With the Devon Scope, the invisible Kecleon in front of the Gym can be revealed and the Gym reached.
  - [ ] On Route 120, Steven is not on the bridge and the bridge is clear.

- [ ] **Fortree City: Scott's Battle Arena challenge** — partly validated in the emulator (2026-12-14), with a test build that set the state after Winona: from (3, 8), Scott and Greta notice the player, all lines fit the box, Scott heals the party and the party menu asks for three Pokémon; the battle shows the referee's opening line. A loss (all three Pokémon fainted): no whiteout, Scott encourages the player, "Yes" heals the party and goes straight back to the party menu, without the rules. In a test build where Greta only used Growl: the judgment after three turns (Mind, Skill, Body) made Greta's Pokémon faint, the battled Pokémon kept their experience, and after the win Greta's and Scott's lines fit, TM86 Grass Knot was received, both left and the west exit was free. Pending:
  - [ ] Before Winona, Scott and Greta are not there and the west exit is free; after the Feather Badge, they wait at (1, 8) and (1, 9).
  - [ ] From rows 7, 9, 10 and 11 of x 3, the player first walks to stand in front of Scott or Greta; "No" makes the player step back east; walking west again asks again without the rules. Talking to Scott or Greta runs the same script.
  - [ ] Cancelling the party menu goes back to the "ready?" question with the full party; after the battle (win or loss) the party is back in full, in its usual order.
  - [ ] No switching during the battle (the Pokémon option only shows the summary); Roar, U-turn, Red Card and Eject Button do not switch.
  - [ ] A judgment lost by the player makes the player's Pokémon faint and the next one comes out; a draw on the last Pokémon counts as a loss (no whiteout, retry offered).
  - [ ] Normal trainer battles afterwards are not Arena style.
  - [ ] Scott no longer calls on the PokéNav after the Fortree Gym.
  - [ ] Greta's team matches the world viewer (Trainers mode).

- [ ] **Route 119: third invisible Kecleon** — partly validated in the emulator (2026-12-14): at (4, 3), its old position, it blocked the player and, without the Devon Scope, showed "Something unseeable is in the way." Pending:
  - [ ] At (28, 11) it blocks the nook in the same way.
  - [ ] With the Devon Scope, it asks to use the Scope, appears and starts a wild battle with a Kecleon (Lv. 30).
  - [ ] After winning, catching or running, it is gone and does not come back.

- [ ] **Route 119 north-west redraw** — the new lake, bridge and cave door (2026-12-14). Pending:
  - [ ] The bridge west of the Fortree City path leads to the cave door at (5, 6).
  - [ ] The Rare Candy (13, 18), the two berry trees (8, 23) and (9, 23) and the Nugget (19, 5), behind the invisible Kecleon at (19, 6), can be picked up.

- [ ] **Route 119: Snorlax and Blissey stall battle** — partly validated in the emulator (2026-12-14): the five objects stand at (29–32, 13) and (34, 13), the Snorlax and Blissey sprites show, and every line (both trainers, both Pokémon with their cries, the spectator) fits the box. Pending:
  - [ ] Before Winona, the way south from Fortree City and from the Rocky Canyon door is closed (dirt path and tall grass).
  - [ ] After beating Winona, all five are gone on the next visit and the route is open.

- [ ] **Route 120: couple on the bridge** — partly validated in the emulator (2026-12-14), in a test build with Steven's Route 120 flag set: the woman (13, 15) and the man (13, 16) stand on the bridge and their lines fit the box. Pending:
  - [ ] Coming from Fortree City in a normal game, Steven is not on the bridge and the couple blocks both rows; the way south (west end of the bridge) cannot be reached.
  - [ ] The couple faces west again after talking, towards the invisible Kecleon.

- [ ] **Route 119: Wally's battle** — partly validated in the emulator (2026-12-14): stepping on (25, 31), Wally walks across the bridge, his lines fit the box and the battle starts with Altaria (Lv. 37); in a test build without the battle, he gives HM02 Fly, his lines fit and he flies away. Pending:
  - [ ] The trigger also works from (26, 31); after a loss the battle starts again on the next visit; after the win the scene does not repeat.
  - [ ] Wally's team matches the world viewer (Trainers mode); Gardevoir's Trace works.
  - [ ] Fly can be used with the Feather Badge; Scott no longer appears.

- [ ] **Weather Institute without Team Aqua** — partly validated in the emulator (2026-12-14): 1F has the two workers and no Grunts; on 2F (test build with the Route 119 state already set) there is no Team Aqua, the scientist gives Castform and his new lines fit the box. Pending:
  - [ ] On Route 119, the bridge by the institute (x 13, y 33–34) is free, with no Grunts.
  - [ ] Entering the institute from Route 119 in a normal game: no Grunts on 1F or 2F; the scientist gives Castform (Lv. 30, holding Mystic Water) once, then talks about the rain.
  - [ ] The 1F worker's new line and the little boy's line read well.

- [ ] **Route 119 wild Pokémon (water)** — in-game testing pending:
  - [ ] Surfing (Lv. 31–34): Floatzel and Bibarel most often, rarely Masquerain and Golduck; no Tentacool.
  - [ ] Rod level 1: Magikarp only. Rod level 2: Magikarp, Basculin Red-Striped and Corphish, rarely Feebas (Lv. 20–25). Rod level 3: also Basculin Blue-Striped and Crawdaunt, rarely Gyarados; never Carvanha, Sharpedo or Tentacool.
  - [ ] The DexNav and the Pokédex area screen show them on Route 119.

- [ ] **Route 119 wild Pokémon (grass)** — partly validated in the emulator (2026-12-14): a wild Weepinbell Lv. 34 in the south grass. Pending:
  - [ ] By day: Weepinbell and Exeggcute most often, then Swalot and Beautifly, sometimes Croagunk, Scyther and Vigoroth, rarely Kecleon, Lv. 31–34; no Tropius, Gulpin, Wurmple, Silcoon or Cascoon.
  - [ ] At night: the same, with Dustox instead of Beautifly; surfing and fishing stay the same day and night.
  - [ ] The DexNav and the Pokédex area screen show them on Route 119.

- [ ] **Fallarbor Town: Desert Underpass entrance, no Battle Tent** — in-game testing pending.
  - [ ] Fallarbor shows no Battle Tent building or sign; the area in its place can be walked on and the cave entrance at (7, 3) looks right.
  - [ ] Entering the cave leads to the Desert Underpass before the Hall of Fame; leaving it puts the player back in front of the cave in Fallarbor.
  - [ ] The Pokémon Center, Mart, Cozmo's house and Move Reminder's house still lead in and back out to their own doors.
  - [ ] Escape Rope in the Desert Underpass returns to Fallarbor; the region map shows Fallarbor Town there.
  - [ ] The Fossil Maniac's tunnel ends in a rock wall (no opening, before or after the Hall of Fame) and the Fossil Maniac no longer mentions the cave-in.
  - [ ] Desert Underpass wild Pokémon, Lv. 21–25: Woobat and Ditto most often, Zubat sometimes, Golbat rarely (Lv. 23–25); never Swoobat or Crobat; the DexNav and the Pokédex area screen show them there.

- [ ] **Root and Claw Fossils without a choice** (new game needed) — in-game testing pending.
  - [ ] The fossil at the far east end of the Desert Underpass gives the Claw Fossil from the start, once, and does not come back after leaving.
  - [ ] Mirage Tower 4F has only the Root Fossil; taking it makes the tower collapse, the player lands in the Desert and no fossil falls or message about a lost fossil appears.
  - [ ] Devon Corporation 2F revives the Root Fossil into Lileep and the Claw Fossil into Anorith (Lv. 20), one at a time.

- [ ] **Route 114 trainers** — in-game testing pending.
  - [ ] South trainers (Lenny, Lucas, Angelina) at 26–27; centre (Steve, Bernie, Shane, Tyra & Ivy) and north (Nancy, Charlotte, Claude, Kai, Nolan) at 26–28.
  - [ ] Teams, moves, abilities and natures match the world viewer (Trainers mode); Tyra & Ivy is still a double battle (Gloom 27, Sudowoodo 28).
  - [ ] Later (five badges): the rematches of Lucas, Steve and Bernie (still vanilla) start correctly.

- [ ] **Route 113 trainers** — in-game testing pending.
  - [ ] Dillon, Jaylen, Sophie, Lawrence, Lao, Lung, Madeline, Wyatt and Coby have two Pokémon at 27–29, and Tori & Tia is still a double battle (Spinda 27, Ditto 27); teams, moves, abilities and natures match the world viewer (Trainers mode).
  - [ ] Lao and Lung (buried) still jump out of the ash when the player walks next to them.
  - [ ] Later (five badges): the rematches of Lao and Madeline (still vanilla) start correctly.

- [ ] **Single Fishing Rod** — level 1 (Petalburg fisherman) tested in-game (2026-12-10); the baits are pending.
  - [ ] The Route 118 fisherman: YES → "Let me fix a GOOD BAIT on your ROD!", jingle and "{PLAYER}'s FISHING ROD got a GOOD BAIT!"; no new item in the Bag; talking again gives the GOOD BAIT line. NO gives "Don't you like to fish?".
  - [ ] After the GOOD BAIT, fishing gives both Old Rod and Good Rod species and bites more often; after the Mossdeep SUPER BAIT, Super Rod species appear too and every cast gets a bite.
  - [ ] Without the rod from Petalburg, the Route 118 (or Mossdeep) fisherman gives the FISHING ROD first, then the bait; the Petalburg fisherman afterwards only asks how the fishing is.
  - [ ] The texts fit the boxes; the FISHING ROD works from SELECT and the registered item list.

- [ ] **Deep Petalburg Woods night table** — in-game testing pending (play between 19:00 and 06:00 by the game clock).
  - [ ] At night, the tall grass gives Spinarak, Phantump, Venipede, Pumpkaboo and Carnivine (Lv. 13–16), never Beedrill; Phantump, Pumpkaboo and Carnivine never appear by day.
  - [ ] By day the table is Venipede, Spinarak, Beedrill and Tangela; fishing in the pond is the same by day and at night.
  - [ ] The DexNav and the Pokédex area screen show the new species in Deep Petalburg Woods at night.

- [ ] **Petalburg City Miltank trade** — in-game testing pending.
  - [ ] A man stands at x 21, y 25, beside the door of the southern house, without blocking it.
  - [ ] He asks for a Tauros; refusing or offering another Pokémon gives the right text and no trade.
  - [ ] Giving a Tauros plays the trade scene; Miltank (MOOMOO, OT DALE) comes at the Tauros's level, holding Moomoo Milk.
  - [ ] Afterwards he only thanks the player, and the trade cannot be repeated.

- [ ] **No Match Call or Repel message during DexNav searches** — in-game testing pending (the Match Call check needs the PokéNav and registered trainers).
  - [ ] Walking for a long time during DexNav searches never brings a Match Call while the search is running.
  - [ ] Calls still come normally when no search is running, and after a search ends.
  - [ ] With a Repel about to wear off, a DexNav search is never interrupted by the "wore off" message; the message comes after the search ends, and the Repel still blocks weaker wild Pokémon until then.

- [ ] **DexNav shaking grass without background** — in-game testing pending.
  - [ ] In Deep Petalburg Woods, a DexNav search in tall grass shows only the shaking blades, with the fogged ground around them and no square, from the first frame.
  - [ ] On a map without fog, the shaking grass looks as before.
  - [ ] Jumping a ledge into long grass shows the same effect as before.

- [ ] **DexNav info panel** — in-game testing pending.
  - [ ] The screen has the summary screen's look (dark grid background, grey labels, light boxes), and the type icons fit inside the TYPE box.
  - [ ] The right column shows species, type and EV yield, and the bottom strip the Hidden Ability and the held items, all inside their boxes with no text cut off.
  - [ ] A species with two items (e.g. Foongus) shows both on two lines, the most likely first, with the chances; one item shows a single line; none shows "None".
  - [ ] The Hidden Ability shows for species not yet caught; unseen species show dashes.
  - [ ] There is no Hidden box; Up from the water row goes to the last land row and Down from it goes back to the water row, with the cursor on a valid slot.
  - [ ] The top bar shows the registered species on the left and the A button with SEARCH on the right (no map name); A still starts the search.
  - [ ] Item names are in capital letters.
  - [ ] The R icon is in place, and the "captured all" Poké Ball symbols show next to the WATER and LAND labels.
  - [ ] Searching a species and catching it still works; a found item matches the chances shown.

- [ ] **EV total on the summary screen** — in-game testing pending.
  - [ ] Skills page, EV view (A twice): the EXP row shows the EV total / 510, both labels read "EVS" and the bar is orange, filled in proportion to the total.
  - [ ] A Pokémon with 0 EVs shows 0 / 510 and an empty bar; one with 510 shows a full bar.
  - [ ] Pressing A again, switching Pokémon (UP/DOWN) or changing page restores the EXP values, both "EXP" labels and the teal bar.

- [ ] **Party screen redesign** — in-game testing pending.
  - [ ] The party screen has the dark grid background and light boxes; the cursor box is blue, fainted Pokémon pink, a Pokémon being switched green, empty slots dark.
  - [ ] Up and Down wrap around the party and never stop on a Cancel or Confirm position, in the field and in single and double battles.
  - [ ] The bottom right corner shows B CANCEL, and B cancels; after a faint in battle the hint is not shown.
  - [ ] In Scott's challenges and the Battle Frontier, the corner also shows START CONFIRM; START with too few Pokémon shows the error message, with the right number it confirms. The cursor stays on the last Pokémon chosen.
  - [ ] Item use, Give, Softboiled, move tutors and the multi battle partner screen still look and work correctly.
  - [ ] Message boxes, action menus and Yes/No boxes in the party screen have the light grey frame of the hint box, whatever frame is chosen in the options; outside the party screen the chosen frame is unchanged.
  - [ ] Long messages in the narrower message box (e.g. "Send which POKéMON to the PC?") fit on one line.

- [ ] **Ledge landing check** — in-game testing pending.
  - [ ] With an NPC standing just past a ledge, walking into the ledge does not jump; the player bumps and stays on the tile before the ledge.
  - [ ] With the landing tile free, ledges jump as before, on foot and on the Bike; the following Pokémon does not block the jump.
  - [ ] A decorative Pokémon object on the landing tile blocks the jump like an NPC.
  - ✅ Surfing on the west Route 102 pond into its right bank (x 34, y 4–7) does not jump the ledge; the player stays on the water (emulator, 2026-12-12).

- [ ] **No freeze after choosing a Pokémon to replace a fainted one** — in-game testing pending.
  - [ ] In a trainer battle, when one of your Pokémon faints, choosing the next one quickly (pressing A right away) and attacking: the first move of the turn, yours or the opponent's, plays and the battle goes on (e.g. the Grunt at the Deep Petalburg Woods opening, or Roxanne).
  - [ ] The opponent's KO animation still plays when your Pokémon faints.

- [ ] **Registered item list** (new game recommended) — in-game testing pending.
  - [ ] REGISTER on several key items: each shows the SELECT icon in the Bag; DESELECT removes the icon; the 11th item shows the "No more items can be registered" message and the Bag keeps working.
  - [ ] SELECT with no item registered shows the usual message; with one item it uses it at once (e.g. the BIKE).
  - [ ] SELECT with two or more items opens the list at the top right with the hint line at the bottom; long item names fit; with more than 6 items the scroll arrows appear and scrolling works.
  - [ ] In the list: A uses the item (BIKE, rods, Itemfinder/Dowsing, etc.); B and SELECT close it and the player can move again; NPCs do not move while it is open.
  - [ ] L and R mark the highlighted item with the L/R icon; pressing again removes it; giving L to another item moves the L icon; an item cannot have both.
  - [ ] START picks an item up (blue name), A or START drops it in the new place, B cancels; the order is kept after closing and after saving and reloading.
  - [ ] Holding SELECT and pressing L or R uses the shortcut item (on foot, on the BIKE, while surfing); with no shortcut, the failure sound plays; releasing SELECT afterwards does not open the list.
  - [ ] While SELECT is held, R does not start a DexNav search and L does not switch the Bike mode; with BUTTON MODE L=A, SELECT + L does not talk to NPCs, and in the list L does not use the item.
  - [ ] Tossing or losing a registered item removes it from the list and its shortcut.
  - [ ] SELECT does nothing unexpected in the Union Room, Battle Pyramid and Battle Pike.

- [ ] **Single Bike with two modes** — in-game testing pending.
  - [ ] Rydel: answering YES gives the BIKE after his "ridiculously far" lines; answering NO, he jokes that the filthy shoes give it away and gives the BIKE anyway; then he explains both modes and L. Talking to him again gives the reminder line. The texts fit the box.
  - [ ] The BIKE is in Key Items with the new description; it can be registered to SELECT and used from there.
  - [ ] The first ride is in Mach mode (fast, can cross cracked floors and climb sandy slopes); L switches to Acro mode with the bell sound (wheelies with B, bunny hops, rails and bumpy slopes work) and back.
  - [ ] Getting off and on again, and after saving and reloading, the BIKE keeps the last mode.
  - [ ] L does nothing during a wheelie or bunny hop, on a rail, a bumpy slope, a muddy slope or a cracked floor.
  - [ ] With BUTTON MODE L=A: on the BIKE, L switches the mode and does not talk to NPCs; A still does; on foot, L works as A.
  - [ ] The sprite is the same in both modes and looks right when moving fast, turning, doing wheelies and with a following Pokémon hidden/restored.
  - [ ] The Cycling Road (Route 110) time challenge starts when entering in Mach mode and not in Acro mode.

- [ ] **No extra save confirmation** — in-game testing pending.
  - [ ] Saving over your own game: after "Would you like to save the game?" → YES, it saves at once, with no "already a saved file" question.
  - [ ] The first save on an empty save file works.
  - [ ] Starting a new game over an existing save and saving still shows the "different game file" warning, with NO selected by default; NO cancels without saving.

- [ ] **Automatic field moves** — in-game testing pending.
  - [ ] The Options menu shows FIELD MOVES (AUTO/ASK) instead of BATTLE STYLE, AUTO on a new game; the choice is kept after closing the menu and after saving and reloading; battles are still SET.
  - [ ] With AUTO, walking into a Cut tree or a Rock Smash rock (badge and a Pokémon that knows or can learn the move) cuts/smashes it with the animation and no text; Rock Smash encounters and items still happen.
  - [ ] With AUTO, walking into a Strength boulder activates Strength with no text and the boulder is pushed while the direction is held.
  - [ ] With AUTO, walking into surfable water starts surfing (also from the bike); fast currents do not; surfing north into a waterfall climbs it; walking into a climbable wall climbs it.
  - [ ] Without the badge or a suitable Pokémon, the player only bumps into the obstacle, with no message; pressing A shows the usual message.
  - [ ] With ASK, nothing is automatic and pressing A asks as before.
  - [ ] Walking along a shore or past trees without pushing into them never triggers a field move; the following Pokémon behaves correctly during Cut/Rock Smash.
  - [ ] Dive is not automatic; DexNav searching (creeping) never triggers a field move.

- [ ] **"Can Learn" field moves** — in-game testing pending.
  - [ ] With HM01 in the Bag, the Stone Badge and a party Pokémon that can learn Cut but does not know it, interacting with a Cut tree asks to use CUT, names that Pokémon and cuts the tree.
  - [ ] Without the badge, or with no Pokémon that knows or can learn the move, the tree shows the usual message and is not cut.
  - [ ] A Pokémon that knows the move is chosen before one that only can learn it; if the chosen Pokémon is the following Pokémon, it performs the move.
  - [ ] The same works for Rock Smash, Strength, Surf (facing water), Waterfall, Dive (down and surfacing) and Rock Climb, each with its HM and badge.
  - [ ] FLY appears in the party menu for a Pokémon that can learn it while HM02 is in the Bag; without the Feather Badge it shows the badge message; with it, the Fly map opens and the flight works.
  - [ ] Eggs never count, and Flash still needs a Pokémon that knows it.

- [ ] **Faster battle pauses** — in-game testing pending.
  - [ ] Messages that advance on their own in battle ("It's super effective!", "A critical hit!", stat changes, weather, abilities) stay on screen long enough to read, with INSTANT and with FAST text.
  - [ ] The move animation starts right after "X used Y!", with the text still shown.
  - [ ] In rain, sun, sandstorm or snow, the weather indicator appears at once when choosing a move and does not overlap other battle elements.
  - [ ] Double battles, trainer intros, Exp. gain and catching a Pokémon play without anything being cut off.

- [ ] **Route 103 Psyduck surf blocker** — in-game testing pending.
  - [ ] Nine Psyducks show on the west beach (positions in `data/maps/Route103/map.json`) with correct sprites.
  - [ ] With Surf usable, the sea cannot be entered from the west beach, and surfing from the east side cannot land on it.
  - [ ] Talking to a Psyduck plays its cry and shows the headache message; without the Soothing Tea nothing else happens.
  - [ ] The old woman at (44, 7) on the east side gives the Soothing Tea once, then reminds the player; after the Psyducks are cured she thanks the player.
  - [ ] With the Soothing Tea, answering yes removes the item and all nine Psyducks; they stay gone after leaving and coming back.
  - [ ] Wild Psyduck (Lv. 4) can appear, rarely, in the Route 103 grass.
  - [ ] The Soothing Tea shows in the Key Items pocket with the Tea icon and its description.
  - [ ] The boy at (20, 10) stays on his tile and looks around; he never shares a tile with a Psyduck.

- [ ] **Deep Petalburg Woods trainers** — in-game testing pending.
  - [ ] Shelly leads with Frillish holding a Damp Rock and sets up rain with Rain Dance; Carvanha and Mantyke (her ace, last) follow; the IVs and EVs match the world viewer.
  - [ ] The five Grunts, Liam and Rory have the natures and IVs shown in the world viewer.
  - [ ] Fisherman Miles (west shore of the pond, x 27, y 22) spots the player coming from the west and fights with Basculin Red-Striped and Blue-Striped; his texts and team match the world viewer.
  - [ ] Hex Maniac Selene (near the entrance, x 7, y 17) spots the player coming from the west and fights with Phantump, Pumpkaboo and Carnivine; her after-battle text says ghosts only wander the woods at night.
  - [ ] Neither trainer blocks the path, and the Grunt at x 27, y 24 can still spot the player.

- [ ] **Escape Rope in Deep Petalburg Woods** — in-game testing pending.
  - [ ] The item ball at x 12, y 4 (north-west nook) gives an Escape Rope once and does not come back.
  - [ ] The Escape Rope can be used in Deep Petalburg Woods and takes the player to the last Pokémon Center.

- [ ] **Petalburg Woods entrance Grunt levels** — in-game testing pending.
  - [ ] The Grunt at the Deep Petalburg Woods opening (x 45, y 14) has Corphish 18 (Knock Off, Bubble Beam, Taunt, Harden) and Carvanha 18 (Bite, Aqua Jet, Poison Fang, Scary Face).

- [ ] **Picnicker Hazel levels** — in-game testing pending.
  - [ ] Hazel (Petalburg Woods, x 32, y 29) has Oddish 17 (Mega Drain, Acid, Stun Spore, Poison Powder) and Skitty 18 (Fake Out, Disarming Voice, Fury Swipes, Sing).

- [ ] **AI use of stat-lowering moves** — in-game testing pending.
  - [ ] Tucker's Quilava (Scott's challenge, Rustboro City) uses Leer or Smokescreen at most once each, then attacks.
  - [ ] Tucker's three teams have the IVs and EVs shown in the world viewer; Tyrogue has Fake Out, Low Sweep, Focus Energy and Tackle (no Bulk Up).
  - [ ] A trainer that can KO the player's Pokémon in two hits attacks instead of using Leer, Growl or Tail Whip.
  - [ ] Gym Leaders and rivals still use a stat-lowering move once when it helps (e.g. early in the battle).

- [ ] **Rustboro Gym levels raised by 3** — in-game testing pending.
  - [ ] Josh, Tommy, Marc, Jade and Slate have Lv. 13–15 Pokémon, with the natures shown in the world viewer; Jade has Aron and Binacle, Slate has Lunatone and Roggenrola with Rock Tomb; Roxanne has Geodude 15, Dwebble 16, Cranidos 16, Nosepass 18 (Oran Berry, Stealth Rock and Thunder Wave) and uses no Potions.
  - [ ] The difficulty feels right for a player arriving after Route 116, Rusturf Tunnel and the Team Aqua Grunts.
  - [ ] The Rustboro rival (south exit, after Roxanne) has Pidgey 16, Venipede 16 and the evolved starter at 18 holding a Sitrus Berry, with the natures, abilities and EVs shown in the world viewer; May no longer sets up on the first turn.

- [ ] **Rustboro City layout update and urban encounters** — in-game testing pending.
  - [ ] The four tall grass patches (x 8–9, y 18–21; x 33–34, y 27–29 and 33–36; x 4–5, y 43–51; x 21–29, y 51–52) look right and give Rattata, Pidove, Trubbish, Meowth and Skitty (Lv. 7–9), day and night.
  - [ ] Cutter's house (door at (10, 38)) and the south-west flat (door at (9, 51)) can be entered, and leaving them puts the player outside the right door.
  - [ ] The boy (11, 41) and the little boy and girl (23, 49), (24, 49) can be talked to.
  - [ ] The robbery, rival and Scott scenes still play correctly; stepping on the rival trigger at (12, 53) or (13, 53), the rival walks along row 52 (not through the flat) and faces the player.
  - [ ] The DexNav and the Pokédex area screen show the new species in Rustboro City.

- [ ] **Route 116 grass table (fourth pass)** — Route 116 tested in-game (2026-12-10); the DexNav check is pending.
  - [ ] The DexNav and the Pokédex area screen show the new species on Route 116.

- [ ] **Feebas fishing spots removed** — in-game testing pending.
  - [ ] Fishing many times along Route 119 never gives Feebas; the normal Route 119 fishing table is used.
  - [ ] Fishing with the Good Rod in Meteor Falls sometimes gives Feebas (Lv. 20–25, about 3% of bites).
  - [ ] The Good Rod still works elsewhere (for example Route 118: Magikarp, Tentacool, rarely Carvanha).

- [ ] **Wild encounter redistribution (grass, caves and Rock Smash)** — in-game testing pending. Tables in `src/data/wild_encounters.json` and the world viewer; water tables are not part of this change. The tables are data: the in-game checks below cover only a sample and the cases that depend on special rules; every other table is checked against the world viewer (`tools/breezy/world_viewer/`) instead of route by route in-game. Feebas is covered by "Feebas fishing spots removed" and Rock Smash at night by "Time-of-day wild encounters" below.
  - [ ] Meteor Falls (every room except the entrance room 1F_1R, grass): Solrock from 06:00 to 19:00, Lunatone from 19:00 to 06:00.

- [ ] **Summary-screen Move Reminder disabled** (`P_SUMMARY_SCREEN_MOVE_RELEARNER = FALSE`) — the moves page of the summary screen no longer shows the option to relearn moves; the Fallarbor Move Reminder still works.

- [ ] **Move Reminder price** (Fallarbor Town) — in-game testing pending.
  - [ ] The NPC introduces himself as MOVE REMINDER and asks for ¥500, with the money box visible.
  - [ ] With less than ¥500, he refuses and no Pokémon can be chosen.
  - [ ] With ¥500 or more, a move is taught and exactly ¥500 is removed.
  - [ ] Cancelling the Pokémon or move selection does not remove money.
  - [ ] No text overflows its box.

- [ ] **Move Tutors price** (¥250, reusable) — in-game testing pending.
  - [ ] After accepting, the tutor asks for ¥250 with the money box visible.
  - [ ] With less than ¥250, the tutor refuses ("You don't have enough money").
  - [ ] Teaching a move removes exactly ¥250 and shows "{PLAYER} paid ¥250."
  - [ ] Cancelling the Pokémon selection, or choosing a Pokémon that cannot learn the move, does not remove money.
  - [ ] The same tutor can teach the move again to another Pokémon.
  - [ ] The "This move can be learned only once" prompt no longer appears.

- [ ] **Trade evolutions at level 36** (`P_TRADE_EVO_LEVEL = 36`) — a Kadabra (or another species from the table in `pokemon.md`) evolves when it reaches level 36, and the Pokédex/summary shows no errors; a Graveler at level 35 does not evolve.

- [ ] **Ground items back to the item ball sprite** (bag sprite reverted) — in-game testing pending.
  - [ ] A non-ball item on the ground (e.g. Route 104 Potion) shows the item ball sprite again and can be picked up.
  - [ ] The Route 101 intro with Birch's bag still shows the bag.

- [ ] **Dowsing Machine removed** — in-game testing pending.
  - [ ] Birch's Pokédex rating at 30–39 species shows the new text.

- [ ] **Generations I–VI only** (new save required) — in-game testing pending.
  - [ ] A new game starts and saves/loads correctly.
  - [ ] The Hoenn Pokédex opens and lists entries as before.
  - [ ] Wild encounters and trainer battles work as before (no missing or "?" Pokémon).

- [ ] **National Pokédex without later-generation gaps** (needs the National Pokédex, e.g. via the debug menu) — in-game testing pending.
  - [ ] In numerical order, the list ends at the last seen Pokémon up to #721; no blank entries appear after #721.
  - [ ] After seeing a kept later-generation evolution (e.g. Kingambit), it appears in the list with its official number, right after the Gen I–VI entries.
  - [ ] Scrolling, opening entries and switching between Hoenn and National mode work normally.

- [ ] **National Pokédex completion** (needs the debug menu to fill the Pokédex) — in-game testing pending.
  - [ ] With every available non-mythical Pokémon caught, the Diploma shows the National Pokédex text.

- [ ] **Gigantamax and Tera forms disabled** — in-game testing pending.
  - [ ] The game builds, and Pokémon that had a Gigantamax form (e.g. Charizard, Butterfree, Lapras) still appear and battle normally.

- [ ] **Later-generation evolution methods** (Pokémon and items via the debug menu) — in-game testing pending.
  - [ ] Ursaring evolves into Ursaluna at level 36.
  - [ ] Stantler evolves into Wyrdeer at level 36.
  - [ ] Using a Leader's Crest on Bisharp from the Bag evolves it into Kingambit; on other Pokémon it has no effect.
  - [ ] Primeape evolves into Annihilape when it levels up knowing Rage Fist (learned at level 35).

- [ ] **Secret Bases cannot be created** — in-game testing pending.
  - [ ] A Pokémon that knows Secret Power does not show SECRET POWER in the party menu.
  - [ ] Facing a former entrance (e.g. the tree or rock indents on Route 111/119) and pressing A does nothing.
  - [ ] Secret Power still works as a battle move.

- [ ] **Secret Base dialogue** — in-game testing pending.
  - [ ] Route 111: the Secret Power man gives the TM, shows the new explanation and leaves; the Slateport TM salesman appears afterwards.
  - [ ] Route 119: the boy in the tall grass and the TRAINER TIPS sign show the new text.
  - [ ] Mossdeep City ninja boy's house: the woman (before and after the Hall of Fame) and the boy show the new text.
  - [ ] Fortree City decoration shop: the girl shows the new text.
  - [ ] No text overflows its box.

- [ ] **Secret Base save data reduced** (new save required) — in-game testing pending.
  - [ ] A new game starts, saves and loads correctly, including after visiting several maps.
  - [ ] The PC in the player's room: DECORATION menu opens, and a DOLL can be placed and put away.
  - [ ] Watching TV works without errors.

- [ ] **Fortree City Decoration Shop** — in-game testing pending.
  - [ ] The two clerks, the Pokéfan and the girl show their new text and no shop menu opens.

- [ ] **Slateport City decoration clerk** — in-game testing pending.
  - [ ] The decoration clerk shows the new text (before and after receiving TM Secret Power) and no shop menu opens.
  - [ ] The girl near the market shows her default line, also after receiving TM Secret Power.
  - [ ] The doll clerk and the TM clerk still work.

- [ ] **Lilycove Department Store 5F** — in-game testing pending.
  - [ ] The poster and mat clerks show their new text and no shop menu opens.
  - [ ] The doll and cushion clerks still sell their items.
  - [ ] The woman by the rooftop stairs talks about cushions.

- [ ] **Lilycove Department Store Rooftop** (needs the Lilycove clear-out sale PokéNews) — in-game testing pending.
  - [ ] During the sale, the sale woman shows the sold-out text and no shop menu opens.
  - [ ] The vending machine still works.

- [ ] **Route 104 flower shop Berries** — in-game testing pending.
  - [ ] Without any Gym Badge, the first talk with the owner shows her introduction and the Berry question, then opens a shop with the 14 Berries at ¥20 each.
  - [ ] Leaving and coming back, she stands at the counter and opens the shop directly.
  - [ ] Bought Berries go to the Berries pocket and can be used (e.g. an EV-reducing Berry lowers EVs).

- [ ] **Route 113 Glass Workshop** — in-game testing pending.
  - [ ] The menu lists the five flutes and EXIT only.
  - [ ] Each flute gives the right flute and subtracts the right amount of ash.
  - [ ] EXIT and the B button close the menu with the usual message.

- [ ] **TM list up to Generation IX** (new save required) — in-game testing pending.
  - [ ] The game builds (TM item aliases, held item size assert, save size assert) and a new game starts, saves and loads correctly.
  - [ ] Via the debug menu, TM93 (Hone Claws), a TM above TM255 (e.g. TM300 Upper Hand) and an HM all appear in the TM/HM pocket with the right number, move name and type colour.
  - [ ] TM93–TM300 show their move's description in the Bag, wrapped to at most three lines with no text outside the box: a short one (e.g. TM96 Telekinesis), long ones expected to use the narrow font (e.g. TM98 Sludge Wave, TM287 Triple Axel) and TM198 Uproar (expected to use the narrower font). The same TM descriptions also look right in a shop and in the PC item storage.
  - [ ] A new TM can be taught to a compatible Pokémon (e.g. Poochyena: Fire Fang) and is refused by an incompatible one.
  - [ ] With many TMs in the pocket (e.g. more than 255 via the debug menu, if possible), scrolling to the end, the cursor position after closing and reopening the Bag, and the Bag in a wild battle all work.
  - [ ] A Pokémon holding an item with a high ID can be stored in the PC and taken out still holding it (held item field now 11 bits).

- [ ] **Poké Mart stock by badge count** — in-game testing pending.
  - [ ] Oldale Mart before the adventure starts: Potion, Antidote, Paralyze Heal, Awakening, Burn Heal, Ice Heal and no Poké Balls; afterwards, Poké Ball added.
  - [ ] With 0 badges, a Mart (e.g. Petalburg) shows only the 0-badge items plus its specials (Poké Doll, Honey); after the first badge, Great Ball, Super Potion, Repel, Escape Rope and Lure appear; check a later tier too (e.g. 3 badges: Revive, Super Repel, Super Lure, Ether).
  - [ ] Each Mart shows its special items (world viewer), e.g. Rustboro Timer/Repeat Ball and Honey, Verdanturf Nest Ball and Fluffy Tail, Mossdeep Dive Ball.
  - [ ] Lavaridge sells Revive even with fewer than 3 badges.
  - [ ] Buying works normally (prices, quantity, bonus Premier Ball for 10 Poké Balls) and the list scrolls correctly with many items.
  - [ ] Lilycove Department Store 2F hides items the player does not have the badges for.

- [ ] **X items removed** — in-game testing pending.
  - [ ] The new ground items are found (world viewer: Route 103 Super Potion, Petalburg Woods Honey, Rustboro Pond Ether, Rustboro City Super Potion, Route 116 Great Ball, Mauville City Revive, Route 110 second Elixir) and stay picked up after leaving the map. On a save where the old item was already picked up, the ball does not come back.
  - [ ] No Poké Mart sells X items, Dire Hit or Guard Spec.; Trainer Hill sells only healing items.
  - [ ] The right clerk on Lilycove Department Store 3F says the counter is being restocked; the left clerk still sells vitamins.
  - [ ] The rewritten lines (Lavaridge, Mauville and Verdanturf Marts) fit the text box.

- [ ] **TM70 Flash** — in-game testing pending.
  - [ ] The Granite Cave 1F Hiker gives TM70 Flash and shows the new explanation.
  - [ ] Flash can be used in Granite Cave without the Knuckle Badge.
  - [ ] Flash can be forgotten like any other move.

- [ ] **HM05 Rock Climb from Scott in Dewford Town** — in-game testing pending.
  - [ ] Scott is not outside the Dewford Gym before Brawly is defeated.
  - [ ] After defeating Brawly, the badge text mentions ROCK CLIMB, and Scott is outside the Gym when the player leaves.
  - [ ] Talking to Scott from each side gives HM05 Rock Climb; he walks away without walking through the player and does not reappear.
  - [ ] With a full TM/HM pocket (if reachable), Scott shows the full-bag text and gives the HM on a later talk.
  - [ ] Before the Knuckle Badge, choosing Rock Climb in the party menu shows the "new badge needed" message; after it, it shows "can't use here" (no climbable walls exist yet).
  - [ ] The Battle Point reward at Scott's House is unchanged (not testable until the Battle Frontier).

- [ ] **Rock Climb walls (General tileset)** — partly tested in-game (2026-12-10) on the Route 116 test wall (one `0x1A1` tile at (54, 8)); the remaining checks are pending.
  - [ ] In Porymap, metatiles `0x036`, `0x037`, `0x1A1` and `0x1A9` look like the normal rock-cliff faces with small rounded handholds, and show behavior `MB_ROCK_CLIMB`.
  - [ ] Maps that use the General tileset look unchanged (no handholds on normal cliffs, Secret Base tree and cave entrances unchanged).
  - [ ] The same works from the party menu (Rock Climb option while facing a wall).
  - [ ] Climbing works upward and downward, over a one-tile face (`0x036`/`0x037`) and a two-tile face (`0x1A1` over `0x1A9`). ✅ Upward and downward over a single `0x1A1` tile (Route 116); the other metatiles are not placed in any map yet.
  - [ ] The player has the correct elevation at the top and at the bottom (walks behind/in front of objects correctly, cannot walk through cliffs).
  - [ ] Without the Knuckle Badge or without a Pokémon that knows Rock Climb, pressing A on a wall shows the "cliff is steep" text and nothing happens. ✅ Without the badge the wall cannot be climbed; the message and the case without a Pokémon that knows Rock Climb were not checked.
  - [ ] Climbing while on the Bike, and with a following Pokémon, ends with the player on foot and the follower back to normal.

- [ ] **Trick House final reward** — in-game testing pending.
  - [ ] After the eighth puzzle, the Trick Master gives TM92 Trick Room (no tent menu), explains it, then says farewell and leaves.
  - [ ] If the bag is full (if reachable), Mechadoll 5 at the entrance gives TM92 on a later visit.

- [ ] **Lilycove Museum 2F reward** (needs all five contest paintings) — in-game testing pending.
  - [ ] The curator gives a Prism Scale and afterwards uses his usual "honor to have you visit" line.
  - [ ] Using the Prism Scale on a Feebas from the Bag evolves it into Milotic.

- [ ] **Scott's House streak rewards** (needs Battle Tower win streaks) — in-game testing pending.
  - [ ] After 50 wins in a row, Scott gives a Pearl String; after 100 wins in a row, a Big Nugget.
  - [ ] Each reward is given only once.

- [ ] **Held-item evolutions from the Bag** (`I_USE_EVO_HELD_ITEMS_FROM_BAG = TRUE`) — in-game testing pending.
  - [ ] Using a Metal Coat on an Onix (e.g. via the debug menu) evolves it into Steelix.
  - [ ] Using a Razor Fang on a Gligar evolves it only at night.
  - [ ] A Metal Coat can still be given to a Pokémon to hold.

- [ ] **Larger Bag pockets** (new save required) — in-game testing pending.
  - [ ] A new game starts, saves and loads correctly.
  - [ ] The Items pocket holds more than 30 different items (e.g. via the debug menu) and scrolls correctly to the end.
  - [ ] Buying, selling, giving and depositing items in the PC still work with a full-length pocket.
  - [ ] The Bag opened in a wild battle still lists items correctly.

- [ ] **Auto-sorted Bag pockets** — in-game testing pending.
  - [ ] Opening the Bag shows the Items pocket grouped by type (e.g. Potions together, X items together), alphabetical within each group.
  - [ ] A newly obtained item appears in its group, not at the end.
  - [ ] The Poké Balls pocket lists Poké Ball, Great Ball, Ultra Ball… in that order regardless of the order they were obtained.
  - [ ] SELECT does not start a swap in the Items and Poké Balls pockets; it still works in Key Items.
  - [ ] Using or tossing an item keeps the cursor in a sensible position.

- [ ] **Consumable Escape Rope** (`I_KEY_ESCAPE_ROPE = GEN_7`) — in-game testing pending.
  - [ ] Poké Marts sell the Escape Rope for ¥550, and it can be bought more than once.
  - [ ] It goes to the Items pocket (grouped with field items such as Repels).
  - [ ] Using it in a cave returns the player to the entrance and removes one from the Bag.

- [ ] **New opening and Mom's beginner pack** (new game required) — in-game testing pending.
  - [ ] Mom's first Match Call has no reference to Dad.

- [ ] **Match Call from the start** (new game required) — in-game testing pending.
  - [ ] Mom's beginner pack: she explains Match Call; right after, the PokéNav menu has Match Call and Mom is listed in it.
  - [ ] Beating Calvin (Route 102) registers him in Match Call after the battle (registration line and fanfare); he is listed with his location.
  - [ ] Mr. Stone is not listed before meeting him; after Devon Corporation 3F he is, and his first call says he registered his number in his office.
  - [ ] Leaving Devon Corporation after Mr. Stone: no scientist scene; the map name popup shows normally; the rival battle at the south exit and the Route 104 events still happen.
  - [ ] Talking to Prof. Birch in the lab registers him once; afterwards he rates the Pokédex as before.
  - [ ] Registered trainers do not offer rematches before 5 badges.

- [ ] **Mom reacts to Gym Badges** — in-game testing pending.
  - [ ] Talking to Mom after earning a badge shows that badge's line once, then she heals the party; talking again shows only the heal.
  - [ ] With several new badges at once, she shows each badge's line in order.
  - [ ] With the Balance Badge she still gives the Amulet Coin, with the new line.

- [ ] **Mom gives the S.S. Ticket** (after the Hall of Fame) — in-game testing pending.
  - [ ] Back home after the Hall of Fame, Mom (not Dad) notices the player, walks up, gives the S.S. Ticket and talks about the ports; Dad never appears.
  - [ ] The Latios/Latias TV news follows as before (male and female player).

- [ ] **Mom's Delcatty and Persian** — in-game testing pending.
  - [ ] Both appear on the ground floor of the player's house (male and female player) with correct sprites and colours, and move around a little. Retest: they must stand still between steps (no walking in place). First test: they walked in place between steps ("moonwalking"); fixed with `OW_MON_WANDER_WALK = FALSE` (see `gameplay.md`).
  - [ ] They do not appear in the rival's house.
  - [ ] Talking to each plays its cry and its line.
  - [ ] The intro scenes (arrival with Mom, TV news), the badge talks and the S.S. Ticket scene are not blocked or broken by them.

- [ ] **Wally's first battle in Petalburg City** (new game required) — in-game testing pending.
  - [ ] Arriving from Route 102, Wally stands at the west entrance; no Gym boy scene and no catching tutorial.
  - [ ] Walking west on each of the four rows (y 10–13 at x 8), Wally notices the player, walks up correctly and the battle starts after his lines.
  - [ ] His intro says he is a beginner Trainer who caught his first Pokémon recently; the text fits in the boxes.
  - [ ] After winning, the screen fades, Wally is gone and the west exit to Route 104 is open; Scott's scene still happens further west. Retest: after the fade the colours must be normal for the time of day. First test: the screen stayed much darker after the fade until the player changed maps; fixed by using `fadescreenswapbuffers` (see "In-place fades" in `gameplay.md`).
  - [ ] Wally sends Swablu first and keeps Ralts (his ace) for last; the battle is harder than before but fair for a player who fought the Route 102 trainers.
  - [ ] Losing sends the player to the Pokémon Center, and the scene starts again when walking west.
  - [ ] Wally's mother is no longer in the city; Wally's parents' lines talk about the battle.
  - [ ] Prof. Birch still moves between his lab, Route 101 and Route 103 on later days.

- [ ] **Deep Petalburg Woods sketch** — in-game testing pending.
  - [ ] Petalburg Woods and other shaded maps look as before.
  - [ ] All paths, tall grass and the pond shore can be walked; the pond cannot be entered; no wild encounters in the tall grass.
  - [ ] Trees on tall grass block on both halves of the trunk (no walking into the left half); the tall grass at x 0–3, y 19 near the entrance can be walked on.
  - [ ] Grunt 3 (x 31, y 14) spots the player on any tile of x 32–35, y 14; the pond cannot be reached without battling Grunts 1 and 3.
  - [ ] Grunt 2 sees x 20, y 14–15; Grunt 4 (now facing west) sees x 9–12, y 18; Grunt 5 sees x 22–26, y 24.

- [ ] **AI levels for Gym Leaders and notable trainers** — in-game testing pending.
  - [ ] Roxanne (and later Leaders, rivals and Admins) switch out of clearly bad matchups now and then and pick a sensible replacement.
  - [ ] Their last Pokémon is always sent out last.
  - [ ] Battles with a single Pokémon (rival on Route 103) and double battles (Tate and Liza) work normally.

- [ ] **Team Aqua robbery before the Rustboro Gym** (new game required: trainer and system flags moved) — in-game testing pending.
  - [ ] Badges, Pokédex, running shoes and other system features work normally on a new game (the system flags moved from 0x860 to 0x880).
  - [ ] Three police officers stand at x 27, y 20 (blocking the Gym door), x 13, y 16 (next to Devon Corp.) and x 28, y 35 (next to the Pokémon School); the sprite and its colours look right; the Devon and School doors can still be entered.
  - [ ] The three officers are visible (they were invisible before the FRLG sprite fix) and in colour, with a blue uniform (they were all black before the palette fix, 2026-12-10).
  - [ ] Before the robbery, the three officers say they are on alert because criminal activity has been rising lately (no mention of Team Aqua); the texts fit in the boxes.
  - [ ] When the goods are returned, the Devon employee says he will tell the police so they can stand down, then asks the player to come with him (also with a full Bag).
  - [ ] Walking north across x 18–23, y 25 on the first visit plays the robbery scene (Grunt runs off, Devon employee chases him), and the Grunt is on screen when he starts running; the officers' lines change after it.
  - [ ] Going around by the west (x 7–8 street or the west edge) and then walking across x 23, y 20–24 still plays the scene once; it never plays twice.
  - [ ] Route 116: the Grunt at x 47, y 9 spots the player from x 47, y 10–12, battles (Remoraid Lv. 11, Wingull Lv. 12), then walks into the tunnel and does not come back.
  - [ ] Rusturf Tunnel: the Grunt at x 5, y 7 spots the player on x 4, y 7 (on the way north) and battles (Seel, Tentacool, Qwilfish, Lv. 12–13); she does not block the path.
  - [ ] The Grunt holding Peeko has three Pokémon (Chinchou, Wingull Lv. 13, Carvanha Lv. 14); after his scene, both tunnel Grunts are gone.
  - [ ] Returning the goods: the officers are gone, the Gym can be entered, and Mr. Stone's request still works.
  - [ ] Before Roxanne, the rival and Scott are not at the south exit and the exit is open; after beating Roxanne, the rival waits at the south exit, the battle and then Scott's challenge work as before.
  - [ ] Beating Roxanne no longer starts the robbery scene again.
  - [ ] Rusturf Tunnel wild Pokémon: Whismur and Noibat appear (about 3 in 10 Noibat), Lv. 9–12.

- [ ] **Roxanne's new team** (Rustboro Gym) — in-game testing pending.
  - [ ] Roxanne's team (Geodude, Dwebble, Cranidos, Nosepass) matches the world viewer (Trainers mode).
  - [ ] After the battle she still gives the Stone Badge and TM39 Rock Tomb; no robbery scene starts afterwards (it now comes before the Gym).

- [ ] **Rustboro Gym trainers** — in-game testing pending.
  - [ ] Josh, Tommy and Marc have the teams shown in the world viewer (Trainers mode).
  - [ ] Picnicker Jade (x 8, y 14) and Ruin Maniac Slate (x 2, y 8) appear with the right sprites, spot the player, battle with the teams shown in the world viewer and say their post-battle lines; the texts fit in the boxes.

- [ ] **Petalburg Woods: Rock Smash rocks and Dwebble** — in-game testing pending.
  - [ ] The five rocks (x 6, y 8; x 18, y 25; x 31, y 17; x 35, y 31; x 37, y 4) are shown at the right height and block no path (the woods can still be crossed north–south and every item reached without Rock Smash).
  - [ ] With Rock Smash and the Dynamo Badge, the rocks can be smashed and sometimes start a battle with a Dwebble Lv. 18–22.
  - [ ] The rocks come back after leaving and re-entering the woods; the Cut trees still work (their flags `FLAG_TEMP_11`–`FLAG_TEMP_12` are unchanged).
  - [ ] The two new cuttable trees (x 31, y 34–35) can be cut one by one; cutting one does not remove the other or the trees at x 19, y 10–11; all come back after re-entering the map.
  - [ ] After jumping either ledge (x 14–18, y 14 or x 41–45, y 8), the player can walk back to the north exit (with Cut), also while the Combee swarm blocks the central corridor.
  - [ ] Without Cut and before the swarm, the woods can be crossed from the south-west entrance to the north exit; the Honey ball (x 37, y 22; was X Attack) and the girl NPC (x 32, y 15) are in their new places.

- [ ] **Petalburg Woods: Picnicker Hazel and Twins Tia & Nia** — in-game testing pending.
  - [ ] Twins Tia & Nia (x 12–13, y 24) spot the player on x 12–13, y 25–27 and start a double battle (Plusle and Minun Lv. 7 with no held items, then Volbeat Lv. 8 and Illumise Lv. 7) with the texts in `scripts.inc`; with only one Pokémon, the player is not stopped and talking to them shows the "only one Pokémon" text.
  - [ ] Picnicker Hazel (x 32, y 29) spots the player on x 33–35, y 29 and battles with Oddish Lv. 8 and Skitty Lv. 9; her post-battle line is shown afterwards.
  - [ ] The twins' battle is no longer too hard for a team at the usual level here (rebalanced on 2026-12-11: less paralysis; on 2026-12-14: no held items and no Thunder Wave).
  - [ ] Both trainer pics, names ("TIA & NIA", "HAZEL") and classes (Twins, Picnicker) look right in battle; no leftover Brendan/May placeholder data.
  - [ ] The Pokédex area map and the DexNav show Dwebble in Petalburg Woods.

- [ ] **Petalburg Woods: Hiker Eldon and Devon researcher text** — in-game testing pending.
  - [ ] Hiker Eldon (x 17, y 9) faces west and spots the player who comes south from the north exit; he battles with Wurmple Lv. 7 and Combee Lv. 8.
  - [ ] Right after winning he gives the Cutter hint; talking to him afterwards repeats it. The texts fit in the boxes.
  - [ ] The Devon researcher asks about COMBEE instead of SHROOMISH (both before and after the Team Aqua scene).

- [ ] **Rustboro City: mandatory rival battle and Scott's Battle Dome challenge** (new game required) — in-game testing pending.
  - [ ] After Mr. Stone's request, walking south past row 53 makes the rival come over; the battle starts with no Yes/No question, for each starter (three Pokémon, Lv. 16–18, as in the world viewer).
  - [ ] Losing to the rival whites out; back in Rustboro City the rival is waiting again and still stops the player; talking to the rival starts the battle with the rematch line.
  - [ ] After winning, the rival no longer stops the player, and Scott and Tucker are at the south exit (x 15–16, y 58).
  - [ ] Walking onto row 57 (any column, x 12–19): Scott notices the player and explains the challenge (first time only); "No" makes the player step back north; walking south again asks again.
  - [ ] From any column of row 57, the player first walks to stand right in front of Scott (from x 12–14) or Tucker (from x 17–19) and faces them; at x 15–16 the player does not move.
  - [ ] Talking to Scott or Tucker runs the same script.
  - [ ] Before each battle Scott heals the party, Tucker names his two Pokémon with a picture of each (the box closes after each line), and the party menu lets the player choose one or two Pokémon; cancelling goes back to the "ready?" question with the full party.
  - [ ] Only the chosen Pokémon battle; Frontier Brain battle music; Tucker's teams match the world viewer (retest after the early rival flags fix: before, he sent out a Lv. 2 Zigzagoon that could Dynamax).
  - [ ] After each battle the full party is back in the same order; experience, level-ups and evolutions of the chosen Pokémon are kept.
  - [ ] Losing: no whiteout, the party is healed, Scott encourages the player and offers a retry of the same battle; "No" steps back and the battles already won are kept.
  - [ ] After a loss, retrying the same battle (both at once and after answering "No" and talking to Scott or Tucker again) starts the battle instead of showing the loss text again (retest after the trainer flag fix).
  - [ ] After the third win Scott gives TM100 Low Sweep and both leave; they do not come back, and the south exit is free.

- [ ] **Dynamax disabled** (`B_DYNAMAX_ENABLED = FALSE`) — in-game testing pending.
  - [ ] No Dynamax trigger appears in the player's move menu.
  - [ ] Trainers never Dynamax (e.g. Tucker's three battles in Rustboro City, rival battles, Gym Leaders).

- [ ] **Terastallization disabled** (`B_TERA_ENABLED = FALSE`) — in-game testing pending.
  - [ ] No Tera trigger appears in the player's move menu.
  - [ ] Trainers never Terastallize (rival battles, Gym Leaders, Team Aqua and Team Magma Admins).

- [ ] **Old Rod fisherman in Petalburg City** — tested in-game (2026-12-10) except the Dewford Town check.
  - [ ] He no longer appears in Dewford Town, and the other Dewford Town characters and events work as before.

- [ ] **Meteor Falls Fossil Tunnel, Steven and the Skull Fossil** — validated in the emulator (2026-12-13) with the former Jaw Fossil: the new entrance leads to the tunnel and back; Steven's scene (texts fit, LETTER handed over, TM47, Match Call registration, fade out); the fossil gives only its message before the talk and the fossil after; Devon 2F took the fossil and gave the Pokémon. Pending in a real playthrough:
  - [ ] Mr. Stone's new LETTER texts (Meteor Falls) fit the boxes; his Match Call reminder names Meteor Falls.
  - [ ] The tunnel can be walked from the entrance to Steven without breaking the Rock Smash rocks; the rocks break with Rock Smash and come back after leaving.
  - [ ] Steven is not in Granite Cave; after the delivery Mr. Stone gives TM66 Payback and Steven's Match Call works.
  - [ ] The fossil in the crater gives the Skull Fossil; Devon 2F takes it and gives Cranidos Lv. 20 in the party or the PC, and the nickname prompt works.

- [ ] **Deep Petalburg Woods diving spot and Dome Fossil** (needs Surf and Dive) — in-game testing pending.
  - [ ] The pond can be surfed from its shore; the dark cross in its middle and the intermediate-shade ring around it (x 29–33, y 21–25) offer Dive, and the rest of the pond does not; diving anywhere on them lands on open floor.
  - [ ] Diving lands in Underwater Deep Petalburg Woods at the same position, with underwater music, bubbles and the right look (no wrong tiles).
  - [ ] The corridor east of the open area gets narrower (two tiles, then one) and cannot be left through the rock; surfacing is refused in the corridor and works in the open area, back onto the pond.
  - [ ] The fossil sprite at the end (x 43, y 22) gives the Dome Fossil once and disappears for good.
  - [ ] On Devon Corporation 2F, the researcher takes the Dome Fossil; after leaving and coming back, he gives Kabuto Lv. 20 (party or PC, nickname offered); the Fossil Maniac's comment about a revived Pokémon still works.
  - [ ] The Root and Claw Fossils are still revived as before.

- [ ] **Petalburg Woods: Combee swarm, Cut hint and Team Aqua Grunt** (new game required) — in-game testing pending.
  - [ ] Before Mr. Stone's request, the corridor is free, there is no Grunt at the opening, and the opening already leads to Deep Petalburg Woods.
  - [ ] After Mr. Stone gives TM54 False Swipe, three Combee and a Vespiquen fill the central corridor with correct sprites; approaching from the north (or the south) plays the cry, shows the message and the player steps back; talking to them does the same.
  - [ ] The Hiker next to the cuttable trees mentions the Cutter in Rustboro City.
  - [ ] After cutting the trees and jumping the first ledge, the Grunt at the opening spots the player and battles (Corphish and Carvanha, Lv. 18).
  - [ ] After the battle he runs into the opening and disappears (no text about Norman), and he does not come back after leaving the map.
  - [ ] The opening then leads to Deep Petalburg Woods.

- [ ] **Miracle Seed girl text** (Petalburg Woods) — talking to her before beating Roxanne: she praises the player's Pokémon instead of mentioning the Rustboro Gym Badge, then gives the Miracle Seed once.
