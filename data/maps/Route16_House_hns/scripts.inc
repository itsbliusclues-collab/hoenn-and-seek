Route16_House_hns_MapScripts::
	.byte 0

Route16FuchsiaSpeechHouse_EventScript_SuperNerd::
	lock
	faceplayer
	call HoennSeek_EventScript_Giver_R16_NERD @ Hoenn & Seek errand
	msgbox Route16FuchsiaSpeechHouse_Text_SuperNerd, MSGBOX_DEFAULT
	release
	end

Route16FuchsiaSpeechHouse_Text_SuperNerd:
	.string "A celebrity used to live here.$"
Route16FuchsiaSpeechHouse_Text_SuperNerdOld:
	.string "If you cruise down CYCLING ROAD,\n"
	.string "you will end up in FUCHSIA CITY.$"
