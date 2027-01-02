MagmaHideout_4F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MagmaHideout_4F_OnTransition
	.byte 0

MagmaHideout_4F_OnTransition:
	call MagmaHideout_4F_EventScript_SetRivalGfx
	end

MagmaHideout_4F_EventScript_SetRivalGfx::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, MagmaHideout_4F_EventScript_SetRivalGfxMay
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL
	return

MagmaHideout_4F_EventScript_SetRivalGfxMay::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_RIVAL_MAY_NORMAL
	return

@ Breezy Emerald: the Groudon scene. Walking down the corridor towards Maxie
@ (x 4-6, y 17) makes Tabitha run in from Maxie's side (14, 21, off screen from
@ all three) and battle; a loss repeats it (VAR_MAGMA_HIDEOUT_STATE stays 0).
@ Beaten, he gives the METEORITE and goes to Maxie; Maxie wakes Groudon with
@ the RED ORB and keeps it at his side;
@ the rival runs in from the left (7, 21, off screen) and the player escapes with
@ them to Jagged Pass, where the rival scene ends (VAR_MAGMA_HIDEOUT_STATE 1).
MagmaHideout_4F_EventScript_TabithaTrigger::
	lockall
	getplayerxy VAR_0x8008, VAR_0x8009
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	addobject LOCALID_MAGMA_HIDEOUT_4F_TABITHA
	applymovement LOCALID_MAGMA_HIDEOUT_4F_TABITHA, MagmaHideout_4F_Movement_TabithaRunIn
	waitmovement 0
	call_if_eq VAR_0x8008, 4, MagmaHideout_4F_EventScript_TabithaApproachX4
	call_if_eq VAR_0x8008, 5, MagmaHideout_4F_EventScript_TabithaApproachX5
	call_if_eq VAR_0x8008, 6, MagmaHideout_4F_EventScript_TabithaApproachX6
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	msgbox MagmaHideout_4F_Text_TabithaHoldIt, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_TABITHA_MAGMA_HIDEOUT, MagmaHideout_4F_Text_TabithaDefeat
	msgbox MagmaHideout_4F_Text_TabithaKeepTheMeteorite, MSGBOX_DEFAULT
	giveitem ITEM_METEORITE
	setflag FLAG_RECEIVED_METEORITE
	closemessage
	call_if_eq VAR_0x8008, 4, MagmaHideout_4F_EventScript_WalkToMaxieX4
	call_if_eq VAR_0x8008, 5, MagmaHideout_4F_EventScript_WalkToMaxieX5
	call_if_eq VAR_0x8008, 6, MagmaHideout_4F_EventScript_WalkToMaxieX6
	applymovement LOCALID_MAGMA_HIDEOUT_4F_TABITHA, MagmaHideout_4F_Movement_TabithaToMaxie
	waitmovement 0
	applymovement LOCALID_PLAYER, MagmaHideout_4F_Movement_PlayerToMaxie
	waitmovement 0
	applymovement LOCALID_MAGMA_HIDEOUT_4F_MAXIE, Common_Movement_FaceLeft
	waitmovement 0
	msgbox MagmaHideout_4F_Text_MaxieTooLate, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAGMA_HIDEOUT_4F_MAXIE, Common_Movement_FaceUp
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	delay 20
	setvar VAR_RESULT, 4
	playse SE_M_DETECT
	dofieldeffectsparkle 16, 21, 0
	waitfieldeffect FLDEFF_SPARKLE
	setvar VAR_RESULT, 4  @ red Orb effect centred on Maxie
	playfanfare MUS_AWAKEN_LEGEND
	playse SE_ORB
	special DoOrbEffect
	delay 150
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GROUDON_SLEEPING
	addobject LOCALID_MAGMA_HIDEOUT_4F_GROUDON
	waitstate
	delay 60
	applymovement LOCALID_MAGMA_HIDEOUT_4F_GROUDON, MagmaHideout_4F_Movement_GroudonApproach
	waitmovement 0
	special FadeOutOrbEffect
	playmoncry SPECIES_GROUDON, CRY_MODE_ENCOUNTER
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	waitmoncry
	delay 30
	applymovement LOCALID_MAGMA_HIDEOUT_4F_MAXIE, Common_Movement_FaceLeft
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox MagmaHideout_4F_Text_MaxieFeelThatHeat, MSGBOX_DEFAULT
	closemessage
	checkplayergender
	call_if_eq VAR_RESULT, MALE, MagmaHideout_4F_EventScript_PlayMayMusic
	call_if_eq VAR_RESULT, FEMALE, MagmaHideout_4F_EventScript_PlayBrendanMusic
	addobject LOCALID_MAGMA_HIDEOUT_4F_RIVAL
	applymovement LOCALID_MAGMA_HIDEOUT_4F_RIVAL, MagmaHideout_4F_Movement_RivalRunIn
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_MAGMA_HIDEOUT_4F_RIVAL, MagmaHideout_4F_Movement_RivalSeesGroudon
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	applymovement LOCALID_MAGMA_HIDEOUT_4F_RIVAL, MagmaHideout_4F_Movement_RivalRunToPlayer
	waitmovement LOCALID_MAGMA_HIDEOUT_4F_RIVAL
	checkplayergender
	call_if_eq VAR_RESULT, MALE, MagmaHideout_4F_EventScript_MayGetOut
	call_if_eq VAR_RESULT, FEMALE, MagmaHideout_4F_EventScript_BrendanGetOut
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GROUDON
	removeobject LOCALID_MAGMA_HIDEOUT_4F_MAXIE
	removeobject LOCALID_MAGMA_HIDEOUT_4F_TABITHA
	removeobject LOCALID_MAGMA_HIDEOUT_4F_RIVAL
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GRUNT_1
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GRUNT_2
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GRUNT_3
	setflag FLAG_HIDE_MAGMA_HIDEOUT_GRUNTS
	setflag FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT
	setflag FLAG_GROUDON_DROUGHT
	setflag FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY
	clearflag FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO
	setflag FLAG_HIDE_METEOR_FALLS_1F_1R_COZMO
	setvar VAR_MAGMA_HIDEOUT_STATE, 1
	warp MAP_JAGGED_PASS, 4
	waitstate
	releaseall
	end

MagmaHideout_4F_EventScript_PlayMayMusic::
	playbgm MUS_ENCOUNTER_MAY, TRUE
	return

MagmaHideout_4F_EventScript_PlayBrendanMusic::
	playbgm MUS_ENCOUNTER_BRENDAN, TRUE
	return

MagmaHideout_4F_EventScript_MayGetOut::
	msgbox MagmaHideout_4F_Text_MayGetOut, MSGBOX_DEFAULT
	return

MagmaHideout_4F_EventScript_BrendanGetOut::
	msgbox MagmaHideout_4F_Text_BrendanGetOut, MSGBOX_DEFAULT
	return

MagmaHideout_4F_EventScript_TabithaApproachX4::
	applymovement LOCALID_MAGMA_HIDEOUT_4F_TABITHA, MagmaHideout_4F_Movement_TabithaApproachX4
	waitmovement 0
	return

MagmaHideout_4F_EventScript_TabithaApproachX5::
	applymovement LOCALID_MAGMA_HIDEOUT_4F_TABITHA, MagmaHideout_4F_Movement_TabithaApproachX5
	waitmovement 0
	return

MagmaHideout_4F_EventScript_TabithaApproachX6::
	applymovement LOCALID_MAGMA_HIDEOUT_4F_TABITHA, MagmaHideout_4F_Movement_TabithaApproachX6
	waitmovement 0
	return

@ Both go round to (8, 19): first Tabitha, then the player
MagmaHideout_4F_EventScript_WalkToMaxieX4::
	applymovement LOCALID_MAGMA_HIDEOUT_4F_TABITHA, MagmaHideout_4F_Movement_TabithaLeaveX4
	waitmovement 0
	applymovement LOCALID_PLAYER, MagmaHideout_4F_Movement_PlayerLeaveX4
	return

MagmaHideout_4F_EventScript_WalkToMaxieX5::
	applymovement LOCALID_MAGMA_HIDEOUT_4F_TABITHA, MagmaHideout_4F_Movement_TabithaLeaveX5
	waitmovement 0
	applymovement LOCALID_PLAYER, MagmaHideout_4F_Movement_PlayerLeaveX5
	return

MagmaHideout_4F_EventScript_WalkToMaxieX6::
	applymovement LOCALID_MAGMA_HIDEOUT_4F_TABITHA, MagmaHideout_4F_Movement_TabithaLeaveX6
	waitmovement 0
	applymovement LOCALID_PLAYER, MagmaHideout_4F_Movement_PlayerLeaveX6
	return

@ From (14, 21) to (8, 19)
MagmaHideout_4F_Movement_TabithaRunIn:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	step_end

@ From (8, 19) to below the player at (x, 18)
MagmaHideout_4F_Movement_TabithaApproachX4:
	walk_fast_left
MagmaHideout_4F_Movement_TabithaApproachX5:
	walk_fast_left
MagmaHideout_4F_Movement_TabithaApproachX6:
	walk_fast_left
	walk_fast_left
	walk_fast_up
	step_end

@ From (x, 18) to (8, 19)
MagmaHideout_4F_Movement_TabithaLeaveX4:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MagmaHideout_4F_Movement_TabithaLeaveX5:
	walk_down
	walk_right
	walk_right
	walk_right
	step_end

MagmaHideout_4F_Movement_TabithaLeaveX6:
	walk_down
	walk_right
	walk_right
	step_end

@ From (8, 19) to (14, 22), beside Maxie
MagmaHideout_4F_Movement_TabithaToMaxie:
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	face_up
	step_end

@ From (x, 17) to (8, 19), behind Tabitha
MagmaHideout_4F_Movement_PlayerLeaveX4:
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MagmaHideout_4F_Movement_PlayerLeaveX5:
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	step_end

MagmaHideout_4F_Movement_PlayerLeaveX6:
	walk_down
	walk_down
	walk_right
	walk_right
	step_end

@ From (8, 19) to (15, 21), facing Maxie
MagmaHideout_4F_Movement_PlayerToMaxie:
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	face_right
	step_end

MagmaHideout_4F_Movement_GroudonApproach:
	delay_16
	delay_16
	walk_slow_down
	delay_16
	delay_16
	delay_16
	walk_slow_down
	delay_16
	delay_16
	delay_16
	step_end

@ From (7, 21), off screen, to (10, 21), where the rival sees Groudon
MagmaHideout_4F_Movement_RivalRunIn:
	player_run_right
	player_run_right
	player_run_right
	step_end

@ The emote ends at once: the delay is what makes the rival stop
MagmaHideout_4F_Movement_RivalSeesGroudon:
	emote_exclamation_mark
	delay_16
	delay_16
	step_end

@ From (10, 21) to (14, 21), beside the player
MagmaHideout_4F_Movement_RivalRunToPlayer:
	player_run_right
	player_run_right
	player_run_right
	player_run_right
	step_end

MagmaHideout_4F_EventScript_Grunt11::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_11, MagmaHideout_4F_Text_Grunt11Intro, MagmaHideout_4F_Text_Grunt11Defeat
	msgbox MagmaHideout_4F_Text_Grunt11PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_4F_EventScript_Grunt12::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_12, MagmaHideout_4F_Text_Grunt12Intro, MagmaHideout_4F_Text_Grunt12Defeat
	msgbox MagmaHideout_4F_Text_Grunt12PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_4F_EventScript_Grunt13::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_13, MagmaHideout_4F_Text_Grunt13Intro, MagmaHideout_4F_Text_Grunt13Defeat
	msgbox MagmaHideout_4F_Text_Grunt13PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_4F_EventScript_MeteoriteMachine::
	msgbox MagmaHideout_4F_Text_MachineMakesNoResponse, MSGBOX_SIGN
	end

MagmaHideout_4F_Text_Grunt11Intro:
	.string "I want to see GROUDON, too, but they\n"
	.string "won't let me see even its tail…\p"
	.string "It's got me feeling really frustrated.\p"
	.string "Oh, no!\n"
	.string "I blabbed about GROUDON!$"

MagmaHideout_4F_Text_Grunt11Defeat:
	.string "I guess it's impossible to win if one\n"
	.string "doesn't have a calm mind…$"

MagmaHideout_4F_Text_Grunt11PostBattle:
	.string "I wonder if GROUDON even has a tail?$"

MagmaHideout_4F_Text_Grunt12Intro:
	.string "Fuhahaha!\n"
	.string "Soon! Very soon!\l"
	.string "Our grand objective will be achieved!$"

MagmaHideout_4F_Text_Grunt12Defeat:
	.string "Grrr…\n"
	.string "I've come so far, but now this?$"

MagmaHideout_4F_Text_Grunt12PostBattle:
	.string "MAXIE, sir!\n"
	.string "An intruder is headed your way!$"

MagmaHideout_4F_Text_Grunt13Intro:
	.string "You're not finished yet!\n"
	.string "You're not getting by me easily!$"

MagmaHideout_4F_Text_Grunt13Defeat:
	.string "Was I that easy to knock down?$"

MagmaHideout_4F_Text_Grunt13PostBattle:
	.string "C-come on, one more match…$"

MagmaHideout_4F_Text_TabithaHoldIt:
	.string "TABITHA: Hold it right there!\p"
	.string "MAXIE is not to be disturbed.\n"
	.string "You'll have to get through me\l"
	.string "first!$"

MagmaHideout_4F_Text_TabithaDefeat:
	.string "Taken down again…\n"
	.string "Hehe…$"

MagmaHideout_4F_Text_TabithaKeepTheMeteorite:
	.string "TABITHA: Hehe… You want this rock\n"
	.string "so badly?\p"
	.string "Keep it, we don't need it anymore!$"

MagmaHideout_4F_Text_MaxieTooLate:
	.string "MAXIE: You're too late.\p"
	.string "We found the RED ORB, and with it,\n"
	.string "GROUDON will answer to no one\l"
	.string "but me.\p"
	.string "Awaken, GROUDON!\n"
	.string "Your power is mine to command!$"

MagmaHideout_4F_Text_MaxieFeelThatHeat:
	.string "MAXIE: Do you feel that heat?\p"
	.string "With GROUDON at my side, the land\n"
	.string "will grow, and no one will stand\l"
	.string "in our way!$"

MagmaHideout_4F_Text_MayGetOut:
	.string "MAY: {PLAYER}{KUN}!\n"
	.string "What are you doing?!\p"
	.string "We can't fight MAXIE and that thing!\p"
	.string "Come on, we have to get out\n"
	.string "of here, now!$"

MagmaHideout_4F_Text_BrendanGetOut:
	.string "BRENDAN: {PLAYER}!\n"
	.string "What are you doing?!\p"
	.string "We can't fight MAXIE and that thing!\p"
	.string "Come on, we have to get out\n"
	.string "of here, now!$"

MagmaHideout_4F_Text_MachineMakesNoResponse:
	.string "This mysterious machine…\n"
	.string "It makes no response whatsoever.$"
