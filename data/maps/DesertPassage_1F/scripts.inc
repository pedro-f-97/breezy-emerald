DesertPassage_1F_MapScripts::
	.byte 0

@ Breezy Emerald: the Granite Cave Hiker, moved to the entrance of this dark cave
DesertPassage_1F_EventScript_FlashHiker::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_FLASH, DesertPassage_1F_EventScript_ReceivedFlash
	msgbox DesertPassage_1F_Text_GetsDarkAheadHereYouGo, MSGBOX_DEFAULT
	giveitem ITEM_TM_FLASH
	setflag FLAG_RECEIVED_HM_FLASH
	msgbox DesertPassage_1F_Text_ExplainFlash, MSGBOX_DEFAULT
	release
	end

DesertPassage_1F_EventScript_ReceivedFlash::
	msgbox DesertPassage_1F_Text_ExplainFlash, MSGBOX_DEFAULT
	release
	end

DesertPassage_1F_Text_GetsDarkAheadHereYouGo:
	.string "Hey, you.\n"
	.string "It gets awfully dark ahead.\l"
	.string "It'll be tough trying to explore.\p"
	.string "Without light, you could easily get\n"
	.string "lost in here.\p"
	.string "Well, for us HIKERS, helping out those\n"
	.string "that we meet is our motto.\p"
	.string "Here you go, I'll pass this on to you.$"

DesertPassage_1F_Text_ExplainFlash:
	.string "Teach that move FLASH to\n"
	.string "a POKéMON and use it.\p"
	.string "It lights up even the inky darkness\n"
	.string "of caves.\p"
	.string "You don't need any GYM BADGE to\n"
	.string "use it, either.$"

DesertPassage_1F_EventScript_Arlo::
	trainerbattle_single TRAINER_ARLO, DesertPassage_1F_Text_ArloIntro, DesertPassage_1F_Text_ArloDefeat
	msgbox DesertPassage_1F_Text_ArloPostBattle, MSGBOX_AUTOCLOSE
	end

DesertPassage_1F_EventScript_Leon::
	trainerbattle_single TRAINER_LEON, DesertPassage_1F_Text_LeonIntro, DesertPassage_1F_Text_LeonDefeat
	msgbox DesertPassage_1F_Text_LeonPostBattle, MSGBOX_AUTOCLOSE
	end

DesertPassage_1F_Text_ArloIntro:
	.string "I've been exploring caves since I\nwas a kid, and my POKéMON are\ptough as rocks!$"

DesertPassage_1F_Text_ArloDefeat:
	.string "Ugh! You hiked right over me!$"

DesertPassage_1F_Text_ArloPostBattle:
	.string "Mountains are great, but caves\nare even better!$"

DesertPassage_1F_Text_LeonIntro:
	.string "I search old ruins and tunnels for\nthings buried long ago.\pMy POKéMON dig them up for me!$"

DesertPassage_1F_Text_LeonDefeat:
	.string "Dust to dust… I lost.$"

DesertPassage_1F_Text_LeonPostBattle:
	.string "Ruins hide a lot of secrets.\nI'll find more of them!$"
