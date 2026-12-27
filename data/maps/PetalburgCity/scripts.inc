PetalburgCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PetalburgCity_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PetalburgCity_OnFrame
	.byte 0

PetalburgCity_OnTransition:
	setflag FLAG_VISITED_PETALBURG_CITY
	call_if_eq VAR_PETALBURG_CITY_STATE, 0, PetalburgCity_EventScript_MoveWallyToWestEntrance
	call_if_unset FLAG_NORMAN_RETURNED, PetalburgCity_EventScript_MoveGymBoyToGymDoor
	call_if_set FLAG_NORMAN_RETURNED, PetalburgCity_EventScript_ReadyGymAfterNormanReturned
	call_if_eq VAR_PETALBURG_CITY_STATE, 4, PetalburgCity_EventScript_MoveWallysDadToGym
	call_if_eq VAR_PETALBURG_GYM_STATE, 8, PetalburgCity_EventScript_SetGymDoorsUnlocked
	end

@ Breezy Emerald: Wally waits at the west entrance until the player battles him
PetalburgCity_EventScript_MoveWallyToWestEntrance::
	clearflag FLAG_HIDE_PETALBURG_CITY_WALLY
	setobjectxyperm LOCALID_PETALBURG_WALLY, 5, 11
	setobjectmovementtype LOCALID_PETALBURG_WALLY, MOVEMENT_TYPE_FACE_RIGHT
	return

@ Breezy Emerald: the Gym is closed while Norman is away; the Gym boy blocks the door
PetalburgCity_EventScript_MoveGymBoyToGymDoor::
	setobjectxyperm LOCALID_GYM_BOY, 15, 9
	setobjectmovementtype LOCALID_GYM_BOY, MOVEMENT_TYPE_FACE_DOWN
	return

@ Breezy Emerald: Norman's Gym is the second Gym; it is ready for his battle
@ as soon as Norman is back (no longer after four badges)
PetalburgCity_EventScript_ReadyGymAfterNormanReturned::
	goto_if_ge VAR_PETALBURG_GYM_STATE, 6, Common_EventScript_NopReturn
	setvar VAR_PETALBURG_GYM_STATE, 6
	call Common_EventScript_ReadyPetalburgGymForBattle
	return

@ Breezy Emerald: Wally's father walks up to the player leaving the Gym
PetalburgCity_EventScript_MoveWallysDadToGym::
	setobjectxyperm LOCALID_PETALBURG_WALLYS_DAD, 15, 11
	setobjectmovementtype LOCALID_PETALBURG_WALLYS_DAD, MOVEMENT_TYPE_FACE_UP
	return

PetalburgCity_EventScript_SetGymDoorsUnlocked::
	setvar VAR_PETALBURG_GYM_STATE, 7
	return

PetalburgCity_OnFrame:
	map_script_2 VAR_REGISTER_BIRCH_STATE, 0, PetalburgCity_EventScript_BirchCall
	map_script_2 VAR_PETALBURG_CITY_STATE, 4, PetalburgCity_EventScript_WallysDadGivesSurf
	.2byte 0

@ Breezy Emerald: Prof. Birch calls on the first arrival and is registered
PetalburgCity_EventScript_BirchCall::
	lockall
	pokenavcall PetalburgCity_Text_BirchPokenavCall
	waitmessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox MatchCall_Text_RegisteredBirch, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_PROF_BIRCH_MATCH_CALL
	setvar VAR_REGISTER_BIRCH_STATE, 2
	releaseall
	end

PetalburgCity_EventScript_WallysDadGivesSurf::
	lockall
	playse SE_PIN
	applymovement LOCALID_PETALBURG_WALLYS_DAD, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_PETALBURG_WALLYS_DAD, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PETALBURG_WALLYS_DAD, PetalburgCity_Movement_WallysDadApproachPlayer
	waitmovement 0
	msgbox PetalburgCity_Text_WallyIsADifferentBoy, MSGBOX_DEFAULT
	giveitem ITEM_HM_SURF
	setflag FLAG_RECEIVED_HM_SURF
	msgbox PetalburgCity_Text_WallyWouldBeGlad, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WALLYS_DAD, PetalburgCity_Movement_WallysDadLeave
	waitmovement 0
	removeobject LOCALID_PETALBURG_WALLYS_DAD
	setflag FLAG_HIDE_PETALBURG_CITY_WALLYS_DAD
	setvar VAR_PETALBURG_CITY_STATE, 5
	releaseall
	end

PetalburgCity_EventScript_Boy::
	lock
	faceplayer
	msgbox PetalburgCity_Text_WaterReflection, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_BOY, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

@ Breezy Emerald: rancher who trades a Miltank for a Tauros
PetalburgCity_EventScript_Rancher::
	lock
	faceplayer
	goto_if_set FLAG_PETALBURG_NPC_TRADE_COMPLETED, PetalburgCity_EventScript_RancherTradeCompleted
	ingame_trade INGAME_TRADE_MILTANK, PetalburgCity_Text_RancherWantsTauros, PetalburgCity_EventScript_RancherDeclineTrade, PetalburgCity_EventScript_RancherNotRequestedMon, PetalburgCity_Text_RancherTakeCareOfMiltank
	setflag FLAG_PETALBURG_NPC_TRADE_COMPLETED
	release
	end

PetalburgCity_EventScript_RancherDeclineTrade::
	msgbox PetalburgCity_Text_RancherDeclined, MSGBOX_DEFAULT
	release
	end

PetalburgCity_EventScript_RancherNotRequestedMon::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox PetalburgCity_Text_RancherNotTauros, MSGBOX_DEFAULT
	release
	end

PetalburgCity_EventScript_RancherTradeCompleted::
	msgbox PetalburgCity_Text_RancherHerdIsHappy, MSGBOX_DEFAULT
	release
	end

PetalburgCity_EventScript_WallysMom::
	msgbox PetalburgCity_Text_WhereIsWally, MSGBOX_NPC
	end

PetalburgCity_Movement_WallysDadApproachPlayer:
	walk_up
	step_end

PetalburgCity_Movement_WallysDadLeave:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

PetalburgCity_EventScript_GymSign::
	msgbox PetalburgCity_Text_GymSign, MSGBOX_SIGN
	end

PetalburgCity_EventScript_CitySign::
	msgbox PetalburgCity_Text_CitySign, MSGBOX_SIGN
	end

PetalburgCity_EventScript_Gentleman::
	msgbox PetalburgCity_Text_FullPartyExplanation, MSGBOX_NPC
	end

PetalburgCity_EventScript_WallyHouseSign::
	msgbox PetalburgCity_Text_WallyHouseSign, MSGBOX_SIGN
	end

@ Breezy Emerald: Wally battles the player the first time they head west
@ (replaces the Gym boy leading the player to the Gym and the catching tutorial)
PetalburgCity_EventScript_WallyBattle0::
	lockall
	setvar VAR_0x8008, 0
	goto PetalburgCity_EventScript_WallyBattle
	end

PetalburgCity_EventScript_WallyBattle1::
	lockall
	setvar VAR_0x8008, 1
	goto PetalburgCity_EventScript_WallyBattle
	end

PetalburgCity_EventScript_WallyBattle2::
	lockall
	setvar VAR_0x8008, 2
	goto PetalburgCity_EventScript_WallyBattle
	end

PetalburgCity_EventScript_WallyBattle3::
	lockall
	setvar VAR_0x8008, 3
	goto PetalburgCity_EventScript_WallyBattle
	end

PetalburgCity_EventScript_WallyBattle::
	applymovement LOCALID_PETALBURG_WALLY, Common_Movement_FacePlayer
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_PETALBURG_WALLY, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_PETALBURG_WALLY, Common_Movement_Delay48
	waitmovement 0
	playbgm MUS_FOLLOW_ME, FALSE
	call_if_eq VAR_0x8008, 0, PetalburgCity_EventScript_WallyApproachPlayer0
	call_if_eq VAR_0x8008, 1, PetalburgCity_EventScript_WallyApproachPlayer1
	call_if_eq VAR_0x8008, 2, PetalburgCity_EventScript_WallyApproachPlayer2
	call_if_eq VAR_0x8008, 3, PetalburgCity_EventScript_WallyApproachPlayer3
	msgbox PetalburgCity_Text_WallyIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_WALLY_PETALBURG, PetalburgCity_Text_WallyDefeated
	msgbox PetalburgCity_Text_WallyPostBattle, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_PETALBURG_WALLY
	setflag FLAG_HIDE_PETALBURG_CITY_WALLY
	setflag FLAG_HIDE_PETALBURG_CITY_WALLYS_MOM
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_RIVAL
	special InitBirchState
	setvar VAR_PETALBURG_CITY_STATE, 3
	setvar VAR_PETALBURG_GYM_STATE, 2
	fadescreenswapbuffers FADE_FROM_BLACK
	fadedefaultbgm
	releaseall
	end

PetalburgCity_EventScript_WallyApproachPlayer0::
	applymovement LOCALID_PETALBURG_WALLY, PetalburgCity_Movement_WallyApproachPlayer0
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	return

PetalburgCity_EventScript_WallyApproachPlayer1::
	applymovement LOCALID_PETALBURG_WALLY, PetalburgCity_Movement_WallyApproachPlayer1
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

PetalburgCity_EventScript_WallyApproachPlayer2::
	applymovement LOCALID_PETALBURG_WALLY, PetalburgCity_Movement_WallyApproachPlayer2
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	return

PetalburgCity_EventScript_WallyApproachPlayer3::
	applymovement LOCALID_PETALBURG_WALLY, PetalburgCity_Movement_WallyApproachPlayer3
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	return

PetalburgCity_Movement_WallyApproachPlayer0:
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

PetalburgCity_Movement_WallyApproachPlayer1:
	walk_right
	walk_right
	step_end

PetalburgCity_Movement_WallyApproachPlayer2:
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_down
	step_end

PetalburgCity_Movement_WallyApproachPlayer3:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_down
	step_end

PetalburgCity_EventScript_Scott0::
	lockall
	addobject LOCALID_PETALBURG_SCOTT
	setvar VAR_0x8008, 0
	setobjectxy LOCALID_PETALBURG_SCOTT, 13, 10
	goto PetalburgCity_EventScript_Scott
	end

PetalburgCity_EventScript_Scott1::
	lockall
	addobject LOCALID_PETALBURG_SCOTT
	setvar VAR_0x8008, 1
	setobjectxy LOCALID_PETALBURG_SCOTT, 13, 11
	goto PetalburgCity_EventScript_Scott
	end

PetalburgCity_EventScript_Scott2::
	lockall
	addobject LOCALID_PETALBURG_SCOTT
	setvar VAR_0x8008, 2
	setobjectxy LOCALID_PETALBURG_SCOTT, 13, 12
	goto PetalburgCity_EventScript_Scott
	end

PetalburgCity_EventScript_Scott3::
	lockall
	addobject LOCALID_PETALBURG_SCOTT
	setvar VAR_0x8008, 3
	setobjectxy LOCALID_PETALBURG_SCOTT, 13, 13
	goto PetalburgCity_EventScript_Scott
	end

PetalburgCity_EventScript_Scott::
	applymovement LOCALID_PETALBURG_SCOTT, PetalburgCity_Movement_ScottStartWalkLeft
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_PETALBURG_SCOTT, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_PETALBURG_SCOTT, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PETALBURG_SCOTT, PetalburgCity_Movement_ScottApproachPlayer
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	setvar VAR_SCOTT_STATE, 1
	msgbox PetalburgCity_Text_AreYouATrainer, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_SCOTT, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	msgbox PetalburgCity_Text_WellMaybeNot, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_SCOTT, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 30
	msgbox PetalburgCity_Text_ImLookingForTalentedTrainers, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_0x8008, 0, PetalburgCity_EventScript_ScottExit0
	call_if_eq VAR_0x8008, 1, PetalburgCity_EventScript_ScottExit1
	call_if_eq VAR_0x8008, 2, PetalburgCity_EventScript_ScottExit2
	call_if_eq VAR_0x8008, 3, PetalburgCity_EventScript_ScottExit3
	setvar VAR_SCOTT_PETALBURG_ENCOUNTER, 1
	removeobject LOCALID_PETALBURG_SCOTT
	releaseall
	end

PetalburgCity_EventScript_ScottExit0::
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_PlayerWatchScottExit0
	applymovement LOCALID_PETALBURG_SCOTT, PetalburgCity_Movement_ScottExit0
	waitmovement 0
	return

PetalburgCity_EventScript_ScottExit1::
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_PlayerWatchScottExit1
	applymovement LOCALID_PETALBURG_SCOTT, PetalburgCity_Movement_ScottExit1
	waitmovement 0
	return

PetalburgCity_EventScript_ScottExit2::
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_PlayerWatchScottExit2
	applymovement LOCALID_PETALBURG_SCOTT, PetalburgCity_Movement_ScottExit2
	waitmovement 0
	return

PetalburgCity_EventScript_ScottExit3::
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_PlayerWatchScottExit3
	applymovement LOCALID_PETALBURG_SCOTT, PetalburgCity_Movement_ScottExit3
	waitmovement 0
	return

PetalburgCity_Movement_ScottStartWalkLeft:
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

PetalburgCity_Movement_ScottApproachPlayer:
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

PetalburgCity_Movement_ScottExit0:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

PetalburgCity_Movement_PlayerWatchScottExit0:
	delay_16
	walk_in_place_faster_down
	delay_16
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

PetalburgCity_Movement_ScottExit1:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

PetalburgCity_Movement_PlayerWatchScottExit1:
	delay_16
	walk_in_place_faster_down
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

PetalburgCity_Movement_ScottExit2:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

PetalburgCity_Movement_PlayerWatchScottExit2:
	delay_16
	walk_in_place_faster_down
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

PetalburgCity_Movement_ScottExit3:
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

PetalburgCity_Movement_PlayerWatchScottExit3:
	delay_16
	walk_in_place_faster_up
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

PetalburgCity_EventScript_GymBoy::
	goto_if_unset FLAG_NORMAN_RETURNED, PetalburgCity_EventScript_GymBoyGymClosed
	msgbox PetalburgCity_Text_AreYouRookieTrainer, MSGBOX_NPC
	end

PetalburgCity_EventScript_GymBoyGymClosed::
	msgbox PetalburgCity_Text_GymIsClosed, MSGBOX_NPC
	end

@ Breezy Emerald: the Old Rod fisherman moved here from Dewford Town
PetalburgCity_EventScript_OldRodFisherman::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_OLD_ROD, PetalburgCity_EventScript_HowsFishing
	msgbox PetalburgCity_Text_GettingItchToFish, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, PetalburgCity_EventScript_GiveOldRod
	goto_if_eq VAR_RESULT, NO, PetalburgCity_EventScript_NotGettingItchToFish
	end

PetalburgCity_EventScript_GiveOldRod::
	msgbox PetalburgCity_Text_GiveYouOneOfMyRods, MSGBOX_DEFAULT
	giveitem ITEM_OLD_ROD
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_OLD_ROD
	msgbox PetalburgCity_Text_ThrowInFishingAdvice, MSGBOX_DEFAULT
	release
	end

PetalburgCity_EventScript_NotGettingItchToFish::
	msgbox PetalburgCity_Text_ThatsTooBadThen, MSGBOX_DEFAULT
	release
	end

PetalburgCity_EventScript_HowsFishing::
	message PetalburgCity_Text_HowsYourFishing
	waitmessage
	multichoice 20, 8, MULTI_HOWS_FISHING, TRUE
	goto_if_eq VAR_RESULT, 0, PetalburgCity_EventScript_FishingExcellent
	goto_if_eq VAR_RESULT, 1, PetalburgCity_EventScript_FishingNotSoGood
	end

PetalburgCity_EventScript_FishingExcellent::
	msgbox PetalburgCity_Text_GreatHaulInSomeBigOnes, MSGBOX_DEFAULT
	release
	end

PetalburgCity_EventScript_FishingNotSoGood::
	msgbox PetalburgCity_Text_FishingAdvice, MSGBOX_DEFAULT
	release
	end

PetalburgCity_Text_WhereIsWally:
	.string "Where has our WALLY gone?\p"
	.string "We have to leave for VERDANTURF TOWN\n"
	.string "very soon…$"

PetalburgCity_Text_AreYouRookieTrainer:
	.string "Hiya! Are you maybe…\n"
	.string "A rookie TRAINER?\p"
	.string "Do you know what POKéMON TRAINERS\n"
	.string "do when they reach a new town?\p"
	.string "They first check what kind of GYM\n"
	.string "is in the town.$"

PetalburgCity_Text_GymIsClosed:
	.string "Sorry, the GYM is closed right now.\p"
	.string "The GYM LEADER, NORMAN, left to look\n"
	.string "into the attacks by TEAM MAGMA\l"
	.string "and TEAM AQUA.\p"
	.string "Nobody knows when he'll be back…$"

PetalburgCity_Text_WallyIntro:
	.string "WALLY: Um… Excuse me!\n"
	.string "You're a POKéMON TRAINER, right?\p"
	.string "I'm WALLY. I'm a beginner TRAINER.\n"
	.string "I caught my first POKéMON recently…\l"
	.string "Two of them, actually!\p"
	.string "I'm moving to VERDANTURF TOWN soon.\n"
	.string "The air there is better for my health.\p"
	.string "But before I go…\n"
	.string "Will you battle me? Please!\p"
	.string "I want to see how strong\n"
	.string "my POKéMON and I can be!$"

PetalburgCity_Text_WallyDefeated:
	.string "I lost…\n"
	.string "But that was amazing!$"

PetalburgCity_Text_WallyPostBattle:
	.string "WALLY: My POKéMON did their best…\n"
	.string "Thank you for battling me!\p"
	.string "I'll train hard in VERDANTURF TOWN.\n"
	.string "Next time, I won't lose!$"

PetalburgCity_Text_WaterReflection:
	.string "My face is reflected in the water.\p"
	.string "It's a shining grin full of hope…\p"
	.string "Or it could be a look of somber silence\n"
	.string "struggling with fear…\p"
	.string "What do you see reflected in your face?$"

PetalburgCity_Text_FullPartyExplanation:
	.string "Let's say you have six POKéMON.\n"
	.string "If you catch another one…\p"
	.string "It is automatically sent to a STORAGE\n"
	.string "BOX over a PC connection.$"

PetalburgCity_Text_GymSign:
	.string "PETALBURG CITY POKéMON GYM\n"
	.string "LEADER: NORMAN\l"
	.string "“A man in pursuit of power!”$"

PetalburgCity_Text_CitySign:
	.string "PETALBURG CITY\n"
	.string "“Where people mingle with nature.”$"

PetalburgCity_Text_WallyHouseSign:
	.string "WALLY'S HOUSE$"

PetalburgCity_Text_AreYouATrainer:
	.string "Excuse me!\p"
	.string "Let me guess, from the way you're\n"
	.string "dressed, are you a POKéMON TRAINER?$"

PetalburgCity_Text_WellMaybeNot:
	.string "… … … … … …\p"
	.string "Well, maybe not.\n"
	.string "Your clothes aren't all that dirty.\p"
	.string "You're either a rookie TRAINER,\n"
	.string "or maybe you're just an ordinary kid.$"

PetalburgCity_Text_ImLookingForTalentedTrainers:
	.string "I'm roaming the land in search of\n"
	.string "talented TRAINERS.\p"
	.string "I'm sorry to have taken your time.$"

PetalburgCity_Text_GettingItchToFish:
	.string "This pond is a great fishing spot.\n"
	.string "Are you getting the itch to fish?$"

PetalburgCity_Text_GiveYouOneOfMyRods:
	.string "I hear you, and I like what\n"
	.string "you're saying!\p"
	.string "I'll give you one of my fishing RODS.$"

PetalburgCity_Text_ThrowInFishingAdvice:
	.string "And, as an added bonus, I'll even throw\n"
	.string "in a little fishing advice!\p"
	.string "First, you want to face the water,\n"
	.string "then use the ROD.\p"
	.string "Focus your mind…\n"
	.string "If you get a bite, pull on the ROD.\p"
	.string "Sometimes you can snag something\n"
	.string "immediately, but with bigger catches,\l"
	.string "you need to time the pulls on your ROD\l"
	.string "to haul them in.$"

PetalburgCity_Text_ThatsTooBadThen:
	.string "Oh, is that so?\n"
	.string "That's too bad, then.$"

PetalburgCity_Text_HowsYourFishing:
	.string "Yo!\n"
	.string "How's your fishing?$"

PetalburgCity_Text_GreatHaulInSomeBigOnes:
	.string "Is that right! That's great!\n"
	.string "Haul in some big ones!$"

PetalburgCity_Text_FishingAdvice:
	.string "Oh, hey, don't get down on yourself!\n"
	.string "I'll give you a little fishing advice.\p"
	.string "First, you want to face the water,\n"
	.string "then use the ROD.\p"
	.string "Focus your mind…\n"
	.string "If you get a bite, pull the ROD.\p"
	.string "Sometimes you can snag something\n"
	.string "immediately, but with bigger catches,\l"
	.string "you need to time the pulls on your ROD\l"
	.string "to haul them in.$"

PetalburgCity_Text_RancherWantsTauros:
	.string "I raise MILTANK on my farm, but my\n"
	.string "herd needs a {STR_VAR_1} to grow.\p"
	.string "If you bring me one, I'll gladly\n"
	.string "trade you one of my {STR_VAR_2}.\p"
	.string "Will you trade me a {STR_VAR_1}?$"

PetalburgCity_Text_RancherTakeCareOfMiltank:
	.string "Thank you! My MILTANK will be so\n"
	.string "happy.\p"
	.string "Take good care of that one.\n"
	.string "Her milk is the best around!$"

PetalburgCity_Text_RancherNotTauros:
	.string "Hm? That's not a {STR_VAR_1}.\n"
	.string "My herd needs a {STR_VAR_1}.$"

PetalburgCity_Text_RancherDeclined:
	.string "That's all right.\n"
	.string "If you find a {STR_VAR_1}, come back!$"

PetalburgCity_Text_RancherHerdIsHappy:
	.string "My herd is doing great since you\n"
	.string "brought me that TAUROS.\p"
	.string "Thanks again, kid!$"

PetalburgCity_Text_BirchPokenavCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "PROF. BIRCH: Hello, {PLAYER}{KUN}!\p"
	.string "{RIVAL} told me that you won\n"
	.string "your very first battle.\p"
	.string "That's quite something for\n"
	.string "a new TRAINER!\p"
	.string "Your mom gave me your number.\n"
	.string "Let me register you, too.\p"
	.string "That way, I can rate your POKéDEX\n"
	.string "while you're out in the field.\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

PetalburgCity_Text_WallyIsADifferentBoy:
	.string "{PLAYER}! I'm so glad I caught you.\p"
	.string "Ever since he battled you, WALLY has\n"
	.string "been a different boy.\p"
	.string "He trains every day, and he says he\n"
	.string "wants to be a TRAINER like you.\p"
	.string "I've never seen him so full of life.\n"
	.string "You inspired him, and I couldn't be\l"
	.string "happier.\p"
	.string "I'd like you to have this.$"

PetalburgCity_Text_WallyWouldBeGlad:
	.string "WALLY would be so happy to know you\n"
	.string "have it. Take care, {PLAYER}!$"
