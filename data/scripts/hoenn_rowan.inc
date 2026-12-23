@ Hoenn & Seek (Dec 21): PROF. ROWAN, LUCAS and DAWN (hoenn-docs/sinnoh-cameos-plan.md,
@ "LUCAS + DAWN" and "PROF. ROWAN"). src/hoenn_rowan.c explains the state and
@ which lab they're in.
@
@ ROWAN, as in DIAMOND/PEARL and the anime: SINNOH's evolution professor, old,
@ stern, few words, a soft spot he hides ("Hm."). LUCAS: his calm, studious
@ assistant who fills in the POKéDEX. DAWN: the anime's cheerful COORDINATOR,
@ "No need to worry!", PIPLUP at her side. Each lab: LUCAS tests you in battle,
@ then wants to see an evolution of that lab's kind and gives an item for it.

HoennSeek_EventScript_RowanJohto::
	setvar VAR_0x8009, HOENN_ROWAN_JOHTO
	goto HoennSeek_EventScript_RowanTalk

HoennSeek_EventScript_RowanKanto::
	setvar VAR_0x8009, HOENN_ROWAN_KANTO
	goto HoennSeek_EventScript_RowanTalk

HoennSeek_EventScript_RowanHoenn::
	setvar VAR_0x8009, HOENN_ROWAN_HOENN
	goto HoennSeek_EventScript_RowanTalk

HoennSeek_EventScript_RowanTalk:
	lock
	faceplayer
	goto_if_set FLAG_HOENN_MET_ROWAN, HoennSeek_EventScript_RowanMet
	msgbox HoennSeek_Text_RowanIntro, MSGBOX_DEFAULT
	setflag FLAG_HOENN_MET_ROWAN
HoennSeek_EventScript_RowanMet:
	specialvar VAR_RESULT, HoennRowanTourState
	goto_if_eq VAR_RESULT, 1, HoennSeek_EventScript_RowanGift
	goto_if_eq VAR_RESULT, 2, HoennSeek_EventScript_RowanLeaving
	copyvar VAR_0x8004, VAR_0x8009
	specialvar VAR_RESULT, HoennRowanLabState
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_RowanTest
	goto_if_eq VAR_RESULT, 1, HoennSeek_EventScript_RowanShow
	goto_if_eq VAR_0x8009, HOENN_ROWAN_KANTO, HoennSeek_EventScript_RowanNextHoenn
	msgbox HoennSeek_Text_RowanNextKanto, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_RowanNextHoenn:
	msgbox HoennSeek_Text_RowanNextHoenn, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_RowanTest:
	msgbox HoennSeek_Text_RowanTest, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_RowanShow:
	msgbox HoennSeek_Text_RowanShow, MSGBOX_DEFAULT
	release
	end

@ BIRCH's lab, all three labs done: the EVERSTONE and the DAWN STONE.
HoennSeek_EventScript_RowanGift:
	msgbox HoennSeek_Text_RowanGift, MSGBOX_DEFAULT
	checkitemspace ITEM_EVERSTONE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_RowanBagFull
	checkitemspace ITEM_DAWN_STONE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_RowanBagFull
	giveitem ITEM_EVERSTONE
	giveitem ITEM_DAWN_STONE
	special HoennRowanGiftDone
@ Also his line until you walk out: the trio is still here after the gift.
HoennSeek_EventScript_RowanLeaving:
	msgbox HoennSeek_Text_RowanFarewell, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_RowanBagFull:
	msgbox HoennSeek_Text_RowanBagFull, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- LUCAS
HoennSeek_EventScript_LucasJohto::
	setvar VAR_0x8009, HOENN_ROWAN_JOHTO
	goto HoennSeek_EventScript_LucasTalk

HoennSeek_EventScript_LucasKanto::
	setvar VAR_0x8009, HOENN_ROWAN_KANTO
	goto HoennSeek_EventScript_LucasTalk

HoennSeek_EventScript_LucasHoenn::
	setvar VAR_0x8009, HOENN_ROWAN_HOENN
	goto HoennSeek_EventScript_LucasTalk

HoennSeek_EventScript_LucasTalk:
	lock
	faceplayer
	copyvar VAR_0x8004, VAR_0x8009
	specialvar VAR_RESULT, HoennRowanLabState
	goto_if_eq VAR_RESULT, 1, HoennSeek_EventScript_LucasShow
	goto_if_eq VAR_RESULT, 2, HoennSeek_EventScript_LucasDone
	msgbox HoennSeek_Text_LucasTestIntro, MSGBOX_DEFAULT
	closemessage
	switch VAR_0x8009
	case HOENN_ROWAN_KANTO, HoennSeek_EventScript_LucasBattleKanto
	case HOENN_ROWAN_HOENN, HoennSeek_EventScript_LucasBattleHoenn
	cleartrainerflag TRAINER_CATHERINE_2
	trainerbattle_no_intro TRAINER_CATHERINE_2, HoennSeek_Text_LucasDefeat
	goto HoennSeek_EventScript_LucasAfterBattle
HoennSeek_EventScript_LucasBattleKanto:
	cleartrainerflag TRAINER_CATHERINE_3
	trainerbattle_no_intro TRAINER_CATHERINE_3, HoennSeek_Text_LucasDefeat
	goto HoennSeek_EventScript_LucasAfterBattle
HoennSeek_EventScript_LucasBattleHoenn:
	cleartrainerflag TRAINER_CATHERINE_4
	trainerbattle_no_intro TRAINER_CATHERINE_4, HoennSeek_Text_LucasDefeat
HoennSeek_EventScript_LucasAfterBattle:
	copyvar VAR_0x8004, VAR_0x8009
	specialvar VAR_RESULT, HoennLucasTestWon
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_LucasEnd
	msgbox HoennSeek_Text_LucasPassed, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_LucasShow

HoennSeek_EventScript_LucasShow:
	specialvar VAR_RESULT, HoennLucasShowMe
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_LucasAsk
	msgbox HoennSeek_Text_LucasSaw, MSGBOX_DEFAULT
	giveitem VAR_0x8005
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_LucasBagFull
	copyvar VAR_0x8004, VAR_0x8009
	special HoennLucasShowDone
	msgbox HoennSeek_Text_LucasThanks, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_LucasAsk:
	switch VAR_0x8009
	case HOENN_ROWAN_KANTO, HoennSeek_EventScript_LucasAskKanto
	case HOENN_ROWAN_HOENN, HoennSeek_EventScript_LucasAskHoenn
	msgbox HoennSeek_Text_LucasAskJohto, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_LucasAskEnd
@ With EVO LIMIT on, one that would have evolved will do.
HoennSeek_EventScript_LucasAskEnd:
	specialvar VAR_RESULT, HoennLucasEvoLimited
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_LucasEnd
	msgbox HoennSeek_Text_LucasAskLimited, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_LucasEnd
HoennSeek_EventScript_LucasAskKanto:
	msgbox HoennSeek_Text_LucasAskKanto, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_LucasAskEnd
HoennSeek_EventScript_LucasAskHoenn:
	msgbox HoennSeek_Text_LucasAskHoenn, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_LucasAskEnd

HoennSeek_EventScript_LucasDone:
	msgbox HoennSeek_Text_LucasDone, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_LucasBagFull:
	msgbox HoennSeek_Text_LucasBagFull, MSGBOX_DEFAULT
HoennSeek_EventScript_LucasEnd:
	release
	end

@ ---------------------------------------------------------------- DAWN in the labs
HoennSeek_EventScript_DawnJohto::
	msgbox HoennSeek_Text_DawnJohto, MSGBOX_NPC
	end

HoennSeek_EventScript_DawnKanto::
	msgbox HoennSeek_Text_DawnKanto, MSGBOX_NPC
	end

HoennSeek_EventScript_DawnHoenn::
	specialvar VAR_RESULT, HoennRowanTourState
	goto_if_eq VAR_RESULT, 1, HoennSeek_EventScript_DawnHoennStay
	msgbox HoennSeek_Text_DawnHoenn, MSGBOX_NPC
	end
HoennSeek_EventScript_DawnHoennStay:
	msgbox HoennSeek_Text_DawnHoennStay, MSGBOX_NPC
	end

@ ---------------------------------------------------------------- DAWN, visitor 15
@ LILYCOVE's CONTEST LOBBY, once ROWAN's tour is over (src/hoenn_rowan.c keeps
@ her hidden until then). The anime's DAWN: a COORDINATOR with PIPLUP,
@ BUNEARY, PACHIRISU, MAMOSWINE, TOGEKISS and QUILAVA (ZOEY and KENNY's rival).
HoennSeek_EventScript_VisitorDawn::
	setvar VAR_0x8004, HOENN_VISITOR_DAWN
	goto HoennSeek_EventScript_VisitorTalk

HoennSeek_EventScript_VisitorBattleDawn::
	cleartrainerflag TRAINER_CYNDY_2
	trainerbattle_no_intro TRAINER_CYNDY_2, HoennSeek_Text_VisitorDawnDefeat
	goto HoennSeek_EventScript_VisitorAfterBattle

@ ---------------------------------------------------------------- texts
HoennSeek_Text_RowanIntro:
	.string "ROWAN: …Hm. So you are {PLAYER}.\p"
	.string "I am ROWAN. I study evolution in\n"
	.string "SINNOH, at my lab in SANDGEM TOWN.\p"
	.string "Your professors and I have traded\n"
	.string "notes for years. I came to see\l"
	.string "their work, and their trainers.$"

HoennSeek_Text_RowanTest:
	.string "ROWAN: My assistant LUCAS will test\n"
	.string "you. Words tell me nothing.\p"
	.string "A battle tells me how you and your\n"
	.string "POKéMON trust each other.$"

HoennSeek_Text_RowanShow:
	.string "ROWAN: Hm. You battle well enough.\p"
	.string "LUCAS has a request. Hear him out.$"

HoennSeek_Text_RowanNextKanto:
	.string "ROWAN: We leave for PROF. OAK's lab\n"
	.string "in KANTO next.\p"
	.string "When you've earned KANTO's title,\n"
	.string "come find us there.$"

HoennSeek_Text_RowanNextHoenn:
	.string "ROWAN: Our last stop is PROF.\n"
	.string "BIRCH's lab in HOENN.\p"
	.string "BIRCH works in the field more than\n"
	.string "his lab. I approve.\p"
	.string "Beat WALLACE, then come see us.$"

HoennSeek_Text_RowanGift:
	.string "ROWAN: Three labs. Three tests.\n"
	.string "And you passed every one.\p"
	.string "…Hm. I don't say this often.\n"
	.string "Well done.\p"
	.string "Take these. One stops evolution.\n"
	.string "The other brings it about.\p"
	.string "Knowing when to evolve matters as\n"
	.string "much as evolving.$"

HoennSeek_Text_RowanFarewell:
	.string "ROWAN: LUCAS and I go home to\n"
	.string "SINNOH. DAWN insists on staying.\p"
	.string "She wants to try HOENN's CONTESTS\n"
	.string "in LILYCOVE. …I couldn't stop her.$"

HoennSeek_Text_RowanBagFull:
	.string "ROWAN: Your BAG is full. Make room,\n"
	.string "then come back.$"

HoennSeek_Text_LucasTestIntro:
	.string "LUCAS: Hi. I'm LUCAS, PROF. ROWAN's\n"
	.string "assistant. I fill in his POKéDEX.\p"
	.string "The PROFESSOR wants me to battle\n"
	.string "you. I'll do my best. Ready?$"

HoennSeek_Text_LucasDefeat:
	.string "That was great. I learned a lot\n"
	.string "just watching your POKéMON.$"

HoennSeek_Text_LucasPassed:
	.string "LUCAS: You passed. The PROFESSOR\n"
	.string "will pretend he isn't impressed.$"

HoennSeek_Text_LucasAskJohto:
	.string "LUCAS: Could I see a POKéMON that\n"
	.string "evolved because it trusted you?\p"
	.string "Like CROBAT, ESPEON, UMBREON or\n"
	.string "BLISSEY. PROF. ELM studies those.\p"
	.string "Bring one in your party and I'll\n"
	.string "give you something for it.$"

HoennSeek_Text_LucasAskKanto:
	.string "LUCAS: Here, I'd like to see a\n"
	.string "POKéMON that evolved by trading.\p"
	.string "ALAKAZAM, MACHAMP, GENGAR, SCIZOR,\n"
	.string "STEELIX… PROF. OAK's records\l"
	.string "start with those.\p"
	.string "Bring one in your party, okay?$"

HoennSeek_Text_LucasAskHoenn:
	.string "LUCAS: Last one. The PROFESSOR's own\n"
	.string "field: the evolutions found\l"
	.string "in SINNOH.\p"
	.string "TOGEKISS, WEAVILE, GALLADE,\n"
	.string "MAGNEZONE, LEAFEON… any of them.\p"
	.string "Bring one in your party, please.$"

HoennSeek_Text_LucasAskLimited:
	.string "If yours don't evolve, that's okay.\n"
	.string "Show me one that could have.$"

HoennSeek_Text_LucasSaw:
	.string "LUCAS: Oh! Your {STR_VAR_1}! Can I…\n"
	.string "…Got it. That's going in the notes.\p"
	.string "Here, this should help with the\n"
	.string "next one you raise.$"

HoennSeek_Text_LucasThanks:
	.string "LUCAS: Thanks, {PLAYER}. The\n"
	.string "PROFESSOR will be glad.$"

HoennSeek_Text_LucasDone:
	.string "LUCAS: My notes from this lab are\n"
	.string "done. Thanks for helping.$"

HoennSeek_Text_LucasBagFull:
	.string "LUCAS: Oh, your BAG is full. I'll\n"
	.string "hold on to it for you.$"

HoennSeek_Text_DawnJohto:
	.string "DAWN: Hi! I'm DAWN, from TWINLEAF!\n"
	.string "I'm helping PROF. ROWAN out.\p"
	.string "LUCAS gets nervous before battles.\n"
	.string "No need to worry, though!$"

HoennSeek_Text_DawnKanto:
	.string "DAWN: KANTO's so different from\n"
	.string "SINNOH! PIPLUP keeps wandering off.\p"
	.string "Don't tell the PROFESSOR, okay? I\n"
	.string "always find it. Eventually.$"

HoennSeek_Text_DawnHoenn:
	.string "DAWN: HOENN has CONTESTS just like\n"
	.string "SINNOH's! I can't wait to see one!$"

HoennSeek_Text_DawnHoennStay:
	.string "DAWN: The PROFESSOR has something\n"
	.string "for you! And I have news after!$"

HoennSeek_Text_VisitorDawnFirst::
	.string "DAWN: {PLAYER}! You came! I've been\n"
	.string "practicing for HOENN's CONTESTS.\p"
	.string "My appeals were a little rough at\n"
	.string "first. But no need to worry!$"

HoennSeek_Text_VisitorDawnAgain::
	.string "DAWN: PIPLUP's pride is the best\n"
	.string "thing about it. And the worst!$"

HoennSeek_Text_VisitorDawnChallenge::
	.string "DAWN: Want to battle? A COORDINATOR\n"
	.string "has to battle beautifully too!$"

HoennSeek_Text_VisitorDawnDefeat:
	.string "Oh no! That was still a beautiful\n"
	.string "battle, though!$"

HoennSeek_Text_VisitorDawnWon::
	.string "DAWN: You're amazing, {PLAYER}! Here,\n"
	.string "PIPLUP wants you to have this.$"

HoennSeek_Text_VisitorDawnRematch::
	.string "DAWN: Next week, I'll have a new\n"
	.string "combination! No need to worry!$"

HoennSeek_Text_VisitorDawnDone::
	.string "DAWN: That's enough battling for\n"
	.string "this week. Time for practice!$"

HoennSeek_Text_VisitorDawnNo::
	.string "DAWN: Okay! I'll keep practicing\n"
	.string "my appeals, then!$"
