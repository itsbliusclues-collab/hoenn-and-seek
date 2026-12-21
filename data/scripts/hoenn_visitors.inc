@ Hoenn & Seek (Dec 20): the Sinnoh visitors, part S1 (hoenn-docs/sinnoh-cameos-plan.md).
@
@ SINNOH's GYM LEADERS and ELITE FOUR visit on their days off. src/hoenn_visitors.c
@ decides who is out (their days and times of day) and keeps their state; this
@ file holds the talk script, the battles and every line.
@
@ Talk: the first time, their introduction. Before you hold JOHTO's title they
@ only chat. After it, a battle once a week (YES/NO); the first win gives their
@ gift. A loss whites out as usual.
@
@ Characterization follows the games and the anime (the plan has the notes per
@ character). Pairings with local characters are only a place and a mention,
@ unless the two meet in the games, the anime or MASTERS (Aidan, Dec 20).

	.macro visitormsg which:req, type=MSGBOX_DEFAULT
	callnative HoennSeek_VisitorText
	.byte \which
	callstd \type
	.endm

@ ---------------------------------------------------------------- entries
HoennSeek_EventScript_VisitorMaylene::
	setvar VAR_0x8004, HOENN_VISITOR_MAYLENE
	goto HoennSeek_EventScript_VisitorTalk

HoennSeek_EventScript_VisitorWake::
	setvar VAR_0x8004, HOENN_VISITOR_WAKE
	goto HoennSeek_EventScript_VisitorTalk

HoennSeek_EventScript_VisitorFantina::
	setvar VAR_0x8004, HOENN_VISITOR_FANTINA
	goto HoennSeek_EventScript_VisitorTalk

HoennSeek_EventScript_VisitorCandice::
	setvar VAR_0x8004, HOENN_VISITOR_CANDICE
	goto HoennSeek_EventScript_VisitorTalk

HoennSeek_EventScript_VisitorAaron::
	setvar VAR_0x8004, HOENN_VISITOR_AARON
	goto HoennSeek_EventScript_VisitorTalk

@ Their partner Pokémon: the same as a trainer follower's talk, under its own
@ label (gen_hoenn_followers.py removes every object running that one).
HoennSeek_EventScript_VisitorMon::
	lock
	faceplayer
	special HoennOWMonCry
	callnative HoennSeek_MonTalkText
	callstd MSGBOX_DEFAULT
	call HoennSeek_EventScript_MonTalkNarration
	waitmoncry
	release
	end

@ ---------------------------------------------------------------- talk
HoennSeek_EventScript_VisitorTalk::
	lock
	faceplayer
	specialvar VAR_RESULT, HoennVisitorTalkState
	goto_if_eq VAR_RESULT, HOENN_VISITOR_TALK_FIRST, HoennSeek_EventScript_VisitorFirst
	goto_if_eq VAR_RESULT, HOENN_VISITOR_TALK_AGAIN, HoennSeek_EventScript_VisitorAgain
	goto_if_eq VAR_RESULT, HOENN_VISITOR_TALK_DONE, HoennSeek_EventScript_VisitorDone
	goto HoennSeek_EventScript_VisitorChallenge

@ After the introduction, a JOHTO CHAMPION gets the challenge straight away.
HoennSeek_EventScript_VisitorFirst::
	visitormsg HOENN_VISITOR_TEXT_FIRST
	goto_if_set FLAG_SYS_GAME_CLEAR, HoennSeek_EventScript_VisitorChallenge
	release
	end

HoennSeek_EventScript_VisitorAgain::
	visitormsg HOENN_VISITOR_TEXT_AGAIN
	release
	end

HoennSeek_EventScript_VisitorDone::
	visitormsg HOENN_VISITOR_TEXT_DONE
	release
	end

HoennSeek_EventScript_VisitorChallenge::
	visitormsg HOENN_VISITOR_TEXT_CHALLENGE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_VisitorNo
	closemessage
	switch VAR_0x8004
	case HOENN_VISITOR_MAYLENE, HoennSeek_EventScript_VisitorBattleMaylene
	case HOENN_VISITOR_WAKE, HoennSeek_EventScript_VisitorBattleWake
	case HOENN_VISITOR_FANTINA, HoennSeek_EventScript_VisitorBattleFantina
	case HOENN_VISITOR_CANDICE, HoennSeek_EventScript_VisitorBattleCandice
	case HOENN_VISITOR_AARON, HoennSeek_EventScript_VisitorBattleAaron
	release
	end

HoennSeek_EventScript_VisitorNo::
	visitormsg HOENN_VISITOR_TEXT_NO
	release
	end

@ trainerbattle takes a constant, so one stub per visitor.
HoennSeek_EventScript_VisitorBattleMaylene::
	cleartrainerflag TRAINER_GABRIELLE_2
	trainerbattle_no_intro TRAINER_GABRIELLE_2, HoennSeek_Text_VisitorMayleneDefeat
	goto HoennSeek_EventScript_VisitorAfterBattle

HoennSeek_EventScript_VisitorBattleWake::
	cleartrainerflag TRAINER_GABRIELLE_3
	trainerbattle_no_intro TRAINER_GABRIELLE_3, HoennSeek_Text_VisitorWakeDefeat
	goto HoennSeek_EventScript_VisitorAfterBattle

HoennSeek_EventScript_VisitorBattleFantina::
	cleartrainerflag TRAINER_GABRIELLE_4
	trainerbattle_no_intro TRAINER_GABRIELLE_4, HoennSeek_Text_VisitorFantinaDefeat
	goto HoennSeek_EventScript_VisitorAfterBattle

HoennSeek_EventScript_VisitorBattleCandice::
	cleartrainerflag TRAINER_GABRIELLE_5
	trainerbattle_no_intro TRAINER_GABRIELLE_5, HoennSeek_Text_VisitorCandiceDefeat
	goto HoennSeek_EventScript_VisitorAfterBattle

HoennSeek_EventScript_VisitorBattleAaron::
	cleartrainerflag TRAINER_THALIA_2
	trainerbattle_no_intro TRAINER_THALIA_2, HoennSeek_Text_VisitorAaronDefeat
	goto HoennSeek_EventScript_VisitorAfterBattle

HoennSeek_EventScript_VisitorAfterBattle::
	specialvar VAR_RESULT, HoennVisitorBattleEnded
	goto_if_eq VAR_RESULT, 2, HoennSeek_EventScript_VisitorFirstWin
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_VisitorEnd
	visitormsg HOENN_VISITOR_TEXT_REMATCH
HoennSeek_EventScript_VisitorEnd::
	release
	end

@ The gift comes once. With no room for it, it waits for next week's win.
HoennSeek_EventScript_VisitorFirstWin::
	visitormsg HOENN_VISITOR_TEXT_WON
	giveitem VAR_0x8005
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_VisitorBagFull
	special HoennVisitorSetBeaten
	release
	end

HoennSeek_EventScript_VisitorBagFull::
	msgbox HoennSeek_Text_VisitorBagFull, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_VisitorBagFull:
	.string "Your BAG is too full for the gift.\n"
	.string "Win again next week to get it.$"

@ ---------------------------------------------------------------- MAYLENE
@ VEILSTONE's LEADER. Games: barefoot, earnest, trains with LUCARIO at dawn.
@ Anime: lost her confidence after a defeat and won it back with DAWN's help.
@ Here: she came to CIANWOOD for CHUCK's waterfall training (no shared scene:
@ the two never meet in the games or the anime).
HoennSeek_Text_VisitorMayleneFirst::
	.string "MAYLENE: Oh! Hello! I didn't hear\n"
	.string "you come up. I'm MAYLENE.\p"
	.string "I'm the GYM LEADER of VEILSTONE\n"
	.string "CITY, in SINNOH.\p"
	.string "I heard CIANWOOD's GYM LEADER trains\n"
	.string "under a waterfall every day.\p"
	.string "So LUCARIO and I came to see if we\n"
	.string "could keep up.\p"
	.string "…Barefoot on these rocks is harder\n"
	.string "than it looks!$"

HoennSeek_Text_VisitorMayleneAgain::
	.string "MAYLENE: LUCARIO can read people's\n"
	.string "aura. It says yours is strong.\p"
	.string "I used to doubt myself a lot.\n"
	.string "Losing once made me want to quit.\p"
	.string "A friend reminded me why I started.\n"
	.string "So now I just keep training!$"

HoennSeek_Text_VisitorMayleneChallenge::
	.string "MAYLENE: You're JOHTO's CHAMPION?\n"
	.string "LUCARIO's been staring at you.\p"
	.string "Will you have a match with us?\n"
	.string "I want to see how far I've come!$"

HoennSeek_Text_VisitorMayleneDefeat:
	.string "I… lost. But I don't feel like\n"
	.string "quitting this time!$"

HoennSeek_Text_VisitorMayleneWon::
	.string "MAYLENE: Thank you! A loss like that\n"
	.string "shows me what to work on.\p"
	.string "Please take this. It kept me in\n"
	.string "plenty of matches I should've lost.$"

HoennSeek_Text_VisitorMayleneRematch::
	.string "MAYLENE: Every match with you\n"
	.string "teaches me something new.\p"
	.string "LUCARIO and I will be back next\n"
	.string "week, stronger!$"

HoennSeek_Text_VisitorMayleneDone::
	.string "MAYLENE: LUCARIO and I are still\n"
	.string "going over our last match.\p"
	.string "Let's have another one next week!$"

HoennSeek_Text_VisitorMayleneNo::
	.string "MAYLENE: Okay! I'll keep training\n"
	.string "until you're ready.$"

@ ---------------------------------------------------------------- CRASHER WAKE
@ PASTORIA's LEADER. Games and anime: a loud masked wrestler who announces
@ himself, all heart, a fair judge at PASTORIA's CROAGUNK festival.
@ Here: he came to see the lake where the red GYARADOS appeared.
HoennSeek_Text_VisitorWakeFirst::
	.string "WAKE: WAHAHAHA! Who goes there?\n"
	.string "A fellow fan of the water?\p"
	.string "The masked master of the waves!\n"
	.string "The pride of PASTORIA!\p"
	.string "It's CRASHER WAKE!\p"
	.string "I heard a red GYARADOS once rose\n"
	.string "from this very lake!\p"
	.string "FLOATZEL and I had to see it with\n"
	.string "our own eyes!$"

HoennSeek_Text_VisitorWakeAgain::
	.string "WAKE: This lake has spirit!\n"
	.string "Like a crowd before a big match!\p"
	.string "Back home I wrestle in the ring\n"
	.string "when I'm not running my GYM.\p"
	.string "A battle and a bout are the same!\n"
	.string "Give it all, then shake hands!$"

HoennSeek_Text_VisitorWakeChallenge::
	.string "WAKE: JOHTO's CHAMPION!\n"
	.string "In the flesh!\p"
	.string "How about a match, CHAMPION?\n"
	.string "FLOATZEL's raring to go!$"

HoennSeek_Text_VisitorWakeDefeat:
	.string "WAHAHA! You crashed right\n"
	.string "through my waves!$"

HoennSeek_Text_VisitorWakeWon::
	.string "WAKE: What a bout! The crowd would\n"
	.string "be on its feet!\p"
	.string "Here, a prize for the winner!\n"
	.string "It's for hitting with everything!$"

HoennSeek_Text_VisitorWakeRematch::
	.string "WAKE: WAHAHA! Another great bout!\p"
	.string "FLOATZEL and I'll be back for a\n"
	.string "rematch next week!$"

HoennSeek_Text_VisitorWakeDone::
	.string "WAKE: FLOATZEL's still catching its\n"
	.string "breath! Come back next week!$"

HoennSeek_Text_VisitorWakeNo::
	.string "WAKE: No? Then I'll keep watching\n"
	.string "for that red GYARADOS! WAHAHA!$"

@ ---------------------------------------------------------------- FANTINA
@ HEARTHOME's LEADER. Games and anime: a grand, theatrical lady with a French
@ accent who mixes up her words, a top Contest star who loves to dance.
@ Here: she came to ECRUTEAK's theater to see the KIMONO GIRLS dance.
HoennSeek_Text_VisitorFantinaFirst::
	.string "FANTINA: Ah, bonsoir! You also\n"
	.string "come to see the dancing, oui?\p"
	.string "I am FANTINA, of HEARTHOME CITY.\n"
	.string "The GYM LEADER, and a dancer!\p"
	.string "The KIMONO GIRLS, they dance like\n"
	.string "the leaves fall. So… how you say…\p"
	.string "So graceful! MISMAGIUS and I watch\n"
	.string "every evening we can.$"

HoennSeek_Text_VisitorFantinaAgain::
	.string "FANTINA: In SINNOH, I make the\n"
	.string "CONTESTS. The dancing, the show!\p"
	.string "A battle is also a dance, non?\p"
	.string "Your POKéMON must move beautiful,\n"
	.string "or it is only… how you say… fight!$"

HoennSeek_Text_VisitorFantinaChallenge::
	.string "FANTINA: You are the CHAMPION of\n"
	.string "JOHTO! Magnifique!\p"
	.string "Would you dance with me and my\n"
	.string "GHOST POKéMON? A battle, I mean!$"

HoennSeek_Text_VisitorFantinaDefeat:
	.string "Non! You are so strong!\n"
	.string "Very, very strong!$"

HoennSeek_Text_VisitorFantinaWon::
	.string "FANTINA: Bravo! Bravo! You dance\n"
	.string "the battle very well!\p"
	.string "Please, take this. It makes a\n"
	.string "GHOST POKéMON grow, the dark stone.$"

HoennSeek_Text_VisitorFantinaRematch::
	.string "FANTINA: Ah, again you win! I must\n"
	.string "practice my steps more!\p"
	.string "Next week, we dance again, oui?$"

HoennSeek_Text_VisitorFantinaDone::
	.string "FANTINA: Tonight I watch the\n"
	.string "dancing. Next week, we battle!$"

HoennSeek_Text_VisitorFantinaNo::
	.string "FANTINA: Non? Then we watch the\n"
	.string "KIMONO GIRLS together, oui?$"

@ ---------------------------------------------------------------- CANDICE
@ SNOWPOINT's LEADER. Games and anime: a bubbly student who's all about
@ "focus" ("kiai" in Japanese), fashion and snow; she treats every match
@ like practice for being the best.
@ Here: she stops in MAHOGANY on the way to the ICE PATH.
HoennSeek_Text_VisitorCandiceFirst::
	.string "CANDICE: Hi hi! You're not from\n"
	.string "around here either, are you?\p"
	.string "I'm CANDICE! GYM LEADER of SNOWPOINT\n"
	.string "CITY, way up north in SINNOH!\p"
	.string "Everyone says the ICE PATH is the\n"
	.string "coldest place in JOHTO.\p"
	.string "So FROSLASS and I are going to\n"
	.string "train there! With focus!$"

HoennSeek_Text_VisitorCandiceAgain::
	.string "CANDICE: My secret? Focus!\p"
	.string "When it snows, you focus. When you\n"
	.string "battle, you focus. When you shop…\p"
	.string "…Okay, I lose focus when I shop.\n"
	.string "MAHOGANY's souvenirs are so cute!$"

HoennSeek_Text_VisitorCandiceChallenge::
	.string "CANDICE: Wait, you're JOHTO's\n"
	.string "CHAMPION? No way! So cool!\p"
	.string "Let's battle! Me and my ICE\n"
	.string "POKéMON, focused to the max!$"

HoennSeek_Text_VisitorCandiceDefeat:
	.string "Wow! Now that's what\n"
	.string "I call real focus!$"

HoennSeek_Text_VisitorCandiceWon::
	.string "CANDICE: You really focused! I can\n"
	.string "learn a lot from you.\p"
	.string "Here! This rock makes a hailstorm\n"
	.string "last longer. Super useful!$"

HoennSeek_Text_VisitorCandiceRematch::
	.string "CANDICE: Argh, so close! I'll\n"
	.string "train twice as hard in the ICE PATH!\p"
	.string "Rematch next week, okay?$"

HoennSeek_Text_VisitorCandiceDone::
	.string "CANDICE: FROSLASS is resting after\n"
	.string "our match. Next week, okay?$"

HoennSeek_Text_VisitorCandiceNo::
	.string "CANDICE: That's okay! I'll be\n"
	.string "here, focusing!$"

@ ---------------------------------------------------------------- AARON
@ SINNOH's ELITE FOUR, BUG type. Games: young, proud of how beautiful and
@ strong BUG POKéMON are, wants to be CHAMPION; the anime gives him a quieter,
@ kinder side with his young fans.
@ Here: he comes for the Bug-Catching Contest days.
HoennSeek_Text_VisitorAaronFirst::
	.string "AARON: Hm? You came to see the\n"
	.string "Bug-Catching Contest too?\p"
	.string "I'm AARON. ELITE FOUR of the\n"
	.string "SINNOH POKéMON LEAGUE.\p"
	.string "They say JOHTO has the best\n"
	.string "BUG POKéMON contest anywhere.\p"
	.string "I had to see how beautiful the\n"
	.string "bugs here are.$"

HoennSeek_Text_VisitorAaronAgain::
	.string "AARON: People call BUG POKéMON\n"
	.string "weak. They're wrong.\p"
	.string "They grow, they change, they get\n"
	.string "stronger than anyone expects.\p"
	.string "Just like a trainer should.$"

HoennSeek_Text_VisitorAaronChallenge::
	.string "AARON: You're JOHTO's CHAMPION.\n"
	.string "I'll be one too someday.\p"
	.string "Will you battle me? I'll show you\n"
	.string "what BUG POKéMON can do.$"

HoennSeek_Text_VisitorAaronDefeat:
	.string "I see… You're strong. But I'm\n"
	.string "not giving up!$"

HoennSeek_Text_VisitorAaronWon::
	.string "AARON: My bugs and I lost, but that\n"
	.string "was a beautiful battle.\p"
	.string "Take this. It's hard to hit\n"
	.string "something that sparkles.$"

HoennSeek_Text_VisitorAaronRematch::
	.string "AARON: Again… I'll keep growing,\n"
	.string "like a bug that changes its shape.\p"
	.string "Next week, I'll beat you.$"

HoennSeek_Text_VisitorAaronDone::
	.string "AARON: DRAPION and I are watching\n"
	.string "the contest. Let's battle next week.$"

HoennSeek_Text_VisitorAaronNo::
	.string "AARON: Fine. I'll watch the\n"
	.string "contest a little longer.$"
