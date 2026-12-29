MossdeepCity_StevensHouse_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, MossdeepCity_StevensHouse_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, MossdeepCity_StevensHouse_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MossdeepCity_StevensHouse_OnFrame
	.byte 0

MossdeepCity_StevensHouse_OnLoad:
	call_if_unset FLAG_SYS_GAME_CLEAR, MossdeepCity_StevensHouse_EventScript_HideStevensNote
	end

MossdeepCity_StevensHouse_EventScript_HideStevensNote::
	setmetatile 6, 4, METATILE_GenericBuilding_TableEdge, TRUE
	return

MossdeepCity_StevensHouse_OnTransition:
	call_if_eq VAR_STEVENS_HOUSE_STATE, 1, MossdeepCity_StevensHouse_EventScript_SetTrioPos
	call_if_eq VAR_STEVENS_HOUSE_STATE, 2, MossdeepCity_StevensHouse_EventScript_SetStevenPos
	end

MossdeepCity_StevensHouse_EventScript_SetTrioPos::
	call Common_EventScript_SetupRivalGfxId
	setobjectxyperm LOCALID_STEVENS_HOUSE_STEVEN, 3, 5
	setobjectmovementtype LOCALID_STEVENS_HOUSE_STEVEN, MOVEMENT_TYPE_FACE_DOWN
	return

MossdeepCity_StevensHouse_EventScript_SetStevenPos::
	setobjectxyperm LOCALID_STEVENS_HOUSE_STEVEN, 6, 5
	setobjectmovementtype LOCALID_STEVENS_HOUSE_STEVEN, MOVEMENT_TYPE_FACE_UP
	return

MossdeepCity_StevensHouse_OnFrame:
	map_script_2 VAR_STEVENS_HOUSE_STATE, 1, MossdeepCity_StevensHouse_EventScript_TrioMeeting
	.2byte 0

@ Breezy Emerald: after the meeting on Route 130, Steven, the rival and Wally wait
@ here. Steven gives HM05 Rock Climb and sends the three to the Gym, Lilycove City
@ and Mt. Pyre. FLAG_RECEIVED_HM_DIVE marks this scene as done.
MossdeepCity_StevensHouse_EventScript_TrioMeeting::
	lockall
	applymovement LOCALID_PLAYER, MossdeepCity_StevensHouse_Movement_PlayerEnter
	waitmovement 0
	msgbox MossdeepCity_StevensHouse_Text_StevenWereAllHere, MSGBOX_DEFAULT
	msgbox MossdeepCity_StevensHouse_Text_StevenRayquazaRecords, MSGBOX_DEFAULT
	applymovement LOCALID_STEVENS_HOUSE_STEVEN, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_STEVENS_HOUSE_RIVAL, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MossdeepCity_StevensHouse_Text_RivalWhatAreWeWaitingFor, MSGBOX_DEFAULT
	msgbox MossdeepCity_StevensHouse_Text_StevenTowerIsSealed, MSGBOX_DEFAULT
	applymovement LOCALID_STEVENS_HOUSE_STEVEN, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_STEVENS_HOUSE_WALLY, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox MossdeepCity_StevensHouse_Text_WallyPathIsSteep, MSGBOX_DEFAULT
	applymovement LOCALID_STEVENS_HOUSE_STEVEN, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox MossdeepCity_StevensHouse_Text_StevenYoullNeedThis, MSGBOX_DEFAULT
	giveitem ITEM_HM_ROCK_CLIMB
	setflag FLAG_RECEIVED_HM_DIVE
	setflag FLAG_OMIT_DIVE_FROM_STEVEN_LETTER
	msgbox MossdeepCity_StevensHouse_Text_StevenWhereToGo, MSGBOX_DEFAULT
	msgbox MossdeepCity_StevensHouse_Text_StevenKeepWatch, MSGBOX_DEFAULT
	applymovement LOCALID_STEVENS_HOUSE_RIVAL, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_STEVENS_HOUSE_WALLY, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox MossdeepCity_StevensHouse_Text_RivalMeetInLilycove, MSGBOX_DEFAULT
	msgbox MossdeepCity_StevensHouse_Text_WallyDoMyBest, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_EXIT
	removeobject LOCALID_STEVENS_HOUSE_STEVEN
	removeobject LOCALID_STEVENS_HOUSE_RIVAL
	removeobject LOCALID_STEVENS_HOUSE_WALLY
	delay 30
	fadescreen FADE_FROM_BLACK
	setflag FLAG_HIDE_MOSSDEEP_CITY_SCOTT
	setvar VAR_STEVENS_HOUSE_STATE, 2
	releaseall
	end

MossdeepCity_StevensHouse_Movement_PlayerEnter:
	walk_up
	step_end

MossdeepCity_StevensHouse_EventScript_BeldumPokeball::
	lockall
	msgbox MossdeepCity_StevensHouse_Text_TakeBallContainingBeldum, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_StevensHouse_EventScript_LeaveBeldum
	goto MossdeepCity_StevensHouse_EventScript_GiveBeldum
	end

MossdeepCity_StevensHouse_EventScript_LeaveBeldum::
	msgbox MossdeepCity_StevensHouse_Text_LeftPokeBallWhereItWas, MSGBOX_DEFAULT
	releaseall
	end

MossdeepCity_StevensHouse_EventScript_GiveBeldum::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_BELDUM
	givemon SPECIES_BELDUM, 5
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, MossdeepCity_StevensHouse_EventScript_SendBeldumParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, MossdeepCity_StevensHouse_EventScript_SendBeldumPC
	goto Common_EventScript_NoMoreRoomForPokemon
	end

MossdeepCity_StevensHouse_EventScript_SendBeldumParty::
	call MossdeepCity_StevensHouse_EventScript_ReceivedBeldumFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_StevensHouse_EventScript_ReceivedBeldum
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto MossdeepCity_StevensHouse_EventScript_ReceivedBeldum
	end

MossdeepCity_StevensHouse_EventScript_SendBeldumPC::
	call MossdeepCity_StevensHouse_EventScript_ReceivedBeldumFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_StevensHouse_EventScript_BeldumTransferredToPC
	call Common_EventScript_NameReceivedBoxMon
	goto MossdeepCity_StevensHouse_EventScript_BeldumTransferredToPC
	end

MossdeepCity_StevensHouse_EventScript_BeldumTransferredToPC::
	call Common_EventScript_TransferredToPC
	goto MossdeepCity_StevensHouse_EventScript_ReceivedBeldum
	end

MossdeepCity_StevensHouse_EventScript_ReceivedBeldumFanfare::
	bufferspeciesname STR_VAR_2, SPECIES_BELDUM
	removeobject LOCALID_STEVENS_HOUSE_BALL
	playfanfare MUS_OBTAIN_ITEM
	message MossdeepCity_StevensHouse_Text_ObtainedBeldum
	waitmessage
	waitfanfare
	bufferspeciesname STR_VAR_1, SPECIES_BELDUM
	return

MossdeepCity_StevensHouse_EventScript_ReceivedBeldum::
	setflag FLAG_HIDE_MOSSDEEP_CITY_STEVENS_HOUSE_BELDUM_POKEBALL
	setflag FLAG_RECEIVED_BELDUM
	releaseall
	end

MossdeepCity_StevensHouse_EventScript_RockDisplay::
	msgbox MossdeepCity_StevensHouse_Text_CollectionOfRareRocks, MSGBOX_SIGN
	end

MossdeepCity_StevensHouse_EventScript_Steven::
	msgbox MossdeepCity_StevensHouse_Text_UnderwateCavernBetweenMossdeepSootopolis, MSGBOX_NPC
	end

MossdeepCity_StevensHouse_EventScript_Letter::
	lockall
	msgbox MossdeepCity_StevensHouse_Text_LetterFromSteven, MSGBOX_DEFAULT
	releaseall
	end

MossdeepCity_StevensHouse_Text_UnderwateCavernBetweenMossdeepSootopolis:
	.string "STEVEN: Apparently, there's an\n"
	.string "underwater cavern between\l"
	.string "MOSSDEEP and SOOTOPOLIS.\p"
	.string "You know, the one that CAPT. STERN\n"
	.string "found in his submarine.$"

MossdeepCity_StevensHouse_Text_TakeBallContainingBeldum:
	.string "{PLAYER} checked the POKé BALL.\p"
	.string "It contained the POKéMON\n"
	.string "BELDUM.\p"
	.string "Take the POKé BALL?$"

MossdeepCity_StevensHouse_Text_ObtainedBeldum:
	.string "{PLAYER} obtained a BELDUM.$"

@ Unused
MossdeepCity_StevensHouse_Text_NoSpaceForAnotherMon:
	.string "There is no space for another POKéMON.$"

MossdeepCity_StevensHouse_Text_LeftPokeBallWhereItWas:
	.string "{PLAYER} left the POKé BALL where\n"
	.string "it was.$"

MossdeepCity_StevensHouse_Text_LetterFromSteven:
	.string "It's a letter.\p"
	.string "… … … … … …\p"
	.string "To {PLAYER}{KUN}…\p"
	.string "I've decided to do a little soul-\n"
	.string "searching and train on the road.\p"
	.string "I don't plan to return home for some\n"
	.string "time.\p"
	.string "I have a favor to ask of you.\p"
	.string "I want you to take the POKé BALL on\n"
	.string "the desk.\p"
	.string "Inside it is a BELDUM, my favorite\n"
	.string "POKéMON.\p"
	.string "I'm counting on you.\p"
	.string "May our paths cross someday.\p"
	.string "STEVEN STONE$"

MossdeepCity_StevensHouse_Text_CollectionOfRareRocks:
	.string "It's a collection of rare rocks and\n"
	.string "stones assembled by STEVEN.$"

MossdeepCity_StevensHouse_Text_StevenWereAllHere:
	.string "STEVEN: Good, we're all here.$"

MossdeepCity_StevensHouse_Text_StevenRayquazaRecords:
	.string "STEVEN: I found it in the old records.\p"
	.string "RAYQUAZA is said to sleep at the top\n"
	.string "of the SKY PILLAR.\p"
	.string "It's a tower in the sea near\n"
	.string "PACIFIDLOG TOWN.$"

MossdeepCity_StevensHouse_Text_RivalWhatAreWeWaitingFor:
	.string "{RIVAL}: Then what are we waiting for?$"

MossdeepCity_StevensHouse_Text_StevenTowerIsSealed:
	.string "STEVEN: The tower is sealed.\p"
	.string "Only the guardians of MT. PYRE know\n"
	.string "how to open it.\p"
	.string "They live at the summit.$"

MossdeepCity_StevensHouse_Text_WallyPathIsSteep:
	.string "WALLY: MT. PYRE…\n"
	.string "The path to the top is so steep…$"

MossdeepCity_StevensHouse_Text_StevenYoullNeedThis:
	.string "STEVEN: That's why you'll need this.$"

MossdeepCity_StevensHouse_Text_StevenWhereToGo:
	.string "STEVEN: To use ROCK CLIMB, you need\n"
	.string "the MIND BADGE.\p"
	.string "Challenge TATE and LIZA at the GYM\n"
	.string "here first.\p"
	.string "Then go to LILYCOVE CITY.\n"
	.string "MT. PYRE is just beyond it.$"

MossdeepCity_StevensHouse_Text_StevenKeepWatch:
	.string "STEVEN: I'll go to the SKY PILLAR\n"
	.string "and keep watch.\p"
	.string "If ARCHIE or MAXIE get there first,\n"
	.string "it's over.$"

MossdeepCity_StevensHouse_Text_RivalMeetInLilycove:
	.string "{RIVAL}: Let's meet in LILYCOVE,\n"
	.string "{PLAYER}!$"

MossdeepCity_StevensHouse_Text_WallyDoMyBest:
	.string "WALLY: I'll do my best, too!$"
