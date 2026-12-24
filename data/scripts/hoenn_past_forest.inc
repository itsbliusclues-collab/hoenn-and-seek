@ Hoenn & Seek (Dec 23, 2026): CELEBI and the forest of the past.
@
@ HnS's CELEBI used to fly down as soon as you set the GS BALL in the ILEX
@ shrine. Now the shrine waits for dawn, and CELEBI takes you with it: back to
@ the morning KURT's grandfather was looking for a place to build that shrine.
@ He sends you after a green light, the light is CELEBI, and where you meet it
@ is where the shrine will stand. (Text approved by Aidan, Dec 23.)
@
@ How it runs:
@ 1. The shrine, once the three BERRIES are in its dishes and KURT has given the
@    GS BALL back (VAR_AZALEA_TOWN_STATE 9): PastShrine. At dawn, once a day.
@ 2. IlexForest_Past_hoenn: the carpenter, then the light
@    (src/hoenn_lights.c, PAST_FOREST in light_paths.json). A wrong turn puts you
@    back in the clearing it left; falling too far behind starts the light over.
@ 3. The ring of sun: the battle, on the top-90 ladder like the other late
@    legendaries. Caught or not, you go home to the shrine.
@ 4. The shrine again (PastForestHome). Caught: KURT, and state 10. Not caught:
@    state 9 stays and so does the GS BALL, so CELEBI is there every dawn until
@    you catch it.
@
@ - It's the same morning every time. After a knockout the carpenter meets you for
@   the first time again, which is why he only ever tells of one stranger.
@ - A ONE TYPE run that can't own a CELEBI goes on without it: KURT comes with
@   HnS's old lines, and PANGEA's shrine (which needs this to be over) can open.
@ - PANGEA (hoenn_pangea_lane_a.inc) needs a caught CELEBI, so its shrine scene
@   can only come after all this. While state 9 lasts, it stands back.
@ - A save that caught CELEBI, or missed it, before this existed has state 10, and
@   nothing changes for it (HnS's "second" CELEBI, src/hoenn_respawn.c).
@ - The map is indoors to the engine: no FLY, TELEPORT, phone calls or time of
@   day (and no cave transition on the way in, which UNDERGROUND has). There are no wild Pokémon in it. You leave with CELEBI, or by whiting out.

@ ---------------------------------------------------------------- the shrine

@ From IlexForest_EventScript_Shrine (locked), in place of HnS's own scene
@ (IlexForest_EventScript_Celebi_Event, which nothing runs any more).
HoennSeek_EventScript_PastShrine::
	goto_if_set FLAG_HOENN_DAILY_PAST_FOREST, HoennSeek_EventScript_PastShrineWaits
	gettimeofday
	goto_if_ne VAR_0x8000, HOENN_TIME_MORNING, HoennSeek_EventScript_PastShrineWaits
	msgbox IlexForest_Text_ShrineCelebiEvent, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, IlexForest_EventScript_Shrine_Cancel
	msgbox IlexForest_Text_InsertGSBall, MSGBOX_DEFAULT
	closemessage
	hidefollower
	applymovement OBJ_EVENT_ID_PLAYER, HoennSeek_Movement_PangeaStepBack
	waitmovement 0
	@ HnS's CELEBI object, moved in front of the shrine for this scene. KURT shares
	@ its flag, but the camera doesn't move while it's clear, so he stays away.
	setobjectxyperm LOCALID_ILEX_FOREST_CELEBI, 32, 37
	setobjectmovementtype LOCALID_ILEX_FOREST_CELEBI, MOVEMENT_TYPE_FACE_DOWN
	clearflag FLAG_HIDE_CELEBI
	playse SE_M_PETAL_DANCE
	addobject LOCALID_ILEX_FOREST_CELEBI
	setobjectxy LOCALID_ILEX_FOREST_CELEBI, 32, 37
	applymovement LOCALID_ILEX_FOREST_CELEBI, HoennSeek_Movement_PangeaCelebiHop
	waitmovement 0
	playmoncry SPECIES_CELEBI, CRY_MODE_NORMAL
	waitmoncry
	playse SE_M_PETAL_DANCE
	applymovement LOCALID_ILEX_FOREST_CELEBI, HoennSeek_Movement_PastCelebiCircles
	waitmovement 0
	playse SE_M_PETAL_DANCE
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_ILEX_FOREST_CELEBI
	setflag FLAG_HIDE_CELEBI
	special HoennPastForestShowTextBox
	msgbox HoennSeek_Text_PastLeaves, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HOENN_DAILY_PAST_FOREST
	setflag FLAG_HOENN_PAST_INSIDE
	clearflag FLAG_HOENN_PAST_MET
	clearflag FLAG_HOENN_PAST_HALFWAY
	clearflag FLAG_HOENN_PAST_LOST
	clearflag FLAG_HOENN_PAST_WRONG_TURN
	setvar VAR_HOENN_PAST_LIGHT, 0
	warpwhitefade MAP_ILEX_FOREST_PAST_HOENN, 13, 61
	waitstate
	release
	end

HoennSeek_EventScript_PastShrineWaits:
	msgbox HoennSeek_Text_PastDawnWait, MSGBOX_DEFAULT
	release
	end

@ Round you twice, faster the second time. You stand one tile below it, at the
@ circle's middle.
HoennSeek_Movement_PastCelebiCircles:
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_faster_left
	walk_faster_down
	walk_faster_down
	walk_faster_right
	walk_faster_right
	walk_faster_up
	walk_faster_up
	walk_faster_left
	face_down
	step_end

@ ---------------------------------------------------------------- the old forest

@ VAR_TEMP_1 says what the player is told when the map comes up: 1 the first
@ meeting, 2 after losing the light, 3 after a wrong turn.
HoennSeek_EventScript_PastForestOnTransition::
	setflag FLAG_HOENN_HIDE_PAST_CELEBI
	setflag FLAG_HOENN_HIDE_PAST_CARPENTER
	goto_if_unset FLAG_HOENN_PAST_MET, HoennSeek_EventScript_PastForestFirstLoad
	clearflag FLAG_HOENN_HIDE_PAST_LIGHT
	special HoennLightsRestore
	call_if_set FLAG_HOENN_PAST_LOST, HoennSeek_EventScript_PastForestArmLost
	call_if_set FLAG_HOENN_PAST_WRONG_TURN, HoennSeek_EventScript_PastForestArmWrong
	end
HoennSeek_EventScript_PastForestFirstLoad:
	setflag FLAG_HOENN_HIDE_PAST_LIGHT
	setvar VAR_TEMP_1, 1
	end
HoennSeek_EventScript_PastForestArmLost:
	setvar VAR_TEMP_1, 2
	return
HoennSeek_EventScript_PastForestArmWrong:
	setvar VAR_TEMP_1, 3
	return

HoennSeek_PastForestFrameTable::
	map_script_2 VAR_TEMP_1, 1, HoennSeek_EventScript_PastArrive
	map_script_2 VAR_TEMP_1, 2, HoennSeek_EventScript_PastLostBack
	map_script_2 VAR_TEMP_1, 3, HoennSeek_EventScript_PastWrongBack
	.2byte 0

@ You land at (13,61), and he sits at (11,59) with his back to his log.
HoennSeek_EventScript_PastArrive::
	lockall
	setvar VAR_TEMP_1, 0
	delay 30
	applymovement OBJ_EVENT_ID_PLAYER, HoennSeek_Movement_PastLookAround
	waitmovement 0
	msgbox HoennSeek_Text_PastArrive, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_HOENN_PAST_CARPENTER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_HOENN_PAST_CARPENTER, Common_Movement_FaceRight
	applymovement OBJ_EVENT_ID_PLAYER, HoennSeek_Movement_PastWalkToHim
	waitmovement 0
	msgbox HoennSeek_Text_PastCarpenterMeets, MSGBOX_DEFAULT
	closemessage
	@ The light drifts by above you both, stops, and drifts on to its first stop.
	setobjectxyperm LOCALID_HOENN_PAST_LIGHT, 6, 55
	clearflag FLAG_HOENN_HIDE_PAST_LIGHT
	addobject LOCALID_HOENN_PAST_LIGHT
	playse SE_M_MORNING_SUN
	applymovement LOCALID_HOENN_PAST_LIGHT, HoennSeek_Movement_PastLightDriftsBy
	delay 32
	applymovement LOCALID_HOENN_PAST_CARPENTER, Common_Movement_FaceUp
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement LOCALID_HOENN_PAST_LIGHT
	setobjectxyperm LOCALID_HOENN_PAST_LIGHT, 16, 55
	applymovement LOCALID_HOENN_PAST_CARPENTER, Common_Movement_FaceRight
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox HoennSeek_Text_PastCarpenterLight, MSGBOX_DEFAULT
	setflag FLAG_HOENN_PAST_MET
	releaseall
	end

HoennSeek_EventScript_PastCarpenter::
	lock
	faceplayer
	msgbox HoennSeek_Text_PastCarpenterAgain, MSGBOX_DEFAULT
	release
	end

@ The light's script when you fall behind (src/hoenn_lights.c has already put it
@ back at the start).
HoennSeek_EventScript_PastLightLost::
	lockall
	playse SE_M_PETAL_DANCE
	fadescreenswapbuffers FADE_TO_WHITE
	special HoennPastForestShowTextBox
	msgbox HoennSeek_Text_PastLightLost, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HOENN_PAST_LOST
	warpwhitefade MAP_ILEX_FOREST_PAST_HOENN, 12, 59
	waitstate
	releaseall
	end

HoennSeek_EventScript_PastLostBack::
	lockall
	setvar VAR_TEMP_1, 0
	clearflag FLAG_HOENN_PAST_LOST
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	applymovement LOCALID_HOENN_PAST_CARPENTER, Common_Movement_FaceRight
	waitmovement 0
	msgbox HoennSeek_Text_PastCarpenterBack, MSGBOX_DEFAULT
	releaseall
	end

@ The seven paths that lead nowhere. Each puts you back in the clearing it left,
@ close enough to the light that you haven't lost it.
HoennSeek_EventScript_PastWrongNorth::
	setvar VAR_0x8004, 10
	setvar VAR_0x8005, 55
	goto HoennSeek_EventScript_PastWrongTurn
HoennSeek_EventScript_PastWrongSouth::
	setvar VAR_0x8004, 35
	setvar VAR_0x8005, 56
	goto HoennSeek_EventScript_PastWrongTurn
HoennSeek_EventScript_PastWrongEast::
	setvar VAR_0x8004, 46
	setvar VAR_0x8005, 55
	goto HoennSeek_EventScript_PastWrongTurn
HoennSeek_EventScript_PastWrongSouthwest::
	setvar VAR_0x8004, 23
	setvar VAR_0x8005, 39
	goto HoennSeek_EventScript_PastWrongTurn
HoennSeek_EventScript_PastWrongNortheast::
	setvar VAR_0x8004, 46
	setvar VAR_0x8005, 39
	goto HoennSeek_EventScript_PastWrongTurn
HoennSeek_EventScript_PastWrongWest::
	setvar VAR_0x8004, 10
	setvar VAR_0x8005, 32
	goto HoennSeek_EventScript_PastWrongTurn
HoennSeek_EventScript_PastWrongNorthwest::
	setvar VAR_0x8004, 11
	setvar VAR_0x8005, 28
	goto HoennSeek_EventScript_PastWrongTurn

HoennSeek_EventScript_PastWrongTurn:
	lockall
	setflag FLAG_HOENN_PAST_WRONG_TURN
	warpsilent MAP_ILEX_FOREST_PAST_HOENN, VAR_0x8004, VAR_0x8005
	waitstate
	releaseall
	end

HoennSeek_EventScript_PastWrongBack::
	lockall
	setvar VAR_TEMP_1, 0
	clearflag FLAG_HOENN_PAST_WRONG_TURN
	msgbox HoennSeek_Text_PastWrongTurn, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_PastLightHalfway::
	lockall
	applymovement LOCALID_HOENN_PAST_LIGHT, HoennSeek_Movement_PastLightBobs
	waitmovement 0
	msgbox HoennSeek_Text_PastLightHalfway, MSGBOX_DEFAULT
	releaseall
	end

@ ---------------------------------------------------------------- the ring of sun

@ The light is at (29,7), and you're two tiles from it.
HoennSeek_EventScript_PastLightEnd::
	lockall
	call HoennSeek_EventScript_PastFaceCelebi
	applymovement LOCALID_HOENN_PAST_LIGHT, HoennSeek_Movement_PastLightBobs
	waitmovement 0
	playse SE_M_MORNING_SUN
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_HOENN_PAST_LIGHT
	clearflag FLAG_HOENN_HIDE_PAST_CELEBI
	addobject LOCALID_HOENN_PAST_CELEBI
	fadescreenswapbuffers FADE_FROM_WHITE
	applymovement LOCALID_HOENN_PAST_CELEBI, HoennSeek_Movement_PangeaCelebiHop
	waitmovement 0
	playmoncry SPECIES_CELEBI, CRY_MODE_ENCOUNTER
	msgbox HoennSeek_Text_PastCelebi, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setvar VAR_0x8004, HOENN_LADDER_TOP_90
	specialvar VAR_RESULT, HoennScaledAceForScript
	copyvar VAR_0x8005, VAR_RESULT
	call_if_lt VAR_0x8005, 40, HoennSeek_EventScript_PastCelebiLevel
	setvar VAR_0x8004, SPECIES_CELEBI
	setvar VAR_0x8006, ITEM_NONE
	special CreateEnemyEventMon
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, HoennSeek_EventScript_PastCelebiCaught
	msgbox HoennSeek_Text_PastCelebiSpins, MSGBOX_DEFAULT
	closemessage
	playse SE_M_PETAL_DANCE
	applymovement LOCALID_HOENN_PAST_CELEBI, HoennSeek_Movement_PastCelebiSpins
	waitmovement 0
	setvar VAR_0x8004, SPECIES_CELEBI
	specialvar VAR_RESULT, HoennSpeciesOutOfReach
	call_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_PastBackGone
	call_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_PastBackOver
	goto HoennSeek_EventScript_PastGoHome

@ HnS's own level for it.
HoennSeek_EventScript_PastCelebiLevel:
	setvar VAR_0x8005, 40
	return
HoennSeek_EventScript_PastBackGone:
	setflag FLAG_HOENN_PAST_BACK_GONE
	return
HoennSeek_EventScript_PastBackOver:
	setflag FLAG_HOENN_PAST_BACK_OVER
	return

HoennSeek_EventScript_PastFaceCelebi:
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_gt VAR_0x8005, 7, HoennSeek_EventScript_PastFaceUp
	goto_if_lt VAR_0x8004, 29, HoennSeek_EventScript_PastFaceRight
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	return
HoennSeek_EventScript_PastFaceUp:
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	return
HoennSeek_EventScript_PastFaceRight:
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	return

HoennSeek_EventScript_PastCelebiCaught:
	setflag FLAG_CAUGHT_CELEBI
	setflag FLAG_HOENN_PAST_BACK_CAUGHT
	removeobject LOCALID_HOENN_PAST_CELEBI
	special GivePartyMonNationalRibbon
	delay 30
	@ He comes up the path from below the screen.
	clearflag FLAG_HOENN_HIDE_PAST_CARPENTER
	addobject LOCALID_HOENN_PAST_CARPENTER_CLEARING
	applymovement LOCALID_HOENN_PAST_CARPENTER_CLEARING, HoennSeek_Movement_PastCarpenterComes
	delay 48
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	waitmovement LOCALID_HOENN_PAST_CARPENTER_CLEARING
	msgbox HoennSeek_Text_PastCarpenterFinds, MSGBOX_DEFAULT
	closemessage
	playse SE_M_PETAL_DANCE
	goto HoennSeek_EventScript_PastGoHome

HoennSeek_EventScript_PastGoHome:
	fadescreenswapbuffers FADE_TO_WHITE
	clearflag FLAG_HOENN_PAST_INSIDE
	warpwhitefade MAP_ILEX_FOREST_HNS, 32, 37
	waitstate
	releaseall
	end

HoennSeek_Movement_PastLookAround:
	face_left
	delay_16
	face_right
	delay_16
	face_up
	delay_16
	step_end

HoennSeek_Movement_PastWalkToHim:
	delay_16
	walk_up
	walk_up
	walk_left
	step_end

HoennSeek_Movement_PastLightDriftsBy:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	delay_16
	delay_16
	delay_16
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

HoennSeek_Movement_PastLightBobs:
	jump_in_place_down
	jump_in_place_down
	jump_in_place_down
	step_end

HoennSeek_Movement_PastCelebiSpins:
	face_left
	delay_4
	face_up
	delay_4
	face_right
	delay_4
	face_down
	delay_4
	face_left
	delay_2
	face_up
	delay_2
	face_right
	delay_2
	face_down
	delay_2
	step_end

HoennSeek_Movement_PastCarpenterComes:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

@ ---------------------------------------------------------------- back at the shrine

@ ILEX FOREST's OnTransition. VAR_TEMP_1 2 starts the scene
@ (HoennSeek_IlexForest_PangeaFrameTable, hoenn_pangea_claude.inc).
HoennSeek_EventScript_PastForestHomeArm::
	call_if_set FLAG_HOENN_PAST_BACK_CAUGHT, HoennSeek_EventScript_PastForestHomeArmed
	call_if_set FLAG_HOENN_PAST_BACK_GONE, HoennSeek_EventScript_PastForestHomeArmed
	call_if_set FLAG_HOENN_PAST_BACK_OVER, HoennSeek_EventScript_PastForestHomeArmed
	return
HoennSeek_EventScript_PastForestHomeArmed:
	setvar VAR_TEMP_1, 2
	return

HoennSeek_EventScript_PastForestHome::
	lockall
	setvar VAR_TEMP_1, 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	goto_if_set FLAG_HOENN_PAST_BACK_CAUGHT, HoennSeek_EventScript_PastHomeCaught
	goto_if_set FLAG_HOENN_PAST_BACK_OVER, HoennSeek_EventScript_PastHomeOver
	clearflag FLAG_HOENN_PAST_BACK_GONE
	msgbox HoennSeek_Text_PastHomeGone, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_PastHomeCaught:
	clearflag FLAG_HOENN_PAST_BACK_CAUGHT
	msgbox HoennSeek_Text_PastHomeCaught, MSGBOX_DEFAULT
	closemessage
	call HoennSeek_EventScript_PastKurtComes
	msgbox HoennSeek_Text_PastKurt, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_PastKurtLeaves

HoennSeek_EventScript_PastHomeOver:
	clearflag FLAG_HOENN_PAST_BACK_OVER
	call HoennSeek_EventScript_PastKurtComes
	msgbox IlexForest_Text_KurtCaughtCelebi, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_PastKurtLeaves

@ HnS's own way in and out for KURT. Its flag is CELEBI's too.
HoennSeek_EventScript_PastKurtComes:
	clearflag FLAG_HIDE_CELEBI
	addobject LOCALID_ILEX_FOREST_KURT
	applymovement LOCALID_ILEX_FOREST_KURT, IlexForest_Movement_Kurt1
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	return

HoennSeek_EventScript_PastKurtLeaves:
	closemessage
	applymovement LOCALID_ILEX_FOREST_KURT, IlexForest_Movement_Kurt2
	waitmovement 0
	removeobject LOCALID_ILEX_FOREST_KURT
	setflag FLAG_HIDE_CELEBI
	setvar VAR_AZALEA_TOWN_STATE, 10
	setflag FLAG_HOENN_PAST_FOREST_DONE
	releaseall
	end

@ ---------------------------------------------------------------- the call

@ ETHAN or LYRA, once the BERRIES are laid (HoennPastForestDueCall,
@ src/hoenn_past_forest.c).
HoennSeek_EventScript_CallPastForest::
	setflag FLAG_HOENN_CALL_PAST_FOREST
	call HoennSeek_EventScript_NeighborSpeaker
	pokenavcall HoennSeek_Text_CallPastForest
	goto HoennSeek_EventScript_CallEnd

@ ---------------------------------------------------------------- who lives there

HoennSeek_EventScript_PastParas::
	lock
	faceplayer
	playmoncry SPECIES_PARAS, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_PastParasSound, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_PastParasLook, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_PastNoctowl::
	lock
	faceplayer
	playmoncry SPECIES_NOCTOWL, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_PastNoctowlSound, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_PastNoctowlLook, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_PastStantler::
	lock
	faceplayer
	playmoncry SPECIES_STANTLER, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_PastStantlerSound, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_PastStantlerLook, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- texts

HoennSeek_Text_PastDawnWait:
	.string "The three dishes glow softly. The\n"
	.string "GS BALL hums in your hands, then\l"
	.string "goes quiet.\p"
	.string "It seems to be waiting for\n"
	.string "first light.$"

HoennSeek_Text_PastLeaves:
	.string "The leaves turned green, then\n"
	.string "gold, then green again, faster\l"
	.string "than you could count…$"

HoennSeek_Text_PastArrive:
	.string "The air smells of rain and new\n"
	.string "wood. The shrine is gone.\p"
	.string "No. It isn't here yet.$"

HoennSeek_Text_PastCarpenterMeets:
	.string "CARPENTER: Whoa there! Where did\n"
	.string "you come from? Nobody comes this\l"
	.string "deep into the wood.\p"
	.string "Strange clothes, too. Never seen\n"
	.string "stitching like that.\p"
	.string "Me? I'm building something. The\n"
	.string "folk in AZALEA want a shrine for\l"
	.string "whatever looks after this forest.\p"
	.string "I've got the wood cut. What I\n"
	.string "haven't got is the right spot. I\l"
	.string "must have walked past every tree\l"
	.string "in here twice.$"

HoennSeek_Text_PastCarpenterLight:
	.string "CARPENTER: …Did you see that? That\n"
	.string "light's been teasing me since\l"
	.string "sunup. I'm too old to run\l"
	.string "after it.\p"
	.string "You aren't, though. Go on! Keep it\n"
	.string "in sight. This forest turns you\l"
	.string "around if you don't.$"

HoennSeek_Text_PastCarpenterAgain:
	.string "CARPENTER: Follow the light, not\n"
	.string "the path. The path's a liar.$"

HoennSeek_Text_PastWrongTurn:
	.string "The trees all look the same.\n"
	.string "You've come back to the\l"
	.string "last clearing.$"

HoennSeek_Text_PastLightLost:
	.string "The light is gone. When the leaves\n"
	.string "settle, you're back where\l"
	.string "you started.$"

HoennSeek_Text_PastCarpenterBack:
	.string "CARPENTER: Back already? Don't\n"
	.string "fret. It'll come around again. It\l"
	.string "always does.$"

HoennSeek_Text_PastLightHalfway:
	.string "The light waits for you, bobbing\n"
	.string "up and down. It almost looks like\l"
	.string "it's laughing.$"

HoennSeek_Text_PastCelebi:
	.string "CELEBI turns in the air to face\n"
	.string "you. All around it, flowers\l"
	.string "are opening.$"

HoennSeek_Text_PastCarpenterFinds:
	.string "CARPENTER: Hah… hah… There you\n"
	.string "are! And the light's gone out.\p"
	.string "Look at this place. Sun on the\n"
	.string "ground, all the way in here. This\l"
	.string "is it. This is the spot!\p"
	.string "Three stones, I think. One for\n"
	.string "each wood it's fond of. And a\l"
	.string "hollow in the middle, for… hm. For\l"
	.string "something round. I couldn't tell\l"
	.string "you why.\p"
	.string "Thank you, stranger. If I ever\n"
	.string "have grandchildren, they'll hear\l"
	.string "about you. They won't believe\l"
	.string "a word.$"

HoennSeek_Text_PastHomeCaught:
	.string "Three little stone dishes, and a\n"
	.string "hollow in the middle.\p"
	.string "It's the same sun on the ground.$"

HoennSeek_Text_PastCelebiSpins:
	.string "CELEBI spun once, and the whole\n"
	.string "forest spun with it…$"

HoennSeek_Text_PastHomeGone:
	.string "The GS BALL is in your hands\n"
	.string "again. It's still warm. Perhaps at\l"
	.string "the next dawn…$"

HoennSeek_Text_PastKurt:
	.string "KURT: {PLAYER}! I saw the light\n"
	.string "from my workshop. Were you… gone,\l"
	.string "just now?\p"
	.string "…An old man with his tools on his\n"
	.string "back? Couldn't find the\l"
	.string "right spot?\p"
	.string "That was my grandfather. He built\n"
	.string "this shrine.\p"
	.string "He used to tell us about a\n"
	.string "stranger in odd clothes, who came\l"
	.string "out of the trees and went running\l"
	.string "after a light. We always thought\l"
	.string "he made it up.\p"
	.string "So it was you. Hah! He was telling\n"
	.string "the truth the whole time.\p"
	.string "I'd better get home. I feel like\n"
	.string "making something.$"

HoennSeek_Text_PastKurtHint:
	.string "My grandfather used to say the\n"
	.string "shrine is only half here. The\l"
	.string "other half, he said, is back when\l"
	.string "he built it.\p"
	.string "He always went to see it at dawn.$"

HoennSeek_Text_CallPastForest:
	.string "{PLAYER}! KURT just phoned PROF.\n"
	.string "ELM. He says the ILEX FOREST\l"
	.string "shrine has started to glow!\p"
	.string "He thinks something is meant to\n"
	.string "happen there at dawn. His\l"
	.string "grandfather always went to see\l"
	.string "it then.\p"
	.string "Bring the GS BALL, okay? And tell\n"
	.string "me everything!$"

HoennSeek_Text_PastParasSound:
	.string "Pra… rassss…$"

HoennSeek_Text_PastParasLook:
	.string "The PARAS is digging at the roots\n"
	.string "of an old tree. The mushrooms on\l"
	.string "its back smell of rain.$"

HoennSeek_Text_PastNoctowlSound:
	.string "Hoo… hoooo…$"

HoennSeek_Text_PastNoctowlLook:
	.string "The NOCTOWL tilts its head,\n"
	.string "further and further. It has never\l"
	.string "seen a person before.$"

HoennSeek_Text_PastStantlerSound:
	.string "Fweeee!$"

HoennSeek_Text_PastStantlerLook:
	.string "The STANTLER doesn't run. Nobody\n"
	.string "has ever given it a reason to.$"
