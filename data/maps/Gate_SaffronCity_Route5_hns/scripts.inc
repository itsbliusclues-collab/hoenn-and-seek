Gate_SaffronCity_Route5_hns_MapScripts::
	.byte 0

Gate_SaffronCity_Route5_EventScript_Guard::
	lock
	faceplayer
	call HoennSeek_EventScript_Giver_SAFFRON_GUARD
	msgbox Route5_Text_SaffronGateOfficer, MSGBOX_DEFAULT
	release
	end

Route5_Text_SaffronGateOfficer:
	.string "You're from JOHTO, aren't you?\p"
	.string "How do you like KANTO?\n"
	.string "It's nice, don't you agree?$"
