Route135_MapScripts::
	.byte 0

Route135_EventScript_Solana::
	trainerbattle_single TRAINER_SOLANA, Route135_Text_SolanaIntro, Route135_Text_SolanaDefeat
	msgbox Route135_Text_SolanaPostBattle, MSGBOX_AUTOCLOSE
	end

Route135_EventScript_Tomas::
	trainerbattle_single TRAINER_TOMAS, Route135_Text_TomasIntro, Route135_Text_TomasDefeat
	msgbox Route135_Text_TomasPostBattle, MSGBOX_AUTOCLOSE
	end

Route135_EventScript_Rocco::
	trainerbattle_single TRAINER_ROCCO, Route135_Text_RoccoIntro, Route135_Text_RoccoDefeat
	msgbox Route135_Text_RoccoPostBattle, MSGBOX_AUTOCLOSE
	end

Route135_EventScript_Duncan::
	trainerbattle_single TRAINER_DUNCAN, Route135_Text_DuncanIntro, Route135_Text_DuncanDefeat
	msgbox Route135_Text_DuncanPostBattle, MSGBOX_AUTOCLOSE
	end

@ Gives HM05 Rock Climb once; checks the Bag, as an HM cannot be lost
Route135_EventScript_Hiker::
	lock
	faceplayer
	checkitem ITEM_HM_ROCK_CLIMB
	goto_if_eq VAR_RESULT, TRUE, Route135_EventScript_HikerExplainRockClimb
	msgbox Route135_Text_HikerTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_HM_ROCK_CLIMB
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
Route135_EventScript_HikerExplainRockClimb::
	msgbox Route135_Text_HikerExplainRockClimb, MSGBOX_DEFAULT
	release
	end

Route135_Text_SolanaIntro:
	.string "I came all the way out here for a\n"
	.string "picnic in the middle of the island!$"

Route135_Text_SolanaDefeat:
	.string "Oh no, my picnic is ruined!$"

Route135_Text_SolanaPostBattle:
	.string "The sand here is so warm. It's the\n"
	.string "perfect spot to rest after battling.$"

Route135_Text_TomasIntro:
	.string "I've set up camp right here.\n"
	.string "This is my turf now!$"

Route135_Text_TomasDefeat:
	.string "My camp… defeated…$"

Route135_Text_TomasPostBattle:
	.string "At night, you can hear the waves\n"
	.string "from every side of the island.$"

Route135_Text_RoccoIntro:
	.string "I came out of GRANITE CAVE to get\n"
	.string "some sun. Care for a battle?$"

Route135_Text_RoccoDefeat:
	.string "Rock solid, but not solid enough.$"

Route135_Text_RoccoPostBattle:
	.string "Islands like this one are the peaks\n"
	.string "of mountains under the sea.$"

Route135_Text_DuncanIntro:
	.string "The dragons of this island answer\n"
	.string "only to the strong. Show me!$"

Route135_Text_DuncanDefeat:
	.string "Your strength is real.\n"
	.string "I acknowledge it.$"

Route135_Text_DuncanPostBattle:
	.string "Keep training. A true dragon tamer\n"
	.string "never stops growing.$"

Route135_Text_HikerTakeThis:
	.string "See the rocks behind this house?\n"
	.string "I climb them every morning before\l"
	.string "breakfast!\p"
	.string "You look like you've got sturdy legs.\n"
	.string "Here, this will take you higher than\l"
	.string "any trail!$"

Route135_Text_HikerExplainRockClimb:
	.string "That HM is ROCK CLIMB. It lets\n"
	.string "a POKéMON scale rugged, rocky walls.\p"
	.string "You'll need the KNUCKLE BADGE from\n"
	.string "DEWFORD's GYM to use it outside of\l"
	.string "battle.$"
