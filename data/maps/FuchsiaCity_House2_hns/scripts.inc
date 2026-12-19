FuchsiaCity_House2_hns_MapScripts::
	.byte 0

FuchsiaCity_House2_EventScript_Granddaughter::	
	lock
	faceplayer
	call HoennSeek_EventScript_Giver_WARDEN_GIRL @ Hoenn & Seek errand
	goto_if_set FLAG_TEMP_1, FuchsiaCity_House2_EventScript_Granddaughter2
	msgbox FuchsiaCity_House2_Text_WardensGranddaughter1, MSGBOX_DEFAULT
	release
	setflag FLAG_TEMP_1
	end

FuchsiaCity_House2_EventScript_Granddaughter2::
	msgbox FuchsiaCity_House2_Text_WardensGranddaughter2, MSGBOX_DEFAULT
	release
	end

FuchsiaCity_House2_EventScript_Photo::
	msgbox FuchsiaCity_House2_Text_WardenPhoto, MSGBOX_NPC
	end

FuchsiaCity_House2_Text_WardensGranddaughter1:
	.string "My grandpa used to be the\n"
	.string "SAFARI ZONE WARDEN.\p"
	.string "He runs a new one in JOHTO now, but\n"
	.string "he phones every night to ask about\l"
	.string "his old SAFARI ZONE.$"

FuchsiaCity_House2_Text_WardensGranddaughter2:
	.string "When the SAFARI ZONE reopened the\n"
	.string "old way, Grandpa cried on the phone.\p"
	.string "He'll say it was allergies.$"

FuchsiaCity_House2_Text_WardenPhoto:
	.string "It's a photo of a grinning old man\n"
	.string "who's surrounded by POKéMON.$"

FuchsiaCity_House2_Text_SafariZonePhoto:
	.string "It's a photo of a huge grassy plain\n"
	.string "with rare POKéMON frolicking in it.$"
