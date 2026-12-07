DeepPetalburgWoods_MapScripts::
	.byte 0

@ Breezy Emerald: the only way in and out is the opening on the east side of Petalburg Woods
DeepPetalburgWoods_EventScript_ExitToPetalburgWoods::
	lockall
	warp MAP_PETALBURG_WOODS, 45, 14
	waitstate
	releaseall
	end
