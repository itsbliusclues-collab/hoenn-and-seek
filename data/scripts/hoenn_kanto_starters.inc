@ Hoenn & Seek 2.0 part 16: Kanto starters A (plan section 5).
@
@ Bulbasaur and Charmander each have an event of their own (Squirtle's Squad
@ is part 17). No gate: they're there as soon as you can reach Cerulean.
@ Each joins you at Lv 5, like the other gift starters:
@   Bulbasaur   the runt: holds a MIRACLE SEED, max friendship (2.3)
@   Charmander  max friendship (it waited for someone)
@ Charmander isn't yours until you beat its old trainer, DAMIAN, who claims
@ it at the Pokémon Center and waits outside the Cerulean Gym (TRAINER_LEROY,
@ renamed in data/hoenn/trainer_parties.party).

@ ---- Bulbasaur: the hidden garden behind Bill's house, mornings ------------
@ Route25_Garden_hoenn. Its way in is a gap in the trees at the top of Route
@ 25's fenced cape overlook (98-99, 9): stepping there warps you in.
@ The garden's family: a Venusaur and three Bulbasaur (FAMILY), three more
@ Bulbasaur that evolve in the first ceremony (YOUNG), the Ivysaur they
@ became (IVYSAUR), and the runt (BULBASAUR). The hide flags are decided on
@ every arrival.
@ The runt (2.3, Aidan Dec 10): it sits in the ring for the ceremony, glows
@ with the others and fizzles, then sulks at the edge (16,11). It wants to
@ grow strong, so you bring it one thing a morning (FLAG_HOENN_DAILY_RUNT_GIFT):
@ a BERRY (ORAN or SITRUS), then a PROTEIN, then a MIRACLE SEED
@ (VAR_HOENN_RUNT_STATE 1-3). After the seed it trusts you (4) and joins at
@ Lv 5 holding the seed, with full friendship. No Everstone: it's yours to
@ evolve.

HoennSeek_EventScript_Route25ToGarden::
	getplayerxy VAR_0x8004, VAR_0x8005
	subvar VAR_0x8004, 88
	playse SE_EXIT
	warpsilent MAP_ROUTE25_GARDEN_HOENN, VAR_0x8004, 14
	waitstate
	end

HoennSeek_EventScript_GardenExit::
	getplayerxy VAR_0x8004, VAR_0x8005
	addvar VAR_0x8004, 88
	playse SE_EXIT
	warpsilent MAP_ROUTE25_HNS, VAR_0x8004, 10
	waitstate
	end

HoennSeek_EventScript_GardenOnTransition::
	setflag FLAG_HOENN_HIDE_GARDEN_FAMILY
	setflag FLAG_HOENN_HIDE_GARDEN_YOUNG
	setflag FLAG_HOENN_HIDE_GARDEN_IVYSAUR
	setflag FLAG_HOENN_HIDE_GARDEN_BULBASAUR
	call_if_set FLAG_HOENN_BULBASAUR_SCENE, HoennSeek_EventScript_GardenOldSave
	gettimeofday
	goto_if_ne VAR_0x8000, HOENN_TIME_MORNING, HoennSeek_EventScript_KantoStarterEnd
	clearflag FLAG_HOENN_HIDE_GARDEN_FAMILY
	call_if_unset FLAG_HOENN_BULBASAUR_DONE, HoennSeek_EventScript_GardenShowRunt
	goto_if_set FLAG_HOENN_BULBASAUR_SCENE, HoennSeek_EventScript_GardenShowIvysaur
	clearflag FLAG_HOENN_HIDE_GARDEN_YOUNG
	@ Before the ceremony the runt sits in the ring, under the Venusaur.
	setobjectxyperm LOCALID_HOENN_GARDEN_BULBASAUR, 10, 9
	setobjectmovementtype LOCALID_HOENN_GARDEN_BULBASAUR, MOVEMENT_TYPE_FACE_UP
	setvar VAR_TEMP_1, 1
	end
HoennSeek_EventScript_GardenShowRunt:
	clearflag FLAG_HOENN_HIDE_GARDEN_BULBASAUR
	return
HoennSeek_EventScript_GardenShowIvysaur:
	clearflag FLAG_HOENN_HIDE_GARDEN_IVYSAUR
HoennSeek_EventScript_KantoStarterEnd::
	end

@ A save from before the runt: the ceremony was seen, so it wants its berry.
HoennSeek_EventScript_GardenOldSave:
	goto_if_ne VAR_HOENN_RUNT_STATE, 0, HoennSeek_EventScript_GardenReturn
	setvar VAR_HOENN_RUNT_STATE, 1
HoennSeek_EventScript_GardenReturn:
	return

@ Trigger tiles (row 13, armed by VAR_TEMP_1): the ceremony, once. Three of
@ the young evolve in the Venusaur's pollen; the runt glows and fizzles.
HoennSeek_EventScript_GardenCeremony::
	lockall
	setvar VAR_TEMP_1, 0
	setflag FLAG_HOENN_BULBASAUR_SCENE
	setvar VAR_HOENN_RUNT_STATE, 1
	special SpawnCameraObject
	applymovement OBJ_EVENT_ID_CAMERA, HoennSeek_Movement_CameraUp4
	waitmovement 0
	msgbox HoennSeek_Text_GardenArrive, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_VENUSAUR, CRY_MODE_NORMAL
	waitmoncry
	playse SE_M_PETAL_DANCE
	msgbox HoennSeek_Text_GardenPollen, MSGBOX_DEFAULT
	closemessage
	waitse
	clearflag FLAG_HOENN_HIDE_GARDEN_IVYSAUR
	setvar VAR_0x8004, LOCALID_HOENN_GARDEN_YOUNG_1
	setvar VAR_0x8005, LOCALID_HOENN_GARDEN_IVYSAUR_1
	call HoennSeek_EventScript_GardenEvolve
	setvar VAR_0x8004, LOCALID_HOENN_GARDEN_YOUNG_2
	setvar VAR_0x8005, LOCALID_HOENN_GARDEN_IVYSAUR_2
	call HoennSeek_EventScript_GardenEvolve
	setvar VAR_0x8004, LOCALID_HOENN_GARDEN_YOUNG_3
	setvar VAR_0x8005, LOCALID_HOENN_GARDEN_IVYSAUR_3
	call HoennSeek_EventScript_GardenEvolve
	playmoncry SPECIES_IVYSAUR, CRY_MODE_NORMAL
	waitmoncry
	msgbox HoennSeek_Text_GardenEvolved, MSGBOX_DEFAULT
	closemessage
	@ The runt tries.
	applymovement LOCALID_HOENN_GARDEN_BULBASAUR, HoennSeek_Movement_GardenRuntStrain
	waitmovement 0
	playse SE_M_MORNING_SUN
	msgbox HoennSeek_Text_GardenRuntGlow, MSGBOX_DEFAULT
	waitse
	playse SE_FAILURE
	msgbox HoennSeek_Text_GardenRuntFizzle, MSGBOX_DEFAULT
	closemessage
	waitse
	playmoncry SPECIES_BULBASAUR, CRY_MODE_FAINT
	msgbox HoennSeek_Text_GardenRuntSadSound, MSGBOX_DEFAULT
	closemessage
	waitmoncry
	applymovement LOCALID_HOENN_GARDEN_BULBASAUR, HoennSeek_Movement_GardenRuntSlink
	waitmovement 0
	msgbox HoennSeek_Text_GardenRuntSulks, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_CAMERA, HoennSeek_Movement_CameraDown4
	waitmovement 0
	special RemoveCameraObject
	releaseall
	end

@ VAR_0x8004 = the young Bulbasaur, VAR_0x8005 = the Ivysaur in its place.
HoennSeek_EventScript_GardenEvolve:
	applymovement VAR_0x8004, HoennSeek_Movement_KantoStarterHop
	waitmovement 0
	playse SE_M_MORNING_SUN
	removeobject VAR_0x8004
	addobject VAR_0x8005
	waitse
	return

@ With a Bulbasaur, Ivysaur or Venusaur leading, the Venusaur greets it.
HoennSeek_EventScript_GardenVenusaur::
	lock
	faceplayer
	playmoncry SPECIES_VENUSAUR, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_GardenVenusaurTalkSound, MSGBOX_DEFAULT
	setvar VAR_0x8006, SPECIES_BULBASAUR
	call HoennSeek_EventScript_GardenLeadIs
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_GardenVenusaurKin
	setvar VAR_0x8006, SPECIES_IVYSAUR
	call HoennSeek_EventScript_GardenLeadIs
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_GardenVenusaurKin
	setvar VAR_0x8006, SPECIES_VENUSAUR
	call HoennSeek_EventScript_GardenLeadIs
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_GardenVenusaurKin
	goto_if_set FLAG_HOENN_BULBASAUR_DONE, HoennSeek_EventScript_GardenVenusaurPlain
	goto_if_unset FLAG_HOENN_BULBASAUR_SCENE, HoennSeek_EventScript_GardenVenusaurPlain
	msgbox HoennSeek_Text_GardenVenusaurWatches, MSGBOX_DEFAULT
	waitmoncry
	release
	end
HoennSeek_EventScript_GardenVenusaurPlain:
	msgbox HoennSeek_Text_GardenVenusaurTalk, MSGBOX_DEFAULT
	waitmoncry
	release
	end
HoennSeek_EventScript_GardenVenusaurKin:
	bufferspeciesname STR_VAR_1, VAR_0x8006
	msgbox HoennSeek_Text_GardenVenusaurKin, MSGBOX_DEFAULT
	waitmoncry
	release
	end

@ VAR_RESULT = TRUE if the lead (the Pokémon following you) is VAR_0x8006.
HoennSeek_EventScript_GardenLeadIs:
	copyvar VAR_0x8004, VAR_0x8006
	specialvar VAR_RESULT, HoennLeadIsSpecies
	return

HoennSeek_EventScript_GardenBulbasaurFamily::
	lock
	faceplayer
	playmoncry SPECIES_BULBASAUR, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_GardenBulbasaurTalkSound, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_GardenBulbasaurTalk, MSGBOX_DEFAULT
	waitmoncry
	release
	end

HoennSeek_EventScript_GardenIvysaur::
	lock
	faceplayer
	playmoncry SPECIES_IVYSAUR, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_GardenIvysaurTalkSound, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_GardenIvysaurTalk, MSGBOX_DEFAULT
	waitmoncry
	release
	end

@ The runt: one gift a morning, then it joins you.
HoennSeek_EventScript_GardenBulbasaur::
	lock
	faceplayer
	goto_if_ge VAR_HOENN_RUNT_STATE, 4, HoennSeek_EventScript_GardenRuntJoin
	playmoncry SPECIES_BULBASAUR, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_GardenRuntSound, MSGBOX_DEFAULT
	waitmoncry
	goto_if_set FLAG_HOENN_DAILY_RUNT_GIFT, HoennSeek_EventScript_GardenRuntFed
	goto_if_eq VAR_HOENN_RUNT_STATE, 3, HoennSeek_EventScript_GardenRuntWantsSeed
	goto_if_eq VAR_HOENN_RUNT_STATE, 2, HoennSeek_EventScript_GardenRuntWantsProtein
	@ 1 (or 0, talked to before the ceremony played)
	msgbox HoennSeek_Text_GardenRuntWantsBerry, MSGBOX_DEFAULT
	setvar VAR_0x8006, ITEM_SITRUS_BERRY
	checkitem ITEM_SITRUS_BERRY
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_GardenRuntOffer
	setvar VAR_0x8006, ITEM_ORAN_BERRY
	checkitem ITEM_ORAN_BERRY
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_GardenRuntOffer
	release
	end
HoennSeek_EventScript_GardenRuntWantsProtein:
	msgbox HoennSeek_Text_GardenRuntWantsProtein, MSGBOX_DEFAULT
	setvar VAR_0x8006, ITEM_PROTEIN
	checkitem ITEM_PROTEIN
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_GardenRuntOffer
	release
	end
HoennSeek_EventScript_GardenRuntWantsSeed:
	msgbox HoennSeek_Text_GardenRuntWantsSeed, MSGBOX_DEFAULT
	setvar VAR_0x8006, ITEM_MIRACLE_SEED
	checkitem ITEM_MIRACLE_SEED
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_GardenRuntOffer
	release
	end
HoennSeek_EventScript_GardenRuntFed:
	msgbox HoennSeek_Text_GardenRuntFed, MSGBOX_DEFAULT
	release
	end

@ VAR_0x8006 = the item you have for it.
HoennSeek_EventScript_GardenRuntOffer:
	bufferitemname STR_VAR_1, VAR_0x8006
	msgbox HoennSeek_Text_GardenRuntGiveIt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_GardenRuntNotNow
	removeitem VAR_0x8006
	setflag FLAG_HOENN_DAILY_RUNT_GIFT
	addvar VAR_HOENN_RUNT_STATE, 1
	applymovement VAR_LAST_TALKED, HoennSeek_Movement_GardenRuntHops
	waitmovement 0
	goto_if_eq VAR_HOENN_RUNT_STATE, 4, HoennSeek_EventScript_GardenRuntTrusts
	goto_if_eq VAR_HOENN_RUNT_STATE, 3, HoennSeek_EventScript_GardenRuntAteProtein
	msgbox HoennSeek_Text_GardenRuntAteBerry, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GardenRuntAteProtein:
	msgbox HoennSeek_Text_GardenRuntAteProtein, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GardenRuntNotNow:
	msgbox HoennSeek_Text_GardenRuntNotNow, MSGBOX_DEFAULT
	release
	end

@ The MIRACLE SEED: its bulb swells, the Venusaur nods, and it comes along.
HoennSeek_EventScript_GardenRuntTrusts:
	playse SE_M_MORNING_SUN
	msgbox HoennSeek_Text_GardenRuntAteSeed, MSGBOX_DEFAULT
	closemessage
	waitse
	playmoncry SPECIES_VENUSAUR, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_GardenVenusaurTalkSound, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_GardenVenusaurNods, MSGBOX_DEFAULT
	closemessage
	waitmoncry
HoennSeek_EventScript_GardenRuntJoin:
	playmoncry SPECIES_BULBASAUR, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_GardenRuntJoinSound, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_BulbasaurJoins, MSGBOX_DEFAULT
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_BULBASAUR
	givemon SPECIES_BULBASAUR, 5, ITEM_MIRACLE_SEED
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, HoennSeek_EventScript_KantoStarterNoRoom
	special HoennMaxFriendshipOfGift
	setflag FLAG_HOENN_BULBASAUR_DONE
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_BULBASAUR
	call Common_EventScript_GiftMon
	removeobject VAR_LAST_TALKED
	release
	end

HoennSeek_Movement_GardenRuntStrain:
	jump_in_place_up
	jump_in_place_up
	step_end

HoennSeek_Movement_GardenRuntSlink:
	walk_slow_down
	walk_slow_down
	walk_slow_right
	walk_slow_right
	walk_slow_right
	walk_slow_right
	walk_slow_right
	walk_slow_right
	face_left
	step_end

HoennSeek_Movement_GardenRuntHops:
	jump_in_place_down
	jump_in_place_down
	step_end

@ ---- Charmander: waiting in the rain at the foot of Nugget Bridge ----------
@ Route 24, evenings only (HnS's evening is 6-7 PM; Bryan, 17r). Its trainer
@ told it to wait there and never came back. While it waits, Route 24 rains.
@ Shield it and you rush it to the Cerulean Pokémon Center (VAR_HOENN_
@ CHARMANDER_STATE 1 plays that scene from the Center's frame table, one hook
@ line in HnS's map script). The nurse heals it, and then its old trainer,
@ DAMIAN, walks in and claims it. It's only yours once you beat him outside
@ the Cerulean Gym (Aidan, Dec 11 2026); lose and he's still there to retry.
@ The nurse keeps it safe meanwhile.
@ VAR_HOENN_CHARMANDER_STATE:
@   0 not met (or no room the first time: back at the bridge)
@   1 you shielded it; the Center's frame table plays the healing
@   2 healed; DAMIAN claimed it and waits outside the Gym
@   3 DAMIAN beaten but no room: it waits at the Center (frame table again)
@   4 it joined you (FLAG_HOENN_CHARMANDER_DONE is set with it)
@ FLAG_TEMP_1 hides the walk-in DAMIAN in the Center (local id
@ LOCALID_HOENN_CHARMANDER_TRAINER_PC); the Center's OnTransition sets it.

HoennSeek_EventScript_Route24OnTransition::
	setflag FLAG_HOENN_HIDE_CHARMANDER
	goto_if_ne VAR_HOENN_CHARMANDER_STATE, 0, HoennSeek_EventScript_KantoStarterReturn
	gettimeofday
	goto_if_ne VAR_0x8000, HOENN_TIME_EVENING, HoennSeek_EventScript_KantoStarterReturn
	clearflag FLAG_HOENN_HIDE_CHARMANDER
	setweather WEATHER_RAIN
HoennSeek_EventScript_KantoStarterReturn::
	return

HoennSeek_EventScript_Charmander::
	lock
	faceplayer
	playmoncry SPECIES_CHARMANDER, CRY_MODE_WEAK
	msgbox HoennSeek_Text_CharmanderWaiting, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_CharmanderShield, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_CharmanderKeepsWaiting
	msgbox HoennSeek_Text_CharmanderShielded, MSGBOX_DEFAULT
	closemessage
	setvar VAR_HOENN_CHARMANDER_STATE, 1
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	warpsilent MAP_CERULEAN_CITY_POKEMON_CENTER_HNS, 7, 4
	waitstate
	end
HoennSeek_EventScript_CharmanderKeepsWaiting:
	msgbox HoennSeek_Text_CharmanderKeepsWaiting, MSGBOX_DEFAULT
	release
	end

HoennSeek_CeruleanPC_OnFrame::
	map_script_2 VAR_HOENN_CHARMANDER_STATE, 1, HoennSeek_EventScript_CharmanderHealed
	map_script_2 VAR_HOENN_CHARMANDER_STATE, 3, HoennSeek_EventScript_CharmanderAtCenter
	.2byte 0

@ Called from the Center's OnTransition: the walk-in DAMIAN stays hidden
@ until the healing scene shows him.
HoennSeek_EventScript_CeruleanPCOnTransition::
	setflag FLAG_TEMP_1
	return

HoennSeek_EventScript_CharmanderHealed::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox HoennSeek_Text_NurseCharmander, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	waitfanfare
	playmoncry SPECIES_CHARMANDER, CRY_MODE_NORMAL
	waitmoncry
	msgbox HoennSeek_Text_NurseCharmanderHealed, MSGBOX_DEFAULT
	closemessage
	@ DAMIAN comes in through the door and stops behind you.
	playse SE_EXIT
	clearflag FLAG_TEMP_1
	addobject LOCALID_HOENN_CHARMANDER_TRAINER_PC
	applymovement LOCALID_HOENN_CHARMANDER_TRAINER_PC, HoennSeek_Movement_DamianWalkIn
	waitmovement 0
	msgbox HoennSeek_Text_DamianHoldIt, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox HoennSeek_Text_DamianClaims, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_CHARMANDER_TRAINER_PC, HoennSeek_Movement_DamianWalkOut
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_HOENN_CHARMANDER_TRAINER_PC
	setflag FLAG_TEMP_1
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox HoennSeek_Text_NurseKeepsCharmander, MSGBOX_DEFAULT
	setvar VAR_HOENN_CHARMANDER_STATE, 2
	releaseall
	end

@ You beat DAMIAN with no room for it; it waited here. Try again on each visit.
HoennSeek_EventScript_CharmanderAtCenter::
	lockall
	msgbox HoennSeek_Text_NurseCharmanderWaited, MSGBOX_DEFAULT
	call HoennSeek_EventScript_CharmanderJoins
	releaseall
	end

@ Shared by the Gym-side win and the Center: give it, or keep it at the Center.
HoennSeek_EventScript_CharmanderJoins:
	bufferspeciesname STR_VAR_1, SPECIES_CHARMANDER
	givemon SPECIES_CHARMANDER, 5
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, HoennSeek_EventScript_CharmanderNoRoom
	special HoennMaxFriendshipOfGift
	setvar VAR_HOENN_CHARMANDER_STATE, 4
	setflag FLAG_HOENN_CHARMANDER_DONE
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_CHARMANDER
	call Common_EventScript_GiftMon
	return
@ Nowhere to put it: it waits at the Center (state 3) until you make room.
HoennSeek_EventScript_CharmanderNoRoom:
	setvar VAR_HOENN_CHARMANDER_STATE, 3
	msgbox HoennSeek_Text_CharmanderNoRoom, MSGBOX_DEFAULT
	return

@ DAMIAN, outside the Cerulean Gym while he has claimed it (state 2), until
@ you beat him. Lose and you white out; he's still here for a rematch.
HoennSeek_EventScript_CeruleanOnTransition::
	setflag FLAG_HOENN_HIDE_CHARMANDER_TRAINER
	goto_if_ne VAR_HOENN_CHARMANDER_STATE, 2, HoennSeek_EventScript_KantoStarterReturn
	goto_if_set FLAG_HOENN_CHARMANDER_TRAINER_BEATEN, HoennSeek_EventScript_KantoStarterReturn
	clearflag FLAG_HOENN_HIDE_CHARMANDER_TRAINER
	return

HoennSeek_EventScript_CharmanderTrainer::
	lock
	faceplayer
	msgbox HoennSeek_Text_CharmanderTrainerIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_LEROY, HoennSeek_Text_CharmanderTrainerDefeat
	msgbox HoennSeek_Text_CharmanderTrainerAfter, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HOENN_CHARMANDER_TRAINER_BEATEN
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_BLACK
	@ A save from before Dec 11 already has it (old state 2 = joined).
	goto_if_set FLAG_HOENN_CHARMANDER_DONE, HoennSeek_EventScript_CharmanderOldSave
	@ The nurse lets it go, and it runs straight to you.
	playmoncry SPECIES_CHARMANDER, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_CharmanderRunsToYou, MSGBOX_DEFAULT
	waitmoncry
	call HoennSeek_EventScript_CharmanderJoins
	release
	end

HoennSeek_EventScript_CharmanderOldSave:
	setvar VAR_HOENN_CHARMANDER_STATE, 4
	release
	end

HoennSeek_Movement_DamianWalkIn:
	walk_up
	walk_up
	walk_up
	step_end

HoennSeek_Movement_DamianWalkOut:
	walk_down
	walk_down
	walk_down
	step_end

@ ---- Shared ------------------------------------------------------------------

HoennSeek_EventScript_KantoStarterNoRoom::
	msgbox HoennSeek_Text_StarterNoRoom, MSGBOX_DEFAULT
	release
	end

HoennSeek_Movement_KantoStarterHop:
	jump_in_place_down
	step_end

HoennSeek_Movement_CameraUp4:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end
HoennSeek_Movement_CameraDown4:
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	step_end

@ ---- Text ---------------------------------------------------------------------

HoennSeek_Text_GardenArrive::
	.string "A hidden garden…\p"
	.string "BULBASAUR have gathered in a\n"
	.string "ring around a VENUSAUR.$"

HoennSeek_Text_GardenPollen::
	.string "The VENUSAUR's flower opens\n"
	.string "wide and scatters golden pollen.\p"
	.string "The BULBASAUR's bulbs are\n"
	.string "starting to glow!$"

HoennSeek_Text_GardenEvolved::
	.string "Three of the BULBASAUR evolved\n"
	.string "into IVYSAUR!$"

HoennSeek_Text_GardenRuntGlow::
	.string "The smallest BULBASAUR is\n"
	.string "straining with all its might.\p"
	.string "Its bulb starts to glow too…$"

HoennSeek_Text_GardenRuntFizzle::
	.string "…and the glow fades away.\n"
	.string "Nothing happened.$"

HoennSeek_Text_GardenRuntSadSound::
	.string "Bulba…$"

HoennSeek_Text_GardenRuntSulks::
	.string "The little BULBASAUR slinks off\n"
	.string "to the edge of the garden.\p"
	.string "It's the runt of the bunch. It\n"
	.string "wants to grow strong so badly…$"

HoennSeek_Text_GardenVenusaurTalkSound::
	.string "Saaaur…$"

HoennSeek_Text_GardenVenusaurTalk::
	.string "The sweet smell of VENUSAUR's\n"
	.string "flower fills the whole garden.$"

HoennSeek_Text_GardenVenusaurWatches::
	.string "The VENUSAUR keeps one eye on\n"
	.string "the little BULBASAUR at the edge\l"
	.string "of the garden.$"

HoennSeek_Text_GardenVenusaurKin::
	.string "The VENUSAUR looks your\n"
	.string "{STR_VAR_1} over and rumbles warmly.\p"
	.string "It knows one of its own when it\n"
	.string "sees one.$"

HoennSeek_Text_GardenVenusaurNods::
	.string "The VENUSAUR looks over at the\n"
	.string "little BULBASAUR and gives it a\l"
	.string "slow, proud nod.$"

HoennSeek_Text_GardenBulbasaurTalkSound::
	.string "Bulba!$"

HoennSeek_Text_GardenBulbasaurTalk::
	.string "The BULBASAUR is soaking up the\n"
	.string "morning sun with its bulb.$"

HoennSeek_Text_GardenIvysaurTalkSound::
	.string "Ivy! Ivysaur!$"

HoennSeek_Text_GardenIvysaurTalk::
	.string "The IVYSAUR is proudly showing\n"
	.string "off its new bud.$"

HoennSeek_Text_GardenRuntSound::
	.string "Bulba…$"

HoennSeek_Text_GardenRuntWantsBerry::
	.string "The runt BULBASAUR's bulb is\n"
	.string "small and pale.\p"
	.string "It keeps sniffing at the bushes,\n"
	.string "but nothing sweet grows here.\p"
	.string "A BERRY might perk it up. An\n"
	.string "ORAN BERRY or a SITRUS BERRY…$"

HoennSeek_Text_GardenRuntWantsProtein::
	.string "The runt BULBASAUR keeps trying\n"
	.string "to wrestle the IVYSAUR.\p"
	.string "It loses every time.\p"
	.string "Something to build up its\n"
	.string "strength would help. A PROTEIN…$"

HoennSeek_Text_GardenRuntWantsSeed::
	.string "The runt BULBASAUR is gazing up\n"
	.string "at the VENUSAUR's flower.\p"
	.string "Its own bulb looks ready to\n"
	.string "bloom, but it's missing something.\p"
	.string "Maybe the power of a seed…\n"
	.string "A MIRACLE SEED, perhaps?$"

HoennSeek_Text_GardenRuntGiveIt::
	.string "Give the BULBASAUR your\n"
	.string "{STR_VAR_1}?$"

HoennSeek_Text_GardenRuntNotNow::
	.string "The BULBASAUR looks at you, then\n"
	.string "at the ground.$"

HoennSeek_Text_GardenRuntAteBerry::
	.string "The BULBASAUR gobbled up\n"
	.string "the BERRY!\p"
	.string "Its bulb looks a little greener.\n"
	.string "It isn't hiding from you anymore.\p"
	.string "That's enough for one morning.\n"
	.string "Come back tomorrow morning.$"

HoennSeek_Text_GardenRuntAteProtein::
	.string "The BULBASAUR crunched the\n"
	.string "PROTEIN and puffed itself up!\p"
	.string "It marched off and pushed an\n"
	.string "IVYSAUR clean over!\p"
	.string "That's enough for one morning.\n"
	.string "Come back tomorrow morning.$"

HoennSeek_Text_GardenRuntFed::
	.string "The BULBASAUR is still worn out\n"
	.string "from this morning's treat.\p"
	.string "Come back tomorrow morning.$"

HoennSeek_Text_GardenRuntAteSeed::
	.string "The BULBASAUR tucked the MIRACLE\n"
	.string "SEED into its bulb.\p"
	.string "Its bulb swells and glows a deep,\n"
	.string "healthy green!$"

HoennSeek_Text_GardenRuntJoinSound::
	.string "Bulba! Bulbasaur!$"

HoennSeek_Text_BulbasaurJoins::
	.string "It doesn't need to evolve today.\n"
	.string "It wants to grow strong with you!\p"
	.string "The BULBASAUR trots right up to\n"
	.string "you, ready to come along!$"

HoennSeek_Text_CharmanderWaiting::
	.string "A CHARMANDER is huddled at the\n"
	.string "foot of the bridge in the rain.\p"
	.string "The flame on its tail is\n"
	.string "barely flickering…\p"
	.string "It keeps staring down the road.\n"
	.string "Someone told it to wait here.$"

HoennSeek_Text_CharmanderShield::
	.string "Shield the CHARMANDER\n"
	.string "from the rain?$"

HoennSeek_Text_CharmanderShielded::
	.string "{PLAYER} held their jacket over\n"
	.string "the CHARMANDER's tail…\p"
	.string "The flame is still fading! It\n"
	.string "needs a POKéMON CENTER, now!\p"
	.string "{PLAYER} scooped it up and ran\n"
	.string "for CERULEAN CITY!$"

HoennSeek_Text_CharmanderKeepsWaiting::
	.string "The CHARMANDER keeps waiting\n"
	.string "in the rain…$"

HoennSeek_Text_NurseCharmander::
	.string "NURSE: Oh my! This CHARMANDER\n"
	.string "is soaked through!\p"
	.string "Leave it to me. We'll have its\n"
	.string "flame burning in no time!$"

HoennSeek_Text_NurseCharmanderHealed::
	.string "NURSE: There! Its flame is\n"
	.string "burning brightly again.\p"
	.string "It must have waited out there\n"
	.string "for a TRAINER who never came.\p"
	.string "But look at it now. It hasn't\n"
	.string "taken its eyes off you!$"

HoennSeek_Text_DamianHoldIt::
	.string "???: Hold it.\n"
	.string "That CHARMANDER is mine.$"

HoennSeek_Text_DamianClaims::
	.string "DAMIAN: I told it to wait at\n"
	.string "NUGGET BRIDGE while I went off\l"
	.string "after stronger POKéMON.\p"
	.string "So what if I never went back?\n"
	.string "It's still my CHARMANDER.\p"
	.string "You want it? Then beat me for\n"
	.string "it. I'll be outside the GYM.$"

HoennSeek_Text_NurseKeepsCharmander::
	.string "NURSE: Oh dear…\p"
	.string "Don't worry. The CHARMANDER\n"
	.string "can stay here with me.\p"
	.string "It isn't going anywhere until\n"
	.string "you two have settled this!$"

HoennSeek_Text_NurseCharmanderWaited::
	.string "NURSE: Welcome back! Your\n"
	.string "CHARMANDER has been waiting.$"

HoennSeek_Text_CharmanderNoRoom::
	.string "…but there's no room for it in\n"
	.string "your party or BOXES.\p"
	.string "It'll wait for you at the\n"
	.string "CERULEAN POKéMON CENTER.$"

HoennSeek_Text_CharmanderTrainerIntro::
	.string "DAMIAN: So you came.\p"
	.string "That CHARMANDER waited for me.\n"
	.string "It'll wait for me again.\p"
	.string "Show me what kind of TRAINER\n"
	.string "it chose over me!$"

HoennSeek_Text_CharmanderTrainerDefeat::
	.string "…It never gave up on me.\n"
	.string "I'm the one who gave up.$"

HoennSeek_Text_CharmanderTrainerAfter::
	.string "It waited in the rain for me,\n"
	.string "and I never even came back.\p"
	.string "It picked the right TRAINER.\n"
	.string "Take good care of it.$"

HoennSeek_Text_CharmanderRunsToYou::
	.string "The CHARMANDER came running out\n"
	.string "of the POKéMON CENTER!\p"
	.string "It hopped into {PLAYER}'s arms.\n"
	.string "It chose you!$"

@ ---- Squirtle: the Squirtle Squad (part 17, reworked in 2.3) ----------------
@ Aidan, Dec 10: the fire scene is gone. By day four SQUIRTLE play south of
@ Route 6's pond; the leader wears sunglasses (OBJ_EVENT_GFX_SQUAD_LEADER). A pile
@ of leaves at (39,26) hides their pit: walk up the path beside them (trigger
@ tiles, VAR_TEMP_1) and they wave you onto it, and you drop into their hideout
@ (Route6_Hideout_hoenn). From then on the pit is an open hole (MB_MT_PYRE_HOLE,
@ warp 6), drawn by ON_LOAD. The second time you fall in, one of the SQUIRTLE is
@ sick. VERMILION's NURSE JOY needs BELLOSSOM petals for its medicine, and the
@ lady with the BELLOSSOM (House 2) gives them even though the squad soaks her
@ flowers. Healed, the squad climbs out to find the townspeople waiting; they
@ promise to stop pranking VERMILION, the lady gives them seeds, the pit becomes
@ a flower garden (rows 25-26, x 29-39) and the SQUIRTLE you healed joins you (Lv 5,
@ MYSTIC WATER). Afterwards the other three tend the garden by day. Each of them
@ reacts in its own way to a SQUIRTLE, WARTORTLE or BLASTOISE following you
@ (specialvar HoennSquadFollowerKind).
@ VAR_HOENN_SQUIRTLE_STATE: HOENN_SQUAD_* in include/constants/hoenn_events.h.
@ Blocks: include/constants/hoenn_squad_tiles.h (tools/hoenn/gen_hoenn_squad_tiles.py).

@ Saves from before 2.3 have state 3 once the leader joined: the flag decides.
HoennSeek_EventScript_SquadNormalizeState:
	goto_if_unset FLAG_HOENN_SQUIRTLE_DONE, HoennSeek_EventScript_KantoStarterReturn
	setvar VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_DONE
	return

HoennSeek_EventScript_Route6OnTransition::
	call HoennSeek_EventScript_SquadNormalizeState
	setflag FLAG_HOENN_HIDE_SQUAD_ROUTE6
	setflag FLAG_HOENN_HIDE_SQUAD_LEADER
	setflag FLAG_HOENN_HIDE_SQUAD_SICK
	setflag FLAG_HOENN_HIDE_SQUAD_TOWNSFOLK
	setflag FLAG_HOENN_HIDE_SQUAD_JENNY
	goto_if_eq VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_HEALED, HoennSeek_EventScript_Route6Homecoming
	gettimeofday
	goto_if_gt VAR_0x8000, HOENN_TIME_DAY, HoennSeek_EventScript_Route6Bedtime
	switch VAR_HOENN_SQUIRTLE_STATE
	case HOENN_SQUAD_NOT_MET, HoennSeek_EventScript_Route6ShowPranksters
	case HOENN_SQUAD_MET, HoennSeek_EventScript_Route6ShowAll
	case HOENN_SQUAD_PROMISED, HoennSeek_EventScript_Route6ShowGardenWaiting
	case HOENN_SQUAD_DONE, HoennSeek_EventScript_Route6ShowGarden
	@ Sick or carrying its medicine: they're all down in the hideout.
	return
HoennSeek_EventScript_Route6ShowPranksters:
	setvar VAR_TEMP_1, 1
HoennSeek_EventScript_Route6ShowAll:
	clearflag FLAG_HOENN_HIDE_SQUAD_ROUTE6
	clearflag FLAG_HOENN_HIDE_SQUAD_LEADER
	clearflag FLAG_HOENN_HIDE_SQUAD_SICK
	return
HoennSeek_EventScript_Route6ShowGardenWaiting:
	clearflag FLAG_HOENN_HIDE_SQUAD_SICK
	setobjectxyperm LOCALID_HOENN_SQUAD_3, 35, 25
HoennSeek_EventScript_Route6ShowGarden:
	clearflag FLAG_HOENN_HIDE_SQUAD_ROUTE6
	clearflag FLAG_HOENN_HIDE_SQUAD_LEADER
	return

@ Evening and night (Aidan, Dec 11): once the garden is theirs, the squad
@ sleeps in a huddle in the flowers. Before that they're off in the hideout.
@ The healed one waiting for you (PROMISED) sleeps with them and still wakes
@ up to join you.
HoennSeek_EventScript_Route6Bedtime:
	goto_if_lt VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_PROMISED, HoennSeek_EventScript_KantoStarterReturn
	clearflag FLAG_HOENN_HIDE_SQUAD_ROUTE6
	clearflag FLAG_HOENN_HIDE_SQUAD_LEADER
	setobjectxyperm LOCALID_HOENN_SQUAD_LEADER, 34, 25
	setobjectxyperm LOCALID_HOENN_SQUAD_1, 33, 26
	setobjectxyperm LOCALID_HOENN_SQUAD_2, 35, 26
	setobjectmovementtype LOCALID_HOENN_SQUAD_LEADER, MOVEMENT_TYPE_FACE_DOWN
	setobjectmovementtype LOCALID_HOENN_SQUAD_1, MOVEMENT_TYPE_FACE_RIGHT
	setobjectmovementtype LOCALID_HOENN_SQUAD_2, MOVEMENT_TYPE_FACE_LEFT
	goto_if_ne VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_PROMISED, HoennSeek_EventScript_KantoStarterReturn
	clearflag FLAG_HOENN_HIDE_SQUAD_SICK
	setobjectxyperm LOCALID_HOENN_SQUAD_3, 36, 25
	setobjectmovementtype LOCALID_HOENN_SQUAD_3, MOVEMENT_TYPE_FACE_LEFT
	return

@ VAR_RESULT TRUE while the squad is asleep in the garden (the talk scripts
@ don't turn a sleeper to face you).
HoennSeek_EventScript_SquadAsleep:
	setvar VAR_RESULT, FALSE
	goto_if_lt VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_PROMISED, HoennSeek_EventScript_KantoStarterReturn
	gettimeofday
	goto_if_le VAR_0x8000, HOENN_TIME_DAY, HoennSeek_EventScript_KantoStarterReturn
	setvar VAR_RESULT, TRUE
	return

HoennSeek_EventScript_Route6LeaderAsleep:
	msgbox HoennSeek_Text_SquadSnoreSound, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_SquadLeaderAsleep, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadTalkEnd
HoennSeek_EventScript_Route6Squad1Asleep:
	msgbox HoennSeek_Text_SquadBubbleSound, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_Squad1Asleep, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadTalkEnd
HoennSeek_EventScript_Route6Squad2Asleep:
	msgbox HoennSeek_Text_SquadGiggleSound, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_Squad2Asleep, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadTalkEnd

@ Just healed (any hour): the squad climbs out with you, and the people of
@ VERMILION who helped are waiting on the path (ON_FRAME plays the scene).
@ OFFICER JENNY comes too while the SQUIRTLE case is hers (KANTO's first case:
@ tracker 1-3).
HoennSeek_EventScript_Route6Homecoming:
	clearflag FLAG_HOENN_HIDE_SQUAD_ROUTE6
	clearflag FLAG_HOENN_HIDE_SQUAD_LEADER
	clearflag FLAG_HOENN_HIDE_SQUAD_SICK
	clearflag FLAG_HOENN_HIDE_SQUAD_TOWNSFOLK
	setobjectxyperm LOCALID_HOENN_SQUAD_LEADER, 36, 25
	setobjectxyperm LOCALID_HOENN_SQUAD_1, 35, 26
	setobjectxyperm LOCALID_HOENN_SQUAD_2, 36, 26
	setobjectxyperm LOCALID_HOENN_SQUAD_3, 37, 25
	setobjectmovementtype LOCALID_HOENN_SQUAD_LEADER, MOVEMENT_TYPE_FACE_RIGHT
	setobjectmovementtype LOCALID_HOENN_SQUAD_1, MOVEMENT_TYPE_FACE_RIGHT
	setobjectmovementtype LOCALID_HOENN_SQUAD_2, MOVEMENT_TYPE_FACE_RIGHT
	setobjectmovementtype LOCALID_HOENN_SQUAD_3, MOVEMENT_TYPE_FACE_RIGHT
	goto_if_lt VAR_HOENN_JENNY_KANTO, 1, HoennSeek_EventScript_KantoStarterReturn
	goto_if_gt VAR_HOENN_JENNY_KANTO, 3, HoennSeek_EventScript_KantoStarterReturn
	clearflag FLAG_HOENN_HIDE_SQUAD_JENNY
	return

@ The pit: a pile of leaves until you've fallen in, then an open hole, then
@ the squad's flower garden.
HoennSeek_EventScript_Route6OnLoad::
	goto_if_set FLAG_HOENN_SQUIRTLE_DONE, HoennSeek_EventScript_Route6DrawGarden
	goto_if_ge VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_PROMISED, HoennSeek_EventScript_Route6DrawGarden
	goto_if_ge VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_MET, HoennSeek_EventScript_Route6DrawHole
	setmetatile 39, 26, METATILE_HOENN_SQUAD_LEAVES, FALSE
	end
HoennSeek_EventScript_Route6DrawHole:
	setmetatile 39, 26, METATILE_HOENN_SQUAD_HOLE, FALSE
	end
HoennSeek_EventScript_Route6DrawGarden:
	call HoennSeek_EventScript_SquadDrawGarden
	end

@ The whole grass strip between the pond and the tall grass (x 29-39, rows
@ 25-26) becomes Route 6's own blue flowers (Kanto_General metatile 0x004,
@ the ones by the north gate), walkable like every Kanto flower.
HoennSeek_EventScript_SquadDrawGarden:
	setmetatile 29, 25, METATILE_HOENN_SQUAD_FLOWERS, FALSE
	setmetatile 30, 25, METATILE_HOENN_SQUAD_FLOWERS, FALSE
	setmetatile 31, 25, METATILE_HOENN_SQUAD_FLOWERS, FALSE
	setmetatile 32, 25, METATILE_HOENN_SQUAD_FLOWERS, FALSE
	setmetatile 33, 25, METATILE_HOENN_SQUAD_FLOWERS, FALSE
	setmetatile 34, 25, METATILE_HOENN_SQUAD_FLOWERS, FALSE
	setmetatile 35, 25, METATILE_HOENN_SQUAD_FLOWERS, FALSE
	setmetatile 36, 25, METATILE_HOENN_SQUAD_FLOWERS, FALSE
	setmetatile 37, 25, METATILE_HOENN_SQUAD_FLOWERS, FALSE
	setmetatile 38, 25, METATILE_HOENN_SQUAD_FLOWERS, FALSE
	setmetatile 39, 25, METATILE_HOENN_SQUAD_FLOWERS, FALSE
	setmetatile 29, 26, METATILE_HOENN_SQUAD_FLOWERS, FALSE
	setmetatile 30, 26, METATILE_HOENN_SQUAD_FLOWERS, FALSE
	setmetatile 31, 26, METATILE_HOENN_SQUAD_FLOWERS, FALSE
	setmetatile 32, 26, METATILE_HOENN_SQUAD_FLOWERS, FALSE
	setmetatile 33, 26, METATILE_HOENN_SQUAD_FLOWERS, FALSE
	setmetatile 34, 26, METATILE_HOENN_SQUAD_FLOWERS, FALSE
	setmetatile 35, 26, METATILE_HOENN_SQUAD_FLOWERS, FALSE
	setmetatile 36, 26, METATILE_HOENN_SQUAD_FLOWERS, FALSE
	setmetatile 37, 26, METATILE_HOENN_SQUAD_FLOWERS, FALSE
	setmetatile 38, 26, METATILE_HOENN_SQUAD_FLOWERS, FALSE
	setmetatile 39, 26, METATILE_HOENN_SQUAD_FLOWERS, FALSE
	return

HoennSeek_Route6OnFrame::
	map_script_2 VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_HEALED, HoennSeek_EventScript_SquadHomecomingScene
	.2byte 0

@ Trigger tiles on the path east of the pond (x 40-41, rows 25-27) and the
@ leaves themselves (39,26): the squad waves you onto the leaves.
HoennSeek_EventScript_Route6Pitfall::
	lockall
	setvar VAR_TEMP_1, 0
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_eq VAR_0x8004, 39, HoennSeek_EventScript_SquadLeavesGiveWay
	playse SE_PIN
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	playmoncry SPECIES_SQUIRTLE, CRY_MODE_NORMAL
	applymovement LOCALID_HOENN_SQUAD_LEADER, HoennSeek_Movement_SquadHopRight
	waitmovement 0
	waitmoncry
	msgbox HoennSeek_Text_SquadByThePond, MSGBOX_DEFAULT
	closemessage
HoennSeek_EventScript_SquadWalkY:
	goto_if_eq VAR_0x8005, 26, HoennSeek_EventScript_SquadWalkX
	goto_if_lt VAR_0x8005, 26, HoennSeek_EventScript_SquadWalkDown
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkUp1
	waitmovement 0
	subvar VAR_0x8005, 1
	goto HoennSeek_EventScript_SquadWalkY
HoennSeek_EventScript_SquadWalkDown:
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown1
	waitmovement 0
	addvar VAR_0x8005, 1
	goto HoennSeek_EventScript_SquadWalkY
HoennSeek_EventScript_SquadWalkX:
	goto_if_le VAR_0x8004, 39, HoennSeek_EventScript_SquadLeavesGiveWay
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkLeft1
	waitmovement 0
	subvar VAR_0x8004, 1
	goto HoennSeek_EventScript_SquadWalkX
HoennSeek_EventScript_SquadLeavesGiveWay:
	msgbox HoennSeek_Text_SquadPitfall, MSGBOX_DEFAULT
	closemessage
	setmetatile 39, 26, METATILE_HOENN_SQUAD_HOLE, FALSE
	special DrawWholeMapView
	setvar VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_FALLING
	applymovement OBJ_EVENT_ID_PLAYER, HoennSeek_Movement_SquadInvisible
	waitmovement 0
	playse SE_FALL
	delay 60
	setwarp MAP_ROUTE6_HIDEOUT_HOENN, 8, 10
	special DoFallWarp
	waitstate
	end

@ ---- Talking to them on Route 6 ----
@ Each one reacts in its own way when a SQUIRTLE, WARTORTLE or BLASTOISE is
@ following you; otherwise it says its line for the current state.
@ HoennSeek_EventScript_SquadReact: VAR_0x8008 = which one (0 leader, 1-3),
@ answers VAR_RESULT TRUE if it reacted (and the talk is over).
HoennSeek_EventScript_SquadReact:
	specialvar VAR_RESULT, HoennSquadFollowerKind
	goto_if_eq VAR_RESULT, HOENN_SQUAD_FOLLOWER_NONE, HoennSeek_EventScript_SquadNoReaction
	copyvar VAR_0x8009, VAR_RESULT
	playmoncry SPECIES_SQUIRTLE, CRY_MODE_NORMAL
	switch VAR_0x8008
	case 0, HoennSeek_EventScript_SquadReactLeader
	case 1, HoennSeek_EventScript_SquadReact1
	case 2, HoennSeek_EventScript_SquadReact2
	goto HoennSeek_EventScript_SquadReact3
HoennSeek_EventScript_SquadReactLeader:
	msgbox HoennSeek_Text_SquadLeaderSound, MSGBOX_DEFAULT
	switch VAR_0x8009
	case HOENN_SQUAD_FOLLOWER_SQUIRTLE, HoennSeek_EventScript_SquadReactLeaderSquirtle
	case HOENN_SQUAD_FOLLOWER_WARTORTLE, HoennSeek_EventScript_SquadReactLeaderWartortle
	case HOENN_SQUAD_FOLLOWER_BLASTOISE, HoennSeek_EventScript_SquadReactLeaderBlastoise
	msgbox HoennSeek_Text_SquadReactLeaderOurs, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadReacted
HoennSeek_EventScript_SquadReactLeaderSquirtle:
	msgbox HoennSeek_Text_SquadReactLeaderSquirtle, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadReacted
HoennSeek_EventScript_SquadReactLeaderWartortle:
	msgbox HoennSeek_Text_SquadReactLeaderWartortle, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadReacted
HoennSeek_EventScript_SquadReactLeaderBlastoise:
	msgbox HoennSeek_Text_SquadReactLeaderBlastoise, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadReacted
HoennSeek_EventScript_SquadReact1:
	msgbox HoennSeek_Text_SquadSound1, MSGBOX_DEFAULT
	switch VAR_0x8009
	case HOENN_SQUAD_FOLLOWER_SQUIRTLE, HoennSeek_EventScript_SquadReact1Squirtle
	case HOENN_SQUAD_FOLLOWER_WARTORTLE, HoennSeek_EventScript_SquadReact1Wartortle
	case HOENN_SQUAD_FOLLOWER_BLASTOISE, HoennSeek_EventScript_SquadReact1Blastoise
	msgbox HoennSeek_Text_SquadReact1Ours, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadReacted
HoennSeek_EventScript_SquadReact1Squirtle:
	msgbox HoennSeek_Text_SquadReact1Squirtle, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadReacted
HoennSeek_EventScript_SquadReact1Wartortle:
	msgbox HoennSeek_Text_SquadReact1Wartortle, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadReacted
HoennSeek_EventScript_SquadReact1Blastoise:
	msgbox HoennSeek_Text_SquadReact1Blastoise, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadReacted
HoennSeek_EventScript_SquadReact2:
	msgbox HoennSeek_Text_SquadSound2, MSGBOX_DEFAULT
	switch VAR_0x8009
	case HOENN_SQUAD_FOLLOWER_SQUIRTLE, HoennSeek_EventScript_SquadReact2Squirtle
	case HOENN_SQUAD_FOLLOWER_WARTORTLE, HoennSeek_EventScript_SquadReact2Wartortle
	case HOENN_SQUAD_FOLLOWER_BLASTOISE, HoennSeek_EventScript_SquadReact2Blastoise
	msgbox HoennSeek_Text_SquadReact2Ours, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadReacted
HoennSeek_EventScript_SquadReact2Squirtle:
	msgbox HoennSeek_Text_SquadReact2Squirtle, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadReacted
HoennSeek_EventScript_SquadReact2Wartortle:
	msgbox HoennSeek_Text_SquadReact2Wartortle, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadReacted
HoennSeek_EventScript_SquadReact2Blastoise:
	msgbox HoennSeek_Text_SquadReact2Blastoise, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadReacted
@ The one that gets sick is shy: it hides from bigger relatives. (It's never
@ "ours" here: once it joins you it's gone from the garden.)
HoennSeek_EventScript_SquadReact3:
	msgbox HoennSeek_Text_SquadSound3, MSGBOX_DEFAULT
	switch VAR_0x8009
	case HOENN_SQUAD_FOLLOWER_WARTORTLE, HoennSeek_EventScript_SquadReact3Wartortle
	case HOENN_SQUAD_FOLLOWER_BLASTOISE, HoennSeek_EventScript_SquadReact3Blastoise
	msgbox HoennSeek_Text_SquadReact3Squirtle, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadReacted
HoennSeek_EventScript_SquadReact3Wartortle:
	msgbox HoennSeek_Text_SquadReact3Wartortle, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadReacted
HoennSeek_EventScript_SquadReact3Blastoise:
	msgbox HoennSeek_Text_SquadReact3Blastoise, MSGBOX_DEFAULT
HoennSeek_EventScript_SquadReacted:
	waitmoncry
	setvar VAR_RESULT, TRUE
	return
HoennSeek_EventScript_SquadNoReaction:
	setvar VAR_RESULT, FALSE
	return

HoennSeek_EventScript_Route6Leader::
	lock
	call HoennSeek_EventScript_SquadAsleep
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_Route6LeaderAsleep
	faceplayer
	setvar VAR_0x8008, 0
	call HoennSeek_EventScript_SquadReact
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_SquadTalkEnd
	playmoncry SPECIES_SQUIRTLE, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_SquadLeaderSound, MSGBOX_DEFAULT
	goto_if_ge VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_PROMISED, HoennSeek_EventScript_Route6LeaderGarden
	goto_if_eq VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_MET, HoennSeek_EventScript_Route6LeaderMet
	msgbox HoennSeek_Text_SquadLeaderWaves, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadTalkEnd
HoennSeek_EventScript_Route6LeaderMet:
	msgbox HoennSeek_Text_SquadLeaderMet, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadTalkEnd
HoennSeek_EventScript_Route6LeaderGarden:
	msgbox HoennSeek_Text_SquadLeaderGarden, MSGBOX_DEFAULT
HoennSeek_EventScript_SquadTalkEnd:
	waitmoncry
	release
	end

HoennSeek_EventScript_Route6Squad1::
	lock
	call HoennSeek_EventScript_SquadAsleep
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_Route6Squad1Asleep
	faceplayer
	setvar VAR_0x8008, 1
	call HoennSeek_EventScript_SquadReact
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_SquadTalkEnd
	playmoncry SPECIES_SQUIRTLE, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_SquadSound1, MSGBOX_DEFAULT
	goto_if_ge VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_PROMISED, HoennSeek_EventScript_Route6Squad1Garden
	goto_if_eq VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_MET, HoennSeek_EventScript_Route6Squad1Met
	msgbox HoennSeek_Text_Squad1Pranking, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadTalkEnd
HoennSeek_EventScript_Route6Squad1Met:
	msgbox HoennSeek_Text_Squad1Met, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadTalkEnd
HoennSeek_EventScript_Route6Squad1Garden:
	msgbox HoennSeek_Text_Squad1Garden, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadTalkEnd

HoennSeek_EventScript_Route6Squad2::
	lock
	call HoennSeek_EventScript_SquadAsleep
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_Route6Squad2Asleep
	faceplayer
	setvar VAR_0x8008, 2
	call HoennSeek_EventScript_SquadReact
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_SquadTalkEnd
	playmoncry SPECIES_SQUIRTLE, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_SquadSound2, MSGBOX_DEFAULT
	goto_if_ge VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_PROMISED, HoennSeek_EventScript_Route6Squad2Garden
	goto_if_eq VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_MET, HoennSeek_EventScript_Route6Squad2Met
	msgbox HoennSeek_Text_Squad2Pranking, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadTalkEnd
HoennSeek_EventScript_Route6Squad2Met:
	msgbox HoennSeek_Text_Squad2Met, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadTalkEnd
HoennSeek_EventScript_Route6Squad2Garden:
	msgbox HoennSeek_Text_Squad2Garden, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadTalkEnd

@ The one that gets sick. In the garden (PROMISED) it's waiting to join you.
HoennSeek_EventScript_Route6Squad3::
	lock
	faceplayer
	goto_if_eq VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_PROMISED, HoennSeek_EventScript_SquadJoinAgain
	setvar VAR_0x8008, 3
	call HoennSeek_EventScript_SquadReact
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_SquadTalkEnd
	playmoncry SPECIES_SQUIRTLE, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_SquadSound3, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_Squad3Sneezy, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadTalkEnd

HoennSeek_EventScript_SquadJoinAgain:
	playmoncry SPECIES_SQUIRTLE, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_SquadSound3, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_SquadStillWaiting, MSGBOX_DEFAULT
	waitmoncry
	call HoennSeek_EventScript_SquadGiveHealed
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, HoennSeek_EventScript_SquadTalkEndNoCry
	removeobject LOCALID_HOENN_SQUAD_3
	msgbox HoennSeek_Text_SquadSeeOff, MSGBOX_DEFAULT
HoennSeek_EventScript_SquadTalkEndNoCry:
	release
	end

@ Gives the healed SQUIRTLE: VAR_RESULT is MON_CANT_GIVE if your party and
@ boxes are full (state PROMISED then: it waits in the garden).
HoennSeek_EventScript_SquadGiveHealed:
	bufferspeciesname STR_VAR_1, SPECIES_SQUIRTLE
	givemon SPECIES_SQUIRTLE, 5, ITEM_MYSTIC_WATER
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, HoennSeek_EventScript_SquadNoRoom
	setflag FLAG_HOENN_SQUIRTLE_DONE
	setvar VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_DONE
	setflag FLAG_HOENN_HIDE_SQUAD_SICK
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_SQUIRTLE
	call Common_EventScript_GiftMon
	setvar VAR_RESULT, 0
	return
HoennSeek_EventScript_SquadNoRoom:
	setvar VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_PROMISED
	msgbox HoennSeek_Text_SquadNoRoom, MSGBOX_DEFAULT
	setvar VAR_RESULT, MON_CANT_GIVE
	return

@ The people of VERMILION, if you somehow talk to them before they leave.
HoennSeek_EventScript_Route6Townsfolk::
	msgbox HoennSeek_Text_SquadTownsfolk, MSGBOX_NPC
	end

@ ---- The hideout ----
@ State 1: the first visit (map.json places). State 2 (you fell in again): the
@ others crowd round the sick one. States 3-4: the leader stays by its side.
HoennSeek_EventScript_HideoutOnTransition::
	call HoennSeek_EventScript_SquadNormalizeState
	goto_if_lt VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_MET, HoennSeek_EventScript_KantoStarterReturn
	setobjectxyperm LOCALID_HOENN_HIDEOUT_SQUAD_1, 11, 10
	setobjectxyperm LOCALID_HOENN_HIDEOUT_SQUAD_2, 11, 12
	setobjectmovementtype LOCALID_HOENN_HIDEOUT_SQUAD_1, MOVEMENT_TYPE_FACE_LEFT
	setobjectmovementtype LOCALID_HOENN_HIDEOUT_SQUAD_2, MOVEMENT_TYPE_FACE_LEFT
	setobjectmovementtype LOCALID_HOENN_HIDEOUT_SQUAD_3, MOVEMENT_TYPE_FACE_DOWN
	goto_if_lt VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_SICK, HoennSeek_EventScript_KantoStarterReturn
	setobjectxyperm LOCALID_HOENN_HIDEOUT_LEADER, 9, 9
	return

HoennSeek_HideoutOnFrame::
	map_script_2 VAR_TEMP_1, 0, HoennSeek_EventScript_HideoutArrive
	.2byte 0

HoennSeek_EventScript_HideoutArrive::
	setvar VAR_TEMP_1, 1
	goto_if_eq VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_FALLING, HoennSeek_EventScript_HideoutScene
	goto_if_eq VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_MET, HoennSeek_EventScript_HideoutSickScene
	end

@ The first fall: they laugh, the leader sizes you up. The shy one sneezes.
HoennSeek_EventScript_HideoutScene::
	lockall
	setvar VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_MET
	playmoncry SPECIES_SQUIRTLE, CRY_MODE_NORMAL
	applymovement LOCALID_HOENN_HIDEOUT_SQUAD_2, HoennSeek_Movement_SquadHopRight
	applymovement LOCALID_HOENN_HIDEOUT_SQUAD_1, HoennSeek_Movement_SquadHopLeft
	waitmovement 0
	waitmoncry
	msgbox HoennSeek_Text_HideoutLaugh, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_HIDEOUT_LEADER, HoennSeek_Movement_HideoutLeaderIn
	waitmovement 0
	msgbox HoennSeek_Text_HideoutLeader, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_HIDEOUT_LEADER, HoennSeek_Movement_HideoutLeaderOut
	waitmovement 0
	playmoncry SPECIES_SQUIRTLE, CRY_MODE_WEAK
	applymovement LOCALID_HOENN_HIDEOUT_SQUAD_3, HoennSeek_Movement_SquadHopUp
	waitmovement 0
	waitmoncry
	msgbox HoennSeek_Text_HideoutSneezeSound, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_HideoutSneeze, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_HideoutLadder, MSGBOX_DEFAULT
	releaseall
	end

@ The second fall: nobody laughs. The leader blocks your way, then steps aside
@ and lets you see the sick one.
HoennSeek_EventScript_HideoutSickScene::
	lockall
	msgbox HoennSeek_Text_HideoutQuiet, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_HIDEOUT_LEADER, HoennSeek_Movement_HideoutLeaderBlock
	waitmovement 0
	msgbox HoennSeek_Text_HideoutLeaderBlocks, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_SQUIRTLE, CRY_MODE_WEAK
	waitmoncry
	msgbox HoennSeek_Text_HideoutCoughSound, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_HideoutCough, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_HIDEOUT_LEADER, Common_Movement_FaceDown
	waitmovement 0
	delay 30
	applymovement LOCALID_HOENN_HIDEOUT_LEADER, HoennSeek_Movement_HideoutLeaderAside
	waitmovement 0
	msgbox HoennSeek_Text_HideoutSick, MSGBOX_DEFAULT
	setvar VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_SICK
	releaseall
	end

HoennSeek_EventScript_HideoutLeader::
	lock
	setvar VAR_0x8008, 0
	call HoennSeek_EventScript_SquadReact
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_SquadTalkEnd
	playmoncry SPECIES_SQUIRTLE, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_SquadLeaderSound, MSGBOX_DEFAULT
	goto_if_eq VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_SICK, HoennSeek_EventScript_HideoutLeaderSick
	goto_if_eq VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_MEDICINE, HoennSeek_EventScript_HideoutLeaderMedicine
	msgbox HoennSeek_Text_HideoutLeaderTalk, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadTalkEnd
HoennSeek_EventScript_HideoutLeaderSick:
	msgbox HoennSeek_Text_HideoutLeaderSick, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadTalkEnd
HoennSeek_EventScript_HideoutLeaderMedicine:
	msgbox HoennSeek_Text_HideoutLeaderMedicine, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadTalkEnd

HoennSeek_EventScript_HideoutSquad1::
	lock
	faceplayer
	setvar VAR_0x8008, 1
	call HoennSeek_EventScript_SquadReact
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_SquadTalkEnd
	playmoncry SPECIES_SQUIRTLE, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_SquadSound1, MSGBOX_DEFAULT
	goto_if_ge VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_SICK, HoennSeek_EventScript_HideoutSquadWorried
	msgbox HoennSeek_Text_HideoutSquad1Talk, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadTalkEnd

HoennSeek_EventScript_HideoutSquad2::
	lock
	faceplayer
	setvar VAR_0x8008, 2
	call HoennSeek_EventScript_SquadReact
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_SquadTalkEnd
	playmoncry SPECIES_SQUIRTLE, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_SquadSound2, MSGBOX_DEFAULT
	goto_if_ge VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_SICK, HoennSeek_EventScript_HideoutSquadWorried
	msgbox HoennSeek_Text_HideoutSquad2Talk, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadTalkEnd
HoennSeek_EventScript_HideoutSquadWorried:
	msgbox HoennSeek_Text_HideoutSquadWorried, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadTalkEnd

@ The sick one: shy before, too sick to move at state 3, and at state 4 you can
@ give it the medicine. Healed, the squad takes you up the ladder (state HEALED;
@ Route 6's frame script plays the rest).
HoennSeek_EventScript_HideoutSick::
	lock
	faceplayer
	goto_if_eq VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_SICK, HoennSeek_EventScript_HideoutSickNoMedicine
	goto_if_eq VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_MEDICINE, HoennSeek_EventScript_HideoutGiveMedicine
	setvar VAR_0x8008, 3
	call HoennSeek_EventScript_SquadReact
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_SquadTalkEnd
	playmoncry SPECIES_SQUIRTLE, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_SquadSound3, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_Squad3Sneezy, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadTalkEnd
HoennSeek_EventScript_HideoutSickNoMedicine:
	playmoncry SPECIES_SQUIRTLE, CRY_MODE_WEAK
	msgbox HoennSeek_Text_HideoutSickSound, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_HideoutSickTalk, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SquadTalkEnd
HoennSeek_EventScript_HideoutGiveMedicine:
	playmoncry SPECIES_SQUIRTLE, CRY_MODE_WEAK
	msgbox HoennSeek_Text_HideoutSickSound, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_HideoutGiveMedicine, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_HideoutMedicineLater
	closemessage
	lockall
	delay 30
	playmoncry SPECIES_SQUIRTLE, CRY_MODE_NORMAL
	applymovement LOCALID_HOENN_HIDEOUT_SQUAD_3, HoennSeek_Movement_SquadHopTwice
	waitmovement 0
	waitmoncry
	msgbox HoennSeek_Text_HideoutHealed, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_SQUIRTLE, CRY_MODE_NORMAL
	applymovement LOCALID_HOENN_HIDEOUT_LEADER, HoennSeek_Movement_SquadHopTwice
	applymovement LOCALID_HOENN_HIDEOUT_SQUAD_1, HoennSeek_Movement_SquadHopTwice
	applymovement LOCALID_HOENN_HIDEOUT_SQUAD_2, HoennSeek_Movement_SquadHopTwice
	waitmovement 0
	waitmoncry
	msgbox HoennSeek_Text_HideoutCheer, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_HIDEOUT_LEADER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox HoennSeek_Text_HideoutLeaderLadder, MSGBOX_DEFAULT
	closemessage
	setvar VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_HEALED
	warp MAP_ROUTE6_HNS, 38, 25
	waitstate
	end
HoennSeek_EventScript_HideoutMedicineLater:
	release
	end

@ ---- The medicine: NURSE JOY and the BELLOSSOM lady in VERMILION ----
@ VERMILION's Pokémon Center nurse (map.json script swap). While the squad has a
@ sick one: first she asks for BELLOSSOM petals, then, with them, she makes the
@ medicine. Either way she then offers to heal your team as usual.
HoennSeek_EventScript_SquadNurse::
	goto_if_ne VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_SICK, HoennSeek_EventScript_SquadNurseUsual
	goto_if_set FLAG_HOENN_SQUIRTLE_DONE, HoennSeek_EventScript_SquadNurseUsual
	lock
	faceplayer
	goto_if_set FLAG_HOENN_SQUAD_PETALS, HoennSeek_EventScript_SquadNurseBrews
	goto_if_set FLAG_HOENN_SQUAD_NURSE_ASKED, HoennSeek_EventScript_SquadNurseRemind
	msgbox HoennSeek_Text_SquadNurseAsk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_SQUAD_NURSE_ASKED
	closemessage
	goto HoennSeek_EventScript_SquadNurseUsual
HoennSeek_EventScript_SquadNurseRemind:
	msgbox HoennSeek_Text_SquadNurseRemind, MSGBOX_DEFAULT
	closemessage
	goto HoennSeek_EventScript_SquadNurseUsual
HoennSeek_EventScript_SquadNurseBrews:
	msgbox HoennSeek_Text_SquadNurseBrews, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	playse SE_BOO
	delay 40
	fadescreenswapbuffers FADE_FROM_BLACK
	playfanfare MUS_OBTAIN_ITEM
	message HoennSeek_Text_SquadGotMedicine
	waitfanfare
	waitmessage
	waitbuttonpress
	setvar VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_MEDICINE
	msgbox HoennSeek_Text_SquadNurseGo, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_SquadNurseUsual:
	goto OldaleTown_PokemonCenter_1F_EventScript_Nurse

@ VERMILION House 2's lady (map.json script swap): the squad soaks her BELLOSSOM
@ every week, but once NURSE JOY needs petals she gives them anyway.
HoennSeek_EventScript_SquadPetalLady::
	goto_if_ne VAR_HOENN_SQUIRTLE_STATE, HOENN_SQUAD_SICK, VermilionCity_House2_EventScript_PokefanF
	goto_if_unset FLAG_HOENN_SQUAD_NURSE_ASKED, HoennSeek_EventScript_SquadLadyGrumbles
	goto_if_set FLAG_HOENN_SQUAD_PETALS, HoennSeek_EventScript_SquadLadyGiven
	lock
	faceplayer
	msgbox HoennSeek_Text_SquadLadyAsked, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_BELLOSSOM, CRY_MODE_NORMAL
	waitmoncry
	msgbox HoennSeek_Text_SquadLadyBellossom, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message HoennSeek_Text_SquadGotPetals
	waitfanfare
	waitmessage
	waitbuttonpress
	setflag FLAG_HOENN_SQUAD_PETALS
	msgbox HoennSeek_Text_SquadLadyGo, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_SquadLadyGrumbles:
	msgbox HoennSeek_Text_SquadLadyGrumbles, MSGBOX_NPC
	end
HoennSeek_EventScript_SquadLadyGiven:
	msgbox HoennSeek_Text_SquadLadyGo, MSGBOX_NPC
	end

@ ---- Healed: the promise and the garden (Route 6, ON_FRAME at HEALED) ----
HoennSeek_EventScript_SquadHomecomingScene::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox HoennSeek_Text_HomecomingArrive, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_SQUAD_NURSE, HoennSeek_Movement_SquadHopLeftOnce
	waitmovement 0
	setspeaker HoennSeek_Text_NameNurseJoy
	msgbox HoennSeek_Text_HomecomingNurse, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_SQUAD_LADY, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox HoennSeek_Text_HomecomingLady, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_BELLOSSOM, CRY_MODE_NORMAL
	applymovement LOCALID_HOENN_SQUAD_BELLOSSOM, HoennSeek_Movement_SquadHopTwice
	waitmovement 0
	waitmoncry
	msgbox HoennSeek_Text_HomecomingBellossom, MSGBOX_DEFAULT
	closemessage
	goto_if_set FLAG_HOENN_HIDE_SQUAD_JENNY, HoennSeek_EventScript_HomecomingPromise
	applymovement LOCALID_HOENN_SQUAD_JENNY, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	setspeaker HoennSeek_Text_NameJenny
	msgbox HoennSeek_Text_HomecomingJenny, MSGBOX_DEFAULT
	closemessage
HoennSeek_EventScript_HomecomingPromise:
	msgbox HoennSeek_Text_HomecomingLook, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_SQUAD_LEADER, HoennSeek_Movement_SquadBow
	waitmovement 0
	msgbox HoennSeek_Text_HomecomingBow, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_SQUIRTLE, CRY_MODE_NORMAL
	applymovement LOCALID_HOENN_SQUAD_LEADER, HoennSeek_Movement_SquadHopTwice
	applymovement LOCALID_HOENN_SQUAD_1, HoennSeek_Movement_SquadHopTwice
	applymovement LOCALID_HOENN_SQUAD_2, HoennSeek_Movement_SquadHopTwice
	applymovement LOCALID_HOENN_SQUAD_3, HoennSeek_Movement_SquadHopTwice
	waitmovement 0
	waitmoncry
	msgbox HoennSeek_Text_HomecomingPromise, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_SQUAD_LADY, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox HoennSeek_Text_HomecomingSeeds, MSGBOX_DEFAULT
	closemessage
	@ The pit and the grass around it become the squad's flower garden.
	fadescreenswapbuffers FADE_TO_BLACK
	call HoennSeek_EventScript_SquadDrawGarden
	special DrawWholeMapView
	setobjectxy LOCALID_HOENN_SQUAD_LEADER, 31, 26
	setobjectxy LOCALID_HOENN_SQUAD_1, 33, 25
	setobjectxy LOCALID_HOENN_SQUAD_2, 35, 25
	setobjectxy LOCALID_HOENN_SQUAD_3, 37, 25
	turnobject LOCALID_HOENN_SQUAD_LEADER, DIR_SOUTH
	turnobject LOCALID_HOENN_SQUAD_1, DIR_SOUTH
	turnobject LOCALID_HOENN_SQUAD_2, DIR_SOUTH
	turnobject LOCALID_HOENN_SQUAD_3, DIR_EAST
	playse SE_M_WATERFALL
	delay 60
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox HoennSeek_Text_HomecomingPlanted, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	playmoncry SPECIES_SQUIRTLE, CRY_MODE_NORMAL
	applymovement LOCALID_HOENN_SQUAD_3, HoennSeek_Movement_SquadHopTwiceRight
	waitmovement 0
	waitmoncry
	msgbox HoennSeek_Text_SquadSound3, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_HomecomingJoin, MSGBOX_DEFAULT
	call HoennSeek_EventScript_SquadGiveHealed
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, HoennSeek_EventScript_HomecomingTownLeaves
	removeobject LOCALID_HOENN_SQUAD_3
	msgbox HoennSeek_Text_SquadSeeOff, MSGBOX_DEFAULT
	closemessage
HoennSeek_EventScript_HomecomingTownLeaves:
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	goto_if_set FLAG_HOENN_HIDE_SQUAD_JENNY, HoennSeek_EventScript_HomecomingWalkOff
	setspeaker HoennSeek_Text_NameJenny
	msgbox HoennSeek_Text_HomecomingJennyBye, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_SQUAD_JENNY, HoennSeek_Movement_SquadTownWalkOff
HoennSeek_EventScript_HomecomingWalkOff:
	applymovement LOCALID_HOENN_SQUAD_NURSE, HoennSeek_Movement_SquadTownWalkOffLate
	applymovement LOCALID_HOENN_SQUAD_LADY, HoennSeek_Movement_SquadTownWalkOffLate
	applymovement LOCALID_HOENN_SQUAD_BELLOSSOM, HoennSeek_Movement_SquadTownWalkOffLate
	waitmovement 0
	removeobject LOCALID_HOENN_SQUAD_JENNY
	removeobject LOCALID_HOENN_SQUAD_NURSE
	removeobject LOCALID_HOENN_SQUAD_LADY
	removeobject LOCALID_HOENN_SQUAD_BELLOSSOM
	setflag FLAG_HOENN_HIDE_SQUAD_TOWNSFOLK
	setflag FLAG_HOENN_HIDE_SQUAD_JENNY
	releaseall
	end

@ ---- OFFICER JENNY's lines in VERMILION while the case is open ----
@ (HoennSeek_EventScript_JennyVermilion sends her REMIND state here.)
HoennSeek_EventScript_VermilionOfficer::
	callnative HoennSeek_JennyHalt @ 2.3 P11d: she may be walking her beat
	lock
	faceplayer
	call HoennSeek_EventScript_SquadNormalizeState
	switch VAR_HOENN_SQUIRTLE_STATE
	case HOENN_SQUAD_NOT_MET, HoennSeek_EventScript_OfficerPitfalls
	case HOENN_SQUAD_FALLING, HoennSeek_EventScript_OfficerPitfalls
	case HOENN_SQUAD_MET, HoennSeek_EventScript_OfficerMet
	case HOENN_SQUAD_SICK, HoennSeek_EventScript_OfficerSick
	case HOENN_SQUAD_MEDICINE, HoennSeek_EventScript_OfficerMedicine
	msgbox HoennSeek_Text_OfficerAfter, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_JennyPatrol @ 2.3 P11d
HoennSeek_EventScript_OfficerPitfalls:
	msgbox HoennSeek_Text_OfficerPitfalls, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_JennyPatrol @ 2.3 P11d
HoennSeek_EventScript_OfficerMet:
	msgbox HoennSeek_Text_OfficerMet, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_JennyPatrol @ 2.3 P11d
HoennSeek_EventScript_OfficerSick:
	msgbox HoennSeek_Text_OfficerSick, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_JennyPatrol @ 2.3 P11d
HoennSeek_EventScript_OfficerMedicine:
	msgbox HoennSeek_Text_OfficerMedicine, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_JennyPatrol @ 2.3 P11d

HoennSeek_Movement_SquadHopRight:
	jump_in_place_right
	jump_in_place_right
	step_end
HoennSeek_Movement_SquadHopLeft:
	jump_in_place_left
	jump_in_place_left
	step_end
HoennSeek_Movement_SquadHopLeftOnce:
	jump_in_place_left
	step_end
HoennSeek_Movement_SquadHopUp:
	jump_in_place_up
	step_end
HoennSeek_Movement_SquadHopTwice:
	jump_in_place_down
	jump_in_place_down
	step_end
HoennSeek_Movement_SquadHopTwiceRight:
	jump_in_place_right
	jump_in_place_right
	step_end
HoennSeek_Movement_SquadBow:
	face_down
	delay_16
	delay_16
	face_right
	step_end
HoennSeek_Movement_SquadInvisible:
	set_invisible
	step_end
HoennSeek_Movement_HideoutLeaderIn:
	walk_down
	walk_down
	walk_right
	walk_right
	face_right
	step_end
HoennSeek_Movement_HideoutLeaderOut:
	walk_left
	walk_left
	walk_up
	walk_up
	face_down
	step_end
@ From (5,8) to (9,10), between you (8,10) and the sick one (10,11).
HoennSeek_Movement_HideoutLeaderBlock:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	face_left
	step_end
HoennSeek_Movement_HideoutLeaderAside:
	walk_up
	face_down
	step_end
HoennSeek_Movement_SquadTownWalkOff:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end
HoennSeek_Movement_SquadTownWalkOffLate:
	delay_16
	delay_16
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

HoennSeek_Text_NameNurseJoy:
	.string "NURSE JOY$"

@ ---- Texts: Route 6 ----
HoennSeek_Text_SquadByThePond::
	.string "Four SQUIRTLE are playing by\n"
	.string "the pond.\p"
	.string "The one in front is\n"
	.string "wearing sunglasses!\p"
	.string "It's waving at you to come\n"
	.string "over to that pile of leaves…$"

HoennSeek_Text_SquadPitfall::
	.string "Crunch! The leaves give way!\n"
	.string "There was a pit under them!$"

HoennSeek_Text_SquadSnoreSound:
	.string "Zzz… zzz…$"

HoennSeek_Text_SquadLeaderAsleep:
	.string "The SQUIRTLE SQUAD's leader is fast\n"
	.string "asleep in the flowers, sunglasses\l"
	.string "and all.$"

HoennSeek_Text_SquadBubbleSound:
	.string "Puu… zzz… puu…$"

HoennSeek_Text_Squad1Asleep:
	.string "This SQUIRTLE is curled up in the\n"
	.string "flowers. It blows a little bubble\l"
	.string "with every snore.$"

HoennSeek_Text_SquadGiggleSound:
	.string "Zzz… hee hee… zzz…$"

HoennSeek_Text_Squad2Asleep:
	.string "This SQUIRTLE is giggling in its\n"
	.string "sleep. It must be dreaming\l"
	.string "up a prank.$"

HoennSeek_Text_SquadLeaderSound::
	.string "Squirtle!$"

HoennSeek_Text_SquadSound1::
	.string "Squirt squirt!$"

HoennSeek_Text_SquadSound2::
	.string "Squi-hihi!$"

HoennSeek_Text_SquadSound3::
	.string "Squirt…?$"

HoennSeek_Text_SquadLeaderWaves::
	.string "The SQUIRTLE in sunglasses keeps\n"
	.string "pointing at a pile of leaves.\p"
	.string "It's trying very hard to look\n"
	.string "like it isn't up to something.$"

HoennSeek_Text_SquadLeaderMet::
	.string "The SQUIRTLE in sunglasses nods\n"
	.string "toward the open pit.\p"
	.string "Its hideout's down there. It\n"
	.string "doesn't seem to mind visitors now.$"

HoennSeek_Text_SquadLeaderGarden::
	.string "The SQUIRTLE in sunglasses is\n"
	.string "keeping watch over the garden.\p"
	.string "It gives you a cool nod from\n"
	.string "behind its sunglasses.$"

HoennSeek_Text_Squad1Pranking::
	.string "The SQUIRTLE keeps glancing at\n"
	.string "the pile of leaves and giggling.$"

HoennSeek_Text_Squad1Met::
	.string "The SQUIRTLE is practicing WATER\n"
	.string "GUN on the pond's lily pads.$"

HoennSeek_Text_Squad1Garden::
	.string "The SQUIRTLE is watering the\n"
	.string "flowers with a gentle WATER GUN.\p"
	.string "It's very proud of the garden.$"

HoennSeek_Text_Squad2Pranking::
	.string "The SQUIRTLE is pretending to\n"
	.string "nap… but it's peeking at you!$"

HoennSeek_Text_Squad2Met::
	.string "The SQUIRTLE squirts water at\n"
	.string "your feet and rolls over laughing.$"

HoennSeek_Text_Squad2Garden::
	.string "The SQUIRTLE is supposed to be\n"
	.string "watering the flowers.\p"
	.string "It waters you instead, then\n"
	.string "rolls over laughing.$"

HoennSeek_Text_Squad3Sneezy::
	.string "The SQUIRTLE peeks out of its\n"
	.string "shell… and sneezes.\p"
	.string "It ducks back in, embarrassed.$"

HoennSeek_Text_SquadStillWaiting::
	.string "The SQUIRTLE you healed hops up\n"
	.string "to you. Is there room now?$"

HoennSeek_Text_SquadNoRoom::
	.string "There's no room for it in your\n"
	.string "party or your BOXES.\p"
	.string "The SQUIRTLE says it'll wait for\n"
	.string "you in the garden.$"

HoennSeek_Text_SquadSeeOff::
	.string "The SQUIRTLE SQUAD salutes\n"
	.string "their friend goodbye!$"

HoennSeek_Text_SquadTownsfolk::
	.string "Look at them! Who'd have thought\n"
	.string "those rascals had a garden in them?$"

@ Reactions to a SQUIRTLE, WARTORTLE or BLASTOISE following you. STR_VAR_1 is
@ its nickname.
HoennSeek_Text_SquadReactLeaderSquirtle::
	.string "The SQUIRTLE in sunglasses looks\n"
	.string "{STR_VAR_1} up and down…\p"
	.string "…then gives it a slow nod.\n"
	.string "One cool SQUIRTLE to another.$"

HoennSeek_Text_SquadReactLeaderWartortle::
	.string "The SQUIRTLE in sunglasses lowers\n"
	.string "them to stare at {STR_VAR_1}.\p"
	.string "Then it pushes them back up, as if\n"
	.string "it wasn't impressed at all.$"

HoennSeek_Text_SquadReactLeaderBlastoise::
	.string "The SQUIRTLE in sunglasses stands\n"
	.string "as tall as it can in front of\l"
	.string "{STR_VAR_1}.\p"
	.string "It isn't very tall.$"

HoennSeek_Text_SquadReactLeaderOurs::
	.string "The SQUIRTLE in sunglasses puts\n"
	.string "them on {STR_VAR_1} for a moment.\p"
	.string "Then it takes them back. It looks\n"
	.string "proud of its old squad mate.$"

HoennSeek_Text_SquadReact1Squirtle::
	.string "The SQUIRTLE and {STR_VAR_1} bump\n"
	.string "shells, then squirt water into\l"
	.string "the air together!$"

HoennSeek_Text_SquadReact1Wartortle::
	.string "The SQUIRTLE stares at\n"
	.string "{STR_VAR_1}'s fluffy tail.\p"
	.string "Then it looks at its own tail\n"
	.string "and sighs.$"

HoennSeek_Text_SquadReact1Blastoise::
	.string "The SQUIRTLE begs {STR_VAR_1} to\n"
	.string "show it its cannons.\p"
	.string "It's completely starstruck!$"

HoennSeek_Text_SquadReact1Ours::
	.string "The SQUIRTLE runs circles around\n"
	.string "{STR_VAR_1}, squirting happily.\p"
	.string "It hasn't forgotten its friend!$"

HoennSeek_Text_SquadReact2Squirtle::
	.string "The SQUIRTLE squirts {STR_VAR_1}\n"
	.string "right in the face!\p"
	.string "{STR_VAR_1} squirts it right back.\n"
	.string "They're both laughing.$"

HoennSeek_Text_SquadReact2Wartortle::
	.string "The SQUIRTLE tries to squirt\n"
	.string "{STR_VAR_1}…\p"
	.string "…but the WARTORTLE flicks the\n"
	.string "water away with its ears!$"

HoennSeek_Text_SquadReact2Blastoise::
	.string "The SQUIRTLE winds up a WATER\n"
	.string "GUN… then sees {STR_VAR_1}'s cannons.\p"
	.string "It pretends it was only yawning.$"

HoennSeek_Text_SquadReact2Ours::
	.string "The SQUIRTLE tugs {STR_VAR_1}'s\n"
	.string "tail and hides behind you.\p"
	.string "{STR_VAR_1} doesn't mind one bit.$"

HoennSeek_Text_SquadReact3Squirtle::
	.string "The shy SQUIRTLE peeks out at\n"
	.string "{STR_VAR_1}… and sneezes.\p"
	.string "{STR_VAR_1} says bless you.$"

HoennSeek_Text_SquadReact3Wartortle::
	.string "The shy SQUIRTLE pulls into its\n"
	.string "shell when it sees {STR_VAR_1}.\p"
	.string "The WARTORTLE taps on the shell\n"
	.string "gently until it peeks back out.$"

HoennSeek_Text_SquadReact3Blastoise::
	.string "The shy SQUIRTLE hides behind\n"
	.string "its friends.\p"
	.string "{STR_VAR_1} is just so BIG!$"

@ ---- Texts: the hideout ----
HoennSeek_Text_HideoutLaugh::
	.string "Squirt squirt squirt!\p"
	.string "The SQUIRTLE are rolling around\n"
	.string "laughing. You fell right into\l"
	.string "their hideout!$"

HoennSeek_Text_HideoutLeader::
	.string "The one in sunglasses steps\n"
	.string "forward. It must be the leader\l"
	.string "of this SQUIRTLE SQUAD.\p"
	.string "It looks you up and down…\n"
	.string "then turns its back on you.\p"
	.string "These SQUIRTLE don't seem to\n"
	.string "trust TRAINERS.$"

HoennSeek_Text_HideoutSneezeSound::
	.string "Achoo!$"

HoennSeek_Text_HideoutSneeze::
	.string "One of the SQUIRTLE sneezed.\n"
	.string "It looks a little pale…$"

HoennSeek_Text_HideoutLadder::
	.string "There's a ladder back up to\n"
	.string "ROUTE 6.$"

HoennSeek_Text_HideoutQuiet::
	.string "You fell into the hideout again!\p"
	.string "…But nobody's laughing\n"
	.string "this time.$"

HoennSeek_Text_HideoutLeaderBlocks::
	.string "The SQUIRTLE in sunglasses\n"
	.string "steps in front of you.\p"
	.string "It doesn't want you any closer.$"

HoennSeek_Text_HideoutCoughSound::
	.string "Kff… kff…$"

HoennSeek_Text_HideoutCough::
	.string "Behind the leader, a SQUIRTLE\n"
	.string "is coughing weakly.$"

HoennSeek_Text_HideoutSick::
	.string "The leader steps aside.\p"
	.string "The SQUIRTLE that sneezed is\n"
	.string "curled up in its shell, burning\l"
	.string "up with a fever!\p"
	.string "The others are trying to cool it\n"
	.string "with WATER GUN. It isn't helping.\p"
	.string "The leader looks at you.\n"
	.string "It won't ask for help…\p"
	.string "…but it isn't sending you\n"
	.string "away, either.\p"
	.string "Someone in VERMILION CITY might\n"
	.string "know what to do.$"

HoennSeek_Text_HideoutLeaderTalk::
	.string "The leader is ignoring you.\p"
	.string "Its sunglasses are scratched,\n"
	.string "like it's had them a long time.$"

HoennSeek_Text_HideoutLeaderSick::
	.string "The leader won't leave its\n"
	.string "friend's side.\p"
	.string "It's still wearing its\n"
	.string "sunglasses, but it looks worried.$"

HoennSeek_Text_HideoutLeaderMedicine::
	.string "The leader sees the medicine\n"
	.string "you're carrying.\p"
	.string "It nods toward its sick friend.$"

HoennSeek_Text_HideoutSquad1Talk::
	.string "The SQUIRTLE is practicing WATER\n"
	.string "GUN on the wall of the hideout.$"

HoennSeek_Text_HideoutSquad2Talk::
	.string "The SQUIRTLE is still giggling\n"
	.string "about how you fell in.$"

HoennSeek_Text_HideoutSquadWorried::
	.string "The SQUIRTLE keeps looking over\n"
	.string "at its sick friend. It's worried.$"

HoennSeek_Text_HideoutSickSound::
	.string "Squi… kff…$"

HoennSeek_Text_HideoutSickTalk::
	.string "The SQUIRTLE is shivering in its\n"
	.string "shell. It's too sick to move.$"

HoennSeek_Text_HideoutGiveMedicine::
	.string "The SQUIRTLE is shivering\n"
	.string "in its shell.\p"
	.string "Give it NURSE JOY's medicine?$"

HoennSeek_Text_HideoutHealed::
	.string "{PLAYER} gave the SQUIRTLE\n"
	.string "the medicine.\p"
	.string "…The SQUIRTLE's fever broke!\n"
	.string "It's back on its feet!$"

HoennSeek_Text_HideoutCheer::
	.string "The SQUIRTLE SQUAD is cheering!$"

HoennSeek_Text_HideoutLeaderLadder::
	.string "The SQUIRTLE in sunglasses looks\n"
	.string "at you for a long moment.\p"
	.string "Then it points up the ladder.\n"
	.string "The whole SQUAD heads up.$"

@ ---- Texts: VERMILION ----
HoennSeek_Text_SquadNurseAsk::
	.string "A sick SQUIRTLE with a fever?\n"
	.string "Under ROUTE 6?\p"
	.string "Oh dear. A fever like that needs\n"
	.string "proper medicine.\p"
	.string "I can make it, but I need fresh\n"
	.string "BELLOSSOM petals.\p"
	.string "There's a lady near the harbor\n"
	.string "with a BELLOSSOM. Ask her nicely!$"

HoennSeek_Text_SquadNurseRemind::
	.string "For the SQUIRTLE's medicine I need\n"
	.string "fresh BELLOSSOM petals.\p"
	.string "The lady near the harbor\n"
	.string "has a BELLOSSOM.$"

HoennSeek_Text_SquadNurseBrews::
	.string "Those are BELLOSSOM petals!\n"
	.string "Wonderful. Just a moment…$"

HoennSeek_Text_SquadGotMedicine::
	.string "{PLAYER} received\n"
	.string "the SQUIRTLE's medicine!$"

HoennSeek_Text_SquadNurseGo::
	.string "Take it straight to\n"
	.string "that SQUIRTLE.\p"
	.string "And tell those rascals the whole\n"
	.string "town is rooting for them!$"

HoennSeek_Text_SquadLadyGrumbles::
	.string "Those SQUIRTLE on ROUTE 6 soak\n"
	.string "my BELLOSSOM every single week!\p"
	.string "Its petals are its pride and joy,\n"
	.string "you know. Hmph!$"

HoennSeek_Text_SquadLadyAsked::
	.string "Petals? For one of those SQUIRTLE?\n"
	.string "The ones that soak my BELLOSSOM?\p"
	.string "Hmph…\p"
	.string "…A fever, you say?\n"
	.string "Well. That's different.$"

HoennSeek_Text_SquadLadyBellossom::
	.string "The BELLOSSOM shakes off a few\n"
	.string "of its petals for you.$"

HoennSeek_Text_SquadGotPetals::
	.string "{PLAYER} received\n"
	.string "BELLOSSOM petals!$"

HoennSeek_Text_SquadLadyGo::
	.string "Take those to NURSE JOY.\n"
	.string "Don't tell those rascals I helped.$"

@ ---- Texts: the promise ----
HoennSeek_Text_HomecomingArrive::
	.string "People from VERMILION are\n"
	.string "waiting on ROUTE 6!\p"
	.string "They came to see how the sick\n"
	.string "SQUIRTLE was doing.$"

HoennSeek_Text_HomecomingNurse::
	.string "Oh, thank goodness!\n"
	.string "Its fever's gone!\p"
	.string "The medicine was made from this\n"
	.string "lady's BELLOSSOM petals, you know.$"

HoennSeek_Text_HomecomingLady::
	.string "Hmph. You rascals soak my\n"
	.string "BELLOSSOM every single week…\p"
	.string "But I wasn't going to let a\n"
	.string "little one suffer.$"

HoennSeek_Text_HomecomingBellossom::
	.string "The BELLOSSOM does a happy\n"
	.string "little dance.$"

HoennSeek_Text_HomecomingJenny::
	.string "So this is the SQUIRTLE gang.\p"
	.string "The whole town chipped in for\n"
	.string "you, little ones. Remember that.$"

HoennSeek_Text_HomecomingLook::
	.string "The SQUIRTLE SQUAD looks at each\n"
	.string "other… then at the people they've\l"
	.string "been pranking.$"

HoennSeek_Text_HomecomingBow::
	.string "The leader takes off its\n"
	.string "sunglasses and bows to the\l"
	.string "people of VERMILION.$"

HoennSeek_Text_HomecomingPromise::
	.string "The SQUIRTLE SQUAD promises to\n"
	.string "stop pranking the town!\p"
	.string "No more pitfalls on ROUTE 6!$"

HoennSeek_Text_HomecomingSeeds::
	.string "Well then. If you've got that\n"
	.string "much energy, use it for something.\p"
	.string "Here. Flower seeds. Fill in that\n"
	.string "pit and grow something nice!$"

HoennSeek_Text_HomecomingPlanted::
	.string "The SQUIRTLE SQUAD filled in the\n"
	.string "pit and planted the seeds!\p"
	.string "They're watering them with\n"
	.string "WATER GUN.$"

HoennSeek_Text_HomecomingJoin::
	.string "The SQUIRTLE you healed hops up\n"
	.string "to you.\p"
	.string "It wants to come with you!$"

HoennSeek_Text_HomecomingJennyBye::
	.string "I'll write this up. Come see me\n"
	.string "in VERMILION, {PLAYER}.$"

@ ---- Texts: OFFICER JENNY's hints ----
HoennSeek_Text_OfficerPitfalls::
	.string "People keep falling into holes\n"
	.string "on ROUTE 6, right by the pond.\p"
	.string "Witnesses blame a gang of\n"
	.string "SQUIRTLE that plays there by day.\p"
	.string "And the ringleader wears\n"
	.string "sunglasses, if you can believe it!$"

HoennSeek_Text_OfficerMet::
	.string "You found that SQUIRTLE gang's\n"
	.string "hideout? Ha! You fell in too?\p"
	.string "Keep an eye on them for me.\n"
	.string "One of them looked a bit\l"
	.string "under the weather.$"

HoennSeek_Text_OfficerSick::
	.string "One of the SQUIRTLE is sick?\p"
	.string "NURSE JOY at the POKéMON CENTER\n"
	.string "will know what to do. Hurry!$"

HoennSeek_Text_OfficerMedicine::
	.string "You've got medicine for that\n"
	.string "SQUIRTLE? Then what are you doing\l"
	.string "here? Go!$"

HoennSeek_Text_OfficerAfter::
	.string "No pitfalls on ROUTE 6 for days.\n"
	.string "Just flowers.\p"
	.string "Best case I've ever closed with\n"
	.string "a bag of seeds.$"
