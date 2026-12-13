@ Hoenn & Seek 2.3 H44: the caravan's oasis, behind the crevice the NUMEL
@ opens on ROUTE 111 (the NUMEL_CARAVAN path, data/scripts/hoenn_stories_hoenn.inc).
@ The herd rests here: its old CAMERUPT gives SOFT SAND and a HEAT ROCK once.
Route111_Oasis_hoenn_MapScripts::
	.byte 0

HoennSeek_EventScript_OasisCamerupt::
	lock
	faceplayer
	playmoncry SPECIES_CAMERUPT, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_CameruptSound, MSGBOX_DEFAULT
	waitmoncry
	goto_if_set FLAG_HOENN_OASIS_GIFT, HoennSeek_EventScript_OasisCameruptRests
	msgbox HoennSeek_Text_OasisCameruptGift, MSGBOX_DEFAULT
	giveitem ITEM_SOFT_SAND
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_OasisBagFull
	giveitem ITEM_HEAT_ROCK
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_OasisBagFull
	setflag FLAG_HOENN_OASIS_GIFT
	release
	end

HoennSeek_EventScript_OasisCameruptRests::
	msgbox HoennSeek_Text_OasisCameruptRests, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_OasisBagFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_OasisNumel::
	lock
	faceplayer
	playmoncry SPECIES_NUMEL, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_NumelSound, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_OasisNumel, MSGBOX_DEFAULT
	release
	end

@ The crevice is the only way out. It puts you on the sand in front of it,
@ (33,102), facing west: arriving on the crevice itself (a door tile) would
@ walk you south into the cliff below it.
HoennSeek_EventScript_OasisExit::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	warp MAP_ROUTE111, 33, 102
	waitstate
	releaseall
	end

HoennSeek_Text_CameruptSound:
	.string "Grooomf…$"
HoennSeek_Text_OasisCameruptGift:
	.string "The old CAMERUPT that leads the caravan\n"
	.string "nudges something out of the sand with\l"
	.string "its nose. It wants {PLAYER} to have it.$"
HoennSeek_Text_OasisCameruptRests:
	.string "The CAMERUPT is resting in the shade\n"
	.string "while its herd drinks.$"
HoennSeek_Text_OasisNumel:
	.string "The NUMEL is lapping at the cool water.\n"
	.string "It looks happy to be back with its herd.$"
