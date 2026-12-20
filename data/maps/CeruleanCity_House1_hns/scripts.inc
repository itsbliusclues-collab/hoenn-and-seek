CeruleanCity_House1_hns_MapScripts::
	.byte 0

CeruleanCity_House1_EventScript_BadgeMan::
	lock
	faceplayer
	call HoennSeek_EventScript_Giver_BADGE_FAN @ Hoenn & Seek errand
	msgbox CeruleanHouse1_Text_PokefanM, MSGBOX_DEFAULT
	release
	end

CeruleanHouse1_Text_PokefanM:
	.string "Are you collecting KANTO GYM\n"
	.string "BADGES?$"
