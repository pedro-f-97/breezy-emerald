DesertCanyon_MapScripts::
	.byte 0

DesertCanyon_EventScript_Deacon::
	trainerbattle_single TRAINER_DEACON, DesertCanyon_Text_DeaconIntro, DesertCanyon_Text_DeaconDefeat
	msgbox DesertCanyon_Text_DeaconPostBattle, MSGBOX_AUTOCLOSE
	end

DesertCanyon_EventScript_Fleur::
	trainerbattle_single TRAINER_FLEUR, DesertCanyon_Text_FleurIntro, DesertCanyon_Text_FleurDefeat
	msgbox DesertCanyon_Text_FleurPostBattle, MSGBOX_AUTOCLOSE
	end

DesertCanyon_EventScript_Royce::
	trainerbattle_single TRAINER_ROYCE, DesertCanyon_Text_RoyceIntro, DesertCanyon_Text_RoyceDefeat
	msgbox DesertCanyon_Text_RoycePostBattle, MSGBOX_AUTOCLOSE
	end

DesertCanyon_EventScript_Tetsuo::
	trainerbattle_single TRAINER_TETSUO, DesertCanyon_Text_TetsuoIntro, DesertCanyon_Text_TetsuoDefeat
	msgbox DesertCanyon_Text_TetsuoPostBattle, MSGBOX_AUTOCLOSE
	end

DesertCanyon_EventScript_Corvin::
	trainerbattle_single TRAINER_CORVIN, DesertCanyon_Text_CorvinIntro, DesertCanyon_Text_CorvinDefeat
	msgbox DesertCanyon_Text_CorvinPostBattle, MSGBOX_AUTOCLOSE
	end

DesertCanyon_EventScript_RestSign::
	msgbox DesertCanyon_Text_RestSign, MSGBOX_SIGN
	end

DesertCanyon_Text_DeaconIntro:
	.string "I dug these beauties out of the\ndesert sand. Care for a closer look?$"

DesertCanyon_Text_DeaconDefeat:
	.string "Back to the dust we go…$"

DesertCanyon_Text_DeaconPostBattle:
	.string "Ruins, fossils, old bones…\nThe desert hides more than it shows.$"

DesertCanyon_Text_FleurIntro:
	.string "My POKéMON slept so well at the inn!\nThey're full of energy!$"

DesertCanyon_Text_FleurDefeat:
	.string "Aw, now they need another nap.$"

DesertCanyon_Text_FleurPostBattle:
	.string "A warm bed and a good meal.\nThat's how you raise happy POKéMON.$"

DesertCanyon_Text_RoyceIntro:
	.string "These canyon walls were carved over\nages. My POKéMON are just as hard!$"

DesertCanyon_Text_RoyceDefeat:
	.string "My rocks crumbled…$"

DesertCanyon_Text_RoycePostBattle:
	.string "Watch your step. The canyon floor\nis full of loose stones.$"

DesertCanyon_Text_TetsuoIntro:
	.string "I train alone in this canyon.\nIts silence sharpens the mind!$"

DesertCanyon_Text_TetsuoDefeat:
	.string "My focus slipped…$"

DesertCanyon_Text_TetsuoPostBattle:
	.string "The echo of every punch keeps\nme humble.$"

DesertCanyon_Text_CorvinIntro:
	.string "The winds in this canyon are perfect\nfor my birds.\pThey'll strike before you can blink!$"

DesertCanyon_Text_CorvinDefeat:
	.string "Grounded… You flew past us.$"

DesertCanyon_Text_CorvinPostBattle:
	.string "From up there my birds can see\nFORTREE's treetops.$"

DesertCanyon_Text_RestSign:
	.string "HIKER'S REST\n“Warm beds for weary travelers!”$"
