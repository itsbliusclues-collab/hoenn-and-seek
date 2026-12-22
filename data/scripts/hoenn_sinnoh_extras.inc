@ Hoenn & Seek (Dec 21): the Sinnoh visitors' one-offs: PAUL, REGGIE, ZOEY and RILEY
@ (hoenn-docs/sinnoh-cameos-plan.md, "Tier 3"). src/hoenn_sinnoh_extras.c explains
@ the state and where each one stands.
@
@ PAUL and ZOEY and RILEY share one battle pattern: the first talk introduces them
@ and offers the battle, later talks offer it once a week, a win uses up the week,
@ the first win gives the gift (ZOEY, RILEY). A loss leaves the offer open.

@ ---------------------------------------------------------------- PAUL
@ BATTLE FRONTIER dock, once you're KANTO CHAMPION. As in the DP anime: cold,
@ blunt, sure strength is all that matters; he's training to beat his brother's
@ record. No gift: PAUL gives nothing away.
HoennSeek_EventScript_Paul::
	lock
	faceplayer
	setvar VAR_0x8004, HOENN_SINNOH_EXTRA_PAUL
	specialvar VAR_RESULT, HoennSinnohExtraState
	goto_if_eq VAR_RESULT, HOENN_EXTRA_WAIT, HoennSeek_EventScript_PaulWait
	goto_if_eq VAR_RESULT, HOENN_EXTRA_FIRST, HoennSeek_EventScript_PaulFirst
	msgbox HoennSeek_Text_PaulAgain, MSGBOX_YESNO
	goto HoennSeek_EventScript_PaulAsk
HoennSeek_EventScript_PaulFirst:
	msgbox HoennSeek_Text_PaulFirst, MSGBOX_YESNO
HoennSeek_EventScript_PaulAsk:
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_PaulNo
	msgbox HoennSeek_Text_PaulGo, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_STEVE_2
	trainerbattle_no_intro TRAINER_STEVE_2, HoennSeek_Text_PaulDefeat
	setvar VAR_0x8004, HOENN_SINNOH_EXTRA_PAUL
	specialvar VAR_RESULT, HoennSinnohExtraBattleEnded
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_ExtraEnd
	msgbox HoennSeek_Text_PaulAfter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_PaulNo:
	msgbox HoennSeek_Text_PaulNo, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_PaulWait:
	msgbox HoennSeek_Text_PaulWait, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_ExtraEnd:
	release
	end

@ ---------------------------------------------------------------- REGGIE
@ ROUTE 34 DAY-CARE, once you're JOHTO CHAMPION. PAUL's older brother: gentle,
@ a breeder now, worried PAUL pushes his POKéMON too hard. Once you've beaten
@ PAUL he gives a DESTINY KNOT (a BAG with no room: he keeps it for you).
HoennSeek_EventScript_Reggie::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_REGGIE_GIFT, HoennSeek_EventScript_ReggieDone
	goto_if_set FLAG_HOENN_BEAT_PAUL, HoennSeek_EventScript_ReggiePaulBeaten
	goto_if_set FLAG_HOENN_MET_REGGIE, HoennSeek_EventScript_ReggieAgain
	setflag FLAG_HOENN_MET_REGGIE
	msgbox HoennSeek_Text_ReggieFirst, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ReggieAgain:
	goto_if_set FLAG_HOENN_MET_PAUL, HoennSeek_EventScript_ReggieMetPaul
	msgbox HoennSeek_Text_ReggieAgain, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ReggieMetPaul:
	msgbox HoennSeek_Text_ReggieMetPaul, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ReggiePaulBeaten:
	setflag FLAG_HOENN_MET_REGGIE
	msgbox HoennSeek_Text_ReggiePaulBeaten, MSGBOX_DEFAULT
	checkitemspace ITEM_DESTINY_KNOT
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ReggieBagFull
	giveitem ITEM_DESTINY_KNOT
	setflag FLAG_HOENN_REGGIE_GIFT
	msgbox HoennSeek_Text_ReggieKnot, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ReggieBagFull:
	msgbox HoennSeek_Text_ReggieBagFull, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ReggieDone:
	msgbox HoennSeek_Text_ReggieDone, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- ZOEY
@ LILYCOVE CONTEST HALL, once you've met DAWN. As in the DP anime: DAWN's friend
@ and contest rival from SNOWPOINT, cool and fair, always cheering others on.
@ Battles once you've beaten WALLACE; the first win gives a ZOOM LENS.
HoennSeek_EventScript_Zoey::
	lock
	faceplayer
	setvar VAR_0x8004, HOENN_SINNOH_EXTRA_ZOEY
	specialvar VAR_RESULT, HoennSinnohExtraState
	goto_if_eq VAR_RESULT, HOENN_EXTRA_FIRST, HoennSeek_EventScript_ZoeyFirst
	goto_if_eq VAR_RESULT, HOENN_EXTRA_LOCKED, HoennSeek_EventScript_ZoeyLocked
	goto_if_eq VAR_RESULT, HOENN_EXTRA_WAIT, HoennSeek_EventScript_ZoeyWait
	msgbox HoennSeek_Text_ZoeyChallenge, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_ZoeyNo
	cleartrainerflag TRAINER_CYNDY_4
	trainerbattle_no_intro TRAINER_CYNDY_4, HoennSeek_Text_ZoeyDefeat
	setvar VAR_0x8004, HOENN_SINNOH_EXTRA_ZOEY
	specialvar VAR_RESULT, HoennSinnohExtraBattleEnded
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_ExtraEnd
	goto_if_eq VAR_RESULT, 2, HoennSeek_EventScript_ZoeyGift
	msgbox HoennSeek_Text_ZoeyRematch, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ZoeyGift:
	msgbox HoennSeek_Text_ZoeyWon, MSGBOX_DEFAULT
	giveitem ITEM_ZOOM_LENS
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ZoeyBagFull
	msgbox HoennSeek_Text_ZoeyLens, MSGBOX_DEFAULT
	release
	end
@ No room: this win doesn't count as the first, so next week's gives the lens
@ (as for the visitors, HoennSeek_EventScript_VisitorFirstWin).
HoennSeek_EventScript_ZoeyBagFull:
	clearflag FLAG_HOENN_BEAT_ZOEY
	msgbox HoennSeek_Text_VisitorBagFull, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ZoeyFirst:
	msgbox HoennSeek_Text_ZoeyFirst, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ZoeyLocked:
	msgbox HoennSeek_Text_ZoeyLocked, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ZoeyWait:
	msgbox HoennSeek_Text_ZoeyWait, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ZoeyNo:
	msgbox HoennSeek_Text_ZoeyNo, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- RILEY
@ MT. SILVER, outside, with his LUCARIO. As in PLATINUM and the anime: calm,
@ few words, reads a POKéMON's aura. Every talk he reads your lead's; once a week
@ he offers a battle. The first win gives a RIOLU EGG (as on IRON ISLAND), once
@ you have room for it.
HoennSeek_EventScript_Riley::
	lock
	faceplayer
	setvar VAR_0x8004, HOENN_SINNOH_EXTRA_RILEY
	specialvar VAR_RESULT, HoennSinnohExtraState
	goto_if_eq VAR_RESULT, HOENN_EXTRA_FIRST, HoennSeek_EventScript_RileyFirst
	call HoennSeek_EventScript_RileyAura
	goto_if_set FLAG_HOENN_BEAT_RILEY, HoennSeek_EventScript_RileyTryEgg
HoennSeek_EventScript_RileyOffer:
	setvar VAR_0x8004, HOENN_SINNOH_EXTRA_RILEY
	specialvar VAR_RESULT, HoennSinnohExtraState
	goto_if_eq VAR_RESULT, HOENN_EXTRA_WAIT, HoennSeek_EventScript_RileyWait
	msgbox HoennSeek_Text_RileyChallenge, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_RileyNo
	cleartrainerflag TRAINER_STEVE_3
	trainerbattle_no_intro TRAINER_STEVE_3, HoennSeek_Text_RileyDefeat
	setvar VAR_0x8004, HOENN_SINNOH_EXTRA_RILEY
	specialvar VAR_RESULT, HoennSinnohExtraBattleEnded
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_ExtraEnd
	goto_if_eq VAR_RESULT, 2, HoennSeek_EventScript_RileyWon
	msgbox HoennSeek_Text_RileyRematch, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_RileyFirst:
	msgbox HoennSeek_Text_RileyFirst, MSGBOX_DEFAULT
	call HoennSeek_EventScript_RileyAura
	goto HoennSeek_EventScript_RileyOffer
HoennSeek_EventScript_RileyWon:
	msgbox HoennSeek_Text_RileyWon, MSGBOX_DEFAULT
HoennSeek_EventScript_RileyGiveEgg:
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, HoennSeek_EventScript_RileyNoRoom
	giveegg SPECIES_RIOLU
	setflag FLAG_HOENN_RILEY_GIFT
	playfanfare MUS_OBTAIN_ITEM
	message HoennSeek_Text_RileyEggGot
	waitfanfare
	waitmessage
	msgbox HoennSeek_Text_RileyEggAfter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_RileyNoRoom:
	msgbox HoennSeek_Text_RileyNoRoom, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_RileyTryEgg:
	goto_if_set FLAG_HOENN_RILEY_GIFT, HoennSeek_EventScript_RileyOffer
	msgbox HoennSeek_Text_RileyEggWaiting, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_RileyGiveEgg
HoennSeek_EventScript_RileyWait:
	msgbox HoennSeek_Text_RileyWait, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_RileyNo:
	msgbox HoennSeek_Text_RileyNo, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_RileyAura:
	specialvar VAR_RESULT, HoennRileyAuraRead
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_RileyAuraNone
	msgbox HoennSeek_Text_RileyAura, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_RileyAuraNone:
	return

@ ---------------------------------------------------------------- texts
HoennSeek_Text_PaulFirst:
	.string "PAUL: …You're the one people call\n"
	.string "a CHAMPION here.\p"
	.string "I came from SINNOH for the BATTLE\n"
	.string "FRONTIER. My brother never beat it.\p"
	.string "I will. Show me if your POKéMON\n"
	.string "are worth my time. Battle?$"

HoennSeek_Text_PaulAgain:
	.string "PAUL: You again. I've trained since\n"
	.string "last time. Have you? Battle?$"

HoennSeek_Text_PaulGo:
	.string "PAUL: Don't hold back.$"

HoennSeek_Text_PaulDefeat:
	.string "…Hmph. So that's it.$"

HoennSeek_Text_PaulAfter:
	.string "PAUL: You won. Fine.\p"
	.string "My team wasn't strong enough.\n"
	.string "That won't happen twice.\p"
	.string "Don't come back until next week.\n"
	.string "I'll be stronger. Will you?$"

HoennSeek_Text_PaulNo:
	.string "PAUL: Then you're wasting my time.$"

HoennSeek_Text_PaulWait:
	.string "PAUL: I'm training. We battle\n"
	.string "again next week. Not before.$"

HoennSeek_Text_ReggieFirst:
	.string "REGGIE: Hello! I'm REGGIE. I came\n"
	.string "from SINNOH to learn from the best.\p"
	.string "This DAY-CARE raises POKéMON with\n"
	.string "such patience. I breed them now.\p"
	.string "My little brother PAUL came along.\n"
	.string "He's off at the BATTLE FRONTIER.\p"
	.string "He trains hard. Too hard, really.\n"
	.string "I hope he finds what he's after.$"

HoennSeek_Text_ReggieAgain:
	.string "REGGIE: PAUL only cares about\n"
	.string "how strong a POKéMON is.\p"
	.string "But every POKéMON is strong in its\n"
	.string "own way. He'll see it someday.$"

HoennSeek_Text_ReggieMetPaul:
	.string "REGGIE: You met PAUL? He's not as\n"
	.string "cold as he sounds. Honestly.\p"
	.string "If someone beat him fair and square,\n"
	.string "I think it would do him good.$"

HoennSeek_Text_ReggiePaulBeaten:
	.string "REGGIE: You beat PAUL? He called me\n"
	.string "about it. He sounded… thoughtful.\p"
	.string "He even asked how my POKéMON were.\n"
	.string "Thank you, really. Here.$"

HoennSeek_Text_ReggieKnot:
	.string "REGGIE: A DESTINY KNOT. With it\n"
	.string "held, a parent passes on more of\l"
	.string "its strength to its EGG.\p"
	.string "Raise them with care, okay?$"

HoennSeek_Text_ReggieBagFull:
	.string "REGGIE: Oh, your BAG's full. I'll\n"
	.string "keep it for you here.$"

HoennSeek_Text_ReggieDone:
	.string "REGGIE: PAUL still calls about his\n"
	.string "battles. Now he asks about my\l"
	.string "POKéMON too. That's new!$"

HoennSeek_Text_ZoeyFirst:
	.string "ZOEY: Hey! You know DAWN? She said\n"
	.string "you'd come by.\p"
	.string "I'm ZOEY, a COORDINATOR from\n"
	.string "SNOWPOINT CITY, CANDICE's town.\p"
	.string "DAWN and I have competed since we\n"
	.string "started out. She's tough to beat.\p"
	.string "I'm here to see how HOENN does its\n"
	.string "contests. Keep your chin up!$"

HoennSeek_Text_ZoeyLocked:
	.string "ZOEY: HOENN's contests are wild.\n"
	.string "So many styles!\p"
	.string "Once you've beaten HOENN's\n"
	.string "CHAMPION, let's have a battle.\p"
	.string "A COORDINATOR's moves have to look\n"
	.string "good and win. I'll show you!$"

HoennSeek_Text_ZoeyChallenge:
	.string "ZOEY: You beat WALLACE? He's a\n"
	.string "COORDINATOR's hero, you know.\p"
	.string "Battle me! Style and strength,\n"
	.string "both at once. Ready?$"

HoennSeek_Text_ZoeyDefeat:
	.string "Wow… that was a great battle!$"

HoennSeek_Text_ZoeyWon:
	.string "ZOEY: You and your POKéMON move as\n"
	.string "one. I can see why DAWN likes you.\p"
	.string "Here, take this. It helped me land\n"
	.string "every finishing move.$"

HoennSeek_Text_ZoeyLens:
	.string "ZOEY: A ZOOM LENS sharpens a move's\n"
	.string "aim if it moves after the foe.$"

HoennSeek_Text_ZoeyRematch:
	.string "ZOEY: Even better than last time!\n"
	.string "Same time next week?$"

HoennSeek_Text_ZoeyWait:
	.string "ZOEY: My POKéMON need rest before\n"
	.string "the next contest. Next week, okay?\p"
	.string "Keep your chin up!$"

HoennSeek_Text_ZoeyNo:
	.string "ZOEY: No worries. Come back when\n"
	.string "you're ready!$"

HoennSeek_Text_RileyFirst:
	.string "RILEY: …I felt your aura from the\n"
	.string "foot of the mountain.\p"
	.string "I am RILEY. I train with LUCARIO\n"
	.string "on IRON ISLAND, in SINNOH.\p"
	.string "MT. SILVER's air is thin and\n"
	.string "quiet. Good for listening.\p"
	.string "Let me read your partner.$"

HoennSeek_Text_RileyAura:
	.string "RILEY: {STR_VAR_1}'s aura is\n"
	.string "strongest in its {STR_VAR_2}.$"

HoennSeek_Text_RileyChallenge:
	.string "RILEY: LUCARIO wants to test you.\n"
	.string "Will you battle us?$"

HoennSeek_Text_RileyDefeat:
	.string "Your aura held steady. Well done.$"

HoennSeek_Text_RileyWon:
	.string "RILEY: Your bond with your POKéMON\n"
	.string "is true. LUCARIO feels it too.\p"
	.string "I have an EGG from IRON ISLAND.\n"
	.string "It should be with a TRAINER like you.$"

HoennSeek_Text_RileyEggWaiting:
	.string "RILEY: I still have the EGG for\n"
	.string "you. Do you have room now?$"

HoennSeek_Text_RileyEggGot:
	.string "{PLAYER} received an EGG!$"

HoennSeek_Text_RileyEggAfter:
	.string "RILEY: A RIOLU will hatch from it.\n"
	.string "It will learn to read auras too.$"

HoennSeek_Text_RileyNoRoom:
	.string "RILEY: You have no room for it.\n"
	.string "I will wait here.$"

HoennSeek_Text_RileyRematch:
	.string "RILEY: Stronger again. LUCARIO is\n"
	.string "pleased. Come back next week.$"

HoennSeek_Text_RileyWait:
	.string "RILEY: We battled this week.\n"
	.string "Now we listen to the mountain.$"

HoennSeek_Text_RileyNo:
	.string "RILEY: Then we will wait.$"
