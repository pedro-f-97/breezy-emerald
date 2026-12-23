AbandonedShip_Rooms_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AbandonedShip_Rooms_1F_OnTransition
	.byte 0

AbandonedShip_Rooms_1F_OnTransition:
	call_if_unset FLAG_HIDE_ABANDONED_SHIP_TEAM_AQUA, AbandonedShip_EventScript_HideVisitors
	end

AbandonedShip_Rooms_1F_EventScript_Gentleman::
	msgbox AbandonedShip_Rooms_1F_Text_TakingALookAround, MSGBOX_NPC
	end

AbandonedShip_Rooms_1F_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_ABANDONED_SHIP_2, AbandonedShip_Rooms_1F_Text_Grunt2Intro, AbandonedShip_Rooms_1F_Text_Grunt2Defeat
	msgbox AbandonedShip_Rooms_1F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

AbandonedShip_Rooms_1F_Text_TakingALookAround:
	.string "Ships of this sort are rare, so I'm\n"
	.string "taking a look around.\p"
	.string "Hmhm…\n"
	.string "There appear to be other cabins…$"

AbandonedShip_Rooms_1F_Text_Grunt2Intro:
	.string "I've gone through every cabin, and\n"
	.string "all I found was dust.\p"
	.string "You'll do to cheer me up!$"

AbandonedShip_Rooms_1F_Text_Grunt2Defeat:
	.string "Not my day at all…$"

AbandonedShip_Rooms_1F_Text_Grunt2PostBattle:
	.string "The BOSS wants the BLUE ORB, and\n"
	.string "MATT is sure it's on this ship.$"
