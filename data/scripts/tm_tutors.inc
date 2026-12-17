@ TM tutors: one in the Pokémon Center of Rustboro City (beginner TMs), Mauville
@ City (mid-game TMs), Dewford Town (mid-to-late TMs) and Sootopolis City
@ (late-game TMs). Each teaches only the
@ TMs of its group (src/data/tm_tutor_groups.h) that the chosen Pokémon can
@ learn and does not know, for a price per move, without needing the TM.
@ Keep the prices below in sync with docs/breezy/moves.md.
.set TM_TUTOR_PRICE_BEGINNER, 500
.set TM_TUTOR_PRICE_MID, 1250
.set TM_TUTOR_PRICE_MID_LATE, 1500
.set TM_TUTOR_PRICE_LATE, 2250

	.macro tm_tutor_script name:req, group:req, price:req, introMsg:req
\name\():
	.global \name
	lockall
	faceplayer
	msgbox \introMsg, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TmTutor_EventScript_ComeBack
	showmoneybox 0, 0
	buffernumberstring STR_VAR_1, \price
	msgbox MoveTutor_Text_ItCostsMoney, MSGBOX_YESNO
	hidemoneybox
	goto_if_eq VAR_RESULT, NO, TmTutor_EventScript_ComeBack
	checkmoney \price
	goto_if_eq VAR_RESULT, FALSE, TmTutor_EventScript_NotEnoughMoney
\name\()_ChooseMon:
	msgbox TmTutor_Text_WhichMon, MSGBOX_DEFAULT
	settmtutorgroup \group
	setmoverelearnerstate MOVE_RELEARNER_TM_MOVES
	chooseboxmon SELECT_PC_MON_MOVE_RELEARNER
	waitstate
	goto_if_eq VAR_0x8004, PARTY_SLOT_CANCEL, TmTutor_EventScript_ComeBack
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, TRUE, \name\()_Egg
	special Special_HasMoveToRelearn
	goto_if_eq VAR_RESULT, FALSE, \name\()_NothingToTeach
	msgbox TmTutor_Text_WhichMove, MSGBOX_DEFAULT
	special TeachMoveRelearnerMove
	goto_if_eq VAR_RESULT, FALSE, \name\()_ChooseMon
	removemoney \price
	buffernumberstring STR_VAR_1, \price
	playse SE_SHOP
	msgbox MoveTutor_Text_PaidMoney, MSGBOX_DEFAULT
	goto TmTutor_EventScript_ComeBack
	end

\name\()_NothingToTeach:
	msgbox TmTutor_Text_NothingToTeach, MSGBOX_DEFAULT
	goto \name\()_ChooseMon
	end

\name\()_Egg:
	msgbox TmTutor_Text_Egg, MSGBOX_DEFAULT
	goto \name\()_ChooseMon
	end
	.endm

	tm_tutor_script RustboroCity_PokemonCenter_1F_EventScript_TmTutor, TM_TUTOR_GROUP_BEGINNER, TM_TUTOR_PRICE_BEGINNER, TmTutor_Text_IntroBeginner
	tm_tutor_script MauvilleCity_PokemonCenter_1F_EventScript_TmTutor, TM_TUTOR_GROUP_MID, TM_TUTOR_PRICE_MID, TmTutor_Text_IntroMid
	tm_tutor_script DewfordTown_PokemonCenter_1F_EventScript_TmTutor, TM_TUTOR_GROUP_MID_LATE, TM_TUTOR_PRICE_MID_LATE, TmTutor_Text_IntroMidLate
	tm_tutor_script SootopolisCity_PokemonCenter_1F_EventScript_TmTutor, TM_TUTOR_GROUP_LATE, TM_TUTOR_PRICE_LATE, TmTutor_Text_IntroLate

TmTutor_EventScript_NotEnoughMoney::
	hidemoneybox
	msgbox MoveTutor_Text_NotEnoughMoney, MSGBOX_DEFAULT
	releaseall
	end

TmTutor_EventScript_ComeBack::
	msgbox TmTutor_Text_ComeBack, MSGBOX_DEFAULT
	releaseall
	end
