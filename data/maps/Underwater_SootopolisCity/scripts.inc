Underwater_SootopolisCity_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, Underwater_SootopolisCity_OnResume
	map_script MAP_SCRIPT_ON_DIVE_WARP, HoennSeek_EventScript_UnderSootopolisDive @ Hoenn & Seek 2.3 H65
	.byte 0

Underwater_SootopolisCity_OnResume:
	setdivewarp MAP_SOOTOPOLIS_CITY, 29, 53
	end
