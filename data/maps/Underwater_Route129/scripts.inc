Underwater_Route129_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, Underwater_Route129_OnResume
	map_script MAP_SCRIPT_ON_LOAD, HoennSeek_EventScript_TempleDoorOnLoad @ Hoenn & Seek 2.3 H76
	.byte 0

Underwater_Route129_OnResume:
	call AbnormalWeather_Underwater_SetupEscapeWarp
	end

