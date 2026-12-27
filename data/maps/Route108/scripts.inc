Route108_MapScripts::
	.byte 0

Route108_EventScript_Matthew::
	trainerbattle_single TRAINER_MATTHEW, Route108_Text_MatthewIntro, Route108_Text_MatthewDefeated
	msgbox Route108_Text_MatthewPostBattle, MSGBOX_AUTOCLOSE
	end

Route108_EventScript_Carolina::
	trainerbattle_single TRAINER_CAROLINA, Route108_Text_CarolinaIntro, Route108_Text_CarolinaDefeated
	msgbox Route108_Text_CarolinaPostBattle, MSGBOX_AUTOCLOSE
	end

Route108_EventScript_Cory::
	trainerbattle_single TRAINER_CORY_1, Route108_Text_CoryIntro, Route108_Text_CoryDefeated, Route108_EventScript_CoryRegisterMatchCallAfterBattle
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route108_EventScript_CoryRematch
	msgbox Route108_Text_CoryPostBattle, MSGBOX_DEFAULT
	release
	end

Route108_EventScript_CoryRegisterMatchCallAfterBattle::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route108_Text_CoryRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_CORY_1
	release
	end

Route108_EventScript_CoryRematch::
	trainerbattle_rematch TRAINER_CORY_1, Route108_Text_CoryRematchIntro, Route108_Text_CoryRematchDefeated
	msgbox Route108_Text_CoryRematchPostBattle, MSGBOX_AUTOCLOSE
	end

@ Breezy Emerald: Frillish and Jellicent driven out of the Abandoned Ship attack
@ three Wailord, closing the route and the way to the Aqua Hideout until Matt is
@ beaten in the ship (FLAG_HIDE_ABANDONED_SHIP_TEAM_AQUA)
Route108_EventScript_Wailord::
	lock
	playmoncry SPECIES_WAILORD, CRY_MODE_NORMAL
	msgbox Route108_Text_Wailord, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Route108_EventScript_Frillish::
	lock
	playmoncry SPECIES_FRILLISH, CRY_MODE_NORMAL
	msgbox Route108_Text_FrillishJellicent, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Route108_EventScript_Jellicent::
	lock
	playmoncry SPECIES_JELLICENT, CRY_MODE_NORMAL
	msgbox Route108_Text_FrillishJellicent, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Route108_Text_Wailord:
	.string "WAILORD is surrounded!\n"
	.string "It can't move an inch…$"

Route108_Text_FrillishJellicent:
	.string "It's furious! It won't stop\n"
	.string "attacking the WAILORD!\p"
	.string "They must have been driven out of\n"
	.string "the old ship to the west…$"
