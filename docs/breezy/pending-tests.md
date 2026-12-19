# Pending Tests

Features that are implemented but not yet tested in-game. Only what still
has to be checked is listed; data (species, teams, levels, items) is checked
against the world viewer, not copied here.

When a check passes, delete it. When every check of a feature has passed,
delete the feature and mark it **Implemented – Validated** in `roadmap.md`.
A check marked ❌ stays, with a short note, until it is fixed and retested.
"New game" means the check needs a new save.

## Checks for every area

Apply these to each area below; the area lists only what is specific to it.

- **Maps**: every part is walkable with no invisible walls or gaps; ledges,
  steps and stairs work both ways; the player walks behind tree tops; items
  and berry trees can be reached and stay picked up; replaced Secret Base
  spots look like the surroundings.
- **Trainers**: they see the player, block no path afterwards, are not
  refought after a win, and match the viewer (Trainers mode); their texts
  fit the boxes; five-badge rematches show the new teams where reworked.
- **Wild tables**: they match the viewer; the DexNav and the Pokédex area
  screen show the new species, day and night variants included.
- **Scenes**: texts fit the boxes; a loss lets the player retry; a won scene
  does not repeat.

## Battle

- [ ] **AI levels** — an opponent at full HP with a healing move attacks; at half HP or less it stops using stat moves; from level 2 it avoids moves the target is immune to; Gym Leaders and rivals switch out of bad matchups, keep the ace for last and do not keep using an immune move. Level 1–4 trainers (Calvin, Roxanne, an Elite Four member via debug) cause no errors, freezes or long waits. A trainer that can KO in two hits attacks instead of using Leer, Growl or Tail Whip; Tucker's Quilava uses Leer or Smokescreen at most once each.
- [ ] **Battle Arena style battles** (Scott's Arena challenge in Fortree City) — the battle is one-on-one in the chosen order; switching is refused and moves, items and abilities that switch fail; after three turns the referee judges (Mind, Skill, Body) and the loser faints; no Frontier experience or end-of-battle rules apply and the game continues normally afterwards.
- [ ] **Experience against two trainers** — every Pokémon of both trainers gives experience (Rustboro Gym doubles). The test runner cannot cover this.
- [ ] **Obedience** — after the Stone and Balance Badges the limit is level 30: a Pokémon above it may disobey, one at or below obeys.

## Pokémon scope and evolution

- [ ] **National Pokédex** (debug) — the list ends at the last seen Pokémon up to #721 with no blanks; a seen later-generation evolution (Kingambit) appears right after; with every available non-mythical Pokémon caught, the Diploma shows the National Pokédex text.
- [ ] **Evolution methods** — Ursaring and Stantler evolve at level 36; a Leader's Crest evolves Bisharp from the Bag; Primeape evolves levelling up knowing Rage Fist; trade evolutions happen at level 36 (a Graveler at 35 does not); Metal Coat on Onix evolves it from the Bag, Razor Fang on Gligar only at night, and both can still be held.
- [ ] **Fossils** (new game) — the Desert Underpass gives only the Claw Fossil; Mirage Tower 4F only the Root Fossil, and taking it collapses the tower into the Desert with no lost-fossil message; Devon 2F revives both at Lv. 20, one at a time. The Meteor Falls crater gives the Skull Fossil (Cranidos) and the Deep Petalburg Woods dive spot the Dome Fossil (Kabuto), each once, with the nickname prompt.

## Interface and options

- [ ] **Title menu without a save and build ID** (new file) — NEW GAME and OPTION appear in the continue-screen style, at the top, with the highlight following the cursor (any direction switches); the build ID is small and readable in the bottom right corner, here and with a save; B returns to the title screen; OPTION returns to the same menu; NEW GAME starts Birch's speech; a corrupt or erased save still shows its message first and then this menu.
- [ ] **Registered item list** (new game) — REGISTER up to 10 key items (the 11th shows the full message); SELECT uses a single item at once and opens the list for several (A uses, B or SELECT closes); L/R shortcuts work, including on foot, on the Bike and surfing, and do not trigger the DexNav, Bike mode or NPC talking; START reorders and the order survives save and reload; tossing an item removes it.
- [ ] **"Can Learn" field moves** — with the HM in the Bag and the badge, a Pokémon that can learn the move but does not know it performs it (one that knows it is chosen first), for every HM field move; Fly shows in the party menu; eggs never count; Flash still needs the move known.
- [ ] **Single Bike** — Rydel gives it whatever the answer; it is registrable. The first ride is Mach; L switches to Acro and back, persisting after dismounting and reloading, and does nothing on rails, slopes, cracked floor or during tricks; with BUTTON MODE L=A, L switches the mode on the Bike and acts as A on foot; the Cycling Road timer starts only in Mach mode.
- [ ] **Single Fishing Rod and baits** — the Route 118 fisherman gives the GOOD BAIT and the Mossdeep fisherman the SUPER BAIT (no new item); with a bait, fishing gives the higher-rod species and bites more often (every cast with the SUPER BAIT); without the rod the fishermen give the FISHING ROD first; it works from SELECT.

## Shops, items and rewards

- [ ] **TM list up to Gen IX** (new game) — builds; a new game saves and loads; via debug, TM93, a TM above 255 and an HM show the right number, move and type colour; descriptions up to TM300 fit three lines in the Bag, shops and PC; TMs are taught or refused by compatibility; a long TM pocket scrolls; a Pokémon holding a high-ID item survives the PC.
- [ ] **TM tutors** (Pokémon Centers of Rustboro, Mauville, Dewford, Sootopolis) — each shows only the moves of its group that the chosen Pokémon can learn and does not know, even for a Pokémon compatible with many (no overflow or garbled entries); no TM is needed or consumed; ¥500 / ¥1250 / ¥1500 / ¥2250 are charged once and only when a move is taught; an egg, too little money and a Pokémon with nothing to learn are refused; the move picked is learned and the list shrinks; each tutor can be talked to from the tile in front of the counter, the area behind it cannot be entered, and the other Pokémon Center NPCs and the stairs-less layout look right.
- [ ] **Rewards of Scott's challenges and Norman's event** — the Dome (PP Up, HP Up), Palace (Protein, Iron) and Arena (Calcium, Zinc) give both items once and the texts read well; with a full bag the player gets the message, nothing is lost or doubled and can return; Norman gives 2 Super Potions and 2 Ethers.
- [ ] **Move Reminder and Tutors prices** — Fallarbor's Move Reminder (¥500) and the tutors (¥250, reusable) show the money box, refuse with too little money, charge exactly once and only when a move is taught; the "only once" prompt is gone; the summary screen no longer offers relearning.
- [ ] **Decoration shops** (Fortree, Slateport, Lilycove 5F and rooftop) — clerks show their new texts and open no shop menu; the other clerks and the vending machine still work; the rooftop needs the clear-out sale.
- [ ] **Glass Workshop** — Route 113's menu has only the five flutes and EXIT, charging the right ash.
- [ ] **TM70 Flash** — the Granite Cave Hiker gives it; Flash works there without the Knuckle Badge and can be forgotten.
- [ ] **HM05 Rock Climb from Scott** — Scott appears outside the Dewford Gym only after Brawly, gives the HM from any side (full pocket handled) and leaves for good; before the Knuckle Badge the party menu shows the badge message.
- [ ] **Rewards** — Trick House's eighth puzzle gives TM92 (Mechadoll 5 if the bag is full); the Lilycove curator gives a Prism Scale once (needs all five paintings) and it evolves Feebas; Scott's House gives the Pearl String at 50 wins and the Big Nugget at 100.
- [ ] **Dowsing Machine removal** — the Dowsing Machine is gone and Birch's rating at 30–39 species shows the new text.
- [ ] **Secret Bases removed** — SECRET POWER never shows in the party menu and former entrances do nothing, but the move works in battle; a new game saves and loads; the PC decoration menu and the TV work; the Secret Base dialogues read well.

## Story and areas, in game order

- [ ] **Petalburg Miltank trade** — the man trades a Tauros for a Miltank (MOOMOO, Moomoo Milk) once, refusing wrong offers.
- [ ] **Petalburg Woods Rock Smash** — the rocks start Dwebble battles and return on re-entry; the woods can be crossed and every item reached without Rock Smash.
- [ ] **Route 115 and Meteor Falls** — the meadow links Rustboro and the west beach both ways; the south part cannot be left without Surf; the meadow berry trees (pick, plant, water) work; the Meteor Falls entrance leads in and back out in front of its sign; Cut trees can be cut (also automatically), return and are never required; the abnormal weather event never picks the route. In Meteor Falls the three Team Magma Grunts cannot be passed; the south-west rooms have no ledges; stepping into Cozmo's room starts the scene (the Grunt runs off with the METEORITE, Tabitha battles, no Team Aqua); after the win Tabitha leaves, Cozmo's text omits Team Aqua and Route 114 opens; after a loss he stays and the scene restarts.
- [ ] **Meteor Falls Fossil Tunnel and Steven** — Mr. Stone's LETTER texts and Match Call reminder name Meteor Falls; the tunnel can be walked to Steven without breaking rocks, which break and return; after the delivery Mr. Stone gives 7 Great Balls and Steven's Match Call works; Steven is not in Granite Cave.
- [ ] **Route 114** — Wally is absent before Tabitha, appears at the stairs after it, restarts after a loss and leaves up the stairs when beaten; his Ralts in Petalburg has Trace; the only way on from Meteor Falls is his stairs, and the Rock Smash rocks later open the west path; the abnormal weather event never picks the route.
- [ ] **Route 113** — the ledges jump correctly; the Ninja Boy never sticks; buried Lao and Lung still jump out; the vanilla rematches still start.
- [ ] **Route 111 and the Desert** (new save recommended) — the north part walks to the desert and back, with no tall grass; the cuttable tree closes only a shortcut. The rival (May for a male player, Brendan for a female) blocks the Desert's north entrance without the Go-Goggles with a starter-matched team and gives them after a win; Route 110 and Lavaridge have no rival. Both Route 111 openings enter the Desert seamlessly (sandstorm, music, name popup) and need the Go-Goggles; the south opening's Rock Smash rocks break and return; the Desert's rocks can give a Shuckle; Mirage Tower and Desert Ruins behave as designed (the Ruins closed until the Regi doors are open); Winstrate's house, the Rest Stop and Trainer Hill still work; Grant's Hippopotas starts a sandstorm.
- [ ] **Route 111 south trainers** — the four route trainers, the Winstrate family (four battles in a row) and the two trainers past the Rock Smash rocks spot the player and match the viewer (Trainers mode); the family's last battle gives a Choice Scarf once, with the new text; Gabby & Ty's double battles use the new teams and rise by one level each time.
- [ ] **Region map and PokéNav** — the Desert and Rocky Canyon are drawn as routes on the Pokédex area, PokéNav and Fly maps with the right names and landmarks; the canyon cells are not Fly points; caught Pokémon show the right met location.
- [ ] **Desert Passage and Rocky Canyon** — the cave door works from the sand and returns to it; the Passage shows its own name when entering and on the region map; the six Passage items can be reached and none blocks a path or a trainer's sight; Marcus cannot be walked around, and the other Passage trainers can; the three canyon trainers cannot be walked around; the canyon's consumable items can be reached (one needs Rock Climb) and none blocks a path; both Rock Climb walls work with the Knuckle Badge and the slope needs the Mach Bike, and the canyon can be crossed without them; Corvin's Hawlucha speeds up (Unburden) after its berry; the canyon is darker at night and gives encounters everywhere on its floor except the grass path; the Fortree metatile changes leave Route 119 and Fortree City unchanged in Porymap.
- [ ] **Desert Passage B1F ponds and Jaw Fossil** — Surf works on the lower pond and the shore tiles block normally; Dive in the lower pond leads underwater; swimming along the corridor to the top room, Dive up works only at the two ends (under the upper pond and under the lower pond), never in the corridor; Dive in the upper pond leads back down; the Jaw Fossil can be picked up once and stays gone, and Devon 2F revives it into Tyrunt Lv. 20 with the nickname prompt (also with another fossil in the bag, one at a time); no wall stub or tile looks broken around the ponds.
- [ ] **Route 112 north and Fiery Path** — before the Mt. Chimney event the machine and Grunt block the corridor (boulders cannot be pushed from the north without Strength); afterwards they are gone and the way is open both ways with the Heat Badge; the Toxic TM branch and the Fire Stone stay reachable.
- [ ] **Verdanturf Town** — no Battle Tent door or sign; the lot where it stood looks like the surroundings and is walkable; Pokémon Center, Mart, the houses and both cave doors still lead in and out; the texts of the Camper, the Pokémon Center Expert M and the Mart's Expert F no longer mention a Battle Tent (the last talks about the noise from the cave) and fit the boxes.
- [ ] **Fallarbor Town** — no Battle Tent; the Desert Underpass entrance works both ways before the Hall of Fame; Pokémon Center, Mart and the two houses still lead in and out; Escape Rope in the Underpass returns to Fallarbor; the Fossil Maniac's tunnel ends in rock and he no longer mentions the cave-in; the bike shop door leads in and out and its sign reads correctly; the Pokémon Center heal spot (after a whiteout) is on the right tile.
- [ ] **Fortree City** — Steven's scene works from every entry row, gives the Devon Scope (it reveals the Kecleon in front of the Gym) and does not repeat; Steven is not on the Route 120 bridge. Scott's Battle Arena: before Winona the west exit is free and Scott and Greta are absent; after the Feather Badge they wait there; the rules and "No" work from every row; the party menu asks for three Pokémon and cancel returns to the question; the party returns in order; no switching or forced switching (Roar, U-turn, Red Card, Eject Button); a lost judgment faints the Pokémon and a final draw counts as a loss with a retry; normal battles are not Arena style; Scott no longer calls after the Fortree Gym.
- [ ] **Fortree Gym** — the six optional trainers can all be avoided on the way to Winona; beating her gives the Feather Badge and TM Aerial Ace.
- [ ] **Route 119 and Route 120** — Snorlax and Blissey block the way south until Winona is beaten, then vanish; the invisible Kecleons (including the new third one) block until the Devon Scope, then start a wild battle once; the NW bridge and cave door work; the Weather Institute has no Team Aqua and gives Castform once; Shedinja's Wonder Guard and Ninjask's Baton Pass work. Wally's battle starts from either trigger tile, gives HM02 Fly after the win, and Fly works with the Feather Badge; Scott no longer appears. On Route 120 the couple blocks the bridge (the only way south) and faces west again after talking.
- [ ] **Rusturf Tunnel, Verdanturf side** — Hiker Mike spots the player when the tunnel is entered from Verdanturf Town and the team matches the viewer (Trainers mode).
- [ ] **Route 117** — the nine trainers spot the player and the teams match the viewer (Trainers mode); the double battle with Anna & Meg works; the Girl talks about the flowers; the rematches (vanilla teams) still work.
- [ ] **Route 118** — the seven trainers spot the player and the teams match the viewer (Trainers mode); the rematches of Rose and Dalton still work.
- [ ] **Mauville City and New Mauville** — the gray house door opens with its animation, leads to the New Mauville entrance and returns to the same door; Route 110 has no New Mauville entrance (the rock face has no cave mouth), and its Trick House and Cycling Road doors still lead in and out and return to the right door.
- [ ] **Route 110 road closure** — from Mauville City the player cannot pass the barriers: the guard (and the two tiles beside him) stop the player with the closed-road message and the cyclists wander below; after beating Flannery the guard, the cyclists and the barriers (collisions included) are gone and the road is free.
- [ ] **Team Magma in New Mauville** — a guard blocks the Mauville Gym door and four townspeople comment on Team Magma until the event ends; the New Mauville door is open with no key, a Grunt stops the player at the entrance and three more block the puzzle route; the Admin candidate sees the player at the generator, her four Pokémon fight with Drought active, and after the win Team Magma disappears, Wattson gives TM Thunderbolt (a full bag lets the player retry by talking to him) and the generator stops; the guard then disappears, the Gym opens and the townspeople return to their usual lines; the Gym can be entered and Wattson is inside; Wally, his uncle and Scott no longer appear in Mauville, and the Wally Pokénav call never triggers.
- [ ] **Mauville Gym trainers and Wattson** — the five trainers and Wattson spot the player and match the viewer (Trainers mode), every Pokémon is an Electric type (Wattson has five, his ace Manectric last), and Stunfisk's Thunderbolt works.

## Wild encounters

The tables are checked against the world viewer, not in-game route by route. In-game, check only the special rules below.

- [ ] **Rock Smash** — the rocks on Routes 104, 114 and 115, in the Meteor Falls Fossil Tunnel, in Petalburg Woods and on the Desert start battles with their own species, return after leaving the map and block no path.
- [ ] **Fishing** — Old, Good and Super Rod tables follow the rod level and the baits, with levels 4–8, 25–35 and 30–50 everywhere; the Good Rod picks its three species at 60/37/3; Feebas comes from the Good Rod (about 3% of bites) in Meteor Falls and on Route 119, anywhere on the water, with no special tiles.
- [ ] **Mauville City tall grass** — every patch in the city starts battles, by day and by night, and the night table is used from 19:00; the grass is reachable from the paths and no tile outside it triggers battles.
- [ ] **Day Care in Rustboro City** — the door leads in and the inside exits return to it; deposit, pick-up and egg generation work as before; with an egg waiting the Day Care Man gives it and goes back; the Pokémon outside match what is deposited (none, one or two, facing each other by compatibility) and the rival in the city keeps his sprite; the Day Care Man does not get in the way of the Devon scene; Route 117 has no Day Care leftovers or invisible walls.
