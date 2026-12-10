MossdeepCity_House3_MapScripts::
	.byte 0

MossdeepCity_House3_EventScript_SuperRodFisherman::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_SUPER_ROD, MossdeepCity_House3_EventScript_ReceivedSuperRod
	msgbox MossdeepCity_House3_Text_YouWantSuperRod, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_House3_EventScript_DeclineSuperRod
	msgbox MossdeepCity_House3_Text_SuperRodIsSuper, MSGBOX_DEFAULT
	@ Breezy Emerald: gives the best bait for the single Fishing Rod (rod level 3)
	@ instead of the Super Rod, and the Fishing Rod itself if the player has none
	goto_if_set FLAG_RECEIVED_OLD_ROD, MossdeepCity_House3_EventScript_GiveSuperBait
	msgbox MossdeepCity_House3_Text_NoRodTakeThisOne, MSGBOX_DEFAULT
	giveitem ITEM_OLD_ROD
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_OLD_ROD
MossdeepCity_House3_EventScript_GiveSuperBait::
	playfanfare MUS_OBTAIN_ITEM
	message MossdeepCity_House3_Text_RodGotSuperBait
	waitmessage
	waitfanfare
	setflag FLAG_RECEIVED_SUPER_ROD
	msgbox MossdeepCity_House3_Text_TryDroppingRodInWater, MSGBOX_DEFAULT
	release
	end

MossdeepCity_House3_EventScript_ReceivedSuperRod::
	msgbox MossdeepCity_House3_Text_GoAfterSeafloorPokemon, MSGBOX_DEFAULT
	release
	end

MossdeepCity_House3_EventScript_DeclineSuperRod::
	msgbox MossdeepCity_House3_Text_DontYouLikeToFish, MSGBOX_DEFAULT
	release
	end

MossdeepCity_House3_Text_YouWantSuperRod:
	.string "Hey there, TRAINER!\n"
	.string "A SUPER BAIT really is super!\p"
	.string "Say all you want, but this baby can\n"
	.string "lure POKéMON off the seafloor!\p"
	.string "What do you think?\n"
	.string "You want it, don't you?$"

MossdeepCity_House3_Text_SuperRodIsSuper:
	.string "You bet, you bet!\n"
	.string "A SUPER BAIT is really super!$"

MossdeepCity_House3_Text_NoRodTakeThisOne:
	.string "Hunh? You don't have a ROD?\n"
	.string "Then take this one, too!$"

MossdeepCity_House3_Text_RodGotSuperBait:
	.string "{PLAYER}'s FISHING ROD got\n"
	.string "a SUPER BAIT!$"

MossdeepCity_House3_Text_TryDroppingRodInWater:
	.string "If there's any water, try dropping in\n"
	.string "your ROD and see what bites!$"

MossdeepCity_House3_Text_DontYouLikeToFish:
	.string "Hunh?\n"
	.string "Don't you like to fish?$"

MossdeepCity_House3_Text_GoAfterSeafloorPokemon:
	.string "Go after the seafloor POKéMON with\n"
	.string "your SUPER BAIT.$"

