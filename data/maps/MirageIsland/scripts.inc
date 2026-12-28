MirageIsland_MapScripts::
	.byte 0

MirageIsland_EventScript_Sierra::
	trainerbattle_single TRAINER_SIERRA, MirageIsland_Text_SierraIntro, MirageIsland_Text_SierraDefeat
	msgbox MirageIsland_Text_SierraPostBattle, MSGBOX_AUTOCLOSE
	end
