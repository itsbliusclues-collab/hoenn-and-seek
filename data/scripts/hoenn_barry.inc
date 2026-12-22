@ Hoenn & Seek (Dec 21): BARRY and PALMER (hoenn-docs/sinnoh-cameos-plan.md,
@ "BARRY"). src/hoenn_barry.c explains who is out where.
@
@ BARRY, as in PLATINUM and the anime: always running, crashes into you,
@ threatens to fine you, counts down, and can't stop talking about his dad
@ PALMER, SINNOH's TOWER TYCOON. His EMPOLEON is his ace in both.
@
@ Region walk-ups (ROUTE 38, ROUTE 7, ROUTE 102): he runs up when he sees you
@ (sight 4, not a trainerbattle script), battles, and on a win gives you
@ something and runs off. A loss whites out as usual and he stays.
@ The BATTLE TOWER's lobby (finale) and PALMER are visitors 13 and 14
@ (data/scripts/hoenn_visitors.inc's engine; their texts are below).

HoennSeek_EventScript_BarryJohto::
	setvar VAR_0x8004, HOENN_BARRY_JOHTO
	goto HoennSeek_EventScript_BarryRegion

HoennSeek_EventScript_BarryKanto::
	setvar VAR_0x8004, HOENN_BARRY_KANTO
	goto HoennSeek_EventScript_BarryRegion

HoennSeek_EventScript_BarryHoenn::
	setvar VAR_0x8004, HOENN_BARRY_HOENN
	goto HoennSeek_EventScript_BarryRegion

HoennSeek_EventScript_BarryRegion:
	lock
	faceplayer
	playse SE_LEDGE
	applymovement VAR_LAST_TALKED, HoennSeek_Movement_BarryBump
	waitmovement 0
	copyvar VAR_0x8009, VAR_0x8004
	special HoennBarryBufferBadges @ STR_VAR_1: "four" to "eight"
	switch VAR_0x8004
	case HOENN_BARRY_JOHTO, HoennSeek_EventScript_BarryJohtoBattle
	case HOENN_BARRY_KANTO, HoennSeek_EventScript_BarryKantoBattle
	case HOENN_BARRY_HOENN, HoennSeek_EventScript_BarryHoennBattle
	release
	end

HoennSeek_EventScript_BarryJohtoBattle:
	msgbox HoennSeek_Text_BarryJohtoIntro, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_ISABEL_2
	trainerbattle_no_intro TRAINER_ISABEL_2, HoennSeek_Text_BarryJohtoDefeat
	goto HoennSeek_EventScript_BarryAfter

HoennSeek_EventScript_BarryKantoBattle:
	msgbox HoennSeek_Text_BarryKantoIntro, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_ISABEL_3
	trainerbattle_no_intro TRAINER_ISABEL_3, HoennSeek_Text_BarryKantoDefeat
	goto HoennSeek_EventScript_BarryAfter

HoennSeek_EventScript_BarryHoennBattle:
	msgbox HoennSeek_Text_BarryHoennIntro, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_ISABEL_4
	trainerbattle_no_intro TRAINER_ISABEL_4, HoennSeek_Text_BarryHoennDefeat
	goto HoennSeek_EventScript_BarryAfter

@ Won: his gift (no room = he waits for the next win), then he runs off.
HoennSeek_EventScript_BarryAfter:
	copyvar VAR_0x8004, VAR_0x8009
	specialvar VAR_RESULT, HoennBarryRegionWon
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_BarryEnd
	msgbox HoennSeek_Text_BarryWon, MSGBOX_DEFAULT
	giveitem VAR_0x8005, VAR_0x8006
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_BarryBagFull
	copyvar VAR_0x8004, VAR_0x8009
	special HoennBarrySetBeaten
	switch VAR_0x8009
	case HOENN_BARRY_JOHTO, HoennSeek_EventScript_BarryByeJohto
	case HOENN_BARRY_KANTO, HoennSeek_EventScript_BarryByeKanto
	msgbox HoennSeek_Text_BarryByeHoenn, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_BarryRunOff
HoennSeek_EventScript_BarryByeJohto:
	msgbox HoennSeek_Text_BarryByeJohto, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_BarryRunOff
HoennSeek_EventScript_BarryByeKanto:
	msgbox HoennSeek_Text_BarryByeKanto, MSGBOX_DEFAULT
HoennSeek_EventScript_BarryRunOff:
	closemessage
	specialvar VAR_RESULT, HoennJennyLeadLeave
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_BarryWalkOff
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

HoennSeek_EventScript_BarryWalkOff:
	waitmovement VAR_0x8004
	removeobject VAR_0x8004
	release
	end

HoennSeek_EventScript_BarryBagFull:
	msgbox HoennSeek_Text_BarryBagFull, MSGBOX_DEFAULT
HoennSeek_EventScript_BarryEnd:
	release
	end

HoennSeek_Movement_BarryBump:
	lock_facing_direction
	jump_in_place_down
	unlock_facing_direction
	step_end

@ ---------------------------------------------------------------- texts
HoennSeek_Text_BarryJohtoIntro:
	.string "BARRY: Whoa! Watch where you're\n"
	.string "going! I'm gonna fine you for that!\p"
	.string "…Huh? You're the kid with {STR_VAR_1}\n"
	.string "JOHTO BADGES? I heard about you!\p"
	.string "I'm BARRY, from TWINLEAF TOWN in\n"
	.string "SINNOH! I'm on a training trip!\p"
	.string "My dad's PALMER, the TOWER TYCOON!\n"
	.string "So I've gotta be the strongest!\p"
	.string "Battle me! Right now! I'll give you\n"
	.string "ten seconds! Ten, nine, eight…$"

HoennSeek_Text_BarryJohtoDefeat:
	.string "What?! No way! I'm gonna fine\n"
	.string "myself for that one!$"

HoennSeek_Text_BarryKantoIntro:
	.string "BARRY: Ow! You again?! You've gotta\n"
	.string "stop standing where I run!\p"
	.string "You've got {STR_VAR_1} KANTO BADGES?\n"
	.string "Me too! Well, almost. Whatever!\p"
	.string "My PRINPLUP evolved! You're gonna\n"
	.string "see EMPOLEON's power right now!$"

HoennSeek_Text_BarryKantoDefeat:
	.string "Argh! Again?! Okay, okay. You're\n"
	.string "really good. Not as good as Dad!$"

HoennSeek_Text_BarryHoennIntro:
	.string "BARRY: {PLAYER}! I knew it! I ran all\n"
	.string "the way from the harbor!\p"
	.string "HOENN's got so many strong trainers.\n"
	.string "But I'm only here to beat one!\p"
	.string "This time's for real! If I lose,\n"
	.string "I'll fine myself ten million!$"

HoennSeek_Text_BarryHoennDefeat:
	.string "…Ten million. Ugh. I don't even\n"
	.string "have ten million!$"

HoennSeek_Text_BarryWon:
	.string "BARRY: Fine! A deal's a deal.\n"
	.string "Take this! Don't argue!$"

HoennSeek_Text_BarryByeJohto:
	.string "BARRY: Next time I'll be ten times\n"
	.string "stronger! See ya in KANTO!$"

HoennSeek_Text_BarryByeKanto:
	.string "BARRY: Dad says losing means you\n"
	.string "still have room to grow!\p"
	.string "So I'm gonna grow! In HOENN!\n"
	.string "Don't be late!$"

HoennSeek_Text_BarryByeHoenn:
	.string "BARRY: Okay! You beat me in every\n"
	.string "region. So here's the deal!\p"
	.string "I'll be at the BATTLE TOWER. Where\n"
	.string "Dad works! Well, works in SINNOH.\p"
	.string "Meet me there! If you're late,\n"
	.string "I'm fining you!$"

HoennSeek_Text_BarryBagFull:
	.string "BARRY: Your BAG's full?! Come on!\n"
	.string "Next time, then!$"

@ ---------------------------------------------------------------- the finale
@ BATTLE TOWER lobby, every day once all three regions are beaten.
HoennSeek_EventScript_VisitorBarry::
	setvar VAR_0x8004, HOENN_VISITOR_BARRY
	goto HoennSeek_EventScript_VisitorTalk

@ PALMER: the TOWER TYCOON, BARRY's dad. Games: big laugh, warm, "Let's
@ battle!"; he raised BARRY by being away a lot. Anime: proud of BARRY, cheers
@ him on at the LILY OF THE VALLEY CONFERENCE. Here: he came to watch his son.
HoennSeek_EventScript_VisitorPalmer::
	setvar VAR_0x8004, HOENN_VISITOR_PALMER
	goto HoennSeek_EventScript_VisitorTalk

HoennSeek_EventScript_VisitorBattleBarry::
	cleartrainerflag TRAINER_ISABEL_5
	trainerbattle_no_intro TRAINER_ISABEL_5, HoennSeek_Text_VisitorBarryDefeat
	goto HoennSeek_EventScript_VisitorAfterBattle

HoennSeek_EventScript_VisitorBattlePalmer::
	cleartrainerflag TRAINER_LYDIA_5
	trainerbattle_no_intro TRAINER_LYDIA_5, HoennSeek_Text_VisitorPalmerDefeat
	goto HoennSeek_EventScript_VisitorAfterBattle

HoennSeek_Text_VisitorBarryFirst::
	.string "BARRY: You're late! Well, no, I got\n"
	.string "here early. Doesn't matter!\p"
	.string "This is where trainers prove\n"
	.string "themselves. Just like Dad does!$"

HoennSeek_Text_VisitorBarryAgain::
	.string "BARRY: Dad's TOWER in SINNOH is\n"
	.string "way bigger than this one.\p"
	.string "Probably. I've never measured.$"

HoennSeek_Text_VisitorBarryChallenge::
	.string "BARRY: Final battle! For real this\n"
	.string "time! You ready? Ten, nine…$"

HoennSeek_Text_VisitorBarryDefeat:
	.string "Gah! How?! I gave it everything!$"

HoennSeek_Text_VisitorBarryWon::
	.string "BARRY: …Okay. You're the real deal,\n"
	.string "{PLAYER}. I'm not even mad.\p"
	.string "Okay, I'm a little mad. Take this.\n"
	.string "It's what I'd use to win!$"

HoennSeek_Text_VisitorBarryRematch::
	.string "BARRY: Next week I'm winning! Mark\n"
	.string "it down! I'll fine you if you forget!$"

HoennSeek_Text_VisitorBarryDone::
	.string "BARRY: I'm training! Don't talk to\n"
	.string "me! …Okay, you can talk a little.$"

HoennSeek_Text_VisitorBarryNo::
	.string "BARRY: What?! You're scared? Fine!\n"
	.string "I'll wait! But not long!$"

HoennSeek_Text_VisitorPalmerFirst::
	.string "PALMER: Ha ha ha! So you're the one\n"
	.string "who keeps beating my boy!\p"
	.string "I'm PALMER, BARRY's dad. I run the\n"
	.string "BATTLE TOWER back in SINNOH.\p"
	.string "He talks about you nonstop. He's\n"
	.string "never had a rival like you.$"

HoennSeek_Text_VisitorPalmerAgain::
	.string "PALMER: BARRY gets his energy from\n"
	.string "his mom. His stubbornness from me!$"

HoennSeek_Text_VisitorPalmerChallenge::
	.string "PALMER: Now then! The TOWER TYCOON\n"
	.string "wants a battle. What do you say?$"

HoennSeek_Text_VisitorPalmerDefeat:
	.string "Ha ha! Wonderful! No wonder BARRY\n"
	.string "can't stop running after you!$"

HoennSeek_Text_VisitorPalmerWon::
	.string "PALMER: That was a battle worthy of\n"
	.string "the TOWER! Here, take this.\p"
	.string "And keep being BARRY's rival. It's\n"
	.string "the best thing for him.$"

HoennSeek_Text_VisitorPalmerRematch::
	.string "PALMER: Ha ha! Let's do it again\n"
	.string "next week!$"

HoennSeek_Text_VisitorPalmerDone::
	.string "PALMER: That's enough for this\n"
	.string "week. I'm watching my boy train!$"

HoennSeek_Text_VisitorPalmerNo::
	.string "PALMER: Ha ha! Another time, then!$"
