AbandonedShip_Rooms_B1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AbandonedShip_Rooms_B1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, AbandonedShip_Rooms_B1F_OnResume
	.byte 0

AbandonedShip_Rooms_B1F_OnTransition:
	call_if_unset FLAG_HIDE_ABANDONED_SHIP_TEAM_AQUA, AbandonedShip_EventScript_HideVisitors
	call_if_set FLAG_HIDE_ABANDONED_SHIP_TEAM_AQUA, AbandonedShip_Rooms_B1F_EventScript_DisableMattTriggers
	end

AbandonedShip_Rooms_B1F_OnResume:
	setdivewarp MAP_ABANDONED_SHIP_UNDERWATER2, 17, 4
	end

AbandonedShip_Rooms_B1F_EventScript_FatMan::
	msgbox AbandonedShip_Rooms_B1F_Text_GettingQueasy, MSGBOX_NPC
	end

AbandonedShip_Rooms_B1F_EventScript_DisableMattTriggers::
	setvar VAR_TEMP_1, 1
	return

@ Matt and a Grunt take the Blue Orb from the flooded cabin. The triggers across the
@ cabin bring the player in front of Matt; after a loss the scene plays again.
AbandonedShip_Rooms_B1F_EventScript_MattTrigger0::
	lockall
	applymovement LOCALID_PLAYER, AbandonedShip_Rooms_B1F_Movement_PlayerToMatt0
	waitmovement 0
	goto AbandonedShip_Rooms_B1F_EventScript_MattScene

AbandonedShip_Rooms_B1F_EventScript_MattTrigger1::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	goto AbandonedShip_Rooms_B1F_EventScript_MattScene

AbandonedShip_Rooms_B1F_EventScript_MattTrigger2::
	lockall
	applymovement LOCALID_PLAYER, AbandonedShip_Rooms_B1F_Movement_PlayerToMatt2
	waitmovement 0
	goto AbandonedShip_Rooms_B1F_EventScript_MattScene

AbandonedShip_Rooms_B1F_EventScript_MattTrigger3::
	lockall
	applymovement LOCALID_PLAYER, AbandonedShip_Rooms_B1F_Movement_PlayerToMatt3
	waitmovement 0
	goto AbandonedShip_Rooms_B1F_EventScript_MattScene

AbandonedShip_Rooms_B1F_EventScript_MattTrigger4::
	lockall
	applymovement LOCALID_PLAYER, AbandonedShip_Rooms_B1F_Movement_PlayerToMatt4
	waitmovement 0
	goto AbandonedShip_Rooms_B1F_EventScript_MattScene

AbandonedShip_Rooms_B1F_EventScript_MattScene::
	msgbox AbandonedShip_Rooms_B1F_Text_GruntGotIt, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ABANDONED_SHIP_MATT, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox AbandonedShip_Rooms_B1F_Text_MattBlueOrb, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_ABANDONED_SHIP_MATT, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_ABANDONED_SHIP_MATT, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_ABANDONED_SHIP_ORB_GRUNT, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox AbandonedShip_Rooms_B1F_Text_MattIKnowYou, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_MATT_ABANDONED_SHIP, AbandonedShip_Rooms_B1F_Text_MattDefeat
	msgbox AbandonedShip_Rooms_B1F_Text_MattWeHaveTheOrb, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	playse SE_EXIT
	removeobject LOCALID_ABANDONED_SHIP_MATT
	removeobject LOCALID_ABANDONED_SHIP_ORB_GRUNT
	setflag FLAG_HIDE_ABANDONED_SHIP_TEAM_AQUA
	setvar VAR_TEMP_1, 1
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

AbandonedShip_Rooms_B1F_Movement_PlayerToMatt0:
	walk_right
	face_down
	step_end

AbandonedShip_Rooms_B1F_Movement_PlayerToMatt2:
	walk_left
	face_down
	step_end

AbandonedShip_Rooms_B1F_Movement_PlayerToMatt3:
	walk_left
	walk_left
	face_down
	step_end

AbandonedShip_Rooms_B1F_Movement_PlayerToMatt4:
	walk_left
	walk_left
	walk_left
	face_down
	step_end

AbandonedShip_Rooms_B1F_Text_GettingQueasy:
	.string "Urrrrppp…\p"
	.string "I'm getting queasy just being aboard\n"
	.string "this ship…\p"
	.string "It's not even moving, but…$"

AbandonedShip_Rooms_B1F_Text_GruntGotIt:
	.string "GRUNT: MATT, I've got it!\n"
	.string "It was lying in the water, just\l"
	.string "like you said!$"

AbandonedShip_Rooms_B1F_Text_MattBlueOrb:
	.string "MATT: Hoo-hah!\n"
	.string "The BLUE ORB! At last!\p"
	.string "All those FRILLISH and JELLICENT\n"
	.string "were nesting right on top of it.$"

AbandonedShip_Rooms_B1F_Text_MattIKnowYou:
	.string "MATT: Hm? I know you!\n"
	.string "You're the kid from the woods!\p"
	.string "NORMAN got in my way back then,\n"
	.string "but there's no GYM LEADER here!\p"
	.string "Hoo-hah!\n"
	.string "Now you're all mine!$"

AbandonedShip_Rooms_B1F_Text_MattDefeat:
	.string "MATT: Hoo-hah…\n"
	.string "Now I see why SHELLY lost!$"

AbandonedShip_Rooms_B1F_Text_MattWeHaveTheOrb:
	.string "MATT: You won the battle, kid.\n"
	.string "But we have the BLUE ORB!\p"
	.string "With this, even KYOGRE will have to\n"
	.string "obey our BOSS!\p"
	.string "Forget the rest of this wreck!\n"
	.string "TEAM AQUA, we're leaving!$"
