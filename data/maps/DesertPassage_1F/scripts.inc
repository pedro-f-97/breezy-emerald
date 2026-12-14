DesertPassage_1F_MapScripts::
	.byte 0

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
