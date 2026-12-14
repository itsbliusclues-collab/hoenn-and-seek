@ Hoenn & Seek 2.3 H65: the air pocket under SOOTOPOLIS's crater. You surface
@ here from the bubbles at the west end of the cave under the lake
@ (Underwater_SootopolisCity (6,6), its ON_DIVE_WARP), and DIVE in the dark pool
@ to go back down there. The dared boy's friend sits on the sand
@ (HoennSeek_EventScript_DareFriend, data/scripts/hoenn_stories_hoenn.inc).
SootopolisCity_AirPocket_hoenn_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, SootopolisCity_AirPocket_hoenn_OnResume
	.byte 0

SootopolisCity_AirPocket_hoenn_OnResume:
	setdivewarp MAP_UNDERWATER_SOOTOPOLIS_CITY, 6, 6
	setescapewarp MAP_SOOTOPOLIS_CITY, 12, 43
	end
