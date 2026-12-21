MagmaHideout_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MagmaHideout_1F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MagmaHideout_1F_OnFrame
	.byte 0

MagmaHideout_1F_OnTransition:
	setvar VAR_JAGGED_PASS_ASH_WEATHER, 0
	end

MagmaHideout_1F_OnFrame:
	map_script_2 VAR_MAGMA_HIDEOUT_STATE, 2, MagmaHideout_1F_EventScript_LeavingGruntScene
	.2byte 0

@ Breezy Emerald: after the Groudon scene a Grunt waits in the entrance
@ corridor (10, 28). Coming in from Jagged Pass (10, 34) he walks down, talks
@ and leaves; coming in another way he stays there and leaves once talked to.
MagmaHideout_1F_EventScript_LeavingGruntScene::
	setvar VAR_MAGMA_HIDEOUT_STATE, 3
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_ne VAR_0x8008, 10, MagmaHideout_1F_EventScript_LeavingGruntSceneEnd
	goto_if_ne VAR_0x8009, 34, MagmaHideout_1F_EventScript_LeavingGruntSceneEnd
	lockall
	applymovement LOCALID_MAGMA_HIDEOUT_1F_LEAVING_GRUNT, MagmaHideout_1F_Movement_LeavingGruntApproach
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox MagmaHideout_1F_Text_LeavingGrunt, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAGMA_HIDEOUT_1F_LEAVING_GRUNT, MagmaHideout_1F_Movement_LeavingGruntExit
	waitmovement 0
	removeobject LOCALID_MAGMA_HIDEOUT_1F_LEAVING_GRUNT
	releaseall
	end

MagmaHideout_1F_EventScript_LeavingGruntSceneEnd::
	end

MagmaHideout_1F_EventScript_LeavingGrunt::
	lock
	faceplayer
	msgbox MagmaHideout_1F_Text_LeavingGrunt, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MAGMA_HIDEOUT_1F_LEAVING_GRUNT
	fadescreen FADE_FROM_BLACK
	release
	end

MagmaHideout_1F_Movement_LeavingGruntApproach:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MagmaHideout_1F_Movement_LeavingGruntExit:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

MagmaHideout_1F_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_1, MagmaHideout_1F_Text_Grunt1Intro, MagmaHideout_1F_Text_Grunt1Defeat
	msgbox MagmaHideout_1F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_1F_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_2, MagmaHideout_1F_Text_Grunt2Intro, MagmaHideout_1F_Text_Grunt2Defeat
	msgbox MagmaHideout_1F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_1F_Text_Grunt1Intro:
	.string "When TEAM MAGMA has roll call, we get\n"
	.string "important guarding assignments in\l"
	.string "the order that we line up.\p"
	.string "That's why I'm stuck off in this corner.\n"
	.string "I'm always late to roll call!$"

MagmaHideout_1F_Text_Grunt1Defeat:
	.string "I'm always late for training sessions,\n"
	.string "too!\p"
	.string "I hate to say it, but I'm wimpy…$"

MagmaHideout_1F_Text_Grunt1PostBattle:
	.string "Okay, I'll try to put a little more\n"
	.string "effort into things from now on…$"

MagmaHideout_1F_Text_Grunt2Intro:
	.string "Our leader told us to dig into\n"
	.string "MT. CHIMNEY, so we dug and dug.\p"
	.string "And in the course of digging, we came\n"
	.string "across something that blew our minds!\p"
	.string "What did we find?\p"
	.string "Fuhahaha!\n"
	.string "I'll tell you if you beat me!$"

MagmaHideout_1F_Text_Grunt2Defeat:
	.string "Arrgh!\n"
	.string "Taken down!$"

MagmaHideout_1F_Text_Grunt2PostBattle:
	.string "I won't tell you after all.\n"
	.string "You'll find out when you get there!\p"
	.string "It'd be better if you saved surprises\n"
	.string "to the end, don't you think?$"

MagmaHideout_1F_Text_LeavingGrunt:
	.string "Oh, it's you…\p"
	.string "TEAM MAGMA doesn't need this\n"
	.string "hideout anymore.\p"
	.string "With GROUDON on our side, we're off\n"
	.string "to fulfill our grand objective\l"
	.string "at last! Fwahaha!$"
