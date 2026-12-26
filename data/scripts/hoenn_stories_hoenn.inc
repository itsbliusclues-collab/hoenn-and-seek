@ Hoenn & Seek 2.3: the Hoenn stories (H1-H68; Brock, Dec 11; the plan is
@ hoenn-docs/2.3-stories/hoenn.md). Each story is a small chain of scenes told
@ through the SEEKER'S JOURNAL (data/hoenn/journal.json). People are put where
@ the story says by HoennUpdateStoriesHoenn (src/hoenn_stories_hoenn.c) on
@ every map load; flags and vars are under the "Hoenn stories" marker in
@ include/constants/hoenn_events_2_3.h. Shared helpers (HoennSeek_EventScript_
@ StoryBagFull, HoennSeek_EventScript_StoryMon) are in hoenn_stories_kanto.inc.

@ ================================================================= Line H-1
@ LITTLEROOT and PETALBURG WOODS: H24 BIRCH's lost pages, H25 the twins' race,
@ H26 MAY's mother's recipe, H28 the DEVON researcher, H29 the SHROOMISH ring.

@ ---------------------------------------------------------------- H24
@ H24 BIRCH's lost pages: a ZIGZAGOON chased BIRCH up a tree again, and his
@ notebook blew all over ROUTES 101-103. Six pages (bg events, any order: each
@ one only works once he's asked, FLAG_HOENN_PAGE_1 + n); the journal lists the
@ spots still to search. All six back: MACHO BRACE.

@ BIRCH's lab script calls this after the JOURNAL line: returns unless the
@ story has something to say (then it ends the talk itself).
HoennSeek_EventScript_BirchPages::
	goto_if_unset FLAG_HOENN_RECEIVED_MUDKIP, HoennSeek_EventScript_BirchPagesReturn
	goto_if_set FLAG_HOENN_PAGES_DONE, HoennSeek_EventScript_BirchPagesReturn
	goto_if_unset FLAG_HOENN_PAGES_TOLD, HoennSeek_EventScript_BirchPagesAsk
	specialvar VAR_RESULT, HoennPagesFound
	goto_if_eq VAR_RESULT, HOENN_PAGES_COUNT, HoennSeek_EventScript_BirchPagesAll
	buffernumberstring STR_VAR_1, VAR_RESULT
	msgbox HoennSeek_Text_BirchPagesSoFar, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_BirchPagesAsk:
	msgbox HoennSeek_Text_BirchPagesAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_PAGES_TOLD
	release
	end
HoennSeek_EventScript_BirchPagesAll:
	checkitemspace ITEM_MACHO_BRACE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_BirchPagesAll, MSGBOX_DEFAULT
	giveitem ITEM_MACHO_BRACE
	setflag FLAG_HOENN_PAGES_DONE
	msgbox HoennSeek_Text_BirchPagesAfter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_BirchPagesReturn:
	return

@ The six pages. Each sets VAR_0x8004 to its number (0-5) and reads its note.
HoennSeek_EventScript_Page1::
	setvar VAR_0x8004, 0
	goto HoennSeek_EventScript_Page
HoennSeek_EventScript_Page2::
	setvar VAR_0x8004, 1
	goto HoennSeek_EventScript_Page
HoennSeek_EventScript_Page3::
	setvar VAR_0x8004, 2
	goto HoennSeek_EventScript_Page
HoennSeek_EventScript_Page4::
	setvar VAR_0x8004, 3
	goto HoennSeek_EventScript_Page
HoennSeek_EventScript_Page5::
	setvar VAR_0x8004, 4
	goto HoennSeek_EventScript_Page
HoennSeek_EventScript_Page6::
	setvar VAR_0x8004, 5
	goto HoennSeek_EventScript_Page

@ Nothing to see until BIRCH has asked, or once this page is picked up.
HoennSeek_EventScript_Page:
	goto_if_unset FLAG_HOENN_PAGES_TOLD, HoennSeek_EventScript_PageNone
	goto_if_set FLAG_HOENN_PAGES_DONE, HoennSeek_EventScript_PageNone
	lockall
	switch VAR_0x8004
	case 0, HoennSeek_EventScript_PageTake1
	case 1, HoennSeek_EventScript_PageTake2
	case 2, HoennSeek_EventScript_PageTake3
	case 3, HoennSeek_EventScript_PageTake4
	case 4, HoennSeek_EventScript_PageTake5
	case 5, HoennSeek_EventScript_PageTake6
	releaseall
	end
HoennSeek_EventScript_PageTake1:
	goto_if_set FLAG_HOENN_PAGE_1, HoennSeek_EventScript_PageGone
	setflag FLAG_HOENN_PAGE_1
	msgbox HoennSeek_Text_Page1, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_PageCount
HoennSeek_EventScript_PageTake2:
	goto_if_set FLAG_HOENN_PAGE_1 + 1, HoennSeek_EventScript_PageGone
	setflag FLAG_HOENN_PAGE_1 + 1
	msgbox HoennSeek_Text_Page2, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_PageCount
HoennSeek_EventScript_PageTake3:
	goto_if_set FLAG_HOENN_PAGE_1 + 2, HoennSeek_EventScript_PageGone
	setflag FLAG_HOENN_PAGE_1 + 2
	msgbox HoennSeek_Text_Page3, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_PageCount
HoennSeek_EventScript_PageTake4:
	goto_if_set FLAG_HOENN_PAGE_1 + 3, HoennSeek_EventScript_PageGone
	setflag FLAG_HOENN_PAGE_1 + 3
	msgbox HoennSeek_Text_Page4, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_PageCount
HoennSeek_EventScript_PageTake5:
	goto_if_set FLAG_HOENN_PAGE_1 + 4, HoennSeek_EventScript_PageGone
	setflag FLAG_HOENN_PAGE_1 + 4
	msgbox HoennSeek_Text_Page5, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_PageCount
HoennSeek_EventScript_PageTake6:
	goto_if_set FLAG_HOENN_PAGE_1 + 5, HoennSeek_EventScript_PageGone
	setflag FLAG_HOENN_PAGE_1 + 5
	msgbox HoennSeek_Text_Page6, MSGBOX_DEFAULT
HoennSeek_EventScript_PageCount:
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	specialvar VAR_RESULT, HoennPagesFound
	buffernumberstring STR_VAR_1, VAR_RESULT
	goto_if_eq VAR_RESULT, HOENN_PAGES_COUNT, HoennSeek_EventScript_PageLast
	msgbox HoennSeek_Text_PageCount, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_PageLast:
	msgbox HoennSeek_Text_PageLast, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_PageGone:
	releaseall
HoennSeek_EventScript_PageNone:
	end

HoennSeek_Text_BirchPagesAsk:
	.string "BIRCH: Oh, good timing! You won't\n"
	.string "believe what happened…\p"
	.string "A ZIGZAGOON chased me up a tree\n"
	.string "again. Same tree, same ZIGZAGOON.\p"
	.string "And while I was up there, the wind\n"
	.string "took my field notebook apart!\p"
	.string "Six pages, scattered all over\n"
	.string "ROUTES 101, 102 and 103.\p"
	.string "If you spot any while you're out,\n"
	.string "could you bring them back? They're\l"
	.string "years of notes!$"

HoennSeek_Text_BirchPagesSoFar:
	.string "BIRCH: {STR_VAR_1} of my six pages\n"
	.string "so far! The rest are still out on\l"
	.string "ROUTES 101 to 103 somewhere.$"

HoennSeek_Text_BirchPagesAll:
	.string "BIRCH: All six pages! Even the one\n"
	.string "about the WURMPLE. Especially that\l"
	.string "one, actually.\p"
	.string "Here. NORMAN's trainees use these\n"
	.string "for training. I use it as a\l"
	.string "paperweight, which is why the pages\l"
	.string "blew away in the first place.$"

HoennSeek_Text_BirchPagesAfter:
	.string "BIRCH: A MACHO BRACE makes a\n"
	.string "POKéMON grow stronger from every\l"
	.string "battle, but slows it down.\p"
	.string "Now if you'll excuse me, I'm going\n"
	.string "to staple these together.$"

HoennSeek_Text_Page1:
	.string "A page from BIRCH's notebook is\n"
	.string "snagged on the rocks!\p"
	.string "“POOCHYENA: bites at anything that\n"
	.string "moves. Including notebooks.”$"

HoennSeek_Text_Page2:
	.string "A page from BIRCH's notebook is\n"
	.string "caught in the trees!\p"
	.string "“ZIGZAGOON: never walks straight.\n"
	.string "Will chase a running professor.\l"
	.string "Do not run.”$"

HoennSeek_Text_Page3:
	.string "A page from BIRCH's notebook is\n"
	.string "tucked against the rocks!\p"
	.string "“SEEDOT: hangs from branches and\n"
	.string "pretends to be an acorn. Very\l"
	.string "convincing. I sat on one.”$"

HoennSeek_Text_Page4:
	.string "A page from BIRCH's notebook is\n"
	.string "stuck in the reeds by the pond!\p"
	.string "“LOTAD: floats with its leaf up\n"
	.string "when it rains. Ask the MUDKIP\l"
	.string "family, they know first.”$"

HoennSeek_Text_Page5:
	.string "A page from BIRCH's notebook is\n"
	.string "lying in the grass!\p"
	.string "“WURMPLE: two can look the same\n"
	.string "and evolve differently. Nobody\l"
	.string "knows why. I will find out.”$"

HoennSeek_Text_Page6:
	.string "A page from BIRCH's notebook is\n"
	.string "pinned under a rock!\p"
	.string "“ZIGZAGOON (again): it was the same\n"
	.string "one. I am sure of it now.”$"

HoennSeek_Text_PageCount:
	.string "{PLAYER} picked up the page.\n"
	.string "That's {STR_VAR_1} of BIRCH's six.$"

HoennSeek_Text_PageLast:
	.string "{PLAYER} picked up the page.\n"
	.string "That's all six! Back to BIRCH.$"

@ ---------------------------------------------------------------- H25
@ H25 The twins' race: every morning the twins MIA and PIA race their WINGULL
@ along ROUTE 103's west shore and argue about who won. Judge three mornings (one a
@ morning, FLAG_HOENN_DAILY_TWINS); they never agree, whatever you say. On the
@ third they race you instead: a double (TRAINER_MADELINE_2). SOFT SAND.
@ They're out mornings only (FLAG_HOENN_HIDE_TWINS_RACE) until the double.
HoennSeek_EventScript_TwinsRace::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_DAILY_TWINS, HoennSeek_EventScript_TwinsTomorrow
	goto_if_set FLAG_HOENN_TWINS_JUDGED_2, HoennSeek_EventScript_TwinsChallenge
	goto_if_set FLAG_HOENN_TWINS_JUDGED_1, HoennSeek_EventScript_TwinsAgain
	msgbox HoennSeek_Text_TwinsIntro, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_TwinsRun
HoennSeek_EventScript_TwinsAgain:
	msgbox HoennSeek_Text_TwinsAgain, MSGBOX_DEFAULT
HoennSeek_EventScript_TwinsRun:
	closemessage
	specialvar VAR_0x8005, HoennTwinsRaceWinner
	call HoennSeek_EventScript_TwinsFly
	msgbox HoennSeek_Text_TwinsWhoWon, MSGBOX_DEFAULT
	dynmultichoice 18, 6, TRUE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_TwinsMia, HoennSeek_Text_TwinsPia, HoennSeek_Text_TwinsTie
	switch VAR_RESULT
	case 0, HoennSeek_EventScript_TwinsSaidMia
	case 1, HoennSeek_EventScript_TwinsSaidPia
	msgbox HoennSeek_Text_TwinsSaidTie, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_TwinsJudged
HoennSeek_EventScript_TwinsSaidMia:
	msgbox HoennSeek_Text_TwinsSaidMia, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_TwinsJudged
HoennSeek_EventScript_TwinsSaidPia:
	msgbox HoennSeek_Text_TwinsSaidPia, MSGBOX_DEFAULT
HoennSeek_EventScript_TwinsJudged:
	setflag FLAG_HOENN_DAILY_TWINS
	goto_if_set FLAG_HOENN_TWINS_JUDGED_1, HoennSeek_EventScript_TwinsJudged2
	setflag FLAG_HOENN_TWINS_JUDGED_1
	msgbox HoennSeek_Text_TwinsComeBack, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_TwinsJudged2:
	setflag FLAG_HOENN_TWINS_JUDGED_2
	msgbox HoennSeek_Text_TwinsComeBack, MSGBOX_DEFAULT
	release
	end

@ The third morning: no race between them. They race you.
HoennSeek_EventScript_TwinsChallenge:
	msgbox HoennSeek_Text_TwinsChallenge, MSGBOX_DEFAULT
	special HasEnoughMonsForTrainerDouble
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, HoennSeek_EventScript_TwinsNeedTwo
	checkitemspace ITEM_SOFT_SAND
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	trainerbattle_no_intro TRAINER_MADELINE_2, HoennSeek_Text_TwinsDefeat
	msgbox HoennSeek_Text_TwinsAfterBattle, MSGBOX_DEFAULT
	giveitem ITEM_SOFT_SAND
	setflag FLAG_HOENN_TWINS_DONE
	setflag FLAG_HOENN_DAILY_TWINS
	msgbox HoennSeek_Text_TwinsBye, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_TWIN_MIA
	removeobject LOCALID_HOENN_TWIN_PIA
	removeobject LOCALID_HOENN_TWINS_WINGULL_1
	removeobject LOCALID_HOENN_TWINS_WINGULL_2
	setflag FLAG_HOENN_HIDE_TWINS_RACE
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end
HoennSeek_EventScript_TwinsNeedTwo:
	msgbox HoennSeek_Text_TwinsNeedTwo, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_TwinsTomorrow:
	msgbox HoennSeek_Text_TwinsTomorrow, MSGBOX_DEFAULT
	release
	end

@ The race: both WINGULL fly five tiles along the beach and back. VAR_0x8005
@ from HoennTwinsRaceWinner: 0 MIA's (left) is faster, 1 PIA's, 2 a dead heat.
HoennSeek_EventScript_TwinsFly:
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	waitmoncry
	switch VAR_0x8005
	case 0, HoennSeek_EventScript_TwinsFlyMia
	case 1, HoennSeek_EventScript_TwinsFlyPia
	applymovement LOCALID_HOENN_TWINS_WINGULL_1, HoennSeek_Movement_WingullRaceFast
	applymovement LOCALID_HOENN_TWINS_WINGULL_2, HoennSeek_Movement_WingullRaceFast
	goto HoennSeek_EventScript_TwinsLanded
HoennSeek_EventScript_TwinsFlyMia:
	applymovement LOCALID_HOENN_TWINS_WINGULL_1, HoennSeek_Movement_WingullRaceFast
	applymovement LOCALID_HOENN_TWINS_WINGULL_2, HoennSeek_Movement_WingullRaceSlow
	goto HoennSeek_EventScript_TwinsLanded
HoennSeek_EventScript_TwinsFlyPia:
	applymovement LOCALID_HOENN_TWINS_WINGULL_1, HoennSeek_Movement_WingullRaceSlow
	applymovement LOCALID_HOENN_TWINS_WINGULL_2, HoennSeek_Movement_WingullRaceFast
HoennSeek_EventScript_TwinsLanded:
	waitmovement 0
	applymovement LOCALID_HOENN_TWINS_WINGULL_1, HoennSeek_Movement_WingullRaceBack
	applymovement LOCALID_HOENN_TWINS_WINGULL_2, HoennSeek_Movement_WingullRaceBack
	waitmovement 0
	return

HoennSeek_Movement_WingullRaceFast:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	face_left
	step_end

HoennSeek_Movement_WingullRaceSlow:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_right
	walk_right
	face_left
	step_end

HoennSeek_Movement_WingullRaceBack:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	face_right
	step_end

HoennSeek_Text_TwinsIntro:
	.string "MIA: Our WINGULL race every\n"
	.string "morning, to the rock and back.\p"
	.string "PIA: And mine always wins.\p"
	.string "MIA: It does NOT.\p"
	.string "PIA: You! You can be the judge.\n"
	.string "Watch closely. Ready…\l"
	.string "set… GO!$"

HoennSeek_Text_TwinsAgain:
	.string "MIA: The judge is back!\p"
	.string "PIA: Watch properly this time.\n"
	.string "Ready… set… GO!$"

HoennSeek_Text_TwinsWhoWon:
	.string "MIA and PIA: So? Who won?$"

HoennSeek_Text_TwinsMia:
	.string "MIA's WINGULL$"

HoennSeek_Text_TwinsPia:
	.string "PIA's WINGULL$"

HoennSeek_Text_TwinsTie:
	.string "A dead heat$"

HoennSeek_Text_TwinsSaidMia:
	.string "MIA: See? I told you!\p"
	.string "PIA: The judge was looking at the\n"
	.string "wrong bird. That doesn't count.$"

HoennSeek_Text_TwinsSaidPia:
	.string "PIA: Ha! Thank you, judge.\p"
	.string "MIA: The judge needs glasses. That\n"
	.string "doesn't count.$"

HoennSeek_Text_TwinsSaidTie:
	.string "MIA and PIA: A tie?!\p"
	.string "MIA: There's no such thing as\n"
	.string "a tie.\p"
	.string "PIA: For once, she's right.$"

HoennSeek_Text_TwinsComeBack:
	.string "MIA: Come back tomorrow morning\n"
	.string "and judge again!\p"
	.string "PIA: A better judge, hopefully.$"

HoennSeek_Text_TwinsChallenge:
	.string "MIA: We've decided something.\p"
	.string "PIA: No more judges.\p"
	.string "MIA: Judges never agree with us.\p"
	.string "PIA: So we're racing YOU.\p"
	.string "MIA and PIA: Both of us, both of\n"
	.string "our birds. Ready… set…$"

HoennSeek_Text_TwinsNeedTwo:
	.string "PIA: Wait, you need two POKéMON\n"
	.string "that can battle. Two against two!$"

HoennSeek_Text_TwinsDefeat:
	.string "MIA: We lost…\n"
	.string "PIA: …together, at least.$"

HoennSeek_Text_TwinsAfterBattle:
	.string "MIA: You win. Fair and square.\p"
	.string "PIA: Even I can't argue with that.\p"
	.string "MIA: Here, this is from our beach.\p"
	.string "PIA: It's the best sand. MY idea.\p"
	.string "MIA: MY idea.$"

HoennSeek_Text_TwinsBye:
	.string "MIA: We're going home to train.\p"
	.string "PIA: As a team. For once.$"

HoennSeek_Text_TwinsTomorrow:
	.string "MIA: Our birds are tired out.\p"
	.string "PIA: Come back tomorrow morning!$"

@ ---------------------------------------------------------------- H26
@ H26 MAY's mother's recipe: she's making POKéBLOCKS for when MAY comes home
@ and needs three berries LITTLEROOT doesn't grow: a PECHA (ROUTE 102), a
@ CHERI and a LEPPA (ROUTE 103). She takes one of each from the BAG. Reward:
@ five POKéBLOCKS (a POKéBLOCK CASE first, if you don't have one).

@ Her script calls this first: returns unless the recipe has something to say.
HoennSeek_EventScript_MaysMomRecipe::
	goto_if_set FLAG_HOENN_RECIPE_DONE, HoennSeek_EventScript_MaysMomRecipeReturn
	goto_if_set FLAG_HOENN_RECIPE_TOLD, HoennSeek_EventScript_MaysMomRecipeCheck
	msgbox HoennSeek_Text_RecipeAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_RECIPE_TOLD
	release
	end
HoennSeek_EventScript_MaysMomRecipeCheck:
	checkitem ITEM_PECHA_BERRY
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_MaysMomRecipeMissing
	checkitem ITEM_CHERI_BERRY
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_MaysMomRecipeMissing
	checkitem ITEM_LEPPA_BERRY
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_MaysMomRecipeMissing
	msgbox HoennSeek_Text_RecipeGive, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_MaysMomRecipeLater
	removeitem ITEM_PECHA_BERRY
	removeitem ITEM_CHERI_BERRY
	removeitem ITEM_LEPPA_BERRY
	msgbox HoennSeek_Text_RecipeBlend, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	playse SE_M_ATTRACT
	waitse
	fadescreenswapbuffers FADE_FROM_BLACK
	checkitem ITEM_POKEBLOCK_CASE
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_MaysMomRecipeBlocks
	msgbox HoennSeek_Text_RecipeCase, MSGBOX_DEFAULT
	giveitem ITEM_POKEBLOCK_CASE
HoennSeek_EventScript_MaysMomRecipeBlocks:
	special HoennGiveRecipePokeblocks
	playfanfare MUS_OBTAIN_ITEM
	msgbox HoennSeek_Text_RecipeBlocks, MSGBOX_DEFAULT
	waitfanfare
	setflag FLAG_HOENN_RECIPE_DONE
	msgbox HoennSeek_Text_RecipeAfter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_MaysMomRecipeMissing:
	msgbox HoennSeek_Text_RecipeMissing, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_MaysMomRecipeLater:
	msgbox HoennSeek_Text_RecipeLater, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_MaysMomRecipeReturn:
	return

HoennSeek_Text_RecipeAsk:
	.string "Oh, perfect timing! I'm trying to\n"
	.string "make POKéBLOCKS for when MAY gets\l"
	.string "home. She loves the pink ones.\p"
	.string "But my recipe needs a PECHA, a\n"
	.string "CHERI and a LEPPA BERRY, and none\l"
	.string "of them grow here in LITTLEROOT.\p"
	.string "ROUTE 102 has PECHA trees, and\n"
	.string "ROUTE 103 has the other two.\p"
	.string "If you find one of each, would you\n"
	.string "bring them by?$"

HoennSeek_Text_RecipeMissing:
	.string "It's one PECHA, one CHERI and one\n"
	.string "LEPPA BERRY. ROUTE 102 for the\l"
	.string "PECHA, ROUTE 103 for the others.$"

HoennSeek_Text_RecipeGive:
	.string "Oh! You found all three!\n"
	.string "May I have them?$"

HoennSeek_Text_RecipeLater:
	.string "That's all right. They're yours,\n"
	.string "after all.$"

HoennSeek_Text_RecipeBlend:
	.string "Wonderful! Now, a little of this,\n"
	.string "a little of that, and then the\l"
	.string "secret ingredient…$"

HoennSeek_Text_RecipeCase:
	.string "Oh, you don't have anywhere to\n"
	.string "keep them! Take MAY's old case.\l"
	.string "She's got a new one.$"

HoennSeek_Text_RecipeBlocks:
	.string "{PLAYER} got five POKéBLOCKS!$"

HoennSeek_Text_RecipeAfter:
	.string "I made plenty, so those are yours.\n"
	.string "I'll tell MAY who found the\l"
	.string "berries next time she calls!$"

@ ---------------------------------------------------------------- H28
@ H28 The DEVON researcher, lost again: the DEVON man from years ago is back in
@ PETALBURG WOODS studying SLAKOTH and can't find his way out. Talk to him and
@ he follows you (off the map: FLAG_HOENN_RESEARCHER_FOLLOWING); the trigger
@ by the woods' north exit adds him back beside you. QUICK CLAW.
HoennSeek_EventScript_LostResearcher::
	lock
	faceplayer
	msgbox HoennSeek_Text_ResearcherLost, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_ResearcherStay
	msgbox HoennSeek_Text_ResearcherFollow, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HOENN_RESEARCHER_FOLLOWING
	@ Polish playthrough (Dec 14): he used to blink out where he stood. NPC
	@ followers are off in this save layout, so he falls in behind you
	@ under a short fade, and is back beside you at the north exit.
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_LOST_RESEARCHER
	setflag FLAG_HOENN_HIDE_RESEARCHER
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end
HoennSeek_EventScript_ResearcherStay:
	msgbox HoennSeek_Text_ResearcherStay, MSGBOX_DEFAULT
	release
	end

@ The tiles just south of the north exit (coord events, VAR_TEMP_0 0): if he's
@ following, he catches up (from two tiles behind you) and thanks you. Leave
@ the woods any other way and he's lost again (HoennUpdateStoriesHoenn).
HoennSeek_EventScript_ResearcherExit::
	goto_if_unset FLAG_HOENN_RESEARCHER_FOLLOWING, HoennSeek_EventScript_ResearcherExitNone
	lockall
	@ He's been behind you all along, out of sight. The dark covers his arrival.
	fadescreenswapbuffers FADE_TO_BLACK
	getplayerxy VAR_0x8004, VAR_0x8005
	addvar VAR_0x8005, 2
	setobjectxyperm LOCALID_HOENN_RESEARCHER_EXIT, VAR_0x8004, VAR_0x8005
	clearflag FLAG_HOENN_HIDE_RESEARCHER_EXIT
	addobject LOCALID_HOENN_RESEARCHER_EXIT
	fadescreenswapbuffers FADE_FROM_BLACK
	applymovement LOCALID_HOENN_RESEARCHER_EXIT, HoennSeek_Movement_ResearcherCatchUp
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	checkitemspace ITEM_QUICK_CLAW
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ResearcherExitFull
	msgbox HoennSeek_Text_ResearcherOut, MSGBOX_DEFAULT
	giveitem ITEM_QUICK_CLAW
	clearflag FLAG_HOENN_RESEARCHER_FOLLOWING
	setflag FLAG_HOENN_RESEARCHER_DONE
	msgbox HoennSeek_Text_ResearcherBye, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_RESEARCHER_EXIT
	setflag FLAG_HOENN_HIDE_RESEARCHER_EXIT
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end
@ Bag full: he waits at the exit, and the next step there tries again.
HoennSeek_EventScript_ResearcherExitFull:
	msgbox HoennSeek_Text_StoryBagFull, MSGBOX_DEFAULT
	removeobject LOCALID_HOENN_RESEARCHER_EXIT
	setflag FLAG_HOENN_HIDE_RESEARCHER_EXIT
	releaseall
	end
HoennSeek_EventScript_ResearcherExitNone:
	end

HoennSeek_Movement_ResearcherCatchUp:
	walk_up
	face_up
	step_end

HoennSeek_Text_ResearcherLost:
	.string "Oh! A person! Thank goodness.\p"
	.string "I'm from DEVON. I came back to\n"
	.string "these woods to study SLAKOTH.\p"
	.string "They hardly move, so it's very easy\n"
	.string "work. Then I looked up, and every\l"
	.string "tree looked the same.\p"
	.string "The last time I was in here, a\n"
	.string "young TRAINER saved me from some\l"
	.string "ruffians. Now I can't even find\l"
	.string "the way out on my own…\p"
	.string "Could you lead me to the north\n"
	.string "exit? I'll stay right behind you.$"

HoennSeek_Text_ResearcherFollow:
	.string "Thank you! Lead the way.\n"
	.string "The north exit, toward RUSTBORO!$"

HoennSeek_Text_ResearcherStay:
	.string "Oh… I'll wait here, then.\n"
	.string "The SLAKOTH don't mind.$"

HoennSeek_Text_ResearcherOut:
	.string "We made it! Daylight!\p"
	.string "You've got a good sense of\n"
	.string "direction. Better than mine,\l"
	.string "anyway. Please, take this.\p"
	.string "It's a prototype from DEVON's\n"
	.string "lab. It helps a POKéMON move\l"
	.string "first, sometimes.$"

HoennSeek_Text_ResearcherBye:
	.string "I'll write up my SLAKOTH notes at\n"
	.string "the office. Indoors. Where every\l"
	.string "wall has a sign on it.$"

@ ---------------------------------------------------------------- H29
@ H29 The SHROOMISH ring: on ROUTE 104's rain days three SHROOMISH stand in a
@ ring (open to the south) in PETALBURG WOODS' east clearing, turning this way
@ and that. Step into the middle while two face in (HoennShroomishFacingIn) and they
@ bounce away, leaving a BIG MUSHROOM (a BALM MUSHROOM one time in four). Once
@ a rain day (FLAG_HOENN_DAILY_SHROOMISH). The middle tile is a coord event.
HoennSeek_EventScript_ShroomishRing::
	goto_if_set FLAG_HOENN_HIDE_SHROOMISH_RING, HoennSeek_EventScript_ShroomishNone
	lockall
	specialvar VAR_RESULT, HoennShroomishFacingIn
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ShroomishTurned
	playmoncry SPECIES_SHROOMISH, CRY_MODE_NORMAL
	waitmoncry
	msgbox HoennSeek_Text_ShroomishDance, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_SHROOMISH_N, HoennSeek_Movement_ShroomishBounceUp
	applymovement LOCALID_HOENN_SHROOMISH_E, HoennSeek_Movement_ShroomishBounceRight
	applymovement LOCALID_HOENN_SHROOMISH_W, HoennSeek_Movement_ShroomishBounceLeft
	waitmovement 0
	setvar VAR_0x8004, LOCALID_HOENN_SHROOMISH_N
	setvar VAR_0x8005, HOENN_LEAVE_RUN
	call HoennSeek_EventScript_LeaveStart
	setvar VAR_0x8004, LOCALID_HOENN_SHROOMISH_E
	setvar VAR_0x8005, HOENN_LEAVE_RUN
	call HoennSeek_EventScript_LeaveStart
	setvar VAR_0x8004, LOCALID_HOENN_SHROOMISH_W
	setvar VAR_0x8005, HOENN_LEAVE_RUN
	call HoennSeek_EventScript_LeaveStart
	waitmovement LOCALID_HOENN_SHROOMISH_N
	waitmovement LOCALID_HOENN_SHROOMISH_E
	waitmovement LOCALID_HOENN_SHROOMISH_W
	removeobject LOCALID_HOENN_SHROOMISH_N
	removeobject LOCALID_HOENN_SHROOMISH_E
	removeobject LOCALID_HOENN_SHROOMISH_W
	setflag FLAG_HOENN_HIDE_SHROOMISH_RING
	setflag FLAG_HOENN_DAILY_SHROOMISH
	setflag FLAG_HOENN_SHROOMISH_FOUND
	random 4
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_ShroomishBalm
	msgbox HoennSeek_Text_ShroomishLeft, MSGBOX_DEFAULT
	finditem ITEM_BIG_MUSHROOM
	releaseall
	end
HoennSeek_EventScript_ShroomishBalm:
	msgbox HoennSeek_Text_ShroomishLeft, MSGBOX_DEFAULT
	finditem ITEM_BALM_MUSHROOM
	releaseall
	end
HoennSeek_EventScript_ShroomishTurned:
	msgbox HoennSeek_Text_ShroomishTurned, MSGBOX_DEFAULT
	releaseall
HoennSeek_EventScript_ShroomishNone:
	end

@ Talking to one of them.
HoennSeek_EventScript_RingShroomish::
	lock
	playmoncry SPECIES_SHROOMISH, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_RingShroomish, MSGBOX_DEFAULT
	waitmoncry
	release
	end

HoennSeek_Movement_ShroomishBounceUp:
	jump_in_place_up
	jump_up
	step_end
HoennSeek_Movement_ShroomishBounceRight:
	jump_in_place_right
	jump_right
	step_end
HoennSeek_Movement_ShroomishBounceLeft:
	jump_in_place_left
	jump_left
	step_end

HoennSeek_Text_ShroomishDance:
	.string "The SHROOMISH all turned to face\n"
	.string "{PLAYER}, and started to bounce!$"

HoennSeek_Text_ShroomishLeft:
	.string "They bounced off into the trees.\n"
	.string "Something was left in the middle\l"
	.string "of the ring…$"

HoennSeek_Text_ShroomishTurned:
	.string "Most of the SHROOMISH were looking\n"
	.string "the other way…\p"
	.string "Step out and try again when they\n"
	.string "face the middle.$"

HoennSeek_Text_RingShroomish:
	.string "Shroo! It's busy standing in its\n"
	.string "ring in the rain.$"

@ ================================================================= Line H-2
@ PETALBURG, RUSTBORO, ROUTE 116 and VERDANTURF: H27 the GYM trainer who
@ wanted to breed, H30 the lost DEVON courier, H31 the class that wouldn't
@ listen, H32 WANDA's tunnel.

@ ---------------------------------------------------------------- H27
@ H27 The GYM trainer who wanted to breed: RANDALL (NORMAN's speed room) wants
@ to quit and breed Pokémon, and is scared to tell NORMAN. Show NORMAN a
@ Pokémon of yours at max friendship (your lead, GetLeadMonFriendshipScore 6)
@ and NORMAN lets him go; RANDALL opens a shop in PETALBURG's house 1 that
@ sells all six POWER items. HoennUpdateStoriesHoenn moves him.

@ RANDALL's GYM script calls this after his battle: returns unless NORMAN's
@ been beaten (then it ends the talk itself).
HoennSeek_EventScript_RandallBreeder::
	goto_if_unset FLAG_HOENN_STAMP_GYM_5, HoennSeek_EventScript_RandallReturn
	goto_if_set FLAG_HOENN_BREEDER_BLESSED, HoennSeek_EventScript_RandallReturn
	lock
	faceplayer
	goto_if_set FLAG_HOENN_BREEDER_NORMAN_NEED, HoennSeek_EventScript_RandallNeed
	goto_if_set FLAG_HOENN_BREEDER_TOLD, HoennSeek_EventScript_RandallWaiting
	msgbox HoennSeek_Text_RandallConfides, MSGBOX_DEFAULT
	setflag FLAG_HOENN_BREEDER_TOLD
	release
	end
HoennSeek_EventScript_RandallWaiting:
	msgbox HoennSeek_Text_RandallWaiting, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_RandallNeed:
	msgbox HoennSeek_Text_RandallNeed, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_RandallReturn:
	return

@ NORMAN's script calls this after his BADGE gate (he's already locked and
@ facing you): returns unless RANDALL has asked you.
HoennSeek_EventScript_NormanBreeder::
	goto_if_unset FLAG_HOENN_BREEDER_TOLD, HoennSeek_EventScript_RandallReturn
	goto_if_set FLAG_HOENN_BREEDER_BLESSED, HoennSeek_EventScript_RandallReturn
	goto_if_unset FLAG_HOENN_STAMP_GYM_5, HoennSeek_EventScript_RandallReturn
	msgbox HoennSeek_Text_NormanBreederAsk, MSGBOX_DEFAULT
	specialvar VAR_RESULT, GetLeadMonFriendshipScore
	goto_if_eq VAR_RESULT, FRIENDSHIP_MAX, HoennSeek_EventScript_NormanBlesses
	setflag FLAG_HOENN_BREEDER_NORMAN_NEED
	msgbox HoennSeek_Text_NormanNotYet, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_NormanBlesses:
	msgbox HoennSeek_Text_NormanBlesses, MSGBOX_DEFAULT
	setflag FLAG_HOENN_BREEDER_BLESSED
	clearflag FLAG_HOENN_BREEDER_NORMAN_NEED
	closemessage
	setvar VAR_0x8004, LOCALID_HOENN_GYM_RANDALL
	setvar VAR_0x8005, HOENN_LEAVE_WALK
	call HoennSeek_EventScript_LeaveOffScreen
	setflag FLAG_HOENN_HIDE_RANDALL_GYM
	clearflag FLAG_HOENN_HIDE_RANDALL_SHOP
	release
	end

@ His shop in PETALBURG's house 1.
HoennSeek_EventScript_RandallShop::
	lock
	faceplayer
	msgbox HoennSeek_Text_RandallShop, MSGBOX_DEFAULT
	message gText_HowMayIServeYou
	waitmessage
	pokemart HoennSeek_RandallShop_Items
	msgbox HoennSeek_Text_RandallShopBye, MSGBOX_DEFAULT
	release
	end

	.align 2
HoennSeek_RandallShop_Items:
	.2byte ITEM_POWER_WEIGHT
	.2byte ITEM_POWER_BRACER
	.2byte ITEM_POWER_BELT
	.2byte ITEM_POWER_LENS
	.2byte ITEM_POWER_BAND
	.2byte ITEM_POWER_ANKLET
	pokemartlistend

HoennSeek_Text_RandallConfides:
	.string "Can I tell you something? Keep it\n"
	.string "down, NORMAN might hear…\p"
	.string "I don't want to battle anymore.\n"
	.string "I want to breed POKéMON.\p"
	.string "Raising them from EGGS, finding\n"
	.string "out what each one is good at…\l"
	.string "That's what I love.\p"
	.string "But NORMAN took me in. How do I\n"
	.string "tell him I'm quitting?\p"
	.string "He'd listen to you. Show him a\n"
	.string "POKéMON that trusts you all the\l"
	.string "way, and tell him about me.\p"
	.string "Then he'll know raising POKéMON\n"
	.string "well is a TRAINER's work too.$"

HoennSeek_Text_RandallWaiting:
	.string "Have you talked to NORMAN yet?\p"
	.string "Lead with a POKéMON that loves\n"
	.string "you completely. Please!$"

HoennSeek_Text_RandallNeed:
	.string "NORMAN wasn't convinced…\p"
	.string "It has to be a POKéMON that\n"
	.string "trusts you all the way. Lead with\l"
	.string "one like that and try again!$"

HoennSeek_Text_NormanBreederAsk:
	.string "NORMAN: RANDALL wants to breed\n"
	.string "POKéMON? And he sent you to\l"
	.string "tell me?\p"
	.string "Hm. Then show me your partner.$"

HoennSeek_Text_NormanNotYet:
	.string "That POKéMON still holds back a\n"
	.string "little with you.\p"
	.string "If raising POKéMON is the work\n"
	.string "he wants, show me what that work\l"
	.string "looks like. Come back when your\l"
	.string "partner trusts you completely.$"

HoennSeek_Text_NormanBlesses:
	.string "NORMAN: …That POKéMON would follow\n"
	.string "you anywhere. I can see it.\p"
	.string "Tell RANDALL to come see me\n"
	.string "himself. He's free to go.\p"
	.string "A good TRAINER knows when he's\n"
	.string "found something better to do.$"

HoennSeek_Text_RandallShop:
	.string "RANDALL: {PLAYER}! NORMAN shook my\n"
	.string "hand and wished me luck!\p"
	.string "I'm a breeder now. These help a\n"
	.string "POKéMON grow the way you want.$"

HoennSeek_Text_RandallShopBye:
	.string "Raise them well!$"

@ ---------------------------------------------------------------- H30
@ H30 The lost DEVON courier: an homage to Emerald's opening. A DEVON courier on
@ ROUTE 116 dropped a package in the tall grass at the route's west end, and the
@ ZIGZAGOON that scared him sits by it (both out only once he's asked). Bring it
@ back: 2 STAR PIECES and a SCOPE LENS, then he goes back to RUSTBORO
@ (removeobject sets his flag).
HoennSeek_EventScript_Courier::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_COURIER_PACKAGE, HoennSeek_EventScript_CourierThanks
	goto_if_set FLAG_HOENN_COURIER_TOLD, HoennSeek_EventScript_CourierWaiting
	msgbox HoennSeek_Text_CourierLost, MSGBOX_DEFAULT
	setflag FLAG_HOENN_COURIER_TOLD
	clearflag FLAG_HOENN_HIDE_COURIER_BOX @ far off screen: they appear as you walk up
	release
	end
HoennSeek_EventScript_CourierWaiting:
	msgbox HoennSeek_Text_CourierWaiting, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_CourierThanks:
	checkitemspace ITEM_STAR_PIECE, 2
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	checkitemspace ITEM_SCOPE_LENS
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_CourierThanks, MSGBOX_DEFAULT
	giveitem ITEM_STAR_PIECE, 2
	msgbox HoennSeek_Text_CourierPrototype, MSGBOX_DEFAULT
	giveitem ITEM_SCOPE_LENS
	setflag FLAG_HOENN_COURIER_DONE
	msgbox HoennSeek_Text_CourierBye, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_COURIER
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

@ The box and the ZIGZAGOON that guards it, side by side in the west grass. Either
@ one starts this: it cries, zigzags off to the east, and you take the box.
HoennSeek_EventScript_CourierZigzagoon::
	lockall
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_CourierZigzagoonCry, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_CourierZigzagoonSits, MSGBOX_DEFAULT
	closemessage
	@ Objects walk through the player, so it goes round one standing east of it.
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_eq VAR_0x8004, 10, HoennSeek_EventScript_CourierZigzagoonGoesRound
	applymovement LOCALID_HOENN_COURIER_ZIGZAGOON, HoennSeek_Movement_CourierZigzagoonRuns
	goto HoennSeek_EventScript_CourierTakeBox
HoennSeek_EventScript_CourierZigzagoonGoesRound:
	applymovement LOCALID_HOENN_COURIER_ZIGZAGOON, HoennSeek_Movement_CourierZigzagoonGoesRound
HoennSeek_EventScript_CourierTakeBox:
	waitmovement 0
	removeobject LOCALID_HOENN_COURIER_ZIGZAGOON
	playfanfare MUS_OBTAIN_ITEM
	message HoennSeek_Text_CourierFound
	waitfanfare
	waitmessage
	waitbuttonpress
	closemessage
	removeobject LOCALID_HOENN_COURIER_BOX
	setflag FLAG_HOENN_COURIER_PACKAGE
	releaseall
	end

@ Both start at (9,14) and join at (11,15). Trees fill (14-15,14-15), so the way
@ east is along row 16.
HoennSeek_Movement_CourierZigzagoonRuns:
	jump_in_place_left
	walk_fast_right
	walk_fast_down
	walk_fast_right
	walk_fast_up
	walk_fast_right
	walk_fast_down
	walk_fast_right
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end
HoennSeek_Movement_CourierZigzagoonGoesRound:
	jump_in_place_right
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_right
	walk_fast_down
	walk_fast_right
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

HoennSeek_Text_CourierZigzagoonCry:
	.string "Zig? Zigza!$"

HoennSeek_Text_CourierZigzagoonSits:
	.string "ZIGZAGOON is guarding a box with\n"
	.string "the DEVON logo. It looks proud of\l"
	.string "its find.$"

HoennSeek_Text_CourierLost:
	.string "Oh no, oh no, oh no…\p"
	.string "I'm a DEVON courier. I was taking\n"
	.string "a package to the TUNNELER's house\l"
	.string "and a ZIGZAGOON jumped out at me.\p"
	.string "I ran all the way here, and now\n"
	.string "the package is gone!\p"
	.string "It must be in the tall grass at\n"
	.string "the west end, near RUSTBORO.\p"
	.string "Could you look? I'm not going\n"
	.string "back in that grass!$"

HoennSeek_Text_CourierWaiting:
	.string "The tall grass at the west end of\n"
	.string "the route, near RUSTBORO… It's a\l"
	.string "box with the DEVON logo on it.$"

HoennSeek_Text_CourierFound:
	.string "{PLAYER} found a box with the\n"
	.string "DEVON logo in the grass!$"

HoennSeek_Text_CourierThanks:
	.string "My package! You found it!\p"
	.string "It's a prototype TM case. If I'd\n"
	.string "lost it, MR. STONE would have\l"
	.string "sent me to sort mail forever.\p"
	.string "Please, take these for\n"
	.string "your trouble.$"

HoennSeek_Text_CourierPrototype:
	.string "And this was in the box too. A\n"
	.string "spare from the lab. Don't tell\l"
	.string "anyone it came from me!$"

HoennSeek_Text_CourierBye:
	.string "Funny… Years ago, a kid got some\n"
	.string "stolen DEVON GOODS back on this\l"
	.string "same route. Maybe it's you\l"
	.string "TRAINERS who keep DEVON running.$"

@ ---------------------------------------------------------------- H31
@ H31 The class that wouldn't listen: from the anime's "Gonna Rule the School!".
@ On TUESDAY mornings after her BADGE, ROXANNE teaches at RUSTBORO's TRAINER'S
@ SCHOOL (her GYM object is hidden meanwhile, HoennUpdateStoriesHoenn). A
@ show-off student thinks battles are type charts. Battle him leading a
@ Pokémon his ROCK/GROUND team should beat (HoennLeadWeakToStudent) and win
@ anyway: an EXPERT BELT. TRAINER_NICOLAS_2 (progress ladder).
HoennSeek_EventScript_ClassRoxanne::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_CLASS_DONE, HoennSeek_EventScript_ClassRoxanneDone
	msgbox HoennSeek_Text_ClassRoxanne, MSGBOX_DEFAULT
	setflag FLAG_HOENN_CLASS_TOLD
	specialvar VAR_RESULT, HoennLeadWeakToStudent
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_ClassRoxanneGo
	msgbox HoennSeek_Text_ClassRoxanneLead, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ClassRoxanneGo:
	msgbox HoennSeek_Text_ClassRoxanneGo, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ClassRoxanneDone:
	msgbox HoennSeek_Text_ClassRoxanneBye, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_ClassStudent::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_CLASS_DONE, HoennSeek_EventScript_ClassStudentHumbled
	goto_if_unset FLAG_HOENN_CLASS_TOLD, HoennSeek_EventScript_ClassStudentBrag
	specialvar VAR_RESULT, HoennLeadWeakToStudent
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ClassStudentScoff
	checkitemspace ITEM_EXPERT_BELT
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_ClassStudentChallenge, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_NICOLAS_2
	trainerbattle_no_intro TRAINER_NICOLAS_2, HoennSeek_Text_ClassStudentDefeat
	msgbox HoennSeek_Text_ClassStudentAfter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_CLASS_ROXANNE, Common_Movement_FaceDown
	waitmovement 0
	msgbox HoennSeek_Text_ClassRoxanneThanks, MSGBOX_DEFAULT
	giveitem ITEM_EXPERT_BELT
	setflag FLAG_HOENN_CLASS_DONE
	msgbox HoennSeek_Text_ClassRoxanneBye, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ClassStudentHumbled:
	msgbox HoennSeek_Text_ClassStudentHumbled, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ClassStudentBrag:
	msgbox HoennSeek_Text_ClassStudentBrag, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ClassStudentScoff:
	msgbox HoennSeek_Text_ClassStudentScoff, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_ClassRoxanne:
	.string "ROXANNE: Oh, {PLAYER}! Welcome to\n"
	.string "my TUESDAY class.\p"
	.string "One of my students has learned\n"
	.string "the type chart by heart… and now\l"
	.string "he thinks that's all a battle is.\p"
	.string "He uses ROCK and GROUND types.\n"
	.string "Would you battle him with a\l"
	.string "POKéMON his chart says will lose?\p"
	.string "Win anyway, and he'll learn what\n"
	.string "no chart can teach.$"

HoennSeek_Text_ClassRoxanneLead:
	.string "Your lead POKéMON isn't weak to\n"
	.string "ROCK or GROUND moves, though.\p"
	.string "Put one that is at the front of\n"
	.string "your party, then talk to him.$"

HoennSeek_Text_ClassRoxanneGo:
	.string "Your lead is perfect. On paper,\n"
	.string "it doesn't stand a chance.\p"
	.string "Go on, talk to him!$"

HoennSeek_Text_ClassStudentBrag:
	.string "Battles are easy. You just look\n"
	.string "at the type chart.\p"
	.string "Super effective wins. Not very\n"
	.string "effective loses. Done!$"

HoennSeek_Text_ClassStudentScoff:
	.string "Your lead isn't even weak to my\n"
	.string "types. That's no test.\p"
	.string "Bring one the chart says loses,\n"
	.string "then we'll see.$"

HoennSeek_Text_ClassStudentChallenge:
	.string "ROXANNE wants me to battle you?\n"
	.string "With that POKéMON?\p"
	.string "The chart says I win! This won't\n"
	.string "take long!$"

HoennSeek_Text_ClassStudentDefeat:
	.string "But… the chart said…$"

HoennSeek_Text_ClassStudentAfter:
	.string "How did I lose? The types were\n"
	.string "on my side!$"

HoennSeek_Text_ClassStudentHumbled:
	.string "I'm going to write down why I\n"
	.string "lost. Every single reason.\p"
	.string "It's a long list. None of it is\n"
	.string "on the type chart.$"

HoennSeek_Text_ClassRoxanneThanks:
	.string "ROXANNE: The chart is only where a\n"
	.string "battle starts. Level, moves,\l"
	.string "speed, and how well a TRAINER and\l"
	.string "POKéMON know each other: those\l"
	.string "are written nowhere.\p"
	.string "Thank you, {PLAYER}. Here, take\n"
	.string "this. It suits a TRAINER who\l"
	.string "plays to strengths.$"

HoennSeek_Text_ClassRoxanneBye:
	.string "Let's take a short break,\n"
	.string "everyone. Then I'll have some\l"
	.string "very good questions for you.$"

@ ---------------------------------------------------------------- H32
@ H32 WANDA's tunnel: once RUSTURF TUNNEL is open, WANDA's boyfriend (in her
@ house; he dug the tunnel by hand to reach her) wants to propose, and lost the
@ ring in the rubble. Three rocks appear in the tunnel's south side; the ring
@ is under the third, where a WHISMUR naps (talk to it first). A slice of the
@ wedding cake: a RARE CANDY. After H18, WALLY
@ carries the rings.
HoennSeek_EventScript_WandasBoyfriend::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_RING_DONE, HoennSeek_EventScript_RingEngaged
	goto_if_set FLAG_HOENN_RING_FOUND, HoennSeek_EventScript_RingReturn
	goto_if_set FLAG_HOENN_RING_TOLD, HoennSeek_EventScript_RingWaiting
	msgbox HoennSeek_Text_RingLost, MSGBOX_DEFAULT
	setflag FLAG_HOENN_RING_TOLD
	clearflag FLAG_HOENN_HIDE_RING_ROCK_1
	clearflag FLAG_HOENN_HIDE_RING_ROCK_2
	clearflag FLAG_HOENN_HIDE_RING_ROCK_3
	clearflag FLAG_HOENN_HIDE_RING_WHISMUR
	release
	end
HoennSeek_EventScript_RingWaiting:
	msgbox HoennSeek_Text_RingWaiting, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_RingReturn:
	checkitemspace ITEM_RARE_CANDY
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_RingReturn, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY
	setflag FLAG_HOENN_RING_DONE
	msgbox HoennSeek_Text_RingCake, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_RingEngaged:
	msgbox HoennSeek_Text_RingEngaged, MSGBOX_DEFAULT
	call_if_ge VAR_HOENN_STORY_WALLY, HOENN_WALLY_TOLD_THEM, HoennSeek_EventScript_RingWally @ H18
	release
	end

HoennSeek_EventScript_RingWally:
	msgbox HoennSeek_Text_RingWally, MSGBOX_DEFAULT
	return

@ The three rubble rocks (one script; the ring is under rock 3). ROCK SMASH as
@ in EventScript_RockSmash, without its wild encounter.
HoennSeek_EventScript_RingRock::
	goto_if_ne VAR_LAST_TALKED, LOCALID_HOENN_RING_ROCK_3, HoennSeek_EventScript_RingRockSmash
	goto_if_unset FLAG_HOENN_HIDE_RING_WHISMUR, HoennSeek_EventScript_RingRockNapping
HoennSeek_EventScript_RingRockSmash:
	lockall
	checkfieldmove FIELD_MOVE_ROCK_SMASH, TRUE
	goto_if_eq VAR_RESULT, PARTY_SIZE, EventScript_CantSmashRock
	setfieldeffectargument 0, VAR_RESULT
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	buffermovename STR_VAR_2, MOVE_ROCK_SMASH
	msgbox Text_WantToSmash, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_CancelSmash
	msgbox Text_MonUsedFieldMove, MSGBOX_DEFAULT
	closemessage
	isfollowerfieldmoveuser VAR_0x8004
	setfieldeffectargument 3, VAR_0x8004
	dofieldeffect FLDEFF_USE_ROCK_SMASH
	waitstate
	setflag FLAG_SAFE_FOLLOWER_MOVEMENT
	call_if_eq VAR_0x8004, TRUE, EventScript_FollowerFieldMove
	applymovement VAR_LAST_TALKED, Movement_SmashRock
	waitmovement 0
	removeobject VAR_LAST_TALKED
	goto_if_eq VAR_LAST_TALKED, LOCALID_HOENN_RING_ROCK_3, HoennSeek_EventScript_RingFound
	msgbox HoennSeek_Text_RingGravel, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_RingFound:
	playfanfare MUS_OBTAIN_ITEM
	message HoennSeek_Text_RingFound
	waitfanfare
	waitmessage
	waitbuttonpress
	setflag FLAG_HOENN_RING_FOUND
	releaseall
	end
HoennSeek_EventScript_RingRockNapping:
	msgbox HoennSeek_Text_RingNapping, MSGBOX_SIGN
	end

@ The WHISMUR napping against the third rock: talk to it and it wanders off.
HoennSeek_EventScript_RingWhismur::
	lock
	faceplayer
	playmoncry SPECIES_WHISMUR, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_RingWhismurSound, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_RingWhismur, MSGBOX_DEFAULT
	closemessage
	@ It pads off down the tunnel toward the west exit and out of view (polish
	@ playthrough, Dec 14: it used to walk through you and vanish on screen).
	@ Standing below it, you'd be in its way down, so it steps left first.
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8005, 15, HoennSeek_EventScript_RingWhismurDown
	applymovement LOCALID_HOENN_RING_WHISMUR, HoennSeek_Movement_WhismurLeaveLeft
	goto HoennSeek_EventScript_RingWhismurGone
HoennSeek_EventScript_RingWhismurDown:
	applymovement LOCALID_HOENN_RING_WHISMUR, HoennSeek_Movement_WhismurLeave
HoennSeek_EventScript_RingWhismurGone:
	waitmovement 0
	removeobject LOCALID_HOENN_RING_WHISMUR
	release
	end

@ From (27,14): down to row 16, then the tunnel's south-west passage to (19,20).
HoennSeek_Movement_WhismurLeave:
	jump_in_place_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	walk_down
	walk_down
	walk_left
	walk_down
	step_end
HoennSeek_Movement_WhismurLeaveLeft:
	jump_in_place_down
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_up
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	walk_down
	walk_down
	walk_left
	walk_down
	step_end

HoennSeek_Text_RingLost:
	.string "Can you keep a secret?\p"
	.string "I dug RUSTURF TUNNEL by hand,\n"
	.string "just to see WANDA every day.\p"
	.string "Now I'm going to ask her to marry\n"
	.string "me! I bought a ring and…\p"
	.string "…and I dropped it in the tunnel.\n"
	.string "It fell in the rubble by the\l"
	.string "VERDANTURF end.\p"
	.string "There are three rocks there. I'd\n"
	.string "smash them myself, but WANDA\l"
	.string "would ask what I'm doing!\p"
	.string "Could you look under them? Please\n"
	.string "don't tell her!$"

HoennSeek_Text_RingWaiting:
	.string "Any luck with the ring? The rocks\n"
	.string "by the VERDANTURF end of the\l"
	.string "tunnel… Shh, here she comes!$"

HoennSeek_Text_RingReturn:
	.string "That's it! That's the ring!\p"
	.string "I can't wait another day.\n"
	.string "WANDA! Could you turn around?\p"
	.string "…\p"
	.string "…\p"
	.string "She said yes! WANDA said yes!$"

HoennSeek_Text_RingCake:
	.string "We're having the cake right now.\n"
	.string "You get the first slice!$"

HoennSeek_Text_RingEngaged:
	.string "WANDA and I are getting married!\p"
	.string "Thank you for finding the ring.\n"
	.string "She still doesn't know it was\l"
	.string "lost. Let's keep it that way.$"

HoennSeek_Text_RingWally:
	.string "WALLY's carrying the rings! He\n"
	.string "says he won't stop to rest once,\l"
	.string "all the way down the aisle.$"

HoennSeek_Text_RingGravel:
	.string "Just gravel under this one.$"

HoennSeek_Text_RingFound:
	.string "{PLAYER} found a ring in the\n"
	.string "rubble! It's sparkling!$"

HoennSeek_Text_RingNapping:
	.string "A WHISMUR is napping against the\n"
	.string "rock. Smashing it now would scare\l"
	.string "the poor thing.$"

HoennSeek_Text_RingWhismurSound:
	.string "Whis… WHISMUUUR!$"

HoennSeek_Text_RingWhismur:
	.string "The WHISMUR woke up with a huge\n"
	.string "yawn and wandered off.$"

@ ================================================================ Line H-3
@ DEWFORD, GRANITE CAVE, ROUTES 108-109 and the SEASHORE HOUSE.

@ ---------------------------------------------------------------- H33
@ H33 The cave tour: a DEWFORD kid runs GRANITE CAVE tours now that STEVEN
@ doesn't come by. A tourist wandered into the dark lower floor. Find them in
@ GRANITE CAVE B1F with FLASH on and lead them out: EVERSTONE.
HoennSeek_EventScript_TourKid::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_CAVE_DONE, HoennSeek_EventScript_TourKidDone
	goto_if_set FLAG_HOENN_CAVE_FOUND, HoennSeek_EventScript_TourKidThanks
	goto_if_set FLAG_HOENN_CAVE_TOLD, HoennSeek_EventScript_TourKidWaiting
	msgbox HoennSeek_Text_TourKidAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_CAVE_TOLD
	release
	end
HoennSeek_EventScript_TourKidWaiting:
	msgbox HoennSeek_Text_TourKidWaiting, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_TourKidThanks:
	checkitemspace ITEM_EVERSTONE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_TourKidThanks, MSGBOX_DEFAULT
	giveitem ITEM_EVERSTONE
	setflag FLAG_HOENN_CAVE_DONE
	msgbox HoennSeek_Text_TourKidDone, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_TourKidDone:
	msgbox HoennSeek_Text_TourKidDone, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_Tourist::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_USE_FLASH, HoennSeek_EventScript_TouristDark
	msgbox HoennSeek_Text_TouristFound, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_TOURIST
	setflag FLAG_HOENN_CAVE_FOUND
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox HoennSeek_Text_TouristOut, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_TouristDark:
	msgbox HoennSeek_Text_TouristDark, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_TourKidAsk:
	.string "Welcome to DEWFORD's GRANITE CAVE\n"
	.string "tours! Well… there's a problem.\p"
	.string "STEVEN used to come by, so I\n"
	.string "started showing people the cave.\p"
	.string "But one of my tourists wandered\n"
	.string "down to the lower floor, and\l"
	.string "it's pitch black down there!\p"
	.string "Could you find her? You'll need\n"
	.string "FLASH to see anything.$"

HoennSeek_Text_TourKidWaiting:
	.string "My tourist is somewhere on GRANITE\n"
	.string "CAVE's lower floor. Bring FLASH!$"

HoennSeek_Text_TourKidThanks:
	.string "You found her! She says she wants\n"
	.string "to come back for the full tour.\p"
	.string "Here, the tour's gift shop special.\n"
	.string "I found it in the cave myself!$"

HoennSeek_Text_TourKidDone:
	.string "From now on, every tour carries\n"
	.string "a light. Lesson learned!$"

HoennSeek_Text_TouristDark:
	.string "Who's there? I can't see a thing!\p"
	.string "If you've got a POKéMON that can\n"
	.string "light this place up, please!$"

HoennSeek_Text_TouristFound:
	.string "Light! Oh, thank goodness!\p"
	.string "I followed a ZUBAT and lost the\n"
	.string "tour. Could you lead me out?$"

HoennSeek_Text_TouristOut:
	.string "You led the tourist back up to\n"
	.string "the cave's entrance.$"

@ ---------------------------------------------------------------- H34
@ H34 BRAWLY's surf school: on weekends BRAWLY rides the waves at ROUTE 109
@ (his 2.1-20 weekend spot; this runs first, as a fan chain's script would).
@ One of his students got pulled out to ROUTE 108 by the current. SURF out and
@ tow him back: MUSCLE BAND. Returns VAR_RESULT TRUE when it said its line.
HoennSeek_EventScript_SurfSchool::
	setvar VAR_RESULT, FALSE
	goto_if_set FLAG_HOENN_SURF_DONE, HoennSeek_EventScript_SurfSchoolReturn
	goto_if_set FLAG_HOENN_SURF_RESCUED, HoennSeek_EventScript_SurfSchoolThanks
	goto_if_set FLAG_HOENN_SURF_TOLD, HoennSeek_EventScript_SurfSchoolWaiting
	msgbox HoennSeek_Text_SurfSchoolAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_SURF_TOLD
	setvar VAR_RESULT, TRUE
	return
HoennSeek_EventScript_SurfSchoolWaiting:
	msgbox HoennSeek_Text_SurfSchoolWaiting, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return
HoennSeek_EventScript_SurfSchoolThanks:
	checkitemspace ITEM_MUSCLE_BAND
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_SurfSchoolThanks, MSGBOX_DEFAULT
	giveitem ITEM_MUSCLE_BAND
	setflag FLAG_HOENN_SURF_DONE
	msgbox HoennSeek_Text_SurfSchoolDone, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return
HoennSeek_EventScript_SurfSchoolReturn:
	return

HoennSeek_EventScript_SurfStudent::
	lock
	faceplayer
	msgbox HoennSeek_Text_SurfStudent, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_SURF_STUDENT
	setflag FLAG_HOENN_SURF_RESCUED
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox HoennSeek_Text_SurfStudentTowed, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_SurfSchoolAsk:
	.string "BRAWLY: {PLAYER}! Am I ever glad\n"
	.string "to see you!\p"
	.string "I run a surf school here on\n"
	.string "weekends. One of my students\l"
	.string "caught a wave too far out.\p"
	.string "The current pulled him all the way\n"
	.string "to ROUTE 108! I can't leave the\l"
	.string "rest of the class.\p"
	.string "Could you SURF out there and\n"
	.string "bring him back?$"

HoennSeek_Text_SurfSchoolWaiting:
	.string "BRAWLY: He's out on ROUTE 108,\n"
	.string "west of here. Hurry!$"

HoennSeek_Text_SurfSchoolThanks:
	.string "BRAWLY: You brought him back!\n"
	.string "He's warming up with the others.\p"
	.string "Lesson one: respect the sea.\n"
	.string "Lesson two: this is for you!$"

HoennSeek_Text_SurfSchoolDone:
	.string "BRAWLY: Big waves need big\n"
	.string "muscles. That BAND helps!$"

HoennSeek_Text_SurfStudent:
	.string "Huff… huff… The current just took\n"
	.string "me! I can't swim another stroke.\p"
	.string "BRAWLY sent you? Can I hold on to\n"
	.string "your POKéMON?$"

HoennSeek_Text_SurfStudentTowed:
	.string "You towed the student back to\n"
	.string "BRAWLY's beach on ROUTE 109.$"

@ ---------------------------------------------------------------- H36
@ H36 The SEASHORE HOUSE recipe: the owner wants a summer drink. Bring an
@ ORAN, a PECHA and a SITRUS BERRY; then his three regulars each battle you
@ about it (the TRAINER_NICOLAS_3/_4 and MADELINE_3 slots, named after them;
@ the regulars themselves stay NPCs). Win all three: TM116 GUNK SHOT ("the
@ first batch went wrong"), then Emerald's 6 SODA POP and the SODA POP sale.
@ Called at the top of Emerald's owner script: returns once it's done.
HoennSeek_EventScript_SeashoreDrink::
	goto_if_set FLAG_HOENN_DRINK_DONE, HoennSeek_EventScript_SeashoreReturn
	goto_if_set FLAG_HOENN_DRINK_MADE, HoennSeek_EventScript_SeashoreTasters
	goto_if_set FLAG_HOENN_DRINK_TOLD, HoennSeek_EventScript_SeashoreBerries
	msgbox HoennSeek_Text_SeashoreAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_DRINK_TOLD
	release
	end
HoennSeek_EventScript_SeashoreBerries:
	checkitem ITEM_ORAN_BERRY
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_SeashoreNeed
	checkitem ITEM_PECHA_BERRY
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_SeashoreNeed
	checkitem ITEM_SITRUS_BERRY
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_SeashoreNeed
	msgbox HoennSeek_Text_SeashoreMix, MSGBOX_DEFAULT
	removeitem ITEM_ORAN_BERRY
	removeitem ITEM_PECHA_BERRY
	removeitem ITEM_SITRUS_BERRY
	setflag FLAG_HOENN_DRINK_MADE
	goto HoennSeek_EventScript_SeashoreTasters
HoennSeek_EventScript_SeashoreNeed:
	msgbox HoennSeek_Text_SeashoreNeed, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_SeashoreTasters:
	checkitemspace ITEM_TM116
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_SeashoreTasters, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_SeashoreDwayne, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_NICOLAS_3
	trainerbattle_no_intro TRAINER_NICOLAS_3, HoennSeek_Text_SeashoreDwayneDefeat
	msgbox HoennSeek_Text_SeashoreJohanna, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_MADELINE_3
	trainerbattle_no_intro TRAINER_MADELINE_3, HoennSeek_Text_SeashoreJohannaDefeat
	msgbox HoennSeek_Text_SeashoreSimon, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_NICOLAS_4
	trainerbattle_no_intro TRAINER_NICOLAS_4, HoennSeek_Text_SeashoreSimonDefeat
	msgbox HoennSeek_Text_SeashoreWon, MSGBOX_DEFAULT
	giveitem ITEM_TM116
	setflag FLAG_HOENN_DRINK_DONE
	setflag FLAG_DEFEATED_SEASHORE_HOUSE
	goto Route109_SeashoreHouse_EventScript_DefeatedTrainers
HoennSeek_EventScript_SeashoreReturn:
	return

HoennSeek_Text_SeashoreAsk:
	.string "Welcome to the SEASHORE HOUSE!\p"
	.string "I want a new summer drink, but\n"
	.string "my last idea… we don't talk about\l"
	.string "my last idea.\p"
	.string "Could you bring me an ORAN, a\n"
	.string "PECHA and a SITRUS BERRY?\l"
	.string "Sweet, mild and a little tart!$"

HoennSeek_Text_SeashoreNeed:
	.string "For the drink I need an ORAN, a\n"
	.string "PECHA and a SITRUS BERRY. One\l"
	.string "of each, please!$"

HoennSeek_Text_SeashoreMix:
	.string "You brought them! Into the blender,\n"
	.string "and… there! The SEASHORE SPLASH!$"

HoennSeek_Text_SeashoreTasters:
	.string "Now, my regulars always say what\n"
	.string "they think. With a battle.\p"
	.string "Win them over, and it goes on\n"
	.string "the menu!$"

HoennSeek_Text_SeashoreDwayne:
	.string "DWAYNE: Too sweet for a sailor!\n"
	.string "Prove me wrong!$"

HoennSeek_Text_SeashoreDwayneDefeat:
	.string "…Okay, I'll have another sip.$"

HoennSeek_Text_SeashoreJohanna:
	.string "JOHANNA: It's not cold enough!\n"
	.string "Let's heat things up first!$"

HoennSeek_Text_SeashoreJohannaDefeat:
	.string "Fine. It's refreshing. Happy?$"

HoennSeek_Text_SeashoreSimon:
	.string "SIMON: I wanted it fizzy!\n"
	.string "Battle me for the last glass!$"

HoennSeek_Text_SeashoreSimonDefeat:
	.string "Aww… Can I still have a refill?$"

HoennSeek_Text_SeashoreWon:
	.string "They love it! The SEASHORE SPLASH\n"
	.string "goes on the menu!\p"
	.string "And take this. It came out of my\n"
	.string "first batch, which went wrong.\p"
	.string "Very, very wrong.$"

@ ================================================================ Line H-4
@ DEWFORD's trendy phrase, and SLATEPORT.

@ ---------------------------------------------------------------- H35
@ DEWFORD's trendy phrase. The phrase is the week's (src/hoenn_stories_hoenn.c,
@ UpdateTrend): a new one every week, unless you start one yourself at DEWFORD
@ HALL's door, once a week. People in five towns take turns between their own
@ line and the phrase (HoennTrendTurn), so it spreads across HOENN.

HoennSeek_EventScript_TrendBoy::
	lock
	faceplayer
	call Common_EventScript_BufferTrendyPhrase
	setflag FLAG_HOENN_HEARD_TRENDY_PHRASE
	goto_if_set FLAG_HOENN_WEEKLY_TREND_SET, HoennSeek_EventScript_TrendBoyYours
	msgbox HoennSeek_Text_TrendBoyAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_TrendBoyNo
	msgbox HoennSeek_Text_TrendBoyTellMe, MSGBOX_DEFAULT
	setvar VAR_0x8004, EASY_CHAT_TYPE_TRENDY_PHRASE
	call Common_ShowEasyChatScreen
	lock
	faceplayer
	goto_if_ne VAR_RESULT, TRUE, HoennSeek_EventScript_TrendBoyNo
	special HoennTrendStart
	incrementgamestat GAME_STAT_STARTED_TRENDS
	call Common_EventScript_BufferTrendyPhrase
	msgbox HoennSeek_Text_TrendBoyStarted, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_TrendBoyNo:
	msgbox HoennSeek_Text_TrendBoyNo, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_TrendBoyYours:
	msgbox HoennSeek_Text_TrendBoyYours, MSGBOX_DEFAULT
	release
	end

@ Each town's person: the phrase every other talk, else their own script.
HoennSeek_EventScript_TrendSlateport::
	specialvar VAR_RESULT, HoennTrendTurn
	goto_if_eq VAR_RESULT, FALSE, SlateportCity_EventScript_Girl
	setvar VAR_0x8008, 0
	goto HoennSeek_EventScript_TrendSay
HoennSeek_EventScript_TrendMauville::
	specialvar VAR_RESULT, HoennTrendTurn
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_EventScript_SchoolKidM
	setvar VAR_0x8008, 1
	goto HoennSeek_EventScript_TrendSay
HoennSeek_EventScript_TrendLilycove::
	specialvar VAR_RESULT, HoennTrendTurn
	goto_if_eq VAR_RESULT, FALSE, LilycoveCity_EventScript_Girl
	setvar VAR_0x8008, 2
	goto HoennSeek_EventScript_TrendSay
HoennSeek_EventScript_TrendFortree::
	specialvar VAR_RESULT, HoennTrendTurn
	goto_if_eq VAR_RESULT, FALSE, FortreeCity_EventScript_Woman
	setvar VAR_0x8008, 3
	goto HoennSeek_EventScript_TrendSay
HoennSeek_EventScript_TrendRustboro::
	specialvar VAR_RESULT, HoennTrendTurn
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_EventScript_Twin
	setvar VAR_0x8008, 4
	goto HoennSeek_EventScript_TrendSay

HoennSeek_EventScript_TrendSay:
	lock
	faceplayer
	call Common_EventScript_BufferTrendyPhrase
	setflag FLAG_HOENN_HEARD_TRENDY_PHRASE
	switch VAR_0x8008
	case 0, HoennSeek_EventScript_TrendSaySlateport
	case 1, HoennSeek_EventScript_TrendSayMauville
	case 2, HoennSeek_EventScript_TrendSayLilycove
	case 3, HoennSeek_EventScript_TrendSayFortree
	msgbox HoennSeek_Text_TrendRustboro, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_TrendSaySlateport:
	msgbox HoennSeek_Text_TrendSlateport, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_TrendSayMauville:
	msgbox HoennSeek_Text_TrendMauville, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_TrendSayLilycove:
	msgbox HoennSeek_Text_TrendLilycove, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_TrendSayFortree:
	msgbox HoennSeek_Text_TrendFortree, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_TrendBoyAsk:
	.string "This week, everyone in DEWFORD is\n"
	.string "saying “{STR_VAR_1}.”\p"
	.string "By the weekend all of HOENN will be.\n"
	.string "That's how fast it goes from here.\p"
	.string "Unless you've got something better?$"

HoennSeek_Text_TrendBoyTellMe:
	.string "Go on, then. What's the next big\n"
	.string "thing? Tell me!$"

HoennSeek_Text_TrendBoyStarted:
	.string "“{STR_VAR_1}”…\n"
	.string "Oh, that's good. That's really good.\p"
	.string "The whole island will be saying it\n"
	.string "by tonight. Watch!$"

HoennSeek_Text_TrendBoyNo:
	.string "No? Then “{STR_VAR_1}” it is.\n"
	.string "Come back if you hear of anything.$"

HoennSeek_Text_TrendBoyYours:
	.string "“{STR_VAR_1}!” Everybody's\n"
	.string "saying it, and you started it!\p"
	.string "Next week, bring me another one.$"

HoennSeek_Text_TrendSlateport:
	.string "Everyone at the market keeps saying\n"
	.string "“{STR_VAR_1}.”\p"
	.string "It came over on the boat from\n"
	.string "DEWFORD, I bet.$"

HoennSeek_Text_TrendMauville:
	.string "“{STR_VAR_1}!”\p"
	.string "That's what all the kids at school\n"
	.string "say this week. It started in DEWFORD.$"

HoennSeek_Text_TrendLilycove:
	.string "The DEPT. STORE already has a shelf\n"
	.string "of “{STR_VAR_1}” goods.\p"
	.string "DEWFORD's trends travel fast!$"

HoennSeek_Text_TrendFortree:
	.string "Even up in the treetops we hear it:\n"
	.string "“{STR_VAR_1}.”\p"
	.string "Who starts these things?$"

HoennSeek_Text_TrendRustboro:
	.string "My sister says “{STR_VAR_1}”\n"
	.string "ten times a day.\p"
	.string "She heard it from a girl from DEWFORD.$"

@ ---------------------------------------------------------------- H37
@ The name rater's mix-up. He wrote two Pokémon's nicknames on the wrong
@ files; the owners are the POKéMON CENTER sailor (his WINGULL) and the fan
@ in the house by the shipyard (his ZIGZAGOON). Each tells you about his
@ Pokémon; you tell the name rater which one is BREEZE.

HoennSeek_EventScript_NameRaterMixup::
	goto_if_set FLAG_HOENN_NAMES_DONE, SlateportCity_NameRatersHouse_EventScript_NameRater
	lock
	faceplayer
	goto_if_unset FLAG_HOENN_NAMES_TOLD, HoennSeek_EventScript_NamesAsk
	goto_if_unset FLAG_HOENN_NAMES_SAILOR, HoennSeek_EventScript_NamesWaiting
	goto_if_unset FLAG_HOENN_NAMES_FAN, HoennSeek_EventScript_NamesWaiting
	msgbox HoennSeek_Text_NamesWhich, MSGBOX_DEFAULT
	dynmultichoice 20, 6, FALSE, 2, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_NamesWingull, HoennSeek_Text_NamesZigzagoon
	goto_if_ne VAR_RESULT, 0, HoennSeek_EventScript_NamesWrong
	checkitemspace ITEM_RARE_CANDY
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_NamesRight, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY
	setflag FLAG_HOENN_NAMES_DONE
	msgbox HoennSeek_Text_NamesAfter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_NamesAsk:
	msgbox HoennSeek_Text_NamesAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_NAMES_TOLD
	release
	end
HoennSeek_EventScript_NamesWaiting:
	msgbox HoennSeek_Text_NamesWaiting, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_NamesWrong:
	msgbox HoennSeek_Text_NamesWrong, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_NamesSailor::
	goto_if_unset FLAG_HOENN_NAMES_TOLD, SlateportCity_PokemonCenter_1F_EventScript_Sailor
	goto_if_set FLAG_HOENN_NAMES_DONE, SlateportCity_PokemonCenter_1F_EventScript_Sailor
	lock
	faceplayer
	msgbox HoennSeek_Text_NamesSailor, MSGBOX_DEFAULT
	setflag FLAG_HOENN_NAMES_SAILOR
	release
	end

HoennSeek_EventScript_NamesFan::
	goto_if_unset FLAG_HOENN_NAMES_TOLD, SlateportCity_House_EventScript_PokefanM
	goto_if_set FLAG_HOENN_NAMES_DONE, SlateportCity_House_EventScript_PokefanM
	lock
	faceplayer
	msgbox HoennSeek_Text_NamesFan, MSGBOX_DEFAULT
	setflag FLAG_HOENN_NAMES_FAN
	release
	end

HoennSeek_Text_NamesAsk:
	.string "Oh dear, oh dear. I've made a mess\n"
	.string "of my files!\p"
	.string "A sailor's WINGULL and a gentleman's\n"
	.string "ZIGZAGOON. One is BREEZE, the other\l"
	.string "is SCRUFFY, and I've swapped them.\p"
	.string "Both owners are coming for their\n"
	.string "certificates! I can't ask them which\l"
	.string "is which. I'm the NAME RATER!\p"
	.string "Could you ask for me? The sailor is\n"
	.string "resting at the POKéMON CENTER.\p"
	.string "The gentleman lives in the house by\n"
	.string "the shipyard.$"

HoennSeek_Text_NamesWaiting:
	.string "Have you talked to them both? The\n"
	.string "sailor at the POKéMON CENTER, and the\l"
	.string "gentleman by the shipyard?$"

HoennSeek_Text_NamesWhich:
	.string "Well? Which one is BREEZE?$"

HoennSeek_Text_NamesWingull:
	.string "WINGULL$"

HoennSeek_Text_NamesZigzagoon:
	.string "ZIGZAGOON$"

HoennSeek_Text_NamesWrong:
	.string "A ZIGZAGOON called BREEZE?\n"
	.string "Hmm… That doesn't sound right.\p"
	.string "Think about what they told you.$"

HoennSeek_Text_NamesRight:
	.string "Of course! A WINGULL that rides the\n"
	.string "wind is BREEZE, and a ZIGZAGOON that\l"
	.string "rolls in puddles is SCRUFFY.\p"
	.string "What a fine pair of names. I couldn't\n"
	.string "have rated them better myself.\p"
	.string "Here, for your trouble.$"

HoennSeek_Text_NamesAfter:
	.string "Both certificates, done right.\n"
	.string "My reputation is saved!$"

HoennSeek_Text_NamesSailor:
	.string "My WINGULL's certificate? Ha!\p"
	.string "She spends all day hanging in the\n"
	.string "sea wind over the harbor, wings out,\l"
	.string "not a flap.\p"
	.string "I named her after it the day we met.\n"
	.string "The NAME RATER knows!$"

HoennSeek_Text_NamesFan:
	.string "My ZIGZAGOON? He rolls in every\n"
	.string "puddle in SLATEPORT.\p"
	.string "His fur's never flat, never brushed.\n"
	.string "His name says it all, really!$"

@ ---------------------------------------------------------------- H38
@ A SKITTY in the market. The doll stall's yarn keeps vanishing; the
@ market's SKITTY (the stall's pet, no new object) has it. Catch it with the
@ yarn and it runs to the beach by the steps (its template moves there on
@ the next load, src/hoenn_stories_hoenn.c), where its stash is in a crate.

HoennSeek_EventScript_DollClerkSkitty::
	goto_if_set FLAG_HOENN_SKITTY_DONE, SlateportCity_EventScript_DollClerk
	lock
	faceplayer
	goto_if_set FLAG_HOENN_SKITTY_FOUND, HoennSeek_EventScript_SkittyClerkThanks
	goto_if_set FLAG_HOENN_SKITTY_TOLD, HoennSeek_EventScript_SkittyClerkWaiting
	msgbox HoennSeek_Text_SkittyClerkAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_SKITTY_TOLD
	goto SlateportCity_EventScript_DollClerk
HoennSeek_EventScript_SkittyClerkWaiting:
	msgbox HoennSeek_Text_SkittyClerkWaiting, MSGBOX_DEFAULT
	goto SlateportCity_EventScript_DollClerk
HoennSeek_EventScript_SkittyClerkThanks:
	msgbox HoennSeek_Text_SkittyClerkThanks, MSGBOX_DEFAULT
	setflag FLAG_HOENN_SKITTY_DONE
	release
	end

HoennSeek_EventScript_MarketSkitty::
	lock
	faceplayer
	playmoncry SPECIES_SKITTY, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_SkittySound, MSGBOX_DEFAULT
	waitmoncry
	goto_if_set FLAG_HOENN_SKITTY_DONE, HoennSeek_EventScript_SkittyHome
	goto_if_set FLAG_HOENN_SKITTY_FOUND, HoennSeek_EventScript_SkittyFound
	goto_if_set FLAG_HOENN_SKITTY_RAN, HoennSeek_EventScript_SkittyBeach
	goto_if_set FLAG_HOENN_SKITTY_TOLD, HoennSeek_EventScript_SkittyRun
	msgbox HoennSeek_Text_SkittyBatting, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_SkittyRun:
	msgbox HoennSeek_Text_SkittyCaught, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_MARKET_SKITTY, HoennSeek_Movement_SkittyRun
	waitmovement 0
	removeobject LOCALID_HOENN_MARKET_SKITTY
	setflag FLAG_HOENN_SKITTY_RAN
	msgbox HoennSeek_Text_SkittyRanOff, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_SkittyBeach:
	msgbox HoennSeek_Text_SkittyBeach, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_SkittyFound:
	msgbox HoennSeek_Text_SkittyFound, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_SkittyHome:
	msgbox HoennSeek_Text_SkittyHome, MSGBOX_DEFAULT
	release
	end

@ Out of the market, down its middle lane and out of sight to the south.
HoennSeek_Movement_SkittyRun:
	jump_in_place_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

@ The crate by the steps on SLATEPORT's beach.
HoennSeek_EventScript_SkittyBox::
	lockall
	goto_if_unset FLAG_HOENN_SKITTY_RAN, HoennSeek_EventScript_SkittyBoxEmpty
	goto_if_set FLAG_HOENN_SKITTY_FOUND, HoennSeek_EventScript_SkittyBoxEmpty
	checkitemspace ITEM_SILK_SCARF
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_SkittyBoxFull
	msgbox HoennSeek_Text_SkittyBox, MSGBOX_DEFAULT
	giveitem ITEM_SILK_SCARF
	setflag FLAG_HOENN_SKITTY_FOUND
	msgbox HoennSeek_Text_SkittyBoxAfter, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_SkittyBoxEmpty:
	msgbox HoennSeek_Text_SkittyBoxEmpty, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_SkittyBoxFull:
	msgbox HoennSeek_Text_SkittyBoxFull, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_Text_SkittyClerkAsk:
	.string "Have you seen a ball of pink yarn?\n"
	.string "Or two, or ten?\p"
	.string "I knit dolls between customers, and\n"
	.string "my yarn keeps vanishing.\p"
	.string "And the market's SKITTY looks far\n"
	.string "too innocent about it.$"

HoennSeek_Text_SkittyClerkWaiting:
	.string "Still no yarn. That SKITTY\n"
	.string "knows something, I'm sure of it.$"

HoennSeek_Text_SkittyClerkThanks:
	.string "My yarn! All of it!\n"
	.string "On the beach, you say?\p"
	.string "Keep that SILK SCARF. It's yours\n"
	.string "for finding everything.\p"
	.string "And I'll leave a basket of scraps\n"
	.string "out for the little thief.$"

HoennSeek_Text_SkittySound:
	.string "Mew? Mew!$"

HoennSeek_Text_SkittyBatting:
	.string "The SKITTY is batting at something\n"
	.string "under the doll stall.$"

HoennSeek_Text_SkittyCaught:
	.string "The SKITTY has a ball of pink yarn\n"
	.string "in its mouth!\p"
	.string "It sees you looking…$"

HoennSeek_Text_SkittyRanOff:
	.string "The SKITTY ran off toward the beach\n"
	.string "with the yarn!$"

HoennSeek_Text_SkittyBeach:
	.string "The SKITTY is sitting by a crate\n"
	.string "on the beach, guarding it.$"

HoennSeek_Text_SkittyFound:
	.string "The SKITTY looks at you, then over\n"
	.string "at the doll stall.$"

HoennSeek_Text_SkittyHome:
	.string "The SKITTY is curled up on a scrap\n"
	.string "of yarn, purring.$"

HoennSeek_Text_SkittyBox:
	.string "There's a crate half-buried in the\n"
	.string "sand, stuffed with balls of yarn…\p"
	.string "And under them, something silky!$"

HoennSeek_Text_SkittyBoxAfter:
	.string "The yarn must be the doll stall's.$"

HoennSeek_Text_SkittyBoxEmpty:
	.string "An old crate, half-buried in the sand.$"

HoennSeek_Text_SkittyBoxFull:
	.string "There's something silky in the crate,\n"
	.string "but the BAG is full.$"

@ ================================================================ Line H-5
@ MAUVILLE and NEW MAUVILLE. Flags below the "Line H-5" marker in
@ constants/hoenn_events_2_3.h; hide flags set by HoennUpdateStoriesHoenn.

@ ---------------------------------------------------------------- H39
@ The lights go out in MAUVILLE. Once his NEW MAUVILLE errand is done,
@ WATTSON laughs about the city going dark every night. An ELECTRIKE pack has
@ moved into NEW MAUVILLE's generator room; beat its MANECTRIC (scaled, no
@ catching) and the pack follows you out to ROUTE 118's grass. WATTSON gives
@ TM119 and mentions LT. SURGE: Kanto's K28 (the blackout bet) starts from
@ FLAG_HOENN_LIGHTS_DONE.
@ Hook: one call in MauvilleCity_Gym_EventScript_Wattson, after the
@ THUNDERBOLT line. It returns to WATTSON's own talk, or ends it.

HoennSeek_EventScript_WattsonLights::
	goto_if_set FLAG_HOENN_LIGHTS_DONE, HoennSeek_EventScript_LightsReturn
	goto_if_set FLAG_HOENN_LIGHTS_BEAT, HoennSeek_EventScript_WattsonLightsThanks
	goto_if_set FLAG_HOENN_LIGHTS_TOLD, HoennSeek_EventScript_WattsonLightsRemind
	msgbox HoennSeek_Text_WattsonLightsAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_LIGHTS_TOLD
	release
	end
HoennSeek_EventScript_WattsonLightsRemind:
	msgbox HoennSeek_Text_WattsonLightsRemind, MSGBOX_DEFAULT
HoennSeek_EventScript_LightsReturn:
	return
HoennSeek_EventScript_WattsonLightsThanks:
	msgbox HoennSeek_Text_WattsonLightsThanks, MSGBOX_DEFAULT
	giveitem ITEM_TM119
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_LightsBagFull
	setflag FLAG_HOENN_LIGHTS_DONE
	msgbox HoennSeek_Text_WattsonLightsSurge, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_LightsBagFull:
	msgbox HoennSeek_Text_WattsonLightsBagFull, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_PackLeader::
	lock
	faceplayer
	playmoncry SPECIES_MANECTRIC, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_PackLeaderSound, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_PackLeader, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_NO_WILD_CATCHING
	setvar VAR_0x8004, SPECIES_MANECTRIC
	special HoennSetupScaledWildBattle
	dowildbattle
	clearflag FLAG_NO_WILD_CATCHING
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, HoennSeek_EventScript_PackStays
	msgbox HoennSeek_Text_PackCalm, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HOENN_LIGHTS_BEAT
	warp MAP_ROUTE118, 52, 12
	waitstate
	end
HoennSeek_EventScript_PackStays:
	msgbox HoennSeek_Text_PackStays, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_PackElectrike::
	lock
	faceplayer
	playmoncry SPECIES_ELECTRIKE, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_ElectrikeSound, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_ElectrikeGnaw, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_PackHome::
	lock
	faceplayer
	playmoncry SPECIES_ELECTRIKE, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_ElectrikeSound, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_PackHome, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- H40
@ WATTSON's apprentice. Once the pack is gone he waits in NEW MAUVILLE's
@ entrance hall: the ELECTRIKE chewed three panels' wiring. Each panel only
@ takes a re-wire while its circuit is live, which is the barrier buttons'
@ state (VAR_TEMP_1 BLUE, VAR_TEMP_2 GREEN, set by Emerald's map script):
@ the west office and the entrance hall on BLUE, the middle lab on GREEN.

HoennSeek_EventScript_Apprentice::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_POWER_TOLD, HoennSeek_EventScript_ApprenticeCount
	msgbox HoennSeek_Text_ApprenticeAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_POWER_TOLD
	release
	end
HoennSeek_EventScript_ApprenticeCount:
	specialvar VAR_RESULT, HoennPowerPanelsDone
	goto_if_eq VAR_RESULT, 3, HoennSeek_EventScript_ApprenticeThanks
	msgbox HoennSeek_Text_ApprenticeWaiting, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ApprenticeThanks:
	msgbox HoennSeek_Text_ApprenticeThanks, MSGBOX_DEFAULT
	checkitemspace ITEM_AIR_BALLOON
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ApprenticeBagFull
	checkitemspace ITEM_CELL_BATTERY
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ApprenticeBagFull
	giveitem ITEM_AIR_BALLOON
	giveitem ITEM_CELL_BATTERY
	setflag FLAG_HOENN_POWER_DONE
	msgbox HoennSeek_Text_ApprenticeBye, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ApprenticeBagFull:
	msgbox HoennSeek_Text_ApprenticeBagFull, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_PowerPanel1::
	lockall
	goto_if_set FLAG_HOENN_POWER_PANEL_1, HoennSeek_EventScript_PanelFixed
	goto_if_unset FLAG_HOENN_POWER_TOLD, HoennSeek_EventScript_PanelChewed
	goto_if_ne VAR_TEMP_1, 1, HoennSeek_EventScript_PanelDead
	setflag FLAG_HOENN_POWER_PANEL_1
	goto HoennSeek_EventScript_PanelRewired
HoennSeek_EventScript_PowerPanel2::
	lockall
	goto_if_set FLAG_HOENN_POWER_PANEL_2, HoennSeek_EventScript_PanelFixed
	goto_if_unset FLAG_HOENN_POWER_TOLD, HoennSeek_EventScript_PanelChewed
	goto_if_ne VAR_TEMP_2, 1, HoennSeek_EventScript_PanelDead
	setflag FLAG_HOENN_POWER_PANEL_2
	goto HoennSeek_EventScript_PanelRewired
HoennSeek_EventScript_PowerPanel3::
	lockall
	goto_if_set FLAG_HOENN_POWER_PANEL_3, HoennSeek_EventScript_PanelFixed
	goto_if_unset FLAG_HOENN_POWER_TOLD, HoennSeek_EventScript_PanelChewed
	goto_if_ne VAR_TEMP_1, 1, HoennSeek_EventScript_PanelDead
	setflag FLAG_HOENN_POWER_PANEL_3
HoennSeek_EventScript_PanelRewired:
	playse SE_PIN
	msgbox HoennSeek_Text_PanelRewired, MSGBOX_DEFAULT
	specialvar VAR_RESULT, HoennPowerPanelsDone
	goto_if_ne VAR_RESULT, 3, HoennSeek_EventScript_PanelEnd
	msgbox HoennSeek_Text_PanelAllDone, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_PanelEnd
HoennSeek_EventScript_PanelFixed:
	msgbox HoennSeek_Text_PanelFixed, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_PanelEnd
HoennSeek_EventScript_PanelChewed:
	msgbox HoennSeek_Text_PanelChewed, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_PanelEnd
HoennSeek_EventScript_PanelDead:
	playse SE_BANG
	msgbox HoennSeek_Text_PanelDead, MSGBOX_DEFAULT
HoennSeek_EventScript_PanelEnd:
	releaseall
	end

HoennSeek_Text_WattsonLightsAsk:
	.string "Wahahahah! You know what's funny?\n"
	.string "MAUVILLE goes dark every night!\p"
	.string "Ever since NEW MAUVILLE's generator\n"
	.string "was fixed, something down there has\l"
	.string "been eating the power.\p"
	.string "I'd go myself, but I'm a GYM LEADER!\n"
	.string "Take a look in the generator room for\l"
	.string "me, would you?$"

HoennSeek_Text_WattsonLightsRemind:
	.string "The lights went out again last night!\n"
	.string "Wahahahah! Something's in NEW\l"
	.string "MAUVILLE's generator room, I'm sure.$"

HoennSeek_Text_WattsonLightsThanks:
	.string "An ELECTRIKE pack, nibbling on my\n"
	.string "generator? Wahahahah!\p"
	.string "The lights stayed on all night.\n"
	.string "Here, this suits a spark like you!$"

HoennSeek_Text_WattsonLightsBagFull:
	.string "Wahahahah! Your BAG's as full as my\n"
	.string "generator! Come back with some room.$"

HoennSeek_Text_WattsonLightsSurge:
	.string "Now I can brag to LT. SURGE.\n"
	.string "He swears VERMILION never goes dark.\p"
	.string "He's never seen a city run on pure\n"
	.string "electricity like MAUVILLE! Wahahahah!$"

HoennSeek_Text_PackLeaderSound:
	.string "Grrrah!$"

HoennSeek_Text_PackLeader:
	.string "MANECTRIC is crackling with stolen\n"
	.string "power! It won't leave the generator.$"

HoennSeek_Text_PackCalm:
	.string "MANECTRIC calmed down. It shook the\n"
	.string "sparks out of its mane.\p"
	.string "The pack followed you out of NEW\n"
	.string "MAUVILLE, all the way to ROUTE 118.$"

HoennSeek_Text_PackStays:
	.string "MANECTRIC still guards the generator.$"

HoennSeek_Text_ElectrikeSound:
	.string "Rrrk! Rrrk!$"

HoennSeek_Text_ElectrikeGnaw:
	.string "ELECTRIKE is gnawing on a cable.\n"
	.string "Its fur stands on end.$"

HoennSeek_Text_PackHome:
	.string "ELECTRIKE rolls around in the grass,\n"
	.string "far from any cables.$"

HoennSeek_Text_ApprenticeAsk:
	.string "Hi! I'm WATTSON's apprentice. I'll run\n"
	.string "NEW MAUVILLE one day!\p"
	.string "But those ELECTRIKE chewed three\n"
	.string "panels' wiring, and I can't fix them\l"
	.string "while the circuit's dead.\p"
	.string "The west office's panel and the one in\n"
	.string "the entrance hall run on the BLUE\l"
	.string "circuit. The middle lab's is GREEN.\p"
	.string "Press the right switch, then re-wire\n"
	.string "the panel. Could you do it for me?$"

HoennSeek_Text_ApprenticeWaiting:
	.string "{STR_VAR_1} of the 3 panels are re-wired.\n"
	.string "West and entrance on BLUE, the middle\l"
	.string "lab on GREEN.$"

HoennSeek_Text_ApprenticeThanks:
	.string "All three panels! The whole building\n"
	.string "hums again. Thank you!\p"
	.string "WATTSON gave me these for my first\n"
	.string "big job. They're yours, really.$"

HoennSeek_Text_ApprenticeBagFull:
	.string "Oh, your BAG's full. Come back when\n"
	.string "there's room for two things!$"

HoennSeek_Text_ApprenticeBye:
	.string "I'm off to tell WATTSON. He'll laugh,\n"
	.string "I bet!$"

HoennSeek_Text_PanelChewed:
	.string "A control panel. Its wiring has been\n"
	.string "chewed through.$"

HoennSeek_Text_PanelDead:
	.string "Sparks fly! This panel's circuit isn't\n"
	.string "live right now.$"

HoennSeek_Text_PanelRewired:
	.string "{PLAYER} re-wired the panel.\n"
	.string "The lights flicker on!$"

HoennSeek_Text_PanelAllDone:
	.string "That's all three panels. WATTSON's\n"
	.string "apprentice should hear about this.$"

HoennSeek_Text_PanelFixed:
	.string "The panel hums. Its wiring is new.$"

@ ================================================================ Line H-5b
@ MAUVILLE: H41 RYDEL's record, H42 the bard's song (Dec 13). Code in
@ src/hoenn_stories_hoenn.c (H41 / H42 sections).

@ ---------------------------------------------------------------- H41
@ RYDEL's CYCLING ROAD board. Emerald's ROUTE 110 challenge (north gate on the
@ MACH BIKE, down to the biker by the south gate) times each run; once RYDEL
@ has shown you his board, FinishCyclingRoadChallenge keeps your last run for
@ him (HoennRydelRunDone). Bring it to him: this week's target gives a prize
@ once a week, and beating both his records gives the PONYTA DOLL.
@ Hook: one call in MauvilleCity_BikeShop_EventScript_Rydel, after faceplayer.
@ It returns (RYDEL's own bike talk follows) unless it ends the talk.

HoennSeek_EventScript_RydelBoard::
	goto_if_unset FLAG_HOENN_STAMP_GYM_3, HoennSeek_EventScript_StoryReturn
	goto_if_set FLAG_HOENN_RYDEL_TOLD, HoennSeek_EventScript_RydelJudge
	special HoennRydelBufferBoard
	msgbox HoennSeek_Text_RydelIntro, MSGBOX_DEFAULT
	setflag FLAG_HOENN_RYDEL_TOLD
	release
	end
HoennSeek_EventScript_RydelJudge:
	specialvar VAR_RESULT, HoennRydelJudge
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_RydelNoRun
	msgbox HoennSeek_Text_RydelRun, MSGBOX_DEFAULT
	call_if_eq VAR_0x8006, TRUE, HoennSeek_EventScript_RydelNewTime
	call_if_eq VAR_0x8007, TRUE, HoennSeek_EventScript_RydelNewClean
	goto_if_eq VAR_0x8005, TRUE, HoennSeek_EventScript_RydelPrize
	goto_if_eq VAR_0x8006, TRUE, HoennSeek_EventScript_RydelDoll
	goto_if_eq VAR_0x8007, TRUE, HoennSeek_EventScript_RydelDoll
	goto_if_set FLAG_HOENN_WEEKLY_RYDEL_PRIZE, HoennSeek_EventScript_RydelAlreadyPrize
	special HoennRydelBufferBoard
	msgbox HoennSeek_Text_RydelMissed, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_RydelDoll
HoennSeek_EventScript_RydelAlreadyPrize:
	msgbox HoennSeek_Text_RydelAlreadyPrize, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_RydelDoll
HoennSeek_EventScript_RydelNoRun:
	goto_if_unset FLAG_HOENN_RYDEL_REC_TIME, HoennSeek_EventScript_RydelShowBoard
	goto_if_unset FLAG_HOENN_RYDEL_REC_CLEAN, HoennSeek_EventScript_RydelShowBoard
	goto_if_unset FLAG_HOENN_RYDEL_DOLL, HoennSeek_EventScript_RydelDoll
HoennSeek_EventScript_RydelShowBoard:
	special HoennRydelBufferBoard
	goto_if_set FLAG_HOENN_WEEKLY_RYDEL_PRIZE, HoennSeek_EventScript_RydelBoardDone
	msgbox HoennSeek_Text_RydelBoard, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_RydelBoardDone:
	msgbox HoennSeek_Text_RydelBoardDone, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_RydelNewTime:
	msgbox HoennSeek_Text_RydelNewTime, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_RydelNewClean:
	msgbox HoennSeek_Text_RydelNewClean, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_RydelPrize:
	special HoennRydelBufferBoard
	msgbox HoennSeek_Text_RydelTargetMet, MSGBOX_DEFAULT
	specialvar VAR_0x8004, HoennRydelWeeklyItem
	giveitem VAR_0x8004
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_RydelBagFull
	setflag FLAG_HOENN_WEEKLY_RYDEL_PRIZE
HoennSeek_EventScript_RydelDoll:
	goto_if_unset FLAG_HOENN_RYDEL_REC_TIME, HoennSeek_EventScript_RydelEnd
	goto_if_unset FLAG_HOENN_RYDEL_REC_CLEAN, HoennSeek_EventScript_RydelEnd
	goto_if_set FLAG_HOENN_RYDEL_DOLL, HoennSeek_EventScript_RydelEnd
	msgbox HoennSeek_Text_RydelBothRecords, MSGBOX_DEFAULT
	givedecoration DECOR_PONYTA_DOLL
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_RydelDollNoRoom
	setflag FLAG_HOENN_RYDEL_DOLL
	msgbox HoennSeek_Text_RydelDollGiven, MSGBOX_DEFAULT
HoennSeek_EventScript_RydelEnd:
	release
	end
HoennSeek_EventScript_RydelBagFull:
	msgbox HoennSeek_Text_RydelBagFull, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_RydelDollNoRoom:
	msgbox HoennSeek_Text_RydelDollNoRoom, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_RydelIntro:
	.string "RYDEL: Say, you look like a rider!\n"
	.string "See my board? CYCLING ROAD times!\p"
	.string "Start at the north gate on a fast\n"
	.string "bike and ride for the south gate.\l"
	.string "The fellow at the end will time you.\p"
	.string "Then come show me your run.\p"
	.string "This week's target is\n"
	.string "{STR_VAR_1} seconds and\l"
	.string "{STR_VAR_2} bumps or fewer.\p"
	.string "Make it and I'll give you {STR_VAR_3}.\p"
	.string "And my own records? 11.0 seconds\n"
	.string "flat out, and 14.0 seconds with\l"
	.string "no bumps at all.\p"
	.string "Beat both and I've got a trophy\n"
	.string "for you!$"
HoennSeek_Text_RydelBoard:
	.string "RYDEL: This week's target is\n"
	.string "{STR_VAR_1} seconds and\l"
	.string "{STR_VAR_2} bumps or fewer.\p"
	.string "The prize is {STR_VAR_3}!$"
HoennSeek_Text_RydelBoardDone:
	.string "RYDEL: You took this week's prize\n"
	.string "already. New target next week!$"
HoennSeek_Text_RydelRun:
	.string "RYDEL: Let's see your run…\p"
	.string "{STR_VAR_1} seconds, {STR_VAR_2} bumps!$"
HoennSeek_Text_RydelMissed:
	.string "RYDEL: Not quite this week's target.\n"
	.string "That's {STR_VAR_1} seconds with\l"
	.string "{STR_VAR_2} bumps or fewer!$"
HoennSeek_Text_RydelAlreadyPrize:
	.string "RYDEL: Good riding! This week's prize\n"
	.string "is yours already, though.$"
HoennSeek_Text_RydelTargetMet:
	.string "RYDEL: That beats this week's target!\n"
	.string "Here, {STR_VAR_3} for you!$"
HoennSeek_Text_RydelNewTime:
	.string "RYDEL: Wait, that's faster than my\n"
	.string "record! I'm writing it on the board!$"
HoennSeek_Text_RydelNewClean:
	.string "RYDEL: Not one bump, and faster than\n"
	.string "my clean run! On the board it goes!$"
HoennSeek_Text_RydelBothRecords:
	.string "RYDEL: Both of my records, gone!\n"
	.string "You've earned the trophy, rider.$"
HoennSeek_Text_RydelDollGiven:
	.string "RYDEL: A PONYTA, the fastest thing\n"
	.string "on four legs. Put it in your base!$"
HoennSeek_Text_RydelBagFull:
	.string "RYDEL: Your BAG is full! Come back\n"
	.string "with room and this run still counts.$"
HoennSeek_Text_RydelDollNoRoom:
	.string "RYDEL: No room for the trophy? Make\n"
	.string "some at your PC and come back.$"

@ ---------------------------------------------------------------- H42
@ The bard's song. MAUVILLE's old man is the bard for one TRAINER ID in five;
@ otherwise a visiting bard stands in the POKéMON CENTER (FLAG_HOENN_HIDE_STORY_BARD,
@ set by HoennUpdateStoriesHoenn). He wants a word from six town signs:
@ reading RUSTBORO's, DEWFORD's, SLATEPORT's, LAVARIDGE's, FORTREE's and LILYCOVE's
@ welcome sign offers three words (VAR_HOENN_BARD_WORDS keeps them). With all six
@ he sings the song (HoennBardBufferVerse) and gives TM111; HOENN SOUND plays it
@ once (radio_segments.json: BARD_SONG).
@ Hooks: one call in MauvilleCity_PokemonCenter_1F_EventScript_Bard after
@ faceplayer (returns once the song is done: his own song follows), and one
@ call at the top of each town sign's script.

HoennSeek_EventScript_BardStory::
	goto_if_set FLAG_HOENN_BARD_DONE, HoennSeek_EventScript_StoryReturn
	goto_if_set FLAG_HOENN_BARD_TOLD, HoennSeek_EventScript_BardWords
	msgbox HoennSeek_Text_BardAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_BARD_TOLD
	release
	end
HoennSeek_EventScript_BardWords:
	specialvar VAR_RESULT, HoennBardWordCount
	goto_if_eq VAR_RESULT, HOENN_BARD_TOWN_COUNT, HoennSeek_EventScript_BardWrite
	msgbox HoennSeek_Text_BardWaiting, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_BardWrite:
	msgbox HoennSeek_Text_BardAllWords, MSGBOX_DEFAULT
	call HoennSeek_EventScript_BardSing
	msgbox HoennSeek_Text_BardThanks, MSGBOX_DEFAULT
	giveitem ITEM_TM111
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_BardBagFull
	setflag FLAG_HOENN_BARD_DONE
	msgbox HoennSeek_Text_BardRadio, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_BardBagFull:
	msgbox HoennSeek_Text_BardBagFull, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_BardSing:
	playse SE_M_SING
	setvar VAR_0x8004, 0
	special HoennBardBufferVerse
	msgbox HoennSeek_Text_BardVerse1, MSGBOX_DEFAULT
	waitse
	playse SE_M_SING
	setvar VAR_0x8004, 1
	special HoennBardBufferVerse
	msgbox HoennSeek_Text_BardVerse2, MSGBOX_DEFAULT
	waitse
	return

@ The visiting bard (only when MAUVILLE's old man isn't the bard).
HoennSeek_EventScript_VisitingBard::
	lock
	faceplayer
	call HoennSeek_EventScript_BardStory
	msgbox HoennSeek_Text_BardAgain, MSGBOX_DEFAULT
	call HoennSeek_EventScript_BardSing
	release
	end

@ The town signs: VAR_0x8004 = the town (RUSTBORO 0 … LILYCOVE 5).
HoennSeek_EventScript_BardSignRustboro::
	setvar VAR_0x8004, 0
	goto HoennSeek_EventScript_BardSign
HoennSeek_EventScript_BardSignDewford::
	setvar VAR_0x8004, 1
	goto HoennSeek_EventScript_BardSign
HoennSeek_EventScript_BardSignSlateport::
	setvar VAR_0x8004, 2
	goto HoennSeek_EventScript_BardSign
HoennSeek_EventScript_BardSignLavaridge::
	setvar VAR_0x8004, 3
	goto HoennSeek_EventScript_BardSign
HoennSeek_EventScript_BardSignFortree::
	setvar VAR_0x8004, 4
	goto HoennSeek_EventScript_BardSign
HoennSeek_EventScript_BardSignLilycove::
	setvar VAR_0x8004, 5
	goto HoennSeek_EventScript_BardSign

HoennSeek_EventScript_BardSign:
	goto_if_unset FLAG_HOENN_BARD_TOLD, HoennSeek_EventScript_StoryReturn
	goto_if_set FLAG_HOENN_BARD_DONE, HoennSeek_EventScript_StoryReturn
	specialvar VAR_RESULT, HoennBardTownHasWord
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_StoryReturn
	lockall
	msgbox HoennSeek_Text_BardSignPick, MSGBOX_DEFAULT
	switch VAR_0x8004
	case 0, HoennSeek_EventScript_BardMenuRustboro
	case 1, HoennSeek_EventScript_BardMenuDewford
	case 2, HoennSeek_EventScript_BardMenuSlateport
	case 3, HoennSeek_EventScript_BardMenuLavaridge
	case 4, HoennSeek_EventScript_BardMenuFortree
	case 5, HoennSeek_EventScript_BardMenuLilycove
	releaseall
	return
HoennSeek_EventScript_BardMenuRustboro:
	dynmultichoice 19, 6, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_BardWordRustboro1, HoennSeek_Text_BardWordRustboro2, HoennSeek_Text_BardWordRustboro3
	goto HoennSeek_EventScript_BardPicked
HoennSeek_EventScript_BardMenuDewford:
	dynmultichoice 19, 6, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_BardWordDewford1, HoennSeek_Text_BardWordDewford2, HoennSeek_Text_BardWordDewford3
	goto HoennSeek_EventScript_BardPicked
HoennSeek_EventScript_BardMenuSlateport:
	dynmultichoice 19, 6, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_BardWordSlateport1, HoennSeek_Text_BardWordSlateport2, HoennSeek_Text_BardWordSlateport3
	goto HoennSeek_EventScript_BardPicked
HoennSeek_EventScript_BardMenuLavaridge:
	dynmultichoice 19, 6, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_BardWordLavaridge1, HoennSeek_Text_BardWordLavaridge2, HoennSeek_Text_BardWordLavaridge3
	goto HoennSeek_EventScript_BardPicked
HoennSeek_EventScript_BardMenuFortree:
	dynmultichoice 19, 6, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_BardWordFortree1, HoennSeek_Text_BardWordFortree2, HoennSeek_Text_BardWordFortree3
	goto HoennSeek_EventScript_BardPicked
HoennSeek_EventScript_BardMenuLilycove:
	dynmultichoice 19, 6, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_BardWordLilycove1, HoennSeek_Text_BardWordLilycove2, HoennSeek_Text_BardWordLilycove3
HoennSeek_EventScript_BardPicked:
	goto_if_ge VAR_RESULT, 3, HoennSeek_EventScript_BardSignLater
	specialvar VAR_RESULT, HoennBardSetWord
	goto_if_eq VAR_RESULT, HOENN_BARD_TOWN_COUNT, HoennSeek_EventScript_BardSignAll
	msgbox HoennSeek_Text_BardSignNoted, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_BardSignAll:
	msgbox HoennSeek_Text_BardSignAll, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_BardSignLater:
	msgbox HoennSeek_Text_BardSignLater, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_Text_BardAsk:
	.string "Ah, a TRAINER! I'm a bard without\n"
	.string "a song. My last one wore out.\p"
	.string "I'd sing about you, if I had the\n"
	.string "words. Help an old bard out?\p"
	.string "Read the welcome signs in RUSTBORO,\n"
	.string "DEWFORD, SLATEPORT, LAVARIDGE,\l"
	.string "FORTREE and LILYCOVE.\p"
	.string "Pick one word about each town,\n"
	.string "and bring me all six!$"
HoennSeek_Text_BardWaiting:
	.string "You've got {STR_VAR_1} of my six words.\p"
	.string "Signs still to read:\n"
	.string "{STR_VAR_2}.$"
HoennSeek_Text_BardAllWords:
	.string "All six words! Oh, this one sings\n"
	.string "itself. Listen!$"
HoennSeek_Text_BardVerse1:
	.string "{EMOJI_NOTE} The {STR_VAR_1} of RUSTBORO\n"
	.string "watched {PLAYER} pass by,\p"
	.string "the {STR_VAR_2} of DEWFORD\n"
	.string "heard a TRAINER's cry,\p"
	.string "the {STR_VAR_3} of SLATEPORT\n"
	.string "waved a long goodbye… {EMOJI_NOTE}$"
HoennSeek_Text_BardVerse2:
	.string "{EMOJI_NOTE} The {STR_VAR_1} of LAVARIDGE\n"
	.string "kept {PLAYER} warm,\p"
	.string "the {STR_VAR_2} of FORTREE\n"
	.string "rode out the storm,\p"
	.string "the {STR_VAR_3} of LILYCOVE\n"
	.string "sang along till morn! {EMOJI_NOTE}$"
HoennSeek_Text_BardThanks:
	.string "My best song in years! Take this.\n"
	.string "ENCORE, for a song worth repeating.$"
HoennSeek_Text_BardRadio:
	.string "I'm sending it to HOENN SOUND, too.\n"
	.string "Listen for it on your POKéGEAR!$"
HoennSeek_Text_BardBagFull:
	.string "Your BAG's too full for my thanks!\n"
	.string "Make room and come hear it again.$"
HoennSeek_Text_BardAgain:
	.string "Here's your song again! Every word\n"
	.string "still rings true.$"
HoennSeek_Text_BardSignPick:
	.string "The bard wanted a word about this\n"
	.string "town for his song. Which one?$"
HoennSeek_Text_BardSignNoted:
	.string "{PLAYER} noted down “{STR_VAR_1}.”\n"
	.string "That's {STR_VAR_2} of the six words.$"
HoennSeek_Text_BardSignAll:
	.string "{PLAYER} noted down “{STR_VAR_1}.”\p"
	.string "That's all six! Time to see the bard\n"
	.string "in MAUVILLE's POKéMON CENTER.$"
HoennSeek_Text_BardSignLater:
	.string "{PLAYER} decided to think it over.$"

HoennSeek_Text_BardWordRustboro1::
	.string "STONES$"
HoennSeek_Text_BardWordRustboro2::
	.string "SCHOOL$"
HoennSeek_Text_BardWordRustboro3::
	.string "LABS$"
HoennSeek_Text_BardWordDewford1::
	.string "WAVES$"
HoennSeek_Text_BardWordDewford2::
	.string "CAVE$"
HoennSeek_Text_BardWordDewford3::
	.string "TRENDS$"
HoennSeek_Text_BardWordSlateport1::
	.string "MARKET$"
HoennSeek_Text_BardWordSlateport2::
	.string "HARBOR$"
HoennSeek_Text_BardWordSlateport3::
	.string "MUSEUM$"
HoennSeek_Text_BardWordLavaridge1::
	.string "SPRINGS$"
HoennSeek_Text_BardWordLavaridge2::
	.string "ASH$"
HoennSeek_Text_BardWordLavaridge3::
	.string "VOLCANO$"
HoennSeek_Text_BardWordFortree1::
	.string "TREETOPS$"
HoennSeek_Text_BardWordFortree2::
	.string "FEATHERS$"
HoennSeek_Text_BardWordFortree3::
	.string "BRIDGES$"
HoennSeek_Text_BardWordLilycove1::
	.string "CONTESTS$"
HoennSeek_Text_BardWordLilycove2::
	.string "SEASIDE$"
HoennSeek_Text_BardWordLilycove3::
	.string "STORE$"

@ =============================================================================
@ Hoenn ends of the Kanto stories K26, K27 and K29 (Dec 13). The Kanto thread
@ builds the Kanto ends in hoenn_stories_kanto.inc; the hand-off flags are in
@ hoenn_events_2_3.h ("set by Kanto" marks the ones its scripts set).
@ =============================================================================

@ ---- K26: BILL & LANETTE's link ---------------------------------------------
@ One `call` in LANETTE's script after faceplayer; it returns unless she spoke.
HoennSeek_EventScript_LanetteLink::
	goto_if_unset FLAG_HOENN_LINK_DISK, HoennSeek_EventScript_StoryReturn
	goto_if_set FLAG_HOENN_LINK_REWARD, HoennSeek_EventScript_StoryReturn
	goto_if_set FLAG_HOENN_LINK_DONE, HoennSeek_EventScript_LanetteLinkReward
	goto_if_set FLAG_HOENN_LINK_BILL_HALF, HoennSeek_EventScript_LanetteLinkHerHalf
	goto_if_set FLAG_HOENN_LINK_TESTED, HoennSeek_EventScript_LanetteLinkWaiting
	msgbox HoennSeek_Text_LanetteLinkDisk, MSGBOX_DEFAULT
	closemessage
	playse SE_PC_LOGIN
	waitse
	playse SE_PC_OFF
	waitse
	msgbox HoennSeek_Text_LanetteLinkStuck, MSGBOX_DEFAULT
	setflag FLAG_HOENN_LINK_TESTED
	release
	end
HoennSeek_EventScript_LanetteLinkWaiting:
	msgbox HoennSeek_Text_LanetteLinkWaiting, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_LanetteLinkHerHalf:
	msgbox HoennSeek_Text_LanetteLinkHerHalf, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_LanetteLinkReward:
	msgbox HoennSeek_Text_LanetteLinkThanks, MSGBOX_DEFAULT
	giveitem ITEM_DUBIOUS_DISC
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_HOENN_LINK_REWARD
	msgbox HoennSeek_Text_LanetteLinkAfter, MSGBOX_DEFAULT
	release
	end

@ LANETTE's PC (both bg events): the DITTO's second half, once BILL's half is out.
HoennSeek_EventScript_LanettePC::
	goto_if_unset FLAG_HOENN_LINK_BILL_HALF, Route114_LanettesHouse_EventScript_PC
	goto_if_set FLAG_HOENN_LINK_DONE, Route114_LanettesHouse_EventScript_PC
	lockall
	msgbox HoennSeek_Text_LanettePCDitto, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_DITTO, CRY_MODE_NORMAL
	waitmoncry
	setvar VAR_0x8004, SPECIES_DITTO
	special HoennSetupScaledWildBattle
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, HoennSeek_EventScript_LanettePCDittoOut
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, HoennSeek_EventScript_LanettePCDittoOut
	msgbox HoennSeek_Text_LanettePCDittoStays, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_LanettePCDittoOut:
	setflag FLAG_HOENN_LINK_DONE
	msgbox HoennSeek_Text_LanettePCDittoOut, MSGBOX_DEFAULT
	releaseall
	end

@ ---- K27: the fan club feud (SLATEPORT's side) -------------------------------
@ One `call` in SLATEPORT's chairman's script after faceplayer, before his
@ contest check; it returns unless he spoke about the feud.
HoennSeek_EventScript_ChairmanFeud::
	switch VAR_HOENN_FEUD
	case HOENN_FEUD_LETTER_1, HoennSeek_EventScript_ChairmanFeudLetter1
	case HOENN_FEUD_REPLY_1, HoennSeek_EventScript_ChairmanFeudWaiting
	case HOENN_FEUD_LETTER_2, HoennSeek_EventScript_ChairmanFeudLetter2
	case HOENN_FEUD_SHOWN, HoennSeek_EventScript_ChairmanFeudWaiting
	case HOENN_FEUD_SPEECHLESS, HoennSeek_EventScript_ChairmanFeudWaiting
	case HOENN_FEUD_DONE, HoennSeek_EventScript_ChairmanFeudDone
	return
HoennSeek_EventScript_ChairmanFeudLetter1:
	msgbox HoennSeek_Text_ChairmanFeudLetter1, MSGBOX_DEFAULT
	setvar VAR_HOENN_FEUD, HOENN_FEUD_REPLY_1
	release
	end
HoennSeek_EventScript_ChairmanFeudWaiting:
	msgbox HoennSeek_Text_ChairmanFeudWaiting, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ChairmanFeudLetter2:
	msgbox HoennSeek_Text_ChairmanFeudLetter2, MSGBOX_DEFAULT
	specialvar VAR_RESULT, GetLeadMonFriendshipScore
	goto_if_ne VAR_RESULT, FRIENDSHIP_MAX, HoennSeek_EventScript_ChairmanFeudNotYet
	special HoennFeudRecordLead
	msgbox HoennSeek_Text_ChairmanFeudShown, MSGBOX_DEFAULT
	setvar VAR_HOENN_FEUD, HOENN_FEUD_SHOWN
	release
	end
HoennSeek_EventScript_ChairmanFeudNotYet:
	msgbox HoennSeek_Text_ChairmanFeudNotYet, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ChairmanFeudDone:
	goto_if_set FLAG_HOENN_FEUD_SCARVES, HoennSeek_EventScript_StoryReturn
	msgbox HoennSeek_Text_ChairmanFeudDone, MSGBOX_DEFAULT
	clearflag FLAG_RECEIVED_YELLOW_SCARF
	clearflag FLAG_RECEIVED_GREEN_SCARF
	clearflag FLAG_RECEIVED_PINK_SCARF
	clearflag FLAG_RECEIVED_BLUE_SCARF
	clearflag FLAG_RECEIVED_RED_SCARF
	setvar VAR_SLATEPORT_FAN_CLUB_STATE, 1
	setflag FLAG_HOENN_FEUD_SCARVES
	release
	end

@ ---- K29: COZMO's moon rock (FALLARBOR's side) ------------------------------
@ One `call` in COZMO's after-meteorite talk (hoenn_gyms.inc); returns unless he spoke.
HoennSeek_EventScript_CozmoMoonRock::
	goto_if_set FLAG_HOENN_COZMO_DONE, HoennSeek_EventScript_StoryReturn
	goto_if_set FLAG_HOENN_COZMO_HOME, HoennSeek_EventScript_CozmoMoonRockHome
	goto_if_set FLAG_HOENN_COZMO_TRIP, HoennSeek_EventScript_StoryReturn
#if !HOENN_K29_KANTO_BUILT
	return @ the Kanto end isn't built yet: he stays home (constants/hoenn_events_2_3.h)
#endif
	msgbox HoennSeek_Text_CozmoMoonRockOff, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HOENN_COZMO_TRIP
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end
HoennSeek_EventScript_CozmoMoonRockHome:
	msgbox HoennSeek_Text_CozmoMoonRockHome, MSGBOX_DEFAULT
	giveitem ITEM_COMET_SHARD
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	giveitem ITEM_MOON_STONE
	setflag FLAG_HOENN_COZMO_DONE
	msgbox HoennSeek_Text_CozmoMoonRockAfter, MSGBOX_DEFAULT
	release
	end

@ COZMO's wife (her hint wrapper's `first`): while he's away.
HoennSeek_EventScript_CozmoWifeTrip::
	goto_if_unset FLAG_HOENN_COZMO_TRIP, HoennSeek_EventScript_StoryReturn
	goto_if_set FLAG_HOENN_COZMO_HOME, HoennSeek_EventScript_StoryReturn
	msgbox HoennSeek_Text_CozmoWifeTrip, MSGBOX_NPC
	end

@ The display cabinet in COZMO's house.
HoennSeek_EventScript_CozmoDisplay::
	goto_if_set FLAG_HOENN_COZMO_DONE, HoennSeek_EventScript_CozmoDisplayBuilt
	msgbox HoennSeek_Text_CozmoDisplayBefore, MSGBOX_SIGN
	end
HoennSeek_EventScript_CozmoDisplayBuilt:
	msgbox HoennSeek_Text_CozmoDisplayBuilt, MSGBOX_SIGN
	end

HoennSeek_Text_LanetteLinkDisk:
	.string "LANETTE: Is that BILL's link disk?\n"
	.string "He really sent it all this way!\p"
	.string "If this works, a box stored in KANTO\n"
	.string "could be opened right here in HOENN.\p"
	.string "Let's try a test transfer.$"
HoennSeek_Text_LanetteLinkStuck:
	.string "…Oh, no. Something went in, but\n"
	.string "only half of it came out.\p"
	.string "It's a DITTO! It crawled into the\n"
	.string "machine and got stuck halfway.\p"
	.string "Half of it is still in BILL's PC.\n"
	.string "Could you get BILL to free his half?\p"
	.string "Then we can coax mine out.$"
HoennSeek_Text_LanetteLinkWaiting:
	.string "LANETTE: Half a DITTO is still\n"
	.string "in BILL's PC in GOLDENROD.\p"
	.string "Once his half is free, come back\n"
	.string "and we'll get the rest out of mine.$"
HoennSeek_Text_LanetteLinkHerHalf:
	.string "LANETTE: BILL wrote! His half is out.\p"
	.string "The other half is in my PC now.\n"
	.string "Go ahead and check it.$"
HoennSeek_Text_LanettePCDitto:
	.string "The screen is wobbling…\p"
	.string "Half a DITTO squeezes out of the PC!$"
HoennSeek_Text_LanettePCDittoStays:
	.string "The DITTO slipped back into the PC.$"
HoennSeek_Text_LanettePCDittoOut:
	.string "The PC's screen settles down.\n"
	.string "The link between the two PCs is clear.$"
HoennSeek_Text_LanetteLinkThanks:
	.string "LANETTE: The link works! I can see\n"
	.string "BILL's boxes from here.\p"
	.string "That DITTO left this behind in the\n"
	.string "machine. I think you should have it.$"
HoennSeek_Text_LanetteLinkAfter:
	.string "BILL says it's a DUBIOUS DISC.\n"
	.string "With PORYGON2, it does something odd.$"

HoennSeek_Text_ChairmanFeudLetter1:
	.string "CHAIRMAN: A letter from VERMILION's\n"
	.string "fan club? Let me see…\p"
	.string "“Our club is the oldest and the best.”\n"
	.string "Hmph! The nerve of that man!\p"
	.string "We were pen pals once, you know.\n"
	.string "Now he thinks his club is the real one.\p"
	.string "Take my reply back to him. I've told\n"
	.string "him our members are better groomed!$"
HoennSeek_Text_ChairmanFeudWaiting:
	.string "CHAIRMAN: Has VERMILION's chairman\n"
	.string "come to his senses yet? Hmph!$"
HoennSeek_Text_ChairmanFeudLetter2:
	.string "CHAIRMAN: Another letter? He says his\n"
	.string "members groom their POKéMON best.\p"
	.string "Then show me! Let me see the POKéMON\n"
	.string "you care for most.$"
HoennSeek_Text_ChairmanFeudNotYet:
	.string "Hmm… It likes you, but not with all\n"
	.string "its heart yet.\p"
	.string "Come back with a POKéMON that would\n"
	.string "follow you anywhere.$"
HoennSeek_Text_ChairmanFeudShown:
	.string "Magnificent! A coat like that only\n"
	.string "comes from real devotion.\p"
	.string "Let VERMILION's chairman see THIS\n"
	.string "and tell me he has better!$"
HoennSeek_Text_ChairmanFeudDone:
	.string "CHAIRMAN: We met on the ferry, and\n"
	.string "swapped portraits. Old friends again!\p"
	.string "In that spirit, my scarves are on\n"
	.string "offer again. Show me how your\l"
	.string "POKéMON are growing!$"

HoennSeek_Text_CozmoMoonRockOff:
	.string "COZMO: Oh, {PLAYER}! I've been reading\n"
	.string "about MT. MOON in KANTO.\p"
	.string "They say its rocks fell from the sky,\n"
	.string "just like METEOR FALLS'.\p"
	.string "I simply have to compare them!\n"
	.string "I'm off to KANTO right away!$"
HoennSeek_Text_CozmoWifeTrip:
	.string "My husband went off to MT. MOON in\n"
	.string "KANTO. He hasn't written since.\p"
	.string "I do hope he hasn't gotten lost in\n"
	.string "a cave again…$"
HoennSeek_Text_CozmoMoonRockHome:
	.string "COZMO: {PLAYER}! Thanks to you,\n"
	.string "I saw the CLEFAIRY dance!\p"
	.string "And look, I've built a little display\n"
	.string "of both kinds of rock.\p"
	.string "Please take these, with my thanks.$"
HoennSeek_Text_CozmoMoonRockAfter:
	.string "COZMO: The MOON STONE came from\n"
	.string "the CLEFAIRY's square. Fitting, no?$"
HoennSeek_Text_CozmoDisplayBefore:
	.string "Rock samples, each one labeled in\n"
	.string "COZMO's tidy handwriting.$"
HoennSeek_Text_CozmoDisplayBuilt:
	.string "“METEOR FALLS” and “MT. MOON”\n"
	.string "rocks sit side by side.\p"
	.string "The label says: “Same sky,\n"
	.string "different landings.”$"

@ A `goto` target that returns from the `call` that got here.
@ ================================================================ Line H-6
@ VERDANTURF, ROUTES 111-112, 117: H43 the VOLBEAT light show, H45 the
@ WINSTRATES' anniversary, H46 the cable car's day off (Dec 13). Code in
@ src/hoenn_stories_hoenn.c (H43 / H46 sections).

@ ---------------------------------------------------------------- H43
@ FRIDAY nights over ROUTE 117's north pond. The day-care yard's four
@ Pokémon objects become the dancers (HoennVolbeatShowPrepare); the fourth is
@ the VOLBEAT on the bank that can't light up. The PRETTY PETAL's owner dusts
@ a flower with SILVERPOWDER for it; once its tail is lit she gives TM114.
@ Hooks: ROUTE 117's yard objects run Route117YardMon (their usual talk when
@ the show isn't on); one call in the PRETTY PETAL owner's script.

HoennSeek_EventScript_Route117YardMon::
	specialvar VAR_RESULT, HoennVolbeatShowRole
	goto_if_eq VAR_RESULT, HOENN_VOLBEAT_ROLE_NONE, HoennSeek_EventScript_OWMon
	goto_if_eq VAR_RESULT, HOENN_VOLBEAT_ROLE_DIM, HoennSeek_EventScript_VolbeatDim
	lock
	special HoennOWMonCry
	msgbox HoennSeek_Text_VolbeatDancerSound, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_VolbeatDancer, MSGBOX_DEFAULT
	waitmoncry
	release
	end
HoennSeek_EventScript_VolbeatDim:
	lock
	faceplayer
	special HoennOWMonCry
	goto_if_set FLAG_HOENN_VOLBEAT_DONE, HoennSeek_EventScript_VolbeatLit
	msgbox HoennSeek_Text_VolbeatDimSound, MSGBOX_DEFAULT
	waitmoncry
	setflag FLAG_HOENN_VOLBEAT_MET
	goto_if_set FLAG_HOENN_VOLBEAT_FLOWER, HoennSeek_EventScript_VolbeatGiveFlower
	msgbox HoennSeek_Text_VolbeatDim, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_VolbeatGiveFlower:
	msgbox HoennSeek_Text_VolbeatHoldFlower, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_VolbeatNotYet
	msgbox HoennSeek_Text_VolbeatSniffs, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_WHITE
	setflag FLAG_HOENN_VOLBEAT_DONE
	setobjectmovementtype LOCALID_HOENN_YARD_MON_4, MOVEMENT_TYPE_WALK_IN_PLACE_RIGHT
	delay 30
	fadescreenswapbuffers FADE_FROM_WHITE
	playmoncry SPECIES_VOLBEAT, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_VolbeatLitUp, MSGBOX_DEFAULT
	waitmoncry
	release
	end
HoennSeek_EventScript_VolbeatNotYet:
	msgbox HoennSeek_Text_VolbeatNotYet, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_VolbeatLit:
	msgbox HoennSeek_Text_VolbeatDancerSound, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_VolbeatLit, MSGBOX_DEFAULT
	waitmoncry
	release
	end

HoennSeek_EventScript_PetalVolbeatFlower::
	goto_if_set FLAG_HOENN_VOLBEAT_REWARD, HoennSeek_EventScript_StoryReturn
	goto_if_set FLAG_HOENN_VOLBEAT_DONE, HoennSeek_EventScript_PetalVolbeatReward
	goto_if_set FLAG_HOENN_VOLBEAT_FLOWER, HoennSeek_EventScript_PetalVolbeatWaiting
	goto_if_unset FLAG_HOENN_VOLBEAT_MET, HoennSeek_EventScript_StoryReturn
	msgbox HoennSeek_Text_PetalVolbeatAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_VOLBEAT_FLOWER
	msgbox HoennSeek_Text_PetalVolbeatFlower, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_PetalVolbeatWaiting:
	msgbox HoennSeek_Text_PetalVolbeatWaiting, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_PetalVolbeatReward:
	msgbox HoennSeek_Text_PetalVolbeatThanks, MSGBOX_DEFAULT
	giveitem ITEM_TM114
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	setflag FLAG_HOENN_VOLBEAT_REWARD
	msgbox HoennSeek_Text_PetalVolbeatAfter, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- H45
@ The WINSTRATES' anniversary. Once you've beaten the four on ROUTE 111,
@ VICTOR says their son (training in KANTO) wrote, but the letter went to
@ VERMILION's port; the office's woman gives it to you, VICTOR reads it and
@ gives a WIDE LENS. From then on the family takes you on, all four back to
@ back, once a week (story trainers PABLO_2..5, progress ladder).
@ Hooks: one call in VICTOR's script (VAR_0x8008 is his local ID, which
@ Route111_WinstrateFamilysHouse_EventScript_FaceOriginalDirection uses), one
@ in the VERMILION port woman's script, before her own.

HoennSeek_EventScript_WinstrateVictor::
	goto_if_not_defeated TRAINER_VICKY, HoennSeek_EventScript_StoryReturn
	goto_if_set FLAG_HOENN_WINSTRATE_DONE, HoennSeek_EventScript_WinstrateMatch
	goto_if_set FLAG_HOENN_WINSTRATE_LETTER, HoennSeek_EventScript_WinstrateDeliver
	goto_if_set FLAG_HOENN_WINSTRATE_TOLD, HoennSeek_EventScript_WinstrateWaiting
	msgbox HoennSeek_Text_WinstrateTold, MSGBOX_DEFAULT
	setflag FLAG_HOENN_WINSTRATE_TOLD
	goto Route111_WinstrateFamilysHouse_EventScript_FaceOriginalDirection
HoennSeek_EventScript_WinstrateWaiting:
	msgbox HoennSeek_Text_WinstrateWaiting, MSGBOX_DEFAULT
	goto Route111_WinstrateFamilysHouse_EventScript_FaceOriginalDirection
HoennSeek_EventScript_WinstrateDeliver:
	msgbox HoennSeek_Text_WinstrateRead, MSGBOX_DEFAULT
	checkitemspace ITEM_WIDE_LENS
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	giveitem ITEM_WIDE_LENS
	setflag FLAG_HOENN_WINSTRATE_DONE
	msgbox HoennSeek_Text_WinstrateAfter, MSGBOX_DEFAULT
	goto Route111_WinstrateFamilysHouse_EventScript_FaceOriginalDirection
HoennSeek_EventScript_WinstrateMatch:
	goto_if_set FLAG_HOENN_WEEKLY_WINSTRATES, HoennSeek_EventScript_WinstrateNextWeek
	msgbox HoennSeek_Text_WinstrateAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_WinstrateDecline
	msgbox HoennSeek_Text_WinstrateVictor, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_PABLO_2
	trainerbattle_no_intro TRAINER_PABLO_2, HoennSeek_Text_WinstrateVictorDefeat
	msgbox HoennSeek_Text_WinstrateVictoria, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_PABLO_3
	trainerbattle_no_intro TRAINER_PABLO_3, HoennSeek_Text_WinstrateVictoriaDefeat
	msgbox HoennSeek_Text_WinstrateVivi, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_PABLO_4
	trainerbattle_no_intro TRAINER_PABLO_4, HoennSeek_Text_WinstrateViviDefeat
	msgbox HoennSeek_Text_WinstrateVicky, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_PABLO_5
	trainerbattle_no_intro TRAINER_PABLO_5, HoennSeek_Text_WinstrateVickyDefeat
	setflag FLAG_HOENN_WEEKLY_WINSTRATES
	setvar VAR_0x8008, LOCALID_WINSTRATE_HOUSE_VICTOR
	msgbox HoennSeek_Text_WinstrateWon, MSGBOX_DEFAULT
	goto Route111_WinstrateFamilysHouse_EventScript_FaceOriginalDirection
HoennSeek_EventScript_WinstrateDecline:
	msgbox HoennSeek_Text_WinstrateDecline, MSGBOX_DEFAULT
	goto Route111_WinstrateFamilysHouse_EventScript_FaceOriginalDirection
HoennSeek_EventScript_WinstrateNextWeek:
	msgbox HoennSeek_Text_WinstrateNextWeek, MSGBOX_DEFAULT
	goto Route111_WinstrateFamilysHouse_EventScript_FaceOriginalDirection

HoennSeek_EventScript_PortWinstrateLetter::
	goto_if_unset FLAG_HOENN_WINSTRATE_TOLD, HoennSeek_EventScript_StoryReturn
	goto_if_set FLAG_HOENN_WINSTRATE_LETTER, HoennSeek_EventScript_StoryReturn
	lock
	faceplayer
	msgbox HoennSeek_Text_PortWinstrate, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message HoennSeek_Text_PortWinstrateGot
	waitfanfare
	waitmessage
	setflag FLAG_HOENN_WINSTRATE_LETTER
	msgbox HoennSeek_Text_PortWinstrateAfter, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- H46
@ On ROUTE 112's rain day (weather_cycles.json) the cable car stops. A
@ mother and daughter wait in MT. CHIMNEY's station; ROUTE 112's attendant
@ lets you ride the staff car up to them. They follow you down JAGGED PASS
@ (FLAG_HOENN_CABLE_LEADING; HoennUpdateStoriesHoenn shows them in ROUTE
@ 112's station, or sends them back up if you leave the way down) and give
@ LAVA COOKIES. Hooks: one call in each station attendant's script.

HoennSeek_EventScript_CableCarClosedBottom::
	specialvar VAR_RESULT, HoennIsCableCarClosed
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryReturn
	goto_if_set FLAG_HOENN_CABLE_DONE, HoennSeek_EventScript_CableClosedBottom
	goto_if_set FLAG_HOENN_CABLE_LEADING, HoennSeek_EventScript_CableClosedBottom
	msgbox HoennSeek_Text_CableStaffCar, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route112_CableCarStation_EventScript_RideCableCar
	msgbox HoennSeek_Text_CableStaffCarNo, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_CableClosedBottom:
	msgbox HoennSeek_Text_CableClosedBottom, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_CableCarClosedTop::
	specialvar VAR_RESULT, HoennIsCableCarClosed
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryReturn
	msgbox HoennSeek_Text_CableClosedTop, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_CableFamilyTop::
	lock
	faceplayer
	msgbox HoennSeek_Text_CableFamilyAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_CableFamilyWait
	msgbox HoennSeek_Text_CableFamilyFollow, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HOENN_CABLE_LEADING
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_CABLE_MOM_TOP
	removeobject LOCALID_HOENN_CABLE_KID_TOP
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox HoennSeek_Text_CableFamilyBehind, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_CableFamilyWait:
	msgbox HoennSeek_Text_CableFamilyWait, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_CableFamilyBottom::
	lock
	faceplayer
	msgbox HoennSeek_Text_CableFamilyThanks, MSGBOX_DEFAULT
	checkitemspace ITEM_LAVA_COOKIE, 6
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	giveitem ITEM_LAVA_COOKIE, 6
	setflag FLAG_HOENN_CABLE_DONE
	clearflag FLAG_HOENN_CABLE_LEADING
	msgbox HoennSeek_Text_CableFamilyBye, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_CABLE_MOM_BOTTOM
	removeobject LOCALID_HOENN_CABLE_KID_BOTTOM
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

HoennSeek_Text_VolbeatDancerSound:
	.string "Bzzt! Bzzzt!$"
HoennSeek_Text_VolbeatDancer:
	.string "{STR_VAR_1} traces bright loops over\n"
	.string "the pond, in time with the others.$"
HoennSeek_Text_VolbeatDimSound:
	.string "Bzz…$"
HoennSeek_Text_VolbeatDim:
	.string "The VOLBEAT watches the others dance.\n"
	.string "Its tail stays dark, however hard it\l"
	.string "tries to light it.$"
HoennSeek_Text_VolbeatHoldFlower:
	.string "The VOLBEAT watches the others dance.\n"
	.string "Hold out the PRETTY PETAL's flower?$"
HoennSeek_Text_VolbeatNotYet:
	.string "You keep the flower for now.$"
HoennSeek_Text_VolbeatSniffs:
	.string "The VOLBEAT sniffs the flower. The\n"
	.string "SILVERPOWDER on it glitters…$"
HoennSeek_Text_VolbeatLitUp:
	.string "The VOLBEAT's tail lit up!\p"
	.string "It flashes in time with the dancers\n"
	.string "over the pond.$"
HoennSeek_Text_VolbeatLit:
	.string "The VOLBEAT's tail glows as bright as\n"
	.string "any over the pond.$"

HoennSeek_Text_PetalVolbeatAsk:
	.string "A VOLBEAT that can't light up? Oh,\n"
	.string "the poor thing!\p"
	.string "Sometimes they only need a little\n"
	.string "something sweet to get going.$"
HoennSeek_Text_PetalVolbeatFlower:
	.string "Here, I'll dust one of my flowers with\n"
	.string "a pinch of SILVERPOWDER.\p"
	.string "Hold it out to the VOLBEAT on a FRIDAY\n"
	.string "night, when they all come out to dance.$"
HoennSeek_Text_PetalVolbeatWaiting:
	.string "Did the VOLBEAT like the flower?\p"
	.string "They only dance over ROUTE 117's pond\n"
	.string "on FRIDAY nights, you know.$"
HoennSeek_Text_PetalVolbeatThanks:
	.string "It lit up? I'm so glad!\p"
	.string "A customer left this with me. It\n"
	.string "suits someone who helps BUG POKéMON.$"
HoennSeek_Text_PetalVolbeatAfter:
	.string "The VOLBEAT will be dancing every\n"
	.string "FRIDAY now. Go and watch them!$"

HoennSeek_Text_WinstrateTold:
	.string "Our son wrote from KANTO for our\n"
	.string "anniversary! At least, he says he did.\p"
	.string "The letter went to VERMILION's port\n"
	.string "instead of here. Ah, the sea mail…\p"
	.string "If you're ever in VERMILION, could you\n"
	.string "ask at the port for it?$"
HoennSeek_Text_WinstrateWaiting:
	.string "Our son's letter is waiting at\n"
	.string "VERMILION's port, in KANTO.$"
HoennSeek_Text_WinstrateRead:
	.string "Our son's letter! Thank you!\p"
	.string "“Happy anniversary! I made it into the\n"
	.string "POKéMON LEAGUE's top hundred!\p"
	.string "Tell VICKY I still use the move she\n"
	.string "taught me. See you all this summer.”\p"
	.string "That boy! Here, please take this.$"
HoennSeek_Text_WinstrateAfter:
	.string "Come by once a week, and the whole\n"
	.string "family will take you on, one after\l"
	.string "another. Our son would like that!$"
HoennSeek_Text_WinstrateAsk:
	.string "This week's family match? All four of\n"
	.string "us, back to back!$"
HoennSeek_Text_WinstrateDecline:
	.string "Ready when you are!$"
HoennSeek_Text_WinstrateNextWeek:
	.string "You beat the whole family this week!\n"
	.string "Come back next week for another go.$"
HoennSeek_Text_WinstrateVictor:
	.string "VICTOR: I'll start!$"
HoennSeek_Text_WinstrateVictorDefeat:
	.string "Still as strong as ever!$"
HoennSeek_Text_WinstrateVictoria:
	.string "VICTORIA: My turn, dear!$"
HoennSeek_Text_WinstrateVictoriaDefeat:
	.string "My, my!$"
HoennSeek_Text_WinstrateVivi:
	.string "VIVI: I've been practicing!$"
HoennSeek_Text_WinstrateViviDefeat:
	.string "Aww, not again!$"
HoennSeek_Text_WinstrateVicky:
	.string "VICKY: Now for the old pro!$"
HoennSeek_Text_WinstrateVickyDefeat:
	.string "Hah! You're the real thing!$"
HoennSeek_Text_WinstrateWon:
	.string "You beat all four of us again!\n"
	.string "Next week we'll be stronger!$"

HoennSeek_Text_PortWinstrate:
	.string "A letter for the WINSTRATES of ROUTE\n"
	.string "111 in HOENN? It came here by mistake.\p"
	.string "You'll take it to them? Thank you!$"
HoennSeek_Text_PortWinstrateGot:
	.string "{PLAYER} got the WINSTRATES' letter!$"
HoennSeek_Text_PortWinstrateAfter:
	.string "HOENN mail and KANTO mail get mixed up\n"
	.string "all the time. The ships look alike!$"

HoennSeek_Text_CableStaffCar:
	.string "The cable car is closed in this rain.\p"
	.string "But a family is stuck at the top, and\n"
	.string "the staff car is going up to see them.\p"
	.string "Would you like to ride along?$"
HoennSeek_Text_CableStaffCarNo:
	.string "We'll run again once the rain stops.$"
HoennSeek_Text_CableClosedBottom:
	.string "The cable car is closed in this rain.\n"
	.string "We'll run again tomorrow.$"
HoennSeek_Text_CableClosedTop:
	.string "The cable car is closed in this rain.\p"
	.string "The only way down today is JAGGED\n"
	.string "PASS, down to ROUTE 112.$"
HoennSeek_Text_CableFamilyAsk:
	.string "We came up to see the crater, and\n"
	.string "then the rain stopped the cable car!\p"
	.string "Do you know the way down? Could we\n"
	.string "follow you?$"
HoennSeek_Text_CableFamilyFollow:
	.string "Thank you! Come on, sweetie. Stay\n"
	.string "close to the TRAINER.$"
HoennSeek_Text_CableFamilyBehind:
	.string "The family will follow you down\n"
	.string "JAGGED PASS to ROUTE 112's station.$"
HoennSeek_Text_CableFamilyWait:
	.string "We'll wait here, then. I hope the rain\n"
	.string "stops soon…$"
HoennSeek_Text_CableFamilyThanks:
	.string "We made it down! My daughter even\n"
	.string "liked the ash. Please, take these.$"
HoennSeek_Text_CableFamilyBye:
	.string "Next time we'll check the weather\n"
	.string "before we go anywhere!$"

@ ================================================================ Line H-7
@ H44 The NUMEL caravan. Every morning until the oasis is found, the last
@ NUMEL of a caravan waits in ROUTE 111's desert (27,66). It's a follow-the-
@ lights path (NUMEL_CARAVAN in data/hoenn/light_paths.json): walk up to it
@ and it plods south through the sandstorm, a stop every six steps, to the
@ dead end below the cliffs (33,102). There it scrapes the sand off a crevice
@ in the east wall (34,102) and goes through. The crevice is a door into
@ ROUTE111_OASIS_HOENN; ROUTE 111's ON_LOAD draws it once it's found, and
@ until then the warp sits on solid rock.

HoennSeek_EventScript_CaravanOnTransition::
	setflag FLAG_HOENN_HIDE_CARAVAN_NUMEL
	goto_if_set FLAG_HOENN_OASIS_FOUND, HoennSeek_EventScript_StoryReturn
	gettimeofday
	goto_if_ne VAR_0x8000, HOENN_TIME_MORNING, HoennSeek_EventScript_StoryReturn
	clearflag FLAG_HOENN_HIDE_CARAVAN_NUMEL
	return

HoennSeek_EventScript_DrawOasisCrevice::
	setmetatile 34, 102, HOENN_METATILE_OASIS_CREVICE, FALSE
	return

HoennSeek_EventScript_CaravanNumel::
	lock
	faceplayer
	playmoncry SPECIES_NUMEL, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_NumelSound, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_CaravanNumel, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_CaravanScatter::
	lockall
	playmoncry SPECIES_NUMEL, CRY_MODE_WEAK
	waitmoncry
	msgbox HoennSeek_Text_CaravanLost, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_CaravanEnd::
	lockall
	applymovement LOCALID_HOENN_CARAVAN_NUMEL, Common_Movement_FaceRight
	waitmovement 0
	playse SE_M_SAND_ATTACK
	waitse
	call HoennSeek_EventScript_DrawOasisCrevice
	special DrawWholeMapView
	playmoncry SPECIES_NUMEL, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_HOENN_CARAVAN_NUMEL, HoennSeek_Movement_NumelIntoCrevice
	waitmovement 0
	removeobject LOCALID_HOENN_CARAVAN_NUMEL
	setflag FLAG_HOENN_OASIS_FOUND
	msgbox HoennSeek_Text_CaravanCrevice, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_Movement_NumelIntoCrevice:
	walk_slow_right
	set_invisible
	step_end

HoennSeek_Text_NumelSound:
	.string "Nuuu…$"
HoennSeek_Text_CaravanNumel:
	.string "The NUMEL is staring south across the\n"
	.string "sand. It looks like it got left behind.$"
HoennSeek_Text_CaravanLost:
	.string "The NUMEL lost sight of {PLAYER} in the\n"
	.string "sandstorm and plodded back the way\l"
	.string "it came.$"
HoennSeek_Text_CaravanCrevice:
	.string "The NUMEL scraped the sand away from a\n"
	.string "crack in the rock and squeezed through!\p"
	.string "There's room for {PLAYER} to follow.$"

@ ================================================================ Line H-8
@ H47 The glassblower's orders. Once you have the SOOT SACK, the ROUTE 113
@ glassblower has one order a week (FLAG_HOENN_WEEKLY_GLASS_ORDER). His five
@ customers take turns, the next one VAR_HOENN_GLASS_DONE % 5:
@   1 LILYCOVE's woman (WHITE FLUTE), 2 FALLARBOR's girl (BLUE FLUTE),
@   3 VERDANTURF's twin (YELLOW FLUTE), 4 FORTREE's man (RED FLUTE),
@   5 MOSSDEEP's woman (BLACK FLUTE).
@ The flute isn't an item: VAR_HOENN_GLASS_ORDER says which one you carry.
@ Each customer's script starts with setvar VAR_0x8004, n + call
@ HoennSeek_EventScript_GlassDelivery, which only speaks to the right one.
@ Back at the workshop he pays 100 ash into the SOOT SACK; after the fifth
@ delivery, a GLASS ORNAMENT.

	.set HOENN_GLASS_PAY, 100

@ Called first from the glassblower's script (HoennSeek_EventScript_GlassWorker).
@ Ends the talk itself, or returns to his usual script.
HoennSeek_EventScript_GlassOrders::
	goto_if_lt VAR_GLASS_WORKSHOP_STATE, 2, HoennSeek_EventScript_StoryReturn
	goto_if_ge VAR_GLASS_WORKSHOP_STATE, 10, HoennSeek_EventScript_StoryReturn
	goto_if_eq VAR_HOENN_GLASS_ORDER, HOENN_GLASS_DELIVERED, HoennSeek_EventScript_GlassPay
	goto_if_unset FLAG_HOENN_GLASS_ORNAMENT, HoennSeek_EventScript_GlassOrnamentCheck
HoennSeek_EventScript_GlassOrdersNext:
	goto_if_ne VAR_HOENN_GLASS_ORDER, 0, HoennSeek_EventScript_GlassCarrying
	goto_if_set FLAG_HOENN_WEEKLY_GLASS_ORDER, HoennSeek_EventScript_StoryReturn
	lock
	faceplayer
	copyvar VAR_0x8005, VAR_HOENN_GLASS_DONE
	call HoennSeek_EventScript_GlassNextCustomer
	call HoennSeek_EventScript_GlassBufferOrder
	msgbox HoennSeek_Text_GlassOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_GlassOfferNo
	setflag FLAG_HOENN_WEEKLY_GLASS_ORDER
	addvar VAR_0x8005, 1
	copyvar VAR_HOENN_GLASS_ORDER, VAR_0x8005
	msgbox HoennSeek_Text_GlassOfferTaken, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GlassOfferNo:
	msgbox HoennSeek_Text_GlassOfferNo, MSGBOX_DEFAULT
	release
	end

@ A fifth delivery whose ornament didn't fit is given on the next talk.
HoennSeek_EventScript_GlassOrnamentCheck:
	goto_if_lt VAR_HOENN_GLASS_DONE, HOENN_GLASS_CUSTOMERS, HoennSeek_EventScript_GlassOrdersNext
	lock
	faceplayer
	goto HoennSeek_EventScript_GlassOrnament

HoennSeek_EventScript_GlassCarrying:
	lock
	faceplayer
	copyvar VAR_0x8005, VAR_HOENN_GLASS_ORDER
	subvar VAR_0x8005, 1
	call HoennSeek_EventScript_GlassBufferOrder
	msgbox HoennSeek_Text_GlassCarrying, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_GlassPay:
	lock
	faceplayer
	msgbox HoennSeek_Text_GlassPay, MSGBOX_DEFAULT
	setvar VAR_HOENN_GLASS_ORDER, 0
	addvar VAR_HOENN_GLASS_DONE, 1
	goto_if_ge VAR_ASH_GATHER_COUNT, 9999 - HOENN_GLASS_PAY, HoennSeek_EventScript_GlassPayFull
	addvar VAR_ASH_GATHER_COUNT, HOENN_GLASS_PAY
	goto HoennSeek_EventScript_GlassPaid
HoennSeek_EventScript_GlassPayFull:
	setvar VAR_ASH_GATHER_COUNT, 9999
HoennSeek_EventScript_GlassPaid:
	playse SE_M_SAND_ATTACK
	msgbox HoennSeek_Text_GlassPaid, MSGBOX_DEFAULT
	waitse
	goto_if_set FLAG_HOENN_GLASS_ORNAMENT, HoennSeek_EventScript_GlassPaidEnd
	goto_if_lt VAR_HOENN_GLASS_DONE, HOENN_GLASS_CUSTOMERS, HoennSeek_EventScript_GlassPaidEnd
HoennSeek_EventScript_GlassOrnament:
	msgbox HoennSeek_Text_GlassOrnament, MSGBOX_DEFAULT
	givedecoration DECOR_GLASS_ORNAMENT
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_GlassOrnamentNoRoom
	setflag FLAG_HOENN_GLASS_ORNAMENT
	msgbox HoennSeek_Text_GlassOrnamentAfter, MSGBOX_DEFAULT
HoennSeek_EventScript_GlassPaidEnd:
	release
	end
HoennSeek_EventScript_GlassOrnamentNoRoom:
	msgbox HoennSeek_Text_GlassOrnamentNoRoom, MSGBOX_DEFAULT
	release
	end

@ VAR_0x8005 = deliveries made: leaves the next customer's index (0-4).
HoennSeek_EventScript_GlassNextCustomer:
	goto_if_lt VAR_0x8005, HOENN_GLASS_CUSTOMERS, HoennSeek_EventScript_StoryReturn
	subvar VAR_0x8005, HOENN_GLASS_CUSTOMERS
	goto HoennSeek_EventScript_GlassNextCustomer

@ VAR_0x8005 = customer index (0-4): STR_VAR_1 the flute, STR_VAR_2 the town.
HoennSeek_EventScript_GlassBufferOrder:
	switch VAR_0x8005
	case 0, HoennSeek_EventScript_GlassBuffer1
	case 1, HoennSeek_EventScript_GlassBuffer2
	case 2, HoennSeek_EventScript_GlassBuffer3
	case 3, HoennSeek_EventScript_GlassBuffer4
	bufferitemname STR_VAR_1, ITEM_BLACK_FLUTE
	bufferstring STR_VAR_2, HoennSeek_Text_GlassTownMossdeep
	return
HoennSeek_EventScript_GlassBuffer1:
	bufferitemname STR_VAR_1, ITEM_WHITE_FLUTE
	bufferstring STR_VAR_2, HoennSeek_Text_GlassTownLilycove
	return
HoennSeek_EventScript_GlassBuffer2:
	bufferitemname STR_VAR_1, ITEM_BLUE_FLUTE
	bufferstring STR_VAR_2, HoennSeek_Text_GlassTownFallarbor
	return
HoennSeek_EventScript_GlassBuffer3:
	bufferitemname STR_VAR_1, ITEM_YELLOW_FLUTE
	bufferstring STR_VAR_2, HoennSeek_Text_GlassTownVerdanturf
	return
HoennSeek_EventScript_GlassBuffer4:
	bufferitemname STR_VAR_1, ITEM_RED_FLUTE
	bufferstring STR_VAR_2, HoennSeek_Text_GlassTownFortree
	return

@ A customer's script: setvar VAR_0x8004, n (1-5), then call this. Returns
@ unless you carry their flute.
HoennSeek_EventScript_GlassDelivery::
	goto_if_ne VAR_HOENN_GLASS_ORDER, VAR_0x8004, HoennSeek_EventScript_StoryReturn
	lock
	faceplayer
	copyvar VAR_0x8005, VAR_0x8004
	subvar VAR_0x8005, 1
	call HoennSeek_EventScript_GlassBufferOrder
	msgbox HoennSeek_Text_GlassHandOver, MSGBOX_DEFAULT
	setvar VAR_HOENN_GLASS_ORDER, HOENN_GLASS_DELIVERED
	switch VAR_0x8004
	case 1, HoennSeek_EventScript_GlassThanks1
	case 2, HoennSeek_EventScript_GlassThanks2
	case 3, HoennSeek_EventScript_GlassThanks3
	case 4, HoennSeek_EventScript_GlassThanks4
	msgbox HoennSeek_Text_GlassThanks5, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GlassThanks1:
	msgbox HoennSeek_Text_GlassThanks1, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GlassThanks2:
	msgbox HoennSeek_Text_GlassThanks2, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GlassThanks3:
	msgbox HoennSeek_Text_GlassThanks3, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GlassThanks4:
	msgbox HoennSeek_Text_GlassThanks4, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_GlassTownLilycove:
	.string "LILYCOVE$"
HoennSeek_Text_GlassTownFallarbor:
	.string "FALLARBOR$"
HoennSeek_Text_GlassTownVerdanturf:
	.string "VERDANTURF$"
HoennSeek_Text_GlassTownFortree:
	.string "FORTREE$"
HoennSeek_Text_GlassTownMossdeep:
	.string "MOSSDEEP$"

HoennSeek_Text_GlassOffer:
	.string "Ah, you're just the person I need.\p"
	.string "I've a {STR_VAR_1} ordered by a\n"
	.string "customer in {STR_VAR_2}.\p"
	.string "I can't leave the furnace. Would you\n"
	.string "take it there for me?$"
HoennSeek_Text_GlassOfferTaken:
	.string "Splendid! It's wrapped up tight, so\n"
	.string "don't worry about the bumps.\p"
	.string "Ask around {STR_VAR_2}. Come back when\n"
	.string "it's delivered and I'll pay you in ash.$"
HoennSeek_Text_GlassOfferNo:
	.string "Some other time, then.$"
HoennSeek_Text_GlassCarrying:
	.string "That {STR_VAR_1} is for someone in\n"
	.string "{STR_VAR_2}. Don't keep them waiting!$"
HoennSeek_Text_GlassPay:
	.string "Delivered? Thank you! My customers\n"
	.string "always write when it arrives safe.$"
HoennSeek_Text_GlassPaid:
	.string "The glassblower tipped a handful of\n"
	.string "fine ash into {PLAYER}'s SOOT SACK.\p"
	.string "That's 100 ash off your next piece.$"
HoennSeek_Text_GlassOrnament:
	.string "Five orders now. You've earned more\n"
	.string "than ash. I made this one for you.$"
HoennSeek_Text_GlassOrnamentAfter:
	.string "A GLASS ORNAMENT catches the light\n"
	.string "in any SECRET BASE. Treat it gently!$"
HoennSeek_Text_GlassOrnamentNoRoom:
	.string "Your decorations are full up? I'll\n"
	.string "keep it here until you've room.$"
HoennSeek_Text_GlassHandOver:
	.string "{PLAYER} handed over the {STR_VAR_1}\n"
	.string "from the ROUTE 113 glassblower.$"
HoennSeek_Text_GlassThanks1:
	.string "My WHITE FLUTE! For a contest photo,\n"
	.string "you want a few wild POKéMON around.\p"
	.string "One tune and they'll come running.\n"
	.string "Thank you so much!$"
HoennSeek_Text_GlassThanks2:
	.string "The BLUE FLUTE! Now when my AZURILL\n"
	.string "naps all afternoon, I can wake it up.\p"
	.string "…Gently. Thank you!$"
HoennSeek_Text_GlassThanks3:
	.string "A YELLOW FLUTE, all mine! My sister\n"
	.string "says it snaps a POKéMON out of\l"
	.string "being confused.\p"
	.string "I'm going to play it at her when\n"
	.string "she's confused about homework!$"
HoennSeek_Text_GlassThanks4:
	.string "The RED FLUTE, at last! Our SWABLU\n"
	.string "fall for each other and forget\l"
	.string "to eat.\p"
	.string "A note from this calms them right\n"
	.string "down. I'm much obliged.$"
HoennSeek_Text_GlassThanks5:
	.string "A BLACK FLUTE, from the glassblower?\n"
	.string "Oh, how wonderful.\p"
	.string "I walk by the sea at night, and a\n"
	.string "few notes keep wild POKéMON away.$"

@ Keeps the old flag of the two METEOR FALLS objects in the remap (it was only
@ named in that map.json): FLAG_HIDE_METEOR_FALLS_TEAM_MAGMA.
@ H48 The meteorite thief. After COZMO's meteorite reaches the SPACE CENTER,
@ he buys a new one, and it vanishes. FALLARBOR blames TEAM MAGMA; MAGMA's
@ camp on MT. CHIMNEY says a SOLROCK floated off toward METEOR FALLS with it.
@ The SOLROCK sits by the crater in METEOR FALLS 1F (Emerald's old MAGMA grunt
@ object, (14,21)). Take the meteorite back to COZMO, or leave it: COZMO
@ gives TM121 and a COMET SHARD either way. Called first from COZMO's thanks
@ (before K29's call), so it ends the talk itself or returns.
HoennSeek_EventScript_CozmoMeteor::
	switch VAR_HOENN_STORY_METEOR
	case 0, HoennSeek_EventScript_CozmoMeteorStart
	case HOENN_METEOR_MISSING, HoennSeek_EventScript_CozmoMeteorMissing
	case HOENN_METEOR_TAKEN, HoennSeek_EventScript_CozmoMeteorTaken
	case HOENN_METEOR_LEFT, HoennSeek_EventScript_CozmoMeteorLeft
	return
HoennSeek_EventScript_CozmoMeteorStart:
	msgbox HoennSeek_Text_CozmoMeteorStart, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_METEOR, HOENN_METEOR_MISSING
	release
	end
HoennSeek_EventScript_CozmoMeteorMissing:
	msgbox HoennSeek_Text_CozmoMeteorMissing, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_CozmoMeteorTaken:
	checkitemspace ITEM_COMET_SHARD
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_CozmoMeteorBack, MSGBOX_DEFAULT
	setvar VAR_0x8004, ITEM_METEORITE
	call Common_EventScript_PlayerHandedOverTheItem
	removeitem ITEM_METEORITE
	msgbox HoennSeek_Text_CozmoMeteorBackThanks, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_METEOR, HOENN_METEOR_DONE_TAKEN
	goto HoennSeek_EventScript_CozmoMeteorReward
HoennSeek_EventScript_CozmoMeteorLeft:
	checkitemspace ITEM_COMET_SHARD
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_CozmoMeteorLeft, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_METEOR, HOENN_METEOR_DONE_LEFT
HoennSeek_EventScript_CozmoMeteorReward:
	giveitem ITEM_TM121
	giveitem ITEM_COMET_SHARD
	msgbox HoennSeek_Text_CozmoMeteorAfter, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_MeteorSolrock::
	lock
	faceplayer
	playmoncry SPECIES_SOLROCK, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_MeteorSolrockSound, MSGBOX_DEFAULT
	waitmoncry
	goto_if_ne VAR_HOENN_STORY_METEOR, HOENN_METEOR_MISSING, HoennSeek_EventScript_MeteorSolrockHome
	msgbox HoennSeek_Text_MeteorSolrockAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_MeteorSolrockLeave
	giveitem ITEM_METEORITE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	setvar VAR_HOENN_STORY_METEOR, HOENN_METEOR_TAKEN
	msgbox HoennSeek_Text_MeteorSolrockTaken, MSGBOX_DEFAULT
	closemessage
	copyvar VAR_0x8004, VAR_LAST_TALKED
	setvar VAR_0x8005, HOENN_LEAVE_FLOAT
	call HoennSeek_EventScript_LeaveOffScreen
	release
	end
HoennSeek_EventScript_MeteorSolrockLeave:
	setvar VAR_HOENN_STORY_METEOR, HOENN_METEOR_LEFT
	msgbox HoennSeek_Text_MeteorSolrockLeft, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_MeteorSolrockHome:
	msgbox HoennSeek_Text_MeteorSolrockHome, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_CozmoMeteorStart:
	.string "COZMO: {PLAYER}! Something terrible\n"
	.string "has happened!\p"
	.string "After you took my meteorite to the\n"
	.string "SPACE CENTER, I bought another one.\l"
	.string "A beauty, still warm from its fall.\p"
	.string "And last night it vanished right\n"
	.string "off my shelf!\p"
	.string "Everyone in town says TEAM MAGMA\n"
	.string "took it, like the last time…\p"
	.string "But MAGMA is doing research now.\n"
	.string "Would they really? Could you look\l"
	.string "into it for me?$"
HoennSeek_Text_CozmoMeteorMissing:
	.string "COZMO: Any word of my meteorite?\p"
	.string "TEAM MAGMA has a research camp up on\n"
	.string "MT. CHIMNEY now. Perhaps they've\l"
	.string "heard something.$"
HoennSeek_Text_CozmoMeteorBack:
	.string "COZMO: That glow… My meteorite!\n"
	.string "Where on earth was it?$"
HoennSeek_Text_CozmoMeteorBackThanks:
	.string "A SOLROCK? In METEOR FALLS?\p"
	.string "Fascinating! It must have sensed\n"
	.string "the meteorite's energy and come to\l"
	.string "fetch it home.\p"
	.string "I'll keep it under glass from now on.\n"
	.string "Thank you, {PLAYER}!$"
HoennSeek_Text_CozmoMeteorLeft:
	.string "COZMO: A SOLROCK took it to METEOR\n"
	.string "FALLS, and it was glowing with it?\p"
	.string "…Then that's where it belongs. It\n"
	.string "came down from the sky with its\l"
	.string "kind, after all.\p"
	.string "And TEAM MAGMA never touched it.\n"
	.string "I owe them an apology. And you\l"
	.string "my thanks!$"
HoennSeek_Text_CozmoMeteorAfter:
	.string "TM121 holds SPIKES. Scatter them,\n"
	.string "like meteor fragments!$"

HoennSeek_Text_MeteorSolrockSound:
	.string "Sollll!$"
HoennSeek_Text_MeteorSolrockAsk:
	.string "The SOLROCK hovers over a glittering\n"
	.string "stone. The stone glows in time with\l"
	.string "the SOLROCK's light.\p"
	.string "It must be COZMO's meteorite.\n"
	.string "Take it back?$"
HoennSeek_Text_MeteorSolrockTaken:
	.string "{PLAYER} took the meteorite.\p"
	.string "The SOLROCK dims, turns, and floats\n"
	.string "away up the falls.$"
HoennSeek_Text_MeteorSolrockLeft:
	.string "{PLAYER} left the meteorite where it\n"
	.string "was. The SOLROCK glows warmly.\p"
	.string "COZMO should hear about this.$"
HoennSeek_Text_MeteorSolrockHome:
	.string "The SOLROCK hovers over its\n"
	.string "meteorite, glowing softly.$"

@ H49 ROXANNE's field trip. On her ROUTE 114 weekends (her weekend spot's
@ `chain`), ROXANNE asks you to find her class three kinds of rock in
@ METEOR FALLS 1F: a crater stone (12,21), a pebble the falls wore smooth
@ (3,22) and a crystal in a rock pillar (9,24). Her student waits by the
@ crater on her weekends (Emerald's other MAGMA grunt object, (11,20)).
@ Bring them back to her spot: HARD STONE and SMOOTH ROCK.
HoennSeek_EventScript_RoxanneFieldTrip::
	setvar VAR_RESULT, FALSE
	goto_if_set FLAG_HOENN_TRIP_DONE, HoennSeek_EventScript_StoryReturn
	goto_if_unset FLAG_HOENN_TRIP_TOLD, HoennSeek_EventScript_RoxanneTripAsk
	call HoennSeek_EventScript_TripCount
	goto_if_ge VAR_RESULT, 3, HoennSeek_EventScript_RoxanneTripDone
	msgbox HoennSeek_Text_RoxanneTripWaiting, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return
HoennSeek_EventScript_RoxanneTripAsk:
	msgbox HoennSeek_Text_RoxanneTripAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_TRIP_TOLD
	setvar VAR_RESULT, TRUE
	return
HoennSeek_EventScript_RoxanneTripDone:
	checkitemspace ITEM_HARD_STONE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_RoxanneTripThanks, MSGBOX_DEFAULT
	giveitem ITEM_HARD_STONE
	giveitem ITEM_SMOOTH_ROCK
	setflag FLAG_HOENN_TRIP_DONE
	msgbox HoennSeek_Text_RoxanneTripAfter, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

@ VAR_RESULT = rocks found (0-3), also in STR_VAR_1.
HoennSeek_EventScript_TripCount:
	setvar VAR_RESULT, 0
	call_if_set FLAG_HOENN_TRIP_ROCK_1, HoennSeek_EventScript_TripCountOne
	call_if_set FLAG_HOENN_TRIP_ROCK_1 + 1, HoennSeek_EventScript_TripCountOne
	call_if_set FLAG_HOENN_TRIP_ROCK_1 + 2, HoennSeek_EventScript_TripCountOne
	buffernumberstring STR_VAR_1, VAR_RESULT
	return
HoennSeek_EventScript_TripCountOne:
	addvar VAR_RESULT, 1
	return

HoennSeek_EventScript_TripStudent::
	lock
	faceplayer
	call HoennSeek_EventScript_TripCount
	goto_if_ge VAR_RESULT, 3, HoennSeek_EventScript_TripStudentAll
	msgbox HoennSeek_Text_TripStudent, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_TripStudentAll:
	msgbox HoennSeek_Text_TripStudentAll, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_TripCrater::
	lockall
	goto_if_unset FLAG_HOENN_TRIP_TOLD, HoennSeek_EventScript_TripCraterPlain
	goto_if_set FLAG_HOENN_TRIP_DONE, HoennSeek_EventScript_TripCraterPlain
	goto_if_set FLAG_HOENN_TRIP_ROCK_1, HoennSeek_EventScript_TripAlready
	msgbox HoennSeek_Text_TripCrater, MSGBOX_DEFAULT
	setflag FLAG_HOENN_TRIP_ROCK_1
	goto HoennSeek_EventScript_TripFound
HoennSeek_EventScript_TripCraterPlain:
	msgbox HoennSeek_Text_TripCraterPlain, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_TripPebble::
	lockall
	goto_if_unset FLAG_HOENN_TRIP_TOLD, HoennSeek_EventScript_TripPebblePlain
	goto_if_set FLAG_HOENN_TRIP_DONE, HoennSeek_EventScript_TripPebblePlain
	goto_if_set FLAG_HOENN_TRIP_ROCK_1 + 1, HoennSeek_EventScript_TripAlready
	msgbox HoennSeek_Text_TripPebble, MSGBOX_DEFAULT
	setflag FLAG_HOENN_TRIP_ROCK_1 + 1
	goto HoennSeek_EventScript_TripFound
HoennSeek_EventScript_TripPebblePlain:
	msgbox HoennSeek_Text_TripPebblePlain, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_TripCrystal::
	lockall
	goto_if_unset FLAG_HOENN_TRIP_TOLD, HoennSeek_EventScript_TripCrystalPlain
	goto_if_set FLAG_HOENN_TRIP_DONE, HoennSeek_EventScript_TripCrystalPlain
	goto_if_set FLAG_HOENN_TRIP_ROCK_1 + 2, HoennSeek_EventScript_TripAlready
	msgbox HoennSeek_Text_TripCrystal, MSGBOX_DEFAULT
	setflag FLAG_HOENN_TRIP_ROCK_1 + 2
	goto HoennSeek_EventScript_TripFound
HoennSeek_EventScript_TripCrystalPlain:
	msgbox HoennSeek_Text_TripCrystalPlain, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_TripFound:
	playse SE_RG_BAG_POCKET
	call HoennSeek_EventScript_TripCount
	msgbox HoennSeek_Text_TripFound, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_TripAlready:
	msgbox HoennSeek_Text_TripAlready, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_Text_RoxanneTripAsk:
	.string "ROXANNE: {PLAYER}, perfect timing!\p"
	.string "I brought my class to study rocks,\n"
	.string "but METEOR FALLS has too many wild\l"
	.string "POKéMON for them to explore alone.\p"
	.string "Could you find three kinds of rock\n"
	.string "in its first cave for us?\p"
	.string "A stone from the old crater, a\n"
	.string "pebble the falls have worn smooth,\l"
	.string "and a crystal from the rock pillars.\p"
	.string "One of my students is waiting by\n"
	.string "the crater to take notes.$"
HoennSeek_Text_RoxanneTripWaiting:
	.string "ROXANNE: You've found {STR_VAR_1} of\n"
	.string "the three rocks so far.\p"
	.string "The crater stone, the smooth pebble\n"
	.string "and the pillar crystal. All in METEOR\l"
	.string "FALLS' first cave.$"
HoennSeek_Text_RoxanneTripThanks:
	.string "ROXANNE: All three! The class will\n"
	.string "love these.\p"
	.string "Please, take these from my own\n"
	.string "collection. A fair trade, I think.$"
HoennSeek_Text_RoxanneTripAfter:
	.string "A HARD STONE toughens ROCK-type\n"
	.string "moves, and a SMOOTH ROCK makes a\l"
	.string "sandstorm last longer.\p"
	.string "Learning never ends, {PLAYER}!$"
HoennSeek_Text_TripStudent:
	.string "ROXANNE sent you? Great!\p"
	.string "We need a stone from this crater, a\n"
	.string "pebble the falls wore smooth, and a\l"
	.string "crystal from the rock pillars.\p"
	.string "We've got {STR_VAR_1} of 3 so far!$"
HoennSeek_Text_TripStudentAll:
	.string "That's all three! ROXANNE's on ROUTE\n"
	.string "114. Go show her!$"
HoennSeek_Text_TripCrater:
	.string "The crater's rim is pocked and\n"
	.string "scorched. {PLAYER} picked up a stone\l"
	.string "the meteorite melted long ago.$"
HoennSeek_Text_TripCraterPlain:
	.string "A crater, left by a meteorite\n"
	.string "long ago.$"
HoennSeek_Text_TripPebble:
	.string "Under the boulder lies a pebble the\n"
	.string "falls have worn perfectly smooth.\p"
	.string "{PLAYER} pocketed it.$"
HoennSeek_Text_TripPebblePlain:
	.string "Spray from the falls has worn this\n"
	.string "boulder round.$"
HoennSeek_Text_TripCrystal:
	.string "A vein of clear crystal runs through\n"
	.string "the pillar. {PLAYER} pried a small\l"
	.string "piece loose.$"
HoennSeek_Text_TripCrystalPlain:
	.string "A rock pillar, glittering faintly.$"
HoennSeek_Text_TripFound:
	.string "That's {STR_VAR_1} of the 3 rocks for\n"
	.string "ROXANNE's class.$"
HoennSeek_Text_TripAlready:
	.string "{PLAYER} already has a rock from here.$"

HoennSeek_EventScript_StoryReturn::
	return

@ ================================================================ Line H-9
@ LAVARIDGE, JAGGED PASS and MT. CHIMNEY: H50 FLANNERY's grandfather, H51 the
@ egg lady's second egg, H52 the pearl and the SPOINK, H53 the LAVA COOKIE stand.

@ ---------------------------------------------------------------- H50
@ FLANNERY's grandfather BLAISE, LAVARIDGE's leader before her, comes home to
@ her GYM once you have her BADGE. FLANNERY asks you to spar with her on three
@ days (her GYM script calls HoennSeek_EventScript_FlannerySpar after her own
@ battle); then BLAISE battles her while you watch, and then you
@ (TRAINER_MIGUEL_2). Her weekend line on MT. CHIMNEY changes afterwards.

@ Called from FLANNERY's GYM script once she's beaten. Ends the talk when it
@ speaks; returns (her own lines and rematch) once the story is done.
HoennSeek_EventScript_FlannerySpar::
	goto_if_eq VAR_HOENN_STORY_GRANDPA, HOENN_GRANDPA_DONE, HoennSeek_EventScript_StoryReturn
	goto_if_ge VAR_HOENN_STORY_GRANDPA, HOENN_GRANDPA_READY, HoennSeek_EventScript_FlannerySparEnough
	goto_if_eq VAR_HOENN_STORY_GRANDPA, 0, HoennSeek_EventScript_FlannerySparAsk
	goto_if_set FLAG_HOENN_DAILY_GRANDPA_SPAR, HoennSeek_EventScript_FlannerySparTomorrow
	msgbox HoennSeek_Text_FlannerySparAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_FlannerySparNotNow
	goto HoennSeek_EventScript_FlannerySparBattle
HoennSeek_EventScript_FlannerySparAsk:
	msgbox HoennSeek_Text_FlannerySparAsk, MSGBOX_YESNO
	setvar VAR_HOENN_STORY_GRANDPA, HOENN_GRANDPA_ASKED
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_FlannerySparNotNow
HoennSeek_EventScript_FlannerySparBattle:
	msgbox HoennSeek_Text_FlannerySparGo, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_FLANNERY_1
	trainerbattle_no_intro TRAINER_FLANNERY_1, HoennSeek_Text_FlannerySparDefeat
	setflag FLAG_HOENN_DAILY_GRANDPA_SPAR
	addvar VAR_HOENN_STORY_GRANDPA, 1
	goto_if_eq VAR_HOENN_STORY_GRANDPA, HOENN_GRANDPA_READY, HoennSeek_EventScript_FlannerySparThird
	goto_if_eq VAR_HOENN_STORY_GRANDPA, HOENN_GRANDPA_ASKED + 2, HoennSeek_EventScript_FlannerySparSecond
	msgbox HoennSeek_Text_FlannerySparFirst, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_FlannerySparSecond:
	msgbox HoennSeek_Text_FlannerySparSecond, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_FlannerySparThird:
	msgbox HoennSeek_Text_FlannerySparThird, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_FlannerySparNotNow:
	msgbox HoennSeek_Text_FlannerySparNotNow, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_FlannerySparTomorrow:
	msgbox HoennSeek_Text_FlannerySparTomorrow, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_FlannerySparEnough:
	msgbox HoennSeek_Text_FlannerySparEnough, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_Grandpa::
	lock
	faceplayer
	goto_if_eq VAR_HOENN_STORY_GRANDPA, HOENN_GRANDPA_DONE, HoennSeek_EventScript_GrandpaDone
	goto_if_eq VAR_HOENN_STORY_GRANDPA, HOENN_GRANDPA_WATCHED, HoennSeek_EventScript_GrandpaAgain
	goto_if_eq VAR_HOENN_STORY_GRANDPA, HOENN_GRANDPA_READY, HoennSeek_EventScript_GrandpaWatch
	goto_if_ge VAR_HOENN_STORY_GRANDPA, HOENN_GRANDPA_ASKED, HoennSeek_EventScript_GrandpaSparring
	msgbox HoennSeek_Text_GrandpaIntro, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GrandpaSparring:
	msgbox HoennSeek_Text_GrandpaSparring, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GrandpaWatch:
	msgbox HoennSeek_Text_GrandpaWatch, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_CAMERUPT, CRY_MODE_ENCOUNTER
	msgbox HoennSeek_Text_GrandpaBattle1, MSGBOX_DEFAULT
	waitmoncry
	playmoncry SPECIES_TORKOAL, CRY_MODE_ENCOUNTER
	msgbox HoennSeek_Text_GrandpaBattle2, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_GrandpaBattle3, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_GRANDPA, HOENN_GRANDPA_WATCHED
	msgbox HoennSeek_Text_GrandpaYourTurn, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_GrandpaBattle
HoennSeek_EventScript_GrandpaAgain:
	msgbox HoennSeek_Text_GrandpaAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_GrandpaNotNow
HoennSeek_EventScript_GrandpaBattle:
	closemessage
	cleartrainerflag TRAINER_MIGUEL_2
	trainerbattle_no_intro TRAINER_MIGUEL_2, HoennSeek_Text_GrandpaDefeat
	checkitemspace ITEM_CHARCOAL
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_GrandpaWon, MSGBOX_DEFAULT
	giveitem ITEM_TM118
	giveitem ITEM_CHARCOAL
	setvar VAR_HOENN_STORY_GRANDPA, HOENN_GRANDPA_DONE
	msgbox HoennSeek_Text_GrandpaAfter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GrandpaNotNow:
	msgbox HoennSeek_Text_GrandpaNotNow, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GrandpaDone:
	msgbox HoennSeek_Text_GrandpaDone, MSGBOX_DEFAULT
	release
	end

@ FLANNERY's weekend spot on MT. CHIMNEY ("chain" in leader_weekends.json):
@ her grandfather comes up with her now.
HoennSeek_EventScript_FlanneryWeekendGrandpa::
	setvar VAR_RESULT, FALSE
	goto_if_ne VAR_HOENN_STORY_GRANDPA, HOENN_GRANDPA_DONE, HoennSeek_EventScript_StoryReturn
	msgbox HoennSeek_Text_FlanneryWeekendGrandpa, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

HoennSeek_Text_FlannerySparAsk:
	.string "FLANNERY: {PLAYER}, guess what!\n"
	.string "My grandpa is home!\p"
	.string "He led this GYM before me. He's\n"
	.string "been traveling for years, and now\l"
	.string "he's back to see how I'm doing.\p"
	.string "I want to show him I'm ready.\n"
	.string "So I need practice. Real practice!\p"
	.string "Will you spar with me? Once a day,\n"
	.string "three days. Starting now?$"
HoennSeek_Text_FlannerySparAgain:
	.string "FLANNERY: Ready for another spar?\n"
	.string "Grandpa's watching!$"
HoennSeek_Text_FlannerySparGo:
	.string "FLANNERY: Don't hold back! I'm\n"
	.string "going to burn as hot as I can!$"
HoennSeek_Text_FlannerySparDefeat:
	.string "Whew! I lost, but that felt good!$"
HoennSeek_Text_FlannerySparFirst:
	.string "FLANNERY: That's one! Come back\n"
	.string "tomorrow and we'll go again.$"
HoennSeek_Text_FlannerySparSecond:
	.string "FLANNERY: Two! I can feel myself\n"
	.string "getting calmer. Hotter, but calmer.\p"
	.string "One more tomorrow!$"
HoennSeek_Text_FlannerySparThird:
	.string "FLANNERY: That's three!\p"
	.string "Grandpa wants to talk to you.\n"
	.string "He's by the entrance.$"
HoennSeek_Text_FlannerySparNotNow:
	.string "FLANNERY: Okay… Come back when\n"
	.string "you're ready to spar!$"
HoennSeek_Text_FlannerySparTomorrow:
	.string "FLANNERY: We already sparred today.\n"
	.string "My TORKOAL needs to cool off!\p"
	.string "Come back tomorrow!$"
HoennSeek_Text_FlannerySparEnough:
	.string "FLANNERY: Grandpa's waiting for you\n"
	.string "by the entrance!$"
HoennSeek_Text_GrandpaIntro:
	.string "I'm BLAISE. I led this GYM before\n"
	.string "my granddaughter did.\p"
	.string "I've been away for years. I came\n"
	.string "home to see if FLANNERY is ready.\p"
	.string "You beat her, didn't you? Go and\n"
	.string "talk to her. She has a favor to ask.$"
HoennSeek_Text_GrandpaSparring:
	.string "BLAISE: Sparring with you is good\n"
	.string "for her. She burns too fast.\p"
	.string "Three days. Then we'll see.$"
HoennSeek_Text_GrandpaWatch:
	.string "BLAISE: Three days, and she never\n"
	.string "once lost her temper.\p"
	.string "Now I'll test her myself. Watch.$"
HoennSeek_Text_GrandpaBattle1:
	.string "BLAISE sent out his CAMERUPT.\n"
	.string "FLANNERY sent out her TORKOAL.\p"
	.string "The GYM's floor shook with every\n"
	.string "blast of fire.$"
HoennSeek_Text_GrandpaBattle2:
	.string "{NARRATION}TORKOAL wrapped itself in smoke and\n"
	.string "waited, calm, for its chance.$"
HoennSeek_Text_GrandpaBattle3:
	.string "{NARRATION}CAMERUPT finally sank to its knees.\p"
	.string "FLANNERY: Grandpa… I won?\p"
	.string "BLAISE: You did. You kept your fire\n"
	.string "under control. That's a leader.$"
HoennSeek_Text_GrandpaYourTurn:
	.string "BLAISE: And now, you. I want to\n"
	.string "feel the fire that taught her.$"
HoennSeek_Text_GrandpaAgain:
	.string "BLAISE: Back for another try?$"
HoennSeek_Text_GrandpaDefeat:
	.string "Ha! I'm too old for this.\n"
	.string "And I loved every second.$"
HoennSeek_Text_GrandpaWon:
	.string "BLAISE: Thank you for looking after\n"
	.string "my granddaughter's fire.\p"
	.string "Take these. I won't need them on\n"
	.string "my travels anymore.$"
HoennSeek_Text_GrandpaAfter:
	.string "BLAISE: I think I'll stay home for\n"
	.string "a while. The springs are good for\l"
	.string "old bones.\p"
	.string "On weekends I go up MT. CHIMNEY with\n"
	.string "FLANNERY again, like we used to.$"
HoennSeek_Text_GrandpaNotNow:
	.string "BLAISE: I'll be here.$"
HoennSeek_Text_GrandpaDone:
	.string "BLAISE: FLANNERY runs this GYM\n"
	.string "better than I ever did.\p"
	.string "Don't tell her I said so. She'll\n"
	.string "get too fired up.$"
HoennSeek_Text_FlanneryWeekendGrandpa:
	.string "FLANNERY: {PLAYER}! Grandpa came\n"
	.string "up with me today!\p"
	.string "He went to look at the crater.\n"
	.string "He says it hasn't changed a bit.\p"
	.string "It's just like when I was little.\n"
	.string "Thanks for helping me, {PLAYER}!$"

@ ---------------------------------------------------------------- H51
@ The old woman who gave you the WYNAUT egg has another one, from a CHANSEY
@ she cared for. Called at the top of her "already gave the egg" talk; ends
@ the talk when it speaks.
HoennSeek_EventScript_EggWomanSecond::
	goto_if_set FLAG_HOENN_EGG2_GIVEN, HoennSeek_EventScript_StoryReturn
	goto_if_unset FLAG_HOENN_EGG2_TOLD, HoennSeek_EventScript_EggWomanTell
	goto_if_set FLAG_HOENN_DAILY_EGG2, HoennSeek_EventScript_EggWomanTomorrow
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, HoennSeek_EventScript_EggWomanNoRoom
	checkitemspace ITEM_OVAL_STONE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_EggWomanReady, MSGBOX_DEFAULT
	setflag FLAG_HOENN_EGG2_GIVEN
	playfanfare MUS_OBTAIN_ITEM
	message LavaridgeTown_Text_ReceivedTheEgg
	waitfanfare
	giveegg SPECIES_HAPPINY
	msgbox HoennSeek_Text_EggWomanAndThese, MSGBOX_DEFAULT
	giveitem ITEM_OVAL_STONE
	giveitem ITEM_DESTINY_KNOT
	msgbox HoennSeek_Text_EggWomanAfter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_EggWomanTell:
	msgbox HoennSeek_Text_EggWomanTell, MSGBOX_DEFAULT
	setflag FLAG_HOENN_EGG2_TOLD
	setflag FLAG_HOENN_DAILY_EGG2
	release
	end
HoennSeek_EventScript_EggWomanTomorrow:
	msgbox HoennSeek_Text_EggWomanTomorrow, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_EggWomanNoRoom:
	msgbox HoennSeek_Text_EggWomanNoRoom, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_EggWomanTell:
	.string "How is the EGG I gave you? I hope\n"
	.string "it hatched happy and healthy.\p"
	.string "You know, I have a secret. Years\n"
	.string "ago I nursed a CHANSEY back to\l"
	.string "health after a fall on JAGGED PASS.\p"
	.string "It left me an EGG when it went home.\n"
	.string "It still hasn't hatched.\p"
	.string "Maybe it's waiting for someone who\n"
	.string "walks more than I do.\p"
	.string "Come back tomorrow. I'll have it\n"
	.string "wrapped up warm for you.$"
HoennSeek_Text_EggWomanTomorrow:
	.string "I'm still wrapping the CHANSEY's\n"
	.string "EGG. Come back tomorrow, dear.$"
HoennSeek_Text_EggWomanNoRoom:
	.string "Oh, you have no room for the EGG.\n"
	.string "Make some room, and come back.$"
HoennSeek_Text_EggWomanReady:
	.string "Here it is, the CHANSEY's EGG.\n"
	.string "Walk it a long way for me.$"
HoennSeek_Text_EggWomanAndThese:
	.string "And take these. The CHANSEY left\n"
	.string "them with the EGG.$"
HoennSeek_Text_EggWomanAfter:
	.string "A round stone, and a red thread.\n"
	.string "I think it wanted to be remembered.$"

@ ---------------------------------------------------------------- H52
@ A SPOINK on JAGGED PASS (19,20) lost its pearl and is fading (a SPOINK must
@ keep bouncing). A GRUMPIG soaking in LAVARIDGE's hot spring (3,3) took it
@ and won't give it back without a battle. Once the pearl is back the SPOINK
@ moves into the hot spring, on the GRUMPIG's tile.
HoennSeek_EventScript_PassSpoink::
	lock
	faceplayer
	playmoncry SPECIES_SPOINK, CRY_MODE_FAINT
	msgbox HoennSeek_Text_PassSpoinkSound, MSGBOX_DEFAULT
	waitmoncry
	goto_if_set FLAG_HOENN_SPOINK_PEARL, HoennSeek_EventScript_PassSpoinkPearl
	goto_if_set FLAG_HOENN_SPOINK_TOLD, HoennSeek_EventScript_PassSpoinkAgain
	msgbox HoennSeek_Text_PassSpoinkFading, MSGBOX_DEFAULT
	setflag FLAG_HOENN_SPOINK_TOLD
	release
	end
HoennSeek_EventScript_PassSpoinkAgain:
	msgbox HoennSeek_Text_PassSpoinkAgain, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_PassSpoinkPearl:
	checkitemspace ITEM_SHELL_BELL
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_PassSpoinkPearl, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, HoennSeek_Movement_SpoinkBounces
	waitmovement 0
	msgbox HoennSeek_Text_PassSpoinkBell, MSGBOX_DEFAULT
	giveitem ITEM_SHELL_BELL
	setflag FLAG_HOENN_SPOINK_DONE
	closemessage
	copyvar VAR_0x8004, VAR_LAST_TALKED
	setvar VAR_0x8005, HOENN_LEAVE_WALK
	call HoennSeek_EventScript_LeaveOffScreen
	msgbox HoennSeek_Text_PassSpoinkGone, MSGBOX_DEFAULT
	release
	end

HoennSeek_Movement_SpoinkBounces:
	jump_in_place_down
	jump_in_place_down
	jump_in_place_down
	step_end

HoennSeek_EventScript_SpringGrumpig::
	lock
	faceplayer
	playmoncry SPECIES_GRUMPIG, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_GrumpigSound, MSGBOX_DEFAULT
	waitmoncry
	goto_if_unset FLAG_HOENN_SPOINK_TOLD, HoennSeek_EventScript_GrumpigSoaks
	msgbox HoennSeek_Text_GrumpigChallenge, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_NO_WILD_CATCHING
	setvar VAR_0x8004, SPECIES_GRUMPIG
	special HoennSetupScaledWildBattle
	dowildbattle
	clearflag FLAG_NO_WILD_CATCHING
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, HoennSeek_EventScript_GrumpigKeeps
	msgbox HoennSeek_Text_GrumpigGivesPearl, MSGBOX_DEFAULT
	setflag FLAG_HOENN_SPOINK_PEARL
	closemessage
	copyvar VAR_0x8004, VAR_LAST_TALKED
	setvar VAR_0x8005, HOENN_LEAVE_WALK
	call HoennSeek_EventScript_LeaveOffScreen
	release
	end
HoennSeek_EventScript_GrumpigSoaks:
	msgbox HoennSeek_Text_GrumpigSoaks, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GrumpigKeeps:
	msgbox HoennSeek_Text_GrumpigKeeps, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_SpringSpoink::
	lock
	faceplayer
	playmoncry SPECIES_SPOINK, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_SpringSpoinkSound, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_SpringSpoink, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_PassSpoinkSound:
	.string "Spoi… spoi…$"
HoennSeek_Text_PassSpoinkFading:
	.string "This SPOINK is barely bouncing.\n"
	.string "The pearl on its head is gone.\p"
	.string "A SPOINK has to keep bouncing to\n"
	.string "keep its heart beating.\p"
	.string "Without its pearl, it's running\n"
	.string "out of strength.\p"
	.string "It keeps looking down the mountain,\n"
	.string "toward LAVARIDGE's hot spring.$"
HoennSeek_Text_PassSpoinkAgain:
	.string "SPOINK bounces weakly. It keeps\n"
	.string "looking toward LAVARIDGE.$"
HoennSeek_Text_PassSpoinkPearl:
	.string "{PLAYER} set the pearl back on\n"
	.string "the SPOINK's head.\p"
	.string "The SPOINK started bouncing,\n"
	.string "higher and higher!$"
HoennSeek_Text_PassSpoinkBell:
	.string "SPOINK spat out something it had\n"
	.string "been keeping safe. A SHELL BELL!$"
HoennSeek_Text_PassSpoinkGone:
	.string "SPOINK bounced off down the\n"
	.string "mountain, toward LAVARIDGE.$"
HoennSeek_Text_GrumpigSound:
	.string "Grum… grum!$"
HoennSeek_Text_GrumpigSoaks:
	.string "GRUMPIG is soaking in the hot\n"
	.string "spring. It has one pearl more on\l"
	.string "its head than a GRUMPIG should.$"
HoennSeek_Text_GrumpigChallenge:
	.string "GRUMPIG has a small pearl on its\n"
	.string "head. A SPOINK's pearl!\p"
	.string "GRUMPIG climbed out of the hot\n"
	.string "spring, ready to fight for it!$"
HoennSeek_Text_GrumpigGivesPearl:
	.string "GRUMPIG grumbled and flicked the\n"
	.string "small pearl over to {PLAYER}.\p"
	.string "Then it bounced off, back up toward\n"
	.string "JAGGED PASS.$"
HoennSeek_Text_GrumpigKeeps:
	.string "GRUMPIG sank back into the hot\n"
	.string "spring, still wearing the pearl.$"
HoennSeek_Text_SpringSpoinkSound:
	.string "Spoink! Spoink!$"
HoennSeek_Text_SpringSpoink:
	.string "SPOINK bounces happily in the hot\n"
	.string "spring. Its pearl gleams.$"

@ ---------------------------------------------------------------- H53
@ MT. CHIMNEY's LAVA COOKIE seller is out of flour. FALLARBOR's MART woman
@ has a sack for her. Then a box of LAVA COOKIES every week. Called after
@ the seller's faceplayer; ends the talk when it speaks, returns to her sale.
HoennSeek_EventScript_CookieStand::
	goto_if_set FLAG_HOENN_COOKIE_DONE, HoennSeek_EventScript_CookieWeekly
	goto_if_set FLAG_HOENN_COOKIE_FLOUR, HoennSeek_EventScript_CookieFlour
	msgbox HoennSeek_Text_CookieNoFlour, MSGBOX_DEFAULT
	setflag FLAG_HOENN_COOKIE_TOLD
	release
	end
HoennSeek_EventScript_CookieFlour:
	msgbox HoennSeek_Text_CookieFlour, MSGBOX_DEFAULT
	setflag FLAG_HOENN_COOKIE_DONE
	goto HoennSeek_EventScript_CookieGiveBox
HoennSeek_EventScript_CookieWeekly:
	goto_if_set FLAG_HOENN_WEEKLY_COOKIES, HoennSeek_EventScript_StoryReturn
	msgbox HoennSeek_Text_CookieWeekly, MSGBOX_DEFAULT
HoennSeek_EventScript_CookieGiveBox:
	checkitemspace ITEM_LAVA_COOKIE, 5
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	giveitem ITEM_LAVA_COOKIE, 5
	setflag FLAG_HOENN_WEEKLY_COOKIES
	msgbox HoennSeek_Text_CookieNextWeek, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_MartFlour::
	goto_if_set FLAG_HOENN_COOKIE_DONE, HoennSeek_EventScript_StoryReturn
	goto_if_unset FLAG_HOENN_COOKIE_TOLD, HoennSeek_EventScript_StoryReturn
	lock
	faceplayer
	goto_if_set FLAG_HOENN_COOKIE_FLOUR, HoennSeek_EventScript_MartFlourCarrying
	msgbox HoennSeek_Text_MartFlour, MSGBOX_DEFAULT
	setflag FLAG_HOENN_COOKIE_FLOUR
	release
	end
HoennSeek_EventScript_MartFlourCarrying:
	msgbox HoennSeek_Text_MartFlourCarrying, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_CookieNoFlour:
	.string "Oh, dear. I'm sorry, but I'm out of\n"
	.string "LAVA COOKIES.\p"
	.string "I ran out of flour, and my legs\n"
	.string "can't take me down the mountain.\p"
	.string "I always bought my flour from the\n"
	.string "MART in FALLARBOR. They grind it\l"
	.string "from the ash-fed wheat up there.$"
HoennSeek_Text_CookieFlour:
	.string "Is that a sack of FALLARBOR flour?\n"
	.string "Oh, you dear!\p"
	.string "I'll have the oven going again in\n"
	.string "no time. Here, take the first box!$"
HoennSeek_Text_CookieWeekly:
	.string "Oh, it's you! I saved this week's\n"
	.string "box of LAVA COOKIES for you.$"
HoennSeek_Text_CookieNextWeek:
	.string "There'll be another box for you\n"
	.string "next week. My treat, always.$"
HoennSeek_Text_MartFlour:
	.string "The cookie lady on MT. CHIMNEY is\n"
	.string "out of flour? Oh no!\p"
	.string "She bought a sack from us every\n"
	.string "month for years. Here, take her\l"
	.string "one. Tell her it's on the house.\p"
	.string "{PLAYER} got a sack of flour.$"
HoennSeek_Text_MartFlourCarrying:
	.string "Please take that flour up to the\n"
	.string "cookie lady on MT. CHIMNEY!$"

@ ================================================================ Line H-10a
@ FORTREE, ROUTES 119 and 120, METEOR FALLS: H54 the KECLEON's shop, H55
@ WINONA's lost SWABLU. (The KECLEON's object was Emerald's invisible one by the
@ GYM, FLAG_HIDE_FORTREE_CITY_KECLEON, which hoenn_new_game.inc still sets.)

@ ---------------------------------------------------------------- H54
@ The KECLEON by FORTREE's MART is invisible until the DEVON SCOPE shows it
@ (FLAG_HOENN_KECLEON_SEEN; HoennUpdateStoriesHoenn makes it visible on later
@ loads). Three SABLEYE stole its stock: win each bundle back, then TM110 and
@ its shop of battle held items (HoennItemPrice keeps them at 10,000 or less).

HoennSeek_EventScript_KecleonShop::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_KECLEON_SEEN, HoennSeek_EventScript_KecleonTalk
	checkitem ITEM_DEVON_SCOPE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_KecleonUnseen
	msgbox FortreeCity_Text_UnseeableUseDevonScope, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_KecleonNotNow
	msgbox HoennSeek_Text_KecleonScope, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Movement_KecleonAppears
	waitmovement 0
	special HoennKecleonShopReveal
	setflag FLAG_HOENN_KECLEON_SEEN
HoennSeek_EventScript_KecleonTalk:
	playmoncry SPECIES_KECLEON, CRY_MODE_NORMAL
	waitmoncry
	goto_if_set FLAG_HOENN_KECLEON_DONE, HoennSeek_EventScript_KecleonShopOpen
	goto_if_unset FLAG_HOENN_KECLEON_TOLD, HoennSeek_EventScript_KecleonAsk
	goto_if_unset FLAG_HOENN_KECLEON_STOCK_1, HoennSeek_EventScript_KecleonWaiting
	goto_if_unset FLAG_HOENN_KECLEON_STOCK_2, HoennSeek_EventScript_KecleonWaiting
	goto_if_unset FLAG_HOENN_KECLEON_STOCK_3, HoennSeek_EventScript_KecleonWaiting
	msgbox HoennSeek_Text_KecleonThanks, MSGBOX_DEFAULT
	checkitemspace ITEM_TM110, 1
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	giveitem ITEM_TM110
	setflag FLAG_HOENN_KECLEON_DONE
	msgbox HoennSeek_Text_KecleonOpens, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_KecleonMart
HoennSeek_EventScript_KecleonShopOpen:
	msgbox HoennSeek_Text_KecleonWelcomeBack, MSGBOX_DEFAULT
HoennSeek_EventScript_KecleonMart:
	message gText_HowMayIServeYou
	waitmessage
	pokemart HoennSeek_KecleonShop_Items
	msgbox HoennSeek_Text_KecleonBye, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_KecleonAsk:
	msgbox HoennSeek_Text_KecleonAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_KECLEON_TOLD
	clearflag FLAG_HOENN_HIDE_SABLEYE_FORTREE
	addobject LOCALID_HOENN_SABLEYE_FORTREE
	release
	end
HoennSeek_EventScript_KecleonWaiting:
	msgbox HoennSeek_Text_KecleonWaiting, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_KecleonUnseen:
	msgbox FortreeCity_Text_SomethingUnseeable, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_KecleonNotNow:
	release
	end

	.align 2
HoennSeek_KecleonShop_Items:
	.2byte ITEM_ROCKY_HELMET
	.2byte ITEM_EVIOLITE
	.2byte ITEM_WEAKNESS_POLICY
	.2byte ITEM_RED_CARD
	.2byte ITEM_AIR_BALLOON
	.2byte ITEM_ASSAULT_VEST
	.2byte ITEM_FOCUS_SASH
	.2byte ITEM_EXPERT_BELT
	.2byte ITEM_LIGHT_CLAY
	pokemartlistend

@ Each SABLEYE sits on one bundle: a battle you can't catch it in, and the
@ bundle drops when it's knocked out (ran = it stays).
HoennSeek_EventScript_SableyeRoute120::
	call HoennSeek_EventScript_SableyeFight
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, HoennSeek_EventScript_SableyeKeeps
	setflag FLAG_HOENN_KECLEON_STOCK_1
	goto HoennSeek_EventScript_SableyeDrops

HoennSeek_EventScript_SableyeFortree::
	call HoennSeek_EventScript_SableyeFight
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, HoennSeek_EventScript_SableyeKeeps
	setflag FLAG_HOENN_KECLEON_STOCK_2
	goto HoennSeek_EventScript_SableyeDrops

HoennSeek_EventScript_SableyeRoute119::
	call HoennSeek_EventScript_SableyeFight
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, HoennSeek_EventScript_SableyeKeeps
	setflag FLAG_HOENN_KECLEON_STOCK_3
	goto HoennSeek_EventScript_SableyeDrops

HoennSeek_EventScript_SableyeFight:
	lock
	faceplayer
	playmoncry SPECIES_SABLEYE, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_SableyeSound, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_SableyeClutches, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_NO_WILD_CATCHING
	setvar VAR_0x8004, SPECIES_SABLEYE
	special HoennSetupScaledWildBattle
	dowildbattle
	clearflag FLAG_NO_WILD_CATCHING
	specialvar VAR_RESULT, GetBattleOutcome
	return

HoennSeek_EventScript_SableyeDrops:
	msgbox HoennSeek_Text_SableyeDrops, MSGBOX_DEFAULT
	closemessage
	copyvar VAR_0x8004, VAR_LAST_TALKED
	setvar VAR_0x8005, HOENN_LEAVE_RUN
	call HoennSeek_EventScript_LeaveOffScreen
	release
	end
HoennSeek_EventScript_SableyeKeeps:
	msgbox HoennSeek_Text_SableyeKeeps, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_KecleonScope:
	.string "{PLAYER} used the DEVON SCOPE.\p"
	.string "An invisible POKéMON is standing\n"
	.string "behind a little counter of crates!$"

HoennSeek_Text_KecleonAsk:
	.string "KECLEON: Oh! A customer who can\n"
	.string "see me! Welcome, welcome!\p"
	.string "…Or I'd welcome you, if I had any\n"
	.string "stock. A pack of SABLEYE came by\l"
	.string "at night and took all of it!\p"
	.string "One is hiding in ROUTE 120's tall\n"
	.string "grass, one on a FORTREE treehouse,\l"
	.string "and one by ROUTE 119's waterfall.\p"
	.string "Win my bundles back, please! I'll\n"
	.string "make it worth your while!$"

HoennSeek_Text_KecleonWaiting:
	.string "KECLEON: My stock! The SABLEYE are\n"
	.string "in ROUTE 120's tall grass, on a\l"
	.string "FORTREE treehouse and by ROUTE 119's\l"
	.string "waterfall. Please hurry!$"

HoennSeek_Text_KecleonThanks:
	.string "KECLEON: All three bundles! Not a\n"
	.string "single item missing!\p"
	.string "Here, this is for you. It's what I'd\n"
	.string "do to a thief: strike first!$"

HoennSeek_Text_KecleonOpens:
	.string "KECLEON: And from now on, my shop is\n"
	.string "open to you. I sell things that\l"
	.string "win battles, and nothing too pricey!$"

HoennSeek_Text_KecleonWelcomeBack:
	.string "KECLEON: Welcome! Take a look!$"

HoennSeek_Text_KecleonBye:
	.string "KECLEON: Thank you! And no\n"
	.string "stealing, ha ha!$"

HoennSeek_Text_SableyeSound:
	.string "Sable… sableye!$"

HoennSeek_Text_SableyeClutches:
	.string "The SABLEYE is clutching a bundle of\n"
	.string "the KECLEON's stock. Its eyes glint.\p"
	.string "It won't let go without a fight!$"

HoennSeek_Text_SableyeDrops:
	.string "The SABLEYE dropped the bundle and\n"
	.string "scurried off into the shadows!\p"
	.string "{PLAYER} picked up the bundle of\n"
	.string "the KECLEON's stock.$"

HoennSeek_Text_SableyeKeeps:
	.string "The SABLEYE hugs its bundle tighter\n"
	.string "and grins.$"

@ ---------------------------------------------------------------- H55
@ WINONA (one call in her GYM script after AERIAL ACE) asks you to find a
@ SWABLU that flew off to METEOR FALLS' ALTARIA chorus. It waits on the
@ clifftop on SATURDAYS once the chorus has gone (HoennUpdateStoriesHoenn);
@ you bring it home or let it stay, then WINONA gives TM102 and, from then on,
@ a wing turns up on FORTREE's rope bridges each day.

HoennSeek_EventScript_WinonaSwablu::
	goto_if_set FLAG_HOENN_SWABLU_DONE, HoennSeek_EventScript_StoryReturn
	goto_if_set FLAG_HOENN_SWABLU_FOUND, HoennSeek_EventScript_WinonaSwabluReport
	goto_if_set FLAG_HOENN_SWABLU_TOLD, HoennSeek_EventScript_WinonaSwabluWaiting
	msgbox HoennSeek_Text_WinonaSwabluAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_SWABLU_TOLD
	release
	end
HoennSeek_EventScript_WinonaSwabluWaiting:
	msgbox HoennSeek_Text_WinonaSwabluWaiting, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_WinonaSwabluReport:
	goto_if_set FLAG_HOENN_SWABLU_HOME, HoennSeek_EventScript_WinonaSwabluHome
	msgbox HoennSeek_Text_WinonaSwabluStayed, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_WinonaSwabluGift
HoennSeek_EventScript_WinonaSwabluHome:
	msgbox HoennSeek_Text_WinonaSwabluHome, MSGBOX_DEFAULT
HoennSeek_EventScript_WinonaSwabluGift:
	checkitemspace ITEM_TM102, 1
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	giveitem ITEM_TM102
	setflag FLAG_HOENN_SWABLU_DONE
	msgbox HoennSeek_Text_WinonaWings, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_CliffSwablu::
	lock
	faceplayer
	playmoncry SPECIES_SWABLU, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_CliffSwabluSound, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_CliffSwablu, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_CliffSwabluAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_CliffSwabluStays
	setflag FLAG_HOENN_SWABLU_HOME
	msgbox HoennSeek_Text_CliffSwabluHome, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_CliffSwabluFlies
HoennSeek_EventScript_CliffSwabluStays:
	msgbox HoennSeek_Text_CliffSwabluStays, MSGBOX_DEFAULT
HoennSeek_EventScript_CliffSwabluFlies:
	setflag FLAG_HOENN_SWABLU_FOUND
	closemessage
	copyvar VAR_0x8004, VAR_LAST_TALKED
	setvar VAR_0x8005, HOENN_LEAVE_FLY
	call HoennSeek_EventScript_LeaveOffScreen
	release
	end

@ FORTREE's rope bridges (two sign tiles): a wing a day once WINONA's SWABLU
@ is settled. ITEM_HEALTH_FEATHER .. ITEM_SWIFT_FEATHER are six IDs in a row.
HoennSeek_EventScript_BridgeWing::
	goto_if_unset FLAG_HOENN_SWABLU_DONE, HoennSeek_EventScript_BridgeWingNone
	goto_if_set FLAG_HOENN_DAILY_BRIDGE_WING, HoennSeek_EventScript_BridgeWingNone
	lock
	msgbox HoennSeek_Text_BridgeWing, MSGBOX_DEFAULT
	random 6
	addvar VAR_RESULT, ITEM_HEALTH_FEATHER
	copyvar VAR_0x8009, VAR_RESULT
	checkitemspace VAR_0x8009, 1
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	giveitem VAR_0x8009
	setflag FLAG_HOENN_DAILY_BRIDGE_WING
	release
	end
HoennSeek_EventScript_BridgeWingNone:
	end

HoennSeek_Text_WinonaSwabluAsk:
	.string "WINONA: {PLAYER}, may I ask a favor?\p"
	.string "One of my GYM's SWABLU flew off this\n"
	.string "week. The other birds say it went to\l"
	.string "sing with the ALTARIA at METEOR FALLS.\p"
	.string "They gather on a clifftop there on\n"
	.string "SATURDAY mornings. It may linger after\l"
	.string "they go. Would you look for it?$"

HoennSeek_Text_WinonaSwabluWaiting:
	.string "WINONA: The ALTARIA chorus sings on\n"
	.string "METEOR FALLS' clifftop on SATURDAY\l"
	.string "mornings. My SWABLU may stay behind\l"
	.string "after they've gone.$"

HoennSeek_Text_WinonaSwabluHome:
	.string "WINONA: My SWABLU came home,\n"
	.string "humming a brand new song!\p"
	.string "Thank you, {PLAYER}. Please take\n"
	.string "this. A wind that cuts like a blade!$"

HoennSeek_Text_WinonaSwabluStayed:
	.string "WINONA: You found it, and it chose to\n"
	.string "stay with the chorus? Then that's\l"
	.string "where it belongs. I'm glad it's safe.\p"
	.string "Thank you, {PLAYER}. Please take\n"
	.string "this. A wind that cuts like a blade!$"

HoennSeek_Text_WinonaWings:
	.string "WINONA: My birds drop their feathers\n"
	.string "on FORTREE's rope bridges. Pick one\l"
	.string "up any day you pass. They're good for\l"
	.string "your POKéMON.$"

HoennSeek_Text_CliffSwabluSound:
	.string "Swa-swablu!$"

HoennSeek_Text_CliffSwablu:
	.string "A SWABLU with a tiny feather pin on\n"
	.string "its wing. It's humming the chorus's\l"
	.string "song to itself.$"

HoennSeek_Text_CliffSwabluAsk:
	.string "Tell it WINONA is waiting at home?$"

HoennSeek_Text_CliffSwabluHome:
	.string "The SWABLU fluffed up its wings and\n"
	.string "set off toward FORTREE!$"

HoennSeek_Text_CliffSwabluStays:
	.string "The SWABLU snuggled into the grass,\n"
	.string "humming. It wants to stay. You let it\l"
	.string "fly off after the chorus.$"

HoennSeek_Text_BridgeWing:
	.string "There's a feather caught in the\n"
	.string "bridge's ropes!$"

@ ================================================================ Line H-10b
@ The WEATHER INSTITUTE, ROUTES 119-121 and FORTREE's bird post: H56 the bog
@ readings, H57 the CASTFORM test, H58 the PELIPPER post.

@ ---------------------------------------------------------------- H56
@ The INSTITUTE's field worker (1F, one call at the top of his script) puts
@ three gauges out (FLAG_HOENN_HIDE_GAUGES) and wants a reading from each on its
@ route's weather day: ROUTE 119's and ROUTE 120's thunderstorms, ROUTE 121's
@ rain (HoennIsSpecialWeatherHere, the part 5 cycles). He pays a rock per
@ reading (VAR_HOENN_BOG_PAID: DAMP, SMOOTH, ICY in that order), PEAT BLOCK and
@ LIGHT CLAY for the set, then a PEAT BLOCK a week (MAHOGANY's goes later).

HoennSeek_EventScript_BogReadings::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_BOG_DONE, HoennSeek_EventScript_BogWeekly
	goto_if_set FLAG_HOENN_BOG_TOLD, HoennSeek_EventScript_BogPay
	msgbox HoennSeek_Text_BogAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_BOG_TOLD
	clearflag FLAG_HOENN_HIDE_GAUGES
	release
	end
HoennSeek_EventScript_BogPay:
	specialvar VAR_RESULT, HoennBogReadings
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_BogWaiting
	switch VAR_HOENN_BOG_PAID
	case 0, HoennSeek_EventScript_BogPayDamp
	case 1, HoennSeek_EventScript_BogPaySmooth
	setvar VAR_0x8009, ITEM_ICY_ROCK
	goto HoennSeek_EventScript_BogPayRock
HoennSeek_EventScript_BogPayDamp:
	setvar VAR_0x8009, ITEM_DAMP_ROCK
	goto HoennSeek_EventScript_BogPayRock
HoennSeek_EventScript_BogPaySmooth:
	setvar VAR_0x8009, ITEM_SMOOTH_ROCK
HoennSeek_EventScript_BogPayRock:
	checkitemspace VAR_0x8009, 1
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_BogReading, MSGBOX_DEFAULT
	giveitem VAR_0x8009
	addvar VAR_HOENN_BOG_PAID, 1
	goto_if_lt VAR_HOENN_BOG_PAID, 3, HoennSeek_EventScript_BogPay
	checkitemspace ITEM_PEAT_BLOCK, 1
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	checkitemspace ITEM_LIGHT_CLAY, 1
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_BogAllIn, MSGBOX_DEFAULT
	giveitem ITEM_PEAT_BLOCK
	giveitem ITEM_LIGHT_CLAY
	setflag FLAG_HOENN_BOG_DONE
	setflag FLAG_HOENN_WEEKLY_PEAT
	msgbox HoennSeek_Text_BogWeeklyPromise, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_BogWaiting:
	msgbox HoennSeek_Text_BogWaiting, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_BogWeekly:
	goto_if_set FLAG_HOENN_WEEKLY_PEAT, HoennSeek_EventScript_BogNextWeek
	checkitemspace ITEM_PEAT_BLOCK, 1
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_BogWeekly, MSGBOX_DEFAULT
	giveitem ITEM_PEAT_BLOCK
	setflag FLAG_HOENN_WEEKLY_PEAT
	release
	end
HoennSeek_EventScript_BogNextWeek:
	msgbox HoennSeek_Text_BogNextWeek, MSGBOX_DEFAULT
	release
	end

@ The gauges: one script each (a crate of instruments, OBJ_EVENT_GFX_MOVING_BOX).
HoennSeek_EventScript_Gauge119::
	lock
	goto_if_set FLAG_HOENN_BOG_READ_119, HoennSeek_EventScript_GaugeDone
	specialvar VAR_RESULT, HoennIsSpecialWeatherHere
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_Gauge119Still
	msgbox HoennSeek_Text_GaugeJumping, MSGBOX_DEFAULT
	setflag FLAG_HOENN_BOG_READ_119
	release
	end
HoennSeek_EventScript_Gauge119Still:
	msgbox HoennSeek_Text_Gauge119Still, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_Gauge120::
	lock
	goto_if_set FLAG_HOENN_BOG_READ_120, HoennSeek_EventScript_GaugeDone
	specialvar VAR_RESULT, HoennIsSpecialWeatherHere
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_Gauge120Still
	msgbox HoennSeek_Text_GaugeJumping, MSGBOX_DEFAULT
	setflag FLAG_HOENN_BOG_READ_120
	release
	end
HoennSeek_EventScript_Gauge120Still:
	msgbox HoennSeek_Text_Gauge120Still, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_Gauge121::
	lock
	goto_if_set FLAG_HOENN_BOG_READ_121, HoennSeek_EventScript_GaugeDone
	specialvar VAR_RESULT, HoennIsSpecialWeatherHere
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_Gauge121Still
	msgbox HoennSeek_Text_GaugeJumping, MSGBOX_DEFAULT
	setflag FLAG_HOENN_BOG_READ_121
	release
	end
HoennSeek_EventScript_Gauge121Still:
	msgbox HoennSeek_Text_Gauge121Still, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_GaugeDone:
	msgbox HoennSeek_Text_GaugeDone, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_BogAsk:
	.string "Oh, a TRAINER! Perfect timing.\p"
	.string "I need readings from three weather\n"
	.string "gauges, and only on the days the\l"
	.string "weather really hits.\p"
	.string "ROUTE 119's thunderstorm, ROUTE 120's\n"
	.string "storm out by the bog, and ROUTE 121's\l"
	.string "rain. I've just put the gauges out.\p"
	.string "Read each one on its route's weather\n"
	.string "day and bring the charts to me. I'll\l"
	.string "make it worth your while!$"

HoennSeek_Text_BogWaiting:
	.string "The gauges are on ROUTE 119 by our\n"
	.string "door, by ROUTE 120's bog and near\l"
	.string "the SAFARI ZONE on ROUTE 121.\p"
	.string "They only record on their route's\n"
	.string "storm or rain day. Our forecaster\l"
	.string "downstairs knows when that is!$"

HoennSeek_Text_BogReading:
	.string "A new chart! Look at that needle go.\n"
	.string "Here, a rock for your trouble.$"

HoennSeek_Text_BogAllIn:
	.string "That's all three! ROUTE 120's bog\n"
	.string "soaks up more rain than I thought.\p"
	.string "Here, a block of peat from the bog\n"
	.string "itself, and some clay from our\l"
	.string "storm walls.$"

HoennSeek_Text_BogWeeklyPromise:
	.string "I cut a peat block every week for\n"
	.string "my samples. Drop by and I'll save\l"
	.string "you one.$"

HoennSeek_Text_BogWeekly:
	.string "Here's this week's PEAT BLOCK.\n"
	.string "Fresh from the bog!$"

HoennSeek_Text_BogNextWeek:
	.string "Your charts are pinned to my wall.\n"
	.string "I'll have another PEAT BLOCK for\l"
	.string "you next week.$"

HoennSeek_Text_GaugeJumping:
	.string "WEATHER INSTITUTE GAUGE\p"
	.string "The needle is jumping all over the\n"
	.string "chart! {PLAYER} copied it down.$"

HoennSeek_Text_Gauge119Still:
	.string "WEATHER INSTITUTE GAUGE\p"
	.string "The needle sits still. It only\n"
	.string "records on ROUTE 119's\l"
	.string "thunderstorm days.$"

HoennSeek_Text_Gauge120Still:
	.string "WEATHER INSTITUTE GAUGE\p"
	.string "The needle sits still. It only\n"
	.string "records on ROUTE 120's storm days.$"

HoennSeek_Text_Gauge121Still:
	.string "WEATHER INSTITUTE GAUGE\p"
	.string "The needle sits still. It only\n"
	.string "records on ROUTE 121's rain days.$"

HoennSeek_Text_GaugeDone:
	.string "WEATHER INSTITUTE GAUGE\p"
	.string "{PLAYER} already copied down\n"
	.string "this gauge's chart.$"

@ ---------------------------------------------------------------- H57
@ The scientist who gave you CASTFORM (2F; one call at the top of his
@ after-CASTFORM script) wants to see all its forms in one battle: his PELIPPER
@ (DRIZZLE), TORKOAL (DROUGHT) and SNOVER (SNOW WARNING), fixed at Lv 30 and
@ gentle. Your CASTFORM has to lead. Reward: a weather rock you don't have.

HoennSeek_EventScript_CastformTest::
	goto_if_set FLAG_HOENN_CASTFORM_DONE, HoennSeek_EventScript_StoryReturn
	goto_if_set FLAG_HOENN_CASTFORM_TOLD, HoennSeek_EventScript_CastformCheck
	msgbox HoennSeek_Text_CastformAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_CASTFORM_TOLD
HoennSeek_EventScript_CastformCheck:
	setvar VAR_0x8004, SPECIES_CASTFORM_NORMAL
	specialvar VAR_RESULT, HoennLeadIsSpecies
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_CastformNotLead
	msgbox HoennSeek_Text_CastformReady, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_CastformLater
	specialvar VAR_RESULT, HoennCastformRock
	copyvar VAR_0x8009, VAR_RESULT
	checkitemspace VAR_0x8009, 1
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_CastformGo, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_MIGUEL_3
	trainerbattle_no_intro TRAINER_MIGUEL_3, HoennSeek_Text_CastformDefeat
	msgbox HoennSeek_Text_CastformAfter, MSGBOX_DEFAULT
	giveitem VAR_0x8009
	setflag FLAG_HOENN_CASTFORM_DONE
	msgbox HoennSeek_Text_CastformBye, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_CastformNotLead:
	msgbox HoennSeek_Text_CastformNotLead, MSGBOX_DEFAULT
	setflag FLAG_HOENN_CASTFORM_TOLD_NEED
	release
	end
HoennSeek_EventScript_CastformLater:
	msgbox HoennSeek_Text_CastformLater, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_CastformAsk:
	.string "Say, how is the CASTFORM I gave you?\p"
	.string "In all my years here I've never seen\n"
	.string "one change into every form in a\l"
	.string "single day. Rain, sun and snow!\p"
	.string "My POKéMON can call up all three.\n"
	.string "Would you let me watch your CASTFORM\l"
	.string "in a battle with them?$"

HoennSeek_Text_CastformNotLead:
	.string "Your CASTFORM has to be the first\n"
	.string "one out, or I'll miss the changes!\p"
	.string "Put it at the front of your party\n"
	.string "and come see me.$"

HoennSeek_Text_CastformReady:
	.string "Your CASTFORM is leading! Shall we\n"
	.string "start the test?$"

HoennSeek_Text_CastformGo:
	.string "My POKéMON will go easy. I only want\n"
	.string "to watch the weather change it!$"

HoennSeek_Text_CastformDefeat:
	.string "A raindrop, a sun and a snow cloud!\n"
	.string "I saw all three!$"

HoennSeek_Text_CastformAfter:
	.string "Every form in one battle. That's\n"
	.string "going in the INSTITUTE's records!\p"
	.string "Here, take this. A rock that makes\n"
	.string "the weather last longer.$"

HoennSeek_Text_CastformBye:
	.string "Thank you! I'll be writing about\n"
	.string "this for weeks.$"

HoennSeek_Text_CastformLater:
	.string "Whenever you're ready. My POKéMON\n"
	.string "love a change of weather.$"

@ ---------------------------------------------------------------- H58
@ FORTREE's bird-post lady (House 4; one call at the top of her script) has a
@ sick PELIPPER. Take today's five letters before evening and deliver them
@ before 6 PM (src/hoenn_stories_hoenn.c, VAR_HOENN_POST). Each person reads
@ theirs out: two lines of gossip. The first round pays 3 RETRO MAIL, a round
@ a week after that a PP UP.

HoennSeek_EventScript_PelipperPost::
	lock
	faceplayer
	specialvar VAR_RESULT, HoennPostCheckLate
	goto_if_eq VAR_HOENN_POST, HOENN_POST_LATE, HoennSeek_EventScript_PostLate
	goto_if_ge VAR_HOENN_POST, HOENN_POST_CARRYING, HoennSeek_EventScript_PostCarrying
	goto_if_set FLAG_HOENN_POST_TOLD, HoennSeek_EventScript_PostOffer
	msgbox HoennSeek_Text_PostAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_POST_TOLD
HoennSeek_EventScript_PostOffer:
	goto_if_unset FLAG_HOENN_POST_DONE, HoennSeek_EventScript_PostOfferToday
	goto_if_set FLAG_HOENN_WEEKLY_POST, HoennSeek_EventScript_PostNextWeek
HoennSeek_EventScript_PostOfferToday:
	specialvar VAR_RESULT, HoennPostCanStart
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_PostTooLate
	msgbox HoennSeek_Text_PostTakeThem, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_PostNo
	setvar VAR_HOENN_POST, HOENN_POST_CARRYING
	setflag FLAG_HOENN_DAILY_POST
	msgbox HoennSeek_Text_PostLetters, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_PostCarrying:
	specialvar VAR_RESULT, HoennPostLettersLeft
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_PostAllDelivered
	buffernumberstring STR_VAR_1, VAR_RESULT
	msgbox HoennSeek_Text_PostStillCarrying, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_PostAllDelivered:
	goto_if_set FLAG_HOENN_POST_DONE, HoennSeek_EventScript_PostWeeklyReward
	checkitemspace ITEM_RETRO_MAIL, 3
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_PostThanks, MSGBOX_DEFAULT
	giveitem ITEM_RETRO_MAIL, 3
	setflag FLAG_HOENN_POST_DONE
	setflag FLAG_HOENN_WEEKLY_POST
	setvar VAR_HOENN_POST, 0
	msgbox HoennSeek_Text_PostWeeklyPromise, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_PostWeeklyReward:
	checkitemspace ITEM_PP_UP, 1
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_PostThanksAgain, MSGBOX_DEFAULT
	giveitem ITEM_PP_UP
	setflag FLAG_HOENN_WEEKLY_POST
	setvar VAR_HOENN_POST, 0
	release
	end
HoennSeek_EventScript_PostLate:
	msgbox HoennSeek_Text_PostLate, MSGBOX_DEFAULT
	setvar VAR_HOENN_POST, 0
	release
	end
HoennSeek_EventScript_PostTooLate:
	goto_if_set FLAG_HOENN_DAILY_POST, HoennSeek_EventScript_PostDoneToday
	msgbox HoennSeek_Text_PostTooLate, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_PostDoneToday:
	msgbox HoennSeek_Text_PostDoneToday, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_PostNextWeek:
	msgbox HoennSeek_Text_PostNextWeek, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_PostNo:
	msgbox HoennSeek_Text_PostNo, MSGBOX_DEFAULT
	release
	end

@ Each person's script starts with setvar VAR_0x8004, n + this call. It returns
@ unless you carry their letter (late letters: you're told and keep them).
HoennSeek_EventScript_PostLetter::
	goto_if_lt VAR_HOENN_POST, HOENN_POST_CARRYING, HoennSeek_EventScript_StoryReturn
	goto_if_ge VAR_HOENN_POST, HOENN_POST_LATE, HoennSeek_EventScript_StoryReturn
	copyvar VAR_0x8005, VAR_0x8004
	specialvar VAR_RESULT, HoennPostCheckLate
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_PostLetterLate
	copyvar VAR_0x8004, VAR_0x8005
	specialvar VAR_RESULT, HoennPostDeliver
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryReturn
	lock
	faceplayer
	msgbox HoennSeek_Text_PostHandOver, MSGBOX_DEFAULT
	switch VAR_0x8005
	case 0, HoennSeek_EventScript_PostLetter0
	case 1, HoennSeek_EventScript_PostLetter1
	case 2, HoennSeek_EventScript_PostLetter2
	case 3, HoennSeek_EventScript_PostLetter3
	msgbox HoennSeek_Text_PostLetter4, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_PostLetterLeft
HoennSeek_EventScript_PostLetter0:
	msgbox HoennSeek_Text_PostLetter0, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_PostLetterLeft
HoennSeek_EventScript_PostLetter1:
	msgbox HoennSeek_Text_PostLetter1, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_PostLetterLeft
HoennSeek_EventScript_PostLetter2:
	msgbox HoennSeek_Text_PostLetter2, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_PostLetterLeft
HoennSeek_EventScript_PostLetter3:
	msgbox HoennSeek_Text_PostLetter3, MSGBOX_DEFAULT
HoennSeek_EventScript_PostLetterLeft:
	specialvar VAR_RESULT, HoennPostLettersLeft
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_PostLetterLast
	release
	end
HoennSeek_EventScript_PostLetterLast:
	msgbox HoennSeek_Text_PostLastLetter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_PostLetterLate:
	lock
	msgbox HoennSeek_Text_PostLetterLate, MSGBOX_DEFAULT
	release
	end

@ The bird post's PELIPPER (a cry box, then what it's doing).
HoennSeek_EventScript_PostPelipper::
	lock
	faceplayer
	playmoncry SPECIES_PELIPPER, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_PostPelipperSound, MSGBOX_DEFAULT
	waitmoncry
	goto_if_set FLAG_HOENN_POST_DONE, HoennSeek_EventScript_PostPelipperBetter
	msgbox HoennSeek_Text_PostPelipperSick, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_PostPelipperBetter:
	msgbox HoennSeek_Text_PostPelipperBetter, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_PostAsk:
	.string "Oh dear, oh dear. Do you see my\n"
	.string "PELIPPER there, in the blanket?\p"
	.string "It carries FORTREE's letters to\n"
	.string "LILYCOVE and back. But it caught a\l"
	.string "chill in the last storm.\p"
	.string "The letters pile up, and people\n"
	.string "have been waiting all week.$"

HoennSeek_Text_PostTakeThem:
	.string "There are five letters today, two\n"
	.string "for FORTREE and three for LILYCOVE.\p"
	.string "They have to arrive before evening\n"
	.string "starts at 6 PM. Will you carry them?$"

HoennSeek_Text_PostLetters:
	.string "Bless you! Let's see…\p"
	.string "FORTREE: the lady in the house on\n"
	.string "the far west tree, and the man in\l"
	.string "the house by the eastern stairs.\p"
	.string "LILYCOVE: the big man in the house\n"
	.string "north of the POKéMON CENTER, the\l"
	.string "lady who teaches POKéBLOCKS, and the\l"
	.string "man who talks about the deep sea.\p"
	.string "Before 6 PM, mind!$"

HoennSeek_Text_PostStillCarrying:
	.string "You still have {STR_VAR_1} of today's\n"
	.string "letters. Before 6 PM, mind!$"

HoennSeek_Text_PostThanks:
	.string "All five delivered, and on time!\n"
	.string "My PELIPPER's feeling better already.\p"
	.string "Here, some of my nicest paper.\n"
	.string "Write to someone you miss!$"

HoennSeek_Text_PostWeeklyPromise:
	.string "PELIPPER still can't fly far. If you\n"
	.string "help again some week, I'll find\l"
	.string "something nice for you.$"

HoennSeek_Text_PostThanksAgain:
	.string "Every letter, before 6 PM! Thank\n"
	.string "you. This is for your trouble.$"

HoennSeek_Text_PostLate:
	.string "The letters came back to me. It got\n"
	.string "too late to deliver them.\p"
	.string "That's all right. Come back on a\n"
	.string "morning or afternoon, and we'll\l"
	.string "try it again.$"

HoennSeek_Text_PostTooLate:
	.string "It's too late in the day for the\n"
	.string "letters. Evening starts at 6 PM.\p"
	.string "Come back in the morning or the\n"
	.string "afternoon, please!$"

HoennSeek_Text_PostDoneToday:
	.string "That's all the letters for today.\n"
	.string "Come back tomorrow, please!$"

HoennSeek_Text_PostNextWeek:
	.string "You've done this week's round.\n"
	.string "PELIPPER says thank you, too!$"

HoennSeek_Text_PostNo:
	.string "Oh… All right. They'll wait a\n"
	.string "little longer, I suppose.$"

HoennSeek_Text_PostHandOver:
	.string "{PLAYER} handed over a letter from\n"
	.string "the bird post.$"

HoennSeek_Text_PostLetter0:
	.string "A letter from my niece in LILYCOVE!\p"
	.string "“The S.S. TIDAL sails to OLIVINE on\n"
	.string "weekends now. Auntie, let's go!”$"

HoennSeek_Text_PostLetter1:
	.string "From my friend at LILYCOVE's harbor.\p"
	.string "“An OFFICER JENNY was asking about\n"
	.string "FORTREE. Did somebody lose a thing?”$"

HoennSeek_Text_PostLetter2:
	.string "Mail from my cousin in FORTREE!\p"
	.string "“WINONA's never at her GYM on\n"
	.string "weekends. She flies off somewhere!”$"

HoennSeek_Text_PostLetter3:
	.string "My sister in FORTREE writes…\p"
	.string "“Something invisible lives by our\n"
	.string "MART. My son swears it sells things!”$"

HoennSeek_Text_PostLetter4:
	.string "From an old friend in FORTREE.\p"
	.string "“The ALTARIA sing above METEOR\n"
	.string "FALLS on SATURDAY mornings again!”$"

HoennSeek_Text_PostLastLetter:
	.string "That was the last letter.\n"
	.string "Back to FORTREE's bird post!$"

HoennSeek_Text_PostLetterLate:
	.string "{PLAYER} checked the letters.\p"
	.string "It's past 6 PM. They're too late\n"
	.string "now. Back to FORTREE's bird post…$"

HoennSeek_Text_PostPelipperSound:
	.string "Pelip… pelipper…$"

HoennSeek_Text_PostPelipperSick:
	.string "PELIPPER is wrapped in a blanket,\n"
	.string "sniffling. It looks very sorry\l"
	.string "for itself.$"

HoennSeek_Text_PostPelipperBetter:
	.string "PELIPPER is preening its feathers.\n"
	.string "It looks almost ready to fly again.$"

@ ================================================================ Line H-11
@ LILYCOVE and MT. PYRE: H59 the painter's dragons, H60 your partner's portrait,
@ H61 the LOTTERY forgery, H62 the visitor at MT. PYRE.

@ H59/H60: the painter in the MUSEUM's 2F studio. Before the dragons are done
@ he asks about the two colors he can't find; once you've been to SOUTHERN
@ ISLAND's ENIGMA shards (or have the stone) you can describe them. After that
@ he paints your lead POKéMON (H60) and hangs it for a week.
HoennSeek_EventScript_MuseumPainter::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_DRAGONS_DONE, HoennSeek_EventScript_PortraitOffer
	goto_if_set FLAG_HOENN_GOT_ENIGMA_STONE, HoennSeek_EventScript_DragonsColors
	specialvar VAR_RESULT, HoennEnigmaShardCount
	goto_if_eq VAR_RESULT, HOENN_ENIGMA_SHARDS, HoennSeek_EventScript_DragonsColors
	goto_if_set FLAG_HOENN_DRAGONS_TOLD, HoennSeek_EventScript_DragonsWaiting
	msgbox HoennSeek_Text_DragonsAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_DRAGONS_TOLD
	release
	end
HoennSeek_EventScript_DragonsWaiting:
	goto_if_ne VAR_RESULT, 0, HoennSeek_EventScript_DragonsSomeShards
	msgbox HoennSeek_Text_DragonsWaiting, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DragonsSomeShards:
	msgbox HoennSeek_Text_DragonsSomeShards, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DragonsColors:
	goto_if_set FLAG_HOENN_DRAGONS_TOLD, HoennSeek_EventScript_DragonsColorsTold
	msgbox HoennSeek_Text_DragonsAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_DRAGONS_TOLD
HoennSeek_EventScript_DragonsColorsTold:
	checkitemspace ITEM_STAR_PIECE, 2
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_DragonsYouSawThem, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_MUSEUM_PAINTER, Common_Movement_FaceLeft
	waitmovement 0
	fadescreenswapbuffers FADE_TO_BLACK
	playse SE_BALL_TRAY_EXIT
	delay 60
	fadescreenswapbuffers FADE_FROM_BLACK
	applymovement LOCALID_HOENN_MUSEUM_PAINTER, Common_Movement_FacePlayer
	waitmovement 0
	msgbox HoennSeek_Text_DragonsDone, MSGBOX_DEFAULT
	giveitem ITEM_STAR_PIECE, 2
	setflag FLAG_HOENN_DRAGONS_DONE
	msgbox HoennSeek_Text_DragonsPortraitIntro, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_PortraitOffer
	end

@ The canvas on the left wall.
HoennSeek_EventScript_DragonsCanvas::
	goto_if_set FLAG_HOENN_DRAGONS_DONE, HoennSeek_EventScript_DragonsCanvasDone
	msgbox HoennSeek_Text_DragonsCanvasGray, MSGBOX_SIGN
	end
HoennSeek_EventScript_DragonsCanvasDone:
	msgbox HoennSeek_Text_DragonsCanvasDone, MSGBOX_SIGN
	end

@ H60: one portrait hangs at a time. HoennPortraitState answers FREE (no
@ portrait, or its copy was taken), WAITING (hung this week) or READY.
HoennSeek_EventScript_PortraitOffer:
	specialvar VAR_RESULT, HoennPortraitState
	goto_if_eq VAR_RESULT, HOENN_PORTRAIT_WAITING, HoennSeek_EventScript_PortraitWaiting
	goto_if_eq VAR_RESULT, HOENN_PORTRAIT_READY, HoennSeek_EventScript_PortraitCopy
	special HoennPortraitBufferLead
	msgbox HoennSeek_Text_PortraitAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_PortraitNo
	msgbox HoennSeek_Text_PortraitStyle, MSGBOX_DEFAULT
	multichoice 0, 0, MULTI_CONTEST_TYPE, FALSE
	goto_if_eq VAR_RESULT, CONTEST_CATEGORIES_COUNT, HoennSeek_EventScript_PortraitNo
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, HoennSeek_EventScript_PortraitNo
	copyvar VAR_0x8004, VAR_RESULT
	msgbox HoennSeek_Text_PortraitSitStill, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	delay 60
	fadescreenswapbuffers FADE_FROM_BLACK
	special HoennPortraitPaint
	msgbox HoennSeek_Text_PortraitFinished, MSGBOX_DEFAULT
	special HoennPortraitShow
	lockall
	fadescreen FADE_TO_BLACK
	showcontestpainting CONTEST_WINNER_ARTIST
	lockall
	msgbox HoennSeek_Text_PortraitHung, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_PortraitNo:
	msgbox HoennSeek_Text_PortraitNo, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_PortraitWaiting:
	msgbox HoennSeek_Text_PortraitWaiting, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_PortraitCopy:
	msgbox HoennSeek_Text_PortraitCopy, MSGBOX_DEFAULT
	specialvar VAR_0x8009, HoennPortraitPoster
	givedecoration VAR_0x8009
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_PortraitNoRoom
	setvar VAR_HOENN_PORTRAIT_WEEK, 0
	setflag FLAG_HOENN_PORTRAIT_COPY
	msgbox HoennSeek_Text_PortraitCopyAfter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_PortraitNoRoom:
	msgbox HoennSeek_Text_PortraitNoRoom, MSGBOX_DEFAULT
	release
	end

@ The portrait frame on the right wall.
HoennSeek_EventScript_PortraitWall::
	lockall
	goto_if_unset FLAG_HOENN_PORTRAIT_HUNG, HoennSeek_EventScript_PortraitWallEmpty
	specialvar VAR_RESULT, HoennPortraitState
	msgbox HoennSeek_Text_PortraitCard, MSGBOX_DEFAULT
	special HoennPortraitShow
	fadescreen FADE_TO_BLACK
	showcontestpainting CONTEST_WINNER_ARTIST
	releaseall
	end
HoennSeek_EventScript_PortraitWallEmpty:
	msgbox HoennSeek_Text_PortraitWallEmpty, MSGBOX_DEFAULT
	releaseall
	end

@ H61: one line in the LOTTERY clerk's script calls this after
@ dotimebasedevents. It returns to the clerk's own script unless LESTER is
@ caught this time (three times of day watched).
HoennSeek_EventScript_LotteryForgery::
	goto_if_set FLAG_HOENN_FORGERY_DONE, HoennSeek_EventScript_ForgeryFreeTicket
	goto_if_unset FLAG_HOENN_FORGERY_TOLD, HoennSeek_EventScript_ForgeryAsk
HoennSeek_EventScript_ForgeryWatch:
	specialvar VAR_RESULT, HoennForgeryWatch
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_StoryReturn
	goto_if_ge VAR_RESULT, 3, HoennSeek_EventScript_ForgeryCaught
	buffernumberstring STR_VAR_1, VAR_RESULT
	msgbox HoennSeek_Text_ForgeryNobody, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_ForgeryAsk:
	msgbox HoennSeek_Text_ForgeryAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_FORGERY_TOLD
	goto HoennSeek_EventScript_ForgeryWatch
HoennSeek_EventScript_ForgeryCaught:
	checkitemspace ITEM_PP_MAX
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_ForgeryHere, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_HOENN_HIDE_FORGER
	addobject LOCALID_HOENN_FORGER
	applymovement LOCALID_HOENN_FORGER, HoennSeek_Movement_ForgerWalkUp
	waitmovement 0
	msgbox HoennSeek_Text_ForgerCashes, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_ForgeryWetInk, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_FORGER, Common_Movement_FaceRight
	waitmovement 0
	msgbox HoennSeek_Text_ForgerChallenge, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_MIGUEL_4
	trainerbattle_no_intro TRAINER_MIGUEL_4, HoennSeek_Text_ForgerDefeat
	msgbox HoennSeek_Text_ForgerConfess, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_FORGER, HoennSeek_Movement_ForgerLeave
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_HOENN_FORGER
	setflag FLAG_HOENN_HIDE_FORGER
	setflag FLAG_HOENN_FORGERY_DONE
	msgbox HoennSeek_Text_ForgeryThanks, MSGBOX_DEFAULT
	giveitem ITEM_PP_MAX
	msgbox HoennSeek_Text_ForgeryFreeTicketIntro, MSGBOX_DEFAULT
	release
	end
@ After: once a week, a ticket drawn today can be drawn again.
HoennSeek_EventScript_ForgeryFreeTicket:
	goto_if_unset FLAG_DAILY_PICKED_LOTO_TICKET, HoennSeek_EventScript_StoryReturn
	goto_if_set FLAG_HOENN_WEEKLY_FREE_TICKET, HoennSeek_EventScript_StoryReturn
	msgbox HoennSeek_Text_ForgeryFreeTicket, MSGBOX_DEFAULT
	setflag FLAG_HOENN_WEEKLY_FREE_TICKET
	clearflag FLAG_DAILY_PICKED_LOTO_TICKET
	return

HoennSeek_Movement_ForgerWalkUp:
	walk_up
	walk_up
	face_up
	step_end
HoennSeek_Movement_ForgerLeave:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

@ LESTER's object only exists during the scene.
HoennSeek_EventScript_Forger::
	msgbox HoennSeek_Text_ForgerTalk, MSGBOX_NPC
	end

@ H62: the old woman on MT. PYRE 1F, looking for her GROWLITHE's grave.
HoennSeek_EventScript_PyreVisitor::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_VISITOR_GRAVE, HoennSeek_EventScript_PyreVisitorFound
	goto_if_set FLAG_HOENN_VISITOR_RECORDS, HoennSeek_EventScript_PyreVisitorRecords
	goto_if_set FLAG_HOENN_VISITOR_TOLD, HoennSeek_EventScript_PyreVisitorAgain
	msgbox HoennSeek_Text_PyreVisitorAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_VISITOR_TOLD
	release
	end
HoennSeek_EventScript_PyreVisitorAgain:
	msgbox HoennSeek_Text_PyreVisitorAgain, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_PyreVisitorRecords:
	msgbox HoennSeek_Text_PyreVisitorRecords, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_PyreVisitorFound:
	checkitemspace ITEM_CLEANSE_TAG
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	checkitemspace ITEM_SPELL_TAG
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_PyreVisitorFound, MSGBOX_DEFAULT
	giveitem ITEM_CLEANSE_TAG
	giveitem ITEM_SPELL_TAG
	msgbox HoennSeek_Text_PyreVisitorBye, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_HOENN_VISITOR_DONE
	removeobject LOCALID_HOENN_PYRE_VISITOR
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

@ One call in LAVENDER's SOUL HOUSE caretaker's script: the old ledger.
HoennSeek_EventScript_CaretakerVisitor::
	goto_if_unset FLAG_HOENN_VISITOR_TOLD, HoennSeek_EventScript_StoryReturn
	goto_if_set FLAG_HOENN_VISITOR_RECORDS, HoennSeek_EventScript_StoryReturn
	msgbox HoennSeek_Text_CaretakerLedger, MSGBOX_DEFAULT
	setflag FLAG_HOENN_VISITOR_RECORDS
	release
	end

@ The grave on MT. PYRE 2F.
HoennSeek_EventScript_PyreGrave::
	lockall
	goto_if_unset FLAG_HOENN_VISITOR_RECORDS, HoennSeek_EventScript_PyreGravePlain
	goto_if_set FLAG_HOENN_VISITOR_GRAVE, HoennSeek_EventScript_PyreGraveAgain
	msgbox HoennSeek_Text_PyreGraveFound, MSGBOX_DEFAULT
	setflag FLAG_HOENN_VISITOR_GRAVE
	releaseall
	end
HoennSeek_EventScript_PyreGravePlain:
	msgbox HoennSeek_Text_PyreGravePlain, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_PyreGraveAgain:
	goto_if_unset FLAG_HOENN_VISITOR_DONE, HoennSeek_EventScript_PyreGraveNamed
	msgbox HoennSeek_Text_PyreGraveAgain, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_PyreGraveNamed:
	msgbox HoennSeek_Text_PyreGraveNamed, MSGBOX_DEFAULT
	releaseall
	end

@ ---------------------------------------------------------------- texts
HoennSeek_Text_DragonsAsk:
	.string "I'm painting the two dragons of the\n"
	.string "old LILYCOVE legend, the red one and\p"
	.string "the blue one. But the colors…\n"
	.string "Nobody alive has seen them.\p"
	.string "Sailors say they rest near SOUTHERN\n"
	.string "ISLAND. If you ever find a trace of\l"
	.string "them, come and tell me the colors.$"

HoennSeek_Text_DragonsWaiting:
	.string "The canvas is still gray.\n"
	.string "SOUTHERN ISLAND, the sailors say.\l"
	.string "Something left behind there…$"

HoennSeek_Text_DragonsSomeShards:
	.string "You found shards that glow? Red and\n"
	.string "blue, but only a little?\p"
	.string "Find all of them and tell me again.\n"
	.string "I want the whole color.$"

HoennSeek_Text_DragonsYouSawThem:
	.string "That glow… you've held the stone\n"
	.string "they left behind, haven't you?\p"
	.string "A warm red, like a sunset. A deep\n"
	.string "blue, like the sea at night.\l"
	.string "Yes. Hold still, I'll paint now!$"

HoennSeek_Text_DragonsDone:
	.string "There! LATIAS in red, LATIOS in\n"
	.string "blue. Twenty years of gray, done.\p"
	.string "I owe you more than paint. Take\n"
	.string "these. They're the same glow.$"

HoennSeek_Text_DragonsPortraitIntro:
	.string "And now my brush wants more.\n"
	.string "How about your partner?$"

HoennSeek_Text_DragonsCanvasGray:
	.string "Two dragons, sketched in gray.\n"
	.string "The colors haven't been painted.$"

HoennSeek_Text_DragonsCanvasDone:
	.string "LATIAS and LATIOS, red and blue,\n"
	.string "flying over LILYCOVE's harbor.$"

HoennSeek_Text_PortraitAsk:
	.string "I'd like to paint {STR_VAR_1}.\n"
	.string "May I?$"

HoennSeek_Text_PortraitStyle:
	.string "Which contest style should I\n"
	.string "paint it in?$"

HoennSeek_Text_PortraitSitStill:
	.string "Wonderful. Stay just like that…$"

HoennSeek_Text_PortraitFinished:
	.string "Done! Have a look.$"

HoennSeek_Text_PortraitHung:
	.string "It'll hang on the right wall for a\n"
	.string "week. Then come back and I'll give\l"
	.string "you a poster of it for your base.$"

HoennSeek_Text_PortraitNo:
	.string "Another day, then. My brush\n"
	.string "will wait.$"

HoennSeek_Text_PortraitWaiting:
	.string "{STR_VAR_1}'s portrait is on the wall\n"
	.string "this week. Come back next week for\l"
	.string "the poster.$"

HoennSeek_Text_PortraitCopy:
	.string "{STR_VAR_1}'s week on the wall is up.\n"
	.string "Here's a poster to remember it by.$"

HoennSeek_Text_PortraitCopyAfter:
	.string "It's in your PC with your other\n"
	.string "decorations. The frame is free for\l"
	.string "a new portrait now.$"

HoennSeek_Text_PortraitNoRoom:
	.string "Your decoration PC is full.\n"
	.string "Make some room and come back.$"

HoennSeek_Text_PortraitCard:
	.string "A card under the frame says\n"
	.string "“{STR_VAR_1}, a partner.”$"

HoennSeek_Text_PortraitWallEmpty:
	.string "An empty frame. The card says\n"
	.string "“For a POKéMON and its TRAINER.”$"

HoennSeek_Text_ForgeryAsk:
	.string "Can I tell you something quietly?\n"
	.string "Someone keeps cashing winning\l"
	.string "tickets that were never drawn.\p"
	.string "Fakes, I'm sure. He must come at\n"
	.string "a different time each day.\p"
	.string "If you drop by in the morning, the\n"
	.string "day, the evening and at night, I'm\l"
	.string "sure we'll catch him.$"

HoennSeek_Text_ForgeryNobody:
	.string "No one suspicious yet. That's {STR_VAR_1}\n"
	.string "of three watches today. Try another\l"
	.string "time of day.$"

HoennSeek_Text_ForgeryHere:
	.string "Psst! That's him, coming in now.\n"
	.string "Stay close.$"

HoennSeek_Text_ForgerCashes:
	.string "GENTLEMAN: Good day! A winning\n"
	.string "ticket, if you please. First prize.$"

HoennSeek_Text_ForgeryWetInk:
	.string "Sir, the ink on this number is\n"
	.string "still wet!$"

HoennSeek_Text_ForgerChallenge:
	.string "LESTER: You've been watching me?\n"
	.string "Then let's see you stop me!$"

HoennSeek_Text_ForgerDefeat:
	.string "Not a bad copy of a TRAINER.\n"
	.string "But you were the real thing.$"

HoennSeek_Text_ForgerConfess:
	.string "LESTER: All right, all right. I'll\n"
	.string "give back every prize. The ink was\l"
	.string "always the weak part.$"

HoennSeek_Text_ForgeryThanks:
	.string "You caught him! The store owes you.\n"
	.string "Please, take this.$"

HoennSeek_Text_ForgeryFreeTicketIntro:
	.string "And once a week, if you've already\n"
	.string "drawn your ticket, I'll let you draw\l"
	.string "again. Just between us.$"

HoennSeek_Text_ForgeryFreeTicket:
	.string "You again! This week's extra\n"
	.string "ticket is yours. Go ahead.$"

HoennSeek_Text_ForgerTalk:
	.string "Just here for the LOTTERY…$"

HoennSeek_Text_PyreVisitorAsk:
	.string "My GROWLITHE, RUSTY, was buried on\n"
	.string "this mountain long ago. I lived in\l"
	.string "KANTO then, and I came all this way.\p"
	.string "But there are so many stones, and\n"
	.string "my eyes aren't what they were.\p"
	.string "The SOUL HOUSE in LAVENDER kept\n"
	.string "the records. Could you ask there?$"

HoennSeek_Text_PyreVisitorAgain:
	.string "The SOUL HOUSE in LAVENDER TOWN.\n"
	.string "They wrote down where RUSTY went.$"

HoennSeek_Text_PyreVisitorRecords:
	.string "The second floor, a stone with a\n"
	.string "bone carved on it? Would you look\l"
	.string "for it? The stairs are hard for me.$"

HoennSeek_Text_PyreVisitorFound:
	.string "You found RUSTY's stone…\n"
	.string "“Ever loyal.” That was him.\p"
	.string "I can visit him properly now.\n"
	.string "These kept me safe on the way up.\l"
	.string "I won't need them any more.$"

HoennSeek_Text_PyreVisitorBye:
	.string "Thank you, dear. I'll go and\n"
	.string "sit with him a while.$"

HoennSeek_Text_CaretakerLedger:
	.string "A GROWLITHE from KANTO, buried on\n"
	.string "MT. PYRE? Let me see the old ledger…\p"
	.string "Here. RUSTY, second floor, a stone\n"
	.string "with a bone carved on it.$"

HoennSeek_Text_PyreGravePlain:
	.string "Someone's POKéMON rests here.$"

HoennSeek_Text_PyreGraveFound:
	.string "A bone is carved on the stone.\n"
	.string "“RUSTY. Ever loyal.”$"

HoennSeek_Text_PyreGraveNamed:
	.string "“RUSTY. Ever loyal.”$"

HoennSeek_Text_PyreGraveAgain:
	.string "“RUSTY. Ever loyal.”\n"
	.string "Fresh flowers lie in front of it.$"

@ ================================================================ Line H-12
@ MOSSDEEP, SHOAL CAVE and SOOTOPOLIS: H63 the ARON in STEVEN's house, H64 the
@ bell for SOOTOPOLIS, H65 the diving dare, H66 the door guard retires.

@ ---------------------------------------------------------------- H63
@ An ARON from GRANITE CAVE has been gnawing the display cases in STEVEN's
@ empty house (MossdeepCity_StevensHouse (9,4), FLAG_HOENN_HIDE_ARON_HOUSE).
@ YES: it walks behind you in place of your follower
@ (HoennStoriesFollowerOverride) to its mother LAIRON in GRANITE CAVE 1F
@ (31,10), shown from then on. METAL COAT; STEVEN's letter gains a P.S.
HoennSeek_EventScript_StevensAron::
	lock
	faceplayer
	playmoncry SPECIES_ARON, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_AronSound, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_StevensAron, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_StevensAronAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_StevensAronStays
	msgbox HoennSeek_Text_StevensAronFollows, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HOENN_ARON_FOLLOWING
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_STEVENS_ARON
	setflag FLAG_HOENN_HIDE_ARON_HOUSE
	updatefollowingmon
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end
HoennSeek_EventScript_StevensAronStays:
	msgbox HoennSeek_Text_StevensAronStays, MSGBOX_DEFAULT
	release
	end

@ Talking to it while it follows you.
HoennSeek_EventScript_AronFollower::
	lock
	playmoncry SPECIES_ARON, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_AronSound, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_AronFollower, MSGBOX_DEFAULT
	release
	end

@ Its mother in GRANITE CAVE 1F: shown once the ARON follows you, and from
@ then on with the ARON back at her side.
HoennSeek_EventScript_GraniteLairon::
	lock
	faceplayer
	playmoncry SPECIES_LAIRON, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_LaironSound, MSGBOX_DEFAULT
	waitmoncry
	goto_if_unset FLAG_HOENN_ARON_FOLLOWING, HoennSeek_EventScript_GraniteLaironHome
	checkitemspace ITEM_METAL_COAT
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_LaironReunion, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	clearflag FLAG_HOENN_ARON_FOLLOWING
	setflag FLAG_HOENN_ARON_DONE
	updatefollowingmon
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox HoennSeek_Text_LaironGift, MSGBOX_DEFAULT
	giveitem ITEM_METAL_COAT
	release
	end
HoennSeek_EventScript_GraniteLaironHome:
	msgbox HoennSeek_Text_LaironHome, MSGBOX_DEFAULT
	release
	end

@ STEVEN's letter (HoennSeek_EventScript_StevensLetter calls this last).
HoennSeek_EventScript_StevensLetterAron::
	goto_if_unset FLAG_HOENN_ARON_DONE, HoennSeek_EventScript_StevensLetterAronNone
	msgbox HoennSeek_Text_StevensLetterAron, MSGBOX_DEFAULT
HoennSeek_EventScript_StevensLetterAronNone:
	return

@ ---------------------------------------------------------------- H64
@ The "first" script of SHOAL CAVE's old man (npc_hints.json): he asks once
@ for 8 SHOAL SALT and 8 SHOAL SHELLS (two days of both tides) for a big SHELL
@ BELL for SOOTOPOLIS. While he waits he only talks about it; once it's made
@ he's back to his own script and hint lines. A SHELL BELL for you; the big
@ one hangs by SOOTOPOLIS's lake (HoennSeek_EventScript_SootopolisBell).
HoennSeek_EventScript_ShoalBell::
	goto_if_set FLAG_HOENN_BELL_DONE, HoennSeek_EventScript_ShoalBellReturn
	goto_if_set FLAG_HOENN_BELL_TOLD, HoennSeek_EventScript_ShoalBellCheck
	lock
	faceplayer
	msgbox HoennSeek_Text_ShoalBellAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_BELL_TOLD
	release
	end
HoennSeek_EventScript_ShoalBellCheck:
	lock
	faceplayer
	checkitem ITEM_SHOAL_SALT, 8
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ShoalBellRemind
	checkitem ITEM_SHOAL_SHELL, 8
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ShoalBellRemind
	checkitemspace ITEM_SHELL_BELL
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_ShoalBellMake, MSGBOX_DEFAULT
	removeitem ITEM_SHOAL_SALT, 8
	removeitem ITEM_SHOAL_SHELL, 8
	setflag FLAG_HOENN_BELL_DONE
	giveitem ITEM_SHELL_BELL
	msgbox HoennSeek_Text_ShoalBellDone, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ShoalBellRemind:
	msgbox HoennSeek_Text_ShoalBellRemind, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ShoalBellReturn:
	return

@ The bell's tree by SOOTOPOLIS's lake (bg event (14,45), read from (13,45)).
HoennSeek_EventScript_SootopolisBell::
	lockall
	goto_if_set FLAG_HOENN_BELL_DONE, HoennSeek_EventScript_SootopolisBellHung
	msgbox HoennSeek_Text_SootopolisBellEmpty, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_SootopolisBellHung:
	playse SE_M_HEAL_BELL
	waitse
	msgbox HoennSeek_Text_SootopolisBellHung, MSGBOX_DEFAULT
	releaseall
	end

@ ---------------------------------------------------------------- H65
@ TAD on SOOTOPOLIS's west shore (13,44) dared his friend WES to DIVE in the
@ crater lake. WES found an air pocket under the crater
@ (SootopolisCity_AirPocket_hoenn, reached by pressing B on the bubbles at
@ the west end of the cave under the lake) and is too scared to swim back.
@ KING'S ROCK from WES (FLAG_HOENN_DARE_FOUND, his object flag), HEART SCALE
@ from TAD. Finding WES first works too.
HoennSeek_EventScript_DareBoy::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_DARE_DONE, HoennSeek_EventScript_DareBoyAfter
	goto_if_set FLAG_HOENN_DARE_FOUND, HoennSeek_EventScript_DareBoyThanks
	goto_if_set FLAG_HOENN_DARE_TOLD, HoennSeek_EventScript_DareBoyAgain
	msgbox HoennSeek_Text_DareBoy, MSGBOX_DEFAULT
	setflag FLAG_HOENN_DARE_TOLD
	release
	end
HoennSeek_EventScript_DareBoyAgain:
	msgbox HoennSeek_Text_DareBoyAgain, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DareBoyThanks:
	checkitemspace ITEM_HEART_SCALE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_DareBoyThanks, MSGBOX_DEFAULT
	giveitem ITEM_HEART_SCALE
	setflag FLAG_HOENN_DARE_TOLD
	setflag FLAG_HOENN_DARE_DONE
	msgbox HoennSeek_Text_DareBoyLesson, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DareBoyAfter:
	msgbox HoennSeek_Text_DareBoyAfter, MSGBOX_DEFAULT
	release
	end

@ WES, in the air pocket.
HoennSeek_EventScript_DareFriend::
	lock
	faceplayer
	checkitemspace ITEM_KINGS_ROCK
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	goto_if_set FLAG_HOENN_DARE_TOLD, HoennSeek_EventScript_DareFriendSent
	msgbox HoennSeek_Text_DareFriend, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_DareFriendGift
HoennSeek_EventScript_DareFriendSent:
	msgbox HoennSeek_Text_DareFriendSent, MSGBOX_DEFAULT
HoennSeek_EventScript_DareFriendGift:
	giveitem ITEM_KINGS_ROCK
	msgbox HoennSeek_Text_DareFriendBye, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_DARE_FRIEND
	setflag FLAG_HOENN_DARE_FOUND
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

@ Underwater_SootopolisCity's ON_DIVE_WARP: B on the bubbles at (6,6)
@ surfaces in the air pocket, anywhere else in the lake as before.
HoennSeek_EventScript_UnderSootopolisDive::
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8004, 6, HoennSeek_EventScript_UnderSootopolisLake
	goto_if_ne VAR_0x8005, 6, HoennSeek_EventScript_UnderSootopolisLake
	setdivewarp MAP_SOOTOPOLIS_CITY_AIR_POCKET_HOENN, 10, 17
	end
HoennSeek_EventScript_UnderSootopolisLake:
	setdivewarp MAP_SOOTOPOLIS_CITY, 29, 53
	end

@ ---------------------------------------------------------------- H66
@ SOOTOPOLIS's CAVE OF ORIGIN guard: one call after faceplayer in
@ SootopolisCity_EventScript_CaveOfOriginExpert. Once JUAN's weekend chain is
@ done he hands the door over to you (someone JUAN trusts) and retires to the
@ lake's west shore (14,41); SootopolisCity_EventScript_SetExpertBlockCaveEntrance
@ puts him there on later visits, so the way into CAVE OF ORIGIN is open.
HoennSeek_EventScript_DoorGuard::
	goto_if_set FLAG_HOENN_GUARD_RETIRED, HoennSeek_EventScript_DoorGuardRetired
	goto_if_ne VAR_HOENN_CHAIN_JUAN, HOENN_CHAIN_DONE, HoennSeek_EventScript_DoorGuardReturn
	msgbox HoennSeek_Text_DoorGuardRetires, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HOENN_GUARD_RETIRED
	fadescreenswapbuffers FADE_TO_BLACK
	setobjectxyperm LOCALID_SOOTOPOLIS_EXPERT, 14, 41
	setobjectxy LOCALID_SOOTOPOLIS_EXPERT, 14, 41
	setobjectmovementtype LOCALID_SOOTOPOLIS_EXPERT, MOVEMENT_TYPE_FACE_RIGHT
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox HoennSeek_Text_DoorGuardOpen, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DoorGuardRetired:
	msgbox HoennSeek_Text_DoorGuardShore, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DoorGuardReturn:
	return

@ From SootopolisCity_EventScript_SetExpertBlockCaveEntrance (OnTransition).
HoennSeek_EventScript_DoorGuardPlace::
	goto_if_unset FLAG_HOENN_GUARD_RETIRED, HoennSeek_EventScript_DoorGuardReturn
	setobjectxyperm LOCALID_SOOTOPOLIS_EXPERT, 14, 41
	setobjectmovementtype LOCALID_SOOTOPOLIS_EXPERT, MOVEMENT_TYPE_FACE_RIGHT
	return

@ ---------------------------------------------------------------- texts
HoennSeek_Text_AronSound:
	.string "Ron… ron!$"

HoennSeek_Text_LaironSound:
	.string "Gwrooon!$"

HoennSeek_Text_StevensAron:
	.string "A small ARON is gnawing on the metal\n"
	.string "frame of a display case.\p"
	.string "Gray rock dust from GRANITE CAVE\n"
	.string "is still caked on its feet.$"

HoennSeek_Text_StevensAronAsk:
	.string "Take the ARON home to GRANITE CAVE?$"

HoennSeek_Text_StevensAronFollows:
	.string "The ARON let go of the case and\n"
	.string "trotted after you!$"

HoennSeek_Text_StevensAronStays:
	.string "The ARON went back to chewing on\n"
	.string "the case.$"

HoennSeek_Text_AronFollower:
	.string "The ARON is nibbling your BAG's\n"
	.string "buckle. It keeps sniffing toward\l"
	.string "DEWFORD and GRANITE CAVE.$"

HoennSeek_Text_LaironReunion:
	.string "The LAIRON's eyes lit up! The ARON\n"
	.string "ran to it and pressed itself against\l"
	.string "its mother's side.$"

HoennSeek_Text_LaironGift:
	.string "The LAIRON nudged something shiny\n"
	.string "toward you with its nose.$"

HoennSeek_Text_LaironHome:
	.string "The LAIRON keeps watch over the\n"
	.string "cave. Its ARON is asleep against\l"
	.string "its side.$"

HoennSeek_Text_StevensLetterAron:
	.string "A new note is tucked under the\n"
	.string "letter, in the same handwriting:\p"
	.string "“P.S. The neighbors say someone\n"
	.string "walked an ARON home from my house.\p"
	.string "Thank you. Display cases can be\n"
	.string "fixed. A lost ARON can't.”$"

HoennSeek_Text_ShoalBellAsk:
	.string "SOOTOPOLIS is still rebuilding\n"
	.string "after the storms, you know.\p"
	.string "I'd like to give them a SHELL BELL\n"
	.string "big enough to hang by the lake.\p"
	.string "That takes 8 SHOAL SALT and\n"
	.string "8 SHOAL SHELLS. The tides only\l"
	.string "leave 4 of each a day, mind.\p"
	.string "Bring them, and I'll make you a\n"
	.string "SHELL BELL as well.$"

HoennSeek_Text_ShoalBellRemind:
	.string "8 SHOAL SALT and 8 SHOAL SHELLS\n"
	.string "for SOOTOPOLIS's bell. The salt at\l"
	.string "low tide, the shells at high tide.$"

HoennSeek_Text_ShoalBellMake:
	.string "That's all of them!\n"
	.string "Give me a moment…\p"
	.string "There. One great bell for the city,\n"
	.string "and a small one for you.$"

HoennSeek_Text_ShoalBellDone:
	.string "I'll row the big one over to\n"
	.string "SOOTOPOLIS myself. Go and hear it\l"
	.string "ring by the lake!$"

HoennSeek_Text_SootopolisBellEmpty:
	.string "An empty hook hangs from this tree.\n"
	.string "“Reserved for SOOTOPOLIS's\l"
	.string "new bell.”$"

HoennSeek_Text_SootopolisBellHung:
	.string "A great SHELL BELL hangs from the\n"
	.string "tree. It chimed softly in the wind.\p"
	.string "“From SHOAL CAVE, for SOOTOPOLIS.”$"

HoennSeek_Text_DareBoy:
	.string "TAD: I dared WES to DIVE in the lake,\n"
	.string "and he went straight down!\p"
	.string "But he never came back up. That was\n"
	.string "this morning…\p"
	.string "If you can DIVE, could you look for\n"
	.string "him? Please don't tell my mom.$"

HoennSeek_Text_DareBoyAgain:
	.string "TAD: WES went down by this shore.\n"
	.string "Maybe he swam west, under the rock?$"

HoennSeek_Text_DareBoyThanks:
	.string "TAD: WES is okay? There's air under\n"
	.string "the crater? Phew!\p"
	.string "No more dares. I mean it. Here, I\n"
	.string "was saving this for my collection.$"

HoennSeek_Text_DareBoyLesson:
	.string "TAD: Next time I'll DIVE first.\n"
	.string "Or, you know. Never.$"

HoennSeek_Text_DareBoyAfter:
	.string "TAD: WES says the air pocket was\n"
	.string "the coolest thing ever. I'm still\l"
	.string "not going down there.$"

HoennSeek_Text_DareFriend:
	.string "WES: Whoa! Someone else came down!\p"
	.string "My friend dared me to DIVE. I found\n"
	.string "this cave full of air, but the swim\l"
	.string "back looked way too long.\p"
	.string "You made it look easy. Here, I found\n"
	.string "this on the bottom.$"

HoennSeek_Text_DareFriendSent:
	.string "WES: TAD sent you? He's probably\n"
	.string "freaking out.\p"
	.string "I found this cave full of air, but\n"
	.string "the swim back looked way too long.\p"
	.string "You made it look easy. Here, I found\n"
	.string "this on the bottom.$"

HoennSeek_Text_DareFriendBye:
	.string "WES: If you got here, I can get back.\n"
	.string "See you up top!$"

HoennSeek_Text_DoorGuardRetires:
	.string "JUAN spoke to me about you.\n"
	.string "He trusts you, you know.\p"
	.string "I've watched this door since the day\n"
	.string "the city sealed it. That's long\l"
	.string "enough for one old man.\p"
	.string "The CAVE OF ORIGIN is yours to\n"
	.string "watch now. I'm off to the lake.$"

HoennSeek_Text_DoorGuardOpen:
	.string "The way into the CAVE OF ORIGIN\n"
	.string "is open now.$"

HoennSeek_Text_DoorGuardShore:
	.string "Retired, at last! I watch the water\n"
	.string "now, not a door.\p"
	.string "You'll keep an eye on the CAVE OF\n"
	.string "ORIGIN for us, won't you?$"

@ ================================================================ Line H-13
@ PACIFIDLOG and EVER GRANDE: H67 the CORSOLA reef, H68 the ELITE FOUR's
@ open house.

@ ---------------------------------------------------------------- H67
@ The reef keeper on PACIFIDLOG's east raft (19,21) is regrowing the coral
@ under the rafts. A CORSOLA in your party (checkspecies) visits once a day
@ (FLAG_HOENN_DAILY_REEF); VAR_HOENN_STORY_REEF counts the visits. After the
@ third, BIG PEARL, and two CORSOLA live under the rafts
@ (FLAG_HOENN_HIDE_REEF_CORSOLA, cleared by HoennUpdateStoriesHoenn).
HoennSeek_EventScript_ReefKeeper::
	lock
	faceplayer
	goto_if_eq VAR_HOENN_STORY_REEF, HOENN_REEF_DONE, HoennSeek_EventScript_ReefDone
	goto_if_eq VAR_HOENN_STORY_REEF, HOENN_REEF_SHOWN_THREE, HoennSeek_EventScript_ReefReward
	goto_if_ne VAR_HOENN_STORY_REEF, HOENN_REEF_NONE, HoennSeek_EventScript_ReefVisit
	msgbox HoennSeek_Text_ReefIntro, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_REEF, HOENN_REEF_TOLD
HoennSeek_EventScript_ReefVisit:
	goto_if_set FLAG_HOENN_DAILY_REEF, HoennSeek_EventScript_ReefTomorrow
	checkspecies SPECIES_CORSOLA
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ReefNoCorsola
	msgbox HoennSeek_Text_ReefLetItSwim, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_CORSOLA, CRY_MODE_NORMAL
	waitmoncry
	msgbox HoennSeek_Text_ReefSwims, MSGBOX_DEFAULT
	setflag FLAG_HOENN_DAILY_REEF
	addvar VAR_HOENN_STORY_REEF, 1
	goto_if_eq VAR_HOENN_STORY_REEF, HOENN_REEF_SHOWN_THREE, HoennSeek_EventScript_ReefThird
	goto_if_eq VAR_HOENN_STORY_REEF, 3, HoennSeek_EventScript_ReefSecond
	msgbox HoennSeek_Text_ReefFirst, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ReefSecond:
	msgbox HoennSeek_Text_ReefSecond, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ReefThird:
	msgbox HoennSeek_Text_ReefThird, MSGBOX_DEFAULT
HoennSeek_EventScript_ReefReward:
	checkitemspace ITEM_BIG_PEARL
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_ReefThanks, MSGBOX_DEFAULT
	giveitem ITEM_BIG_PEARL
	setvar VAR_HOENN_STORY_REEF, HOENN_REEF_DONE
	closemessage
	clearflag FLAG_HOENN_HIDE_REEF_CORSOLA
	addobject LOCALID_HOENN_REEF_CORSOLA_1
	addobject LOCALID_HOENN_REEF_CORSOLA_2
	playmoncry SPECIES_CORSOLA, CRY_MODE_NORMAL
	waitmoncry
	msgbox HoennSeek_Text_ReefMovedIn, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ReefTomorrow:
	msgbox HoennSeek_Text_ReefTomorrow, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ReefNoCorsola:
	msgbox HoennSeek_Text_ReefNoCorsola, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ReefDone:
	msgbox HoennSeek_Text_ReefDone, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- H68
@ SUNDAYS after WALLACE (HoennE4OpenHouseToday): the ELITE FOUR sit at the
@ table in EVER GRANDE's POKéMON CENTER, out of uniform, one line each. The
@ table's EXPERT and his MEDITITE are out (FLAG_HOENN_E4_OPEN_HOUSE_AWAY).
@ The LEAGUE's door guards turn you away that day, so they're never in their
@ rooms and at the table at once. No reward.
HoennSeek_EventScript_OpenHouseSidney::
	lock
	faceplayer
	setflag FLAG_HOENN_E4_OPEN_HOUSE_MET
	msgbox HoennSeek_Text_OpenHouseSidney, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_OpenHousePhoebe::
	lock
	faceplayer
	setflag FLAG_HOENN_E4_OPEN_HOUSE_MET
	msgbox HoennSeek_Text_OpenHousePhoebe, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_OpenHouseGlacia::
	lock
	faceplayer
	setflag FLAG_HOENN_E4_OPEN_HOUSE_MET
	msgbox HoennSeek_Text_OpenHouseGlacia, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_OpenHouseDrake::
	lock
	faceplayer
	setflag FLAG_HOENN_E4_OPEN_HOUSE_MET
	msgbox HoennSeek_Text_OpenHouseDrake, MSGBOX_DEFAULT
	release
	end

@ From EverGrandeCity_PokemonLeague_1F_OnTransition, before the guards are
@ placed: on an open-house day they block the door again.
HoennSeek_EventScript_LeagueSundayArm::
	specialvar VAR_RESULT, HoennE4OpenHouse
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_LeagueSundayReturn
	clearflag FLAG_ENTERED_ELITE_FOUR
HoennSeek_EventScript_LeagueSundayReturn:
	return

@ From EverGrandeCity_PokemonLeague_1F_EventScript_DoorGuard, after lockall.
HoennSeek_EventScript_LeagueSundayClosed::
	specialvar VAR_RESULT, HoennE4OpenHouse
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_LeagueSundayReturn
	msgbox HoennSeek_Text_LeagueSundayClosed, MSGBOX_DEFAULT
	releaseall
	end

@ ---------------------------------------------------------------- texts
HoennSeek_Text_ReefIntro:
	.string "See the coral on the beams under\n"
	.string "our rafts? It used to glow pink.\p"
	.string "The currents shifted, and the\n"
	.string "CORSOLA stopped coming. Without\l"
	.string "them, the coral just sleeps.\p"
	.string "A CORSOLA's visit wakes it, a little\n"
	.string "more each day. If you have one,\l"
	.string "would you let it swim here?$"

HoennSeek_Text_ReefLetItSwim:
	.string "Oh, a CORSOLA! Let it swim under the\n"
	.string "raft for a while!$"

HoennSeek_Text_ReefSwims:
	.string "The CORSOLA slipped into the water\n"
	.string "and drifted along the raft beams.$"

HoennSeek_Text_ReefFirst:
	.string "Look! Tiny pink buds are opening\n"
	.string "wherever it swam.\p"
	.string "That's enough for one day. Could\n"
	.string "you bring it back tomorrow?$"

HoennSeek_Text_ReefSecond:
	.string "Yesterday's buds have branched out!\n"
	.string "They're reaching for the next beam.\p"
	.string "One more visit, I think. Tomorrow?$"

HoennSeek_Text_ReefThird:
	.string "The whole underside is pink again!\n"
	.string "Hear that? Something down there\l"
	.string "answered your CORSOLA's call.$"

HoennSeek_Text_ReefThanks:
	.string "Thank you! A diver brought this up\n"
	.string "from the old reef. It's yours.$"

HoennSeek_Text_ReefMovedIn:
	.string "Two wild CORSOLA have come back to\n"
	.string "live under the rafts!$"

HoennSeek_Text_ReefTomorrow:
	.string "The coral is resting after today's\n"
	.string "visit. Come back tomorrow!$"

HoennSeek_Text_ReefNoCorsola:
	.string "If you catch a CORSOLA, bring it\n"
	.string "here. The coral will wake for it.$"

HoennSeek_Text_ReefDone:
	.string "The CORSOLA under the rafts keep\n"
	.string "the coral glowing now.\p"
	.string "At night you can see it from the\n"
	.string "rafts. PACIFIDLOG looks lit up!$"

HoennSeek_Text_OpenHouseSidney:
	.string "SIDNEY: Don't ask about the cards.\p"
	.string "DRAKE says he learned the game at\n"
	.string "sea. I believe him now. I'm out a\l"
	.string "week of lunches.$"

HoennSeek_Text_OpenHousePhoebe:
	.string "PHOEBE: On SUNDAYS nobody calls us\n"
	.string "ELITE anything. It's nice!\p"
	.string "Grandma says resting is training\n"
	.string "too. She's right, as usual.$"

HoennSeek_Text_OpenHouseGlacia:
	.string "GLACIA: I came south looking for\n"
	.string "battles hot enough to melt me.\p"
	.string "Today I only want warm tea and for\n"
	.string "SIDNEY to stop shuffling so loudly.$"

HoennSeek_Text_OpenHouseDrake:
	.string "DRAKE: Hah! SIDNEY plays like he\n"
	.string "battles, all in on the first turn.\p"
	.string "A sailor learns to wait for the tide.\n"
	.string "Pull up a chair. Next hand?$"

HoennSeek_Text_LeagueSundayClosed:
	.string "The LEAGUE is closed on SUNDAYS.\p"
	.string "The ELITE FOUR spend the day at the\n"
	.string "POKéMON CENTER down in the city.$"
