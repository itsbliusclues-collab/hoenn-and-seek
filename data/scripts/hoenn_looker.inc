@ Hoenn & Seek (Dec 21): LOOKER and CHARON (hoenn-docs/sinnoh-cameos-plan.md,
@ "LOOKER"). src/hoenn_looker.c explains the state and where each one stands.
@
@ LOOKER, as in PLATINUM and the anime: the INTERNATIONAL POLICE's agent,
@ dramatic, kind, sure his disguises fool everyone (they never do). He follows
@ the JENNY sisters' cases: each region's last JENNY city, once her five cases
@ there are solved. CHARON: TEAM GALACTIC's sly old scientist, all excuses.
@
@ Each sighting: he gives himself away, tells you the clue, moves the hunt on
@ (VAR_HOENN_LOOKER) and walks off.

HoennSeek_EventScript_LookerJohto::
	lock
	faceplayer
	msgbox HoennSeek_Text_LookerJohto, MSGBOX_DEFAULT
	setvar VAR_HOENN_LOOKER, HOENN_LOOKER_MET_JOHTO
	goto HoennSeek_EventScript_LookerWalkOff

HoennSeek_EventScript_LookerKanto::
	lock
	faceplayer
	msgbox HoennSeek_Text_LookerKanto, MSGBOX_DEFAULT
	setvar VAR_HOENN_LOOKER, HOENN_LOOKER_MET_KANTO
	goto HoennSeek_EventScript_LookerWalkOff

HoennSeek_EventScript_LookerHoenn::
	lock
	faceplayer
	msgbox HoennSeek_Text_LookerHoenn, MSGBOX_DEFAULT
	setvar VAR_HOENN_LOOKER, HOENN_LOOKER_MET_HOENN
HoennSeek_EventScript_LookerWalkOff:
	closemessage
	specialvar VAR_RESULT, HoennJennyLeadLeave
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_LookerWalkedOff
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end
HoennSeek_EventScript_LookerWalkedOff:
	waitmovement VAR_0x8004
	removeobject VAR_0x8004
	release
	end

@ ---------------------------------------------------------------- CHARON
@ MAGMA HIDEOUT 4F, by the lava where GROUDON slept. A loss leaves him there.
HoennSeek_EventScript_Charon::
	lock
	faceplayer
	msgbox HoennSeek_Text_CharonIntro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_CYNDY_3
	trainerbattle_no_intro TRAINER_CYNDY_3, HoennSeek_Text_CharonDefeat
	specialvar VAR_RESULT, HoennCharonBattleWon
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_CharonEnd
	msgbox HoennSeek_Text_CharonAfter, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	clearflag FLAG_HOENN_HIDE_LOOKER_HIDEOUT
	clearflag FLAG_HOENN_HIDE_JENNY_HIDEOUT
	addobject LOCALID_HOENN_LOOKER_HIDEOUT
	addobject LOCALID_HOENN_HIDEOUT_JENNY
	fadescreen FADE_FROM_BLACK
	msgbox HoennSeek_Text_LookerArrest, MSGBOX_DEFAULT
	applymovement LOCALID_HOENN_HIDEOUT_JENNY, Common_Movement_FaceLeft
	waitmovement 0
	msgbox HoennSeek_Text_JennyHideout, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_CharonCaught, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_HOENN_CHARON
	removeobject LOCALID_HOENN_HIDEOUT_JENNY
	setflag FLAG_HOENN_HIDE_CHARON
	fadescreen FADE_FROM_BLACK
	goto HoennSeek_EventScript_LookerReward
HoennSeek_EventScript_CharonEnd:
	release
	end

@ LOOKER on 4F after the arrest: only while his reward is still owed.
HoennSeek_EventScript_LookerHideout::
	lock
	faceplayer
HoennSeek_EventScript_LookerReward:
	msgbox HoennSeek_Text_LookerThanks, MSGBOX_DEFAULT
	checkitemspace ITEM_PP_MAX, 2
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_LookerBagFull
	checkitemspace ITEM_ABILITY_CAPSULE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_LookerBagFull
	giveitem ITEM_PP_MAX, 2
	giveitem ITEM_ABILITY_CAPSULE
	setvar VAR_HOENN_LOOKER, HOENN_LOOKER_DONE
	msgbox HoennSeek_Text_LookerFarewell, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_HOENN_LOOKER_HIDEOUT
	setflag FLAG_HOENN_HIDE_LOOKER_HIDEOUT
	fadescreen FADE_FROM_BLACK
	release
	end
HoennSeek_EventScript_LookerBagFull:
	msgbox HoennSeek_Text_LookerBagFull, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- texts
HoennSeek_Text_LookerJohto:
	.string "Ah, a fellow HIKER! Lovely rocks\n"
	.string "around here, yes? Very… rocky.\p"
	.string "…You are looking at me strangely.\n"
	.string "My disguise has not fooled you?\p"
	.string "LOOKER: Very well! I am LOOKER, of\n"
	.string "the INTERNATIONAL POLICE.\p"
	.string "I hunt CHARON, a scientist of\n"
	.string "SINNOH's TEAM GALACTIC. He escaped.\p"
	.string "OFFICER JENNY's cases here led me\n"
	.string "to BLACKTHORN. But CHARON is gone.\p"
	.string "A ticket clerk saw an old man with\n"
	.string "a lab coat under his jacket.\p"
	.string "He took the MAGNET TRAIN to KANTO.\n"
	.string "So, LOOKER goes to KANTO too!\p"
	.string "If you see a sly old scientist,\n"
	.string "do not talk to him. Tell JENNY!$"

HoennSeek_Text_LookerKanto:
	.string "Ahoy, young land-lubber! I am but\n"
	.string "a simple SAILOR. Arr.\p"
	.string "…It is no use, is it? Again you\n"
	.string "see straight through LOOKER.\p"
	.string "The eldest JENNY sister showed me\n"
	.string "her case files. Very thorough.\p"
	.string "ARCHER's TEAM ROCKET is her case,\n"
	.string "not mine. CHARON never joined them.\p"
	.string "But a boat was stolen at VERMILION\n"
	.string "the week CHARON reached KANTO.\p"
	.string "It was found drifting off HOENN.\n"
	.string "CHARON has sailed south, I think.\p"
	.string "To HOENN! The trail grows warm,\n"
	.string "my friend. Very warm!$"

HoennSeek_Text_LookerHoenn:
	.string "Fish… fish are biting today, yes?\n"
	.string "I am an ordinary FISHERMAN.\p"
	.string "…Do not say it. I know.\n"
	.string "LOOKER, at your service.\p"
	.string "The youngest JENNY is new, but she\n"
	.string "hears everything on these rafts.\p"
	.string "An old man asked a sailor here the\n"
	.string "way to the MAGMA HIDEOUT.\p"
	.string "He wanted TEAM MAGMA's old notes\n"
	.string "on GROUDON. Old notes on power…\l"
	.string "That is CHARON!\p"
	.string "But he knows my face, and he runs\n"
	.string "the moment he sees me.\p"
	.string "He does not know yours. Go to\n"
	.string "MT. CHIMNEY's hideout, and find him.\p"
	.string "I will follow close behind with\n"
	.string "JENNY. Do be careful!$"

HoennSeek_Text_CharonIntro:
	.string "Hm? A child, here? Run along,\n"
	.string "I'm only an old man reading.\p"
	.string "TEAM MAGMA kept such lovely notes.\n"
	.string "GROUDON slept right there, you see.\p"
	.string "With notes like these, a scientist\n"
	.string "could start a new team. His own.\p"
	.string "…LOOKER sent you? Oh, how tiresome.\n"
	.string "Then I can't let you leave, can I?$"

HoennSeek_Text_CharonDefeat:
	.string "No, no, no! My machines!\n"
	.string "That wasn't supposed to happen!$"

HoennSeek_Text_CharonAfter:
	.string "CHARON: Now, now, let's be calm.\n"
	.string "I'm a harmless old man, really.\p"
	.string "I'll just be going, and you can\n"
	.string "forget we ever met, hm?$"

HoennSeek_Text_LookerArrest:
	.string "LOOKER: Not so fast, CHARON!\p"
	.string "You are under arrest, by order of\n"
	.string "the INTERNATIONAL POLICE!$"

HoennSeek_Text_JennyHideout:
	.string "JENNY: And HOENN's police! My\n"
	.string "first big arrest. My sisters will\l"
	.string "never believe it!$"

HoennSeek_Text_CharonCaught:
	.string "CHARON: Tch. Beaten by a child and\n"
	.string "a rookie. How embarrassing.$"

HoennSeek_Text_LookerThanks:
	.string "LOOKER: Splendid work, {PLAYER}!\p"
	.string "The report will say JENNY made the\n"
	.string "arrest. She earned it, yes?\p"
	.string "And you, my friend, earned this.\n"
	.string "The INTERNATIONAL POLICE thank you.$"

HoennSeek_Text_LookerFarewell:
	.string "LOOKER: Now I must take CHARON home\n"
	.string "to SINNOH. Farewell, {PLAYER}!\p"
	.string "If you ever need LOOKER, I will be\n"
	.string "close by. In disguise, of course!$"

HoennSeek_Text_LookerBagFull:
	.string "LOOKER: Your BAG is full! I will\n"
	.string "wait here. Make room, yes?$"
