@ Hoenn & Seek 2.3 (Bryan's Dec 9 notes, section 3; text approved by Aidan, Dec
@ 23): MEW, with MEWTWO beside you. The design and the check that starts this
@ are in src/hoenn_mew_sense.c; the blurs themselves are part 35a's
@ (hoenn_lane_b.inc), which calls MewtwoAfterPiece at the end.

@ MEWTWO stops and stares, and then the blur shows. VAR_0x8004 = the blur's
@ local ID. VAR_TEMP_6 1 arms part 35a's ring of triggers around it.
HoennSeek_EventScript_MewtwoSenses::
	lockall
	setflag FLAG_SAFE_FOLLOWER_MOVEMENT @ MEWTWO stays out while others move
	copyvar VAR_0x8009, VAR_0x8004
	playse SE_PIN
	specialvar VAR_RESULT, HoennMewtwoWatches
	goto_if_eq VAR_RESULT, HOENN_MEWTWO_IN_BALL, HoennSeek_EventScript_MewtwoSensesInBall
	waitmovement OBJ_EVENT_ID_FOLLOWER
	applymovement OBJ_EVENT_ID_FOLLOWER, Common_Movement_ExclamationMark
	waitmovement OBJ_EVENT_ID_FOLLOWER
	goto_if_set FLAG_HOENN_MEWTWO_SENSED_MEW, HoennSeek_EventScript_MewtwoSensesAgain
	msgbox HoennSeek_Text_MewtwoSensesFirst, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_MewBlurShows
HoennSeek_EventScript_MewtwoSensesAgain:
	msgbox HoennSeek_Text_MewtwoSensesAgain, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_MewBlurShows
HoennSeek_EventScript_MewtwoSensesInBall:
	msgbox HoennSeek_Text_MewtwoSensesInBall, MSGBOX_DEFAULT
HoennSeek_EventScript_MewBlurShows:
	closemessage
	setflag FLAG_HOENN_MEWTWO_SENSED_MEW
	clearflag FLAG_HOENN_HIDE_MEW_BLUR
	addobject VAR_0x8009
	playse SE_M_TELEPORT
	applymovement VAR_0x8009, HoennSeek_Movement_TeleportIn
	waitmovement VAR_0x8009
	waitse
	setvar VAR_TEMP_6, 1
	releaseall
	end

@ After the piece of the chart (called by HoennSeek_EventScript_MewBlurPiece):
@ what MEWTWO does. Nothing if it isn't out.
HoennSeek_EventScript_MewtwoAfterPiece::
	closemessage
	specialvar VAR_RESULT, HoennMewtwoWatches
	goto_if_ne VAR_RESULT, HOENN_MEWTWO_FOLLOWS, HoennSeek_EventScript_MewtwoAfterEnd
	waitmovement OBJ_EVENT_ID_FOLLOWER
	specialvar VAR_RESULT, HoennSeaMapPieceCount
	goto_if_eq VAR_RESULT, HOENN_MEW_SIGHTINGS, HoennSeek_EventScript_MewtwoWantsToGo
	goto_if_eq VAR_RESULT, 2, HoennSeek_EventScript_MewtwoStepsAfterIt
	msgbox HoennSeek_Text_MewtwoWatchesSpot, MSGBOX_DEFAULT
HoennSeek_EventScript_MewtwoAfterEnd:
	return

HoennSeek_EventScript_MewtwoStepsAfterIt:
	setvar VAR_0x8005, FALSE
	special HoennMewtwoStepsAfter
	copyvar VAR_0x8006, VAR_RESULT
	call_if_eq VAR_0x8006, TRUE, HoennSeek_EventScript_MewtwoWaitStep
	msgbox HoennSeek_Text_MewtwoOneStep, MSGBOX_DEFAULT
	closemessage
	goto_if_eq VAR_0x8006, FALSE, HoennSeek_EventScript_MewtwoAfterEnd
	setvar VAR_0x8005, TRUE
	special HoennMewtwoStepsAfter
	call_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_MewtwoWaitStep
	return
HoennSeek_EventScript_MewtwoWaitStep:
	waitmovement OBJ_EVENT_ID_FOLLOWER
	return

HoennSeek_EventScript_MewtwoWantsToGo:
	msgbox HoennSeek_Text_MewtwoWantsToGo, MSGBOX_DEFAULT
	return

HoennSeek_Text_MewtwoSensesFirst:
	.string "MEWTWO has stopped walking. It's\n"
	.string "staring into the tall grass.\p"
	.string "It doesn't look angry. It looks\n"
	.string "like it's listening.$"

HoennSeek_Text_MewtwoSensesAgain:
	.string "MEWTWO has stopped again. It's\n"
	.string "looking toward the grass.$"

@ Only with the FOLLOWER option off.
HoennSeek_Text_MewtwoSensesInBall:
	.string "MEWTWO's POKé BALL is shaking. It's\n"
	.string "as if it hears something in the\l"
	.string "tall grass.$"

HoennSeek_Text_MewtwoWatchesSpot:
	.string "MEWTWO watches the spot where it\n"
	.string "vanished for a long time.$"

HoennSeek_Text_MewtwoOneStep:
	.string "MEWTWO took one step after it. Then\n"
	.string "it stopped, and waited for you.$"

HoennSeek_Text_MewtwoWantsToGo:
	.string "MEWTWO looks at the map, and then\n"
	.string "at you.\p"
	.string "It wants to go.$"

@ MR. FUJI, once MEWTWO chose you, until MEW's chart is whole
@ (hoenn_lane_b.inc's FujiThanks).
HoennSeek_EventScript_FujiMewHint::
	goto_if_set FLAG_CAUGHT_MEW, HoennSeek_EventScript_MewtwoAfterEnd
	specialvar VAR_RESULT, HoennSeaMapPieceCount
	goto_if_eq VAR_RESULT, HOENN_MEW_SIGHTINGS, HoennSeek_EventScript_MewtwoAfterEnd
	msgbox HoennSeek_Text_FujiMewHint, MSGBOX_DEFAULT
	setflag FLAG_HOENN_HEARD_MEW_BLUR
	return

HoennSeek_Text_FujiMewHint:
	.string "MR. FUJI: You've read the journal,\n"
	.string "so you know where it came from.\p"
	.string "We never saw MEW ourselves. But if\n"
	.string "it's still out there, MEWTWO would\l"
	.string "feel it long before you or I could.\p"
	.string "Take it for a walk at first light,\n"
	.string "somewhere with tall grass. I'd like\l"
	.string "to think they'll meet.$"

@ MAY's call when the chart is whole and MEWTWO found them with you. Without it
@ (pieces from before this was added) she says part 35a's text.
HoennSeek_Text_CallMewWithMewtwo::
	.string "{PLAYER}! It's MAY!\p"
	.string "One of PROF. BIRCH's aides logged\n"
	.string "pink blurs in the grass at dawn.\l"
	.string "On ROUTE 1, ROUTE 22 and ROUTE 101!\p"
	.string "She says each one left a scrap of\n"
	.string "an old sea chart, and you got\l"
	.string "them all!\p"
	.string "She says there was a MEWTWO there\n"
	.string "every time. Yours, right?\p"
	.string "If that map takes you somewhere,\n"
	.string "tell me everything, okay?$"
