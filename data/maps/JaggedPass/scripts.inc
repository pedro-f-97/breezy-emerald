JaggedPass_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, JaggedPass_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, JaggedPass_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, JaggedPass_OnFrame
	.byte 0

JaggedPass_OnResume:
	setstepcallback STEP_CB_ASH
	end

JaggedPass_OnTransition:
	call_if_eq VAR_JAGGED_PASS_ASH_WEATHER, 1, JaggedPass_EventScript_SetWeatherAsh
	call_if_eq VAR_MAGMA_HIDEOUT_STATE, 1, JaggedPass_EventScript_SetRivalGfx
	end

JaggedPass_OnFrame:
	map_script_2 VAR_MAGMA_HIDEOUT_STATE, 1, JaggedPass_EventScript_RivalAfterEscape
	.2byte 0

JaggedPass_EventScript_SetRivalGfx::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, JaggedPass_EventScript_SetRivalGfxMay
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL
	return

JaggedPass_EventScript_SetRivalGfxMay::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_RIVAL_MAY_NORMAL
	return

@ Breezy Emerald: after the escape from the Magma Hideout the player comes out
@ of its door (16, 18) to (16, 19); the rival follows, talks and leaves west.
JaggedPass_EventScript_RivalAfterEscape::
	lockall
	applymovement LOCALID_PLAYER, JaggedPass_Movement_PlayerStepAside
	waitmovement 0
	checkplayergender
	call_if_eq VAR_RESULT, MALE, JaggedPass_EventScript_PlayMayMusic
	call_if_eq VAR_RESULT, FEMALE, JaggedPass_EventScript_PlayBrendanMusic
	addobject LOCALID_JAGGED_PASS_RIVAL
	applymovement LOCALID_JAGGED_PASS_RIVAL, JaggedPass_Movement_RivalComeOut
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	checkplayergender
	call_if_eq VAR_RESULT, MALE, JaggedPass_EventScript_MayFindHelp
	call_if_eq VAR_RESULT, FEMALE, JaggedPass_EventScript_BrendanFindHelp
	closemessage
	applymovement LOCALID_JAGGED_PASS_RIVAL, JaggedPass_Movement_RivalLeave
	waitmovement 0
	removeobject LOCALID_JAGGED_PASS_RIVAL
	fadedefaultbgm
	delay 60
	pokenavcall JaggedPass_Text_BirchCall
	waitmessage
	delay 20
	clearflag FLAG_HIDE_MAGMA_HIDEOUT_1F_LEAVING_GRUNT
	setvar VAR_MAGMA_HIDEOUT_STATE, 2
	releaseall
	end

JaggedPass_EventScript_PlayMayMusic::
	playbgm MUS_ENCOUNTER_MAY, TRUE
	return

JaggedPass_EventScript_PlayBrendanMusic::
	playbgm MUS_ENCOUNTER_BRENDAN, TRUE
	return

JaggedPass_EventScript_MayFindHelp::
	msgbox JaggedPass_Text_MayFindHelp, MSGBOX_DEFAULT
	return

JaggedPass_EventScript_BrendanFindHelp::
	msgbox JaggedPass_Text_BrendanFindHelp, MSGBOX_DEFAULT
	return

JaggedPass_Movement_PlayerStepAside:
	walk_right
	face_left
	step_end

JaggedPass_Movement_RivalComeOut:
	walk_down
	face_right
	step_end

@ From (16, 19) down and west along the path
JaggedPass_Movement_RivalLeave:
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

JaggedPass_EventScript_SetWeatherAsh::
	setweather WEATHER_VOLCANIC_ASH
	doweather
	return

JaggedPass_EventScript_Eric::
	trainerbattle_single TRAINER_ERIC, JaggedPass_Text_EricIntro, JaggedPass_Text_EricDefeat
	msgbox JaggedPass_Text_EricPostBattle, MSGBOX_AUTOCLOSE
	end

JaggedPass_EventScript_Diana::
	trainerbattle_single TRAINER_DIANA_1, JaggedPass_Text_DianaIntro, JaggedPass_Text_DianaDefeat, JaggedPass_EventScript_RegisterDiana
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, JaggedPass_EventScript_DianaRematch
	msgbox JaggedPass_Text_DianaPostBattle, MSGBOX_DEFAULT
	release
	end

JaggedPass_EventScript_RegisterDiana::
	special PlayerFaceTrainerAfterBattle
	msgbox JaggedPass_Text_DianaRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_DIANA_1
	release
	end

JaggedPass_EventScript_DianaRematch::
	trainerbattle_rematch TRAINER_DIANA_1, JaggedPass_Text_DianaRematchIntro, JaggedPass_Text_DianaRematchDefeat
	msgbox JaggedPass_Text_DianaPostRematch, MSGBOX_AUTOCLOSE
	end

JaggedPass_EventScript_Ethan::
	trainerbattle_single TRAINER_ETHAN_1, JaggedPass_Text_EthanIntro, JaggedPass_Text_EthanDefeat, JaggedPass_EventScript_RegisterEthan
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, JaggedPass_EventScript_EthanRematch
	msgbox JaggedPass_Text_EthanPostBattle, MSGBOX_DEFAULT
	release
	end

JaggedPass_EventScript_RegisterEthan::
	special PlayerFaceTrainerAfterBattle
	msgbox JaggedPass_Text_EthanRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_ETHAN_1
	release
	end

JaggedPass_EventScript_EthanRematch::
	trainerbattle_rematch TRAINER_ETHAN_1, JaggedPass_Text_EthanRematchIntro, JaggedPass_Text_EthanRematchDefeat
	msgbox JaggedPass_Text_EthanPostRematch, MSGBOX_AUTOCLOSE
	end

JaggedPass_EventScript_Julio::
	trainerbattle_single TRAINER_JULIO, JaggedPass_Text_JulioIntro, JaggedPass_Text_JulioDefeat
	msgbox JaggedPass_Text_JulioPostBattle, MSGBOX_AUTOCLOSE
	end

JaggedPass_EventScript_Autumn::
	trainerbattle_single TRAINER_AUTUMN, JaggedPass_Text_AutumnIntro, JaggedPass_Text_AutumnDefeat
	msgbox JaggedPass_Text_AutumnPostBattle, MSGBOX_AUTOCLOSE
	end

JaggedPass_Text_EricIntro:
	.string "MT. CHIMNEY's JAGGED PASS…\p"
	.string "Now this is what I've always wanted\n"
	.string "in a mountain.\p"
	.string "This jagged bumpiness…\n"
	.string "It rocks my soul!$"

JaggedPass_Text_EricDefeat:
	.string "Losing left me bitter!$"

JaggedPass_Text_EricPostBattle:
	.string "Yes, I did lose at POKéMON…\p"
	.string "But, when it comes to the love of\n"
	.string "the mountains, I have you beat!$"

JaggedPass_Text_DianaIntro:
	.string "This place isn't your casual hike.\n"
	.string "It's not suited for a picnic.$"

JaggedPass_Text_DianaDefeat:
	.string "Ohhh, no!\n"
	.string "The ground is too bumpy…$"

JaggedPass_Text_DianaPostBattle:
	.string "Did you know?\p"
	.string "Some people cleverly ride their\n"
	.string "bicycles up this horribly bumpy pass.$"

JaggedPass_Text_DianaRegister:
	.string "Will you ever be back in this area?\n"
	.string "If you do return, I'd like a rematch.$"

JaggedPass_Text_DianaRematchIntro:
	.string "Picnics are fun wherever you go.\n"
	.string "Just like POKéMON!$"

JaggedPass_Text_DianaRematchDefeat:
	.string "I only lost because the ground is\n"
	.string "too bumpy!$"

JaggedPass_Text_DianaPostRematch:
	.string "I'll forget about losing and just\n"
	.string "enjoy this bumpy hike.$"

JaggedPass_Text_EthanIntro:
	.string "JAGGED PASS is hard to walk on.\n"
	.string "It's a good place for training.$"

JaggedPass_Text_EthanDefeat:
	.string "It was all over while we were still\n"
	.string "trying to find a good footing…$"

JaggedPass_Text_EthanPostBattle:
	.string "If I had an ACRO BIKE, I'd be able to\n"
	.string "jump ledges.$"

JaggedPass_Text_EthanRegister:
	.string "When I get more used to this bumpiness,\n"
	.string "I'll be sure to win!\p"
	.string "Can you register me in your POKéNAV?$"

JaggedPass_Text_EthanRematchIntro:
	.string "I got used to this bumpiness.\n"
	.string "I sing while I climb now.$"

JaggedPass_Text_EthanRematchDefeat:
	.string "It's still not easy to battle on this\n"
	.string "bumpy ground…$"

JaggedPass_Text_EthanPostRematch:
	.string "I should get an ACRO BIKE from RYDEL\n"
	.string "in MAUVILLE CITY…$"

JaggedPass_Text_JulioIntro:
	.string "Aiyeeh! It's awfully scary to shoot\n"
	.string "down the mountain in one go!$"

JaggedPass_Text_JulioDefeat:
	.string "I feel like I'm falling apart…$"

JaggedPass_Text_JulioPostBattle:
	.string "My bicycle bounced around so much,\n"
	.string "my rear end's sore…$"

JaggedPass_Text_AutumnIntro:
	.string "I climb this hill every day.\n"
	.string "I have confidence in my strength!$"

JaggedPass_Text_AutumnDefeat:
	.string "Hmm…\n"
	.string "What went wrong?$"

JaggedPass_Text_AutumnPostBattle:
	.string "What is that odd rock protrusion\n"
	.string "a little up the hill from here?$"

JaggedPass_Text_MayFindHelp:
	.string "MAY: That was way too close…\p"
	.string "We have to find some way to stop\n"
	.string "them. I know someone who might be\l"
	.string "able to help us.\p"
	.string "Give me a little time, {PLAYER}{KUN}.\n"
	.string "We'll talk soon!$"

JaggedPass_Text_BrendanFindHelp:
	.string "BRENDAN: That was way too close…\p"
	.string "We have to find some way to stop\n"
	.string "them. I know someone who might be\l"
	.string "able to help us.\p"
	.string "Give me a little time, {PLAYER}.\n"
	.string "We'll talk soon!$"

JaggedPass_Text_BirchCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "PROF. BIRCH: {PLAYER}{KUN}!\n"
	.string "{RIVAL} just told me about GROUDON.\p"
	.string "Thank goodness you're both all right!\p"
	.string "{RIVAL} is going to see someone I\n"
	.string "often trade research with.\p"
	.string "No one knows more about ancient\n"
	.string "POKéMON.\p"
	.string "And WALLY, who helps me with my\n"
	.string "fieldwork, wants to join in, too.\p"
	.string "I'll put them all in touch.\p"
	.string "You don't have to face this alone.\n"
	.string "Take care, {PLAYER}{KUN}!\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"
