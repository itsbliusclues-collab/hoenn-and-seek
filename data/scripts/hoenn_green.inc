@ Hoenn & Seek, region content plan part 6 (Dec 20): GREEN, part A.
@
@ GREEN is the girl from PALLET TOWN who left before RED and BLUE did and
@ hasn't been home since. After you become KANTO CHAMPION she's always one
@ step ahead of you (src/hoenn_green.c decides who is out):
@
@   1. Three notes signed G: MT. MOON's square, the SAFARI BEACH, the
@      CERULEAN CAPE (signs on rocks, silent until you're CHAMPION).
@   2. With all three read, a woman in CELADON tips you off about the alley
@      beside the POKéMON CENTER. The alley is empty; talk to her again and
@      she turns out to be GREEN's DITTO, which leaves a last note.
@   3. GREEN waits at the CERULEAN CAPE at night: a battle (RUN forfeits,
@      like the friends' battles), then she tells you who she is.
@
@ Part B (her tag battle, the walk home, PALLET) follows in its own PR.
@
@ Flags: FLAG_HOENN_GREEN_* (HOENN_23_FLAGS_SPARE + 0x09-0x13). Trainer:
@ TRAINER_CORY_5, on SILVER's top-90 ladder (src/hoenn_scaling.c).

@ ---------------------------------------------------------------- 1. the notes
HoennSeek_EventScript_GreenNoteMoon::
	lockall
	goto_if_unset FLAG_IS_KANTO_CHAMPION, HoennSeek_EventScript_GreenNoteNothing
	goto_if_set FLAG_HOENN_GREEN_NOTE_MOON, HoennSeek_EventScript_GreenNoteAgain
	msgbox HoennSeek_Text_GreenNoteMoon, MSGBOX_DEFAULT
	setflag FLAG_HOENN_GREEN_NOTE_MOON
	goto HoennSeek_EventScript_GreenNoteRead

HoennSeek_EventScript_GreenNoteSafari::
	lockall
	goto_if_unset FLAG_IS_KANTO_CHAMPION, HoennSeek_EventScript_GreenNoteNothing
	goto_if_set FLAG_HOENN_GREEN_NOTE_SAFARI, HoennSeek_EventScript_GreenNoteAgain
	msgbox HoennSeek_Text_GreenNoteSafari, MSGBOX_DEFAULT
	setflag FLAG_HOENN_GREEN_NOTE_SAFARI
	goto HoennSeek_EventScript_GreenNoteRead

HoennSeek_EventScript_GreenNoteCape::
	lockall
	goto_if_unset FLAG_IS_KANTO_CHAMPION, HoennSeek_EventScript_GreenNoteNothing
	goto_if_set FLAG_HOENN_GREEN_NOTE_CAPE, HoennSeek_EventScript_GreenNoteAgain
	msgbox HoennSeek_Text_GreenNoteCape, MSGBOX_DEFAULT
	setflag FLAG_HOENN_GREEN_NOTE_CAPE
	goto HoennSeek_EventScript_GreenNoteRead

@ After reading one: the third remarks that they're all in the same hand.
HoennSeek_EventScript_GreenNoteRead::
	specialvar VAR_RESULT, HoennGreenNoteCount
	goto_if_lt VAR_RESULT, 3, HoennSeek_EventScript_GreenNoteDone
	msgbox HoennSeek_Text_GreenNotesAll, MSGBOX_DEFAULT
HoennSeek_EventScript_GreenNoteDone::
	releaseall
	end

HoennSeek_EventScript_GreenNoteAgain::
	msgbox HoennSeek_Text_GreenNoteAgain, MSGBOX_DEFAULT
	releaseall
	end

@ Before you're CHAMPION there's no note yet: the rock says nothing.
HoennSeek_EventScript_GreenNoteNothing::
	releaseall
	end

@ ---------------------------------------------------------------- 2. CELADON
HoennSeek_EventScript_GreenStranger::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_GREEN_TIP_CHECKED, HoennSeek_EventScript_GreenStrangerReveal
	goto_if_set FLAG_HOENN_GREEN_TIP, HoennSeek_EventScript_GreenStrangerHurry
	msgbox HoennSeek_Text_GreenStrangerTip, MSGBOX_DEFAULT
	setflag FLAG_HOENN_GREEN_TIP
	release
	end

HoennSeek_EventScript_GreenStrangerHurry::
	msgbox HoennSeek_Text_GreenStrangerHurry, MSGBOX_DEFAULT
	release
	end

@ She was GREEN's DITTO all along: a white flash, then it hops off.
HoennSeek_EventScript_GreenStrangerReveal::
	msgbox HoennSeek_Text_GreenStrangerReveal, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, LOCALID_HOENN_GREEN_STRANGER
	setvar VAR_0x8005, 3
	special HoennFlashObjectWhite
	waitstate
	removeobject LOCALID_HOENN_GREEN_STRANGER
	clearflag FLAG_HOENN_HIDE_GREEN_DITTO
	addobject LOCALID_HOENN_GREEN_DITTO
	playmoncry SPECIES_DITTO, CRY_MODE_NORMAL
	applymovement LOCALID_HOENN_GREEN_DITTO, HoennSeek_Movement_GreenDittoHop
	waitmovement 0
	waitmoncry
	msgbox HoennSeek_Text_GreenDittoNote, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HOENN_GREEN_DITTO_SEEN
	setvar VAR_LAST_TALKED, LOCALID_HOENN_GREEN_DITTO
	specialvar VAR_RESULT, HoennJennyLeadLeave
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_GreenDittoWalkOff
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_GREEN_DITTO
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

HoennSeek_EventScript_GreenDittoWalkOff::
	waitmovement VAR_0x8004
	removeobject VAR_0x8004
	release
	end

HoennSeek_Movement_GreenDittoHop:
	jump_in_place_down
	jump_in_place_down
	step_end

@ The alley beside the POKéMON CENTER: empty, once she's sent you there.
HoennSeek_EventScript_GreenAlley::
	lockall
	goto_if_unset FLAG_HOENN_GREEN_TIP, HoennSeek_EventScript_GreenNoteNothing
	goto_if_set FLAG_HOENN_GREEN_DITTO_SEEN, HoennSeek_EventScript_GreenNoteNothing
	msgbox HoennSeek_Text_GreenAlley, MSGBOX_DEFAULT
	setflag FLAG_HOENN_GREEN_TIP_CHECKED
	releaseall
	end

@ ---------------------------------------------------------------- 3. the cape
HoennSeek_EventScript_GreenCape::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_GREEN_MET, HoennSeek_EventScript_GreenCapeMet
	goto_if_set FLAG_HOENN_GREEN_FOUGHT, HoennSeek_EventScript_GreenCapeAgain
	msgbox HoennSeek_Text_GreenCapeIntro, MSGBOX_DEFAULT
	setflag FLAG_HOENN_GREEN_FOUGHT
	goto HoennSeek_EventScript_GreenCapeBattle

@ You whited out last time: she offers another go.
HoennSeek_EventScript_GreenCapeAgain::
	msgbox HoennSeek_Text_GreenCapeAgain, MSGBOX_DEFAULT
HoennSeek_EventScript_GreenCapeBattle::
	closemessage
	cleartrainerflag TRAINER_CORY_5
	trainerbattle_no_intro TRAINER_CORY_5, HoennSeek_Text_GreenDefeat
	specialvar VAR_RESULT, GetBattleOutcome
	call_if_eq VAR_RESULT, B_OUTCOME_FORFEITED, HoennSeek_EventScript_GreenCapeRan
	msgbox HoennSeek_Text_GreenCapeWho, MSGBOX_DEFAULT
	setflag FLAG_HOENN_GREEN_MET
	release
	end

HoennSeek_EventScript_GreenCapeRan::
	msgbox HoennSeek_Text_GreenCapeRan, MSGBOX_DEFAULT
	return

HoennSeek_EventScript_GreenCapeMet::
	msgbox HoennSeek_Text_GreenCapeMet, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- texts
HoennSeek_Text_GreenNoteMoon:
	.string "There's a scrap of paper tucked\n"
	.string "under the rock.\p"
	.string "'The CLEFAIRY dance on MONDAY nights.\n"
	.string "Too slow! -G'$"

HoennSeek_Text_GreenNoteSafari:
	.string "There's a scrap of paper tucked\n"
	.string "under the rock.\p"
	.string "'Caught the rare one already.\n"
	.string "Too slow! -G'$"

HoennSeek_Text_GreenNoteCape:
	.string "There's a scrap of paper tucked\n"
	.string "under the rock.\p"
	.string "'Nice view, isn't it, CHAMPION?\n"
	.string "Too slow! -G'$"

HoennSeek_Text_GreenNotesAll:
	.string "All three notes are in the same\n"
	.string "neat hand.\p"
	.string "Whoever G is, they've been one step\n"
	.string "ahead of you all over KANTO.$"

HoennSeek_Text_GreenNoteAgain:
	.string "'Too slow! -G'$"

HoennSeek_Text_GreenStrangerTip:
	.string "Oh! You're the new KANTO CHAMPION,\n"
	.string "aren't you?\p"
	.string "Looking for someone who signs her\n"
	.string "notes with a G?\p"
	.string "I saw a girl like that slip into the\n"
	.string "alley beside the POKéMON CENTER.\p"
	.string "Go on, quick, before she's gone!$"

HoennSeek_Text_GreenStrangerHurry:
	.string "The alley beside the POKéMON CENTER!\n"
	.string "Hurry, before she's gone!$"

HoennSeek_Text_GreenStrangerReveal:
	.string "Hmm? Nobody there?\n"
	.string "How strange…\p"
	.string "…\p"
	.string "Hee hee!$"

HoennSeek_Text_GreenDittoNote:
	.string "The woman was a DITTO all along!\p"
	.string "It left a note behind.\p"
	.string "'Had to slow you down somehow.\n"
	.string "The CERULEAN CAPE, tonight. -G'$"

HoennSeek_Text_GreenAlley:
	.string "Nothing back here but an empty crate.\p"
	.string "That woman sent you the wrong way…\n"
	.string "or did she?$"

HoennSeek_Text_GreenCapeIntro:
	.string "…You found me.\n"
	.string "Took you long enough!\p"
	.string "The notes were mine. The DITTO was\n"
	.string "mine too.\p"
	.string "I wanted to see the CHAMPION all of\n"
	.string "KANTO keeps talking about.\p"
	.string "So show me what you've got!$"

HoennSeek_Text_GreenCapeAgain:
	.string "Back for more?\n"
	.string "Good. Let's go!$"

HoennSeek_Text_GreenDefeat:
	.string "Okay, okay!\n"
	.string "You're the real deal.$"

HoennSeek_Text_GreenCapeRan:
	.string "Running away? Fine, I'll call that\n"
	.string "a draw. I still owe you my name.$"

HoennSeek_Text_GreenCapeWho:
	.string "GREEN: I'm GREEN. I'm from PALLET\n"
	.string "TOWN, like RED and BLUE.\p"
	.string "I left before either of them did,\n"
	.string "and I haven't been home since.\p"
	.string "I'm always one step ahead of\n"
	.string "everyone. Well, until tonight.\p"
	.string "Thanks for chasing me.\n"
	.string "It was fun!$"

HoennSeek_Text_GreenCapeMet:
	.string "GREEN: I like watching the sea from\n"
	.string "the cape at night.\p"
	.string "I might stick around KANTO a while.\n"
	.string "Maybe I'll even go home.$"
