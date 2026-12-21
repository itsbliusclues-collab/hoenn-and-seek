@ Hoenn & Seek (Dec 20): the Sinnoh visitors, part S1 (hoenn-docs/sinnoh-cameos-plan.md).
@
@ SINNOH's GYM LEADERS and ELITE FOUR visit on their days off. src/hoenn_visitors.c
@ decides who is out (their days and times of day) and keeps their state; this
@ file holds the talk script, the battles and every line.
@
@ Talk: the first time, their introduction. Before you hold the title of the
@ region they visit (JOHTO's, KANTO's or HOENN's CHAMPION) they only chat. After
@ it, a battle once a week (YES/NO); the first win gives their gift. A loss
@ whites out as usual. Part S2: once you've beaten them and hold the VS. SEEKER,
@ they take one more battle a day after the week's (HOENN_VISITOR_TALK_SEEKER).
@ Local leaders mention them once after their own after-battle line
@ (HoennSeek_EventScript_VisitorMention<Name>).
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

HoennSeek_EventScript_VisitorRoark::
	setvar VAR_0x8004, HOENN_VISITOR_ROARK
	goto HoennSeek_EventScript_VisitorTalk

HoennSeek_EventScript_VisitorGardenia::
	setvar VAR_0x8004, HOENN_VISITOR_GARDENIA
	goto HoennSeek_EventScript_VisitorTalk

HoennSeek_EventScript_VisitorLucian::
	setvar VAR_0x8004, HOENN_VISITOR_LUCIAN
	goto HoennSeek_EventScript_VisitorTalk

HoennSeek_EventScript_VisitorByron::
	setvar VAR_0x8004, HOENN_VISITOR_BYRON
	goto HoennSeek_EventScript_VisitorTalk

HoennSeek_EventScript_VisitorBertha::
	setvar VAR_0x8004, HOENN_VISITOR_BERTHA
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
	goto_if_eq VAR_RESULT, HOENN_VISITOR_TALK_SEEKER, HoennSeek_EventScript_VisitorSeeker
	goto HoennSeek_EventScript_VisitorChallenge

@ After the introduction, a CHAMPION of the region they visit gets the
@ challenge straight away (the state is asked again: FIRST has set "met").
HoennSeek_EventScript_VisitorFirst::
	visitormsg HOENN_VISITOR_TEXT_FIRST
	specialvar VAR_RESULT, HoennVisitorTalkState
	goto_if_eq VAR_RESULT, HOENN_VISITOR_TALK_CHALLENGE, HoennSeek_EventScript_VisitorChallenge
	release
	end

@ Already battled this week, but the VS. SEEKER says they're up for another.
HoennSeek_EventScript_VisitorSeeker::
	msgbox HoennSeek_Text_VisitorSeeker, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_VisitorChallenge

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
	case HOENN_VISITOR_ROARK, HoennSeek_EventScript_VisitorBattleRoark
	case HOENN_VISITOR_GARDENIA, HoennSeek_EventScript_VisitorBattleGardenia
	case HOENN_VISITOR_LUCIAN, HoennSeek_EventScript_VisitorBattleLucian
	case HOENN_VISITOR_BYRON, HoennSeek_EventScript_VisitorBattleByron
	case HOENN_VISITOR_BERTHA, HoennSeek_EventScript_VisitorBattleBertha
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

HoennSeek_EventScript_VisitorBattleRoark::
	cleartrainerflag TRAINER_THALIA_3
	trainerbattle_no_intro TRAINER_THALIA_3, HoennSeek_Text_VisitorRoarkDefeat
	goto HoennSeek_EventScript_VisitorAfterBattle

HoennSeek_EventScript_VisitorBattleGardenia::
	cleartrainerflag TRAINER_THALIA_4
	trainerbattle_no_intro TRAINER_THALIA_4, HoennSeek_Text_VisitorGardeniaDefeat
	goto HoennSeek_EventScript_VisitorAfterBattle

HoennSeek_EventScript_VisitorBattleLucian::
	cleartrainerflag TRAINER_THALIA_5
	trainerbattle_no_intro TRAINER_THALIA_5, HoennSeek_Text_VisitorLucianDefeat
	goto HoennSeek_EventScript_VisitorAfterBattle

HoennSeek_EventScript_VisitorBattleByron::
	cleartrainerflag TRAINER_KATELYN_2
	trainerbattle_no_intro TRAINER_KATELYN_2, HoennSeek_Text_VisitorByronDefeat
	goto HoennSeek_EventScript_VisitorAfterBattle

HoennSeek_EventScript_VisitorBattleBertha::
	cleartrainerflag TRAINER_KATELYN_3
	trainerbattle_no_intro TRAINER_KATELYN_3, HoennSeek_Text_VisitorBerthaDefeat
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

HoennSeek_Text_VisitorSeeker:
	.string "Your VS. SEEKER buzzed. They look\n"
	.string "ready for another battle today!$"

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

@ ---------------------------------------------------------------- ROARK
@ OREBURGH's LEADER, ROCK type, BYRON's son. Games: a young miner in a hard
@ hat who loves fossils and revives them at OREBURGH's museum; RAMPARDOS is
@ his pride. Anime: calm and confident, he gave ASH his first SINNOH loss; he
@ and BROCK (then travelling with ASH) talk rock types.
@ Here: weekends at the PEWTER MUSEUM's fossils, where BROCK spends his
@ weekends too (a shared place: they meet in the DP anime).
HoennSeek_Text_VisitorRoarkFirst::
	.string "ROARK: Oh, hey. Didn't see you\n"
	.string "there. I was looking at this fossil.\p"
	.string "I'm ROARK, the GYM LEADER of\n"
	.string "OREBURGH CITY, in SINNOH.\p"
	.string "Back home I work in the coal mine.\n"
	.string "We dig up fossils all the time.\p"
	.string "PEWTER's museum has some I've only\n"
	.string "read about. I had to see them!$"

HoennSeek_Text_VisitorRoarkAgain::
	.string "ROARK: BROCK and I talk ROCK\n"
	.string "POKéMON for hours when he's here.\p"
	.string "My dad says I spend too long\n"
	.string "underground. He's one to talk.\p"
	.string "He's a GYM LEADER too. STEEL type.\n"
	.string "We don't agree on much!$"

HoennSeek_Text_VisitorRoarkChallenge::
	.string "ROARK: You're KANTO's CHAMPION?\n"
	.string "Then I want to test my team.\p"
	.string "RAMPARDOS came out of a fossil\n"
	.string "like these. Want to see it battle?$"

HoennSeek_Text_VisitorRoarkDefeat:
	.string "Solid. Like bedrock.\n"
	.string "I've got some digging to do.$"

HoennSeek_Text_VisitorRoarkWon::
	.string "ROARK: Ha… You hit my weak spots\n"
	.string "every time.\p"
	.string "Take this. A POKéMON holding it\n"
	.string "gets stronger when you do that!$"

HoennSeek_Text_VisitorRoarkRematch::
	.string "ROARK: Beaten again. I'll dig\n"
	.string "deeper into my training.\p"
	.string "Next weekend, okay?$"

HoennSeek_Text_VisitorRoarkDone::
	.string "ROARK: RAMPARDOS needs a rest.\n"
	.string "Let's battle next weekend.$"

HoennSeek_Text_VisitorRoarkNo::
	.string "ROARK: No problem. These fossils\n"
	.string "aren't going anywhere.$"

@ ---------------------------------------------------------------- GARDENIA
@ ETERNA's LEADER, GRASS type. Games: cheerful and full of energy, loves
@ every plant, and is terrified of ghosts (the Old Chateau). Anime: lively,
@ a big fan of TURTWIG, she beat ASH the first time.
@ Here: outside CELADON's GYM, hoping ERIKA will show her the garden (no
@ shared scene: they never meet in the games or the anime).
HoennSeek_Text_VisitorGardeniaFirst::
	.string "GARDENIA: Hiya! Isn't CELADON just\n"
	.string "the greenest city ever?\p"
	.string "I'm GARDENIA! I run the GYM in\n"
	.string "ETERNA CITY, in SINNOH.\p"
	.string "Everyone says the GYM LEADER here\n"
	.string "grows the best flowers in KANTO.\p"
	.string "I'm waiting to ask if I can see\n"
	.string "her garden. Fingers crossed!$"

HoennSeek_Text_VisitorGardeniaAgain::
	.string "GARDENIA: I wanted to see LAVENDER\n"
	.string "TOWN too. Then I heard about the…\p"
	.string "The… the TOWER. Full of GHOST\n"
	.string "POKéMON. No thanks!\p"
	.string "ROSERADE and I will stay right\n"
	.string "here with the flowers!$"

HoennSeek_Text_VisitorGardeniaChallenge::
	.string "GARDENIA: You're KANTO's CHAMPION?\n"
	.string "Ooh, let's battle!\p"
	.string "My GRASS POKéMON are blooming\n"
	.string "today! Ready?$"

HoennSeek_Text_VisitorGardeniaDefeat:
	.string "Aww, my flowers wilted…\n"
	.string "You're really good!$"

HoennSeek_Text_VisitorGardeniaWon::
	.string "GARDENIA: That was so fun! Here,\n"
	.string "take this!\p"
	.string "It helps draining moves soak up\n"
	.string "more. Plants love deep roots!$"

HoennSeek_Text_VisitorGardeniaRematch::
	.string "GARDENIA: You win again! I'll grow\n"
	.string "my team even more next week!$"

HoennSeek_Text_VisitorGardeniaDone::
	.string "GARDENIA: My POKéMON are soaking up\n"
	.string "the sun. Next week, okay?$"

HoennSeek_Text_VisitorGardeniaNo::
	.string "GARDENIA: Okay! I'll keep sniffing\n"
	.string "the flowers!$"

@ ---------------------------------------------------------------- LUCIAN
@ SINNOH's ELITE FOUR, PSYCHIC type. Games: calm and polite, always reading,
@ he closes his book to battle; BRONZONG is his ace. Anime: the same quiet
@ reader in his few scenes.
@ Here: he reads on SAFFRON's south street in the evening; SABRINA saw him coming
@ (a mention line only: they never meet in the games or the anime).
HoennSeek_Text_VisitorLucianFirst::
	.string "LUCIAN: …Ah. Excuse me. I was\n"
	.string "reaching a good chapter.\p"
	.string "I am LUCIAN, of SINNOH's ELITE\n"
	.string "FOUR. I use PSYCHIC POKéMON.\p"
	.string "SAFFRON has a fine reputation for\n"
	.string "psychic studies.\p"
	.string "I came to read what they've\n"
	.string "written, in the quiet of evening.$"

HoennSeek_Text_VisitorLucianAgain::
	.string "LUCIAN: A book and a battle are\n"
	.string "much alike.\p"
	.string "You must read the other side\n"
	.string "before you can turn the page.\p"
	.string "…Forgive me. I've been reading\n"
	.string "too long, I think.$"

HoennSeek_Text_VisitorLucianChallenge::
	.string "LUCIAN: You are KANTO's CHAMPION.\n"
	.string "I can tell by your calm.\p"
	.string "Shall I close my book\n"
	.string "for a battle?$"

HoennSeek_Text_VisitorLucianDefeat:
	.string "Splendid. I did not see\n"
	.string "that ending coming.$"

HoennSeek_Text_VisitorLucianWon::
	.string "LUCIAN: A fine battle. Please\n"
	.string "accept these.\p"
	.string "Reading glasses, of a sort. They\n"
	.string "sharpen special moves.$"

HoennSeek_Text_VisitorLucianRematch::
	.string "LUCIAN: Another loss. I will study\n"
	.string "it closely. Until next week.$"

HoennSeek_Text_VisitorLucianDone::
	.string "LUCIAN: I'll finish this chapter\n"
	.string "first. Next week, perhaps.$"

HoennSeek_Text_VisitorLucianNo::
	.string "LUCIAN: Of course.\n"
	.string "I'll keep reading.$"

@ ---------------------------------------------------------------- BYRON
@ CANALAVE's LEADER, STEEL type, ROARK's father. Games: a big, loud man with
@ a booming "BWAHAHA!", who lives to dig on IRON ISLAND. Anime: just as loud,
@ proud of his son, and keen to beat ROARK's ROCK with STEEL.
@ Here: in RUSTBORO to see DEVON's steelworks; he brags about ROARK.
HoennSeek_Text_VisitorByronFirst::
	.string "BYRON: BWAHAHA! A young trainer!\n"
	.string "Good, good!\p"
	.string "I'm BYRON! GYM LEADER of CANALAVE\n"
	.string "CITY, in SINNOH!\p"
	.string "I came to see this DEVON company's\n"
	.string "steel! They say it's the best!\p"
	.string "BASTIODON and I will be the judges\n"
	.string "of that! BWAHAHA!$"

HoennSeek_Text_VisitorByronAgain::
	.string "BYRON: My son ROARK is a GYM\n"
	.string "LEADER too! ROCK type!\p"
	.string "He says ROCK is tougher than STEEL.\n"
	.string "Ha! The boy's got spirit!\p"
	.string "Don't tell him I said that.\n"
	.string "BWAHAHA! BWAHAHA!$"

HoennSeek_Text_VisitorByronChallenge::
	.string "BYRON: HOENN's CHAMPION?\n"
	.string "BWAHAHA! Even better!\p"
	.string "Let's see if your team is made of\n"
	.string "steel, like mine! Battle?$"

HoennSeek_Text_VisitorByronDefeat:
	.string "BWAHAHA! You cracked my\n"
	.string "steel! Splendid!$"

HoennSeek_Text_VisitorByronWon::
	.string "BYRON: What a battle! Here, have\n"
	.string "this! A vest as tough as steel!\p"
	.string "It shrugs off special moves.\n"
	.string "But no tricks while wearing it!$"

HoennSeek_Text_VisitorByronRematch::
	.string "BYRON: BWAHAHA! Again! I'll hammer\n"
	.string "my team harder! Next week!$"

HoennSeek_Text_VisitorByronDone::
	.string "BYRON: BASTIODON needs a polish.\n"
	.string "Next week! BWAHAHA!$"

HoennSeek_Text_VisitorByronNo::
	.string "BYRON: No? BWAHAHA! Then I'll go\n"
	.string "look at more steel!$"

@ ---------------------------------------------------------------- BERTHA
@ SINNOH's ELITE FOUR, GROUND type. Games: a warm grandmother who calls you
@ "child", laughs "Ahahaha" and is a fierce battler; HIPPOWDON is her ace.
@ Anime: the same kind lady.
@ Here: she soaks in LAVARIDGE's hot springs and buries HIPPOWDON in the
@ hot sand (FLANNERY mentions her; they never meet in the games or anime).
HoennSeek_Text_VisitorBerthaFirst::
	.string "BERTHA: Well, hello there, child.\n"
	.string "Come for the hot springs too?\p"
	.string "I'm BERTHA. One of SINNOH's ELITE\n"
	.string "FOUR. GROUND POKéMON.\p"
	.string "My old bones love this town's\n"
	.string "springs. Ahahaha!\p"
	.string "And HIPPOWDON loves a bath in the\n"
	.string "hot sand. Look at it smile.$"

HoennSeek_Text_VisitorBerthaAgain::
	.string "BERTHA: The young GYM LEADER here\n"
	.string "is a firecracker, isn't she?\p"
	.string "Reminds me of myself at her\n"
	.string "age. Ahahaha!\p"
	.string "Take it easy now and then, child.\n"
	.string "Even a volcano rests.$"

HoennSeek_Text_VisitorBerthaChallenge::
	.string "BERTHA: HOENN's CHAMPION, are you?\n"
	.string "My, my.\p"
	.string "Would you humor an old woman with\n"
	.string "a battle? I don't go easy!$"

HoennSeek_Text_VisitorBerthaDefeat:
	.string "Ahahaha! Well done,\n"
	.string "child! Well done!$"

HoennSeek_Text_VisitorBerthaWon::
	.string "BERTHA: You've made an old woman\n"
	.string "very happy. Here, take this.\p"
	.string "Something to snack on in a long\n"
	.string "battle. Keeps you going.$"

HoennSeek_Text_VisitorBerthaRematch::
	.string "BERTHA: Ahahaha! Beaten again!\n"
	.string "Come see me next week, child.$"

HoennSeek_Text_VisitorBerthaDone::
	.string "BERTHA: HIPPOWDON's napping in the\n"
	.string "sand. Next week, child.$"

HoennSeek_Text_VisitorBerthaNo::
	.string "BERTHA: That's fine, child. I'll\n"
	.string "be soaking right here.$"

@ ---------------------------------------------------------------- mentions
@ Each local leader mentions the visitor once, after their own after-battle
@ line in their GYM (a call next to their LeaderWhere call). Only once you've
@ met the visitor nothing more is said; before that the line points to them.
	.macro visitormention name:req, flag:req, met:req
	.global HoennSeek_EventScript_VisitorMention\name
HoennSeek_EventScript_VisitorMention\name\():
	goto_if_set \flag, HoennSeek_EventScript_VisitorMentionEnd
	goto_if_set \met, HoennSeek_EventScript_VisitorMentionEnd
	msgbox HoennSeek_Text_VisitorMention\name\(), MSGBOX_DEFAULT
	setflag \flag
	return
	.endm

	visitormention Maylene, FLAG_HOENN_MENTIONED_VISITOR_MAYLENE, FLAG_HOENN_MET_VISITOR_MAYLENE
	visitormention Fantina, FLAG_HOENN_MENTIONED_VISITOR_FANTINA, FLAG_HOENN_MET_VISITOR_FANTINA
	visitormention Candice, FLAG_HOENN_MENTIONED_VISITOR_CANDICE, FLAG_HOENN_MET_VISITOR_CANDICE
	visitormention Aaron, FLAG_HOENN_MENTIONED_VISITOR_AARON, FLAG_HOENN_MET_VISITOR_AARON
	visitormention Roark, FLAG_HOENN_MENTIONED_VISITOR_ROARK, FLAG_HOENN_MET_VISITOR_ROARK
	visitormention Gardenia, FLAG_HOENN_MENTIONED_VISITOR_GARDENIA, FLAG_HOENN_MET_VISITOR_GARDENIA
	visitormention Lucian, FLAG_HOENN_MENTIONED_VISITOR_LUCIAN, FLAG_HOENN_MET_VISITOR_LUCIAN
	visitormention Byron, FLAG_HOENN_MENTIONED_VISITOR_BYRON, FLAG_HOENN_MET_VISITOR_BYRON
	visitormention Bertha, FLAG_HOENN_MENTIONED_VISITOR_BERTHA, FLAG_HOENN_MET_VISITOR_BERTHA

HoennSeek_EventScript_VisitorMentionEnd::
	return

HoennSeek_Text_VisitorMentionMaylene:
	.string "CHUCK: Oh, and a girl from SINNOH\n"
	.string "has been training by the sea!\p"
	.string "MAYLENE, with a LUCARIO. Barefoot!\n"
	.string "Some mornings. Go see her!$"

HoennSeek_Text_VisitorMentionFantina:
	.string "MORTY: A LEADER from SINNOH has been\n"
	.string "watching the dancers here.\p"
	.string "FANTINA. She uses GHOSTS, like me.\n"
	.string "Some evenings, at the dance\l"
	.string "teacher's house.$"

HoennSeek_Text_VisitorMentionCandice:
	.string "PRYCE: A SINNOH girl came by,\n"
	.string "headed for the ICE PATH.\p"
	.string "CANDICE. She talks of focus.\n"
	.string "I liked her. She's in town some days.$"

HoennSeek_Text_VisitorMentionAaron:
	.string "BUGSY: Have you met AARON? He's\n"
	.string "SINNOH's ELITE FOUR, BUG type!\p"
	.string "He comes for the Bug-Catching\n"
	.string "Contest. He's in the NATIONAL PARK.$"

HoennSeek_Text_VisitorMentionRoark:
	.string "BROCK: By the way, ROARK from\n"
	.string "SINNOH is in town on weekends.\p"
	.string "He's a ROCK LEADER and a fossil\n"
	.string "fan. We met on my travels.\p"
	.string "You'll find him at the MUSEUM.$"

HoennSeek_Text_VisitorMentionGardenia:
	.string "ERIKA: A young lady from SINNOH\n"
	.string "waits outside. She hopes to\l"
	.string "see my garden.\p"
	.string "GARDENIA, a GRASS LEADER. Such\n"
	.string "energy. Do say hello.$"

HoennSeek_Text_VisitorMentionLucian:
	.string "SABRINA: I foresaw a visitor. A\n"
	.string "reader, from SINNOH's LEAGUE.\p"
	.string "LUCIAN. He reads on the south\n"
	.string "street in the evenings. You will\n"
	.string "meet him.$"

HoennSeek_Text_VisitorMentionByron:
	.string "ROXANNE: A very loud man from\n"
	.string "SINNOH visits DEVON lately.\p"
	.string "BYRON, a STEEL LEADER. His son\n"
	.string "uses ROCK, like me!\p"
	.string "He's in the city on some weekdays.$"

HoennSeek_Text_VisitorMentionBertha:
	.string "FLANNERY: There's a lady from\n"
	.string "SINNOH who loves our springs.\p"
	.string "BERTHA, of their ELITE FOUR! She\n"
	.string "calls me a firecracker. Ha!\p"
	.string "She's in town some days.$"
