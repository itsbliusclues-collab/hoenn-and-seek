LavenderTown_House2_hns_MapScripts::
	.byte 0

LavenderTown_House2_EventScript_Woman::
	lock
	faceplayer
	call HoennSeek_EventScript_Giver_LAVENDER_CHANNELER @ Hoenn & Seek errand
	msgbox LavenderSpeechHouse_Text_PokefanF, MSGBOX_DEFAULT
	release
	end

LavenderSpeechHouse_Text_PokefanF:
	.string "LAVENDER is a tiny, quiet town at\n"
	.string "the foot of the mountains.\p"
	.string "It's gotten a bit busier since\n"
	.string "the RADIO TOWER was built.$"
