PewterCity_House2_hns_MapScripts::
	.byte 0

PewterCity_House2_EventScript_Gramps::
	lock
	faceplayer
	call HoennSeek_EventScript_Giver_PEWTER_GRAMPS @ Hoenn & Seek errand
	msgbox PewterCity_House2_Text_Gramps, MSGBOX_DEFAULT
	release
	end

PewterCity_House2_Text_Gramps:
	.string "I like snoozing with the radio on…\n"
	.string "…Zzzz…$"

