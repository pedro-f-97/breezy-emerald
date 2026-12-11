# Breezy Emerald — Moves Documentation

Records move changes: added/modified moves, availability (TM/Tutor locations), and relevant learnset changes. Only documents changes relative to base Emerald.

## TM and HM List (Generation IV numbering, extended to Generation IX)

**Status:** Implemented – Untested.

The TM list follows the official Generation IV numbering (TM01–TM92),
followed by TM93–TM300 with the moves added to TM lists in later
generations (see "TM93–TM300" below). TM01–TM50 are identical to Emerald
and keep their vanilla locations. TM51–TM300 were added (`FOREACH_TM` in
`include/constants/tms_hms.h`). New TMs use the default price (¥3000)
and are reusable (`I_REUSABLE_TMS`). TM51–TM92 have bag descriptions
written for this project (`src/data/items.h`), with every line at most
102 pixels wide in the normal font, as checked by `test/text.c` (TM54,
TM74, TM76, TM77, TM78 and TM92 were reworded to fit); TM93–TM300 show the
description of their move (see `gameplay.md`). Because there are now
more than 99 TMs, the TM/HM pocket shows TM numbers with three digits
(TM001–TM300); item names in messages keep the short form (e.g. "TM70"). Which Pokémon can learn each TM/HM is generated at
build time from official learnset data
(`tools/learnset_helpers/make_teachables.py`), so no learnset was edited
by hand.

### HM changes

| HM | Base Emerald | Breezy Emerald | Source | Badge for field use |
|---|---|---|---|---|
| HM05 | Flash (Granite Cave 1F Hiker) | Rock Climb | Scott, Dewford Town, after Brawly is defeated | Knuckle Badge (Dewford Gym) |

Flash is now TM70 and can be used in the field without any badge. Rock
Climb has almost no overworld use yet: the only climbable wall is a test
wall on Route 116 (see `world.md` and `gameplay.md`). The other HMs (HM01–HM04, HM06–HM08) are
unchanged.

### New TMs (TM51–TM92)

| TM | Move | Source |
|---|---|---|
| TM51 | Roost | None yet |
| TM52 | Focus Blast | None yet |
| TM53 | Energy Ball | None yet |
| TM54 | False Swipe | Rustboro City, Devon Corporation 3F — Mr. Stone, when he asks the player to deliver the letter to Steven (replaces the PokéNav) |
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
| TM66 | Payback | Rustboro City, Devon Corporation 3F — Mr. Stone, after the letter is delivered to Steven (replaces the Exp. Share) |
| TM67 | Recycle | None yet |
| TM68 | Giga Impact | None yet |
| TM69 | Rock Polish | None yet |
| TM70 | Flash | Granite Cave 1F — Hiker (replaces HM05 Flash) |
| TM71 | Stone Edge | None yet |
| TM72 | Avalanche | None yet |
| TM73 | Thunder Wave | None yet |
| TM74 | Gyro Ball | None yet |
| TM75 | Swords Dance | Rustboro City, north exit — Scott, after the player beats Spenser (Scott's Battle Palace challenge, after Norman's Gym) |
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

### TM93–TM300 (Generation V–IX TMs)

These TMs teach every move that appears in an official TM list from
Generation V to Generation IX (including the Sword/Shield TRs) and is
not already a TM or HM above. Moves are numbered by the generation in
which they first appear in such a list, then by their official number in
that list. Lists checked: Black/White, Black 2/White 2, X/Y,
Omega Ruby/Alpha Sapphire, Sun/Moon, Ultra Sun/Ultra Moon, Sword/Shield
(TMs, then TRs) and Scarlet/Violet with its DLC (source: PokeAPI machine
data). Black 2/White 2, Omega Ruby/Alpha Sapphire and Ultra Sun/Ultra
Moon add no move not already listed. Tera Blast (Scarlet/Violet) is
excluded because Terastallization is not part of Breezy Emerald.

| TM | Move | First TM list (generation) | Source |
|---|---|---|---|
| TM93 | Hone Claws | V (Black/White TM list) | None yet |
| TM94 | Psyshock | V (Black/White TM list) | None yet |
| TM95 | Venoshock | V (Black/White TM list) | None yet |
| TM96 | Telekinesis | V (Black/White TM list) | None yet |
| TM97 | Smack Down | V (Black/White TM list) | None yet |
| TM98 | Sludge Wave | V (Black/White TM list) | None yet |
| TM99 | Flame Charge | V (Black/White TM list) | None yet |
| TM100 | Low Sweep | V (Black/White TM list) | Rustboro City, south exit — Scott, after the player beats Tucker three times (Scott's Battle Dome challenge) |
| TM101 | Round | V (Black/White TM list) | None yet |
| TM102 | Echoed Voice | V (Black/White TM list) | Deep Petalburg Woods — Norman, at the end of the Deep Petalburg Woods event (once) |
| TM103 | Ally Switch | V (Black/White TM list) | None yet |
| TM104 | Scald | V (Black/White TM list) | None yet |
| TM105 | Sky Drop | V (Black/White TM list) | None yet |
| TM106 | Incinerate | V (Black/White TM list) | None yet |
| TM107 | Quash | V (Black/White TM list) | None yet |
| TM108 | Acrobatics | V (Black/White TM list) | None yet |
| TM109 | Retaliate | V (Black/White TM list) | None yet |
| TM110 | Volt Switch | V (Black/White TM list) | None yet |
| TM111 | Struggle Bug | V (Black/White TM list) | None yet |
| TM112 | Bulldoze | V (Black/White TM list) | None yet |
| TM113 | Frost Breath | V (Black/White TM list) | None yet |
| TM114 | Dragon Tail | V (Black/White TM list) | None yet |
| TM115 | Work Up | V (Black/White TM list) | None yet |
| TM116 | Wild Charge | V (Black/White TM list) | None yet |
| TM117 | Snarl | V (Black/White TM list) | None yet |
| TM118 | Infestation | VI (X/Y TM list) | None yet |
| TM119 | Nature Power | VI (X/Y TM list) | None yet |
| TM120 | Power-Up Punch | VI (X/Y TM list) | None yet |
| TM121 | Dazzling Gleam | VI (X/Y TM list) | None yet |
| TM122 | Confide | VI (X/Y TM list) | None yet |
| TM123 | Leech Life | VII (Sun/Moon TM list) | None yet |
| TM124 | Brutal Swing | VII (Sun/Moon TM list) | None yet |
| TM125 | Smart Strike | VII (Sun/Moon TM list) | None yet |
| TM126 | Aurora Veil | VII (Sun/Moon TM list) | None yet |
| TM127 | Mega Punch | VIII (Sword/Shield TM list) | None yet |
| TM128 | Mega Kick | VIII (Sword/Shield TM list) | None yet |
| TM129 | Pay Day | VIII (Sword/Shield TM list) | None yet |
| TM130 | Fire Punch | VIII (Sword/Shield TM list) | None yet |
| TM131 | Ice Punch | VIII (Sword/Shield TM list) | None yet |
| TM132 | Thunder Punch | VIII (Sword/Shield TM list) | None yet |
| TM133 | Pin Missile | VIII (Sword/Shield TM list) | None yet |
| TM134 | Magical Leaf | VIII (Sword/Shield TM list) | None yet |
| TM135 | Solar Blade | VIII (Sword/Shield TM list) | None yet |
| TM136 | Fire Spin | VIII (Sword/Shield TM list) | None yet |
| TM137 | Screech | VIII (Sword/Shield TM list) | None yet |
| TM138 | Self-Destruct | VIII (Sword/Shield TM list) | None yet |
| TM139 | Snore | VIII (Sword/Shield TM list) | None yet |
| TM140 | Scary Face | VIII (Sword/Shield TM list) | None yet |
| TM141 | Icy Wind | VIII (Sword/Shield TM list) | None yet |
| TM142 | Charm | VIII (Sword/Shield TM list) | None yet |
| TM143 | Whirlpool | VIII (Sword/Shield TM list) | None yet |
| TM144 | Beat Up | VIII (Sword/Shield TM list) | None yet |
| TM145 | Swift | VIII (Sword/Shield TM list) | None yet |
| TM146 | Helping Hand | VIII (Sword/Shield TM list) | None yet |
| TM147 | Revenge | VIII (Sword/Shield TM list) | None yet |
| TM148 | Imprison | VIII (Sword/Shield TM list) | None yet |
| TM149 | Weather Ball | VIII (Sword/Shield TM list) | None yet |
| TM150 | Fake Tears | VIII (Sword/Shield TM list) | None yet |
| TM151 | Sand Tomb | VIII (Sword/Shield TM list) | None yet |
| TM152 | Icicle Spear | VIII (Sword/Shield TM list) | None yet |
| TM153 | Bounce | VIII (Sword/Shield TM list) | None yet |
| TM154 | Mud Shot | VIII (Sword/Shield TM list) | None yet |
| TM155 | Rock Blast | VIII (Sword/Shield TM list) | None yet |
| TM156 | Assurance | VIII (Sword/Shield TM list) | None yet |
| TM157 | Power Swap | VIII (Sword/Shield TM list) | None yet |
| TM158 | Guard Swap | VIII (Sword/Shield TM list) | None yet |
| TM159 | Speed Swap | VIII (Sword/Shield TM list) | None yet |
| TM160 | Thunder Fang | VIII (Sword/Shield TM list) | None yet |
| TM161 | Ice Fang | VIII (Sword/Shield TM list) | None yet |
| TM162 | Fire Fang | VIII (Sword/Shield TM list) | None yet |
| TM163 | Psycho Cut | VIII (Sword/Shield TM list) | None yet |
| TM164 | Wonder Room | VIII (Sword/Shield TM list) | None yet |
| TM165 | Magic Room | VIII (Sword/Shield TM list) | None yet |
| TM166 | Cross Poison | VIII (Sword/Shield TM list) | None yet |
| TM167 | Hex | VIII (Sword/Shield TM list) | None yet |
| TM168 | Electroweb | VIII (Sword/Shield TM list) | None yet |
| TM169 | Razor Shell | VIII (Sword/Shield TM list) | None yet |
| TM170 | Tail Slap | VIII (Sword/Shield TM list) | None yet |
| TM171 | Phantom Force | VIII (Sword/Shield TM list) | None yet |
| TM172 | Draining Kiss | VIII (Sword/Shield TM list) | None yet |
| TM173 | Grassy Terrain | VIII (Sword/Shield TM list) | None yet |
| TM174 | Misty Terrain | VIII (Sword/Shield TM list) | None yet |
| TM175 | Electric Terrain | VIII (Sword/Shield TM list) | None yet |
| TM176 | Psychic Terrain | VIII (Sword/Shield TM list) | None yet |
| TM177 | Mystical Fire | VIII (Sword/Shield TM list) | None yet |
| TM178 | Eerie Impulse | VIII (Sword/Shield TM list) | None yet |
| TM179 | Air Slash | VIII (Sword/Shield TM list) | None yet |
| TM180 | Stomping Tantrum | VIII (Sword/Shield TM list) | None yet |
| TM181 | Breaking Swipe | VIII (Sword/Shield TM list) | None yet |
| TM182 | Body Slam | VIII (Sword/Shield TR list) | None yet |
| TM183 | Hydro Pump | VIII (Sword/Shield TR list) | None yet |
| TM184 | Low Kick | VIII (Sword/Shield TR list) | None yet |
| TM185 | Agility | VIII (Sword/Shield TR list) | None yet |
| TM186 | Focus Energy | VIII (Sword/Shield TR list) | None yet |
| TM187 | Metronome | VIII (Sword/Shield TR list) | None yet |
| TM188 | Amnesia | VIII (Sword/Shield TR list) | None yet |
| TM189 | Tri Attack | VIII (Sword/Shield TR list) | None yet |
| TM190 | Reversal | VIII (Sword/Shield TR list) | None yet |
| TM191 | Spikes | VIII (Sword/Shield TR list) | None yet |
| TM192 | Outrage | VIII (Sword/Shield TR list) | None yet |
| TM193 | Megahorn | VIII (Sword/Shield TR list) | None yet |
| TM194 | Baton Pass | VIII (Sword/Shield TR list) | None yet |
| TM195 | Encore | VIII (Sword/Shield TR list) | None yet |
| TM196 | Crunch | VIII (Sword/Shield TR list) | None yet |
| TM197 | Future Sight | VIII (Sword/Shield TR list) | None yet |
| TM198 | Uproar | VIII (Sword/Shield TR list) | None yet |
| TM199 | Heat Wave | VIII (Sword/Shield TR list) | None yet |
| TM200 | Trick | VIII (Sword/Shield TR list) | None yet |
| TM201 | Superpower | VIII (Sword/Shield TR list) | None yet |
| TM202 | Blaze Kick | VIII (Sword/Shield TR list) | None yet |
| TM203 | Hyper Voice | VIII (Sword/Shield TR list) | None yet |
| TM204 | Cosmic Power | VIII (Sword/Shield TR list) | None yet |
| TM205 | Muddy Water | VIII (Sword/Shield TR list) | None yet |
| TM206 | Iron Defense | VIII (Sword/Shield TR list) | None yet |
| TM207 | Leaf Blade | VIII (Sword/Shield TR list) | None yet |
| TM208 | Dragon Dance | VIII (Sword/Shield TR list) | None yet |
| TM209 | Close Combat | VIII (Sword/Shield TR list) | None yet |
| TM210 | Toxic Spikes | VIII (Sword/Shield TR list) | None yet |
| TM211 | Flare Blitz | VIII (Sword/Shield TR list) | None yet |
| TM212 | Aura Sphere | VIII (Sword/Shield TR list) | None yet |
| TM213 | Seed Bomb | VIII (Sword/Shield TR list) | None yet |
| TM214 | Bug Buzz | VIII (Sword/Shield TR list) | None yet |
| TM215 | Power Gem | VIII (Sword/Shield TR list) | None yet |
| TM216 | Brave Bird | VIII (Sword/Shield TR list) | None yet |
| TM217 | Earth Power | VIII (Sword/Shield TR list) | None yet |
| TM218 | Nasty Plot | VIII (Sword/Shield TR list) | None yet |
| TM219 | Zen Headbutt | VIII (Sword/Shield TR list) | None yet |
| TM220 | Leaf Storm | VIII (Sword/Shield TR list) | None yet |
| TM221 | Power Whip | VIII (Sword/Shield TR list) | None yet |
| TM222 | Gunk Shot | VIII (Sword/Shield TR list) | None yet |
| TM223 | Iron Head | VIII (Sword/Shield TR list) | None yet |
| TM224 | Heavy Slam | VIII (Sword/Shield TR list) | None yet |
| TM225 | Electro Ball | VIII (Sword/Shield TR list) | None yet |
| TM226 | Foul Play | VIII (Sword/Shield TR list) | None yet |
| TM227 | Stored Power | VIII (Sword/Shield TR list) | None yet |
| TM228 | Drill Run | VIII (Sword/Shield TR list) | None yet |
| TM229 | Heat Crash | VIII (Sword/Shield TR list) | None yet |
| TM230 | Hurricane | VIII (Sword/Shield TR list) | None yet |
| TM231 | Play Rough | VIII (Sword/Shield TR list) | None yet |
| TM232 | Venom Drench | VIII (Sword/Shield TR list) | None yet |
| TM233 | Darkest Lariat | VIII (Sword/Shield TR list) | None yet |
| TM234 | High Horsepower | VIII (Sword/Shield TR list) | None yet |
| TM235 | Throat Chop | VIII (Sword/Shield TR list) | None yet |
| TM236 | Pollen Puff | VIII (Sword/Shield TR list) | None yet |
| TM237 | Psychic Fangs | VIII (Sword/Shield TR list) | None yet |
| TM238 | Liquidation | VIII (Sword/Shield TR list) | None yet |
| TM239 | Body Press | VIII (Sword/Shield TR list) | None yet |
| TM240 | Take Down | IX (Scarlet/Violet TM list) | None yet |
| TM241 | Mud-Slap | IX (Scarlet/Violet TM list) | None yet |
| TM242 | Acid Spray | IX (Scarlet/Violet TM list) | None yet |
| TM243 | Psybeam | IX (Scarlet/Violet TM list) | None yet |
| TM244 | Confuse Ray | IX (Scarlet/Violet TM list) | None yet |
| TM245 | Disarming Voice | IX (Scarlet/Violet TM list) | None yet |
| TM246 | Trailblaze | IX (Scarlet/Violet TM list) | None yet |
| TM247 | Pounce | IX (Scarlet/Violet TM list) | None yet |
| TM248 | Chilling Water | IX (Scarlet/Violet TM list) | None yet |
| TM249 | Poison Tail | IX (Scarlet/Violet TM list) | None yet |
| TM250 | Metal Claw | IX (Scarlet/Violet TM list) | None yet |
| TM251 | Air Cutter | IX (Scarlet/Violet TM list) | None yet |
| TM252 | Night Shade | IX (Scarlet/Violet TM list) | None yet |
| TM253 | Snowscape | IX (Scarlet/Violet TM list) | None yet |
| TM254 | Tailwind | IX (Scarlet/Violet TM list) | None yet |
| TM255 | Ice Spinner | IX (Scarlet/Violet TM list) | None yet |
| TM256 | Fire Pledge | IX (Scarlet/Violet TM list) | None yet |
| TM257 | Water Pledge | IX (Scarlet/Violet TM list) | None yet |
| TM258 | Grass Pledge | IX (Scarlet/Violet TM list) | None yet |
| TM259 | Blast Burn | IX (Scarlet/Violet TM list) | None yet |
| TM260 | Hydro Cannon | IX (Scarlet/Violet TM list) | None yet |
| TM261 | Frenzy Plant | IX (Scarlet/Violet TM list) | None yet |
| TM262 | Draco Meteor | IX (Scarlet/Violet TM list) | None yet |
| TM263 | Steel Beam | IX (Scarlet/Violet TM list) | None yet |
| TM264 | Charge | IX (Scarlet/Violet TM list) | None yet |
| TM265 | Haze | IX (Scarlet/Violet TM list) | None yet |
| TM266 | Spite | IX (Scarlet/Violet TM list) | None yet |
| TM267 | Gravity | IX (Scarlet/Violet TM list) | None yet |
| TM268 | Knock Off | IX (Scarlet/Violet TM list) | None yet |
| TM269 | Bug Bite | IX (Scarlet/Violet TM list) | None yet |
| TM270 | Super Fang | IX (Scarlet/Violet TM list) | None yet |
| TM271 | Vacuum Wave | IX (Scarlet/Violet TM list) | None yet |
| TM272 | Lunge | IX (Scarlet/Violet TM list) | None yet |
| TM273 | Grassy Glide | IX (Scarlet/Violet TM list) | None yet |
| TM274 | Burning Jealousy | IX (Scarlet/Violet TM list) | None yet |
| TM275 | Flip Turn | IX (Scarlet/Violet TM list) | None yet |
| TM276 | Dual Wingbeat | IX (Scarlet/Violet TM list) | None yet |
| TM277 | Poltergeist | IX (Scarlet/Violet TM list) | None yet |
| TM278 | Lash Out | IX (Scarlet/Violet TM list) | None yet |
| TM279 | Scale Shot | IX (Scarlet/Violet TM list) | None yet |
| TM280 | Misty Explosion | IX (Scarlet/Violet TM list) | None yet |
| TM281 | Pain Split | IX (Scarlet/Violet TM list) | None yet |
| TM282 | Double-Edge | IX (Scarlet/Violet TM list) | None yet |
| TM283 | Endeavor | IX (Scarlet/Violet TM list) | None yet |
| TM284 | Petal Blizzard | IX (Scarlet/Violet TM list) | None yet |
| TM285 | Temper Flare | IX (Scarlet/Violet TM list) | None yet |
| TM286 | Supercell Slam | IX (Scarlet/Violet TM list) | None yet |
| TM287 | Triple Axel | IX (Scarlet/Violet TM list) | None yet |
| TM288 | Coaching | IX (Scarlet/Violet TM list) | None yet |
| TM289 | Scorching Sands | IX (Scarlet/Violet TM list) | None yet |
| TM290 | Feather Dance | IX (Scarlet/Violet TM list) | None yet |
| TM291 | Expanding Force | IX (Scarlet/Violet TM list) | None yet |
| TM292 | Skitter Smack | IX (Scarlet/Violet TM list) | None yet |
| TM293 | Meteor Beam | IX (Scarlet/Violet TM list) | None yet |
| TM294 | Metal Sound | IX (Scarlet/Violet TM list) | None yet |
| TM295 | Curse | IX (Scarlet/Violet TM list) | None yet |
| TM296 | Hard Press | IX (Scarlet/Violet TM list) | None yet |
| TM297 | Dragon Cheer | IX (Scarlet/Violet TM list) | None yet |
| TM298 | Alluring Voice | IX (Scarlet/Violet TM list) | None yet |
| TM299 | Psychic Noise | IX (Scarlet/Violet TM list) | None yet |
| TM300 | Upper Hand | IX (Scarlet/Violet TM list) | None yet |

Some of these moves are also taught by a Move Tutor: Metronome (TM187,
Fallarbor Town Poké Mart) and Double-Edge (TM282, Sootopolis City
Pokémon Center) in the overworld; Mega Punch (TM127), Mega Kick (TM128),
Fire Punch (TM130), Ice Punch (TM131), Thunder Punch (TM132), Snore
(TM139), Icy Wind (TM141), Swift (TM145), Body Slam (TM182) and Mud-Slap
(TM241) at the Battle Frontier (Lounge 7). The tutors are unchanged.

Some new TMs teach moves that a Move Tutor also teaches: Explosion
(TM64, Pacifidlog Town), Sleep Talk (TM82, Fortree City), Swagger (TM87,
Slateport City) and Substitute (TM90, Lilycove City). The tutors are
unchanged.
