DewfordTown_Mart_MapScripts::
	.byte 0

DewfordTown_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart DewfordTown_Mart_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
DewfordTown_Mart_Pokemart:
	breezy_mart_balls
	breezy_mart_items
	pokemartlistend

DewfordTown_Mart_EventScript_Sailor::
	msgbox DewfordTown_Mart_Text_StockUpBeforeSailing, MSGBOX_NPC
	end

DewfordTown_Mart_Text_StockUpBeforeSailing:
	.string "Out on the open sea, there's no shop\n"
	.string "around the corner.\p"
	.string "I always stock up on POTIONS here\n"
	.string "before I set sail from DEWFORD.$"
