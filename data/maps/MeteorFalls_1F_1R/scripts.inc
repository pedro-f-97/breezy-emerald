MeteorFalls_1F_1R_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, MeteorFalls_1F_1R_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, MeteorFalls_1F_1R_OnTransition
	.byte 0

@ The Grunt who runs off with the METEORITE uses a temporary flag: he is only
@ there until the scene starts (variable 0)
MeteorFalls_1F_1R_OnTransition:
	call_if_ne VAR_METEOR_FALLS_STATE, 0, MeteorFalls_1F_1R_EventScript_HideMeteoriteGrunt
	end

MeteorFalls_1F_1R_EventScript_HideMeteoriteGrunt::
	setflag FLAG_TEMP_11
	return

MeteorFalls_1F_1R_OnLoad:
	call_if_set FLAG_SYS_GAME_CLEAR, MeteorFalls_1F_1R_EventScript_OpenStevensCave
	end

MeteorFalls_1F_1R_EventScript_OpenStevensCave::
	setmetatile 4, 1, METATILE_MeteorFalls_CaveEntrance_Top, TRUE
	setmetatile 3, 2, METATILE_MeteorFalls_CaveEntrance_Left, TRUE
	setmetatile 4, 2, METATILE_MeteorFalls_CaveEntrance_Bottom, FALSE
	setmetatile 5, 2, METATILE_MeteorFalls_CaveEntrance_Right, TRUE
	return

MeteorFalls_1F_1R_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_METEOR_FALLS_1, MeteorFalls_1F_1R_Text_Grunt1Intro, MeteorFalls_1F_1R_Text_Grunt1Defeat
	msgbox MeteorFalls_1F_1R_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

MeteorFalls_1F_1R_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_METEOR_FALLS_2, MeteorFalls_1F_1R_Text_Grunt2Intro, MeteorFalls_1F_1R_Text_Grunt2Defeat
	msgbox MeteorFalls_1F_1R_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

MeteorFalls_1F_1R_EventScript_Grunt3::
	trainerbattle_single TRAINER_GRUNT_METEOR_FALLS_3, MeteorFalls_1F_1R_Text_Grunt3Intro, MeteorFalls_1F_1R_Text_Grunt3Defeat
	msgbox MeteorFalls_1F_1R_Text_Grunt3PostBattle, MSGBOX_AUTOCLOSE
	end

@ Tabitha and a Grunt stand by Prof. Cozmo. When the player comes up from the
@ south passage, the Grunt runs off with the METEORITE towards Route 114 and
@ Tabitha battles the player. After a loss Tabitha stays (variable 1).
MeteorFalls_1F_1R_EventScript_MagmaStealsMeteoriteScene::
	lockall
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	msgbox MeteorFalls_1F_1R_Text_GruntMeteoriteIsOurs, MSGBOX_DEFAULT
	msgbox MeteorFalls_1F_1R_Text_TabithaWithThisMeteorite, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_METEOR_FALLS_TABITHA, Common_Movement_ExclamationMark
	applymovement LOCALID_METEOR_FALLS_METEORITE_GRUNT, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_METEOR_FALLS_TABITHA, Common_Movement_FaceLeft
	applymovement LOCALID_METEOR_FALLS_METEORITE_GRUNT, Common_Movement_FaceLeft
	waitmovement 0
	msgbox MeteorFalls_1F_1R_Text_GruntKidGotPast, MSGBOX_DEFAULT
	msgbox MeteorFalls_1F_1R_Text_TabithaTakeTheMeteorite, MSGBOX_DEFAULT
	msgbox MeteorFalls_1F_1R_Text_GruntYesSir, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_METEOR_FALLS_METEORITE_GRUNT, MeteorFalls_1F_1R_Movement_MagmaExit
	waitmovement 0
	removeobject LOCALID_METEOR_FALLS_METEORITE_GRUNT
	setvar VAR_METEOR_FALLS_STATE, 1
	goto MeteorFalls_1F_1R_EventScript_TabithaApproach

MeteorFalls_1F_1R_EventScript_TabithaAgainScene::
	lockall
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	applymovement LOCALID_METEOR_FALLS_TABITHA, Common_Movement_FaceLeft
	waitmovement 0
	msgbox MeteorFalls_1F_1R_Text_TabithaBackForMore, MSGBOX_DEFAULT
	closemessage
	goto MeteorFalls_1F_1R_EventScript_TabithaApproach

MeteorFalls_1F_1R_EventScript_TabithaApproach::
	applymovement LOCALID_PLAYER, MeteorFalls_1F_1R_Movement_PlayerApproach
	applymovement LOCALID_METEOR_FALLS_TABITHA, MeteorFalls_1F_1R_Movement_TabithaApproach
	waitmovement 0
	msgbox MeteorFalls_1F_1R_Text_TabithaIntro, MSGBOX_DEFAULT
	closemessage
	goto MeteorFalls_1F_1R_EventScript_BattleTabitha

@ Talking to Tabitha after a loss also starts the battle again
MeteorFalls_1F_1R_EventScript_Tabitha::
	lockall
	faceplayer
	msgbox MeteorFalls_1F_1R_Text_TabithaBackForMore, MSGBOX_DEFAULT
	closemessage
	goto MeteorFalls_1F_1R_EventScript_BattleTabitha

MeteorFalls_1F_1R_EventScript_BattleTabitha::
	trainerbattle_no_intro TRAINER_TABITHA_METEOR_FALLS, MeteorFalls_1F_1R_Text_TabithaDefeat
	msgbox MeteorFalls_1F_1R_Text_TabithaTooLate, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_METEOR_FALLS_TABITHA, MeteorFalls_1F_1R_Movement_TabithaExit
	waitmovement 0
	removeobject LOCALID_METEOR_FALLS_TABITHA
	fadedefaultbgm
	setflag FLAG_HIDE_ROUTE_112_TEAM_MAGMA
	setflag FLAG_MET_ARCHIE_METEOR_FALLS
	setflag FLAG_HIDE_FALLARBOR_TOWN_BATTLE_TENT_SCOTT
	clearflag FLAG_HIDE_ROUTE_114_WALLY
	setvar VAR_METEOR_FALLS_STATE, 2
	releaseall
	end

@ From (14, 22): up to the ledge by the bridge, then east towards Route 114
MeteorFalls_1F_1R_Movement_MagmaExit:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

@ From the trigger at (6, 23) to (11, 22), facing Tabitha
MeteorFalls_1F_1R_Movement_PlayerApproach:
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

@ From (13, 22) to (12, 22), facing the player
MeteorFalls_1F_1R_Movement_TabithaApproach:
	delay_16
	delay_16
	delay_16
	delay_16
	walk_left
	step_end

@ From (12, 22): back past Cozmo, then the same way as the Grunt
MeteorFalls_1F_1R_Movement_TabithaExit:
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MeteorFalls_1F_1R_EventScript_ProfCozmo::
	lock
	faceplayer
	goto_if_set FLAG_MET_PROF_COZMO, MeteorFalls_1F_1R_EventScript_MetCozmo
	setflag FLAG_MET_PROF_COZMO
	msgbox MeteorFalls_1F_1R_Text_MeetProfCozmo, MSGBOX_DEFAULT
	release
	end

MeteorFalls_1F_1R_EventScript_MetCozmo::
	msgbox MeteorFalls_1F_1R_Text_WhatsTeamMagmaDoingAtMtChimney, MSGBOX_DEFAULT
	release
	end

MeteorFalls_1F_1R_Text_Grunt1Intro:
	.string "Hold it! TEAM MAGMA is working\n"
	.string "in this cave.\p"
	.string "Kids who wander in here get\n"
	.string "buried under the rocks!$"

MeteorFalls_1F_1R_Text_Grunt1Defeat:
	.string "Urgh…\n"
	.string "I was supposed to keep watch…$"

MeteorFalls_1F_1R_Text_Grunt1PostBattle:
	.string "Go ahead, then. The others up\n"
	.string "there won't be so easy.$"

MeteorFalls_1F_1R_Text_Grunt2Intro:
	.string "Our LEADER wants more land for\n"
	.string "people and POKéMON.\p"
	.string "And you're standing on\n"
	.string "it. Move!$"

MeteorFalls_1F_1R_Text_Grunt2Defeat:
	.string "Not fair!\n"
	.string "My POKéMON are tougher than this!$"

MeteorFalls_1F_1R_Text_Grunt2PostBattle:
	.string "The land is everything.\n"
	.string "You'll understand one day.$"

MeteorFalls_1F_1R_Text_Grunt3Intro:
	.string "So you beat the two below?\p"
	.string "You won't reach the PROFESSOR.\n"
	.string "TEAM MAGMA needs him!$"

MeteorFalls_1F_1R_Text_Grunt3Defeat:
	.string "Tch!\n"
	.string "Who is this kid?$"

MeteorFalls_1F_1R_Text_Grunt3PostBattle:
	.string "You're too late anyway.\n"
	.string "We got what we came for.$"

MeteorFalls_1F_1R_Text_GruntMeteoriteIsOurs:
	.string "ADMIN TABITHA!\n"
	.string "The METEORITE is ours!\p"
	.string "The PROFESSOR led us right to it.\n"
	.string "Hehehe!$"

MeteorFalls_1F_1R_Text_TabithaWithThisMeteorite:
	.string "TABITHA: Hehehe!\p"
	.string "With this METEORITE, that thing in\n"
	.string "MT. CHIMNEY will…$"

MeteorFalls_1F_1R_Text_GruntKidGotPast:
	.string "Huh? A kid got past our guards!$"

MeteorFalls_1F_1R_Text_TabithaTakeTheMeteorite:
	.string "TABITHA: Hehehe… So you're the one\n"
	.string "who beat our GRUNTS.\p"
	.string "You! Take the METEORITE to\n"
	.string "MT. CHIMNEY at once.\p"
	.string "I'll deal with this kid myself!$"

MeteorFalls_1F_1R_Text_GruntYesSir:
	.string "Yes, sir!$"

MeteorFalls_1F_1R_Text_TabithaIntro:
	.string "TABITHA: TEAM MAGMA will expand the\n"
	.string "land for people and POKéMON.\p"
	.string "A kid like you won't stand in the\n"
	.string "way of that! Hehehe!$"

MeteorFalls_1F_1R_Text_TabithaBackForMore:
	.string "TABITHA: Hehehe…\n"
	.string "Back for more, kid?$"

MeteorFalls_1F_1R_Text_TabithaDefeat:
	.string "Hehehe…\n"
	.string "Not bad, kid. Not bad at all.$"

MeteorFalls_1F_1R_Text_TabithaTooLate:
	.string "TABITHA: But it's too late.\p"
	.string "The METEORITE is already on its way\n"
	.string "to MT. CHIMNEY.\p"
	.string "There's nothing you can do to stop\n"
	.string "TEAM MAGMA now! Hehehe!$"

MeteorFalls_1F_1R_Text_MeetProfCozmo:
	.string "I… I'm COZMO…\n"
	.string "I'm a PROFESSOR…\p"
	.string "TEAM MAGMA asked me to guide them\n"
	.string "to METEOR FALLS…\p"
	.string "But they tricked me.\n"
	.string "They even took my METEORITE away…\p"
	.string "What are they going to do with that\n"
	.string "METEORITE at MT. CHIMNEY?$"

MeteorFalls_1F_1R_Text_WhatsTeamMagmaDoingAtMtChimney:
	.string "PROF. COZMO: But that TEAM MAGMA…\p"
	.string "What are they going to do with that\n"
	.string "METEORITE at MT. CHIMNEY?$"
