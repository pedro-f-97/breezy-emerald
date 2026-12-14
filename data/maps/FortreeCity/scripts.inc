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
	msgbox FortreeCity_Text_PokemonThatEvolveWhenTraded, MSGBOX_NPC
	end

FortreeCity_EventScript_CitySign::
	msgbox FortreeCity_Text_CitySign, MSGBOX_SIGN
	end

FortreeCity_EventScript_GymSign::
	msgbox FortreeCity_Text_GymSign, MSGBOX_SIGN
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

FortreeCity_Text_PokemonThatEvolveWhenTraded:
	.string "There are POKéMON that evolve when\n"
	.string "you trade them! That's what I heard.$"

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
