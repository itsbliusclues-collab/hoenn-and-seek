@ Hoenn & Seek 2.3: the Hoenn stories of the sea, H10-H17 (Dec 23). The design is
@ hoenn-docs/2.3-stories/hoenn.md, the code and who stands where is
@ src/hoenn_stories_sea.c, flags are under "H10-H17" in
@ include/constants/hoenn_events_2_3.h. Shared helpers (StoryBagFull, StoryReturn,
@ LeaveOffScreen) are in the other story files.
@ In build order: H16 STERN, H13 PEEKO, H14 BRINEY, H15 the rafts, H10 the
@ bottles, H11 the crates, H12 the derby, H17 the last passenger, then the calls.

@ ================================================================ H16
@ Salvage rights. CAPT. STERN is back in his shipyard. Once ARCHIE's quest is
@ done AQUA will say where his stolen sub went down: the hull plate and engine
@ are on ROUTE 128's seafloor, and the log is still aboard, by the SEAFLOOR CAVERN.

HoennSeek_EventScript_Stern::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_SALVAGE_DONE, HoennSeek_EventScript_SternAfter
	goto_if_set FLAG_HOENN_SALVAGE_TOLD, HoennSeek_EventScript_SternCheck
	goto_if_unset FLAG_HOENN_AQUA_DONE, HoennSeek_EventScript_SternTooEarly
	msgbox HoennSeek_Text_SternAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_SternNo
	setflag FLAG_HOENN_SALVAGE_TOLD
	msgbox HoennSeek_Text_SternAskYes, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_SternTooEarly:
	msgbox HoennSeek_Text_SternTooEarly, MSGBOX_DEFAULT
	setflag FLAG_HOENN_HEARD_SALVAGE
	release
	end
HoennSeek_EventScript_SternNo:
	msgbox HoennSeek_Text_SternNo, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_SternCheck:
	goto_if_unset FLAG_HOENN_SALVAGE_PLATE, HoennSeek_EventScript_SternMissing
	goto_if_unset FLAG_HOENN_SALVAGE_ENGINE, HoennSeek_EventScript_SternMissing
	goto_if_unset FLAG_HOENN_SALVAGE_LOG, HoennSeek_EventScript_SternMissing
	msgbox HoennSeek_Text_SternAllBack, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_SternLog, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_SternChoose, MSGBOX_DEFAULT
HoennSeek_EventScript_SternMenu:
	dynmultichoice 15, 6, FALSE, 2, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_DeepSeaTooth, HoennSeek_Text_DeepSeaScale
	goto_if_eq VAR_RESULT, 1, HoennSeek_EventScript_SternScale
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_SternTooth
	msgbox HoennSeek_Text_SternThinkAboutIt, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_SternTooth:
	checkitemspace ITEM_DEEP_SEA_TOOTH
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	giveitem ITEM_DEEP_SEA_TOOTH
	setflag FLAG_HOENN_SALVAGE_TOOK_TOOTH
	goto HoennSeek_EventScript_SternDone
HoennSeek_EventScript_SternScale:
	checkitemspace ITEM_DEEP_SEA_SCALE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	giveitem ITEM_DEEP_SEA_SCALE
HoennSeek_EventScript_SternDone:
	setflag FLAG_HOENN_SALVAGE_DONE
	msgbox HoennSeek_Text_SternDone, MSGBOX_DEFAULT
	goto_if_set FLAG_HOENN_SAIL_TOLD, HoennSeek_EventScript_SternRudder
	release
	end

@ What's still down there, one line for each piece.
HoennSeek_EventScript_SternMissing:
	msgbox HoennSeek_Text_SternMissing, MSGBOX_DEFAULT
	call_if_unset FLAG_HOENN_SALVAGE_PLATE, HoennSeek_EventScript_SternMissingPlate
	call_if_unset FLAG_HOENN_SALVAGE_ENGINE, HoennSeek_EventScript_SternMissingEngine
	call_if_unset FLAG_HOENN_SALVAGE_LOG, HoennSeek_EventScript_SternMissingLog
	release
	end
HoennSeek_EventScript_SternMissingPlate:
	msgbox HoennSeek_Text_SternMissingPlate, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_SternMissingEngine:
	msgbox HoennSeek_Text_SternMissingEngine, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_SternMissingLog:
	msgbox HoennSeek_Text_SternMissingLog, MSGBOX_DEFAULT
	return

HoennSeek_EventScript_SternAfter:
	goto_if_unset FLAG_HOENN_SAIL_TOLD, HoennSeek_EventScript_SternAfterTalk
	goto_if_unset FLAG_HOENN_SAIL_RUDDER, HoennSeek_EventScript_SternRudder
HoennSeek_EventScript_SternAfterTalk:
	goto_if_set FLAG_HOENN_PASSENGER_READ, HoennSeek_EventScript_SternAfterList
	msgbox HoennSeek_Text_SternAfter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_SternAfterList:
	msgbox HoennSeek_Text_SternAfterList, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_SternRudder:
	msgbox HoennSeek_Text_SternRudder, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message HoennSeek_Text_GotRudder
	waitfanfare
	waitmessage
	waitbuttonpress
	setflag FLAG_HOENN_SAIL_RUDDER
	msgbox HoennSeek_Text_SternRudderAfter, MSGBOX_DEFAULT
	release
	end

@ ROUTE 128's beach: AQUA's diver remembers where everything sank.
HoennSeek_EventScript_SalvageDiver::
	msgbox HoennSeek_Text_SalvageDiver, MSGBOX_NPC
	end

HoennSeek_EventScript_SalvagePlate::
	lockall
	msgbox HoennSeek_Text_SalvagePlate, MSGBOX_DEFAULT
	closemessage
	playse SE_M_STRENGTH
	delay 20
	removeobject VAR_LAST_TALKED
	setflag FLAG_HOENN_SALVAGE_PLATE
	playfanfare MUS_OBTAIN_ITEM
	message HoennSeek_Text_GotPlate
	goto HoennSeek_EventScript_SalvageGot
HoennSeek_EventScript_SalvageEngine::
	lockall
	msgbox HoennSeek_Text_SalvageEngine, MSGBOX_DEFAULT
	closemessage
	playse SE_M_STRENGTH
	delay 20
	removeobject VAR_LAST_TALKED
	setflag FLAG_HOENN_SALVAGE_ENGINE
	playfanfare MUS_OBTAIN_ITEM
	message HoennSeek_Text_GotEngine
	goto HoennSeek_EventScript_SalvageGot
HoennSeek_EventScript_SalvageLog:
	msgbox HoennSeek_Text_SalvageLog, MSGBOX_DEFAULT
	setflag FLAG_HOENN_SALVAGE_LOG
	playfanfare MUS_OBTAIN_ITEM
	message HoennSeek_Text_GotLog
HoennSeek_EventScript_SalvageGot:
	waitfanfare
	waitmessage
	waitbuttonpress
	closemessage
	goto_if_unset FLAG_HOENN_SALVAGE_PLATE, HoennSeek_EventScript_SalvageGotEnd
	goto_if_unset FLAG_HOENN_SALVAGE_ENGINE, HoennSeek_EventScript_SalvageGotEnd
	goto_if_unset FLAG_HOENN_SALVAGE_LOG, HoennSeek_EventScript_SalvageGotEnd
	msgbox HoennSeek_Text_SalvageAll, MSGBOX_DEFAULT
HoennSeek_EventScript_SalvageGotEnd:
	releaseall
	end

@ The sub itself (four invisible objects in front of it).
HoennSeek_EventScript_SalvageSub::
	lockall
	goto_if_unset FLAG_HOENN_SALVAGE_TOLD, HoennSeek_EventScript_SalvageSubName
	goto_if_unset FLAG_HOENN_SALVAGE_LOG, HoennSeek_EventScript_SalvageLog
	msgbox HoennSeek_Text_SalvageSubEmpty, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_SalvageSubName:
	msgbox Underwater_SeafloorCavern_Text_SubExplorer1, MSGBOX_DEFAULT
	releaseall
	end

@ ================================================================ H13
@ PEEKO's flight. Follow the WINGULL down ROUTE 104's beach and along ROUTE 106's
@ (data/hoenn/light_paths.json; the engine is src/hoenn_lights.c), then find the
@ nest on DEWFORD's cliff from the water.

HoennSeek_EventScript_PeekoAhead::
	lock
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_PeekoSound, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_PeekoAhead, MSGBOX_DEFAULT
	waitmoncry
	release
	end

HoennSeek_EventScript_PeekoLost::
	lockall
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	waitmoncry
	msgbox HoennSeek_Text_PeekoLost, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_Peeko104End::
	lockall
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	waitmoncry
	setvar VAR_0x8004, LOCALID_HOENN_PEEKO_104
	setvar VAR_0x8005, HOENN_LEAVE_FLY
	call HoennSeek_EventScript_LeaveOffScreen
	setflag FLAG_HOENN_PEEKO_104
	msgbox HoennSeek_Text_Peeko104End, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_Peeko106End::
	lockall
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	waitmoncry
	setvar VAR_0x8004, LOCALID_HOENN_PEEKO_106
	setvar VAR_0x8005, HOENN_LEAVE_FLY
	call HoennSeek_EventScript_LeaveOffScreen
	setflag FLAG_HOENN_PEEKO_106
	msgbox HoennSeek_Text_Peeko106End, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_PeekoNest::
	lock
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_PeekoSound, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_PeekoNest, MSGBOX_DEFAULT
	setflag FLAG_HOENN_PEEKO_FOUND
	release
	end

@ The two in BRINEY's cottage afterwards.
HoennSeek_EventScript_PeekoHome::
	lock
	faceplayer
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_PeekoSound, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_PeekoHome, MSGBOX_DEFAULT
	waitmoncry
	release
	end
HoennSeek_EventScript_PeekoMateHome::
	lock
	faceplayer
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_PeekoMateSound, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_PeekoMateHome, MSGBOX_DEFAULT
	waitmoncry
	release
	end

@ ================================================================ H14
@ MR. BRINEY, at any of his four stops: PEEKO first (H13), then the last voyage,
@ then the boat route. A lift between his cottage and DEWFORD is there from the
@ start. His stops and sailings are src/hoenn_stories_sea.c's.

HoennSeek_EventScript_Briney::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_SAIL_DONE, HoennSeek_EventScript_BrineyRoute
	goto_if_set FLAG_HOENN_PEEKO_DONE, HoennSeek_EventScript_BrineySail
	goto_if_set FLAG_HOENN_PEEKO_FOUND, HoennSeek_EventScript_BrineyPeekoFound
	goto_if_set FLAG_HOENN_PEEKO_TOLD, HoennSeek_EventScript_BrineyPeekoWait
	msgbox HoennSeek_Text_BrineyPeekoGone, MSGBOX_DEFAULT
	setflag FLAG_HOENN_PEEKO_TOLD
	call_if_eq VAR_BRINEY_LOCATION, HOENN_BRINEY_AT_HOME, HoennSeek_EventScript_BrineyPeekoStart
	goto HoennSeek_EventScript_BrineyLift
HoennSeek_EventScript_BrineyPeekoStart:
	msgbox HoennSeek_Text_BrineyPeekoStart, MSGBOX_DEFAULT
	return

HoennSeek_EventScript_BrineyPeekoWait:
	goto_if_set FLAG_HOENN_PEEKO_106, HoennSeek_EventScript_BrineyPeekoWait106
	goto_if_set FLAG_HOENN_PEEKO_104, HoennSeek_EventScript_BrineyPeekoWait104
	msgbox HoennSeek_Text_BrineyPeekoWait, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_BrineyLift
HoennSeek_EventScript_BrineyPeekoWait104:
	msgbox HoennSeek_Text_BrineyPeekoWait104, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_BrineyLift
HoennSeek_EventScript_BrineyPeekoWait106:
	msgbox HoennSeek_Text_BrineyPeekoWait106, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_BrineyLift

HoennSeek_EventScript_BrineyPeekoFound:
	msgbox HoennSeek_Text_BrineyPeekoFound, MSGBOX_DEFAULT
	checkitemspace ITEM_TM101
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	checkitemspace ITEM_MYSTIC_WATER
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	giveitem ITEM_TM101
	giveitem ITEM_MYSTIC_WATER
	setflag FLAG_HOENN_PEEKO_DONE
	msgbox HoennSeek_Text_BrineyPeekoDone, MSGBOX_DEFAULT
	release
	end

@ The lift between the cottage and DEWFORD, for free.
HoennSeek_EventScript_BrineyLift:
	goto_if_ne VAR_BRINEY_LOCATION, HOENN_BRINEY_AT_HOME, HoennSeek_EventScript_BrineyLiftHome
	msgbox HoennSeek_Text_BrineyLiftDewford, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_BrineyLiftNo
	setvar VAR_0x8005, HOENN_BRINEY_AT_DEWFORD
	goto HoennSeek_EventScript_BrineyBoard
HoennSeek_EventScript_BrineyLiftHome:
	msgbox HoennSeek_Text_BrineyLiftHome, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_BrineyLiftNo
	setvar VAR_0x8005, HOENN_BRINEY_AT_HOME
	goto HoennSeek_EventScript_BrineyBoard
HoennSeek_EventScript_BrineyLiftNo:
	msgbox HoennSeek_Text_BrineyLiftNo, MSGBOX_DEFAULT
	release
	end

@ VAR_0x8005 = the stop (0: H14's voyage).
HoennSeek_EventScript_BrineyBoard:
	msgbox HoennSeek_Text_BrineyBoard, MSGBOX_DEFAULT
	closemessage
	playse SE_SHIP
	special HoennBrineySail
	waitstate
	release
	end

@ ---- One more sail: the three things, then the voyage from his cottage.
HoennSeek_EventScript_BrineySail:
	goto_if_set FLAG_HOENN_SAIL_TOLD, HoennSeek_EventScript_BrineySailCheck
	msgbox HoennSeek_Text_BrineySailAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_SAIL_TOLD
	msgbox HoennSeek_Text_BrineySailNeeds, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_BrineyLift
HoennSeek_EventScript_BrineySailCheck:
	goto_if_unset FLAG_HOENN_SAIL_TIMBER, HoennSeek_EventScript_BrineySailMissing
	goto_if_unset FLAG_HOENN_SAIL_CLOTH, HoennSeek_EventScript_BrineySailMissing
	goto_if_unset FLAG_HOENN_SAIL_RUDDER, HoennSeek_EventScript_BrineySailMissing
	goto_if_ne VAR_BRINEY_LOCATION, HOENN_BRINEY_AT_HOME, HoennSeek_EventScript_BrineySailGoHome
	msgbox HoennSeek_Text_BrineySailReady, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_BrineySailNotYet
	setvar VAR_0x8005, 0
	goto HoennSeek_EventScript_BrineyBoard
HoennSeek_EventScript_BrineySailNotYet:
	msgbox HoennSeek_Text_BrineySailNotYet, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_BrineyLift
HoennSeek_EventScript_BrineySailGoHome:
	msgbox HoennSeek_Text_BrineySailGoHome, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_BrineyLift

HoennSeek_EventScript_BrineySailMissing:
	msgbox HoennSeek_Text_BrineySailMissing, MSGBOX_DEFAULT
	call_if_unset FLAG_HOENN_SAIL_TIMBER, HoennSeek_EventScript_BrineyMissingTimber
	call_if_unset FLAG_HOENN_SAIL_CLOTH, HoennSeek_EventScript_BrineyMissingCloth
	call_if_unset FLAG_HOENN_SAIL_RUDDER, HoennSeek_EventScript_BrineyMissingRudder
	goto HoennSeek_EventScript_BrineyLift
HoennSeek_EventScript_BrineyMissingTimber:
	msgbox HoennSeek_Text_BrineyMissingTimber, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_BrineyMissingCloth:
	msgbox HoennSeek_Text_BrineyMissingCloth, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_BrineyMissingRudder:
	msgbox HoennSeek_Text_BrineyMissingRudder, MSGBOX_DEFAULT
	return

@ PETALBURG WOODS: a tree you CUT for its timber.
HoennSeek_EventScript_TimberTree::
	lockall
	checkfieldmove FIELD_MOVE_CUT, TRUE
	goto_if_eq VAR_RESULT, PARTY_SIZE, HoennSeek_EventScript_TimberTreeCant
	setfieldeffectargument 0, VAR_RESULT
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	buffermovename STR_VAR_2, MOVE_CUT
	msgbox HoennSeek_Text_TimberTree, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_TimberTreeNo
	msgbox HoennSeek_Text_TimberCut, MSGBOX_DEFAULT
	closemessage
	isfollowerfieldmoveuser VAR_0x8004
	setfieldeffectargument 3, VAR_0x8004
	dofieldeffect FLDEFF_USE_CUT_ON_TREE
	waitstate
	setflag FLAG_SAFE_FOLLOWER_MOVEMENT
	call_if_eq VAR_0x8004, TRUE, EventScript_FollowerFieldMove
	applymovement LOCALID_HOENN_TIMBER_TREE, HoennSeek_Movement_TimberFalls
	waitmovement 0
	removeobject LOCALID_HOENN_TIMBER_TREE
	setflag FLAG_HOENN_SAIL_TIMBER
	playfanfare MUS_OBTAIN_ITEM
	message HoennSeek_Text_GotTimber
	waitfanfare
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
HoennSeek_EventScript_TimberTreeCant:
	msgbox HoennSeek_Text_TimberTreeCant, MSGBOX_DEFAULT
HoennSeek_EventScript_TimberTreeNo:
	closemessage
	releaseall
	end
HoennSeek_Movement_TimberFalls:
	cut_tree
	step_end

@ SLATEPORT's decoration stall: called at the top of the clerk's script.
	.set HOENN_SAILCLOTH_PRICE, 3000
HoennSeek_EventScript_Sailcloth::
	goto_if_unset FLAG_HOENN_SAIL_TOLD, HoennSeek_EventScript_StoryReturn
	goto_if_set FLAG_HOENN_SAIL_CLOTH, HoennSeek_EventScript_StoryReturn
	showmoneybox 0, 0
	msgbox HoennSeek_Text_SailclothAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_SailclothNo
	checkmoney HOENN_SAILCLOTH_PRICE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_SailclothPoor
	removemoney HOENN_SAILCLOTH_PRICE
	updatemoneybox
	playse SE_SHOP
	waitse
	setflag FLAG_HOENN_SAIL_CLOTH
	playfanfare MUS_OBTAIN_ITEM
	message HoennSeek_Text_GotSailcloth
	waitfanfare
	waitmessage
	waitbuttonpress
	hidemoneybox
	msgbox HoennSeek_Text_SailclothAfter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_SailclothPoor:
	msgbox HoennSeek_Text_SailclothPoor, MSGBOX_DEFAULT
	hidemoneybox
	release
	end
HoennSeek_EventScript_SailclothNo:
	hidemoneybox
	msgbox HoennSeek_Text_SailclothNo, MSGBOX_DEFAULT
	return

@ ---- At sea (called from hoenn_cruise.inc's shot script)
@ The storm: the boat stops in the middle of it, then CruiseShot sails it on.
HoennSeek_EventScript_BrineyStorm::
	setweather WEATHER_RAIN_THUNDERSTORM
	doweather
	delay 16
	special HoennCruiseSail
	waitstate
	playse SE_THUNDER
	waitse
	msgbox HoennSeek_Text_BrineyStorm1, MSGBOX_DEFAULT
	closemessage
	playse SE_THUNDER2
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 3
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_BrineyStorm2, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setvar VAR_0x8007, HOENN_CRUISE_SHOT_STORM @ ShakeCamera used it
	return

@ Every trip ends here, at BRINEY's stop.
HoennSeek_EventScript_BrineyArrive::
	delay 20
	special HoennCruiseArrive
	goto_if_ne VAR_BRINEY_LOCATION, HOENN_BRINEY_AT_PACIFIDLOG, HoennSeek_EventScript_BrineyArrived
	goto_if_set FLAG_HOENN_SAIL_DONE, HoennSeek_EventScript_BrineyArrived
	setflag FLAG_HOENN_SAIL_DONE
	msgbox HoennSeek_Text_BrineyVoyageEnd, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_BrineyVoyageRafts, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_BrineyArrived:
	msgbox HoennSeek_Text_BrineyArrived, MSGBOX_DEFAULT
	releaseall
	end

@ ---- Afterwards: the boat route.
HoennSeek_EventScript_BrineyRoute:
	goto_if_ne VAR_BRINEY_LOCATION, HOENN_BRINEY_AT_PACIFIDLOG, HoennSeek_EventScript_BrineyRouteMenu
	goto_if_set FLAG_HOENN_RAFTS_DONE, HoennSeek_EventScript_BrineyRouteMenu
	msgbox HoennSeek_Text_BrineyRaftsMissing, MSGBOX_DEFAULT
HoennSeek_EventScript_BrineyRouteMenu:
	message HoennSeek_Text_BrineyWhereTo
	waitmessage
	dynmultichoice 15, 2, FALSE, 5, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_StopCottage, HoennSeek_Text_StopDewford, HoennSeek_Text_StopSlateport, HoennSeek_Text_StopPacifidlog, HoennSeek_Text_DestCancel
	goto_if_ge VAR_RESULT, 4, HoennSeek_EventScript_BrineyRouteNo
	addvar VAR_RESULT, 1
	copyvar VAR_0x8005, VAR_RESULT
	copyvar VAR_0x8006, VAR_BRINEY_LOCATION @ a Hoenn var can't be the second operand
	goto_if_eq VAR_RESULT, VAR_0x8006, HoennSeek_EventScript_BrineyRouteHere
	goto HoennSeek_EventScript_BrineyBoard
HoennSeek_EventScript_BrineyRouteHere:
	msgbox HoennSeek_Text_BrineyRouteHere, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_BrineyRouteNo:
	msgbox HoennSeek_Text_BrineyRouteNo, MSGBOX_DEFAULT
	release
	end

@ ================================================================ H15
@ PACIFIDLOG adrift. Three rafts, three small problems; each raft is towed home
@ behind a fade, and its people are gone with it.

@ Shared by ROUTES 131 and 132 (MAP_SCRIPT_ON_LOAD).
HoennSeek_EventScript_SeaMapOnLoad::
	special HoennSeaMapOnLoad
	end

@ The girl on PACIFIDLOG's raft: called at the top of her script.
HoennSeek_EventScript_RaftGirl::
	goto_if_unset FLAG_HOENN_SAIL_DONE, HoennSeek_EventScript_StoryReturn
	goto_if_set FLAG_HOENN_RAFTS_DONE, HoennSeek_EventScript_RaftGirlAfter
	specialvar VAR_RESULT, HoennRaftsHome
	goto_if_eq VAR_RESULT, 3, HoennSeek_EventScript_RaftGirlThanks
	goto_if_set FLAG_HOENN_RAFTS_TOLD, HoennSeek_EventScript_RaftGirlWait
	msgbox HoennSeek_Text_RaftGirlAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_RAFTS_TOLD
	release
	end
HoennSeek_EventScript_RaftGirlWait:
	buffernumberstring STR_VAR_1, VAR_RESULT
	msgbox HoennSeek_Text_RaftGirlWait, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_RaftGirlThanks:
	setflag FLAG_HOENN_RAFTS_TOLD
	msgbox HoennSeek_Text_RaftGirlThanks, MSGBOX_DEFAULT
	givedecoration DECOR_WAILMER_DOLL
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_RaftGirlNoRoom
	setflag FLAG_HOENN_RAFTS_DONE
	msgbox HoennSeek_Text_RaftGirlDoll, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_RaftGirlNoRoom:
	msgbox HoennSeek_Text_RaftGirlNoRoom, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_RaftGirlAfter:
	msgbox HoennSeek_Text_RaftGirlAfter, MSGBOX_DEFAULT
	release
	end

@ Raft 1: the AZURILL is scared of the storm, and of you. Give it time.
HoennSeek_EventScript_RaftMother::
	lock
	faceplayer
	msgbox HoennSeek_Text_RaftMother, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_RaftAzurillMenu
HoennSeek_EventScript_RaftAzurill::
	lock
	faceplayer
	playmoncry SPECIES_AZURILL, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_RaftAzurillSound, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_RaftAzurill, MSGBOX_DEFAULT
	waitmoncry
HoennSeek_EventScript_RaftAzurillMenu:
	message HoennSeek_Text_RaftAzurillWhat
	waitmessage
	dynmultichoice 14, 4, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_RaftReachOut, HoennSeek_Text_RaftWait, HoennSeek_Text_DestCancel
	goto_if_eq VAR_RESULT, 1, HoennSeek_EventScript_RaftAzurillTrust
	goto_if_ne VAR_RESULT, 0, HoennSeek_EventScript_RaftAzurillLeave
	closemessage
	applymovement LOCALID_HOENN_RAFT_AZURILL, HoennSeek_Movement_AzurillShiver
	waitmovement 0
	msgbox HoennSeek_Text_RaftAzurillScared, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_RaftAzurillLeave:
	msgbox HoennSeek_Text_RaftAzurillLeave, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_RaftAzurillTrust:
	msgbox HoennSeek_Text_RaftAzurillWaited, MSGBOX_DEFAULT
	closemessage
	delay 60
	applymovement LOCALID_HOENN_RAFT_AZURILL, HoennSeek_Movement_AzurillHop
	waitmovement 0
	playmoncry SPECIES_AZURILL, CRY_MODE_NORMAL
	waitmoncry
	msgbox HoennSeek_Text_RaftAzurillTrust, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_HOENN_RAFT_AZURILL
	removeobject LOCALID_HOENN_RAFT_MOTHER
	removeobject LOCALID_HOENN_RAFT_AZURILL
	goto HoennSeek_EventScript_RaftTowed

HoennSeek_Movement_AzurillShiver:
	walk_in_place_fast_down
	walk_in_place_fast_down
	step_end
HoennSeek_Movement_AzurillHop:
	jump_in_place_down
	delay_16
	jump_in_place_down
	step_end

@ Raft 2: the fisherman's rod went over the side.
HoennSeek_EventScript_RaftFisher::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_RAFT_ROD, HoennSeek_EventScript_RaftFisherRod
	msgbox HoennSeek_Text_RaftFisher, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_RaftFisherRod:
	msgbox HoennSeek_Text_RaftFisherRod, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_HOENN_RAFT_FISHER
	removeobject LOCALID_HOENN_RAFT_FISHER
	goto HoennSeek_EventScript_RaftTowed
HoennSeek_EventScript_RaftRod::
	lock
	removeobject VAR_LAST_TALKED
	setflag FLAG_HOENN_RAFT_ROD
	playfanfare MUS_OBTAIN_ITEM
	message HoennSeek_Text_RaftRod
	waitfanfare
	waitmessage
	waitbuttonpress
	closemessage
	release
	end

@ Raft 3: the kid wants to stay adrift, and will battle for it.
HoennSeek_EventScript_RaftKid::
	lock
	faceplayer
	msgbox HoennSeek_Text_RaftKid, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_RaftKidNo
	cleartrainerflag TRAINER_CINDY_3
	trainerbattle_no_intro TRAINER_CINDY_3, HoennSeek_Text_RaftKidDefeat
	msgbox HoennSeek_Text_RaftKidAfter, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_HOENN_RAFT_KID
	removeobject LOCALID_HOENN_RAFT_KID
	removeobject LOCALID_HOENN_RAFT_FATHER
	goto HoennSeek_EventScript_RaftTowed
HoennSeek_EventScript_RaftKidNo:
	msgbox HoennSeek_Text_RaftKidNo, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_RaftFather::
	msgbox HoennSeek_Text_RaftFather, MSGBOX_NPC
	end

@ The screen is dark: the raft is gone when it comes back.
HoennSeek_EventScript_RaftTowed:
	special HoennSeaMapOnLoad
	special DrawWholeMapView
	playse SE_M_WHIRLPOOL
	delay 40
	fadescreenswapbuffers FADE_FROM_BLACK
	specialvar VAR_RESULT, HoennRaftsHome
	goto_if_eq VAR_RESULT, 3, HoennSeek_EventScript_RaftTowedLast
	msgbox HoennSeek_Text_RaftTowed, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_RaftTowedLast:
	msgbox HoennSeek_Text_RaftTowedLast, MSGBOX_DEFAULT
	release
	end

@ Home again in PACIFIDLOG.
HoennSeek_EventScript_RaftMotherHome::
	msgbox HoennSeek_Text_RaftMotherHome, MSGBOX_NPC
	end
HoennSeek_EventScript_RaftAzurillHome::
	lock
	faceplayer
	playmoncry SPECIES_AZURILL, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_RaftAzurillSound, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_RaftAzurillHome, MSGBOX_DEFAULT
	waitmoncry
	release
	end

@ ================================================================ H10
@ The bottle notes. Each note is written on a piece of the sea chart the
@ fisherman tore up, so a boat can only get to his rock with all five.

HoennSeek_EventScript_Bottle1::
	setflag FLAG_HOENN_NOTE_1
	setvar VAR_0x8006, 1
	goto HoennSeek_EventScript_Bottle
HoennSeek_EventScript_Bottle2::
	setflag FLAG_HOENN_NOTE_2
	setvar VAR_0x8006, 2
	goto HoennSeek_EventScript_Bottle
HoennSeek_EventScript_Bottle3::
	setflag FLAG_HOENN_NOTE_3
	setvar VAR_0x8006, 3
	goto HoennSeek_EventScript_Bottle
HoennSeek_EventScript_Bottle4::
	setflag FLAG_HOENN_NOTE_4
	setvar VAR_0x8006, 4
	goto HoennSeek_EventScript_Bottle
HoennSeek_EventScript_Bottle5::
	setflag FLAG_HOENN_NOTE_5
	setvar VAR_0x8006, 5
HoennSeek_EventScript_Bottle:
	lockall
	msgbox HoennSeek_Text_BottleFound, MSGBOX_DEFAULT
	removeobject VAR_LAST_TALKED
	switch VAR_0x8006
	case 1, HoennSeek_EventScript_BottleText1
	case 2, HoennSeek_EventScript_BottleText2
	case 3, HoennSeek_EventScript_BottleText3
	case 4, HoennSeek_EventScript_BottleText4
	msgbox HoennSeek_Text_Bottle5, MSGBOX_DEFAULT
HoennSeek_EventScript_BottleCount:
	goto_if_set FLAG_HOENN_CASTAWAY_DONE, HoennSeek_EventScript_BottleLate
	specialvar VAR_RESULT, HoennNotesFound
	goto_if_eq VAR_RESULT, HOENN_NOTE_COUNT, HoennSeek_EventScript_BottleAll
	buffernumberstring STR_VAR_1, VAR_RESULT
	msgbox HoennSeek_Text_BottleSoFar, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_BottleText1:
	msgbox HoennSeek_Text_Bottle1, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_BottleCount
HoennSeek_EventScript_BottleText2:
	msgbox HoennSeek_Text_Bottle2, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_BottleCount
HoennSeek_EventScript_BottleText3:
	msgbox HoennSeek_Text_Bottle3, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_BottleCount
HoennSeek_EventScript_BottleText4:
	msgbox HoennSeek_Text_Bottle4, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_BottleCount
HoennSeek_EventScript_BottleAll:
	msgbox HoennSeek_Text_BottleAll, MSGBOX_DEFAULT
HoennSeek_EventScript_BottleLate:
	releaseall
	end

@ The castaway on ROUTE 131's flat rock.
HoennSeek_EventScript_Castaway::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_CASTAWAY_MET, HoennSeek_EventScript_CastawayNotes
	msgbox HoennSeek_Text_CastawayMeet, MSGBOX_DEFAULT
	setflag FLAG_HOENN_CASTAWAY_MET
HoennSeek_EventScript_CastawayNotes:
	specialvar VAR_RESULT, HoennNotesFound
	goto_if_eq VAR_RESULT, HOENN_NOTE_COUNT, HoennSeek_EventScript_CastawayRescue
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_CastawayNone
	buffernumberstring STR_VAR_1, VAR_RESULT
	msgbox HoennSeek_Text_CastawaySome, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_CastawayNone:
	msgbox HoennSeek_Text_CastawayNone, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_CastawayRescue:
	msgbox HoennSeek_Text_CastawayAll, MSGBOX_DEFAULT
	checkitemspace ITEM_TM113
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	giveitem ITEM_TM113
	call_if_set FLAG_HOENN_SAIL_DONE, HoennSeek_EventScript_CastawayCallBriney
	call_if_unset FLAG_HOENN_SAIL_DONE, HoennSeek_EventScript_CastawayCallAqua
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	playse SE_SHIP
	setflag FLAG_HOENN_CASTAWAY_DONE
	removeobject VAR_LAST_TALKED
	delay 90
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox HoennSeek_Text_CastawayGone, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_CastawayCallBriney:
	msgbox HoennSeek_Text_CastawayCallBriney, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_CastawayCallAqua:
	msgbox HoennSeek_Text_CastawayCallAqua, MSGBOX_DEFAULT
	return

@ Afterwards, in DEWFORD.
HoennSeek_EventScript_CastawayHome::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_WEEKLY_DERBY, HoennSeek_EventScript_CastawayHomeBeaten
	special HoennDerbyTarget
	msgbox HoennSeek_Text_CastawayHome, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_CastawayHomeBeaten:
	msgbox HoennSeek_Text_CastawayHomeBeaten, MSGBOX_DEFAULT
	release
	end

@ ================================================================ H11
@ The diver's map: called in the treasure hunter's script after his greeting.
	.set HOENN_DIVE_MAP_PRICE, 5000
HoennSeek_EventScript_DiveMap::
	goto_if_set FLAG_HOENN_DIVE_MAP, HoennSeek_EventScript_DiveMapHave
	showmoneybox 0, 0
	msgbox HoennSeek_Text_DiveMapAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_DiveMapNo
	checkmoney HOENN_DIVE_MAP_PRICE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_DiveMapPoor
	removemoney HOENN_DIVE_MAP_PRICE
	updatemoneybox
	playse SE_SHOP
	waitse
	setflag FLAG_HOENN_DIVE_MAP
	playfanfare MUS_OBTAIN_ITEM
	message HoennSeek_Text_GotDiveMap
	waitfanfare
	waitmessage
	waitbuttonpress
	hidemoneybox
	msgbox HoennSeek_Text_DiveMapSpots, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_DiveMapPoor:
	msgbox HoennSeek_Text_DiveMapPoor, MSGBOX_DEFAULT
	hidemoneybox
	return
HoennSeek_EventScript_DiveMapNo:
	hidemoneybox
	msgbox HoennSeek_Text_DiveMapNo, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_DiveMapHave:
	specialvar VAR_RESULT, HoennCratesFound
	goto_if_eq VAR_RESULT, HOENN_CRATE_COUNT, HoennSeek_EventScript_DiveMapAll
	buffernumberstring STR_VAR_1, VAR_RESULT
	msgbox HoennSeek_Text_DiveMapSoFar, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_DiveMapAll:
	msgbox HoennSeek_Text_DiveMapAll, MSGBOX_DEFAULT
	return

@ The five crates: VAR_0x8008 = what's inside. A full BAG leaves the crate shut.
HoennSeek_EventScript_Crate1::
	setvar VAR_0x8008, ITEM_BIG_PEARL
	call HoennSeek_EventScript_Crate
	setflag FLAG_HOENN_CRATE_1
	goto HoennSeek_EventScript_CrateEnd
HoennSeek_EventScript_Crate2::
	setvar VAR_0x8008, ITEM_STAR_PIECE
	call HoennSeek_EventScript_Crate
	setflag FLAG_HOENN_CRATE_2
	goto HoennSeek_EventScript_CrateEnd
HoennSeek_EventScript_Crate3::
	setvar VAR_0x8008, ITEM_PEARL_STRING
	call HoennSeek_EventScript_Crate
	setflag FLAG_HOENN_CRATE_3
	goto HoennSeek_EventScript_CrateEnd
HoennSeek_EventScript_Crate4::
	setvar VAR_0x8008, ITEM_BIG_PEARL
	call HoennSeek_EventScript_Crate
	setflag FLAG_HOENN_CRATE_4
	goto HoennSeek_EventScript_CrateEnd
HoennSeek_EventScript_Crate5::
	setvar VAR_0x8008, ITEM_FOCUS_SASH
	call HoennSeek_EventScript_Crate
	setflag FLAG_HOENN_CRATE_5
HoennSeek_EventScript_CrateEnd:
	specialvar VAR_RESULT, HoennCratesFound
	goto_if_ne VAR_RESULT, HOENN_CRATE_COUNT, HoennSeek_EventScript_CrateRelease
	msgbox HoennSeek_Text_CrateLast, MSGBOX_DEFAULT
HoennSeek_EventScript_CrateRelease:
	releaseall
	end
HoennSeek_EventScript_Crate:
	lockall
	msgbox HoennSeek_Text_Crate, MSGBOX_DEFAULT
	checkitemspace VAR_0x8008
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_CrateBagFull
	closemessage
	playse SE_M_STRENGTH
	delay 20
	removeobject VAR_LAST_TALKED
	giveitem VAR_0x8008
	return
HoennSeek_EventScript_CrateBagFull:
	msgbox HoennSeek_Text_CrateBagFull, MSGBOX_DEFAULT
	releaseall
	end

@ ================================================================ H12
@ The fishing derby: called by the OLD ROD fisherman once you have his rod.
@ Ends the talk itself.
HoennSeek_EventScript_Derby::
	special HoennDerbyTarget
	goto_if_set FLAG_HOENN_WEEKLY_DERBY, HoennSeek_EventScript_DerbyOver
	goto_if_set FLAG_HOENN_DERBY_TOLD, HoennSeek_EventScript_DerbyAsk
	msgbox HoennSeek_Text_DerbyIntro, MSGBOX_DEFAULT
	setflag FLAG_HOENN_DERBY_TOLD
HoennSeek_EventScript_DerbyAsk:
	msgbox HoennSeek_Text_DerbyAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_DerbyNo
	special ChoosePartyMon
	waitstate
	lock @ the party menu unfroze him, and he'd wander off while he talks
	faceplayer
	goto_if_ge VAR_0x8004, PARTY_SIZE, HoennSeek_EventScript_DerbyNo
	specialvar VAR_RESULT, HoennDerbyJudge
	switch VAR_RESULT
	case 0, HoennSeek_EventScript_DerbyWrongMon
	case 1, HoennSeek_EventScript_DerbyWrongRoute
	case 2, HoennSeek_EventScript_DerbySmall
	copyvar VAR_0x800B, VAR_0x8006 @ this week's prize
	msgbox HoennSeek_Text_DerbyWin, MSGBOX_DEFAULT
	checkitemspace VAR_0x800B
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	goto_if_set FLAG_HOENN_DERBY_WON, HoennSeek_EventScript_DerbyPrize
	setvar VAR_0x8009, ITEM_POWER_BELT @ the first win gives both, and they can share a pocket
	setvar VAR_0x800A, 1
	call HoennSeek_EventScript_TeamsRoomForTwo @ hoenn_stories_teams.inc
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_DerbyFirst, MSGBOX_DEFAULT
	giveitem ITEM_POWER_BELT
	setflag FLAG_HOENN_DERBY_WON
HoennSeek_EventScript_DerbyPrize:
	giveitem VAR_0x800B
	setflag FLAG_HOENN_WEEKLY_DERBY
	msgbox HoennSeek_Text_DerbyNextWeek, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DerbyNo:
	msgbox HoennSeek_Text_DerbyNo, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DerbyWrongMon:
	msgbox HoennSeek_Text_DerbyWrongMon, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DerbyWrongRoute:
	msgbox HoennSeek_Text_DerbyWrongRoute, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DerbySmall:
	msgbox HoennSeek_Text_DerbySmall, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DerbyOver:
	msgbox HoennSeek_Text_DerbyOver, MSGBOX_DEFAULT
	release
	end

@ ================================================================ H17
@ The last passenger. STERN gives the museum the S.S. CACTUS's papers once he has
@ his grandfather's log (H16); one name on its passenger list has no tick.

HoennSeek_EventScript_PassengerList::
	lockall
	goto_if_unset FLAG_HOENN_SALVAGE_DONE, HoennSeek_EventScript_PassengerListEmpty
	msgbox HoennSeek_Text_PassengerList, MSGBOX_DEFAULT
	goto_if_set FLAG_HOENN_PASSENGER_BELL, HoennSeek_EventScript_PassengerListTicked
	msgbox HoennSeek_Text_PassengerListToby, MSGBOX_DEFAULT
	setflag FLAG_HOENN_PASSENGER_READ
	releaseall
	end
HoennSeek_EventScript_PassengerListTicked:
	msgbox HoennSeek_Text_PassengerListTicked, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_PassengerListEmpty:
	msgbox HoennSeek_Text_PassengerListEmpty, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_PassengerDuskull::
	lock
	faceplayer
	playmoncry SPECIES_DUSKULL, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_DuskullSound, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_Duskull, MSGBOX_DEFAULT
	goto_if_unset FLAG_HOENN_PASSENGER_READ, HoennSeek_EventScript_PassengerDuskullEnd
	msgbox HoennSeek_Text_DuskullAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_PassengerDuskullEnd
	checkitemspace ITEM_REAPER_CLOTH
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_PassengerDuskullFull
	msgbox HoennSeek_Text_DuskullName, MSGBOX_DEFAULT
	closemessage
	delay 40
	playse SE_M_HEAL_BELL
	waitse
	delay 30
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_HOENN_PASSENGER_BELL
	removeobject LOCALID_HOENN_PASSENGER_DUSKULL
	delay 30
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox HoennSeek_Text_DuskullGone, MSGBOX_DEFAULT
	giveitem ITEM_REAPER_CLOTH
	playse SE_UNLOCK
	waitse
	msgbox HoennSeek_Text_DuskullLock, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_PassengerDuskullFull:
	msgbox HoennSeek_Text_DuskullFull, MSGBOX_DEFAULT
HoennSeek_EventScript_PassengerDuskullEnd:
	release
	end

@ His sea chest, in a cabin on 1F.
HoennSeek_EventScript_PassengerChest::
	lockall
	goto_if_set FLAG_HOENN_PASSENGER_CHEST, HoennSeek_EventScript_PassengerChestEmpty
	goto_if_unset FLAG_HOENN_PASSENGER_BELL, HoennSeek_EventScript_PassengerChestLocked
	msgbox HoennSeek_Text_ChestOpen, MSGBOX_DEFAULT
	checkitemspace ITEM_TM103
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_PassengerChestFull
	giveitem ITEM_TM103
	setflag FLAG_HOENN_PASSENGER_CHEST
	releaseall
	end
HoennSeek_EventScript_PassengerChestFull:
	msgbox HoennSeek_Text_CrateBagFull, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_PassengerChestLocked:
	msgbox HoennSeek_Text_ChestLocked, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_PassengerChestEmpty:
	msgbox HoennSeek_Text_ChestEmpty, MSGBOX_DEFAULT
	releaseall
	end

@ ================================================================ The calls
HoennSeek_EventScript_CallPeeko::
	setflag FLAG_HOENN_CALL_PEEKO
	setflag FLAG_HOENN_HEARD_PEEKO
	setspeaker HoennSeek_Text_NameMay
	pokenavcall HoennSeek_Text_CallPeeko
	goto HoennSeek_EventScript_CallEnd
HoennSeek_EventScript_CallSail::
	setflag FLAG_HOENN_CALL_SAIL
	setflag FLAG_HOENN_HEARD_RAFTS
	setspeaker HoennSeek_Text_NameBrendan
	pokenavcall HoennSeek_Text_CallSail
	goto HoennSeek_EventScript_CallEnd
HoennSeek_EventScript_CallBottle::
	setflag FLAG_HOENN_CALL_BOTTLE
	setspeaker HoennSeek_Text_NameMay
	pokenavcall HoennSeek_Text_CallBottle
	goto HoennSeek_EventScript_CallEnd
HoennSeek_EventScript_CallList::
	setflag FLAG_HOENN_CALL_LIST
	setflag FLAG_HOENN_HEARD_PASSENGER
	setspeaker HoennSeek_Text_NameBrendan
	pokenavcall HoennSeek_Text_CallList
	goto HoennSeek_EventScript_CallEnd

@ ================================================================ Texts
HoennSeek_Text_SternTooEarly:
	.string "CAPT. STERN: Ah, hello! Excuse the mess.\n"
	.string "There's a big gap where my submarine\l"
	.string "should be.\p"
	.string "EXPLORER 1. TEAM AQUA stole it, sailed\n"
	.string "it down to some cavern, and left it\l"
	.string "to flood.\p"
	.string "It's at the bottom of the sea, and AQUA\n"
	.string "is the only one who knows where.\p"
	.string "You'd need to be on ARCHIE's good side\n"
	.string "to find out, and have a POKéMON that\l"
	.string "can DIVE.$"

HoennSeek_Text_SternAsk:
	.string "CAPT. STERN: You're the one who helped\n"
	.string "ARCHIE at the AQUA HIDEOUT, aren't you?\p"
	.string "He sent me a letter. He's sorry about my\n"
	.string "submarine, and he drew me a map!\p"
	.string "EXPLORER 1 came apart as it sank. I can\n"
	.string "raise her, but I need three pieces from\l"
	.string "the seafloor first.\p"
	.string "Will you DIVE for them?$"

HoennSeek_Text_SternAskYes:
	.string "The hull plate, the engine, and the log.\n"
	.string "All of it lies under ROUTE 128.\p"
	.string "ARCHIE posted one of his divers on the\n"
	.string "beach there. Ask them where to look.$"

HoennSeek_Text_SternNo:
	.string "I understand. The seafloor isn't for\n"
	.string "everyone. The offer stands.$"

HoennSeek_Text_SternMissing:
	.string "CAPT. STERN: How's the salvage? Let me\n"
	.string "see what's still down there…$"

HoennSeek_Text_SternMissingPlate:
	.string "The hull plate, west of the deep trench\n"
	.string "on ROUTE 128.$"

HoennSeek_Text_SternMissingEngine:
	.string "The engine, up at the north end of the\n"
	.string "same seafloor.$"

HoennSeek_Text_SternMissingLog:
	.string "And the log. It should still be aboard,\n"
	.string "where they parked her: outside the\l"
	.string "SEAFLOOR CAVERN.$"

HoennSeek_Text_SternAllBack:
	.string "CAPT. STERN: The plate, the engine… and\n"
	.string "the log! You've done it! We'll have her up\l"
	.string "by the end of the week.$"

HoennSeek_Text_SternLog:
	.string "But wait. This isn't ARCHIE's log, and it\n"
	.string "isn't mine.\p"
	.string "“Fifty years at sea and I've never\n"
	.string "seen a trench so deep.” This is my\l"
	.string "grandfather's hand!\p"
	.string "AQUA must have found it down there.\n"
	.string "He dove those waters long before I\l"
	.string "was born…\p"
	.string "“We launched at dawn from the deck of\n"
	.string "the S.S. CACTUS.” That's the ABANDONED\l"
	.string "SHIP off ROUTE 108!$"

HoennSeek_Text_SternChoose:
	.string "He kept two things pressed between the\n"
	.string "pages. I'd like you to have one of them.$"

HoennSeek_Text_DeepSeaTooth:
	.string "DEEPSEATOOTH$"

HoennSeek_Text_DeepSeaScale:
	.string "DEEPSEASCALE$"

HoennSeek_Text_SternThinkAboutIt:
	.string "Take your time. They've waited fifty\n"
	.string "years already.$"

HoennSeek_Text_SternDone:
	.string "CAPT. STERN: It suits you. I'll put\n"
	.string "his ship's papers on show in the\l"
	.string "MUSEUM, upstairs.\p"
	.string "If you ever need anything from this\n"
	.string "shipyard, you only have to ask.$"

HoennSeek_Text_SternRudder:
	.string "CAPT. STERN: A rudder? For MR.\n"
	.string "BRINEY's boat?\p"
	.string "He taught half my crew to sail! Here,\n"
	.string "this one was meant for a tug.$"

HoennSeek_Text_GotRudder:
	.string "{PLAYER} received a boat's rudder!$"

HoennSeek_Text_SternRudderAfter:
	.string "Tell the old man it's a gift. And tell him\n"
	.string "to stay out of storms!$"

HoennSeek_Text_SternAfter:
	.string "CAPT. STERN: EXPLORER 1 is drying out in\n"
	.string "the back. She'll dive again by spring!\p"
	.string "My grandfather's ship had passengers,\n"
	.string "you know. Their list is in the MUSEUM\l"
	.string "now, on the second floor.$"

HoennSeek_Text_SternAfterList:
	.string "CAPT. STERN: You read the passenger\n"
	.string "list? One name never got its tick.\l"
	.string "Nobody ever found out why.\p"
	.string "My aide says something rings a bell on\n"
	.string "that ship's deck at night.$"

HoennSeek_Text_SalvageDiver:
	.string "Looking for that submarine? Yeah, we\n"
	.string "wrecked it. ARCHIE says we help put\l"
	.string "it right.\p"
	.string "The plate came off first, to the west,\n"
	.string "where the seafloor runs up against\l"
	.string "the rocks.\p"
	.string "The engine dropped out at the north\n"
	.string "end. She drifted south after that, down\l"
	.string "into the hollow outside the cavern.\p"
	.string "The log's still aboard. DIVE anywhere in\n"
	.string "the trench here and you'll see it all.$"

HoennSeek_Text_SalvagePlate:
	.string "Something flat and white is wedged\n"
	.string "under the rock. “EXPLORER” is painted\l"
	.string "on it.$"

HoennSeek_Text_SalvageEngine:
	.string "A crate-sized lump of metal, half sunk\n"
	.string "in the silt. It's a submarine's engine!$"

HoennSeek_Text_GotPlate:
	.string "{PLAYER} recovered the submarine's\n"
	.string "hull plate!$"

HoennSeek_Text_GotEngine:
	.string "{PLAYER} recovered the\n"
	.string "submarine's engine!$"

HoennSeek_Text_SalvageLog:
	.string "“SUBMARINE EXPLORER 1” is painted on\n"
	.string "the hull. The hatch is open.\p"
	.string "There's a locker by the pilot's seat,\n"
	.string "still dry inside. A logbook!$"

HoennSeek_Text_GotLog:
	.string "{PLAYER} recovered the submarine's log!$"

HoennSeek_Text_SalvageAll:
	.string "That's everything CAPT. STERN\n"
	.string "asked for!$"

HoennSeek_Text_SalvageSubEmpty:
	.string "“SUBMARINE EXPLORER 1.” There's\n"
	.string "nothing else aboard but water.$"

HoennSeek_Text_PeekoSound:
	.string "PEEKO: Pii piihyoro!$"

HoennSeek_Text_PeekoMateSound:
	.string "WINGULL: Pihyoo!$"

HoennSeek_Text_PeekoAhead:
	.string "PEEKO hops a little way along the sand\n"
	.string "and looks back. It wants to be followed.$"

HoennSeek_Text_PeekoLost:
	.string "PEEKO lost sight of {PLAYER} and flew\n"
	.string "back to where it started.$"

HoennSeek_Text_Peeko104End:
	.string "PEEKO took off, straight out over the\n"
	.string "sea to the south.\p"
	.string "White feathers are drifting toward\n"
	.string "ROUTE 106's beach.$"

HoennSeek_Text_Peeko106End:
	.string "PEEKO flew up over the rocks, toward\n"
	.string "DEWFORD TOWN.\p"
	.string "There are cliffs above the water there,\n"
	.string "just the place for a WINGULL.$"

HoennSeek_Text_PeekoNest:
	.string "PEEKO and another WINGULL are tucked\n"
	.string "up in a nest of driftwood, high on\l"
	.string "DEWFORD's cliff.\p"
	.string "Between them is a very small blue\n"
	.string "sailor's cap. PEEKO won't leave its mate\l"
	.string "behind. MR. BRINEY should know!$"

HoennSeek_Text_PeekoHome:
	.string "PEEKO is showing its mate where MR.\n"
	.string "BRINEY keeps the fish.$"

HoennSeek_Text_PeekoMateHome:
	.string "PEEKO's mate has moved the whole nest\n"
	.string "onto MR. BRINEY's chest of drawers.$"

HoennSeek_Text_BrineyPeekoGone:
	.string "MR. BRINEY: Ahoy there! You haven't seen\n"
	.string "a WINGULL, have you? My darling PEEKO!\p"
	.string "That storm last week took her right out\n"
	.string "of the window. She's never been gone a\l"
	.string "night before.$"

HoennSeek_Text_BrineyPeekoStart:
	.string "There were feathers on the beach just\n"
	.string "below the cottage this morning. My\l"
	.string "knees won't take the sand.\p"
	.string "Would you go and look, matey?$"

HoennSeek_Text_BrineyPeekoWait:
	.string "MR. BRINEY: Any sign of my PEEKO? Look\n"
	.string "on the beach, just below my cottage on\l"
	.string "ROUTE 104.$"

HoennSeek_Text_BrineyPeekoWait104:
	.string "MR. BRINEY: South over the sea? Then\n"
	.string "she'll have come down on ROUTE 106, on\l"
	.string "the long beach by GRANITE CAVE.$"

HoennSeek_Text_BrineyPeekoWait106:
	.string "MR. BRINEY: DEWFORD's cliffs! You'd have\n"
	.string "to look from the water, up the channel\l"
	.string "on the town's east side.$"

HoennSeek_Text_BrineyPeekoFound:
	.string "MR. BRINEY: You found her? A nest? A\n"
	.string "mate?! Well, blow me down!\p"
	.string "I'll row over and fetch the pair of\n"
	.string "them. There's room for two in this\l"
	.string "old cottage!$"

HoennSeek_Text_BrineyPeekoDone:
	.string "MR. BRINEY: PEEKO, a married bird! I\n"
	.string "taught an old TOTODILE that move once.\l"
	.string "It's yours now.\p"
	.string "Come by and see them, matey. I'll have\n"
	.string "something to ask you, too.$"

HoennSeek_Text_BrineyLiftDewford:
	.string "If you've business across the water,\n"
	.string "I can take you over to DEWFORD in the\l"
	.string "boat. Shall we go?$"

HoennSeek_Text_BrineyLiftHome:
	.string "Shall I take you back to ROUTE 104, to\n"
	.string "my cottage?$"

HoennSeek_Text_BrineyLiftNo:
	.string "Just say the word whenever you want to\n"
	.string "set sail.$"

HoennSeek_Text_BrineyBoard:
	.string "MR. BRINEY: All aboard! Anchors aweigh!$"

HoennSeek_Text_BrineySailAsk:
	.string "MR. BRINEY: I've been thinking, matey.\n"
	.string "Forty years I sailed HOENN's sea, and I\l"
	.string "stopped at DEWFORD's pier.\p"
	.string "One more big voyage. All the way to\n"
	.string "PACIFIDLOG! My boat needs some work\l"
	.string "first, though.$"

HoennSeek_Text_BrineySailNeeds:
	.string "She wants new timber. There's a good\n"
	.string "tree in PETALBURG WOODS, on the south\l"
	.string "path, ready to CUT.\p"
	.string "She wants sailcloth, from the stall in\n"
	.string "SLATEPORT's market that sells mats\l"
	.string "and balloons.\p"
	.string "And a rudder that won't snap.\n"
	.string "CAPT. STERN builds the best, in\l"
	.string "SLATEPORT's shipyard.$"

HoennSeek_Text_BrineySailMissing:
	.string "MR. BRINEY: She's coming along! Let's see\n"
	.string "what we still need…$"

HoennSeek_Text_BrineyMissingTimber:
	.string "Timber, from the tree on the south path\n"
	.string "in PETALBURG WOODS.$"

HoennSeek_Text_BrineyMissingCloth:
	.string "Sailcloth, from the stall with the mats\n"
	.string "in SLATEPORT's market.$"

HoennSeek_Text_BrineyMissingRudder:
	.string "A rudder from CAPT. STERN. He's fretting\n"
	.string "about his sunken submarine, so help him\l"
	.string "with that first.$"

HoennSeek_Text_BrineySailReady:
	.string "MR. BRINEY: Timber, sailcloth, and a\n"
	.string "rudder! I've been hammering all day.\l"
	.string "She's never looked better!\p"
	.string "It's a long way to PACIFIDLOG. Are you\n"
	.string "ready, matey?$"

HoennSeek_Text_BrineySailNotYet:
	.string "No hurry. The sea's not going anywhere.$"

HoennSeek_Text_BrineySailGoHome:
	.string "MR. BRINEY: You've got everything? Then\n"
	.string "it's back to my cottage on ROUTE 104, to\l"
	.string "fit it all!$"

HoennSeek_Text_BrineyStorm1:
	.string "MR. BRINEY: Hold on to the rail, matey!\n"
	.string "That sky came out of nowhere!$"

HoennSeek_Text_BrineyStorm2:
	.string "PEEKO: Pihyoro! Pihyoro!\p"
	.string "MR. BRINEY: She sees a gap in the\n"
	.string "clouds! Hard to starboard! That\l"
	.string "rudder's holding!$"

HoennSeek_Text_BrineyVoyageEnd:
	.string "MR. BRINEY: PACIFIDLOG! Ha ha! We made\n"
	.string "it! Forty years, and I've never ridden\l"
	.string "out one like that!\p"
	.string "Retire? Me? From today, this boat\n"
	.string "sails again. ROUTE 104, DEWFORD,\l"
	.string "SLATEPORT, PACIFIDLOG!$"

HoennSeek_Text_BrineyVoyageRafts:
	.string "…But look at the moorings. Some of the\n"
	.string "rafts are gone. That storm must have\l"
	.string "torn them loose!\p"
	.string "There's a girl on the south rafts,\n"
	.string "waving. You'd better talk to her, matey.$"

HoennSeek_Text_BrineyArrived:
	.string "MR. BRINEY: Here we are,\n"
	.string "matey! {STR_VAR_1}!$"

HoennSeek_Text_BrineyRaftsMissing:
	.string "MR. BRINEY: Any word of those rafts? My\n"
	.string "boat's too big for the shallows, but you\l"
	.string "could SURF right up to them.$"

HoennSeek_Text_BrineyWhereTo:
	.string "MR. BRINEY: Ahoy! It's a fine day to be\n"
	.string "on the water. Where are we bound?$"

HoennSeek_Text_StopCottage:
	.string "ROUTE 104$"

HoennSeek_Text_StopDewford:
	.string "DEWFORD$"

HoennSeek_Text_StopSlateport:
	.string "SLATEPORT$"

HoennSeek_Text_StopPacifidlog:
	.string "PACIFIDLOG$"

HoennSeek_Text_BrineyRouteHere:
	.string "MR. BRINEY: Ha! That was quick. We're\n"
	.string "already here, matey!$"

HoennSeek_Text_BrineyRouteNo:
	.string "MR. BRINEY: I'll be at whichever pier\n"
	.string "you turn up at. PEEKO always sees\l"
	.string "you coming.$"

HoennSeek_Text_TimberTree:
	.string "This young tree is sound and straight.\n"
	.string "It would make good timber for a boat.\p"
	.string "Would you like to CUT it?$"

HoennSeek_Text_TimberCut:
	.string "{STR_VAR_1} used {STR_VAR_2}!$"

HoennSeek_Text_GotTimber:
	.string "{PLAYER} trimmed the trunk and took\n"
	.string "the timber!$"

HoennSeek_Text_TimberTreeCant:
	.string "This young tree is sound and straight.\n"
	.string "It would make good timber for a boat.\p"
	.string "A POKéMON that knows CUT could fell it.$"

HoennSeek_Text_SailclothAsk:
	.string "Sailcloth? For MR. BRINEY? We keep a roll\n"
	.string "in the back for the awnings.\p"
	.string "It's ¥3,000. Will you take it?$"

HoennSeek_Text_GotSailcloth:
	.string "{PLAYER} bought a roll of sailcloth!$"

HoennSeek_Text_SailclothAfter:
	.string "He sailed us all to DEWFORD for school\n"
	.string "trips, you know. Tell him the market\l"
	.string "says hello!$"

HoennSeek_Text_SailclothPoor:
	.string "Oh, you're a little short. I'll put the\n"
	.string "roll aside for you.$"

HoennSeek_Text_SailclothNo:
	.string "I'll keep the roll for him, then.$"

HoennSeek_Text_RaftGirlAsk:
	.string "You came through that storm? It pulled\n"
	.string "three of our rafts loose, with everyone\l"
	.string "still aboard!\p"
	.string "Two of them went east, out onto ROUTE\n"
	.string "131. The other one's caught on ROUTE\l"
	.string "132, to the west.\p"
	.string "Please, SURF out and tie a line to them!$"

HoennSeek_Text_RaftGirlWait:
	.string "Rafts home so far: {STR_VAR_1} of 3.\n"
	.string "Two drifted east, on ROUTE 131, and one\l"
	.string "west, on ROUTE 132.$"

HoennSeek_Text_RaftGirlThanks:
	.string "All three are home! I counted every\n"
	.string "light on the water last night.\p"
	.string "My grandpa stuffed this for me when I\n"
	.string "was little. I'm big now, so it's yours!$"

HoennSeek_Text_RaftGirlDoll:
	.string "It floats! Well, it did once.$"

HoennSeek_Text_RaftGirlNoRoom:
	.string "Oh, you haven't got room for another\n"
	.string "decoration. I'll keep it dry for you.$"

HoennSeek_Text_RaftGirlAfter:
	.string "The rafts creak when the wind gets up,\nand nobody sleeps. Then somebody\lstarts to sing.\p"
	.string "MR. BRINEY's boat ties up at our south\npier now. He lets me ring the bell!$"

HoennSeek_Text_RaftMother:
	.string "Oh, thank goodness! We've got a rope,\n"
	.string "but my AZURILL won't come out from\l"
	.string "behind me.\p"
	.string "If I let go of it to throw the line, it'll\n"
	.string "jump in!$"

HoennSeek_Text_RaftAzurillSound:
	.string "AZURILL: Rurii…$"

HoennSeek_Text_RaftAzurill:
	.string "AZURILL is shaking. It flinches at\n"
	.string "every wave.$"

HoennSeek_Text_RaftAzurillWhat:
	.string "What will you do?$"

HoennSeek_Text_RaftReachOut:
	.string "REACH OUT$"

HoennSeek_Text_RaftWait:
	.string "WAIT QUIETLY$"

HoennSeek_Text_RaftAzurillLeave:
	.string "The raft rocks gently on the current.$"

HoennSeek_Text_RaftAzurillScared:
	.string "AZURILL squeaked and hid its face.\n"
	.string "Reaching for it only scares it more.$"

HoennSeek_Text_RaftAzurillWaited:
	.string "{PLAYER} sat still and said nothing. The\n"
	.string "waves got smaller…$"

HoennSeek_Text_RaftAzurillTrust:
	.string "AZURILL hopped to the edge of the raft\n"
	.string "and sniffed {PLAYER}'s hand!\p"
	.string "Its trainer threw the line. {PLAYER} tied\n"
	.string "it on and headed for PACIFIDLOG!$"

HoennSeek_Text_RaftFisher:
	.string "A rescue! At last! But I can't leave\n"
	.string "yet. My rod went over the side when the\l"
	.string "storm hit.\p"
	.string "It was my father's. It's red, and it\n"
	.string "floats. It can't have drifted far, a\l"
	.string "little way east of here!$"

HoennSeek_Text_RaftFisherRod:
	.string "My rod! Not even a scratch on it! All\n"
	.string "right, let's go home. Here's the line!$"

HoennSeek_Text_RaftRod:
	.string "{PLAYER} fished a red rod out of\n"
	.string "the water!$"

HoennSeek_Text_RaftKid:
	.string "No! Don't tow us back! I'm the captain,\n"
	.string "and this is my pirate ship!\p"
	.string "If you want to take my ship, you have to\n"
	.string "beat me. Do you dare?$"

HoennSeek_Text_RaftKidNo:
	.string "Ha! The captain wins again!$"

HoennSeek_Text_RaftKidDefeat:
	.string "My ship! My beautiful ship!$"

HoennSeek_Text_RaftKidAfter:
	.string "Okay. You're the captain now. But I get\n"
	.string "to steer!\p"
	.string "His father threw the line, grinning.\n"
	.string "{PLAYER} tied it on!$"

HoennSeek_Text_RaftFather:
	.string "Three days adrift, and he's had\n"
	.string "the time of his life. He won't let me\l"
	.string "signal anyone.\p"
	.string "You'll have to win him over. He only\n"
	.string "answers to a battle.$"

HoennSeek_Text_RaftTowed:
	.string "{PLAYER} towed the raft back to\n"
	.string "PACIFIDLOG and tied it up tight!$"

HoennSeek_Text_RaftTowedLast:
	.string "{PLAYER} towed the raft back to\n"
	.string "PACIFIDLOG and tied it up tight!\p"
	.string "That was the last of the three. The girl\n"
	.string "on the south raft will want to know!$"

HoennSeek_Text_RaftMotherHome:
	.string "You waited for my AZURILL when I\n"
	.string "couldn't. It goes to the edge by itself\l"
	.string "now, just to look at the waves.$"

HoennSeek_Text_RaftAzurillHome:
	.string "AZURILL hops up to {PLAYER} and sniffs\n"
	.string "the same hand as before.$"

HoennSeek_Text_BottleFound:
	.string "A glass bottle, stuck in the sand.\n"
	.string "There's a note inside, written on a torn\l"
	.string "piece of a sea chart!$"

HoennSeek_Text_Bottle1:
	.string "“Boat sank. I'm fine! I'm on a flat\n"
	.string "rock with water all around. Fishing\l"
	.string "is excellent.\p"
	.string "“I tore up my chart to write these, so\n"
	.string "please bring this piece with you!”$"

HoennSeek_Text_Bottle2:
	.string "“When the wind drops I can see rafts\n"
	.string "with little houses on them. They're a\l"
	.string "long way off to the west.\p"
	.string "“I waved. I think a PELIPPER\n"
	.string "waved back.”$"

HoennSeek_Text_Bottle3:
	.string "“There's a rock near mine that looks\n"
	.string "just like a sleeping WAILORD. I named\l"
	.string "her BERTHA.\p"
	.string "“Every other rock here would sink a\n"
	.string "boat. You'd need the whole chart to\l"
	.string "get in!”$"

HoennSeek_Text_Bottle4:
	.string "“Day nine. The fog lifted! There's a tall\n"
	.string "white tower to the northeast. It goes\l"
	.string "up into the clouds.\p"
	.string "“I'm not climbing it.”$"

HoennSeek_Text_Bottle5:
	.string "“This is my last bottle, and my last bit\n"
	.string "of chart. I'd like to go home now, please.\p"
	.string "“P.S. Caught a LUVDISC as long as\n"
	.string "my arm!”$"

HoennSeek_Text_BottleSoFar:
	.string "Pieces of the chart found: {STR_VAR_1}\n"
	.string "of 5.$"

HoennSeek_Text_BottleAll:
	.string "That's all five pieces! They\n"
	.string "fit together…\p"
	.string "A flat rock on ROUTE 131, east of\n"
	.string "PACIFIDLOG and southwest of the SKY\l"
	.string "PILLAR. That's where he is!$"

HoennSeek_Text_CastawayMeet:
	.string "A visitor! Hello! Mind the rocks. That's\n"
	.string "what sank my boat.\p"
	.string "I'm all right, really. Fish for breakfast,\n"
	.string "fish for lunch. But I would like to\l"
	.string "go home.$"

HoennSeek_Text_CastawayNone:
	.string "A boat can't get in past these rocks\n"
	.string "without a chart, and I tore mine into\l"
	.string "five pieces to write on.\p"
	.string "I put each piece in a bottle and let the\n"
	.string "current take them. They'll be on beaches\l"
	.string "all over!$"

HoennSeek_Text_CastawaySome:
	.string "You've found {STR_VAR_1} of my five\n"
	.string "bottles? I knew it! A boat needs the\l"
	.string "whole chart to get in, though.\p"
	.string "The current runs past ROUTES 105, 109,\n"
	.string "128, 132, and 134. Try the beaches!$"

HoennSeek_Text_CastawayAll:
	.string "All five pieces! That's my whole chart! A\n"
	.string "boat can get in now!\p"
	.string "Here, I practiced this out here with the\n"
	.string "wind behind me. You have it.$"

HoennSeek_Text_CastawayCallBriney:
	.string "{PLAYER} called MR. BRINEY and read\n"
	.string "him the chart. Soon there was a boat\l"
	.string "between the rocks!$"

HoennSeek_Text_CastawayCallAqua:
	.string "{PLAYER} called AQUA's rescue crew and\n"
	.string "read them the chart. Soon there was a\l"
	.string "boat between the rocks!$"

HoennSeek_Text_CastawayGone:
	.string "“DEWFORD!” he shouted from the deck.\n"
	.string "“They've got a fishing derby there! See\l"
	.string "you at the pier!”$"

HoennSeek_Text_CastawayHome:
	.string "I live here now! Rocks on one side, fish\n"
	.string "on the other. It feels like home.\p"
	.string "This week's derby is {STR_VAR_1} from\n"
	.string "{STR_VAR_2}. I've measured four already.\l"
	.string "All tiddlers!$"

HoennSeek_Text_CastawayHomeBeaten:
	.string "You won this week? I had a good one,\n"
	.string "too. It ate my tape measure.\p"
	.string "There's always next week!$"

HoennSeek_Text_DiveMapAsk:
	.string "Say, you DIVE, don't you? I've got a map\n"
	.string "here. Five crates, off a cargo ship that\l"
	.string "went down years ago.\p"
	.string "My ears can't take that depth any more.\n"
	.string "It's yours for ¥5,000. Interested?$"

HoennSeek_Text_GotDiveMap:
	.string "{PLAYER} bought the diver's map!$"

HoennSeek_Text_DiveMapSpots:
	.string "Two crates under ROUTE 124, two under\n"
	.string "ROUTE 126, around SOOTOPOLIS, and one\l"
	.string "under ROUTE 127.\p"
	.string "What's inside is yours to keep.$"

HoennSeek_Text_DiveMapPoor:
	.string "Ah, you're a bit short. The map will keep.$"

HoennSeek_Text_DiveMapNo:
	.string "Suit yourself. They've been down there\n"
	.string "this long.$"

HoennSeek_Text_DiveMapSoFar:
	.string "Crates so far: {STR_VAR_1} of 5. There\n"
	.string "are two under ROUTE 124, two under\l"
	.string "ROUTE 126, and one under ROUTE 127.$"

HoennSeek_Text_DiveMapAll:
	.string "All five crates! You've got better ears\n"
	.string "than me. I should've charged you more\l"
	.string "for that map!$"

HoennSeek_Text_Crate:
	.string "A sunken crate, just where the map said\n"
	.string "it would be! The lid is loose.$"

HoennSeek_Text_CrateBagFull:
	.string "But there's no room for it in your BAG.$"

HoennSeek_Text_CrateLast:
	.string "That was the last crate on the\n"
	.string "diver's map!$"

HoennSeek_Text_DerbyIntro:
	.string "By the way, you've got a rod, so you can\n"
	.string "enter DEWFORD's fishing derby!\p"
	.string "Every week I pick one POKéMON and one\n"
	.string "sea route. Bring me a big one from there,\l"
	.string "and I'll measure it.$"

HoennSeek_Text_DerbyAsk:
	.string "This week it's {STR_VAR_1}, caught\n"
	.string "on {STR_VAR_2}. The mark to beat\l"
	.string "is {STR_VAR_3}.\p"
	.string "Have you got one to show me?$"

HoennSeek_Text_DerbyNo:
	.string "No rush. The derby runs until the week\n"
	.string "is out.$"

HoennSeek_Text_DerbyWrongMon:
	.string "That's not {STR_VAR_1}! Nice, though.$"

HoennSeek_Text_DerbyWrongRoute:
	.string "That's {STR_VAR_1}, all right, but it\n"
	.string "wasn't caught on {STR_VAR_2}. Rules\l"
	.string "are rules!$"

HoennSeek_Text_DerbySmall:
	.string "Let me see… {STR_VAR_2}. The mark is\n"
	.string "{STR_VAR_3}, so that's not quite enough.\l"
	.string "Keep fishing!$"

HoennSeek_Text_DerbyWin:
	.string "Let me see… {STR_VAR_2}! That beats\n"
	.string "{STR_VAR_3}! This week's derby is yours!$"

HoennSeek_Text_DerbyFirst:
	.string "Your first win! Then you get the\n"
	.string "champion's belt as well. It's heavy,\l"
	.string "mind you!$"

HoennSeek_Text_DerbyNextWeek:
	.string "There'll be a different POKéMON and\n"
	.string "a different route next week. See\l"
	.string "you then!$"

HoennSeek_Text_DerbyOver:
	.string "You've already won this week's derby.\n"
	.string "Leave some for the rest of us!\p"
	.string "I'll pick a new POKéMON and a new route\n"
	.string "next week.$"

HoennSeek_Text_PassengerListEmpty:
	.string "It's the MUSEUM's records computer.\n"
	.string "“New records coming soon,” it says.$"

HoennSeek_Text_PassengerList:
	.string "The MUSEUM's records computer is showing\n"
	.string "a photo of an old page.\p"
	.string "“S.S. CACTUS. Passenger list of her\n"
	.string "last voyage. A gift of CAPT. STERN.”$"

HoennSeek_Text_PassengerListToby:
	.string "Every name has a tick beside it:\n"
	.string "“ashore.” Every name but one.\p"
	.string "“TOBY, age 9, and his DUSKULL.\n"
	.string "Cabin on 1F, below the lifebuoy.”$"

HoennSeek_Text_PassengerListTicked:
	.string "“TOBY, age 9, and his DUSKULL.”\p"
	.string "There's a tick beside the name now.\n"
	.string "Nobody at the MUSEUM put it there.$"

HoennSeek_Text_DuskullSound:
	.string "DUSKULL: Dusss…$"

HoennSeek_Text_Duskull:
	.string "DUSKULL floats above the deck, holding\n"
	.string "a small brass bell. It looks past you, at\l"
	.string "the stairs. It's waiting for someone.$"

HoennSeek_Text_DuskullAsk:
	.string "Read it the name from the\n"
	.string "passenger list?$"

HoennSeek_Text_DuskullFull:
	.string "Your BAG is full. It feels wrong to wake\n"
	.string "it for nothing.$"

HoennSeek_Text_DuskullName:
	.string "{PLAYER} said the name out loud.\p"
	.string "“TOBY.”$"

HoennSeek_Text_DuskullGone:
	.string "The bell rang once, and the deck was\n"
	.string "empty. A piece of cloth was left on\l"
	.string "the boards.$"

HoennSeek_Text_DuskullLock:
	.string "Somewhere below deck, a lock\n"
	.string "clicked open.$"

HoennSeek_Text_ChestLocked:
	.string "An old sea chest. “TOBY” is scratched\n"
	.string "into the lid. The lock has rusted shut.$"

HoennSeek_Text_ChestOpen:
	.string "TOBY's sea chest is open. There's\n"
	.string "something wrapped in a sailor's scarf.$"

HoennSeek_Text_ChestEmpty:
	.string "TOBY's sea chest. Inside the lid is\n"
	.string "a drawing of a boy and a DUSKULL, on\l"
	.string "a ship.$"

HoennSeek_Text_CallPeeko:
	.string "Hi, {PLAYER}! It's MAY! Have you met MR.\n"
	.string "BRINEY, the old sailor on ROUTE 104?\p"
	.string "His WINGULL is missing, and he's really\n"
	.string "upset. He lives in the cottage by the\l"
	.string "beach. Could you look in on him?$"

HoennSeek_Text_CallSail:
	.string "{PLAYER}! BRENDAN here. MR. BRINEY is\n"
	.string "sailing again! They say you rode out a\l"
	.string "storm with him!\p"
	.string "He'll take you to DEWFORD, SLATEPORT,\n"
	.string "or PACIFIDLOG. But I heard some of\l"
	.string "PACIFIDLOG's rafts broke loose…$"

HoennSeek_Text_CallBottle:
	.string "{PLAYER}? It's MAY! You found a note in\n"
	.string "a bottle? No way, somebody showed me\l"
	.string "one, too!\p"
	.string "It washed up on a beach by the sea\n"
	.string "routes. I bet there are more, all the way\l"
	.string "from ROUTE 105 to 134!$"

HoennSeek_Text_CallList:
	.string "Hey, {PLAYER}, it's BRENDAN. SLATEPORT's\n"
	.string "MUSEUM has something new upstairs, from\l"
	.string "the ABANDONED SHIP.\p"
	.string "It's the passenger list, and there's a\n"
	.string "name on it that was never crossed off.\l"
	.string "Creepy, right?$"
