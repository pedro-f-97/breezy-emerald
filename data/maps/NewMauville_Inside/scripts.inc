NewMauville_Inside_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, NewMauville_Inside_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, NewMauville_Inside_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, NewMauville_Inside_OnLoad
	.byte 0

NewMauville_Inside_OnResume:
	call_if_eq VAR_TEMP_1, 1, NewMauville_Inside_EventScript_SetBarrierStateBlueButton
	call_if_eq VAR_TEMP_2, 1, NewMauville_Inside_EventScript_SetBarrierStateGreenButton
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, NewMauville_Inside_EventScript_TryRemoveVoltorb
	end

NewMauville_Inside_EventScript_TryRemoveVoltorb::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject VAR_LAST_TALKED
	return

NewMauville_Inside_OnTransition:
	setvar VAR_TEMP_1, 0
	setvar VAR_TEMP_2, 0
	call_if_unset FLAG_DEFEATED_VOLTORB_1_NEW_MAUVILLE, NewMauville_Inside_EventScript_ShowVoltorb1
	call_if_unset FLAG_DEFEATED_VOLTORB_2_NEW_MAUVILLE, NewMauville_Inside_EventScript_ShowVoltorb2
	call_if_unset FLAG_DEFEATED_VOLTORB_3_NEW_MAUVILLE, NewMauville_Inside_EventScript_ShowVoltorb3
	end

NewMauville_Inside_EventScript_ShowVoltorb1::
	clearflag FLAG_HIDE_NEW_MAUVILLE_VOLTORB_1
	return

NewMauville_Inside_EventScript_ShowVoltorb2::
	clearflag FLAG_HIDE_NEW_MAUVILLE_VOLTORB_2
	return

NewMauville_Inside_EventScript_ShowVoltorb3::
	clearflag FLAG_HIDE_NEW_MAUVILLE_VOLTORB_3
	return

NewMauville_Inside_OnLoad:
	call_if_eq VAR_NEW_MAUVILLE_STATE, 2, NewMauville_Inside_EventScript_SetGeneratorOffMetatiles
	end

NewMauville_Inside_EventScript_BlueButton::
	lockall
	setvar VAR_TEMP_1, 1
	setvar VAR_TEMP_2, 0
	playse SE_PIN
	call NewMauville_Inside_EventScript_SetBarrierStateBlueButton
	special DrawWholeMapView
	releaseall
	end

NewMauville_Inside_EventScript_GreenButton::
	lockall
	setvar VAR_TEMP_1, 0
	setvar VAR_TEMP_2, 1
	playse SE_PIN
	call NewMauville_Inside_EventScript_SetBarrierStateGreenButton
	special DrawWholeMapView
	releaseall
	end

NewMauville_Inside_EventScript_SetBarrierStateBlueButton::
	setmetatile 23, 34, METATILE_BikeShop_Barrier_Hidden_Top, TRUE
	setmetatile 23, 35, METATILE_BikeShop_Barrier_Hidden_Bottom, TRUE
	setmetatile 23, 36, METATILE_BikeShop_Floor_Shadow_Top, FALSE
	setmetatile 23, 37, METATILE_BikeShop_Wall_Edge_Top, FALSE
	setmetatile 10, 16, METATILE_BikeShop_Barrier_Hidden_Top, TRUE
	setmetatile 10, 17, METATILE_BikeShop_Barrier_Hidden_Bottom, TRUE
	setmetatile 10, 18, METATILE_BikeShop_Floor_Shadow_Top, FALSE
	setmetatile 10, 19, METATILE_BikeShop_Wall_Edge_Top, FALSE
	setmetatile 10, 0, METATILE_BikeShop_Barrier_Hidden_Top, TRUE
	setmetatile 10, 1, METATILE_BikeShop_Barrier_Hidden_Bottom, TRUE
	setmetatile 10, 2, METATILE_BikeShop_Floor_Shadow_Top, FALSE
	setmetatile 10, 3, METATILE_BikeShop_Wall_Edge_Top, FALSE
	setmetatile 37, 33, METATILE_BikeShop_Barrier_Green_Top, TRUE
	setmetatile 37, 34, METATILE_BikeShop_Barrier_Green_TopMid, TRUE
	setmetatile 37, 35, METATILE_BikeShop_Barrier_Green_BottomMid, TRUE
	setmetatile 37, 36, METATILE_BikeShop_Barrier_Green_Bottom, TRUE
	setmetatile 28, 22, METATILE_BikeShop_Barrier_Green_Top, TRUE
	setmetatile 28, 23, METATILE_BikeShop_Barrier_Green_TopMid, TRUE
	setmetatile 28, 24, METATILE_BikeShop_Barrier_Green_BottomMid, TRUE
	setmetatile 28, 25, METATILE_BikeShop_Barrier_Green_Bottom, TRUE
	setmetatile 10, 24, METATILE_BikeShop_Barrier_Green_Top, TRUE
	setmetatile 10, 25, METATILE_BikeShop_Barrier_Green_TopMid, TRUE
	setmetatile 10, 26, METATILE_BikeShop_Barrier_Green_BottomMid, TRUE
	setmetatile 10, 27, METATILE_BikeShop_Barrier_Green_Bottom, TRUE
	setmetatile 21, 2, METATILE_BikeShop_Barrier_Green_Top, TRUE
	setmetatile 21, 3, METATILE_BikeShop_Barrier_Green_TopMid, TRUE
	setmetatile 21, 4, METATILE_BikeShop_Barrier_Green_BottomMid, TRUE
	setmetatile 21, 5, METATILE_BikeShop_Barrier_Green_Bottom, TRUE
	setmetatile 6, 11, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 13, 10, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 16, 22, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 4, 26, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 30, 38, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 2, 11, METATILE_BikeShop_Button_Green, FALSE
	setmetatile 17, 10, METATILE_BikeShop_Button_Green, FALSE
	setmetatile 25, 18, METATILE_BikeShop_Button_Green, FALSE
	setmetatile 18, 36, METATILE_BikeShop_Button_Green, FALSE
	return

NewMauville_Inside_EventScript_SetBarrierStateGreenButton::
	setmetatile 23, 34, METATILE_BikeShop_Barrier_Blue_Top, TRUE
	setmetatile 23, 35, METATILE_BikeShop_Barrier_Blue_TopMid, TRUE
	setmetatile 23, 36, METATILE_BikeShop_Barrier_Blue_BottomMid, TRUE
	setmetatile 23, 37, METATILE_BikeShop_Barrier_Blue_Bottom, TRUE
	setmetatile 10, 16, METATILE_BikeShop_Barrier_Blue_Top, TRUE
	setmetatile 10, 17, METATILE_BikeShop_Barrier_Blue_TopMid, TRUE
	setmetatile 10, 18, METATILE_BikeShop_Barrier_Blue_BottomMid, TRUE
	setmetatile 10, 19, METATILE_BikeShop_Barrier_Blue_Bottom, TRUE
	setmetatile 10, 0, METATILE_BikeShop_Barrier_Blue_Top, TRUE
	setmetatile 10, 1, METATILE_BikeShop_Barrier_Blue_TopMid, TRUE
	setmetatile 10, 2, METATILE_BikeShop_Barrier_Blue_BottomMid, TRUE
	setmetatile 10, 3, METATILE_BikeShop_Barrier_Blue_Bottom, TRUE
	setmetatile 37, 33, METATILE_BikeShop_Barrier_Hidden_Top, TRUE
	setmetatile 37, 34, METATILE_BikeShop_Barrier_Hidden_Bottom, TRUE
	setmetatile 37, 35, METATILE_BikeShop_Floor_Shadow_Top, FALSE
	setmetatile 37, 36, METATILE_BikeShop_Wall_Edge_Top, FALSE
	setmetatile 28, 22, METATILE_BikeShop_Barrier_Hidden_Top, TRUE
	setmetatile 28, 23, METATILE_BikeShop_Barrier_Hidden_Bottom, TRUE
	setmetatile 28, 24, METATILE_BikeShop_Floor_Shadow_Top, FALSE
	setmetatile 28, 25, METATILE_BikeShop_Wall_Edge_Top, FALSE
	setmetatile 10, 24, METATILE_BikeShop_Barrier_Hidden_Top, TRUE
	setmetatile 10, 25, METATILE_BikeShop_Barrier_Hidden_Bottom, TRUE
	setmetatile 10, 26, METATILE_BikeShop_Floor_Shadow_Top, FALSE
	setmetatile 10, 27, METATILE_BikeShop_Wall_Edge_Top, FALSE
	setmetatile 21, 2, METATILE_BikeShop_Barrier_Hidden_Top, TRUE
	setmetatile 21, 3, METATILE_BikeShop_Barrier_Hidden_Bottom, TRUE
	setmetatile 21, 4, METATILE_BikeShop_Floor_Shadow_Top, FALSE
	setmetatile 21, 5, METATILE_BikeShop_Wall_Edge_Top, FALSE
	setmetatile 2, 11, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 17, 10, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 25, 18, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 18, 36, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 6, 11, METATILE_BikeShop_Button_Blue, FALSE
	setmetatile 13, 10, METATILE_BikeShop_Button_Blue, FALSE
	setmetatile 16, 22, METATILE_BikeShop_Button_Blue, FALSE
	setmetatile 4, 26, METATILE_BikeShop_Button_Blue, FALSE
	setmetatile 30, 38, METATILE_BikeShop_Button_Blue, FALSE
	return

NewMauville_Inside_EventScript_SetGeneratorOffMetatiles::
	setmetatile 33, 6, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 32, 2, METATILE_BikeShop_Generator_Off_Tile0, TRUE
	setmetatile 33, 2, METATILE_BikeShop_Generator_Off_Tile1, TRUE
	setmetatile 34, 2, METATILE_BikeShop_Generator_Off_Tile2, TRUE
	setmetatile 35, 2, METATILE_BikeShop_Generator_Off_Tile3, TRUE
	setmetatile 32, 3, METATILE_BikeShop_Generator_Off_Tile4, TRUE
	setmetatile 33, 3, METATILE_BikeShop_Generator_Off_Tile5, TRUE
	setmetatile 34, 3, METATILE_BikeShop_Generator_Off_Tile6, TRUE
	setmetatile 35, 3, METATILE_BikeShop_Generator_Off_Tile7, TRUE
	special DrawWholeMapView
	return

NewMauville_Inside_EventScript_Generator::
	lockall
	goto_if_eq VAR_NEW_MAUVILLE_STATE, 2, NewMauville_Inside_EventScript_GeneratorOff
	msgbox NewMauville_Inside_Text_GeneratorRadiatingHeat, MSGBOX_DEFAULT
	releaseall
	end

NewMauville_Inside_EventScript_GeneratorOff::
	msgbox NewMauville_Inside_Text_GeneratorQuietedDown, MSGBOX_DEFAULT
	releaseall
	end

NewMauville_Inside_EventScript_Voltorb1::
	lock
	faceplayer
	setwildbattle SPECIES_VOLTORB, 25
	waitse
	playmoncry SPECIES_VOLTORB, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, NewMauville_Inside_EventScript_DefeatedVoltorb1
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, NewMauville_Inside_EventScript_DefeatedVoltorb1
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, NewMauville_Inside_EventScript_DefeatedVoltorb1
	setflag FLAG_DEFEATED_VOLTORB_1_NEW_MAUVILLE
	release
	end

NewMauville_Inside_EventScript_DefeatedVoltorb1::
	setflag FLAG_DEFEATED_VOLTORB_1_NEW_MAUVILLE
	goto Common_EventScript_RemoveStaticPokemon
	end

NewMauville_Inside_EventScript_Voltorb2::
	lock
	faceplayer
	setwildbattle SPECIES_VOLTORB, 25
	waitse
	playmoncry SPECIES_VOLTORB, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, NewMauville_Inside_EventScript_DefeatedVoltorb2
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, NewMauville_Inside_EventScript_DefeatedVoltorb2
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, NewMauville_Inside_EventScript_DefeatedVoltorb2
	setflag FLAG_DEFEATED_VOLTORB_2_NEW_MAUVILLE
	release
	end

NewMauville_Inside_EventScript_DefeatedVoltorb2::
	setflag FLAG_DEFEATED_VOLTORB_2_NEW_MAUVILLE
	goto Common_EventScript_RemoveStaticPokemon
	end

NewMauville_Inside_EventScript_Voltorb3::
	lock
	faceplayer
	setwildbattle SPECIES_VOLTORB, 25
	waitse
	playmoncry SPECIES_VOLTORB, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, NewMauville_Inside_EventScript_DefeatedVoltorb3
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, NewMauville_Inside_EventScript_DefeatedVoltorb3
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, NewMauville_Inside_EventScript_DefeatedVoltorb3
	setflag FLAG_DEFEATED_VOLTORB_3_NEW_MAUVILLE
	release
	end

NewMauville_Inside_EventScript_DefeatedVoltorb3::
	setflag FLAG_DEFEATED_VOLTORB_3_NEW_MAUVILLE
	goto Common_EventScript_RemoveStaticPokemon
	end

NewMauville_Inside_Text_GeneratorRadiatingHeat:
	.string "The generator is radiating heat that\n"
	.string "can be felt even at a distance.\p"
	.string "It looks like it should be turned off\n"
	.string "as soon as possible.$"

NewMauville_Inside_Text_GeneratorQuietedDown:
	.string "The generator quieted down.$"

NewMauville_Inside_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_NEW_MAUVILLE_2, NewMauville_Inside_Text_Grunt2Intro, NewMauville_Inside_Text_Grunt2Defeat
	msgbox NewMauville_Inside_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

NewMauville_Inside_EventScript_Grunt3::
	trainerbattle_single TRAINER_GRUNT_NEW_MAUVILLE_3, NewMauville_Inside_Text_Grunt3Intro, NewMauville_Inside_Text_Grunt3Defeat
	msgbox NewMauville_Inside_Text_Grunt3PostBattle, MSGBOX_AUTOCLOSE
	end

NewMauville_Inside_EventScript_Grunt4::
	trainerbattle_single TRAINER_GRUNT_NEW_MAUVILLE_4, NewMauville_Inside_Text_Grunt4Intro, NewMauville_Inside_Text_Grunt4Defeat
	msgbox NewMauville_Inside_Text_Grunt4PostBattle, MSGBOX_AUTOCLOSE
	end

@ Breezy Emerald: the generator scene. Entering the room (x 24, y 4-5) makes the
@ player walk in and find the Admin candidate arguing with Wattson; she then
@ comes over and battles. A loss repeats the scene (VAR_NEW_MAUVILLE_STATE stays
@ 0); a win sets it to 1, and switching the generator off sets it to 2.
NewMauville_Inside_EventScript_AdminCandidateTrigger::
	lockall
	getplayerxy VAR_0x8008, VAR_0x8009
	applymovement LOCALID_PLAYER, NewMauville_Inside_Movement_PlayerEnterRoom
	waitmovement 0
	call_if_eq VAR_0x8009, 4, NewMauville_Inside_EventScript_PlayerStepDown
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	delay 20
	msgbox NewMauville_Inside_Text_AdminCandidateGiveItUp, MSGBOX_DEFAULT
	msgbox NewMauville_Inside_Text_WattsonShutItDown, MSGBOX_DEFAULT
	msgbox NewMauville_Inside_Text_AdminCandidateNotUntil, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox NewMauville_Inside_Text_WattsonCareful, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	applymovement LOCALID_NEW_MAUVILLE_ADMIN_CANDIDATE, Common_Movement_FaceLeft
	waitmovement 0
	delay 30
	applymovement LOCALID_NEW_MAUVILLE_ADMIN_CANDIDATE, NewMauville_Inside_Movement_AdminCandidateApproach
	waitmovement 0
	msgbox NewMauville_Inside_Text_AdminCandidateIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ADMIN_CANDIDATE_NEW_MAUVILLE, NewMauville_Inside_Text_AdminCandidateDefeat
	setvar VAR_NEW_MAUVILLE_STATE, 1
	msgbox NewMauville_Inside_Text_AdminCandidateAfterDefeat, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_HIDE_NEW_MAUVILLE_MAGMA
	removeobject LOCALID_NEW_MAUVILLE_ADMIN_CANDIDATE
	removeobject LOCALID_NEW_MAUVILLE_GRUNT_2
	removeobject LOCALID_NEW_MAUVILLE_GRUNT_3
	removeobject LOCALID_NEW_MAUVILLE_GRUNT_4
	fadescreen FADE_FROM_BLACK
	applymovement LOCALID_NEW_MAUVILLE_WATTSON, NewMauville_Inside_Movement_WattsonApproach
	waitmovement 0
	msgbox NewMauville_Inside_Text_WattsonThanksTakeTM, MSGBOX_DEFAULT
	giveitem ITEM_TM_THUNDERBOLT
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON
	msgbox NewMauville_Inside_Text_WattsonShutsDownGenerator, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_NEW_MAUVILLE_WATTSON, NewMauville_Inside_Movement_WattsonToButton
	waitmovement 0
	playse SE_PIN
	call NewMauville_Inside_EventScript_SetGeneratorOffMetatiles
	delay 40
	applymovement LOCALID_NEW_MAUVILLE_WATTSON, Common_Movement_FaceLeft
	waitmovement 0
	msgbox NewMauville_Inside_Text_WattsonGymOpenAgain, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	call NewMauville_Inside_EventScript_WattsonReturnsToGym
	fadescreen FADE_FROM_BLACK
	releaseall
	end

NewMauville_Inside_EventScript_PlayerStepDown::
	applymovement LOCALID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	return

NewMauville_Inside_EventScript_WattsonReturnsToGym::
	setvar VAR_NEW_MAUVILLE_STATE, 2
	setflag FLAG_HIDE_MAUVILLE_CITY_GYM_GUARD
	setflag FLAG_HIDE_NEW_MAUVILLE_WATTSON
	removeobject LOCALID_NEW_MAUVILLE_WATTSON
	return

@ Only reached when the Bag was full during the scene. The player may stand in
@ Wattson's way here, so the generator goes off during the fade.
NewMauville_Inside_EventScript_Wattson::
	lock
	faceplayer
	msgbox NewMauville_Inside_Text_WattsonTakeTM, MSGBOX_DEFAULT
	giveitem ITEM_TM_THUNDERBOLT
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON
	msgbox NewMauville_Inside_Text_WattsonShutsDownGenerator, MSGBOX_DEFAULT
	msgbox NewMauville_Inside_Text_WattsonGymOpenAgain, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_PIN
	call NewMauville_Inside_EventScript_SetGeneratorOffMetatiles
	call NewMauville_Inside_EventScript_WattsonReturnsToGym
	fadescreen FADE_FROM_BLACK
	release
	end

NewMauville_Inside_Movement_PlayerEnterRoom:
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

NewMauville_Inside_Movement_AdminCandidateApproach:
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

NewMauville_Inside_Movement_WattsonApproach:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

NewMauville_Inside_Movement_WattsonToButton:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

NewMauville_Inside_Text_Grunt2Intro:
	.string "Hey! This place is off limits!\p"
	.string "We're searching the whole sector for\n"
	.string "anything on the RED ORB, and we\l"
	.string "won't be interrupted!$"

NewMauville_Inside_Text_Grunt2Defeat:
	.string "Ow! That hurt!$"

NewMauville_Inside_Text_Grunt2PostBattle:
	.string "The boss already has the RED ORB,\n"
	.string "but there might be more to learn\l"
	.string "from this old machinery.$"

NewMauville_Inside_Text_Grunt3Intro:
	.string "These machines ran on the RED ORB's\n"
	.string "power for years.\p"
	.string "There has to be a record of how\n"
	.string "somewhere. Don't distract me!$"

NewMauville_Inside_Text_Grunt3Defeat:
	.string "Argh! I lost my place in the notes!$"

NewMauville_Inside_Text_Grunt3PostBattle:
	.string "The deeper you go, the hotter it\n"
	.string "gets. That generator is no joke.$"

NewMauville_Inside_Text_Grunt4Intro:
	.string "That old man WATTSON was tough,\n"
	.string "but ELECTRIC POKéMON are nothing\l"
	.string "against our GROUND types.\p"
	.string "You're going down the same way!$"

NewMauville_Inside_Text_Grunt4Defeat:
	.string "No way! A GROUND type should have\n"
	.string "won that!$"

NewMauville_Inside_Text_Grunt4PostBattle:
	.string "SIENNA is waiting by the generator.\n"
	.string "She wants to be an ADMIN, so she's\l"
	.string "in a really bad mood.$"

NewMauville_Inside_Text_AdminCandidateGiveItUp:
	.string "SIENNA: Give it up, old man.\p"
	.string "What did the RED ORB do to this\n"
	.string "generator?$"

NewMauville_Inside_Text_WattsonShutItDown:
	.string "WATTSON: Wahahaha! You beat my\n"
	.string "POKéMON, not my mouth!\p"
	.string "Shut it down before it blows!$"

NewMauville_Inside_Text_AdminCandidateNotUntil:
	.string "SIENNA: Not until I find something\n"
	.string "worth an ADMIN's rank.$"

NewMauville_Inside_Text_WattsonCareful:
	.string "WATTSON: {PLAYER}{KUN}! Careful!\n"
	.string "Her GROUND types flattened my team!$"

NewMauville_Inside_Text_AdminCandidateIntro:
	.string "SIENNA: So you're the kid who keeps\n"
	.string "getting in our way.\p"
	.string "I'm SIENNA, next in line for ADMIN.\p"
	.string "Beating a GYM LEADER was a good\n"
	.string "start. Beating you will settle it!$"

NewMauville_Inside_Text_AdminCandidateDefeat:
	.string "No… I lost?!$"

NewMauville_Inside_Text_AdminCandidateAfterDefeat:
	.string "Hmph… Fine, you win.\p"
	.string "Are you here for the RED ORB? Too\n"
	.string "late. Our leader already took it to\l"
	.string "MT. CHIMNEY.\p"
	.string "We only stayed to see if this place\n"
	.string "had more clues about it. It doesn't.\p"
	.string "TEAM MAGMA, we're pulling out!$"

NewMauville_Inside_Text_WattsonThanksTakeTM:
	.string "WATTSON: Wahahahaha!\p"
	.string "{PLAYER}{KUN}, you saved the day!\n"
	.string "Their GROUND POKéMON were too\l"
	.string "much for my ELECTRIC team.\p"
	.string "I won't forget this. Take this TM\n"
	.string "with THUNDERBOLT as my thanks!$"

NewMauville_Inside_Text_WattsonTakeTM:
	.string "WATTSON: Wahahahaha!\p"
	.string "Got room in your BAG now? Here's\n"
	.string "that TM with THUNDERBOLT!$"

NewMauville_Inside_Text_WattsonShutsDownGenerator:
	.string "WATTSON: I'll switch off the\n"
	.string "generator myself. It's been running\l"
	.string "far too hot.$"

NewMauville_Inside_Text_WattsonGymOpenAgain:
	.string "WATTSON: The GYM is open again.\n"
	.string "Come and challenge me, {PLAYER}{KUN}!\p"
	.string "Wahahahaha!$"
