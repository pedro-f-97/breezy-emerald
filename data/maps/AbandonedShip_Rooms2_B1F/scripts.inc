AbandonedShip_Rooms2_B1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AbandonedShip_Rooms2_B1F_OnTransition
	.byte 0

AbandonedShip_Rooms2_B1F_OnTransition:
	call_if_unset FLAG_HIDE_ABANDONED_SHIP_TEAM_AQUA, AbandonedShip_EventScript_HideVisitors
	end

AbandonedShip_Rooms2_B1F_EventScript_Camper::
	msgbox AbandonedShip_Rooms2_B1F_Text_PerfectPlaceToGoExploring, MSGBOX_NPC
	end

AbandonedShip_Rooms2_B1F_Text_PerfectPlaceToGoExploring:
	.string "This is a perfect place to go exploring!\n"
	.string "It's exciting here!\p"
	.string "I bet there're amazing treasures on\n"
	.string "board.$"
