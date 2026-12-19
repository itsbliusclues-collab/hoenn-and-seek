CeruleanCity_House2_hns_MapScripts::
	.byte 0

CeruleanCity_House2_EventScript_Woman::
	msgbox CeruleanPolice_Text_PokefanF, MSGBOX_NPC
	end

CeruleanCity_House2_EventScript_Man::
	lock
	faceplayer
	call HoennSeek_EventScript_Giver_CERULEAN_GURU @ Hoenn & Seek errand
	msgbox CeruleanPolice_Text_FishingGuru, MSGBOX_DEFAULT
	release
	end

@ Hoenn & Seek errand: the night burglar (only out while the errand shows him)
CeruleanCity_House2_EventScript_Burglar::
	call HoennSeek_EventScript_Giver_BURGLAR
	release
	end

CeruleanCity_House2_EventScript_Diglett::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_DIGLETT, CRY_MODE_NORMAL
	msgbox CeruleanPolice_Text_Diglett, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CeruleanPolice_Text_FishingGuru:
	.string "I heard that some shady character\n"
	.string "is skulking about.\p"
	.string "I won't stand for it if he turns out\n"
	.string "to be a thief.$"

CeruleanPolice_Text_PokefanF:
	.string "We were held up by robbers before.$"

CeruleanPolice_Text_Diglett:
	.string "Dug dug.$"
