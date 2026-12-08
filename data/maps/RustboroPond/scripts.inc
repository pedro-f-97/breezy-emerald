RustboroPond_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroPond_OnTransition
	.byte 0

RustboroPond_OnTransition:
	call RustboroPond_EventScript_ShowOrHideWhiteHerbFlorist
	end

RustboroPond_EventScript_ShowOrHideWhiteHerbFlorist::
	goto_if_unset FLAG_MET_PRETTY_PETAL_SHOP_OWNER, RustboroPond_EventScript_HideWhiteHerbFlorist
	goto_if_unset FLAG_BADGE03_GET, RustboroPond_EventScript_HideWhiteHerbFlorist
	clearflag FLAG_HIDE_ROUTE_104_WHITE_HERB_FLORIST
	return

RustboroPond_EventScript_HideWhiteHerbFlorist::
	setflag FLAG_HIDE_ROUTE_104_WHITE_HERB_FLORIST
	return

RustboroPond_EventScript_ExpertF::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_CHESTO_BERRY_ROUTE_104, RustboroPond_EventScript_ReceivedBerry
	msgbox Route104_Text_PlantBerriesInSoilTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_CHESTO_BERRY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_CHESTO_BERRY_ROUTE_104
	msgbox Route104_Text_TrainersOftenMakeMonHoldBerries, MSGBOX_DEFAULT
	release
	end

RustboroPond_EventScript_ReceivedBerry::
	msgbox Route104_Text_TrainersOftenMakeMonHoldBerries, MSGBOX_DEFAULT
	release
	end

RustboroPond_EventScript_WhiteHerbFlorist::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_WHITE_HERB, RustboroPond_EventScript_ReceivedWhiteHerb
	msgbox RustboroPond_Text_DontNeedThisTakeIt, MSGBOX_DEFAULT
	giveitem ITEM_WHITE_HERB
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_WHITE_HERB
	release
	end

RustboroPond_EventScript_ReceivedWhiteHerb::
	msgbox RustboroPond_Text_FlowerShopSellingSaplings, MSGBOX_DEFAULT
	release
	end

RustboroPond_EventScript_RouteSignRustboro::
	msgbox RustboroPond_Text_RouteSignRustboro, MSGBOX_SIGN
	end

RustboroPond_EventScript_FlowerShopSign::
	msgbox RustboroPond_Text_PrettyPetalFlowShop, MSGBOX_SIGN
	end

RustboroPond_EventScript_TrainerTipsDoubleBattles::
	msgbox RustboroPond_Text_TrainerTipsDoubleBattles, MSGBOX_SIGN
	end

RustboroPond_EventScript_Boy2::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_TM_BULLET_SEED, RustboroPond_EventScript_ReceivedBulletSeed
	msgbox RustboroPond_Text_LikeFillingMouthWithSeedsTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_TM_BULLET_SEED
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_BULLET_SEED
	release
	end

RustboroPond_EventScript_ReceivedBulletSeed::
	msgbox RustboroPond_Text_TMsAreOneTimeUse, MSGBOX_DEFAULT
	release
	end

RustboroPond_EventScript_Ivan::
	trainerbattle_single TRAINER_IVAN, Route104_Text_IvanIntro, Route104_Text_IvanDefeat
	msgbox Route104_Text_IvanPostBattle, MSGBOX_AUTOCLOSE
	end

RustboroPond_EventScript_Haley::
	trainerbattle_single TRAINER_HALEY_1, Route104_Text_HaleyIntro, Route104_Text_HaleyDefeat, RustboroPond_EventScript_TryRegisterHaleyAfterBattle
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, RustboroPond_EventScript_RematchHaley
	setvar VAR_0x8004, TRAINER_HALEY_1
	specialvar VAR_RESULT, IsTrainerRegistered
	goto_if_eq VAR_RESULT, FALSE, RustboroPond_EventScript_TryRegisterHaley
	msgbox Route104_Text_HaleyPostBattle, MSGBOX_DEFAULT
	release
	end

RustboroPond_EventScript_TryRegisterHaleyAfterBattle::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	goto_if_set FLAG_HAS_MATCH_CALL, RustboroPond_EventScript_RegisterHaleyAfterBattle
	release
	end

RustboroPond_EventScript_RegisterHaleyAfterBattle::
	msgbox Route104_Text_HaleyRegister2, MSGBOX_DEFAULT
	register_matchcall TRAINER_HALEY_1
	release
	end

RustboroPond_EventScript_TryRegisterHaley::
	goto_if_set FLAG_HAS_MATCH_CALL, RustboroPond_EventScript_RegisterHaley
	msgbox Route104_Text_HaleyPostBattle, MSGBOX_DEFAULT
	release
	end

RustboroPond_EventScript_RegisterHaley::
	msgbox Route104_Text_HaleyRegister1, MSGBOX_DEFAULT
	register_matchcall TRAINER_HALEY_1
	release
	end

RustboroPond_EventScript_RematchHaley::
	trainerbattle_rematch TRAINER_HALEY_1, Route104_Text_HaleyRematchIntro, Route104_Text_HaleyRematchDefeat
	msgbox Route104_Text_HaleyPostRematch, MSGBOX_AUTOCLOSE
	end

RustboroPond_EventScript_Winston::
	trainerbattle_single TRAINER_WINSTON_1, Route104_Text_WinstonIntro, Route104_Text_WinstonDefeat, RustboroPond_EventScript_TryRegisterWinstonAfterBattle
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, RustboroPond_EventScript_RematchWinston
	setvar VAR_0x8004, TRAINER_WINSTON_1
	specialvar VAR_RESULT, IsTrainerRegistered
	goto_if_eq VAR_RESULT, FALSE, RustboroPond_EventScript_TryRegisterWinston
	msgbox Route104_Text_WinstonPostBattle, MSGBOX_DEFAULT
	release
	end

RustboroPond_EventScript_TryRegisterWinstonAfterBattle::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	goto_if_set FLAG_HAS_MATCH_CALL, RustboroPond_EventScript_RegisterWinstonAfterBattle
	release
	end

RustboroPond_EventScript_RegisterWinstonAfterBattle::
	msgbox Route104_Text_WinstonRegister2, MSGBOX_DEFAULT
	register_matchcall TRAINER_WINSTON_1
	release
	end

RustboroPond_EventScript_TryRegisterWinston::
	goto_if_set FLAG_HAS_MATCH_CALL, RustboroPond_EventScript_RegisterWinston
	msgbox Route104_Text_WinstonPostBattle, MSGBOX_DEFAULT
	release
	end

RustboroPond_EventScript_RegisterWinston::
	msgbox Route104_Text_WinstonRegister1, MSGBOX_DEFAULT
	register_matchcall TRAINER_WINSTON_1
	release
	end

RustboroPond_EventScript_RematchWinston::
	trainerbattle_rematch TRAINER_WINSTON_1, Route104_Text_WinstonRematchIntro, Route104_Text_WinstonRematchDefeat
	msgbox Route104_Text_WinstonPostRematch, MSGBOX_AUTOCLOSE
	end

RustboroPond_EventScript_Gina::
	trainerbattle_double TRAINER_GINA_AND_MIA_1, Route104_Text_GinaIntro, Route104_Text_GinaDefeat, Route104_Text_GinaNotEnoughMons
	special GetPlayerBigGuyGirlString
	msgbox Route104_Text_GinaPostBattle, MSGBOX_DEFAULT
	release
	end

RustboroPond_EventScript_Mia::
	trainerbattle_double TRAINER_GINA_AND_MIA_1, Route104_Text_MiaIntro, Route104_Text_MiaDefeat, Route104_Text_MiaNotEnoughMons
	special GetPlayerBigGuyGirlString
	msgbox Route104_Text_MiaPostBattle, MSGBOX_DEFAULT
	release
	end

@ Breezy Emerald: new trainers
RustboroPond_EventScript_Barrett::
	trainerbattle_single TRAINER_BARRETT, RustboroPond_Text_BarrettIntro, RustboroPond_Text_BarrettDefeat
	msgbox RustboroPond_Text_BarrettPostBattle, MSGBOX_AUTOCLOSE
	end

RustboroPond_EventScript_Ivy::
	trainerbattle_double TRAINER_IVY_AND_OWEN, RustboroPond_Text_IvyIntro, RustboroPond_Text_IvyDefeat, RustboroPond_Text_IvyNotEnoughMons
	msgbox RustboroPond_Text_IvyPostBattle, MSGBOX_AUTOCLOSE
	end

RustboroPond_EventScript_Owen::
	trainerbattle_double TRAINER_IVY_AND_OWEN, RustboroPond_Text_OwenIntro, RustboroPond_Text_OwenDefeat, RustboroPond_Text_OwenNotEnoughMons
	msgbox RustboroPond_Text_OwenPostBattle, MSGBOX_AUTOCLOSE
	end

RustboroPond_Text_BarrettIntro:
	.string "Shh! The fish bite best at this end\n"
	.string "of the pier. Don't scare them off!$"

RustboroPond_Text_BarrettDefeat:
	.string "You scared off more than the fish…$"

RustboroPond_Text_BarrettPostBattle:
	.string "IVAN fishes from the north pier.\n"
	.string "He says this end has nothing but\l"
	.string "MAGIKARP. He's wrong, you know.$"

RustboroPond_Text_IvyIntro:
	.string "IVY: This pond is our favorite date\n"
	.string "spot! The flowers, the water…\p"
	.string "Don't spoil the mood! Let's battle!$"

RustboroPond_Text_IvyDefeat:
	.string "IVY: Our date is ruined…$"

RustboroPond_Text_IvyPostBattle:
	.string "IVY: OWEN asked me out right here,\n"
	.string "by the pond. I'll never forget it!$"

RustboroPond_Text_IvyNotEnoughMons:
	.string "IVY: We're a couple, so we battle\n"
	.string "as a pair. Bring two POKéMON!$"

RustboroPond_Text_OwenIntro:
	.string "OWEN: I was about to buy IVY some\n"
	.string "flowers! Fine, let's battle first!$"

RustboroPond_Text_OwenDefeat:
	.string "OWEN: Not in front of IVY…$"

RustboroPond_Text_OwenPostBattle:
	.string "OWEN: Every weekend we walk around\n"
	.string "the pond, then stop by the FLOWER\l"
	.string "SHOP. Best dates in HOENN!$"

RustboroPond_Text_OwenNotEnoughMons:
	.string "OWEN: Only one POKéMON? Sorry, we\n"
	.string "only battle two-on-two.$"

RustboroPond_Text_LikeFillingMouthWithSeedsTakeThis:
	.string "I like filling my mouth with seeds,\n"
	.string "then spitting them out fast!\p"
	.string "You can have this, so you try it out!\p"
	.string "Use it on a POKéMON, and it will learn\n"
	.string "a move for firing seeds rapidly.$"

RustboroPond_Text_TMsAreOneTimeUse:
	.string "A word of advice!\p"
	.string "A TM, TECHNICAL MACHINE, is good only\n"
	.string "for one-time use.\p"
	.string "Once you use it, it's gone.\n"
	.string "Think twice before using it!$"

RustboroPond_Text_DontNeedThisTakeIt:
	.string "This FLOWER SHOP started selling\n"
	.string "saplings recently.\p"
	.string "It made me so happy, I went overboard\n"
	.string "shopping.\p"
	.string "I don't need this WHITE HERB anymore.\n"
	.string "Would you take it, please?$"

RustboroPond_Text_FlowerShopSellingSaplings:
	.string "This FLOWER SHOP started selling\n"
	.string "saplings recently.\p"
	.string "It made me so happy, I went overboard\n"
	.string "shopping. Where should I put them?$"

RustboroPond_Text_RouteSignRustboro:
	.string "ROUTE 1O4\n"
	.string "{UP_ARROW} RUSTBORO CITY$"

RustboroPond_Text_PrettyPetalFlowShop:
	.string "PRETTY PETAL FLOWER SHOP$"

RustboroPond_Text_TrainerTipsDoubleBattles:
	.string "TRAINER TIPS\p"
	.string "In the HOENN region there are pairs\n"
	.string "of TRAINERS who challenge others\l"
	.string "for 2-on-2 POKéMON battles called\l"
	.string "DOUBLE BATTLES.\p"
	.string "In a DOUBLE BATTLE, the TRAINER must\n"
	.string "send out two POKéMON, the one at the\l"
	.string "left of the list and the top one.\l"
	.string "Watch how POKéMON are lined up.$"
