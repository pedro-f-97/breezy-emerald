DesertPassage_B1F_MapScripts::
	.byte 0

DesertPassage_B1F_EventScript_Marcus::
	trainerbattle_single TRAINER_MARCUS, DesertPassage_B1F_Text_MarcusIntro, DesertPassage_B1F_Text_MarcusDefeat
	msgbox DesertPassage_B1F_Text_MarcusPostBattle, MSGBOX_AUTOCLOSE
	end

DesertPassage_B1F_EventScript_Oswald::
	trainerbattle_single TRAINER_OSWALD, DesertPassage_B1F_Text_OswaldIntro, DesertPassage_B1F_Text_OswaldDefeat
	msgbox DesertPassage_B1F_Text_OswaldPostBattle, MSGBOX_AUTOCLOSE
	end

DesertPassage_B1F_Text_MarcusIntro:
	.string "Rare POKéMON live in the dark!\nWant to see my collection?$"

DesertPassage_B1F_Text_MarcusDefeat:
	.string "My precious collection…!$"

DesertPassage_B1F_Text_MarcusPostBattle:
	.string "I keep coming down here for\nrare POKéMON.\pThe gorge past this cave is even\nbetter for it.$"

DesertPassage_B1F_Text_OswaldIntro:
	.string "I have walked this passage to the\ngorge and back many times.\pLet's see if you can handle it!$"

DesertPassage_B1F_Text_OswaldDefeat:
	.string "Well fought. You've earned the\nway through!$"

DesertPassage_B1F_Text_OswaldPostBattle:
	.string "Past here, a gorge leads to the\nnorth of ROUTE 119.\pFORTREE CITY lies beyond it.\nThe path is rough, so be ready.$"
