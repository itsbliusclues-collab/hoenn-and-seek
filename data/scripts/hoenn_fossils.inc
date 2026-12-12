@ Hoenn & Seek (Dec 11, Bryan): where the fossils come from. Each region keeps
@ its own, and only JOHTO's RUINS OF ALPH lab brings them back to life.
@
@ KANTO: HELIX and DOME come from the MUSEUM's dig at MT. MOON (MtMoon_Cave_hns,
@   the scientist at (16,4)). Three wild GEODUDE have him cornered: each one is a
@   battle (Lv 50; knock it out or catch it and it's gone, run and it stays).
@   Once they're gone he lets you take HELIX or DOME, and digs the other one out
@   by the next day (FLAG_HOENN_DAILY_DIG). The OLD AMBER is the PEWTER MUSEUM's,
@   and its scientist gives it to whoever saved his dig team.
@ HOENN: ROOT and CLAW come from MIRAGE TOWER and the DESERT UNDERPASS, as in
@   Emerald (unchanged). DEVON no longer revives them.
@ JOHTO: none to find (the RUINS' puzzles now give RARE BONES), but its lab is
@   the one place that revives fossils. The PEWTER MUSEUM's and DEVON's
@   scientists still finish a revival a save had already started.
@ No wild OMANYTE, KABUTO, LILEEP or ANORITH anywhere (WHIRL ISLANDS and the
@ SINJOH temple lost theirs); AERODACTYL stays in the SINJOH temple.

@ ---------------------------------------------------------------- MT. MOON
HoennSeek_EventScript_DigGeodude::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_GEODUDE, CRY_MODE_ENCOUNTER
	goto_if_set FLAG_HOENN_DIG_GEODUDE_1, HoennSeek_EventScript_DigGeodudeFight
	goto_if_set FLAG_HOENN_DIG_GEODUDE_2, HoennSeek_EventScript_DigGeodudeFight
	goto_if_set FLAG_HOENN_DIG_GEODUDE_3, HoennSeek_EventScript_DigGeodudeFight
	msgbox HoennSeek_Text_DigScientistHelp, MSGBOX_DEFAULT
HoennSeek_EventScript_DigGeodudeFight:
	msgbox HoennSeek_Text_DigGeodude, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_GEODUDE, 50
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, HoennSeek_EventScript_DigGeodudeGone
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, HoennSeek_EventScript_DigGeodudeGone
	release
	end

HoennSeek_EventScript_DigGeodudeGone:
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_BLACK
	goto_if_unset FLAG_HOENN_DIG_GEODUDE_1, HoennSeek_EventScript_DigGeodudeLeft
	goto_if_unset FLAG_HOENN_DIG_GEODUDE_2, HoennSeek_EventScript_DigGeodudeLeft
	goto_if_unset FLAG_HOENN_DIG_GEODUDE_3, HoennSeek_EventScript_DigGeodudeLeft
	msgbox HoennSeek_Text_DigScientistFree, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_DigGeodudeLeft:
	msgbox HoennSeek_Text_DigGeodudeLeft, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_DigScientist::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_DIG_SECOND, HoennSeek_EventScript_DigScientistDone
	goto_if_set FLAG_HOENN_DIG_FIRST, HoennSeek_EventScript_DigScientistSecond
	goto_if_unset FLAG_HOENN_DIG_GEODUDE_1, HoennSeek_EventScript_DigGeodudeLeft
	goto_if_unset FLAG_HOENN_DIG_GEODUDE_2, HoennSeek_EventScript_DigGeodudeLeft
	goto_if_unset FLAG_HOENN_DIG_GEODUDE_3, HoennSeek_EventScript_DigGeodudeLeft
	msgbox HoennSeek_Text_DigScientistThanks, MSGBOX_DEFAULT
	dynmultichoice 18, 6, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_DigHelix, HoennSeek_Text_DigDome, gText_Cancel
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_DigTakeHelix
	goto_if_eq VAR_RESULT, 1, HoennSeek_EventScript_DigTakeDome
	msgbox HoennSeek_Text_DigScientistLater, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_DigTakeHelix:
	giveitem ITEM_HELIX_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_HOENN_DIG_CHOSE_HELIX
	goto HoennSeek_EventScript_DigFirstTaken

HoennSeek_EventScript_DigTakeDome:
	giveitem ITEM_DOME_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
HoennSeek_EventScript_DigFirstTaken:
	setflag FLAG_HOENN_DIG_FIRST
	setflag FLAG_HOENN_DAILY_DIG
	msgbox HoennSeek_Text_DigScientistOther, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_DigScientistSecond:
	goto_if_set FLAG_HOENN_DAILY_DIG, HoennSeek_EventScript_DigScientistStillDigging
	msgbox HoennSeek_Text_DigScientistDugOut, MSGBOX_DEFAULT
	goto_if_set FLAG_HOENN_DIG_CHOSE_HELIX, HoennSeek_EventScript_DigGiveDome
	giveitem ITEM_HELIX_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	goto HoennSeek_EventScript_DigSecondTaken

HoennSeek_EventScript_DigGiveDome:
	giveitem ITEM_DOME_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
HoennSeek_EventScript_DigSecondTaken:
	setflag FLAG_HOENN_DIG_SECOND
	removeobject LOCALID_HOENN_DIG_FOSSIL
	msgbox HoennSeek_Text_DigScientistAlph, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_DigScientistStillDigging:
	msgbox HoennSeek_Text_DigScientistStillDigging, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_DigScientistDone:
	msgbox HoennSeek_Text_DigScientistAlph, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_DigFossil::
	msgbox HoennSeek_Text_DigFossil, MSGBOX_SIGN
	end

@ ---------------------------------------------------------------- PEWTER MUSEUM
@ The scientist by the back wall (26,7). He used to run HnS's fossil
@ regenerator here: a revival a save had already started still finishes.
HoennSeek_EventScript_MuseumFossilScientist::
	goto_if_ne VAR_FOSSIL_RESURRECTION_STATE, 0, RuinsOfAlph_Lab_EventScript_FossilScientist
	lock
	faceplayer
	goto_if_set FLAG_HOENN_GOT_OLD_AMBER, HoennSeek_EventScript_MuseumAmberGiven
	goto_if_set FLAG_HOENN_DIG_FIRST, HoennSeek_EventScript_MuseumGiveAmber
	msgbox HoennSeek_Text_MuseumDigWorry, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_MuseumGiveAmber:
	msgbox HoennSeek_Text_MuseumThanks, MSGBOX_DEFAULT
	giveitem ITEM_OLD_AMBER
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_HOENN_GOT_OLD_AMBER
HoennSeek_EventScript_MuseumAmberGiven:
	msgbox HoennSeek_Text_MuseumAlph, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- DEVON
@ DEVON's fossil scientist (RustboroCity_DevonCorp_2F, (14,8)): his machine
@ went to the RUINS OF ALPH lab. A revival already started still finishes.
HoennSeek_EventScript_DevonFossilScientist::
	goto_if_ne VAR_FOSSIL_RESURRECTION_STATE, 0, RustboroCity_DevonCorp_2F_EventScript_FossilScientist
	msgbox HoennSeek_Text_DevonFossilAlph, MSGBOX_NPC
	end

@ ---------------------------------------------------------------- texts
HoennSeek_Text_DigScientistHelp:
	.string "SCIENTIST: Help! These GEODUDE have\n"
	.string "had me pinned at my dig all day!\p"
	.string "They think the FOSSILS are their\n"
	.string "rocks. Please, chase them off!$"

HoennSeek_Text_DigGeodude:
	.string "The GEODUDE won't budge from\n"
	.string "the dig. It's ready to fight!$"

HoennSeek_Text_DigGeodudeLeft:
	.string "SCIENTIST: Thank you! But there\n"
	.string "are still GEODUDE around me!$"

HoennSeek_Text_DigScientistFree:
	.string "SCIENTIST: That was the last of\n"
	.string "them! Come here, let me thank you.$"

HoennSeek_Text_DigScientistThanks:
	.string "Phew! I dig for the PEWTER MUSEUM,\n"
	.string "and those GEODUDE wouldn't let me\l"
	.string "near my finds.\p"
	.string "I've uncovered two FOSSILS here,\n"
	.string "a HELIX and a DOME. One is still\l"
	.string "stuck in the rock, though.\p"
	.string "You saved me, so you choose.\n"
	.string "Which one would you like?$"

HoennSeek_Text_DigHelix:
	.string "HELIX FOSSIL$"

HoennSeek_Text_DigDome:
	.string "DOME FOSSIL$"

HoennSeek_Text_DigScientistLater:
	.string "Take your time. They've waited\n"
	.string "millions of years already.$"

HoennSeek_Text_DigScientistOther:
	.string "I'll have the other one out of the\n"
	.string "rock by tomorrow. Come back for it!\p"
	.string "And tell the MUSEUM I'm safe.\n"
	.string "Their scientist will want to thank\l"
	.string "you himself.$"

HoennSeek_Text_DigScientistStillDigging:
	.string "Careful, careful… This FOSSIL\n"
	.string "is still half in the rock.\p"
	.string "Come back tomorrow. It'll be out\n"
	.string "by then, I promise.$"

HoennSeek_Text_DigScientistDugOut:
	.string "There you are! I got the other\n"
	.string "FOSSIL out in one piece. It's yours.$"

HoennSeek_Text_DigScientistAlph:
	.string "Want to see those FOSSILS come\n"
	.string "back to life?\p"
	.string "The lab at the RUINS OF ALPH, in\n"
	.string "JOHTO, is the only place that can\l"
	.string "do it now. Even DEVON sends\l"
	.string "theirs there.$"

HoennSeek_Text_DigFossil:
	.string "A FOSSIL, half buried in the\n"
	.string "rock. It's carefully marked out.$"

HoennSeek_Text_MuseumDigWorry:
	.string "Our dig team at MT. MOON hasn't\n"
	.string "checked in for days.\p"
	.string "Hikers say a pack of GEODUDE has\n"
	.string "our scientist cornered there.\p"
	.string "If you're going through MT. MOON,\n"
	.string "could you see if he's all right?$"

HoennSeek_Text_MuseumThanks:
	.string "You saved our dig team at MT. MOON?\n"
	.string "Thank you!\p"
	.string "Please take this. It's the OLD\n"
	.string "AMBER from our own collection.\p"
	.string "There's an ancient POKéMON's\n"
	.string "DNA sealed inside it.$"

HoennSeek_Text_MuseumAlph:
	.string "We used to revive FOSSILS here,\n"
	.string "but our machine went to the lab at\l"
	.string "the RUINS OF ALPH, in JOHTO.\p"
	.string "Take your FOSSILS and the OLD\n"
	.string "AMBER there. They can bring them\l"
	.string "back to life.$"

HoennSeek_Text_DevonFossilAlph:
	.string "We gave up reviving FOSSILS here.\n"
	.string "Our best work went to the lab at\l"
	.string "the RUINS OF ALPH, in JOHTO.\p"
	.string "Found a ROOT or a CLAW FOSSIL?\n"
	.string "Take it there.$"

@ The two HOENN fossils on the museum floor are a display now (they used
@ to be free ROOT/CLAW FOSSILS). Their objects and hide flags stay, so a
@ save that took them still has them hidden.
HoennSeek_EventScript_MuseumDisplayFossil::
	msgbox HoennSeek_Text_MuseumDisplayFossil, MSGBOX_SIGN
	end

HoennSeek_Text_MuseumDisplayFossil:
	.string "A FOSSIL from HOENN, on loan.\n"
	.string "Please don't touch!$"
