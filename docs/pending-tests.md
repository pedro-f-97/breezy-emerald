# Pending Tests

Features implemented but not yet tested in-game and committed:

- [ ] **Reusable TMs** — in-game testing pending; commit pending.
- [ ] **IVs/EVs on Summary Screen** — config enabled; in-game testing pending.
  - [ ] Skills page cycles STATS → IVs → EVs with A.
  - [ ] IVs show numeric values (0–31).
  - [ ] EVs show numeric values.
  - [ ] Prompt label changes between STATS, IVs and EVs.
  - [ ] Cycle works for party Pokémon.
  - [ ] Cycle works for PC/Box Pokémon.
  - [ ] Adversary team sheet still hides IVs/EVs (shows ? / ???).
  - [ ] Info page trainer memo shows the Nature name (e.g. "Adamant nature").
- [ ] **HM replacement when learning moves** (`P_CAN_FORGET_HIDDEN_MOVE = TRUE`) — in-game testing pending.
  - [ ] A Pokémon with 4 moves, one of them an HM, learns a move by level-up or TM and the HM can be selected in the forget-move prompt.
  - [ ] The forgotten HM disappears from that Pokémon's field-move menu and can be re-taught with the HM from the bag.
  - [ ] Without the required badge, the HM still does not work in the overworld (for example, Cut on a tree).
  - [ ] Forgetting Surf from the only Pokémon that knows it is allowed, and Surf can be re-taught afterwards.
  - [ ] Forget Dive while underwater and confirm whether a softlock occurs.
