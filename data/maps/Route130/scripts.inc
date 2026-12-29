Route130_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route130_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route130_OnFrame
	.byte 0

Route130_OnTransition:
	call_if_eq VAR_ROUTE130_STATE, 1, Route130_EventScript_SetRivalGfx
	call_if_set FLAG_SYS_WEATHER_CTRL, Common_EventScript_SetAbnormalWeather
	end

Route130_OnFrame:
	map_script_2 VAR_ROUTE130_STATE, 1, Route130_EventScript_KyogreAwakenedScene
	.2byte 0

Route130_EventScript_SetRivalGfx::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, Route130_EventScript_SetRivalGfxMay
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL
	return

Route130_EventScript_SetRivalGfxMay::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_RIVAL_MAY_NORMAL
	return

@ Breezy Emerald: Archie has left with Kyogre; Steven, the rival and Wally wait
@ on the sandbank and Steven asks them to meet at his house in Mossdeep City.
Route130_EventScript_KyogreAwakenedScene::
	lockall
	delay 20
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_ROUTE130_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_ROUTE130_RIVAL, Route130_Movement_RunDown
	waitmovement 0
	msgbox Route130_Text_RivalYoureSafe, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE130_WALLY, Route130_Movement_RunDown
	waitmovement 0
	msgbox Route130_Text_WallySawKyogre, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE130_STEVEN, Route130_Movement_StevenWalkDown
	waitmovement 0
	msgbox Route130_Text_StevenIfThoseTwoMeet, MSGBOX_DEFAULT
	applymovement LOCALID_ROUTE130_RIVAL, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_ROUTE130_STEVEN, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox Route130_Text_RivalLetsStopThem, MSGBOX_DEFAULT
	msgbox Route130_Text_StevenNotByForce, MSGBOX_DEFAULT
	applymovement LOCALID_ROUTE130_STEVEN, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox Route130_Text_StevenRayquaza, MSGBOX_DEFAULT
	applymovement LOCALID_ROUTE130_WALLY, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_ROUTE130_STEVEN, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox Route130_Text_WallyWhereIsIt, MSGBOX_DEFAULT
	applymovement LOCALID_ROUTE130_STEVEN, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox Route130_Text_StevenComeToMyHouse, MSGBOX_DEFAULT
	closemessage
	setfieldeffectargument 0, 1
	dofieldeffect FLDEFF_NPCFLY_OUT
	delay 15
	removeobject LOCALID_ROUTE130_STEVEN
	waitfieldeffect FLDEFF_NPCFLY_OUT
	delay 30
	applymovement LOCALID_ROUTE130_RIVAL, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_ROUTE130_WALLY, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox Route130_Text_RivalSeeYouThere, MSGBOX_DEFAULT
	msgbox Route130_Text_WallyBeCareful, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_ROUTE130_RIVAL
	removeobject LOCALID_ROUTE130_WALLY
	fadescreen FADE_FROM_BLACK
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	setvar VAR_ROUTE130_STATE, 2
	releaseall
	end

Route130_Movement_RunDown:
	walk_fast_down
	step_end

Route130_Movement_StevenWalkDown:
	walk_down
	step_end

Route130_EventScript_Rodney::
	trainerbattle_single TRAINER_RODNEY, Route130_Text_RodneyIntro, Route130_Text_RodneyDefeat
	msgbox Route130_Text_RodneyPostBattle, MSGBOX_AUTOCLOSE
	end

Route130_EventScript_Katie::
	trainerbattle_single TRAINER_KATIE, Route130_Text_KatieIntro, Route130_Text_KatieDefeat
	msgbox Route130_Text_KatiePostBattle, MSGBOX_AUTOCLOSE
	end

Route130_EventScript_Santiago::
	trainerbattle_single TRAINER_SANTIAGO, Route130_Text_SantiagoIntro, Route130_Text_SantiagoDefeat
	msgbox Route130_Text_SantiagoPostBattle, MSGBOX_AUTOCLOSE
	end

Route130_EventScript_Cordell::
	trainerbattle_single TRAINER_CORDELL, Route130_Text_CordellIntro, Route130_Text_CordellDefeat
	msgbox Route130_Text_CordellPostBattle, MSGBOX_AUTOCLOSE
	end

Route130_EventScript_Tobias::
	trainerbattle_single TRAINER_TOBIAS, Route130_Text_TobiasIntro, Route130_Text_TobiasDefeat
	msgbox Route130_Text_TobiasPostBattle, MSGBOX_AUTOCLOSE
	end

Route130_Text_RivalYoureSafe:
	.string "{RIVAL}: {PLAYER}!\n"
	.string "You're safe!$"

Route130_Text_WallySawKyogre:
	.string "WALLY: We saw KYOGRE come out of\n"
	.string "the sea…\p"
	.string "There was someone with it!$"

Route130_Text_StevenIfThoseTwoMeet:
	.string "STEVEN: So ARCHIE has KYOGRE, and\n"
	.string "MAXIE has GROUDON.\p"
	.string "Drought on one side, endless rain\n"
	.string "on the other…\p"
	.string "If those two meet, they will fight\n"
	.string "as they did long ago.\p"
	.string "And HOENN won't survive it.$"

Route130_Text_RivalLetsStopThem:
	.string "{RIVAL}: Then let's stop them!\n"
	.string "There are four of us!$"

Route130_Text_StevenNotByForce:
	.string "STEVEN: No. While they hold the ORBS,\n"
	.string "we can't defeat them by force.$"

Route130_Text_StevenRayquaza:
	.string "STEVEN: But the old records speak of\n"
	.string "a third POKéMON.\p"
	.string "When GROUDON and KYOGRE fought, it\n"
	.string "came down from the sky, and both\l"
	.string "obeyed it.\p"
	.string "Its name is RAYQUAZA.\n"
	.string "It's our only hope now.$"

Route130_Text_WallyWhereIsIt:
	.string "WALLY: RAYQUAZA…\n"
	.string "Do you know where it is?$"

Route130_Text_StevenComeToMyHouse:
	.string "STEVEN: Not yet, but I have a lead.\p"
	.string "Come to my house in MOSSDEEP CITY,\n"
	.string "all three of you.\p"
	.string "I'll explain everything there.$"

Route130_Text_RivalSeeYouThere:
	.string "{RIVAL}: Got it!\n"
	.string "See you there, {PLAYER}!$"

Route130_Text_WallyBeCareful:
	.string "WALLY: Be careful, {PLAYER}!$"
