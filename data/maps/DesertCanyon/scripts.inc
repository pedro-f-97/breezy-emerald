DesertCanyon_MapScripts::
	.byte 0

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
