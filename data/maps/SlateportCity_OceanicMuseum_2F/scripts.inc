SlateportCity_OceanicMuseum_2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SlateportCity_OceanicMuseum_2F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SlateportCity_OceanicMuseum_2F_OnFrame
	.byte 0

@ Breezy Emerald: after the rival battle on Route 110 (state 1), Steven and the
@ rival wait here. The scene sets the state to 2, which
@ starts the submarine scene outside the Museum.
SlateportCity_OceanicMuseum_2F_OnTransition:
	call_if_eq VAR_ROUTE110_RIVAL_STATE, 1, SlateportCity_OceanicMuseum_2F_EventScript_ReadyStevenScene
	end

SlateportCity_OceanicMuseum_2F_EventScript_ReadyStevenScene::
	clearflag FLAG_HIDE_SLATEPORT_CITY_OCEANIC_MUSEUM_2F_STEVEN
	clearflag FLAG_HIDE_SLATEPORT_CITY_OCEANIC_MUSEUM_2F_RIVAL
	@ Keep the wandering visitor out of the scene
	setobjectxyperm LOCALID_OCEANIC_MUSEUM_2F_POKEFAN, 12, 5
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, SlateportCity_OceanicMuseum_2F_EventScript_SetRivalGfxMay
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL
	return

SlateportCity_OceanicMuseum_2F_EventScript_SetRivalGfxMay::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_RIVAL_MAY_NORMAL
	return

SlateportCity_OceanicMuseum_2F_OnFrame:
	map_script_2 VAR_ROUTE110_RIVAL_STATE, 1, SlateportCity_OceanicMuseum_2F_EventScript_StevenScene
	.2byte 0

SlateportCity_OceanicMuseum_2F_EventScript_StevenScene::
	lockall
	msgbox SlateportCity_OceanicMuseum_2F_Text_OverHere, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, SlateportCity_OceanicMuseum_2F_Movement_PlayerApproach
	waitmovement 0
	msgbox SlateportCity_OceanicMuseum_2F_Text_StevenLegend, MSGBOX_DEFAULT
	msgbox SlateportCity_OceanicMuseum_2F_Text_RivalWorse, MSGBOX_DEFAULT
	msgbox SlateportCity_OceanicMuseum_2F_Text_StevenWhereKyogre, MSGBOX_DEFAULT
	msgbox SlateportCity_OceanicMuseum_2F_Text_RivalSplitUp, MSGBOX_DEFAULT
	msgbox SlateportCity_OceanicMuseum_2F_Text_StevenOldRecords, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_OCEANIC_MUSEUM_2F_STEVEN, SlateportCity_OceanicMuseum_2F_Movement_StevenExit
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_OCEANIC_MUSEUM_2F_STEVEN
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox SlateportCity_OceanicMuseum_2F_Text_RivalAskAround, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_OCEANIC_MUSEUM_2F_RIVAL, SlateportCity_OceanicMuseum_2F_Movement_RivalExit
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_OCEANIC_MUSEUM_2F_RIVAL
	setvar VAR_ROUTE110_RIVAL_STATE, 2
	releaseall
	end

SlateportCity_OceanicMuseum_2F_Movement_PlayerApproach:
	walk_down
	walk_down
	walk_down
	walk_right
	step_end

SlateportCity_OceanicMuseum_2F_Movement_StevenExit:
	walk_down
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

SlateportCity_OceanicMuseum_2F_Movement_RivalExit:
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	step_end

SlateportCity_OceanicMuseum_2F_Movement_Unused:
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_left
	walk_left
	walk_up
	walk_up
	delay_8
	step_end

SlateportCity_OceanicMuseum_2F_EventScript_WaterQualitySample1::
	msgbox SlateportCity_OceanicMuseum_2F_Text_WaterQualitySample1, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_WaterQualitySample2::
	msgbox SlateportCity_OceanicMuseum_2F_Text_WaterQualitySample2, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_PressureExperiment::
	msgbox SlateportCity_OceanicMuseum_2F_Text_PressureExperiment, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_HoennModel::
	msgbox SlateportCity_OceanicMuseum_2F_Text_HoennModel, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_DeepSeawaterDisplay::
	msgbox SlateportCity_OceanicMuseum_2F_Text_DeepSeawaterDisplay, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_SurfaceSeawaterDisplay::
	msgbox SlateportCity_OceanicMuseum_2F_Text_SurfaceSeawaterDisplay, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_SSTidalReplica::
	msgbox SlateportCity_OceanicMuseum_2F_Text_SSTidalReplica, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_SubmarineReplica::
	msgbox SlateportCity_OceanicMuseum_2F_Text_SubmarineReplica, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_SubmersibleReplica::
	msgbox SlateportCity_OceanicMuseum_2F_Text_SumbersibleReplica, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_SSAnneReplica::
	msgbox SlateportCity_OceanicMuseum_2F_Text_SSAnneReplica, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_MuseumPatron1::
	msgbox SlateportCity_OceanicMuseum_2F_Text_RemindsMeOfAbandonedShip, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_2F_EventScript_MuseumPatron2::
	msgbox SlateportCity_OceanicMuseum_2F_Text_DontRunInMuseum, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_2F_EventScript_MuseumPatron3::
	goto_if_set FLAG_BADGE07_GET, SlateportCity_OceanicMuseum_2F_EventScript_MuseumPatron3Usual
	goto_if_ge VAR_ROUTE110_RIVAL_STATE, 4, SlateportCity_OceanicMuseum_2F_EventScript_MuseumPatron3SubmarineStolen
SlateportCity_OceanicMuseum_2F_EventScript_MuseumPatron3Usual::
	lock
	faceplayer
	msgbox SlateportCity_OceanicMuseum_2F_Text_WantToRideSubmarine, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

SlateportCity_OceanicMuseum_2F_EventScript_MuseumPatron3SubmarineStolen::
	msgbox SlateportCity_OceanicMuseum_2F_Text_MuseumPatron3SubmarineStolen, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_2F_Text_RemindsMeOfAbandonedShip:
	.string "I saw a model of a ship here.\p"
	.string "It reminded me of the ABANDONED SHIP\n"
	.string "near DEWFORD TOWN…$"

SlateportCity_OceanicMuseum_2F_Text_DontRunInMuseum:
	.string "Don't you dare run around inside\n"
	.string "the MUSEUM!$"

SlateportCity_OceanicMuseum_2F_Text_WantToRideSubmarine:
	.string "Wow, the submarine's awesome!\n"
	.string "I want to go for a ride!$"

SlateportCity_OceanicMuseum_2F_Text_WaterQualitySample1:
	.string "“WATER QUALITY SAMPLE 1,” the\n"
	.string "label says.\p"
	.string "The sea is all connected, but the\n"
	.string "water seems to differ by region.$"

SlateportCity_OceanicMuseum_2F_Text_WaterQualitySample2:
	.string "“WATER QUALITY SAMPLE 2,” the\n"
	.string "label says.\p"
	.string "Does the saltiness of seawater differ\n"
	.string "by region, too?$"

SlateportCity_OceanicMuseum_2F_Text_PressureExperiment:
	.string "A rubber ball is expanding and\n"
	.string "shrinking.\p"
	.string "“In the sea, the weight of water itself\n"
	.string "exerts pressure.\p"
	.string "“In shallow water, the pressure is not\n"
	.string "very heavy.\p"
	.string "“However, in extremely deep water,\n"
	.string "the pressure can reach even tens of\l"
	.string "thousands of tons on a small area.”$"

SlateportCity_OceanicMuseum_2F_Text_HoennModel:
	.string "“MODEL OF HOENN REGION”\p"
	.string "It's a miniature diorama of the\n"
	.string "HOENN region.\p"
	.string "Where is LITTLEROOT TOWN on this?$"

SlateportCity_OceanicMuseum_2F_Text_DeepSeawaterDisplay:
	.string "It's a display on the flow of seawater.\p"
	.string "“Near the bottom of the sea, water\n"
	.string "flows due to differences in such\l"
	.string "factors as temperature and salinity.”$"

SlateportCity_OceanicMuseum_2F_Text_SurfaceSeawaterDisplay:
	.string "It's a display on the flow of seawater.\p"
	.string "“Toward the surface, seawater flows\n"
	.string "as currents driven by the winds.”$"

SlateportCity_OceanicMuseum_2F_Text_SSTidalReplica:
	.string "“THE FERRY S.S. TIDAL\p"
	.string "“A scale replica of the ship under\n"
	.string "construction at STERN'S SHIPYARD.”$"

SlateportCity_OceanicMuseum_2F_Text_SubmarineReplica:
	.string "“SUBMARINE EXPLORER 1\p"
	.string "“A replica of the high-performance\n"
	.string "ocean floor exploration submarine.”$"

SlateportCity_OceanicMuseum_2F_Text_SumbersibleReplica:
	.string "“SUBMERSIBLE POD\p"
	.string "“A replica of a compact, unmanned\n"
	.string "pod for seafloor exploration.”$"

SlateportCity_OceanicMuseum_2F_Text_SSAnneReplica:
	.string "“S.S. ANNE\p"
	.string "“A replica of the luxury liner that\n"
	.string "circles the globe.”$"

SlateportCity_OceanicMuseum_2F_Text_OverHere:
	.string "{RIVAL}: {PLAYER}!\n"
	.string "Over here!$"

SlateportCity_OceanicMuseum_2F_Text_StevenLegend:
	.string "STEVEN: {PLAYER}, good, you made it.\p"
	.string "{RIVAL} told me what happened in\n"
	.string "the MAGMA HIDEOUT.\p"
	.string "Long ago, two ancient POKéMON\n"
	.string "shaped HOENN.\p"
	.string "GROUDON raised the land with heat\n"
	.string "and light.\p"
	.string "KYOGRE filled the seas with rain\n"
	.string "and storms.\p"
	.string "When they clashed, neither would\n"
	.string "yield, and people and POKéMON\l"
	.string "suffered.\p"
	.string "Only when both fell asleep did the\n"
	.string "world find its balance.\p"
	.string "Now GROUDON has woken alone, and that\n"
	.string "balance is gone.\p"
	.string "The drought will only get worse.\p"
	.string "The rivers will dry up, and then\n"
	.string "the sea will follow.\p"
	.string "The RED ORB lets MAXIE steer\n"
	.string "GROUDON, but no ORB in his hands\l"
	.string "will bring back the rain.\p"
	.string "I see only one way.\p"
	.string "We must wake KYOGRE.\p"
	.string "Its rain can answer GROUDON's sun\n"
	.string "and restore the balance.$"

SlateportCity_OceanicMuseum_2F_Text_RivalWorse:
	.string "{RIVAL}: Wake another one?\n"
	.string "What if that makes things worse?$"

SlateportCity_OceanicMuseum_2F_Text_StevenWhereKyogre:
	.string "STEVEN: It might.\p"
	.string "That's why we can't act blindly.\n"
	.string "We need to learn where KYOGRE rests.$"

SlateportCity_OceanicMuseum_2F_Text_RivalSplitUp:
	.string "{RIVAL}: Then let's split up.\n"
	.string "We'll cover more ground that way.$"

SlateportCity_OceanicMuseum_2F_Text_StevenOldRecords:
	.string "STEVEN: Agreed.\p"
	.string "I'll look through the old records.\p"
	.string "{PLAYER}, try the sailors at the\n"
	.string "HARBOR. They know the sea well.$"

SlateportCity_OceanicMuseum_2F_Text_RivalAskAround:
	.string "{RIVAL}: I'll ask around too.\n"
	.string "Don't fall behind, {PLAYER}!$"

SlateportCity_OceanicMuseum_2F_Text_MuseumPatron3SubmarineStolen:
	.string "The real submarine got stolen?\p"
	.string "No fair! I wanted to go for a ride!$"
