NewMauville_Entrance_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, NewMauville_Entrance_OnTransition
	.byte 0

NewMauville_Entrance_OnTransition:
	setflag FLAG_LANDMARK_NEW_MAUVILLE
	call_if_defeated TRAINER_GRUNT_NEW_MAUVILLE_1, NewMauville_Entrance_EventScript_MoveGruntAside
	end

@ Breezy Emerald: once beaten, the Grunt no longer stands in front of the door.
NewMauville_Entrance_EventScript_MoveGruntAside::
	setobjectxyperm LOCALID_NEW_MAUVILLE_GRUNT_1, 5, 2
	return

NewMauville_Entrance_EventScript_Grunt::
	trainerbattle_single TRAINER_GRUNT_NEW_MAUVILLE_1, NewMauville_Entrance_Text_GruntIntro, NewMauville_Entrance_Text_GruntDefeat
	msgbox NewMauville_Entrance_Text_GruntPostBattle, MSGBOX_AUTOCLOSE
	end

NewMauville_Entrance_Text_GruntIntro:
	.string "Stop right there! NEW MAUVILLE is\n"
	.string "TEAM MAGMA's now.\p"
	.string "The door was already open for us.\n"
	.string "Nobody gets past me!$"

NewMauville_Entrance_Text_GruntDefeat:
	.string "Gwaah! You're no ordinary kid!$"

NewMauville_Entrance_Text_GruntPostBattle:
	.string "We're staying until we find every\n"
	.string "last note this place has on the\l"
	.string "RED ORB.\p"
	.string "Go on in. The others won't be as\n"
	.string "nice as I was.$"
