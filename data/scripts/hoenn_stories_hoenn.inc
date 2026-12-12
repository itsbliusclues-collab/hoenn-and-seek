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
	.string "Pokémon grow stronger from every\l"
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
	special HasEnoughMonsForDoubleBattle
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
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_HOENN_TWIN_MIA
	removeobject LOCALID_HOENN_TWIN_PIA
	removeobject LOCALID_HOENN_TWINS_WINGULL_1
	removeobject LOCALID_HOENN_TWINS_WINGULL_2
	setflag FLAG_HOENN_HIDE_TWINS_RACE
	fadescreen FADE_FROM_BLACK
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
	.string "PIA: And mine always wins.\n"
	.string "MIA: It does NOT.\p"
	.string "PIA: You! You can be the judge.\n"
	.string "Watch closely. Ready…\l"
	.string "set… GO!$"

HoennSeek_Text_TwinsAgain:
	.string "MIA: The judge is back!\n"
	.string "PIA: Watch properly this time.\l"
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
	.string "MIA: See? I told you!\n"
	.string "PIA: The judge was looking at the\l"
	.string "wrong bird. That doesn't count.$"

HoennSeek_Text_TwinsSaidPia:
	.string "PIA: Ha! Thank you, judge.\n"
	.string "MIA: The judge needs glasses.\l"
	.string "That doesn't count.$"

HoennSeek_Text_TwinsSaidTie:
	.string "MIA and PIA: A tie?!\p"
	.string "MIA: There's no such thing as a tie.\n"
	.string "PIA: For once, she's right.$"

HoennSeek_Text_TwinsComeBack:
	.string "MIA: Come back tomorrow morning\n"
	.string "and judge again!\l"
	.string "PIA: A better judge, hopefully.$"

HoennSeek_Text_TwinsChallenge:
	.string "MIA: We've decided something.\n"
	.string "PIA: No more judges.\p"
	.string "MIA: Judges never agree with us.\n"
	.string "PIA: So we're racing YOU.\p"
	.string "MIA and PIA: Both of us, both of\n"
	.string "our birds. Ready… set…$"

HoennSeek_Text_TwinsNeedTwo:
	.string "PIA: Wait, you need two Pokémon\n"
	.string "that can battle. Two against two!$"

HoennSeek_Text_TwinsDefeat:
	.string "MIA: We lost…\n"
	.string "PIA: …together, at least.$"

HoennSeek_Text_TwinsAfterBattle:
	.string "MIA: You win. Fair and square.\n"
	.string "PIA: Even I can't argue with that.\p"
	.string "MIA: Here, this is from our beach.\n"
	.string "PIA: It's the best sand. MY idea.\l"
	.string "MIA: MY idea.$"

HoennSeek_Text_TwinsBye:
	.string "MIA: We're going home to train.\n"
	.string "PIA: As a team. For once.$"

HoennSeek_Text_TwinsTomorrow:
	.string "MIA: Our birds are tired out.\n"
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
	fadescreen FADE_TO_BLACK
	playse SE_M_ATTRACT
	waitse
	fadescreen FADE_FROM_BLACK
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
	fadeoutbgm 0
	removeobject LOCALID_HOENN_LOST_RESEARCHER
	setflag FLAG_HOENN_HIDE_RESEARCHER
	fadeinbgm 0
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
	getplayerxy VAR_0x8004, VAR_0x8005
	addvar VAR_0x8005, 2
	setobjectxyperm LOCALID_HOENN_RESEARCHER_EXIT, VAR_0x8004, VAR_0x8005
	clearflag FLAG_HOENN_HIDE_RESEARCHER_EXIT
	addobject LOCALID_HOENN_RESEARCHER_EXIT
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
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_HOENN_RESEARCHER_EXIT
	setflag FLAG_HOENN_HIDE_RESEARCHER_EXIT
	fadescreen FADE_FROM_BLACK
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
	.string "lab. It helps a Pokémon move\l"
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
