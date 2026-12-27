RustboroCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroCity_OnTransition
	.byte 0

@ Breezy Emerald: Match Call comes with the POKéNAV from Mom, so the Devon
@ scientist scene that added it after leaving Devon Corp. was removed.
RustboroCity_OnTransition:
	setflag FLAG_VISITED_RUSTBORO_CITY
	call Common_EventScript_SetupRivalGfxId
	call_if_set FLAG_DEFEATED_RIVAL_RUSTBORO, RustboroCity_EventScript_HideRival
	call RustboroCity_EventScript_TryMoveDayCareMan
	setvar VAR_0x8008, LOCALID_DAYCARE_MON_0
	setvar VAR_0x8009, LOCALID_DAYCARE_MON_1
	call RustboroCity_EventScript_SetUpDaycareMons
	end

@ Breezy Emerald: the rival does not stay in the city after being defeated.
RustboroCity_EventScript_HideRival:
	setflag FLAG_HIDE_RUSTBORO_CITY_RIVAL
	return

@ Breezy Emerald: also called by Route 115, which shows clones of these Pokémon.
@ VAR_0x8008 and VAR_0x8009 hold their local IDs in the current map.
RustboroCity_EventScript_SetUpDaycareMons::
	@ set flags for OW daycare mons (VAR_OBJ_GFX_ID_0 is the rival's)
	setflag FLAG_TEMP_1
	setflag FLAG_TEMP_2
	getdaycaregfx VAR_OBJ_GFX_ID_1, VAR_OBJ_GFX_ID_2, VAR_TEMP_A, VAR_TEMP_B
	switch VAR_RESULT
	case 2, RustboroCity_EventScript_ShowDaycareMon1
	case 1, RustboroCity_EventScript_ShowDaycareMon0
	return

RustboroCity_EventScript_ShowDaycareMon1:
	@ set pokemon movement type based on compatibility
	special SetDaycareCompatibilityString
	call_if_eq VAR_RESULT, PARENTS_INCOMPATIBLE, RustboroCity_EventScript_DaycareMonIncompatible
	@ Don't do anything if PARENTS_LOW_COMPATIBILITY
	call_if_eq VAR_RESULT, PARENTS_MED_COMPATIBILITY, RustboroCity_EventScript_DaycareMonMedCompatibility
	call_if_eq VAR_RESULT, PARENTS_MAX_COMPATIBILITY, RustboroCity_EventScript_DaycareMonMaxCompatibility
	clearflag FLAG_TEMP_2
RustboroCity_EventScript_ShowDaycareMon0:
	clearflag FLAG_TEMP_1
	return

RustboroCity_EventScript_DaycareMonIncompatible: @ mons never face each other
	setobjectmovementtype VAR_0x8008, MOVEMENT_TYPE_FACE_DOWN_UP_AND_LEFT
	setobjectmovementtype VAR_0x8009, MOVEMENT_TYPE_FACE_DOWN_UP_AND_RIGHT
	return

RustboroCity_EventScript_DaycareMonMedCompatibility: @ down and towards each other
	setobjectmovementtype VAR_0x8008, MOVEMENT_TYPE_FACE_DOWN_AND_RIGHT
	setobjectmovementtype VAR_0x8009, MOVEMENT_TYPE_FACE_DOWN_AND_LEFT
	return

RustboroCity_EventScript_DaycareMonMaxCompatibility: @ facing; walk in place
	setobjectmovementtype VAR_0x8008, MOVEMENT_TYPE_WALK_IN_PLACE_RIGHT
	setobjectmovementtype VAR_0x8009, MOVEMENT_TYPE_WALK_IN_PLACE_LEFT
	return

@ Breezy Emerald: the Day Care moved here from Route 117. The Day Care Man
@ steps down next to the sign when an egg is waiting.
RustboroCity_EventScript_TryMoveDayCareMan::
	goto_if_unset FLAG_PENDING_DAYCARE_EGG, RustboroCity_EventScript_StopMoveDayCareMan
	setobjectxyperm LOCALID_DAYCARE_MAN, 30, 8
RustboroCity_EventScript_StopMoveDayCareMan::
	return

RustboroCity_EventScript_DayCareSign::
	msgbox RustboroCity_Text_DayCareSign, MSGBOX_SIGN
	end

@ Breezy Emerald: the police guard the city until the Devon Goods are returned.
@ The officer at the Gym door blocks it, so the Gym opens only after the
@ Team Aqua robbery is dealt with (FLAG_HIDE_RUSTBORO_CITY_POLICE).
RustboroCity_EventScript_GymPoliceman::
	lock
	faceplayer
	goto_if_set FLAG_RECOVERED_DEVON_GOODS, RustboroCity_EventScript_PolicemanGoodsRecovered
	goto_if_set FLAG_DEVON_GOODS_STOLEN, RustboroCity_EventScript_GymPolicemanGoodsStolen
	msgbox RustboroCity_Text_GymPolicemanClosed, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_GymPolicemanGoodsStolen::
	msgbox RustboroCity_Text_GymPolicemanGoodsStolen, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_PolicemanGoodsRecovered::
	msgbox RustboroCity_Text_PolicemanGoodsRecovered, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_DevonPoliceman::
	lock
	faceplayer
	goto_if_set FLAG_RECOVERED_DEVON_GOODS, RustboroCity_EventScript_PolicemanGoodsRecovered
	goto_if_set FLAG_DEVON_GOODS_STOLEN, RustboroCity_EventScript_DevonPolicemanGoodsStolen
	msgbox RustboroCity_Text_DevonPolicemanGuarding, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_DevonPolicemanGoodsStolen::
	msgbox RustboroCity_Text_DevonPolicemanGoodsStolen, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_SchoolPoliceman::
	lock
	faceplayer
	goto_if_set FLAG_RECOVERED_DEVON_GOODS, RustboroCity_EventScript_PolicemanGoodsRecovered
	goto_if_set FLAG_DEVON_GOODS_STOLEN, RustboroCity_EventScript_SchoolPolicemanGoodsStolen
	msgbox RustboroCity_Text_SchoolPolicemanGuarding, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_SchoolPolicemanGoodsStolen::
	msgbox RustboroCity_Text_SchoolPolicemanGoodsStolen, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_FatMan::
	lock
	faceplayer
	goto_if_set FLAG_DEVON_GOODS_STOLEN, RustboroCity_EventScript_FatManSawGrunt
	msgbox RustboroCity_Text_WeShortenItToDevon, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_FatManSawGrunt::
	msgbox RustboroCity_Text_SneakyLookingManWentAroundCorner, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_DevonEmployee2::
	lock
	faceplayer
	msgbox RustboroCity_Text_YoureNewAroundHere, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_Woman::
	msgbox RustboroCity_Text_GymLeaderIsntEasyWithFire, MSGBOX_NPC
	end

RustboroCity_EventScript_Man1::
	lock
	faceplayer
	goto_if_set FLAG_BADGE01_GET, RustboroCity_EventScript_Man1HaveBadge
	msgbox RustboroCity_Text_HaveYouChallengedGym, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_Man1HaveBadge::
	msgbox RustboroCity_Text_HeyThatsRustborosGymBadge, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_Boy2::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_POKENAV, RustboroCity_EventScript_Boy2BrineyLeftTunnel
	msgbox RustboroCity_Text_MrBrineyWalksInTheTunnel, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_Boy2BrineyLeftTunnel::
	msgbox RustboroCity_Text_MrBrineyLovesPeeko, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_Twin::
	msgbox RustboroCity_Text_WowYouHavePokemon, MSGBOX_NPC
	end

RustboroCity_EventScript_NinjaBoy::
	msgbox RustboroCity_Text_CatchRarePokemonIfIGoToSchool, MSGBOX_SIGN
	end

RustboroCity_EventScript_TunnelSign::
	msgbox RustboroCity_Text_TunnelNearingCompletion, MSGBOX_SIGN
	end

RustboroCity_EventScript_DevonCorpSign::
	msgbox RustboroCity_Text_DevonCorpSign, MSGBOX_SIGN
	end

RustboroCity_EventScript_GymSign::
	msgbox RustboroCity_Text_GymSign, MSGBOX_SIGN
	end

@ Unused
RustboroCity_EventScript_DevonCorpBranchOfficeSign::
	msgbox RustboroCity_Text_DevonCorpBranchOfficeSign, MSGBOX_SIGN
	end

RustboroCity_EventScript_CitySign::
	msgbox RustboroCity_Text_CitySign, MSGBOX_SIGN
	end

RustboroCity_EventScript_TrainersSchoolSign::
	msgbox RustboroCity_Text_TrainersSchoolSign, MSGBOX_SIGN
	end

RustboroCity_EventScript_CuttersHouseSign::
	msgbox RustboroCity_Text_CuttersHouse, MSGBOX_SIGN
	end

RustboroCity_EventScript_LittleBoy::
	lock
	faceplayer
	msgbox RustboroCity_Text_PokemonCanChangeLookFromExp, MSGBOX_DEFAULT
	applymovement LOCALID_RUSTBORO_LITTLE_BOY, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

RustboroCity_EventScript_LittleGirl::
	lock
	faceplayer
	msgbox RustboroCity_Text_PokemonChangeShape, MSGBOX_DEFAULT
	applymovement LOCALID_RUSTBORO_LITTLE_GIRL, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

RustboroCity_EventScript_Man2::
	lock
	faceplayer
	msgbox RustboroCity_Text_TradePokemonGrowFast, MSGBOX_DEFAULT
	release
	end

@ Breezy Emerald: the scene starts on row y 25 (x 18-23), at the top of the
@ central street, so it plays further from the Gym; the old triggers at
@ x 23, y 20-24 stay as a fallback for a player who goes around by the west.
@ VAR_0x8004 is not read by the scene, so the new triggers reuse Trigger0.
RustboroCity_EventScript_StolenGoodsTrigger0::
	lockall
	setobjectxyperm LOCALID_RUSTBORO_DEVON_EMPLOYEE, 14, 21
	setobjectmovementtype LOCALID_RUSTBORO_DEVON_EMPLOYEE, MOVEMENT_TYPE_FACE_RIGHT
	setvar VAR_0x8004, 0
	goto RustboroCity_EventScript_StolenGoodsScene
	end

RustboroCity_EventScript_StolenGoodsTrigger1::
	lockall
	setobjectxyperm LOCALID_RUSTBORO_DEVON_EMPLOYEE, 14, 21
	setobjectmovementtype LOCALID_RUSTBORO_DEVON_EMPLOYEE, MOVEMENT_TYPE_FACE_RIGHT
	setvar VAR_0x8004, 1
	goto RustboroCity_EventScript_StolenGoodsScene
	end

RustboroCity_EventScript_StolenGoodsTrigger2::
	lockall
	setobjectxyperm LOCALID_RUSTBORO_DEVON_EMPLOYEE, 14, 21
	setobjectmovementtype LOCALID_RUSTBORO_DEVON_EMPLOYEE, MOVEMENT_TYPE_FACE_RIGHT
	setvar VAR_0x8004, 2
	goto RustboroCity_EventScript_StolenGoodsScene
	end

RustboroCity_EventScript_StolenGoodsTrigger3::
	lockall
	setobjectxyperm LOCALID_RUSTBORO_DEVON_EMPLOYEE, 14, 21
	setobjectmovementtype LOCALID_RUSTBORO_DEVON_EMPLOYEE, MOVEMENT_TYPE_FACE_RIGHT
	setvar VAR_0x8004, 3
	goto RustboroCity_EventScript_StolenGoodsScene
	end

RustboroCity_EventScript_StolenGoodsTrigger4::
	lockall
	setobjectxyperm LOCALID_RUSTBORO_DEVON_EMPLOYEE, 14, 21
	setobjectmovementtype LOCALID_RUSTBORO_DEVON_EMPLOYEE, MOVEMENT_TYPE_FACE_RIGHT
	setvar VAR_0x8004, 4
	goto RustboroCity_EventScript_StolenGoodsScene
	end

RustboroCity_EventScript_StolenGoodsScene::
	msgbox RustboroCity_Text_OutOfTheWay, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	addobject LOCALID_RUSTBORO_GRUNT
	addobject LOCALID_RUSTBORO_DEVON_EMPLOYEE
	applymovement LOCALID_RUSTBORO_GRUNT, RustboroCity_Movement_GruntEscape
	waitmovement 0
	removeobject LOCALID_RUSTBORO_GRUNT
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, RustboroCity_Movement_EmployeeChaseGrunt1
	waitmovement 0
	msgbox RustboroCity_Text_WaitDontTakeMyGoods, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, RustboroCity_Movement_EmployeeChaseGrunt2
	waitmovement 0
	fadedefaultbgm
	removeobject LOCALID_RUSTBORO_DEVON_EMPLOYEE
	setobjectxyperm LOCALID_RUSTBORO_DEVON_EMPLOYEE, 30, 10
	clearflag FLAG_HIDE_RUSTBORO_CITY_DEVON_EMPLOYEE_1
	setflag FLAG_DEVON_GOODS_STOLEN
	setvar VAR_RUSTBORO_CITY_STATE, 2
	setvar VAR_RUSTURF_TUNNEL_STATE, 2
	setvar VAR_ROUTE116_STATE, 1
	clearflag FLAG_HIDE_ROUTE_116_MR_BRINEY
	clearflag FLAG_HIDE_RUSTURF_TUNNEL_PEEKO
	clearflag FLAG_HIDE_RUSTURF_TUNNEL_AQUA_GRUNT
	clearflag FLAG_HIDE_RUSTURF_TUNNEL_AQUA_GRUNT_2
	clearflag FLAG_HIDE_ROUTE_116_AQUA_GRUNT
	setflag FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY
	setflag FLAG_HIDE_BRINEYS_HOUSE_PEEKO
	releaseall
	end

@ Unused
RustboroCity_EventScript_ShadyCharacterTookOff::
	msgbox RustboroCity_Text_ShadyCharacterTookOffTowardsTunnel, MSGBOX_DEFAULT
	return

@ Unused
RustboroCity_EventScript_YouGotItThankYou::
	msgbox RustboroCity_Text_YouGotItThankYou, MSGBOX_DEFAULT
	return

@ Unknown, unused employee movements. Based on the differences in movement theyre for approaching an object (probably the player) in different positions
RustboroCity_EventScript_EmployeeApproachUp::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, RustboroCity_Movement_EmployeeApproachUp
	waitmovement 0
	return

@ Unused, see above
RustboroCity_EventScript_EmployeeApproachLeft::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, RustboroCity_Movement_EmployeeApproachLeft
	waitmovement 0
	return

@ Unused, see above
RustboroCity_EventScript_EmployeeApproachRight::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, RustboroCity_Movement_EmployeeApproachRight
	waitmovement 0
	return

@ Unused, see above
RustboroCity_EventScript_EmployeeApproachDown::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, RustboroCity_Movement_EmployeeApproachDown
	waitmovement 0
	return

@ Unused, similar movement to the above scripts
RustboroCity_EventScript_EmployeeApproachPlayerFar::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, RustboroCity_Movement_EmployeeApproachPlayerFar
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	return

@ Unused
RustboroCity_Movement_GruntEscapeExtended:
	walk_faster_right
	walk_faster_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

RustboroCity_Movement_GruntEscape:
	walk_faster_right
	walk_faster_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

RustboroCity_Movement_EmployeeChaseGrunt1:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

RustboroCity_Movement_EmployeeChaseGrunt2:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

@ Functionally unused
RustboroCity_Movement_EmployeeApproachUp:
	walk_down
	walk_right
	walk_right
	step_end

@ Functionally unused
RustboroCity_Movement_EmployeeApproachLeft:
	walk_down
	walk_down
	walk_right
	walk_right
	step_end

@ Functionally unused
RustboroCity_Movement_EmployeeApproachRight:
	walk_down
	walk_down
	walk_right
	walk_right
	step_end

@ Functionally unused
RustboroCity_Movement_EmployeeApproachDown:
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	step_end

@ Functionally unused
RustboroCity_Movement_EmployeeApproachPlayerFar:
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_down
	step_end

RustboroCity_EventScript_DevonEmployee1::
	lock
	faceplayer
	goto_if_set FLAG_RECOVERED_DEVON_GOODS, RustboroCity_EventScript_ReturnGoodsSpokeToEmployee
	msgbox RustboroCity_Text_ShadyCharacterTookOffTowardsTunnel, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_ReturnGoodsSpokeToEmployee::
	waitse
	setvar VAR_TEMP_1, 4
	goto RustboroCity_EventScript_ReturnGoods
	end

RustboroCity_EventScript_HelpGetGoodsTrigger0::
	lockall
	setvar VAR_TEMP_1, 0
	goto RustboroCity_EventScript_EmployeeAskToGetGoods
	end

RustboroCity_EventScript_HelpGetGoodsTrigger1::
	lockall
	setvar VAR_TEMP_1, 1
	goto RustboroCity_EventScript_EmployeeAskToGetGoods
	end

RustboroCity_EventScript_HelpGetGoodsTrigger2::
	lockall
	setvar VAR_TEMP_1, 2
	goto RustboroCity_EventScript_EmployeeAskToGetGoods
	end

RustboroCity_EventScript_HelpGetGoodsTrigger3::
	lockall
	setvar VAR_TEMP_1, 3
	goto RustboroCity_EventScript_EmployeeAskToGetGoods
	end

RustboroCity_EventScript_EmployeeAskToGetGoods::
	call_if_eq VAR_TEMP_1, 0, RustboroCity_EventScript_EmployeeFacePlayerUp1
	call_if_eq VAR_TEMP_1, 1, RustboroCity_EventScript_EmployeeFacePlayerLeft1
	call_if_eq VAR_TEMP_1, 2, RustboroCity_EventScript_EmployeeFacePlayerDown1
	call_if_eq VAR_TEMP_1, 3, RustboroCity_EventScript_EmployeeApproachPlayerDown1
	setflag FLAG_INTERACTED_WITH_DEVON_EMPLOYEE_GOODS_STOLEN
	setvar VAR_RUSTBORO_CITY_STATE, 3
	copyobjectxytoperm LOCALID_RUSTBORO_DEVON_EMPLOYEE
	msgbox RustboroCity_Text_HelpMeIWasRobbed, MSGBOX_DEFAULT
	releaseall
	end

@ The below movement scripts are either partially or fully duplicated by the movement scripts when the player returns the goods
RustboroCity_EventScript_EmployeeFacePlayerUp1::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	return

RustboroCity_EventScript_EmployeeFacePlayerLeft1::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	return

RustboroCity_EventScript_EmployeeFacePlayerDown1::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	return

RustboroCity_EventScript_EmployeeApproachPlayerDown1::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, RustboroCity_Movement_EmployeeApproachPlayerDown
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	return

RustboroCity_Movement_EmployeeApproachPlayerDown:
	walk_down
	step_end

RustboroCity_EventScript_ReturnGoodsTrigger0::
	lockall
	setvar VAR_TEMP_1, 0
	goto RustboroCity_EventScript_ReturnGoods
	end

RustboroCity_EventScript_ReturnGoodsTrigger1::
	lockall
	setvar VAR_TEMP_1, 1
	goto RustboroCity_EventScript_ReturnGoods
	end

RustboroCity_EventScript_ReturnGoodsTrigger2::
	lockall
	setvar VAR_TEMP_1, 2
	goto RustboroCity_EventScript_ReturnGoods
	end

RustboroCity_EventScript_ReturnGoodsTrigger3::
	lockall
	setvar VAR_TEMP_1, 3
	goto RustboroCity_EventScript_ReturnGoods
	end

RustboroCity_EventScript_ReturnGoods::
	call_if_eq VAR_TEMP_1, 0, RustboroCity_EventScript_EmployeeFacePlayerUp2
	call_if_eq VAR_TEMP_1, 1, RustboroCity_EventScript_EmployeeFacePlayerLeft2
	call_if_eq VAR_TEMP_1, 2, RustboroCity_EventScript_EmployeeFacePlayerDown2
	call_if_eq VAR_TEMP_1, 3, RustboroCity_EventScript_EmployeeApproachPlayerDown2
	call_if_eq VAR_TEMP_1, 4, RustboroCity_EventScript_EmployeeFacePlayerRight
	msgbox RustboroCity_Text_YouGotItThankYou, MSGBOX_DEFAULT
	giveitem ITEM_GREAT_BALL
	call_if_eq VAR_RESULT, FALSE, RustboroCity_EventScript_BagFull
	msgbox RustboroCity_Text_PleaseComeWithMe, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_RETURNED_DEVON_GOODS
	setflag FLAG_HIDE_RUSTBORO_CITY_DEVON_EMPLOYEE_1
	setflag FLAG_HIDE_RUSTBORO_CITY_POLICE
	setvar VAR_RUSTBORO_CITY_STATE, 5
	delay 30
	warp MAP_RUSTBORO_CITY_DEVON_CORP_3F, 2, 2
	waitstate
	releaseall
	end

RustboroCity_EventScript_BagFull::
	msgbox RustboroCity_Text_YoureLoadedWithItems, MSGBOX_DEFAULT
	return

RustboroCity_EventScript_EmployeeFacePlayerUp2::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	return

RustboroCity_EventScript_EmployeeFacePlayerLeft2::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	return

RustboroCity_EventScript_EmployeeFacePlayerDown2::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	return

RustboroCity_EventScript_EmployeeApproachPlayerDown2::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, RustboroCity_Movement_EmployeeApproachPlayerDown
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	return

RustboroCity_EventScript_EmployeeFacePlayerRight::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_Delay48
	waitmovement 0
	return

RustboroCity_EventScript_Rival::
	lockall
	call_if_unset FLAG_MET_RIVAL_RUSTBORO, RustboroCity_EventScript_PlayRivalMusic
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_FacePlayer
	waitmovement 0
	goto RustboroCity_EventScript_RivalEncounter

RustboroCity_EventScript_PlayRivalMusic::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, RustboroCity_EventScript_PlayMayMusic
	goto_if_eq VAR_RESULT, FEMALE, RustboroCity_EventScript_PlayBrendanMusic
	return

RustboroCity_EventScript_PlayMayMusic::
	playbgm MUS_ENCOUNTER_MAY, TRUE
	return

RustboroCity_EventScript_PlayBrendanMusic::
	playbgm MUS_ENCOUNTER_BRENDAN, TRUE
	return

RustboroCity_EventScript_RivalTrigger0::
	lockall
	call RustboroCity_EventScript_PlayRivalMusic
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, RustboroCity_Movement_RivalApproachPlayer0
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	goto RustboroCity_EventScript_RivalEncounter

RustboroCity_EventScript_RivalTrigger1::
	lockall
	call RustboroCity_EventScript_PlayRivalMusic
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, RustboroCity_Movement_RivalApproachPlayer1
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	goto RustboroCity_EventScript_RivalEncounter

RustboroCity_EventScript_RivalTrigger2::
	lockall
	call RustboroCity_EventScript_PlayRivalMusic
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, RustboroCity_Movement_RivalApproachPlayer2
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	goto RustboroCity_EventScript_RivalEncounter

RustboroCity_EventScript_RivalTrigger3::
	lockall
	call RustboroCity_EventScript_PlayRivalMusic
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, RustboroCity_Movement_RivalApproachPlayer3
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	goto RustboroCity_EventScript_RivalEncounter

RustboroCity_EventScript_RivalTrigger4::
	lockall
	call RustboroCity_EventScript_PlayRivalMusic
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, RustboroCity_Movement_RivalApproachPlayer4
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	goto RustboroCity_EventScript_RivalEncounter

RustboroCity_EventScript_RivalTrigger5::
	lockall
	call RustboroCity_EventScript_PlayRivalMusic
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, RustboroCity_Movement_RivalApproachPlayer5
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	goto RustboroCity_EventScript_RivalEncounter

RustboroCity_EventScript_RivalTrigger6::
	lockall
	call RustboroCity_EventScript_PlayRivalMusic
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, RustboroCity_Movement_RivalApproachPlayer6
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	goto RustboroCity_EventScript_RivalEncounter

RustboroCity_EventScript_RivalTrigger7::
	lockall
	call RustboroCity_EventScript_PlayRivalMusic
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, RustboroCity_Movement_RivalApproachPlayer7
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	goto RustboroCity_EventScript_RivalEncounter

RustboroCity_EventScript_RivalTrigger8::
	lockall
	call RustboroCity_EventScript_PlayRivalMusic
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, RustboroCity_Movement_RivalApproachPlayer8
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	goto RustboroCity_EventScript_RivalEncounter

RustboroCity_EventScript_RivalTrigger9::
	lockall
	call RustboroCity_EventScript_PlayRivalMusic
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, RustboroCity_Movement_RivalApproachPlayer9
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	goto RustboroCity_EventScript_RivalEncounter

RustboroCity_EventScript_RivalEncounter::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, RustboroCity_EventScript_MayEncounter
	goto_if_eq VAR_RESULT, FEMALE, RustboroCity_EventScript_BrendanEncounter
	end

RustboroCity_EventScript_MayEncounter::
	goto_if_set FLAG_DEFEATED_RIVAL_RUSTBORO, RustboroCity_EventScript_MayBrineyHint
	goto_if_set FLAG_MET_RIVAL_RUSTBORO, RustboroCity_EventScript_MayAskToBattle
	setflag FLAG_MET_RIVAL_RUSTBORO
	msgbox RustboroCity_Text_MayHiLetsRegister, MSGBOX_DEFAULT
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox RustboroCity_Text_RegisteredMay, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_RIVAL_MATCH_CALL
	setvar VAR_ROUTE104_STATE, 2
	setvar VAR_0x8008, 0
	msgbox RustboroCity_Text_MayPassedBrineyWantToBattle, MSGBOX_DEFAULT
	goto RustboroCity_EventScript_BattleMay
	end

@ Breezy Emerald: the battle is mandatory. The row 53 triggers stay active
@ (VAR_RUSTBORO_CITY_STATE 7) until the rival is defeated.
RustboroCity_EventScript_MayAskToBattle::
	setvar VAR_0x8008, 1
	msgbox RustboroCity_Text_MayWantToBattle, MSGBOX_DEFAULT
	goto RustboroCity_EventScript_BattleMay
	end

RustboroCity_EventScript_BattleMay::
	msgbox RustboroCity_Text_MayImNotGoingToLose, MSGBOX_DEFAULT
	switch VAR_STARTER_MON
	case 0, RustboroCity_EventScript_BattleMayTreecko
	case 1, RustboroCity_EventScript_BattleMayTorchic
	case 2, RustboroCity_EventScript_BattleMayMudkip
	end

RustboroCity_EventScript_MayBrineyHint::
	msgbox RustboroCity_Text_MayMrBrineyHint, MSGBOX_DEFAULT
	goto RustboroCity_EventScript_RivalLeaves
	end

@ Breezy Emerald: the rival leaves during a short fade after the last words.
RustboroCity_EventScript_RivalLeaves::
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_RUSTBORO_RIVAL
	fadescreen FADE_FROM_BLACK
	call_if_eq VAR_0x8008, 0, RustboroCity_EventScript_RestoreBgm
	releaseall
	end

@ Breezy Emerald: after the rival is defeated, Scott and Tucker appear at the
@ south exit (see RustboroCity_EventScript_ScottChallenge).
RustboroCity_EventScript_DefeatedRival::
	setflag FLAG_DEFEATED_RIVAL_RUSTBORO
	setvar VAR_RUSTBORO_CITY_STATE, 8
	setvar VAR_RUSTBORO_SCOTT_CHALLENGE_STATE, 1
	clearflag FLAG_HIDE_RUSTBORO_CITY_SCOTT_CHALLENGE
	addobject LOCALID_RUSTBORO_SCOTT
	addobject LOCALID_RUSTBORO_TUCKER
	return

RustboroCity_EventScript_RestoreBgm::
	savebgm MUS_DUMMY
	fadedefaultbgm
	return

RustboroCity_EventScript_BattleMayTreecko::
	trainerbattle_no_intro TRAINER_MAY_RUSTBORO_TREECKO, RustboroCity_Text_MayDefeat
	call RustboroCity_EventScript_DefeatedRival
	goto RustboroCity_EventScript_MayBrineyHint
	end

RustboroCity_EventScript_BattleMayTorchic::
	trainerbattle_no_intro TRAINER_MAY_RUSTBORO_TORCHIC, RustboroCity_Text_MayDefeat
	call RustboroCity_EventScript_DefeatedRival
	goto RustboroCity_EventScript_MayBrineyHint
	end

RustboroCity_EventScript_BattleMayMudkip::
	trainerbattle_no_intro TRAINER_MAY_RUSTBORO_MUDKIP, RustboroCity_Text_MayDefeat
	call RustboroCity_EventScript_DefeatedRival
	goto RustboroCity_EventScript_MayBrineyHint
	end

RustboroCity_EventScript_BrendanEncounter::
	goto_if_set FLAG_DEFEATED_RIVAL_RUSTBORO, RustboroCity_EventScript_BrendanBrineyHint
	goto_if_set FLAG_MET_RIVAL_RUSTBORO, RustboroCity_EventScript_BrendanAskToBattle
	setflag FLAG_MET_RIVAL_RUSTBORO
	msgbox RustboroCity_Text_BrendanHiLetsRegister, MSGBOX_DEFAULT
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox RustboroCity_Text_RegisteredBrendan, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_RIVAL_MATCH_CALL
	setvar VAR_ROUTE104_STATE, 2
	msgbox RustboroCity_Text_BrendanPassedBrineyWantToBattle, MSGBOX_DEFAULT
	goto RustboroCity_EventScript_BattleBrendan
	end

RustboroCity_EventScript_BrendanAskToBattle::
	msgbox RustboroCity_Text_BrendanWantToBattle, MSGBOX_DEFAULT
	goto RustboroCity_EventScript_BattleBrendan
	end

RustboroCity_EventScript_BattleBrendan::
	msgbox RustboroCity_Text_BrendanIWontGoEasy, MSGBOX_DEFAULT
	switch VAR_STARTER_MON
	case 0, RustboroCity_EventScript_BattleBrendanTreecko
	case 1, RustboroCity_EventScript_BattleBrendanTorchic
	case 2, RustboroCity_EventScript_BattleBrendanMudkip
	end

RustboroCity_EventScript_BrendanBrineyHint::
	msgbox RustboroCity_Text_BrendanMrBrineyHint, MSGBOX_DEFAULT
	goto RustboroCity_EventScript_RivalLeaves
	end

RustboroCity_EventScript_BattleBrendanTreecko::
	trainerbattle_no_intro TRAINER_BRENDAN_RUSTBORO_TREECKO, RustboroCity_Text_BrendanDefeat
	call RustboroCity_EventScript_DefeatedRival
	goto RustboroCity_EventScript_BrendanBrineyHint
	end

RustboroCity_EventScript_BattleBrendanTorchic::
	trainerbattle_no_intro TRAINER_BRENDAN_RUSTBORO_TORCHIC, RustboroCity_Text_BrendanDefeat
	call RustboroCity_EventScript_DefeatedRival
	goto RustboroCity_EventScript_BrendanBrineyHint
	end

RustboroCity_EventScript_BattleBrendanMudkip::
	trainerbattle_no_intro TRAINER_BRENDAN_RUSTBORO_MUDKIP, RustboroCity_Text_BrendanDefeat
	call RustboroCity_EventScript_DefeatedRival
	goto RustboroCity_EventScript_BrendanBrineyHint
	end

@ Breezy Emerald: Scott's Battle Dome challenge. After the rival battle, Scott
@ and Tucker wait at the south exit (VAR_RUSTBORO_SCOTT_CHALLENGE_STATE 1) and
@ the row 57 triggers keep the player from going south until Tucker has been
@ beaten three times. Before each battle Scott heals the party, Tucker shows
@ his two Pokémon and the player chooses up to two. A loss does not white out:
@ the party is healed and the same battle can be retried.
@ The player first walks along row 57 to stand right in front of Scott (x 15)
@ or Tucker (x 16), so they do not talk from a distance.
RustboroCity_EventScript_ScottChallengeTrigger::
	lockall
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_lt VAR_TEMP_0, 15, RustboroCity_EventScript_ScottChallengeWalkRight
	call_if_gt VAR_TEMP_0, 16, RustboroCity_EventScript_ScottChallengeWalkLeft
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	goto RustboroCity_EventScript_ScottChallenge
	end

RustboroCity_EventScript_ScottChallengeWalkRight::
	applymovement LOCALID_PLAYER, Common_Movement_WalkRight
	waitmovement 0
	addvar VAR_TEMP_0, 1
	goto_if_lt VAR_TEMP_0, 15, RustboroCity_EventScript_ScottChallengeWalkRight
	return

RustboroCity_EventScript_ScottChallengeWalkLeft::
	applymovement LOCALID_PLAYER, Common_Movement_WalkLeft
	waitmovement 0
	subvar VAR_TEMP_0, 1
	goto_if_gt VAR_TEMP_0, 16, RustboroCity_EventScript_ScottChallengeWalkLeft
	return

RustboroCity_EventScript_Scott::
	lockall
	goto RustboroCity_EventScript_ScottChallenge
	end

RustboroCity_EventScript_Tucker::
	lockall
	goto RustboroCity_EventScript_ScottChallenge
	end

RustboroCity_EventScript_ScottChallenge::
	goto_if_eq VAR_RUSTBORO_SCOTT_CHALLENGE_ROUND, 3, RustboroCity_EventScript_ScottChallengeReward
	goto_if_set FLAG_RUSTBORO_SCOTT_CHALLENGE_EXPLAINED, RustboroCity_EventScript_ScottChallengeAskReady
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_SCOTT, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_SCOTT, Common_Movement_Delay48
	waitmovement 0
	msgbox RustboroCity_Text_ScottIntro, MSGBOX_DEFAULT
	msgbox RustboroCity_Text_TuckerIntro, MSGBOX_DEFAULT
	msgbox RustboroCity_Text_ScottExplainChallenge, MSGBOX_DEFAULT
	setflag FLAG_RUSTBORO_SCOTT_CHALLENGE_EXPLAINED
RustboroCity_EventScript_ScottChallengeAskReady::
	msgbox RustboroCity_Text_ScottAreYouReady, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_EventScript_ScottChallengeNotReady
	goto RustboroCity_EventScript_ScottChallengeNextRound
	end

RustboroCity_EventScript_ScottChallengeNotReady::
	msgbox RustboroCity_Text_ScottTakeYourTime, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp
	waitmovement 0
	releaseall
	end

RustboroCity_EventScript_ScottChallengeNextRound::
	msgbox RustboroCity_Text_ScottLetMeHeal, MSGBOX_DEFAULT
	call Common_EventScript_OutOfCenterPartyHeal
	switch VAR_RUSTBORO_SCOTT_CHALLENGE_ROUND
	case 0, RustboroCity_EventScript_ScottChallengeRound1
	case 1, RustboroCity_EventScript_ScottChallengeRound2
	case 2, RustboroCity_EventScript_ScottChallengeRound3
	goto RustboroCity_EventScript_ScottChallengeReward
	end

RustboroCity_EventScript_ScottChallengeRound1::
	showmonpic SPECIES_CLAUNCHER, 10, 3
	msgbox RustboroCity_Text_TuckerLineup1a, MSGBOX_DEFAULT
	hidemonpic
	showmonpic SPECIES_QUILAVA, 10, 3
	msgbox RustboroCity_Text_TuckerLineup1b, MSGBOX_DEFAULT
	hidemonpic
	call RustboroCity_EventScript_ScottChallengeChooseParty
	goto_if_eq VAR_RESULT, 0, RustboroCity_EventScript_ScottChallengeCancelled
	call RustboroCity_EventScript_ScottChallengeReduceParty
	cleartrainerflag TRAINER_TUCKER_RUSTBORO_1
	trainerbattle_earlyrival TRAINER_TUCKER_RUSTBORO_1, RIVAL_BATTLE_HEAL_AFTER, RustboroCity_Text_TuckerDefeat1, RustboroCity_Text_TuckerVictory
	goto RustboroCity_EventScript_ScottChallengeAfterBattle
	end

RustboroCity_EventScript_ScottChallengeRound2::
	showmonpic SPECIES_TYNAMO, 10, 3
	msgbox RustboroCity_Text_TuckerLineup2a, MSGBOX_DEFAULT
	hidemonpic
	showmonpic SPECIES_DIGLETT, 10, 3
	msgbox RustboroCity_Text_TuckerLineup2b, MSGBOX_DEFAULT
	hidemonpic
	call RustboroCity_EventScript_ScottChallengeChooseParty
	goto_if_eq VAR_RESULT, 0, RustboroCity_EventScript_ScottChallengeCancelled
	call RustboroCity_EventScript_ScottChallengeReduceParty
	cleartrainerflag TRAINER_TUCKER_RUSTBORO_2
	trainerbattle_earlyrival TRAINER_TUCKER_RUSTBORO_2, RIVAL_BATTLE_HEAL_AFTER, RustboroCity_Text_TuckerDefeat2, RustboroCity_Text_TuckerVictory
	goto RustboroCity_EventScript_ScottChallengeAfterBattle
	end

RustboroCity_EventScript_ScottChallengeRound3::
	showmonpic SPECIES_SEVIPER, 10, 3
	msgbox RustboroCity_Text_TuckerLineup3a, MSGBOX_DEFAULT
	hidemonpic
	showmonpic SPECIES_TYROGUE, 10, 3
	msgbox RustboroCity_Text_TuckerLineup3b, MSGBOX_DEFAULT
	hidemonpic
	call RustboroCity_EventScript_ScottChallengeChooseParty
	goto_if_eq VAR_RESULT, 0, RustboroCity_EventScript_ScottChallengeCancelled
	call RustboroCity_EventScript_ScottChallengeReduceParty
	cleartrainerflag TRAINER_TUCKER_RUSTBORO_3
	trainerbattle_earlyrival TRAINER_TUCKER_RUSTBORO_3, RIVAL_BATTLE_HEAL_AFTER, RustboroCity_Text_TuckerDefeat3, RustboroCity_Text_TuckerVictory
	goto RustboroCity_EventScript_ScottChallengeAfterBattle
	end

RustboroCity_EventScript_ScottChallengeChooseParty::
	closemessage
	fadescreen FADE_TO_BLACK
	choosepartyforbattle 2
	return

@ Same steps as the multi_do macro (asm/macros/battle_frontier/battle_tower.inc):
@ the chosen order is saved so the battled Pokémon are written back afterwards.
RustboroCity_EventScript_ScottChallengeReduceParty::
	special SavePlayerParty
	reduceplayerpartytoselectedmons
	setvar VAR_0x8004, FRONTIER_UTIL_FUNC_SET_DATA
	setvar VAR_0x8005, FRONTIER_DATA_SELECTED_MON_ORDER
	special CallFrontierUtilFunc
	return

RustboroCity_EventScript_ScottChallengeCancelled::
	msgbox RustboroCity_Text_ScottChangedYourMind, MSGBOX_DEFAULT
	goto RustboroCity_EventScript_ScottChallengeAskReady
	end

@ trainerbattle_earlyrival sets VAR_RESULT to TRUE if the player lost.
@ It also sets the trainer flag even after a loss, so each round clears its
@ flag before the battle; otherwise a retry skips straight to this script.
RustboroCity_EventScript_ScottChallengeAfterBattle::
	copyvar VAR_TEMP_1, VAR_RESULT
	setvar VAR_0x8004, FRONTIER_UTIL_FUNC_SAVE_PARTY
	special CallFrontierUtilFunc
	special LoadPlayerParty
	callnative ClearSelectedPartyOrder
	goto_if_eq VAR_TEMP_1, TRUE, RustboroCity_EventScript_ScottChallengeLost
	addvar VAR_RUSTBORO_SCOTT_CHALLENGE_ROUND, 1
	goto_if_eq VAR_RUSTBORO_SCOTT_CHALLENGE_ROUND, 1, RustboroCity_EventScript_ScottChallengeWonRound1
	goto_if_eq VAR_RUSTBORO_SCOTT_CHALLENGE_ROUND, 2, RustboroCity_EventScript_ScottChallengeWonRound2
	goto RustboroCity_EventScript_ScottChallengeReward
	end

RustboroCity_EventScript_ScottChallengeWonRound1::
	msgbox RustboroCity_Text_ScottWonRound1, MSGBOX_DEFAULT
	goto RustboroCity_EventScript_ScottChallengeAskReady
	end

RustboroCity_EventScript_ScottChallengeWonRound2::
	msgbox RustboroCity_Text_ScottWonRound2, MSGBOX_DEFAULT
	goto RustboroCity_EventScript_ScottChallengeAskReady
	end

RustboroCity_EventScript_ScottChallengeLost::
	msgbox RustboroCity_Text_ScottEncouragement, MSGBOX_DEFAULT
	msgbox RustboroCity_Text_ScottTryAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_EventScript_ScottChallengeNotReady
	goto RustboroCity_EventScript_ScottChallengeNextRound
	end

@ A full bag after the first item of a reward takes it back, so the player
@ can return and get both.
RustboroCity_Challenge_EventScript_BagFullTakeBack::
	removeitem ITEM_PP_UP, 1
	goto Common_EventScript_ShowBagIsFull
	end

RustboroCity_Palace_EventScript_BagFullTakeBack::
	removeitem ITEM_PROTEIN, 1
	goto Common_EventScript_ShowBagIsFull
	end

RustboroCity_EventScript_ScottChallengeReward::
	msgbox RustboroCity_Text_TuckerAllWins, MSGBOX_DEFAULT
	msgbox RustboroCity_Text_ScottWonChallenge, MSGBOX_DEFAULT
	giveitem ITEM_PP_UP
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	giveitem ITEM_HP_UP
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_Challenge_EventScript_BagFullTakeBack
	msgbox RustboroCity_Text_ScottLetsRegister, MSGBOX_DEFAULT
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox RustboroCity_Text_RegisteredScott, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_SCOTT_MATCH_CALL
	msgbox RustboroCity_Text_ScottChallengeFarewell, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_RUSTBORO_SCOTT
	removeobject LOCALID_RUSTBORO_TUCKER
	setflag FLAG_HIDE_RUSTBORO_CITY_SCOTT_CHALLENGE
	setvar VAR_RUSTBORO_SCOTT_CHALLENGE_STATE, 2
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

@ Breezy Emerald: Scott's Battle Palace challenge. After Norman's Gym, Scott
@ and Spenser wait at the north exit (VAR_RUSTBORO_SCOTT_CHALLENGE_STATE 3) and
@ the row 3 triggers keep the player from going north to Route 115 until
@ Spenser has been beaten once. The player chooses three Pokémon; during the
@ battle each Pokémon picks its own move by Nature (FLAG_PALACE_STYLE_BATTLE),
@ and the player can still switch. A loss does not white out: the party is
@ healed and the battle can be retried. VAR_RUSTBORO_SCOTT_CHALLENGE_ROUND
@ becomes 4 when Spenser is beaten (3 = Tucker's challenge done).
RustboroCity_EventScript_ScottPalaceTrigger::
	lockall
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_lt VAR_TEMP_0, 21, RustboroCity_EventScript_ScottPalaceWalkRight
	call_if_gt VAR_TEMP_0, 22, RustboroCity_EventScript_ScottPalaceWalkLeft
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	goto RustboroCity_EventScript_ScottPalace
	end

RustboroCity_EventScript_ScottPalaceWalkRight::
	applymovement LOCALID_PLAYER, Common_Movement_WalkRight
	waitmovement 0
	addvar VAR_TEMP_0, 1
	goto_if_lt VAR_TEMP_0, 21, RustboroCity_EventScript_ScottPalaceWalkRight
	return

RustboroCity_EventScript_ScottPalaceWalkLeft::
	applymovement LOCALID_PLAYER, Common_Movement_WalkLeft
	waitmovement 0
	subvar VAR_TEMP_0, 1
	goto_if_gt VAR_TEMP_0, 22, RustboroCity_EventScript_ScottPalaceWalkLeft
	return

RustboroCity_EventScript_ScottNorth::
	lockall
	goto RustboroCity_EventScript_ScottPalace
	end

RustboroCity_EventScript_Spenser::
	lockall
	goto RustboroCity_EventScript_ScottPalace
	end

RustboroCity_EventScript_ScottPalace::
	goto_if_eq VAR_RUSTBORO_SCOTT_CHALLENGE_ROUND, 4, RustboroCity_EventScript_ScottPalaceReward
	goto_if_set FLAG_RUSTBORO_SCOTT_PALACE_EXPLAINED, RustboroCity_EventScript_ScottPalaceAskReady
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_SCOTT_NORTH, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_SCOTT_NORTH, Common_Movement_Delay48
	waitmovement 0
	msgbox RustboroCity_Text_ScottPalaceIntro, MSGBOX_DEFAULT
	msgbox RustboroCity_Text_SpenserIntro, MSGBOX_DEFAULT
	msgbox RustboroCity_Text_ScottExplainPalace, MSGBOX_DEFAULT
	setflag FLAG_RUSTBORO_SCOTT_PALACE_EXPLAINED
RustboroCity_EventScript_ScottPalaceAskReady::
	msgbox RustboroCity_Text_ScottReadyForSpenser, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_EventScript_ScottPalaceNotReady
	goto RustboroCity_EventScript_ScottPalaceBattle
	end

RustboroCity_EventScript_ScottPalaceNotReady::
	msgbox RustboroCity_Text_ScottTakeYourTime, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	releaseall
	end

RustboroCity_EventScript_ScottPalaceBattle::
	msgbox RustboroCity_Text_ScottLetMeHeal, MSGBOX_DEFAULT
	call Common_EventScript_OutOfCenterPartyHeal
	closemessage
	fadescreen FADE_TO_BLACK
	choosepartyforbattle 3
	goto_if_eq VAR_RESULT, 0, RustboroCity_EventScript_ScottPalaceCancelled
	call RustboroCity_EventScript_ScottChallengeReduceParty
	setflag FLAG_PALACE_STYLE_BATTLE
	cleartrainerflag TRAINER_SPENSER_RUSTBORO
	trainerbattle_earlyrival TRAINER_SPENSER_RUSTBORO, RIVAL_BATTLE_HEAL_AFTER, RustboroCity_Text_SpenserDefeat, RustboroCity_Text_SpenserVictory
	clearflag FLAG_PALACE_STYLE_BATTLE
	copyvar VAR_TEMP_1, VAR_RESULT
	setvar VAR_0x8004, FRONTIER_UTIL_FUNC_SAVE_PARTY
	special CallFrontierUtilFunc
	special LoadPlayerParty
	callnative ClearSelectedPartyOrder
	goto_if_eq VAR_TEMP_1, TRUE, RustboroCity_EventScript_ScottPalaceLost
	setvar VAR_RUSTBORO_SCOTT_CHALLENGE_ROUND, 4
	goto RustboroCity_EventScript_ScottPalaceReward
	end

RustboroCity_EventScript_ScottPalaceCancelled::
	msgbox RustboroCity_Text_ScottChangedYourMind, MSGBOX_DEFAULT
	goto RustboroCity_EventScript_ScottPalaceAskReady
	end

RustboroCity_EventScript_ScottPalaceLost::
	msgbox RustboroCity_Text_ScottPalaceEncouragement, MSGBOX_DEFAULT
	msgbox RustboroCity_Text_ScottTryAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_EventScript_ScottPalaceNotReady
	goto RustboroCity_EventScript_ScottPalaceBattle
	end

RustboroCity_EventScript_ScottPalaceReward::
	msgbox RustboroCity_Text_SpenserWon, MSGBOX_DEFAULT
	msgbox RustboroCity_Text_ScottPalaceWon, MSGBOX_DEFAULT
	giveitem ITEM_PROTEIN
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	giveitem ITEM_IRON
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_Palace_EventScript_BagFullTakeBack
	msgbox RustboroCity_Text_ScottPalaceFarewell, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_RUSTBORO_SCOTT_NORTH
	removeobject LOCALID_RUSTBORO_SPENSER
	setflag FLAG_HIDE_RUSTBORO_CITY_SCOTT_PALACE
	setvar VAR_RUSTBORO_SCOTT_CHALLENGE_STATE, 4
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

@ Breezy Emerald: the rival walks down to row 52 before turning left, because
@ the flat in the south-west now covers (12, 51) and (13, 51)
RustboroCity_Movement_RivalApproachPlayer0:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	face_down
	step_end

RustboroCity_Movement_RivalApproachPlayer1:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	face_down
	step_end

RustboroCity_Movement_RivalApproachPlayer2:
	walk_down
	walk_left
	walk_left
	walk_down
	step_end

RustboroCity_Movement_RivalApproachPlayer3:
	walk_down
	walk_left
	walk_down
	step_end

RustboroCity_Movement_RivalApproachPlayer4:
	walk_down
	walk_down
	step_end

RustboroCity_Movement_RivalApproachPlayer5:
	walk_down
	walk_right
	walk_down
	step_end

RustboroCity_Movement_RivalApproachPlayer6:
	walk_down
	walk_right
	walk_right
	walk_down
	step_end

RustboroCity_Movement_RivalApproachPlayer7:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_down
	step_end

RustboroCity_Movement_RivalApproachPlayer8:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	face_down
	step_end

RustboroCity_Movement_RivalApproachPlayer9:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	step_end

RustboroCity_EventScript_Boy1::
	msgbox RustboroCity_Text_YouCanHave2On2Battle, MSGBOX_NPC
	end

RustboroCity_Text_WeShortenItToDevon:
	.string "The DEVON CORPORATION…\n"
	.string "We all just shorten it to DEVON.\p"
	.string "That company makes all sorts of\n"
	.string "convenient products.$"

RustboroCity_Text_SneakyLookingManWentAroundCorner:
	.string "Hm? A sneaky-looking man?\p"
	.string "Come to think of it, yes, a shady-\n"
	.string "looking guy went around the corner.$"

RustboroCity_Text_HaveYouChallengedGym:
	.string "Have you taken the POKéMON GYM\n"
	.string "challenge?\p"
	.string "When you get that shiny GYM BADGE\n"
	.string "in hand, I guess TRAINERS begin to\l"
	.string "realize what is required of them.$"

RustboroCity_Text_HeyThatsRustborosGymBadge:
	.string "Hey, that's RUSTBORO's GYM BADGE!\p"
	.string "Out of all the POKéMON GYM BADGES,\n"
	.string "RUSTBORO's is the coolest, I'd say.$"

RustboroCity_Text_YoureNewAroundHere:
	.string "Oh? Who might you be?\n"
	.string "You're a new face around these parts.\p"
	.string "Have you just transferred into the\n"
	.string "POKéMON TRAINER'S SCHOOL?$"

RustboroCity_Text_GymLeaderIsntEasyWithFire:
	.string "I challenged the GYM LEADER, but…\p"
	.string "It's not going to be easy winning with\n"
	.string "my FIRE-type POKéMON…\p"
	.string "FIRE-type POKéMON don't match up\n"
	.string "well against ROCK-type POKéMON…$"

RustboroCity_Text_MrBrineyWalksInTheTunnel:
	.string "The old sailor MR. BRINEY lives in\n"
	.string "a cottage by the sea.\p"
	.string "He goes for walks in the tunnel every\n"
	.string "so often.$"

RustboroCity_Text_MrBrineyLovesPeeko:
	.string "The old sailor MR. BRINEY lives in\n"
	.string "a cottage by the sea.\p"
	.string "He said he was going shopping in\n"
	.string "SLATEPORT for his pet, PEEKO.\p"
	.string "That old sea dog, he must really love\n"
	.string "that PEEKO.$"

RustboroCity_Text_WowYouHavePokemon:
	.string "Wow, you have POKéMON with you, too.\p"
	.string "When I get bigger, I'm going to go\n"
	.string "places with POKéMON, too.$"

RustboroCity_Text_CatchRarePokemonIfIGoToSchool:
	.string "POKéMON TRAINER'S SCHOOL!\p"
	.string "If I go to this school, will I be able\n"
	.string "to catch rare POKéMON easily?$"

RustboroCity_Text_PokemonCanChangeLookFromExp:
	.string "If a POKéMON gains experience in\n"
	.string "battles, it can sometimes change in\l"
	.string "the way it looks.$"

RustboroCity_Text_PokemonChangeShape:
	.string "A POKéMON changes shape?\n"
	.string "If one did that, I would be shocked!$"

RustboroCity_Text_TradePokemonGrowFast:
	.string "A POKéMON you get in a trade from\n"
	.string "someone grows fast.\p"
	.string "But if you don't have certain GYM\n"
	.string "BADGES, it may not obey you…$"

RustboroCity_Text_OutOfTheWay:
	.string "Get out!\n"
	.string "Out of the way!$"

RustboroCity_Text_WaitDontTakeMyGoods:
	.string "Wait! Pleeeaaase!\p"
	.string "Don't take my GOODS!$"

RustboroCity_Text_HelpMeIWasRobbed:
	.string "Oh, it's you!\p"
	.string "You're that fantastic TRAINER who\n"
	.string "helped me in PETALBURG WOODS!\p"
	.string "Help me! I was robbed by TEAM AQUA!\n"
	.string "I have to get the DEVON GOODS back!\p"
	.string "If I don't…\n"
	.string "I'm going to be in serious trouble.$"

RustboroCity_Text_ShadyCharacterTookOffTowardsTunnel:
	.string "That shady character, I think he took\n"
	.string "off towards the tunnel over there.$"

RustboroCity_Text_YouGotItThankYou:
	.string "Oh! How did it go?\n"
	.string "The DEVON GOODS?\p"
	.string "You did!\n"
	.string "You got them back!\p"
	.string "You really are a great TRAINER!\p"
	.string "I know! As my thanks, I'll give you\n"
	.string "another GREAT BALL!$"

RustboroCity_Text_YoureLoadedWithItems:
	.string "You're loaded with items.\n"
	.string "I can't give you this GREAT BALL.$"

RustboroCity_Text_PleaseComeWithMe:
	.string "I'll tell the police the goods are\n"
	.string "back, so they can stand down.\p"
	.string "But first, excuse me, please!\n"
	.string "Please come with me!$"

RustboroCity_Text_MayHiLetsRegister:
	.string "MAY: Oh, hi, {PLAYER}{KUN}!\p"
	.string "You had a MATCH CALL feature put\n"
	.string "on your POKéNAV!\p"
	.string "Let's register each other so we can\n"
	.string "contact one another anytime!\p"
	.string "… … … … … …$"

RustboroCity_Text_RegisteredMay:
	.string "Registered MAY\n"
	.string "in the POKéNAV.$"

RustboroCity_Text_MayPassedBrineyWantToBattle:
	.string "MAY: Oh, by the way, I passed\n"
	.string "MR. BRINEY in PETALBURG WOODS.\p"
	.string "I guess he's on his way home to his\n"
	.string "cottage by the sea.\p"
	.string "How's your POKéDEX coming along,\n"
	.string "{PLAYER}{KUN}? Mine's looking pretty decent!\p"
	.string "So…\n"
	.string "Let's have a little battle!$"

RustboroCity_Text_MayWantToBattle:
	.string "MAY: Back for a rematch?\n"
	.string "This time I'm not holding back!$"

RustboroCity_Text_MayImNotGoingToLose:
	.string "MAY: You just became a TRAINER,\n"
	.string "{PLAYER}{KUN}. I'm not going to lose!$"

RustboroCity_Text_MayDefeat:
	.string "Yikes!\n"
	.string "You're better than I expected!$"

RustboroCity_Text_MayMrBrineyHint:
	.string "MAY: Oh, by the way, MR. BRINEY, who\n"
	.string "I just passed…\p"
	.string "{PLAYER}{KUN}, you just moved here so you\n"
	.string "might not know this, but MR. BRINEY\l"
	.string "was once a revered seafarer.$"

RustboroCity_Text_BrendanHiLetsRegister:
	.string "BRENDAN: Oh, hey, {PLAYER}!\p"
	.string "You had a MATCH CALL feature put\n"
	.string "on your POKéNAV! Cool!\p"
	.string "Let's register each other so we can\n"
	.string "get in touch anytime!\p"
	.string "… … … … … …$"

RustboroCity_Text_RegisteredBrendan:
	.string "Registered BRENDAN\n"
	.string "in the POKéNAV.$"

RustboroCity_Text_BrendanPassedBrineyWantToBattle:
	.string "BRENDAN: By the way, {PLAYER}, I walked\n"
	.string "by MR. BRINEY in PETALBURG WOODS.\p"
	.string "I bet he was on his way home to his\n"
	.string "cottage by the sea.\p"
	.string "{PLAYER}, how's your POKéDEX?\n"
	.string "Have you filled in any pages yet?\p"
	.string "Mine rules.\p"
	.string "Let's have a battle to test how\n"
	.string "far you've progressed!$"

RustboroCity_Text_BrendanWantToBattle:
	.string "BRENDAN: Back for another round?\n"
	.string "Good! I won't lose this time!$"

RustboroCity_Text_BrendanIWontGoEasy:
	.string "BRENDAN: I know you just became\n"
	.string "a TRAINER, but I won't go easy!$"

RustboroCity_Text_BrendanDefeat:
	.string "Hmm…\n"
	.string "You're pretty good.$"

RustboroCity_Text_BrendanMrBrineyHint:
	.string "BRENDAN: By the way, you know\n"
	.string "MR. BRINEY? The guy I just passed?\p"
	.string "I bet you didn't know this, since you\n"
	.string "just moved here, {PLAYER}, but\l"
	.string "MR. BRINEY was once a great sailor.$"

RustboroCity_Text_TunnelNearingCompletion:
	.string "“Timesaving tunnel nearing\n"
	.string "completion!”\p"
	.string "…Is what it says on the sign, but\n"
	.string "there's also a big “X” splashed\l"
	.string "across it in red paint…$"

RustboroCity_Text_DevonCorpSign:
	.string "DEVON CORPORATION\p"
	.string "“For all your living needs, we make\n"
	.string "it all.”$"

RustboroCity_Text_GymSign:
	.string "RUSTBORO CITY POKéMON GYM\n"
	.string "LEADER: ROXANNE\p"
	.string "“The ROCK-loving honors student!”$"

RustboroCity_Text_DevonCorpBranchOfficeSign:
	.string "DEVON CORP. BRANCH OFFICE\p"
	.string "“Access limited to DEVON employees\n"
	.string "and authorized personnel.”$"

RustboroCity_Text_CitySign:
	.string "RUSTBORO CITY\p"
	.string "“The city probing the integration of\n"
	.string "nature and science.”$"

RustboroCity_Text_TrainersSchoolSign:
	.string "POKéMON TRAINER'S SCHOOL\p"
	.string "“We'll teach you anything about\n"
	.string "POKéMON!”$"

RustboroCity_Text_CuttersHouse:
	.string "CUTTER'S HOUSE$"

RustboroCity_Text_YouCanHave2On2Battle:
	.string "Did you know this?\p"
	.string "You can have a 2-on-2 battle even\n"
	.string "if you're not with another TRAINER.\p"
	.string "If you catch the eyes of two TRAINERS\n"
	.string "when you have two or more POKéMON,\l"
	.string "they'll both challenge you.\p"
	.string "Don't you think it'd be cool if you\n"
	.string "could beat two TRAINERS by yourself?$"

RustboroCity_Text_ScottIntro:
	.string "SCOTT: Hey there! Remember me?\n"
	.string "We met in PETALBURG CITY.\p"
	.string "I never asked your name back then…\n"
	.string "{PLAYER}{KUN}? Nice to meet you properly!\p"
	.string "I saw your battle just now. A GYM\n"
	.string "BADGE already, and skills like that…\l"
	.string "You've got real potential!\p"
	.string "I'd like to show you how the BATTLE\n"
	.string "FRONTIER works, in case you're\l"
	.string "interested.\p"
	.string "This is TUCKER, the DOME ACE of the\n"
	.string "BATTLE FRONTIER!$"

RustboroCity_Text_TuckerIntro:
	.string "TUCKER: SCOTT dragged me along to\n"
	.string "see what you can do.\p"
	.string "We're only scouting, so I didn't\n"
	.string "bring my usual team.\p"
	.string "But don't get the wrong idea.\n"
	.string "I won't go easy on you.$"

RustboroCity_Text_ScottExplainChallenge:
	.string "SCOTT: Today we'll simulate the\n"
	.string "BATTLE DOME, great for beginners!\p"
	.string "TUCKER shows you his two POKéMON,\n"
	.string "and you choose two of yours.\p"
	.string "Three battles. I'll heal your team\n"
	.string "before each one.\p"
	.string "Win all three, and there's a prize!\p"
	.string "Come on, you don't want to miss a\n"
	.string "chance to battle a top TRAINER!$"

RustboroCity_Text_ScottAreYouReady:
	.string "SCOTT: So, are you ready to take on\n"
	.string "TUCKER?$"

RustboroCity_Text_ScottTakeYourTime:
	.string "SCOTT: Sure, take your time!\p"
	.string "Get your POKéMON ready and come back\n"
	.string "when you're set.$"

RustboroCity_Text_ScottLetMeHeal:
	.string "SCOTT: First, let me restore your\n"
	.string "POKéMON.$"

RustboroCity_Text_TuckerLineup1a:
	.string "TUCKER: First battle.\n"
	.string "I'll be using CLAUNCHER…$"

RustboroCity_Text_TuckerLineup1b:
	.string "…and QUILAVA!\p"
	.string "Choose two POKéMON and show me\n"
	.string "what you've got!$"

RustboroCity_Text_TuckerLineup2a:
	.string "TUCKER: Second battle.\n"
	.string "This time, it's TYNAMO…$"

RustboroCity_Text_TuckerLineup2b:
	.string "…and DIGLETT!\p"
	.string "Pick your two POKéMON wisely!$"

RustboroCity_Text_TuckerLineup3a:
	.string "TUCKER: The final battle.\n"
	.string "First up, SEVIPER…$"

RustboroCity_Text_TuckerLineup3b:
	.string "…and TYROGUE!\p"
	.string "Give it everything you've got!$"

RustboroCity_Text_TuckerDefeat1:
	.string "Hmm!\n"
	.string "Not bad at all.$"

RustboroCity_Text_TuckerDefeat2:
	.string "Impressive.\n"
	.string "You read my lineup well.$"

RustboroCity_Text_TuckerDefeat3:
	.string "Hah! You really have an eye\n"
	.string "for battle!$"

RustboroCity_Text_TuckerVictory:
	.string "That's how it's done in the\n"
	.string "BATTLE DOME!$"

RustboroCity_Text_ScottChangedYourMind:
	.string "SCOTT: Changed your mind?\n"
	.string "No problem.$"

RustboroCity_Text_ScottWonRound1:
	.string "SCOTT: Well done! That's one down.\n"
	.string "Two more to go!$"

RustboroCity_Text_ScottWonRound2:
	.string "SCOTT: That's two! Just one more\n"
	.string "battle to go!$"

RustboroCity_Text_ScottEncouragement:
	.string "SCOTT: Don't let it get you down!\n"
	.string "Lots of TRAINERS lose to TUCKER.\p"
	.string "Look at his POKéMON, think about\n"
	.string "the matchups and choose your two\l"
	.string "carefully. You can do this!$"

RustboroCity_Text_ScottTryAgain:
	.string "SCOTT: Want to try that battle\n"
	.string "again right now?$"

RustboroCity_Text_TuckerAllWins:
	.string "TUCKER: You beat all three of my\n"
	.string "lineups…\p"
	.string "You have real talent.\n"
	.string "I'll be waiting for you at the\l"
	.string "BATTLE FRONTIER.$"

RustboroCity_Text_ScottWonChallenge:
	.string "SCOTT: Fantastic! I had a good\n"
	.string "feeling about you.\p"
	.string "Here's your prize, as promised!$"

RustboroCity_Text_ScottLetsRegister:
	.string "SCOTT: I'd like to hear how you\n"
	.string "are getting along.\p"
	.string "So, let's register each other in our\n"
	.string "POKéNAVS.\p"
	.string "… … … … … …$"

RustboroCity_Text_RegisteredScott:
	.string "Registered SCOTT in the POKéNAV.$"

RustboroCity_Text_ScottChallengeFarewell:
	.string "SCOTT: Being faster than your foe is\n"
	.string "a big advantage in the BATTLE DOME…\l"
	.string "and everywhere else!\p"
	.string "Well, we'll be off.\n"
	.string "Keep it up, {PLAYER}{KUN}!$"

RustboroCity_Text_GymPolicemanClosed:
	.string "Sorry, kid. The GYM is closed.\p"
	.string "Criminal activity has been on the\n"
	.string "rise lately, so the police are on\l"
	.string "alert all over RUSTBORO.\p"
	.string "Nobody goes in until the city\n"
	.string "is safe again.$"

RustboroCity_Text_GymPolicemanGoodsStolen:
	.string "TEAM AQUA robbed DEVON!\n"
	.string "The thief ran off toward ROUTE 116.\p"
	.string "I can't leave my post…\n"
	.string "The GYM stays closed until this\l"
	.string "is sorted out.$"

RustboroCity_Text_PolicemanGoodsRecovered:
	.string "You got DEVON's package back?\n"
	.string "Amazing!\p"
	.string "Hurry and return it to the man\n"
	.string "from DEVON!$"

RustboroCity_Text_DevonPolicemanGuarding:
	.string "There's been more and more crime\n"
	.string "around here lately.\p"
	.string "DEVON CORPORATION's research is\n"
	.string "exactly what crooks would be after,\l"
	.string "so I'm on alert.$"

RustboroCity_Text_DevonPolicemanGoodsStolen:
	.string "They got past us and stole a package\n"
	.string "from DEVON…\p"
	.string "How embarrassing!$"

RustboroCity_Text_SchoolPolicemanGuarding:
	.string "We're on alert because of all the\n"
	.string "crime lately.\p"
	.string "The children at the POKéMON SCHOOL\n"
	.string "are safe while I'm on duty!$"

RustboroCity_Text_SchoolPolicemanGoodsStolen:
	.string "A robbery at DEVON?\p"
	.string "I have to stay here and keep\n"
	.string "the children safe.$"

RustboroCity_Text_ScottPalaceIntro:
	.string "SCOTT: Hey, {PLAYER}{KUN}! I heard you\n"
	.string "beat NORMAN. Way to go!\p"
	.string "I brought another friend from the\n"
	.string "BATTLE FRONTIER to meet you.\p"
	.string "This is SPENSER, the PALACE MAVEN!$"

RustboroCity_Text_SpenserIntro:
	.string "SPENSER: Hohoho… So you are the\n"
	.string "TRAINER SCOTT keeps talking about.\p"
	.string "In my BATTLE PALACE, TRAINERS do not\n"
	.string "give orders. POKéMON fight as their\l"
	.string "hearts and natures tell them.\p"
	.string "Let me see the bond between you\n"
	.string "and your POKéMON.$"

RustboroCity_Text_ScottExplainPalace:
	.string "SCOTT: Here's how it works. Choose\n"
	.string "three of your POKéMON.\p"
	.string "In this battle they pick their own\n"
	.string "moves, based on their natures.\l"
	.string "You can still switch them out.\p"
	.string "Win, and there's a prize for you.\p"
	.string "Sorry, but the road north stays\n"
	.string "closed until then!$"

RustboroCity_Text_ScottReadyForSpenser:
	.string "SCOTT: So, are you ready to take on\n"
	.string "SPENSER?$"

RustboroCity_Text_SpenserDefeat:
	.string "Hohoho! Your POKéMON believe in\n"
	.string "you. It shows in every move.$"

RustboroCity_Text_SpenserVictory:
	.string "Hm. Your hearts are not yet\n"
	.string "in tune.$"

RustboroCity_Text_ScottPalaceEncouragement:
	.string "SCOTT: Don't let it get you down!\n"
	.string "The BATTLE PALACE is tricky.\p"
	.string "Think about your POKéMON's natures\n"
	.string "and the moves they know. Choose your\l"
	.string "three carefully. You can do this!$"

RustboroCity_Text_SpenserWon:
	.string "SPENSER: Hohoho… You and your\n"
	.string "POKéMON understand each other well.\p"
	.string "Come to my BATTLE PALACE one day.\n"
	.string "I will be waiting.$"

RustboroCity_Text_ScottPalaceWon:
	.string "SCOTT: That was great! Here's your\n"
	.string "prize, as promised!$"

RustboroCity_Text_ScottPalaceFarewell:
	.string "SCOTT: Well, the road north is\n"
	.string "all yours.\p"
	.string "See you around, {PLAYER}{KUN}!$"

RustboroCity_Text_DayCareSign:
	.string "POKéMON DAY CARE\n"
	.string "“Let us raise your POKéMON.”$"
