@ Someone leaves (Dec 22 event review). People and Pokemon walk off screen, they
@ don't blink out. Set VAR_0x8004 = who (a local ID), VAR_0x8005 = how
@ (HOENN_LEAVE_WALK, _RUN, _FLY, _FLOAT), close the message box, then call this.
@ It finds the way (HoennLeaveOffScreen, src/hoenn_jenny.c), waits, and removes the
@ object, which sets its hide flag. With no way out they fade away instead.
@ For two or three at once, call HoennSeek_EventScript_LeaveStart for each, then
@ waitmovement and removeobject for each (the SHROOMISH ring).
HoennSeek_EventScript_LeaveOffScreen::
	specialvar VAR_RESULT, HoennLeaveOffScreen
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_LeaveFade
	waitmovement VAR_0x8004
	removeobject VAR_0x8004
	return
HoennSeek_EventScript_LeaveFade:
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_0x8004
	fadescreenswapbuffers FADE_FROM_BLACK
	return

@ Only starts the way out. With none they blink out, so waitmovement always has a
@ movement to wait for (it stops the game when there isn't one).
HoennSeek_EventScript_LeaveStart::
	specialvar VAR_RESULT, HoennLeaveOffScreen
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_LeaveStarted
	applymovement VAR_0x8004, HoennSeek_Movement_LeaveBlink
HoennSeek_EventScript_LeaveStarted:
	return

HoennSeek_Movement_LeaveBlink:
	set_invisible
	step_end
