FortreeCity_DecorationShop_MapScripts::
	.byte 0

FortreeCity_DecorationShop_EventScript_PokefanM::
	msgbox FortreeCity_DecorationShop_Text_BreezeInTreetops, MSGBOX_NPC
	end

FortreeCity_DecorationShop_EventScript_Girl::
	msgbox FortreeCity_DecorationShop_Text_ViewFromTreehouses, MSGBOX_NPC
	end

FortreeCity_DecorationShop_EventScript_ClerkDesks::
	msgbox FortreeCity_DecorationShop_Text_Restocking, MSGBOX_NPC
	end

FortreeCity_DecorationShop_EventScript_ClerkChairs::
	msgbox FortreeCity_DecorationShop_Text_BusinessIsSlow, MSGBOX_NPC
	end

FortreeCity_DecorationShop_Text_BreezeInTreetops:
	.string "Living up in the trees is wonderful.\p"
	.string "The breeze up here is so refreshing!$"

FortreeCity_DecorationShop_Text_ViewFromTreehouses:
	.string "I love FORTREE CITY!\n"
	.string "The view from the treehouses\l"
	.string "is so pretty.$"

FortreeCity_DecorationShop_Text_Restocking:
	.string "Welcome!\p"
	.string "I'm sorry, we're restocking right now.\n"
	.string "Please come back another time!$"

FortreeCity_DecorationShop_Text_BusinessIsSlow:
	.string "Business has been slow lately…\p"
	.string "Everyone in FORTREE would rather relax\n"
	.string "up in the treetops.$"
