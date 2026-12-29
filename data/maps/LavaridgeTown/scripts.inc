LavaridgeTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LavaridgeTown_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, LavaridgeTown_OnFrame
	.byte 0

LavaridgeTown_OnTransition:
	setflag FLAG_VISITED_LAVARIDGE_TOWN
	call_if_set FLAG_WHITEOUT_TO_LAVARIDGE, LavaridgeTown_EventScript_ClearLavaridgeWhiteOut
	setflag FLAG_HIDE_LAVARIDGE_TOWN_WALLY
	call_if_set FLAG_DEFEATED_LAVARIDGE_GYM, LavaridgeTown_EventScript_SetUpWally
	end

LavaridgeTown_OnFrame:
	map_script_2 VAR_TEMP_1, 1, LavaridgeTown_EventScript_WallyOutsideGym
	map_script_2 VAR_TEMP_1, 2, LavaridgeTown_EventScript_WallyOutsidePokemonCenter
	.2byte 0

@ Breezy Emerald: after Flannery, Wally runs up to the player outside the Gym, heals
@ the party and battles; once beaten he gives HM04 Strength. After a loss, or if the
@ player comes back to town without having met him, he waits by the Pokemon Center.
@ VAR_LAVARIDGE_TOWN_STATE: 0 not met, 1 battled but not beaten, 2 the player asked
@ for more time (he no longer stops the player), 3 beaten.
LavaridgeTown_EventScript_SetUpWally::
	goto_if_set FLAG_RECEIVED_HM_STRENGTH, LavaridgeTown_EventScript_SetUpWallyEnd
	getplayerxy VAR_TEMP_2, VAR_TEMP_3
	goto_if_ne VAR_LAVARIDGE_TOWN_STATE, 0, LavaridgeTown_EventScript_SetUpWallyWaiting
	goto_if_ne VAR_TEMP_2, 5, LavaridgeTown_EventScript_SetUpWallyWaiting
	goto_if_lt VAR_TEMP_3, 15, LavaridgeTown_EventScript_SetUpWallyWaiting
	setvar VAR_TEMP_1, 1
	return

LavaridgeTown_EventScript_SetUpWallyWaiting::
	clearflag FLAG_HIDE_LAVARIDGE_TOWN_WALLY
	goto_if_eq VAR_LAVARIDGE_TOWN_STATE, 2, LavaridgeTown_EventScript_SetUpWallyEnd
	goto_if_ne VAR_TEMP_2, 9, LavaridgeTown_EventScript_SetUpWallyEnd
	goto_if_lt VAR_TEMP_3, 6, LavaridgeTown_EventScript_SetUpWallyEnd
	goto_if_gt VAR_TEMP_3, 7, LavaridgeTown_EventScript_SetUpWallyEnd
	setvar VAR_TEMP_1, 2
LavaridgeTown_EventScript_SetUpWallyEnd::
	return

LavaridgeTown_EventScript_WallyOutsideGym::
	lockall
	setvar VAR_TEMP_1, 0
	setobjectxyperm LOCALID_LAVARIDGE_WALLY, 13, 16
	addobject LOCALID_LAVARIDGE_WALLY
	playbgm MUS_FOLLOW_ME, FALSE
	delay 30
	applymovement LOCALID_LAVARIDGE_WALLY, LavaridgeTown_Movement_WallyRunToPlayer
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	goto LavaridgeTown_EventScript_WallyFirstBattle
	end

LavaridgeTown_EventScript_WallyOutsidePokemonCenter::
	lockall
	setvar VAR_TEMP_1, 0
	playbgm MUS_FOLLOW_ME, FALSE
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	goto LavaridgeTown_EventScript_WallyChallenge
	end

LavaridgeTown_EventScript_Wally::
	lockall
	faceplayer
	playbgm MUS_FOLLOW_ME, FALSE
	goto LavaridgeTown_EventScript_WallyChallenge
	end

LavaridgeTown_EventScript_WallyChallenge::
	goto_if_eq VAR_LAVARIDGE_TOWN_STATE, 0, LavaridgeTown_EventScript_WallyFirstBattle
	call_if_eq VAR_LAVARIDGE_TOWN_STATE, 1, LavaridgeTown_EventScript_WallyAskAfterLoss
	call_if_eq VAR_LAVARIDGE_TOWN_STATE, 2, LavaridgeTown_EventScript_WallyAskAgain
	goto_if_eq VAR_RESULT, NO, LavaridgeTown_EventScript_WallyWaits
	msgbox LavaridgeTown_Text_WallyLetMeHeal, MSGBOX_DEFAULT
	goto LavaridgeTown_EventScript_WallyHealAndBattle
	end

LavaridgeTown_EventScript_WallyAskAfterLoss::
	msgbox LavaridgeTown_Text_WallyIReallyWon, MSGBOX_YESNO
	return

LavaridgeTown_EventScript_WallyAskAgain::
	msgbox LavaridgeTown_Text_WallyAreYouReady, MSGBOX_YESNO
	return

LavaridgeTown_EventScript_WallyWaits::
	setvar VAR_LAVARIDGE_TOWN_STATE, 2
	msgbox LavaridgeTown_Text_WallyIllWait, MSGBOX_DEFAULT
	closemessage
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end

LavaridgeTown_EventScript_WallyFirstBattle::
	msgbox LavaridgeTown_Text_WallyIntro, MSGBOX_DEFAULT
	goto LavaridgeTown_EventScript_WallyHealAndBattle
	end

LavaridgeTown_EventScript_WallyHealAndBattle::
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox LavaridgeTown_Text_WallyHereICome, MSGBOX_DEFAULT
	@ A loss always brings the player back to this town
	setrespawn HEAL_LOCATION_LAVARIDGE_TOWN
	setvar VAR_LAVARIDGE_TOWN_STATE, 1
	trainerbattle_no_intro TRAINER_WALLY_LAVARIDGE, LavaridgeTown_Text_WallyDefeat
	msgbox LavaridgeTown_Text_WallyGiveStrength, MSGBOX_DEFAULT
	giveitem ITEM_HM_STRENGTH
	setflag FLAG_RECEIVED_HM_STRENGTH
	msgbox LavaridgeTown_Text_WallyExplainStrength, MSGBOX_DEFAULT
	closemessage
	delay 30
	setfieldeffectargument 0, 1
	dofieldeffect FLDEFF_NPCFLY_OUT
	delay 15
	removeobject LOCALID_LAVARIDGE_WALLY
	waitfieldeffect FLDEFF_NPCFLY_OUT
	setvar VAR_LAVARIDGE_TOWN_STATE, 3
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end

LavaridgeTown_Movement_WallyRunToPlayer:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

LavaridgeTown_EventScript_ClearLavaridgeWhiteOut::
	clearflag FLAG_WHITEOUT_TO_LAVARIDGE
	return

LavaridgeTown_EventScript_HotSpringsTrigger::
	specialvar VAR_RESULT, GetPlayerFacingDirection
	goto_if_eq VAR_RESULT, DIR_SOUTH, LavaridgeTown_EventScript_EnteredHotSprings
	end

LavaridgeTown_EventScript_EnteredHotSprings::
	incrementgamestat GAME_STAT_ENTERED_HOT_SPRINGS
	end

LavaridgeTown_EventScript_ExpertM::
	msgbox LavaridgeTown_Text_HotSpringsNeverRunDry, MSGBOX_NPC
	end

LavaridgeTown_EventScript_OldMan::
	msgbox LavaridgeTown_Text_PokemonNippedBackside, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_Twin::
	msgbox LavaridgeTown_Text_BatheInHotSpringsEveryDay, MSGBOX_NPC
	end

LavaridgeTown_EventScript_HotSpringsOldWoman1::
	msgbox LavaridgeTown_Text_IfPokemonInHotSprings, MSGBOX_NPC
	end

LavaridgeTown_EventScript_HotSpringsOldWoman2::
	msgbox LavaridgeTown_Text_HotSpringsClaims, MSGBOX_NPC
	end

LavaridgeTown_EventScript_ExpertF::
	msgbox LavaridgeTown_Text_OhYouLikeHotSprings, MSGBOX_NPC
	end

LavaridgeTown_EventScript_EggWoman::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_LAVARIDGE_EGG, LavaridgeTown_EventScript_ReceivedEgg
	msgbox LavaridgeTown_Text_HaveEggWillYouTakeIt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LavaridgeTown_EventScript_DeclineEgg
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, LavaridgeTown_EventScript_NoRoomForEgg
	msgbox LavaridgeTown_Text_HopeYoullWalkPlentyWithEgg, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_LAVARIDGE_EGG
	playfanfare MUS_OBTAIN_ITEM
	message LavaridgeTown_Text_ReceivedTheEgg
	waitfanfare
	giveegg SPECIES_WYNAUT
	release
	end

LavaridgeTown_EventScript_ReceivedEgg::
	msgbox LavaridgeTown_Text_EverySoOftenEggFoundAtDayCare, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_NoRoomForEgg::
	msgbox LavaridgeTown_Text_NoRoomForThisEgg, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_DeclineEgg::
	msgbox LavaridgeTown_Text_AsYouWishThen, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_TownSign::
	msgbox LavaridgeTown_Text_TownSign, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_GymSign::
	msgbox LavaridgeTown_Text_GymSign, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_HerbShopSign::
	msgbox LavaridgeTown_Text_HerbShopSign, MSGBOX_SIGN
	end

LavaridgeTown_Text_HaveEggWillYouTakeIt:
	.string "I have here an EGG.\p"
	.string "I'd hoped to hatch it by covering it in\n"
	.string "hot sand by the hot springs.\l"
	.string "But that doesn't seem to be enough…\p"
	.string "I've heard it would be best if it were\n"
	.string "kept together with POKéMON and\l"
	.string "carried about.\p"
	.string "You are a TRAINER, yes?\n"
	.string "And your POKéMON radiate vitality.\p"
	.string "So, what say you?\n"
	.string "Will you take this EGG to hatch?$"

LavaridgeTown_Text_HopeYoullWalkPlentyWithEgg:
	.string "Good! I hope you'll walk plenty with\n"
	.string "this here EGG!$"

LavaridgeTown_Text_ReceivedTheEgg:
	.string "{PLAYER} received the EGG.$"

LavaridgeTown_Text_NoRoomForThisEgg:
	.string "Oh? You've too many POKéMON.\n"
	.string "There's no room for this EGG…$"

LavaridgeTown_Text_AsYouWishThen:
	.string "As you wish, then…\p"
	.string "If you have a change of heart about\n"
	.string "hatching this EGG, I will be here.$"

LavaridgeTown_Text_EverySoOftenEggFoundAtDayCare:
	.string "Every so often, an EGG will be found at\n"
	.string "the POKéMON DAY CARE.\p"
	.string "Or at least that's how the rumor goes.$"

LavaridgeTown_Text_HotSpringsNeverRunDry:
	.string "We draw as much hot water as we need,\n"
	.string "and yet the hot springs never run dry.\p"
	.string "Isn't it magical?\p"
	.string "These hot springs appear near active\n"
	.string "volcanoes. Veins of water under the\l"
	.string "ground are heated by magma to well up\l"
	.string "as hot springs.$"

LavaridgeTown_Text_PokemonNippedBackside:
	.string "Being buried in this hot sand is…\n"
	.string "Sigh…\p"
	.string "So warm and heavenly…\p"
	.string "Eh? Gyaah! Ouch!\p"
	.string "A POKéMON nipped my backside!$"

LavaridgeTown_Text_OhYouLikeHotSprings:
	.string "Oh, you like hot springs, do you?\p"
	.string "That's surprising for one as young\n"
	.string "as you.$"

LavaridgeTown_Text_BatheInHotSpringsEveryDay:
	.string "I bathe in the hot springs every day.\p"
	.string "I want to become a beautiful and strong\n"
	.string "GYM LEADER like FLANNERY.$"

LavaridgeTown_Text_IfPokemonInHotSprings:
	.string "If people put POKéMON in hot springs,\n"
	.string "it might be seriously strange.\p"
	.string "Why, it might be an electric bath, or\n"
	.string "a bubble bath, or even a lava bath…$"

LavaridgeTown_Text_HotSpringsClaims:
	.string "They're claiming that these hot springs\n"
	.string "are good for calming nervous tension,\l"
	.string "relieving aching muscles, solving\l"
	.string "romantic problems, and attracting\l"
	.string "money…$"

LavaridgeTown_Text_TownSign:
	.string "LAVARIDGE TOWN\p"
	.string "“POKéMON CENTER HOT SPRINGS\n"
	.string "An excellent place for relaxing!”$"

LavaridgeTown_Text_GymSign:
	.string "LAVARIDGE TOWN POKéMON GYM\n"
	.string "LEADER: FLANNERY\l"
	.string "“One with a fiery passion that burns!”$"

LavaridgeTown_Text_HerbShopSign:
	.string "POKéMON HERB SHOP\n"
	.string "“Bitter taste--better cure!”$"

LavaridgeTown_Text_WallyIntro:
	.string "WALLY: {PLAYER}! Wait for me!\p"
	.string "You got the HEAT BADGE, too?\n"
	.string "That's amazing!\p"
	.string "FLANNERY was so strong when I\n"
	.string "battled her… But my POKéMON never\l"
	.string "gave up, and we won!\p"
	.string "I really want you to see how much\n"
	.string "we've grown since ROUTE 119!\p"
	.string "Oh! But your POKéMON must be tired…\n"
	.string "Here, let me take care of them first.$"

LavaridgeTown_Text_WallyLetMeHeal:
	.string "WALLY: Great! First, let me take care\n"
	.string "of your POKéMON.$"

LavaridgeTown_Text_WallyHereICome:
	.string "WALLY: There! Now we can both do\n"
	.string "our best.\p"
	.string "Okay… Here I come!$"

LavaridgeTown_Text_WallyDefeat:
	.string "We gave it everything we had…\n"
	.string "And you still won!$"

LavaridgeTown_Text_WallyGiveStrength:
	.string "WALLY: Thank you, {PLAYER}!\n"
	.string "That was so much fun!\p"
	.string "My cousin's boyfriend digs tunnels.\n"
	.string "He taught us how to use STRENGTH,\l"
	.string "and my LOPUNNY loves it!\p"
	.string "So, um… I brought one for you, too!$"

LavaridgeTown_Text_WallyExplainStrength:
	.string "WALLY: With STRENGTH and the\n"
	.string "HEAT BADGE, your POKéMON can push\l"
	.string "even the biggest boulders!\p"
	.string "Oh, and guess what?\n"
	.string "I'm helping PROF. BIRCH with his\l"
	.string "fieldwork now!\p"
	.string "He says I notice things that\n"
	.string "others miss.\p"
	.string "I won't give up, {PLAYER}!\n"
	.string "Next time, we'll win!$"

LavaridgeTown_Text_WallyIReallyWon:
	.string "WALLY: I… I won?\n"
	.string "I really won!\p"
	.string "Let's battle again, {PLAYER}!\n"
	.string "Are you ready?$"

LavaridgeTown_Text_WallyAreYouReady:
	.string "WALLY: {PLAYER}! Are you ready to\n"
	.string "battle again?$"

LavaridgeTown_Text_WallyIllWait:
	.string "WALLY: That's okay!\n"
	.string "I'll wait right here.\p"
	.string "I have something for you, too!$"
