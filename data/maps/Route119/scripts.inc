Route119_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, Route119_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, Route119_OnTransition
	.byte 0

Route119_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, Route119_EventScript_TryRemoveKecleon
	end

Route119_EventScript_TryRemoveKecleon::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject VAR_LAST_TALKED
	return

Route119_OnTransition:
	call_if_ne VAR_WEATHER_INSTITUTE_STATE, 2, Route119_EventScript_SetInstituteWithoutAqua
	special SetRoute119Weather
	end

@ Breezy Emerald: Team Aqua never comes to the Weather Institute
Route119_EventScript_SetInstituteWithoutAqua::
	setflag FLAG_HIDE_ROUTE_119_TEAM_AQUA
	setflag FLAG_HIDE_WEATHER_INSTITUTE_2F_AQUA_GRUNT_M
	setflag FLAG_HIDE_WEATHER_INSTITUTE_2F_WORKERS
	clearflag FLAG_HIDE_WEATHER_INSTITUTE_1F_WORKERS
	setvar VAR_WEATHER_INSTITUTE_STATE, 2
	return

@ Breezy Emerald: Wally replaces the rival battle and gives HM02 Fly
Route119_EventScript_WallyTrigger1::
	setvar VAR_TEMP_1, 1
	goto Route119_EventScript_WallyEncounter
	end

Route119_EventScript_WallyTrigger2::
	setvar VAR_TEMP_1, 2
	goto Route119_EventScript_WallyEncounter
	end

Route119_EventScript_WallyEncounter::
	lockall
	addobject LOCALID_ROUTE119_WALLY_ON_BRIDGE
	playbgm MUS_FOLLOW_ME, FALSE
	delay 30
	call_if_eq VAR_TEMP_1, 1, Route119_EventScript_WallyEnter1
	call_if_eq VAR_TEMP_1, 2, Route119_EventScript_WallyEnter2
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	call_if_eq VAR_TEMP_1, 1, Route119_EventScript_SetWallyPos1
	call_if_eq VAR_TEMP_1, 2, Route119_EventScript_SetWallyPos2
	removeobject LOCALID_ROUTE119_WALLY_ON_BRIDGE
	addobject LOCALID_ROUTE119_WALLY
	msgbox Route119_Text_WallyIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_WALLY_ROUTE_119, Route119_Text_WallyDefeat
	msgbox Route119_Text_WallyGiveFly, MSGBOX_DEFAULT
	giveitem ITEM_HM_FLY
	setflag FLAG_RECEIVED_HM_FLY
	msgbox Route119_Text_WallyExplainFly, MSGBOX_DEFAULT
	closemessage
	delay 30
	setfieldeffectargument 0, 1
	dofieldeffect FLDEFF_NPCFLY_OUT
	delay 15
	removeobject LOCALID_ROUTE119_WALLY
	waitfieldeffect FLDEFF_NPCFLY_OUT
	setvar VAR_ROUTE119_STATE, 1
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end

Route119_EventScript_WallyEnter1::
	applymovement LOCALID_ROUTE119_WALLY_ON_BRIDGE, Route119_Movement_WallyEnter1
	waitmovement 0
	return

Route119_EventScript_WallyEnter2::
	applymovement LOCALID_ROUTE119_WALLY_ON_BRIDGE, Route119_Movement_WallyEnter2
	waitmovement 0
	return

Route119_EventScript_SetWallyPos1::
	setobjectxyperm LOCALID_ROUTE119_WALLY, 25, 32
	return

Route119_EventScript_SetWallyPos2::
	setobjectxyperm LOCALID_ROUTE119_WALLY, 26, 32
	return

Route119_Movement_WallyEnter1:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	step_end

Route119_Movement_WallyEnter2:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	step_end

Route119_EventScript_CyclingTriathleteM::
	msgbox Route119_Text_TallGrassSnaresBikeTires, MSGBOX_NPC
	end

Route119_EventScript_RouteSignFortree::
	msgbox Route119_Text_RouteSignFortree, MSGBOX_SIGN
	end

Route119_EventScript_WeatherInstituteSign::
	msgbox Route119_Text_WeatherInstitute, MSGBOX_SIGN
	end

Route119_EventScript_Brent::
	trainerbattle_single TRAINER_BRENT, Route119_Text_BrentIntro, Route119_Text_BrentDefeat
	msgbox Route119_Text_BrentPostBattle, MSGBOX_AUTOCLOSE
	end

Route119_EventScript_Donald::
	trainerbattle_single TRAINER_DONALD, Route119_Text_DonaldIntro, Route119_Text_DonaldDefeat
	msgbox Route119_Text_DonaldPostBattle, MSGBOX_AUTOCLOSE
	end

Route119_EventScript_Taylor::
	trainerbattle_single TRAINER_TAYLOR, Route119_Text_TaylorIntro, Route119_Text_TaylorDefeat
	msgbox Route119_Text_TaylorPostBattle, MSGBOX_AUTOCLOSE
	end

Route119_EventScript_Doug::
	trainerbattle_single TRAINER_DOUG, Route119_Text_DougIntro, Route119_Text_DougDefeat
	msgbox Route119_Text_DougPostBattle, MSGBOX_AUTOCLOSE
	end

Route119_EventScript_Greg::
	trainerbattle_single TRAINER_GREG, Route119_Text_GregIntro, Route119_Text_GregDefeat
	msgbox Route119_Text_GregPostBattle, MSGBOX_AUTOCLOSE
	end

Route119_EventScript_Kent::
	trainerbattle_single TRAINER_KENT, Route119_Text_KentIntro, Route119_Text_KentDefeat
	msgbox Route119_Text_KentPostBattle, MSGBOX_AUTOCLOSE
	end

Route119_EventScript_Jackson::
	trainerbattle_single TRAINER_JACKSON_1, Route119_Text_JacksonIntro, Route119_Text_JacksonDefeat, Route119_EventScript_RegisterJackson
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route119_EventScript_RematchJackson
	msgbox Route119_Text_JacksonPostBattle, MSGBOX_DEFAULT
	release
	end

Route119_EventScript_RegisterJackson::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route119_Text_JacksonRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_JACKSON_1
	release
	end

Route119_EventScript_RematchJackson::
	trainerbattle_rematch TRAINER_JACKSON_1, Route119_Text_JacksonRematchIntro, Route119_Text_JacksonRematchDefeat
	msgbox Route119_Text_JacksonPostRematch, MSGBOX_AUTOCLOSE
	end

Route119_EventScript_Catherine::
	trainerbattle_single TRAINER_CATHERINE_1, Route119_Text_CatherineIntro, Route119_Text_CatherineDefeat, Route119_EventScript_RegisterCatherine
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route119_EventScript_RematchCatherine
	msgbox Route119_Text_CatherinePostBattle, MSGBOX_DEFAULT
	release
	end

Route119_EventScript_RegisterCatherine::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route119_Text_CatherineRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_CATHERINE_1
	release
	end

Route119_EventScript_RematchCatherine::
	trainerbattle_rematch TRAINER_CATHERINE_1, Route119_Text_CatherineRematchIntro, Route119_Text_CatherineRematchDefeat
	msgbox Route119_Text_CatherinePostRematch, MSGBOX_AUTOCLOSE
	end

Route119_EventScript_Hugh::
	trainerbattle_single TRAINER_HUGH, Route119_Text_HughIntro, Route119_Text_HughDefeat
	msgbox Route119_Text_HughPostBattle, MSGBOX_AUTOCLOSE
	end

Route119_EventScript_Phil::
	trainerbattle_single TRAINER_PHIL, Route119_Text_PhilIntro, Route119_Text_PhilDefeat
	msgbox Route119_Text_PhilPostBattle, MSGBOX_AUTOCLOSE
	end

Route119_EventScript_Yasu::
	trainerbattle_single TRAINER_YASU, Route119_Text_YasuIntro, Route119_Text_YasuDefeat
	msgbox Route119_Text_YasuPostBattle, MSGBOX_AUTOCLOSE
	end

Route119_EventScript_Takashi::
	trainerbattle_single TRAINER_TAKASHI, Route119_Text_TakashiIntro, Route119_Text_TakashiDefeat
	msgbox Route119_Text_TakashiPostBattle, MSGBOX_AUTOCLOSE
	end

Route119_EventScript_Hideo::
	trainerbattle_single TRAINER_HIDEO, Route119_Text_HideoIntro, Route119_Text_HideoDefeat
	msgbox Route119_Text_HideoPostBattle, MSGBOX_AUTOCLOSE
	end

Route119_EventScript_Chris::
	trainerbattle_single TRAINER_CHRIS, Route119_Text_ChrisIntro, Route119_Text_ChrisDefeat
	msgbox Route119_Text_ChrisPostBattle, MSGBOX_AUTOCLOSE
	end

Route119_EventScript_Fabian::
	trainerbattle_single TRAINER_FABIAN, Route119_Text_FabianIntro, Route119_Text_FabianDefeat
	msgbox Route119_Text_FabianPostBattle, MSGBOX_AUTOCLOSE
	end

Route119_EventScript_Dayton::
	trainerbattle_single TRAINER_DAYTON, Route119_Text_DaytonIntro, Route119_Text_DaytonDefeat
	msgbox Route119_Text_DaytonPostBattle, MSGBOX_AUTOCLOSE
	end

Route119_EventScript_Rachel::
	trainerbattle_single TRAINER_RACHEL, Route119_Text_RachelIntro, Route119_Text_RachelDefeat
	msgbox Route119_Text_RachelPostBattle, MSGBOX_AUTOCLOSE
	end

Route119_EventScript_BridgeAquaGrunt1::
	lock
	faceplayer
	msgbox Route119_Text_StayAwayFromWeatherInstitute, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

Route119_EventScript_BridgeAquaGrunt2::
	lock
	faceplayer
	msgbox Route119_Text_DontGoNearWeatherInstitute, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

Route119_EventScript_Boy1::
	msgbox Route119_Text_ThoughtFlyByCatchingBirdMons, MSGBOX_NPC
	end

Route119_EventScript_Boy2::
	msgbox Route119_Text_CanYourMonMakeSecretBase, MSGBOX_NPC
	end

Route119_EventScript_TrainerTipsDecoration::
	msgbox Route119_Text_TrainerTipsDecoration, MSGBOX_SIGN
	end

Route119_EventScript_ScottWonAtFortreeGymCall::
	lockall
	pokenavcall Route119_Text_ScottYouWonAtFortreeGym
	waitmessage
	clearflag FLAG_SCOTT_CALL_FORTREE_GYM
	addvar VAR_SCOTT_STATE, 1
	releaseall
	end

Route119_Text_WallyIntro:
	.string "WALLY: {PLAYER}! I knew I'd find\n"
	.string "you here!\p"
	.string "You beat WINONA, didn't you?\p"
	.string "My POKéMON and I got stronger, too.\n"
	.string "Please, battle with me again!$"

Route119_Text_WallyDefeat:
	.string "I lost again…\n"
	.string "But I'm getting closer!$"

Route119_Text_WallyGiveFly:
	.string "WALLY: You should have this.\n"
	.string "You'll go even farther with it!$"

Route119_Text_WallyExplainFly:
	.string "With FLY, your POKéMON can carry you\n"
	.string "to any town you've visited.\p"
	.string "My ALTARIA is taking me ahead.\n"
	.string "See you, {PLAYER}!$"

Route119_Text_ScottYouWonAtFortreeGym:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "SCOTT: Hiya, {PLAYER}{KUN}, it's me!\p"
	.string "Just as I thought, you won at\n"
	.string "the FORTREE GYM.\p"
	.string "Your strength…\n"
	.string "Perhaps you really are the TRAINER\l"
	.string "that I've been searching for.\p"
	.string "Remember, you have a fan in me.\n"
	.string "I'll be cheering from the sidelines.\l"
	.string "Keep up the great work!\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

Route119_Text_StayAwayFromWeatherInstitute:
	.string "We're standing lookout here.\p"
	.string "Hey, you! Stay away from the WEATHER\n"
	.string "INSTITUTE. It's not safe.$"

Route119_Text_DontGoNearWeatherInstitute:
	.string "Lookout duty is surprisingly boring.\p"
	.string "Hey, you! Please don't go near the\n"
	.string "WEATHER INSTITUTE.$"

Route119_Text_ThoughtFlyByCatchingBirdMons:
	.string "I thought you FLY by catching a whole\n"
	.string "flock of BIRD POKéMON, and then\l"
	.string "hanging on to them somehow.\p"
	.string "But it turns out there's an HM move\n"
	.string "called FLY!\p"
	.string "I wish I'd known about that a long\n"
	.string "time ago…$"

Route119_Text_TallGrassSnaresBikeTires:
	.string "Tch…\n"
	.string "It's a no-go…\p"
	.string "The tall grass snares BIKE tires.\n"
	.string "There's no way you can cycle here.$"

Route119_Text_CanYourMonMakeSecretBase:
	.string "If your POKéMON uses SECRET POWER\n"
	.string "in tall grass like this, it can put\l"
	.string "the foe to sleep!$"

Route119_Text_RouteSignFortree:
	.string "ROUTE 119\n"
	.string "{RIGHT_ARROW} FORTREE CITY$"

Route119_Text_WeatherInstitute:
	.string "WEATHER INSTITUTE$"

Route119_Text_TrainerTipsDecoration:
	.string "TRAINER TIPS\p"
	.string "DOLLS and CUSHIONS can be placed\n"
	.string "in your room at home.\p"
	.string "Use the PC in your room to decorate\n"
	.string "it exactly the way you want.$"

@ Breezy Emerald: a Snorlax and a Blissey, both stalling, block the way south
@ from (29, 13) to (32, 13), with a spectator in the tall grass at (34, 13),
@ until Winona is beaten (FLAG_HIDE_ROUTE_119_STALL_BATTLE)
Route119_EventScript_SnorlaxTrainer::
	lock
	msgbox Route119_Text_SnorlaxTrainer, MSGBOX_DEFAULT
	release
	end

Route119_EventScript_Snorlax::
	lock
	playmoncry SPECIES_SNORLAX, CRY_MODE_NORMAL
	msgbox Route119_Text_Snorlax, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Route119_EventScript_Blissey::
	lock
	playmoncry SPECIES_BLISSEY, CRY_MODE_NORMAL
	msgbox Route119_Text_Blissey, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Route119_EventScript_BlisseyTrainer::
	lock
	msgbox Route119_Text_BlisseyTrainer, MSGBOX_DEFAULT
	release
	end

Route119_EventScript_StallSpectator::
	msgbox Route119_Text_StallSpectator, MSGBOX_NPC
	end

Route119_Text_SnorlaxTrainer:
	.string "My SNORLAX takes any hit, then eats\n"
	.string "LEFTOVERS and RESTS.\p"
	.string "That BLISSEY will run out of PP\n"
	.string "sooner or later!\p"
	.string "Sorry, nobody gets past until this\n"
	.string "battle is over!$"

Route119_Text_Snorlax:
	.string "SNORLAX is fast asleep…\p"
	.string "It just used REST again!$"

Route119_Text_Blissey:
	.string "BLISSEY: Bliiiss!\p"
	.string "It looks perfectly healthy.\n"
	.string "It just used SOFT-BOILED again!$"

Route119_Text_BlisseyTrainer:
	.string "My BLISSEY has more HP than any\n"
	.string "POKéMON. SOFT-BOILED, again and\l"
	.string "again…\p"
	.string "That SNORLAX will run out of PP first!\p"
	.string "Sorry, nobody gets past until this\n"
	.string "battle is over!$"

Route119_Text_StallSpectator:
	.string "They've been battling for hours…\p"
	.string "Neither POKéMON has fainted yet.\n"
	.string "I can't look away now!$"
