Desert_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, Desert_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, Desert_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, Desert_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Desert_OnFrame
	.byte 0

@ Breezy Emerald: the desert was split from Route 111 into its own map.
Desert_OnLoad:
	call_if_unset FLAG_REGI_DOORS_OPENED, Desert_EventScript_CloseDesertRuins
	call_if_eq VAR_MIRAGE_TOWER_STATE, 1, Desert_EventScript_ShowTemporaryMirageTower
	end

Desert_OnTransition:
	special SetMirageTowerVisibility
	call_if_unset FLAG_MIRAGE_TOWER_VISIBLE, Desert_EventScript_SetLayoutNoMirageTower
	call_if_eq VAR_MIRAGE_TOWER_STATE, 1, Desert_EventScript_SetFallingPlayerGfx
	call_if_eq VAR_MIRAGE_TOWER_STATE, 2, Desert_EventScript_SetMirageTowerGone
	end

Desert_EventScript_CloseDesertRuins::
	setmetatile 18, 51, METATILE_General_RockWall_RockBase, TRUE
	setmetatile 18, 52, METATILE_General_RockWall_SandBase, TRUE
	return

@ Show Mirage Tower just prior to disintegration. Mirage Tower is otherwise handled by the map layout
Desert_EventScript_ShowTemporaryMirageTower::
	setmetatile 7, 18, METATILE_Mauville_MirageTower_Tile0, FALSE
	setmetatile 8, 18, METATILE_Mauville_MirageTower_Tile1, FALSE
	setmetatile 9, 18, METATILE_Mauville_MirageTower_Tile2, FALSE
	setmetatile 7, 19, METATILE_Mauville_MirageTower_Tile3, FALSE
	setmetatile 8, 19, METATILE_Mauville_MirageTower_Tile4, FALSE
	setmetatile 9, 19, METATILE_Mauville_MirageTower_Tile5, FALSE
	setmetatile 7, 20, METATILE_Mauville_MirageTower_Tile6, FALSE
	setmetatile 8, 20, METATILE_Mauville_MirageTower_Tile7, FALSE
	setmetatile 9, 20, METATILE_Mauville_MirageTower_Tile8, FALSE
	setmetatile 7, 21, METATILE_Mauville_MirageTower_Tile9, FALSE
	setmetatile 8, 21, METATILE_Mauville_MirageTower_TileA, FALSE
	setmetatile 9, 21, METATILE_Mauville_MirageTower_TileB, FALSE
	setmetatile 7, 22, METATILE_Mauville_MirageTower_TileC, FALSE
	setmetatile 8, 22, METATILE_Mauville_MirageTower_TileD, FALSE
	setmetatile 9, 22, METATILE_Mauville_MirageTower_TileE, FALSE
	setmetatile 7, 23, METATILE_Mauville_MirageTower_TileF, FALSE
	setmetatile 8, 23, METATILE_Mauville_MirageTower_Tile10, FALSE
	setmetatile 9, 23, METATILE_Mauville_MirageTower_Tile11, FALSE
	return

Desert_EventScript_SetFallingPlayerGfx::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, Desert_EventScript_SetFallingPlayerGfxMale
	goto_if_eq VAR_RESULT, FEMALE, Desert_EventScript_SetFallingPlayerGfxFemale
	return

Desert_EventScript_SetFallingPlayerGfxMale::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL
	return

Desert_EventScript_SetFallingPlayerGfxFemale::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_RIVAL_MAY_NORMAL
	return

Desert_EventScript_SetLayoutNoMirageTower::
	setmaplayoutindex LAYOUT_DESERT_NO_MIRAGE_TOWER
	return

Desert_EventScript_SetMirageTowerGone::
	setvar VAR_MIRAGE_TOWER_STATE, 3
	return

Desert_OnWarp:
	map_script_2 VAR_MIRAGE_TOWER_STATE, 1, Desert_EventScript_HidePlayerForMirageTower
	.2byte 0

Desert_EventScript_HidePlayerForMirageTower::
	hideobjectat LOCALID_PLAYER, MAP_LITTLEROOT_TOWN
	end

Desert_OnFrame:
	map_script_2 VAR_MIRAGE_TOWER_STATE, 1, Desert_EventScript_MirageTowerDisappear
	.2byte 0

Desert_EventScript_MirageTowerDisappear::
	lockall
	special StartMirageTowerShake
	delay 24
	playse SE_FALL
	addobject LOCALID_DESERT_PLAYER_FALLING
	special StartPlayerDescendMirageTower
	showobjectat LOCALID_PLAYER, MAP_LITTLEROOT_TOWN
	removeobject LOCALID_DESERT_PLAYER_FALLING
	delay 16
	turnobject LOCALID_PLAYER, DIR_NORTH
	delay 16
	special StartMirageTowerDisintegration
	setvar VAR_MIRAGE_TOWER_STATE, 2
	releaseall
	end

@ Unused
Desert_Movement_PlayerFall::
	lock_anim
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

Desert_EventScript_Hiker::
	lock
	faceplayer
	goto_if_eq VAR_MIRAGE_TOWER_STATE, 3, Desert_EventScript_HikerMirageTowerGone
	goto_if_eq VAR_MIRAGE_TOWER_STATE, 2, Desert_EventScript_HikerMirageTowerDisintegrated
	goto_if_set FLAG_MIRAGE_TOWER_VISIBLE, Desert_EventScript_HikerMirageTowerVisible
	msgbox Desert_Text_ShouldBeMirageTowerAroundHere, MSGBOX_DEFAULT
	release
	end

Desert_EventScript_HikerMirageTowerGone::
	msgbox Desert_Text_MirageTowerHasntBeenSeenSince, MSGBOX_DEFAULT
	release
	end

Desert_EventScript_HikerMirageTowerDisintegrated::
	msgbox Desert_Text_ThatWasShockingSandRainedDown, MSGBOX_DEFAULT
	release
	end

Desert_EventScript_HikerMirageTowerVisible::
	msgbox Desert_Text_MirageTowerClearlyVisible, MSGBOX_DEFAULT
	release
	end

Desert_EventScript_Drew::
	trainerbattle_single TRAINER_DREW, Route111_Text_DrewIntro, Route111_Text_DrewDefeat
	msgbox Route111_Text_DrewPostBattle, MSGBOX_AUTOCLOSE
	end

Desert_EventScript_Heidi::
	trainerbattle_single TRAINER_HEIDI, Route111_Text_HeidiIntro, Route111_Text_HeidiDefeat
	msgbox Route111_Text_HeidiPostBattle, MSGBOX_AUTOCLOSE
	end

Desert_EventScript_Beau::
	trainerbattle_single TRAINER_BEAU, Route111_Text_BeauIntro, Route111_Text_BeauDefeat
	msgbox Route111_Text_BeauPostBattle, MSGBOX_AUTOCLOSE
	end

Desert_EventScript_Becky::
	trainerbattle_single TRAINER_BECKY, Route111_Text_BeckyIntro, Route111_Text_BeckyDefeat
	msgbox Route111_Text_BeckyPostBattle, MSGBOX_AUTOCLOSE
	end

Desert_EventScript_Dusty::
	trainerbattle_single TRAINER_DUSTY_1, Route111_Text_DustyIntro, Route111_Text_DustyDefeat, Desert_EventScript_RegisterDusty
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Desert_EventScript_RematchDusty
	msgbox Route111_Text_DustyPostBattle, MSGBOX_DEFAULT
	release
	end

Desert_EventScript_RegisterDusty::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route111_Text_DustyRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_DUSTY_1
	release
	end

Desert_EventScript_RematchDusty::
	trainerbattle_rematch TRAINER_DUSTY_1, Route111_Text_DustyRematchIntro, Route111_Text_DustyRematchDefeat
	msgbox Route111_Text_DustyPostRematch, MSGBOX_AUTOCLOSE
	end

Desert_EventScript_Celia::
	trainerbattle_single TRAINER_CELIA, Route111_Text_CeliaIntro, Route111_Text_CeliaDefeat
	msgbox Route111_Text_CeliaPostBattle, MSGBOX_AUTOCLOSE
	end

Desert_EventScript_Bryan::
	trainerbattle_single TRAINER_BRYAN, Route111_Text_BryanIntro, Route111_Text_BryanDefeat
	msgbox Route111_Text_BryanPostBattle, MSGBOX_AUTOCLOSE
	end

Desert_EventScript_Branden::
	trainerbattle_single TRAINER_BRANDEN, Route111_Text_BrandenIntro, Route111_Text_BrandenDefeat
	msgbox Route111_Text_BrandenPostBattle, MSGBOX_AUTOCLOSE
	end

Desert_Text_ShouldBeMirageTowerAroundHere:
	.string "There should be a tower made of sand\n"
	.string "around here somewhere.\p"
	.string "But for some reason, it can be seen\n"
	.string "sometimes, and sometimes not.\p"
	.string "That's why I call it the MIRAGE TOWER.$"

Desert_Text_MirageTowerClearlyVisible:
	.string "I see it!\n"
	.string "The tower of sand!\p"
	.string "The sand tower they called a mirage\n"
	.string "is clearly visible!\p"
	.string "But it looks so fragile…\n"
	.string "It could crumble away anytime…\p"
	.string "I want to go inside it, but I can't\n"
	.string "get my courage up for it…$"

Desert_Text_ThatWasShockingSandRainedDown:
	.string "Whoa…\n"
	.string "That was shocking.\p"
	.string "Sand rained down in chunks all of\n"
	.string "a sudden.\p"
	.string "What was it like inside?\n"
	.string "Were there sandy ghosts and such?$"

Desert_Text_MirageTowerHasntBeenSeenSince:
	.string "Since I spoke to you, the tower of sand\n"
	.string "hasn't been seen.\p"
	.string "Perhaps it really was\n"
	.string "the MIRAGE TOWER…$"
