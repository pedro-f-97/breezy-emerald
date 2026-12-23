AbandonedShip_Rooms2_1F_MapScripts::
	.byte 0

AbandonedShip_Rooms2_1F_EventScript_Grunt3::
	trainerbattle_single TRAINER_GRUNT_ABANDONED_SHIP_3, AbandonedShip_Rooms2_1F_Text_Grunt3Intro, AbandonedShip_Rooms2_1F_Text_Grunt3Defeat
	msgbox AbandonedShip_Rooms2_1F_Text_Grunt3PostBattle, MSGBOX_AUTOCLOSE
	end

AbandonedShip_Rooms2_1F_EventScript_Grunt4::
	trainerbattle_single TRAINER_GRUNT_ABANDONED_SHIP_4, AbandonedShip_Rooms2_1F_Text_Grunt4Intro, AbandonedShip_Rooms2_1F_Text_Grunt4Defeat
	msgbox AbandonedShip_Rooms2_1F_Text_Grunt4PostBattle, MSGBOX_AUTOCLOSE
	end

AbandonedShip_Rooms2_1F_Text_Grunt3Intro:
	.string "Hands off!\n"
	.string "We searched this room first!$"

AbandonedShip_Rooms2_1F_Text_Grunt3Defeat:
	.string "I should have kept searching…$"

AbandonedShip_Rooms2_1F_Text_Grunt3PostBattle:
	.string "Old ships always hide treasure.\n"
	.string "Don't they?$"

AbandonedShip_Rooms2_1F_Text_Grunt4Intro:
	.string "A kid? In here?\n"
	.string "MATT won't like this!$"

AbandonedShip_Rooms2_1F_Text_Grunt4Defeat:
	.string "He really won't like this…$"

AbandonedShip_Rooms2_1F_Text_Grunt4PostBattle:
	.string "A JELLICENT glared at me before it\n"
	.string "fled out to sea.\p"
	.string "I still get the shivers…$"
