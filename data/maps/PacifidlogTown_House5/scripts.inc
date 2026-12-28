PacifidlogTown_House5_MapScripts::
	.byte 0

PacifidlogTown_House5_EventScript_MirageIslandWatcher::
	lock
	faceplayer
	msgbox PacifidlogTown_House5_Text_MirageIslandWontVanish, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_House5_EventScript_Gentleman::
	msgbox PacifidlogTown_House5_Text_MirageIslandAppearDependingOnWeather, MSGBOX_NPC
	end

PacifidlogTown_House5_Text_MirageIslandWontVanish:
	.string "The legend says MIRAGE ISLAND is\n"
	.string "only seen once in a great while,\l"
	.string "and then it fades away.\p"
	.string "But I watch it day and night,\n"
	.string "and it won't disappear!$"

PacifidlogTown_House5_Text_MirageIslandAppearDependingOnWeather:
	.string "MIRAGE ISLAND…\p"
	.string "They say it showed itself only when\n"
	.string "the weather made mirages appear.\p"
	.string "So why is it still there, just north\n"
	.string "of ROUTE 130?$"
