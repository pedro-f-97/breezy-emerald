FieryPath_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, FieryPath_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, FieryPath_OnTransition
	.byte 0

@ Breezy Emerald: Team Magma's drilling machine blocks the way north until the Mt. Chimney event
FieryPath_OnLoad:
	call_if_set FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, FieryPath_EventScript_RemoveDrill
	end

FieryPath_EventScript_RemoveDrill::
	setmetatile 18, 10, METATILE_Lavaridge_CaveFloor, FALSE
	setmetatile 19, 10, METATILE_Lavaridge_CaveFloor, FALSE
	setmetatile 18, 11, METATILE_Lavaridge_CaveFloor, FALSE
	setmetatile 19, 11, METATILE_Lavaridge_CaveFloor, FALSE
	return

FieryPath_OnTransition:
	call_if_unset FLAG_LANDMARK_FIERY_PATH, FieryPath_EventScript_MoveScottToFallarbor
	setflag FLAG_LANDMARK_FIERY_PATH
	end

FieryPath_EventScript_MoveScottToFallarbor::
	setflag FLAG_HIDE_VERDANTURF_TOWN_SCOTT
	clearflag FLAG_HIDE_FALLARBOR_TOWN_BATTLE_TENT_SCOTT
	return

FieryPath_EventScript_MagmaGrunt::
	msgbox FieryPath_Text_MagmaIsDiggingHere, MSGBOX_NPC
	end

FieryPath_Text_MagmaIsDiggingHere:
	.string "Hey! TEAM MAGMA is digging here.\n"
	.string "Nobody gets through, kid!$"
