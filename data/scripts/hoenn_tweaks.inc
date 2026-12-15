@ Hoenn & Seek 2.1.3: small changes from Bryan's notes after 2.1 (Dec 1).

@ The BUG-CATCHING CONTEST is held on TUESDAYS, THURSDAYS and SATURDAYS, as in
@ HeartGold and SoulSilver, once each contest day (the gate sets
@ FLAG_DAILY_BUG_CONTEST_COMPLETED on the way in). Called by both attendants in
@ Gate_NationalPark_hns; ends the talk on any other day.
HoennSeek_EventScript_BugContestDay::
	specialvar VAR_RESULT, HoennIsBugContestDay
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_BugContestNotToday
	return

HoennSeek_EventScript_BugContestNotToday::
	msgbox HoennSeek_Text_BugContestNotToday, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_Text_BugContestNotToday:
	.string "The BUG-CATCHING CONTEST is held on\n"
	.string "TUESDAYS, THURSDAYS and SATURDAYS.\p"
	.string "Today is {STR_VAR_1}, so there's no\n"
	.string "contest. Please come back then!$"

@ Hoenn & Seek (Dec 15, Aidan's playtest): a SHUCKIE you give back to KIRK is
@ in his house afterwards. VAR_SHUCKIE is HnS's: 1 = with you, 3 = settled
@ (HnS uses 3 both when you return it and when he lets you keep it), and
@ HOENN_SHUCKIE_HOME (4) = returned, which only this script sets. A save that
@ returned it before this change stays at 3, so no SHUCKLE shows there.
@ The object (LOCALID_HOENN_KIRK_SHUCKIE) is hidden by FLAG_TEMP_1, which the
@ house's OnTransition sets unless it's home.
HoennSeek_EventScript_KirkHouseOnTransition::
	goto_if_eq VAR_SHUCKIE, HOENN_SHUCKIE_HOME, HoennSeek_EventScript_KirkHouseShuckieIn
	setflag FLAG_TEMP_1
	end

HoennSeek_EventScript_KirkHouseShuckieIn::
	clearflag FLAG_TEMP_1
	end

HoennSeek_EventScript_KirkShuckieHome::
	setvar VAR_SHUCKIE, HOENN_SHUCKIE_HOME
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	clearflag FLAG_TEMP_1
	addobject LOCALID_HOENN_KIRK_SHUCKIE
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end
