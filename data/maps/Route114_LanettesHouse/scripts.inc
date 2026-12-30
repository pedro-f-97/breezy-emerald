Route114_LanettesHouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route114_LanettesHouse_OnTransition
	.byte 0

Route114_LanettesHouse_OnTransition:
	setflag FLAG_LANDMARK_LANETTES_HOUSE
	end

Route114_LanettesHouse_EventScript_Lanette::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_DOLL_LANETTE, Route114_LanettesHouse_EventScript_OfferAdvice
	setflag FLAG_SYS_PC_LANETTE
	msgbox Route114_LanettesHouse_Text_EverythingClutteredKeepThis, MSGBOX_DEFAULT
	givedecoration DECOR_LOTAD_DOLL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowNoRoomForDecor
	setflag FLAG_RECEIVED_DOLL_LANETTE
	release
	end

Route114_LanettesHouse_EventScript_OfferAdvice::
	msgbox Route114_LanettesHouse_Text_OrganizeYourBoxes, MSGBOX_DEFAULT
	release
	end

@ Breezy Emerald: WREN, Lanette's assistant, mixes up the facts he reads.
@ The player judges three claims about the party; three right answers in a row
@ earn a Berry once a day. VAR_TEMP_1 counts the claims, VAR_TEMP_2 keeps the
@ Berry and VAR_TEMP_3 whether the claim is true.
Route114_LanettesHouse_EventScript_Wren::
	lock
	faceplayer
	dotimebasedevents
	call_if_unset FLAG_MET_WREN, Route114_LanettesHouse_EventScript_Wren_Introduction
	call_if_set FLAG_DAILY_WREN_RECEIVED_BERRY, Route114_LanettesHouse_EventScript_Wren_NoBerryToday
	msgbox Route114_LanettesHouse_Text_Wren_ShallWeBegin, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route114_LanettesHouse_EventScript_Wren_Declined
	setvar VAR_TEMP_1, 0
	goto Route114_LanettesHouse_EventScript_Wren_NextClaim

Route114_LanettesHouse_EventScript_Wren_Introduction::
	msgbox Route114_LanettesHouse_Text_Wren_Introduction, MSGBOX_DEFAULT
	setflag FLAG_MET_WREN
	return

Route114_LanettesHouse_EventScript_Wren_NoBerryToday::
	msgbox Route114_LanettesHouse_Text_Wren_NoBerryToday, MSGBOX_DEFAULT
	return

Route114_LanettesHouse_EventScript_Wren_Declined::
	msgbox Route114_LanettesHouse_Text_Wren_Declined, MSGBOX_DEFAULT
	release
	end

Route114_LanettesHouse_EventScript_Wren_NextClaim::
	copyvar VAR_0x8004, VAR_TEMP_1
	specialvar VAR_TEMP_3, WrenMakeClaim
	call_if_eq VAR_0x8005, WREN_SUPER, Route114_LanettesHouse_EventScript_Wren_ClaimSuper
	call_if_eq VAR_0x8005, WREN_RESISTED, Route114_LanettesHouse_EventScript_Wren_ClaimResisted
	call_if_eq VAR_0x8005, WREN_NO_EFFECT, Route114_LanettesHouse_EventScript_Wren_ClaimNoEffect
	goto_if_ne VAR_RESULT, VAR_TEMP_3, Route114_LanettesHouse_EventScript_Wren_WrongAnswer
	call_if_eq VAR_TEMP_3, TRUE, Route114_LanettesHouse_EventScript_Wren_ConfirmedTrue
	call_if_eq VAR_TEMP_3, FALSE, Route114_LanettesHouse_EventScript_Wren_CaughtMistake
	addvar VAR_TEMP_1, 1
	goto_if_lt VAR_TEMP_1, 3, Route114_LanettesHouse_EventScript_Wren_NextClaim
	goto_if_set FLAG_DAILY_WREN_RECEIVED_BERRY, Route114_LanettesHouse_EventScript_Wren_AllRightNoBerry
	msgbox Route114_LanettesHouse_Text_Wren_ThreeOutOfThree, MSGBOX_DEFAULT
	specialvar VAR_TEMP_2, WrenChooseBerry
	msgbox Route114_LanettesHouse_Text_Wren_ThisBerryIsForYou, MSGBOX_DEFAULT
	giveitem VAR_TEMP_2
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DAILY_WREN_RECEIVED_BERRY
	msgbox Route114_LanettesHouse_Text_Wren_CheckTheLabel, MSGBOX_DEFAULT
	release
	end

Route114_LanettesHouse_EventScript_Wren_AllRightNoBerry::
	msgbox Route114_LanettesHouse_Text_Wren_AllRightNoBerry, MSGBOX_DEFAULT
	release
	end

Route114_LanettesHouse_EventScript_Wren_ClaimSuper::
	msgbox Route114_LanettesHouse_Text_Wren_ClaimSuper, MSGBOX_YESNO
	return

Route114_LanettesHouse_EventScript_Wren_ClaimResisted::
	msgbox Route114_LanettesHouse_Text_Wren_ClaimResisted, MSGBOX_YESNO
	return

Route114_LanettesHouse_EventScript_Wren_ClaimNoEffect::
	msgbox Route114_LanettesHouse_Text_Wren_ClaimNoEffect, MSGBOX_YESNO
	return

Route114_LanettesHouse_EventScript_Wren_ConfirmedTrue::
	msgbox Route114_LanettesHouse_Text_Wren_ConfirmedTrue, MSGBOX_DEFAULT
	return

Route114_LanettesHouse_EventScript_Wren_CaughtMistake::
	msgbox Route114_LanettesHouse_Text_Wren_CaughtMistake, MSGBOX_DEFAULT
	call Route114_LanettesHouse_EventScript_Wren_TellTruth
	return

Route114_LanettesHouse_EventScript_Wren_WrongAnswer::
	call_if_eq VAR_TEMP_3, TRUE, Route114_LanettesHouse_EventScript_Wren_DoubtedTruth
	call_if_eq VAR_TEMP_3, FALSE, Route114_LanettesHouse_EventScript_Wren_BelievedMistake
	call Route114_LanettesHouse_EventScript_Wren_TellTruth
	msgbox Route114_LanettesHouse_Text_Wren_TryAgain, MSGBOX_DEFAULT
	release
	end

Route114_LanettesHouse_EventScript_Wren_DoubtedTruth::
	msgbox Route114_LanettesHouse_Text_Wren_DoubtedTruth, MSGBOX_DEFAULT
	return

Route114_LanettesHouse_EventScript_Wren_BelievedMistake::
	msgbox Route114_LanettesHouse_Text_Wren_BelievedMistake, MSGBOX_DEFAULT
	return

Route114_LanettesHouse_EventScript_Wren_TellTruth::
	call_if_eq VAR_0x8006, WREN_NEUTRAL, Route114_LanettesHouse_EventScript_Wren_TruthNeutral
	call_if_eq VAR_0x8006, WREN_SUPER, Route114_LanettesHouse_EventScript_Wren_TruthSuper
	call_if_eq VAR_0x8006, WREN_RESISTED, Route114_LanettesHouse_EventScript_Wren_TruthResisted
	call_if_eq VAR_0x8006, WREN_NO_EFFECT, Route114_LanettesHouse_EventScript_Wren_TruthNoEffect
	return

Route114_LanettesHouse_EventScript_Wren_TruthNeutral::
	msgbox Route114_LanettesHouse_Text_Wren_TruthNeutral, MSGBOX_DEFAULT
	return

Route114_LanettesHouse_EventScript_Wren_TruthSuper::
	msgbox Route114_LanettesHouse_Text_Wren_TruthSuper, MSGBOX_DEFAULT
	return

Route114_LanettesHouse_EventScript_Wren_TruthResisted::
	msgbox Route114_LanettesHouse_Text_Wren_TruthResisted, MSGBOX_DEFAULT
	return

Route114_LanettesHouse_EventScript_Wren_TruthNoEffect::
	msgbox Route114_LanettesHouse_Text_Wren_TruthNoEffect, MSGBOX_DEFAULT
	return

Route114_LanettesHouse_EventScript_Notebook::
	lockall
	msgbox Route114_LanettesHouse_Text_ResearchNotesPage1, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route114_LanettesHouse_EventScript_NotebookPage2
	msgbox Route114_LanettesHouse_Text_ClosedTheNotebook, MSGBOX_DEFAULT
	releaseall
	end

Route114_LanettesHouse_EventScript_NotebookPage2::
	msgbox Route114_LanettesHouse_Text_ResearchNotesPage2, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, Route114_LanettesHouse_EventScript_NotebookPage3
	releaseall
	end

Route114_LanettesHouse_EventScript_NotebookPage3::
	msgbox Route114_LanettesHouse_Text_ResearchNotesPage3, MSGBOX_DEFAULT
	return

Route114_LanettesHouse_EventScript_PC::
	msgbox Route114_LanettesHouse_Text_EmailFromBill, MSGBOX_SIGN
	end

Route114_LanettesHouse_Text_EverythingClutteredKeepThis:
	.string "LANETTE: Oh! {PLAYER}{KUN}!\p"
	.string "I'm sorry everything is so cluttered…\n"
	.string "When I get engrossed in research,\l"
	.string "things end up this way…\p"
	.string "This is embarrassing… Please keep\n"
	.string "this a secret in exchange for this.$"

Route114_LanettesHouse_Text_OrganizeYourBoxes:
	.string "May I offer advice about my POKéMON\n"
	.string "Storage System?\p"
	.string "You should organize your BOXES so you\n"
	.string "can tell which POKéMON are in them.\p"
	.string "Oh, and WREN by the PC is my\n"
	.string "assistant.\p"
	.string "WREN has read every book here, and\n"
	.string "remembers almost all of them.\p"
	.string "It's the “almost” you should\n"
	.string "watch out for.$"

Route114_LanettesHouse_Text_ResearchNotesPage1:
	.string "It's LANETTE's research notes.\n"
	.string "There's information about BOXES.\p"
	.string "Design BOXES to hold 30 POKéMON each.\p"
	.string "Each TRAINER should be able to store\n"
	.string "420 POKéMON on the PC system.\p"
	.string "Keep reading?$"

Route114_LanettesHouse_Text_ResearchNotesPage2:
	.string "A marking system should be added to\n"
	.string "make POKéMON easier to organize.\p"
	.string "The name of each BOX will be made\n"
	.string "changeable to please the stored\l"
	.string "POKéMON.\p"
	.string "Keep reading?$"

Route114_LanettesHouse_Text_ResearchNotesPage3:
	.string "When storing a POKéMON, it should be\n"
	.string "sent to the BOX inspected last.\p"
	.string "If that BOX is full, the received\n"
	.string "POKéMON is stored in the next BOX.\p"
	.string "In other words, when a BOX is examined,\n"
	.string "it is automatically selected as the BOX\l"
	.string "to which POKéMON are sent.$"

Route114_LanettesHouse_Text_ClosedTheNotebook:
	.string "{PLAYER} closed the notebook.$"

Route114_LanettesHouse_Text_EmailFromBill:
	.string "There's an e-mail from someone on\n"
	.string "the PC.\p"
	.string "“… … … … … … …\p"
	.string "“Your Storage System offers more\n"
	.string "convenience than mine.\p"
	.string "“It has a lot of user-friendly features\n"
	.string "that make it fun and useful, too.\p"
	.string "“It makes me proud that I played\n"
	.string "a part in its development.\p"
	.string "“Here's hoping that you'll continue\n"
	.string "research in Storage Systems.\p"
	.string "“From BILL\n"
	.string "… … … … … … … …”$"

Route114_LanettesHouse_Text_Wren_Introduction:
	.string "Hi! I'm WREN, LANETTE's assistant.\p"
	.string "I've read every book in this house,\n"
	.string "and I remember almost all of them.\p"
	.string "The trouble is, I start a new book\n"
	.string "while I'm still reading another…\p"
	.string "…and then the facts get all mixed up\n"
	.string "in my head.\p"
	.string "I really do try to get them right,\n"
	.string "so I ask visitors to check on me.$"

Route114_LanettesHouse_Text_Wren_ShallWeBegin:
	.string "I'll say three things about your\n"
	.string "POKéMON, and you tell me what's true.\p"
	.string "Ready?$"

Route114_LanettesHouse_Text_Wren_NoBerryToday:
	.string "I'm out of BERRIES until tomorrow,\n"
	.string "but I'm never out of things to say.$"

Route114_LanettesHouse_Text_Wren_Declined:
	.string "No problem. I've got plenty to read.\p"
	.string "That's how all this started, really.$"

Route114_LanettesHouse_Text_Wren_ClaimSuper:
	.string "{STR_VAR_1} moves are super effective\n"
	.string "against {STR_VAR_2}!\p"
	.string "Is that right?$"

Route114_LanettesHouse_Text_Wren_ClaimResisted:
	.string "{STR_VAR_1} moves are not very effective\n"
	.string "against {STR_VAR_2}!\p"
	.string "Is that right?$"

Route114_LanettesHouse_Text_Wren_ClaimNoEffect:
	.string "{STR_VAR_1} moves have no effect\n"
	.string "on {STR_VAR_2}!\p"
	.string "Is that right?$"

Route114_LanettesHouse_Text_Wren_ConfirmedTrue:
	.string "Ha! I knew it.\p"
	.string "…I was fairly sure I knew it.$"

Route114_LanettesHouse_Text_Wren_CaughtMistake:
	.string "Really? Let me look…\p"
	.string "You're right! I mixed it up with\n"
	.string "something else. Sorry about that!$"

Route114_LanettesHouse_Text_Wren_DoubtedTruth:
	.string "Let me look… No, that one was true.\p"
	.string "I don't blame you.\n"
	.string "I'd doubt me, too.$"

Route114_LanettesHouse_Text_Wren_BelievedMistake:
	.string "You agree? Great!\p"
	.string "Let me just look…\n"
	.string "Oh no. That was from another page.\p"
	.string "I'm sorry! I was so sure I had it\n"
	.string "right this time.$"

Route114_LanettesHouse_Text_Wren_TruthNeutral:
	.string "{STR_VAR_1} moves do normal damage\n"
	.string "to {STR_VAR_2}.$"

Route114_LanettesHouse_Text_Wren_TruthSuper:
	.string "{STR_VAR_1} moves are super effective\n"
	.string "against {STR_VAR_2}.$"

Route114_LanettesHouse_Text_Wren_TruthResisted:
	.string "{STR_VAR_1} moves are not very effective\n"
	.string "against {STR_VAR_2}.$"

Route114_LanettesHouse_Text_Wren_TruthNoEffect:
	.string "{STR_VAR_1} moves have no effect\n"
	.string "on {STR_VAR_2}.$"

Route114_LanettesHouse_Text_Wren_TryAgain:
	.string "Talk to me again, and we'll start\n"
	.string "over with three new ones.$"

Route114_LanettesHouse_Text_Wren_ThreeOutOfThree:
	.string "Three out of three!\n"
	.string "I should write these down.\p"
	.string "LANETTE says I owe a BERRY to anybody\n"
	.string "who checks my facts.$"

Route114_LanettesHouse_Text_Wren_ThisBerryIsForYou:
	.string "This BERRY weakens one strong\n"
	.string "{STR_VAR_1} hit.\p"
	.string "I chose it for your {STR_VAR_2}.$"

Route114_LanettesHouse_Text_Wren_CheckTheLabel:
	.string "But do read the label yourself.\n"
	.string "You know how I am.$"

Route114_LanettesHouse_Text_Wren_AllRightNoBerry:
	.string "Three out of three again!\p"
	.string "You're better at this than I am,\n"
	.string "and I'm the one who read the books.$"
