@ Hoenn & Seek (Brock, Dec 23, 2026): SAMSON OAK's survey on a run that limits
@ catching (src/hoenn_catch_limits.c says which).
@
@ In MELEMELE ISLE's villa he asks for every Alolan variant on the four isles
@ before he talks about the Totem POKéMON, and his own battle and the TAPU wait
@ behind those. Each isle's "not all of them yet" answer in
@ data/maps/Melemele_PlayerHouse_hns/scripts.inc calls this first. On a limited run
@ he takes the survey as done, all four isles at once, and asks about the Totems.
@ Otherwise this returns and he says what he always did.
HoennSeek_EventScript_SamsonOakCatchLimit::
	specialvar VAR_RESULT, HoennCatchLimited
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_SamsonOakSurveyDone
	return

HoennSeek_EventScript_SamsonOakSurveyDone:
	setflag FLAG_CAUGHT_ALL_MELEMELE
	setflag FLAG_CAUGHT_ALL_AKALA
	setflag FLAG_CAUGHT_ALL_ULAULA
	setflag FLAG_CAUGHT_ALL_PONI
	msgbox Alola_Melemele_SamsonOakVilla_Dialogue_Text_16, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_SamsonOakCatchLimit, MSGBOX_DEFAULT
	closemessage
	release
	end

HoennSeek_Text_SamsonOakCatchLimit:
	.string "Ah, I see! You're on a challenge that\n"
	.string "limits the POKéMON you can have.\p"
	.string "Then don't worry about catching every\n"
	.string "variant. What you've told me about the\l"
	.string "ISLES is plenty for my survey!\p"
	.string "There's one more thing you could help\n"
	.string "me with, though…\p"
	.string "Totem POKéMON are said to be guarding\n"
	.string "a strange pillar on each isle.\p"
	.string "Could you look into them for me? But\n"
	.string "beware! They're much stronger than\l"
	.string "their normal counterparts…$"
