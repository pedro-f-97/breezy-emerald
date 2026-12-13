Route111_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route111_OnTransition
	.byte 0

Route111_OnTransition:
	setvar VAR_TRAINER_HILL_IS_ACTIVE, 0
	call GabbyAndTy_EventScript_UpdateLocation
	call Route111_EventScript_SetRivalGfx
	goto_if_not_defeated TRAINER_VICKY, Route111_EventScript_SetWinstratesNotDefeated
	end

Route111_EventScript_SetWinstratesNotDefeated::
	clearflag FLAG_HIDE_ROUTE_111_VICTOR_WINSTRATE
	setflag FLAG_HIDE_ROUTE_111_VICTORIA_WINSTRATE
	setflag FLAG_HIDE_ROUTE_111_VIVI_WINSTRATE
	setflag FLAG_HIDE_ROUTE_111_VICKY_WINSTRATE
	cleartrainerflag TRAINER_VICTOR
	cleartrainerflag TRAINER_VICTORIA
	cleartrainerflag TRAINER_VIVI
	end

Route111_EventScript_Girl::
	lock
	faceplayer
	dotimebasedevents
	goto_if_set FLAG_DAILY_ROUTE_111_RECEIVED_BERRY, Route111_EventScript_ReceivedBerry
	msgbox Route111_Text_WateredPlantsEveryDayTakeBerry, MSGBOX_DEFAULT
	giveitem ITEM_RAZZ_BERRY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DAILY_ROUTE_111_RECEIVED_BERRY
	special GetPlayerBigGuyGirlString
	msgbox Route111_Text_GoingToTryToMakeDifferentColorBerries, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_ReceivedBerry::
	msgbox Route111_Text_WhatColorBerriesToLookForToday, MSGBOX_DEFAULT
	release
	end

@ Unused
Route111_EventScript_ViciousSandstormTriggerUp::
	lockall
	setvar VAR_0x8004, 0
	goto Route111_EventScript_ViciousSandstormTrigger
	end

Route111_EventScript_ViciousSandstormTriggerDown::
	lockall
	setvar VAR_0x8004, 1
	goto Route111_EventScript_ViciousSandstormTrigger
	end

Route111_EventScript_ViciousSandstormTriggerLeft::
	lockall
	setvar VAR_0x8004, 2
	goto Route111_EventScript_ViciousSandstormTrigger
	end

@ Unused
Route111_EventScript_ViciousSandstormTriggerRight::
	lockall
	setvar VAR_0x8004, 3
	goto Route111_EventScript_ViciousSandstormTrigger
	end

Route111_EventScript_ViciousSandstormTrigger::
	checkitem ITEM_GO_GOGGLES
	goto_if_eq VAR_RESULT, FALSE, Route111_EventScript_PreventRouteAccess
	setvar VAR_TEMP_3, 1
	releaseall
	end

Route111_EventScript_PreventRouteAccess::
	msgbox gText_SandstormIsVicious, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_0x8004, 0, Route111_EventScript_PushUpFromRoute
	call_if_eq VAR_0x8004, 1, Route111_EventScript_PushDownFromRoute
	call_if_eq VAR_0x8004, 2, Route111_EventScript_PushLeftFromRoute
	call_if_eq VAR_0x8004, 3, Route111_EventScript_PushRightFromRoute
	releaseall
	end

Route111_EventScript_PushUpFromRoute::
	applymovement LOCALID_PLAYER, Route111_Movement_PushUpFromRoute
	waitmovement 0
	return

Route111_EventScript_PushDownFromRoute::
	applymovement LOCALID_PLAYER, Route111_Movement_PushDownFromRoute
	waitmovement 0
	return

Route111_EventScript_PushLeftFromRoute::
	applymovement LOCALID_PLAYER, Route111_Movement_PushLeftFromRoute
	waitmovement 0
	return

Route111_EventScript_PushRightFromRoute::
	applymovement LOCALID_PLAYER, Route111_Movement_PushRightFromRoute
	waitmovement 0
	return

Route111_Movement_PushUpFromRoute:
	walk_up
	step_end

Route111_Movement_PushDownFromRoute:
	walk_down
	step_end

Route111_Movement_PushLeftFromRoute:
	walk_left
	step_end

Route111_Movement_PushRightFromRoute:
	walk_right
	step_end

Route111_EventScript_Victor::
	lock
	faceplayer
	setflag FLAG_LANDMARK_WINSTRATE_FAMILY
	msgbox Route111_Text_BattleOurFamily, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route111_EventScript_BattleWinstrates
	msgbox Route111_Text_IsThatSo, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_BattleWinstrates::
	msgbox Route111_Text_VictorIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_VICTOR, Route111_Text_VictorDefeat
	applymovement LOCALID_ROUTE111_VICTOR, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	call Route111_EventScript_OpenWinstrateDoor
	msgbox Route111_Text_VictorPostBattle, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE111_VICTOR, Route111_Movement_WinstrateEnterHouse
	waitmovement 0
	removeobject LOCALID_ROUTE111_VICTOR
	call Route111_EventScript_CloseWinstrateDoor
	applymovement LOCALID_PLAYER, Route111_Movement_WaitForNextWinstrate
	waitmovement 0
	call Route111_EventScript_OpenWinstrateDoor
	addobject LOCALID_ROUTE111_VICTORIA
	applymovement LOCALID_ROUTE111_VICTORIA, Route111_Movement_WinstrateExitHouse
	waitmovement 0
	call Route111_EventScript_CloseWinstrateDoor
	msgbox Route111_Text_VictoriaIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_VICTORIA, Route111_Text_VictoriaDefeat
	applymovement LOCALID_ROUTE111_VICTORIA, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	call Route111_EventScript_OpenWinstrateDoor
	msgbox Route111_Text_VictoriaPostBattle, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE111_VICTORIA, Route111_Movement_WinstrateEnterHouse
	waitmovement 0
	removeobject LOCALID_ROUTE111_VICTORIA
	call Route111_EventScript_CloseWinstrateDoor
	applymovement LOCALID_PLAYER, Route111_Movement_WaitForNextWinstrate
	waitmovement 0
	call Route111_EventScript_OpenWinstrateDoor
	addobject LOCALID_ROUTE111_VIVI
	applymovement LOCALID_ROUTE111_VIVI, Route111_Movement_WinstrateExitHouse
	waitmovement 0
	call Route111_EventScript_CloseWinstrateDoor
	msgbox Route111_Text_ViviIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_VIVI, Route111_Text_ViviDefeat
	applymovement LOCALID_ROUTE111_VIVI, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	call Route111_EventScript_OpenWinstrateDoor
	msgbox Route111_Text_ViviPostBattle, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE111_VIVI, Route111_Movement_WinstrateEnterHouse
	waitmovement 0
	removeobject LOCALID_ROUTE111_VIVI
	call Route111_EventScript_CloseWinstrateDoor
	applymovement LOCALID_PLAYER, Route111_Movement_WaitForNextWinstrate
	waitmovement 0
	call Route111_EventScript_OpenWinstrateDoor
	addobject LOCALID_ROUTE111_VICKY
	applymovement LOCALID_ROUTE111_VICKY, Route111_Movement_WinstrateExitHouse
	waitmovement 0
	call Route111_EventScript_CloseWinstrateDoor
	msgbox Route111_Text_VickyIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_VICKY, Route111_Text_VickyDefeat
	msgbox Route111_Text_VickyPostBattle, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE111_VICKY, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	call Route111_EventScript_OpenWinstrateDoor
	applymovement LOCALID_ROUTE111_VICKY, Route111_Movement_WinstrateEnterHouse
	waitmovement 0
	removeobject LOCALID_ROUTE111_VICKY
	call Route111_EventScript_CloseWinstrateDoor
	release
	end

Route111_EventScript_OpenWinstrateDoor::
	opendoor 13, 113
	waitdooranim
	return

Route111_EventScript_CloseWinstrateDoor::
	closedoor 13, 113
	waitdooranim
	return

Route111_Movement_WinstrateEnterHouse:
	walk_in_place_faster_up
	walk_up
	step_end

Route111_Movement_WinstrateExitHouse:
	walk_down
	step_end

Route111_Movement_WaitForNextWinstrate:
	delay_16
	delay_16
	delay_16
	step_end

Route111_EventScript_RouteSignMauville::
	msgbox Route111_Text_RouteSignMauville, MSGBOX_SIGN
	end

Route111_EventScript_WinstrateHouseSign::
	msgbox Route111_Text_WinstrateHouseSign, MSGBOX_SIGN
	end

Route111_EventScript_RouteSign112::
	msgbox Route111_Text_RouteSign112, MSGBOX_SIGN
	end

Route111_EventScript_RouteSign113::
	msgbox Route111_Text_RouteSign113, MSGBOX_SIGN
	end

Route111_EventScript_OldLadysRestStopSign::
	msgbox Route111_Text_OldLadysRestStopSign, MSGBOX_SIGN
	end

Route111_EventScript_TrainerTipsSpAtkSpDef::
	msgbox Route111_Text_TrainerTipsSpAtkSpDef, MSGBOX_SIGN
	end

Route111_EventScript_Man1::
	msgbox Route111_Text_ToughToKeepWinningUpTheRanks, MSGBOX_NPC
	end

Route111_EventScript_Man2::
	msgbox Route111_Text_WinstrateFamilyDestroyedMe, MSGBOX_NPC
	end

Route111_EventScript_RockSmashTipFatMan::
	lockall
	applymovement LOCALID_ROUTE111_ROCK_SMASH_MAN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox Route111_Text_MauvilleUncleToldMeToTakeRockSmash, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE111_ROCK_SMASH_MAN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

Route111_EventScript_Travis::
	trainerbattle_single TRAINER_TRAVIS, Route111_Text_TravisIntro, Route111_Text_TravisDefeat
	msgbox Route111_Text_TravisPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Irene::
	trainerbattle_single TRAINER_IRENE, Route111_Text_IreneIntro, Route111_Text_IreneDefeat
	msgbox Route111_Text_IrenePostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Daisuke::
	trainerbattle_single TRAINER_DAISUKE, Route111_Text_DaisukeIntro, Route111_Text_DaisukeDefeat
	msgbox Route111_Text_DaisukePostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Wilton::
	trainerbattle_single TRAINER_WILTON_1, Route111_Text_WiltonIntro, Route111_Text_WiltonDefeat, Route111_EventScript_RegisterWilton
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route111_EventScript_RematchWilton
	msgbox Route111_Text_WiltonPostBattle, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_RegisterWilton::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route111_Text_WiltonRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_WILTON_1
	release
	end

Route111_EventScript_RematchWilton::
	trainerbattle_rematch TRAINER_WILTON_1, Route111_Text_WiltonRematchIntro, Route111_Text_WiltonRematchDefeat
	msgbox Route111_Text_WiltonPostRematch, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Brooke::
	trainerbattle_single TRAINER_BROOKE_1, Route111_Text_BrookeIntro, Route111_Text_BrookeDefeat, Route111_EventScript_RegisterBrooke
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route111_EventScript_RematchBrooke
	msgbox Route111_Text_BrookePostBattle, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_RegisterBrooke::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route111_Text_BrookeRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_BROOKE_1
	release
	end

Route111_EventScript_RematchBrooke::
	trainerbattle_rematch TRAINER_BROOKE_1, Route111_Text_BrookeRematchIntro, Route111_Text_BrookeRematchDefeat
	msgbox Route111_Text_BrookePostRematch, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Hayden::
	trainerbattle_single TRAINER_HAYDEN, Route111_Text_HaydenIntro, Route111_Text_HaydenDefeat
	msgbox Route111_Text_HaydenPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Bianca::
	trainerbattle_single TRAINER_BIANCA, Route111_Text_BiancaIntro, Route111_Text_BiancaDefeat
	msgbox Route111_Text_BiancaPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Tyron::
	trainerbattle_single TRAINER_TYRON, Route111_Text_TyronIntro, Route111_Text_TyronDefeat
	msgbox Route111_Text_TyronPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Celina::
	trainerbattle_single TRAINER_CELINA, Route111_Text_CelinaIntro, Route111_Text_CelinaDefeat
	msgbox Route111_Text_CelinaPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_TrainerHillSign::
	msgbox Route111_Text_TrainerHillSign, MSGBOX_SIGN
	end

Route111_Text_BattleOurFamily:
	.string "Hello! I take it you're a traveler.\p"
	.string "How's this? What do you say to taking\n"
	.string "on our family of four in a series of\l"
	.string "POKéMON battles?$"

Route111_Text_IsThatSo:
	.string "Is that so?\n"
	.string "Drop in, if you change your mind!$"

Route111_Text_VictorIntro:
	.string "That's the spirit! I like you!$"

Route111_Text_VictorDefeat:
	.string "Aiyah!\n"
	.string "You're a lot tougher than I expected!$"

Route111_Text_VictorPostBattle:
	.string "Hey, all!\n"
	.string "I've found a pretty strong TRAINER!$"

Route111_Text_VictoriaIntro:
	.string "Oh, my goodness! Aren't you young?\p"
	.string "You must be quite the TRAINER to beat\n"
	.string "my husband, though.\p"
	.string "It's my turn to battle now!$"

Route111_Text_VictoriaDefeat:
	.string "Oh, gosh!\n"
	.string "I can't get over how strong you are!$"

Route111_Text_VictoriaPostBattle:
	.string "There's a strong TRAINER here!\n"
	.string "This one's really strong!$"

Route111_Text_ViviIntro:
	.string "You're stronger than Mommy? Wow!\p"
	.string "But I'm strong, too!\n"
	.string "Really! Honestly!$"

Route111_Text_ViviDefeat:
	.string "Huh? Did I just lose?$"

Route111_Text_ViviPostBattle:
	.string "This stinks…\p"
	.string "…Snivel… Grandma!$"

Route111_Text_VickyIntro:
	.string "How dare you make my granddaughter\n"
	.string "cry!\p"
	.string "For that, I'm going to smack you!\n"
	.string "Prepare to lose!$"

Route111_Text_VickyDefeat:
	.string "Kwah! You are strong…\n"
	.string "My granddaughter was right…$"

Route111_Text_VickyPostBattle:
	.string "If you're not in any hurry,\n"
	.string "visit with us awhile.$"

Route111_Text_ToughToKeepWinningUpTheRanks:
	.string "If you don't raise your POKéMON some\n"
	.string "more, it could be tough to keep winning\l"
	.string "up through the ranks.\p"
	.string "I've heard the POKéMON LEAGUE's\n"
	.string "ELITE FOUR are far stronger than\l"
	.string "any GYM LEADER.$"

Route111_Text_WinstrateFamilyDestroyedMe:
	.string "I challenged the WINSTRATE family,\n"
	.string "but four matches in a row is tough\l"
	.string "going… They destroyed me.$"

Route111_Text_RouteSignMauville:
	.string "ROUTE 111\n"
	.string "{DOWN_ARROW} MAUVILLE CITY$"

Route111_Text_WinstrateHouseSign:
	.string "“Our family's hearts beat as one!”\n"
	.string "THE WINSTRATE'S HOUSE$"

Route111_Text_RouteSign112:
	.string "ROUTE 111\n"
	.string "{LEFT_ARROW} ROUTE 112$"

Route111_Text_RouteSign113:
	.string "ROUTE 111\n"
	.string "{LEFT_ARROW} ROUTE 113$"

Route111_Text_OldLadysRestStopSign:
	.string "OLD LADY'S REST STOP\n"
	.string "“Come in and rest your tired bones.”$"

Route111_Text_TrainerTipsSpAtkSpDef:
	.string "TRAINER TIPS\p"
	.string "One of the indicators of a POKéMON's\n"
	.string "powerfulness is SP. ATK. It stands for\l"
	.string "“SPECIAL ATTACK.”\p"
	.string "Likewise, SP. DEF stands for “SPECIAL\n"
	.string "DEFENSE.”$"

Route111_Text_MauvilleUncleToldMeToTakeRockSmash:
	.string "Oh, no!\p"
	.string "My uncle in MAUVILLE told me to take\n"
	.string "ROCK SMASH with me if I was going to\l"
	.string "ROUTE 111!\p"
	.string "My uncle? He lives across from\n"
	.string "the bike shop in MAUVILLE.$"

Route111_Text_TrainerHillSign:
	.string "{RIGHT_ARROW} TRAINER HILL ENTRANCE\p"
	.string "“Scale the heights, you hot-blooded\n"
	.string "TRAINERS!”$"

@ Breezy Emerald: trainers in the north part, reached on foot since the
@ muddy slopes were replaced (placeholder teams).
Route111_EventScript_Grant::
	trainerbattle_single TRAINER_GRANT, Route111_Text_GrantIntro, Route111_Text_GrantDefeat
	msgbox Route111_Text_GrantPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Rafael::
	trainerbattle_single TRAINER_RAFAEL, Route111_Text_RafaelIntro, Route111_Text_RafaelDefeat
	msgbox Route111_Text_RafaelPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Noelle::
	trainerbattle_single TRAINER_NOELLE, Route111_Text_NoelleIntro, Route111_Text_NoelleDefeat
	msgbox Route111_Text_NoellePostBattle, MSGBOX_AUTOCLOSE
	end

Route111_Text_GrantIntro:
	.string "You climbed all the way up here\n"
	.string "on foot? Then let's battle!$"

Route111_Text_GrantDefeat:
	.string "My legs are tired, and now\n"
	.string "my POKéMON are too!$"

Route111_Text_GrantPostBattle:
	.string "From up here, you can see the\n"
	.string "whole desert.$"

Route111_Text_RafaelIntro:
	.string "The sun on these rocks burns\n"
	.string "hotter than my fire!$"

Route111_Text_RafaelDefeat:
	.string "My flame went out…$"

Route111_Text_RafaelPostBattle:
	.string "Even the wind from the desert\n"
	.string "feels hot up here.$"

Route111_Text_NoelleIntro:
	.string "I train on these rocks every day.\n"
	.string "Show me what you've got!$"

Route111_Text_NoelleDefeat:
	.string "Hah! You're stronger than\n"
	.string "these rocks!$"

Route111_Text_NoellePostBattle:
	.string "DAISUKE and I take turns\n"
	.string "climbing these rocks.$"

@ Breezy Emerald: the rival battle before the desert. Walking east
@ towards the north entrance of the Desert (column x 31, y 35-43) without
@ the Go-Goggles makes the rival come out of the desert (spawned at x 39,
@ y 40, off-screen) and battle; the Go-Goggles are the reward.
@ VAR_ROUTE111_RIVAL_STATE becomes 1 after the win; a loss repeats it.
Route111_EventScript_SetRivalGfx::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, Route111_EventScript_SetRivalGfxMay
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL
	return

Route111_EventScript_SetRivalGfxMay::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_RIVAL_MAY_NORMAL
	return

Route111_EventScript_RivalTrigger::
	lockall
	getplayerxy VAR_0x8008, VAR_0x8009
	checkplayergender
	call_if_eq VAR_RESULT, MALE, Route111_EventScript_PlayMayMusic
	call_if_eq VAR_RESULT, FEMALE, Route111_EventScript_PlayBrendanMusic
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	addobject LOCALID_ROUTE111_RIVAL
	call_if_eq VAR_0x8009, 35, Route111_EventScript_RivalApproachY35
	call_if_eq VAR_0x8009, 36, Route111_EventScript_RivalApproachY36
	call_if_eq VAR_0x8009, 37, Route111_EventScript_RivalApproachY37
	call_if_eq VAR_0x8009, 38, Route111_EventScript_RivalApproachY38
	call_if_eq VAR_0x8009, 39, Route111_EventScript_RivalApproachY39
	call_if_eq VAR_0x8009, 40, Route111_EventScript_RivalApproachY40
	call_if_eq VAR_0x8009, 41, Route111_EventScript_RivalApproachY41
	call_if_eq VAR_0x8009, 42, Route111_EventScript_RivalApproachY42
	call_if_eq VAR_0x8009, 43, Route111_EventScript_RivalApproachY43
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, Route111_EventScript_MayBattle
	goto Route111_EventScript_BrendanBattle
	end

Route111_EventScript_PlayMayMusic::
	playbgm MUS_ENCOUNTER_MAY, TRUE
	return

Route111_EventScript_PlayBrendanMusic::
	playbgm MUS_ENCOUNTER_BRENDAN, TRUE
	return

Route111_EventScript_RivalApproachY35::
	applymovement LOCALID_ROUTE111_RIVAL, Route111_Movement_RivalApproachY35
	waitmovement 0
	return

Route111_EventScript_RivalApproachY36::
	applymovement LOCALID_ROUTE111_RIVAL, Route111_Movement_RivalApproachY36
	waitmovement 0
	return

Route111_EventScript_RivalApproachY37::
	applymovement LOCALID_ROUTE111_RIVAL, Route111_Movement_RivalApproachY37
	waitmovement 0
	return

Route111_EventScript_RivalApproachY38::
	applymovement LOCALID_ROUTE111_RIVAL, Route111_Movement_RivalApproachY38
	waitmovement 0
	return

Route111_EventScript_RivalApproachY39::
	applymovement LOCALID_ROUTE111_RIVAL, Route111_Movement_RivalApproachY39
	waitmovement 0
	return

Route111_EventScript_RivalApproachY40::
	applymovement LOCALID_ROUTE111_RIVAL, Route111_Movement_RivalApproachY40
	waitmovement 0
	return

Route111_EventScript_RivalApproachY41::
	applymovement LOCALID_ROUTE111_RIVAL, Route111_Movement_RivalApproachY41
	waitmovement 0
	return

Route111_EventScript_RivalApproachY42::
	applymovement LOCALID_ROUTE111_RIVAL, Route111_Movement_RivalApproachY42
	waitmovement 0
	return

Route111_EventScript_RivalApproachY43::
	applymovement LOCALID_ROUTE111_RIVAL, Route111_Movement_RivalApproachY43
	waitmovement 0
	return

Route111_EventScript_MayBattle::
	msgbox Route111_Text_MayLetsBattle, MSGBOX_DEFAULT
	switch VAR_STARTER_MON
	case 0, Route111_EventScript_MayBattleTreecko
	case 1, Route111_EventScript_MayBattleTorchic
	case 2, Route111_EventScript_MayBattleMudkip
	end

Route111_EventScript_MayBattleTreecko::
	trainerbattle_no_intro TRAINER_MAY_ROUTE_111_TREECKO, Route111_Text_MayDefeated
	goto Route111_EventScript_MayGiveGoGoggles
	end

Route111_EventScript_MayBattleTorchic::
	trainerbattle_no_intro TRAINER_MAY_ROUTE_111_TORCHIC, Route111_Text_MayDefeated
	goto Route111_EventScript_MayGiveGoGoggles
	end

Route111_EventScript_MayBattleMudkip::
	trainerbattle_no_intro TRAINER_MAY_ROUTE_111_MUDKIP, Route111_Text_MayDefeated
	goto Route111_EventScript_MayGiveGoGoggles
	end

Route111_EventScript_MayGiveGoGoggles::
	msgbox Route111_Text_MayTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_GO_GOGGLES
	setflag FLAG_RECEIVED_GO_GOGGLES
	msgbox Route111_Text_MayExplainGoGoggles, MSGBOX_DEFAULT
	goto Route111_EventScript_RivalExit
	end

Route111_EventScript_BrendanBattle::
	msgbox Route111_Text_BrendanLetsBattle, MSGBOX_DEFAULT
	switch VAR_STARTER_MON
	case 0, Route111_EventScript_BrendanBattleTreecko
	case 1, Route111_EventScript_BrendanBattleTorchic
	case 2, Route111_EventScript_BrendanBattleMudkip
	end

Route111_EventScript_BrendanBattleTreecko::
	trainerbattle_no_intro TRAINER_BRENDAN_ROUTE_111_TREECKO, Route111_Text_BrendanDefeated
	goto Route111_EventScript_BrendanGiveGoGoggles
	end

Route111_EventScript_BrendanBattleTorchic::
	trainerbattle_no_intro TRAINER_BRENDAN_ROUTE_111_TORCHIC, Route111_Text_BrendanDefeated
	goto Route111_EventScript_BrendanGiveGoGoggles
	end

Route111_EventScript_BrendanBattleMudkip::
	trainerbattle_no_intro TRAINER_BRENDAN_ROUTE_111_MUDKIP, Route111_Text_BrendanDefeated
	goto Route111_EventScript_BrendanGiveGoGoggles
	end

Route111_EventScript_BrendanGiveGoGoggles::
	msgbox Route111_Text_BrendanTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_GO_GOGGLES
	setflag FLAG_RECEIVED_GO_GOGGLES
	msgbox Route111_Text_BrendanExplainGoGoggles, MSGBOX_DEFAULT
	goto Route111_EventScript_RivalExit
	end

Route111_EventScript_RivalExit::
	closemessage
	call_if_eq VAR_0x8009, 35, Route111_EventScript_RivalExitY35
	call_if_eq VAR_0x8009, 36, Route111_EventScript_RivalExitY36
	call_if_eq VAR_0x8009, 37, Route111_EventScript_RivalExitY37
	call_if_eq VAR_0x8009, 38, Route111_EventScript_RivalExitY38
	call_if_eq VAR_0x8009, 39, Route111_EventScript_RivalExitY39
	call_if_eq VAR_0x8009, 40, Route111_EventScript_RivalExitY40
	call_if_eq VAR_0x8009, 41, Route111_EventScript_RivalExitY41
	call_if_eq VAR_0x8009, 42, Route111_EventScript_RivalExitY42
	call_if_eq VAR_0x8009, 43, Route111_EventScript_RivalExitY43
	removeobject LOCALID_ROUTE111_RIVAL
	setvar VAR_ROUTE111_RIVAL_STATE, 1
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end

Route111_EventScript_RivalExitY35::
	applymovement LOCALID_ROUTE111_RIVAL, Route111_Movement_RivalExitY35
	waitmovement 0
	return

Route111_EventScript_RivalExitY36::
	applymovement LOCALID_ROUTE111_RIVAL, Route111_Movement_RivalExitY36
	waitmovement 0
	return

Route111_EventScript_RivalExitY37::
	applymovement LOCALID_ROUTE111_RIVAL, Route111_Movement_RivalExitY37
	waitmovement 0
	return

Route111_EventScript_RivalExitY38::
	applymovement LOCALID_ROUTE111_RIVAL, Route111_Movement_RivalExitY38
	waitmovement 0
	return

Route111_EventScript_RivalExitY39::
	applymovement LOCALID_ROUTE111_RIVAL, Route111_Movement_RivalExitY39
	waitmovement 0
	return

Route111_EventScript_RivalExitY40::
	applymovement LOCALID_ROUTE111_RIVAL, Route111_Movement_RivalExitY40
	waitmovement 0
	return

Route111_EventScript_RivalExitY41::
	applymovement LOCALID_ROUTE111_RIVAL, Route111_Movement_RivalExitY41
	waitmovement 0
	return

Route111_EventScript_RivalExitY42::
	applymovement LOCALID_ROUTE111_RIVAL, Route111_Movement_RivalExitY42
	waitmovement 0
	return

Route111_EventScript_RivalExitY43::
	applymovement LOCALID_ROUTE111_RIVAL, Route111_Movement_RivalExitY43
	waitmovement 0
	return

@ The rival starts at (39, 40), walks left to x 32 and then to the player's row
Route111_Movement_RivalApproachY35:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_left
	step_end

Route111_Movement_RivalApproachY36:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_left
	step_end

Route111_Movement_RivalApproachY37:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_left
	step_end

Route111_Movement_RivalApproachY38:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_in_place_faster_left
	step_end

Route111_Movement_RivalApproachY39:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_in_place_faster_left
	step_end

Route111_Movement_RivalApproachY40:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_left
	step_end

Route111_Movement_RivalApproachY41:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_in_place_faster_left
	step_end

Route111_Movement_RivalApproachY42:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_in_place_faster_left
	step_end

Route111_Movement_RivalApproachY43:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_in_place_faster_left
	step_end

Route111_Movement_RivalExitY35:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

Route111_Movement_RivalExitY36:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

Route111_Movement_RivalExitY37:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

Route111_Movement_RivalExitY38:
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

Route111_Movement_RivalExitY39:
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

Route111_Movement_RivalExitY40:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

Route111_Movement_RivalExitY41:
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

Route111_Movement_RivalExitY42:
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

Route111_Movement_RivalExitY43:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

Route111_Text_MayLetsBattle:
	.string "MAY: {PLAYER}{KUN}! I knew I'd\n"
	.string "catch up with you around here!\p"
	.string "Heading into the desert?\n"
	.string "Not before a battle with me!$"

Route111_Text_MayDefeated:
	.string "Wow… You've gotten really\n"
	.string "strong, {PLAYER}{KUN}!$"

Route111_Text_MayTakeThis:
	.string "MAY: The sand out there is so\n"
	.string "thick, you can't see a thing.\p"
	.string "I picked these up in town.\n"
	.string "Here, they're yours!$"

Route111_Text_MayExplainGoGoggles:
	.string "MAY: With the GO-GOGGLES on, the\n"
	.string "sandstorm won't stop you.\p"
	.string "I'm going on ahead.\n"
	.string "See you out there, {PLAYER}{KUN}!$"

Route111_Text_BrendanLetsBattle:
	.string "BRENDAN: Hey, {PLAYER}!\n"
	.string "I thought you'd come this way.\p"
	.string "Going into the desert?\n"
	.string "Show me what you've got first!$"

Route111_Text_BrendanDefeated:
	.string "Hmm… You're pretty good,\n"
	.string "{PLAYER}.$"

Route111_Text_BrendanTakeThis:
	.string "BRENDAN: You can't see a thing in\n"
	.string "that sandstorm without these.\p"
	.string "I picked them up in town.\n"
	.string "Here, take them.$"

Route111_Text_BrendanExplainGoGoggles:
	.string "BRENDAN: With the GO-GOGGLES on,\n"
	.string "the sandstorm won't stop you.\p"
	.string "I'm heading on ahead.\n"
	.string "See you around, {PLAYER}!$"
