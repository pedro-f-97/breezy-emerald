MossdeepCity_House4_MapScripts::
	.byte 0

MossdeepCity_House4_EventScript_Woman::
	lock
	faceplayer
	goto_if_set FLAG_SYS_GAME_CLEAR, MossdeepCity_House4_EventScript_WantsToBattleChampion
	msgbox MossdeepCity_House4_Text_BrotherLikesToHide, MSGBOX_DEFAULT
	release
	end

MossdeepCity_House4_EventScript_WantsToBattleChampion::
	msgbox MossdeepCity_House4_Text_BrotherWantsToBattleYou, MSGBOX_DEFAULT
	release
	end

MossdeepCity_House4_EventScript_NinjaBoy::
	msgbox MossdeepCity_House4_Text_NobodyCanFindMe, MSGBOX_NPC
	end

MossdeepCity_House4_EventScript_Skitty::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SKITTY, CRY_MODE_NORMAL
	msgbox MossdeepCity_House4_Text_Skitty, MSGBOX_DEFAULT
	waitmoncry
	release
	end

MossdeepCity_House4_Text_BrotherLikesToHide:
	.string "My little brother says he's a NINJA.\n"
	.string "He likes to hide all over town.$"

MossdeepCity_House4_Text_BrotherWantsToBattleYou:
	.string "My little brother says he wants to\n"
	.string "become as strong as you and have\l"
	.string "a POKéMON battle with you someday.$"

MossdeepCity_House4_Text_NobodyCanFindMe:
	.string "I'm a NINJA!\n"
	.string "Nobody can ever find me when I hide!$"

MossdeepCity_House4_Text_Skitty:
	.string "SKITTY: Miyaan?$"

