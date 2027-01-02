DesertCanyonRest_MapScripts::
	.byte 0

DesertCanyonRest_EventScript_Innkeeper::
	lock
	faceplayer
	msgbox DesertCanyonRest_Text_WantToRest, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, DesertCanyonRest_EventScript_Rest
	goto DesertCanyonRest_EventScript_DeclineRest
	end

DesertCanyonRest_EventScript_Rest::
	msgbox DesertCanyonRest_Text_BedIsYours, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox DesertCanyonRest_Text_StillTired, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, DesertCanyonRest_EventScript_Rest
	goto DesertCanyonRest_EventScript_DeclineRest
	end

DesertCanyonRest_EventScript_DeclineRest::
	msgbox DesertCanyonRest_Text_SafeTrails, MSGBOX_DEFAULT
	release
	end

DesertCanyonRest_EventScript_DesertHiker::
	msgbox DesertCanyonRest_Text_DesertHiker, MSGBOX_NPC
	end

DesertCanyonRest_EventScript_CaveHiker::
	msgbox DesertCanyonRest_Text_CaveHiker, MSGBOX_NPC
	end

DesertCanyonRest_EventScript_BlackBelt::
	msgbox DesertCanyonRest_Text_BlackBelt, MSGBOX_NPC
	end

DesertCanyonRest_EventScript_OldMan::
	msgbox DesertCanyonRest_Text_OldMan, MSGBOX_NPC
	end

DesertCanyonRest_Text_WantToRest:
	.string "Whoa, look at those dusty shoes!\nYou came the hard way, didn't you?\p"
	.string "The desert, the cave, the canyon…\nNo one gets here without sore feet.\p"
	.string "How about a rest for you and your\nPOKéMON?$"

DesertCanyonRest_Text_BedIsYours:
	.string "Good call! Drop your bag anywhere.\nThe bed's all yours.$"

DesertCanyonRest_Text_StillTired:
	.string "Ha! Your POKéMON look ready to\nclimb a mountain!\p"
	.string "Or would you like to rest a little\nlonger?$"

DesertCanyonRest_Text_SafeTrails:
	.string "All right! Safe trails, friend.\nOur door is always open.$"

DesertCanyonRest_Text_DesertHiker:
	.string "I tried to cross the desert without\nGO-GOGGLES once.\p"
	.string "The sandstorm sent me right back.\nI'm still shaking sand out of my\lboots!$"

DesertCanyonRest_Text_CaveHiker:
	.string "It's so dark in that cave, I said\nsorry to someone I bumped into.\p"
	.string "It was a rock.$"

DesertCanyonRest_Text_BlackBelt:
	.string "I came out here to train from dawn\nto dusk!\p"
	.string "But this chair is so comfortable…\nI'll start tomorrow.$"

DesertCanyonRest_Text_OldMan:
	.string "I've walked this trail to FORTREE\nsince before I had a beard.\p"
	.string "The canyon hasn't changed a bit.\nMy knees certainly have!$"
