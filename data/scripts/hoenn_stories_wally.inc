@ ==== Hoenn & Seek 2.3: Hoenn stories H18-H23 (Dec 23) ====
@ WALLY's way (H18-H20) and the MOSSDEEP launch (H21-H23). What each step of
@ VAR_HOENN_STORY_WALLY means is in constants/hoenn_events_wally.h; the code, and
@ who stands where when, is src/hoenn_stories_wally.c. His rematch at the lab
@ (hoenn_vs_seeker.inc) goes on whenever the story has him there.

@ ---------------------------------------------------------------- H18
@ From HoennSeek_EventScript_LabWally, once he's beaten at VICTORY ROAD. Returns
@ for his rematch talk; ends the talk when he sets out.
HoennSeek_EventScript_WallyLabStory::
	goto_if_eq VAR_HOENN_STORY_WALLY, HOENN_WALLY_NONE, HoennSeek_EventScript_WallyLabAsk
	goto_if_eq VAR_HOENN_STORY_WALLY, HOENN_WALLY_BREATHES, HoennSeek_EventScript_WallyLabGoing
	return
HoennSeek_EventScript_WallyLabAsk:
	msgbox HoennSeek_Text_WallyLabAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_WallyLabNotNow
	setvar VAR_HOENN_STORY_WALLY, HOENN_WALLY_AT_WANDAS
	msgbox HoennSeek_Text_WallyLabYes, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_WallyLeaves
HoennSeek_EventScript_WallyLabNotNow:
	msgbox HoennSeek_Text_WallyLabNotNow, MSGBOX_DEFAULT
	return

@ H20 begins here too, if you come by before his call (HOENN_CALL_WALLY).
HoennSeek_EventScript_WallyLabGoing:
	goto_if_set FLAG_HOENN_DAILY_WALLY, HoennSeek_EventScript_WallyLabReturn
	msgbox HoennSeek_Text_WallyLabGoing, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_WALLY, HOENN_WALLY_CALLED
	setflag FLAG_HOENN_CALL_WALLY
	goto HoennSeek_EventScript_WallyLeaves
HoennSeek_EventScript_WallyLabReturn:
	return

@ Whoever you talked to walks off.
HoennSeek_EventScript_WallyLeaves:
	closemessage
	copyvar VAR_0x8004, VAR_LAST_TALKED
	setvar VAR_0x8005, HOENN_LEAVE_WALK
	call HoennSeek_EventScript_LeaveOffScreen
	release
	end

@ At WANDA's house in VERDANTURF (a swap for Emerald's WALLY object there). The
@ rocks in RUSTURF TUNNEL have to be gone: they're Emerald's, for ROCK SMASH.
HoennSeek_EventScript_WallyAtWandas::
	lock
	faceplayer
	goto_if_unset FLAG_RUSTURF_TUNNEL_OPENED, HoennSeek_EventScript_WallyAtWandasBlocked
	msgbox HoennSeek_Text_WallyAtWandas, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_WALLY, HOENN_WALLY_TUNNEL
	goto HoennSeek_EventScript_WallyLeaves
HoennSeek_EventScript_WallyAtWandasBlocked:
	msgbox HoennSeek_Text_WallyAtWandasBlocked, MSGBOX_DEFAULT
	release
	end

@ Just inside the tunnel: he falls in behind you.
HoennSeek_EventScript_WallyTunnel::
	lock
	faceplayer
	msgbox HoennSeek_Text_WallyTunnelReady, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_WallyTunnelWait
	msgbox HoennSeek_Text_WallyTunnelGo, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HOENN_WALLY_FOLLOWING
	special HoennWallyWalkStart
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_WALLY_TUNNEL
	updatefollowingmon
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end
HoennSeek_EventScript_WallyTunnelWait:
	msgbox HoennSeek_Text_WallyTunnelWait, MSGBOX_DEFAULT
	release
	end

@ Talking to him while he follows you.
HoennSeek_EventScript_WallyFollower::
	lock
	msgbox HoennSeek_Text_WallyFollower, MSGBOX_DEFAULT
	release
	end

@ Every 20 steps (HoennWallyOnStep): he stops to rest. VAR_0x8004 = which rest.
HoennSeek_EventScript_WallyRest::
	lockall
	switch VAR_0x8004
	case 0, HoennSeek_EventScript_WallyRest0
	case 1, HoennSeek_EventScript_WallyRest1
	case 2, HoennSeek_EventScript_WallyRest2
	msgbox HoennSeek_Text_WallyRestMore, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_WallyRestEnd
HoennSeek_EventScript_WallyRest0:
	msgbox HoennSeek_Text_WallyRest0, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_WallyRestEnd
HoennSeek_EventScript_WallyRest1:
	msgbox HoennSeek_Text_WallyRest1, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_WallyRestEnd
HoennSeek_EventScript_WallyRest2:
	msgbox HoennSeek_Text_WallyRest2, MSGBOX_DEFAULT
HoennSeek_EventScript_WallyRestEnd:
	closemessage
	delay 40
	releaseall
	end

@ The WHISMUR in the long corridor, once a walk. It's more scared than he is.
HoennSeek_EventScript_WallyWhismur::
	lockall
	setflag FLAG_SAFE_FOLLOWER_MOVEMENT @ or the engine puts WALLY in a POKé BALL when the WHISMUR moves
	clearflag FLAG_HOENN_HIDE_WALLY_WHISMUR
	addobject LOCALID_HOENN_WALLY_WHISMUR
	playmoncry SPECIES_WHISMUR, CRY_MODE_NORMAL
	applymovement LOCALID_HOENN_WALLY_WHISMUR, HoennSeek_Movement_WallyWhismurHop
	applymovement OBJ_EVENT_ID_FOLLOWER, HoennSeek_Movement_WallyJump
	waitmovement LOCALID_HOENN_WALLY_WHISMUR
	msgbox HoennSeek_Text_WallyWhismurSound, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_WallyWhismurShriek, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_WallyWhismurScared, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox HoennSeek_Text_WallyWhismurCalm, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, LOCALID_HOENN_WALLY_WHISMUR
	setvar VAR_0x8005, HOENN_LEAVE_WALK
	call HoennSeek_EventScript_LeaveOffScreen
	msgbox HoennSeek_Text_WallyWhismurGone, MSGBOX_DEFAULT
	releaseall
	end

@ The first tile of the west room: he turns back into his own object, right
@ where he was walking, and goes the last steps by himself.
HoennSeek_EventScript_WallyTunnelEnd::
	lockall
	setvar VAR_0x8004, LOCALID_HOENN_WALLY_SCENE
	special HoennPlaceWhereFollowerIs
	clearflag FLAG_HOENN_HIDE_WALLY_SCENE
	addobject LOCALID_HOENN_WALLY_SCENE
	clearflag FLAG_HOENN_WALLY_FOLLOWING
	setvar VAR_HOENN_STORY_WALLY, HOENN_WALLY_ROAD
	updatefollowingmon
	applymovement LOCALID_PLAYER, HoennSeek_Movement_WallyPlayerAside
	waitmovement LOCALID_PLAYER
	applymovement LOCALID_HOENN_WALLY_SCENE, HoennSeek_Movement_WallyStepOut
	waitmovement LOCALID_HOENN_WALLY_SCENE
	msgbox HoennSeek_Text_WallyTunnelEnd, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_WALLY_SCENE, HoennSeek_Movement_WallyWalkOut
	waitmovement LOCALID_HOENN_WALLY_SCENE
	playse SE_EXIT
	removeobject LOCALID_HOENN_WALLY_SCENE
	delay 20
	releaseall
	end

@ ROUTE 104, where the road turns in to PETALBURG.
HoennSeek_EventScript_WallyRoad::
	lock
	faceplayer
	msgbox HoennSeek_Text_WallyRoadAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_WallyRoadNo
	msgbox HoennSeek_Text_WallyRoadIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_ERNEST_2, HoennSeek_Text_WallyRoadDefeat
	setvar VAR_HOENN_STORY_WALLY, HOENN_WALLY_AT_HOME
	msgbox HoennSeek_Text_WallyRoadAfter, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_WallyLeaves
HoennSeek_EventScript_WallyRoadNo:
	msgbox HoennSeek_Text_WallyRoadNo, MSGBOX_DEFAULT
	release
	end

@ His parents' house, as you come in (PetalburgCity_WallysHouse's frame table).
HoennSeek_EventScript_WallyHome::
	lockall
	setvar VAR_HOENN_STORY_WALLY, HOENN_WALLY_TOLD_THEM
	delay 20
	msgbox HoennSeek_Text_WallyHomeDad, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_WallyHomeMom, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_HOENN_WALLY_HOME, Common_Movement_FaceDown
	waitmovement LOCALID_HOENN_WALLY_HOME
	delay 30
	applymovement LOCALID_HOENN_WALLY_HOME, Common_Movement_FaceLeft
	waitmovement LOCALID_HOENN_WALLY_HOME
	msgbox HoennSeek_Text_WallyHomeTells, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox HoennSeek_Text_WallyHomeDadAsks, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_WallyHomePromise, MSGBOX_DEFAULT
	applymovement LOCALID_WALLYS_HOUSE_WALLYS_DAD, Common_Movement_FaceDown
	waitmovement LOCALID_WALLYS_HOUSE_WALLYS_DAD
	msgbox HoennSeek_Text_WallyHomeBell, MSGBOX_DEFAULT
	call HoennSeek_EventScript_WallyGiveBell
	closemessage
	releaseall
	end

@ The bell he wore as a boy. His mother keeps it if your BAG is full.
HoennSeek_EventScript_WallyGiveBell:
	goto_if_set FLAG_HOENN_WALLY_BELL, HoennSeek_EventScript_WallyGiveBellReturn
	checkitemspace ITEM_SOOTHE_BELL
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_WallyGiveBellFull
	setspeaker SP_NAME_NONE
	giveitem ITEM_SOOTHE_BELL
	setflag FLAG_HOENN_WALLY_BELL
HoennSeek_EventScript_WallyGiveBellReturn:
	return
HoennSeek_EventScript_WallyGiveBellFull:
	msgbox HoennSeek_Text_WallyBellFull, MSGBOX_DEFAULT
	return

@ He stays in the room until you leave it.
HoennSeek_EventScript_WallyHomeTalk::
	lock
	faceplayer
	msgbox HoennSeek_Text_WallyHomeStays, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- H19
@ His family (swaps for hoenn_dialogue.inc's scripts): what they say follows him.
HoennSeek_EventScript_WallysDadStory::
	goto_if_lt VAR_HOENN_STORY_WALLY, HOENN_WALLY_TOLD_THEM, HoennSeek_EventScript_WallysDad
	lock
	faceplayer
	goto_if_eq VAR_HOENN_STORY_WALLY, HOENN_WALLY_WON, HoennSeek_EventScript_WallysDadWon
	goto_if_ge VAR_HOENN_STORY_WALLY, HOENN_WALLY_CALLED, HoennSeek_EventScript_WallysDadWaiting
	msgbox HoennSeek_Text_WallysDadPromise, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_WallysDadWaiting:
	msgbox HoennSeek_Text_WallysDadWaiting, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_WallysDadWon:
	msgbox HoennSeek_Text_WallysDadWon, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_WallysMomStory::
	goto_if_lt VAR_HOENN_STORY_WALLY, HOENN_WALLY_TOLD_THEM, HoennSeek_EventScript_WallysMom
	lock
	faceplayer
	call_if_unset FLAG_HOENN_WALLY_BELL, HoennSeek_EventScript_WallysMomBell
	goto_if_eq VAR_HOENN_STORY_WALLY, HOENN_WALLY_TOLD_THEM, HoennSeek_EventScript_WallysMomAsk
	goto_if_eq VAR_HOENN_STORY_WALLY, HOENN_WALLY_BREWED, HoennSeek_EventScript_WallysMomRemedy
	goto_if_eq VAR_HOENN_STORY_WALLY, HOENN_WALLY_WON, HoennSeek_EventScript_WallysMomWon
	goto_if_ge VAR_HOENN_STORY_WALLY, HOENN_WALLY_BREATHES, HoennSeek_EventScript_WallysMomAfter
	msgbox HoennSeek_Text_WallysMomRemind, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_WallysMomBell:
	msgbox HoennSeek_Text_WallysMomBell, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_WallyGiveBell
HoennSeek_EventScript_WallysMomAsk:
	msgbox HoennSeek_Text_WallysMomAsk, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_WALLY, HOENN_WALLY_REMEDY
	release
	end
HoennSeek_EventScript_WallysMomRemedy:
	msgbox HoennSeek_Text_WallysMomRemedy, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_WALLY, HOENN_WALLY_BREATHES
	setflag FLAG_HOENN_DAILY_WALLY
	release
	end
HoennSeek_EventScript_WallysMomAfter:
	msgbox HoennSeek_Text_WallysMomAfter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_WallysMomWon:
	msgbox HoennSeek_Text_WallysMomWon, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_WallysAuntStory::
	goto_if_lt VAR_HOENN_STORY_WALLY, HOENN_WALLY_AT_WANDAS, HoennSeek_EventScript_WallysAunt
	goto_if_eq VAR_HOENN_STORY_WALLY, HOENN_WALLY_AT_WANDAS, HoennSeek_EventScript_WallysAuntVisit
	msgbox HoennSeek_Text_WallysAuntProud, MSGBOX_NPC
	end
HoennSeek_EventScript_WallysAuntVisit:
	msgbox HoennSeek_Text_WallysAuntVisit, MSGBOX_NPC
	end

@ LAVARIDGE's herbalist is the HERB SHOP's clerk (a swap). Her counter opens as
@ always; with the remedy brewed she stocks the rarer herbs too.
HoennSeek_EventScript_HerbShopClerk::
	goto_if_eq VAR_HOENN_STORY_WALLY, HOENN_WALLY_REMEDY, HoennSeek_EventScript_HerbalistTells
	goto_if_eq VAR_HOENN_STORY_WALLY, HOENN_WALLY_HERBALIST, HoennSeek_EventScript_HerbalistWaits
	goto_if_ge VAR_HOENN_STORY_WALLY, HOENN_WALLY_BREWED, HoennSeek_EventScript_HerbShopFull
	goto LavaridgeTown_HerbShop_EventScript_Clerk
HoennSeek_EventScript_HerbalistTells:
	lock
	faceplayer
	msgbox HoennSeek_Text_HerbalistTells, MSGBOX_DEFAULT
	call_if_unset FLAG_HOENN_HIDE_VISITOR_BERTHA, HoennSeek_EventScript_HerbalistBertha
	setvar VAR_HOENN_STORY_WALLY, HOENN_WALLY_HERBALIST
	goto LavaridgeTown_HerbShop_EventScript_Clerk
HoennSeek_EventScript_HerbalistWaits:
	lock
	faceplayer
	goto_if_unset FLAG_HOENN_REMEDY_HERB, HoennSeek_EventScript_HerbalistNeedsHerb
	goto_if_unset FLAG_HOENN_REMEDY_STEAM, HoennSeek_EventScript_HerbalistNeedsSteam
	msgbox HoennSeek_Text_HerbalistBrews, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	playse SE_M_FLAMETHROWER
	delay 60
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox HoennSeek_Text_HerbalistDone, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_WALLY, HOENN_WALLY_BREWED
	goto HoennSeek_EventScript_HerbShopFull
HoennSeek_EventScript_HerbalistNeedsHerb:
	goto_if_unset FLAG_HOENN_REMEDY_STEAM, HoennSeek_EventScript_HerbalistNeedsBoth
	msgbox HoennSeek_Text_HerbalistNeedsHerb, MSGBOX_DEFAULT
	goto LavaridgeTown_HerbShop_EventScript_Clerk
HoennSeek_EventScript_HerbalistNeedsBoth:
	msgbox HoennSeek_Text_HerbalistNeedsBoth, MSGBOX_DEFAULT
	call_if_unset FLAG_HOENN_HIDE_VISITOR_BERTHA, HoennSeek_EventScript_HerbalistBertha
	goto LavaridgeTown_HerbShop_EventScript_Clerk
HoennSeek_EventScript_HerbalistNeedsSteam:
	msgbox HoennSeek_Text_HerbalistNeedsSteam, MSGBOX_DEFAULT
	call_if_unset FLAG_HOENN_HIDE_VISITOR_BERTHA, HoennSeek_EventScript_HerbalistBertha
	goto LavaridgeTown_HerbShop_EventScript_Clerk

HoennSeek_EventScript_HerbalistBertha:
	msgbox HoennSeek_Text_HerbalistBertha, MSGBOX_DEFAULT
	return

HoennSeek_EventScript_HerbShopFull:
	lock
	faceplayer
	message LavaridgeTown_HerbShop_Text_WelcomeToHerbShop
	waitmessage
	pokemart HoennSeek_HerbShopFullMart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
HoennSeek_HerbShopFullMart:
	.2byte ITEM_ENERGY_POWDER
	.2byte ITEM_ENERGY_ROOT
	.2byte ITEM_HEAL_POWDER
	.2byte ITEM_REVIVAL_HERB
	.2byte ITEM_MIRROR_HERB
	.2byte ITEM_BIG_ROOT
	.2byte ITEM_MENTAL_HERB
	.2byte ITEM_WHITE_HERB
	.2byte ITEM_POWER_HERB
	pokemartlistend

@ ROUTE 119: the herb, on the storm day and the day after.
HoennSeek_EventScript_RemedyHerb::
	lock
	msgbox HoennSeek_Text_RemedyHerb, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_RemedyHerbLeave
	setflag FLAG_HOENN_REMEDY_HERB
	removeobject LOCALID_HOENN_REMEDY_HERB
	msgbox HoennSeek_Text_RemedyHerbPicked, MSGBOX_DEFAULT
HoennSeek_EventScript_RemedyHerbLeave:
	release
	end

@ LAVARIDGE's spring: the director, and the star who won't get out until the
@ light is right (evening, or a Pokémon with SUNNY DAY).
HoennSeek_EventScript_SpringDirector::
	lock
	faceplayer
	specialvar VAR_RESULT, HoennSpringLightIsRight
	goto_if_ne VAR_RESULT, 0, HoennSeek_EventScript_SpringShoot
	msgbox HoennSeek_Text_SpringDirector, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_SpringCamerupt::
	lock
	faceplayer
	playmoncry SPECIES_CAMERUPT, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_SpringCameruptSound, MSGBOX_DEFAULT
	waitmoncry
	specialvar VAR_RESULT, HoennSpringLightIsRight
	goto_if_ne VAR_RESULT, 0, HoennSeek_EventScript_SpringShoot
	msgbox HoennSeek_Text_CameruptSulks, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_SpringShoot:
	goto_if_eq VAR_RESULT, 1, HoennSeek_EventScript_SpringEvening
	msgbox HoennSeek_Text_SpringSunnyDayAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_SpringNotYet
	msgbox HoennSeek_Text_SpringSunnyDay, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_WHITE
	delay 10
	fadescreenswapbuffers FADE_FROM_WHITE
	goto HoennSeek_EventScript_SpringAction
HoennSeek_EventScript_SpringNotYet:
	msgbox HoennSeek_Text_SpringNotYet, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_SpringEvening:
	msgbox HoennSeek_Text_SpringEvening, MSGBOX_DEFAULT
	closemessage
HoennSeek_EventScript_SpringAction:
	applymovement LOCALID_HOENN_SPRING_CAMERUPT, Common_Movement_FaceDown
	waitmovement LOCALID_HOENN_SPRING_CAMERUPT
	playmoncry SPECIES_CAMERUPT, CRY_MODE_ROAR_1
	applymovement LOCALID_HOENN_SPRING_CAMERUPT, HoennSeek_Movement_CameruptPose
	waitmovement LOCALID_HOENN_SPRING_CAMERUPT
	waitmoncry
	msgbox HoennSeek_Text_SpringCut, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, LOCALID_HOENN_SPRING_CAMERUPT
	setvar VAR_0x8005, HOENN_LEAVE_WALK
	call HoennSeek_EventScript_LeaveOffScreen
	setflag FLAG_HOENN_REMEDY_STEAM
	msgbox HoennSeek_Text_SpringSteam, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_SpringWrap, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, LOCALID_HOENN_SPRING_DIRECTOR
	setvar VAR_0x8005, HOENN_LEAVE_WALK
	call HoennSeek_EventScript_LeaveOffScreen
	release
	end

@ ---------------------------------------------------------------- H20
@ The day after the remedy (HoennWallyDueCall).
HoennSeek_EventScript_CallWally::
	setflag FLAG_HOENN_CALL_WALLY
	setvar VAR_HOENN_STORY_WALLY, HOENN_WALLY_CALLED
	setspeaker HoennSeek_Text_NameWally
	pokenavcall HoennSeek_Text_CallWally
	goto HoennSeek_EventScript_CallEnd

@ VICTORY ROAD B1F, at the foot of the first ladder.
HoennSeek_EventScript_WallyHalfway::
	lock
	faceplayer
	msgbox HoennSeek_Text_WallyHalfway, MSGBOX_DEFAULT
	playmoncry SPECIES_GARDEVOIR, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_GardevoirSound, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_WallyHalfwayGardevoir, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_WallyHalfwayUp, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_WALLY, HOENN_WALLY_MET
	closemessage
	setvar VAR_0x8004, LOCALID_HOENN_WALLY_HALFWAY
	setvar VAR_0x8005, HOENN_LEAVE_WALK
	call HoennSeek_EventScript_LeaveOffScreen
	setvar VAR_0x8004, LOCALID_HOENN_WALLY_GARDEVOIR
	setvar VAR_0x8005, HOENN_LEAVE_WALK
	call HoennSeek_EventScript_LeaveOffScreen
	release
	end
HoennSeek_EventScript_WallyGardevoir::
	lock
	faceplayer
	playmoncry SPECIES_GARDEVOIR, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_GardevoirSound, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_WallyGardevoir, MSGBOX_DEFAULT
	release
	end

@ The far end (from HoennSeek_EventScript_VRWally, his object there).
HoennSeek_EventScript_WallyFinal::
	lock
	faceplayer
	checkitemspace ITEM_DAWN_STONE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_WallyFinalBagFull
	msgbox HoennSeek_Text_WallyFinalAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_WallyFinalNo
	msgbox HoennSeek_Text_WallyFinalIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_ERNEST_3, HoennSeek_Text_WallyFinalDefeat
	setvar VAR_HOENN_STORY_WALLY, HOENN_WALLY_WON
	msgbox HoennSeek_Text_WallyFinalAfter, MSGBOX_DEFAULT
	giveitem ITEM_DAWN_STONE
	msgbox HoennSeek_Text_WallyFinalBye, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_WallyLeaves
HoennSeek_EventScript_WallyFinalNo:
	msgbox HoennSeek_Text_WallyFinalNo, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_WallyFinalBagFull:
	msgbox HoennSeek_Text_WallyFinalBagFull, MSGBOX_DEFAULT
	release
	end

@ EVER GRANDE's POKéMON CENTER: a battle whenever you ask, and a prize for the
@ first win each week.
HoennSeek_EventScript_WallyCenter::
	lock
	faceplayer
	msgbox HoennSeek_Text_WallyCenter, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_WallyCenterNo
	trainerbattle_no_intro TRAINER_ERNEST_3, HoennSeek_Text_WallyCenterDefeat
	goto_if_set FLAG_HOENN_WEEKLY_WALLY, HoennSeek_EventScript_WallyCenterAgain
	special HoennWallyWeeklyPrize
	checkitemspace VAR_0x8009
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_WallyCenterAgain
	msgbox HoennSeek_Text_WallyCenterPrize, MSGBOX_DEFAULT
	giveitem VAR_0x8009
	setflag FLAG_HOENN_WEEKLY_WALLY
	msgbox HoennSeek_Text_WallyCenterPrizeAfter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_WallyCenterAgain:
	msgbox HoennSeek_Text_WallyCenterAgain, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_WallyCenterNo:
	msgbox HoennSeek_Text_WallyCenterNo, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- H21
@ The SPACE CENTER's launch scientist (1F, a swap): the WINGULL, then the parts.
@ While MAGMA is there (Emerald's story) he keeps his own lines.
HoennSeek_EventScript_LaunchScientist::
	goto_if_eq VAR_MOSSDEEP_CITY_STATE, 2, MossdeepCity_SpaceCenter_1F_EventScript_RocketLaunchCounter
	lock
	faceplayer
	goto_if_set FLAG_HOENN_LAUNCH_DONE, HoennSeek_EventScript_LaunchSciAfter
	goto_if_set FLAG_HOENN_LAUNCH_READY, HoennSeek_EventScript_LaunchSciReady
	goto_if_set FLAG_HOENN_LAUNCH_TOLD, HoennSeek_EventScript_LaunchSciParts
	goto_if_set FLAG_HOENN_GULLS_DONE, HoennSeek_EventScript_LaunchSciNext
	goto_if_set FLAG_HOENN_GULLS_TOLD, HoennSeek_EventScript_LaunchSciGulls
	msgbox HoennSeek_Text_GullsAsk, MSGBOX_DEFAULT
	special HoennGiveGullPokeblock
	playfanfare MUS_OBTAIN_ITEM
	message HoennSeek_Text_GullsPokeblock
	waitmessage
	waitfanfare
	setflag FLAG_HOENN_GULLS_TOLD
	msgbox HoennSeek_Text_GullsHow, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_LaunchSciGulls:
	goto_if_unset FLAG_HOENN_HIDE_GULLS_FRONT, HoennSeek_EventScript_LaunchSciGullsLeft
	goto_if_unset FLAG_HOENN_HIDE_GULLS_CLIFF, HoennSeek_EventScript_LaunchSciGullsLeft
	goto_if_unset FLAG_HOENN_HIDE_GULLS_BACK, HoennSeek_EventScript_LaunchSciGullsLeft
	checkitemspace ITEM_STAR_PIECE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_GullsDone, MSGBOX_DEFAULT
	giveitem ITEM_STAR_PIECE
	setflag FLAG_HOENN_GULLS_DONE
	goto HoennSeek_EventScript_LaunchSciNext
HoennSeek_EventScript_LaunchSciGullsLeft:
	msgbox HoennSeek_Text_GullsLeft, MSGBOX_DEFAULT
	release
	end

@ Three pairs, three ways: a POKéBLOCK, a rod, a splash.
HoennSeek_EventScript_GullsFront::
	call HoennSeek_EventScript_GullsCry
	goto_if_unset FLAG_HOENN_GULLS_TOLD, HoennSeek_EventScript_GullsNest
	msgbox HoennSeek_Text_GullsFront, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_GullsLeave
	specialvar VAR_RESULT, HoennTakePokeblock
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_GullsNoPokeblock
	msgbox HoennSeek_Text_GullsFrontGo, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8008, LOCALID_HOENN_GULLS_FRONT_1
	setvar VAR_0x8009, LOCALID_HOENN_GULLS_FRONT_2
	goto HoennSeek_EventScript_GullsFly
HoennSeek_EventScript_GullsNoPokeblock:
	msgbox HoennSeek_Text_GullsNoPokeblock, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GullsCliff::
	call HoennSeek_EventScript_GullsCry
	goto_if_unset FLAG_HOENN_GULLS_TOLD, HoennSeek_EventScript_GullsNest
	specialvar VAR_RESULT, HoennHasAnyRod
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_GullsNoRod
	msgbox HoennSeek_Text_GullsCliff, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_GullsLeave
	closemessage
	playse SE_PUDDLE
	delay 40
	msgbox HoennSeek_Text_GullsCliffGo, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8008, LOCALID_HOENN_GULLS_CLIFF_1
	setvar VAR_0x8009, LOCALID_HOENN_GULLS_CLIFF_2
	goto HoennSeek_EventScript_GullsFly
HoennSeek_EventScript_GullsNoRod:
	msgbox HoennSeek_Text_GullsNoRod, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GullsBack::
	call HoennSeek_EventScript_GullsCry
	goto_if_unset FLAG_HOENN_GULLS_TOLD, HoennSeek_EventScript_GullsNest
	specialvar VAR_RESULT, HoennPartyCanSplash
	goto_if_eq VAR_RESULT, 1, HoennSeek_EventScript_GullsBackWailmer
	goto_if_eq VAR_RESULT, 2, HoennSeek_EventScript_GullsBackPail
	msgbox HoennSeek_Text_GullsNoSplash, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GullsBackWailmer:
	msgbox HoennSeek_Text_GullsBackWailmer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_GullsLeave
	goto HoennSeek_EventScript_GullsBackSplash
HoennSeek_EventScript_GullsBackPail:
	msgbox HoennSeek_Text_GullsBackPail, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_GullsLeave
HoennSeek_EventScript_GullsBackSplash:
	closemessage
	playse SE_M_SURF
	delay 40
	msgbox HoennSeek_Text_GullsBackGo, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8008, LOCALID_HOENN_GULLS_BACK_1
	setvar VAR_0x8009, LOCALID_HOENN_GULLS_BACK_2
	goto HoennSeek_EventScript_GullsFly

HoennSeek_EventScript_GullsCry:
	lock
	faceplayer
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_GullSound, MSGBOX_DEFAULT
	waitmoncry
	return
HoennSeek_EventScript_GullsNest:
	msgbox HoennSeek_Text_GullsNest, MSGBOX_DEFAULT
HoennSeek_EventScript_GullsLeave:
	release
	end

@ Both of a pair (VAR_0x8008, VAR_0x8009) fly up off the screen together. They
@ share a flag, which removeobject sets: gone for good.
HoennSeek_EventScript_GullsFly:
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	copyvar VAR_0x8004, VAR_0x8008
	setvar VAR_0x8005, HOENN_LEAVE_FLY
	call HoennSeek_EventScript_LeaveStart
	delay 10
	copyvar VAR_0x8004, VAR_0x8009
	setvar VAR_0x8005, HOENN_LEAVE_FLY
	call HoennSeek_EventScript_LeaveStart
	waitmovement VAR_0x8008
	waitmovement VAR_0x8009
	removeobject VAR_0x8008
	removeobject VAR_0x8009
	waitmoncry
	release
	end

@ ---------------------------------------------------------------- H22
@ The LUNATONE at 2F's window, at night. It follows you until dawn.
HoennSeek_EventScript_WindowLunatone::
	lock
	playmoncry SPECIES_LUNATONE, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_LunatoneSound, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_WindowLunatone, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_WindowLunatoneStays
	msgbox HoennSeek_Text_WindowLunatoneFollows, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HOENN_LUNATONE_FOLLOWING
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_WINDOW_LUNATONE
	updatefollowingmon
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end
HoennSeek_EventScript_WindowLunatoneStays:
	msgbox HoennSeek_Text_WindowLunatoneStays, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_LunatoneFollower::
	lock
	playmoncry SPECIES_LUNATONE, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_LunatoneSound, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_LunatoneFollower, MSGBOX_DEFAULT
	release
	end

@ Your first step in METEOR FALLS with it (HoennWallyOnStep).
HoennSeek_EventScript_LunatoneFalls::
	lockall
	setvar VAR_0x8004, LOCALID_HOENN_FALLS_LUNATONE
	special HoennPlaceWhereFollowerIs
	clearflag FLAG_HOENN_HIDE_LUNATONE_FALLS
	addobject LOCALID_HOENN_FALLS_LUNATONE
	clearflag FLAG_HOENN_LUNATONE_FOLLOWING
	setflag FLAG_HOENN_LUNATONE_HOME
	updatefollowingmon
	playmoncry SPECIES_LUNATONE, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_LunatoneSound, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_LunatoneFalls, MSGBOX_DEFAULT
	checkitemspace ITEM_MOON_STONE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_LunatoneFallsGo
	msgbox HoennSeek_Text_LunatoneStone, MSGBOX_DEFAULT
	giveitem ITEM_MOON_STONE
	setflag FLAG_HOENN_LUNATONE_STONE
HoennSeek_EventScript_LunatoneFallsGo:
	closemessage
	setvar VAR_0x8004, LOCALID_HOENN_FALLS_LUNATONE
	setvar VAR_0x8005, HOENN_LEAVE_FLOAT
	call HoennSeek_EventScript_LeaveOffScreen
	msgbox HoennSeek_Text_LunatoneGone, MSGBOX_DEFAULT
	releaseall
	end

@ 2F's signal scientist (HoennSeek_EventScript_SignalScientist calls this first):
@ about the LUNATONE, then the disc for bringing it home. The MOON STONE too, if
@ your BAG was full in METEOR FALLS (someone from COZMO's lab picked it up).
HoennSeek_EventScript_SignalLunatone::
	goto_if_set FLAG_HOENN_LUNATONE_FOLLOWING, HoennSeek_EventScript_SignalLunatoneGoing
	goto_if_set FLAG_HOENN_LUNATONE_HOME, HoennSeek_EventScript_SignalLunatoneHome
	goto_if_unset FLAG_HOENN_HIDE_LUNATONE_2F, HoennSeek_EventScript_SignalLunatoneHere
	return
HoennSeek_EventScript_SignalLunatoneHere:
	msgbox HoennSeek_Text_SignalLunatoneHere, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_SignalLunatoneGoing:
	msgbox HoennSeek_Text_SignalLunatoneGoing, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_SignalLunatoneHome:
	goto_if_unset FLAG_HOENN_LUNATONE_TM, HoennSeek_EventScript_SignalLunatoneTM
	goto_if_unset FLAG_HOENN_LUNATONE_STONE, HoennSeek_EventScript_SignalLunatoneStone
	return
HoennSeek_EventScript_SignalLunatoneTM:
	checkitemspace ITEM_TM120
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_SignalLunatoneTM, MSGBOX_DEFAULT
	giveitem ITEM_TM120
	setflag FLAG_HOENN_LUNATONE_TM
	goto_if_unset FLAG_HOENN_LUNATONE_STONE, HoennSeek_EventScript_SignalLunatoneStone
	return
HoennSeek_EventScript_SignalLunatoneStone:
	checkitemspace ITEM_MOON_STONE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_SignalLunatoneStone, MSGBOX_DEFAULT
	giveitem ITEM_MOON_STONE
	setflag FLAG_HOENN_LUNATONE_STONE
	return

@ The night after a launch (from SignalScientist, once HoennDeoxysSignalNight has
@ logged a new night and counted it twice).
HoennSeek_EventScript_SignalAfterLaunch::
	goto_if_unset FLAG_HOENN_DAILY_LAUNCH_SIGNAL, HoennSeek_EventScript_SignalAfterLaunchReturn
	goto_if_ne VAR_RESULT, 2, HoennSeek_EventScript_SignalAfterLaunchReturn
	msgbox HoennSeek_Text_SignalAfterLaunch, MSGBOX_DEFAULT
HoennSeek_EventScript_SignalAfterLaunchReturn:
	return

@ ---------------------------------------------------------------- H23
@ The launch scientist again: with the WINGULL gone and the LUNATONE home, two
@ parts are missing.
HoennSeek_EventScript_LaunchSciNext:
	goto_if_unset FLAG_HOENN_LUNATONE_HOME, HoennSeek_EventScript_LaunchSciLunatone
	msgbox HoennSeek_Text_LaunchAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_LAUNCH_TOLD
	release
	end
HoennSeek_EventScript_LaunchSciLunatone:
	msgbox HoennSeek_Text_LaunchLunatone, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_LaunchSciParts:
	goto_if_unset FLAG_HOENN_LAUNCH_BATTERY, HoennSeek_EventScript_LaunchSciNoBattery
	goto_if_unset FLAG_HOENN_LAUNCH_CHIP, HoennSeek_EventScript_LaunchSciNoChip
	msgbox HoennSeek_Text_LaunchParts, MSGBOX_DEFAULT
	setflag FLAG_HOENN_LAUNCH_READY
	setflag FLAG_HOENN_DAILY_LAUNCH_PARTS
	release
	end
HoennSeek_EventScript_LaunchSciNoBattery:
	goto_if_unset FLAG_HOENN_LAUNCH_CHIP, HoennSeek_EventScript_LaunchSciNoParts
	msgbox HoennSeek_Text_LaunchNoBattery, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_LaunchSciNoChip:
	msgbox HoennSeek_Text_LaunchNoChip, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_LaunchSciNoParts:
	msgbox HoennSeek_Text_LaunchNoParts, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_LaunchSciReady:
	specialvar VAR_RESULT, HoennLaunchIsToday
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_LaunchSciToday
	msgbox HoennSeek_Text_LaunchWait, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_LaunchSciToday:
	msgbox HoennSeek_Text_LaunchToday, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_LaunchSciAfter:
	specialvar VAR_RESULT, HoennLaunchIsToday
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_LaunchSciToday
	msgbox HoennSeek_Text_LaunchAfter, MSGBOX_DEFAULT
	release
	end

@ WATTSON (from his GYM script, before K28's bet talk): once the bet is over his
@ best battery is free, and he can't leave the GYM to bring it himself.
HoennSeek_EventScript_WattsonBattery::
	goto_if_unset FLAG_HOENN_LAUNCH_TOLD, HoennSeek_EventScript_WattsonBatteryReturn
	goto_if_unset FLAG_HOENN_BET_DONE, HoennSeek_EventScript_WattsonBatteryReturn
	goto_if_set FLAG_HOENN_LAUNCH_BATTERY, HoennSeek_EventScript_WattsonBatteryReturn
	msgbox HoennSeek_Text_WattsonBattery, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message HoennSeek_Text_WattsonBatteryGot
	waitmessage
	waitfanfare
	setflag FLAG_HOENN_LAUNCH_BATTERY
	msgbox HoennSeek_Text_WattsonBatteryAfter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_WattsonBatteryReturn:
	return

@ DEVON 2F's POKéNAV scientist (a swap): the guidance chip.
HoennSeek_EventScript_DevonChip::
	goto_if_unset FLAG_HOENN_LAUNCH_TOLD, RustboroCity_DevonCorp_2F_EventScript_PokenavScientist
	goto_if_set FLAG_HOENN_LAUNCH_CHIP, RustboroCity_DevonCorp_2F_EventScript_PokenavScientist
	lock
	faceplayer
	msgbox HoennSeek_Text_DevonChip, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message HoennSeek_Text_DevonChipGot
	waitmessage
	waitfanfare
	setflag FLAG_HOENN_LAUNCH_CHIP
	msgbox HoennSeek_Text_DevonChipAfter, MSGBOX_DEFAULT
	release
	end

@ Launch day, on the lawn in front of the SPACE CENTER. The rocket stays off
@ screen: smoke over the roof, a shake, a flash and a spark that climbs away.
HoennSeek_EventScript_LaunchDirector::
	lock
	faceplayer
	specialvar VAR_RESULT, HoennLaunchIsToday
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_LaunchDirectorAfter
	goto_if_set FLAG_HOENN_LAUNCH_DONE, HoennSeek_EventScript_LaunchDirectorAgain
	checkitemspace ITEM_COMET_SHARD
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_LaunchDirector, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_LaunchDirectorNo
	call HoennSeek_EventScript_LaunchCountdown
	call HoennSeek_EventScript_LaunchLiftoff
	msgbox HoennSeek_Text_LaunchFlies, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_LaunchThanks, MSGBOX_DEFAULT
	giveitem ITEM_COMET_SHARD
	special HoennLaunchBegun
	setflag FLAG_HOENN_LAUNCH_DONE
	msgbox HoennSeek_Text_LaunchNextOnes, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_LaunchDirectorNo:
	msgbox HoennSeek_Text_LaunchDirectorNo, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_LaunchDirectorAfter:
	msgbox HoennSeek_Text_LaunchDirectorAfter, MSGBOX_DEFAULT
	release
	end
@ Every fourth SUNDAY afterwards: the short way.
HoennSeek_EventScript_LaunchDirectorAgain:
	msgbox HoennSeek_Text_LaunchDirectorAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_LaunchDirectorNo
	closemessage
	call HoennSeek_EventScript_LaunchLiftoff
	special HoennLaunchBegun
	msgbox HoennSeek_Text_LaunchFliesAgain, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_LaunchCountdown:
	closemessage
	applymovement LOCALID_HOENN_LAUNCH_DIRECTOR, Common_Movement_FaceUp
	applymovement LOCALID_HOENN_LAUNCH_WOMAN, Common_Movement_FaceUp
	applymovement LOCALID_HOENN_LAUNCH_BOY, Common_Movement_FaceUp
	applymovement LOCALID_HOENN_LAUNCH_MAN, Common_Movement_FaceUp
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement LOCALID_PLAYER
	msgbox HoennSeek_Text_LaunchCount, MSGBOX_DEFAULT
	closemessage
	return

HoennSeek_EventScript_LaunchLiftoff:
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement LOCALID_PLAYER
	special SpawnCameraObject @ the lawn's view stops short of the roof
	applymovement LOCALID_CAMERA, HoennSeek_Movement_LaunchLookUp
	waitmovement LOCALID_CAMERA
	playse SE_M_EXPLOSION
	setvar VAR_0x8004, 0
	special HoennLaunchSmoke
	call HoennSeek_EventScript_LaunchShake
	setvar VAR_0x8004, 1
	special HoennLaunchSmoke
	playse SE_M_EXPLOSION
	call HoennSeek_EventScript_LaunchShake
	setvar VAR_0x8004, 2
	special HoennLaunchSmoke
	call HoennSeek_EventScript_LaunchShake
	fadescreenswapbuffers FADE_TO_WHITE
	playse SE_M_HYPER_BEAM
	fadescreenswapbuffers FADE_FROM_WHITE
	setvar VAR_0x8004, 0
	special HoennLaunchSmoke
	setvar VAR_0x8009, 3
HoennSeek_EventScript_LaunchClimb:
	copyvar VAR_0x8004, VAR_0x8009
	special HoennLaunchSmoke
	delay 7
	addvar VAR_0x8009, 1
	goto_if_lt VAR_0x8009, 7, HoennSeek_EventScript_LaunchClimb
	delay 40
	playse SE_APPLAUSE
	applymovement LOCALID_HOENN_LAUNCH_DIRECTOR, HoennSeek_Movement_LaunchCheer
	applymovement LOCALID_HOENN_LAUNCH_WOMAN, HoennSeek_Movement_LaunchCheer
	applymovement LOCALID_HOENN_LAUNCH_BOY, HoennSeek_Movement_LaunchCheer
	applymovement LOCALID_HOENN_LAUNCH_MAN, HoennSeek_Movement_LaunchCheer
	waitmovement LOCALID_HOENN_LAUNCH_DIRECTOR
	waitmovement LOCALID_HOENN_LAUNCH_WOMAN
	waitmovement LOCALID_HOENN_LAUNCH_BOY
	waitmovement LOCALID_HOENN_LAUNCH_MAN
	applymovement LOCALID_CAMERA, HoennSeek_Movement_LaunchLookDown
	waitmovement LOCALID_CAMERA
	special RemoveCameraObject
	applymovement LOCALID_HOENN_LAUNCH_DIRECTOR, Common_Movement_FacePlayer
	waitmovement LOCALID_HOENN_LAUNCH_DIRECTOR
	return

HoennSeek_EventScript_LaunchShake:
	setvar VAR_0x8004, 2  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 4  @ shake delay
	special ShakeCamera
	waitstate
	return

@ The crowd.
HoennSeek_EventScript_LaunchWoman::
	msgbox HoennSeek_Text_LaunchWoman, MSGBOX_NPC
	end
HoennSeek_EventScript_LaunchBoy::
	msgbox HoennSeek_Text_LaunchBoy, MSGBOX_NPC
	end
HoennSeek_EventScript_LaunchMan::
	msgbox HoennSeek_Text_LaunchMan, MSGBOX_NPC
	end

@ MAY, on the first launch's SUNDAY.
HoennSeek_EventScript_CallLaunch::
	setflag FLAG_HOENN_WEEKLY_LAUNCH_CALL
	setspeaker HoennSeek_Text_NameMay
	pokenavcall HoennSeek_Text_CallLaunch
	goto HoennSeek_EventScript_CallEnd

@ ---------------------------------------------------------------- movements
HoennSeek_Movement_WallyWhismurHop:
	jump_right
	jump_in_place_right
	jump_in_place_right
	step_end

HoennSeek_Movement_WallyJump:
	emote_exclamation_mark
	jump_in_place_left
	step_end

HoennSeek_Movement_WallyPlayerAside:
	walk_left
	walk_in_place_faster_right
	step_end

HoennSeek_Movement_WallyStepOut:
	walk_down
	walk_in_place_faster_left
	step_end

HoennSeek_Movement_WallyWalkOut:
	walk_down
	walk_down
	walk_down
	step_end

HoennSeek_Movement_CameruptPose:
	walk_in_place_fast_down
	walk_in_place_fast_down
	delay_16
	step_end

HoennSeek_Movement_LaunchLookUp:
	walk_up
	walk_up
	walk_up
	step_end

HoennSeek_Movement_LaunchLookDown:
	walk_down
	walk_down
	walk_down
	step_end

HoennSeek_Movement_LaunchCheer:
	jump_in_place_up
	jump_in_place_up
	jump_in_place_up
	step_end

@ ---------------------------------------------------------------- texts: H18

HoennSeek_Text_WallyLabAsk:
	.string "WALLY: {PLAYER}! Um… can I ask\n"
	.string "you something?\p"
	.string "My parents write to me every week.\n"
	.string "They always end with “come\l"
	.string "home soon”.\p"
	.string "I think they mean for good. They\n"
	.string "still worry about my breathing.\p"
	.string "I want to tell them I'm staying a\n"
	.string "trainer. In person. But I've never\l"
	.string "walked there by myself…\p"
	.string "Would you walk with me? Just\n"
	.string "through RUSTURF TUNNEL?$"

HoennSeek_Text_WallyLabYes:
	.string "WALLY: Really? Thank you!\p"
	.string "I'll go ahead to my cousin WANDA's\n"
	.string "house in VERDANTURF. Meet\l"
	.string "me there!$"

HoennSeek_Text_WallyLabNotNow:
	.string "WALLY: That's okay! I need to\n"
	.string "practice what I'll say anyway.$"

HoennSeek_Text_WallyLabGoing:
	.string "WALLY: {PLAYER}! I'm glad you came.\n"
	.string "I was about to call you.\p"
	.string "That remedy works! I ran all the\n"
	.string "way around LITTLEROOT\l"
	.string "this morning.\p"
	.string "So I'm keeping my promise to Dad.\n"
	.string "I'm walking VICTORY ROAD. All of\l"
	.string "it, on my own.\p"
	.string "Come and find me on the way? I'll\n"
	.string "be past the first ladder down.$"

HoennSeek_Text_WallyAtWandas:
	.string "WALLY: You came! My aunt packed\n"
	.string "us lunch.\p"
	.string "I lived in this room for a whole\n"
	.string "year, you know. The air here made\l"
	.string "me better.\p"
	.string "Okay. I'm ready. I'll wait just\n"
	.string "inside RUSTURF TUNNEL, so I can't\l"
	.string "change my mind!$"

HoennSeek_Text_WallyAtWandasBlocked:
	.string "WALLY: You came! But RUSTURF\n"
	.string "TUNNEL is still blocked by rocks.\p"
	.string "ROCK SMASH would break them. Once\n"
	.string "there's a way through, come and\l"
	.string "get me, okay?$"

HoennSeek_Text_WallyTunnelReady:
	.string "WALLY: It's dark in there… Should\n"
	.string "we go? The way out to ROUTE 116 is\l"
	.string "at the far west end.$"

HoennSeek_Text_WallyTunnelGo:
	.string "WALLY: Okay! I'll be right behind\n"
	.string "you. I may need to stop and\l"
	.string "rest sometimes.\p"
	.string "If we lose each other, I'll come\n"
	.string "back here and wait.$"

HoennSeek_Text_WallyTunnelWait:
	.string "WALLY: Take your time. I'm not\n"
	.string "going anywhere!$"

HoennSeek_Text_WallyFollower:
	.string "WALLY: I'm okay! West, then down\n"
	.string "to ROUTE 116. Let's keep going.$"

HoennSeek_Text_WallyRest0:
	.string "{NARRATION}WALLY stops to catch his breath.\p"
	.string "WALLY: Sorry… just a minute.\p"
	.string "When I was little, I couldn't walk\n"
	.string "this far. I used to watch the\l"
	.string "other kids from my window.$"

HoennSeek_Text_WallyRest1:
	.string "{NARRATION}WALLY sits down on a rock.\p"
	.string "WALLY: NORMAN lent me his\n"
	.string "ZIGZAGOON once, so I could catch\l"
	.string "my first POKéMON.\p"
	.string "It was a RALTS. It came right up\n"
	.string "to me, like it already knew I\l"
	.string "was scared.$"

HoennSeek_Text_WallyRest2:
	.string "{NARRATION}WALLY takes a long, slow breath.\p"
	.string "WALLY: I've been practicing. “Mom,\n"
	.string "Dad, I'm staying a trainer.”\p"
	.string "It sounds braver in here than it\n"
	.string "does in my head.$"

HoennSeek_Text_WallyRestMore:
	.string "WALLY: Phew… Okay. I'm ready\n"
	.string "again. Thanks for waiting.$"

HoennSeek_Text_WallyWhismurSound:
	.string "WHISMUR: Whi… WHIIISMUUUR!$"

HoennSeek_Text_WallyWhismurShriek:
	.string "A WHISMUR leaps out of the dark\n"
	.string "and shrieks. The whole\l"
	.string "tunnel shakes.$"

HoennSeek_Text_WallyWhismurScared:
	.string "WALLY: Waaah! …Oh. Look, it's\n"
	.string "shaking. It's more scared than\l"
	.string "I am!\p"
	.string "Shh. It's okay. Breathe like this.\n"
	.string "In… and out. My doctor taught me.$"

HoennSeek_Text_WallyWhismurCalm:
	.string "{NARRATION}The WHISMUR breathes in. It\n"
	.string "breathes out. Its ears\l"
	.string "stop trembling.$"

HoennSeek_Text_WallyWhismurGone:
	.string "WALLY: It worked! It always works.\n"
	.string "Come on, I feel better too.$"

HoennSeek_Text_WallyTunnelEnd:
	.string "WALLY: I can smell the grass! We\n"
	.string "walked the whole way!\p"
	.string "Thank you, {PLAYER}. I can do the\n"
	.string "rest by myself.\p"
	.string "Meet me on ROUTE 104, where the\n"
	.string "road turns in to PETALBURG.\l"
	.string "There's one thing I want to do\l"
	.string "before I go home.$"

HoennSeek_Text_WallyRoadAsk:
	.string "WALLY: There's my town. My house\n"
	.string "is right past those trees.\p"
	.string "My legs won't move! So… battle me?\n"
	.string "If I can stand up to you, I can\l"
	.string "stand up to my dad.$"

HoennSeek_Text_WallyRoadNo:
	.string "WALLY: Okay. I'll stay here and\n"
	.string "practice my speech some more.$"

HoennSeek_Text_WallyRoadIntro:
	.string "WALLY: Thank you. Don't go easy\n"
	.string "on me!$"

HoennSeek_Text_WallyRoadDefeat:
	.string "I'm not shaking anymore!$"

HoennSeek_Text_WallyRoadAfter:
	.string "WALLY: I lost, but I didn't look\n"
	.string "away once. I'm ready.\p"
	.string "Will you come too? My house is the\n"
	.string "one on PETALBURG's west side.$"

HoennSeek_Text_WallyHomeDad:
	.string "DAD: WALLY! You're home! And you\n"
	.string "brought {PLAYER}, from JOHTO!$"

HoennSeek_Text_WallyHomeMom:
	.string "MOM: You walked? All the way from\n"
	.string "VERDANTURF? Sit down, sit down!\p"
	.string "Your room's just how you left it.\n"
	.string "You are staying this time,\l"
	.string "aren't you?$"

HoennSeek_Text_WallyHomeTells:
	.string "WALLY: Mom. Dad. I came to tell\n"
	.string "you something.\p"
	.string "I'm not coming home for good. I'm\n"
	.string "a trainer. It's the only time I\l"
	.string "forget to be careful.\p"
	.string "I still have to stop and rest. But\n"
	.string "I always get up again. I want you\l"
	.string "to know that.$"

HoennSeek_Text_WallyHomeDadAsks:
	.string "DAD: …I tell everyone in town\n"
	.string "about you, WALLY. I'm so proud I\l"
	.string "can't stop.\p"
	.string "But at night I wonder who's there\n"
	.string "if you can't catch your breath.\p"
	.string "Walk VICTORY ROAD on your own two\n"
	.string "feet, end to end. Then I'll never\l"
	.string "ask you to come home again.$"

HoennSeek_Text_WallyHomePromise:
	.string "WALLY: All of it? …Okay.\n"
	.string "I promise!$"

HoennSeek_Text_WallyHomeBell:
	.string "DAD: {PLAYER}, take this. WALLY\n"
	.string "wore it as a boy, so we'd always\l"
	.string "hear where he was.\p"
	.string "I think he's outgrown it. Your\n"
	.string "POKéMON might like the sound.$"

HoennSeek_Text_WallyBellFull:
	.string "Oh, your BAG is full. My wife will\n"
	.string "keep it safe for you.$"

HoennSeek_Text_WallyHomeStays:
	.string "WALLY: I'm staying for dinner.\n"
	.string "Then it's back to PROF. BIRCH's\l"
	.string "lab, to train!\p"
	.string "Thank you, {PLAYER}. I really\n"
	.string "said it!$"

@ ---------------------------------------------------------------- texts: H19

HoennSeek_Text_WallysDadPromise:
	.string "WALLY came here himself and told\n"
	.string "us he's staying a trainer. He\l"
	.string "looked me right in the eye.\p"
	.string "When he's walked all of VICTORY\n"
	.string "ROAD, I'll stop asking. A promise\l"
	.string "is a promise.$"

HoennSeek_Text_WallysDadWaiting:
	.string "WALLY's in VICTORY ROAD right now,\n"
	.string "on his own.\p"
	.string "I've swept this floor four times\n"
	.string "today. Has he called you?$"

HoennSeek_Text_WallysDadWon:
	.string "He did it! He walked VICTORY ROAD\n"
	.string "from end to end!\p"
	.string "He lives at the far side of it\n"
	.string "now, in EVER GRANDE CITY. And I\l"
	.string "haven't asked him to come\l"
	.string "home once.$"

HoennSeek_Text_WallysMomAsk:
	.string "You're WALLY's friend. Could I ask\n"
	.string "you something, while he\l"
	.string "can't hear?\p"
	.string "He sounds fine on the phone. But\n"
	.string "I'm his mother. I hear the little\l"
	.string "whistle when he breathes in.\p"
	.string "They say the herbalist in\n"
	.string "LAVARIDGE makes a remedy for the\l"
	.string "lungs. Her HERB SHOP is by\l"
	.string "the GYM.\p"
	.string "Would you ask her about it for me?$"

HoennSeek_Text_WallysMomRemind:
	.string "Did the herbalist at LAVARIDGE's\n"
	.string "HERB SHOP have something for\l"
	.string "WALLY's breathing?$"

HoennSeek_Text_WallysMomRemedy:
	.string "Is that the remedy? It smells like\n"
	.string "a wet meadow!\p"
	.string "I'll send it to PROF. BIRCH's lab\n"
	.string "today. Thank you, {PLAYER}. Truly.\p"
	.string "Knowing WALLY, he'll try it out by\n"
	.string "doing something foolish. Give him\l"
	.string "a day.$"

HoennSeek_Text_WallysMomAfter:
	.string "WALLY called. He ran all the way\n"
	.string "around LITTLEROOT!\p"
	.string "There was no whistle. I listened\n"
	.string "for it the whole time.$"

HoennSeek_Text_WallysMomWon:
	.string "WALLY sent us a photo from EVER\n"
	.string "GRANDE CITY. He's sunburned and\l"
	.string "he's grinning.\p"
	.string "It's the best picture we have\n"
	.string "of him.$"

HoennSeek_Text_WallysMomBell:
	.string "My husband wanted you to have\n"
	.string "WALLY's old bell. Do you have room\l"
	.string "for it now?$"

HoennSeek_Text_WallysAuntVisit:
	.string "WALLY's in his old room! He's\n"
	.string "going to see his parents, and\l"
	.string "he's nervous.\p"
	.string "WANDA told him to just say it.\n"
	.string "That girl never needed practice.$"

HoennSeek_Text_WallysAuntProud:
	.string "Our WALLY walked home to PETALBURG\n"
	.string "and spoke up to his parents!\p"
	.string "He used to hide in that room when\n"
	.string "the doorbell rang. We're so proud\l"
	.string "of him.$"

HoennSeek_Text_HerbalistTells:
	.string "A remedy for the lungs? For a boy\n"
	.string "who whistles when he breathes? I\l"
	.string "know just the one.\p"
	.string "I need two things. First, a wild\n"
	.string "REVIVAL HERB. It has to be fresh,\l"
	.string "not one of my dried ones.\p"
	.string "They come up by the river in ROUTE\n"
	.string "119's south, after its big storm.\l"
	.string "Look that day or the day after.\p"
	.string "Second, a jar of steam from our\n"
	.string "own hot spring. But good luck\l"
	.string "getting near it! A film star's\l"
	.string "in there.$"

HoennSeek_Text_HerbalistNeedsBoth:
	.string "For the remedy, I need a fresh\n"
	.string "REVIVAL HERB from ROUTE 119's\l"
	.string "south, right after a storm.\p"
	.string "And a jar of steam from the hot\n"
	.string "spring, once that CAMERUPT gets\l"
	.string "out of it.$"

HoennSeek_Text_HerbalistNeedsHerb:
	.string "You have the steam! Now the\n"
	.string "REVIVAL HERB.\p"
	.string "They come up by the river in ROUTE\n"
	.string "119's south on the day of a storm,\l"
	.string "and the day after.$"

HoennSeek_Text_HerbalistNeedsSteam:
	.string "What a fine, fresh herb! Now a jar\n"
	.string "of steam from the hot spring.\p"
	.string "That CAMERUPT's still in there?\n"
	.string "The film's director might know\l"
	.string "what it wants.$"

HoennSeek_Text_HerbalistBertha:
	.string "They aren't shooting right now.\n"
	.string "SINNOH's BERTHA is having her\l"
	.string "soak, and nobody shoos BERTHA. Try\l"
	.string "when she's not in.$"

HoennSeek_Text_HerbalistBrews:
	.string "The herb and the steam! Then let's\n"
	.string "not waste a minute. Stand back,\l"
	.string "it spits.$"

HoennSeek_Text_HerbalistDone:
	.string "There. One spoonful, morning and\n"
	.string "night. Take it to the boy's mother\l"
	.string "in PETALBURG.\p"
	.string "All this got me out picking again,\n"
	.string "too. I have BIG ROOTS and three\l"
	.string "rarer herbs for sale from today!$"

HoennSeek_Text_RemedyHerb:
	.string "A wild REVIVAL HERB has pushed up\n"
	.string "through the wet ground. Pick it?$"

HoennSeek_Text_RemedyHerbPicked:
	.string "{NARRATION}{PLAYER} picked the fresh REVIVAL\n"
	.string "HERB for LAVARIDGE's herbalist.$"

HoennSeek_Text_SpringDirector:
	.string "Quiet on the set, please! We're\n"
	.string "shooting “Heart of the\l"
	.string "Volcano” here.\p"
	.string "That CAMERUPT's our star. And our\n"
	.string "star won't get out until it's\l"
	.string "happy with the light!\p"
	.string "It wants an evening sun. Or any\n"
	.string "strong sun! Do you know a POKéMON\l"
	.string "that can use SUNNY DAY?$"

HoennSeek_Text_SpringCameruptSound:
	.string "CAMERUPT: Bruuump.$"

HoennSeek_Text_CameruptSulks:
	.string "The CAMERUPT squints at the sky,\n"
	.string "sighs a puff of steam and sinks\l"
	.string "deeper into the hot water.$"

HoennSeek_Text_SpringSunnyDayAsk:
	.string "DIRECTOR: Wait. Does your {STR_VAR_1}\n"
	.string "know SUNNY DAY? Could it give us\l"
	.string "some light?$"

HoennSeek_Text_SpringSunnyDay:
	.string "{NARRATION}{STR_VAR_1} used SUNNY DAY!$"

HoennSeek_Text_SpringNotYet:
	.string "DIRECTOR: Then we wait for\n"
	.string "evening. Again.$"

HoennSeek_Text_SpringEvening:
	.string "DIRECTOR: The sun's going down!\n"
	.string "Look at that gold on the water!\l"
	.string "Places, everyone! Action!$"

HoennSeek_Text_SpringCut:
	.string "DIRECTOR: …And cut! Did you see\n"
	.string "that? It looked right into\l"
	.string "the camera!\p"
	.string "Magnificent! Take the evening off,\n"
	.string "my friend. You've earned it.$"

HoennSeek_Text_SpringSteam:
	.string "{NARRATION}{PLAYER} filled a jar with steam\n"
	.string "from the empty hot spring.$"

HoennSeek_Text_SpringWrap:
	.string "DIRECTOR: Steam? Take all you\n"
	.string "like! You saved my film. That's\l"
	.string "a wrap!$"

@ ---------------------------------------------------------------- texts: H20

HoennSeek_Text_CallWally:
	.string "{PLAYER}? It's WALLY! Mom's remedy\n"
	.string "works! I ran all the way around\l"
	.string "LITTLEROOT this morning.\p"
	.string "So I'm keeping my promise to Dad.\n"
	.string "I'm walking VICTORY ROAD. All of\l"
	.string "it, on my own.\p"
	.string "Come and find me on the way? I'll\n"
	.string "be past the first ladder down.\l"
	.string "Okay, I'm going in!$"

HoennSeek_Text_WallyHalfway:
	.string "WALLY: {PLAYER}! You found me!\p"
	.string "I'm okay. I just… sat down. And\n"
	.string "then it was hard to get up again.$"

HoennSeek_Text_GardevoirSound:
	.string "GARDEVOIR: Gaaar…$"

HoennSeek_Text_WallyHalfwayGardevoir:
	.string "The GARDEVOIR holds on to WALLY's\n"
	.string "sleeve with both hands and pulls.\l"
	.string "It won't let him sit back down.$"

HoennSeek_Text_WallyGardevoir:
	.string "The GARDEVOIR looks at you, then\n"
	.string "at WALLY. It won't leave his side.$"

HoennSeek_Text_WallyHalfwayUp:
	.string "WALLY: See? It's been doing that\n"
	.string "since the ladder. It was like this\l"
	.string "even when it was a RALTS.\p"
	.string "…Okay, okay! I'm up! No, {PLAYER},\n"
	.string "don't help me. I promised I'd do\l"
	.string "this myself.\p"
	.string "We'll be at the far end, by the\n"
	.string "way out to the LEAGUE. Be there\l"
	.string "when I make it!$"

HoennSeek_Text_WallyFinalAsk:
	.string "WALLY: …I made it. {PLAYER}, I made\n"
	.string "it! Every step!\p"
	.string "I had to stop eleven times. I\n"
	.string "counted! And I got up\l"
	.string "eleven times.\p"
	.string "I have enough breath left for one\n"
	.string "more thing. Are you ready\l"
	.string "to battle?$"

HoennSeek_Text_WallyFinalNo:
	.string "WALLY: I'll wait right here. It's\n"
	.string "a good place to catch my breath!$"

HoennSeek_Text_WallyFinalBagFull:
	.string "WALLY: {PLAYER}! I have something\n"
	.string "for you after our battle. Make\l"
	.string "some room in your BAG first!$"

HoennSeek_Text_WallyFinalIntro:
	.string "WALLY: This is who I am now.\n"
	.string "Watch closely!$"

HoennSeek_Text_WallyFinalDefeat:
	.string "I gave you everything!$"

HoennSeek_Text_WallyFinalAfter:
	.string "WALLY: Haha… I lost, and I'm not\n"
	.string "even sad. I want to call Dad!\p"
	.string "Here. I found this back when my\n"
	.string "RALTS was a KIRLIA. I never needed\l"
	.string "it. It's for when you need it.$"

HoennSeek_Text_WallyFinalBye:
	.string "WALLY: I'm not going back to the\n"
	.string "lab. I'm staying in EVER GRANDE\l"
	.string "CITY, on the far side.\p"
	.string "Look for me at the POKéMON CENTER\n"
	.string "there. If you win, I'll have a\l"
	.string "prize for you every week!$"

HoennSeek_Text_WallyCenter:
	.string "WALLY: {PLAYER}! I watch the\n"
	.string "challengers come out of VICTORY\l"
	.string "ROAD. Some of them need a chair.\p"
	.string "I'm rested, so let's battle! Are\n"
	.string "you ready?$"

HoennSeek_Text_WallyCenterNo:
	.string "WALLY: Okay! I'll be here. The\n"
	.string "chairs are really comfortable.$"

HoennSeek_Text_WallyCenterDefeat:
	.string "You're still ahead of me!$"

HoennSeek_Text_WallyCenterPrize:
	.string "WALLY: That was great! Here's this\n"
	.string "week's prize.$"

HoennSeek_Text_WallyCenterPrizeAfter:
	.string "WALLY: Come back anytime. There's\n"
	.string "a new prize every week!$"

HoennSeek_Text_WallyCenterAgain:
	.string "WALLY: Every time we battle, I\n"
	.string "last a little longer. Come\l"
	.string "back anytime!$"

@ ---------------------------------------------------------------- texts: H21

HoennSeek_Text_GullsAsk:
	.string "The next launch? It's on hold.\n"
	.string "Look outside!\p"
	.string "Three pairs of WINGULL are nesting\n"
	.string "around our launch pad. We can't\l"
	.string "light an engine with them there!\p"
	.string "You're good with POKéMON. Could\n"
	.string "you get them to move? Kindly,\l"
	.string "please. Here, start with this.$"

HoennSeek_Text_GullsPokeblock:
	.string "{PLAYER} received a POKéBLOCK!$"

HoennSeek_Text_GullsHow:
	.string "One pair's on the front lawn, and\n"
	.string "they love a snack.\p"
	.string "One pair's on the east side,\n"
	.string "staring at the sea. They'd chase a\l"
	.string "fishing line anywhere.\p"
	.string "And one pair's behind the\n"
	.string "building, waiting for a big\l"
	.string "splash. A WAILMER or a WAILMER\l"
	.string "PAIL would do it.$"

HoennSeek_Text_GullsLeft:
	.string "There are still WINGULL around the\n"
	.string "pad. They're in front, on the east\l"
	.string "side and behind the building.\p"
	.string "A snack, a fishing line and a\n"
	.string "splash. One of those for\l"
	.string "each pair!$"

HoennSeek_Text_GullsDone:
	.string "All six WINGULL are down on the\n"
	.string "beach now! You didn't ruffle\l"
	.string "a feather!\p"
	.string "One of them left this in the nest.\n"
	.string "I think you earned it.$"

HoennSeek_Text_GullSound:
	.string "WINGULL: Pihyoo!$"

HoennSeek_Text_GullsNest:
	.string "Two WINGULL have piled up grass\n"
	.string "and bits of wire. They look very\l"
	.string "much at home.$"

HoennSeek_Text_GullsFront:
	.string "The two WINGULL tilt their heads\n"
	.string "at your BAG. Toss them\l"
	.string "a POKéBLOCK?$"

HoennSeek_Text_GullsNoPokeblock:
	.string "You have no POKéBLOCK to toss. A\n"
	.string "BERRY BLENDER makes them.$"

HoennSeek_Text_GullsFrontGo:
	.string "You toss a POKéBLOCK far down the\n"
	.string "hill. Both WINGULL are after it\l"
	.string "at once!$"

HoennSeek_Text_GullsCliff:
	.string "The two WINGULL stare at the sea.\n"
	.string "Cast your fishing rod off\l"
	.string "the cliff?$"

HoennSeek_Text_GullsNoRod:
	.string "The two WINGULL stare at the sea,\n"
	.string "waiting for a line in the water.\l"
	.string "You have no fishing rod.$"

HoennSeek_Text_GullsCliffGo:
	.string "Your line skips across the waves.\n"
	.string "The WINGULL can't take their eyes\l"
	.string "off it!$"

HoennSeek_Text_GullsBackWailmer:
	.string "The two WINGULL look dry and hot.\n"
	.string "Ask {STR_VAR_1} to make a splash?$"

HoennSeek_Text_GullsBackPail:
	.string "The two WINGULL look dry and hot.\n"
	.string "Empty your WAILMER PAIL near them?$"

HoennSeek_Text_GullsNoSplash:
	.string "The two WINGULL look dry and hot.\n"
	.string "A WAILMER in your party, or a\l"
	.string "WAILMER PAIL, could make a splash.$"

HoennSeek_Text_GullsBackGo:
	.string "Splash! The WINGULL shake their\n"
	.string "wings, soaked and happy. They want\l"
	.string "a whole sea of it!$"

@ ---------------------------------------------------------------- texts: H22

HoennSeek_Text_LunatoneSound:
	.string "LUNATONE: Luuuna…$"

HoennSeek_Text_WindowLunatone:
	.string "The LUNATONE floats at the window\n"
	.string "and stares west across the sea,\l"
	.string "toward METEOR FALLS. Lead\l"
	.string "it there?$"

HoennSeek_Text_WindowLunatoneStays:
	.string "The LUNATONE turns back to the\n"
	.string "window. It hums, very low.$"

HoennSeek_Text_WindowLunatoneFollows:
	.string "The LUNATONE turns slowly, once\n"
	.string "all the way around, and drifts\l"
	.string "along behind you.$"

HoennSeek_Text_LunatoneFollower:
	.string "The LUNATONE hums and leans toward\n"
	.string "METEOR FALLS. It only wants to\l"
	.string "travel by night.$"

HoennSeek_Text_LunatoneFalls:
	.string "The LUNATONE stops. Somewhere deep\n"
	.string "in METEOR FALLS, others are\l"
	.string "humming back.$"

HoennSeek_Text_LunatoneStone:
	.string "It spins so fast that it blurs. A\n"
	.string "piece of moon-white stone drops at\l"
	.string "your feet.$"

HoennSeek_Text_LunatoneGone:
	.string "The humming goes on for a while,\n"
	.string "and then the falls are louder\l"
	.string "than it.$"

HoennSeek_Text_SignalLunatoneHere:
	.string "Did you see it? A LUNATONE comes\n"
	.string "in every night and stares out of\l"
	.string "that window!\p"
	.string "It keeps facing METEOR FALLS.\n"
	.string "That's where its kind lives. I\l"
	.string "think it's homesick.\p"
	.string "Its humming gets into all my\n"
	.string "readings. Could you lead it home?\l"
	.string "It only moves at night.$"

HoennSeek_Text_SignalLunatoneGoing:
	.string "Is it following you? METEOR FALLS\n"
	.string "is by FALLARBOR and RUSTBORO.\l"
	.string "Hurry, before the sun's up!$"

HoennSeek_Text_SignalLunatoneTM:
	.string "The humming's gone! You took the\n"
	.string "LUNATONE home, didn't you?\p"
	.string "I recorded it for weeks. Played\n"
	.string "backwards, it's a move! Here, I\l"
	.string "put it on a disc.$"

HoennSeek_Text_SignalLunatoneStone:
	.string "And this came from PROF. COZMO. He\n"
	.string "found it in METEOR FALLS, right\l"
	.string "where you two said goodbye.$"

HoennSeek_Text_SignalAfterLaunch:
	.string "Since the launch, the signal's\n"
	.string "twice as strong! Tonight's\l"
	.string "readings count for two nights!$"

@ ---------------------------------------------------------------- texts: H23

HoennSeek_Text_LaunchLunatone:
	.string "The pad's clear! But our\n"
	.string "instruments aren't. Something hums\l"
	.string "into them, every night.\p"
	.string "It's on 2F, at the window. Come by\n"
	.string "after dark and you'll see it.$"

HoennSeek_Text_LaunchAsk:
	.string "The pad's clear, and the\n"
	.string "instruments are quiet. We could\l"
	.string "launch! …If we had two more parts.\p"
	.string "First, a battery. WATTSON promised\n"
	.string "us his best one, once his bet with\l"
	.string "LT. SURGE is over.\p"
	.string "Second, a guidance chip. DEVON\n"
	.string "builds them in RUSTBORO, on\l"
	.string "their 2F.\p"
	.string "Bring me both, and we launch on\n"
	.string "the next SUNDAY!$"

HoennSeek_Text_LaunchNoParts:
	.string "We need WATTSON's battery from\n"
	.string "MAUVILLE, once his bet with LT.\l"
	.string "SURGE is over.\p"
	.string "And a guidance chip from DEVON's\n"
	.string "2F in RUSTBORO.$"

HoennSeek_Text_LaunchNoBattery:
	.string "The chip's perfect! Now\n"
	.string "the battery.\p"
	.string "WATTSON in MAUVILLE promised us\n"
	.string "his best one, once his bet with\l"
	.string "LT. SURGE is over.$"

HoennSeek_Text_LaunchNoChip:
	.string "WATTSON's battery! It's still\n"
	.string "warm. Now we need DEVON's guidance\l"
	.string "chip, from their 2F in RUSTBORO.$"

HoennSeek_Text_LaunchParts:
	.string "The battery and the chip! Look at\n"
	.string "my hands. I'm shaking!\p"
	.string "We launch on the next SUNDAY,\n"
	.string "before dark. Meet us on the front\l"
	.string "lawn. The whole island's coming!$"

HoennSeek_Text_LaunchWait:
	.string "We launch on SUNDAY, before dark!\n"
	.string "Meet us on the front lawn.$"

HoennSeek_Text_LaunchToday:
	.string "It's launch day! What are you\n"
	.string "doing in here? Everyone's on the\l"
	.string "front lawn!$"

HoennSeek_Text_LaunchAfter:
	.string "The rocket's sending back its\n"
	.string "first pictures. And the next one's\l"
	.string "already on the pad!\p"
	.string "We launch every fourth SUNDAY now.\n"
	.string "Watch it from the front lawn.$"

HoennSeek_Text_WattsonBattery:
	.string "WATTSON: Wahahah! The SPACE CENTER\n"
	.string "sent you for my battery,\l"
	.string "didn't they?\p"
	.string "I'd bring it myself, but who'd run\n"
	.string "the GYM? Careful, it bites!$"

HoennSeek_Text_WattsonBatteryGot:
	.string "{PLAYER} received WATTSON's\n"
	.string "best battery!$"

HoennSeek_Text_WattsonBatteryAfter:
	.string "WATTSON: If it blows up, it was\n"
	.string "SURGE's battery! Wahahah!$"

HoennSeek_Text_DevonChip:
	.string "A guidance chip for MOSSDEEP's\n"
	.string "rocket? It's been on my desk\l"
	.string "since spring!\p"
	.string "I built it from an old POKéNAV. It\n"
	.string "always knows where it is. Will you\l"
	.string "take it to them?$"

HoennSeek_Text_DevonChipGot:
	.string "{PLAYER} received the\n"
	.string "guidance chip!$"

HoennSeek_Text_DevonChipAfter:
	.string "If that rocket gets lost, I'll\n"
	.string "hand in my white coat.$"

HoennSeek_Text_LaunchDirector:
	.string "{PLAYER}! There you are!\n"
	.string "Everything's ready, and nobody\l"
	.string "wants to start without you.\p"
	.string "Stand here on the lawn. It's the\n"
	.string "safest spot. Shall we begin\l"
	.string "the countdown?$"

HoennSeek_Text_LaunchDirectorNo:
	.string "We'll wait. The rocket isn't going\n"
	.string "anywhere without you!$"

HoennSeek_Text_LaunchCount:
	.string "Everyone, together!\n"
	.string "Five!{PAUSE 30} Four!{PAUSE 30} Three!{PAUSE 30}\p"
	.string "Two!{PAUSE 30} One!{PAUSE 30} LIFTOFF!$"

HoennSeek_Text_LaunchFlies:
	.string "It's flying! Look at it go! It's\n"
	.string "flying straight up!\p"
	.string "That's your battery up there. And\n"
	.string "your chip. And not one WINGULL!$"

HoennSeek_Text_LaunchThanks:
	.string "This came down in a field the\n"
	.string "night we started building. We kept\l"
	.string "it for luck. It's yours now.$"

HoennSeek_Text_LaunchNextOnes:
	.string "Look, even that LUNATONE came to\n"
	.string "see it off.\p"
	.string "The next rocket's already on its\n"
	.string "way to the pad. From now on, we\l"
	.string "launch every fourth SUNDAY!$"

HoennSeek_Text_LaunchDirectorAfter:
	.string "Did you feel the ground shake?\n"
	.string "I'll never get tired of that!$"

HoennSeek_Text_LaunchDirectorAgain:
	.string "You're just in time! It's launch\n"
	.string "day again. Shall we send it up?$"

HoennSeek_Text_LaunchFliesAgain:
	.string "Another perfect launch! Same time\n"
	.string "in four weeks!$"

HoennSeek_Text_LaunchWoman:
	.string "I brought a blanket and rice\n"
	.string "balls. My husband\l"
	.string "brought earplugs.$"

HoennSeek_Text_LaunchBoy:
	.string "When I'm big, I'm going to be on\n"
	.string "that rocket! With my AZURILL!$"

HoennSeek_Text_LaunchMan:
	.string "I helped pour the concrete for\n"
	.string "that pad forty years ago. I\l"
	.string "haven't missed a launch yet.$"

HoennSeek_Text_CallLaunch:
	.string "{PLAYER}! It's MAY! Do you know\n"
	.string "what day it is?\p"
	.string "It's launch day! My dad heard it\n"
	.string "from the SPACE CENTER. MOSSDEEP's\l"
	.string "rocket goes up before dark!\p"
	.string "They say you brought the last\n"
	.string "parts. So get over there! They\l"
	.string "can't start without you!$"
