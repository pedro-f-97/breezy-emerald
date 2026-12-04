# Pending Tests

Features that are implemented and committed but not yet fully tested in-game.

## Legend

- `[ ]` — Not tested yet
- ✅ — Tested, works as expected
- ❌ — Tested, does not work as expected (add a short note describing the problem)

When every check of a feature is ✅, mark the feature as
**Implemented – Validated** in `roadmap.md` and `gameplay.md`. When a
check is ❌, keep the feature in this list until it is fixed and retested.

## Features

- [ ] **Reusable TMs** (`I_REUSABLE_TMS = TRUE`) — in-game testing pending.
  - ✅ Using a TM teaches the move and the TM stays in the bag.
  - [ ] The TM pocket does not show a quantity for TMs.
  - [ ] TMs cannot be sold.
  - [ ] A Poké Mart shows an already-owned TM as `SOLD OUT`.
- ✅ **IVs/EVs on Summary Screen** — config enabled; tested in-game.
  - ✅ Skills page cycles STATS → IVs → EVs with A.
  - ✅ IVs show numeric values (0–31).
  - ✅ EVs show numeric values.
  - ✅ Prompt label changes between STATS, IVs and EVs.
  - ✅ Cycle works for party Pokémon.
  - ✅ Cycle works for PC/Box Pokémon.
  - ✅ Adversary team sheet still hides IVs/EVs (shows ? / ???).
  - ✅ Info page trainer memo shows the Nature name (e.g. "Adamant nature").
- [ ] **HM replacement when learning moves** (`P_CAN_FORGET_HIDDEN_MOVE = TRUE`) — in-game testing pending.
  - ✅ A Pokémon with 4 moves, one of them an HM, learns a move by level-up or TM and the HM can be selected in the forget-move prompt.
  - [ ] The forgotten HM disappears from that Pokémon's field-move menu and can be re-taught with the HM from the bag.
  - [ ] Without the required badge, the HM still does not work in the overworld (for example, Cut on a tree).
  - [ ] Forgetting Surf from the only Pokémon that knows it is allowed, and Surf can be re-taught afterwards.
  - [ ] Forget Dive while underwater and confirm whether a softlock occurs.
- ✅ **DexNav — START menu** — after receiving the Pokédex in Birch's lab, the DexNav entry appears in the START menu.
- ✅ **DexNav — map species GUI** — the GUI shows the species seen on the current map.
- ✅ **DexNav — search with R** — pressing R starts a search and eventually finds the selected species.
- [ ] **DexNav — chain** — the chain increases and resets when changing maps.
- [ ] **DexNav — species without egg moves** — searching a species without egg moves (e.g. Magnemite or Voltorb) does not crash.
- [ ] **DexNav — Hidden Ability gate** — the Hidden Ability only appears for species already caught.
- [ ] **DexNav — generated bonuses** — egg move, IVs and held item are applied to the Pokémon found via DexNav.
- [ ] **DexNav — search HUD bonuses** — when close enough, the HUD shows the egg move (`MOVE:`), ability, held item and potential stars when they exist.
- [ ] **DexNav — search HUD empty bonuses** — when the generated Pokémon has no held item and no potential stars, nothing appears in those spots, and no leftovers from a previous search remain on screen.
- [ ] **DexNav — GUI search level row** — with search levels disabled, the `SEARCH LEVEL` row shows `--------` instead of `0`; the `SEARCH LEVEL`/`SEARCH 0` header labels remain visible as GUI art.
- [ ] **DexNav — no creeping required** (`DEXNAV_REQUIRE_CREEPING = FALSE`) — walking normally (without holding A) up to the Pokémon starts the battle; holding A still makes the player creep.
- [ ] **DexNav — 60-second timeout** (`DEXNAV_TIMEOUT = 60`) — the Pokémon only gets away after about 60 seconds without reaching it.
- [ ] **DexNav — no movement in caves/water** (`DEXNAV_MONS_CAN_MOVE = FALSE`) — in a cave and while surfing, the Pokémon stays in place when approached.
- [ ] **DexNav — running/biking still flees** — running or biking within 4 tiles still shows "The Pokémon got away! Try moving more slowly."
- ✅ **DexNav — old save compatibility** — an old save loads correctly with the DexNav enabled.
- [ ] **Overworld poison (Generation IV)** (`OW_POISON_DAMAGE = GEN_4`) — in-game testing pending.
  - [ ] A poisoned Pokémon loses 1 HP every 4 steps outside battle, with the screen flash.
  - [ ] At 1 HP, the message "… survived the poisoning. The poison faded away!" appears and the poison is cured.
  - [ ] The Pokémon does not faint and the player does not white out, even if the whole party is poisoned.
- [ ] **Easier fishing** (`I_FISHING_MINIGAME = GEN_2`) — after "Oh! A bite!", waiting a few seconds and then pressing A still hooks the Pokémon, with no extra rounds; pressing A during the dots does not cancel fishing.
- [ ] **Fishing bite chances** (`I_FISHING_CUSTOM_BITE_ODDS = TRUE`) — the Super Rod always gets a bite on a map with fishing encounters; the Old Rod and Good Rod get bites noticeably more often than before (about 1 in 2 and 3 in 4).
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
- [ ] **No Bag in trainer battles** (`B_NO_BAG_AGAINST_TRAINERS = TRUE`) — in-game testing pending.
  - [ ] In a trainer battle, choosing BAG shows "Items can't be used now." and no item is used.
  - [ ] In a wild battle, the Bag works normally (Potions and Poké Balls).
  - [ ] The restriction still applies after a whiteout and with an old save.
  - [ ] Items can still be used from the Bag outside battle.
- [ ] **No trainer bag items** (`B_NO_TRAINER_ITEMS = TRUE`) — a trainer that uses items in vanilla (e.g. a Gym Leader with Hyper Potions or Full Restores) never uses one, even at low HP; held items on their Pokémon (e.g. Sitrus Berry) still activate.
- [ ] **Mandatory Set battle style** (`B_FORCE_SET_STYLE = TRUE`) — in-game testing pending.
  - [ ] When an opposing trainer's Pokémon faints, the game does not ask "Will you change Pokémon?".
  - [ ] In the Options menu, BATTLE STYLE shows SET and pressing left/right does not change it.
  - [ ] An old save that had SHIFT selected also battles in Set style.
- [ ] **Trade evolutions at level 36** (`P_TRADE_EVO_LEVEL = 36`) — a Kadabra (or another species from the table in `pokemon.md`) evolves when it reaches level 36, and the Pokédex/summary shows no errors; a Graveler at level 35 does not evolve.
- [ ] **Hidden items made visible** — in-game testing pending.
  - [ ] Former hidden items appear on the ground (e.g. Route 104: Super Potion, Poké Ball and Potion) and can be picked up.
  - [ ] An item already picked up in an old save does not reappear.
  - [ ] Abandoned Ship hidden rooms: keys are visible and the doors still open after picking them up.
  - [ ] Route 116: the Black Glasses can be picked up and the NPC who lost them reacts as before.
  - [ ] Underwater items (underwater Routes 124, 126, 127 and 128) can be picked up while diving.
  - [ ] No path is permanently blocked (spots listed in `world.md`).
- [ ] **Bag sprite for non-Poké Ball items** — in-game testing pending.
  - [ ] A non-ball item on the ground (e.g. Route 104 Potion) shows the bag sprite with correct colours, and can be picked up.
  - [ ] A Poké Ball-type item (e.g. Route 104 hidden Poké Ball) still shows the ball sprite.
  - [ ] Voltorb traps in New Mauville still look like item balls and start a battle.
  - [ ] The Route 101 intro with Birch's bag still works.
- [ ] **Dowsing Machine removed** — in-game testing pending.
  - [ ] Route 110 rival battle (May and Brendan): no item is given, the farewell message reads correctly and the rival leaves as before.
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
