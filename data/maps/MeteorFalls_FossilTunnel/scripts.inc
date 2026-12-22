MeteorFalls_FossilTunnel_MapScripts::
	.byte 0

@ Steven digs at the crater at the end of the tunnel. He leaves the second
@ fossil (a Skull Fossil) to the player, receives Mr. Stone's LETTER and gives
@ the usual reward. FLAG_DELIVERED_STEVEN_LETTER hides him afterwards.
MeteorFalls_FossilTunnel_EventScript_Steven::
	lock
	msgbox MeteorFalls_FossilTunnel_Text_StevenDigging, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_FOSSIL_TUNNEL_STEVEN, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_FOSSIL_TUNNEL_STEVEN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MeteorFalls_FossilTunnel_Text_StevenIntro, MSGBOX_DEFAULT
	setvar VAR_0x8004, ITEM_LETTER
	call Common_EventScript_PlayerHandedOverTheItem
	setflag FLAG_DELIVERED_STEVEN_LETTER
	msgbox MeteorFalls_FossilTunnel_Text_StevenThankYouTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_TM_STEEL_WING
	call_if_eq VAR_RESULT, FALSE, MeteorFalls_FossilTunnel_EventScript_BagFull
	msgbox MeteorFalls_FossilTunnel_Text_StevenCouldBecomeChampionLetsRegister, MSGBOX_DEFAULT
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox MeteorFalls_FossilTunnel_Text_RegisteredSteven, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_REGISTERED_STEVEN_POKENAV
	msgbox MeteorFalls_FossilTunnel_Text_StevenGoodbye, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_FOSSIL_TUNNEL_STEVEN
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

MeteorFalls_FossilTunnel_EventScript_BagFull::
	msgbox MeteorFalls_FossilTunnel_Text_StevenBagIsFull, MSGBOX_DEFAULT
	return

@ The Skull Fossil can only be taken once Steven has said so
MeteorFalls_FossilTunnel_EventScript_SkullFossil::
	goto_if_set FLAG_DELIVERED_STEVEN_LETTER, Common_EventScript_FindItem
	msgbox MeteorFalls_FossilTunnel_Text_FossilHalfBuried, MSGBOX_SIGN
	end

MeteorFalls_FossilTunnel_Text_StevenDigging:
	.string "… … … … … …\n"
	.string "… … … … … …$"

MeteorFalls_FossilTunnel_Text_StevenIntro:
	.string "Oh! Forgive me, I didn't notice you.\p"
	.string "I was concentrating on digging these\n"
	.string "fossils out carefully.\p"
	.string "One careless strike, and they would\n"
	.string "crumble to pieces.\p"
	.string "My name is STEVEN.\p"
	.string "I'm interested in rare stones,\n"
	.string "so I travel here and there.\p"
	.string "… … … … … …\p"
	.string "What? TEAM MAGMA was here, and they\n"
	.string "stole PROF. COZMO's METEORITE?\p"
	.string "I was so absorbed in these fossils\n"
	.string "that I didn't notice a thing…\p"
	.string "And you stood up to them yourself?\n"
	.string "Thank you for stepping in.\p"
	.string "I should have been there to help.\p"
	.string "As for the fossils, I found two\n"
	.string "in this tunnel. I'll keep this one.\p"
	.string "The second one, there in the crater,\n"
	.string "is yours if you want it.\p"
	.string "Oh?\n"
	.string "A LETTER for me?$"

MeteorFalls_FossilTunnel_Text_StevenThankYouTakeThis:
	.string "STEVEN: Okay, thank you.\p"
	.string "You came all the way through\n"
	.string "METEOR FALLS to deliver that.\l"
	.string "I need to thank you.\p"
	.string "Let me see…\n"
	.string "I'll give you this TM.\p"
	.string "It contains my favorite move,\n"
	.string "STEEL WING.$"

MeteorFalls_FossilTunnel_Text_StevenGoodbye:
	.string "STEVEN: Don't forget that fossil.\n"
	.string "DEVON in RUSTBORO can revive it.\p"
	.string "Now, I've got to hurry along.$"

MeteorFalls_FossilTunnel_Text_FossilHalfBuried:
	.string "A fossil is half-buried in the crater.\p"
	.string "The man beside it is digging it out\n"
	.string "very carefully…$"

MeteorFalls_FossilTunnel_Text_StevenCouldBecomeChampionLetsRegister:
	.string "STEVEN: Your POKéMON appear quite\n"
	.string "capable.\p"
	.string "If you keep training, you could even\n"
	.string "become the CHAMPION of the POKéMON\l"
	.string "LEAGUE one day. That's what I think.\p"
	.string "I know, since we've gotten to know each\n"
	.string "other, let's register one another in\l"
	.string "our POKéNAVS.\p"
	.string "… … … … … …$"

MeteorFalls_FossilTunnel_Text_RegisteredSteven:
	.string "Registered STEVEN\n"
	.string "in the POKéNAV.$"

MeteorFalls_FossilTunnel_Text_StevenBagIsFull:
	.string "Oh, your BAG is full…\n"
	.string "That's too bad, then.$"
