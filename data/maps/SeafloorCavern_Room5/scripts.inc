SeafloorCavern_Room5_MapScripts::
	.byte 0

SeafloorCavern_Room5_EventScript_Grunt6::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_6, SeafloorCavern_Room5_Text_Grunt6Intro, SeafloorCavern_Room5_Text_Grunt6Defeat
	msgbox SeafloorCavern_Room5_Text_Grunt6PostBattle, MSGBOX_AUTOCLOSE
	end

SeafloorCavern_Room5_Text_Grunt6Intro:
	.string "I was told to watch this passage.\n"
	.string "Nobody said anything about a kid!$"

SeafloorCavern_Room5_Text_Grunt6Defeat:
	.string "Nobody said I'd lose, either!$"

SeafloorCavern_Room5_Text_Grunt6PostBattle:
	.string "Our BOSS went on ahead.\n"
	.string "He didn't even look back at us…$"
