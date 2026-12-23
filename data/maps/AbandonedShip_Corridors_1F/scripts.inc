AbandonedShip_Corridors_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AbandonedShip_Corridors_1F_OnTransition
	.byte 0

AbandonedShip_Corridors_1F_OnTransition:
	call_if_unset FLAG_HIDE_ABANDONED_SHIP_TEAM_AQUA, AbandonedShip_EventScript_HideVisitors
	end

@ The ship's visitors only come once Team Aqua has left. Shared by the ship's maps.
AbandonedShip_EventScript_HideVisitors::
	setflag FLAG_TEMP_2
	return

AbandonedShip_Corridors_1F_EventScript_Youngster::
	msgbox AbandonedShip_Corridors_1F_Text_IsntItFunHere, MSGBOX_NPC
	end

AbandonedShip_Corridors_1F_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_ABANDONED_SHIP_1, AbandonedShip_Corridors_1F_Text_Grunt1Intro, AbandonedShip_Corridors_1F_Text_Grunt1Defeat
	msgbox AbandonedShip_Corridors_1F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

AbandonedShip_Corridors_1F_Text_IsntItFunHere:
	.string "Isn't it fun here?\n"
	.string "I get excited just being here!$"

AbandonedShip_Corridors_1F_Text_Grunt1Intro:
	.string "Halt! This ship belongs to\n"
	.string "TEAM AQUA now!$"

AbandonedShip_Corridors_1F_Text_Grunt1Defeat:
	.string "Glub…\n"
	.string "How embarrassing!$"

AbandonedShip_Corridors_1F_Text_Grunt1PostBattle:
	.string "Our HIDEOUT is right next door.\n"
	.string "It would be a waste not to search\l"
	.string "this old wreck.$"
