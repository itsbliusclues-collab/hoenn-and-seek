@ Hoenn & Seek (Dec 11, Aidan): the CERULEAN chapter of TEAM ROCKET's return.
@ HnS's story beats stay (the stolen MACHINE PART, the grunt in the GYM, ROUTE 24, the
@ part in the GYM's pool, MISTY on the cape), with the reasons hoenn-docs/2.3-jenny.md's
@ "CERULEAN rework" gives them: ARCHER wants the POWER PLANT down so the MAGNET TRAIN
@ can't bring JOHTO's police into KANTO; PROTON, out of uniform, called MISTY's GYM
@ about a hurt LAPRAS on the cape and kept her searching all day, so the grunt could
@ hide the part in her empty GYM. Hooks: one line each in HnS's scripts (CERULEAN's
@ GYM statue and sign, its fisher, ROUTE 25's OnTransition and MISTY scene, the POWER
@ PLANT's trigger, ROUTE 10's POKéMON CENTER engineers); ROUTE 25's MISTY and the man
@ run the scripts below (map.json), and the POWER PLANT entrance has an OFFICER JENNY.
@ Every text is at the end of this file.

@ ---------------------------------------------------------------- CERULEAN GYM
@ The GYM statues and the sign outside show MISTY's note while she's away
@ (FLAG_HIDE_CERULEAN_GYM_TRAINERS: set on the S.S. AQUA, cleared by her cape scene).
HoennSeek_EventScript_CeruleanGymNote::
	msgbox HoennSeek_Text_CeruleanGymNote, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_CeruleanGymSignNote::
	lockall
	msgbox CeruleanCity_Text_GymSign, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_CeruleanGymNote, MSGBOX_DEFAULT
	releaseall
	end

@ CERULEAN's fisher, while MISTY's away: where she went, and later, that she's still
@ out there with a stranger (this replaces HnS's "shady guy" line at VAR_CERULEAN_CITY_STATE 2).
HoennSeek_EventScript_CeruleanFisherMisty::
	goto_if_ge VAR_KANTO_ROCKET_STORY_STATE, 5, HoennSeek_EventScript_CeruleanFisherMistyLate
	msgbox HoennSeek_Text_CeruleanFisherMistyAway, MSGBOX_NPC
	end

HoennSeek_EventScript_CeruleanFisherMistyLate::
	msgbox HoennSeek_Text_CeruleanFisherMistyLate, MSGBOX_NPC
	end

@ ---------------------------------------------------------------- ROUTE 25's cape
@ MISTY and the man (PROTON, out of uniform) are on the cape from the day she left the
@ GYM until her scene, not only once the part is back.
HoennSeek_EventScript_Route25MistyArm::
	goto_if_ge VAR_CERULEAN_CITY_STATE, 3, HoennSeek_EventScript_Route25MistyArmEnd
	goto_if_unset FLAG_HIDE_CERULEAN_GYM_TRAINERS, HoennSeek_EventScript_Route25MistyArmEnd
	clearflag FLAG_HIDE_ROUTE25_MISTY
HoennSeek_EventScript_Route25MistyArmEnd::
	return

HoennSeek_EventScript_Route25Misty::
	msgbox HoennSeek_Text_Route25MistySearching, MSGBOX_NPC
	end

HoennSeek_EventScript_Route25Man::
	msgbox HoennSeek_Text_Route25ManSearching, MSGBOX_NPC
	end

@ The scene's triggers call this after the man's "!": he makes his excuses.
HoennSeek_EventScript_Route25ManFlees::
	msgbox HoennSeek_Text_Route25ManFlees, MSGBOX_DEFAULT
	closemessage
	return

@ ---------------------------------------------------------------- the POWER PLANT
@ Once OFFICER JENNY has solved VERMILION's SQUIRTLE case (VAR_HOENN_JENNY_KANTO >= 4,
@ her move line says she's going there), she stands where the officer stood, until her
@ scene sends you to CERULEAN (VAR_KANTO_ROCKET_STORY_STATE 2). FLAG_TEMP_1 hides her,
@ FLAG_TEMP_2 the officer.
HoennSeek_EventScript_PowerPlantOnTransition::
	goto_if_lt VAR_HOENN_JENNY_KANTO, 4, HoennSeek_EventScript_PowerPlantNoJenny
	setflag FLAG_TEMP_2
	goto_if_ge VAR_KANTO_ROCKET_STORY_STATE, 2, HoennSeek_EventScript_PowerPlantNoJenny
	end

HoennSeek_EventScript_PowerPlantNoJenny::
	setflag FLAG_TEMP_1
	end

HoennSeek_EventScript_PowerPlantJenny::
	lock
	faceplayer
	goto_if_eq VAR_KANTO_ROCKET_STORY_STATE, 1, HoennSeek_EventScript_PowerPlantJennyLater
	msgbox HoennSeek_Text_PowerPlantJennyHello, MSGBOX_DEFAULT
	setflag FLAG_HOENN_HEARD_POWER_PLANT
	release
	end

@ Talked to after the MANAGER but before the trigger can't happen (the trigger is on
@ the only way out), so this is only a fallback.
HoennSeek_EventScript_PowerPlantJennyLater::
	msgbox HoennSeek_Text_PowerPlantJennyLater, MSGBOX_DEFAULT
	release
	end

@ The trigger's second tile, (7,15): step onto (6,15) first, where the officer's walk ends beside you.
HoennSeek_EventScript_PowerPlantTriggerEast::
	lock
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkLeft1
	waitmovement 0
	goto Route10_PowerPlantEntrance_Trigger_Cop

@ From Route10_PowerPlantEntrance_Trigger_Cop, while she's here: her version of the
@ officer's scene. She walks up, asks for your help and leaves for CERULEAN by the door.
HoennSeek_EventScript_PowerPlantJennyScene::
	playse SE_PIN
	applymovement LOCALID_HOENN_POWERPLANT_JENNY, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_HOENN_POWERPLANT_JENNY, Route10_PowerPlantEntrance_Movement_WalkToPlayer
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	turnobject LOCALID_HOENN_POWERPLANT_JENNY, DIR_WEST
	msgbox HoennSeek_Text_PowerPlantJennyScene, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_POWERPLANT_JENNY, HoennSeek_Movement_PowerPlantJennyLeave
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_HOENN_POWERPLANT_JENNY
	setvar VAR_KANTO_ROCKET_STORY_STATE, 2
	clearflag FLAG_HIDE_CERULEAN_GYM_ROCKET
	release
	end

HoennSeek_Movement_PowerPlantJennyLeave:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

@ The officer, while JENNY isn't here (state 0, before the MANAGER: HnS's line said only
@ "What is the world coming to?").
HoennSeek_EventScript_PowerPlantCopAway::
	msgbox HoennSeek_Text_PowerPlantCopAway, MSGBOX_DEFAULT
	setflag FLAG_HOENN_HEARD_POWER_PLANT
	release
	end

@ ---------------------------------------------------------------- ROUTE 10's POKéMON CENTER
@ The engineers on break say where the POWER PLANT is until the part is back.
HoennSeek_EventScript_Route10EngineerBreak::
	msgbox HoennSeek_Text_Route10EngineerBreak, MSGBOX_NPC
	end

HoennSeek_EventScript_Route10EngineerRemote::
	msgbox HoennSeek_Text_Route10EngineerRemote, MSGBOX_NPC
	end

@ ---------------------------------------------------------------- texts
HoennSeek_Text_CeruleanGymNote::
	.string "There's a note taped here.\p“Gone to the cape past NUGGET\nBRIDGE, north of town. Someone\lcalled about a hurt LAPRAS washed\lup there. Back soon! MISTY”\p“MISTY's out, so we're taking the\nday off too. GYM TRAINERS”$"

HoennSeek_Text_CeruleanFisherMistyAway::
	.string "MISTY ran out of her GYM first\nthing this morning, toward the\lcape past NUGGET BRIDGE.\pSomeone told her a POKéMON was\nhurt out there. She'd drop\lanything for a water POKéMON.$"

HoennSeek_Text_CeruleanFisherMistyLate::
	.string "MISTY's still out on the cape with\nsome man I've never seen\laround here.\pFunny. She's been gone all day,\nand nobody's found that hurt\lPOKéMON yet.$"

HoennSeek_Text_Route25MistySearching::
	.string "MISTY: Oh! Hi. Have you seen a\nLAPRAS around here?\pSomeone called my GYM this\nmorning. He said a hurt LAPRAS had\lwashed up on the cape, so I came\lstraight here.\pThis nice man's been helping me\nlook all day. It has to be\lhere somewhere…$"

HoennSeek_Text_Route25ManSearching::
	.string "Oh, it's around here somewhere,\nI'm sure of it. Keep looking,\lMISTY! Heh heh…$"

HoennSeek_Text_Route25ManFlees::
	.string "…! Uh, w-well, look at the time!\nGood luck with that LAPRAS, MISTY!$"

HoennSeek_Text_Route25MistyScene::
	.string "MISTY: Hey! Where's he going? He\nsaid he'd help me look\luntil sundown…\pHuh? A ROCKET hid the POWER\nPLANT's stolen part in MY GYM's\lpool? While I was out here?\p…That man found me the moment I\ngot here, and he never let me\lleave. There never was a hurt\lLAPRAS, was there?\pUgh! I can't believe I fell\nfor that!\p…Thanks for telling me. Wait,\nthose BADGES… Are they JOHTO\lGYM BADGES?\pIf you have eight, you must be\ngood. Okay, then. Come to CERULEAN\lGYM. I'll be happy to take you on.\pI'm MISTY, the GYM LEADER\nin CERULEAN.$"

HoennSeek_Text_PowerPlantJennyHello::
	.string "OFFICER JENNY: {PLAYER}, you came!\nThank you.\pSomeone broke into the generator\nroom last night and took a part.\lWithout it, there's no power for\lthe MAGNET TRAIN.\pThe MANAGER's in the back room.\nWould you hear what he has to say?\lI'll wait here.$"

HoennSeek_Text_PowerPlantJennyScene::
	.string "OFFICER JENNY: {PLAYER}! Did the\nMANAGER tell you everything?\pCERULEAN's officers just radioed\nme. A man in black was seen\lhanging around MISTY's GYM, and\lthe GYM's been empty all day.\pI'm going back to CERULEAN to look\ninto it. Would you come too?\pI can't search a GYM without its\nLEADER's say-so, but a TRAINER can\lwalk right in.\pLet's meet back in CERULEAN, by\nthe road north of town. See\lyou there!$"

HoennSeek_Text_PowerPlantJennyLater::
	.string "OFFICER JENNY: Let's meet back in\nCERULEAN, by the road north of\ltown. See you there!$"

HoennSeek_Text_PowerPlantCopAway::
	.string "A thief broke into the POWER\nPLANT… What is the world\lcoming to?\pOFFICER JENNY's busy with a case\nin VERMILION, so I'm minding\lthe plant.\pThe MANAGER's in the back room. He\ncould use someone to talk to.$"

HoennSeek_Text_PowerPlantCopReport::
	.string "I just got word from CERULEAN. A\nman in black was seen hanging\laround MISTY's GYM, and the GYM's\lbeen empty all day.$"

HoennSeek_Text_PowerPlantCopAsk::
	.string "Could you lend us a hand?\nCERULEAN's back west, along ROUTE\l9. Please take a look at the GYM.$"

HoennSeek_Text_Route10EngineerBreak::
	.string "Us engineers come here for our\nbreak. Or just to get away from\lour MANAGER. That guy is crazy.\p…Not today, though. Someone stole\na part from the generator, so the\lPOWER PLANT's down.\pIt's south of here. Hop on the\nriver just north of this POKéMON\lCENTER and SURF downstream. You\lcan't miss it.$"

HoennSeek_Text_Route10EngineerRemote::
	.string "The POWER PLANT is very remote.\nThere's no road, only the river.\pSURF south down the river that\nruns past here, and you'll come to\lit. The door's on the west bank.$"
