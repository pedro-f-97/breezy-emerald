SeafloorCavern_Room9_MapScripts::
	.byte 0

SeafloorCavern_Room9_EventScript_Matt::
	trainerbattle_single TRAINER_MATT_SEAFLOOR_CAVERN, SeafloorCavern_Room9_Text_MattIntro, SeafloorCavern_Room9_Text_MattDefeat
	msgbox SeafloorCavern_Room9_Text_MattPostBattle, MSGBOX_AUTOCLOSE
	end

@ Breezy Emerald: the Kyogre scene, the counterpart of the Groudon scene in
@ MagmaHideout_4F. Archie is not fought: he wakes Kyogre with the BLUE ORB and
@ leaves with it; the player comes out on Route 130, where the story goes on.
SeafloorCavern_Room9_EventScript_ArchieAwakenKyogre::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	applymovement LOCALID_PLAYER, SeafloorCavern_Room9_Movement_Delay32
	waitmovement 0
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	msgbox SeafloorCavern_Room9_Text_ArchieHoldItRightThere, MSGBOX_DEFAULT
	closemessage
	addobject LOCALID_SEAFLOOR_CAVERN_ARCHIE
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	applymovement LOCALID_SEAFLOOR_CAVERN_ARCHIE, SeafloorCavern_Room9_Movement_ArchieApproachPlayer
	waitmovement 0
	msgbox SeafloorCavern_Room9_Text_ArchieSoItWasYou, MSGBOX_DEFAULT
	applymovement LOCALID_SEAFLOOR_CAVERN_ARCHIE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox SeafloorCavern_Room9_Text_ArchieBeholdKyogre, MSGBOX_DEFAULT
	applymovement LOCALID_SEAFLOOR_CAVERN_ARCHIE, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SeafloorCavern_Room9_Text_ArchieTooLate, MSGBOX_DEFAULT
	closemessage
	setweather WEATHER_NONE
	doweather
	special Script_FadeOutMapMusic
	special WaitWeather
	applymovement LOCALID_SEAFLOOR_CAVERN_ARCHIE, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 20
	playse SE_M_DETECT
	dofieldeffectsparkle 16, 42, 0
	waitfieldeffect FLDEFF_SPARKLE
	setvar VAR_RESULT, 5  @ blue Orb effect centred on Archie
	playfanfare MUS_AWAKEN_LEGEND
	playse SE_ORB
	special DoOrbEffect
	delay 150
	removeobject LOCALID_SEAFLOOR_CAVERN_KYOGRE_SLEEPING
	addobject LOCALID_SEAFLOOR_CAVERN_KYOGRE
	waitstate
	delay 60
	applymovement LOCALID_SEAFLOOR_CAVERN_KYOGRE, SeafloorCavern_Room9_Movement_KyogreApproach
	waitmovement 0
	special FadeOutOrbEffect
	playmoncry SPECIES_KYOGRE, CRY_MODE_ENCOUNTER
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	waitmoncry
	delay 30
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	applymovement LOCALID_SEAFLOOR_CAVERN_ARCHIE, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox SeafloorCavern_Room9_Text_ArchieItObeysMe, MSGBOX_DEFAULT
	applymovement LOCALID_SEAFLOOR_CAVERN_ARCHIE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox SeafloorCavern_Room9_Text_ArchieComeKyogre, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SEAFLOOR_CAVERN_KYOGRE
	removeobject LOCALID_SEAFLOOR_CAVERN_ARCHIE
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	fadescreen FADE_FROM_BLACK
	setvar VAR_0x8004, 2  @ vertical pan
	setvar VAR_0x8005, 2  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	delay 40
	setvar VAR_ROUTE130_STATE, 1
	clearflag FLAG_HIDE_ROUTE_130_STEVEN
	clearflag FLAG_HIDE_MOSSDEEP_CITY_STEVENS_HOUSE_STEVEN
	clearflag FLAG_HIDE_MOSSDEEP_CITY_STEVENS_HOUSE_RIVAL_WALLY
	setvar VAR_STEVENS_HOUSE_STATE, 1
	clearflag FLAG_HIDE_ROUTE_130_RIVAL
	clearflag FLAG_HIDE_ROUTE_130_WALLY
	setflag FLAG_SYS_WEATHER_CTRL
	setflag FLAG_KYOGRE_ESCAPED_SEAFLOOR_CAVERN
	setvar VAR_SEAFLOOR_CAVERN_STATE, 1
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_AQUA_GRUNTS
	setflag FLAG_HIDE_MAP_NAME_POPUP
	warp MAP_ROUTE130, 51, 10
	waitstate
	releaseall
	end

SeafloorCavern_Room9_Movement_ArchieApproachPlayer:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

SeafloorCavern_Room9_Movement_KyogreApproach:
	delay_16
	delay_16
	walk_slow_down
	delay_16
	delay_16
	delay_16
	walk_slow_down
	delay_16
	delay_16
	delay_16
	step_end

SeafloorCavern_Room9_Movement_Delay32:
	delay_16
	delay_16
	step_end

SeafloorCavern_Room9_Text_MattIntro:
	.string "MATT: Hoo-hah! You again!\p"
	.string "You beat me on the ship, and you\n"
	.string "beat SHELLY in our own HIDEOUT!\p"
	.string "Our BOSS is just ahead with the\n"
	.string "BLUE ORB.\p"
	.string "You won't take one more step!$"

SeafloorCavern_Room9_Text_MattDefeat:
	.string "Hoo-hah…\n"
	.string "Still not enough!$"

SeafloorCavern_Room9_Text_MattPostBattle:
	.string "MATT: Go on, then, kid.\n"
	.string "But you're too late!\p"
	.string "Our BOSS must be standing in front\n"
	.string "of KYOGRE by now!$"

SeafloorCavern_Room9_Text_ArchieHoldItRightThere:
	.string "ARCHIE: Hold it right there.$"

SeafloorCavern_Room9_Text_ArchieSoItWasYou:
	.string "ARCHIE: Fufufu…\n"
	.string "So it was you, after all.$"

SeafloorCavern_Room9_Text_ArchieBeholdKyogre:
	.string "ARCHIE: Behold!\p"
	.string "See how beautiful it is, the sleeping\n"
	.string "form of the ancient POKéMON KYOGRE!\p"
	.string "I have waited so long for this day to\n"
	.string "come…$"

SeafloorCavern_Room9_Text_ArchieTooLate:
	.string "ARCHIE: You beat MATT, and you beat\n"
	.string "SHELLY.\p"
	.string "I commend you.\p"
	.string "But you're too late!\n"
	.string "I have the BLUE ORB!\p"
	.string "Awaken, KYOGRE!\n"
	.string "Your power is mine to command!$"

SeafloorCavern_Room9_Text_ArchieItObeysMe:
	.string "ARCHIE: Do you see?\n"
	.string "It obeys me!\p"
	.string "MAXIE has GROUDON and his drought.\p"
	.string "Now I have KYOGRE and the rain!\p"
	.string "The sea will take back everything\n"
	.string "he dries up!$"

SeafloorCavern_Room9_Text_ArchieComeKyogre:
	.string "ARCHIE: Come, KYOGRE!\p"
	.string "Let's show HOENN the power of\n"
	.string "the sea!$"
