@ Hoenn & Seek 2.3 H69: the stolen ORBS (Aidan approved the scenes on Dec 23;
@ hoenn-docs/2.3-scene-drafts.md, section 5). The story's states and its engine side
@ are in src/hoenn_stories_orbs.c.
@
@   MT. PYRE   the old man's empty stands, and MAXIE and ARCHIE between the acts
@   RED ORB    TABITHA -> the dig under MAGMA HIDEOUT 3F (MagmaHideout_Dig_hoenn)
@   BLUE ORB   ROUTE 124's crew -> ROUTE 129's buoy -> the sunken shrine
@              (Underwater_SunkenShrine_hoenn, SunkenShrine_{Hall,Currents,Orb}_hoenn)
@   SEAFOAM    the split sky over ROUTES 19 and 20, and the double battle
@   After      BLAZE at MT. CHIMNEY's camp, RIPTIDE in the LILYCOVE hideout
@
@ With FLAG_HOENN_ORBS_LEGACY (you had the ORBS before this story) both halves
@ give a copy, which is only words: the real ORBS are in your BAG or already used.

@ ---------------------------------------------------------------- MT. PYRE

@ From HoennSeek_EventScript_PyreOldMan (hoenn_lane_b.inc) until the story is over.
HoennSeek_EventScript_OrbsOldMan::
	goto_if_eq VAR_HOENN_ORBS_STATE, HOENN_ORBS_HUNT, HoennSeek_EventScript_OrbsOldManHunt
	goto_if_ge VAR_HOENN_ORBS_STATE, HOENN_ORBS_SEAFOAM, HoennSeek_EventScript_OrbsOldManSeafoam
	goto_if_set FLAG_HOENN_HIDE_SUMMIT_LEADERS, HoennSeek_EventScript_OrbsOldManLeadersAway
	call_if_set FLAG_HOENN_GOT_ORBS, HoennSeek_EventScript_OrbsMarkLegacy
	goto_if_set FLAG_HOENN_ORBS_LEGACY, HoennSeek_EventScript_OrbsStolenLegacy
	msgbox HoennSeek_Text_OrbsStolen, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_OrbsLeadersCome
HoennSeek_EventScript_OrbsStolenLegacy:
	msgbox HoennSeek_Text_OrbsStolenLegacy, MSGBOX_DEFAULT
HoennSeek_EventScript_OrbsLeadersCome:
	closemessage
	hidefollower
	playse SE_PIN
	applymovement LOCALID_HOENN_SUMMIT_MAXIE, Common_Movement_ExclamationMark
	applymovement LOCALID_HOENN_SUMMIT_ARCHIE, Common_Movement_ExclamationMark
	waitmovement LOCALID_HOENN_SUMMIT_MAXIE
	waitmovement LOCALID_HOENN_SUMMIT_ARCHIE
	applymovement LOCALID_HOENN_SUMMIT_MAXIE, HoennSeek_Movement_OrbsMaxieComes
	applymovement LOCALID_HOENN_SUMMIT_ARCHIE, HoennSeek_Movement_OrbsArchieComes
	waitmovement LOCALID_HOENN_SUMMIT_MAXIE
	waitmovement LOCALID_HOENN_SUMMIT_ARCHIE
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	msgbox HoennSeek_Text_OrbsOldUniforms, MSGBOX_DEFAULT
	goto_if_set FLAG_HOENN_ORBS_LEGACY, HoennSeek_EventScript_OrbsPlanLegacy
	msgbox HoennSeek_Text_OrbsPlan, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_OrbsHuntStarts
HoennSeek_EventScript_OrbsPlanLegacy:
	msgbox HoennSeek_Text_OrbsPlanLegacy, MSGBOX_DEFAULT
HoennSeek_EventScript_OrbsHuntStarts:
	closemessage
	setvar VAR_HOENN_ORBS_STATE, HOENN_ORBS_HUNT
	applymovement LOCALID_HOENN_SUMMIT_MAXIE, HoennSeek_Movement_OrbsMaxieBack
	applymovement LOCALID_HOENN_SUMMIT_ARCHIE, HoennSeek_Movement_OrbsArchieBack
	waitmovement LOCALID_HOENN_SUMMIT_MAXIE
	waitmovement LOCALID_HOENN_SUMMIT_ARCHIE
	release
	end
HoennSeek_EventScript_OrbsMarkLegacy:
	setflag FLAG_HOENN_ORBS_LEGACY
	return
HoennSeek_EventScript_OrbsOldManLeadersAway:
	goto_if_set FLAG_HOENN_GOT_ORBS, HoennSeek_EventScript_PyreOldManAfter
	msgbox HoennSeek_Text_OrbsLeadersAway, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_OrbsOldManHunt:
	msgbox HoennSeek_Text_OrbsOldManHunt, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_OrbsOldManSeafoam:
	msgbox HoennSeek_Text_OrbsOldManSeafoam, MSGBOX_DEFAULT
	release
	end

@ The leaders stand at (22,8) and (24,8). They stop behind you, wherever you
@ talked to the old man from: (22,6) or (21,5).
HoennSeek_Movement_OrbsMaxieComes:
	walk_up
	walk_in_place_faster_up
	step_end
HoennSeek_Movement_OrbsArchieComes:
	walk_up
	walk_left
	walk_in_place_faster_up
	step_end
HoennSeek_Movement_OrbsMaxieBack:
	walk_down
	step_end
HoennSeek_Movement_OrbsArchieBack:
	walk_right
	walk_down
	step_end

@ From HoennSeek_EventScript_SummitLeaders (hoenn_teams.inc) while the ORBS are out.
HoennSeek_EventScript_OrbsLeaders::
	goto_if_unset FLAG_HOENN_ORBS_RED_BACK, HoennSeek_EventScript_OrbsLeadersNoRed
	goto_if_unset FLAG_HOENN_ORBS_BLUE_BACK, HoennSeek_EventScript_OrbsLeadersRedOnly
	msgbox HoennSeek_Text_OrbsBothSafe, MSGBOX_DEFAULT
	closemessage
	setvar VAR_HOENN_ORBS_STATE, HOENN_ORBS_SEAFOAM
	setvar VAR_0x8004, LOCALID_HOENN_SUMMIT_ARCHIE
	setvar VAR_0x8005, HOENN_LEAVE_WALK
	call HoennSeek_EventScript_LeaveOffScreen
	setvar VAR_0x8004, LOCALID_HOENN_SUMMIT_MAXIE
	setvar VAR_0x8005, HOENN_LEAVE_WALK
	call HoennSeek_EventScript_LeaveOffScreen
	releaseall
	end
HoennSeek_EventScript_OrbsLeadersNoRed:
	goto_if_unset FLAG_HOENN_ORBS_BLUE_BACK, HoennSeek_EventScript_OrbsLeadersNone
	msgbox HoennSeek_Text_OrbsBlueSafe, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_OrbsLeadersRedOnly:
	msgbox HoennSeek_Text_OrbsRedSafe, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_OrbsLeadersNone:
	msgbox HoennSeek_Text_OrbsNoneYet, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_OrbsStolen:
	.string "So those two finally came up the\n"
	.string "mountain together. I'm glad I\l"
	.string "lived to see it.\p"
	.string "I meant to give you the ORBS. But\n"
	.string "look. Both stands are empty.\p"
	.string "My wife saw them last night. Five\n"
	.string "or six people, in the old red and\l"
	.string "the old blue.\p"
	.string "They didn't light a\n"
	.string "single lantern.$"


HoennSeek_Text_OrbsStolenLegacy:
	.string "So those two finally came up the\n"
	.string "mountain together. I'm glad I\l"
	.string "lived to see it.\p"
	.string "But somebody else came, too. Last\n"
	.string "night. My wife saw them.\p"
	.string "Five or six people, in the old red\n"
	.string "and the old blue. They didn't\l"
	.string "light a single lantern.\p"
	.string "They came for the ORBS, and found\n"
	.string "empty stands. They were\l"
	.string "not pleased.$"


HoennSeek_Text_OrbsLeadersAway:
	.string "Both stands are empty. Somebody\n"
	.string "took the ORBS in the night.\p"
	.string "MAXIE and ARCHIE should hear this,\n"
	.string "but they're off somewhere. Come\l"
	.string "and see me when they're back.$"


HoennSeek_Text_OrbsOldManHunt:
	.string "The stands look so bare\n"
	.string "without them.\p"
	.string "MAXIE spoke of his old hideout,\n"
	.string "and ARCHIE of his crew off ROUTE\l"
	.string "124. Please, be careful.$"


HoennSeek_Text_OrbsOldManSeafoam:
	.string "Those two went down the mountain\n"
	.string "in a hurry. They were off to\l"
	.string "KANTO's SEAFOAM ISLANDS.\p"
	.string "I've never seen MAXIE run before.$"


HoennSeek_Text_OrbsOldUniforms:
	.string "MAXIE: The old uniforms? We\n"
	.string "burned ours.\p"
	.string "ARCHIE: Not everybody did.\p"
	.string "ARCHIE: When we told the crew we\n"
	.string "were done with all that, some of\l"
	.string "them walked out.\p"
	.string "RIPTIDE was the first through\n"
	.string "the door.\p"
	.string "MAXIE: BLAZE left me a letter. One\n"
	.string "line. “You lost your nerve.”\p"
	.string "MAXIE: One of our drills went\n"
	.string "missing this week. I took it for a\l"
	.string "clerical error.\p"
	.string "ARCHIE: And one of our boats lost\n"
	.string "its diving gear. I took it for\l"
	.string "the tide.$"


HoennSeek_Text_OrbsPlan:
	.string "MAXIE: They mean to call GROUDON\n"
	.string "and KYOGRE home. By force.\p"
	.string "ARCHIE: They learned that from us.\n"
	.string "That's what gets me.\p"
	.string "MAXIE: TABITHA is at the old\n"
	.string "hideout. Start there for the\l"
	.string "RED ORB.\p"
	.string "ARCHIE: And my crew off ROUTE 124\n"
	.string "will know where a diver would go.\l"
	.string "That's your BLUE ORB.$"


HoennSeek_Text_OrbsPlanLegacy:
	.string "MAXIE: They mean to call GROUDON\n"
	.string "and KYOGRE home. By force.\p"
	.string "ARCHIE: They learned that from us.\n"
	.string "That's what gets me.\p"
	.string "MAXIE: Without the ORBS, they'll\n"
	.string "cut copies. The stone is still out\l"
	.string "there, if you know where to dig.\p"
	.string "MAXIE: TABITHA is at the old\n"
	.string "hideout. Start there for the\l"
	.string "red one.\p"
	.string "ARCHIE: And my crew off ROUTE 124\n"
	.string "will know where a diver would go.\l"
	.string "That's your blue one.$"


HoennSeek_Text_OrbsNoneYet:
	.string "MAXIE: TABITHA is at the old\n"
	.string "hideout off JAGGED PASS. Start\l"
	.string "there for the red one.\p"
	.string "ARCHIE: Or start with my crew off\n"
	.string "ROUTE 124. They'll know where a\l"
	.string "diver would go.$"


HoennSeek_Text_OrbsRedSafe:
	.string "MAXIE: The red one, safe and cool.\n"
	.string "Thank you, {PLAYER}. That drill was\l"
	.string "my design.\p"
	.string "ARCHIE: Now the blue one. My crew\n"
	.string "off ROUTE 124 will know where a\l"
	.string "diver would go.$"


HoennSeek_Text_OrbsBlueSafe:
	.string "ARCHIE: You got the blue one off\n"
	.string "RIPTIDE? Fwahaha! Thanks, champ. I\l"
	.string "mean it.\p"
	.string "MAXIE: That leaves the red one.\n"
	.string "TABITHA is at the old hideout off\l"
	.string "JAGGED PASS.$"


HoennSeek_Text_OrbsBothSafe:
	.string "ARCHIE: Both of them, safe. You're\n"
	.string "something else, champ.\p"
	.string "MAXIE: But not BLAZE, and not\n"
	.string "RIPTIDE. They were seen this\l"
	.string "morning at SLATEPORT, boarding the\l"
	.string "ferry. Together.\p"
	.string "ARCHIE: Together? Those two can't\n"
	.string "stand each other.\p"
	.string "MAXIE: Neither could we.\p"
	.string "ARCHIE: …KANTO. SEAFOAM. They're\n"
	.string "going to wake them by hand.\p"
	.string "MAXIE: Bring the ORBS. We'll be\n"
	.string "right behind you.$"


@ ---------------------------------------------------------------- the calls

@ The end of the event-call chain (after HoennSeek_EventScript_PhoneEventVsSeeker).
HoennSeek_EventScript_PhoneEventOrbs::
	switch VAR_0x8004
	case HOENN_CALL_ORBS_STOLEN, HoennSeek_EventScript_CallOrbsStolen
	case HOENN_CALL_ORBS_SAFE, HoennSeek_EventScript_CallOrbsSafe
	case HOENN_CALL_SKY, HoennSeek_EventScript_CallSky @ hoenn_stories_sky.inc
	case HOENN_CALL_TEMPLE, HoennSeek_EventScript_CallTemple @ hoenn_stories_temple.inc
	releaseall @ no call matched: the end of the chain
	end

HoennSeek_EventScript_CallOrbsStolen:
	setflag FLAG_HOENN_CALL_ORBS_STOLEN
	setspeaker HoennSeek_Text_NameMay
	goto_if_set FLAG_HOENN_ORBS_LEGACY, HoennSeek_EventScript_CallOrbsStolenLegacy
	pokenavcall HoennSeek_Text_CallOrbsStolen
	goto HoennSeek_EventScript_CallEnd
HoennSeek_EventScript_CallOrbsStolenLegacy:
	pokenavcall HoennSeek_Text_CallOrbsStolenLegacy
	goto HoennSeek_EventScript_CallEnd

HoennSeek_EventScript_CallOrbsSafe:
	setflag FLAG_HOENN_CALL_ORBS_SAFE
	setspeaker HoennSeek_Text_NameBrendan
	pokenavcall HoennSeek_Text_CallOrbsSafe
	goto HoennSeek_EventScript_CallEnd

HoennSeek_Text_CallOrbsStolen:
	.string "{PLAYER}! It's MAY!\p"
	.string "Dad heard it from the LEAGUE:\n"
	.string "somebody robbed MAGMA's camp and\l"
	.string "an AQUA boat, and now the ORBS are\l"
	.string "gone too.\p"
	.string "He says MAXIE sounded worried.\n"
	.string "MAXIE never sounds worried!$"


HoennSeek_Text_CallOrbsStolenLegacy:
	.string "{PLAYER}! It's MAY!\p"
	.string "Dad heard it from the LEAGUE:\n"
	.string "somebody robbed MAGMA's camp and\l"
	.string "an AQUA boat, and then they went\l"
	.string "after the ORBS!\p"
	.string "He says MAXIE sounded worried.\n"
	.string "MAXIE never sounds worried!$"


HoennSeek_Text_CallOrbsSafe:
	.string "Hey, {PLAYER}. MAXIE phoned my dad\n"
	.string "from the ferry.\p"
	.string "He said thank you about six times.\n"
	.string "Dad had to sit down.$"


@ ---------------------------------------------------------------- the RED ORB

@ From HoennSeek_EventScript_Tabitha (hoenn_teams.inc) during the hunt.
HoennSeek_EventScript_OrbsTabitha::
	goto_if_set FLAG_HOENN_ORBS_RED_BACK, HoennSeek_EventScript_OrbsTabithaAfter
	goto_if_set FLAG_HOENN_ORBS_TOLD_TABITHA, HoennSeek_EventScript_OrbsTabithaAgain
	msgbox HoennSeek_Text_OrbsTabitha, MSGBOX_DEFAULT
	setflag FLAG_HOENN_ORBS_TOLD_TABITHA
	release
	end
HoennSeek_EventScript_OrbsTabithaAgain:
	msgbox HoennSeek_Text_OrbsTabithaAgain, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_OrbsTabithaAfter:
	msgbox HoennSeek_Text_OrbsTabithaAfter, MSGBOX_DEFAULT
	release
	end

@ MAGMA HIDEOUT 3F's sealed dig (ON_LOAD): open once the ORBS are gone, and for good.
HoennSeek_EventScript_OrbsHideoutOnLoad::
	goto_if_eq VAR_HOENN_ORBS_STATE, HOENN_ORBS_NOT_STARTED, Common_EventScript_NopReturn
	setmetatile 5, 8, 0x256, TRUE
	setmetatile 5, 9, 0x25E, FALSE
	return

@ The dig (MagmaHideout_Dig_hoenn).
HoennSeek_EventScript_DigOnResume::
	special HoennDigVentsStart
	end

@ Standing in the steam (Task_DigVents): one step back the way you came.
HoennSeek_EventScript_DigSteam::
	lockall
	playse SE_M_FLAME_WHEEL2
	applymovement LOCALID_PLAYER, HoennSeek_Movement_DigSteamPush
	waitmovement 0
	msgbox HoennSeek_Text_DigSteam, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_Movement_DigSteamPush:
	lock_facing_direction
	walk_fast_down
	unlock_facing_direction
	step_end

HoennSeek_EventScript_DigGrunt1::
	trainerbattle_single TRAINER_MARIELA, HoennSeek_Text_DigGrunt1Intro, HoennSeek_Text_DigGrunt1Defeat
	msgbox HoennSeek_Text_DigGrunt1After, MSGBOX_AUTOCLOSE
	end
HoennSeek_EventScript_DigGrunt2::
	trainerbattle_single TRAINER_GEORGIA, HoennSeek_Text_DigGrunt2Intro, HoennSeek_Text_DigGrunt2Defeat
	msgbox HoennSeek_Text_DigGrunt2After, MSGBOX_AUTOCLOSE
	end

@ BLAZE, or the ORB while BLAZE is still there.
HoennSeek_EventScript_DigOrb::
	lockall
	goto_if_unset FLAG_HOENN_ORBS_BLAZE_GONE, HoennSeek_EventScript_DigBlazeScene
	goto_if_set FLAG_HOENN_ORBS_LEGACY, HoennSeek_EventScript_DigCopy
	giveitem ITEM_RED_ORB
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_OrbsNoRoom
	msgbox HoennSeek_Text_DigOrb, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_DigOrbTaken
HoennSeek_EventScript_DigCopy:
	msgbox HoennSeek_Text_DigCopy, MSGBOX_DEFAULT
HoennSeek_EventScript_DigOrbTaken:
	closemessage
	removeobject LOCALID_HOENN_DIG_ORB @ sets FLAG_HOENN_ORBS_RED_BACK
	releaseall
	end
HoennSeek_EventScript_OrbsNoRoom:
	msgbox HoennSeek_Text_OrbsNoRoom, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_DigBlaze::
	lockall
HoennSeek_EventScript_DigBlazeScene:
	applymovement LOCALID_HOENN_DIG_BLAZE, Common_Movement_FacePlayer
	waitmovement 0
	setvar VAR_0x8004, 1  @ how far, up and down
	setvar VAR_0x8005, 1  @ and sideways
	setvar VAR_0x8006, 8  @ shakes
	setvar VAR_0x8007, 5  @ frames between them
	special ShakeCamera
	waitstate
	setspeaker HoennSeek_Text_NameBlaze
	msgbox HoennSeek_Text_DigBlazeIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_MARTHA, HoennSeek_Text_DigBlazeDefeat
	setspeaker HoennSeek_Text_NameBlaze
	msgbox HoennSeek_Text_DigBlazeAfter, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, LOCALID_HOENN_DIG_BLAZE
	setvar VAR_0x8005, HOENN_LEAVE_RUN
	call HoennSeek_EventScript_LeaveOffScreen @ sets FLAG_HOENN_ORBS_BLAZE_GONE
	msgbox HoennSeek_Text_DigQuiet, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_DigDrill::
	msgbox HoennSeek_Text_DigDrill, MSGBOX_SIGN
	end

HoennSeek_Text_NameBlaze:
	.string "BLAZE$"
HoennSeek_Text_NameRiptide:
	.string "RIPTIDE$"

HoennSeek_Text_OrbsTabitha:
	.string "Hehe… no. Sorry. Can't\n"
	.string "laugh today.\p"
	.string "The ground's been shaking, and our\n"
	.string "vent readings make no sense. It's\l"
	.string "coming from under us.\p"
	.string "There's an old dig below the\n"
	.string "hideout. We sealed it. Somebody\l"
	.string "unsealed it.\p"
	.string "I taught half of them to run that\n"
	.string "drill. Go. I'll keep the crew up\l"
	.string "here, where it's safe.$"


HoennSeek_Text_OrbsTabithaAgain:
	.string "The old dig is behind the middle\n"
	.string "ledge, two floors down. Follow\l"
	.string "the heat.$"


HoennSeek_Text_OrbsTabithaAfter:
	.string "The needle's gone flat. I've never\n"
	.string "been so happy to see a\l"
	.string "boring reading.\p"
	.string "Hehehe… there it is.$"


HoennSeek_Text_DigSteam:
	.string "{NARRATION}A blast of steam drives you back!$"


HoennSeek_Text_DigGrunt1Intro:
	.string "Keep out! This is a real MAGMA\n"
	.string "operation. Not a research station.$"


HoennSeek_Text_DigGrunt1Defeat:
	.string "Okay, so you're a real TRAINER.$"


HoennSeek_Text_DigGrunt1After:
	.string "The steam comes and goes. If\n"
	.string "you're set on it, cross while the\l"
	.string "vents are quiet.$"


HoennSeek_Text_DigGrunt2Intro:
	.string "They have me counting vents up\n"
	.string "there. Vents! I joined to\l"
	.string "make land!$"


HoennSeek_Text_DigGrunt2Defeat:
	.string "…I was pretty good at counting\n"
	.string "them, though.$"


HoennSeek_Text_DigGrunt2After:
	.string "Twelve. There are twelve vents\n"
	.string "down here. I didn't even mean\l"
	.string "to count.$"


HoennSeek_Text_DigBlazeIntro:
	.string "You feel that? That's the\n"
	.string "mountain's heart, and it's\l"
	.string "beating faster.\p"
	.string "GROUDON is asleep under somebody\n"
	.string "else's sea. It belongs here. When\l"
	.string "the fire's hot enough, it'll\l"
	.string "follow it home.\p"
	.string "MAXIE had this in his hands and he\n"
	.string "let it go. I won't.$"


HoennSeek_Text_DigBlazeDefeat:
	.string "Burned… out…$"


HoennSeek_Text_DigBlazeAfter:
	.string "He never came down here himself,\n"
	.string "did he? He sent you.\p"
	.string "Fine. Keep the stone. It was only\n"
	.string "ever half of the plan.$"


HoennSeek_Text_DigQuiet:
	.string "{NARRATION}The drill winds down, and the\n"
	.string "shaking stops.$"


HoennSeek_Text_DigOrb:
	.string "{NARRATION}The RED ORB is almost too hot to\n"
	.string "touch. It cools down in\l"
	.string "your hands.$"


HoennSeek_Text_DigCopy:
	.string "{NARRATION}It's a copy of the RED ORB, cut\n"
	.string "from the mountain itself.\p"
	.string "{NARRATION}It's almost too hot to touch. It\n"
	.string "cools down in your hands.$"


HoennSeek_Text_DigDrill:
	.string "MAGMA's missing drill. The rock in\n"
	.string "front of it glows.$"


HoennSeek_Text_OrbsNoRoom:
	.string "{NARRATION}There's no room in your BAG for\n"
	.string "the ORB. It isn't going anywhere.$"


@ ---------------------------------------------------------------- the BLUE ORB

@ From HoennSeek_EventScript_AquaRescue124 (hoenn_post_emerald.inc) during the hunt.
HoennSeek_EventScript_OrbsCrew::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_ORBS_BLUE_BACK, HoennSeek_EventScript_OrbsCrewAfter
	goto_if_set FLAG_HOENN_ORBS_TOLD_CREW, HoennSeek_EventScript_OrbsCrewAgain
	msgbox HoennSeek_Text_OrbsCrew, MSGBOX_DEFAULT
	setflag FLAG_HOENN_ORBS_TOLD_CREW
	release
	end
HoennSeek_EventScript_OrbsCrewAgain:
	msgbox HoennSeek_Text_OrbsCrewAgain, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_OrbsCrewAfter:
	msgbox HoennSeek_Text_OrbsCrewAfter, MSGBOX_DEFAULT
	release
	end

@ ROUTE 129 (ON_LOAD): the dive spot beside the buoy, Emerald's own for the MARINE
@ CAVE. It stays, so the shrine can be visited again.
HoennSeek_EventScript_OrbsRoute129OnLoad::
	call_if_set FLAG_HOENN_TEMPLE_TOLD_RIPTIDE, AbnormalWeather_EventScript_PlaceTilesRoute129East @ H76
	goto_if_unset FLAG_HOENN_ORBS_TOLD_CREW, Common_EventScript_NopReturn
	call AbnormalWeather_EventScript_PlaceTilesRoute129West
	return

HoennSeek_EventScript_OrbsBuoy::
	msgbox HoennSeek_Text_OrbsBuoy, MSGBOX_SIGN
	end

@ The cave you come up from, and the shrine's hall above it.
HoennSeek_EventScript_ShrineDiveOnResume::
	setdivewarp MAP_SUNKEN_SHRINE_HALL_HOENN, 10, 19
	end
HoennSeek_EventScript_ShrineHallOnResume::
	setdivewarp MAP_UNDERWATER_SUNKEN_SHRINE_HOENN, 6, 6
	setescapewarp MAP_UNDERWATER_SUNKEN_SHRINE_HOENN, 6, 6
	end
@ ESCAPE ROPE and DIG from the inner rooms lead to the same place.
HoennSeek_EventScript_ShrineRoomOnResume::
	setescapewarp MAP_UNDERWATER_SUNKEN_SHRINE_HOENN, 6, 6
	end

HoennSeek_EventScript_ShrineCarving::
	msgbox HoennSeek_Text_ShrineCarving, MSGBOX_SIGN
	end

HoennSeek_EventScript_ShrineGrunt1::
	trainerbattle_single TRAINER_GABBY_AND_TY_5, HoennSeek_Text_ShrineGrunt1Intro, HoennSeek_Text_ShrineGrunt1Defeat
	msgbox HoennSeek_Text_ShrineGrunt1After, MSGBOX_AUTOCLOSE
	end
HoennSeek_EventScript_ShrineGrunt2::
	trainerbattle_single TRAINER_GABBY_AND_TY_6, HoennSeek_Text_ShrineGrunt2Intro, HoennSeek_Text_ShrineGrunt2Defeat
	msgbox HoennSeek_Text_ShrineGrunt2After, MSGBOX_AUTOCLOSE
	end

HoennSeek_EventScript_ShrineOrb::
	lockall
	goto_if_unset FLAG_HOENN_ORBS_RIPTIDE_GONE, HoennSeek_EventScript_ShrineRiptideScene
	goto_if_set FLAG_HOENN_ORBS_LEGACY, HoennSeek_EventScript_ShrineCopy
	giveitem ITEM_BLUE_ORB
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_OrbsNoRoom
	msgbox HoennSeek_Text_ShrineOrb, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_ShrineOrbTaken
HoennSeek_EventScript_ShrineCopy:
	msgbox HoennSeek_Text_ShrineCopy, MSGBOX_DEFAULT
HoennSeek_EventScript_ShrineOrbTaken:
	closemessage
	removeobject LOCALID_HOENN_SHRINE_ORB @ sets FLAG_HOENN_ORBS_BLUE_BACK
	releaseall
	end

HoennSeek_EventScript_ShrineRiptide::
	lockall
HoennSeek_EventScript_ShrineRiptideScene:
	applymovement LOCALID_HOENN_SHRINE_RIPTIDE, Common_Movement_FacePlayer
	waitmovement 0
	setspeaker HoennSeek_Text_NameRiptide
	msgbox HoennSeek_Text_ShrineRiptideIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_MARIA_2, HoennSeek_Text_ShrineRiptideDefeat
	setspeaker HoennSeek_Text_NameRiptide
	msgbox HoennSeek_Text_ShrineRiptideAfter, MSGBOX_DEFAULT
	closemessage
@ RIPTIDE dives off the island, on the side you aren't on.
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_ge VAR_0x8008, 12, HoennSeek_EventScript_ShrineRiptideDivesLeft
	applymovement LOCALID_HOENN_SHRINE_RIPTIDE, HoennSeek_Movement_RiptideDivesRight
	goto HoennSeek_EventScript_ShrineRiptideGone
HoennSeek_EventScript_ShrineRiptideDivesLeft:
	applymovement LOCALID_HOENN_SHRINE_RIPTIDE, HoennSeek_Movement_RiptideDivesLeft
HoennSeek_EventScript_ShrineRiptideGone:
	waitmovement LOCALID_HOENN_SHRINE_RIPTIDE
	playse SE_M_DIVE
	removeobject LOCALID_HOENN_SHRINE_RIPTIDE @ sets FLAG_HOENN_ORBS_RIPTIDE_GONE
	delay 40
	msgbox HoennSeek_Text_ShrineQuiet, MSGBOX_DEFAULT
	releaseall
	end
@ From (11,12): two steps to the island's edge, then into the pool.
HoennSeek_Movement_RiptideDivesRight:
	walk_fast_right
	walk_fast_right
	jump_2_right
	step_end
HoennSeek_Movement_RiptideDivesLeft:
	walk_fast_left
	walk_fast_left
	jump_2_left
	step_end

HoennSeek_Text_OrbsCrew:
	.string "The boss radioed us. It's the old\n"
	.string "chart they're after.\p"
	.string "It marks a spot off ROUTE 129.\n"
	.string "ARCHIE used to say that's where\l"
	.string "the BLUE ORB came from, before MT.\l"
	.string "PYRE ever had it.\p"
	.string "We don't dive there. The water\n"
	.string "goes quiet, and not in a good way.\l"
	.string "We'll leave a buoy for you.$"


HoennSeek_Text_OrbsCrewAgain:
	.string "Look for our buoy, off the west\n"
	.string "side of ROUTE 129. Dive right\l"
	.string "beside it.\p"
	.string "Then swim north and east, to the\n"
	.string "cave in the rock.$"


HoennSeek_Text_OrbsCrewAfter:
	.string "You came back up! And the water\n"
	.string "sounds right again.\p"
	.string "I'll radio the boss. He'll be on\n"
	.string "MT. PYRE, pretending he\l"
	.string "wasn't worried.$"


HoennSeek_Text_OrbsBuoy:
	.string "TEAM AQUA RESCUE! DIVE HERE. Come\n"
	.string "up slowly.$"


HoennSeek_Text_ShrineCarving:
	.string "Carved into the stone: a great\n"
	.string "shape asleep, and small people\l"
	.string "holding up a light.$"


HoennSeek_Text_ShrineGrunt1Intro:
	.string "ARCHIE pulls swimmers out of the\n"
	.string "water now. We're going to give\l"
	.string "them more water!$"


HoennSeek_Text_ShrineGrunt1Defeat:
	.string "That sounded better in my head.$"


HoennSeek_Text_ShrineGrunt1After:
	.string "RIPTIDE is past the currents. They\n"
	.string "only run one way, so pick\l"
	.string "your spot.$"


HoennSeek_Text_ShrineGrunt2Intro:
	.string "Do you hear it humming? It's been\n"
	.string "humming since we got here.$"


HoennSeek_Text_ShrineGrunt2Defeat:
	.string "I'd kind of like to go home.$"


HoennSeek_Text_ShrineGrunt2After:
	.string "It's still humming. You really\n"
	.string "can't hear it?$"


HoennSeek_Text_ShrineRiptideIntro:
	.string "Shh. Listen. It knows it's home.\p"
	.string "ARCHIE brought us within one night\n"
	.string "of the whole ocean. One night!\l"
	.string "Then he saw a little rain and\l"
	.string "cried about it.\p"
	.string "When KYOGRE hears this, it'll swim\n"
	.string "the whole way back.$"


HoennSeek_Text_ShrineRiptideDefeat:
	.string "Pulled… under…$"


HoennSeek_Text_ShrineRiptideAfter:
	.string "You're too late to matter. It\n"
	.string "heard. I know it heard.\p"
	.string "If it won't come to us, we'll go\n"
	.string "to it.$"


HoennSeek_Text_ShrineQuiet:
	.string "{NARRATION}The glow in the water fades.$"


HoennSeek_Text_ShrineOrb:
	.string "{NARRATION}The BLUE ORB is cold and very\n"
	.string "still. Far off, something turned\l"
	.string "over in its sleep.$"


HoennSeek_Text_ShrineCopy:
	.string "{NARRATION}It's a copy of the BLUE ORB, cut\n"
	.string "from the shrine's own stone.\p"
	.string "{NARRATION}It's cold and very still. Far off,\n"
	.string "something turned over in\l"
	.string "its sleep.$"


@ ---------------------------------------------------------------- SEAFOAM

@ ROUTES 19 and 20 (ON_FRAME, state SEAFOAM): the split sky, once.
HoennSeek_EventScript_OrbsStormRoute19::
	lockall
	msgbox HoennSeek_Text_OrbsStormRoute19, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_OrbsStormSeen
HoennSeek_EventScript_OrbsStormRoute20::
	lockall
	msgbox HoennSeek_Text_OrbsStormRoute20, MSGBOX_DEFAULT
HoennSeek_EventScript_OrbsStormSeen:
	setvar VAR_HOENN_ORBS_STATE, HOENN_ORBS_STORM
	releaseall
	end

@ BLAZE at (31,11) and RIPTIDE at (30,11), arguing on the beach below SEAFOAM's
@ entrance. You end up right above one of them, so everyone who comes later has room.
HoennSeek_EventScript_SeafoamThieves::
	lockall
	hidefollower
	setweather WEATHER_DOWNPOUR
	doweather
	msgbox HoennSeek_Text_SeafoamArgue1, MSGBOX_DEFAULT
	setweather WEATHER_DROUGHT
	doweather
	msgbox HoennSeek_Text_SeafoamArgue2, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_0x8008, VAR_0x8009
	call_if_eq VAR_0x8008, 29, HoennSeek_EventScript_SeafoamFromLeft
	call_if_eq VAR_0x8008, 32, HoennSeek_EventScript_SeafoamFromRight
	applymovement LOCALID_HOENN_SEAFOAM_BLAZE, Common_Movement_FacePlayer
	applymovement LOCALID_HOENN_SEAFOAM_RIPTIDE, Common_Movement_FacePlayer
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_HOENN_SEAFOAM_BLAZE, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox HoennSeek_Text_SeafoamYouAgain, MSGBOX_DEFAULT
	closemessage
	special HasEnoughMonsForTrainerDouble
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, HoennSeek_EventScript_SeafoamOneMon
	cleartrainerflag TRAINER_MARIA_3
	cleartrainerflag TRAINER_MARIA_4
	trainerbattle_two_trainers TRAINER_MARIA_3, HoennSeek_Text_SeafoamBlazeDefeat, TRAINER_MARIA_4, HoennSeek_Text_SeafoamRiptideDefeat
	clearflag FLAG_HOENN_HIDE_ORBS_LEADERS
	addobject LOCALID_HOENN_SEAFOAM_MAXIE
	addobject LOCALID_HOENN_SEAFOAM_ARCHIE
	applymovement LOCALID_HOENN_SEAFOAM_MAXIE, HoennSeek_Movement_SeafoamMaxieComes
	applymovement LOCALID_HOENN_SEAFOAM_ARCHIE, HoennSeek_Movement_SeafoamArchieComes
	waitmovement LOCALID_HOENN_SEAFOAM_MAXIE
	waitmovement LOCALID_HOENN_SEAFOAM_ARCHIE
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	applymovement LOCALID_HOENN_SEAFOAM_BLAZE, Common_Movement_FaceRight
	applymovement LOCALID_HOENN_SEAFOAM_RIPTIDE, Common_Movement_FaceRight
	waitmovement 0
	msgbox HoennSeek_Text_SeafoamLeaders, MSGBOX_DEFAULT
	closemessage
	setweather WEATHER_NONE
	doweather
	delay 90
	goto_if_set FLAG_HOENN_CAUGHT_KYOGRE, HoennSeek_EventScript_SeafoamTraveling
	msgbox HoennSeek_Text_SeafoamNeverLooked, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SeafoamGoHome
HoennSeek_EventScript_SeafoamTraveling:
	msgbox HoennSeek_Text_SeafoamTraveling, MSGBOX_DEFAULT
HoennSeek_EventScript_SeafoamGoHome:
	msgbox HoennSeek_Text_SeafoamGoHome, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8005, HOENN_LEAVE_WALK
	setvar VAR_0x8004, LOCALID_HOENN_SEAFOAM_BLAZE
	call HoennSeek_EventScript_LeaveOffScreen
	setvar VAR_0x8004, LOCALID_HOENN_SEAFOAM_RIPTIDE
	call HoennSeek_EventScript_LeaveOffScreen
	goto_if_unset FLAG_HOENN_CAUGHT_KYOGRE, HoennSeek_EventScript_SeafoamKeepOrbs
	goto_if_unset FLAG_HOENN_CAUGHT_GROUDON, HoennSeek_EventScript_SeafoamKeepOrbs
	msgbox HoennSeek_Text_SeafoamKeepOrbsCaught, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SeafoamDone
HoennSeek_EventScript_SeafoamKeepOrbs:
	msgbox HoennSeek_Text_SeafoamKeepOrbs, MSGBOX_DEFAULT
HoennSeek_EventScript_SeafoamDone:
	setvar VAR_HOENN_ORBS_STATE, HOENN_ORBS_DONE
	setflag FLAG_HOENN_DAILY_ORBS_OVER @ H76 waits for tomorrow
	setflag FLAG_HOENN_GOT_ORBS
	clearflag FLAG_HOENN_HIDE_SUMMIT_LEADERS
	call HoennSeek_EventScript_OrbsReward
	closemessage
	setvar VAR_0x8004, LOCALID_HOENN_SEAFOAM_ARCHIE
	setvar VAR_0x8005, HOENN_LEAVE_WALK
	call HoennSeek_EventScript_LeaveOffScreen
	setvar VAR_0x8004, LOCALID_HOENN_SEAFOAM_MAXIE
	setvar VAR_0x8005, HOENN_LEAVE_WALK
	call HoennSeek_EventScript_LeaveOffScreen
	releaseall
	end
HoennSeek_EventScript_SeafoamOneMon:
	msgbox HoennSeek_Text_SeafoamOneMon, MSGBOX_DEFAULT
	releaseall
	end

@ The thanks: STAR PIECES, the wallpaper, and the copy if a titan is already yours.
@ With no room MAXIE keeps it, and hands it over on MT. PYRE.
HoennSeek_EventScript_OrbsReward::
	checkitemspace ITEM_STAR_PIECE, 3
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_OrbsRewardLater
	msgbox HoennSeek_Text_OrbsReward, MSGBOX_DEFAULT
	giveitem ITEM_STAR_PIECE, 3
	setflag FLAG_HOENN_ORBS_REWARDED
	playfanfare MUS_OBTAIN_ITEM
	message HoennSeek_Text_OrbsWallpaper
	waitfanfare
	waitmessage
	waitbuttonpress
	goto_if_unset FLAG_HOENN_ORBS_LEGACY, Common_EventScript_NopReturn
	goto_if_set FLAG_HOENN_CAUGHT_KYOGRE, HoennSeek_EventScript_OrbsReplica
	goto_if_set FLAG_HOENN_CAUGHT_GROUDON, HoennSeek_EventScript_OrbsReplica
	return
HoennSeek_EventScript_OrbsReplica:
	msgbox HoennSeek_Text_OrbsReplica, MSGBOX_DEFAULT
	givedecoration DECOR_REPLICA_ORB
	return
HoennSeek_EventScript_OrbsRewardLater:
	msgbox HoennSeek_Text_OrbsRewardLater, MSGBOX_DEFAULT
	return

@ From HoennSeek_EventScript_SummitLeaders: what your BAG had no room for.
HoennSeek_EventScript_OrbsRewardDue::
	goto_if_unset FLAG_HOENN_ORBS_REWARDED, HoennSeek_EventScript_OrbsReward
	return

HoennSeek_EventScript_SeafoamFromLeft:
	applymovement LOCALID_PLAYER, HoennSeek_Movement_SeafoamFromLeft
	waitmovement 0
	return
HoennSeek_EventScript_SeafoamFromRight:
	applymovement LOCALID_PLAYER, HoennSeek_Movement_SeafoamFromRight
	waitmovement 0
	return
HoennSeek_Movement_SeafoamFromLeft:
	walk_up
	walk_right
	walk_in_place_faster_down
	step_end
HoennSeek_Movement_SeafoamFromRight:
	walk_up
	walk_left
	walk_in_place_faster_down
	step_end

@ From the beach's east end, (39,7) and (40,7), to your right.
HoennSeek_Movement_SeafoamMaxieComes:
	walk_left
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end
HoennSeek_Movement_SeafoamArchieComes:
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

HoennSeek_Text_OrbsStormRoute19:
	.string "{NARRATION}Rain hammers the sea ahead of you.\n"
	.string "Behind it, the sun is burning.\p"
	.string "{NARRATION}The sky can't make up its mind.$"


HoennSeek_Text_OrbsStormRoute20:
	.string "{NARRATION}The sun is burning over the sea\n"
	.string "ahead of you. Behind it, the rain\l"
	.string "is hammering down.\p"
	.string "{NARRATION}The sky can't make up its mind.$"


HoennSeek_Text_SeafoamArgue1:
	.string "RIPTIDE: Ha! It's raining! It\n"
	.string "hears me!$"


HoennSeek_Text_SeafoamArgue2:
	.string "BLAZE: That sun is mine.\n"
	.string "GROUDON's awake!\p"
	.string "RIPTIDE: Then tell it to stop\n"
	.string "drying up my rain!\p"
	.string "BLAZE: Then tell yours to stop\n"
	.string "putting out my…$"


HoennSeek_Text_SeafoamYouAgain:
	.string "BLAZE: You again. With the ORBS.\n"
	.string "You brought them right to us.\p"
	.string "RIPTIDE: Later for you, BLAZE. The\n"
	.string "kid first.$"


HoennSeek_Text_SeafoamOneMon:
	.string "RIPTIDE: One POKéMON? Against the\n"
	.string "two of us? Go and get another.$"


HoennSeek_Text_SeafoamBlazeDefeat:
	.string "BLAZE: Not again…$"


HoennSeek_Text_SeafoamRiptideDefeat:
	.string "RIPTIDE: Sunk…$"


HoennSeek_Text_SeafoamLeaders:
	.string "MAXIE: That's enough, BLAZE.\p"
	.string "BLAZE: …You came yourself.\p"
	.string "MAXIE: I should have come the day\n"
	.string "you left that letter.\p"
	.string "RIPTIDE: Don't, ARCHIE. Don't you\n"
	.string "do the speech.\p"
	.string "ARCHIE: No speech. Look at the\n"
	.string "sky, RIPTIDE. That's what we\l"
	.string "wanted. Is that somewhere you'd\l"
	.string "want to live?$"


HoennSeek_Text_SeafoamNeverLooked:
	.string "RIPTIDE: …It never even came up to\n"
	.string "look at us.\p"
	.string "ARCHIE: No. It never looked at\n"
	.string "me, either.$"


HoennSeek_Text_SeafoamTraveling:
	.string "RIPTIDE: …It's not even down\n"
	.string "there, is it?\p"
	.string "ARCHIE: No. It's traveling with\n"
	.string "{PLAYER}. Best company it's\l"
	.string "ever had.$"


HoennSeek_Text_SeafoamGoHome:
	.string "MAXIE: We made them like this.\n"
	.string "It's on us to put it right.\p"
	.string "ARCHIE: There's a boat in LILYCOVE\n"
	.string "with nobody at the helm. It's dull\l"
	.string "work, mostly.\p"
	.string "Then once in a while, somebody\n"
	.string "gets to go home because of you.\p"
	.string "MAXIE: And I have forty vents that\n"
	.string "need counting.$"


HoennSeek_Text_SeafoamKeepOrbs:
	.string "MAXIE: Keep the ORBS. Neither of\n"
	.string "us should ever hold them again.\p"
	.string "ARCHIE: On a foggy day out here,\n"
	.string "they'll take you to the titans.\p"
	.string "If anyone should meet those two,\n"
	.string "it's somebody who never wanted to\l"
	.string "use them.$"


HoennSeek_Text_SeafoamKeepOrbsCaught:
	.string "MAXIE: Keep the ORBS. Neither of\n"
	.string "us should ever hold them again.$"


HoennSeek_Text_OrbsReward:
	.string "MAXIE: And this is from both of\n"
	.string "us. ARCHIE wanted to give you\l"
	.string "a boat.$"


HoennSeek_Text_OrbsWallpaper:
	.string "{NARRATION}A new box wallpaper, TWO TEAMS,\n"
	.string "was added to your PC's HOENN set!$"


HoennSeek_Text_OrbsReplica:
	.string "MAXIE: Take BLAZE's copy, too. It\n"
	.string "never did anything but look good\l"
	.string "on a shelf.$"


HoennSeek_Text_OrbsRewardLater:
	.string "MAXIE: I have something for you,\n"
	.string "but your BAG is full. Find me on\l"
	.string "MT. PYRE when it isn't.$"


@ ---------------------------------------------------------------- afterwards

HoennSeek_EventScript_BlazeCamp::
	lock
	faceplayer
	setspeaker HoennSeek_Text_NameBlaze
	msgbox HoennSeek_Text_BlazeCamp, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_RiptideHideout::
	lock
	faceplayer
	setspeaker HoennSeek_Text_NameRiptide
	call HoennSeek_EventScript_TempleRiptideHideout @ H76, may end here (hoenn_stories_temple.inc)
	msgbox HoennSeek_Text_RiptideHideout, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_BlazeCamp:
	.string "Vent thirty-one. Steady.\p"
	.string "…Don't say anything.$"


HoennSeek_Text_RiptideHideout:
	.string "Pulled a kid off a rock this\n"
	.string "morning. He gave me a shell.\p"
	.string "I'm keeping it.$"

