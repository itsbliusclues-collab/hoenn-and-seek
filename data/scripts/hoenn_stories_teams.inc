@ Hoenn & Seek 2.3: TEAM AQUA and TEAM MAGMA's small stories, H70 to H75 (the
@ design is hoenn-docs/2.3-stories/hoenn-teams.md). They come after the teams'
@ own quests (hoenn_teams.inc) and before the big ORBS story, H69.
@
@   H70 Ride-along at sea     a rescue a week, from the LILYCOVE hideout's desk
@   H71 Core samples          MT. CHIMNEY's camp scientist wants four rocks
@   H72 The apology tour      MAXIE and ARCHIE say sorry in four places
@   H73 The friendly match    you referee on ROUTE 109's beach, then play
@   H74 Grunts out of place   three ex-grunts swap jobs
@   H75 ARCHIE's old SHARPEDO follow it out over ROUTE 124
@
@ HoennUpdateStoriesTeams (src/hoenn_stories_teams.c) puts everyone where the
@ story says on every map load; its header explains the flags. Flags and vars
@ are in constants/hoenn_events_teams.h, journal entries in
@ data/hoenn/journal.json (heard numbers 260 on).

@ ================================================================= H70
@ The dispatcher stands at the top of the water stairs in the hideout (12,9).
@ Which call is out, and how many are done, is in VAR_HOENN_RESCUE: the specials
@ read and write it. One call a week, paid at the desk (that sets the weekly
@ flag), so a call you leave waiting stays the same call until it's solved.
HoennSeek_EventScript_AquaDispatcher::
	lock
	faceplayer
	specialvar VAR_RESULT, HoennRescueState
	goto_if_eq VAR_RESULT, HOENN_RESCUE_SOLVED, HoennSeek_EventScript_DispatchPay
	goto_if_eq VAR_RESULT, HOENN_RESCUE_OUT, HoennSeek_EventScript_DispatchRemind
	goto_if_unset FLAG_HOENN_AQUA_DONE, HoennSeek_EventScript_DispatchNotYet
	goto_if_set FLAG_HOENN_WEEKLY_RESCUE, HoennSeek_EventScript_DispatchWeek
	msgbox HoennSeek_Text_DispatchAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_DispatchNo
	special HoennRescueStart
	msgbox HoennSeek_Text_DispatchGo, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_DispatchCall
HoennSeek_EventScript_DispatchRemind:
	msgbox HoennSeek_Text_DispatchRemind, MSGBOX_DEFAULT
@ The call itself: where, who and what to bring.
HoennSeek_EventScript_DispatchCall:
	specialvar VAR_RESULT, HoennRescueCall
	switch VAR_RESULT
	case HOENN_RESCUE_ROUTE108, HoennSeek_EventScript_DispatchCall0
	case HOENN_RESCUE_ROUTE126, HoennSeek_EventScript_DispatchCall1
	case HOENN_RESCUE_ROUTE124, HoennSeek_EventScript_DispatchCall2
	case HOENN_RESCUE_ROUTE125, HoennSeek_EventScript_DispatchCall3
	case HOENN_RESCUE_ROUTE107, HoennSeek_EventScript_DispatchCall4
	case HOENN_RESCUE_ROUTE129, HoennSeek_EventScript_DispatchCall5
	case HOENN_RESCUE_ROUTE105, HoennSeek_EventScript_DispatchCall6
	msgbox HoennSeek_Text_DispatchCall7, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DispatchCall0:
	msgbox HoennSeek_Text_DispatchCall0, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DispatchCall1:
	msgbox HoennSeek_Text_DispatchCall1, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DispatchCall2:
	msgbox HoennSeek_Text_DispatchCall2, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DispatchCall3:
	msgbox HoennSeek_Text_DispatchCall3, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DispatchCall4:
	msgbox HoennSeek_Text_DispatchCall4, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DispatchCall5:
	msgbox HoennSeek_Text_DispatchCall5, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DispatchCall6:
	msgbox HoennSeek_Text_DispatchCall6, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DispatchNotYet:
	msgbox HoennSeek_Text_DispatchNotYet, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DispatchWeek:
	msgbox HoennSeek_Text_DispatchWeek, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DispatchNo:
	msgbox HoennSeek_Text_DispatchNo, MSGBOX_DEFAULT
	release
	end

@ The pay: DIVE BALLS and a BIG PEARL in turn, a STAR PIECE every fourth week.
@ The first one also gives the desk's old SEA POSTER. Everything is checked for
@ room before anything is given, so nothing is lost to a full BAG or PC.
HoennSeek_EventScript_DispatchPay:
	msgbox HoennSeek_Text_DispatchPay, MSGBOX_DEFAULT
	specialvar VAR_0x8009, HoennRescueReward
	goto_if_eq VAR_0x8009, HOENN_RESCUE_PAY_STAR, HoennSeek_EventScript_DispatchPayStar
	goto_if_eq VAR_0x8009, HOENN_RESCUE_PAY_PEARL, HoennSeek_EventScript_DispatchPayPearl
	checkitemspace ITEM_DIVE_BALL, 10
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	goto_if_ne VAR_0x8009, HOENN_RESCUE_PAY_FIRST, HoennSeek_EventScript_DispatchPayBalls
	checkdecorspace DECOR_SEA_POSTER
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_DispatchNoDecor
	msgbox HoennSeek_Text_DispatchFirst, MSGBOX_DEFAULT
	givedecoration DECOR_SEA_POSTER
HoennSeek_EventScript_DispatchPayBalls:
	giveitem ITEM_DIVE_BALL, 10
	goto HoennSeek_EventScript_DispatchPaid
HoennSeek_EventScript_DispatchPayPearl:
	checkitemspace ITEM_BIG_PEARL
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	giveitem ITEM_BIG_PEARL
	goto HoennSeek_EventScript_DispatchPaid
HoennSeek_EventScript_DispatchPayStar:
	checkitemspace ITEM_STAR_PIECE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_DispatchFourth, MSGBOX_DEFAULT
	giveitem ITEM_STAR_PIECE
HoennSeek_EventScript_DispatchPaid:
	special HoennRescuePaid
	setflag FLAG_HOENN_WEEKLY_RESCUE
	msgbox HoennSeek_Text_DispatchThanks, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DispatchNoDecor:
	msgbox HoennSeek_Text_DispatchNoDecor, MSGBOX_DEFAULT
	release
	end

@ ---- The eight calls. Each is one object in the water, out only while its call
@ is (FLAG_HOENN_HIDE_RESCUE). Two are taken to shore, three are a battle (you
@ can't catch what's hurting someone, so the ball's off) and three need an item.

@ A swimmer with a cramp.
HoennSeek_EventScript_Rescue108::
	lock
	faceplayer
	msgbox HoennSeek_Text_Rescue108, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_Rescue108No
	call HoennSeek_EventScript_RescueTakeAway
	msgbox HoennSeek_Text_Rescue108Done, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_Rescue108No:
	msgbox HoennSeek_Text_Rescue108No, MSGBOX_DEFAULT
	release
	end

@ A boy on a sandbar.
HoennSeek_EventScript_Rescue124::
	lock
	faceplayer
	msgbox HoennSeek_Text_Rescue124, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_Rescue124No
	call HoennSeek_EventScript_RescueTakeAway
	msgbox HoennSeek_Text_Rescue124Done, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_Rescue124No:
	msgbox HoennSeek_Text_Rescue124No, MSGBOX_DEFAULT
	release
	end

@ A TENTACRUEL in a fishing boat's nets.
HoennSeek_EventScript_Rescue126::
	lock
	msgbox HoennSeek_Text_Rescue126, MSGBOX_DEFAULT
	setvar VAR_0x8004, SPECIES_TENTACRUEL
	call HoennSeek_EventScript_RescueBattle
	msgbox HoennSeek_Text_Rescue126Done, MSGBOX_DEFAULT
	call HoennSeek_EventScript_RescueTakeAway
	release
	end

@ A diver, and a SHARPEDO under her.
HoennSeek_EventScript_Rescue125::
	lock
	faceplayer
	msgbox HoennSeek_Text_Rescue125, MSGBOX_DEFAULT
	setvar VAR_0x8004, SPECIES_SHARPEDO
	call HoennSeek_EventScript_RescueBattle
	msgbox HoennSeek_Text_Rescue125Done, MSGBOX_DEFAULT
	call HoennSeek_EventScript_RescueTakeAway
	release
	end

@ A GYARADOS and a boat.
HoennSeek_EventScript_Rescue122::
	lock
	msgbox HoennSeek_Text_Rescue122, MSGBOX_DEFAULT
	setvar VAR_0x8004, SPECIES_GYARADOS
	call HoennSeek_EventScript_RescueBattle
	msgbox HoennSeek_Text_Rescue122Done, MSGBOX_DEFAULT
	call HoennSeek_EventScript_RescueTakeAway
	release
	end

@ A boat to tow: an ESCAPE ROPE.
HoennSeek_EventScript_Rescue107::
	lock
	msgbox HoennSeek_Text_Rescue107, MSGBOX_DEFAULT
	checkitem ITEM_ESCAPE_ROPE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_Rescue107No
	msgbox HoennSeek_Text_Rescue107Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_Rescue107No
	removeitem ITEM_ESCAPE_ROPE
	call HoennSeek_EventScript_RescueTakeAway
	msgbox HoennSeek_Text_Rescue107Done, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_Rescue107No:
	msgbox HoennSeek_Text_Rescue107No, MSGBOX_DEFAULT
	release
	end

@ A TENTACOOL sting: an ANTIDOTE or a PECHA BERRY.
HoennSeek_EventScript_Rescue129::
	lock
	faceplayer
	msgbox HoennSeek_Text_Rescue129, MSGBOX_DEFAULT
	checkitem ITEM_ANTIDOTE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_Rescue129Pecha
	msgbox HoennSeek_Text_Rescue129AskAntidote, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_Rescue129Pecha
	removeitem ITEM_ANTIDOTE
	goto HoennSeek_EventScript_Rescue129Done
HoennSeek_EventScript_Rescue129Pecha:
	checkitem ITEM_PECHA_BERRY
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_Rescue129No
	msgbox HoennSeek_Text_Rescue129AskPecha, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_Rescue129No
	removeitem ITEM_PECHA_BERRY
HoennSeek_EventScript_Rescue129Done:
	msgbox HoennSeek_Text_Rescue129Done, MSGBOX_DEFAULT
	call HoennSeek_EventScript_RescueTakeAway
	release
	end
HoennSeek_EventScript_Rescue129No:
	msgbox HoennSeek_Text_Rescue129No, MSGBOX_DEFAULT
	release
	end

@ An old man who rowed too far: any of three drinks.
HoennSeek_EventScript_Rescue105::
	lock
	msgbox HoennSeek_Text_Rescue105, MSGBOX_DEFAULT
	checkitem ITEM_FRESH_WATER
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_Rescue105Soda
	msgbox HoennSeek_Text_Rescue105AskWater, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_Rescue105Soda
	removeitem ITEM_FRESH_WATER
	goto HoennSeek_EventScript_Rescue105Done
HoennSeek_EventScript_Rescue105Soda:
	checkitem ITEM_SODA_POP
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_Rescue105Lemonade
	msgbox HoennSeek_Text_Rescue105AskSoda, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_Rescue105Lemonade
	removeitem ITEM_SODA_POP
	goto HoennSeek_EventScript_Rescue105Done
HoennSeek_EventScript_Rescue105Lemonade:
	checkitem ITEM_LEMONADE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_Rescue105No
	msgbox HoennSeek_Text_Rescue105AskLemonade, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_Rescue105No
	removeitem ITEM_LEMONADE
HoennSeek_EventScript_Rescue105Done:
	msgbox HoennSeek_Text_Rescue105Done, MSGBOX_DEFAULT
	call HoennSeek_EventScript_RescueTakeAway
	release
	end
HoennSeek_EventScript_Rescue105No:
	msgbox HoennSeek_Text_Rescue105No, MSGBOX_DEFAULT
	release
	end

@ The battle: species in VAR_0x8004. Returns only if you won; after a run it
@ ends the talk, and the call stays open.
HoennSeek_EventScript_RescueBattle:
	closemessage
	playmoncry VAR_0x8004, CRY_MODE_NORMAL
	waitmoncry
	setflag FLAG_NO_WILD_CATCHING
	special HoennSetupScaledWildBattle
	dowildbattle
	clearflag FLAG_NO_WILD_CATCHING
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, HoennSeek_EventScript_RescueStillThere
	return
HoennSeek_EventScript_RescueStillThere:
	msgbox HoennSeek_Text_RescueStillThere, MSGBOX_DEFAULT
	release
	end

@ They're gone when the screen comes back: taken ashore, or home on their own.
HoennSeek_EventScript_RescueTakeAway:
	special HoennRescueSolved
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	delay 30
	fadescreenswapbuffers FADE_FROM_BLACK
	return

@ ================================================================= H71
@ The camp scientist's hint wrapper calls this first (npc_hints.json): it ends
@ the talk while the story has something to say, and returns otherwise.
HoennSeek_EventScript_CoreSamples::
	goto_if_unset FLAG_HOENN_MAGMA_DONE, HoennSeek_EventScript_CoresReturn
	goto_if_set FLAG_HOENN_CORES_DONE, HoennSeek_EventScript_CoresReturn
	lock
	faceplayer
	goto_if_unset FLAG_HOENN_CORES_TOLD, HoennSeek_EventScript_CoresAsk
	specialvar VAR_RESULT, HoennCoreSamples
	goto_if_eq VAR_RESULT, HOENN_CORES_COUNT, HoennSeek_EventScript_CoresAll
	buffernumberstring STR_VAR_1, VAR_RESULT
	msgbox HoennSeek_Text_CoresSoFar, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_CoresAsk:
	msgbox HoennSeek_Text_CoresAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_CORES_TOLD
	release
	end
HoennSeek_EventScript_CoresAll:
	setvar VAR_0x8009, ITEM_STAR_PIECE
	setvar VAR_0x800A, 2
	setvar VAR_0x800B, ITEM_HEAT_ROCK
	call HoennSeek_EventScript_TeamsRoomForTwo
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_CoresAll, MSGBOX_DEFAULT
	giveitem ITEM_STAR_PIECE, 2
	giveitem ITEM_HEAT_ROCK
	setflag FLAG_HOENN_CORES_DONE
	msgbox HoennSeek_Text_CoresAfter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_CoresReturn:
	return

@ Is there room for VAR_0x800A of item VAR_0x8009 and one of VAR_0x800B, both at
@ once? Two checkitemspace in a row would each count the pocket's last free slot,
@ so the first item is really put in the BAG while the second is checked.
HoennSeek_EventScript_TeamsRoomForTwo:
	checkitemspace VAR_0x8009, VAR_0x800A
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_CoresReturn
	additem VAR_0x8009, VAR_0x800A
	checkitemspace VAR_0x800B
	copyvar VAR_0x8008, VAR_RESULT
	removeitem VAR_0x8009, VAR_0x800A
	copyvar VAR_RESULT, VAR_0x8008
	return

@ Three samples are signs on the rock; before he asks and after you've taken
@ one, they only describe it.
HoennSeek_EventScript_CoreFiery::
	lockall
	goto_if_unset FLAG_HOENN_CORES_TOLD, HoennSeek_EventScript_CoreFieryIdle
	goto_if_set FLAG_HOENN_CORE_FIERY, HoennSeek_EventScript_CoreFieryIdle
	playse SE_M_ROCK_THROW
	msgbox HoennSeek_Text_CoreFiery, MSGBOX_DEFAULT
	setflag FLAG_HOENN_CORE_FIERY
	releaseall
	end
HoennSeek_EventScript_CoreFieryIdle:
	msgbox HoennSeek_Text_CoreFieryIdle, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_CoreJagged::
	lockall
	goto_if_unset FLAG_HOENN_CORES_TOLD, HoennSeek_EventScript_CoreJaggedIdle
	goto_if_set FLAG_HOENN_CORE_JAGGED, HoennSeek_EventScript_CoreJaggedIdle
	playse SE_M_ROCK_THROW
	msgbox HoennSeek_Text_CoreJagged, MSGBOX_DEFAULT
	setflag FLAG_HOENN_CORE_JAGGED
	releaseall
	end
HoennSeek_EventScript_CoreJaggedIdle:
	msgbox HoennSeek_Text_CoreJaggedIdle, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_CoreMeteor::
	lockall
	goto_if_unset FLAG_HOENN_CORES_TOLD, HoennSeek_EventScript_CoreMeteorIdle
	goto_if_set FLAG_HOENN_CORE_METEOR, HoennSeek_EventScript_CoreMeteorIdle
	playse SE_M_ROCK_THROW
	msgbox HoennSeek_Text_CoreMeteor, MSGBOX_DEFAULT
	setflag FLAG_HOENN_CORE_METEOR
	releaseall
	end
HoennSeek_EventScript_CoreMeteorIdle:
	msgbox HoennSeek_Text_CoreMeteorIdle, MSGBOX_DEFAULT
	releaseall
	end

@ The fourth: ROUTE 113's digger, who takes you for a spy. His ash is the sample.
HoennSeek_EventScript_AshSpy::
	lock
	faceplayer
	msgbox HoennSeek_Text_SpyIntro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_JACKI_2
	trainerbattle_no_intro TRAINER_JACKI_2, HoennSeek_Text_SpyDefeat
	msgbox HoennSeek_Text_SpyAfter, MSGBOX_DEFAULT
	setflag FLAG_HOENN_CORE_ASH
	playfanfare MUS_OBTAIN_ITEM
	msgbox HoennSeek_Text_SpyGot, MSGBOX_DEFAULT
	waitfanfare
	msgbox HoennSeek_Text_SpyGone, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, LOCALID_HOENN_ASH_SPY
	setvar VAR_0x8005, HOENN_LEAVE_WALK
	call HoennSeek_EventScript_LeaveOffScreen
	release
	end

@ ================================================================= H72
@ Called from the summit's rematch script (hoenn_teams.inc) while
@ VAR_HOENN_TOUR is 0. On YES they leave for the first stop, and are away from
@ MT. PYRE, MT. CHIMNEY and the hideout until the tour ends.
HoennSeek_EventScript_TourStart::
	goto_if_ne VAR_HOENN_TOUR, HOENN_TOUR_NONE, HoennSeek_EventScript_TourReturn
	specialvar VAR_RESULT, HoennTeamsOrbsRunning @ H69 keeps them busy
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_TourReturn
	setflag FLAG_HOENN_HEARD_APOLOGY_TOUR
	msgbox HoennSeek_Text_TourAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_TourNo
	msgbox HoennSeek_Text_TourGo, MSGBOX_DEFAULT
	setvar VAR_HOENN_TOUR, HOENN_TOUR_INSTITUTE
	setflag FLAG_HOENN_TOUR_AWAY
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_SUMMIT_MAXIE
	removeobject LOCALID_HOENN_SUMMIT_ARCHIE
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end
HoennSeek_EventScript_TourNo:
	msgbox HoennSeek_Text_TourNo, MSGBOX_DEFAULT
HoennSeek_EventScript_TourReturn:
	return

@ Stop 1, the WEATHER INSTITUTE: ARCHIE, and the researcher by the plants (2,11).
HoennSeek_EventScript_TourInstitute::
	lock
	faceplayer
	msgbox HoennSeek_Text_Tour1Archie, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_TOUR1_ARCHIE, Common_Movement_FaceLeft
	applymovement LOCALID_HOENN_TOUR1_MAXIE, Common_Movement_FaceLeft
	applymovement LOCALID_HOENN_TOUR_RESEARCHER, Common_Movement_FaceRight
	waitmovement LOCALID_HOENN_TOUR_RESEARCHER
	msgbox HoennSeek_Text_Tour1Man, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_Tour1End, MSGBOX_DEFAULT
	setvar VAR_HOENN_TOUR, HOENN_TOUR_SPACE_CENTER
	setvar VAR_0x8006, LOCALID_HOENN_TOUR1_MAXIE
	setvar VAR_0x8007, LOCALID_HOENN_TOUR1_ARCHIE
	goto HoennSeek_EventScript_TourLeave

@ Stop 2, MOSSDEEP's SPACE CENTER: MAXIE, and the scientist at the desk (2,2).
HoennSeek_EventScript_TourSpaceCenter::
	lock
	faceplayer
	msgbox HoennSeek_Text_Tour2Maxie, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_TOUR2_MAXIE, Common_Movement_FaceLeft
	applymovement LOCALID_HOENN_TOUR2_ARCHIE, Common_Movement_FaceLeft
	applymovement LOCALID_SPACE_CENTER_1F_SCIENTIST_2, Common_Movement_FaceRight
	waitmovement LOCALID_SPACE_CENTER_1F_SCIENTIST_2
	msgbox HoennSeek_Text_Tour2Man, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_Tour2End, MSGBOX_DEFAULT
	setvar VAR_HOENN_TOUR, HOENN_TOUR_SOOTOPOLIS
	setvar VAR_0x8006, LOCALID_HOENN_TOUR2_MAXIE
	setvar VAR_0x8007, LOCALID_HOENN_TOUR2_ARCHIE
	goto HoennSeek_EventScript_TourLeave

@ Stop 3, SOOTOPOLIS: both, and the worker on the east shore (44,40).
HoennSeek_EventScript_TourSootopolis::
	lock
	faceplayer
	msgbox HoennSeek_Text_Tour3Archie, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_TOUR3_ARCHIE, Common_Movement_FaceRight
	applymovement LOCALID_HOENN_TOUR3_MAXIE, Common_Movement_FaceRight
	waitmovement LOCALID_HOENN_TOUR3_MAXIE
	msgbox HoennSeek_Text_Tour3Man, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	playse SE_M_STRENGTH
	waitse
	msgbox HoennSeek_Text_Tour3Work, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox HoennSeek_Text_Tour3End, MSGBOX_DEFAULT
	setvar VAR_HOENN_TOUR, HOENN_TOUR_MUSEUM
	setvar VAR_0x8006, LOCALID_HOENN_TOUR3_MAXIE
	setvar VAR_0x8007, LOCALID_HOENN_TOUR3_ARCHIE
	goto HoennSeek_EventScript_TourLeave

@ Stop 4, SLATEPORT's museum: both, and the desk's attendant. They leave the way
@ in past them free (10,5). The rewards need room, so that's asked before the
@ scene.
HoennSeek_EventScript_TourMuseum::
	lock
	faceplayer
	setvar VAR_0x8009, ITEM_LEFTOVERS
	setvar VAR_0x800A, 1
	setvar VAR_0x800B, ITEM_SAFETY_GOGGLES
	call HoennSeek_EventScript_TeamsRoomForTwo
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_TourFull
	msgbox HoennSeek_Text_Tour4Archie, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_TOUR4_ARCHIE, Common_Movement_FaceDown
	applymovement LOCALID_HOENN_TOUR4_MAXIE, Common_Movement_FaceDown
	waitmovement LOCALID_HOENN_TOUR4_MAXIE
	msgbox HoennSeek_Text_Tour4Man, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_Tour4Pay, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_Tour4End, MSGBOX_DEFAULT
	giveitem ITEM_LEFTOVERS
	giveitem ITEM_SAFETY_GOGGLES
	msgbox HoennSeek_Text_Tour4Bye, MSGBOX_DEFAULT
	setvar VAR_HOENN_TOUR, HOENN_TOUR_DONE
	setvar VAR_0x8006, LOCALID_HOENN_TOUR4_MAXIE
	setvar VAR_0x8007, LOCALID_HOENN_TOUR4_ARCHIE
	goto HoennSeek_EventScript_TourLeave
HoennSeek_EventScript_TourFull:
	msgbox HoennSeek_Text_Tour4Full, MSGBOX_DEFAULT
	release
	end

@ MAXIE (VAR_0x8006) and ARCHIE (VAR_0x8007) go behind one fade: you may be
@ standing in their way out, and two people can't share a corridor's way out.
HoennSeek_EventScript_TourLeave:
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_0x8006
	removeobject VAR_0x8007
	playse SE_EXIT
	waitse
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

@ ================================================================= H73
@ The top of ROUTE 109's beach, on the open sand (further down, the beach's own
@ trainers and BRAWLY's weekends already fill the screen). Two rounds to judge (a wrong
@ call is argued about and asked again), then the double. Either of them starts
@ it. Losing the double starts it over.
HoennSeek_EventScript_BeachMatch::
	lock
	faceplayer
	setflag FLAG_HOENN_HEARD_BEACH_MATCH
	msgbox HoennSeek_Text_MatchAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_MatchNo
	closemessage
	applymovement LOCALID_HOENN_MATCH_AQUA, Common_Movement_FaceRight
	applymovement LOCALID_HOENN_MATCH_MAGMA, Common_Movement_FaceLeft
	waitmovement LOCALID_HOENN_MATCH_MAGMA
	msgbox HoennSeek_Text_MatchRound1, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_POOCHYENA, CRY_MODE_ENCOUNTER
	applymovement LOCALID_HOENN_MATCH_POOCHYENA, HoennSeek_Movement_MatchHop
	waitmovement LOCALID_HOENN_MATCH_POOCHYENA
	playse SE_M_BITE
	applymovement LOCALID_HOENN_MATCH_NUMEL, HoennSeek_Movement_MatchShake
	waitmovement LOCALID_HOENN_MATCH_NUMEL
	msgbox HoennSeek_Text_MatchHit1, MSGBOX_DEFAULT
HoennSeek_EventScript_MatchJudge1:
	message HoennSeek_Text_MatchWho
	waitmessage
	dynmultichoice 20, 6, TRUE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_MatchPickAqua, HoennSeek_Text_MatchPickMagma, HoennSeek_Text_MatchPickTie
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_MatchRight1
	msgbox HoennSeek_Text_MatchWrong1, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_MatchJudge1
HoennSeek_EventScript_MatchRight1:
	msgbox HoennSeek_Text_MatchRight1, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_MatchRound2, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_NUMEL, CRY_MODE_ENCOUNTER
	applymovement LOCALID_HOENN_MATCH_NUMEL, HoennSeek_Movement_MatchHop
	waitmovement LOCALID_HOENN_MATCH_NUMEL
	setvar VAR_0x8004, 1 @ vertical pan
	setvar VAR_0x8005, 1 @ horizontal pan
	setvar VAR_0x8006, 8 @ shakes
	setvar VAR_0x8007, 5 @ frames each
	special ShakeCamera
	playse SE_M_EARTHQUAKE
	applymovement LOCALID_HOENN_MATCH_POOCHYENA, HoennSeek_Movement_MatchRoll
	waitmovement LOCALID_HOENN_MATCH_POOCHYENA
	waitstate
	msgbox HoennSeek_Text_MatchHit2, MSGBOX_DEFAULT
HoennSeek_EventScript_MatchJudge2:
	message HoennSeek_Text_MatchWho
	waitmessage
	dynmultichoice 20, 6, TRUE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_MatchPickAqua, HoennSeek_Text_MatchPickMagma, HoennSeek_Text_MatchPickTie
	goto_if_eq VAR_RESULT, 1, HoennSeek_EventScript_MatchRight2
	msgbox HoennSeek_Text_MatchWrong2, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_MatchJudge2
HoennSeek_EventScript_MatchRight2:
	msgbox HoennSeek_Text_MatchRight2, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_MatchTie, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_MatchLater
	special HasEnoughMonsForTrainerDouble
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, HoennSeek_EventScript_MatchNeedTwo
	checkitemspace ITEM_SODA_POP, 12
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	checkitemspace ITEM_SCOPE_LENS
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	cleartrainerflag TRAINER_JACKI_3
	cleartrainerflag TRAINER_JACKI_4
	trainerbattle_two_trainers TRAINER_JACKI_3, HoennSeek_Text_MatchAquaDefeat, TRAINER_JACKI_4, HoennSeek_Text_MatchMagmaDefeat
	msgbox HoennSeek_Text_MatchAfter, MSGBOX_DEFAULT
	giveitem ITEM_SODA_POP, 12
	giveitem ITEM_SCOPE_LENS
	setflag FLAG_HOENN_MATCH_DONE
	msgbox HoennSeek_Text_MatchBye, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_MATCH_AQUA
	removeobject LOCALID_HOENN_MATCH_MAGMA
	removeobject LOCALID_HOENN_MATCH_POOCHYENA
	removeobject LOCALID_HOENN_MATCH_NUMEL
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end
HoennSeek_EventScript_MatchNo:
	msgbox HoennSeek_Text_MatchNo, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_MatchLater:
	msgbox HoennSeek_Text_MatchLater, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_MatchNeedTwo:
	msgbox HoennSeek_Text_MatchNeedTwo, MSGBOX_DEFAULT
	release
	end

HoennSeek_Movement_MatchHop:
	jump_in_place_right
	delay_16
	step_end
HoennSeek_Movement_MatchShake:
	delay_16
	face_down
	delay_16
	face_left
	step_end
HoennSeek_Movement_MatchRoll:
	delay_16
	face_up
	delay_4
	face_left
	delay_4
	face_down
	delay_4
	face_right
	step_end

@ ================================================================= H74
@ Three ex-grunts, each in the wrong job: an ex-MAGMA in LAVARIDGE's hot spring,
@ an ex-AQUA at SLATEPORT harbor's fish counter, an ex-AQUA lookout in PETALBURG
@ GYM's lobby. Once you've met all three, each asks where they'd fit; when all
@ three have the right answer you get the reward from the last one, and on the
@ next map load (HoennUpdateStoriesTeams) they've each taken the next job.
HoennSeek_EventScript_JobSpring::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_JOB_SET_SPRING, HoennSeek_EventScript_JobWaiting
	setflag FLAG_HOENN_JOB_MET_SPRING
	msgbox HoennSeek_Text_JobSpring, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_JobSpringMore, MSGBOX_DEFAULT
	call HoennSeek_EventScript_JobAllMet
	message HoennSeek_Text_JobWhere
	waitmessage
	dynmultichoice 14, 6, FALSE, 3, 2, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_JobPickGym, HoennSeek_Text_JobPickHarbor, HoennSeek_Text_JobPickNone
	goto_if_eq VAR_RESULT, 1, HoennSeek_EventScript_JobSpringWrong
	goto_if_ne VAR_RESULT, 0, HoennSeek_EventScript_JobMeetOthers
	call HoennSeek_EventScript_JobRoom
	msgbox HoennSeek_Text_JobSpringRight, MSGBOX_DEFAULT
	setflag FLAG_HOENN_JOB_SET_SPRING
	goto HoennSeek_EventScript_JobCheckAll
HoennSeek_EventScript_JobSpringWrong:
	msgbox HoennSeek_Text_JobSpringWrong, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_JobHarbor::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_JOB_SET_HARBOR, HoennSeek_EventScript_JobWaiting
	setflag FLAG_HOENN_JOB_MET_HARBOR
	msgbox HoennSeek_Text_JobHarbor, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_JobHarborMore, MSGBOX_DEFAULT
	call HoennSeek_EventScript_JobAllMet
	message HoennSeek_Text_JobWhere
	waitmessage
	dynmultichoice 14, 6, FALSE, 3, 2, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_JobPickGym, HoennSeek_Text_JobPickSpring, HoennSeek_Text_JobPickNone
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_JobHarborWrong
	goto_if_ne VAR_RESULT, 1, HoennSeek_EventScript_JobMeetOthers
	call HoennSeek_EventScript_JobRoom
	msgbox HoennSeek_Text_JobHarborRight, MSGBOX_DEFAULT
	setflag FLAG_HOENN_JOB_SET_HARBOR
	goto HoennSeek_EventScript_JobCheckAll
HoennSeek_EventScript_JobHarborWrong:
	msgbox HoennSeek_Text_JobHarborWrong, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_JobGym::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_JOB_SET_GYM, HoennSeek_EventScript_JobWaiting
	setflag FLAG_HOENN_JOB_MET_GYM
	msgbox HoennSeek_Text_JobGym, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_JobGymMore, MSGBOX_DEFAULT
	call HoennSeek_EventScript_JobAllMet
	message HoennSeek_Text_JobWhere
	waitmessage
	dynmultichoice 14, 6, FALSE, 3, 2, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_JobPickSpring, HoennSeek_Text_JobPickHarbor, HoennSeek_Text_JobPickNone
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_JobGymWrong
	goto_if_ne VAR_RESULT, 1, HoennSeek_EventScript_JobMeetOthers
	call HoennSeek_EventScript_JobRoom
	msgbox HoennSeek_Text_JobGymRight, MSGBOX_DEFAULT
	setflag FLAG_HOENN_JOB_SET_GYM
	goto HoennSeek_EventScript_JobCheckAll
HoennSeek_EventScript_JobGymWrong:
	msgbox HoennSeek_Text_JobGymWrong, MSGBOX_DEFAULT
	release
	end

@ Returns once you've met all three; before that it ends the talk.
HoennSeek_EventScript_JobAllMet:
	goto_if_unset FLAG_HOENN_JOB_MET_SPRING, HoennSeek_EventScript_JobMeetOthers
	goto_if_unset FLAG_HOENN_JOB_MET_HARBOR, HoennSeek_EventScript_JobMeetOthers
	goto_if_unset FLAG_HOENN_JOB_MET_GYM, HoennSeek_EventScript_JobMeetOthers
	return
HoennSeek_EventScript_JobMeetOthers:
	msgbox HoennSeek_Text_JobMeetOthers, MSGBOX_DEFAULT
	release
	end
@ The last right answer pays, so every right answer needs the room first.
HoennSeek_EventScript_JobRoom:
	checkitemspace ITEM_RARE_CANDY, 3
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	return
HoennSeek_EventScript_JobWaiting:
	specialvar VAR_RESULT, HoennJobsSettled
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_JobPacked
	msgbox HoennSeek_Text_JobWaiting, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_JobPacked:
	msgbox HoennSeek_Text_JobPacked, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_JobCheckAll:
	specialvar VAR_RESULT, HoennJobsSettled
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_JobNotAll
	msgbox HoennSeek_Text_JobAll, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY, 3
HoennSeek_EventScript_JobNotAll:
	release
	end

@ In their new jobs.
HoennSeek_EventScript_JobNewSpring::
	msgbox HoennSeek_Text_JobNewSpring, MSGBOX_NPC
	end
HoennSeek_EventScript_JobNewHarbor::
	msgbox HoennSeek_Text_JobNewHarbor, MSGBOX_NPC
	end
HoennSeek_EventScript_JobNewGym::
	msgbox HoennSeek_Text_JobNewGym, MSGBOX_NPC
	end

@ ================================================================= H75
@ Called at the top of ARCHIE's later talk in the hideout (hoenn_teams.inc).
@ Returns once the story is over. The swim is the light path SHARPEDO
@ (data/hoenn/light_paths.json, src/hoenn_lights.c) over ROUTE 124.
HoennSeek_EventScript_ArchieSharpedo::
	goto_if_set FLAG_HOENN_SHARPEDO_DONE, HoennSeek_EventScript_SharpedoReturn
	goto_if_set FLAG_HOENN_SHARPEDO_FOUND, HoennSeek_EventScript_SharpedoReward
	goto_if_set FLAG_HOENN_SHARPEDO_TOLD, HoennSeek_EventScript_SharpedoRemind
	msgbox HoennSeek_Text_SharpedoAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_SHARPEDO_TOLD
	release
	end
@ The rematch stays one talk away while the SHARPEDO is out.
HoennSeek_EventScript_SharpedoRemind:
	msgbox HoennSeek_Text_SharpedoRemind, MSGBOX_DEFAULT
HoennSeek_EventScript_SharpedoReturn:
	return
HoennSeek_EventScript_SharpedoReward:
	checkitemspace ITEM_DIVE_BALL, 10
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_SharpedoFound, MSGBOX_DEFAULT
	giveitem ITEM_DIVE_BALL, 10
	setflag FLAG_HOENN_SHARPEDO_DONE
	release
	end

HoennSeek_EventScript_SharpedoSwim::
	lock
	playmoncry SPECIES_SHARPEDO, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_SharpedoCry, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_SharpedoSwim, MSGBOX_DEFAULT
	waitmoncry
	release
	end
HoennSeek_EventScript_SharpedoScatter::
	lockall
	msgbox HoennSeek_Text_SharpedoScatter, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_SharpedoEnd::
	lockall
	playmoncry SPECIES_SHARPEDO, CRY_MODE_WEAK
	waitmoncry
	applymovement LOCALID_HOENN_OLD_SHARPEDO, HoennSeek_Movement_SharpedoCircle
	waitmovement LOCALID_HOENN_OLD_SHARPEDO
	msgbox HoennSeek_Text_SharpedoEnd1, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_CARVANHA, CRY_MODE_NORMAL
	waitmoncry
	msgbox HoennSeek_Text_SharpedoEnd2, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_SharpedoEnd3, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HOENN_SHARPEDO_FOUND
	setvar VAR_0x8004, LOCALID_HOENN_OLD_SHARPEDO
	setvar VAR_0x8005, HOENN_LEAVE_WALK
	call HoennSeek_EventScript_LeaveOffScreen
	releaseall
	end

@ On the spot, so it can't swim through you.
HoennSeek_Movement_SharpedoCircle:
	walk_in_place_down
	walk_in_place_left
	walk_in_place_up
	walk_in_place_right
	walk_in_place_down
	walk_in_place_left
	walk_in_place_up
	walk_in_place_right
	step_end

@ ================================================================= MAY's call
@ After the MT. PYRE double (HoennTeamsDueCall): the beach match and MAXIE.
HoennSeek_EventScript_CallBeachMatch::
	setflag FLAG_HOENN_CALL_BEACH_MATCH
	setspeaker HoennSeek_Text_NameMay
	pokenavcall HoennSeek_Text_CallBeachMatch
	goto HoennSeek_EventScript_CallEnd

@ ================================================================= texts
HoennSeek_Text_DispatchAsk:
	.string "TEAM AQUA RESCUE, dispatch desk!\p"
	.string "The sonar hears everything now, thanks\n"
	.string "to you. We get more calls than we\l"
	.string "have boats.\p"
	.string "We take one volunteer a week for the\n"
	.string "calls the crews can't reach. Will you\l"
	.string "take this week's?$"

HoennSeek_Text_DispatchGo:
	.string "Good! Here's the call.$"

HoennSeek_Text_DispatchRemind:
	.string "Still out there? Here's the call again.$"

HoennSeek_Text_DispatchCall7:
	.string "A GYARADOS is throwing a boat around on\n"
	.string "ROUTE 122, south of MT. PYRE.\p"
	.string "I won't lie to you. That's a bad one.$"

HoennSeek_Text_DispatchCall0:
	.string "A swimmer has a cramp in the open water\n"
	.string "of ROUTE 108, west of the\l"
	.string "ABANDONED SHIP.\p"
	.string "Bring them back to shore.$"

HoennSeek_Text_DispatchCall1:
	.string "A fishing boat is stuck on ROUTE 126,\n"
	.string "north of SOOTOPOLIS. There's a\l"
	.string "TENTACRUEL in its nets, and it's furious.$"

HoennSeek_Text_DispatchCall2:
	.string "A boy is stuck on a sandbar on ROUTE\n"
	.string "124, in the south. The tide is coming in,\l"
	.string "and he can't swim.$"

HoennSeek_Text_DispatchCall3:
	.string "A diver came up on ROUTE 125, east of\n"
	.string "SHOAL CAVE, with a SHARPEDO circling\l"
	.string "her. Hurry!$"

HoennSeek_Text_DispatchCall4:
	.string "A boat's engine died on ROUTE 107, off\n"
	.string "DEWFORD. It needs a tow, so take an\l"
	.string "ESCAPE ROPE.$"

HoennSeek_Text_DispatchCall5:
	.string "A swimmer got stung on ROUTE 129. Take\n"
	.string "an ANTIDOTE or a PECHA BERRY.$"

HoennSeek_Text_DispatchCall6:
	.string "An old man rowed too far out on ROUTE\n"
	.string "105, and he has nothing left to drink.\p"
	.string "Take him a FRESH WATER, a SODA POP or\n"
	.string "a LEMONADE.$"

HoennSeek_Text_DispatchNotYet:
	.string "TEAM AQUA RESCUE, dispatch desk!\p"
	.string "Our sub's sonar is fried, so half the\n"
	.string "calls for help never reach us.\p"
	.string "If you'd like to help, talk to MATT at\n"
	.string "SLATEPORT's harbor.$"

HoennSeek_Text_DispatchWeek:
	.string "Nothing new on the board for you. The\n"
	.string "crews have the rest covered.\p"
	.string "Come by next week. The sea never stays\n"
	.string "quiet for long.$"

HoennSeek_Text_DispatchNo:
	.string "That's all right. The offer stands, and\n"
	.string "so does the sea.$"

HoennSeek_Text_DispatchPay:
	.string "You're back! They radioed in. Everyone's\n"
	.string "safe and dry.$"

HoennSeek_Text_DispatchFirst:
	.string "That was your first rescue, so this is\n"
	.string "yours too. It hung over this desk back\l"
	.string "when we wanted the sea for ourselves.\p"
	.string "Now it can hang in your SECRET BASE.$"

HoennSeek_Text_DispatchFourth:
	.string "That's four more people home safe.\n"
	.string "ARCHIE wants you to have\l"
	.string "something special.$"

HoennSeek_Text_DispatchThanks:
	.string "Come back next week. There's always\n"
	.string "someone out there.$"

HoennSeek_Text_DispatchNoDecor:
	.string "I've got something for your SECRET BASE,\n"
	.string "but you've no room for\l"
	.string "another decoration.\p"
	.string "Come back when you do.$"

HoennSeek_Text_Rescue108:
	.string "Ow, ow, ow! My leg! I can't kick!\p"
	.string "You're from AQUA RESCUE? Could I hold on\n"
	.string "to your POKéMON until we reach\l"
	.string "the shore?$"

HoennSeek_Text_Rescue108Done:
	.string "{NARRATION}{PLAYER} brought the swimmer to\n"
	.string "DEWFORD's beach, slowly and carefully.$"

HoennSeek_Text_Rescue108No:
	.string "Then please hurry back! I can float, but\n"
	.string "not forever!$"

HoennSeek_Text_Rescue124:
	.string "The sand was bigger this morning. Now\n"
	.string "it's just me and two CORPHISH holes.\p"
	.string "Will you take me home? I'm not scared. I'm\n"
	.string "just asking.$"

HoennSeek_Text_Rescue124Done:
	.string "{NARRATION}{PLAYER} took the boy across to\n"
	.string "LILYCOVE, where his mother was waiting\l"
	.string "on the beach.\p"
	.string "{NARRATION}He talked about the CORPHISH the\n"
	.string "whole way.$"

HoennSeek_Text_Rescue124No:
	.string "Oh… Okay. I'll count the waves. Come\n"
	.string "back soon.$"

HoennSeek_Text_Rescue126:
	.string "Help! There's a TENTACRUEL in our nets!\n"
	.string "Every time we pull, it pulls harder!\p"
	.string "Calm it down, and we can cut it loose!$"

HoennSeek_Text_Rescue126Done:
	.string "It let go! And it swam off without a\n"
	.string "scratch. Thank you!\p"
	.string "We're heading home. No more nets for\n"
	.string "a while.$"

HoennSeek_Text_Rescue125:
	.string "Don't splash! There's a SHARPEDO right\n"
	.string "under us. It's been circling since I\l"
	.string "came up!$"

HoennSeek_Text_Rescue125Done:
	.string "It's gone… I counted eleven\n"
	.string "circles. Eleven!\p"
	.string "My boat's just over there. I can make it\n"
	.string "now. Thank you!$"

HoennSeek_Text_Rescue122:
	.string "GYARADOS! It thinks our boat is a rival!\n"
	.string "Hold on, everyone, here it comes again!$"

HoennSeek_Text_Rescue122Done:
	.string "It dived! Look at the sea. It's flat\n"
	.string "as glass.\p"
	.string "We owe you one. All six of us, and\n"
	.string "the cook.$"

HoennSeek_Text_Rescue107:
	.string "Engine's dead, and the current's taking\n"
	.string "me toward the rocks.\p"
	.string "Do you have a rope? An ESCAPE ROPE\n"
	.string "would do. You could tow me in.$"

HoennSeek_Text_Rescue107Ask:
	.string "Use an ESCAPE ROPE to tow the boat?$"

HoennSeek_Text_Rescue107Done:
	.string "{NARRATION}{PLAYER} tied the ESCAPE ROPE to the\n"
	.string "boat and towed it into DEWFORD's harbor.$"

HoennSeek_Text_Rescue107No:
	.string "No rope? Any MART sells an ESCAPE ROPE.\n"
	.string "I'll bail water until then.$"

HoennSeek_Text_Rescue129:
	.string "I swam straight into a TENTACOOL. My\n"
	.string "arm's gone all numb…\p"
	.string "An ANTIDOTE would help. Or a PECHA\n"
	.string "BERRY, if you've got one.$"

HoennSeek_Text_Rescue129AskAntidote:
	.string "Give the swimmer an ANTIDOTE?$"

HoennSeek_Text_Rescue129AskPecha:
	.string "Give the swimmer a PECHA BERRY?$"

HoennSeek_Text_Rescue129Done:
	.string "Oh, that's better. I can feel my\n"
	.string "fingers again!\p"
	.string "I'm swimming straight home. And I'm going\n"
	.string "AROUND the TENTACOOL.$"

HoennSeek_Text_Rescue129No:
	.string "I'll keep still. They say that slows it\n"
	.string "down. Please hurry!$"

HoennSeek_Text_Rescue105:
	.string "Ho there! I rowed out to see the sunrise.\n"
	.string "Then I kept rowing. I'm eighty-one,\l"
	.string "you know.\p"
	.string "You wouldn't have something to drink?$"

HoennSeek_Text_Rescue105AskWater:
	.string "Give him a FRESH WATER?$"

HoennSeek_Text_Rescue105AskSoda:
	.string "Give him a SODA POP?$"

HoennSeek_Text_Rescue105AskLemonade:
	.string "Give him a LEMONADE?$"

HoennSeek_Text_Rescue105Done:
	.string "Aaah! That's the stuff. I could row\n"
	.string "to KANTO!\p"
	.string "I'll only row to PETALBURG, though. My\n"
	.string "wife will have lunch ready.$"

HoennSeek_Text_Rescue105No:
	.string "Ah well. Plenty of water about. Shame you\n"
	.string "can't drink it, eh?$"

HoennSeek_Text_RescueStillThere:
	.string "It's still out there! Please, try\n"
	.string "once more!$"

HoennSeek_Text_CoresSoFar:
	.string "Samples so far: {STR_VAR_1}. I need all\n"
	.string "four before I can date the mountain.\p"
	.string "The FIERY PATH's west wall, JAGGED\n"
	.string "PASS's top exit, METEOR FALLS by ROUTE\l"
	.string "114, and the ash on ROUTE 113.$"

HoennSeek_Text_CoresAsk:
	.string "You're the one who calmed our TORKOAL\n"
	.string "down! Then you can handle some rocks.\p"
	.string "I want to know how old this mountain\n"
	.string "really is. For that I need core samples\l"
	.string "from four places.\p"
	.string "The FIERY PATH, halfway along its west\n"
	.string "wall. JAGGED PASS, by the top exit.\l"
	.string "METEOR FALLS, by the ROUTE 114 door.\p"
	.string "And ash from ROUTE 113, in the west. Our\n"
	.string "own man is digging there. Tell him I\l"
	.string "sent you.$"

HoennSeek_Text_CoresAll:
	.string "All four! Give me a moment…\p"
	.string "Ash on top, then lava, then ash, then…\n"
	.string "that's sea sand. MT. CHIMNEY was once\l"
	.string "under water!\p"
	.string "Don't tell ARCHIE. He'd never let MAXIE\n"
	.string "forget it.\p"
	.string "These are for you. We find them while\n"
	.string "we dig.$"

HoennSeek_Text_CoresAfter:
	.string "I'm naming the oldest layer after you.\n"
	.string "MAXIE signed the form himself.$"

HoennSeek_Text_CoreFiery:
	.string "{NARRATION}The rock on this wall is dark and glassy.\n"
	.string "{PLAYER} chipped off a core sample.$"

HoennSeek_Text_CoreFieryIdle:
	.string "{NARRATION}The rock on this wall is dark and glassy.\n"
	.string "It's still warm.$"

HoennSeek_Text_CoreJagged:
	.string "{NARRATION}Thin red layers run through this rock.\n"
	.string "{PLAYER} chipped off a core sample.$"

HoennSeek_Text_CoreJaggedIdle:
	.string "{NARRATION}Thin red layers run through this rock,\n"
	.string "like pages in a book.$"

HoennSeek_Text_CoreMeteor:
	.string "{NARRATION}The stone here is full of tiny silver\n"
	.string "grains. {PLAYER} chipped off a\l"
	.string "core sample.$"

HoennSeek_Text_CoreMeteorIdle:
	.string "{NARRATION}The stone here is full of tiny\n"
	.string "silver grains.$"

HoennSeek_Text_SpyIntro:
	.string "Stop right there! This ash is TEAM MAGMA\n"
	.string "research ash!\p"
	.string "The camp sent you? That's exactly what\n"
	.string "a spy would say! Who are you with? AQUA?\l"
	.string "DEVON? The glass man?$"

HoennSeek_Text_SpyDefeat:
	.string "Spies don't battle like that…$"

HoennSeek_Text_SpyAfter:
	.string "Wait. You're the one from JOHTO! The\n"
	.string "boss talks about you all the time.\p"
	.string "Sorry. I've been out here for nine days.\n"
	.string "I had an argument with a\l"
	.string "SPINDA yesterday.\p"
	.string "Here's your ash. I sieved it myself.$"

HoennSeek_Text_SpyGot:
	.string "{NARRATION}{PLAYER} received a jar of fine gray ash,\n"
	.string "neatly labeled.$"

HoennSeek_Text_SpyGone:
	.string "I'm going back to camp now. I need a bath\n"
	.string "and somebody to talk to.$"

HoennSeek_Text_TourAsk:
	.string "MAXIE: Before we battle, there is\n"
	.string "something else.\p"
	.string "ARCHIE: We've been putting it off.\p"
	.string "MAXIE: There are four places in HOENN we\n"
	.string "never apologized to. Not in person.\p"
	.string "ARCHIE: He won't go first. I won't go\n"
	.string "first. So we stand here on a\l"
	.string "mountain instead.\p"
	.string "MAXIE: If you were there, neither of us\n"
	.string "could turn around at the door. Would\l"
	.string "you come?$"

HoennSeek_Text_TourGo:
	.string "ARCHIE: Right! The WEATHER INSTITUTE\n"
	.string "first. My team took it over, so that\l"
	.string "one's mine.\p"
	.string "MAXIE: It's on ROUTE 119. We'll wait\n"
	.string "inside until you get there.$"

HoennSeek_Text_TourNo:
	.string "ARCHIE: Can't blame you. It won't be fun\n"
	.string "to watch.$"

HoennSeek_Text_Tour1Archie:
	.string "ARCHIE: You came. Good. I've been\n"
	.string "staring at this door for an hour.\p"
	.string "ARCHIE: Er… Excuse me. My people broke\n"
	.string "in here and locked yours in a room. I\l"
	.string "gave the order.$"

HoennSeek_Text_Tour1Man:
	.string "RESEARCHER: I know who you are. I was in\n"
	.string "that room for nine hours.\p"
	.string "RESEARCHER: SHELLY said sorry on her\n"
	.string "first day, and then she fixed our rain\l"
	.string "gauge. You sent a card.$"

HoennSeek_Text_Tour1End:
	.string "ARCHIE: …That's fair. I'm sorry. I should\n"
	.string "have come myself.\p"
	.string "RESEARCHER: Yes. You should have. The\n"
	.string "roof still leaks, by the way.\p"
	.string "MAXIE: He'll be up there on SUNDAY with a\n"
	.string "hammer. I'll see to it.\p"
	.string "MAXIE: Now it's my turn. The SPACE\n"
	.string "CENTER in MOSSDEEP. We'll go ahead.$"

HoennSeek_Text_Tour2Maxie:
	.string "MAXIE: I had a speech. I've forgotten all\n"
	.string "of it.\p"
	.string "MAXIE: I tried to steal your rocket fuel,\n"
	.string "to pour it into a volcano. It was a\l"
	.string "foolish plan, and people here were hurt.$"

HoennSeek_Text_Tour2Man:
	.string "SCIENTIST: You know the fuel wouldn't\n"
	.string "have worked, don't you? It burns too\l"
	.string "fast. The volcano would only\l"
	.string "have coughed.$"

HoennSeek_Text_Tour2End:
	.string "MAXIE: …I did not know that.\p"
	.string "SCIENTIST: You could have asked. We love\n"
	.string "it when people ask.\p"
	.string "ARCHIE: Fwahahaha! All that trouble, for\n"
	.string "a cough!\p"
	.string "MAXIE: I am sorry. Truly. And… may I see\n"
	.string "your numbers?\p"
	.string "ARCHIE: We'll be here all day. SOOTOPOLIS\n"
	.string "next, on the east shore! Once I've pulled\l"
	.string "him away.$"

HoennSeek_Text_Tour3Archie:
	.string "ARCHIE: This is the one I was afraid of.\n"
	.string "We woke them, and they fought\l"
	.string "right here.\p"
	.string "MAXIE: Both of us. There's no first and\n"
	.string "second this time.\p"
	.string "ARCHIE: We're the ones who did this to\n"
	.string "your city. We're sorry.$"

HoennSeek_Text_Tour3Man:
	.string "WORKER: Huh. I always thought you'd\n"
	.string "be taller.\p"
	.string "WORKER: See that pile? Those blocks go\n"
	.string "up there. Sorry is good. Lifting\l"
	.string "is better.$"

HoennSeek_Text_Tour3Work:
	.string "{NARRATION}MAXIE and ARCHIE carried stone until\n"
	.string "the pile was gone. ARCHIE sang. MAXIE\l"
	.string "asked him to stop.$"

HoennSeek_Text_Tour3End:
	.string "WORKER: Not bad. You can come\n"
	.string "back tomorrow.\p"
	.string "MAXIE: My arms… I can't feel my arms.\p"
	.string "ARCHIE: One more! The museum in\n"
	.string "SLATEPORT. Both our teams made a mess\l"
	.string "of that one.$"

HoennSeek_Text_Tour4Archie:
	.string "ARCHIE: Look at this place. My crew\n"
	.string "stood in every corner of it.\p"
	.string "MAXIE: I would have done the same. You\n"
	.string "were only faster.\p"
	.string "ARCHIE: Miss? We came to say sorry. For\n"
	.string "the museum, and for\l"
	.string "frightening everyone.$"

HoennSeek_Text_Tour4Man:
	.string "ATTENDANT: Oh! CAPT. STERN said you\n"
	.string "might come one day. He told me to say\l"
	.string "you're forgiven.\p"
	.string "ATTENDANT: And that it's fifty each. You\n"
	.string "never paid to get in.$"

HoennSeek_Text_Tour4Pay:
	.string "{NARRATION}MAXIE paid for both of them. ARCHIE\n"
	.string "pretended to look for his wallet.$"

HoennSeek_Text_Tour4End:
	.string "MAXIE: Four doors. It was easier with\n"
	.string "someone watching.\p"
	.string "ARCHIE: We'd still be on that mountain\n"
	.string "without you. Here, take this. It got me\l"
	.string "through a lot of long nights at sea.\p"
	.string "MAXIE: And these, for the ash and the\n"
	.string "sand. I won't need two pairs.$"

HoennSeek_Text_Tour4Bye:
	.string "MAXIE: Back to work, then. Come and\n"
	.string "see us.\p"
	.string "ARCHIE: Next time I'm singing louder!$"

HoennSeek_Text_Tour4Full:
	.string "ARCHIE: We've each got something for\n"
	.string "you, but your BAG's full. Make some room.\l"
	.string "We'll wait.$"

HoennSeek_Text_MatchAsk:
	.string "Hey, you're the one who battled both\n"
	.string "bosses at MT. PYRE! Perfect!\p"
	.string "AQUA and MAGMA are holding a friendly\n"
	.string "match, to show SLATEPORT we get\l"
	.string "along now.\p"
	.string "But nobody trusts our referee, because\n"
	.string "she's my sister. Would you do it?$"

HoennSeek_Text_MatchRound1:
	.string "AQUA: Round one! POOCHYENA, BITE!$"

HoennSeek_Text_MatchHit1:
	.string "{NARRATION}POOCHYENA got hold of NUMEL's tail.\n"
	.string "NUMEL noticed a while later, and\l"
	.string "sat down.$"

HoennSeek_Text_MatchWho:
	.string "Who won the round?$"

HoennSeek_Text_MatchWrong1:
	.string "AQUA: What? Look at NUMEL! It's sitting!\p"
	.string "MAGMA: I have to agree. It's sitting. Try\n"
	.string "again, referee.$"

HoennSeek_Text_MatchRight1:
	.string "MAGMA: …Yes. He sat down. He always sits\n"
	.string "down. Point to AQUA.$"

HoennSeek_Text_MatchRound2:
	.string "MAGMA: Round two! NUMEL, MAGNITUDE!$"

HoennSeek_Text_MatchHit2:
	.string "{NARRATION}The whole beach shook. POOCHYENA rolled\n"
	.string "over twice and landed in a sandcastle.$"

HoennSeek_Text_MatchWrong2:
	.string "MAGMA: The POOCHYENA is in a sandcastle!\p"
	.string "AQUA: He is. Fair's fair. Try\n"
	.string "again, referee.$"

HoennSeek_Text_MatchRight2:
	.string "AQUA: He's in the sandcastle. I can't\n"
	.string "argue with that. Point to MAGMA.$"

HoennSeek_Text_MatchTie:
	.string "AQUA: One each! So who's the champion?\p"
	.string "MAGMA: I have an idea. The referee\n"
	.string "looks strong…\p"
	.string "AQUA: AQUA and MAGMA, together, against\n"
	.string "you! Ready?$"

HoennSeek_Text_MatchAquaDefeat:
	.string "Swept out to sea!$"

HoennSeek_Text_MatchMagmaDefeat:
	.string "All burned out!$"

HoennSeek_Text_MatchAfter:
	.string "AQUA: The referee wins! Ha! That's never\n"
	.string "happened before.\p"
	.string "MAGMA: Did you hear them? People were\n"
	.string "cheering. For us.\p"
	.string "AQUA: The SEASHORE HOUSE gave us the\n"
	.string "prize. It's a lot of SODA POP. And this\l"
	.string "fell out of his pocket.\p"
	.string "MAGMA: It did not fall. I'm giving it\n"
	.string "to you.$"

HoennSeek_Text_MatchBye:
	.string "AQUA: Same time next year? Loser cleans\n"
	.string "the beach!\p"
	.string "MAGMA: That's you, then.$"

HoennSeek_Text_MatchNo:
	.string "We'll be here. We already drew the lines\n"
	.string "in the sand.$"

HoennSeek_Text_MatchLater:
	.string "MAGMA: Take your time. It's a beach.$"

HoennSeek_Text_MatchNeedTwo:
	.string "MAGMA: It's two against two, though.\n"
	.string "Come back with two POKéMON that\l"
	.string "can battle.$"

HoennSeek_Text_JobSpring:
	.string "I used to be in TEAM MAGMA. Now I look\n"
	.string "after the hot spring!\p"
	.string "It's my third day. I like it nice and hot.\n"
	.string "The guests keep jumping out\l"
	.string "and shouting.\p"
	.string "I don't get it. When you want something,\n"
	.string "you turn up the heat! That's how I\l"
	.string "do everything.$"

HoennSeek_Text_JobSpringMore:
	.string "Two friends of mine left the teams too.\n"
	.string "One works at SLATEPORT's harbor, and\l"
	.string "one's at the GYM in PETALBURG.\p"
	.string "I hope they're doing better than me.$"

HoennSeek_Text_JobWhere:
	.string "Where do you think I'd fit in?$"

HoennSeek_Text_JobSpringRight:
	.string "PETALBURG GYM? Where everyone gives it\n"
	.string "all they've got, all the time?\p"
	.string "That's not too hot for them? That's…\n"
	.string "That's just right!\p"
	.string "I'll go as soon as somebody can take\n"
	.string "over here.$"

HoennSeek_Text_JobSpringWrong:
	.string "The fish? I'd have them grilled by noon.\n"
	.string "I don't think that's what the\l"
	.string "boss wants.$"

HoennSeek_Text_JobHarbor:
	.string "Fresh fish! Well… it was. I used to be in\n"
	.string "TEAM AQUA, on the rescue boats.\p"
	.string "Every morning they bring me a crate of\n"
	.string "fish, and every morning I look at their\l"
	.string "little faces…\p"
	.string "So I let them go. I've rescued four\n"
	.string "hundred. The boss says it's coming out\l"
	.string "of my pay.$"

HoennSeek_Text_JobHarborMore:
	.string "I'm good at watching the water and\n"
	.string "pulling people out of it. That's\l"
	.string "about all.\p"
	.string "A friend of mine has LAVARIDGE's hot\n"
	.string "spring, and another one's at PETALBURG's\l"
	.string "GYM. Lucky things.$"

HoennSeek_Text_JobHarborRight:
	.string "The hot spring? People do faint when\n"
	.string "they stay in too long…\p"
	.string "They'd need somebody to pull them out! I\n"
	.string "could do that all day!\p"
	.string "I'll go as soon as somebody can take\n"
	.string "over here.$"

HoennSeek_Text_JobHarborWrong:
	.string "The GYM? I'd stop the battle every time\n"
	.string "somebody got hurt. I don't think\l"
	.string "that's allowed.$"

HoennSeek_Text_JobGym:
	.string "WELCOME TO PETALBURG GYM! WE HAVE\n"
	.string "DOORS! SO MANY DOORS!\p"
	.string "…Sorry. I was TEAM AQUA's lookout. I only\n"
	.string "have the one voice.\p"
	.string "I want to be a GYM TRAINER, but NORMAN\n"
	.string "says I scare the challengers before\l"
	.string "they've battled.$"

HoennSeek_Text_JobGymMore:
	.string "I'm no good at battling, either. But I can\n"
	.string "make a whole harbor turn around!\p"
	.string "My friends found work at SLATEPORT's\n"
	.string "harbor and LAVARIDGE's hot spring.$"

HoennSeek_Text_JobGymRight:
	.string "The fish counter? Where you have to\n"
	.string "shout over the ships and the WINGULL?\p"
	.string "I WAS BORN FOR THIS! I'll go as soon as\n"
	.string "somebody can take over here.$"

HoennSeek_Text_JobGymWrong:
	.string "The hot spring? People go there for\n"
	.string "peace and quiet. I've never once\l"
	.string "been quiet.$"

HoennSeek_Text_JobMeetOthers:
	.string "Let me know if you meet the others.\n"
	.string "Maybe we can think of\l"
	.string "something together.$"

HoennSeek_Text_JobWaiting:
	.string "I'm all packed! We only have to find the\n"
	.string "right place for all three of us.$"

HoennSeek_Text_JobPacked:
	.string "I've packed already. I start\n"
	.string "there tomorrow!$"

HoennSeek_Text_JobAll:
	.string "That's all three of us, then! We each\n"
	.string "take the next one's job. Why didn't we\l"
	.string "think of that?\p"
	.string "Here. We were saving these for when we\n"
	.string "got strong. You keep them.$"

HoennSeek_Text_JobNewSpring:
	.string "Ten minutes, then out you come! And\n"
	.string "drink some water!\p"
	.string "I've pulled out six guests today.\n"
	.string "Nobody's docked my pay. This is the best\l"
	.string "job in HOENN.$"

HoennSeek_Text_JobNewHarbor:
	.string "FRESH FISH! GET YOUR FISH! THEY'RE\n"
	.string "LOOKING RIGHT AT YOU!\p"
	.string "We sold out by nine! A ship in DEWFORD\n"
	.string "called to ask for the price!$"

HoennSeek_Text_JobNewGym:
	.string "More! More fire! Yes, like that!\p"
	.string "NORMAN says I'm the first one who ever\n"
	.string "wore SLAKING out. It's a NORMAL-type\l"
	.string "GYM, but nobody's perfect.$"

HoennSeek_Text_SharpedoAsk:
	.string "ARCHIE: Before that… Have you seen\n"
	.string "my SHARPEDO?\p"
	.string "He's old. He's got a bad fin, and he can't\n"
	.string "keep up with the boats, so I told him\l"
	.string "to rest.\p"
	.string "He won't. Every day he slips out to ROUTE\n"
	.string "124 and comes home at night, worn out.\p"
	.string "I can't follow him. He knows the sound of\n"
	.string "every boat I own. But he doesn't\l"
	.string "know you.$"

HoennSeek_Text_SharpedoRemind:
	.string "ARCHIE: He'll be on ROUTE 124 by now,\n"
	.string "just east of LILYCOVE. Stay close to\l"
	.string "him, but let him lead.$"

HoennSeek_Text_SharpedoFound:
	.string "ARCHIE: He circled a spot in the open\n"
	.string "sea? With a school of CARVANHA?\p"
	.string "…That's where I caught him. I was eleven.\n"
	.string "I had a raft, one ball and no sense\l"
	.string "at all.\p"
	.string "He's teaching the little ones. And I\n"
	.string "thought he was only being stubborn.\p"
	.string "ARCHIE: You get old, and you think you're\n"
	.string "no use if you're not the fastest. Then\l"
	.string "you find out what you know.\p"
	.string "I mean the SHARPEDO. Mostly. Here, take\n"
	.string "these. I'm letting him go out whenever\l"
	.string "he likes.$"

HoennSeek_Text_SharpedoCry:
	.string "Shaaar…$"

HoennSeek_Text_SharpedoSwim:
	.string "{NARRATION}An old SHARPEDO with a scarred fin. It\n"
	.string "gives you a long look, then turns back to\l"
	.string "the open sea.$"

HoennSeek_Text_SharpedoScatter:
	.string "{NARRATION}The SHARPEDO is out of sight. It must\n"
	.string "have gone back to where it started.$"

HoennSeek_Text_SharpedoEnd1:
	.string "{NARRATION}SHARPEDO stops. It swims one slow circle\n"
	.string "around this spot, and then another.$"

HoennSeek_Text_SharpedoEnd2:
	.string "{NARRATION}There's nothing here but water. Then\n"
	.string "something small nips at the waves. It's\l"
	.string "a CARVANHA!\p"
	.string "{NARRATION}A whole school of them rises around the\n"
	.string "old SHARPEDO, as if they'd been waiting\l"
	.string "for it.$"

HoennSeek_Text_SharpedoEnd3:
	.string "{NARRATION}SHARPEDO shows them how to turn\n"
	.string "against the current. Then it heads for\l"
	.string "home, slowly.$"

HoennSeek_Text_CallBeachMatch:
	.string "{PLAYER}! It's MAY! Dad just got back\n"
	.string "from SLATEPORT, and guess what he saw!\p"
	.string "AQUA and MAGMA were on ROUTE 109's\n"
	.string "beach, by the SEASHORE HOUSE. Together!\l"
	.string "They're looking for a referee!\p"
	.string "And PROF. BIRCH says MAXIE hasn't been\n"
	.string "himself since MT. PYRE. He's got\l"
	.string "something on his mind. You should go and\l"
	.string "see him up there.$"

HoennSeek_Text_JobPickGym:
	.string "PETALBURG GYM$"

HoennSeek_Text_JobPickSpring:
	.string "HOT SPRING$"

HoennSeek_Text_JobPickHarbor:
	.string "FISH COUNTER$"

HoennSeek_Text_JobPickNone:
	.string "I DON'T KNOW$"

HoennSeek_Text_MatchPickAqua:
	.string "AQUA$"

HoennSeek_Text_MatchPickMagma:
	.string "MAGMA$"

HoennSeek_Text_MatchPickTie:
	.string "A TIE$"
