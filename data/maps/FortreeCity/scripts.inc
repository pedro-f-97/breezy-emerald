FortreeCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FortreeCity_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, FortreeCity_OnResume
	.byte 0

FortreeCity_OnTransition:
	setflag FLAG_VISITED_FORTREE_CITY
	end

FortreeCity_OnResume:
	setstepcallback STEP_CB_FORTREE_BRIDGE
	end

FortreeCity_EventScript_Man::
	msgbox FortreeCity_Text_SawGiganticPokemonInSky, MSGBOX_NPC
	end

FortreeCity_EventScript_Woman::
	lock
	faceplayer
	goto_if_set FLAG_KECLEON_FLED_FORTREE, FortreeCity_EventScript_WomanGymAccessible
	msgbox FortreeCity_Text_SomethingBlockingGym, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_WomanGymAccessible::
	msgbox FortreeCity_Text_ThisTimeIllBeatWinona, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_Girl::
	msgbox FortreeCity_Text_TreesGrowByDrinkingRainwater, MSGBOX_NPC
	end

FortreeCity_EventScript_OldMan::
	msgbox FortreeCity_Text_EveryoneHealthyAndLively, MSGBOX_NPC
	end

FortreeCity_EventScript_Boy::
	msgbox FortreeCity_Text_BugPokemonComeThroughWindow, MSGBOX_NPC
	end

FortreeCity_EventScript_GameboyKid::
	msgbox FortreeCity_Text_PokemonEvolveWithoutTrading, MSGBOX_NPC
	end

FortreeCity_EventScript_CitySign::
	msgbox FortreeCity_Text_CitySign, MSGBOX_SIGN
	end

FortreeCity_EventScript_GymSign::
	msgbox FortreeCity_Text_GymSign, MSGBOX_SIGN
	end

@ Breezy Emerald: trades an Audino for a Kecleon, next to the invisible one
FortreeCity_EventScript_KecleonSeeker::
	lock
	faceplayer
	goto_if_set FLAG_FORTREE_AUDINO_TRADE_COMPLETED, FortreeCity_EventScript_KecleonSeekerTradeCompleted
	ingame_trade INGAME_TRADE_AUDINO, FortreeCity_Text_SeekerWantsKecleon, FortreeCity_EventScript_KecleonSeekerDeclineTrade, FortreeCity_EventScript_KecleonSeekerNotRequestedMon, FortreeCity_Text_SeekerKecleonIsReal
	setflag FLAG_FORTREE_AUDINO_TRADE_COMPLETED
	release
	end

FortreeCity_EventScript_KecleonSeekerDeclineTrade::
	msgbox FortreeCity_Text_SeekerDeclined, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_KecleonSeekerNotRequestedMon::
	msgbox FortreeCity_Text_SeekerNotKecleon, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_KecleonSeekerTradeCompleted::
	msgbox FortreeCity_Text_SeekerLostKecleon, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_Kecleon::
	lock
	faceplayer
	checkitem ITEM_DEVON_SCOPE
	goto_if_eq VAR_RESULT, TRUE, FortreeCity_EventScript_AskUseDevonScope
	msgbox FortreeCity_Text_SomethingUnseeable, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_AskUseDevonScope::
	msgbox FortreeCity_Text_UnseeableUseDevonScope, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FortreeCity_EventScript_UseDevonScope
	release
	end

FortreeCity_EventScript_UseDevonScope::
	msgbox FortreeCity_Text_UsedDevonScopePokemonFled, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Movement_KecleonAppears
	waitmovement 0
	waitse
	playmoncry SPECIES_KECLEON, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	applymovement VAR_LAST_TALKED, FortreeCity_Movement_KecleonFlee
	waitmovement 0
	removeobject VAR_LAST_TALKED
	setflag FLAG_KECLEON_FLED_FORTREE
	release
	end

FortreeCity_Movement_KecleonFlee:
	walk_right
	step_end

FortreeCity_Text_SawGiganticPokemonInSky:
	.string "No one believes me, but I saw this\n"
	.string "gigantic POKéMON in the sky.\p"
	.string "It seemed to squirm as it flew toward\n"
	.string "ROUTE 131.\p"
	.string "By the way… Sniff…\n"
	.string "Um… You, uh…smell singed.\p"
	.string "Were you at a volcano or something?$"

FortreeCity_Text_SomethingBlockingGym:
	.string "I want to go to the POKéMON GYM,\n"
	.string "but something's blocking the way.\p"
	.string "After all the bother I went through\n"
	.string "training on ROUTE 120…$"

FortreeCity_Text_ThisTimeIllBeatWinona:
	.string "I've got my pride-and-joy POKéMON\n"
	.string "with me. This time, I'll beat WINONA.$"

FortreeCity_Text_TreesGrowByDrinkingRainwater:
	.string "The ground absorbs rainwater, and\n"
	.string "trees grow by drinking that water…\p"
	.string "Our FORTREE CITY exists because\n"
	.string "there's both water and soil.$"

FortreeCity_Text_EveryoneHealthyAndLively:
	.string "The CITY consists of homes built on\n"
	.string "trees.\p"
	.string "Perhaps because of that lifestyle,\n"
	.string "everyone is healthy and lively.\p"
	.string "Why, even myself--I feel as if I've\n"
	.string "grown thirty years younger.$"

FortreeCity_Text_BugPokemonComeThroughWindow:
	.string "Living on top of trees is okay.\p"
	.string "But sometimes BUG POKéMON come in\n"
	.string "through windows.\l"
	.string "It can be really startling.$"

FortreeCity_Text_PokemonEvolveWithoutTrading:
	.string "Everyone says you have to trade some\n"
	.string "POKéMON to make them evolve.\p"
	.string "That's not true!\p"
	.string "Some just need more training, and some\n"
	.string "just need the right item!$"

FortreeCity_Text_SomethingUnseeable:
	.string "Something unseeable is in the way.$"

FortreeCity_Text_UnseeableUseDevonScope:
	.string "Something unseeable is in the way.\p"
	.string "Want to use the DEVON SCOPE?$"

FortreeCity_Text_UsedDevonScopePokemonFled:
	.string "{PLAYER} used the DEVON SCOPE.\p"
	.string "An invisible POKéMON became completely\n"
	.string "visible!\p"
	.string "The startled POKéMON fled!$"

FortreeCity_Text_CitySign:
	.string "FORTREE CITY\n"
	.string "“The treetop city that frolics with\l"
	.string "nature.”$"

FortreeCity_Text_GymSign:
	.string "FORTREE CITY POKéMON GYM\n"
	.string "LEADER: WINONA\p"
	.string "“The bird user taking flight into\n"
	.string "the world.”$"


@ Breezy Emerald: Steven gives the Devon Scope at the west entrance (no longer on Route 120)
FortreeCity_EventScript_StevenTriggerRow7::
	setvar VAR_0x8008, 7
	goto FortreeCity_EventScript_StevenScene
	end

FortreeCity_EventScript_StevenTriggerRow8::
	setvar VAR_0x8008, 8
	goto FortreeCity_EventScript_StevenScene
	end

FortreeCity_EventScript_StevenTriggerRow9::
	setvar VAR_0x8008, 9
	goto FortreeCity_EventScript_StevenScene
	end

FortreeCity_EventScript_StevenTriggerRow10::
	setvar VAR_0x8008, 10
	goto FortreeCity_EventScript_StevenScene
	end

FortreeCity_EventScript_StevenScene::
	lockall
	goto_if_set FLAG_RECEIVED_DEVON_SCOPE, FortreeCity_EventScript_StevenAlreadyDone
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_FORTREE_STEVEN, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_FORTREE_STEVEN, Common_Movement_Delay48
	waitmovement 0
	call_if_eq VAR_0x8008, 7, FortreeCity_EventScript_StevenApproachRow7
	call_if_eq VAR_0x8008, 8, FortreeCity_EventScript_StevenApproachRow8
	call_if_eq VAR_0x8008, 9, FortreeCity_EventScript_StevenApproachRow9
	call_if_eq VAR_0x8008, 10, FortreeCity_EventScript_StevenApproachRow10
	goto FortreeCity_EventScript_StevenGiveDevonScope
	end

FortreeCity_EventScript_StevenAlreadyDone::
	setvar VAR_FORTREE_STEVEN_STATE, 1
	releaseall
	end

FortreeCity_EventScript_Steven::
	lockall
	faceplayer
	goto FortreeCity_EventScript_StevenGiveDevonScope
	end

FortreeCity_EventScript_StevenGiveDevonScope::
	msgbox FortreeCity_Text_StevenGiveDevonScope, MSGBOX_DEFAULT
	giveitem ITEM_DEVON_SCOPE
	setflag FLAG_RECEIVED_DEVON_SCOPE
	setflag FLAG_HIDE_ROUTE_120_STEVEN
	msgbox FortreeCity_Text_StevenGoodbye, MSGBOX_DEFAULT
	closemessage
	delay 30
	setfieldeffectargument 0, 1
	dofieldeffect FLDEFF_NPCFLY_OUT
	delay 15
	removeobject LOCALID_FORTREE_STEVEN
	waitfieldeffect FLDEFF_NPCFLY_OUT
	setvar VAR_FORTREE_STEVEN_STATE, 1
	releaseall
	end

FortreeCity_EventScript_StevenApproachRow7::
	applymovement LOCALID_FORTREE_STEVEN, FortreeCity_Movement_StevenApproachRow7
	waitmovement 0
	return

FortreeCity_EventScript_StevenApproachRow8::
	applymovement LOCALID_FORTREE_STEVEN, FortreeCity_Movement_StevenApproachRow8
	waitmovement 0
	return

FortreeCity_EventScript_StevenApproachRow9::
	applymovement LOCALID_FORTREE_STEVEN, FortreeCity_Movement_StevenApproachRow9
	waitmovement 0
	return

FortreeCity_EventScript_StevenApproachRow10::
	applymovement LOCALID_FORTREE_STEVEN, FortreeCity_Movement_StevenApproachRow10
	waitmovement 0
	return

FortreeCity_Movement_StevenApproachRow7:
	walk_left
	walk_left
	walk_up
	face_left
	step_end

FortreeCity_Movement_StevenApproachRow8:
	walk_left
	walk_left
	step_end

FortreeCity_Movement_StevenApproachRow9:
	walk_left
	walk_left
	walk_down
	face_left
	step_end

FortreeCity_Movement_StevenApproachRow10:
	walk_left
	walk_left
	walk_down
	walk_down
	face_left
	step_end

FortreeCity_Text_StevenGiveDevonScope:
	.string "STEVEN: {PLAYER}{KUN}!\n"
	.string "What a pleasant surprise!\p"
	.string "I'm glad to see you made it\n"
	.string "all the way to FORTREE.\p"
	.string "You're here to challenge the GYM,\n"
	.string "aren't you?\p"
	.string "But something unseeable is\n"
	.string "blocking the way to it.\p"
	.string "Take this DEVON SCOPE.\n"
	.string "It reveals hidden POKéMON.$"

FortreeCity_Text_StevenGoodbye:
	.string "STEVEN: Good luck against WINONA.\p"
	.string "I'm sure we'll meet again\n"
	.string "somewhere.$"

@ Breezy Emerald: Scott's Battle Arena challenge. After Winona's Gym, Scott
@ and Greta wait at the west exit (VAR_FORTREE_STEVEN_STATE 2, or 3 once the
@ rules have been explained) and the column 3 triggers keep the player from
@ going west to Route 119 until Greta has been beaten once. The player chooses
@ three Pokémon; they fight one-on-one in the chosen order, without switching,
@ and a match still going after three turns is judged (FLAG_ARENA_STYLE_BATTLE).
@ A loss, or a draw, does not white out: the party is healed and the battle can
@ be retried. VAR_FORTREE_STEVEN_STATE becomes 4 when Greta is beaten.
FortreeCity_EventScript_ScottArenaTriggerRow7::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	goto FortreeCity_EventScript_ScottArenaApproach
	end

FortreeCity_EventScript_ScottArenaTriggerRow8::
FortreeCity_EventScript_ScottArenaTriggerRow9::
	lockall
	goto FortreeCity_EventScript_ScottArenaApproach
	end

FortreeCity_EventScript_ScottArenaTriggerRow10::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp
	waitmovement 0
	goto FortreeCity_EventScript_ScottArenaApproach
	end

FortreeCity_EventScript_ScottArenaTriggerRow11::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp
	waitmovement 0
	goto FortreeCity_EventScript_ScottArenaApproach
	end

@ The player stands at (2, 8) or (2, 9), facing Scott or Greta
FortreeCity_EventScript_ScottArenaApproach::
	applymovement LOCALID_PLAYER, Common_Movement_WalkLeft
	waitmovement 0
	setvar VAR_TEMP_2, TRUE
	goto FortreeCity_EventScript_ScottArena
	end

FortreeCity_EventScript_Scott::
FortreeCity_EventScript_Greta::
	lockall
	setvar VAR_TEMP_2, FALSE
	goto FortreeCity_EventScript_ScottArena
	end

FortreeCity_EventScript_ScottArena::
	goto_if_eq VAR_FORTREE_STEVEN_STATE, 3, FortreeCity_EventScript_ScottArenaAskReady
	playse SE_PIN
	applymovement LOCALID_FORTREE_SCOTT, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_FORTREE_SCOTT, Common_Movement_Delay48
	waitmovement 0
	msgbox FortreeCity_Text_ScottArenaIntro, MSGBOX_DEFAULT
	msgbox FortreeCity_Text_GretaIntro, MSGBOX_DEFAULT
	msgbox FortreeCity_Text_GretaExplainArena, MSGBOX_DEFAULT
	msgbox FortreeCity_Text_ScottExplainArena, MSGBOX_DEFAULT
	setvar VAR_FORTREE_STEVEN_STATE, 3
FortreeCity_EventScript_ScottArenaAskReady::
	msgbox FortreeCity_Text_ScottReadyForGreta, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FortreeCity_EventScript_ScottArenaNotReady
	goto FortreeCity_EventScript_ScottArenaBattle
	end

@ After a trigger, the player steps back into the city, off the trigger column
FortreeCity_EventScript_ScottArenaNotReady::
	msgbox FortreeCity_Text_ScottTakeYourTime, MSGBOX_DEFAULT
	closemessage
	goto_if_eq VAR_TEMP_2, FALSE, FortreeCity_EventScript_ScottArenaRelease
	applymovement LOCALID_PLAYER, FortreeCity_Movement_PlayerStepBack
	waitmovement 0
FortreeCity_EventScript_ScottArenaRelease::
	releaseall
	end

FortreeCity_EventScript_ScottArenaBattle::
	msgbox FortreeCity_Text_ScottLetMeHeal, MSGBOX_DEFAULT
	call Common_EventScript_OutOfCenterPartyHeal
	closemessage
	fadescreen FADE_TO_BLACK
	choosepartyforbattle 3
	goto_if_eq VAR_RESULT, 0, FortreeCity_EventScript_ScottArenaCancelled
	call RustboroCity_EventScript_ScottChallengeReduceParty
	setflag FLAG_ARENA_STYLE_BATTLE
	cleartrainerflag TRAINER_GRETA_FORTREE
	trainerbattle_earlyrival TRAINER_GRETA_FORTREE, RIVAL_BATTLE_HEAL_AFTER, FortreeCity_Text_GretaDefeat, FortreeCity_Text_GretaVictory
	clearflag FLAG_ARENA_STYLE_BATTLE
	copyvar VAR_TEMP_1, VAR_RESULT
	setvar VAR_0x8004, FRONTIER_UTIL_FUNC_SAVE_PARTY
	special CallFrontierUtilFunc
	special LoadPlayerParty
	callnative ClearSelectedPartyOrder
	goto_if_eq VAR_TEMP_1, TRUE, FortreeCity_EventScript_ScottArenaLost
	goto FortreeCity_EventScript_ScottArenaReward
	end

FortreeCity_EventScript_ScottArenaCancelled::
	msgbox FortreeCity_Text_ScottChangedYourMind, MSGBOX_DEFAULT
	goto FortreeCity_EventScript_ScottArenaAskReady
	end

FortreeCity_EventScript_ScottArenaLost::
	msgbox FortreeCity_Text_ScottArenaEncouragement, MSGBOX_DEFAULT
	msgbox FortreeCity_Text_ScottTryAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FortreeCity_EventScript_ScottArenaNotReady
	goto FortreeCity_EventScript_ScottArenaBattle
	end

@ A full bag after the first item takes it back, so the player can return
@ and get both.
FortreeCity_Arena_EventScript_BagFullTakeBack::
	removeitem ITEM_CALCIUM, 1
	goto Common_EventScript_ShowBagIsFull
	end

FortreeCity_EventScript_ScottArenaReward::
	msgbox FortreeCity_Text_GretaWon, MSGBOX_DEFAULT
	msgbox FortreeCity_Text_ScottArenaWon, MSGBOX_DEFAULT
	giveitem ITEM_CALCIUM
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	giveitem ITEM_ZINC
	goto_if_eq VAR_RESULT, FALSE, FortreeCity_Arena_EventScript_BagFullTakeBack
	msgbox FortreeCity_Text_ScottArenaFarewell, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_FORTREE_SCOTT
	removeobject LOCALID_FORTREE_GRETA
	setflag FLAG_HIDE_FORTREE_CITY_SCOTT_ARENA
	setvar VAR_FORTREE_STEVEN_STATE, 4
	addvar VAR_SCOTT_STATE, 1
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

FortreeCity_Movement_PlayerStepBack:
	walk_right
	walk_right
	step_end

FortreeCity_Text_ScottArenaIntro:
	.string "SCOTT: Hey, {PLAYER}{KUN}! I heard you\n"
	.string "beat WINONA. Way to go!\p"
	.string "I brought another friend from the\n"
	.string "BATTLE FRONTIER to meet you.\p"
	.string "This is GRETA, the ARENA TYCOON!$"

FortreeCity_Text_GretaIntro:
	.string "GRETA: Heheh! So you're the TRAINER\n"
	.string "SCOTT won't stop talking about!\p"
	.string "Let's see if you've got real guts!$"

FortreeCity_Text_GretaExplainArena:
	.string "GRETA: In the BATTLE ARENA, your\n"
	.string "POKéMON fight one-on-one, in the\l"
	.string "order you pick. No switching!\p"
	.string "If neither POKéMON faints within\n"
	.string "three turns, I judge the match.\p"
	.string "MIND for attacking, SKILL for landing\n"
	.string "hits, BODY for HP left.\p"
	.string "The loser of the judgment faints!$"

FortreeCity_Text_ScottExplainArena:
	.string "SCOTT: Choose three of your POKéMON\n"
	.string "and the order they go out in.\p"
	.string "Win, and there's a prize for you.\p"
	.string "Sorry, but the road west stays\n"
	.string "closed until then!$"

FortreeCity_Text_ScottReadyForGreta:
	.string "SCOTT: So, are you ready to take on\n"
	.string "GRETA?$"

FortreeCity_Text_ScottTakeYourTime:
	.string "SCOTT: Sure, take your time!\p"
	.string "Get your POKéMON ready and come back\n"
	.string "when you're set.$"

FortreeCity_Text_ScottLetMeHeal:
	.string "SCOTT: First, let me restore your\n"
	.string "POKéMON.$"

FortreeCity_Text_ScottChangedYourMind:
	.string "SCOTT: Changed your mind?\n"
	.string "No problem.$"

FortreeCity_Text_GretaDefeat:
	.string "Whoa! You've got guts AND brains!$"

FortreeCity_Text_GretaVictory:
	.string "Heheh! Not enough guts this time!$"

FortreeCity_Text_ScottArenaEncouragement:
	.string "SCOTT: Don't let it get you down!\n"
	.string "Every turn counts in the ARENA.\p"
	.string "Keep attacking, land your hits and\n"
	.string "watch your HP.\p"
	.string "Choose your three, and their order,\n"
	.string "carefully. You can do this!$"

FortreeCity_Text_ScottTryAgain:
	.string "SCOTT: Want to try that battle\n"
	.string "again right now?$"

FortreeCity_Text_GretaWon:
	.string "GRETA: Heheh! That was a hot battle!\p"
	.string "Come to my BATTLE ARENA one day.\n"
	.string "I'll be waiting!$"

FortreeCity_Text_ScottArenaWon:
	.string "SCOTT: That was great! Here's your\n"
	.string "prize, as promised!$"

FortreeCity_Text_ScottArenaFarewell:
	.string "SCOTT: Well, the road west is\n"
	.string "all yours.\p"
	.string "See you around, {PLAYER}{KUN}!$"

FortreeCity_Text_SeekerWantsKecleon:
	.string "I've been looking for a KECLEON for\n"
	.string "three years. Three years!\p"
	.string "I've searched every tree, every bush…\n"
	.string "Not a single one!\p"
	.string "Everyone tells me they're all over the\n"
	.string "place.\p"
	.string "I'm starting to think KECLEON is\n"
	.string "a prank.\p"
	.string "If you ever find one, would you trade\n"
	.string "it for my AUDINO?$"

FortreeCity_Text_SeekerDeclined:
	.string "It's fine. I'll just stand here and\n"
	.string "keep looking.\p"
	.string "My eyes are very sharp, you know.$"

FortreeCity_Text_SeekerNotKecleon:
	.string "That's not a KECLEON.\n"
	.string "I can see that one just fine!$"

FortreeCity_Text_SeekerKecleonIsReal:
	.string "A real KECLEON!\n"
	.string "So they do exist!\p"
	.string "Take good care of my AUDINO!$"

FortreeCity_Text_SeekerLostKecleon:
	.string "I looked away for one second, and now\n"
	.string "I can't find my KECLEON…$"
