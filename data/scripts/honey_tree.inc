@ Breezy Emerald: honey trees. Every MB_HONEY_TREE metatile runs this script;
@ the wild Pokémon comes from the map's honey_mons table.
EventScript_HoneyTree::
	lockall
	special CheckHoneyTreeMons
	goto_if_eq VAR_RESULT, FALSE, EventScript_HoneyTree_NoMons
	checkitem ITEM_HONEY
	goto_if_eq VAR_RESULT, FALSE, EventScript_HoneyTree_NoHoney
	msgbox HoneyTree_Text_WantToSpreadHoney, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_HoneyTree_End
	removeitem ITEM_HONEY
	playse SE_M_SWEET_SCENT
	message HoneyTree_Text_SpreadHoney
	waitmessage
	waitse
	waitbuttonpress
	closemessage
	special StartHoneyTreeBattle
	waitstate
	releaseall
	end

EventScript_HoneyTree_NoMons::
	msgbox HoneyTree_Text_SweetAroma, MSGBOX_DEFAULT
	releaseall
	end

EventScript_HoneyTree_NoHoney::
	msgbox HoneyTree_Text_NoHoney, MSGBOX_DEFAULT
	releaseall
	end

EventScript_HoneyTree_End::
	releaseall
	end

HoneyTree_Text_SweetAroma:
	.string "A sweet aroma drifts from this tree.$"

HoneyTree_Text_NoHoney:
	.string "A sweet aroma drifts from this tree.\p"
	.string "Spreading some Honey on it might\n"
	.string "draw out wild Pokémon…$"

HoneyTree_Text_WantToSpreadHoney:
	.string "A sweet aroma drifts from this tree.\p"
	.string "Spread some Honey on it?$"

HoneyTree_Text_SpreadHoney:
	.string "{PLAYER} spread Honey on the tree.\p"
	.string "You wait a few moments…$"
