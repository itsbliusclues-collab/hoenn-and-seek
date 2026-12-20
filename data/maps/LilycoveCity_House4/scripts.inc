LilycoveCity_House4_MapScripts::
	.byte 0

LilycoveCity_House4_EventScript_Man1::
	lock
	faceplayer
	call HoennSeek_EventScript_Giver_LILYCOVE_SEA_MAN @ Hoenn & Seek errand
	msgbox LilycoveCity_House4_Text_MysteriesAtBottomOfSea, MSGBOX_DEFAULT
	release
	end

LilycoveCity_House4_EventScript_Man2::
	setvar VAR_0x8004, 4 @ 2.3 H58: the bird post's letter 4
	call HoennSeek_EventScript_PostLetter
	msgbox LilycoveCity_House4_Text_UnderwaterTrenchMossdeepSootopolis, MSGBOX_NPC
	end

LilycoveCity_House4_Text_MysteriesAtBottomOfSea:
	.string "This planet's biggest mysteries are\n"
	.string "at the bottom of the sea.\p"
	.string "Somebody said that, but I don't know…$"

LilycoveCity_House4_Text_UnderwaterTrenchMossdeepSootopolis:
	.string "There's a deep underwater trench\n"
	.string "between MOSSDEEP and SOOTOPOLIS.\p"
	.string "That's what someone told me, anyway.$"

