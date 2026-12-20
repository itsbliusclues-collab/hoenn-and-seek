CianwoodHouse1_hns_MapScripts::
	.byte 0

CianwoodHouse1_EventScript_Hermit::
	lock
	faceplayer
	call HoennSeek_EventScript_Giver_CIANWOOD_GRANNY
	msgbox CianwoodCity_Text_OldManIntro, MSGBOX_DEFAULT
	@ Hoenn & Seek: either bell gets its reaction, whichever path you're on
	@ (the TIN TOWER sage gives the CLEAR BELL on LUGIA's path too, part 35b).
	checkitem ITEM_CLEAR_BELL
	goto_if_eq VAR_RESULT, TRUE, CianwoodHouse1_EventScript_HermitClearBell
	checkitem ITEM_TIDAL_BELL
	goto_if_eq VAR_RESULT, TRUE, CianwoodHouse1_EventScript_HermitTidalBell
	goto_if_eq VAR_LUGIA_OR_HOOH, 2, CianwoodHouse1_EventScript_HermitHooh
	msgbox CianwoodCity_Text_WhirlIslandsStory, MSGBOX_DEFAULT
	closemessage
	release
	end

CianwoodHouse1_EventScript_HermitTidalBell::
	msgbox CianwoodCity_Text_TidalBellReaction, MSGBOX_DEFAULT
	closemessage
	release
	end

CianwoodHouse1_EventScript_HermitHooh::
	msgbox CianwoodCity_Text_BellTowerStory, MSGBOX_DEFAULT
	closemessage
	release
	end

CianwoodHouse1_EventScript_HermitClearBell::
	msgbox CianwoodCity_Text_ClearBellReaction, MSGBOX_DEFAULT
	closemessage
	release
	end

CianwoodCity_Text_OldManIntro:
	.string "Oh, a visitor! I can't remember\n"
	.string "the last time someone came by.\p"
	.string "I was a TRAINER too, once.\n"
	.string "I climbed for the TIN TOWER's\l"
	.string "bells and dove for the WHIRL\l"
	.string "ISLANDS' bells, and found neither.\p"
	.string "Now I take it easy up here,\n"
	.string "listening to the waves and wind.$"

CianwoodCity_Text_BellTowerStory:
	.string "Have you heard of the TIN TOWER\n"
	.string "in ECRUTEAK?\p"
	.string "There are bells at the top of it,\n"
	.string "but even a strong wind can't\l"
	.string "make them ring.\p"
	.string "Only a CLEAR BELL, one just like\n"
	.string "them, can wake them.\p"
	.string "I went looking for one when I was\n"
	.string "young, but I never found it…$"

CianwoodCity_Text_WhirlIslandsStory:
	.string "Have you heard of\n"
	.string "the WHIRL ISLANDS?\p"
	.string "There are bells in the basin under\n"
	.string "their waterfall, but even crashing\l"
	.string "waves can't make them ring.\p"
	.string "Only a TIDAL BELL, one just like\n"
	.string "them, can wake them.\p"
	.string "I went looking for one when I was\n"
	.string "young, but I never found it…$"

CianwoodCity_Text_ClearBellReaction:
	.string "Oh! You have a CLEAR BELL?\p"
	.string "The dream I had when I was young…\n"
	.string "So you did it…\p"
	.string "…\n"
	.string "…I can hear it!\p"
	.string "Bells on the wind, from the\n"
	.string "direction of the TIN TOWER…$"

CianwoodCity_Text_TidalBellReaction:
	.string "Oh! You have a TIDAL BELL?\p"
	.string "The dream I had when I was young…\n"
	.string "So you did it…\p"
	.string "…\n"
	.string "…I can hear it!\p"
	.string "Bells on the sea breeze, from the\n"
	.string "direction of the WHIRL ISLANDS…$"
