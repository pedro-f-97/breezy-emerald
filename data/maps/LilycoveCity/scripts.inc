LilycoveCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LilycoveCity_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, LilycoveCity_OnLoad
	.byte 0

LilycoveCity_OnTransition:
	setflag FLAG_VISITED_LILYCOVE_CITY
	setvar VAR_CONTEST_HALL_STATE, 0
	setflag FLAG_HIDE_LILYCOVE_CONTEST_HALL_REPORTER
	call_if_set FLAG_SYS_WEATHER_CTRL, Common_EventScript_SetAbnormalWeather
	call Common_EventScript_SetupRivalGfxId
	call LilycoveCity_EventScript_SetUpRivalAndWally
	end

LilycoveCity_OnLoad:
	@ Breezy Emerald: the Wailmer stay until Tate and Liza are beaten
	call_if_unset FLAG_BADGE07_GET, LilycoveCity_EventScript_SetWailmerMetatiles
	end

LilycoveCity_EventScript_SetWailmerMetatiles::
	setmetatile 76, 12, METATILE_Lilycove_Wailmer0, TRUE
	setmetatile 77, 12, METATILE_Lilycove_Wailmer1, TRUE
	setmetatile 76, 13, METATILE_Lilycove_Wailmer2, TRUE
	setmetatile 77, 13, METATILE_Lilycove_Wailmer3, TRUE
	setmetatile 76, 14, METATILE_Lilycove_Wailmer0_Alt, TRUE
	setmetatile 77, 14, METATILE_Lilycove_Wailmer1_Alt, TRUE
	setmetatile 76, 15, METATILE_Lilycove_Wailmer2, TRUE
	setmetatile 77, 15, METATILE_Lilycove_Wailmer3, TRUE
	setmetatile 77, 16, METATILE_Lilycove_Wailmer0_Alt, TRUE
	setmetatile 78, 16, METATILE_Lilycove_Wailmer1_Alt, TRUE
	setmetatile 77, 17, METATILE_Lilycove_Wailmer2, TRUE
	setmetatile 78, 17, METATILE_Lilycove_Wailmer3, TRUE
	return

@ Breezy Emerald: after Steven's house and the Mossdeep Gym, the rival and Wally wait
@ by the way to Route 121 and Wally battles the player before they go to Mt. Pyre.
@ VAR_LILYCOVE_CITY_STATE: 0 not met, 1 battled but not beaten, 2 the player asked for
@ more time (they no longer stop the player), 3 beaten.
LilycoveCity_EventScript_SetUpRivalAndWally::
	setflag FLAG_HIDE_LILYCOVE_CITY_RIVAL
	setflag FLAG_HIDE_LILYCOVE_CITY_WALLY
	goto_if_unset FLAG_RECEIVED_HM_DIVE, Common_EventScript_NopReturn
	goto_if_unset FLAG_BADGE07_GET, Common_EventScript_NopReturn
	goto_if_ge VAR_LILYCOVE_CITY_STATE, 3, Common_EventScript_NopReturn
	clearflag FLAG_HIDE_LILYCOVE_CITY_RIVAL
	clearflag FLAG_HIDE_LILYCOVE_CITY_WALLY
	goto_if_eq VAR_LILYCOVE_CITY_STATE, 2, Common_EventScript_NopReturn
	setvar VAR_TEMP_1, 1
	return

LilycoveCity_EventScript_WallyTrigger::
	lockall
	setvar VAR_TEMP_1, 0
	setvar VAR_TEMP_2, 1  @ all three are in place to walk away west
	playse SE_PIN
	applymovement LOCALID_LILYCOVE_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	getplayerxy VAR_TEMP_3, VAR_TEMP_4
	call_if_eq VAR_TEMP_4, 15, LilycoveCity_EventScript_PlayerToRow15
	call_if_eq VAR_TEMP_4, 16, LilycoveCity_EventScript_PlayerToRow16
	call_if_eq VAR_TEMP_4, 18, LilycoveCity_EventScript_PlayerToRow18
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_LILYCOVE_RIVAL, LilycoveCity_Movement_ApproachPlayer
	applymovement LOCALID_LILYCOVE_WALLY, LilycoveCity_Movement_ApproachPlayer
	waitmovement 0
	goto LilycoveCity_EventScript_WallyChallenge
	end

LilycoveCity_EventScript_PlayerToRow15::
	applymovement LOCALID_PLAYER, LilycoveCity_Movement_PlayerDown2
	waitmovement 0
	return

LilycoveCity_EventScript_PlayerToRow16::
	applymovement LOCALID_PLAYER, LilycoveCity_Movement_PlayerDown1
	waitmovement 0
	return

LilycoveCity_EventScript_PlayerToRow18::
	applymovement LOCALID_PLAYER, LilycoveCity_Movement_PlayerUp1
	waitmovement 0
	return

LilycoveCity_EventScript_Rival::
LilycoveCity_EventScript_Wally::
	lockall
	faceplayer
	setvar VAR_TEMP_1, 0
	setvar VAR_TEMP_2, 0
	goto LilycoveCity_EventScript_WallyChallenge
	end

LilycoveCity_EventScript_WallyChallenge::
	playbgm MUS_FOLLOW_ME, FALSE
	goto_if_eq VAR_LILYCOVE_CITY_STATE, 0, LilycoveCity_EventScript_WallyFirstBattle
	call_if_eq VAR_LILYCOVE_CITY_STATE, 1, LilycoveCity_EventScript_WallyAskAfterLoss
	call_if_eq VAR_LILYCOVE_CITY_STATE, 2, LilycoveCity_EventScript_WallyAskAgain
	goto_if_eq VAR_RESULT, NO, LilycoveCity_EventScript_WallyWaits
	goto LilycoveCity_EventScript_WallyHealAndBattle
	end

LilycoveCity_EventScript_WallyAskAfterLoss::
	msgbox LilycoveCity_Text_WallyIWon, MSGBOX_YESNO
	return

LilycoveCity_EventScript_WallyAskAgain::
	msgbox LilycoveCity_Text_WallyAreYouReady, MSGBOX_YESNO
	return

LilycoveCity_EventScript_WallyWaits::
	setvar VAR_LILYCOVE_CITY_STATE, 2
	msgbox LilycoveCity_Text_WallyTakeYourTime, MSGBOX_DEFAULT
	closemessage
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end

LilycoveCity_EventScript_WallyFirstBattle::
	msgbox LilycoveCity_Text_RivalGotMindBadge, MSGBOX_DEFAULT
	msgbox LilycoveCity_Text_WallyTateAndLiza, MSGBOX_DEFAULT
	msgbox LilycoveCity_Text_WallyIntro, MSGBOX_DEFAULT
	goto LilycoveCity_EventScript_WallyHealAndBattle
	end

LilycoveCity_EventScript_WallyHealAndBattle::
	msgbox LilycoveCity_Text_WallyLetMeHeal, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox LilycoveCity_Text_WallyHereICome, MSGBOX_DEFAULT
	@ A loss always brings the player back to this city
	setrespawn HEAL_LOCATION_LILYCOVE_CITY
	setvar VAR_LILYCOVE_CITY_STATE, 1
	trainerbattle_no_intro TRAINER_WALLY_LILYCOVE, LilycoveCity_Text_WallyDefeat
	msgbox LilycoveCity_Text_WallyWeCanDoThis, MSGBOX_DEFAULT
	msgbox LilycoveCity_Text_RivalLastOneIsASlowpoke, MSGBOX_DEFAULT
	msgbox LilycoveCity_Text_WallyWaitForMe, MSGBOX_DEFAULT
	closemessage
	setvar VAR_LILYCOVE_CITY_STATE, 3
	call_if_eq VAR_TEMP_2, 0, LilycoveCity_EventScript_RivalAndWallyFade
	call_if_eq VAR_TEMP_2, 1, LilycoveCity_EventScript_RivalAndWallyRunWest
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end

LilycoveCity_EventScript_RivalAndWallyFade::
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_LILYCOVE_RIVAL
	removeobject LOCALID_LILYCOVE_WALLY
	fadescreen FADE_FROM_BLACK
	return

LilycoveCity_EventScript_RivalAndWallyRunWest::
	applymovement LOCALID_LILYCOVE_RIVAL, LilycoveCity_Movement_RunWest
	delay 24
	applymovement LOCALID_LILYCOVE_WALLY, LilycoveCity_Movement_RunWest
	waitmovement 0
	removeobject LOCALID_LILYCOVE_RIVAL
	removeobject LOCALID_LILYCOVE_WALLY
	return

LilycoveCity_Movement_PlayerDown2:
	walk_down
LilycoveCity_Movement_PlayerDown1:
	walk_down
	step_end

LilycoveCity_Movement_PlayerUp1:
	walk_up
	step_end

LilycoveCity_Movement_ApproachPlayer:
	walk_right
	walk_right
	step_end

LilycoveCity_Movement_RunWest:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

LilycoveCity_EventScript_BerryGentleman::
	lock
	faceplayer
	dotimebasedevents
	goto_if_set FLAG_DAILY_LILYCOVE_RECEIVED_BERRY, LilycoveCity_EventScript_ReceivedBerry
	msgbox LilycoveCity_Text_BerrySuitsYou, MSGBOX_DEFAULT
	giverandomberry BERRY_ID_CHERI, BERRY_ID_SITRUS
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DAILY_LILYCOVE_RECEIVED_BERRY
	msgbox LilycoveCity_Text_BecauseYoureTrainer, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_ReceivedBerry::
	msgbox LilycoveCity_Text_PokeblocksSuitPokemon, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Man3::
	msgbox LilycoveCity_Text_ContestHallInTown, MSGBOX_NPC
	end

LilycoveCity_EventScript_Girl::
	msgbox LilycoveCity_Text_GoingToMoveDeleterForHMs, MSGBOX_NPC
	end

LilycoveCity_EventScript_RichBoy::
	msgbox LilycoveCity_Text_ImFromKanto, MSGBOX_NPC
	end

LilycoveCity_EventScript_Sailor2::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, LilycoveCity_EventScript_Sailor2WailmerGone
	msgbox LilycoveCity_Text_WailmerSettledInCove, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Sailor2WailmerGone::
	msgbox LilycoveCity_Text_WailmerLeftCove, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Woman2::
	lock
	faceplayer
	goto_if_set FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, LilycoveCity_EventScript_Woman2PokemonBack
	msgbox LilycoveCity_Text_SomeoneStoleMyPokemon, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Woman2PokemonBack::
	msgbox LilycoveCity_Text_MissingPokemonCameBack, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Man2::
	msgbox LilycoveCity_Text_ImArtDealer, MSGBOX_NPC
	end

LilycoveCity_EventScript_ExpertM1::
	msgbox LilycoveCity_Text_SeaRemainsForeverYoung, MSGBOX_SIGN
	end

LilycoveCity_EventScript_ExpertF::
	msgbox LilycoveCity_Text_SixtyYearsAgoHusbandProposed, MSGBOX_SIGN
	end

LilycoveCity_EventScript_ExpertM2::
	msgbox LilycoveCity_Text_SeaBreezeForOldBones, MSGBOX_NPC
	end

LilycoveCity_EventScript_Sailor1::
	msgbox LilycoveCity_Text_HeardTowerCalledSkyPillar, MSGBOX_NPC
	end

LilycoveCity_EventScript_FatMan::
	msgbox LilycoveCity_Text_SawTallTowerOnRoute131, MSGBOX_NPC
	end

LilycoveCity_EventScript_Man1::
	lockall
	msgbox LilycoveCity_Text_JustArrivedAndSawRarePokemon, MSGBOX_NPC
	applymovement LOCALID_LILYCOVE_MAN_1, Common_Movement_FaceOriginalDirection
	end

LilycoveCity_EventScript_Woman1::
	lockall
	msgbox LilycoveCity_Text_HoneymoonVowToSeeRarePokemon, MSGBOX_NPC
	applymovement LOCALID_LILYCOVE_WOMAN_1, Common_Movement_FaceOriginalDirection
	end

LilycoveCity_EventScript_CitySign::
	msgbox LilycoveCity_Text_CitySign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_ContestHallSign::
	msgbox LilycoveCity_Text_ContestHallSign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_MotelSign::
	msgbox LilycoveCity_Text_MotelSign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_MuseumSign::
	lockall
	specialvar VAR_0x8004, CountPlayerMuseumPaintings
	switch VAR_0x8004
	case 0, LilycoveCity_EventScript_MuseumSignNoPaintings
	msgbox LilycoveCity_Text_MuseumSignPlayersExhibit, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_EventScript_MuseumSignNoPaintings::
	msgbox LilycoveCity_Text_MuseumSign, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_EventScript_HarborSign::
	lockall
	goto_if_set FLAG_SYS_GAME_CLEAR, LilycoveCity_EventScript_HarborSignFerryReady
	msgbox LilycoveCity_Text_HarborSignUnderConstruction, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_EventScript_HarborSignFerryReady::
	msgbox LilycoveCity_Text_HarborSign, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_EventScript_TrainerFanClubSign::
	msgbox LilycoveCity_Text_TrainerFanClubSign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_DepartmentStoreSign::
	msgbox LilycoveCity_Text_DepartmentStoreSign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_MoveDeletersHouseSign::
	msgbox LilycoveCity_Text_MoveDeletersHouseSign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_SchoolKidM::
	lock
	faceplayer
	msgbox LilycoveCity_Text_DoYouKnowAboutBerryBlender, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, LilycoveCity_EventScript_KnowAboutBerryBlender
	call_if_eq VAR_RESULT, NO, LilycoveCity_EventScript_DontKnowAboutBerryBlender
	release
	end

LilycoveCity_EventScript_KnowAboutBerryBlender::
	msgbox LilycoveCity_Text_FasterSpinBetterPokeblocks, MSGBOX_DEFAULT
	return

LilycoveCity_EventScript_DontKnowAboutBerryBlender::
	msgbox LilycoveCity_Text_ExplainBerryBlender, MSGBOX_DEFAULT
	return

LilycoveCity_Text_ContestHallInTown:
	.string "There's a POKéMON CONTEST HALL\n"
	.string "right in this here town. \p"
	.string "That means well-raised POKéMON will\n"
	.string "come from all over the country.\p"
	.string "My heart swells with excitement!$"

LilycoveCity_Text_GoingToMoveDeleterForHMs:
	.string "I'm going to teach my POKéMON some new\n"
	.string "moves for entering a CONTEST.\p"
	.string "So, I'm going to see the MOVE DELETER\n"
	.string "and make it forget HM moves.$"

LilycoveCity_Text_ImFromKanto:
	.string "I came from KANTO.\p"
	.string "The HOENN region is beautiful with\n"
	.string "all its water and verdant nature.\p"
	.string "Hunh? Wait a second…\p"
	.string "Could there be rare POKéMON that live\n"
	.string "only in this area?$"

LilycoveCity_Text_WailmerSettledInCove:
	.string "A bunch of WAILMER has settled in\n"
	.string "the cove.\p"
	.string "We SAILORS can't get our boats out\n"
	.string "to sea with them in the way!$"

LilycoveCity_Text_WailmerLeftCove:
	.string "Ahoy, did you know?\p"
	.string "The WAILMER have left the cove,\n"
	.string "so we can get our boats out again.$"

LilycoveCity_Text_SomeoneStoleMyPokemon:
	.string "I was taking a relaxing snooze at the\n"
	.string "seaside inn to the sound of waves…\p"
	.string "When someone stole my POKéMON!\p"
	.string "Who could have done such a thing?$"

LilycoveCity_Text_MissingPokemonCameBack:
	.string "My missing POKéMON…\n"
	.string "It came back without me noticing!$"

LilycoveCity_Text_ImArtDealer:
	.string "I'm an ART DEALER.\p"
	.string "I am a buyer and seller of fine art,\n"
	.string "especially paintings.\p"
	.string "I've heard that the MUSEUM here has\n"
	.string "magnificent works on exhibit…$"

LilycoveCity_Text_SeaRemainsForeverYoung:
	.string "Even as we grow old and wrinkled,\n"
	.string "the sea remains forever young with\l"
	.string "the vivid brilliance of life…\p"
	.string "Fwohoho fwohohohoho…$"

LilycoveCity_Text_SixtyYearsAgoHusbandProposed:
	.string "It was sixty years ago that my husband\n"
	.string "proposed to me here.\l"
	.string "The sea remains as beautiful as ever.\p"
	.string "Mufufufu mufufufufufu…$"

LilycoveCity_Text_SeaBreezeForOldBones:
	.string "The sea breeze in this cove does\n"
	.string "wonders for these old bones.\p"
	.string "At my age, that's worth more than\n"
	.string "any treasure!$"

LilycoveCity_Text_CitySign:
	.string "LILYCOVE CITY\p"
	.string "“Where the land ends and the\n"
	.string "sea begins.”$"

LilycoveCity_Text_ContestHallSign:
	.string "POKéMON CONTEST HALL\n"
	.string "“The gathering place for TRAINERS!”$"

LilycoveCity_Text_MotelSign:
	.string "COVE LILY MOTEL\p"
	.string "“Remember us as COVE LILY of\n"
	.string "LILYCOVE.”$"

LilycoveCity_Text_MuseumSign:
	.string "LILYCOVE MUSEUM\p"
	.string "“POKéMON Masterpiece Collection\n"
	.string "on exhibit!”$"

LilycoveCity_Text_MuseumSignPlayersExhibit:
	.string "LILYCOVE MUSEUM\p"
	.string "“{PLAYER}'s POKéMON Collection\n"
	.string "on exhibit!”$"

LilycoveCity_Text_HarborSignUnderConstruction:
	.string "LILYCOVE CITY HARBOR\p"
	.string "“The ferry S.S. TIDAL is under\n"
	.string "construction in SLATEPORT CITY.\p"
	.string "“Service is scheduled to begin\n"
	.string "shortly.”$"

LilycoveCity_Text_HarborSign:
	.string "LILYCOVE CITY HARBOR\p"
	.string "“Enjoy a delightful cruise on\n"
	.string "the ferry S.S. TIDAL.”$"

LilycoveCity_Text_TrainerFanClubSign:
	.string "POKéMON TRAINER FAN CLUB\p"
	.string "The names of TRAINERS are scribbled\n"
	.string "all over the sign…$"

LilycoveCity_Text_DepartmentStoreSign:
	.string "LILYCOVE DEPARTMENT STORE\p"
	.string "“Overflowing with great merchandise\n"
	.string "and excitement!\p"
	.string "“A great place to find that something\n"
	.string "you need!”$"

LilycoveCity_Text_MoveDeletersHouseSign:
	.string "MOVE DELETER'S HOUSE\p"
	.string "“Unwanted POKéMON moves deleted.”$"

LilycoveCity_Text_DoYouKnowAboutBerryBlender:
	.string "Do you know about the machine\n"
	.string "BERRY BLENDER?$"

LilycoveCity_Text_FasterSpinBetterPokeblocks:
	.string "People have to work together to get it\n"
	.string "to spin faster.\p"
	.string "The faster you can make it spin, the\n"
	.string "better {POKEBLOCK}S you can get, I've heard.$"

LilycoveCity_Text_ExplainBerryBlender:
	.string "It's used for making a kind of candy\n"
	.string "called a {POKEBLOCK}.\p"
	.string "If you give a good {POKEBLOCK} to a POKéMON,\n"
	.string "its condition will improve by a lot.$"

LilycoveCity_Text_HeardTowerCalledSkyPillar:
	.string "I heard there's a tower somewhere out\n"
	.string "on the sea routes.\p"
	.string "It's called the SKY PILLAR, I hear.$"

LilycoveCity_Text_SawTallTowerOnRoute131:
	.string "I saw this tall tower somewhere\n"
	.string "around ROUTE 131.\p"
	.string "Could that possibly be…?$"

LilycoveCity_Text_JustArrivedAndSawRarePokemon:
	.string "We just arrived here on our\n"
	.string "honeymoon vacation.\p"
	.string "We happened to see a DRAGON-type\n"
	.string "POKéMON flying way up in the sky.\p"
	.string "Do cool POKéMON like that live in\n"
	.string "the HOENN region?$"

LilycoveCity_Text_HoneymoonVowToSeeRarePokemon:
	.string "On our honeymoon, we vowed to see as\n"
	.string "many rare POKéMON as we can.\p"
	.string "So we were delighted to see a rare\n"
	.string "POKéMON as soon as we arrived.\p"
	.string "I mean, we are totally happy!$"

LilycoveCity_Text_RivalGotMindBadge:
	.string "{RIVAL}: {PLAYER}!\n"
	.string "You got the MIND BADGE, too!$"

LilycoveCity_Text_WallyTateAndLiza:
	.string "WALLY: TATE and LIZA were so in sync…\n"
	.string "I almost lost!$"

LilycoveCity_Text_WallyIntro:
	.string "WALLY: {PLAYER}…\n"
	.string "Before we climb MT. PYRE, I want us\l"
	.string "to be ready.\p"
	.string "ARCHIE and MAXIE won't go easy on us.\p"
	.string "So please battle me, and don't\n"
	.string "hold back!$"

LilycoveCity_Text_WallyLetMeHeal:
	.string "WALLY: First, let me take care of\n"
	.string "your POKéMON.$"

LilycoveCity_Text_WallyHereICome:
	.string "WALLY: There! Now we're both at\n"
	.string "our best.\p"
	.string "Okay… Here I come!$"

LilycoveCity_Text_WallyDefeat:
	.string "That's it… That's the strength\n"
	.string "we need!$"

LilycoveCity_Text_WallyWeCanDoThis:
	.string "WALLY: Thank you, {PLAYER}!\p"
	.string "I was scared of going up there, but\n"
	.string "now I know we can do this.$"

LilycoveCity_Text_RivalLastOneIsASlowpoke:
	.string "{RIVAL}: What a battle!\n"
	.string "Now nothing can stop us.\p"
	.string "MT. PYRE is on ROUTE 122, south of\n"
	.string "ROUTE 121.\p"
	.string "Last one to the summit is a SLOWPOKE!$"

LilycoveCity_Text_WallyWaitForMe:
	.string "WALLY: W-wait for me!$"

LilycoveCity_Text_WallyIWon:
	.string "WALLY: I won… But we need you at your\n"
	.string "best, {PLAYER}.\p"
	.string "Let's battle again!\n"
	.string "Are you ready?$"

LilycoveCity_Text_WallyAreYouReady:
	.string "WALLY: {PLAYER}!\n"
	.string "Are you ready for our battle now?$"

LilycoveCity_Text_WallyTakeYourTime:
	.string "WALLY: Okay. Take your time.\n"
	.string "We'll be right here.$"
