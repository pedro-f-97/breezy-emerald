DeepPetalburgWoods_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, DeepPetalburgWoods_OnTransition
	.byte 0

DeepPetalburgWoods_OnTransition:
	call_if_eq VAR_DEEP_PETALBURG_WOODS_STATE, 1, DeepPetalburgWoods_EventScript_SetNormanAndMattFacing
	call_if_ne VAR_DEEP_PETALBURG_WOODS_STATE, 2, DeepPetalburgWoods_EventScript_HideAfterEventTrainers
	call_if_eq VAR_DEEP_PETALBURG_WOODS_STATE, 2, DeepPetalburgWoods_EventScript_ShowAfterEventTrainers
	end

@ The two Bug Catchers, Miles and Selene only appear after Team Aqua has left. Since this runs
@ when the map loads, they appear on the next visit, not right after the event.
DeepPetalburgWoods_EventScript_HideAfterEventTrainers::
	setflag FLAG_HIDE_DEEP_PETALBURG_WOODS_AFTER_EVENT
	return

DeepPetalburgWoods_EventScript_ShowAfterEventTrainers::
	clearflag FLAG_HIDE_DEEP_PETALBURG_WOODS_AFTER_EVENT
	return

@ While the player has not beaten Shelly, Norman and Matt stand facing each other
DeepPetalburgWoods_EventScript_SetNormanAndMattFacing::
	setobjectmovementtype LOCALID_DEEP_PETALBURG_WOODS_NORMAN, MOVEMENT_TYPE_FACE_LEFT
	setobjectmovementtype LOCALID_DEEP_PETALBURG_WOODS_MATT, MOVEMENT_TYPE_FACE_DOWN
	return

DeepPetalburgWoods_EventScript_BugCatcher1::
	trainerbattle_single TRAINER_LIAM, DeepPetalburgWoods_Text_LiamIntro, DeepPetalburgWoods_Text_LiamDefeat
	msgbox DeepPetalburgWoods_Text_LiamPostBattle, MSGBOX_AUTOCLOSE
	end

DeepPetalburgWoods_EventScript_BugCatcher2::
	trainerbattle_single TRAINER_RORY, DeepPetalburgWoods_Text_RoryIntro, DeepPetalburgWoods_Text_RoryDefeat
	msgbox DeepPetalburgWoods_Text_RoryPostBattle, MSGBOX_AUTOCLOSE
	end

DeepPetalburgWoods_EventScript_Miles::
	trainerbattle_single TRAINER_MILES, DeepPetalburgWoods_Text_MilesIntro, DeepPetalburgWoods_Text_MilesDefeat
	msgbox DeepPetalburgWoods_Text_MilesPostBattle, MSGBOX_AUTOCLOSE
	end

DeepPetalburgWoods_EventScript_Selene::
	trainerbattle_single TRAINER_SELENE, DeepPetalburgWoods_Text_SeleneIntro, DeepPetalburgWoods_Text_SeleneDefeat
	msgbox DeepPetalburgWoods_Text_SelenePostBattle, MSGBOX_AUTOCLOSE
	end

DeepPetalburgWoods_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_DEEP_PETALBURG_WOODS_1, DeepPetalburgWoods_Text_Grunt1Intro, DeepPetalburgWoods_Text_Grunt1Defeat
	msgbox DeepPetalburgWoods_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

DeepPetalburgWoods_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_DEEP_PETALBURG_WOODS_2, DeepPetalburgWoods_Text_Grunt2Intro, DeepPetalburgWoods_Text_Grunt2Defeat
	msgbox DeepPetalburgWoods_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

DeepPetalburgWoods_EventScript_Grunt3::
	trainerbattle_single TRAINER_GRUNT_DEEP_PETALBURG_WOODS_3, DeepPetalburgWoods_Text_Grunt3Intro, DeepPetalburgWoods_Text_Grunt3Defeat
	msgbox DeepPetalburgWoods_Text_Grunt3PostBattle, MSGBOX_AUTOCLOSE
	end

DeepPetalburgWoods_EventScript_Grunt4::
	trainerbattle_single TRAINER_GRUNT_DEEP_PETALBURG_WOODS_4, DeepPetalburgWoods_Text_Grunt4Intro, DeepPetalburgWoods_Text_Grunt4Defeat
	msgbox DeepPetalburgWoods_Text_Grunt4PostBattle, MSGBOX_AUTOCLOSE
	end

DeepPetalburgWoods_EventScript_Grunt5::
	trainerbattle_single TRAINER_GRUNT_DEEP_PETALBURG_WOODS_5, DeepPetalburgWoods_Text_Grunt5Intro, DeepPetalburgWoods_Text_Grunt5Defeat
	msgbox DeepPetalburgWoods_Text_Grunt5PostBattle, MSGBOX_AUTOCLOSE
	end

@ Matt and Shelly search the far side of the pond. The three triggers below them bring
@ the player in front of Shelly; Norman then walks in from the south, off-screen, and
@ challenges Matt (their battle is not shown) while the player battles Shelly.
DeepPetalburgWoods_EventScript_AdminsTrigger0::
	lockall
	applymovement LOCALID_PLAYER, DeepPetalburgWoods_Movement_PlayerToAdmins0
	waitmovement 0
	goto DeepPetalburgWoods_EventScript_AdminsScene

DeepPetalburgWoods_EventScript_AdminsTrigger1::
	lockall
	applymovement LOCALID_PLAYER, DeepPetalburgWoods_Movement_PlayerToAdmins1
	waitmovement 0
	goto DeepPetalburgWoods_EventScript_AdminsScene

DeepPetalburgWoods_EventScript_AdminsTrigger2::
	lockall
	applymovement LOCALID_PLAYER, DeepPetalburgWoods_Movement_PlayerToAdmins2
	waitmovement 0
	goto DeepPetalburgWoods_EventScript_AdminsScene

DeepPetalburgWoods_EventScript_AdminsScene::
	msgbox DeepPetalburgWoods_Text_ShellyNoOrbHere, MSGBOX_DEFAULT
	msgbox DeepPetalburgWoods_Text_MattKeepLooking, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_DEEP_PETALBURG_WOODS_MATT, Common_Movement_ExclamationMark
	applymovement LOCALID_DEEP_PETALBURG_WOODS_SHELLY, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_DEEP_PETALBURG_WOODS_MATT, Common_Movement_FaceDown
	applymovement LOCALID_DEEP_PETALBURG_WOODS_SHELLY, Common_Movement_FaceDown
	waitmovement 0
	msgbox DeepPetalburgWoods_Text_ShellyAKidFollowedUs, MSGBOX_DEFAULT
	msgbox DeepPetalburgWoods_Text_MattTakeYouOn, MSGBOX_DEFAULT
	msgbox DeepPetalburgWoods_Text_NormanHoldIt, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_HIDE_DEEP_PETALBURG_WOODS_NORMAN
	setobjectxyperm LOCALID_DEEP_PETALBURG_WOODS_NORMAN, 29, 27
	addobject LOCALID_DEEP_PETALBURG_WOODS_NORMAN
	applymovement LOCALID_DEEP_PETALBURG_WOODS_NORMAN, DeepPetalburgWoods_Movement_NormanArrives
	waitmovement 0
	setobjectxyperm LOCALID_DEEP_PETALBURG_WOODS_NORMAN, 35, 21
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_DEEP_PETALBURG_WOODS_NORMAN, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox DeepPetalburgWoods_Text_NormanIntroduction, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox DeepPetalburgWoods_Text_NormanTakesMatt, MSGBOX_DEFAULT
	msgbox DeepPetalburgWoods_Text_MattAGymLeader, MSGBOX_DEFAULT
	msgbox DeepPetalburgWoods_Text_ShellyKidIsMine, MSGBOX_DEFAULT
	closemessage
	setvar VAR_DEEP_PETALBURG_WOODS_STATE, 1
	goto DeepPetalburgWoods_EventScript_BattleShelly

@ After a loss, Norman, Matt and Shelly are still at the pond (variable 1);
@ talking to Shelly starts the battle again. There is no heal.
DeepPetalburgWoods_EventScript_Shelly::
	lockall
	faceplayer
	msgbox DeepPetalburgWoods_Text_ShellyBackForMore, MSGBOX_DEFAULT
	closemessage
	goto DeepPetalburgWoods_EventScript_BattleShelly

DeepPetalburgWoods_EventScript_Matt::
	msgbox DeepPetalburgWoods_Text_MattBusy, MSGBOX_NPC
	end

DeepPetalburgWoods_EventScript_Norman::
	msgbox DeepPetalburgWoods_Text_NormanBusy, MSGBOX_NPC
	end

DeepPetalburgWoods_EventScript_BattleShelly::
	trainerbattle_no_intro TRAINER_SHELLY_DEEP_PETALBURG_WOODS, DeepPetalburgWoods_Text_ShellyDefeat
	msgbox DeepPetalburgWoods_Text_ShellyThisIsntOver, MSGBOX_DEFAULT
	msgbox DeepPetalburgWoods_Text_MattWerePullingOut, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_DEEP_PETALBURG_WOODS_MATT
	removeobject LOCALID_DEEP_PETALBURG_WOODS_SHELLY
	removeobject LOCALID_DEEP_PETALBURG_WOODS_GRUNT_1
	removeobject LOCALID_DEEP_PETALBURG_WOODS_GRUNT_2
	removeobject LOCALID_DEEP_PETALBURG_WOODS_GRUNT_3
	removeobject LOCALID_DEEP_PETALBURG_WOODS_GRUNT_4
	removeobject LOCALID_DEEP_PETALBURG_WOODS_GRUNT_5
	setflag FLAG_HIDE_DEEP_PETALBURG_WOODS_MATT
	setflag FLAG_HIDE_DEEP_PETALBURG_WOODS_SHELLY
	setflag FLAG_HIDE_DEEP_PETALBURG_WOODS_GRUNTS
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox DeepPetalburgWoods_Text_NormanThankYou, MSGBOX_DEFAULT
	giveitem ITEM_SUPER_POTION, 2
	giveitem ITEM_ETHER, 2
	msgbox DeepPetalburgWoods_Text_NormanGoingBack, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_DEEP_PETALBURG_WOODS_NORMAN
	setflag FLAG_HIDE_DEEP_PETALBURG_WOODS_NORMAN
	setflag FLAG_HIDE_PETALBURG_WOODS_COMBEE_SWARM
	setflag FLAG_HIDE_PETALBURG_WOODS_DEEP_GRUNT
	setflag FLAG_NORMAN_RETURNED
	setvar VAR_DEEP_PETALBURG_WOODS_STATE, 2
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

DeepPetalburgWoods_Movement_PlayerToAdmins0:
	walk_up
	walk_up
	walk_left
	face_up
	step_end

DeepPetalburgWoods_Movement_PlayerToAdmins1:
	walk_up
	walk_left
	walk_up
	walk_left
	face_up
	step_end

DeepPetalburgWoods_Movement_PlayerToAdmins2:
	walk_up
	walk_left
	walk_up
	walk_left
	walk_left
	face_up
	step_end

DeepPetalburgWoods_Movement_NormanArrives:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

DeepPetalburgWoods_Text_Grunt1Intro:
	.string "Hey! How did a kid get in here?\n"
	.string "The ADMINS said nobody gets through!$"

DeepPetalburgWoods_Text_Grunt1Defeat:
	.string "Gah!\n"
	.string "Nobody gets through, they said…$"

DeepPetalburgWoods_Text_Grunt1PostBattle:
	.string "These woods are crawling with bugs.\n"
	.string "Why would the ORB be in a place\l"
	.string "like this?$"

DeepPetalburgWoods_Text_Grunt2Intro:
	.string "We poked the COMBEE hive, and now\n"
	.string "we can't get out the way we came.\p"
	.string "Don't think I'll let you pass\n"
	.string "on top of that!$"

DeepPetalburgWoods_Text_Grunt2Defeat:
	.string "This day keeps getting worse!$"

DeepPetalburgWoods_Text_Grunt2PostBattle:
	.string "That VESPIQUEN is furious.\n"
	.string "I'm not going near that corridor\l"
	.string "again.$"

DeepPetalburgWoods_Text_Grunt3Intro:
	.string "The ADMINS are by the pond.\n"
	.string "You're not getting any closer!$"

DeepPetalburgWoods_Text_Grunt3Defeat:
	.string "No way…\n"
	.string "I was supposed to keep watch!$"

DeepPetalburgWoods_Text_Grunt3PostBattle:
	.string "Go on, then.\n"
	.string "MATT and SHELLY will deal with you.$"

DeepPetalburgWoods_Text_Grunt4Intro:
	.string "I was told to search this dead end.\n"
	.string "All I found was you!$"

DeepPetalburgWoods_Text_Grunt4Defeat:
	.string "Not even a reward for my trouble…$"

DeepPetalburgWoods_Text_Grunt4PostBattle:
	.string "There's nothing here but bugs\n"
	.string "and that item over there.$"

DeepPetalburgWoods_Text_Grunt5Intro:
	.string "Lost? Me? Never!\n"
	.string "I'm just… guarding this spot!$"

DeepPetalburgWoods_Text_Grunt5Defeat:
	.string "Okay, okay!\n"
	.string "I was lost!$"

DeepPetalburgWoods_Text_Grunt5PostBattle:
	.string "Every path in here looks the same.\n"
	.string "How do you find your way?$"

DeepPetalburgWoods_Text_ShellyNoOrbHere:
	.string "SHELLY: Ahahaha… MATT, there's\n"
	.string "nothing in this pond but bugs!\p"
	.string "Are you sure the BLUE ORB\n"
	.string "is hidden around here?$"

DeepPetalburgWoods_Text_MattKeepLooking:
	.string "MATT: Hoo-hah! The BOSS said\n"
	.string "to search every pond in HOENN!\l"
	.string "Keep looking!$"

DeepPetalburgWoods_Text_ShellyAKidFollowedUs:
	.string "SHELLY: Huh? A kid made it all\n"
	.string "the way here past our GRUNTS?$"

DeepPetalburgWoods_Text_MattTakeYouOn:
	.string "MATT: Hoo-hah! Now that's some\n"
	.string "spirit! Let's see how you handle\l"
	.string "the two of us at once!$"

DeepPetalburgWoods_Text_NormanHoldIt:
	.string "???: Two against one?\n"
	.string "That hardly seems fair.$"

DeepPetalburgWoods_Text_NormanIntroduction:
	.string "I'm NORMAN, the PETALBURG CITY\n"
	.string "GYM LEADER.\p"
	.string "I've been following TEAM AQUA\n"
	.string "through these woods for days.\p"
	.string "You fought your way here on your\n"
	.string "own? Impressive.\p"
	.string "Let me heal your POKéMON first.\n"
	.string "You'll need them at their best!$"

DeepPetalburgWoods_Text_NormanTakesMatt:
	.string "NORMAN: You, the big one!\n"
	.string "Your opponent is me!$"

DeepPetalburgWoods_Text_MattAGymLeader:
	.string "MATT: A GYM LEADER?\n"
	.string "Hoo-hah! Even better!$"

DeepPetalburgWoods_Text_ShellyKidIsMine:
	.string "SHELLY: Ahahaha… Then the kid\n"
	.string "is all mine!$"

DeepPetalburgWoods_Text_ShellyBackForMore:
	.string "SHELLY: Ahahaha!\n"
	.string "Back for more, kid?$"

DeepPetalburgWoods_Text_MattBusy:
	.string "MATT: Hoo-hah! Can't you see I'm\n"
	.string "busy with the GYM LEADER?$"

DeepPetalburgWoods_Text_NormanBusy:
	.string "NORMAN: I'll handle MATT.\n"
	.string "You take care of SHELLY!$"

DeepPetalburgWoods_Text_ShellyDefeat:
	.string "Ahahaha!\n"
	.string "How annoying!$"

DeepPetalburgWoods_Text_ShellyThisIsntOver:
	.string "SHELLY: No ORB, and now this…\n"
	.string "Don't think this is over, kid!$"

DeepPetalburgWoods_Text_MattWerePullingOut:
	.string "MATT: Hoo-hah! This GYM LEADER is\n"
	.string "no joke! SHELLY, we're pulling out!$"

DeepPetalburgWoods_Text_NormanThankYou:
	.string "NORMAN: You beat SHELLY on your\n"
	.string "own? Well done!\p"
	.string "TEAM AQUA stirred up the COMBEE\n"
	.string "hive. Now that they're gone,\l"
	.string "the swarm should calm down.\p"
	.string "You've earned this.\n"
	.string "Take it as my thanks.$"

DeepPetalburgWoods_Text_NormanGoingBack:
	.string "NORMAN: Keep those SUPER POTIONS\n"
	.string "and ETHERS for the road ahead.\p"
	.string "I'm heading back to PETALBURG.\n"
	.string "My GYM is open again.\p"
	.string "Come and challenge me there.\n"
	.string "I'll be waiting!$"

DeepPetalburgWoods_Text_LiamIntro:
	.string "TEAM AQUA is finally gone!\n"
	.string "Now the pond's bugs are all mine!$"

DeepPetalburgWoods_Text_LiamDefeat:
	.string "My bugs got squashed!$"

DeepPetalburgWoods_Text_LiamPostBattle:
	.string "Those guys scared everything away.\n"
	.string "The bugs are only now coming back.$"

DeepPetalburgWoods_Text_RoryIntro:
	.string "I waited outside for days until\n"
	.string "TEAM AQUA left. Let's battle!$"

DeepPetalburgWoods_Text_RoryDefeat:
	.string "Aww, I wasted my waiting!$"

DeepPetalburgWoods_Text_RoryPostBattle:
	.string "With the swarm calm again, this\n"
	.string "is the best bug spot in HOENN!$"

DeepPetalburgWoods_Text_MilesIntro:
	.string "Red-striped, blue-striped...\n"
	.string "I caught one of each right here!$"

DeepPetalburgWoods_Text_MilesDefeat:
	.string "My catch got away from me!$"

DeepPetalburgWoods_Text_MilesPostBattle:
	.string "The pond is full of fish.\n"
	.string "I'll be here all day.$"

DeepPetalburgWoods_Text_SeleneIntro:
	.string "These woods are quiet by day.\n"
	.string "After dark, it's another story!$"

DeepPetalburgWoods_Text_SeleneDefeat:
	.string "Ooh! You saw right through me!$"

DeepPetalburgWoods_Text_SelenePostBattle:
	.string "Ghosts only wander these woods\n"
	.string "at night.$"
