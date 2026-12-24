@ Hoenn & Seek 2.3: Hoenn stories H1-H9 (Dec 23, 2026; the plan is
@ hoenn-docs/2.3-stories/hoenn.md). GABBY & TY's scoops, the BERRY growers, the
@ lost history and SCOTT's scouts. What needs C (counting, menus, the tests'
@ party changes, who's out today) is in src/hoenn_stories_h1_h9.c; flags and vars
@ are in include/constants/hoenn_events_2_3.h.
@
@ Most scenes start from somebody Emerald already placed. Their own script calls
@ one of these first; it either ends the talk itself or returns (to
@ HoennSeek_EventScript_StoryReturn's `return`), and their usual lines follow.

@ ---------------------------------------------------------------- H1, H2
@ GABBY & TY's scoop. Called at the top of all twelve of Emerald's battle scripts
@ (data/scripts/gabby_and_ty.inc). Named here so gen_hoenn_ids.py gives their
@ teams Hoenn IDs: TRAINER_GABBY_AND_TY_1, TRAINER_GABBY_AND_TY_2,
@ TRAINER_GABBY_AND_TY_3, TRAINER_GABBY_AND_TY_4, TRAINER_GABBY_AND_TY_5 and
@ TRAINER_GABBY_AND_TY_6. Nothing until you've beaten them once, or
@ while this week's scoop is on TV. Say no and the usual rematch follows.
HoennSeek_EventScript_ScoopTalk::
	specialvar VAR_RESULT, GabbyAndTyGetBattleNum
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_StoryReturn
	goto_if_set FLAG_HOENN_SCOOP_INTERVIEW_DUE, HoennSeek_EventScript_ScoopInterview
	goto_if_set FLAG_HOENN_WEEKLY_SCOOP, HoennSeek_EventScript_StoryReturn
	specialvar VAR_0x8004, HoennScoopTheme
	goto_if_eq VAR_0x8004, HOENN_SCOOP_THEME_COUNT, HoennSeek_EventScript_ScoopNothingYet
	lock
	faceplayer
	call_if_unset FLAG_HOENN_SCOOP_TOLD, HoennSeek_EventScript_ScoopIntro
	call_if_set FLAG_HOENN_SCOOP_FIRST, HoennSeek_EventScript_ScoopAgain
	setflag FLAG_HOENN_SCOOP_TOLD
	switch VAR_0x8004
	case HOENN_SCOOP_THEME_SINGS, HoennSeek_EventScript_ScoopSings
	case HOENN_SCOOP_THEME_LITTLE, HoennSeek_EventScript_ScoopLittle
	case HOENN_SCOOP_THEME_HUGE, HoennSeek_EventScript_ScoopHuge
	case HOENN_SCOOP_THEME_NIGHT, HoennSeek_EventScript_ScoopNight
	message HoennSeek_Text_ScoopHidden
	goto HoennSeek_EventScript_ScoopMenu
HoennSeek_EventScript_ScoopSings:
	message HoennSeek_Text_ScoopSings
	goto HoennSeek_EventScript_ScoopMenu
HoennSeek_EventScript_ScoopLittle:
	message HoennSeek_Text_ScoopLittle
	goto HoennSeek_EventScript_ScoopMenu
HoennSeek_EventScript_ScoopHuge:
	message HoennSeek_Text_ScoopHuge
	goto HoennSeek_EventScript_ScoopMenu
HoennSeek_EventScript_ScoopNight:
	message HoennSeek_Text_ScoopNight
HoennSeek_EventScript_ScoopMenu:
	waitmessage
	special HoennScoopPushLeads
	dynmultistack 12, 2, FALSE, 4, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, HoennSeek_EventScript_ScoopNotNow
	copyvar VAR_0x8004, VAR_RESULT
	special HoennScoopAssign
	call HoennSeek_EventScript_ScoopWhere
	msgbox HoennSeek_Text_ScoopGo, MSGBOX_DEFAULT
	closemessage
	call HoennSeek_EventScript_ScoopRunOff
	release
	end
HoennSeek_EventScript_ScoopNotNow:
	msgbox HoennSeek_Text_ScoopNotNow, MSGBOX_DEFAULT
	closemessage
	return

@ Nothing found that they could film: they say what they're after once, and the
@ rematch goes on.
HoennSeek_EventScript_ScoopNothingYet:
	goto_if_set FLAG_HOENN_SCOOP_TOLD, HoennSeek_EventScript_StoryReturn
	lock
	faceplayer
	setflag FLAG_HOENN_SCOOP_TOLD
	msgbox HoennSeek_Text_ScoopIntro, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_ScoopNothingYet, MSGBOX_DEFAULT
	closemessage
	return

HoennSeek_EventScript_ScoopIntro:
	msgbox HoennSeek_Text_ScoopIntro, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_ScoopAgain:
	msgbox HoennSeek_Text_ScoopAgain, MSGBOX_DEFAULT
	return

@ Where and when they'll be, for lead VAR_0x8004.
HoennSeek_EventScript_ScoopWhere:
	switch VAR_0x8004
	case HOENN_SCOOP_CHORUS, HoennSeek_EventScript_ScoopWhereChorus
	case HOENN_SCOOP_CHIMES, HoennSeek_EventScript_ScoopWhereChimes
	case HOENN_SCOOP_LANTERNS, HoennSeek_EventScript_ScoopWhereLanterns
	case HOENN_SCOOP_WAILORD, HoennSeek_EventScript_ScoopWhereWailord
	case HOENN_SCOOP_SKELETON, HoennSeek_EventScript_ScoopWhereSkeleton
	case HOENN_SCOOP_POND, HoennSeek_EventScript_ScoopWherePond
	case HOENN_SCOOP_BAGON, HoennSeek_EventScript_ScoopWhereBagon
	msgbox HoennSeek_Text_ScoopWhereOrchard, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_ScoopWhereChorus:
	msgbox HoennSeek_Text_ScoopWhereChorus, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_ScoopWhereChimes:
	msgbox HoennSeek_Text_ScoopWhereChimes, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_ScoopWhereLanterns:
	msgbox HoennSeek_Text_ScoopWhereLanterns, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_ScoopWhereWailord:
	msgbox HoennSeek_Text_ScoopWhereWailord, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_ScoopWhereSkeleton:
	msgbox HoennSeek_Text_ScoopWhereSkeleton, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_ScoopWherePond:
	msgbox HoennSeek_Text_ScoopWherePond, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_ScoopWhereBagon:
	msgbox HoennSeek_Text_ScoopWhereBagon, MSGBOX_DEFAULT
	return

@ The two run off screen, TY first. Where there's no way out on foot (a cave's
@ dead end) the picture fades instead. removeobject sets the pair's hide flag.
HoennSeek_EventScript_ScoopRunOff:
	special HoennScoopRoadPair
	copyvar VAR_0x8006, VAR_0x8004
	copyvar VAR_0x8007, VAR_0x8005
	copyvar VAR_0x8004, VAR_0x8007
	setvar VAR_0x8005, HOENN_LEAVE_RUN
	specialvar VAR_RESULT, HoennLeaveOffScreen
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ScoopRunOffFade
	copyvar VAR_0x8004, VAR_0x8006
	setvar VAR_0x8005, HOENN_LEAVE_RUN
	call HoennSeek_EventScript_LeaveStart
	waitmovement VAR_0x8007
	waitmovement VAR_0x8006
	removeobject VAR_0x8007
	removeobject VAR_0x8006
	return
HoennSeek_EventScript_ScoopRunOffFade:
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_0x8007
	removeobject VAR_0x8006
	fadescreenswapbuffers FADE_FROM_BLACK
	return

@ From GabbyAndTy_EventScript_UpdateLocation, on ROUTES 111, 118 and 120: while
@ they're away on a scoop (or waiting for the right hour), nobody's at the roadside.
HoennSeek_EventScript_ScoopRoads::
	setflag FLAG_HIDE_ROUTE_111_GABBY_AND_TY_1
	setflag FLAG_HIDE_ROUTE_111_GABBY_AND_TY_2
	setflag FLAG_HIDE_ROUTE_111_GABBY_AND_TY_3
	setflag FLAG_HIDE_ROUTE_118_GABBY_AND_TY_1
	setflag FLAG_HIDE_ROUTE_118_GABBY_AND_TY_2
	setflag FLAG_HIDE_ROUTE_118_GABBY_AND_TY_3
	setflag FLAG_HIDE_ROUTE_120_GABBY_AND_TY_1
	setflag FLAG_HIDE_ROUTE_120_GABBY_AND_TY_2
	return

@ Both of them, on the eight filming maps (FLAG_HOENN_HIDE_SCOOP_CREW).
HoennSeek_EventScript_ScoopCrew::
	lock
	faceplayer
	msgbox HoennSeek_Text_ScoopReady, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_ScoopWait
	specialvar VAR_0x8008, HoennScoopReward
	checkitemspace VAR_0x8008
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_ScoopRolling, MSGBOX_DEFAULT
	closemessage
	special HoennScoopRoadPair
	applymovement VAR_0x8004, Common_Movement_FaceDown
	waitmovement 0
	call HoennSeek_EventScript_ScoopFlash
	specialvar VAR_0x8004, HoennScoopLead
	switch VAR_0x8004
	case HOENN_SCOOP_CHORUS, HoennSeek_EventScript_ScoopFilmChorus
	case HOENN_SCOOP_CHIMES, HoennSeek_EventScript_ScoopFilmChimes
	case HOENN_SCOOP_LANTERNS, HoennSeek_EventScript_ScoopFilmLanterns
	case HOENN_SCOOP_WAILORD, HoennSeek_EventScript_ScoopFilmWailord
	case HOENN_SCOOP_SKELETON, HoennSeek_EventScript_ScoopFilmSkeleton
	case HOENN_SCOOP_POND, HoennSeek_EventScript_ScoopFilmPond
	case HOENN_SCOOP_BAGON, HoennSeek_EventScript_ScoopFilmBagon
	msgbox HoennSeek_Text_ScoopFilmOrchard, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_ScoopCut
HoennSeek_EventScript_ScoopFilmChorus:
	msgbox HoennSeek_Text_ScoopFilmChorus, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_ScoopCut
HoennSeek_EventScript_ScoopFilmChimes:
	msgbox HoennSeek_Text_ScoopFilmChimes, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_ScoopCut
HoennSeek_EventScript_ScoopFilmLanterns:
	msgbox HoennSeek_Text_ScoopFilmLanterns, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_ScoopCut
HoennSeek_EventScript_ScoopFilmWailord:
	msgbox HoennSeek_Text_ScoopFilmWailord, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_ScoopCut
HoennSeek_EventScript_ScoopFilmSkeleton:
	msgbox HoennSeek_Text_ScoopFilmSkeleton, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_ScoopCut
HoennSeek_EventScript_ScoopFilmPond:
	msgbox HoennSeek_Text_ScoopFilmPond, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_ScoopCut
HoennSeek_EventScript_ScoopFilmBagon:
	msgbox HoennSeek_Text_ScoopFilmBagon, MSGBOX_DEFAULT
HoennSeek_EventScript_ScoopCut:
	closemessage
	call HoennSeek_EventScript_ScoopFlash
	msgbox HoennSeek_Text_ScoopCut, MSGBOX_DEFAULT
	giveitem VAR_0x8008
	special HoennScoopAir
	call_if_set FLAG_HOENN_SCOOP_INTERVIEW_DUE, HoennSeek_EventScript_ScoopYouNext
	msgbox HoennSeek_Text_ScoopAirs, MSGBOX_DEFAULT
	closemessage
	call HoennSeek_EventScript_ScoopRunOff
	release
	end
HoennSeek_EventScript_ScoopWait:
	msgbox HoennSeek_Text_ScoopWait, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ScoopYouNext:
	msgbox HoennSeek_Text_ScoopYouNext, MSGBOX_DEFAULT
	return

@ TY's camera.
HoennSeek_EventScript_ScoopFlash:
	playse SE_PIN
	fadescreenswapbuffers FADE_TO_WHITE
	fadescreenswapbuffers FADE_FROM_WHITE
	delay 20
	return

@ From HoennSeek_EventScript_TVNewsNone (hoenn_story.inc): HOENN's TVs show the
@ scoop all week, before the usual news. The interview is shown once. While they wait
@ for you somewhere, it says where (they're not by the road to ask).
HoennSeek_EventScript_TVScoop::
	specialvar VAR_RESULT, HoennScoopOnTV
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryReturn
	goto_if_set FLAG_HOENN_SCOOP_ASSIGNED, HoennSeek_EventScript_TVScoopSoon
	goto_if_set FLAG_HOENN_SCOOP_INTERVIEW_ON_TV, HoennSeek_EventScript_TVScoopInterview
	msgbox HoennSeek_Text_TVScoop, MSGBOX_DEFAULT
	specialvar VAR_RESULT, HoennScoopLead
	switch VAR_RESULT
	case HOENN_SCOOP_CHORUS, HoennSeek_EventScript_TVScoopChorus
	case HOENN_SCOOP_CHIMES, HoennSeek_EventScript_TVScoopChimes
	case HOENN_SCOOP_LANTERNS, HoennSeek_EventScript_TVScoopLanterns
	case HOENN_SCOOP_WAILORD, HoennSeek_EventScript_TVScoopWailord
	case HOENN_SCOOP_SKELETON, HoennSeek_EventScript_TVScoopSkeleton
	case HOENN_SCOOP_POND, HoennSeek_EventScript_TVScoopPond
	case HOENN_SCOOP_BAGON, HoennSeek_EventScript_TVScoopBagon
	msgbox HoennSeek_Text_TVScoopOrchard, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_TVScoopSoon:
	msgbox HoennSeek_Text_TVScoopSoon, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_TVScoopChorus:
	msgbox HoennSeek_Text_TVScoopChorus, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_TVScoopChimes:
	msgbox HoennSeek_Text_TVScoopChimes, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_TVScoopLanterns:
	msgbox HoennSeek_Text_TVScoopLanterns, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_TVScoopWailord:
	msgbox HoennSeek_Text_TVScoopWailord, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_TVScoopSkeleton:
	msgbox HoennSeek_Text_TVScoopSkeleton, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_TVScoopPond:
	msgbox HoennSeek_Text_TVScoopPond, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_TVScoopBagon:
	msgbox HoennSeek_Text_TVScoopBagon, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_TVScoopInterview:
	clearflag FLAG_HOENN_SCOOP_INTERVIEW_ON_TV
	msgbox HoennSeek_Text_TVScoopInterview, MSGBOX_DEFAULT
	return

@ ---------------------------------------------------------------- H3
@ After five scoops, wherever they are by the road: three questions. The answers
@ come back as things people in HOENN say (`reactions` in npc_hints.json).
HoennSeek_EventScript_ScoopInterview:
	lock
	faceplayer
	checkitemspace ITEM_STAR_PIECE, 2
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_InterviewIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_ScoopInterviewLater
	closemessage
	call HoennSeek_EventScript_ScoopFlash
	message HoennSeek_Text_InterviewPlace
	waitmessage
	dynmultichoice 15, 4, TRUE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_InterviewLilycove, HoennSeek_Text_InterviewFortree, HoennSeek_Text_InterviewSea
	setvar VAR_0x8004, 0
	copyvar VAR_0x8005, VAR_RESULT
	special HoennScoopAnswer
	message HoennSeek_Text_InterviewWho
	waitmessage
	dynmultichoice 15, 4, TRUE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_InterviewPartner, HoennSeek_Text_InterviewRivals, HoennSeek_Text_InterviewFamily
	setvar VAR_0x8004, 1
	copyvar VAR_0x8005, VAR_RESULT
	special HoennScoopAnswer
	message HoennSeek_Text_InterviewNext
	waitmessage
	dynmultichoice 15, 4, TRUE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_InterviewBattle, HoennSeek_Text_InterviewRoad, HoennSeek_Text_InterviewNap
	setvar VAR_0x8004, 2
	copyvar VAR_0x8005, VAR_RESULT
	special HoennScoopAnswer
	msgbox HoennSeek_Text_InterviewThanks, MSGBOX_DEFAULT
	giveitem ITEM_STAR_PIECE, 2
	setflag FLAG_HOENN_SCOOP_INTERVIEWED
	setflag FLAG_HOENN_SCOOP_INTERVIEW_ON_TV
	clearflag FLAG_HOENN_SCOOP_INTERVIEW_DUE
	msgbox HoennSeek_Text_InterviewBye, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ScoopInterviewLater:
	msgbox HoennSeek_Text_InterviewLater, MSGBOX_DEFAULT
	closemessage
	return

@ ---------------------------------------------------------------- H4
@ The PRETTY PETAL's seeds. Called from the owner's script, after H43's flower.
@ Also H6's bouquet, which she makes on the spot.
HoennSeek_EventScript_PetalSeeds::
	goto_if_unset FLAG_HOENN_TREEHOUSE_TOLD, HoennSeek_EventScript_PetalSeedsAsk
	goto_if_unset FLAG_HOENN_TREEHOUSE_BOUQUET, HoennSeek_EventScript_PetalBouquet
HoennSeek_EventScript_PetalSeedsAsk:
	goto_if_set FLAG_HOENN_SEEDS_DONE, HoennSeek_EventScript_PetalBerryShop
	specialvar VAR_RESULT, HoennSeedCount
	goto_if_set FLAG_HOENN_SEEDS_TOLD, HoennSeek_EventScript_PetalSeedsCheck
	setflag FLAG_HOENN_SEEDS_TOLD
	msgbox HoennSeek_Text_SeedsAsk, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_SeedsWhere, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_PetalSeedsCheck:
	goto_if_eq VAR_RESULT, HOENN_SEED_COUNT, HoennSeek_EventScript_PetalSeedsAll
	msgbox HoennSeek_Text_SeedsSoFar, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_PetalSeedsReturn
	msgbox HoennSeek_Text_SeedsWhere, MSGBOX_DEFAULT
HoennSeek_EventScript_PetalSeedsReturn:
	closemessage
	return
HoennSeek_EventScript_PetalSeedsAll:
	checkitemspace ITEM_SHINY_STONE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_SeedsAll, MSGBOX_DEFAULT
	giveitem ITEM_SHINY_STONE
	setflag FLAG_HOENN_SEEDS_DONE
	msgbox HoennSeek_Text_SeedsAfter, MSGBOX_DEFAULT
	release
	end

@ In bloom: her six display plants are BERRY bushes, and she sells the extras.
@ "No" goes on to the talk (and the decorations) she always had.
HoennSeek_EventScript_PetalBerryShop:
	msgbox HoennSeek_Text_PetalBerries, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_PetalSeedsReturn
	message gText_HowMayIServeYou
	waitmessage
	pokemart HoennSeek_PetalBerryShop_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
HoennSeek_PetalBerryShop_Items:
	.2byte ITEM_POMEG_BERRY
	.2byte ITEM_KELPSY_BERRY
	.2byte ITEM_QUALOT_BERRY
	.2byte ITEM_HONDEW_BERRY
	.2byte ITEM_GREPA_BERRY
	.2byte ITEM_TAMATO_BERRY
	pokemartlistend

HoennSeek_EventScript_PetalBouquet:
	msgbox HoennSeek_Text_PetalBouquet, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message HoennSeek_Text_PetalGotBouquet
	waitfanfare
	waitmessage
	waitbuttonpress
	setflag FLAG_HOENN_TREEHOUSE_BOUQUET
	msgbox HoennSeek_Text_PetalBouquetBye, MSGBOX_DEFAULT
	release
	end

@ The five on the ground: a little sprout each, where HoennUpdateStoriesH1H9
@ says. Which one is decided by the map, so a copy of the script is enough.
HoennSeek_EventScript_SeedRain::
	setvar VAR_0x8004, HOENN_SEED_RAIN
	lock
	msgbox HoennSeek_Text_SeedRain, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SeedPick
HoennSeek_EventScript_SeedAsh::
	setvar VAR_0x8004, HOENN_SEED_ASH
	lock
	msgbox HoennSeek_Text_SeedAsh, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SeedPick
HoennSeek_EventScript_SeedGrave::
	setvar VAR_0x8004, HOENN_SEED_GRAVE
	lock
	msgbox HoennSeek_Text_SeedGrave, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SeedPick
HoennSeek_EventScript_SeedTreetop::
	setvar VAR_0x8004, HOENN_SEED_TREETOP
	lock
	msgbox HoennSeek_Text_SeedTreetop, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SeedPick
HoennSeek_EventScript_SeedSafari::
	setvar VAR_0x8004, HOENN_SEED_SAFARI
	lock
	msgbox HoennSeek_Text_SeedSafari, MSGBOX_DEFAULT
HoennSeek_EventScript_SeedPick:
	specialvar VAR_RESULT, HoennSeedTake
	removeobject VAR_LAST_TALKED
	call HoennSeek_EventScript_SeedGot
	release
	end

@ The jingle and "n of 6", for all six (the BERRY MASTER hands his over).
HoennSeek_EventScript_SeedGot:
	copyvar VAR_0x8005, VAR_RESULT
	playfanfare MUS_OBTAIN_BERRY
	message HoennSeek_Text_SeedGot
	waitfanfare
	waitmessage
	waitbuttonpress
	goto_if_ne VAR_0x8005, HOENN_SEED_COUNT, HoennSeek_EventScript_StoryReturn
	goto_if_unset FLAG_HOENN_SEEDS_TOLD, HoennSeek_EventScript_StoryReturn
	msgbox HoennSeek_Text_SeedLast, MSGBOX_DEFAULT
	return

@ ---------------------------------------------------------------- H5
@ The BERRY MASTER hurt his back: on three days, four or more of the twelve
@ patches by his house growing in wet soil. Called from his script and his wife's.
HoennSeek_EventScript_GardenMaster::
	goto_if_set FLAG_HOENN_GARDEN_DONE, HoennSeek_EventScript_GardenRareBerry
	goto_if_set FLAG_HOENN_GARDEN_TOLD, HoennSeek_EventScript_GardenCheck
	msgbox HoennSeek_Text_GardenAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_GARDEN_TOLD
	release
	end
HoennSeek_EventScript_GardenCheck:
	goto_if_set FLAG_HOENN_DAILY_GARDEN, HoennSeek_EventScript_GardenTomorrow
	specialvar VAR_RESULT, HoennGardenWatered
	goto_if_ge VAR_RESULT, HOENN_GARDEN_PATCHES, HoennSeek_EventScript_GardenGood
	msgbox HoennSeek_Text_GardenDry, MSGBOX_DEFAULT
	closemessage
	return
HoennSeek_EventScript_GardenTomorrow:
	msgbox HoennSeek_Text_GardenTomorrow, MSGBOX_DEFAULT
	closemessage
	return
HoennSeek_EventScript_GardenGood:
	specialvar VAR_RESULT, HoennGardenDays
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_GardenDay1
	goto_if_eq VAR_RESULT, 1, HoennSeek_EventScript_GardenDay2
	checkitemspace ITEM_TAMATO_BERRY
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	specialvar VAR_RESULT, HoennGardenDayDone
	msgbox HoennSeek_Text_GardenDay3, MSGBOX_DEFAULT
	giveitem ITEM_POMEG_BERRY
	giveitem ITEM_KELPSY_BERRY
	giveitem ITEM_QUALOT_BERRY
	giveitem ITEM_HONDEW_BERRY
	giveitem ITEM_GREPA_BERRY
	giveitem ITEM_TAMATO_BERRY
	setflag FLAG_HOENN_GARDEN_DONE
	msgbox HoennSeek_Text_GardenSeed, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_SEED_MASTER
	specialvar VAR_RESULT, HoennSeedTake
	call HoennSeek_EventScript_SeedGot
	msgbox HoennSeek_Text_GardenAfter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GardenDay1:
	specialvar VAR_RESULT, HoennGardenDayDone
	msgbox HoennSeek_Text_GardenDay1, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GardenDay2:
	specialvar VAR_RESULT, HoennGardenDayDone
	msgbox HoennSeek_Text_GardenDay2, MSGBOX_DEFAULT
	release
	end
@ One rare BERRY a day, on top of the two he always gave.
HoennSeek_EventScript_GardenRareBerry:
	goto_if_set FLAG_HOENN_DAILY_RARE_BERRY, HoennSeek_EventScript_StoryReturn
	msgbox HoennSeek_Text_GardenRare, MSGBOX_DEFAULT
	specialvar VAR_0x8004, HoennRareBerry
	giveitem VAR_0x8004
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	setflag FLAG_HOENN_DAILY_RARE_BERRY
	closemessage
	return

@ His wife on her patient, then her own business.
HoennSeek_EventScript_GardenWife::
	goto_if_unset FLAG_HOENN_GARDEN_TOLD, HoennSeek_EventScript_StoryReturn
	goto_if_set FLAG_HOENN_GARDEN_DONE, HoennSeek_EventScript_StoryReturn
	specialvar VAR_RESULT, HoennGardenDays
	switch VAR_RESULT
	case 0, HoennSeek_EventScript_GardenWife1
	case 1, HoennSeek_EventScript_GardenWife2
	msgbox HoennSeek_Text_GardenWife3, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_GardenWife1:
	msgbox HoennSeek_Text_GardenWife1, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_GardenWife2:
	msgbox HoennSeek_Text_GardenWife2, MSGBOX_DEFAULT
	return

@ ---------------------------------------------------------------- H6
@ LEIF and WILLA, FORTREE's newlyweds, sleep among their boxes on the grass. With
@ the bouquet (above) and the hidden orchard's fruit (the orchard's tree calls
@ TreehouseFruit), the house goes up on the long bridge beside them:
@ HoennSeek_EventScript_DrawTreehouse is generated (hoenn_fortree_treehouse.inc)
@ and FORTREE's OnLoad draws it from then on.
HoennSeek_EventScript_Newlyweds::
	lock
	faceplayer
	goto_if_unset FLAG_HOENN_TREEHOUSE_TOLD, HoennSeek_EventScript_NewlywedsAsk
	goto_if_unset FLAG_HOENN_TREEHOUSE_BOUQUET, HoennSeek_EventScript_NewlywedsNoBouquet
	goto_if_unset FLAG_HOENN_TREEHOUSE_FRUIT, HoennSeek_EventScript_NewlywedsNoFruit
	msgbox HoennSeek_Text_NewlywedsBoth, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HOENN_TREEHOUSE_BUILT
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_LEIF_OUTSIDE
	removeobject LOCALID_HOENN_WILLA_OUTSIDE
	removeobject LOCALID_HOENN_NEWLYWEDS_BOX
	playse SE_M_STRENGTH
	delay 30
	playse SE_M_STRENGTH
	delay 30
	playse SE_M_STRENGTH
	delay 45
	call HoennSeek_EventScript_DrawTreehouse
	special DrawWholeMapView
	fadescreenswapbuffers FADE_FROM_BLACK
	playfanfare MUS_LEVEL_UP
	message HoennSeek_Text_TreehouseUp
	waitfanfare
	waitmessage
	waitbuttonpress
	release
	end
HoennSeek_EventScript_NewlywedsAsk:
	msgbox HoennSeek_Text_NewlywedsAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_TREEHOUSE_TOLD
	release
	end
HoennSeek_EventScript_NewlywedsNoBouquet:
	goto_if_unset FLAG_HOENN_TREEHOUSE_FRUIT, HoennSeek_EventScript_NewlywedsNeither
	msgbox HoennSeek_Text_NewlywedsNoBouquet, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_NewlywedsNeither:
	msgbox HoennSeek_Text_NewlywedsNeither, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_NewlywedsNoFruit:
	msgbox HoennSeek_Text_NewlywedsNoFruit, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_NewlywedsBox::
	msgbox HoennSeek_Text_NewlywedsBox, MSGBOX_SIGN
	end

@ From FORTREE's OnLoad (data/maps/FortreeCity/scripts.inc).
HoennSeek_EventScript_FortreeOnLoad::
	call_if_set FLAG_HOENN_TREEHOUSE_BUILT, HoennSeek_EventScript_DrawTreehouse
	end

@ From the hidden orchard's tree, once TROPIUS has let you near it. Any time of day.
HoennSeek_EventScript_TreehouseFruit::
	goto_if_unset FLAG_HOENN_TREEHOUSE_TOLD, HoennSeek_EventScript_StoryReturn
	goto_if_set FLAG_HOENN_TREEHOUSE_FRUIT, HoennSeek_EventScript_StoryReturn
	msgbox HoennSeek_Text_TreehouseFruit, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message HoennSeek_Text_TreehouseGotFruit
	waitfanfare
	waitmessage
	waitbuttonpress
	setflag FLAG_HOENN_TREEHOUSE_FRUIT
	release
	end

@ Inside (FortreeCity_Treehouse_hoenn).
HoennSeek_EventScript_WillaHome::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_TREEHOUSE_WARMED, HoennSeek_EventScript_WillaHomeAfter
	checkitemspace ITEM_SHELL_BELL
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_WillaHome, MSGBOX_DEFAULT
	giveitem ITEM_SHELL_BELL
	setflag FLAG_HOENN_TREEHOUSE_WARMED
	msgbox HoennSeek_Text_WillaHomeBell, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_WillaHomeAfter:
	msgbox HoennSeek_Text_WillaHomeAfter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_LeifHome::
	msgbox HoennSeek_Text_LeifHome, MSGBOX_NPC
	end
HoennSeek_EventScript_TreehousePlants::
	msgbox HoennSeek_Text_TreehousePlants, MSGBOX_SIGN
	end

@ ---------------------------------------------------------------- H7
@ The FOSSIL MANIAC's lost skeleton. His tunnel's back door leads to the DESERT
@ UNDERPASS; he's heard something hollow behind three rockfalls on its lower path.
@ Called from his script in the tunnel (once the UNDERPASS is open).
HoennSeek_EventScript_SkeletonManiac::
	goto_if_unset FLAG_SYS_GAME_CLEAR, HoennSeek_EventScript_StoryReturn
	goto_if_unset FLAG_HOENN_SKELETON_TOLD, HoennSeek_EventScript_SkeletonAsk
	goto_if_unset FLAG_HOENN_SKELETON_FOUND, HoennSeek_EventScript_SkeletonRemind
	goto_if_unset FLAG_HOENN_SKELETON_FOSSIL, HoennSeek_EventScript_SkeletonReward
	goto_if_set FLAG_HOENN_SKELETON_OTHER, HoennSeek_EventScript_StoryReturn
	goto_if_set FLAG_HOENN_EXHIBIT_DONE, HoennSeek_EventScript_SkeletonOther
	msgbox HoennSeek_Text_SkeletonMuseum, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_SkeletonAsk:
	msgbox HoennSeek_Text_SkeletonAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_SKELETON_TOLD
	release
	end
HoennSeek_EventScript_SkeletonRemind:
	msgbox HoennSeek_Text_SkeletonRemind, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_SkeletonReward:
	checkitemspace ITEM_ROOT_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	message HoennSeek_Text_SkeletonReward
	waitmessage
	dynmultichoice 17, 6, TRUE, 2, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_SkeletonRoot, HoennSeek_Text_SkeletonClaw
	setvar VAR_0x8004, ITEM_ROOT_FOSSIL
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_SkeletonGive
	setvar VAR_0x8004, ITEM_CLAW_FOSSIL
HoennSeek_EventScript_SkeletonGive:
	special HoennFossilPicked
	giveitem VAR_0x8004
	setflag FLAG_HOENN_SKELETON_FOSSIL
	msgbox HoennSeek_Text_SkeletonMuseum, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_SkeletonOther:
	specialvar VAR_0x8004, HoennFossilOther
	checkitemspace VAR_0x8004
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_SkeletonOther, MSGBOX_DEFAULT
	giveitem VAR_0x8004
	setflag FLAG_HOENN_SKELETON_OTHER
	msgbox HoennSeek_Text_SkeletonOtherBye, MSGBOX_DEFAULT
	release
	end

@ His little brother, in the house up front, has his own view of it.
HoennSeek_EventScript_SkeletonBrother::
	goto_if_unset FLAG_RECEIVED_TM_DIG, HoennSeek_EventScript_StoryReturn
	goto_if_unset FLAG_SYS_GAME_CLEAR, HoennSeek_EventScript_StoryReturn
	goto_if_set FLAG_HOENN_SKELETON_FOUND, HoennSeek_EventScript_SkeletonBrotherAfter
	msgbox HoennSeek_Text_SkeletonBrother, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_SkeletonBrotherAfter:
	msgbox HoennSeek_Text_SkeletonBrotherAfter, MSGBOX_DEFAULT
	release
	end

@ From the UNDERPASS's OnTransition: the skeleton shows once he's asked, and the
@ three rockfalls (ordinary ROCK SMASH rocks) until you've been through.
HoennSeek_EventScript_SkeletonOnTransition::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	goto_if_unset FLAG_HOENN_SKELETON_TOLD, HoennSeek_EventScript_StoryReturn
	clearflag FLAG_TEMP_14
	goto_if_set FLAG_HOENN_SKELETON_FOUND, HoennSeek_EventScript_StoryReturn
	clearflag FLAG_TEMP_11
	clearflag FLAG_TEMP_12
	clearflag FLAG_TEMP_13
	return

HoennSeek_EventScript_Skeleton::
	lock
	goto_if_set FLAG_HOENN_SKELETON_FOUND, HoennSeek_EventScript_SkeletonAgain
	msgbox HoennSeek_Text_SkeletonFound, MSGBOX_DEFAULT
	giveitem ITEM_BLACK_AUGURITE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	setflag FLAG_HOENN_SKELETON_FOUND
	msgbox HoennSeek_Text_SkeletonTell, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_SkeletonAgain:
	msgbox HoennSeek_Text_SkeletonAgain, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- H8
@ The OCEANIC MUSEUM's new exhibit: the curator on 2F has the MANIAC's casts, and
@ wants something from the sea to go with them. It lies on the floor of ROUTE
@ 124's trench, and can only be made out at night.
HoennSeek_EventScript_Curator::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_EXHIBIT_DONE, HoennSeek_EventScript_CuratorAfter
	goto_if_set FLAG_HOENN_EXHIBIT_FOSSIL, HoennSeek_EventScript_CuratorReward
	goto_if_set FLAG_HOENN_EXHIBIT_TOLD, HoennSeek_EventScript_CuratorRemind
	goto_if_unset FLAG_HOENN_SKELETON_FOUND, HoennSeek_EventScript_CuratorEmpty
	msgbox HoennSeek_Text_CuratorAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_EXHIBIT_TOLD
	release
	end
HoennSeek_EventScript_CuratorEmpty:
	msgbox HoennSeek_Text_CuratorEmpty, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_CuratorRemind:
	msgbox HoennSeek_Text_CuratorRemind, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_CuratorReward:
	checkitemspace ITEM_STAR_PIECE, 2
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_CuratorThanks, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	clearflag FLAG_TEMP_11
	addobject LOCALID_HOENN_MUSEUM_EXHIBIT
	delay 40
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox HoennSeek_Text_CuratorReward, MSGBOX_DEFAULT
	giveitem ITEM_STAR_PIECE, 2
	setflag FLAG_HOENN_EXHIBIT_DONE
	msgbox HoennSeek_Text_CuratorAfter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_CuratorAfter:
	msgbox HoennSeek_Text_CuratorAfter, MSGBOX_DEFAULT
	release
	end

@ The MUSEUM 2F's OnTransition: the exhibit is on its table once it's done.
HoennSeek_EventScript_MuseumOnTransition::
	goto_if_set FLAG_HOENN_EXHIBIT_DONE, HoennSeek_EventScript_MuseumEnd
	setflag FLAG_TEMP_11
HoennSeek_EventScript_MuseumEnd:
	end

HoennSeek_EventScript_Exhibit::
	msgbox HoennSeek_Text_Exhibit, MSGBOX_SIGN
	end

HoennSeek_EventScript_SeaLily::
	lock
	msgbox HoennSeek_Text_SeaLily, MSGBOX_DEFAULT
	removeobject VAR_LAST_TALKED
	setflag FLAG_HOENN_EXHIBIT_FOSSIL
	playfanfare MUS_OBTAIN_ITEM
	message HoennSeek_Text_SeaLilyGot
	waitfanfare
	waitmessage
	waitbuttonpress
	release
	end

@ ---------------------------------------------------------------- H9
@ SCOTT's scouts. After WALLACE, SCOTT (always in his house at the BATTLE
@ FRONTIER) sends you to five scouts in five cities. Each has a battle with a
@ rule. Any order, no weekly wait, and losing only means trying again.
@ Called from SCOTT's script, after his first welcome.
HoennSeek_EventScript_ScottScouts::
	goto_if_unset FLAG_HOENN_STAMP_WALLACE, HoennSeek_EventScript_StoryReturn
	goto_if_unset FLAG_SCOTT_GIVES_BATTLE_POINTS, HoennSeek_EventScript_StoryReturn
	goto_if_set FLAG_HOENN_SCOUTS_DONE, HoennSeek_EventScript_StoryReturn
	goto_if_unset FLAG_HOENN_SCOUTS_TOLD, HoennSeek_EventScript_ScottAsk
	specialvar VAR_RESULT, HoennScoutsPassed
	goto_if_eq VAR_RESULT, HOENN_SCOUT_COUNT, HoennSeek_EventScript_ScottReward
	msgbox HoennSeek_Text_ScottSoFar, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_ScottWhere, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ScottAsk:
	msgbox HoennSeek_Text_ScottAsk, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_ScottWhere, MSGBOX_DEFAULT
	setflag FLAG_HOENN_SCOUTS_TOLD
	release
	end
HoennSeek_EventScript_ScottReward:
	checkitemspace ITEM_STAR_PIECE, 3
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_ScottReward, MSGBOX_DEFAULT
	giveitem ITEM_STAR_PIECE, 3
	setflag FLAG_HOENN_SCOUTS_DONE
	msgbox HoennSeek_Text_ScottAfter, MSGBOX_DEFAULT
	release
	end

@ In place of his small talk (BattleFrontier_ScottsHouse_EventScript_RandomComment_hns)
@ half the time once it's done.
HoennSeek_EventScript_ScottComment::
	goto_if_unset FLAG_HOENN_SCOUTS_DONE, HoennSeek_EventScript_StoryReturn
	random 2
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_StoryReturn
	msgbox HoennSeek_Text_ScottAfter, MSGBOX_DEFAULT
	release
	end

@ 1. RUSTBORO, ROSCO: one POKéMON against his two.
HoennSeek_EventScript_ScoutOne::
	setvar VAR_0x8004, HOENN_SCOUT_ONE
	lock
	faceplayer
	specialvar VAR_RESULT, HoennScoutIsPassed
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_ScoutOneAfter
	msgbox HoennSeek_Text_ScoutOneIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_ScoutLater
	msgbox HoennSeek_Text_ScoutOneChoose, MSGBOX_DEFAULT
	special ChoosePartyMon
	waitstate
	goto_if_ge VAR_0x8004, PARTY_NOTHING_CHOSEN, HoennSeek_EventScript_ScoutLater
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_EGG, HoennSeek_EventScript_ScoutOneEgg
	closemessage
	copyvar VAR_0x800A, VAR_0x8004
	special HoennScoutOnlyMon
	cleartrainerflag TRAINER_ANDRES_4
	trainerbattle_earlyrival TRAINER_ANDRES_4, RIVAL_BATTLE_HEAL_AFTER, HoennSeek_Text_ScoutOneDefeat, HoennSeek_Text_ScoutOneVictory
	copyvar VAR_0x8004, VAR_0x800A
	special HoennScoutOnlyMonDone
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, HoennSeek_EventScript_ScoutLost
	msgbox HoennSeek_Text_ScoutOneWon, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_SCOUT_ONE
	goto HoennSeek_EventScript_ScoutPassed
HoennSeek_EventScript_ScoutOneEgg:
	msgbox HoennSeek_Text_ScoutOneEgg, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ScoutOneAfter:
	msgbox HoennSeek_Text_ScoutOneAfter, MSGBOX_DEFAULT
	release
	end

@ 2. FALLARBOR, HALDEN: everybody at Lv 50.
HoennSeek_EventScript_ScoutFifty::
	setvar VAR_0x8004, HOENN_SCOUT_FIFTY
	lock
	faceplayer
	specialvar VAR_RESULT, HoennScoutIsPassed
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_ScoutFiftyAfter
	msgbox HoennSeek_Text_ScoutFiftyIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_ScoutLater
	closemessage
	special HoennScoutFifty
	cleartrainerflag TRAINER_BENJAMIN_4
	trainerbattle_earlyrival TRAINER_BENJAMIN_4, RIVAL_BATTLE_HEAL_AFTER, HoennSeek_Text_ScoutFiftyDefeat, HoennSeek_Text_ScoutFiftyVictory
	special HoennScoutFiftyDone
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, HoennSeek_EventScript_ScoutLost
	msgbox HoennSeek_Text_ScoutFiftyWon, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_SCOUT_FIFTY
	goto HoennSeek_EventScript_ScoutPassed
HoennSeek_EventScript_ScoutFiftyAfter:
	msgbox HoennSeek_Text_ScoutFiftyAfter, MSGBOX_DEFAULT
	release
	end

@ 3. LILYCOVE, ODETTA: only POKéMON met in HOENN.
HoennSeek_EventScript_ScoutLocal::
	setvar VAR_0x8004, HOENN_SCOUT_LOCAL
	lock
	faceplayer
	specialvar VAR_RESULT, HoennScoutIsPassed
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_ScoutLocalAfter
	msgbox HoennSeek_Text_ScoutLocalIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_ScoutLater
	specialvar VAR_RESULT, HoennScoutAllLocal
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ScoutLocalNo
	closemessage
	cleartrainerflag TRAINER_BERNIE_4
	trainerbattle_earlyrival TRAINER_BERNIE_4, RIVAL_BATTLE_HEAL_AFTER, HoennSeek_Text_ScoutLocalDefeat, HoennSeek_Text_ScoutLocalVictory
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, HoennSeek_EventScript_ScoutLost
	msgbox HoennSeek_Text_ScoutLocalWon, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_SCOUT_LOCAL
	goto HoennSeek_EventScript_ScoutPassed
HoennSeek_EventScript_ScoutLocalNo:
	msgbox HoennSeek_Text_ScoutLocalNo, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ScoutLocalAfter:
	msgbox HoennSeek_Text_ScoutLocalAfter, MSGBOX_DEFAULT
	release
	end

@ 4. MOSSDEEP, CASPIAN: win, and nobody on your side faints.
HoennSeek_EventScript_ScoutUnhurt::
	setvar VAR_0x8004, HOENN_SCOUT_UNHURT
	lock
	faceplayer
	specialvar VAR_RESULT, HoennScoutIsPassed
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_ScoutUnhurtAfter
	msgbox HoennSeek_Text_ScoutUnhurtIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_ScoutLater
	closemessage
	cleartrainerflag TRAINER_ANNA_AND_MEG_2
	trainerbattle_earlyrival TRAINER_ANNA_AND_MEG_2, RIVAL_BATTLE_HEAL_AFTER, HoennSeek_Text_ScoutUnhurtDefeat, HoennSeek_Text_ScoutUnhurtVictory
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, HoennSeek_EventScript_ScoutLost
	specialvar VAR_RESULT, HoennScoutNobodyFell
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ScoutUnhurtFell
	msgbox HoennSeek_Text_ScoutUnhurtWon, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_SCOUT_UNHURT
	goto HoennSeek_EventScript_ScoutPassed
HoennSeek_EventScript_ScoutUnhurtFell:
	special HealPlayerParty
	msgbox HoennSeek_Text_ScoutUnhurtFell, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ScoutUnhurtAfter:
	msgbox HoennSeek_Text_ScoutUnhurtAfter, MSGBOX_DEFAULT
	release
	end

@ 5. EVER GRANDE, TULLY and FREYA: a tag battle beside JULES, whom you've never
@ met. All three run this script.
HoennSeek_EventScript_ScoutPair::
	setvar VAR_0x8004, HOENN_SCOUT_PAIR
	lock
	faceplayer
	specialvar VAR_RESULT, HoennScoutIsPassed
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_ScoutPairAfter
	msgbox HoennSeek_Text_ScoutPairIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_ScoutLater
	msgbox HoennSeek_Text_ScoutPairChoose, MSGBOX_DEFAULT
	special SavePlayerParty
	fadescreen FADE_TO_BLACK
	special ChooseHalfPartyForBattle
	waitstate
	goto_if_ne VAR_RESULT, 0, HoennSeek_EventScript_ScoutPairBattle
	special LoadPlayerParty
	goto HoennSeek_EventScript_ScoutLater
HoennSeek_EventScript_ScoutPairBattle:
	cleartrainerflag TRAINER_ANNA_AND_MEG_3
	cleartrainerflag TRAINER_ANNA_AND_MEG_4
	multi_2_vs_2 TRAINER_ANNA_AND_MEG_3, HoennSeek_Text_ScoutTullyDefeat, TRAINER_ANNA_AND_MEG_4, HoennSeek_Text_ScoutFreyaDefeat, PARTNER_JULES
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, HoennSeek_EventScript_ScoutPairLost
	special HealPlayerParty
	msgbox HoennSeek_Text_ScoutPairWon, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_SCOUT_PAIR
	goto HoennSeek_EventScript_ScoutPassed
HoennSeek_EventScript_ScoutPairLost:
	special HealPlayerParty
	goto HoennSeek_EventScript_ScoutLost
HoennSeek_EventScript_ScoutPairAfter:
	msgbox HoennSeek_Text_ScoutPairAfter, MSGBOX_DEFAULT
	release
	end

@ Shared endings. VAR_0x8004 is the scout.
HoennSeek_EventScript_ScoutPassed:
	special HealPlayerParty @ as after a loss: under NUZLOCKE, one left fainted would be buried after the next battle
	specialvar VAR_RESULT, HoennScoutPass
	copyvar VAR_0x8005, VAR_RESULT
	playfanfare MUS_LEVEL_UP
	message HoennSeek_Text_ScoutPassed
	waitfanfare
	waitmessage
	waitbuttonpress
	goto_if_ne VAR_0x8005, HOENN_SCOUT_COUNT, HoennSeek_EventScript_ScoutEnd
	msgbox HoennSeek_Text_ScoutAll, MSGBOX_DEFAULT
HoennSeek_EventScript_ScoutEnd:
	release
	end
HoennSeek_EventScript_ScoutLater:
	msgbox HoennSeek_Text_ScoutLater, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ScoutLost:
	msgbox HoennSeek_Text_ScoutLost, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- Calls
@ From HoennSeek_EventScript_PhoneEventStories (HoennStoriesH1H9DueCall).
HoennSeek_EventScript_CallScott::
	setflag FLAG_HOENN_CALL_SCOTT_DONE
	setspeaker HoennSeek_Text_NameBrendan
	pokenavcall HoennSeek_Text_CallScott
	goto HoennSeek_EventScript_CallEnd
HoennSeek_EventScript_CallScoop::
	setflag FLAG_HOENN_CALL_SCOOP_DONE
	setspeaker HoennSeek_Text_NameMay
	pokenavcall HoennSeek_Text_CallScoop
	goto HoennSeek_EventScript_CallEnd

@ ================================================================= Texts
HoennSeek_Text_ScoopIntro:
	.string "GABBY: You again! TY, it's\n"
	.string "{PLAYER}! Keep rolling!\p"
	.string "Our producer says interviews are\n"
	.string "old news. He wants a real story,\l"
	.string "something nobody has ever filmed!\p"
	.string "You get around. You must have seen\n"
	.string "things out there…$"

HoennSeek_Text_ScoopNothingYet:
	.string "GABBY: If you ever find something\n"
	.string "amazing in HOENN, come and tell\l"
	.string "us first!$"

HoennSeek_Text_ScoopAgain:
	.string "GABBY: Our favorite scout! The\n"
	.string "last one had the whole newsroom\l"
	.string "glued to the screen.\p"
	.string "And you know what that means. They\n"
	.string "want another one!$"

HoennSeek_Text_ScoopSings:
	.string "GABBY: They want something that\n"
	.string "sings. Know anything like that?$"

HoennSeek_Text_ScoopLittle:
	.string "GABBY: They want something small,\n"
	.string "and cute, and a little bit silly.\l"
	.string "Any ideas?$"

HoennSeek_Text_ScoopHuge:
	.string "GABBY: They want something huge.\n"
	.string "So big it won't fit in the shot!\l"
	.string "Know anything?$"

HoennSeek_Text_ScoopNight:
	.string "GABBY: They want something that\n"
	.string "only happens after dark. What have\l"
	.string "you seen?$"

HoennSeek_Text_ScoopHidden:
	.string "GABBY: They want a place that\n"
	.string "isn't on any map. Do you know one?$"

HoennSeek_Text_ScoopWhereChorus:
	.string "GABBY: ALTARIA, singing on a cliff\n"
	.string "above METEOR FALLS? On\l"
	.string "SATURDAY mornings?$"

HoennSeek_Text_ScoopWhereChimes:
	.string "GABBY: Chimes that drift over MT.\n"
	.string "PYRE's summit at night, and\l"
	.string "they're alive?$"

HoennSeek_Text_ScoopWhereLanterns:
	.string "GABBY: Lanterns on MT. PYRE's\n"
	.string "summit, every MONDAY night?$"

HoennSeek_Text_ScoopWhereWailord:
	.string "GABBY: A lagoon off ROUTE 131\n"
	.string "where a WAILORD goes to rest?$"

HoennSeek_Text_ScoopWhereSkeleton:
	.string "GABBY: A giant skeleton in the\n"
	.string "wall of the DESERT UNDERPASS?$"

HoennSeek_Text_ScoopWherePond:
	.string "GABBY: A family of MUDKIP that\n"
	.string "practices in ROUTE 102's pond\l"
	.string "every morning?$"

HoennSeek_Text_ScoopWhereBagon:
	.string "GABBY: A BAGON deep in METEOR\n"
	.string "FALLS that jumps off a ledge every\l"
	.string "morning, trying to fly?$"

HoennSeek_Text_ScoopWhereOrchard:
	.string "GABBY: A hidden orchard off ROUTE\n"
	.string "119, best in the morning light?$"

HoennSeek_Text_ScoopGo:
	.string "That's it. That's our scoop! We'll\n"
	.string "run ahead and set up.\p"
	.string "TY, grab the big lens! Meet us\n"
	.string "there, {PLAYER}!$"

HoennSeek_Text_ScoopNotNow:
	.string "GABBY: No? Think about it. A good\n"
	.string "story keeps, but our\l"
	.string "producer doesn't.$"

HoennSeek_Text_ScoopReady:
	.string "GABBY: You made it! It's just like\n"
	.string "you said.\p"
	.string "TY has the shot lined up. Are you\n"
	.string "ready to go?$"

HoennSeek_Text_ScoopWait:
	.string "GABBY: Take your time. TY could\n"
	.string "use a sandwich anyway.$"

HoennSeek_Text_ScoopRolling:
	.string "GABBY: Here we go. Quiet, please!\n"
	.string "Three, two, one…$"

HoennSeek_Text_ScoopFilmChorus:
	.string "GABBY: This is GABBY, high above\n"
	.string "METEOR FALLS!\p"
	.string "Every SATURDAY, ALTARIA and SWABLU\n"
	.string "meet up here to sing the morning\l"
	.string "in. Until today, nobody had\l"
	.string "filmed them!$"

HoennSeek_Text_ScoopFilmChimes:
	.string "GABBY: This is GABBY, on MT. PYRE,\n"
	.string "in the dark.\p"
	.string "Hear that? Not wind chimes. That's\n"
	.string "a CHIMECHO, and it knows just one\l"
	.string "song. It sings it to anyone who\l"
	.string "climbs this far.$"

HoennSeek_Text_ScoopFilmLanterns:
	.string "GABBY: This is GABBY, on MT.\n"
	.string "PYRE's summit.\p"
	.string "Every MONDAY night, lanterns are\n"
	.string "lit here for the POKéMON who are\l"
	.string "gone. One small light each. Nobody\l"
	.string "up here is talking.$"

HoennSeek_Text_ScoopFilmWailord:
	.string "GABBY: This is GABBY, on an island\n"
	.string "no ferry goes to!\p"
	.string "The water behind me is as deep as\n"
	.string "a WAILORD is long. This is where\l"
	.string "the biggest POKéMON in HOENN comes\l"
	.string "to be left alone.$"

HoennSeek_Text_ScoopFilmSkeleton:
	.string "GABBY: This is GABBY, deep under\n"
	.string "ROUTE 111's desert!\p"
	.string "Down this tunnel, something lies\n"
	.string "in the wall that's longer than our\l"
	.string "van. It swam here when this desert\l"
	.string "was a sea.$"

HoennSeek_Text_ScoopFilmPond:
	.string "GABBY: Shh. This is GABBY, on\n"
	.string "ROUTE 102.\p"
	.string "Every morning, a SWAMPERT brings\n"
	.string "two MUDKIP to this pond for target\l"
	.string "practice. They miss a lot.\l"
	.string "It's wonderful.$"

HoennSeek_Text_ScoopFilmBagon:
	.string "GABBY: This is GABBY, at the\n"
	.string "bottom of METEOR FALLS.\p"
	.string "One little BAGON jumps off that\n"
	.string "ledge every morning. It wants to\l"
	.string "fly. It has never flown. It has\l"
	.string "never once skipped a day.$"

HoennSeek_Text_ScoopFilmOrchard:
	.string "GABBY: This is GABBY, somewhere\n"
	.string "off ROUTE 119. I promised not to\l"
	.string "say where!\p"
	.string "A wild TROPIUS keeps this orchard.\n"
	.string "Nobody planted it. It grew from\l"
	.string "the fruit it dropped.$"

HoennSeek_Text_ScoopCut:
	.string "TY: …And cut! Got it.\p"
	.string "GABBY: Did you see that? DID you\n"
	.string "see that?! Here, you earned this.$"

HoennSeek_Text_ScoopAirs:
	.string "GABBY: It's on every TV in HOENN\n"
	.string "this week. Come on, TY! We've got\l"
	.string "a deadline!$"

HoennSeek_Text_ScoopYouNext:
	.string "GABBY: You know, that's five\n"
	.string "stories you've brought us. The\l"
	.string "newsroom only asks one\l"
	.string "question now.\p"
	.string "Who's the kid who finds all this?\n"
	.string "Come and see us by the road!$"

HoennSeek_Text_TVScoop:
	.string "“This is GABBY & TY with this\n"
	.string "week's scoop!”$"

HoennSeek_Text_TVScoopChorus:
	.string "“ALTARIA! They sang on a cliff\n"
	.string "above METEOR FALLS on SATURDAY\l"
	.string "morning. Our phones haven't\l"
	.string "stopped ringing.”$"

HoennSeek_Text_TVScoopChimes:
	.string "“If you hear chimes on MT. PYRE at\n"
	.string "night, stand still and listen. A\l"
	.string "CHIMECHO is singing just for you.”$"

HoennSeek_Text_TVScoopLanterns:
	.string "“MONDAY's lanterns on MT. PYRE. A\n"
	.string "viewer wrote in to say she'll\l"
	.string "light one for her SKITTY\l"
	.string "next week.”$"

HoennSeek_Text_TVScoopWailord:
	.string "“The picture shows only water, and\n"
	.string "then the water blinks. Yes, that's\l"
	.string "a WAILORD's eye.”$"

HoennSeek_Text_TVScoopSkeleton:
	.string "“A skeleton as long as a bus,\n"
	.string "asleep in the rock under the\l"
	.string "desert. And they said there was\l"
	.string "nothing down there!”$"

HoennSeek_Text_TVScoopPond:
	.string "“MUDKIP hits the reed! It misses\n"
	.string "the next nine. The studio is\l"
	.string "cheering anyway.”$"

HoennSeek_Text_TVScoopBagon:
	.string "“It jumps. It falls. It shakes\n"
	.string "itself off and climbs back up.\l"
	.string "Same time tomorrow, BAGON!”$"

HoennSeek_Text_TVScoopOrchard:
	.string "“A TROPIUS's own orchard, heavy\n"
	.string "with fruit. No, we won't tell you\l"
	.string "where. Please stop calling.”$"

HoennSeek_Text_TVScoopInterview:
	.string "“And this week's scoop is\n"
	.string "a person!”\p"
	.string "“Everything we showed you, one\n"
	.string "TRAINER found first.\l"
	.string "Meet {PLAYER}!”$"

HoennSeek_Text_InterviewIntro:
	.string "GABBY: There you are! Five scoops,\n"
	.string "and our viewers only want to know\l"
	.string "one thing. Who IS this?\p"
	.string "So today, the story is you. Three\n"
	.string "questions. Ready?$"

HoennSeek_Text_InterviewLater:
	.string "GABBY: Camera-shy? You? Okay.\n"
	.string "We'll be around!$"

HoennSeek_Text_InterviewPlace:
	.string "GABBY: First question! What's your\n"
	.string "favorite place in HOENN?$"

HoennSeek_Text_InterviewLilycove:
	.string "LILYCOVE CITY$"

HoennSeek_Text_InterviewFortree:
	.string "FORTREE CITY$"

HoennSeek_Text_InterviewSea:
	.string "THE OPEN SEA$"

HoennSeek_Text_InterviewWho:
	.string "GABBY: Lovely! Now, who do you\n"
	.string "count on the most out there?$"

HoennSeek_Text_InterviewPartner:
	.string "MY PARTNER$"

HoennSeek_Text_InterviewRivals:
	.string "MY RIVALS$"

HoennSeek_Text_InterviewFamily:
	.string "MOM$"

HoennSeek_Text_InterviewNext:
	.string "GABBY: Aww! Last one. What's next\n"
	.string "for {PLAYER}?$"

HoennSeek_Text_InterviewBattle:
	.string "A HARDER BATTLE$"

HoennSeek_Text_InterviewRoad:
	.string "A NEW PLACE$"

HoennSeek_Text_InterviewNap:
	.string "A LONG NAP$"

HoennSeek_Text_InterviewThanks:
	.string "GABBY: Perfect. That's\n"
	.string "the headline!\p"
	.string "TY: …You were good.\p"
	.string "GABBY: He never says that to\n"
	.string "anyone! Here, this is from the\l"
	.string "whole newsroom.$"

HoennSeek_Text_InterviewBye:
	.string "GABBY: Don't be surprised if\n"
	.string "people know your face from now on.\l"
	.string "We still want our scoops, though!$"

HoennSeek_Text_SeedsAsk:
	.string "We're planning a display for the\n"
	.string "shop window: “HOENN in Bloom.”\p"
	.string "Six plants, each from a seed that\n"
	.string "only one place in HOENN has. I'm\l"
	.string "short of just… all six.\p"
	.string "You travel everywhere. Would you\n"
	.string "keep an eye out for them?$"

HoennSeek_Text_SeedsWhere:
	.string "One sprouts on ROUTE 119 on its\n"
	.string "rainy day, and one lies in ROUTE\l"
	.string "113's ash. One opens on MT. PYRE's\l"
	.string "slope at night.\p"
	.string "One blows down from FORTREE's\n"
	.string "treetops, and one grows in the\l"
	.string "SAFARI ZONE off ROUTE 121.\p"
	.string "The last is in the BERRY MASTER's\n"
	.string "pocket. He only gives it to people\l"
	.string "who have looked after his garden.$"

HoennSeek_Text_SeedsSoFar:
	.string "You've found {STR_VAR_1} of the six\n"
	.string "seeds for our window! Should I\l"
	.string "tell you again where they grow?$"

HoennSeek_Text_SeedsAll:
	.string "All six?! Wait, let me get\n"
	.string "the pots.\p"
	.string "The rain one goes by the door, the\n"
	.string "ash one in the sun, and the one\l"
	.string "from MT. PYRE behind the curtain…\p"
	.string "There. HOENN in Bloom. Look, the\n"
	.string "little one's opening already! This\l"
	.string "is for you.$"

HoennSeek_Text_SeedsAfter:
	.string "And they aren't just any flowers.\n"
	.string "They're BERRY plants, the\l"
	.string "rare kinds!\p"
	.string "I'll sell you the extras any time.$"

HoennSeek_Text_PetalBerries:
	.string "HOENN in Bloom is growing like\n"
	.string "mad! Would you like some of\l"
	.string "the BERRIES?$"

HoennSeek_Text_PetalBouquet:
	.string "Flowers for a new treehouse in\n"
	.string "FORTREE? Newlyweds! How lovely.\p"
	.string "Something that likes the wind up\n"
	.string "there… Blue, white, and a little\l"
	.string "bit of green.$"

HoennSeek_Text_PetalGotBouquet:
	.string "{PLAYER} received a BOUQUET!$"

HoennSeek_Text_PetalBouquetBye:
	.string "Tell them to keep it out of the\n"
	.string "noon sun. And give them our best!$"

HoennSeek_Text_SeedRain:
	.string "Something green stands up straight\n"
	.string "in the rain. It wasn't here when\l"
	.string "the ground was dry.$"

HoennSeek_Text_SeedAsh:
	.string "A tiny sprout pokes up through the\n"
	.string "ash. The ground around it is\l"
	.string "still warm.$"

HoennSeek_Text_SeedGrave:
	.string "A pale sprout has opened between\n"
	.string "the stones. It leans toward\l"
	.string "the moon.$"

HoennSeek_Text_SeedTreetop:
	.string "A winged seed has blown down from\n"
	.string "the treetops and taken root in\l"
	.string "the grass.$"

HoennSeek_Text_SeedSafari:
	.string "A striped sprout grows here, just\n"
	.string "out of reach of the\l"
	.string "grazing POKéMON.$"

HoennSeek_Text_SeedGot:
	.string "{PLAYER} picked up a rare seed!\n"
	.string "That makes {STR_VAR_1} of 6.$"

HoennSeek_Text_SeedLast:
	.string "That's all six! The PRETTY PETAL\n"
	.string "on ROUTE 104 will be happy.$"

HoennSeek_Text_GardenAsk:
	.string "Ah, a visitor! Forgive me for not\n"
	.string "getting up. Ow, ow! It's my back.\p"
	.string "I bent down for one little QUALOT\n"
	.string "BERRY and never came up again. And\l"
	.string "my poor patches out front are\l"
	.string "drying out!\p"
	.string "Would you look after them on three\n"
	.string "days? Plant what you like, and\l"
	.string "keep four of them growing in\l"
	.string "wet soil.\p"
	.string "A WAILMER PAIL does the job. The\n"
	.string "PRETTY PETAL on ROUTE 104 gives\l"
	.string "those away.$"

HoennSeek_Text_GardenDry:
	.string "I can see from the window:\n"
	.string "{STR_VAR_1} of my patches are growing\l"
	.string "in wet soil. I'd like\l"
	.string "four, please.$"

HoennSeek_Text_GardenTomorrow:
	.string "The patches look good today. Will\n"
	.string "you come again tomorrow? Ow!$"

HoennSeek_Text_GardenDay1:
	.string "Wet soil, straight stems. You have\n"
	.string "the hands for this!\p"
	.string "That's one day. Come again\n"
	.string "tomorrow, please. And don't tell\l"
	.string "my wife I was at the window.$"

HoennSeek_Text_GardenDay2:
	.string "Two days, and they look better\n"
	.string "than when I do it. Don't tell\l"
	.string "anyone I said that.\p"
	.string "Once more tomorrow, and I should\n"
	.string "be back on my feet.$"

HoennSeek_Text_GardenDay3:
	.string "Hah! Look at me! Standing!\p"
	.string "Three days you looked after them.\n"
	.string "My patches never had it so good.\l"
	.string "Here, one of each. Plant them!$"

HoennSeek_Text_GardenSeed:
	.string "And this. I've carried it in my\n"
	.string "pocket for years, waiting for\l"
	.string "somebody with patience.$"

HoennSeek_Text_GardenAfter:
	.string "Come by any day. From now on, the\n"
	.string "rare ones are for you, too.$"

HoennSeek_Text_GardenRare:
	.string "My favorite helper! I kept a rare\n"
	.string "one aside for you today.$"

HoennSeek_Text_GardenWife1:
	.string "He's supposed to lie still. I\n"
	.string "found him watering the curtains.$"

HoennSeek_Text_GardenWife2:
	.string "He's been shouting advice at the\n"
	.string "BERRIES through the window. The\l"
	.string "neighbors asked if he was\l"
	.string "all right.$"

HoennSeek_Text_GardenWife3:
	.string "He says he's all better. He said\n"
	.string "that yesterday too, from\l"
	.string "the floor.$"

HoennSeek_Text_NewlywedsAsk:
	.string "LEIF: We just got married! And\n"
	.string "FORTREE is giving us a treehouse.\p"
	.string "WILLA: Everybody is helping. The\n"
	.string "planks are cut, the ropes are up.\l"
	.string "We only sleep out here until\l"
	.string "it's done.\p"
	.string "LEIF: There's a custom. A new\n"
	.string "treehouse needs flowers for the\l"
	.string "door and fruit for the table, or\l"
	.string "the wind won't like it.\p"
	.string "WILLA: The PRETTY PETAL on ROUTE\n"
	.string "104 for the flowers. And the best\l"
	.string "fruit is a TROPIUS's own.\p"
	.string "LEIF: They say one keeps an\n"
	.string "orchard hidden in the trees off\l"
	.string "ROUTE 119. Would you help us?$"

HoennSeek_Text_NewlywedsNeither:
	.string "WILLA: Flowers from the PRETTY\n"
	.string "PETAL on ROUTE 104, and fruit from\l"
	.string "the TROPIUS's orchard off\l"
	.string "ROUTE 119.\p"
	.string "LEIF: The owls here are very loud.\n"
	.string "I'm just saying.$"

HoennSeek_Text_NewlywedsNoBouquet:
	.string "LEIF: That smells amazing! Now we\n"
	.string "only need the flowers.\p"
	.string "WILLA: The PRETTY PETAL is on\n"
	.string "ROUTE 104, by PETALBURG WOODS.$"

HoennSeek_Text_NewlywedsNoFruit:
	.string "WILLA: Oh, they're beautiful! Blue\n"
	.string "and white!\p"
	.string "LEIF: And the fruit? The TROPIUS's\n"
	.string "orchard is off ROUTE 119, where\l"
	.string "the trees look too thick to\l"
	.string "walk through.$"

HoennSeek_Text_NewlywedsBoth:
	.string "WILLA: Flowers and fruit!\n"
	.string "LEIF, look!\p"
	.string "LEIF: Everybody! Okay, one,\n"
	.string "two, pull!$"

HoennSeek_Text_TreehouseUp:
	.string "The whole town pulled on the\n"
	.string "ropes. The treehouse is up! LEIF\l"
	.string "and WILLA ran inside.$"

HoennSeek_Text_NewlywedsBox:
	.string "“LEIF & WILLA: KITCHEN. Fragile!\n"
	.string "(The other one says that, too.)”$"

HoennSeek_Text_TreehouseFruit:
	.string "The fruit hangs lower now. TROPIUS\n"
	.string "must have pulled down the branch\l"
	.string "for you.\p"
	.string "{PLAYER} filled a basket for\n"
	.string "FORTREE's newlyweds.$"

HoennSeek_Text_TreehouseGotFruit:
	.string "{PLAYER} received a BASKET\n"
	.string "OF FRUIT!$"

HoennSeek_Text_WillaHome:
	.string "WILLA: Welcome! You're our very\n"
	.string "first guest.\p"
	.string "The flowers are on both sides of\n"
	.string "the tree, and the fruit was gone\l"
	.string "in an hour. LEIF says sorry.\p"
	.string "This hung over my parents' door.\n"
	.string "It should be yours now.$"

HoennSeek_Text_WillaHomeBell:
	.string "WILLA: It rings softly when you do\n"
	.string "well. We can hear the wind just\l"
	.string "fine up here!$"

HoennSeek_Text_WillaHomeAfter:
	.string "WILLA: When it rains, you can hear\n"
	.string "the tree drink. Come up any time!$"

HoennSeek_Text_LeifHome:
	.string "LEIF: A table for two, a tree in\n"
	.string "the living room, and no owls.\l"
	.string "Okay, one owl.$"

HoennSeek_Text_TreehousePlants:
	.string "Blue and white flowers from the\n"
	.string "PRETTY PETAL. They sway a little\l"
	.string "with the house.$"

HoennSeek_Text_SkeletonAsk:
	.string "I'm the FOSSIL MANIAC… I'm not\n"
	.string "feeling dreamy today…\p"
	.string "I went down to the big cavern… I\n"
	.string "knocked on the wall of the lower\l"
	.string "path, and it sounded hollow…\p"
	.string "Something is in there… Something\n"
	.string "huge… But three rockfalls came\l"
	.string "down in front of it…\p"
	.string "My hands are shaking… Could you\n"
	.string "go? You'll need ROCK SMASH… Take\l"
	.string "my back door, up there…$"

HoennSeek_Text_SkeletonRemind:
	.string "The lower path of the DESERT\n"
	.string "UNDERPASS… Three rockfalls…\l"
	.string "ROCK SMASH…\p"
	.string "Please tell me what it is… No,\n"
	.string "don't tell me yet… No, do…$"

HoennSeek_Text_SkeletonFound:
	.string "The rubble is out of the way.\n"
	.string "There's a shape in the rock.\p"
	.string "Ribs, as tall as a door. A long\n"
	.string "neck. It goes on and on into the\l"
	.string "dark: a skeleton, bigger than any\l"
	.string "POKéMON here.\p"
	.string "A black, sharp stone has come\n"
	.string "loose beside it.$"

HoennSeek_Text_SkeletonTell:
	.string "The FOSSIL MANIAC should hear\n"
	.string "about this.$"

HoennSeek_Text_SkeletonAgain:
	.string "The skeleton lies in the rock as\n"
	.string "if it had just turned over in\l"
	.string "its sleep.$"

HoennSeek_Text_SkeletonReward:
	.string "Ribs as tall as a door…? A long\n"
	.string "neck…? Oh… Oh… I have to sit down…\p"
	.string "You didn't break it… You didn't\n"
	.string "even touch it… You're one of us…\p"
	.string "Please take one of my own…\n"
	.string "Which one?$"

HoennSeek_Text_SkeletonRoot:
	.string "ROOT FOSSIL$"

HoennSeek_Text_SkeletonClaw:
	.string "CLAW FOSSIL$"

HoennSeek_Text_SkeletonMuseum:
	.string "I'll make casts of it… The bones\n"
	.string "stay where they sleep…\p"
	.string "The OCEANIC MUSEUM in SLATEPORT\n"
	.string "should see them… Somebody on the\l"
	.string "second floor has a table ready…$"

HoennSeek_Text_SkeletonOther:
	.string "I went to SLATEPORT… I saw the\n"
	.string "exhibit… I stood there for\l"
	.string "four hours…\p"
	.string "You should have this one, too…\n"
	.string "They were always a pair…$"

HoennSeek_Text_SkeletonOtherBye:
	.string "Be good to it… Fossils are\n"
	.string "so wonderful…$"

HoennSeek_Text_SkeletonBrother:
	.string "My big brother hasn't slept… He\n"
	.string "says there's something giant in\l"
	.string "the cavern behind his tunnel…\p"
	.string "He knocks on walls now… He knocked\n"
	.string "on mine… You should talk to him,\l"
	.string "he's in the back…$"

HoennSeek_Text_SkeletonBrotherAfter:
	.string "My big brother talks about ribs in\n"
	.string "his sleep… But he sleeps…\p"
	.string "Thank you…$"

HoennSeek_Text_CuratorEmpty:
	.string "This table has been empty since\n"
	.string "spring. I want HOENN's oldest life\l"
	.string "on it, and nobody has found any!\p"
	.string "The only man who might is the\n"
	.string "FOSSIL MANIAC, on ROUTE 114. He\l"
	.string "never writes back.$"

HoennSeek_Text_CuratorAsk:
	.string "You're the one who found the\n"
	.string "skeleton! The FOSSIL MANIAC sent\l"
	.string "me his casts. I cried a little.\p"
	.string "It swam when the desert was a sea.\n"
	.string "But what was the sea like? I need\l"
	.string "one more piece, from the\l"
	.string "water itself.\p"
	.string "Divers say something glitters on\n"
	.string "the floor of ROUTE 124's trench.\l"
	.string "Only at night, when the light from\l"
	.string "above is gone.\p"
	.string "If you ever DIVE there after dark,\n"
	.string "would you look?$"

HoennSeek_Text_CuratorRemind:
	.string "The trench on ROUTE 124, at night.\n"
	.string "By day, the light from above\l"
	.string "hides it.$"

HoennSeek_Text_SeaLily:
	.string "A flat stone glitters in the dark.\n"
	.string "A sea lily is pressed into it,\l"
	.string "every petal still open.$"

HoennSeek_Text_SeaLilyGot:
	.string "{PLAYER} wrapped up the SEA\n"
	.string "LILY SLAB!$"

HoennSeek_Text_CuratorThanks:
	.string "Is that… A sea lily! Whole! Give\n"
	.string "me one minute. Don't look yet!$"

HoennSeek_Text_CuratorReward:
	.string "There. The swimmer and its garden,\n"
	.string "side by side again after all\l"
	.string "this time.\p"
	.string "The MUSEUM thanks you. And so\n"
	.string "do I.$"

HoennSeek_Text_CuratorAfter:
	.string "Children ask me if the sea lily is\n"
	.string "still alive. I tell them to\l"
	.string "look twice.\p"
	.string "It's on the table in front, next\n"
	.string "to the model ship.$"

HoennSeek_Text_Exhibit:
	.string "“WHEN THE DESERT WAS A SEA.” The\n"
	.string "cast of a rib from the DESERT\l"
	.string "UNDERPASS lies beside a sea lily\l"
	.string "from ROUTE 124.\p"
	.string "“Found by {PLAYER}.”$"

HoennSeek_Text_ScottAsk:
	.string "SCOTT: There you are! I saw the\n"
	.string "match with WALLACE. I've seen a\l"
	.string "lot of TRAINERS hit hard.\p"
	.string "What I want to know is how you\n"
	.string "think. So I've sent out five\l"
	.string "scouts, and every one has a battle\l"
	.string "with a rule.\p"
	.string "Any order you like. And if you\n"
	.string "lose, you just try again. I'm not\l"
	.string "a monster!$"

HoennSeek_Text_ScottWhere:
	.string "SCOTT: ROSCO is in RUSTBORO,\n"
	.string "HALDEN in FALLARBOR, and ODETTA\l"
	.string "in LILYCOVE.\p"
	.string "CASPIAN is in MOSSDEEP. And in\n"
	.string "EVER GRANDE, look for three people\l"
	.string "who don't seem to know each other.$"

HoennSeek_Text_ScottSoFar:
	.string "SCOTT: {STR_VAR_1} of my five scouts\n"
	.string "have called me about you. I like\l"
	.string "what I'm hearing!$"

HoennSeek_Text_ScottReward:
	.string "SCOTT: All five! Do you know how\n"
	.string "often that happens? ODETTA hung up\l"
	.string "on me, she was so excited.\p"
	.string "One alone. A fair fight. The\n"
	.string "friends you made here. Nobody left\l"
	.string "behind. And a stranger\l"
	.string "you trusted.\p"
	.string "That isn't strength. That's\n"
	.string "judgment! I went looking for a\l"
	.string "TRAINER, and I found one.$"

HoennSeek_Text_ScottAfter:
	.string "SCOTT: You're the one I tell\n"
	.string "everyone about! They think I'm\l"
	.string "making you up.$"

HoennSeek_Text_ScoutOneIntro:
	.string "SCOTT's scout? That's me, ROSCO.\n"
	.string "Here's my rule: you get\l"
	.string "one POKéMON.\p"
	.string "I get two. Life isn't fair, and I\n"
	.string "want to see what you do about it.\l"
	.string "Shall we?$"

HoennSeek_Text_ScoutOneChoose:
	.string "ROSCO: Just one! Choose well. I'll\n"
	.string "patch it up before we start.$"

HoennSeek_Text_ScoutOneEgg:
	.string "ROSCO: That's an EGG. Brave,\n"
	.string "but no.$"

HoennSeek_Text_ScoutOneDefeat:
	.string "One was enough!$"

HoennSeek_Text_ScoutOneVictory:
	.string "One is a lonely number!$"

HoennSeek_Text_ScoutOneWon:
	.string "ROSCO: You didn't pick your\n"
	.string "strongest. You picked the right\l"
	.string "one. That's what I'll tell him!$"

HoennSeek_Text_ScoutOneAfter:
	.string "ROSCO: SCOTT asked me who you\n"
	.string "chose. I said, “Ask {PLAYER}.”$"

HoennSeek_Text_ScoutFiftyIntro:
	.string "HALDEN is the name. I scout for\n"
	.string "SCOTT. My rule is the\l"
	.string "FRONTIER's oldest.\p"
	.string "Everybody battles at Lv 50. You,\n"
	.string "me, all of us. I'll see to your\l"
	.string "POKéMON first. Shall we?$"

HoennSeek_Text_ScoutFiftyDefeat:
	.string "Fair and square!$"

HoennSeek_Text_ScoutFiftyVictory:
	.string "Levels hide a lot, don't they?$"

HoennSeek_Text_ScoutFiftyWon:
	.string "HALDEN: Take away the levels, and\n"
	.string "what's left is the TRAINER. There\l"
	.string "was plenty left!$"

HoennSeek_Text_ScoutFiftyAfter:
	.string "HALDEN: Lv 50 is my favorite\n"
	.string "number. It's where the\l"
	.string "talking starts.$"

HoennSeek_Text_ScoutLocalIntro:
	.string "I'm ODETTA, SCOTT's scout. You\n"
	.string "came from far away. So, did you\l"
	.string "make friends here?\p"
	.string "I'll only battle POKéMON you met\n"
	.string "in HOENN. All of them, please.\l"
	.string "Shall we?$"

HoennSeek_Text_ScoutLocalNo:
	.string "ODETTA: {STR_VAR_1} didn't meet you\n"
	.string "in HOENN. A lovely POKéMON! But\l"
	.string "not today.$"

HoennSeek_Text_ScoutLocalDefeat:
	.string "HOENN is proud of you!$"

HoennSeek_Text_ScoutLocalVictory:
	.string "You two still need time!$"

HoennSeek_Text_ScoutLocalWon:
	.string "ODETTA: They fight for you as if\n"
	.string "they'd known you forever. I'm\l"
	.string "calling SCOTT right now!$"

HoennSeek_Text_ScoutLocalAfter:
	.string "ODETTA: Every POKéMON I love, I\n"
	.string "met within a day's walk of here.$"

HoennSeek_Text_ScoutUnhurtIntro:
	.string "CASPIAN, one of SCOTT's. I don't\n"
	.string "care how fast you win. I care\l"
	.string "who's standing at the end.\p"
	.string "If even one of your POKéMON\n"
	.string "faints, it doesn't count.\l"
	.string "Shall we?$"

HoennSeek_Text_ScoutUnhurtDefeat:
	.string "And still they stand.$"

HoennSeek_Text_ScoutUnhurtVictory:
	.string "The tide takes everyone.$"

HoennSeek_Text_ScoutUnhurtWon:
	.string "CASPIAN: Nobody fell. You watch\n"
	.string "them more than you watch me. Good.$"

HoennSeek_Text_ScoutUnhurtFell:
	.string "CASPIAN: You won. But one of yours\n"
	.string "is lying down. Rest them, and\l"
	.string "come back.$"

HoennSeek_Text_ScoutUnhurtAfter:
	.string "CASPIAN: The sea here is calm\n"
	.string "today. You can always tell who\l"
	.string "looks twice.$"

HoennSeek_Text_ScoutPairIntro:
	.string "TULLY: We're two of SCOTT's\n"
	.string "scouts. And that's JULES. We found\l"
	.string "him by the POKéMON CENTER.\p"
	.string "JULES: Um. Hi. I don't know what's\n"
	.string "going on.\p"
	.string "FREYA: You two against us two.\n"
	.string "You've never met. That's the rule!\l"
	.string "Shall we?$"

HoennSeek_Text_ScoutPairChoose:
	.string "JULES: I'll do my best! Which ones\n"
	.string "are you bringing?$"

HoennSeek_Text_ScoutTullyDefeat:
	.string "They're a team already!$"

HoennSeek_Text_ScoutFreyaDefeat:
	.string "Beaten by strangers!$"

HoennSeek_Text_ScoutPairWon:
	.string "JULES: We won? We WON!\p"
	.string "FREYA: You covered for him twice.\n"
	.string "He never noticed, but I did.\p"
	.string "TULLY: SCOTT will love this one.$"

HoennSeek_Text_ScoutPairAfter:
	.string "JULES: I came here to see the\n"
	.string "waterfall! Now I have\l"
	.string "three friends.$"

HoennSeek_Text_ScoutPassed:
	.string "That's {STR_VAR_1} of SCOTT's five\n"
	.string "scouts who'd put in a word\l"
	.string "for {PLAYER}!$"

HoennSeek_Text_ScoutAll:
	.string "All five are happy. SCOTT will be\n"
	.string "waiting at the BATTLE FRONTIER!$"

HoennSeek_Text_ScoutLater:
	.string "Whenever you're ready. I'm not\n"
	.string "going anywhere.$"

HoennSeek_Text_ScoutLost:
	.string "Don't look so sad! There's no\n"
	.string "limit on tries. Your POKéMON are\l"
	.string "all rested up again.$"

HoennSeek_Text_CallScott:
	.string "Hey, {PLAYER}! It's BRENDAN.\p"
	.string "My dad got a call from a man named\n"
	.string "SCOTT. He runs the\l"
	.string "BATTLE FRONTIER.\p"
	.string "He saw you beat WALLACE, and he's\n"
	.string "asking everyone what you're like!\l"
	.string "I said you're terrible at\l"
	.string "giving up.\p"
	.string "He's at his house there. Go and\n"
	.string "see him before he calls again. He\l"
	.string "talks a LOT.$"

HoennSeek_Text_CallScoop:
	.string "{PLAYER}, it's MAY! I ran into\n"
	.string "GABBY and TY.\p"
	.string "You know, the TV crew that stands\n"
	.string "around on ROUTES 111, 118 and 120.\p"
	.string "They're sick of interviews. They\n"
	.string "want to film something nobody has\l"
	.string "ever seen, and I thought of you\l"
	.string "right away!\p"
	.string "If you've beaten them once, go and\n"
	.string "tell them what you've found. You\l"
	.string "might end up on TV!$"

HoennSeek_Text_TVScoopSoon:
	.string "“Coming soon from GABBY & TY:\n"
	.string "the {STR_VAR_1}!”\p"
	.string "“They're on location, waiting for\n"
	.string "the right moment. Or for the\l"
	.string "right TRAINER.”$"
