SeafloorCavern_Room2_MapScripts::
	.byte 0

SeafloorCavern_Room2_EventScript_Grunt7::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_7, SeafloorCavern_Room2_Text_Grunt7Intro, SeafloorCavern_Room2_Text_Grunt7Defeat
	msgbox SeafloorCavern_Room2_Text_Grunt7PostBattle, MSGBOX_AUTOCLOSE
	end

SeafloorCavern_Room2_Text_Grunt7Intro:
	.string "Do you feel the ground shaking?\n"
	.string "KYOGRE is somewhere below us!$"

SeafloorCavern_Room2_Text_Grunt7Defeat:
	.string "Now I'm the one shaking…$"

SeafloorCavern_Room2_Text_Grunt7PostBattle:
	.string "When KYOGRE wakes up, I don't want\n"
	.string "to be anywhere near it…$"
