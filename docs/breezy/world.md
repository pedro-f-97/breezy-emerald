# Breezy Emerald — World

Changes to maps, events, progression and NPCs compared with base Emerald.
Areas follow the current story order up to Route 115; later areas, which
have only a few changes so far, come at the end. Teams are in
`trainers.party` and wild tables in `wild_encounters.json`; both, with
ground items, gifts and shop stock, are shown in the world viewer.

## Hoenn-Wide Rules

- **Unchanged**: Contests, the PC, Fly and Teleport.
- **No Secret Bases**: Secret Power is only a battle move and every Secret
  Base entrance was removed from the maps. Only DOLLS and CUSHIONS can be
  placed, in the player's room. Decorations of other kinds are no longer
  sold or given, except the Kiss Poster in the Battle Frontier Exchange
  Service Corner. NPC lines about Secret Bases were rewritten (Route 111
  Secret Power man, Route 119 boy and sign, Mossdeep ninja boy's house,
  Fortree decoration shop). The Rhydon doll is no longer obtainable.
- **No hidden items**: every hidden item is a visible item on the ground,
  with the same position, item and flag. Only exception: the Nugget in
  the Trick House end room.
- **No Itemfinder**: the Dowsing Machine has no source.
- **No Mail**: every Mail source gives another item or nothing (ground
  items in the Trick House and the Abandoned Ship, Poké Marts, the
  Lilycove Quiz Lady's preset prizes, the held items of in-game trades),
  and the player's PC has no MAILBOX.
- **No X items**: X items, Dire Hit and Guard Spec. have no source (ground
  items, Poké Marts, Trainer Hill, Battle Pyramid floor items). NPCs that
  recommended them talk about held items instead.
- **Poké Marts**: the city Marts share one common stock whose items unlock
  with the number of badges, plus each city's own special items, always
  on sale. The badge requirement also applies where the same items are
  sold in other shops (Lilycove Department Store 2F, Battle Frontier Mart,
  Trainer Hill). Honey is sold in Petalburg, Rustboro and Fortree.
- **Move Tutors** charge ¥250 per move and can teach any number of times.
- **Night lights**: lamps and Pokémon Center and Poké Mart signs glow at
  night (light objects in each map).

### Former Secret Base entrances

The entrance tiles still look like entrances and must be replaced in
Porymap with the surrounding wall, tree or shrub. Remaining:

| Map | Coordinates (x, y) |
|---|---|
| Route 110 | (16, 25), (17, 25) |
| Route 118 | (47, 14), (67, 6), (29, 5), (47, 5), (46, 5) |
| Route 119 | (5, 2), (4, 89), (5, 15), (7, 101), (34, 24), (31, 73), (16, 81), (16, 28), (26, 81), (19, 76), (18, 76), (4, 15), (6, 2) |
| Route 120 | (28, 62), (30, 62), (26, 10), (29, 85), (18, 12), (38, 54), (31, 23), (5, 76) |
| Route 121 | (40, 11), (18, 13), (43, 7), (42, 7) |
| Route 123 | (47, 3), (49, 3), (57, 5) |
| Route 125 | (53, 10), (55, 11), (7, 25), (24, 32) |
| Route 127 | (59, 67), (59, 72), (67, 63), (61, 21), (45, 24) |

## Main Path

1. Littleroot Town: starter, Pokédex and Poké Balls from Birch; Mom's
   beginner pack at the north exit.
2. Route 103: rival battle (required; opens the way to Route 102).
3. Petalburg City: Wally's battle (required; opens the west exit).
4. Route 104, Petalburg Woods, Rustboro Pond, Rustboro City.
5. Rustboro City: the Devon robbery, Route 116 and Rusturf Tunnel, then
   Mr. Stone's request; the Gym opens after the goods are returned.
6. Roxanne, then the rival at the south exit and Scott's Battle Dome
   challenge.
7. Deep Petalburg Woods: Team Aqua and Norman's return.
8. Petalburg Gym (Norman, second Gym), then Surf from Wally's father.
9. Rustboro City north exit: Scott's Battle Palace challenge, then
   Route 115.
10. Meteor Falls: Team Magma takes the METEORITE; Tabitha's battle
    (required) opens the way to Route 114. Steven, in the Fossil Tunnel,
    receives Mr. Stone's LETTER.
11. Route 114: Wally's second battle (required) by the Meteor Falls exit.

The way south by sea is closed by the Route 104 blockade and the Route 103
Psyducks.

## Littleroot Town

- **Clock**: no wall clock setting; the game uses the real-time clock.
  Entering the room for the first time starts the time-based events.
- **Family**: the player is not Norman's child and the father is never
  mentioned. Mom moved from the big city; the TV news on the first day
  reports the Team Magma and Team Aqua attacks.
- **Birch's lab**: the Pokédex (with the DexNav) and 5 Poké Balls come
  with the starter, in the same scene.
- **Beginner pack**: the first time the player leaves town after the lab,
  Mom gives the Running Shoes, the PokéNav (with Match Call) and an Exp.
  Share, and registers herself.
- **Match Call from the start**: trainers with rematches register after
  the first battle, but rematches still need 5 badges. Mr. Stone is listed
  only after meeting him.
- **Mom at home**: after Birch's rescue, she reacts once to each new
  badge, then heals the party; the Amulet Coin still comes with the Balance
  Badge. After the Hall of Fame she gives the S.S. Ticket (Dad does not
  appear).
- **Mom's Pokémon**: a Delcatty and a Persian wander on the ground floor
  of the player's house (decorative).

## Route 101

- Five small trees added; the Birch rescue scene follows the new layout.

## Route 103

- **Rival battle**: required. Afterwards the rival does not send the
  player back to the lab or give Poké Balls. No rival scene in Oldale
  Town.
- **Psyducks**: nine Psyducks on the west beach block surfing from
  Oldale's side to the east part and Route 110. They leave when given the
  Soothing Tea (`FLAG_HIDE_ROUTE_103_PSYDUCKS`). The boy among them, at
  (20, 10), stands still instead of wandering onto their tiles.
- **Soothing Tea** (new key item): given by an old woman at the tip of the
  east sand spit, reachable on foot only from Route 110
  (`FLAG_RECEIVED_SOOTHING_TEA`).

## Route 102

- New pond, more tall grass and a redrawn middle; trainers can all be
  avoided. Bug Catcher Rick and Youngster Allen share sight tiles (double
  battle with two Pokémon).
- Wally's catching tutorial was removed.

## Petalburg City

- **Wally's battle**: on the first visit, Wally waits at the west
  entrance and challenges the player before he moves to Verdanturf. The
  west exit stays closed until he is beaten. His parents thank the player
  for battling him.
- **Gym closed**: the Gym boy blocks the Gym door while Norman is away
  investigating Team Magma and Team Aqua, until `FLAG_NORMAN_RETURNED`
  (end of the Deep Petalburg Woods event).
- **Fishing Rod**: the fisherman who gives it stands by the west pond
  from the start (no longer in Dewford Town).
- **Poké Mart** moved next to the Pokémon Center.
- **Miltank trade**: a man in front of the southern house (x 21, y 25)
  trades a Miltank (holding Moomoo Milk) for a Tauros, once
  (`INGAME_TRADE_MILTANK`, `FLAG_PETALBURG_NPC_TRADE_COMPLETED`). As in
  every in-game trade, Miltank comes at the level of the Tauros given.

## Route 104

- **Beach**: redrawn, with a sandy cape, a cliff and a grassy area with
  tall grass; a Full Heal on the grassy point. The sand is elevation 3, so
  Surf starts and ends on it; the grassy area south of the cliff and its
  corridor (x 32–33) are elevation 5, entered at (32–33, 33) (elevation 0),
  so the cliff cannot be climbed from the sand. Raised areas use odd
  elevations: even ones draw the player above tree tops.
- **Rock Smash rocks**: four on the beach (Binacle).
- **Team Aqua blockade**: Mr. Briney's stolen boat blocks the only
  channel south to Route 105; trigger tiles turn the player back. Nothing
  sets `FLAG_ROUTE104_AQUA_BLOCKADE_GONE` yet.
- **Mr. Briney** no longer sails and his boat is not docked. After Peeko's
  rescue he gives a Macho Brace (`FLAG_RECEIVED_MACHO_BRACE_FROM_BRINEY`).

## Petalburg Woods

- **Combee swarm**: from Mr. Stone's request until the Deep Petalburg
  Woods event, Combee and a Vespiquen block the central corridor; the way
  south is then the Cut route.
- **Deep Petalburg Woods opening** in the east wall, open at any time.
  From Mr. Stone's request, a Team Aqua Grunt guards it and runs inside
  after losing. If the event is done before the request, the swarm and
  this Grunt never appear.
- **Layout**: redrawn so no ledge can trap the player; two more Cut trees
  in the south. Five Rock Smash rocks (Dwebble); boulder collisions fixed.
- **NPCs**: Hiker Eldon is a trainer and gives the Cutter hint after the
  battle; the Devon researcher asks about Combee; the Miracle Seed girl
  no longer mentions the Stone Badge.
- **New trainers**: Twins Tia & Nia, on every path from the south-west
  entrance to the north exit, and Picnicker Hazel, on the way to the
  opening.

## Rustboro Pond

- **New map**: the north part of Route 104 (the Pretty Petal Flower Shop
  and its pond), with its own name, region map cell and wild table.
  Connected to Rustboro City, Route 104 and Petalburg Woods' north
  entrance.
- **Layout**: redrawn, with two piers; new trainers Fisherman Barrett and
  Young Couple Ivy & Owen (double battle).
- **Pretty Petal Flower Shop**: open from the start; sells Berries instead
  of plant decorations: Cheri, Chesto, Pecha, Rawst, Aspear, Persim, Oran,
  Leppa and the six EV-reducing Berries. The White Herb florist outside
  still needs the third badge.

## Rustboro City

- **Tall grass**: four patches (city wild table).
- **Police**: three officers from the start. One blocks the Gym door until
  the Devon Goods are returned (`FLAG_HIDE_RUSTBORO_CITY_POLICE`); their
  lines follow the robbery.
- **Devon robbery before the Gym**: the stolen goods scene plays the
  first time the player crosses the central street (or near the Gym).
  A Grunt guards the Rusturf Tunnel door on Route 116 and another stands
  in the tunnel's entrance room, both required. The rest of the chain is
  vanilla: Peeko, the goods, Mr. Stone.
- **Devon Corporation 3F**: Mr. Stone gives TM54 False Swipe with the
  letter for Steven, who is in Meteor Falls (not Dewford; his Match Call
  reminder says the same), instead of the PokéNav and TM66 Payback after the delivery
  (instead of the Exp. Share). The Devon scientist scene outside was
  removed.
- **Gym**: one corridor, five required trainers (two added). Two pairs
  share sight tiles: double battles with two Pokémon.
- **Rival**: after the Stone Badge, at the south exit, required and
  without a Yes/No question.
- **Scott's Battle Dome challenge**: after the rival, Scott and Tucker
  block the south exit. Three battles against Tucker; before each, the
  player sees his two Pokémon and picks one or two. A loss heals the party
  without a whiteout; won rounds are kept. Reward: TM100 Low Sweep.
- **Scott's Battle Palace challenge**: after Norman's Gym, Scott and
  Spenser block the north exit to Route 115. One battle against Spenser
  with three chosen Pokémon, Battle Palace style (moves picked by Nature).
  A loss heals the party without a whiteout. Reward: TM75 Swords Dance.

## Route 116

- **Layout**: west part redrawn, with more tall grass; trainers and Cut
  trees moved. Two pairs of trainers share sight tiles (double battles).
  Some items need Cut.
- **Rock Climb**: a test wall leads to a platform with a Revive.

## Deep Petalburg Woods

- **New map**, entered only from Petalburg Woods. Darker than Petalburg
  Woods, with fog; a pond with a diving spot (Surf and Dive). Escape Rope
  works here.
- **Event**: five Team Aqua Grunts (two required) guard the way to the
  pond, where Matt and Shelly search for the Blue Orb. Norman arrives and
  faces Matt; the player battles Shelly (a loss can be retried). Then
  Team Aqua leaves, the Combee swarm calms down, Norman gives TM102 Echoed
  Voice and returns to his Gym (`FLAG_NORMAN_RETURNED`).
- **After the event**: Bug Catchers Liam and Rory appear by the pond.
- **Items**: Silver Powder, Super Potion, Escape Rope.
- **Underwater Deep Petalburg Woods**: a corridor under the pond with a
  Dome Fossil (revived into Kabuto at Devon Corporation 2F).

## Petalburg Gym

- **Second Gym**: ready as soon as Norman is back, instead of after four
  badges. Still the Balance Badge, so Surf works with it; obedience
  counts badges, not which ones. Mom's Amulet Coin and the Trick House
  puzzle that needs the Balance Badge come with it too.
- **Rooms**: all seven are required, in order. Rooms with two doors have
  a decoy that sends the player back to where they came in, and door
  signs no longer name the room.
- **Texts**: Norman and his Gym no longer treat the player as his child.
- **After the battle**: TM42 Facade, then Wally's father gives HM03 Surf.
  He comes in and leaves through the Leader's room's right door, its
  only entrance.
  Wattson's flags move to his own Gym victory.

## Route 115

- Former Secret Base entrances replaced.
- Three Cut trees in the north forest, each with another way around.
- **South part redrawn**: a raised meadow (elevation 5) between Rustboro
  City and the beach at y 60, entered by the step at y 77 from Rustboro
  and by the stairs at x 10–11, y 70 from the west beach. Sea at y 56–59
  separates it from the rest of the route: going north from Rustboro to
  the trainers and Meteor Falls needs Surf (the player has it from
  Norman's Gym on).
- **Meteor Falls entrance** moved north to x 24, y 8, with its sign at
  x 22, y 9.
- **No Terra Cave**: both Terra Cave entrances were removed, and the
  abnormal weather event never picks Route 115 (see Route 114).

## Meteor Falls

- The player's first meeting with Team Magma; Team Aqua does not appear.
- Three Team Magma Grunts stand by the one-tile passages between the
  Route 115 entrance and Prof. Cozmo, so all three are required.
- **Meteorite scene**: on the step into Cozmo's room (x 6, y 23), a Grunt
  runs off with the METEORITE over the bridge towards Route 114 and
  Tabitha battles the player (required). Beaten, he says it is too late,
  as the METEORITE is on its way to Mt. Chimney, and leaves the same way.
- After a loss Tabitha stays by Cozmo (`VAR_METEOR_FALLS_STATE` 1): the
  same step, or talking to him, starts the battle again; the Grunt with
  the METEORITE is gone (temporary flag, hidden on map load).
- Tabitha and the three Grunts share `FLAG_HIDE_METEOR_FALLS_TEAM_MAGMA`
  and leave together. The scene still sets `FLAG_MET_ARCHIE_METEOR_FALLS`,
  which only blocks Match Call on Mt. Chimney until Team Magma is beaten
  there.
- **Fossil Tunnel** (new map `MeteorFalls_FossilTunnel`): its entrance
  replaces the yellow stalactite above the Moon Stone ledge, at the top
  of the west stairs of Cozmo's room (x 2, y 12), so it is reached after
  the meteorite scene. A corridor 3 tiles wide and 24 long with four
  Rock Smash rocks and fixed rocks, always passable without breaking any.
- **Steven** digs at the crater at the end: he leaves the second fossil to
  the player, receives the LETTER and gives TM47 Steel Wing and his Match
  Call number, then leaves (`FLAG_DELIVERED_STEVEN_LETTER`). The Skull
  Fossil on the ground can be taken only after talking to him.

## Route 114

- **Wally's second battle**: after Tabitha's battle in Meteor Falls,
  Wally stands at the top of the stairs below the Meteor Falls exit
  (13, 68), in sight of the exit, so the player can heal first. The
  stairs are the only way out of the exit area: stepping on (13, 70) or
  (14, 70) starts the battle (required); talking to him does too.
- After a loss he stays at the stairs and the battle starts again. Beaten,
  he walks up the stairs and leaves (`FLAG_HIDE_ROUTE_114_WALLY`, set at
  the start of the game and cleared by Tabitha's battle;
  `VAR_METEOR_FALLS_STATE` 3).
- Former Secret Base entrances replaced.
- **No Terra Cave**: both Terra Cave entrances were removed. The abnormal
  weather event never picks Routes 114 or 115, so Groudon's Terra Cave
  appears only on Routes 116 and 118 (four locations). The location
  constants of Routes 114 and 115 keep their values, as other tables are
  indexed by them.
- **West path** from the Meteor Falls exit area: a Rock Smash rock at
  (11, 64) opens a path north along the west cliffs, with two more rocks
  at (12, 60) and (7, 54) and a stair at (8, 49) down to the meadow west
  of the centre.
  Without Rock Smash it stays closed, so Wally's battle cannot be skipped.

## Later Areas

- **Dewford Town**: the Fishing Rod fisherman moved to Petalburg City.
  After Brawly, Scott gives HM05 Rock Climb outside the Gym; Brawly's
  badge line names Rock Climb.
- **Granite Cave 1F**: the Hiker gives TM70 Flash. Steven is no longer in
  Granite Cave (Steven's room is empty), and the Hiker no longer mentions
  him.
- **Mauville City**: Rydel gives a single BIKE with two modes whatever the
  answer to his question. The woman in House 2 gives the Coin Case without
  asking for Mail.
- **Route 110**: no rival battle (moved to Route 111). The Trick
  Master's final reward is TM92 Trick Room (instead of a tent), and
  Mechadoll 3's first question asks about Burn Heals and a Super Potion.
- **Desert (new map)**: the desert is no longer part of Route 111. It is
  its own map (`MAP_DESERT`, named DESERT, region map cells x 9, y 2–4,
  drawn as a route beside Route 111, Mirage Tower landmark at the top
  cell and Desert Ruins at the bottom; their own region map sections
  `MAPSEC_MIRAGE_TOWER` and `MAPSEC_DESERT_RUINS` sit at (9, 2) and (9, 4),
  and `region_map.c` pairs the Mirage Tower with `MAPSEC_DESERT` instead of
  Route 111), connected to Route 111's east edge (Desert y 0 is
  Route 111 y 35). It keeps the old desert's tiles, trainers, items, the
  Mirage Tower and the Desert Ruins, shifted by (−11, −35); its weather
  is always a sandstorm and its music the desert theme, so Route 111 has
  no sandstorm triggers. Dusty's rematch is registered on the Desert.
  The Mirage Tower's hidden version is `LAYOUT_DESERT_NO_MIRAGE_TOWER`;
  Route 111 no longer swaps layouts (its old no-tower copy was removed).
  The north was redrawn on 2026-12-14 for the Desert Passage door; Drew
  moved from (18, 2) to (18, 22) and the Protein from (8, 20) to (19, 9).
  Five Rock Smash rocks on the sand, never blocking a path: (10, 16),
  (20, 21), (21, 13), (22, 45) and (22, 60) (`FLAG_TEMP_11`–`15`); they
  give Shuckle (`pokemon.md`).
- **Route 111 desert entrances**: two openings on the east edge, north
  (x 39, y 39–41) and south (x 39, y 57–58, blocked by Rock Smash rocks
  at (39, 57) and (38, 58), with a third at (38, 60)). Stepping on an opening without the Go-Goggles
  shows the sandstorm message and pushes the player back. The north and
  south parts of Route 111 are connected only through the Desert.
- **Route 111 rival and Go-Goggles**: the first time the player walks
  east towards the north entrance (x 31, y 35–43) without the
  Go-Goggles, the rival comes out of the desert (spawned off-screen at
  x 39, y 40) and battles (required; `VAR_ROUTE111_RIVAL_STATE`, rival
  object hidden by `FLAG_HIDE_ROUTE_111_RIVAL`). After a win the rival
  gives the Go-Goggles (`FLAG_RECEIVED_GO_GOGGLES`) and leaves into the
  desert; after a loss the scene repeats. The rival no longer appears in
  Lavaridge Town after Flannery.
- **Route 111**: the north part no longer needs the Mach Bike (the muddy
  slopes were replaced by paths and steps). The former desert area is
  open ground with tall grass and a pond, with new grass, surfing and
  fishing tables.
- **Route 113**: the Glass Workshop makes only the flutes.
- **Route 118 and Mossdeep City**: the Good Rod and Super Rod fishermen
  fix a GOOD BAIT and a SUPER BAIT on the Fishing Rod (rod levels 2 and
  3), giving the rod first if the player has none.
- **Fallarbor Town**: the Move Reminder charges ¥500 per move. No Battle
  Tent: its building, door and sign were removed (the tent maps remain,
  unreachable). In its place, a cave entrance at (7, 3) leads to the
  Desert Underpass, open from the start (warp 1, so the other warp
  numbers are unchanged). The Desert Underpass is shown in Fallarbor
  Town's cell on the region map and the Pokédex area screen, and is no
  longer a Route 114 landmark.
- **Desert Passage (new, In Progress)**: a two-floor cave (`MAP_DESERT_PASSAGE_1F`
  and `MAP_DESERT_PASSAGE_B1F`, Cave tileset, 32×26 each), entered by a cave
  door in the north cliff of the Desert at (19, 1), open from the start.
  1F has the entrance, a cave door in its north wall at (5, 4), and a ladder down at (28, 4) to B1F
  (ladder up at (27, 4)). It has its own wild Pokémon (`pokemon.md`) and four
  trainers (`trainers.md`). Items (Poké Balls, one flag each,
  `FLAG_ITEM_DESERT_PASSAGE_*`): 1F Hyper Potion (18, 10), Escape Rope (6, 9)
  and Ether (16, 22); B1F Revive (1, 6), Full Heal (3, 23) and Soft Sand
  (29, 10). B1F has a second exit, a mat at (17, 24) (warp 1) above the
  cave opening in the south wall (16–18, 25), leading to the Rocky Canyon.
  - Open: Soft Sand is also given by the girl on Route 109
    (`Route109_EventScript_SoftSandGirl`); her gift is to be changed to
    another item (not decided yet).
- **Rocky Canyon (new, In Progress)**: `MAP_DESERT_CANYON`, a route-type map
  (36×72, General + Fortree tilesets, `MAP_TYPE_ROUTE`, so it is tinted by
  time of day; music `MUS_ROUTE110`, the Route 111 theme). Its own region
  map section `MAPSEC_ROCKY_CANYON`, named ROCKY CANYON (stone popup), takes
  the three empty cells x 10, y 0–2 between the Desert and Route 119
  (its top cell touches the northernmost Route 119 cell). The cells are
  drawn as a route in the style of the others (orange at the top, sand
  lower down; region map tiles 236–238), and it has no Fly point. The player walks along the bottom of a rocky canyon cut
  into a sand plateau that cannot be reached. It is entered in the south
  by a cave door at (10, 60) (warp 0, to the Desert Passage B1F mat). It
  winds north through narrow passages, with a small nook to the west
  (around (9, 30)) and one to the east (around (27, 24)), to a second cave
  door at the top, (21, 5) (warp 1, to the Route 119 cave door at (5, 6)). The walls and the
  plateau are decorated with rocks (details not re-checked since the
  2026-12-14 redraw). The canyon floor uses metatiles with
  `MB_CAVE`, so wild Pokémon can appear anywhere on it (`gameplay.md`).
  Wild Pokémon (land only, the same day and night, Lv. 28–30): Machoke and
  Tyrogue most often, then Onix and Rhyhorn; the Larvitar line is rare
  (10% together; Larvitar Lv. 28–29, Pupitar Lv. 30 in the two rarest
  slots). Three trainers, all required (`trainers.md`). Still to do: items.
- **Fiery Path**: the way between its two doors is closed in the
  corridor below the north door, so Route 112 (and Route 111) north and
  south are no longer linked through the cave. From north to south:
  three Strength boulders at (18, 9), (19, 9) and (20, 9)
  (`FLAG_TEMP_17`–`19`); a Team Magma drilling machine from the Magma
  Hideout at (18–19, 10–11) (metatiles `0x358`, `0x359`, `0x360`,
  `0x361`); a Magma Grunt at (20, 11) who only talks. The grunt is
  hidden and the machine replaced with cave floor (`FieryPath_OnLoad`)
  once `FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY` is set (end of the Mt. Chimney
  event); the boulders need Strength (Heat Badge). The Toxic TM branch
  (y 15) and the Fire Stone stay on the south side. Unchanged for now:
  the vanilla first-entry script that moves Scott to Fallarbor
  (`FLAG_LANDMARK_FIERY_PATH`).
- **Desert Underpass**: the Claw Fossil is there from the start (no longer
  the fossil left over from the Mirage Tower choice).
- **Mirage Tower 4F**: only the Root Fossil; taking it still makes the
  tower collapse, without the second fossil sinking into the sand.
- **Route 114 Fossil Maniac's tunnel**: no longer leads to the Desert
  Underpass. The dug end is a rock wall from the start, and the Fossil
  Maniac's cave-in line and post-game move are removed.
- **Slateport City**: the market decoration stall sells nothing.
- **Route 119**: a third invisible Kecleon (`Route119_EventScript_Kecleon3`,
  `FLAG_HIDE_ROUTE_119_KECLEON_3`) at (28, 11), in a one-tile nook south
  of the path west of Fortree City, next to the Trainer Tips sign. It
  works like the two vanilla Kecleon (`EventScript_Kecleon`): with the
  Devon Scope it starts a wild battle with a Kecleon (Lv. 30) and is gone
  after the battle.
- **Route 119 north-west**: the area above the waterfall north of the
  Weather Institute is redrawn as a lake (elevation 1) fed by the river. A
  bridge at y 8–9 crosses it from the path west of Fortree City to a cave
  door at (5, 6) (warp 2, to the Rocky Canyon north door at (21, 5)). The lake can only be
  reached by climbing the waterfall; most of it uses the vanilla river
  metatile, which has no Surf encounters. The Rare Candy is at (13, 18).
- **Route 119 stall battle**: until Winona is beaten, a battle between a
  Snorlax and a Blissey blocks the way south at y 13: a trainer (29, 13),
  Snorlax (30, 13), Blissey (31, 13) and a trainer (32, 13), plus a
  spectator in the tall grass at (34, 13). Talking to them is flavour only
  (both trainers are stalling). They disappear when Winona is beaten
  (`FLAG_HIDE_ROUTE_119_STALL_BATTLE`, set in the Fortree Gym), so Route
  119 south of Fortree City is reached after the Feather Badge.
- **Route 119 Wally**: Wally replaces the rival battle. Stepping on
  (25, 31) or (26, 31) the first time (`VAR_ROUTE119_STATE` 0) makes him
  walk across the bridge from (17, 33); the battle is required. Beaten, he
  gives HM02 Fly (`FLAG_RECEIVED_HM_FLY`) and flies away on his Altaria
  (`VAR_ROUTE119_STATE` 1). The two rival objects now show Wally
  (`LOCALID_ROUTE119_WALLY_ON_BRIDGE`, `LOCALID_ROUTE119_WALLY`); Scott no
  longer appears after the battle and his object was removed.
- **Route 119 Weather Institute**: Team Aqua never comes. On entering
  Route 119 (`Route119_EventScript_SetInstituteWithoutAqua`), the
  institute is set to its final state (`VAR_WEATHER_INSTITUTE_STATE` = 2,
  `FLAG_HIDE_ROUTE_119_TEAM_AQUA`): no Grunts on the Route 119 bridge or
  inside, the workers on 1F and the scientist in his place on 2F. The
  scientist gives Castform (Lv. 30, holding Mystic Water) the first time
  the player talks to him, because the player is helping Professor Birch
  with the Pokédex. The Shelly and Grunt battles (`TRAINER_SHELLY_WEATHER_INSTITUTE`,
  `TRAINER_GRUNT_WEATHER_INST_1`–`5`) and their scripts are unused.
- **Fortree City**: the decoration shop sells nothing. Steven gives the
  Devon Scope at the west entrance (from Route 119): the first time the
  player steps on x 1, y 7–10, Steven (at (4, 8)) walks up, gives the
  Devon Scope (`FLAG_RECEIVED_DEVON_SCOPE`) so that the player can reach
  the Gym past the invisible Kecleon, and flies away
  (`VAR_FORTREE_STEVEN_STATE`, 0 = waiting, 1 = done). The Gym's Kecleon
  at (25, 8) is unchanged.
- **Scott's Battle Arena challenge** (Fortree City): after Winona's Gym,
  Scott (1, 8) and Greta, the Arena Tycoon (1, 9), block the west exit to
  Route 119 (`FLAG_HIDE_FORTREE_CITY_SCOTT_ARENA`, cleared when Winona is
  beaten). Stepping on x 3, y 7–11 brings the player in front of them;
  the first time, Greta explains the Arena rules. One battle against
  Greta (`TRAINER_GRETA_FORTREE`) with three chosen Pokémon, Battle Arena
  style: one-on-one in the chosen order, no switching, and a judgment
  after three turns. A loss (or a draw) heals the party without a
  whiteout and can be retried. Reward: TM86 Grass Knot; Scott's counter
  (`VAR_SCOTT_STATE`) goes up by one. `VAR_FORTREE_STEVEN_STATE`: 2 =
  waiting, 3 = rules explained, 4 = done. Scott's PokéNav call after the
  Fortree Gym was removed (`FLAG_SCOTT_CALL_FORTREE_GYM` is no longer
  set).
- **Route 120**: Steven no longer waits on the bridge
  (`FLAG_HIDE_ROUTE_120_STEVEN` is set in Fortree City), so there is no
  battle with the bridge Kecleon. The bridge Kecleon at (12, 16) stays
  (invisible, "Something unseeable is in the way."), and a couple at
  (13, 15) and (13, 16), stuck behind it and unable to see it, blocks the
  bridge, which is the only way south. Nothing removes them yet
  (`FLAG_HIDE_ROUTE_120_BRIDGE_COUPLE` is not set by any script).
- **Lilycove City**: Department Store 3F right counter is empty (X items);
  5F poster and mat counters sell nothing (dolls and cushions kept); the
  Rooftop clear-out sale has sold out. The Museum 2F curator gives a Prism
  Scale.
- **Battle Frontier**: Scott gives a Pearl String (50 wins) and a Big
  Nugget (100 wins) instead of the shields.
