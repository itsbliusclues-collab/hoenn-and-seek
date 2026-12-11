Route9_PokemonCenter_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route9_PokemonCenter_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

Route9_PokemonCenter_OnTransition::
	setflag FLAG_VISITED_ROUTE10
	setrespawn HEAL_LOCATION_ROUTE10_HNS
	end

Route9_PokemonCenter_EventScript_Engineer1::
	goto_if_lt VAR_KANTO_ROCKET_STORY_STATE, 7, HoennSeek_EventScript_Route10EngineerBreak @ Hoenn & Seek: the way to the POWER PLANT
	msgbox Route9_PokemonCenter_Text_Engineer1, MSGBOX_NPC
	end

Route9_PokemonCenter_EventScript_Engineer2::
	goto_if_lt VAR_KANTO_ROCKET_STORY_STATE, 7, HoennSeek_EventScript_Route10EngineerRemote @ Hoenn & Seek
	msgbox Route9_PokemonCenter_Text_Engineer2, MSGBOX_NPC
	end

Route9_PokemonCenter_Text_Engineer1:
	.string "Sometimes us engineers come here\n"
	.string "for our break. Or just to get away\l"
	.string "from our MANAGER.\p"
	.string "That guy is crazy.$"

Route9_PokemonCenter_Text_Engineer2:
	.string "The POWER PLANT is very remote, so\n"
	.string "I travel far for work.$"
