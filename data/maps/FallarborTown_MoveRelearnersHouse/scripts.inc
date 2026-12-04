FallarborTown_MoveRelearnersHouse_MapScripts::
	.byte 0

@ The Move Reminder charges money instead of a Heart Scale.
@ Keep the price below in sync with the ¥ amounts in the texts.
FallarborTown_MoveRelearnersHouse_EventScript_MoveRelearner::
	lockall
	applymovement LOCALID_MOVE_RELEARNER, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_set FLAG_TEMP_1, FallarborTown_MoveRelearnersHouse_EventScript_AskTeachMove
	msgbox FallarborTown_MoveRelearnersHouse_Text_ImTheMoveReminder, MSGBOX_DEFAULT
	setflag FLAG_TEMP_1
	goto FallarborTown_MoveRelearnersHouse_EventScript_AskTeachMove
	end

FallarborTown_MoveRelearnersHouse_EventScript_AskTeachMove::
	showmoneybox 0, 0
	msgbox FallarborTown_MoveRelearnersHouse_Text_WantMeToRemindMove, MSGBOX_YESNO
	hidemoneybox
	goto_if_eq VAR_RESULT, NO, FallarborTown_MoveRelearnersHouse_EventScript_ComeBackAnytime
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_MoveRelearnersHouse_EventScript_NotEnoughMoney
	goto FallarborTown_MoveRelearnersHouse_EventScript_ChooseMon
	end

FallarborTown_MoveRelearnersHouse_EventScript_ChooseMon::
	msgbox FallarborTown_MoveRelearnersHouse_Text_TutorWhichMon, MSGBOX_DEFAULT
	setmoverelearnerstate MOVE_RELEARNER_LEVEL_UP_MOVES @ Specifically supposed to teach level up moves
	chooseboxmon SELECT_PC_MON_MOVE_RELEARNER
	waitstate
	goto_if_eq VAR_0x8004, PARTY_SLOT_CANCEL, FallarborTown_MoveRelearnersHouse_EventScript_ComeBackAnytime
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, TRUE, FallarborTown_MoveRelearnersHouse_EventScript_CantTeachEgg
	special Special_HasMoveToRelearn
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_MoveRelearnersHouse_EventScript_NoMoveToTeachMon
	goto FallarborTown_MoveRelearnersHouse_EventScript_ChooseMove
	end

FallarborTown_MoveRelearnersHouse_EventScript_ChooseMove::
	msgbox FallarborTown_MoveRelearnersHouse_Text_TeachWhichMove, MSGBOX_DEFAULT
	special TeachMoveRelearnerMove
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_MoveRelearnersHouse_EventScript_ChooseMon
	removemoney 500
	playse SE_SHOP
	msgbox FallarborTown_MoveRelearnersHouse_Text_PaidMoney, MSGBOX_DEFAULT
	goto FallarborTown_MoveRelearnersHouse_EventScript_ComeBackAnytime
	end

FallarborTown_MoveRelearnersHouse_EventScript_NoMoveToTeachMon::
	msgbox FallarborTown_MoveRelearnersHouse_Text_DontHaveMoveToTeachPokemon, MSGBOX_DEFAULT
	goto FallarborTown_MoveRelearnersHouse_EventScript_ChooseMon
	end

FallarborTown_MoveRelearnersHouse_EventScript_CantTeachEgg::
	msgbox FallarborTown_MoveRelearnersHouse_Text_CantTeachEgg, MSGBOX_DEFAULT
	goto FallarborTown_MoveRelearnersHouse_EventScript_ChooseMon
	end

FallarborTown_MoveRelearnersHouse_EventScript_NotEnoughMoney::
	msgbox FallarborTown_MoveRelearnersHouse_Text_NotEnoughMoney, MSGBOX_DEFAULT
	releaseall
	end

FallarborTown_MoveRelearnersHouse_EventScript_ComeBackAnytime::
	msgbox FallarborTown_MoveRelearnersHouse_Text_ComeBackAnytime, MSGBOX_DEFAULT
	releaseall
	end

FallarborTown_MoveRelearnersHouse_Text_ImTheMoveReminder:
	.string "Heh heh… Welcome, welcome!\p"
	.string "I'm the MOVE REMINDER.\p"
	.string "Whatever move your POKéMON forgot,\n"
	.string "I can make it remember--every one!\p"
	.string "Of course, a talent like mine\n"
	.string "doesn't come for free…\p"
	.string "¥500 a move. A bargain, really!$"

FallarborTown_MoveRelearnersHouse_Text_WantMeToRemindMove:
	.string "So? Shall I remind one of your\n"
	.string "POKéMON of a move for ¥500?$"

FallarborTown_MoveRelearnersHouse_Text_TutorWhichMon:
	.string "Which POKéMON needs reminding?$"

FallarborTown_MoveRelearnersHouse_Text_TeachWhichMove:
	.string "Which move should it remember?$"

FallarborTown_MoveRelearnersHouse_Text_DontHaveMoveToTeachPokemon:
	.string "Hmph…\p"
	.string "That POKéMON has no move for me\n"
	.string "to remind it of.$"

FallarborTown_MoveRelearnersHouse_Text_PaidMoney:
	.string "{PLAYER} handed over ¥500.\p"
	.string "Heh heh… Pleasure doing business!$"

FallarborTown_MoveRelearnersHouse_Text_NotEnoughMoney:
	.string "Hm? You can't even pay ¥500?\p"
	.string "I don't work for free, kid.\n"
	.string "Come back with some cash.$"

FallarborTown_MoveRelearnersHouse_Text_ComeBackAnytime:
	.string "Forgotten moves, fresh memories…\n"
	.string "Come back anytime--with money!$"

FallarborTown_MoveRelearnersHouse_Text_CantTeachEgg:
	.string "Hunh? An EGG doesn't remember\n"
	.string "anything! Not even for money!$"
