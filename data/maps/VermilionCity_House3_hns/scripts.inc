VermilionCity_House3_hns_MapScripts::
	.byte 0

VermilionCity_House3_EventScript_Gentleman::
	lock
	faceplayer
	call HoennSeek_EventScript_Giver_PIKACHU_GENT @ Hoenn & Seek errand
	msgbox VermilionCity_House3_Text_Gentleman, MSGBOX_DEFAULT
	release
	end

VermilionCity_House3_Text_Gentleman:
	.string "Over many years, DIGLETT dug a\n"
	.string "large tunnel.\p"
	.string "That tunnel goes to a distant\n"
	.string "town.$"
