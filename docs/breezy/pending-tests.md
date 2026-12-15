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
- [ ] **Type icons** — while choosing a move, icons show next to both HP bars (single and double battles), two for dual types, updated by type changes (Soak, Roost), overlapping nothing.
- [ ] **Faster battle pauses** — automatic messages stay readable with INSTANT and FAST text; the move animation starts right after "X used Y!"; the weather indicator appears at once; double battles, intros, Exp. gain and catching are not cut off.
- [ ] **No freeze after a faint** — in a trainer battle, choosing the replacement at once and attacking plays the first move normally; the opponent's KO animation still plays.
- [ ] **Experience against two trainers** — every Pokémon of both trainers gives experience (Rustboro Gym doubles). The test runner cannot cover this.
- [ ] **Dynamax and Terastallization disabled** — no trigger in the move menu; no trainer uses either.
- [ ] **Obedience** — after the Stone and Balance Badges the limit is level 30: a Pokémon above it may disobey, one at or below obeys.

## Pokémon scope and evolution

- [ ] **Generations I–VI only** (new game) — a new game starts, saves and loads; the Hoenn Pokédex lists as before; no missing or "?" Pokémon; Gigantamax species battle normally.
- [ ] **National Pokédex** (debug) — the list ends at the last seen Pokémon up to #721 with no blanks; a seen later-generation evolution (Kingambit) appears right after; with every available non-mythical Pokémon caught, the Diploma shows the National Pokédex text.
- [ ] **Evolution methods** — Ursaring and Stantler evolve at level 36; a Leader's Crest evolves Bisharp from the Bag; Primeape evolves levelling up knowing Rage Fist; trade evolutions happen at level 36 (a Graveler at 35 does not); Metal Coat on Onix evolves it from the Bag, Razor Fang on Gligar only at night, and both can still be held.
- [ ] **Fossils** (new game) — the Desert Underpass gives only the Claw Fossil; Mirage Tower 4F only the Root Fossil, and taking it collapses the tower into the Desert with no lost-fossil message; Devon 2F revives both at Lv. 20, one at a time. The Meteor Falls crater gives the Skull Fossil (Cranidos) and the Deep Petalburg Woods dive spot the Dome Fossil (Kabuto), each once, with the nickname prompt.

## Interface and options

- [ ] **Item icon box** (new game) — the first time an item is obtained its icon and description show during the "put away" message; afterwards only the icon; the money box closes before it when buying; seen items persist after saving.
- [ ] **Smaller menu font** — the START menu (all options, debug build, early short menu, redraw after Save/Bag/Options, Safari Zone and Pyramid), Yes/No boxes, script multichoices, party, Bag and PC menus use the small font with the cursor aligned; dialogue keeps the normal font.
- [ ] **Party screen redesign** — Up/Down wrap and never stop on Cancel or Confirm, in the field and in battles; B CANCEL hint (not after a faint); START CONFIRM in Scott's challenges and the Battle Frontier, with an error for too few Pokémon; item use, Give, Softboiled, tutors and the multi-battle partner screen still work.
- [ ] **EV total on the summary screen** — the Skills page EV view shows total / 510 with an orange bar; pressing A again, switching Pokémon or changing page restores the EXP values and bar.
- [ ] **DexNav info panel** — EV yield, Hidden Ability and held items (with chances) fit their boxes; unseen species show dashes; the cursor moves between water and land rows; A starts the search.
- [ ] **DexNav shaking grass** — only the shaking blades show, with fog around them and no square; unchanged without fog and when jumping a ledge into grass.
- [ ] **No interruptions during DexNav searches** — no Match Call and no Repel "wore off" message while a search runs (the message comes after); Match Calls work normally otherwise.
- [ ] **Registered item list** (new game) — REGISTER up to 10 key items (the 11th shows the full message); SELECT uses a single item at once and opens the list for several (A uses, B or SELECT closes); L/R shortcuts work, including on foot, on the Bike and surfing, and do not trigger the DexNav, Bike mode or NPC talking; START reorders and the order survives save and reload; tossing an item removes it.
- [ ] **Automatic field moves** — Options show FIELD MOVES (AUTO/ASK), AUTO on a new game, persisted. With AUTO, walking into Cut trees, Rock Smash rocks, Strength boulders, surfable water, waterfalls and climbable walls uses the move (badge and a suitable Pokémon needed, otherwise only a bump); ASK asks as before; walking along shores or trees, DexNav creeping and Dive never trigger one.
- [ ] **"Can Learn" field moves** — with the HM in the Bag and the badge, a Pokémon that can learn the move but does not know it performs it (one that knows it is chosen first), for every HM field move; Fly shows in the party menu; eggs never count; Flash still needs the move known.
- [ ] **Single Bike** — Rydel gives it whatever the answer; it is registrable. The first ride is Mach; L switches to Acro and back, persisting after dismounting and reloading, and does nothing on rails, slopes, cracked floor or during tricks; with BUTTON MODE L=A, L switches the mode on the Bike and acts as A on foot; the Cycling Road timer starts only in Mach mode.
- [ ] **Single Fishing Rod and baits** — the Route 118 fisherman gives the GOOD BAIT and the Mossdeep fisherman the SUPER BAIT (no new item); with a bait, fishing gives the higher-rod species and bites more often (every cast with the SUPER BAIT); without the rod the fishermen give the FISHING ROD first; it works from SELECT.
- [ ] **No extra save confirmation** — saving over your own game saves at once; the first save works; a new game over an existing save still warns, with NO selected.
- [ ] **Larger Bag pockets and auto-sort** (new game) — a new game saves and loads; the Items pocket holds over 30 different items, grouped by type and alphabetical, with new items landing in their group; buying, selling, giving and PC deposit work; Poké Balls are in ball order; SELECT does not swap in Items and Poké Balls.
- [ ] **Ledge landing check** — a ledge does not jump when an NPC or a decorative Pokémon object occupies the landing tile; free landings jump as before, on foot and on the Bike.
- [ ] **Ground items** — a non-ball item on the ground shows the ball sprite again; Birch's bag still shows in the Route 101 intro.

## Shops, items and rewards

- [ ] **TM list up to Gen IX** (new game) — builds; a new game saves and loads; via debug, TM93, a TM above 255 and an HM show the right number, move and type colour; descriptions up to TM300 fit three lines in the Bag, shops and PC; TMs are taught or refused by compatibility; a long TM pocket scrolls; a Pokémon holding a high-ID item survives the PC.
- [ ] **Poké Mart stock by badges** — Oldale Mart has no Poké Balls before the adventure starts; each tier of badges unlocks its items; each Mart's specials appear (viewer); Lavaridge sells Revive early; buying works (prices, quantity, Premier Ball bonus, scrolling); Lilycove 2F hides items without the badges.
- [ ] **X items removed** — the replacement ground items are found and stay picked up (also on saves where the old item was taken); no Mart sells X items, Dire Hit or Guard Spec.; Trainer Hill sells only healing items; Lilycove 3F's right clerk says the counter is being restocked; the rewritten Mart lines fit.
- [ ] **Consumable Escape Rope** — Marts sell it for ¥550, repeatedly; it works in caves and is consumed; the Deep Petalburg Woods ball gives one once.
- [ ] **Move Reminder and Tutors prices** — Fallarbor's Move Reminder (¥500) and the tutors (¥250, reusable) show the money box, refuse with too little money, charge exactly once and only when a move is taught; the "only once" prompt is gone; the summary screen no longer offers relearning.
- [ ] **Decoration shops** (Fortree, Slateport, Lilycove 5F and rooftop) — clerks show their new texts and open no shop menu; the other clerks and the vending machine still work; the rooftop needs the clear-out sale.
- [ ] **Flower shop and Glass Workshop** — Route 104's owner introduces herself, opens the Berry shop (¥20 each) and afterwards opens it directly; Route 113's menu has only the five flutes and EXIT, charging the right ash.
- [ ] **TM70 Flash** — the Granite Cave Hiker gives it; Flash works there without the Knuckle Badge and can be forgotten.
- [ ] **HM05 Rock Climb from Scott** — Scott appears outside the Dewford Gym only after Brawly, gives the HM from any side (full pocket handled) and leaves for good; before the Knuckle Badge the party menu shows the badge message.
- [ ] **Rock Climb walls** — the four General-tileset metatiles look like cliffs with handholds and leave other maps unchanged; climbing works up and down, from the party menu, with correct elevation, and ends on foot even from the Bike; without a Pokémon that knows it, the wall shows the steep-cliff text.
- [ ] **Rewards** — Trick House's eighth puzzle gives TM92 (Mechadoll 5 if the bag is full); the Lilycove curator gives a Prism Scale once (needs all five paintings) and it evolves Feebas; Scott's House gives the Pearl String at 50 wins and the Big Nugget at 100.
- [ ] **Matching texts** — the Dowsing Machine is gone and Birch's rating at 30–39 species shows the new text; Petalburg Woods' Miracle Seed girl, before Roxanne, praises the Pokémon instead of mentioning the badge.
- [ ] **Secret Bases removed** — SECRET POWER never shows in the party menu and former entrances do nothing, but the move works in battle; a new game saves and loads; the PC decoration menu and the TV work; the Secret Base dialogues read well.

## Story and areas, in game order

- [ ] **Opening and Mom** (new game) — Birch gives 5 Poké Balls and the Pokédex with the starter; Mom's pack explains Match Call and lists her; Calvin registers after his battle, Mr. Stone only after Devon 3F, Birch once; registered trainers offer no rematch before 5 badges; no Dad references anywhere; Mom's badge lines show once each in order, with the Amulet Coin; after the Hall of Fame Mom gives the S.S. Ticket and the TV news follows; her Delcatty and Persian stand still in the player's house only, play cry and line, and block no scene.
- [ ] **Wally in Petalburg City** (new game) — every approach row triggers him; he vanishes after the win with normal colours for the time of day and the west exit opens; a loss repeats the scene; he opens with Swablu and keeps Ralts last; Birch still moves between lab and routes.
- [ ] **Route 103 Psyducks and Petalburg Miltank trade** — the nine Psyducks block the sea in both directions; each plays cry and message; the old woman gives the Soothing Tea once (Key Items), and using it removes every Psyduck for good; wild Psyduck is rare in the grass. The Petalburg man trades a Tauros for a Miltank (MOOMOO, Moomoo Milk) once, refusing wrong offers.
- [ ] **Route 104** — the beach: Surf starts and ends on the sand, the cliff cannot be climbed from it, the grassy area is entered only by its corridor, the Full Heal is still picked up. The Team Aqua blockade turns the player back on every tile of the row with the surf blob following; Mr. Briney's boat can be talked to and shows no Grunt; Route 105 has none of it.
- [ ] **Team Aqua robbery before the Rustboro Gym** (new game) — the three officers show in colour and block the Gym door only; the robbery scene plays once from any approach, and returning the goods removes the officers (Devon employee leads on, even with a full Bag); the Route 116 and Rusturf Tunnel Grunts vanish after the Peeko scene; Mr. Stone's request works; before Roxanne the rival and Scott are not at the south exit.
- [ ] **Rustboro City and Pond** — the urban grass gives the city species day and night; Cutter's house and the south-west flat can be entered and left; the rival walks around the flat. At the Pond, the fence blocks but the yard stays reachable; edge water tiles are not walkable but can be surfed from; Fisherman Barrett and the Ivy & Owen double battle (refused with one Pokémon) work.
- [ ] **Rustboro rival and Scott's Battle Dome challenge** (new game) — the rival battle is mandatory and a loss repeats it; Scott and Tucker then wait at the south exit. The rules play once, "No" steps back, the player walks to the right trainer, Tucker names his Pokémon with pictures, the party menu allows one or two Pokémon (cancel returns to the question), only chosen Pokémon fight with Frontier Brain music, the party returns in order with experience kept; a loss does not white out and the retry starts the battle at once; after the third win Scott gives TM100 and both leave.
- [ ] **Rustboro Gym** — Roxanne uses no Potions and gives the Stone Badge and TM39 with no robbery afterwards; the difficulty suits a player arriving after Route 116 and the Rusturf Tunnel; May does not set up on the first turn in the rival's later battle.
- [ ] **Petalburg Woods** — the Rock Smash rocks start Dwebble battles and return on re-entry; the woods can be crossed and every item reached without Rock Smash; the Cut trees (including the new pair) cut one by one and return; after a ledge jump the north exit is still reachable, also past the swarm. Before Mr. Stone's request there is no swarm or Grunt; after it, the swarm blocks the corridor with cry and message, the Hiker mentions the Cutter, and the opening Grunt battles, vanishes with no text about Norman and opens the way to Deep Petalburg Woods. Tia & Nia are skipped with one Pokémon; the Devon researcher asks about COMBEE.
- [ ] **Deep Petalburg Woods** — shaded maps unchanged; trees block on both halves; the pond needs Grunts 1 and 3; Shelly, Miles and Selene match the viewer; the night-only species never appear by day; the dive spot works as designed (landing, corridor narrowing, surfacing refused in the corridor, the Dome Fossil once).
- [ ] **Norman's Gym as the second Gym** — it opens after the Deep Petalburg Woods event (also on an old save that had finished it); rooms are strictly sequential, doors open as trainers are beaten and persist after leaving; decoy doors warp back; walking out returns to the previous real door; Norman uses no Hyper Potions; the Balance Badge, TM42 and Wally's father (door, texts that fit, no "Norman's child" line) then HM03 Surf, which works; Wattson stays in his Gym until beaten; later badges start no Norman rematch.
- [ ] **Route 115 and Meteor Falls** — the meadow links Rustboro and the west beach both ways; the south part cannot be left without Surf; the meadow berry trees (pick, plant, water) work; the Meteor Falls entrance leads in and back out in front of its sign; Cut trees can be cut (also automatically), return and are never required; the abnormal weather event never picks the route. In Meteor Falls the three Team Magma Grunts cannot be passed; the south-west rooms have no ledges; stepping into Cozmo's room starts the scene (the Grunt runs off with the METEORITE, Tabitha battles, no Team Aqua); after the win Tabitha leaves, Cozmo's text omits Team Aqua and Route 114 opens; after a loss he stays and the scene restarts.
- [ ] **Meteor Falls Fossil Tunnel and Steven** — Mr. Stone's LETTER texts and Match Call reminder name Meteor Falls; the tunnel can be walked to Steven without breaking rocks, which break and return; after the delivery Mr. Stone gives TM66 and Steven's Match Call works; Steven is not in Granite Cave.
- [ ] **Route 114** — Wally is absent before Tabitha, appears at the stairs after it, restarts after a loss and leaves up the stairs when beaten; his Ralts in Petalburg has Trace; the only way on from Meteor Falls is his stairs, and the Rock Smash rocks later open the west path; the abnormal weather event never picks the route.
- [ ] **Route 113** — the ledges jump correctly; the Ninja Boy never sticks; buried Lao and Lung still jump out; the vanilla rematches still start.
- [ ] **Route 111 and the Desert** (new save recommended) — the north part walks to the desert and back, with no tall grass; the cuttable tree closes only a shortcut. The rival (May for a male player, Brendan for a female) blocks the Desert's north entrance without the Go-Goggles with a starter-matched team and gives them after a win; Route 110 and Lavaridge have no rival. Both Route 111 openings enter the Desert seamlessly (sandstorm, music, name popup) and need the Go-Goggles; the south opening's Rock Smash rocks break and return; the Desert's rocks can give a Shuckle; Mirage Tower and Desert Ruins behave as designed (the Ruins closed until the Regi doors are open); Winstrate's house, the Rest Stop and Trainer Hill still work; Grant's Hippopotas starts a sandstorm.
- [ ] **Region map and PokéNav** — the Desert and Rocky Canyon are drawn as routes on the Pokédex area, PokéNav and Fly maps with the right names and landmarks; the canyon cells are not Fly points; caught Pokémon show the right met location.
- [ ] **Desert Passage and Rocky Canyon** — the cave door works from the sand and returns to it; the six Passage items can be reached and none blocks a path or a trainer's sight; Marcus cannot be walked around, and the other Passage trainers can; the three canyon trainers cannot be walked around; Corvin's Hawlucha speeds up (Unburden) after its berry; the canyon is darker at night and gives encounters everywhere on its floor except the grass path; the Fortree metatile changes leave Route 119 and Fortree City unchanged in Porymap.
- [ ] **Route 112 north and Fiery Path** — before the Mt. Chimney event the machine and Grunt block the corridor (boulders cannot be pushed from the north without Strength); afterwards they are gone and the way is open both ways with the Heat Badge; the Toxic TM branch and the Fire Stone stay reachable.
- [ ] **Fallarbor Town** — no Battle Tent; the Desert Underpass entrance works both ways before the Hall of Fame; Pokémon Center, Mart and the two houses still lead in and out; Escape Rope in the Underpass returns to Fallarbor; the Fossil Maniac's tunnel ends in rock and he no longer mentions the cave-in.
- [ ] **Fortree City** — Steven's scene works from every entry row, gives the Devon Scope (it reveals the Kecleon in front of the Gym) and does not repeat; Steven is not on the Route 120 bridge. Scott's Battle Arena: before Winona the west exit is free and Scott and Greta are absent; after the Feather Badge they wait there; the rules and "No" work from every row; the party menu asks for three Pokémon and cancel returns to the question; the party returns in order; no switching or forced switching (Roar, U-turn, Red Card, Eject Button); a lost judgment faints the Pokémon and a final draw counts as a loss with a retry; normal battles are not Arena style; Scott no longer calls after the Fortree Gym.
- [ ] **Fortree Gym** — the six optional trainers can all be avoided on the way to Winona; beating her gives the Feather Badge and TM Aerial Ace.
- [ ] **Route 119 and Route 120** — Snorlax and Blissey block the way south until Winona is beaten, then vanish; the invisible Kecleons (including the new third one) block until the Devon Scope, then start a wild battle once; the NW bridge and cave door work; the Weather Institute has no Team Aqua and gives Castform once; Shedinja's Wonder Guard and Ninjask's Baton Pass work. Wally's battle starts from either trigger tile, gives HM02 Fly after the win, and Fly works with the Feather Badge; Scott no longer appears. On Route 120 the couple blocks the bridge (the only way south) and faces west again after talking.

## Wild encounters

The tables are checked against the world viewer, not in-game route by route. In-game, check only the special rules below.

- [ ] **Time of day** — Meteor Falls (except the entrance room) gives Solrock by day and Lunatone at night; Deep Petalburg Woods' night-only species never appear by day; water tables do not change with time.
- [ ] **Rock Smash** — the rocks on Routes 104, 114 and 115, in the Meteor Falls Fossil Tunnel, in Petalburg Woods and on the Desert start battles with their own species, return after leaving the map and block no path.
- [ ] **Fishing** — Old, Good and Super Rod tables follow the rod level and the baits; Feebas comes from the Good Rod (about 3% of bites) in Meteor Falls and on Route 119, anywhere on the water, with no special tiles.
