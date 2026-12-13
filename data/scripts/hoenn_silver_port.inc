@ Hoenn & Seek (Dec 13, Bryan): SILVER near the start of KANTO.
@
@ Before this, his first KANTO scene was the MT. MOON battle. Now he's waiting
@ on VERMILION's pier when you step off the S.S. AQUA for the first time:
@ he came over too, says he isn't here to battle, that he swore he'd never come
@ back to KANTO (a hint at GIOVANNI's letter, K2), and that he's still looking
@ for the answer he promised at VICTORY ROAD. MT. MOON's opening line then
@ follows on from this ("At the port I told you...").
@
@ When: you're the JOHTO CHAMPION, you have no KANTO BADGE yet and haven't met
@ him at MT. MOON (VAR_PEWTER_CITY_STATE < 2). Every way off the pier crosses
@ row 6 at x 14-16, so one trigger per column starts it (VAR_TEMP_1 1, armed
@ by the map's ON_TRANSITION). Nothing else uses the pier at that point in the
@ game: LT. SURGE's weekend spot needs his BADGE, and the fan club feud
@ (K27) comes after HOENN.
@
@ Flags: FLAG_HOENN_HIDE_PORT_SILVER (his object), FLAG_HOENN_SILVER_PORT_MET.

HoennSeek_EventScript_PortSilverArm::
	setflag FLAG_HOENN_HIDE_PORT_SILVER
	setvar VAR_TEMP_1, 0
	goto_if_set FLAG_HOENN_SILVER_PORT_MET, HoennSeek_EventScript_PortSilverArmEnd
	goto_if_unset FLAG_IS_CHAMPION, HoennSeek_EventScript_PortSilverArmEnd
	goto_if_ge VAR_PEWTER_CITY_STATE, 2, HoennSeek_EventScript_PortSilverArmEnd
	goto_if_set FLAG_BADGE09_GET, HoennSeek_EventScript_PortSilverArmEnd
	goto_if_set FLAG_BADGE10_GET, HoennSeek_EventScript_PortSilverArmEnd
	goto_if_set FLAG_BADGE11_GET, HoennSeek_EventScript_PortSilverArmEnd
	goto_if_set FLAG_BADGE12_GET, HoennSeek_EventScript_PortSilverArmEnd
	goto_if_set FLAG_BADGE13_GET, HoennSeek_EventScript_PortSilverArmEnd
	goto_if_set FLAG_BADGE14_GET, HoennSeek_EventScript_PortSilverArmEnd
	goto_if_set FLAG_BADGE15_GET, HoennSeek_EventScript_PortSilverArmEnd
	goto_if_set FLAG_BADGE16_GET, HoennSeek_EventScript_PortSilverArmEnd
	clearflag FLAG_HOENN_HIDE_PORT_SILVER
	setvar VAR_TEMP_1, 1
HoennSeek_EventScript_PortSilverArmEnd:
	end

@ One entry per pier column; he stands at (11,6) and walks to the tile west of you.
HoennSeek_EventScript_PortSilver14::
	call HoennSeek_EventScript_PortSilverNotice
	applymovement LOCALID_HOENN_PORT_SILVER, HoennSeek_Movement_PortSilverWalk2
	waitmovement 0
	call HoennSeek_EventScript_PortSilverTalkLines
	applymovement LOCALID_HOENN_PORT_SILVER, HoennSeek_Movement_PortSilverLeave
	goto HoennSeek_EventScript_PortSilverDone

HoennSeek_EventScript_PortSilver15::
	call HoennSeek_EventScript_PortSilverNotice
	applymovement LOCALID_HOENN_PORT_SILVER, HoennSeek_Movement_PortSilverWalk3
	waitmovement 0
	call HoennSeek_EventScript_PortSilverTalkLines
	applymovement LOCALID_HOENN_PORT_SILVER, HoennSeek_Movement_PortSilverLeave
	goto HoennSeek_EventScript_PortSilverDone

HoennSeek_EventScript_PortSilver16::
	call HoennSeek_EventScript_PortSilverNotice
	applymovement LOCALID_HOENN_PORT_SILVER, HoennSeek_Movement_PortSilverWalk4
	waitmovement 0
	call HoennSeek_EventScript_PortSilverTalkLines
	applymovement LOCALID_HOENN_PORT_SILVER, HoennSeek_Movement_PortSilverLeave
	goto HoennSeek_EventScript_PortSilverDone

HoennSeek_EventScript_PortSilverNotice:
	lockall
	setvar VAR_TEMP_1, 2
	playbgm MUS_HG_ENCOUNTER_RIVAL, FALSE
	turnobject LOCALID_HOENN_PORT_SILVER, DIR_EAST
	playse SE_PIN
	applymovement LOCALID_HOENN_PORT_SILVER, Common_Movement_ExclamationMark
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	return

HoennSeek_EventScript_PortSilverTalkLines:
	msgbox HoennSeek_Text_PortSilver1, MSGBOX_DEFAULT
	closemessage
	turnobject LOCALID_HOENN_PORT_SILVER, DIR_NORTH
	delay 30
	msgbox HoennSeek_Text_PortSilver2, MSGBOX_DEFAULT
	turnobject LOCALID_HOENN_PORT_SILVER, DIR_EAST
	msgbox HoennSeek_Text_PortSilver3, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_HG_RIVAL_EXIT, FALSE
	return

HoennSeek_EventScript_PortSilverDone:
	waitmovement 0
	removeobject LOCALID_HOENN_PORT_SILVER
	setflag FLAG_HOENN_HIDE_PORT_SILVER
	setflag FLAG_HOENN_SILVER_PORT_MET
	fadedefaultbgm
	releaseall
	end

@ Only reachable if you somehow get next to him without crossing row 6.
HoennSeek_EventScript_PortSilverTalk::
	lock
	faceplayer
	setvar VAR_TEMP_1, 2
	call HoennSeek_EventScript_PortSilverTalkLines
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_PORT_SILVER
	setflag FLAG_HOENN_HIDE_PORT_SILVER
	setflag FLAG_HOENN_SILVER_PORT_MET
	fadescreenswapbuffers FADE_FROM_BLACK
	fadedefaultbgm
	release
	end

@ MT. MOON: one `call` in place of the cave's own opening line.
HoennSeek_EventScript_MtMoonSilverBefore::
	goto_if_set FLAG_HOENN_SILVER_PORT_MET, HoennSeek_EventScript_MtMoonSilverBeforePort
	msgbox MtMoon_Cave_Text_Rival_Before, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_MtMoonSilverBeforePort:
	msgbox HoennSeek_Text_MtMoonSilverBeforePort, MSGBOX_DEFAULT
	return

HoennSeek_Movement_PortSilverWalk2:
	walk_right
	walk_right
	step_end

HoennSeek_Movement_PortSilverWalk3:
	walk_right
	walk_right
	walk_right
	step_end

HoennSeek_Movement_PortSilverWalk4:
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

@ From the tile west of you: up onto the crossbar's top row, across in front
@ of you, then up the pier toward VERMILION.
HoennSeek_Movement_PortSilverLeave:
	walk_up
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

HoennSeek_Text_PortSilver1:
	.string "…{PLAYER}.\p"
	.string "You came over on the S.S. AQUA too?\p"
	.string "Don't look at me like that. I'm not\n"
	.string "here to battle you.$"

HoennSeek_Text_PortSilver2:
	.string "KANTO… I swore I'd never\n"
	.string "come back here.$"

HoennSeek_Text_PortSilver3:
	.string "At VICTORY ROAD I said I'd find out\n"
	.string "why I can't win.\p"
	.string "I still don't know. But I'm close.\p"
	.string "Next time we battle, I'll have my\n"
	.string "answer. Don't forget it.$"

HoennSeek_Text_MtMoonSilverBeforePort:
	.string "…We meet again, {PLAYER}.\p"
	.string "At the port, I told you I'd find\n"
	.string "my answer.\p"
	.string "My POKéMON and I\n"
	.string "found it together.\p"
	.string "{PLAYER}, now we'll show you!$"
