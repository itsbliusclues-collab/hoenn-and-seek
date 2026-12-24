@ ==== Hoenn & Seek 2.3: the Vs. Seeker, part 2 (Dec 19) ====
@ hoenn-docs/vs-seeker-feasibility.md; the code is src/hoenn_vs_seeker.c.
@ ETHAN or LYRA give you the VS. SEEKER outside GOLDENROD GYM (their object is
@ a "trainer" whose script isn't a battle, so it walks up to you, like their
@ other town scenes, hoenn_neighbor_towns.inc). Rematch wins build your
@ reputation; they call at 10, BRENDAN once you carry it in HOENN. WALLY
@ rematches you by talking at PROF. BIRCH's lab once you've beaten him.

@ ---------------------------------------------------------------- the walk-up
HoennSeek_EventScript_SeekerNeighbor::
	lock
	faceplayer
	call HoennSeek_EventScript_NeighborSpeaker
	goto_if_set FLAG_HOENN_NEIGHBOR_STAYED, HoennSeek_EventScript_SeekerNeighborVisiting
	msgbox HoennSeek_Text_SeekerNeighborHello, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SeekerNeighborGive
HoennSeek_EventScript_SeekerNeighborVisiting:
	msgbox HoennSeek_Text_SeekerNeighborVisiting, MSGBOX_DEFAULT
HoennSeek_EventScript_SeekerNeighborGive:
	msgbox HoennSeek_Text_SeekerNeighborExplain, MSGBOX_DEFAULT
	setspeaker SP_NAME_NONE @ no name box on "Obtained the VS. SEEKER!"
	giveitem ITEM_VS_SEEKER
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_SeekerNeighborNoRoom
	setflag FLAG_HOENN_SEEKER_GIVEN
	call HoennSeek_EventScript_NeighborSpeaker
	msgbox HoennSeek_Text_SeekerNeighborHowTo, MSGBOX_DEFAULT
	closemessage
	copyvar VAR_0x8004, VAR_LAST_TALKED
	setvar VAR_0x8005, HOENN_LEAVE_RUN
	call HoennSeek_EventScript_LeaveOffScreen
	release
	end
HoennSeek_EventScript_SeekerNeighborNoRoom:
	call HoennSeek_EventScript_NeighborSpeaker
	msgbox HoennSeek_Text_SeekerNeighborNoRoom, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- WALLY at the lab
@ From HoennSeek_EventScript_LabWally (hoenn_arrival.inc) once you've beaten him
@ at VICTORY ROAD. His rematch team, any time you talk to him, like the leaders.
HoennSeek_EventScript_LabWallyRematch::
	call HoennSeek_EventScript_WallyLabStory @ 2.3 H18, H20 (hoenn_stories_wally.inc)
	msgbox HoennSeek_Text_LabWallyRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_LabWallyRematchNo
	cleartrainerflag TRAINER_WALLY_VR_5
	trainerbattle_no_intro TRAINER_WALLY_VR_5, VictoryRoad_1F_Text_WallyDefeat
	msgbox HoennSeek_Text_LabWallyRematchAfter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_LabWallyRematchNo:
	msgbox HoennSeek_Text_LabWallyRematchNo, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- calls
@ After the 2.3 stories' calls, the end of the event-call chain.
HoennSeek_EventScript_PhoneEventVsSeeker::
	switch VAR_0x8004
	case HOENN_CALL_SEEKER_NAME, HoennSeek_EventScript_CallSeekerName
	case HOENN_CALL_SEEKER_HOENN, HoennSeek_EventScript_CallSeekerHoenn
	case HOENN_CALL_GREEN_HOME, HoennSeek_EventScript_CallGreenHome
	case HOENN_CALL_SINNOH, HoennSeek_EventScript_CallSinnoh
	case HOENN_CALL_WALLY, HoennSeek_EventScript_CallWally @ hoenn_stories_wally.inc
	case HOENN_CALL_LAUNCH, HoennSeek_EventScript_CallLaunch
	case HOENN_CALL_PAST_FOREST, HoennSeek_EventScript_CallPastForest @ hoenn_past_forest.inc
	case HOENN_CALL_BEACH_MATCH, HoennSeek_EventScript_CallBeachMatch
	goto HoennSeek_EventScript_PhoneEventOrbs @ 2.3 H69 (hoenn_stories_orbs.inc)

HoennSeek_EventScript_CallSeekerName::
	setflag FLAG_HOENN_CALL_SEEKER_NAME
	special HoennVsSeekerBufferRoute
	call HoennSeek_EventScript_NeighborSpeaker
	pokenavcall HoennSeek_Text_CallSeekerName
	goto HoennSeek_EventScript_CallEnd

HoennSeek_EventScript_CallSeekerHoenn::
	setflag FLAG_HOENN_CALL_SEEKER_HOENN
	setspeaker HoennSeek_Text_NameBrendan
	pokenavcall HoennSeek_Text_CallSeekerHoenn
	goto HoennSeek_EventScript_CallEnd

@ ---------------------------------------------------------------- texts
HoennSeek_Text_SeekerNeighborHello:
	.string "{PLAYER}! I hoped I'd run into\n"
	.string "you. Look at all those BADGES!$"

HoennSeek_Text_SeekerNeighborVisiting:
	.string "{PLAYER}! I'm home visiting my\n"
	.string "family for a few days.\p"
	.string "PROF. OAK said I'd earned a\n"
	.string "break. Can you believe it?$"

HoennSeek_Text_SeekerNeighborExplain:
	.string "PROF. ELM has me interviewing\n"
	.string "trainers for his research.\p"
	.string "An old trainer on ROUTE 34 lent\n"
	.string "me this so I could call them\l"
	.string "back for a chat.\p"
	.string "It's a VS. SEEKER. Hold it up, and\n"
	.string "trainers nearby who want a\l"
	.string "rematch answer its signal.\p"
	.string "But you're the one beating\n"
	.string "everybody. You need it more\l"
	.string "than I do. Here!$"

HoennSeek_Text_SeekerNeighborHowTo:
	.string "Use it from your BAG, or register\n"
	.string "it to SELECT, near trainers\l"
	.string "you've beaten before.\p"
	.string "It needs about a hundred steps\n"
	.string "to charge between uses.\p"
	.string "Oh, and trainers each have a day\n"
	.string "they train. They always answer\l"
	.string "the signal then!\p"
	.string "Your JOURNAL's TODAY page says\n"
	.string "who's training.\p"
	.string "And the more trainers you beat\n"
	.string "again, the more people know\l"
	.string "your name.\p"
	.string "Then they start watching for\n"
	.string "your signal! Try it out on\l"
	.string "ROUTE 34. See you!$"

HoennSeek_Text_SeekerNeighborNoRoom:
	.string "Oh, your BAG's full of key\n"
	.string "items! Make some room, then\l"
	.string "come and find me here again.$"

HoennSeek_Text_LabWallyRematch:
	.string "WALLY: {PLAYER}! I've been\n"
	.string "training with the lab's POKéMON.\p"
	.string "You don't need a call or a\n"
	.string "VS. SEEKER to find me. I'll\l"
	.string "always battle you! Ready?$"

HoennSeek_Text_LabWallyRematchAfter:
	.string "WALLY: Every time we battle,\n"
	.string "I learn something new.\p"
	.string "Come back anytime. I'll be\n"
	.string "right here!$"

HoennSeek_Text_LabWallyRematchNo:
	.string "WALLY: Okay! I'll keep\n"
	.string "training until you're ready.$"

HoennSeek_Text_CallSeekerName:
	.string "Hi, {PLAYER}! Guess what?\n"
	.string "The trainers on {STR_VAR_1}\l"
	.string "keep asking me about you!\p"
	.string "They say you've beaten ten\n"
	.string "trainers all over again.\l"
	.string "Word's getting around!\p"
	.string "Trainers keep an eye out for\n"
	.string "your signal now, so you won't\l"
	.string "wait as long between uses.\p"
	.string "Keep it up, okay?$"

HoennSeek_Text_CallSeekerHoenn:
	.string "Hey, {PLAYER}! PROF. OAK told\n"
	.string "my dad your friend gave you a\l"
	.string "VS. SEEKER.\p"
	.string "HOENN's trainers know the signal\n"
	.string "too. Lots of them train here in\l"
	.string "KANTO, and everybody has one.\p"
	.string "So go on, ping them! Anyone\n"
	.string "you've beaten might answer.$"

@ ---- Vs. Seeker part 3 (Dec 19): the phone trainers' lines ----------------
@ Their VS. SEEKER line after "Registered … in the POKéGEAR" (Std_RegisteredInMatchCall,
@ trainer in VAR_0x8000), if you hold it. Texts: hoenn_seeker_talk_texts.inc.
HoennSeek_EventScript_SeekerNumberLine::
	callnative HoennSeek_SeekerNumberLine
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_SeekerLineReturn
	callstd MSGBOX_DEFAULT
	closemessage
HoennSeek_EventScript_SeekerLineReturn:
	return

@ Every phone trainer's talk script calls this after its rematch check: once you've
@ beaten one of their rematch teams, their next small-talk line instead of the
@ after-battle line (and the talk ends here).
HoennSeek_EventScript_RematchTalk::
	callnative HoennSeek_RematchTalk
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_SeekerLineReturn
	callstd MSGBOX_AUTOCLOSE
	end
