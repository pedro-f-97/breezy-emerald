# Breezy Emerald — World

Changes to maps, events, progression and NPCs compared with base Emerald.
Areas follow the current story order up to Route 119; smaller changes in
other places come at the end. Teams are in
`trainers.party` and wild tables in `wild_encounters.json`; both, with
ground items, gifts and shop stock, are shown in the world viewer.

## Hoenn-Wide Rules

- **Unchanged**: Contests, the PC (except its look and the box
  wallpapers), Fly and Teleport.
- **No Secret Bases**: Secret Power is only a battle move and every entrance
  was removed from the maps. Only DOLLS and CUSHIONS can be placed, in the
  player's room; other decorations are no longer sold or given, except the
  Kiss Poster in the Battle Frontier Exchange Service Corner. The Rhydon doll
  is not obtainable. NPC lines about Secret Bases were rewritten.
- **No hidden items**: every hidden item is a visible item on the ground
  (except the Nugget in the Trick House end room). **No Itemfinder**: the
  Dowsing Machine has no source.
- **No Mail**: every Mail source gives another item or nothing, and the
  player's PC has no MAILBOX.
- **No X items**: X items, Dire Hit and Guard Spec. have no source; NPCs that
  recommended them talk about held items instead.
- **Poké Marts**: the city Marts share one common stock that unlocks with the
  number of badges, plus each city's own special items. The badge requirement
  also applies in Lilycove Department Store 2F, the Battle Frontier Mart.
  Honey (¥100) is sold in Petalburg, Rustboro and Fortree.
- **Move Tutors** charge ¥250 per move and can teach any number of times.
- **TM tutors** in the Pokémon Centers of Rustboro, Mauville, Dewford and
  Sootopolis (`moves.md`). They stand behind a counter on the west side and
  are talked to across it; those four centers have no stairs to the 2F.
- **Night lights**: lamps and Pokémon Center and Poké Mart signs glow at
  night (light objects in each map).

### Former Secret Base entrances

The entrance tiles still look like entrances and must be replaced in
Porymap with the surrounding wall, tree or shrub. Remaining:

| Map | Coordinates (x, y) |
|---|---|
| Route 118 | (47, 14), (67, 6), (29, 5), (47, 5), (46, 5) |
| Route 119 | (5, 2), (4, 89), (5, 15), (7, 101), (34, 24), (31, 73), (16, 81), (16, 28), (26, 81), (19, 76), (18, 76), (4, 15), (6, 2) |
| Route 120 | (28, 62), (30, 62), (26, 10), (29, 85), (18, 12), (38, 54), (31, 23), (5, 76) |
| Route 121 | (40, 11), (18, 13), (43, 7), (42, 7) |
| Route 123 | (47, 3), (49, 3), (57, 5) |
| Route 125 | (53, 10), (55, 11), (7, 25), (24, 32) |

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
12. Route 113 and Fallarbor Town, then the north of Route 111 (and the north
    of Route 112), where the rival's required battle comes before the Desert
    and gives the Go-Goggles.
13. The Desert, the Desert Passage and the Rocky Canyon lead to Route 119 and
    Fortree City.
14. Fortree City: Steven's Devon Scope, the Gym (Winona), then Scott's Battle
    Arena challenge; Route 119 south, with Wally's required battle.
15. Route 118 and Mauville City: Team Magma holds New Mauville and the
    Gym stays closed until it is beaten.

The areas after Mauville City are not reworked yet.
The way south by sea is closed by the Route 103 Psyducks and, until the
submarine is stolen in Slateport City, the Route 104 blockade.

## Littleroot Town

- No wall clock setting; the game uses the real-time clock.
- The player is not Norman's child and the father is never mentioned. Mom
  moved from the big city; the first TV news reports the Team Magma and
  Team Aqua attacks.
- Birch gives the Pokédex (with the DexNav) and 5 Poké Balls with the
  starter, in the same scene, and explains the DexNav.
- Beginner pack: the first time the player leaves town after the lab, Mom
  gives the Running Shoes, the PokéNav (with Match Call) and an Exp. Share,
  and registers herself.
- Match Call from the start: trainers with rematches register after the
  first battle, but rematches still need 5 badges. Mr. Stone is listed only
  after meeting him.
- Mom reacts once to each new badge, then heals the party; the Amulet Coin
  still comes with the Balance Badge. After the Hall of Fame she (not Dad)
  gives the S.S. Ticket.
- A Delcatty and a Persian wander on the ground floor of the player's
  house (decorative).

## Route 101

- Five small trees added; the Birch rescue scene follows the new layout.

## Route 103

- A Youngster guarding the way to the rival must be beaten, and the
  rival battle is required too; afterwards the rival does not send the
  player back to the lab or give Poké Balls. No rival scene in Oldale Town.
- Nine Psyducks on the west beach block surfing from Oldale's side to the
  east part and Route 110. They leave when given the Soothing Tea (new key
  item), which an old woman at the tip of the east sand spit gives, reachable
  on foot only from Route 110.

## Route 102

- New pond, more tall grass and a redrawn middle; trainers can all be
  avoided. Some trainer pairs share sight tiles (double battles).
- Wally's catching tutorial was removed.

## Petalburg City

- Wally waits at the west entrance on the first visit and challenges the
  player before he moves to Verdanturf; the west exit stays closed until he
  is beaten.
- Prof. Birch calls on the first arrival and is registered in Match Call (no
  longer on Route 110).
- The Gym boy blocks the Gym until Norman returns (end of the Deep
  Petalburg Woods event).
- The fisherman who gives the Old Rod stands by the west pond from the
  start (no longer in Dewford Town).
- The Poké Mart moved next to the Pokémon Center.
- A man in front of the southern house trades a Miltank (holding Moomoo
  Milk) for a Tauros, once, at the level of the Tauros given.

## Route 104

- Beach redrawn: a sandy cape, a cliff and a grassy area with tall grass
  and a Full Heal. Surf starts and ends on the sand, and the cliff cannot be
  climbed from it. Four Rock Smash rocks on the beach.
- Team Aqua blockade: Mr. Briney's stolen boat blocks the only channel
  south to Route 105 and turns the player back, until Team Aqua steals the
  submarine in Slateport City. The boat is then moored by the steps
  inside the Aqua Hideout, and Mr. Briney laments its loss.
- Mr. Briney no longer sails. After Peeko's rescue he gives a Macho Brace.

## Petalburg Woods

- Combee swarm: from Mr. Stone's request until the Deep Petalburg Woods
  event, Combee and a Vespiquen block the central corridor; the way south is
  then the Cut route.
- A Deep Petalburg Woods opening in the east wall is open at any time. From
  Mr. Stone's request a Team Aqua Grunt guards it and runs inside after
  losing. If the event is done before the request, the swarm and the Grunt
  never appear.
- Redrawn so no ledge can trap the player; two more Cut trees in the south
  and five Rock Smash rocks.
- Hiker Eldon is a trainer and gives the Cutter hint; the Devon researcher
  asks about Combee; the Miracle Seed girl no longer mentions the Stone
  Badge. New trainers: Twins Tia & Nia and Picnicker Hazel.
- An Aroma Lady next to the honey tree explains honey trees and gives 3 Honey,
  once.
- The Team Aqua Grunt who robs the Devon researcher drops TM46 Thief as he
  runs away.

## Rustboro Pond

- New map: the north part of Route 104 (the Pretty Petal Flower Shop and its
  pond), with its own name and wild table, linked to Rustboro City,
  Route 104 and Petalburg Woods.
- Two piers; new trainers Fisherman Barrett and Young Couple Ivy & Owen
  (double battle).
- The Pretty Petal Flower Shop is open from the start and sells Berries
  (Cheri, Chesto, Pecha, Rawst, Aspear, Persim, Oran, Leppa and the six
  EV-reducing Berries) instead of plant decorations. The White Herb florist
  outside still needs the third badge.

## Rustboro City

- Four tall grass patches with their own wild table.
- Three police officers from the start; one blocks the Gym door until the
  Devon Goods are returned.
- Devon robbery before the Gym: the scene plays the first time the player
  crosses the central street. A Grunt guards the Rusturf Tunnel door on
  Route 116 and another stands in the tunnel entrance, both required. The
  rest of the chain is vanilla: Peeko, the goods, Mr. Stone.
- Devon Corporation 3F: Mr. Stone gives TM54 False Swipe and the letter for
  Steven, who is in Meteor Falls (not Dewford), instead of the PokéNav; after
  the delivery he gives 7 Great Balls instead of the Exp. Share. The Devon
  scientist scene outside was removed.
- Gym: one corridor, five required trainers (two added); two pairs are
  double battles.
- The rival waits at the south exit after the Stone Badge: required, no
  Yes/No question; the rival leaves after being defeated.
- Walda's father: any funny phrase makes Walda laugh, and he gives a Rare
  Candy once instead of box wallpapers.
- Scott's Battle Dome challenge: after the rival, Scott and Tucker block the
  south exit. Three battles against Tucker; before each, the player sees his
  two Pokémon and picks one or two. A loss heals the party without a
  whiteout; won rounds are kept. Reward: PP Up and HP Up, and Scott registers
  in the Match Call.
- Scott's Battle Palace challenge: after Norman's Gym, Scott and Spenser
  block the north exit to Route 115. One battle against Spenser with three
  chosen Pokémon, Battle Palace style (moves picked by Nature). A loss heals
  the party without a whiteout. Reward: Protein and Iron.
- The Pokémon Day Care moved here from Route 117, in the north of the city.
  The Day Care Man stands outside and steps aside when an egg is waiting, and
  the Pokémon being raised wander outside. Route 117 has no Day Care any more.

## Route 116

- West part redrawn with more tall grass; trainers and Cut trees moved;
  some items need Cut. Two pairs of trainers are double battles.
- A Rock Climb test wall leads to a platform with a Revive.

## Deep Petalburg Woods

- New map, entered only from Petalburg Woods: darker, with fog and a pond
  with a diving spot (Surf and Dive). Escape Rope works here.
- Event: five Team Aqua Grunts (two required) guard the way to the pond,
  where Matt and Shelly search for the Blue Orb. Norman arrives, heals the
  party and faces Matt; the player battles Shelly (a loss can be retried,
  without another heal). Then Team Aqua leaves, the Combee swarm calms down,
  and Norman gives 2 Super Potions and 2 Ethers and returns to his Gym.
- After the event, Bug Catchers Liam and Rory, Fisherman Miles and Hex Maniac
  Selene appear.
- Items: Silver Powder, Super Potion, Escape Rope.
- Underwater Deep Petalburg Woods: a corridor under the pond with a Dome
  Fossil (revived into Kabuto at Devon Corporation 2F).

## Petalburg Gym

- Second Gym: ready as soon as Norman is back, instead of after four
  badges. It still gives the Balance Badge, so Surf works with it; obedience
  counts badges, not which ones. Mom's Amulet Coin and the Trick House
  puzzle that needs the Balance Badge come with it.
- All seven rooms are required, in order. Each has a single door, in the
  middle of the wall (no door choice), and door signs no longer name the room.
- Norman and his Gym no longer treat the player as his child.
- After the battle: TM42 Facade. The player walks out, and at the Gym door
  Wally's father thanks them for inspiring Wally and gives HM03 Surf. He no
  longer interrupts in the Gym or takes the player to his house.
  Wattson's flags move to his own Gym victory.

## Route 115

- Former Secret Base entrances replaced; three Cut trees in the north
  forest, each with another way around.
- South part redrawn: a raised meadow between Rustboro City and the beach.
  Going north from Rustboro to the trainers and Meteor Falls needs Surf
  (the player has it from Norman's Gym on).
- The Meteor Falls entrance moved north.
- No Terra Cave: both entrances were removed.

## Meteor Falls

- The first meeting with Team Magma; Team Aqua does not appear.
- Three Team Magma Grunts stand in the one-tile passages between the Route 115
  entrance and Prof. Cozmo, so all three are required.
- Meteorite scene on the step into Cozmo's room: a Grunt runs off with the
  METEORITE over the bridge towards Route 114 and Tabitha battles the player
  (required). Beaten, he says it is too late, as the METEORITE is on its way
  to Mt. Chimney, and leaves the same way. After a loss he stays by Cozmo and
  the battle starts again.
- Fossil Tunnel (new map): its entrance is at the top of the west stairs of
  Cozmo's room, so it is reached after the meteorite scene. A long corridor
  with four Rock Smash rocks, always passable without breaking any. Steven
  digs at the crater at the end: he receives the LETTER, gives TM47 Steel
  Wing and his Match Call number, and leaves. The Skull Fossil can be taken
  only after talking to him.

## Route 114

- Wally's second battle: after Tabitha, Wally stands at the stairs below the
  Meteor Falls exit, in sight of it, and heals the party before the battle. The stairs
  are the only way out of the exit area, so the battle is required. After a
  loss he stays and the battle starts again; beaten, he leaves up the stairs.
- Former Secret Base entrances replaced.
- No Terra Cave: both entrances were removed.
- A west path from the Meteor Falls exit area opens with Rock Smash; without
  it the path stays closed, so Wally's battle cannot be skipped.
- WREN, Lanette's assistant, stands by the PC in her house. He makes three
  claims about how a type fares against the player's own Pokémon, some of them
  wrong, and the player says whether each is true. Three right
  answers in a row earn, once a day, a Berry that halves a super-effective hit
  one of those Pokémon is weak to. It can be tried again at once after a
  mistake, and played without a prize for the rest of the day.

## Route 113 and Fallarbor Town

- The Glass Workshop makes only the flutes.
- Fallarbor Town has no Battle Tent; a cave entrance in its place leads to the
  Desert Underpass, open from the start. The Move Reminder charges ¥500 per
  move.
- Rydel's bike shop is in Fallarbor Town instead of Mauville City; he gives
  a single BIKE with two modes whatever the answer.
- Desert Underpass: the Claw Fossil is there from the start. The Fossil
  Maniac's tunnel on Route 114 no longer leads to it (the dug end is a rock
  wall) and his cave-in line is removed.

## Route 111 and the Desert

- Route 111: the north part no longer needs the Mach Bike (the muddy slopes
  were replaced by paths and steps). The former desert area is open ground
  with tall grass and a pond. The north and south parts are connected only
  through the Desert.
- Route 111 has no Trainer Hill. In its mountain area, reached with Rock Climb,
  the upper level holds the Plume Fossil, behind Rock Smash rocks, and seven
  Rock Smash rocks stand on both levels (the others block no path). The
  route's Rock Smash rocks give the Geodude line.
- The Winstrate family's reward is a Choice Scarf instead of a Macho Brace.
- The rival's required battle comes before the Desert, on the way to its north
  entrance; the rival gives the Go-Goggles after a win, and the scene repeats
  after a loss. No rival in Lavaridge Town after Flannery.
- The Desert is a new map, no longer part of Route 111, entered through two
  openings on Route 111's east edge (the south one blocked by Rock Smash
  rocks that stay broken once smashed). Without the Go-Goggles the sandstorm
  pushes the player back. It keeps the old desert's trainers, items, Mirage
  Tower and Desert Ruins, always has a sandstorm with the desert music, and
  is drawn as a route on the region map. Five Rock Smash rocks on the sand
  can give a Shuckle.
- Mirage Tower 4F has only the Root Fossil; taking it still collapses the
  tower.
- **Desert Oasis** (new): a small area through an opening in the
  south of the Desert's east side, with its own name, shown on the Desert's
  region map tile (no Fly point). Clear weather, a pond, palm trees, tall
  grass on sand and a ledge reached with Rock Climb, with a Rare Candy. Its
  own wild Pokémon in the grass and the pond.

## Desert Passage and Rocky Canyon

- **Desert Passage** (new, In Progress): a two-floor cave entered from the
  Desert's north cliff, with its own name and region map section, its own
  wild Pokémon, four trainers and six items. Both floors are dark, and a
  Hiker by the entrance gives TM70 Flash. B1F has a second exit to the Rocky Canyon. Open: the Soft Sand here
  is also given by the girl on Route 109, whose gift is to be changed (not
  decided).
- B1F has two ponds, each with a diving spot (Surf and Dive) into Underwater
  Desert Passage B1F, an empty room with no items or encounters. The upper
  pond is a sealed area with no way in on foot, reached only by diving in the
  lower pond and surfacing under it; the Jaw Fossil lies at the west end of
  its sand strip (revived into Tyrunt on Devon Corporation 2F).
- **Rocky Canyon** (new, In Progress): a route-type map between the Desert
  Passage and Route 119, with its own name and region map cells (no Fly
  point). Wild encounters happen anywhere on its floor. Five required
  trainers and a few consumable items. Two Rock Climb walls and a Mach Bike
  slope are optional; one of the items is reachable only with Rock Climb. A
  house in the south is the Hiker's Rest, an inn with a PC where the Hiker at
  the counter heals the party for free.

## Route 112 and Fiery Path

- The Fiery Path is closed below its north door by three Strength boulders, a
  Team Magma drilling machine and a Magma Grunt who only talks, so Route 112
  north and south are not linked through the cave. After the Groudon scene in
  the Magma Hideout the Grunt and the machine are gone and the boulders need
  Strength (Heat Badge). The Toxic TM branch and the Fire Stone stay on the south side.
- The Fiery Path has a second entrance that leads to the Magma Hideout's
  second floor, whose zigzag corridors are blocked by two Strength boulders.
- The Magma Hideout entrance in Jagged Pass is always open and unguarded. The
  Magma Emblem is no longer given.
- Until the Groudon scene two policemen, investigating Team Magma on Mt.
  Chimney, block the Cable Car on Route 112, and it does not run from the top
  either. Jagged Pass and Lavaridge Town are reached through the Fiery Path and
  the Magma Hideout.
- Mt. Chimney has no Team Aqua and Team Magma event: its trainers and the Lava
  Cookie lady are there from the start. The Meteorite machine stands on the
  Hideout's top floor and does not respond.
- Groudon scene on the Hideout's top floor: on the way to Maxie, Tabitha
  blocks the corridor and battles the player (required; after a loss the scene
  restarts). Beaten, he hands over the METEORITE. Maxie awakens Groudon with
  the RED ORB and keeps it under his control; Maxie is not fought. The rival
  (May for a male player, Brendan for a female) arrives, the two escape to
  Jagged Pass, and the rival says they must find a way to stop Team Magma and
  leaves. Prof. Birch then calls: he puts the player, the rival, Wally, who
  helps with his fieldwork, and a friend he trades research with (Steven) in
  touch. Afterwards the Hideout is empty, Prof. Cozmo is home in Fallarbor
  Town and the Fiery Path is freed. The next time the player enters, a Grunt
  by the entrance says Team Magma no longer needs the Hideout and leaves.
- Groudon's drought: from the Groudon scene on, towns, routes and the sea have
  a drought instead of their normal weather (clear, sunny, cloudy or rain,
  including the Route 119 and 123 cycles), so battles there start in sunshine.
  The Desert's sandstorm, volcanic ash, Mt. Pyre's fog and the other special
  weathers stay; caves, buildings and underwater areas are unaffected. It has
  no end yet. Every drought outside battle has warm, dry colors that pulse
  slowly and follow the time of day.

## Lavaridge Gym

- One floor instead of two: a lava cave with lava pools, with the eight
  trainers in sight of the path to Flannery. They are no longer buried in the
  sand, and the basement and its sand holes are gone (the B1F map stays in
  the ROM, unreachable). Two ledges on the east side, jumped southwards only,
  are a shortcut from Flannery back to the entrance.
- Wally's fourth battle: when the player leaves the Gym after beating
  Flannery, Wally runs up, heals the party and battles; once beaten, he gives
  HM04 Strength and flies away. After a loss the player always wakes up in
  Lavaridge Town, where Wally waits by the Pokémon Center and offers the
  battle again; it can be refused and taken later.
- Wanda's boyfriend, in the Rusturf Tunnel, gives a Muscle Band instead of
  HM04 (at Wanda's house if the Bag was full).

## Fortree City

- The decoration shop sells nothing.
- Steven gives the Devon Scope at the west entrance and flies away, so the
  player can reach the Gym past the invisible Kecleon.
- A man beside that Kecleon, who never manages to find one, trades an Audino
  (Careful, Regenerator, good IVs, holding a Sitrus Berry) for a Kecleon.
- Scott's Battle Arena challenge: after Winona, Scott and Greta, the Arena
  Tycoon, block the west exit to Route 119. One battle against Greta with
  three chosen Pokémon, Battle Arena style (one-on-one in the chosen order, no
  switching, a judgment after three turns). A loss or draw heals the party
  without a whiteout and can be retried. Reward: Calcium and Zinc. Scott's
  PokéNav call after the Fortree Gym was removed.

## Route 119 and Route 120

- Until Winona is beaten, a Snorlax and Blissey stall battle blocks the
  second steps south of Fortree City, so the tall grass before them is open
  but Wally's battle and the rest of Route 119 come after the Feather Badge.
- A third invisible Kecleon, working like the vanilla ones (Devon Scope, wild
  Kecleon). The area north-west of the Weather Institute is a lake with a
  bridge to a cave door leading to the Rocky Canyon.
- Wally replaces the rival battle (required): he walks across the bridge and,
  once beaten, gives HM02 Fly and flies away. Scott no longer appears.
- Team Aqua never comes to the Weather Institute; no Grunts on the bridge or
  inside. The scientist gives Castform (Lv. 30, holding Mystic Water) the
  first time the player talks to him, because the player is helping Professor
  Birch with the Pokédex.
- Route 120: Steven no longer waits on the bridge. A couple stuck
  behind the bridge Kecleon blocks the bridge, the only way south, until Tate
  and Liza are beaten; the Kecleon is then battled with the Devon Scope like
  the others.

## Mauville City and New Mauville

- Team Magma has taken New Mauville, looking for more about the Red Orb
  that powered it. A guard blocks the Gym door until the event is over, and
  several townspeople comment on it.
- There is no Basement Key: the door is open. A Grunt guards the entrance,
  more Grunts stand inside along the puzzle's route, and an Admin
  candidate (a Grunt chosen by the leader, who must prove herself) waits
  by the generator with Wattson, whom she beat.
- After she is beaten the player learns the Red Orb is already at Mt.
  Chimney, and Team Magma leaves. Wattson gives TM Thunderbolt, switches the
  generator off and returns to his Gym.
- The rival's battle after Wattson (required): the rival, who won the
  Dynamo Badge long before, runs up outside the Gym, heals the party and
  battles.
  After a loss the player wakes up in Mauville City, where the rival waits by
  the Pokémon Center; the battle can be refused and taken later.

## Other Changes

- **Dewford Town**: the Old Rod fisherman moved to Petalburg City
  and the Super Rod fisherman moved here from Mossdeep City.
  The Knuckle Badge unlocks Dive outside battle. The town has a Poké Mart with the
  common stock and no special items. To the south, Route 135 leads west into
  the centre of the island (still being built), with its own name and region
  map cell west of the town (no Fly point); its soil grows two Passho
  Berry trees and an Occa Berry tree, planted from the start of a new game.
  Outside the house beside them, a Hiker talks about the Berries; inside, an old
  woman gives two random Berries once a day, only those that halve a
  super-effective hit (Occa to Babiri, and Roseli).
- **Mossdeep City**: after the meeting on Route 130, Steven, the rival and
  Wally wait at Steven's house: Rayquaza is said to sleep in the sealed Sky
  Pillar, and only the guardians of Mt. Pyre can open it. Steven gives HM05
  Rock Climb instead of Dive (Mind Badge) and sends the player to the Gym,
  Lilycove City and Mt. Pyre. Team Magma does not attack the Space Center.
  New soil in the west grows three Chople Berry trees, planted from the start
  of a new game.
- **Mt. Pyre**: Team Aqua is not at the summit and no Orb is taken there. Once
  Wally is beaten in Lilycove City, the rival and Wally join the player at the
  summit and the old couple give the PILLAR KEY.
- **Pacifidlog Town**: a mad scientist on the north-west platform gives TM64
  Explosion.
- **Verdanturf Town**: has no Battle Tent.
- **Route 118**: Steven no longer appears.
- **Granite Cave**: no Hiker gives Flash on 1F, and Steven is no longer there.
- **Mauville City**: There is no Game Corner and no Coin Case; the gray house
  in the west of the city is the New Mauville entrance, and Route 110 has no
  entrance. Wally, his uncle and Scott no longer appear in the city. New soil
  in the west grows two Cheri Berry trees in the north and two Shuca Berry
  trees in the south, planted from the start of a new game.
- **Route 110**: the Trick Master's final reward is TM92 Trick Room (instead
  of a tent). The road south of Mauville City is closed for a bicycle race
  until Groudon awakens in the Magma Hideout; the guard, the cyclists and the
  barriers then disappear. Team Aqua no longer blocks the path to Slateport
  City. The rival's required battle is at the south end, by the way into
  Slateport City; afterwards the rival sends the player to meet Steven at the
  Museum.
- **Routes 132, 133 and 134**: the sea currents were removed, so the way
  between Slateport City and Pacifidlog Town can be surfed in both directions.
  A pod of Wailmer blocks Route 134 from Slateport City until the submarine
  leaves the Aqua Hideout.
- **Mirage Island**: always there, as its own map north of Route 130 with its
  own region map cell, instead of appearing on random days. The old man in
  Pacifidlog Town who watched for it is puzzled that it no longer fades.
- **Sky Pillar**: has its own region map cell, on an island north of Route 131,
  named only once the player has entered it. The door is sealed until the
  player uses the PILLAR KEY on it; Rayquaza does not wake up yet.
- **Slateport City**: has no Battle Tent; the Poké Mart stands in its place.
  There is no Team Aqua queue outside the Oceanic Museum or
  Team Aqua inside it. A player carrying the Devon parts pays no entrance fee:
  Captain Stern comes to the entrance, takes them without a battle and leaves,
  with no healing; from then on he is at the Harbor and trades the Scanner for a
  Deep Sea Tooth or Scale. After the Route 110 rival battle, Steven and the rival wait
  on the Museum 2F: Steven tells of Groudon and Kyogre and says that Kyogre
  must be woken to restore the balance, then both leave separately to look for
  clues. As the player walks out of the Museum, a late Team Aqua Grunt runs to
  the Harbor; Steven and the rival come back, the three follow him and see the
  submarine leave. Inside, Captain Stern says that Team Aqua took it to its
  hideout on Route 108; Steven asks the player to investigate while he looks
  for more about Kyogre, and the entrance of the Aqua Hideout is no longer
  blocked. Until the seventh Badge, Dock and people in the city, the Harbor and
  the Museum talk about the theft. Scott does not appear. The
  market decoration stall sells the evolution stones that have no unlimited
  source in Hoenn, so not the Sun and Moon Stones.
- **Route 108**: extended to the north; the entrance of the Aqua Hideout is
  here, on a rock island in the east reached by surfing, instead of in the
  Lilycove City cove. Until Matt is beaten in the Abandoned Ship, three Wailord
  attacked by the Frillish and Jellicent from the ship block the way between
  west and east and the hideout, so the ship is only reached from Dewford Town.
- **Abandoned Ship**: Team Aqua is searching it for the Blue Orb and has
  scared the Frillish and Jellicent out to sea. Five Grunts are optional;
  Matt is in the flooded cabin of B1F, reached without Dive. Once beaten
  (a loss can be retried), he escapes with the Blue Orb and all of Team Aqua
  leaves; only then do the visitors appear. Its trainers from base Emerald
  are gone, with their rematches and Match Call entries.
- **Aqua Hideout**: Shelly, not Matt, guards the submarine and wants revenge for
  the Deep Petalburg Woods. A while after the submarine leaves, Steven
  calls: it was reported on Route 134, and Wally waits
  by the Slateport City harbor to give the player HM08 Dive.
- **Route 105**: a permanent Dive spot leads to a seaweed cavern under the
  route, with the Helix Fossil. It no longer leads to the Marine Cave.
- **Route 108**: a long rift in the west of the route can be dived into; its
  seaweed holds Jellicent besides the underwater species, with a Water Stone
  at one end and a Star Piece at the other.
- **Route 130**: a Dive spot near the east end leads to the Seafloor Cavern,
  whose entrance under Route 128 is closed. The cavern is on Route 130 in the
  region map, and the storm also covers Routes 129 and 130 after Kyogre
  awakens.
  Some swimmers from Route 134 to Route 130 hint at the submarine passing east.
- **Route 128**: the large Dive area that led to the cavern is gone. Only its
  north end by Route 127, the small spot inside the sandbank ring and the area
  to the east can be dived into.
- **Seafloor Cavern**: there are three more Grunts than in base Emerald, and
  Matt, not Shelly, waits near the entrance of the last cavern. Archie is not
  fought: he awakens Kyogre with the Blue Orb and leaves with it under his
  control, and Maxie does not appear. The player comes out on the Route 130
  sandbank, where Steven tells the player, the rival and Wally that only
  Rayquaza can stop both, and asks them to come to his house in Mossdeep City.
- **Sootopolis City**: Groudon and Kyogre do not clash there after the Seafloor
  Cavern; the city stays as it was, without the storm.
- **After the Hall of Fame**: there is no abnormal weather, so the Marine
  and Terra Caves do not open; Kyogre and Groudon cannot be caught for now.
- **Route 109**: the Seashore House has no battles; its owner gives the six
  Soda Pops at the first visit and then sells them. Some of the beach's
  trainers no longer battle.
- **Lilycove City**: Department Store 3F's right counter is empty (X items);
  5F's poster and mat counters sell nothing (dolls and cushions kept); the
  Rooftop clear-out sale has sold out. The Museum 2F curator gives a Prism
  Scale. There are no Team Aqua Grunts in the city; the Wailmer still block
  the cove until Tate and Liza are beaten. With the Mind Badge and
  after the scene at Steven's house, the rival and Wally wait by the way to
  Route 121: Wally heals the party and battles (his fifth battle, required for
  the Mt. Pyre scene; it can be put off, and retried after a loss). The rival's
  battle by the Department Store is gone. Stairs replace the ledges in the
  east, so the way to the beach can be walked in both directions, and the
  house there now stands in the northern row. New soil there grows three
  Yache Berry trees, planted from the start of a new game.
- **Battle Frontier**: Scott gives a Pearl String (50 wins) and a Big Nugget
  (100 wins) instead of the shields.
