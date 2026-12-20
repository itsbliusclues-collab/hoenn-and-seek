LavenderTown_House3_hns_MapScripts::
	.byte 0

@ Hoenn & Seek errand: the NAME RATER's old music box (MUSIC_BOX)
LavenderTown_House3_EventScript_MusicBox::
	lockall
	call HoennSeek_EventScript_Giver_MUSIC_BOX
	msgbox LavenderTown_House3_Text_MusicBox, MSGBOX_DEFAULT
	releaseall
	end

LavenderTown_House3_Text_MusicBox:
	.string "There's an old music box in the\n"
	.string "cabinet. It's silent.$"
