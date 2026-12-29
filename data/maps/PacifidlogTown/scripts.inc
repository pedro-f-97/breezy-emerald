PacifidlogTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PacifidlogTown_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, PacifidlogTown_OnResume
	.byte 0

PacifidlogTown_OnTransition:
	setflag FLAG_VISITED_PACIFIDLOG_TOWN
	end

PacifidlogTown_OnResume:
	setstepcallback STEP_CB_PACIFIDLOG_BRIDGE
	end

PacifidlogTown_EventScript_NinjaBoy::
	msgbox PacifidlogTown_Text_NeatHousesOnWater, MSGBOX_NPC
	end

PacifidlogTown_EventScript_Girl::
	msgbox PacifidlogTown_Text_LongWayToSlateport, MSGBOX_NPC
	end

PacifidlogTown_EventScript_Fisherman::
	msgbox PacifidlogTown_Text_SkyPillarTooScary, MSGBOX_NPC
	end

PacifidlogTown_EventScript_TownSign::
	msgbox PacifidlogTown_Text_TownSign, MSGBOX_SIGN
	end

PacifidlogTown_Text_LongWayToSlateport:
	.string "SLATEPORT is a long way west of here,\n"
	.string "with nothing but sea in between.\p"
	.string "If you're going to SURF there, let\n"
	.string "your POKéMON rest here first.$"

PacifidlogTown_Text_NeatHousesOnWater:
	.string "See, isn't it neat?\n"
	.string "These houses are on water!\p"
	.string "I was born here!$"

PacifidlogTown_Text_SkyPillarTooScary:
	.string "The SKY PILLAR?\p"
	.string "…Oh, you must mean that tall, tall\n"
	.string "tower a little further out.\p"
	.string "If you asked me, I wouldn't climb it.\n"
	.string "It's too scary to get up that high.\p"
	.string "Life at sea level in PACIFIDLOG,\n"
	.string "that suits me fine.$"

PacifidlogTown_Text_TownSign:
	.string "PACIFIDLOG TOWN\p"
	.string "“Where the morning sun smiles upon\n"
	.string "the waters.”$"

@ Breezy Emerald: a mad scientist on the north-west platform gives TM64
@ Explosion once
PacifidlogTown_EventScript_MadScientist::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_TM_EXPLOSION, PacifidlogTown_EventScript_MadScientistAfter
	msgbox PacifidlogTown_Text_MadScientistIntro, MSGBOX_DEFAULT
	giveitem ITEM_TM_EXPLOSION
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_EXPLOSION
	msgbox PacifidlogTown_Text_MadScientistExplain, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_EventScript_MadScientistAfter::
	msgbox PacifidlogTown_Text_MadScientistAfter, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_Text_MadScientistIntro:
	.string "Stand back! No, closer! No, back!\p"
	.string "I've been studying explosions for\n"
	.string "twenty years.\p"
	.string "I've lost nine laboratories and\n"
	.string "both of my eyebrows!\p"
	.string "That's why I moved to a town made\n"
	.string "of rafts. What could go wrong?\p"
	.string "Here, take my life's work before\n"
	.string "the neighbors take it from me!$"

PacifidlogTown_Text_MadScientistExplain:
	.string "That's EXPLOSION! The POKéMON\n"
	.string "gives it absolutely everything.\p"
	.string "And then it faints. Science has\n"
	.string "not solved that part yet.\p"
	.string "Please don't test it on my floor.\n"
	.string "It's the only floor I have left!$"

PacifidlogTown_Text_MadScientistAfter:
	.string "Did you hear a BOOM just now?\p"
	.string "No? Good.\n"
	.string "Neither did I. Officially.$"
