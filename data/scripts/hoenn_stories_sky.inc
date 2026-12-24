@ Hoenn & Seek 2.3: the sky's answer, RAYQUAZA's story after the stolen ORBS (Aidan
@ approved the scenes on Dec 23; hoenn-docs/2.3-scene-drafts-orbs.md, section 1).
@ The states and the engine side are in src/hoenn_stories_sky.c.
@
@   Call       MAY: the WEATHER INSTITUTE's instruments disagree
@   HOENN      the INSTITUTE's scientist, MT. PYRE's old man
@   SKY PILLAR MAXIE and ARCHIE at the door; KYOGRE and GROUDON at the carving
@   The tower  RAYQUAZA comes down in the EMBEDDED TOWER (JOHTO), at noon
@   MT. PYRE   the old man's new ending
@
@ Its battle, the mural's own text and the rules for noon are part 36's
@ (hoenn_lane_b.inc), which hands over to the scenes here.

@ ---------------------------------------------------------------- before SKY PILLAR

HoennSeek_EventScript_CallSky::
	setflag FLAG_HOENN_CALL_SKY
	setspeaker HoennSeek_Text_NameMay
	pokenavcall HoennSeek_Text_CallSky
	goto HoennSeek_EventScript_CallEnd

HoennSeek_Text_CallSky:
	.string "{PLAYER}! It's MAY! The WEATHER\n"
	.string "INSTITUTE is losing its mind!\p"
	.string "It was raining on one side of the\n"
	.string "building and sunny on the other.\l"
	.string "At the same time!\p"
	.string "They say it started when KYOGRE\n"
	.string "and GROUDON ended up with the same\l"
	.string "trainer. So… you, basically. Go\l"
	.string "and see them!$"


@ WEATHER INSTITUTE 2F's scientist, before anything else: once a day while it lasts.
HoennSeek_EventScript_SkyScientist::
	setflag FLAG_HOENN_DAILY_SKY_CHART
	msgbox HoennSeek_Text_SkyScientist, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_SkyScientist:
	.string "You're {PLAYER}? Come and look at\n"
	.string "this chart. Rain here, sun there,\l"
	.string "and they won't mix.\p"
	.string "Those two slept a whole sea apart.\n"
	.string "Now they travel together, and the\l"
	.string "sky doesn't know what to do\l"
	.string "about it.\p"
	.string "But see this green line, high\n"
	.string "above everything? Something is\l"
	.string "flying in circles up there. It's\l"
	.string "been three days, and it won't\l"
	.string "come down.\p"
	.string "It's always over the same spot.\n"
	.string "SKY PILLAR.$"


@ ---------------------------------------------------------------- SKY PILLAR, outside

@ MAXIE (13,8) and ARCHIE (15,8), on either side of the way to the door.
HoennSeek_EventScript_PillarLeaders::
	lockall
	applymovement LOCALID_HOENN_PILLAR_MAXIE, Common_Movement_FacePlayer
	applymovement LOCALID_HOENN_PILLAR_ARCHIE, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_ge VAR_HOENN_SKY_STATE, HOENN_SKY_SHOWN, HoennSeek_EventScript_PillarLeadersAfter
	msgbox HoennSeek_Text_PillarLeaders, MSGBOX_DEFAULT
	checkspecies SPECIES_KYOGRE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_PillarLeadersMissing
	checkspecies SPECIES_GROUDON
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_PillarLeadersMissing
	msgbox HoennSeek_Text_PillarLeadersGo, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_PillarLeadersEnd
HoennSeek_EventScript_PillarLeadersMissing:
	msgbox HoennSeek_Text_PillarLeadersMissing, MSGBOX_DEFAULT
HoennSeek_EventScript_PillarLeadersEnd:
	closemessage
	applymovement LOCALID_HOENN_PILLAR_MAXIE, Common_Movement_FaceUp
	applymovement LOCALID_HOENN_PILLAR_ARCHIE, Common_Movement_FaceUp
	waitmovement 0
	releaseall
	end

@ They saw it go over. Then they walk home, to MT. PYRE.
HoennSeek_EventScript_PillarLeadersAfter:
	msgbox HoennSeek_Text_PillarLeadersAfter, MSGBOX_DEFAULT
	closemessage
	setvar VAR_HOENN_SKY_STATE, HOENN_SKY_WEST
	setvar VAR_0x8004, LOCALID_HOENN_PILLAR_ARCHIE
	setvar VAR_0x8005, HOENN_LEAVE_WALK
	call HoennSeek_EventScript_LeaveOffScreen
	setvar VAR_0x8004, LOCALID_HOENN_PILLAR_MAXIE
	setvar VAR_0x8005, HOENN_LEAVE_WALK
	call HoennSeek_EventScript_LeaveOffScreen
	clearflag FLAG_HOENN_HIDE_SUMMIT_LEADERS
	releaseall
	end

HoennSeek_Text_PillarLeaders:
	.string "ARCHIE: There you are, champ. The\n"
	.string "sky's been making faces at us\l"
	.string "all morning.\p"
	.string "MAXIE: The last time RAYQUAZA came\n"
	.string "down, it came to stop what we\l"
	.string "had started.\p"
	.string "ARCHIE: Never got to thank it.\n"
	.string "It's hard to thank somebody who's\l"
	.string "roaring at you.$"


HoennSeek_Text_PillarLeadersGo:
	.string "MAXIE: We'll wait down here. That\n"
	.string "climb isn't ours to make.\p"
	.string "But take both of them up with you.\n"
	.string "It should see them side by side.$"


HoennSeek_Text_PillarLeadersMissing:
	.string "MAXIE: You'll want KYOGRE and\n"
	.string "GROUDON with you, both of them.\p"
	.string "Go and get them. We'll be here.$"


HoennSeek_Text_PillarLeadersAfter:
	.string "ARCHIE: We saw it! It went right\n"
	.string "over our heads! I waved. Do you\l"
	.string "think it saw me wave?\p"
	.string "MAXIE: He shouted “thank you” at\n"
	.string "it. Everyone in PACIFIDLOG\l"
	.string "heard him.\p"
	.string "ARCHIE: You said it too.\p"
	.string "MAXIE: …Quietly.$"


@ ---------------------------------------------------------------- SKY PILLAR, the carving

@ From HoennSeek_EventScript_SkyPillarMural (hoenn_lane_b.inc), after the carving's
@ own words. You can only read it from (14,15), so everyone's place is fixed: KYOGRE
@ (12,16) and GROUDON (16,16) on either side, RAYQUAZA over the wall in front of you.
HoennSeek_EventScript_SkyMeeting::
	checkspecies SPECIES_KYOGRE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_SkyPillarMuralDull
	checkspecies SPECIES_GROUDON
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_SkyPillarMuralDull
	goto_if_set FLAG_HOENN_GOT_JADE_ORB, HoennSeek_EventScript_SkyMeetingStarts
	checkitemspace ITEM_JADE_ORB
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
HoennSeek_EventScript_SkyMeetingStarts:
	closemessage
	hidefollower
	call HoennSeek_EventScript_SkyTitansOut
	setweather WEATHER_DOWNPOUR
	doweather
	delay 60
	setweather WEATHER_DROUGHT
	doweather
	delay 60
	msgbox HoennSeek_Text_SkyTitansStare, MSGBOX_DEFAULT
	closemessage
	setweather WEATHER_DOWNPOUR
	doweather
	delay 40
	msgbox HoennSeek_Text_SkyRainAndSun, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 1
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	setweather WEATHER_NONE
	doweather
	waitmoncry
	delay 150 @ the last drops, before the words say it's quiet
	msgbox HoennSeek_Text_SkyQuiet, MSGBOX_DEFAULT
	closemessage
	setobjectxyperm LOCALID_HOENN_PILLAR_RAYQUAZA, 14, 7
	addobject LOCALID_HOENN_PILLAR_RAYQUAZA
	applymovement LOCALID_HOENN_PILLAR_RAYQUAZA, HoennSeek_Movement_SkyRayquazaComes
	waitmovement 0
	delay 30
	playse SE_PIN
	applymovement LOCALID_HOENN_PILLAR_KYOGRE, Common_Movement_ExclamationMark
	applymovement LOCALID_HOENN_PILLAR_GROUDON, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox HoennSeek_Text_SkyLooks, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_PILLAR_KYOGRE, HoennSeek_Movement_SkyKyogreCloser
	applymovement LOCALID_HOENN_PILLAR_GROUDON, HoennSeek_Movement_SkyGroudonCloser
	waitmovement 0
	msgbox HoennSeek_Text_SkyCloser, MSGBOX_DEFAULT
	closemessage
	call_if_unset FLAG_HOENN_GOT_JADE_ORB, HoennSeek_EventScript_SkyJadeOrb
	waitse
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	waitmoncry
	applymovement LOCALID_HOENN_PILLAR_RAYQUAZA, HoennSeek_Movement_SkyRayquazaGoesWest
	waitmovement 0
	removeobject LOCALID_HOENN_PILLAR_RAYQUAZA
	fadeinbgm 1
	msgbox HoennSeek_Text_SkyShowsTheWay, MSGBOX_DEFAULT
	closemessage
	playse SE_BALL
	removeobject LOCALID_HOENN_PILLAR_KYOGRE
	delay 20
	playse SE_BALL
	removeobject LOCALID_HOENN_PILLAR_GROUDON
	delay 20
	setvar VAR_HOENN_SKY_STATE, HOENN_SKY_SHOWN
	goto HoennSeek_EventScript_LaneBRelease

HoennSeek_EventScript_SkyJadeOrb:
	msgbox HoennSeek_Text_SkyEyeGlows, MSGBOX_DEFAULT
	giveitem ITEM_JADE_ORB
	setflag FLAG_HOENN_GOT_JADE_ORB
	closemessage
	return

@ Out of their BALLS, one after the other, looking at each other past you.
HoennSeek_EventScript_SkyTitansOut:
	playse SE_BALL_OPEN
	addobject LOCALID_HOENN_PILLAR_KYOGRE
	turnobject LOCALID_HOENN_PILLAR_KYOGRE, DIR_EAST
	playmoncry SPECIES_KYOGRE, CRY_MODE_NORMAL
	waitmoncry
	playse SE_BALL_OPEN
	addobject LOCALID_HOENN_PILLAR_GROUDON
	turnobject LOCALID_HOENN_PILLAR_GROUDON, DIR_WEST
	playmoncry SPECIES_GROUDON, CRY_MODE_NORMAL
	waitmoncry
	return

@ The small extra: with all three in the party, once RAYQUAZA is yours. They rest
@ here, each looking its own way, until you leave the roof.
HoennSeek_EventScript_SkyTrioRests::
	goto_if_unset FLAG_HOENN_HIDE_SKY_TRIO, HoennSeek_EventScript_SkyTrioText
	checkspecies SPECIES_KYOGRE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_SkyPillarMuralEmpty
	checkspecies SPECIES_GROUDON
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_SkyPillarMuralEmpty
	checkspecies SPECIES_RAYQUAZA
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_SkyPillarMuralEmpty
	closemessage
	hidefollower
	clearflag FLAG_HOENN_HIDE_SKY_TRIO
	setobjectxyperm LOCALID_HOENN_PILLAR_RAYQUAZA, 14, 13
	call HoennSeek_EventScript_SkyTitansOut
	playse SE_BALL_OPEN
	addobject LOCALID_HOENN_PILLAR_RAYQUAZA
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_NORMAL
	waitmoncry
	turnobject LOCALID_HOENN_PILLAR_KYOGRE, DIR_WEST
	turnobject LOCALID_HOENN_PILLAR_GROUDON, DIR_EAST
	delay 30
	goto HoennSeek_EventScript_SkyTrioText
@ Any of the three, while they rest.
HoennSeek_EventScript_SkyTrio::
	lockall
HoennSeek_EventScript_SkyTrioText:
	msgbox HoennSeek_Text_SkyTrioRests, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_LaneBRelease

@ RAYQUAZA's cutscene sprite: “walking” up is its flying frame, right is the raised
@ coil. slide_* would pick a frame of its own, so the animation is held.
HoennSeek_Movement_SkyRayquazaComes:
	walk_in_place_faster_up
	disable_anim
	slide_down
	slide_down
	slide_down
	walk_fast_down
	walk_down
	walk_slow_down
	restore_anim
	walk_in_place_right
	step_end
HoennSeek_Movement_SkyRayquazaGoesWest:
	walk_in_place_faster_up
	disable_anim
	walk_up
	walk_fast_left
	slide_left
	slide_left
	slide_left
	slide_left
	slide_left
	slide_left
	slide_left
	slide_left
	slide_left
	slide_left
	step_end
HoennSeek_Movement_SkyKyogreCloser:
	walk_slow_right
	step_end
HoennSeek_Movement_SkyGroudonCloser:
	lock_facing_direction
	walk_slow_up
	unlock_facing_direction
	step_end

HoennSeek_Text_SkyTitansStare:
	.string "KYOGRE and GROUDON stare at each\n"
	.string "other. Neither one moves.$"


HoennSeek_Text_SkyRainAndSun:
	.string "The rain falls harder. The sun\n"
	.string "burns hotter.$"


HoennSeek_Text_SkyQuiet:
	.string "Everything goes quiet. Something\n"
	.string "has passed between you and\l"
	.string "the sun.$"


HoennSeek_Text_SkyLooks:
	.string "RAYQUAZA looks at the two of them.\n"
	.string "Then it looks at you, for a\l"
	.string "long time.$"


HoennSeek_Text_SkyCloser:
	.string "KYOGRE and GROUDON don't fight.\n"
	.string "They've both moved a little closer\l"
	.string "to you.$"


HoennSeek_Text_SkyEyeGlows:
	.string "The green stone slips out of the\n"
	.string "carving and into your hands.$"


HoennSeek_Text_SkyShowsTheWay:
	.string "The JADE ORB hums. It feels like a\n"
	.string "clear sky.\p"
	.string "A tower in a cliff by a western\n"
	.string "sea, under a noon sun… It isn't\l"
	.string "leaving. It's showing you where\l"
	.string "to go.$"


HoennSeek_Text_SkyTrioRests:
	.string "None of them is looking at the\n"
	.string "others. They're all looking at\l"
	.string "the view.$"


@ ---------------------------------------------------------------- the EMBEDDED TOWER

@ From the map's OnTransition, after HoennLegendState decided RAYQUAZA is there. The
@ first time in this story it isn't lying in wait: it comes down once you walk in.
HoennSeek_EventScript_SkyTowerArm::
	goto_if_eq VAR_HOENN_SKY_STATE, HOENN_SKY_NOT_STARTED, Common_EventScript_NopReturn
	goto_if_set FLAG_HOENN_SKY_TOWER_SEEN, Common_EventScript_NopReturn
	goto_if_set FLAG_HOENN_HIDE_RAYQUAZA, Common_EventScript_NopReturn
	setflag FLAG_HOENN_HIDE_RAYQUAZA
	setobjectxyperm LOCALID_EMBEDDEDRAYQUAZA, 14, 9
	setvar VAR_TEMP_1, 1
	return

@ Triggers across the chamber's mouth, (13,22) to (15,22).
HoennSeek_EventScript_SkyTower::
	lockall
	setvar VAR_TEMP_1, 0
	setflag FLAG_HOENN_SKY_TOWER_SEEN
	hidefollower
	fadeoutbgm 1
	msgbox HoennSeek_Text_SkyNoon, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_0x8008, VAR_0x8009
	applymovement LOCALID_PLAYER, HoennSeek_Movement_SkyTowerWalkIn
	waitmovement 0
	call_if_eq VAR_0x8008, 13, HoennSeek_EventScript_SkyTowerFromLeft
	call_if_eq VAR_0x8008, 15, HoennSeek_EventScript_SkyTowerFromRight
	msgbox HoennSeek_Text_SkyHeldUp, MSGBOX_DEFAULT
	closemessage
	playse SE_M_MOONLIGHT
	special HoennSkyLight
	waitstate
	clearflag FLAG_HOENN_HIDE_RAYQUAZA
	addobject LOCALID_EMBEDDEDRAYQUAZA
	applymovement LOCALID_EMBEDDEDRAYQUAZA, HoennSeek_Movement_SkyTowerDown
	waitmovement 0
	setobjectxyperm LOCALID_EMBEDDEDRAYQUAZA, 14, 16 @ if you run, it stays right here
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	waitmoncry
	msgbox HoennSeek_Text_SkyCameDown, MSGBOX_DEFAULT
	closemessage
	goto HoennSeek_EventScript_RayquazaBattle
HoennSeek_EventScript_SkyTowerFromLeft:
	applymovement LOCALID_PLAYER, HoennSeek_Movement_SkyTowerFromLeft
	waitmovement 0
	return
HoennSeek_EventScript_SkyTowerFromRight:
	applymovement LOCALID_PLAYER, HoennSeek_Movement_SkyTowerFromRight
	waitmovement 0
	return
HoennSeek_Movement_SkyTowerWalkIn:
	walk_up
	walk_up
	walk_up
	step_end
HoennSeek_Movement_SkyTowerFromLeft:
	walk_right
	walk_in_place_faster_up
	step_end
HoennSeek_Movement_SkyTowerFromRight:
	walk_left
	walk_in_place_faster_up
	step_end
HoennSeek_Movement_SkyTowerDown:
	slide_down
	slide_down
	slide_down
	walk_fast_down
	walk_fast_down
	walk_down
	walk_slow_down
	step_end

@ After part 36's battle: caught (it's already gone), or knocked out (it still has
@ to go). When you ran, it stays, and so does this line.
HoennSeek_EventScript_SkyBattleCaught::
	msgbox HoennSeek_Text_SkyCaught, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_LaneBRelease
HoennSeek_EventScript_SkyBattleWon::
	applymovement LOCALID_EMBEDDEDRAYQUAZA, HoennSeek_Movement_SkyTowerUp
	waitmovement 0
	removeobject LOCALID_EMBEDDEDRAYQUAZA
	msgbox HoennSeek_Text_SkyKnockedOut, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_LaneBRelease
HoennSeek_EventScript_SkyBattleRan::
	msgbox HoennSeek_Text_SkyRan, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_LaneBRelease
HoennSeek_Movement_SkyTowerUp:
	lock_facing_direction
	walk_slow_up
	walk_up
	walk_fast_up
	slide_up
	slide_up
	slide_up
	slide_up
	slide_up
	slide_up
	unlock_facing_direction
	step_end

HoennSeek_Text_SkyNoon:
	.string "It's noon. The wind drops. Even\n"
	.string "the sea below the cliff has\l"
	.string "gone still.$"


HoennSeek_Text_SkyHeldUp:
	.string "{PLAYER} held up the JADE ORB.$"


HoennSeek_Text_SkyCameDown:
	.string "There's no fight here for it to\n"
	.string "stop. RAYQUAZA came down anyway.\p"
	.string "It wants to see for itself who\n"
	.string "stands between the sea and\l"
	.string "the land.$"


HoennSeek_Text_SkyCaught:
	.string "The BALL is warm, like stone in\n"
	.string "the sun. Outside, the wind picks\l"
	.string "up again.$"


HoennSeek_Text_SkyKnockedOut:
	.string "RAYQUAZA uncoils and rises,\n"
	.string "without any hurry.\p"
	.string "It hasn't made up its mind yet.\n"
	.string "Perhaps at another noon…$"


HoennSeek_Text_SkyRan:
	.string "RAYQUAZA stays where it is,\n"
	.string "watching you. It can wait.$"


@ ---------------------------------------------------------------- MT. PYRE

@ From HoennSeek_EventScript_PyreOldMan, once the ORB story is over.
HoennSeek_EventScript_SkyOldMan::
	goto_if_eq VAR_HOENN_SKY_STATE, HOENN_SKY_DONE, HoennSeek_EventScript_SkyOldManTale
	goto_if_eq VAR_HOENN_SKY_STATE, HOENN_SKY_OWED, HoennSeek_EventScript_SkyOldManOwes
	goto_if_eq VAR_HOENN_SKY_STATE, HOENN_SKY_ENDING, HoennSeek_EventScript_SkyEnding
	goto_if_eq VAR_HOENN_SKY_STATE, HOENN_SKY_RESTLESS, HoennSeek_EventScript_SkyOldManLegend
	goto HoennSeek_EventScript_PyreOldManAfter
HoennSeek_EventScript_SkyOldManTale:
	msgbox HoennSeek_Text_SkyNewTale, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_LaneBRelease
HoennSeek_EventScript_SkyOldManLegend:
	msgbox HoennSeek_Text_SkyOldManLegend, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_LaneBRelease
HoennSeek_EventScript_SkyOldManOwes:
	msgbox HoennSeek_Text_SkyOldManOwes, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SkyReward

HoennSeek_EventScript_SkyEnding:
	goto_if_set FLAG_HOENN_HIDE_SUMMIT_LEADERS, HoennSeek_EventScript_PyreOldManAfter
	hidefollower
	applymovement LOCALID_HOENN_SUMMIT_MAXIE, HoennSeek_Movement_OrbsMaxieComes
	applymovement LOCALID_HOENN_SUMMIT_ARCHIE, HoennSeek_Movement_OrbsArchieComes
	waitmovement LOCALID_HOENN_SUMMIT_MAXIE
	waitmovement LOCALID_HOENN_SUMMIT_ARCHIE
	msgbox HoennSeek_Text_SkyEnding, MSGBOX_DEFAULT
	closemessage
	setvar VAR_HOENN_SKY_STATE, HOENN_SKY_OWED
	applymovement LOCALID_HOENN_SUMMIT_MAXIE, HoennSeek_Movement_OrbsMaxieBack
	applymovement LOCALID_HOENN_SUMMIT_ARCHIE, HoennSeek_Movement_OrbsArchieBack
	waitmovement LOCALID_HOENN_SUMMIT_MAXIE
	waitmovement LOCALID_HOENN_SUMMIT_ARCHIE
HoennSeek_EventScript_SkyReward:
	checkitemspace ITEM_STAR_PIECE, 3
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_SkyNoRoom
	giveitem ITEM_STAR_PIECE, 3
	setvar VAR_HOENN_SKY_STATE, HOENN_SKY_DONE
	goto HoennSeek_EventScript_LaneBRelease
HoennSeek_EventScript_SkyNoRoom:
	msgbox HoennSeek_Text_SkyNoRoom, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_LaneBRelease

HoennSeek_Text_SkyOldManLegend:
	.string "The sea and the land are both with\n"
	.string "you now. I never thought I'd say\l"
	.string "that to anyone.\p"
	.string "When those two fought, a third one\n"
	.string "came down from the sky and\l"
	.string "stopped them.\p"
	.string "It didn't take a side. It only\n"
	.string "wanted quiet.\p"
	.string "It must be wondering which of them\n"
	.string "you'll side with. Go up SKY PILLAR\l"
	.string "and show it.$"


HoennSeek_Text_SkyEnding:
	.string "OLD MAN: All three. The sea, the\n"
	.string "land and the sky, in one pair\l"
	.string "of hands.\p"
	.string "I've told that legend for fifty\n"
	.string "years, and it always ended the\l"
	.string "same way.\p"
	.string "They fought, they were stopped,\n"
	.string "and they went far away from\l"
	.string "each other.\p"
	.string "MAXIE: And how does it end now?\p"
	.string "OLD MAN: With the three of them\n"
	.string "traveling together, I suppose.\l"
	.string "I'll have to practice it.\p"
	.string "ARCHIE: Put us in it! No… on\n"
	.string "second thought, leave us out.\p"
	.string "OLD MAN: Oh, you're in it. You're\n"
	.string "the ones who changed.$"


HoennSeek_Text_SkyNewTale:
	.string "Long ago, the land and the sea\n"
	.string "couldn't share one sky, and the\l"
	.string "sky had to come between them.\p"
	.string "They say it was a trainer from far\n"
	.string "away who asked them to try again.\l"
	.string "And that time, they did.$"


HoennSeek_Text_SkyNoRoom:
	.string "I have something for you, but your\n"
	.string "BAG is full. I'll keep it here.$"


HoennSeek_Text_SkyOldManOwes:
	.string "I still have something here\n"
	.string "for you.$"

