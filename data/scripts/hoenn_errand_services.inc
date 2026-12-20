@ Hoenn & Seek (Dec 19): hand-written errand services (data/hoenn/errands.json's
@ "service"). A service is called after the errand's ready text and any YES/NO; it
@ sets VAR_RESULT TRUE when it did its job (the errand is then done for its period)
@ or FALSE when the player backed out (the errand's cancel text, nothing used up).
@ It handles its own BAG-space check, since only it knows what it gives.

@ VIRIDIAN herbalist (HERBALIST_MINT): one MINT of the player's choice a week.
@ The menu is in item order, so the MINT is ITEM_LONELY_MINT + the choice.
HoennSeek_EventScript_ErrandMintService::
	message HoennSeek_Text_MintWhich
	waitmessage
	dynmultichoice 10, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_MintLonely, HoennSeek_Text_MintAdamant, HoennSeek_Text_MintNaughty, HoennSeek_Text_MintBrave, HoennSeek_Text_MintBold, HoennSeek_Text_MintImpish, HoennSeek_Text_MintLax, HoennSeek_Text_MintRelaxed, HoennSeek_Text_MintModest, HoennSeek_Text_MintMild, HoennSeek_Text_MintRash, HoennSeek_Text_MintQuiet, HoennSeek_Text_MintCalm, HoennSeek_Text_MintGentle, HoennSeek_Text_MintCareful, HoennSeek_Text_MintSassy, HoennSeek_Text_MintTimid, HoennSeek_Text_MintHasty, HoennSeek_Text_MintJolly, HoennSeek_Text_MintNaive, HoennSeek_Text_MintSerious
	goto_if_ge VAR_RESULT, 21, HoennSeek_EventScript_ErrandServiceCancel
	copyvar VAR_0x8006, VAR_RESULT
	addvar VAR_0x8006, ITEM_LONELY_MINT
	checkitemspace VAR_0x8006, 1
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ErrandMintFull
	msgbox HoennSeek_Text_MintBrewing, MSGBOX_DEFAULT
	giveitem VAR_0x8006, 1
	setvar VAR_RESULT, TRUE
	return

HoennSeek_EventScript_ErrandServiceCancel::
	setvar VAR_RESULT, FALSE
	return

@ No room: say so here and end (the errand isn't used up).
HoennSeek_EventScript_ErrandMintFull::
	msgbox HoennSeek_Text_ErrandFull, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_MintWhich:
	.string "Which nature's MINT?$"

HoennSeek_Text_MintBrewing:
	.string "Steep the leaves, strain them, cool\n"
	.string "them… There. Mind it doesn't spill!$"

HoennSeek_Text_MintLonely:
	.string "LONELY +ATK -DEF$"
HoennSeek_Text_MintAdamant:
	.string "ADAMANT +ATK -SP.A$"
HoennSeek_Text_MintNaughty:
	.string "NAUGHTY +ATK -SP.D$"
HoennSeek_Text_MintBrave:
	.string "BRAVE +ATK -SPE$"
HoennSeek_Text_MintBold:
	.string "BOLD +DEF -ATK$"
HoennSeek_Text_MintImpish:
	.string "IMPISH +DEF -SP.A$"
HoennSeek_Text_MintLax:
	.string "LAX +DEF -SP.D$"
HoennSeek_Text_MintRelaxed:
	.string "RELAXED +DEF -SPE$"
HoennSeek_Text_MintModest:
	.string "MODEST +SP.A -ATK$"
HoennSeek_Text_MintMild:
	.string "MILD +SP.A -DEF$"
HoennSeek_Text_MintRash:
	.string "RASH +SP.A -SP.D$"
HoennSeek_Text_MintQuiet:
	.string "QUIET +SP.A -SPE$"
HoennSeek_Text_MintCalm:
	.string "CALM +SP.D -ATK$"
HoennSeek_Text_MintGentle:
	.string "GENTLE +SP.D -DEF$"
HoennSeek_Text_MintCareful:
	.string "CAREFUL +SP.D -SP.A$"
HoennSeek_Text_MintSassy:
	.string "SASSY +SP.D -SPE$"
HoennSeek_Text_MintTimid:
	.string "TIMID +SPE -ATK$"
HoennSeek_Text_MintHasty:
	.string "HASTY +SPE -DEF$"
HoennSeek_Text_MintJolly:
	.string "JOLLY +SPE -SP.A$"
HoennSeek_Text_MintNaive:
	.string "NAIVE +SPE -SP.D$"
HoennSeek_Text_MintSerious:
	.string "SERIOUS no change$"

@ VIRIDIAN's coffee gramps (COFFEE_GRAMPS): drinks the first drink you carry.
HoennSeek_EventScript_ErrandCoffeeService::
	msgbox HoennSeek_Text_CoffeeGive, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_ErrandServiceCancel
	setvar VAR_0x8006, ITEM_FRESH_WATER
	checkitem VAR_0x8006
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_ErrandCoffeeDrink
	setvar VAR_0x8006, ITEM_SODA_POP
	checkitem VAR_0x8006
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_ErrandCoffeeDrink
	setvar VAR_0x8006, ITEM_LEMONADE
	checkitem VAR_0x8006
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_ErrandCoffeeDrink
	setvar VAR_0x8006, ITEM_MOOMOO_MILK
HoennSeek_EventScript_ErrandCoffeeDrink::
	checkitemspace ITEM_ULTRA_BALL, 3
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ErrandFullEnd
	bufferitemname STR_VAR_1, VAR_0x8006
	removeitem VAR_0x8006, 1
	msgbox HoennSeek_Text_CoffeeGulp, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

HoennSeek_EventScript_ErrandFullEnd::
	msgbox HoennSeek_Text_ErrandFull, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_CoffeeGive:
	.string "Give the old man a drink?$"

HoennSeek_Text_CoffeeGulp:
	.string "{PLAYER} handed over the\n{STR_VAR_1}.\pGulp, gulp, gulp…$"

@ ---- Kanto errand people and Pokémon (data/hoenn/errands.json) -------------
@ Each calls its giver script first; if no errand has anything to say, its own
@ line follows.

@ PALLET, RED's house: MR. MIME (MIMEY_SWEEP), then its cry and description.
HoennSeek_EventScript_ErrandMimey::
	call HoennSeek_EventScript_Giver_MIMEY
	goto HoennSeek_EventScript_TrainerFollower

@ PEWTER: BROCK's four siblings hiding (PEWTER_KID_*). Each object's flag is
@ its errand's DONE flag, so a found kid stays home.
HoennSeek_EventScript_ErrandKidMuseum::
	call HoennSeek_EventScript_Giver_PEWTER_KID_MUSEUM
	msgbox HoennSeek_Text_KidMuseumHide, MSGBOX_NPC
	end

HoennSeek_EventScript_ErrandKidGym::
	call HoennSeek_EventScript_Giver_PEWTER_KID_GYM
	msgbox HoennSeek_Text_KidGymHide, MSGBOX_NPC
	end

HoennSeek_EventScript_ErrandKidMart::
	call HoennSeek_EventScript_Giver_PEWTER_KID_MART
	msgbox HoennSeek_Text_KidMartHide, MSGBOX_NPC
	end

HoennSeek_EventScript_ErrandKidRoute3::
	call HoennSeek_EventScript_Giver_PEWTER_KID_ROUTE3
	msgbox HoennSeek_Text_KidRoute3Hide, MSGBOX_NPC
	end

HoennSeek_Text_KidMuseumHide:
	.string "Shh! I'm playing hide-and-seek.\nDon't tell anyone I'm here!$"

HoennSeek_Text_KidGymHide:
	.string "Shh! I'm hiding in BROCK's GYM.\nHe'll never find me here!$"

HoennSeek_Text_KidMartHide:
	.string "Shh! I'm hiding. Pretend you\ndidn't see me!$"

HoennSeek_Text_KidRoute3Hide:
	.string "Shh! Nobody will think to look for\nme out on ROUTE 3!$"

@ CERULEAN bike shop: the owner behind the counter (BIKE_PIKACHU).
HoennSeek_EventScript_ErrandBikeOwner::
	lock
	faceplayer
	call HoennSeek_EventScript_Giver_BIKE_OWNER
	msgbox HoennSeek_Text_BikeOwner, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_BikeOwner:
	.string "Welcome! Every bike in CERULEAN\nwas built right here.$"

@ A service with nothing left to check: done.
HoennSeek_EventScript_ErrandServiceDone::
	setvar VAR_RESULT, TRUE
	return

@ CERULEAN House 2's burglar GUS (CERULEAN_BURGLAR): a battle, then he runs for
@ the door. He waits at (10,4); the player talks to him from (9,4), (10,3) or
@ (10,5). From (10,5) the way down is blocked, so he goes round the top of the
@ room and down column 3 instead. Losing whites out, so the errand stays open.
HoennSeek_EventScript_ErrandBurglarService::
	cleartrainerflag TRAINER_CORY_2
	trainerbattle_no_intro TRAINER_CORY_2, HoennSeek_Text_BurglarDefeat
	msgbox HoennSeek_Text_BurglarFlees, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_0x8005, VAR_0x8006
	goto_if_eq VAR_0x8006, 5, HoennSeek_EventScript_BurglarFleeNorth
	applymovement VAR_LAST_TALKED, HoennSeek_Movement_BurglarFleeSouth
	goto HoennSeek_EventScript_BurglarGone
HoennSeek_EventScript_BurglarFleeNorth:
	applymovement VAR_LAST_TALKED, HoennSeek_Movement_BurglarFleeNorth
HoennSeek_EventScript_BurglarGone:
	waitmovement 0
	playse SE_EXIT
	removeobject VAR_LAST_TALKED
	setvar VAR_RESULT, TRUE
	return

HoennSeek_Movement_BurglarFleeSouth:
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	step_end

HoennSeek_Movement_BurglarFleeNorth:
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

HoennSeek_Text_BurglarDefeat:
	.string "Aw, come on! It was supposed to be\n"
	.string "an easy job!$"

HoennSeek_Text_BurglarFlees:
	.string "Fine, fine! Keep your junk!\n"
	.string "I'm out of here!$"

@ VERMILION's old truck (VERMILION_TRUCK): each day's push needs a POKéMON
@ that knows STRENGTH; the third one rolls the truck aside and the "MEW" under
@ it, a DITTO, jumps out. No STRENGTH or NO ends the talk here (nothing used up).
HoennSeek_EventScript_ErrandTruckService::
	checkfieldmove FIELD_MOVE_STRENGTH, TRUE
	goto_if_eq VAR_RESULT, PARTY_SIZE, HoennSeek_EventScript_TruckTooHeavy
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	msgbox HoennSeek_Text_TruckAskPush, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_TruckLeave
	goto_if_unset FLAG_HOENN_ERRAND_VERMILION_TRUCK_STEP2, HoennSeek_EventScript_ErrandServiceDone
	msgbox HoennSeek_Text_TruckRolls, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, SPECIES_DITTO
	setvar VAR_0x8005, 20
	special HoennSetupProgressWildBattle
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	setvar VAR_RESULT, TRUE
	return

HoennSeek_EventScript_TruckTooHeavy:
	msgbox HoennSeek_Text_TruckTooHeavy, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_TruckLeave:
	releaseall
	end

HoennSeek_Text_TruckAskPush:
	.string "Have {STR_VAR_1} push the truck\n"
	.string "with STRENGTH?$"

HoennSeek_Text_TruckTooHeavy:
	.string "The truck won't budge. It would take\n"
	.string "a POKéMON that knows STRENGTH.$"

HoennSeek_Text_TruckRolls:
	.string "The truck rolled aside!\n"
	.string "Something pink leaped out!$"

@ CELADON_MEOWTH / GAMECORNER_MEOWTH: the MANSION manager's MEOWTH, in the
@ GAME CORNER at night (its object takes FLAG_HOENN_ERRAND_GAMECORNER_MEOWTH_HIDE).
HoennSeek_EventScript_GameCornerMeowth::
	lock
	faceplayer
	call HoennSeek_EventScript_Giver_GC_MEOWTH
	playmoncry SPECIES_MEOWTH, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_GameCornerMeowth, MSGBOX_DEFAULT
	waitmoncry
	release
	end

HoennSeek_Text_GameCornerMeowth:
	.string "Meowth!$"

@ CINNABAR_GLITCH: the rock on CINNABAR's east coast, read from the water.
HoennSeek_EventScript_CinnabarCoast::
	lockall
	call HoennSeek_EventScript_Giver_CINNABAR_COAST
	msgbox HoennSeek_Text_CinnabarCoast, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_Text_CinnabarCoast:
	.string "Waves break against the rocks of\n"
	.string "CINNABAR's east coast.$"

@ CINNABAR_GLITCH's service: a wild PORYGON with a garbled name surfaces
@ (VIRIDIAN's old man's tale). Running away is backing out (the week isn't
@ used); a knockout or a catch is done.
HoennSeek_EventScript_ErrandGlitchService::
	msgbox HoennSeek_Text_GlitchSurfaces, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, SPECIES_PORYGON
	setvar VAR_0x8005, 40
	special HoennSetupProgressWildBattle
	special HoennErrandGlitchName
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, HoennSeek_EventScript_GlitchRan
	setvar VAR_RESULT, TRUE
	return

HoennSeek_EventScript_GlitchRan:
	setvar VAR_RESULT, FALSE
	return

HoennSeek_Text_GlitchSurfaces:
	.string "Something blocky and pink\n"
	.string "rises out of the static!$"

@ LAVARIDGE_EGG: his wife warms the first EGG in your party (HoennErrandWarmEgg
@ leaves it 0 hatch cycles, so it hatches within the next 256 steps).
HoennSeek_EventScript_ErrandWarmEggService::
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	playse SE_EXP_MAX
	waitse
	special HoennErrandWarmEgg
	fadescreenswapbuffers FADE_FROM_BLACK
	return

@ The PETALBURG traveler's three sea rocks (SEA_ROCK_105/108/109): signs on
@ the boulders' tiles, read from the water.
HoennSeek_EventScript_SeaRock105::
	lockall
	call HoennSeek_EventScript_Giver_SEA_ROCK_105
	msgbox HoennSeek_Text_SeaRock, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_SeaRock108::
	lockall
	call HoennSeek_EventScript_Giver_SEA_ROCK_108
	msgbox HoennSeek_Text_SeaRock, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_SeaRock109::
	lockall
	call HoennSeek_EventScript_Giver_SEA_ROCK_109
	msgbox HoennSeek_Text_SeaRock, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_Text_SeaRock:
	.string "A worn rock juts out of the sea.\n"
	.string "Waves slap against its sides.$"

@ SOOTOPOLIS_DANCE: JUAN's fan dances with your lead POKéMON
@ (HoennFestivalDanceFriendship: +20 friendship, its name in STR_VAR_1;
@ FALSE when no POKéMON in the party can dance).
HoennSeek_EventScript_ErrandSootopolisDance::
	closemessage
	specialvar VAR_RESULT, HoennFestivalDanceFriendship
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ErrandSootopolisDanceEnd
	fadescreenswapbuffers FADE_TO_BLACK
	playfanfare MUS_HEAL
	waitfanfare
	fadescreenswapbuffers FADE_FROM_BLACK
	setvar VAR_RESULT, TRUE
HoennSeek_EventScript_ErrandSootopolisDanceEnd:
	return

@ HARBOR_KIRLIA: the LILYCOVE magician's KIRLIA, watching the ships at the
@ HARBOR (its object takes FLAG_HOENN_ERRAND_HARBOR_KIRLIA_HIDE).
HoennSeek_EventScript_HarborKirlia::
	lock
	faceplayer
	call HoennSeek_EventScript_Giver_HARBOR_KIRLIA
	playmoncry SPECIES_KIRLIA, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_HarborKirlia, MSGBOX_DEFAULT
	waitmoncry
	release
	end

HoennSeek_Text_HarborKirlia:
	.string "Kirli…$"

@ PACIFIDLOG_LOGS: four drifted raft logs on sea rocks of ROUTES 131 and 132
@ (LOG_131_EAST/WEST, LOG_132_EAST/WEST), signs on the rocks' tiles.
HoennSeek_EventScript_Log131East::
	lockall
	call HoennSeek_EventScript_Giver_LOG_131_EAST
	msgbox HoennSeek_Text_SeaRock, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_Log131West::
	lockall
	call HoennSeek_EventScript_Giver_LOG_131_WEST
	msgbox HoennSeek_Text_SeaRock, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_Log132East::
	lockall
	call HoennSeek_EventScript_Giver_LOG_132_EAST
	msgbox HoennSeek_Text_SeaRock, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_Log132West::
	lockall
	call HoennSeek_EventScript_Giver_LOG_132_WEST
	msgbox HoennSeek_Text_SeaRock, MSGBOX_DEFAULT
	releaseall
	end

@ Errands, Johto part A: CHERRYGROVE's old hotshot HOLLIS (once a day, on the story ladder).
HoennSeek_EventScript_ErrandHotshotService::
	cleartrainerflag TRAINER_CORY_3
	trainerbattle_no_intro TRAINER_CORY_3, HoennSeek_Text_HotshotDefeat
	setvar VAR_RESULT, TRUE
	return

HoennSeek_Text_HotshotDefeat:
	.string "Whew! That's how it felt in KANTO,\n"
	.string "back in the day!$"

@ Errands, Johto part A: GOLDENROD's PERCY, one training battle a day for three days.
HoennSeek_EventScript_ErrandCoachService::
	cleartrainerflag TRAINER_CORY_4
	trainerbattle_no_intro TRAINER_CORY_4, HoennSeek_Text_CoachDefeat
	setvar VAR_RESULT, TRUE
	return

HoennSeek_Text_CoachDefeat:
	.string "Aww, I lost again!\n"
	.string "But I'm learning!$"

@ TIN_BELLS: polishing TIN TOWER's bells with the ECRUTEAK sage (a fade and three
@ rings of the bell).
HoennSeek_EventScript_ErrandTinBellsService::
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	playse SE_M_HEAL_BELL
	waitse
	delay 20
	playse SE_M_HEAL_BELL
	waitse
	delay 20
	playse SE_M_HEAL_BELL
	waitse
	fadescreenswapbuffers FADE_FROM_BLACK
	setvar VAR_RESULT, TRUE
	return

@ BRANCH_*: the dead branches over ROUTES 36-38 (WOODSMAN). Each sign runs its
@ errand first; otherwise it's just a tree.
HoennSeek_EventScript_Branch36::
	lockall
	call HoennSeek_EventScript_Giver_BRANCH_36
	msgbox HoennSeek_Text_RouteTree, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_Branch37::
	lockall
	call HoennSeek_EventScript_Giver_BRANCH_37
	msgbox HoennSeek_Text_RouteTree, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_Branch38East::
	lockall
	call HoennSeek_EventScript_Giver_BRANCH_38_EAST
	msgbox HoennSeek_Text_RouteTree, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_Branch38West::
	lockall
	call HoennSeek_EventScript_Giver_BRANCH_38_WEST
	msgbox HoennSeek_Text_RouteTree, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_Text_RouteTree:
	.string "An old tree with a thick trunk.\n"
	.string "Its bark is rough and scarred.$"

@ BIRDS_ONE / BIRDS_ALL: MELODY, the flute player from the islands, visiting OLIVINE House 2.
HoennSeek_EventScript_Melody::
	lock
	faceplayer
	call HoennSeek_EventScript_Giver_MELODY
	msgbox HoennSeek_Text_Melody, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_Melody:
	.string "MELODY: I play the island song for the\n"
	.string "sea every evening. OLIVINE's waves\l"
	.string "always seem to answer.$"
