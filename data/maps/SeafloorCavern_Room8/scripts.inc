SeafloorCavern_Room8_MapScripts::
	.byte 0

SeafloorCavern_Room8_EventScript_Grunt8::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_8, SeafloorCavern_Room8_Text_Grunt8Intro, SeafloorCavern_Room8_Text_Grunt8Defeat
	msgbox SeafloorCavern_Room8_Text_Grunt8PostBattle, MSGBOX_AUTOCLOSE
	end

SeafloorCavern_Room8_Text_Grunt8Intro:
	.string "This is as far as you go!\n"
	.string "Nobody disturbs our BOSS!$"

SeafloorCavern_Room8_Text_Grunt8Defeat:
	.string "BOSS… I couldn't stop the kid!$"

SeafloorCavern_Room8_Text_Grunt8PostBattle:
	.string "Those boulders won't move by\n"
	.string "themselves.\p"
	.string "Good luck, kid!$"
