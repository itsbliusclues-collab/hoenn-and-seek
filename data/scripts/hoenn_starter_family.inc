@ Hoenn & Seek 2.3 (Bryan's Dec 9 notes, section 2; text approved by Aidan, Dec
@ 23): your starter meets its family. The three family scenes themselves are in
@ hoenn_starters.inc; src/hoenn_starter_family.c explains the design and works
@ out everyone's steps.
@
@ In this file VAR_0x8008 is the parent's local ID and VAR_0x8009 the little
@ one's, set by the ...FamilyVars scripts. Shared code tells the three families
@ apart by VAR_STARTER_MON, since you only ever see your own starter's.
@ Flags: FLAG_HOENN_STARTER_FAMILY_MET (they've met), ..._GIFT (you have the
@ parent's gift; it waits with the parent if your BAG was full).

HoennSeek_EventScript_MeadowFamilyVars::
	setvar VAR_0x8008, LOCALID_HOENN_MEADOW_MEGANIUM
	setvar VAR_0x8009, LOCALID_HOENN_MEADOW_CHIKORITA
	return
HoennSeek_EventScript_BurnedTowerFamilyVars::
	setvar VAR_0x8008, LOCALID_HOENN_BT_TYPHLOSION
	setvar VAR_0x8009, LOCALID_HOENN_BT_CYNDAQUIL
	return
HoennSeek_EventScript_LakeFamilyVars::
	setvar VAR_0x8008, LOCALID_HOENN_LAKE_FERALIGATR
	setvar VAR_0x8009, LOCALID_HOENN_LAKE_TOTODILE
	return

@ A trigger tile on a later visit, first sighting long seen: the meeting plays
@ if it can. If not (no partner out), nothing happens, and the caller leaves
@ the tile armed.
HoennSeek_EventScript_StarterFamilyMeetsOnTile::
	specialvar VAR_RESULT, HoennStarterFamilyDue
	goto_if_eq VAR_RESULT, HOENN_KIN_NONE, HoennSeek_EventScript_StarterReturn
	lockall
	call HoennSeek_EventScript_StarterFamilyMeets
	releaseall
	return

@ Any applymovement sends the Pokémon behind you back into its ball, the camera's
@ too, unless FLAG_SAFE_FOLLOWER_MOVEMENT is on (it goes off when the script
@ ends). The first sightings call this at the start, so your partner is still
@ out for the meeting. Anyone else's goes in, as it always has.
HoennSeek_EventScript_StarterFamilyKeepPartnerOut::
	specialvar VAR_RESULT, HoennFollowerKin
	goto_if_eq VAR_RESULT, HOENN_KIN_NONE, HoennSeek_EventScript_StarterReturn
	setflag FLAG_SAFE_FOLLOWER_MOVEMENT
	return

@ The meeting, if it's due. Call it with everything locked and no message open.
HoennSeek_EventScript_StarterFamilyMeets::
	specialvar VAR_RESULT, HoennStarterFamilyDue @ your partner's name in STR_VAR_1
	goto_if_eq VAR_RESULT, HOENN_KIN_NONE, HoennSeek_EventScript_StarterReturn
	copyvar VAR_0x800A, VAR_RESULT @ HOENN_KIN_YOUNG or _GROWN
	setflag FLAG_HOENN_STARTER_FAMILY_MET
	setflag FLAG_SAFE_FOLLOWER_MOVEMENT
	special HoennFollowerStepsUp
	waitmovement OBJ_EVENT_ID_FOLLOWER
	msgbox HoennSeek_Text_StarterFamilyNoticed, MSGBOX_DEFAULT
	closemessage
	@ The little one hops over.
	copyvar VAR_0x8004, VAR_0x8009
	setvar VAR_0x8005, TRUE
	special HoennFamilyWalkUp
	waitmovement VAR_0x8009
	applymovement VAR_0x8009, HoennSeek_Movement_StarterFamilyHeart
	waitmovement VAR_0x8009
	@ The parent looks, and comes to see for itself.
	call HoennSeek_EventScript_StarterFamilyParentCry
	copyvar VAR_0x8004, VAR_0x8008
	setvar VAR_0x8005, FALSE
	special HoennFamilyWalkUp
	waitmovement VAR_0x8008
	waitmoncry
	switch VAR_STARTER_MON
	case 0, HoennSeek_EventScript_StarterFamilyMeganium
	case 1, HoennSeek_EventScript_StarterFamilyTyphlosion
	case 2, HoennSeek_EventScript_StarterFamilyFeraligatr
	return

HoennSeek_EventScript_StarterFamilyParentCry:
	call_if_eq VAR_STARTER_MON, 0, HoennSeek_EventScript_StarterFamilyMeganiumCry
	call_if_eq VAR_STARTER_MON, 1, HoennSeek_EventScript_StarterFamilyTyphlosionCry
	call_if_eq VAR_STARTER_MON, 2, HoennSeek_EventScript_StarterFamilyFeraligatrCry
	return
HoennSeek_EventScript_StarterFamilyMeganiumCry:
	playmoncry SPECIES_MEGANIUM, CRY_MODE_NORMAL
	return
HoennSeek_EventScript_StarterFamilyTyphlosionCry:
	playmoncry SPECIES_TYPHLOSION, CRY_MODE_NORMAL
	return
HoennSeek_EventScript_StarterFamilyFeraligatrCry:
	playmoncry SPECIES_FERALIGATR, CRY_MODE_NORMAL
	return

HoennSeek_EventScript_StarterFamilyMeganium:
	call_if_eq VAR_0x800A, HOENN_KIN_YOUNG, HoennSeek_EventScript_StarterFamilyMeganiumYoung
	call_if_eq VAR_0x800A, HOENN_KIN_GROWN, HoennSeek_EventScript_StarterFamilyMeganiumGrown
	closemessage
	playse SE_M_SWEET_SCENT
	call HoennSeek_EventScript_StarterFamilyGift
	goto_if_unset FLAG_HOENN_STARTER_FAMILY_GIFT, HoennSeek_EventScript_StarterFamilyGoHome
	specialvar VAR_RESULT, HoennFollowerKin @ giveitem used STR_VAR_1
	msgbox HoennSeek_Text_StarterFamilyPetals, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_StarterFamilyGoHome
HoennSeek_EventScript_StarterFamilyMeganiumYoung:
	msgbox HoennSeek_Text_StarterFamilyMeganiumYoung, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_StarterFamilyMeganiumGrown:
	msgbox HoennSeek_Text_StarterFamilyMeganiumGrown, MSGBOX_DEFAULT
	return

HoennSeek_EventScript_StarterFamilyTyphlosion:
	playse SE_M_FLAME_WHEEL
	call_if_eq VAR_0x800A, HOENN_KIN_YOUNG, HoennSeek_EventScript_StarterFamilyTyphlosionYoung
	call_if_eq VAR_0x800A, HOENN_KIN_GROWN, HoennSeek_EventScript_StarterFamilyTyphlosionGrown
	closemessage
	call HoennSeek_EventScript_StarterFamilyGift
	goto HoennSeek_EventScript_StarterFamilyGoHome
HoennSeek_EventScript_StarterFamilyTyphlosionYoung:
	msgbox HoennSeek_Text_StarterFamilyTyphlosionYoung, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_StarterFamilyTyphlosionGrown:
	msgbox HoennSeek_Text_StarterFamilyTyphlosionGrown, MSGBOX_DEFAULT
	return

HoennSeek_EventScript_StarterFamilyFeraligatr:
	call_if_eq VAR_0x800A, HOENN_KIN_YOUNG, HoennSeek_EventScript_StarterFamilyFeraligatrYoung
	call_if_eq VAR_0x800A, HOENN_KIN_GROWN, HoennSeek_EventScript_StarterFamilyFeraligatrGrown
	closemessage
	call HoennSeek_EventScript_StarterFamilyGift
	goto HoennSeek_EventScript_StarterFamilyGoHome
HoennSeek_EventScript_StarterFamilyFeraligatrYoung:
	msgbox HoennSeek_Text_StarterFamilyFeraligatrYoung, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_StarterFamilyFeraligatrGrown:
	msgbox HoennSeek_Text_StarterFamilyFeraligatrGrown, MSGBOX_DEFAULT
	closemessage
	playse SE_M_SURF
	applymovement VAR_0x8008, HoennSeek_Movement_StarterFamilySplash
	applymovement OBJ_EVENT_ID_FOLLOWER, HoennSeek_Movement_StarterFamilySplash
	waitmovement OBJ_EVENT_ID_FOLLOWER
	msgbox HoennSeek_Text_StarterFamilyFeraligatrSplash, MSGBOX_DEFAULT
	return

@ Everyone back to their places, so nobody is left standing in your way.
HoennSeek_EventScript_StarterFamilyGoHome:
	closemessage
	copyvar VAR_0x8004, VAR_0x8009
	setvar VAR_0x8005, TRUE
	special HoennFamilyWalkHome
	waitmovement VAR_0x8009
	copyvar VAR_0x8004, VAR_0x8008
	setvar VAR_0x8005, FALSE
	special HoennFamilyWalkHome
	waitmovement VAR_0x8008
	return

@ The parent's gift. With a full BAG it waits (giveitem doesn't say so itself).
HoennSeek_EventScript_StarterFamilyGift:
	switch VAR_STARTER_MON
	case 0, HoennSeek_EventScript_StarterFamilyGiftSeed
	case 1, HoennSeek_EventScript_StarterFamilyGiftCharcoal
	case 2, HoennSeek_EventScript_StarterFamilyGiftWater
	return
HoennSeek_EventScript_StarterFamilyGiftSeed:
	msgbox HoennSeek_Text_StarterFamilyGiftSeed, MSGBOX_DEFAULT
	giveitem ITEM_MIRACLE_SEED
	goto HoennSeek_EventScript_StarterFamilyGiftTaken
HoennSeek_EventScript_StarterFamilyGiftCharcoal:
	msgbox HoennSeek_Text_StarterFamilyGiftCharcoal, MSGBOX_DEFAULT
	giveitem ITEM_CHARCOAL
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StarterFamilyBagFull
	msgbox HoennSeek_Text_StarterFamilyGiftWarm, MSGBOX_DEFAULT
	setflag FLAG_HOENN_STARTER_FAMILY_GIFT
	return
HoennSeek_EventScript_StarterFamilyGiftWater:
	playse SE_M_DIVE
	applymovement VAR_0x8008, HoennSeek_Movement_StarterFamilyDive
	waitmovement VAR_0x8008
	msgbox HoennSeek_Text_StarterFamilyGiftWater, MSGBOX_DEFAULT
	giveitem ITEM_MYSTIC_WATER
HoennSeek_EventScript_StarterFamilyGiftTaken:
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StarterFamilyBagFull
	setflag FLAG_HOENN_STARTER_FAMILY_GIFT
	return

HoennSeek_EventScript_StarterFamilyBagFull:
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	return

@ Talking to one of them, after `lock` and the ...FamilyVars. Plays the meeting
@ if it's due, or hands over a gift that's waiting (parents only,
@ VAR_LAST_TALKED), and ends the talk. Otherwise it returns, with VAR_RESULT
@ HOENN_KIN_* and the name in STR_VAR_1, so the caller can pick its line.
HoennSeek_EventScript_StarterFamilyTalk::
	specialvar VAR_RESULT, HoennStarterFamilyDue
	goto_if_ne VAR_RESULT, HOENN_KIN_NONE, HoennSeek_EventScript_StarterFamilyTalkMeets
	goto_if_unset FLAG_HOENN_STARTER_FAMILY_MET, HoennSeek_EventScript_StarterFamilyTalkKin
	goto_if_set FLAG_HOENN_STARTER_FAMILY_GIFT, HoennSeek_EventScript_StarterFamilyTalkKin
	goto_if_eq VAR_STARTER_MON, 2, HoennSeek_EventScript_StarterFamilyTalkGift @ FERALIGATR is out of reach in the water: ask the TOTODILE ashore
	goto_if_ne VAR_LAST_TALKED, VAR_0x8008, HoennSeek_EventScript_StarterFamilyTalkKin
HoennSeek_EventScript_StarterFamilyTalkGift:
	faceplayer
	call HoennSeek_EventScript_StarterFamilyParentCry
	waitmoncry
	call HoennSeek_EventScript_StarterFamilyGift
	release
	end
HoennSeek_EventScript_StarterFamilyTalkMeets:
	lockall
	call HoennSeek_EventScript_StarterFamilyMeets
	releaseall
	end
HoennSeek_EventScript_StarterFamilyTalkKin:
	specialvar VAR_RESULT, HoennFollowerKin
	return

HoennSeek_Movement_StarterFamilyHeart:
	emote_heart
	step_end

HoennSeek_Movement_StarterFamilySplash:
	jump_in_place_down
	jump_in_place_down
	step_end

HoennSeek_Movement_StarterFamilyDive:
	set_invisible
	delay_16
	delay_16
	delay_16
	delay_16
	set_visible
	step_end

@ ---- Text ---------------------------------------------------------------------
@ STR_VAR_1 is your partner's nickname throughout.

HoennSeek_Text_StarterFamilyNoticed:
	.string "The little ones have noticed\n"
	.string "{STR_VAR_1}.$"

HoennSeek_Text_StarterFamilyMeganiumYoung:
	.string "MEGANIUM lowers its head until it's\n"
	.string "level with {STR_VAR_1}'s leaf,\l"
	.string "and breathes in.\p"
	.string "It seems to recognize one of\n"
	.string "its own.$"

HoennSeek_Text_StarterFamilyMeganiumGrown:
	.string "MEGANIUM looks {STR_VAR_1} over\n"
	.string "from leaf to tail, then dips\l"
	.string "its head.\p"
	.string "It seems to recognize one of its\n"
	.string "own, all grown up.$"

HoennSeek_Text_StarterFamilyGiftSeed:
	.string "MEGANIUM nudged something through\n"
	.string "the grass to your feet.$"

HoennSeek_Text_StarterFamilyPetals:
	.string "The petals around its neck open\n"
	.string "wide. The sweet aroma follows you\l"
	.string "and {STR_VAR_1} all the way back\l"
	.string "to the path.$"

HoennSeek_Text_StarterFamilyTyphlosionYoung:
	.string "TYPHLOSION bends down and blows on\n"
	.string "the flames on {STR_VAR_1}'s back.\l"
	.string "They burn a little brighter.\p"
	.string "It seems to recognize one of\n"
	.string "its own.$"

HoennSeek_Text_StarterFamilyTyphlosionGrown:
	.string "TYPHLOSION's collar flares. So\n"
	.string "does {STR_VAR_1}'s. For a moment\l"
	.string "the whole cellar is lit.\p"
	.string "It seems to recognize one of its\n"
	.string "own, all grown up.$"

HoennSeek_Text_StarterFamilyGiftCharcoal:
	.string "TYPHLOSION raked something out of\n"
	.string "the embers and rolled it over\l"
	.string "to you.$"

HoennSeek_Text_StarterFamilyGiftWarm:
	.string "It's still warm.$"

HoennSeek_Text_StarterFamilyFeraligatrYoung:
	.string "FERALIGATR leans down, jaws and\n"
	.string "all, and sniffs {STR_VAR_1} from\l"
	.string "nose to tail.\p"
	.string "{STR_VAR_1} snaps at its nose.\n"
	.string "FERALIGATR looks pleased.\p"
	.string "It seems to recognize one of\n"
	.string "its own.$"

HoennSeek_Text_StarterFamilyFeraligatrGrown:
	.string "FERALIGATR opens its jaws as wide\n"
	.string "as they go. {STR_VAR_1} does\l"
	.string "the same.$"

HoennSeek_Text_StarterFamilyFeraligatrSplash:
	.string "Neither one backs down. Then both\n"
	.string "of them splash the water, as if\l"
	.string "they'd agreed on something.\p"
	.string "It seems to recognize one of its\n"
	.string "own, all grown up.$"

HoennSeek_Text_StarterFamilyGiftWater:
	.string "FERALIGATR dove, came up again, and\n"
	.string "dropped something wet into\l"
	.string "your hands.$"

@ Coming back with your partner behind you: the second box of each one's talk.
HoennSeek_Text_MeadowMeganiumKin::
	.string "MEGANIUM makes room in the sun\n"
	.string "for {STR_VAR_1}.$"

HoennSeek_Text_MeadowChikoritaTalkSound::
	.string "Chiko!$"

HoennSeek_Text_MeadowChikoritaKin::
	.string "The CHIKORITA holds its leaf up next\n"
	.string "to {STR_VAR_1} to see\l"
	.string "who's taller.$"

HoennSeek_Text_BurnedTowerTyphlosionKin::
	.string "TYPHLOSION shifts over, so\n"
	.string "{STR_VAR_1} can sit by the\l"
	.string "embers too.$"

HoennSeek_Text_BurnedTowerCyndaquilTalkSound::
	.string "Quil!$"

HoennSeek_Text_BurnedTowerCyndaquilKin::
	.string "The CYNDAQUIL puffs a tiny flame at\n"
	.string "{STR_VAR_1} and waits for\l"
	.string "one back.$"

HoennSeek_Text_LakeFeraligatrKin::
	.string "FERALIGATR sprays {STR_VAR_1}\n"
	.string "with water. It's a friendly\l"
	.string "sort of spray.$"

HoennSeek_Text_LakeTotodileTalkSound::
	.string "Toto!$"

HoennSeek_Text_LakeTotodileKin::
	.string "The TOTODILE has clamped onto\n"
	.string "{STR_VAR_1} and won't let go.\p"
	.string "{STR_VAR_1} doesn't seem\n"
	.string "to mind.$"
