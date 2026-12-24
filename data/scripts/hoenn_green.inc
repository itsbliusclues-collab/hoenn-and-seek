@ Hoenn & Seek, region content plan part 6 (Dec 20): GREEN, part A.
@
@ GREEN is the girl from PALLET TOWN who left before RED and BLUE did and
@ hasn't been home since. After you become KANTO CHAMPION she's always one
@ step ahead of you (src/hoenn_green.c decides who is out):
@
@   1. Three notes signed G: MT. MOON's square, the SAFARI BEACH, the
@      CERULEAN CAPE (signs on rocks, silent until you're CHAMPION).
@   2. With all three read, a woman in CELADON tips you off about the alley
@      beside the POKéMON CENTER. The alley is empty; talk to her again and
@      she turns out to be GREEN's DITTO, which leaves a last note.
@   3. GREEN waits at the CERULEAN CAPE at night: a battle (RUN forfeits,
@      like the friends' battles), then she tells you who she is.
@
@ Part B (her tag battle, the walk home, PALLET) follows in its own PR.
@
@ Flags: FLAG_HOENN_GREEN_* (HOENN_23_FLAGS_SPARE + 0x09-0x13). Trainer:
@ TRAINER_CORY_5, on SILVER's top-90 ladder (src/hoenn_scaling.c).

@ ---------------------------------------------------------------- 1. the notes
HoennSeek_EventScript_GreenNoteMoon::
	lockall
	goto_if_unset FLAG_IS_KANTO_CHAMPION, HoennSeek_EventScript_GreenNoteNothing
	goto_if_set FLAG_HOENN_GREEN_NOTE_MOON, HoennSeek_EventScript_GreenNoteAgain
	msgbox HoennSeek_Text_GreenNoteMoon, MSGBOX_DEFAULT
	setflag FLAG_HOENN_GREEN_NOTE_MOON
	goto HoennSeek_EventScript_GreenNoteRead

HoennSeek_EventScript_GreenNoteSafari::
	lockall
	goto_if_unset FLAG_IS_KANTO_CHAMPION, HoennSeek_EventScript_GreenNoteNothing
	goto_if_set FLAG_HOENN_GREEN_NOTE_SAFARI, HoennSeek_EventScript_GreenNoteAgain
	msgbox HoennSeek_Text_GreenNoteSafari, MSGBOX_DEFAULT
	setflag FLAG_HOENN_GREEN_NOTE_SAFARI
	goto HoennSeek_EventScript_GreenNoteRead

HoennSeek_EventScript_GreenNoteCape::
	lockall
	goto_if_unset FLAG_IS_KANTO_CHAMPION, HoennSeek_EventScript_GreenNoteNothing
	goto_if_set FLAG_HOENN_GREEN_NOTE_CAPE, HoennSeek_EventScript_GreenNoteAgain
	msgbox HoennSeek_Text_GreenNoteCape, MSGBOX_DEFAULT
	setflag FLAG_HOENN_GREEN_NOTE_CAPE
	goto HoennSeek_EventScript_GreenNoteRead

@ After reading one: the third remarks that they're all in the same hand.
HoennSeek_EventScript_GreenNoteRead::
	specialvar VAR_RESULT, HoennGreenNoteCount
	goto_if_lt VAR_RESULT, 3, HoennSeek_EventScript_GreenNoteDone
	msgbox HoennSeek_Text_GreenNotesAll, MSGBOX_DEFAULT
HoennSeek_EventScript_GreenNoteDone::
	releaseall
	end

HoennSeek_EventScript_GreenNoteAgain::
	msgbox HoennSeek_Text_GreenNoteAgain, MSGBOX_DEFAULT
	releaseall
	end

@ Before you're CHAMPION there's no note yet: the rock says nothing.
HoennSeek_EventScript_GreenNoteNothing::
	releaseall
	end

@ ---------------------------------------------------------------- 2. CELADON
HoennSeek_EventScript_GreenStranger::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_GREEN_TIP_CHECKED, HoennSeek_EventScript_GreenStrangerReveal
	goto_if_set FLAG_HOENN_GREEN_TIP, HoennSeek_EventScript_GreenStrangerHurry
	msgbox HoennSeek_Text_GreenStrangerTip, MSGBOX_DEFAULT
	setflag FLAG_HOENN_GREEN_TIP
	release
	end

HoennSeek_EventScript_GreenStrangerHurry::
	msgbox HoennSeek_Text_GreenStrangerHurry, MSGBOX_DEFAULT
	release
	end

@ She was GREEN's DITTO all along: a white flash, then it hops off.
HoennSeek_EventScript_GreenStrangerReveal::
	msgbox HoennSeek_Text_GreenStrangerReveal, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, LOCALID_HOENN_GREEN_STRANGER
	setvar VAR_0x8005, 3
	special HoennFlashObjectWhite
	waitstate
	removeobject LOCALID_HOENN_GREEN_STRANGER
	clearflag FLAG_HOENN_HIDE_GREEN_DITTO
	addobject LOCALID_HOENN_GREEN_DITTO
	playmoncry SPECIES_DITTO, CRY_MODE_NORMAL
	applymovement LOCALID_HOENN_GREEN_DITTO, HoennSeek_Movement_GreenDittoHop
	waitmovement 0
	waitmoncry
	msgbox HoennSeek_Text_GreenDittoNote, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HOENN_GREEN_DITTO_SEEN
	setvar VAR_LAST_TALKED, LOCALID_HOENN_GREEN_DITTO
	specialvar VAR_RESULT, HoennJennyLeadLeave
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_GreenDittoWalkOff
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_GREEN_DITTO
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

HoennSeek_EventScript_GreenDittoWalkOff::
	waitmovement VAR_0x8004
	removeobject VAR_0x8004
	release
	end

HoennSeek_Movement_GreenDittoHop:
	jump_in_place_down
	jump_in_place_down
	step_end

@ The alley beside the POKéMON CENTER: empty, once she's sent you there.
HoennSeek_EventScript_GreenAlley::
	lockall
	goto_if_unset FLAG_HOENN_GREEN_TIP, HoennSeek_EventScript_GreenNoteNothing
	goto_if_set FLAG_HOENN_GREEN_DITTO_SEEN, HoennSeek_EventScript_GreenNoteNothing
	msgbox HoennSeek_Text_GreenAlley, MSGBOX_DEFAULT
	setflag FLAG_HOENN_GREEN_TIP_CHECKED
	releaseall
	end

@ ---------------------------------------------------------------- 3. the cape
HoennSeek_EventScript_GreenCape::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_GREEN_MET, HoennSeek_EventScript_GreenCapeMet
	goto_if_set FLAG_HOENN_GREEN_FOUGHT, HoennSeek_EventScript_GreenCapeAgain
	msgbox HoennSeek_Text_GreenCapeIntro, MSGBOX_DEFAULT
	setflag FLAG_HOENN_GREEN_FOUGHT
	goto HoennSeek_EventScript_GreenCapeBattle

@ You whited out last time: she offers another go.
HoennSeek_EventScript_GreenCapeAgain::
	msgbox HoennSeek_Text_GreenCapeAgain, MSGBOX_DEFAULT
HoennSeek_EventScript_GreenCapeBattle::
	closemessage
	cleartrainerflag TRAINER_CORY_5
	trainerbattle_no_intro TRAINER_CORY_5, HoennSeek_Text_GreenDefeat
	specialvar VAR_RESULT, GetBattleOutcome
	call_if_eq VAR_RESULT, B_OUTCOME_FORFEITED, HoennSeek_EventScript_GreenCapeRan
	msgbox HoennSeek_Text_GreenCapeWho, MSGBOX_DEFAULT
	setflag FLAG_HOENN_GREEN_MET
	release
	end

HoennSeek_EventScript_GreenCapeRan::
	msgbox HoennSeek_Text_GreenCapeRan, MSGBOX_DEFAULT
	return

@ After you've met her: two ROCKET grunts come for her notes (beat 4), then
@ she asks you to walk her home (beat 5).
HoennSeek_EventScript_GreenCapeMet::
	goto_if_set FLAG_HOENN_GREEN_ROCKETS_WON, HoennSeek_EventScript_GreenAskHome
	msgbox HoennSeek_Text_GreenCapeMet, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_HOENN_GREEN_CAPE, Common_Movement_ExclamationMark
	waitmovement 0
	clearflag FLAG_HOENN_HIDE_GREEN_ROCKETS
	addobject LOCALID_HOENN_GREEN_ROCKET_1
	addobject LOCALID_HOENN_GREEN_ROCKET_2
	applymovement LOCALID_HOENN_GREEN_ROCKET_1, HoennSeek_Movement_GreenRocketsIn
	applymovement LOCALID_HOENN_GREEN_ROCKET_2, HoennSeek_Movement_GreenRocketsIn
	applymovement LOCALID_HOENN_GREEN_CAPE, Common_Movement_FaceLeft
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement LOCALID_HOENN_GREEN_ROCKET_1
	msgbox HoennSeek_Text_GreenRocketsDemand, MSGBOX_DEFAULT
	applymovement LOCALID_HOENN_GREEN_CAPE, Common_Movement_FacePlayer
	waitmovement 0
	msgbox HoennSeek_Text_GreenAskTag, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_GreenRocketsLeave
	msgbox HoennSeek_Text_GreenTagChoose, MSGBOX_DEFAULT
	special SavePlayerParty
	fadescreen FADE_TO_BLACK
	special ChooseHalfPartyForBattle
	waitstate
	goto_if_ne VAR_RESULT, 0, HoennSeek_EventScript_GreenTagBattle
	special LoadPlayerParty
HoennSeek_EventScript_GreenRocketsLeave:
	msgbox HoennSeek_Text_GreenRocketsLeave, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_GREEN_ROCKET_1, HoennSeek_Movement_GreenRocketsOut
	applymovement LOCALID_HOENN_GREEN_ROCKET_2, HoennSeek_Movement_GreenRocketsOut
	waitmovement 0
	removeobject LOCALID_HOENN_GREEN_ROCKET_1
	removeobject LOCALID_HOENN_GREEN_ROCKET_2
	msgbox HoennSeek_Text_GreenRocketsGone, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_GreenTagBattle:
	cleartrainerflag TRAINER_EDWIN_2
	cleartrainerflag TRAINER_EDWIN_3
	multi_2_vs_2 TRAINER_EDWIN_2, HoennSeek_Text_GreenRocket1Defeat, TRAINER_EDWIN_3, HoennSeek_Text_GreenRocket2Defeat, PARTNER_GREEN
	switch VAR_RESULT
	case B_OUTCOME_WON, HoennSeek_EventScript_GreenTagWon
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	waitstate

HoennSeek_EventScript_GreenTagWon:
	setflag FLAG_HOENN_GREEN_ROCKETS_WON
	msgbox HoennSeek_Text_GreenRocketsBeaten, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_GREEN_ROCKET_1
	removeobject LOCALID_HOENN_GREEN_ROCKET_2
	setflag FLAG_HOENN_HIDE_GREEN_ROCKETS
	fadescreenswapbuffers FADE_FROM_BLACK
	applymovement LOCALID_HOENN_GREEN_CAPE, Common_Movement_FacePlayer
	waitmovement 0
	msgbox HoennSeek_Text_GreenThanksTag, MSGBOX_DEFAULT
HoennSeek_EventScript_GreenAskHome::
	msgbox HoennSeek_Text_GreenAskHome, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_GreenNotYet
	msgbox HoennSeek_Text_GreenLetsGo, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HOENN_GREEN_HOME
	fadescreen FADE_TO_BLACK
	warp MAP_PALLET_TOWN_HOUSE3_HNS, 4, 7
	waitstate
	end

HoennSeek_EventScript_GreenNotYet:
	msgbox HoennSeek_Text_GreenNotYet, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_GreenRocket::
	lock
	msgbox HoennSeek_Text_GreenRocketTalk, MSGBOX_DEFAULT
	release
	end

@ They come along the shore path and up the stairs, from off screen, and go back
@ the same way.
HoennSeek_Movement_GreenRocketsIn:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	face_right
	step_end

HoennSeek_Movement_GreenRocketsOut:
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

@ ---------------------------------------------------------------- 5. home
@ GREEN steps in ahead of you the first time; her mother comes over.
HoennSeek_EventScript_GreenHouseOnTransition::
	goto_if_unset FLAG_HOENN_GREEN_HOME, HoennSeek_EventScript_GreenHouseNone
	goto_if_set FLAG_HOENN_GREEN_HOMECOMING, HoennSeek_EventScript_GreenHouseBlue
	setvar VAR_TEMP_1, 1
	setobjectxyperm LOCALID_HOENN_GREEN_HOME, 4, 6
	setobjectmovementtype LOCALID_HOENN_GREEN_HOME, MOVEMENT_TYPE_FACE_UP
HoennSeek_EventScript_GreenHouseNone:
	end

@ Part C: BLUE drops in once, the next time you come by after the homecoming.
HoennSeek_EventScript_GreenHouseBlue:
	goto_if_set FLAG_HOENN_GREEN_BLUE_SCENE, HoennSeek_EventScript_GreenHouseNone
	setvar VAR_TEMP_1, 2
	end

HoennSeek_GreenHouseOnFrame::
	map_script_2 VAR_TEMP_1, 1, HoennSeek_EventScript_GreenHomecoming
	map_script_2 VAR_TEMP_1, 2, HoennSeek_EventScript_GreenBlueVisit
	.2byte 0

HoennSeek_EventScript_GreenBlueVisit::
	lockall
	applymovement LOCALID_HOENN_GREEN_BLUE, Common_Movement_FaceRight
	waitmovement 0
	msgbox HoennSeek_Text_GreenBlue1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_GREEN_HOME, Common_Movement_FaceDown
	waitmovement 0
	msgbox HoennSeek_Text_GreenBlue1b, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_GREEN_BLUE, Common_Movement_FaceDown
	waitmovement 0
	msgbox HoennSeek_Text_GreenBlue2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_GREEN_BLUE, Common_Movement_FaceRight
	waitmovement 0
	msgbox HoennSeek_Text_GreenBlue3, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, HoennSeek_Movement_GreenStepAside
	waitmovement 0
	applymovement LOCALID_HOENN_GREEN_BLUE, HoennSeek_Movement_GreenBlueOut
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_HOENN_GREEN_BLUE
	applymovement LOCALID_HOENN_GREEN_HOME, Common_Movement_FacePlayer
	waitmovement 0
	msgbox HoennSeek_Text_GreenBlue4, MSGBOX_DEFAULT
	setflag FLAG_HOENN_GREEN_BLUE_SCENE
	setvar VAR_TEMP_1, 0
	releaseall
	end

HoennSeek_Movement_GreenStepAside:
	walk_right
	face_left
	step_end

HoennSeek_Movement_GreenBlueOut:
	walk_down
	walk_down
	walk_down
	step_end

HoennSeek_EventScript_GreenHomecoming::
	lockall
	msgbox HoennSeek_Text_GreenHomeIm, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_HOENN_GREEN_MOM, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_HOENN_GREEN_MOM, HoennSeek_Movement_GreenMomOver
	waitmovement 0
	applymovement LOCALID_HOENN_GREEN_HOME, Common_Movement_FaceRight
	waitmovement 0
	msgbox HoennSeek_Text_GreenMomWelcome, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_GREEN_MOM, HoennSeek_Movement_GreenHeart
	applymovement LOCALID_HOENN_GREEN_HOME, HoennSeek_Movement_GreenHeart
	waitmovement 0
	msgbox HoennSeek_Text_GreenHomeTalk, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_GREEN_HOME, HoennSeek_Movement_GreenToTable
	applymovement LOCALID_HOENN_GREEN_MOM, HoennSeek_Movement_GreenMomBack
	waitmovement 0
	applymovement LOCALID_HOENN_GREEN_HOME, Common_Movement_FacePlayer
	waitmovement 0
	msgbox HoennSeek_Text_GreenHomeThanks, MSGBOX_DEFAULT
	setflag FLAG_HOENN_GREEN_HOMECOMING
	setvar VAR_TEMP_1, 0
	releaseall
	end

HoennSeek_Movement_GreenMomOver:
	walk_down
	walk_down
	walk_left
	walk_left
	face_left
	step_end

HoennSeek_Movement_GreenMomBack:
	walk_right
	walk_right
	walk_up
	walk_up
	face_left
	step_end

HoennSeek_Movement_GreenToTable:
	walk_up
	walk_up
	face_right
	step_end

HoennSeek_Movement_GreenHeart:
	emote_heart
	delay_16
	step_end

HoennSeek_EventScript_GreenMom::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_GREEN_HOME, HoennSeek_EventScript_GreenMomHappy
	goto_if_set FLAG_HOENN_GREEN_MOM_TOLD, HoennSeek_EventScript_GreenMomAgain
	msgbox HoennSeek_Text_GreenMomStory, MSGBOX_DEFAULT
	setflag FLAG_HOENN_GREEN_MOM_TOLD
	release
	end

HoennSeek_EventScript_GreenMomAgain:
	msgbox HoennSeek_Text_GreenMomAgain, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_GreenMomHappy:
	msgbox HoennSeek_Text_GreenMomHappy, MSGBOX_DEFAULT
	release
	end

@ At home: a rumor a week, a battle a week, and once, her DITTO for a CLEFAIRY.
HoennSeek_EventScript_GreenHome::
	lock
	faceplayer
	call HoennSeek_EventScript_TradeOwnerSeesFollower
	goto_if_unset FLAG_HOENN_WEEKLY_GREEN_RUMOR, HoennSeek_EventScript_GreenRumor
	goto_if_unset FLAG_HOENN_WEEKLY_GREEN_BATTLE, HoennSeek_EventScript_GreenAskBattle
HoennSeek_EventScript_GreenHomeTrade:
	goto_if_set FLAG_HOENN_GREEN_TRADED, HoennSeek_EventScript_GreenIdle
	ingame_trade INGAME_TRADE_DITTO, HoennSeek_Text_GreenTradeAsk, HoennSeek_EventScript_GreenTradeNo, HoennSeek_EventScript_GreenTradeWrong, HoennSeek_Text_GreenTradeThanks
	setflag FLAG_HOENN_GREEN_TRADED
	call HoennSeek_EventScript_TradedMonArrives
	release
	end

HoennSeek_EventScript_GreenTradeNo::
	msgbox HoennSeek_Text_GreenTradeNo, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_GreenTradeWrong::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox HoennSeek_Text_GreenTradeWrong, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_GreenIdle:
	msgbox HoennSeek_Text_GreenIdle, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_GreenRumor:
	setflag FLAG_HOENN_WEEKLY_GREEN_RUMOR
	callnative HoennSeek_FieldNotesCount
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_GreenRumorNone
	msgbox HoennSeek_Text_GreenRumorIntro, MSGBOX_DEFAULT
	callnative HoennSeek_FieldNotesHint
	callstd MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_GreenRumorNone:
	msgbox HoennSeek_Text_GreenRumorNone, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_GreenAskBattle:
	msgbox HoennSeek_Text_GreenAskBattle, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_GreenHomeTrade
	closemessage
	cleartrainerflag TRAINER_CORY_5
	trainerbattle_no_intro TRAINER_CORY_5, HoennSeek_Text_GreenDefeat
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_FORFEITED, HoennSeek_EventScript_GreenHomeRan
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, HoennSeek_EventScript_GreenHomeLost
	setflag FLAG_HOENN_WEEKLY_GREEN_BATTLE
	msgbox HoennSeek_Text_GreenHomeWon, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_GreenHomeRan:
	msgbox HoennSeek_Text_GreenHomeRan, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_GreenHomeLost:
	msgbox HoennSeek_Text_GreenHomeLost, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_GreenPhoto::
	lockall
	msgbox HoennSeek_Text_GreenPhoto, MSGBOX_DEFAULT
	releaseall
	end

@ ---------------------------------------------------------------- part C: ties
@ PROF. OAK, once you've met her (one call at the end of OakJournal).
HoennSeek_EventScript_OakGreen::
	goto_if_unset FLAG_HOENN_GREEN_MET, HoennSeek_EventScript_GreenTieNone
	goto_if_set FLAG_HOENN_GREEN_OAK_TOLD, HoennSeek_EventScript_GreenTieNone
	lock
	faceplayer
	msgbox HoennSeek_Text_OakGreen, MSGBOX_DEFAULT
	setflag FLAG_HOENN_GREEN_OAK_TOLD
	release
	end

HoennSeek_EventScript_GreenTieNone:
	return

@ ETHAN or LYRA at OAK's lab (called after their speaker is set).
HoennSeek_EventScript_NeighborGreen::
	goto_if_unset FLAG_HOENN_GREEN_MET, HoennSeek_EventScript_GreenTieNone
	goto_if_set FLAG_HOENN_GREEN_HOME, HoennSeek_EventScript_NeighborGreenHome
	goto_if_set FLAG_HOENN_GREEN_NEIGHBOR_NOTE, HoennSeek_EventScript_GreenTieNone
	msgbox HoennSeek_Text_NeighborGreenNote, MSGBOX_DEFAULT
	setflag FLAG_HOENN_GREEN_NEIGHBOR_NOTE
	release
	end

HoennSeek_EventScript_NeighborGreenHome:
	random 2
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_GreenTieNone
	msgbox HoennSeek_Text_NeighborGreenHome, MSGBOX_DEFAULT
	release
	end

@ JENNY in VIRIDIAN after the safe (her talk is already locked).
HoennSeek_EventScript_JennyGreenFile::
	goto_if_unset FLAG_HOENN_GREEN_DITTO_SEEN, HoennSeek_EventScript_GreenTieNone
	goto_if_set FLAG_HOENN_GREEN_HOME, HoennSeek_EventScript_JennyGreenClosed
	msgbox HoennSeek_Text_JennyGreenFile, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_JennyPatrol @ 2.3 P11d

HoennSeek_EventScript_JennyGreenClosed:
	random 2
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_GreenTieNone
	msgbox HoennSeek_Text_JennyGreenClosed, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_JennyPatrol @ 2.3 P11d

@ BRENDAN once she's home.
HoennSeek_EventScript_CallGreenHome::
	setflag FLAG_HOENN_CALL_GREEN_HOME
	setspeaker HoennSeek_Text_NameBrendan
	pokenavcall HoennSeek_Text_CallGreenHome
	goto HoennSeek_EventScript_CallEnd

@ ---------------------------------------------------------------- texts
HoennSeek_Text_GreenNoteMoon:
	.string "There's a scrap of paper tucked\n"
	.string "under the rock.\p"
	.string "'The CLEFAIRY dance on MONDAY nights.\n"
	.string "Too slow! -G'$"

HoennSeek_Text_GreenNoteSafari:
	.string "There's a scrap of paper tucked\n"
	.string "under the rock.\p"
	.string "'Caught the rare one already.\n"
	.string "Too slow! -G'$"

HoennSeek_Text_GreenNoteCape:
	.string "There's a scrap of paper tucked\n"
	.string "under the rock.\p"
	.string "'Nice view, isn't it, CHAMPION?\n"
	.string "Too slow! -G'$"

HoennSeek_Text_GreenNotesAll:
	.string "All three notes are in the same\n"
	.string "neat hand.\p"
	.string "Whoever G is, they've been one step\n"
	.string "ahead of you all over KANTO.$"

HoennSeek_Text_GreenNoteAgain:
	.string "'Too slow! -G'$"

HoennSeek_Text_GreenStrangerTip:
	.string "Oh! You're the new KANTO CHAMPION,\n"
	.string "aren't you?\p"
	.string "Looking for someone who signs her\n"
	.string "notes with a G?\p"
	.string "I saw a girl like that slip into the\n"
	.string "alley beside the POKéMON CENTER.\p"
	.string "Go on, quick, before she's gone!$"

HoennSeek_Text_GreenStrangerHurry:
	.string "The alley beside the POKéMON CENTER!\n"
	.string "Hurry, before she's gone!$"

HoennSeek_Text_GreenStrangerReveal:
	.string "Hmm? Nobody there?\n"
	.string "How strange…\p"
	.string "…\p"
	.string "Hee hee!$"

HoennSeek_Text_GreenDittoNote:
	.string "The woman was a DITTO all along!\p"
	.string "It left a note behind.\p"
	.string "'Had to slow you down somehow.\n"
	.string "The CERULEAN CAPE, tonight. -G'$"

HoennSeek_Text_GreenAlley:
	.string "Nothing back here but an empty crate.\p"
	.string "That woman sent you the wrong way…\n"
	.string "or did she?$"

HoennSeek_Text_GreenCapeIntro:
	.string "…You found me.\n"
	.string "Took you long enough!\p"
	.string "The notes were mine. The DITTO was\n"
	.string "mine too.\p"
	.string "I wanted to see the CHAMPION all of\n"
	.string "KANTO keeps talking about.\p"
	.string "So show me what you've got!$"

HoennSeek_Text_GreenCapeAgain:
	.string "Back for more?\n"
	.string "Good. Let's go!$"

HoennSeek_Text_GreenDefeat:
	.string "Okay, okay!\n"
	.string "You're the real deal.$"

HoennSeek_Text_GreenCapeRan:
	.string "Running away? Fine, I'll call that\n"
	.string "a draw. I still owe you my name.$"

HoennSeek_Text_GreenCapeWho:
	.string "GREEN: I'm GREEN. I'm from PALLET\n"
	.string "TOWN, like RED and BLUE.\p"
	.string "I left before either of them did,\n"
	.string "and I haven't been home since.\p"
	.string "I'm always one step ahead of\n"
	.string "everyone. Well, until tonight.\p"
	.string "Thanks for chasing me.\n"
	.string "It was fun!$"

HoennSeek_Text_GreenCapeMet:
	.string "GREEN: I like watching the sea from\n"
	.string "the cape at night.\p"
	.string "I might stick around KANTO a while.\n"
	.string "Maybe I'll even go home.$"

HoennSeek_Text_GreenRocketsDemand:
	.string "GRUNT: Well, well. 'G', the girl\n"
	.string "who's been everywhere in KANTO.\p"
	.string "You've been taking notes on rare\n"
	.string "POKéMON, haven't you?\p"
	.string "Hand them over, and nobody gets hurt.$"

HoennSeek_Text_GreenAskTag:
	.string "GREEN: ROCKET? I thought they were\n"
	.string "gone for good…\p"
	.string "Two on one isn't fair, though.\n"
	.string "Will you fight with me?$"

HoennSeek_Text_GreenTagChoose:
	.string "GREEN: Pick your team!$"

HoennSeek_Text_GreenRocketsLeave:
	.string "GRUNT: Tch. Another time, then.\n"
	.string "We know where to find you, 'G'.$"

HoennSeek_Text_GreenRocketsGone:
	.string "GREEN: They'll be back.\n"
	.string "I could use a hand when they are.$"

HoennSeek_Text_GreenRocket1Defeat:
	.string "No way! Two CHAMPIONS?$"

HoennSeek_Text_GreenRocket2Defeat:
	.string "We were told she'd be alone!$"

HoennSeek_Text_GreenRocketsBeaten:
	.string "GRUNT: Fine! Keep your notes.\n"
	.string "Let's get out of here!$"

HoennSeek_Text_GreenThanksTag:
	.string "GREEN: We make a good team!\p"
	.string "ROCKET knowing my name, though…\n"
	.string "Being on my own lost its fun.$"

HoennSeek_Text_GreenAskHome:
	.string "GREEN: I think it's time I went home\n"
	.string "to PALLET.\p"
	.string "Will you walk me there?\n"
	.string "I'd rather not go by myself.$"

HoennSeek_Text_GreenLetsGo:
	.string "GREEN: Thanks. Let's go!$"

HoennSeek_Text_GreenNotYet:
	.string "GREEN: Okay. I'll be here when\n"
	.string "you're ready.$"

HoennSeek_Text_GreenRocketTalk:
	.string "Don't get in our way, kid!$"

HoennSeek_Text_GreenHomeIm:
	.string "GREEN: Mom? I'm home.$"

HoennSeek_Text_GreenMomWelcome:
	.string "MOM: GREEN!\n"
	.string "Is it really you?\p"
	.string "You've grown so much!$"

HoennSeek_Text_GreenHomeTalk:
	.string "GREEN: Sorry I stayed away so long.\n"
	.string "I kept wanting to be one step ahead.\p"
	.string "MOM: You're home now.\n"
	.string "That's all that matters.$"

HoennSeek_Text_GreenHomeThanks:
	.string "GREEN: Thanks for walking me home,\n"
	.string "{PLAYER}.\p"
	.string "Come by sometime.\n"
	.string "I'll have rumors for you, and a\l"
	.string "battle, if you're up for it.$"

HoennSeek_Text_GreenMomStory:
	.string "My daughter left on her journey\n"
	.string "years ago, before RED and BLUE.\p"
	.string "She sends a postcard now and then,\n"
	.string "but she never says where she is.\p"
	.string "If you meet a girl who signs her\n"
	.string "notes with a G, tell her to come home.$"

HoennSeek_Text_GreenMomAgain:
	.string "My GREEN signs everything with a G.\n"
	.string "She always did, even as a little girl.$"

HoennSeek_Text_GreenMomHappy:
	.string "Thank you for bringing GREEN home.\p"
	.string "Now if only RED would come down\n"
	.string "from that mountain…$"

HoennSeek_Text_GreenTradeAsk:
	.string "GREEN: My DITTO was the stranger who\n"
	.string "sent you the wrong way in CELADON.\p"
	.string "It's my best trickster. But I've\n"
	.string "always wanted a {STR_VAR_1}.\p"
	.string "Will you trade me a {STR_VAR_1}\n"
	.string "for my {STR_VAR_2}?$"

HoennSeek_Text_GreenTradeThanks:
	.string "GREEN: A {STR_VAR_1}! So cute!\p"
	.string "DITTY JR., go fool somebody else\n"
	.string "for a change!$"

HoennSeek_Text_GreenTradeNo:
	.string "GREEN: No? Well, the offer stands.$"

HoennSeek_Text_GreenTradeWrong:
	.string "GREEN: That's not a {STR_VAR_1}.\n"
	.string "Nice try, though!$"

HoennSeek_Text_GreenIdle:
	.string "GREEN: Mom keeps feeding me.\n"
	.string "I might never leave again!$"

HoennSeek_Text_GreenRumorIntro:
	.string "GREEN: I still hear things.\n"
	.string "Here's this week's rumor:$"

HoennSeek_Text_GreenRumorNone:
	.string "GREEN: I've got no rumors left for you.\n"
	.string "You've found everything I've heard of!$"

HoennSeek_Text_GreenAskBattle:
	.string "GREEN: Up for our weekly battle?$"

HoennSeek_Text_GreenHomeWon:
	.string "GREEN: You win this week.\n"
	.string "Next week's mine!$"

HoennSeek_Text_GreenHomeRan:
	.string "GREEN: Running? I'll call that a\n"
	.string "draw. Try again later!$"

HoennSeek_Text_GreenHomeLost:
	.string "GREEN: Too slow!\n"
	.string "Come back when you're ready.$"

HoennSeek_Text_GreenPhoto:
	.string "A photo of three kids in front of\n"
	.string "PROF. OAK's lab.\p"
	.string "A girl in a white hat, a boy with a\n"
	.string "red cap and a boy with spiky hair.$"

HoennSeek_Text_GreenBlue1:
	.string "BLUE: So the rumors were true.\n"
	.string "You really came home.$"

HoennSeek_Text_GreenBlue1b:
	.string "GREEN: Hello to you too, BLUE.\n"
	.string "Still sulking about the LEAGUE?$"

HoennSeek_Text_GreenBlue2:
	.string "BLUE: Hey, {PLAYER}.\p"
	.string "Those 'Too slow!' notes all over\n"
	.string "KANTO… I knew that handwriting.\p"
	.string "She used to leave them on my\n"
	.string "bike when we were kids.$"

HoennSeek_Text_GreenBlue3:
	.string "BLUE: Don't vanish again without\n"
	.string "telling anyone, got it?\p"
	.string "Gramps worried. Your mom worried.\n"
	.string "I… Well. Smell ya later!$"

HoennSeek_Text_GreenBlue4:
	.string "GREEN: He missed me.\n"
	.string "He'll never say it, though.$"

HoennSeek_Text_OakGreen:
	.string "PROF. OAK: You found GREEN?\n"
	.string "So she's back in KANTO!\p"
	.string "As a girl she used to sneak into\n"
	.string "my lab to read my notes on\l"
	.string "legendary POKéMON.\p"
	.string "Her rumors and your journal are\n"
	.string "the same list, you know.\p"
	.string "The two of you should compare\n"
	.string "notes sometime!$"

HoennSeek_Text_NeighborGreenNote:
	.string "Hey, {PLAYER}! Look what I found\n"
	.string "in PROF. OAK's old notes.\p"
	.string "A scrap of paper that says\n"
	.string "'Too slow! -G'. Years old, too!\p"
	.string "Whoever G is, she beat even\n"
	.string "PROF. OAK to his own research.$"

HoennSeek_Text_NeighborGreenHome:
	.string "GREEN came by the lab to trade\n"
	.string "rumors with PROF. OAK.\p"
	.string "She knew three I'd never heard!\n"
	.string "I've got some catching up to do.$"

HoennSeek_Text_JennyGreenFile:
	.string "JENNY: By the way, CHAMPION…\p"
	.string "I have a file on a girl with a\n"
	.string "DITTO, selling fake MOON STONES\l"
	.string "around CELADON.\p"
	.string "If you ever run into her, tell\n"
	.string "her I'd like a word.$"

HoennSeek_Text_JennyGreenClosed:
	.string "JENNY: That girl with the DITTO\n"
	.string "paid back every customer.\p"
	.string "I've closed her file. She even\n"
	.string "sent a thank-you note!$"

HoennSeek_Text_CallGreenHome:
	.string "Hey, {PLAYER}! It's BRENDAN.\p"
	.string "PROF. OAK told my dad you found\n"
	.string "the girl who signs her notes G.\p"
	.string "And that you walked her home to\n"
	.string "PALLET TOWN! That's really nice.\p"
	.string "Dad says she was always one step\n"
	.string "ahead of everyone. Not of you!$"
