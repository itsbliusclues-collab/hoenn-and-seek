@ Hoenn & Seek 2.3 P11d: OFFICER JENNY's night patrol, the battle. Design:
@ src/hoenn_jenny_patrol.c. Every talk with her that isn't a briefing or a report
@ ends here, once she has said what she'd say by day: at night, on her beat, she asks
@ for a battle. Once a night for each sister, won or lost (sNightlyFlags).

HoennSeek_EventScript_JennyPatrol::
	specialvar VAR_RESULT, HoennJennySparTeam
	switch VAR_RESULT
	case HOENN_JENNY_SPAR_JOHTO_1, HoennSeek_EventScript_JennySparJohto
	case HOENN_JENNY_SPAR_JOHTO_2, HoennSeek_EventScript_JennySparJohto
	case HOENN_JENNY_SPAR_JOHTO_3, HoennSeek_EventScript_JennySparJohto
	case HOENN_JENNY_SPAR_KANTO, HoennSeek_EventScript_JennySparKanto
	case HOENN_JENNY_SPAR_HOENN, HoennSeek_EventScript_JennySparHoenn
	release
	end

HoennSeek_EventScript_JennySparJohto:
	setflag FLAG_HOENN_HEARD_JENNY_PATROL
	msgbox HoennSeek_Text_JennySparJohtoAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_JennySparJohtoNo
	msgbox HoennSeek_Text_JennySparJohtoYes, MSGBOX_DEFAULT
	specialvar VAR_RESULT, HoennJennySparTeam
	setflag FLAG_HOENN_DAILY_JENNY_SPAR + HOENN_JENNY_JOHTO
	goto_if_eq VAR_RESULT, HOENN_JENNY_SPAR_JOHTO_1, HoennSeek_EventScript_JennySparJohto1
	goto_if_eq VAR_RESULT, HOENN_JENNY_SPAR_JOHTO_2, HoennSeek_EventScript_JennySparJohto2
	trainerbattle_no_intro TRAINER_VALERIE_4, HoennSeek_Text_JennySparJohtoLose
	goto HoennSeek_EventScript_JennySparJohtoWon
HoennSeek_EventScript_JennySparJohto1:
	trainerbattle_no_intro TRAINER_VALERIE_2, HoennSeek_Text_JennySparJohtoLose
	goto HoennSeek_EventScript_JennySparJohtoWon
HoennSeek_EventScript_JennySparJohto2:
	trainerbattle_no_intro TRAINER_VALERIE_3, HoennSeek_Text_JennySparJohtoLose
HoennSeek_EventScript_JennySparJohtoWon:
	setflag FLAG_HOENN_JENNY_SPAR_WON + HOENN_JENNY_JOHTO
	msgbox HoennSeek_Text_JennySparJohtoAfter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_JennySparJohtoNo:
	msgbox HoennSeek_Text_JennySparJohtoNo, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_JennySparKanto:
	setflag FLAG_HOENN_HEARD_JENNY_PATROL
	msgbox HoennSeek_Text_JennySparKantoAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_JennySparKantoNo
	msgbox HoennSeek_Text_JennySparKantoYes, MSGBOX_DEFAULT
	setflag FLAG_HOENN_DAILY_JENNY_SPAR + HOENN_JENNY_KANTO
	trainerbattle_no_intro TRAINER_SAWYER_2, HoennSeek_Text_JennySparKantoLose
	setflag FLAG_HOENN_JENNY_SPAR_WON + HOENN_JENNY_KANTO
	msgbox HoennSeek_Text_JennySparKantoAfter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_JennySparKantoNo:
	msgbox HoennSeek_Text_JennySparKantoNo, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_JennySparHoenn:
	setflag FLAG_HOENN_HEARD_JENNY_PATROL
	msgbox HoennSeek_Text_JennySparHoennAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_JennySparHoennNo
	msgbox HoennSeek_Text_JennySparHoennYes, MSGBOX_DEFAULT
	setflag FLAG_HOENN_DAILY_JENNY_SPAR + HOENN_JENNY_HOENN
	trainerbattle_no_intro TRAINER_SAWYER_3, HoennSeek_Text_JennySparHoennLose
	setflag FLAG_HOENN_JENNY_SPAR_WON + HOENN_JENNY_HOENN
	msgbox HoennSeek_Text_JennySparHoennAfter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_JennySparHoennNo:
	msgbox HoennSeek_Text_JennySparHoennNo, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- the call
@ HOENN_CALL_JENNY_PATROL, the first night after her first case.
HoennSeek_EventScript_CallJennyPatrol::
	setflag FLAG_HOENN_CALL_JENNY_PATROL
	setspeaker HoennSeek_Text_NameJenny
	pokenavcall HoennSeek_Text_CallJennyPatrol
	goto HoennSeek_EventScript_CallEnd

HoennSeek_Text_CallJennyPatrol:
	.string "{PLAYER}! It's OFFICER JENNY.\p"
	.string "My sisters and I are on nights now.\p"
	.string "After dark we each walk a beat round\n"
	.string "whatever city we're working in.\p"
	.string "If you see one of us, stop us for a\n"
	.string "battle. It keeps our teams sharp!$"

@ ---------------------------------------------------------------- texts
@ The eldest is KANTO's (dry), then JOHTO's (by the book), then HOENN's (cheerful).
HoennSeek_Text_JennySparJohtoAsk:
	.string "All quiet on my beat tonight.\p"
	.string "My team gets restless on quiet nights.\n"
	.string "How about a battle, to stay sharp?$"

HoennSeek_Text_JennySparJohtoYes:
	.string "Then consider this a routine check!$"

HoennSeek_Text_JennySparJohtoLose:
	.string "No further questions!$"

HoennSeek_Text_JennySparJohtoAfter:
	.string "Good. If you ever turn to crime, I'll\n"
	.string "need a bigger team.\p"
	.string "Back to my beat. Get home safe!$"

HoennSeek_Text_JennySparJohtoNo:
	.string "Another night, then. Stay where the\n"
	.string "streetlights are.$"

HoennSeek_Text_JennySparKantoAsk:
	.string "Six hours of empty street, and the\n"
	.string "most suspicious thing out here is you.\p"
	.string "Battle me. My team could use it,\n"
	.string "and I could use the company.$"

HoennSeek_Text_JennySparKantoYes:
	.string "Hands where I can see your POKé BALLS.$"

HoennSeek_Text_JennySparKantoLose:
	.string "I'm putting that in my report.$"

HoennSeek_Text_JennySparKantoAfter:
	.string "I've booked ROCKET grunts who put up\n"
	.string "less of a fight.\p"
	.string "Same time tomorrow? Crooks don't take\n"
	.string "nights off, and neither do I.$"

HoennSeek_Text_JennySparKantoNo:
	.string "Suit yourself. I'll be here. I'm\n"
	.string "always here.$"

HoennSeek_Text_JennySparHoennAsk:
	.string "Halt! Who goes… Oh, it's you! Do you\n"
	.string "know how quiet nights are here?\p"
	.string "I've counted every window twice! Please\n"
	.string "battle me. I have to stay sharp!$"

HoennSeek_Text_JennySparHoennYes:
	.string "Yes! Okay, everyone, look official!$"

HoennSeek_Text_JennySparHoennLose:
	.string "You got us! Every one of us!$"

HoennSeek_Text_JennySparHoennAfter:
	.string "That woke me right up! I could walk\n"
	.string "this beat ten more times.\p"
	.string "…I will walk this beat ten more\n"
	.string "times. Good night, partner!$"

HoennSeek_Text_JennySparHoennNo:
	.string "Okay! I'll go and count the windows\n"
	.string "again. There might be a new one!$"
