MauvilleCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MauvilleCity_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MauvilleCity_OnFrame
	.byte 0

MauvilleCity_OnTransition:
	setflag FLAG_VISITED_MAUVILLE_CITY
	clearflag FLAG_FORCE_MIRAGE_TOWER_VISIBLE
	clearflag FLAG_HIDE_SLATEPORT_MUSEUM_POPULATION
	setflag FLAG_SYS_TV_START
	clearflag FLAG_MAUVILLE_GYM_BARRIERS_STATE
	setvar VAR_MAUVILLE_GYM_STATE, 0
	setflag FLAG_HIDE_MAUVILLE_CITY_RIVAL
	call_if_set FLAG_DEFEATED_MAUVILLE_GYM, MauvilleCity_EventScript_SetUpRival
	end

MauvilleCity_OnFrame:
	map_script_2 VAR_TEMP_1, 1, MauvilleCity_EventScript_RivalOutsideGym
	map_script_2 VAR_TEMP_1, 2, MauvilleCity_EventScript_RivalOutsidePokemonCenter
	.2byte 0

@ Breezy Emerald: after Wattson, the rival runs up to the player outside the Gym,
@ heals the party and battles. After a loss, or if the player comes back to the city
@ without having met them, they wait by the Pokemon Center.
@ VAR_MAUVILLE_CITY_STATE: 0 not met, 1 battled but not beaten, 2 the player asked
@ for more time (the rival no longer stops the player), 3 beaten.
MauvilleCity_EventScript_SetUpRival::
	goto_if_eq VAR_MAUVILLE_CITY_STATE, 3, MauvilleCity_EventScript_SetUpRivalEnd
	checkplayergender
	call_if_eq VAR_RESULT, MALE, MauvilleCity_EventScript_SetRivalGfxMay
	call_if_eq VAR_RESULT, FEMALE, MauvilleCity_EventScript_SetRivalGfxBrendan
	getplayerxy VAR_TEMP_2, VAR_TEMP_3
	goto_if_ne VAR_MAUVILLE_CITY_STATE, 0, MauvilleCity_EventScript_SetUpRivalWaiting
	goto_if_ne VAR_TEMP_2, 8, MauvilleCity_EventScript_SetUpRivalWaiting
	goto_if_gt VAR_TEMP_3, 6, MauvilleCity_EventScript_SetUpRivalWaiting
	setvar VAR_TEMP_1, 1
	return

MauvilleCity_EventScript_SetUpRivalWaiting::
	clearflag FLAG_HIDE_MAUVILLE_CITY_RIVAL
	goto_if_eq VAR_MAUVILLE_CITY_STATE, 2, MauvilleCity_EventScript_SetUpRivalEnd
	goto_if_ne VAR_TEMP_2, 22, MauvilleCity_EventScript_SetUpRivalEnd
	goto_if_lt VAR_TEMP_3, 5, MauvilleCity_EventScript_SetUpRivalEnd
	goto_if_gt VAR_TEMP_3, 6, MauvilleCity_EventScript_SetUpRivalEnd
	setvar VAR_TEMP_1, 2
MauvilleCity_EventScript_SetUpRivalEnd::
	return

MauvilleCity_EventScript_SetRivalGfxMay::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_RIVAL_MAY_NORMAL
	return

MauvilleCity_EventScript_SetRivalGfxBrendan::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL
	return

MauvilleCity_EventScript_RivalOutsideGym::
	lockall
	setvar VAR_TEMP_1, 0
	setobjectxyperm LOCALID_MAUVILLE_RIVAL, 16, 8
	addobject LOCALID_MAUVILLE_RIVAL
	call MauvilleCity_EventScript_PlayRivalMusic
	delay 30
	applymovement LOCALID_MAUVILLE_RIVAL, MauvilleCity_Movement_RivalRunToPlayer
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	goto MauvilleCity_EventScript_RivalFirstBattle
	end

MauvilleCity_EventScript_RivalOutsidePokemonCenter::
	lockall
	setvar VAR_TEMP_1, 0
	call MauvilleCity_EventScript_PlayRivalMusic
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	goto MauvilleCity_EventScript_RivalChallenge
	end

MauvilleCity_EventScript_Rival::
	lockall
	faceplayer
	call MauvilleCity_EventScript_PlayRivalMusic
	goto MauvilleCity_EventScript_RivalChallenge
	end

MauvilleCity_EventScript_PlayRivalMusic::
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, MauvilleCity_EventScript_PlayBrendanMusic
	playbgm MUS_ENCOUNTER_MAY, TRUE
	return

MauvilleCity_EventScript_PlayBrendanMusic::
	playbgm MUS_ENCOUNTER_BRENDAN, TRUE
	return

MauvilleCity_EventScript_RivalChallenge::
	goto_if_eq VAR_MAUVILLE_CITY_STATE, 0, MauvilleCity_EventScript_RivalFirstBattle
	msgbox MauvilleCity_Text_RivalReady, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_EventScript_RivalWaits
	msgbox MauvilleCity_Text_RivalLetMeHeal, MSGBOX_DEFAULT
	goto MauvilleCity_EventScript_RivalHealAndBattle
	end

MauvilleCity_EventScript_RivalWaits::
	setvar VAR_MAUVILLE_CITY_STATE, 2
	msgbox MauvilleCity_Text_RivalIllWait, MSGBOX_DEFAULT
	closemessage
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end

MauvilleCity_EventScript_RivalFirstBattle::
	msgbox MauvilleCity_Text_RivalIntro, MSGBOX_DEFAULT
	goto MauvilleCity_EventScript_RivalHealAndBattle
	end

MauvilleCity_EventScript_RivalHealAndBattle::
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox MauvilleCity_Text_RivalHereICome, MSGBOX_DEFAULT
	@ A loss always brings the player back to this city
	setrespawn HEAL_LOCATION_MAUVILLE_CITY
	setvar VAR_MAUVILLE_CITY_STATE, 1
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, MauvilleCity_EventScript_BrendanBattle
	goto MauvilleCity_EventScript_MayBattle
	end

MauvilleCity_EventScript_MayBattle::
	switch VAR_STARTER_MON
	case 0, MauvilleCity_EventScript_MayBattleTreecko
	case 1, MauvilleCity_EventScript_MayBattleTorchic
	case 2, MauvilleCity_EventScript_MayBattleMudkip
	end

MauvilleCity_EventScript_MayBattleTreecko::
	trainerbattle_no_intro TRAINER_MAY_MAUVILLE_TREECKO, MauvilleCity_Text_RivalDefeat
	goto MauvilleCity_EventScript_RivalLeaves
	end

MauvilleCity_EventScript_MayBattleTorchic::
	trainerbattle_no_intro TRAINER_MAY_MAUVILLE_TORCHIC, MauvilleCity_Text_RivalDefeat
	goto MauvilleCity_EventScript_RivalLeaves
	end

MauvilleCity_EventScript_MayBattleMudkip::
	trainerbattle_no_intro TRAINER_MAY_MAUVILLE_MUDKIP, MauvilleCity_Text_RivalDefeat
	goto MauvilleCity_EventScript_RivalLeaves
	end

MauvilleCity_EventScript_BrendanBattle::
	switch VAR_STARTER_MON
	case 0, MauvilleCity_EventScript_BrendanBattleTreecko
	case 1, MauvilleCity_EventScript_BrendanBattleTorchic
	case 2, MauvilleCity_EventScript_BrendanBattleMudkip
	end

MauvilleCity_EventScript_BrendanBattleTreecko::
	trainerbattle_no_intro TRAINER_BRENDAN_MAUVILLE_TREECKO, MauvilleCity_Text_RivalDefeat
	goto MauvilleCity_EventScript_RivalLeaves
	end

MauvilleCity_EventScript_BrendanBattleTorchic::
	trainerbattle_no_intro TRAINER_BRENDAN_MAUVILLE_TORCHIC, MauvilleCity_Text_RivalDefeat
	goto MauvilleCity_EventScript_RivalLeaves
	end

MauvilleCity_EventScript_BrendanBattleMudkip::
	trainerbattle_no_intro TRAINER_BRENDAN_MAUVILLE_MUDKIP, MauvilleCity_Text_RivalDefeat
	goto MauvilleCity_EventScript_RivalLeaves
	end

MauvilleCity_EventScript_RivalLeaves::
	msgbox MauvilleCity_Text_RivalFarewell, MSGBOX_DEFAULT
	closemessage
	setvar VAR_MAUVILLE_CITY_STATE, 3
	getplayerxy VAR_TEMP_2, VAR_TEMP_3
	goto_if_eq VAR_TEMP_2, 8, MauvilleCity_EventScript_RivalWalksOff
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MAUVILLE_RIVAL
	fadescreen FADE_FROM_BLACK
	goto MauvilleCity_EventScript_RivalGone
	end

MauvilleCity_EventScript_RivalWalksOff::
	applymovement LOCALID_MAUVILLE_RIVAL, MauvilleCity_Movement_RivalLeave
	waitmovement 0
	removeobject LOCALID_MAUVILLE_RIVAL
MauvilleCity_EventScript_RivalGone::
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end

MauvilleCity_Movement_RivalRunToPlayer:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	step_end

MauvilleCity_Movement_RivalLeave:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MauvilleCity_Text_RivalIntro:
	.string "{RIVAL}: {PLAYER}! So you finally\n"
	.string "beat WATTSON!\p"
	.string "I've had my DYNAMO BADGE for ages.\n"
	.string "What took you so long?\p"
	.string "Let's see which of us has grown\n"
	.string "more since the desert!\p"
	.string "Here, I'll heal your team first.$"

MauvilleCity_Text_RivalReady:
	.string "{RIVAL}: {PLAYER}! Are you ready\n"
	.string "for our battle now?$"

MauvilleCity_Text_RivalLetMeHeal:
	.string "{RIVAL}: Great! First, I'll heal\n"
	.string "your team.$"

MauvilleCity_Text_RivalIllWait:
	.string "{RIVAL}: Okay. I'll be right here\n"
	.string "when you're ready.$"

MauvilleCity_Text_RivalHereICome:
	.string "{RIVAL}: There! Now we're both at\n"
	.string "our best. Here I come!$"

MauvilleCity_Text_RivalDefeat:
	.string "You're still ahead of me…$"

MauvilleCity_Text_RivalFarewell:
	.string "{RIVAL}: Next time, I won't lose.\p"
	.string "Don't fall behind, {PLAYER}!$"

MauvilleCity_EventScript_Boy::
	goto_if_set FLAG_HIDE_MAUVILLE_CITY_GYM_GUARD, MauvilleCity_EventScript_BoyNormal
	msgbox MauvilleCity_Text_BoyTeamMagma, MSGBOX_NPC
	end

MauvilleCity_EventScript_BoyNormal::
	msgbox MauvilleCity_Text_NurseHurtMonBackToHealth, MSGBOX_NPC
	end

MauvilleCity_EventScript_Maniac::
	goto_if_set FLAG_HIDE_MAUVILLE_CITY_GYM_GUARD, MauvilleCity_EventScript_ManiacNormal
	msgbox MauvilleCity_Text_ManiacTeamMagma, MSGBOX_NPC
	end

MauvilleCity_EventScript_ManiacNormal::
	msgbox MauvilleCity_Text_AllSortsOfPeopleComeThrough, MSGBOX_NPC
	end

MauvilleCity_EventScript_Woman::
	goto_if_set FLAG_HIDE_MAUVILLE_CITY_GYM_GUARD, MauvilleCity_EventScript_WomanNormal
	msgbox MauvilleCity_Text_WomanTeamMagma, MSGBOX_NPC
	end

MauvilleCity_EventScript_WomanNormal::
	msgbox MauvilleCity_Text_RydelVeryGenerous, MSGBOX_NPC
	end

MauvilleCity_EventScript_RichBoy::
	goto_if_set FLAG_HIDE_MAUVILLE_CITY_GYM_GUARD, MauvilleCity_EventScript_RichBoyNormal
	msgbox MauvilleCity_Text_RichBoyTeamMagma, MSGBOX_NPC
	end

MauvilleCity_EventScript_RichBoyNormal::
	msgbox MauvilleCity_Text_PokemonCanJumpYouOnBike, MSGBOX_NPC
	end

MauvilleCity_EventScript_GymGuard::
	msgbox MauvilleCity_Text_GymGuardTeamMagma, MSGBOX_NPC
	end

MauvilleCity_EventScript_CitySign::
	msgbox MauvilleCity_Text_CitySign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_NewMauvilleSign::
	msgbox MauvilleCity_Text_NewMauvilleSign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_GymSign::
	msgbox MauvilleCity_Text_GymSign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_BikeShopSign::
	msgbox MauvilleCity_Text_BikeShopSign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_SchoolKidM::
	lock
	faceplayer
	goto_if_set FLAG_TV_EXPLAINED, MauvilleCity_EventScript_TVExplained
	msgbox MauvilleCity_Text_ExplainTV, MSGBOX_DEFAULT
	setflag FLAG_TV_EXPLAINED
	release
	end

MauvilleCity_EventScript_TVExplained::
	msgbox MauvilleCity_Text_BeenCheckingOutTV, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_RegisterWallyCall::
	lockall
	pokenavcall MauvilleCity_Text_WallyPokenavCall
	waitmessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox MauvilleCity_Text_RegisteredWally, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_WALLY_MATCH_CALL
	clearflag FLAG_ENABLE_FIRST_WALLY_POKENAV_CALL
	releaseall
	end

MauvilleCity_Text_WallyPokenavCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "WALLY: Oh, hello, {PLAYER}!\p"
	.string "I just wanted to tell you that\n"
	.string "my uncle bought me a POKéNAV!\p"
	.string "Now I can get in touch with you\n"
	.string "anytime, {PLAYER}!\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

MauvilleCity_Text_RegisteredWally:
	.string "Registered WALLY\n"
	.string "in the POKéNAV.$"

MauvilleCity_Text_NurseHurtMonBackToHealth:
	.string "You know, it's cool to have POKéMON\n"
	.string "battles and stuff…\p"
	.string "But if your POKéMON gets hurt,\n"
	.string "you have to nurse it back to health.$"

MauvilleCity_Text_AllSortsOfPeopleComeThrough:
	.string "The roads of this town stretch north\n"
	.string "and south, and east and west.\p"
	.string "Because of that, we get all sorts of\n"
	.string "people coming through.$"

MauvilleCity_Text_RydelVeryGenerous:
	.string "Have you been to RYDEL'S CYCLES yet?\p"
	.string "RYDEL, the owner, is a very generous\n"
	.string "man.$"

MauvilleCity_Text_PokemonCanJumpYouOnBike:
	.string "Even if you're riding a BIKE,\n"
	.string "wild POKéMON could jump you.$"

MauvilleCity_Text_CitySign:
	.string "MAUVILLE CITY\n"
	.string "“The bright and shiny city of fun!”$"

MauvilleCity_Text_NewMauvilleSign:
	.string "NEW MAUVILLE\n"
	.string "“Closed to the public.”$"

MauvilleCity_Text_GymSign:
	.string "MAUVILLE CITY POKéMON GYM\n"
	.string "LEADER: WATTSON\l"
	.string "“The cheerfully electrifying man!”$"

MauvilleCity_Text_BikeShopSign:
	.string "“Ride in gravel and shake up your\n"
	.string "soul!”\l"
	.string "RYDEL'S CYCLES$"

MauvilleCity_Text_ExplainTV:
	.string "Hi, do you check out TV at all?\p"
	.string "They've added a bunch of cool new\n"
	.string "shows recently.\p"
	.string "TV is so cool. I've seen my friends on\n"
	.string "TV just out of the blue.\p"
	.string "And, sometimes, they even put you on TV\n"
	.string "without telling you.\p"
	.string "I wish I would be on TV sometime.\p"
	.string "That's why I think you should check\n"
	.string "out TVs whenever you can.$"

MauvilleCity_Text_BeenCheckingOutTV:
	.string "Hi, have you been checking out TVs?$"

MauvilleCity_Text_GymGuardTeamMagma:
	.string "Sorry, the GYM is closed for now.\p"
	.string "TEAM MAGMA showed up in town and\n"
	.string "broke into NEW MAUVILLE, the\l"
	.string "underground sector beneath the gray\l"
	.string "house on the west side.\p"
	.string "WATTSON went down there to deal with\n"
	.string "them himself, and he hasn't come back.\p"
	.string "The GYM stays shut until he does.$"

MauvilleCity_Text_BoyTeamMagma:
	.string "Some people in red hooded outfits\n"
	.string "walked into the gray house.\p"
	.string "I think they're called TEAM MAGMA.\n"
	.string "They looked scary!$"

MauvilleCity_Text_ManiacTeamMagma:
	.string "All sorts of people come through\n"
	.string "MAUVILLE, but TEAM MAGMA is a first.\p"
	.string "What could they want with the old\n"
	.string "NEW MAUVILLE?$"

MauvilleCity_Text_WomanTeamMagma:
	.string "I saw WATTSON dash toward the gray\n"
	.string "house with a very stern face.\p"
	.string "He's usually so cheerful. TEAM MAGMA\n"
	.string "must be really bad news.$"

MauvilleCity_Text_RichBoyTeamMagma:
	.string "The GYM is closed! I was dying to\n"
	.string "try my POKéMON on WATTSON.\p"
	.string "Everything's TEAM MAGMA's fault!$"
