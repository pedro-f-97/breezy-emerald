PetalburgWoods_MapScripts::
	.byte 0

PetalburgWoods_EventScript_DevonResearcherLeft::
	lockall
	call PetalburgWoods_EventScript_DevonResearcherIntro
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherApproachPlayerLeft
	waitmovement 0
	msgbox PetalburgWoods_Text_HaveYouSeenCombee, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaEntrance
	waitmovement 0
	msgbox PetalburgWoods_Text_IWasGoingToAmbushYou, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaApproachResearcherLeft
	waitmovement 0
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox PetalburgWoods_Text_HandOverThosePapers, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherFleeToPlayerLeft
	waitmovement 0
	msgbox PetalburgWoods_Text_YouHaveToHelpMe, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaApproachPlayer
	waitmovement 0
	msgbox PetalburgWoods_Text_NoOneCrossesTeamAqua, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GRUNT_PETALBURG_WOODS, PetalburgWoods_Text_YoureKiddingMe
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaBackOff
	waitmovement 0
	call PetalburgWoods_EventScript_DevonResearcherPostBattle
	applymovement LOCALID_PLAYER, PetalburgWoods_Movement_WatchResearcherLeave
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherExitLeft
	waitmovement 0
	goto PetalburgWoods_EventScript_RemoveDevonResearcher
	end

PetalburgWoods_EventScript_DevonResearcherRight::
	lockall
	call PetalburgWoods_EventScript_DevonResearcherIntro
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherApproachPlayerRight
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox PetalburgWoods_Text_HaveYouSeenCombee, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaEntrance
	waitmovement 0
	msgbox PetalburgWoods_Text_IWasGoingToAmbushYou, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaApproachResearcherRight
	waitmovement 0
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox PetalburgWoods_Text_HandOverThosePapers, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherFleeToPlayerRight
	waitmovement 0
	msgbox PetalburgWoods_Text_YouHaveToHelpMe, MSGBOX_DEFAULT
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox PetalburgWoods_Text_NoOneCrossesTeamAqua, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GRUNT_PETALBURG_WOODS, PetalburgWoods_Text_YoureKiddingMe
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaBackOff
	waitmovement 0
	call PetalburgWoods_EventScript_DevonResearcherPostBattle
	applymovement LOCALID_PLAYER, PetalburgWoods_Movement_WatchResearcherLeave
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherExitRight
	waitmovement 0
	goto PetalburgWoods_EventScript_RemoveDevonResearcher
	end

PetalburgWoods_EventScript_DevonResearcherIntro::
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherLookAround
	waitmovement 0
	msgbox PetalburgWoods_Text_NotAOneToBeFound, MSGBOX_DEFAULT
	closemessage
	return

PetalburgWoods_EventScript_DevonResearcherPostBattle::
	msgbox PetalburgWoods_Text_YouveGotSomeNerve, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaRunAway
	waitmovement 0
	removeobject LOCALID_PETALBURG_WOODS_GRUNT
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	@ Breezy Emerald: the fleeing Grunt drops TM Thief
	msgbox PetalburgWoods_Text_GruntDroppedSomething, MSGBOX_DEFAULT
	giveitem ITEM_TM_THIEF
	setflag FLAG_RECEIVED_TM_THIEF
	msgbox PetalburgWoods_Text_ThatWasAwfullyClose, MSGBOX_DEFAULT
	giveitem ITEM_GREAT_BALL
	goto_if_eq VAR_RESULT, FALSE, PetalburgWoods_EventScript_BagFull
	goto PetalburgWoods_EventScript_DevonResearcherFinish
	end

PetalburgWoods_EventScript_BagFull::
	msgbox PetalburgWoods_Text_YoureLoadedWithItems, MSGBOX_DEFAULT
	goto PetalburgWoods_EventScript_DevonResearcherFinish
	end

PetalburgWoods_EventScript_DevonResearcherFinish::
	msgbox PetalburgWoods_Text_TeamAquaAfterSomethingInRustboro, MSGBOX_DEFAULT
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherStartExit
	waitmovement 0
	msgbox PetalburgWoods_Text_ICantBeWastingTime, MSGBOX_DEFAULT
	closemessage
	return

PetalburgWoods_EventScript_RemoveDevonResearcher::
	removeobject LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE
	setvar VAR_PETALBURG_WOODS_STATE, 1
	releaseall
	end

PetalburgWoods_Movement_DevonResearcherLookAround:
	face_up
	delay_16
	delay_4
	face_right
	delay_16
	delay_8
	face_left
	delay_16
	delay_8
	face_down
	delay_16
	face_right
	delay_16
	delay_8
	face_up
	delay_16
	step_end

PetalburgWoods_Movement_DevonResearcherExitLeft:
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

PetalburgWoods_Movement_DevonResearcherApproachPlayerLeft:
	delay_16
	face_player
	walk_down
	walk_down
	step_end

PetalburgWoods_Movement_DevonResearcherApproachPlayerRight:
	delay_16
	face_player
	walk_down
	walk_down
	walk_down
	walk_in_place_faster_right
	step_end

PetalburgWoods_Movement_DevonResearcherExitRight:
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

PetalburgWoods_Movement_WatchResearcherLeave:
	delay_16
	delay_16
	walk_in_place_faster_up
	step_end

PetalburgWoods_Movement_DevonResearcherFleeToPlayerLeft:
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_in_place_faster_up
	step_end

PetalburgWoods_Movement_DevonResearcherFleeToPlayerRight:
	walk_fast_down
	walk_fast_right
	walk_in_place_faster_up
	step_end

PetalburgWoods_Movement_DevonResearcherStartExit:
	walk_in_place_faster_down
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	face_up
	step_end

PetalburgWoods_Movement_AquaApproachResearcherLeft:
	walk_fast_down
	walk_fast_down
	step_end

PetalburgWoods_Movement_AquaBackOff:
	lock_facing_direction
	walk_up
	unlock_facing_direction
	step_end

PetalburgWoods_Movement_AquaRunAway:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	delay_16
	delay_16
	step_end

PetalburgWoods_Movement_AquaApproachResearcherRight:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

PetalburgWoods_Movement_AquaEntrance:
	walk_down
	walk_down
	delay_16
	delay_16
	step_end

PetalburgWoods_Movement_AquaApproachPlayer:
	walk_down
	step_end

PetalburgWoods_EventScript_Boy1::
	msgbox PetalburgWoods_Text_StayOutOfTallGrass, MSGBOX_NPC
	end

PetalburgWoods_EventScript_Boy2::
	msgbox PetalburgWoods_Text_HiddenItemsExplanation, MSGBOX_NPC
	end

PetalburgWoods_EventScript_Girl::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_MIRACLE_SEED, PetalburgWoods_EventScript_ExplainMiracleSeed
	msgbox PetalburgWoods_Text_TryUsingThisItem, MSGBOX_DEFAULT
	giveitem ITEM_MIRACLE_SEED
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_MIRACLE_SEED
	release
	end

PetalburgWoods_EventScript_ExplainMiracleSeed::
	msgbox PetalburgWoods_Text_MiracleSeedExplanation, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_Sign1::
	msgbox PetalburgWoods_Text_TrainerTipsExperience, MSGBOX_SIGN
	end

PetalburgWoods_EventScript_Sign2::
	msgbox PetalburgWoods_Text_TrainerTipsPP, MSGBOX_SIGN
	end

PetalburgWoods_EventScript_Lyle::
	trainerbattle_single TRAINER_LYLE, PetalburgWoods_Text_GoBugPokemonTeam, PetalburgWoods_Text_ICouldntWin
	msgbox PetalburgWoods_Text_ImOutOfPokeBalls, MSGBOX_AUTOCLOSE
	end

PetalburgWoods_EventScript_James::
	trainerbattle_single TRAINER_JAMES_1, PetalburgWoods_Text_InstantlyPopularWithBugPokemon, PetalburgWoods_Text_CantBePopularIfILose, PetalburgWoods_EventScript_TryRegisterJames
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, PetalburgWoods_EventScript_JamesRematch
	setvar VAR_0x8004, TRAINER_JAMES_1
	specialvar VAR_RESULT, IsTrainerRegistered
	goto_if_eq VAR_RESULT, FALSE, PetalburgWoods_EventScript_TryRegisterJames2
	msgbox PetalburgWoods_Text_PeopleRespectYou, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_TryRegisterJames::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	goto_if_set FLAG_HAS_MATCH_CALL, PetalburgWoods_EventScript_RegisterJames
	release
	end

PetalburgWoods_EventScript_RegisterJames::
	msgbox PetalburgWoods_Text_IWantRematch1, MSGBOX_DEFAULT
	register_matchcall TRAINER_JAMES_1
	release
	end

PetalburgWoods_EventScript_TryRegisterJames2::
	goto_if_set FLAG_HAS_MATCH_CALL, PetalburgWoods_EventScript_RegisterJames2
	msgbox PetalburgWoods_Text_PeopleRespectYou, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_RegisterJames2::
	msgbox PetalburgWoods_Text_IWantRematch2, MSGBOX_DEFAULT
	register_matchcall TRAINER_JAMES_1
	release
	end

PetalburgWoods_EventScript_JamesRematch::
	trainerbattle_rematch TRAINER_JAMES_1, PetalburgWoods_Text_MyPokemonHaveGrown, PetalburgWoods_Text_CantBePopularIfLose
	msgbox PetalburgWoods_Text_IveBeenTrainingHard, MSGBOX_AUTOCLOSE
	end

PetalburgWoods_Text_NotAOneToBeFound:
	.string "Hmmm…\n"
	.string "Not a one to be found…$"

PetalburgWoods_Text_HaveYouSeenCombee:
	.string "Hello, have you seen any POKéMON\n"
	.string "called COMBEE around here?\p"
	.string "I really love that POKéMON.$"

PetalburgWoods_Text_IWasGoingToAmbushYou:
	.string "I was going to ambush you, but you\n"
	.string "had to dawdle in PETALBURG WOODS\l"
	.string "forever, didn't you?\p"
	.string "I got sick of waiting, so here I am!$"

PetalburgWoods_Text_HandOverThosePapers:
	.string "You! DEVON RESEARCHER!\p"
	.string "Hand over those papers!$"

PetalburgWoods_Text_YouHaveToHelpMe:
	.string "Aiyeeeh!\p"
	.string "You're a POKéMON TRAINER, aren't you?\n"
	.string "You've got to help me, please!$"

PetalburgWoods_Text_NoOneCrossesTeamAqua:
	.string "Hunh? What do you think you're doing?\n"
	.string "What, you're going to protect him?\p"
	.string "No one who crosses TEAM AQUA\n"
	.string "gets any mercy, not even a kid!\p"
	.string "Come on and battle me!$"

PetalburgWoods_Text_YoureKiddingMe:
	.string "You're kidding me! You're tough!$"

PetalburgWoods_Text_YouveGotSomeNerve:
	.string "Grrr… You've got some nerve\n"
	.string "meddling with TEAM AQUA!\l"
	.string "Come on and battle me again!\p"
	.string "I wish I could say that, but I'm out of\n"
	.string "POKéMON…\p"
	.string "And, hey, we of TEAM AQUA are also\n"
	.string "after something in RUSTBORO.\p"
	.string "I'll let you go today!$"

PetalburgWoods_Text_ThatWasAwfullyClose:
	.string "Whew…\n"
	.string "That was awfully close!\p"
	.string "Thanks to you, he didn't rob me of\n"
	.string "these important papers.\p"
	.string "I know, I'll give you a GREAT BALL as\n"
	.string "my thanks!$"

PetalburgWoods_Text_GruntDroppedSomething:
	.string "The GRUNT dropped something\n"
	.string "while running away!$"

PetalburgWoods_Text_TeamAquaAfterSomethingInRustboro:
	.string "Didn't that TEAM AQUA thug say\n"
	.string "they were after something in\l"
	.string "RUSTBORO, too?$"

PetalburgWoods_Text_ICantBeWastingTime:
	.string "Uh-oh! It's a crisis!\n"
	.string "I can't be wasting time!$"

PetalburgWoods_Text_YoureLoadedWithItems:
	.string "You're loaded with items.\n"
	.string "I can't give you this GREAT BALL.$"

PetalburgWoods_Text_GoBugPokemonTeam:
	.string "I caught a whole bunch of POKéMON!\p"
	.string "Go, go, go!\n"
	.string "My BUG POKéMON team!$"

PetalburgWoods_Text_ICouldntWin:
	.string "I have all these POKéMON,\n"
	.string "but I couldn't win…$"

PetalburgWoods_Text_ImOutOfPokeBalls:
	.string "I caught a bunch of POKéMON.\n"
	.string "Now I'm out of POKé BALLS.$"

PetalburgWoods_Text_InstantlyPopularWithBugPokemon:
	.string "If you take BUG POKéMON to school,\n"
	.string "you get to be instantly popular!$"

PetalburgWoods_Text_CantBePopularIfILose:
	.string "I can't be popular if I lose.$"

PetalburgWoods_Text_PeopleRespectYou:
	.string "If you have a big BUG POKéMON,\n"
	.string "people respect you for it.$"

PetalburgWoods_Text_IWantRematch1:
	.string "I want a rematch when my BUG\n"
	.string "POKéMON grow up!\p"
	.string "I'm registering you in my POKéNAV!$"

PetalburgWoods_Text_IWantRematch2:
	.string "I want a rematch when my BUG \n"
	.string "POKéMON grow up!\p"
	.string "I'm registering you in my POKéNAV!$"

PetalburgWoods_Text_MyPokemonHaveGrown:
	.string "My BUG POKéMON have grown.\n"
	.string "I'll be popular again.$"

PetalburgWoods_Text_CantBePopularIfLose:
	.string "I can't be popular if I lose.$"

PetalburgWoods_Text_IveBeenTrainingHard:
	.string "You get to be popular if you have\n"
	.string "strong POKéMON, right?\l"
	.string "So, I've been training hard.$"

PetalburgWoods_Text_StayOutOfTallGrass:
	.string "Yo, there!\n"
	.string "Your POKéMON doing okay?\p"
	.string "If your POKéMON are weak and you want\n"
	.string "to avoid battles, you should stay out\l"
	.string "of tall grass.$"

PetalburgWoods_Text_HiddenItemsExplanation:
	.string "Sometimes, there are things on the\n"
	.string "ground even if you can't see them.\p"
	.string "That's why I always check where I'm\n"
	.string "walking.$"

PetalburgWoods_Text_TryUsingThisItem:
	.string "Oh, neat!\n"
	.string "Your POKéMON look really strong!\p"
	.string "You must be a TRAINER.\n"
	.string "You should try using this item.$"

PetalburgWoods_Text_MiracleSeedExplanation:
	.string "It's a MIRACLE SEED.\n"
	.string "If a POKéMON holds that item, its\l"
	.string "GRASS-type moves become stronger.\p"
	.string "Besides MIRACLE SEED, I think there are\n"
	.string "other convenient items for POKéMON\l"
	.string "to hold.$"

PetalburgWoods_Text_TrainerTipsExperience:
	.string "TRAINER TIPS\p"
	.string "Any POKéMON that appears even once\n"
	.string "in a battle is awarded EXP Points.\p"
	.string "To raise a weak POKéMON, put it at the\n"
	.string "left of the team list.\p"
	.string "As soon as a battle starts, switch it\n"
	.string "out. It will earn EXP Points without\l"
	.string "being exposed to any harm.$"

PetalburgWoods_Text_TrainerTipsPP:
	.string "TRAINER TIPS\p"
	.string "In addition to Hit Points (HP), POKéMON\n"
	.string "have Power Points (PP) that are used to\l"
	.string "make moves during battle.\p"
	.string "If a POKéMON runs out of PP, it must be\n"
	.string "taken to a POKéMON CENTER.$"


@ Breezy Emerald: Combee swarm in the central corridor, from Mr. Stone's
@ request until the Deep Petalburg Woods event is over
PetalburgWoods_EventScript_CombeeSwarm::
	lockall
	waitse
	playmoncry SPECIES_VESPIQUEN, CRY_MODE_ENCOUNTER
	msgbox PetalburgWoods_Text_CombeeSwarm, MSGBOX_DEFAULT
	waitmoncry
	releaseall
	end

PetalburgWoods_EventScript_SwarmBlockNorth::
	goto_if_set FLAG_HIDE_PETALBURG_WOODS_COMBEE_SWARM, PetalburgWoods_EventScript_SwarmNotThere
	lockall
	waitse
	playmoncry SPECIES_VESPIQUEN, CRY_MODE_ENCOUNTER
	msgbox PetalburgWoods_Text_CombeeSwarm, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp
	waitmovement 0
	releaseall
	end

PetalburgWoods_EventScript_SwarmBlockSouth::
	goto_if_set FLAG_HIDE_PETALBURG_WOODS_COMBEE_SWARM, PetalburgWoods_EventScript_SwarmNotThere
	lockall
	waitse
	playmoncry SPECIES_VESPIQUEN, CRY_MODE_ENCOUNTER
	msgbox PetalburgWoods_Text_CombeeSwarm, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	releaseall
	end

PetalburgWoods_EventScript_SwarmNotThere::
	end

@ Breezy Emerald: Hiker Eldon, next to the cuttable trees; hints about the Cutter after his battle
PetalburgWoods_EventScript_CutHintHiker::
	trainerbattle_single TRAINER_ELDON, PetalburgWoods_Text_EldonIntro, PetalburgWoods_Text_EldonDefeat, PetalburgWoods_EventScript_EldonCutHint
	msgbox PetalburgWoods_Text_CutHintHiker, MSGBOX_AUTOCLOSE
	end

PetalburgWoods_EventScript_EldonCutHint::
	msgbox PetalburgWoods_Text_CutHintHiker, MSGBOX_DEFAULT
	release
	end

@ Breezy Emerald: Team Aqua Grunt at the Deep Petalburg Woods opening
PetalburgWoods_EventScript_DeepGrunt::
	trainerbattle_single TRAINER_GRUNT_PETALBURG_WOODS_2, PetalburgWoods_Text_DeepGruntIntro, PetalburgWoods_Text_DeepGruntDefeat, PetalburgWoods_EventScript_DeepGruntRunsInside
	end

PetalburgWoods_EventScript_DeepGruntRunsInside::
	msgbox PetalburgWoods_Text_DeepGruntPostBattle, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_DEEP_GRUNT, PetalburgWoods_Movement_DeepGruntRunInside
	waitmovement 0
	removeobject LOCALID_PETALBURG_WOODS_DEEP_GRUNT
	setflag FLAG_HIDE_PETALBURG_WOODS_DEEP_GRUNT
	release
	end

PetalburgWoods_Movement_DeepGruntRunInside:
	walk_in_place_faster_right
	walk_fast_right
	step_end

PetalburgWoods_EventScript_Hazel::
	trainerbattle_single TRAINER_HAZEL, PetalburgWoods_Text_HazelIntro, PetalburgWoods_Text_HazelDefeat
	msgbox PetalburgWoods_Text_HazelPostBattle, MSGBOX_AUTOCLOSE
	end

PetalburgWoods_EventScript_Flora::
	trainerbattle_single TRAINER_FLORA, PetalburgWoods_Text_FloraIntro, PetalburgWoods_Text_FloraDefeat
	msgbox PetalburgWoods_Text_FloraPostBattle, MSGBOX_AUTOCLOSE
	end

PetalburgWoods_EventScript_AromaLady::
	lock
	faceplayer
	goto_if_set FLAG_PETALBURG_WOODS_HONEY_GIVEN, PetalburgWoods_EventScript_AromaLadyHowTo
	msgbox PetalburgWoods_Text_AromaLadyHoneyTree, MSGBOX_DEFAULT
	giveitem ITEM_HONEY, 3
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_PETALBURG_WOODS_HONEY_GIVEN
	goto PetalburgWoods_EventScript_AromaLadyHowTo
	end

PetalburgWoods_EventScript_AromaLadyHowTo::
	msgbox PetalburgWoods_Text_AromaLadyHowTo, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_Nico::
	trainerbattle_single TRAINER_NICO, PetalburgWoods_Text_NicoIntro, PetalburgWoods_Text_NicoDefeat
	msgbox PetalburgWoods_Text_NicoPostBattle, MSGBOX_AUTOCLOSE
	end

PetalburgWoods_EventScript_TiaAndNia::
	trainerbattle_double TRAINER_TIA_AND_NIA, PetalburgWoods_Text_TiaAndNiaIntro, PetalburgWoods_Text_TiaAndNiaDefeat, PetalburgWoods_Text_TiaAndNiaNotEnoughMons
	msgbox PetalburgWoods_Text_TiaAndNiaPostBattle, MSGBOX_AUTOCLOSE
	end

PetalburgWoods_Text_CombeeSwarm:
	.string "A swarm of COMBEE is buzzing angrily\n"
	.string "around a VESPIQUEN!\p"
	.string "You don't dare get any closer…$"

PetalburgWoods_Text_EldonIntro:
	.string "Hold it! I've been watching this\n"
	.string "forest's POKéMON all morning.\p"
	.string "Let me show you what I found!$"

PetalburgWoods_Text_EldonDefeat:
	.string "Ha! You know your stuff!$"

PetalburgWoods_Text_CutHintHiker:
	.string "Those small trees block the way,\n"
	.string "but POKéMON can cut them down.\p"
	.string "The CUTTER in RUSTBORO CITY gives\n"
	.string "the HM CUT to TRAINERS who ask.$"

PetalburgWoods_Text_DeepGruntIntro:
	.string "Huh? A kid? Out here?\p"
	.string "Nobody's getting past me!\n"
	.string "TEAM AQUA business is secret!$"

PetalburgWoods_Text_DeepGruntDefeat:
	.string "Wha…?\n"
	.string "Beaten by a kid?!$"

PetalburgWoods_Text_DeepGruntPostBattle:
	.string "Tch! I've got to warn the ADMINS!$"

PetalburgWoods_Text_HazelIntro:
	.string "I came here for a picnic, and look\n"
	.string "who followed me from ROUTE 104!\p"
	.string "They want a battle before lunch!$"

PetalburgWoods_Text_HazelDefeat:
	.string "Now I'm hungry AND beaten…$"

PetalburgWoods_Text_HazelPostBattle:
	.string "My POKéMON came from the fields\n"
	.string "outside, but they love this shade.$"

PetalburgWoods_Text_FloraIntro:
	.string "Can you smell the forest air?\n"
	.string "My POKéMON love this fragrance!\p"
	.string "Let's see how you handle it!$"

PetalburgWoods_Text_FloraDefeat:
	.string "Oh my, my little ones wilted…$"

PetalburgWoods_Text_FloraPostBattle:
	.string "The scent of the woods is calming,\n"
	.string "but someone deeper in smells off.$"

PetalburgWoods_Text_NicoIntro:
	.string "That man in the blue bandana up\n"
	.string "ahead looks suspicious to me.\p"
	.string "If you want to reach him, you'll\n"
	.string "have to get past me first!$"

PetalburgWoods_Text_NicoDefeat:
	.string "I see. You're better than you look.$"

PetalburgWoods_Text_NicoPostBattle:
	.string "Be careful with that guy.\n"
	.string "He's definitely up to something.$"

PetalburgWoods_Text_TiaAndNiaIntro:
	.string "TIA: We're exploring the woods!\n"
	.string "NIA: Together! Battle us together!$"

PetalburgWoods_Text_TiaAndNiaDefeat:
	.string "TIA: We lost…\n"
	.string "NIA: …together.$"

PetalburgWoods_Text_TiaAndNiaNotEnoughMons:
	.string "TIA: You only have one POKéMON?\n"
	.string "NIA: We battle two at a time!$"

PetalburgWoods_Text_TiaAndNiaPostBattle:
	.string "TIA: We caught PLUSLE and MINUN\n"
	.string "on ROUTE 116, one each!\p"
	.string "NIA: They always cheer each other\n"
	.string "on, just like us!$"

PetalburgWoods_Text_AromaLadyHoneyTree:
	.string "Can you smell that sweet aroma?\n"
	.string "It comes from that pink tree.\p"
	.string "It's a honey tree. Spread HONEY on\n"
	.string "it and wild POKéMON come to feed.\p"
	.string "Here, take a few and try it out!$"

PetalburgWoods_Text_AromaLadyHowTo:
	.string "Face the tree and press A to spread\n"
	.string "HONEY. Each one calls one POKéMON.\p"
	.string "Many kinds of POKéMON may show up.$"
