AquaHideout_B2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AquaHideout_B2F_OnTransition
	.byte 0

AquaHideout_B2F_OnTransition:
	call_if_set FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, AquaHideout_B2F_EventScript_PreventShellyNoticing
	end

AquaHideout_B2F_EventScript_PreventShellyNoticing::
	setvar VAR_TEMP_1, 1
	return

AquaHideout_B2F_EventScript_ShellyNoticePlayer::
	lockall
	setvar VAR_0x8008, LOCALID_AQUA_HIDEOUT_SHELLY
	playse SE_PIN
	applymovement VAR_0x8008, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement VAR_0x8008, Common_Movement_FacePlayer
	waitmovement 0
	setvar VAR_TEMP_1, 1
	releaseall
	end

AquaHideout_B2F_EventScript_Shelly::
	trainerbattle_single TRAINER_SHELLY_AQUA_HIDEOUT, AquaHideout_B2F_Text_ShellyIntro, AquaHideout_B2F_Text_ShellyDefeat, AquaHideout_B2F_EventScript_SubmarineEscape
	msgbox AquaHideout_B2F_Text_ShellyPostBattle, MSGBOX_DEFAULT
	release
	end

AquaHideout_B2F_EventScript_SubmarineEscape::
	setvar VAR_0x8008, LOCALID_AQUA_HIDEOUT_SHELLY
	setvar VAR_0x8009, LOCALID_AQUA_HIDEOUT_SUBMARINE
	applymovement VAR_0x8008, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 20
	applymovement VAR_0x8008, Common_Movement_FacePlayer
	waitmovement 0
	msgbox AquaHideout_B2F_Text_OurBossGotThroughHisPreparations, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_0x8008, Common_Movement_WalkInPlaceFasterLeft
	applymovement VAR_0x8009, AquaHideout_B2F_Movement_SumbarineDepartLeft
	waitmovement 0
	removeobject VAR_0x8009
	delay 20
	applymovement VAR_0x8008, Common_Movement_FacePlayer
	waitmovement 0
	msgbox AquaHideout_B2F_Text_ShellyPostBattle, MSGBOX_DEFAULT
	setflag FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE
	@ Breezy Emerald: starts the step count for Steven's call about Route 134
	setvar VAR_STEVEN_AQUA_CALL_STEP_COUNTER, 1
	release
	end

AquaHideout_B2F_Movement_SumbarineDepartLeft:
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

@ Unused
AquaHideout_B2F_Movement_SumbarineDepartRight:
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

AquaHideout_B2F_EventScript_Grunt4::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_4, AquaHideout_B2F_Text_Grunt4Intro, AquaHideout_B2F_Text_Grunt4Defeat, AquaHideout_B2F_EventScript_Grunt4Defeated
	msgbox AquaHideout_B2F_Text_Grunt4PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_B2F_EventScript_Grunt4Defeated::
	msgbox AquaHideout_B2F_Text_Grunt4PostBattle, MSGBOX_DEFAULT
	release
	end

AquaHideout_B2F_EventScript_Grunt6::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_6, AquaHideout_B2F_Text_Grunt6Intro, AquaHideout_B2F_Text_Grunt6Defeat
	msgbox AquaHideout_B2F_Text_Grunt6PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_B2F_EventScript_Grunt8::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_8, AquaHideout_B2F_Text_Grunt8Intro, AquaHideout_B2F_Text_Grunt8Defeat
	msgbox AquaHideout_B2F_Text_Grunt8PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_B2F_Text_ShellyIntro:
	.string "SHELLY: Ahahaha… Look who it is!\n"
	.string "The kid from the woods!\p"
	.string "I lost to you, and then the COMBEE\n"
	.string "chased me all the way out.\p"
	.string "Do you know how long I've waited to\n"
	.string "pay you back?\p"
	.string "My FRILLISH isn't so little anymore.\n"
	.string "Come and see!$"

AquaHideout_B2F_Text_ShellyDefeat:
	.string "Ahahaha… Twice?\n"
	.string "How annoying!$"

AquaHideout_B2F_Text_OurBossGotThroughHisPreparations:
	.string "SHELLY: Ahahaha! You won, kid,\n"
	.string "but I bought our BOSS all the time\l"
	.string "he needed!$"

AquaHideout_B2F_Text_ShellyPostBattle:
	.string "SHELLY: Our BOSS is on his way to\n"
	.string "a cave under the sea!$"

AquaHideout_B2F_Text_Grunt4Intro:
	.string "Wahahah, I grew weary of waiting!\n"
	.string "You owe me a battle, too!$"

AquaHideout_B2F_Text_Grunt4Defeat:
	.string "Tired of waiting…\n"
	.string "Lost and dazed…$"

AquaHideout_B2F_Text_Grunt4PostBattle:
	.string "BOSS…\n"
	.string "Is this good enough?$"

AquaHideout_B2F_Text_Grunt6Intro:
	.string "Warp panels, the HIDEOUT's pride\n"
	.string "and joy!\p"
	.string "You're clueless about where you are,\n"
	.string "aren't you?\p"
	.string "Fluster and tire out the enemy, then\n"
	.string "lower the boom! That's our plan!$"

AquaHideout_B2F_Text_Grunt6Defeat:
	.string "What's wrong with you?\n"
	.string "You're not tired at all!$"

AquaHideout_B2F_Text_Grunt6PostBattle:
	.string "That reminds me… I can't remember\n"
	.string "where I put the MASTER BALL.\p"
	.string "If I fail to guard it, our BOSS will\n"
	.string "chew me out…$"

AquaHideout_B2F_Text_Grunt8Intro:
	.string "When I joined TEAM AQUA, the first\n"
	.string "thing I had to learn was how these\l"
	.string "warp panels connected.$"

AquaHideout_B2F_Text_Grunt8Defeat:
	.string "I was too occupied thinking about\n"
	.string "the warp panels…$"

AquaHideout_B2F_Text_Grunt8PostBattle:
	.string "I'll have to learn about how I can\n"
	.string "battle more effectively…$"

@ Breezy Emerald: run from the field once the submarine has had time to arrive
AquaHideout_B2F_EventScript_StevenPokenavCall::
	lockall
	pokenavcall AquaHideout_B2F_Text_StevenPokenavCall
	waitmessage
	setvar VAR_STEVEN_AQUA_CALL_STEP_COUNTER, 0
	releaseall
	end

AquaHideout_B2F_Text_StevenPokenavCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "STEVEN: {PLAYER}{KUN}!\n"
	.string "I have news for you.\p"
	.string "There are reports of TEAM AQUA's\n"
	.string "submarine passing through ROUTE 134.\p"
	.string "That's the sea route east of\n"
	.string "SLATEPORT CITY.\p"
	.string "I asked WALLY to bring you the HM\n"
	.string "for DIVE. You're going to need it.\p"
	.string "He's waiting in SLATEPORT CITY, by\n"
	.string "the harbor. He'll help us, too.\p"
	.string "I'll be searching for it, too.\n"
	.string "Go and see what you can find.\p"
	.string "Be careful!\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"
