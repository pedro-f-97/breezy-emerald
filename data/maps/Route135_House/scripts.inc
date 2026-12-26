Route135_House_MapScripts::
	.byte 0

@ Gives two random Berries a day, only those that halve a super-effective hit
Route135_House_EventScript_OldWoman::
	lock
	faceplayer
	dotimebasedevents
	goto_if_set FLAG_DAILY_ROUTE_135_RECEIVED_BERRY, Route135_House_EventScript_ReceivedBerriesToday
	msgbox Route135_House_Text_TakeTheseBerries, MSGBOX_DEFAULT
	call Route135_House_EventScript_GiveResistBerry
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DAILY_ROUTE_135_RECEIVED_BERRY
	msgbox Route135_House_Text_HaveAnotherOne, MSGBOX_DEFAULT
	call Route135_House_EventScript_GiveResistBerry
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Route135_House_Text_ComeBackTomorrow, MSGBOX_DEFAULT
	release
	end

@ Occa to Babiri cover sixteen types; Roseli (Fairy) is apart in the list,
@ so it gets one chance in seventeen, the same as each of the others
Route135_House_EventScript_GiveResistBerry::
	random 17
	goto_if_eq VAR_RESULT, 16, Route135_House_EventScript_GiveRoseliBerry
	giverandomberry BERRY_ID_OCCA, BERRY_ID_BABIRI
	return

Route135_House_EventScript_GiveRoseliBerry::
	giveitem ITEM_ROSELI_BERRY
	return

Route135_House_EventScript_ReceivedBerriesToday::
	msgbox Route135_House_Text_ComeBackTomorrow, MSGBOX_DEFAULT
	release
	end

Route135_House_EventScript_AromaLady::
	msgbox Route135_House_Text_WantToBeLikeMom, MSGBOX_NPC
	end

Route135_House_Text_TakeTheseBerries:
	.string "Oh my, a visitor! Welcome, dear.\p"
	.string "My garden gives me more BERRIES\n"
	.string "than these old hands can use.\p"
	.string "These ones soften a blow that hits\n"
	.string "a POKéMON's weak spot. Take one!$"

Route135_House_Text_HaveAnotherOne:
	.string "And here, have another one.$"

Route135_House_Text_ComeBackTomorrow:
	.string "My plants need a day to rest.\n"
	.string "Come back tomorrow, dear.$"

Route135_House_Text_WantToBeLikeMom:
	.string "I love my mom so much!\p"
	.string "She knows everything about plants\n"
	.string "and BERRIES, and I want to be just\l"
	.string "like her one day.\p"
	.string "That's why I'm learning from her\n"
	.string "every day!$"
