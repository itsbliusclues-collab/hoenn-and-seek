@ ==========================================================================
@ Hoenn & Seek 2.3: the classic Safari Zones (Dec 10, Aidan)
@ ==========================================================================
@ Design: hoenn-docs/safari-rework.md.
@
@ HnS's FUCHSIA SAFARI ZONE was DEVON's: four habitats of HOENN Pokémon,
@ opened one paid SAFARI LEVEL at a time (¥200,000 / 300,000 / 400,000), with
@ STEVEN at the gate and BAOBA paying for each level by asking for a HOENN
@ Pokémon from each area. Now:
@ - DEVON's lease has ended and its HOENN Pokémon went home. FUCHSIA reopened
@   BAOBA's old Safari the old way: KANTO's own Pokémon, every area open.
@   VAR_KANTO_SAFARI_ZONE_PROGRESS goes straight to 4 (old saves at 1-3 are
@   raised on the gate's OnTransition), so nothing reads the levels any more.
@ - STEVEN's gate object is the WARDEN (gate map.json: graphics + script).
@   The EON TICKET is with STEVEN's letter in MOSSDEEP; the BELDUM trade is gone
@   (BELDUM is wild in STEVEN's cave at METEOR FALLS).
@ - BAOBA (JOHTO's gate, object script swap) asks to see one Pokémon caught in
@   each area of his old Safari, in the old order, and gives a keepsake for
@   each (HoennSafariBaobaCheck, src/hoenn_safari_classic.c).
@ - JOHTO's Safari: its ENGINEERS are gone, so all six areas are open.
@ The quest vars are HnS's own (VAR_KANTO_SAFARI_ZONE_PROGRESS,
@ VAR_BAOBA_QUEST_STATE 1-5), so saves carry over.

@ ---- FUCHSIA gate --------------------------------------------------------

@ Called from FuchsiaCity_SafariZoneEntrance_OnTransition (one hook line).
HoennSeek_EventScript_SafariKantoOpen::
	goto_if_eq VAR_KANTO_SAFARI_ZONE_PROGRESS, 0, HoennSeek_EventScript_SafariReturn
	setvar VAR_KANTO_SAFARI_ZONE_PROGRESS, 4
HoennSeek_EventScript_SafariReturn::
	return

@ The WARDEN (the object that was STEVEN, LOCALID_SAFARIZONEFUCHSIA_STEVEN).
HoennSeek_EventScript_SafariWarden::
	lock
	faceplayer
	checkitem ITEM_POKEBLOCK_CASE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_SafariWardenCase
	call HoennSeek_EventScript_WardenStories @ 2.3 stories K32/K18 (hoenn_stories_kanto.inc): ends the talk when it speaks
	goto_if_ge VAR_BAOBA_QUEST_STATE, 5, HoennSeek_EventScript_SafariWardenBaobaDone
	msgbox HoennSeek_Text_SafariWarden, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_SafariWardenCase::
	msgbox HoennSeek_Text_SafariWardenCase, MSGBOX_DEFAULT
	giveitem ITEM_POKEBLOCK_CASE
	release
	end

HoennSeek_EventScript_SafariWardenBaobaDone::
	msgbox HoennSeek_Text_SafariWardenBaobaDone, MSGBOX_DEFAULT
	release
	end

@ The attendant who sold SAFARI LEVELS (gate map.json swap). Dec 20 (Bryan): none of
@ the gate text mentions DEVON or the levels any more; the player never saw them.
HoennSeek_EventScript_SafariGuide::
	msgbox HoennSeek_Text_SafariGuide, MSGBOX_NPC
	end

HoennSeek_Text_SafariWarden:
	.string "Have you seen everything yet?\p"
	.string "Some corners can only be reached\n"
	.string "with a POKéMON's help. CUT, SURF,\l"
	.string "STRENGTH, ROCK SMASH…\p"
	.string "The shyest POKéMON live where few\n"
	.string "people go.$"

HoennSeek_Text_SafariWardenCase:
	.string "No POKéBLOCK CASE? You'll want one\n"
	.string "in here. Take this.$"

HoennSeek_Text_SafariWardenBaobaDone:
	.string "BAOBA phoned to say you showed him\n"
	.string "POKéMON from all four areas.\p"
	.string "He sounded ten years younger.\n"
	.string "Thank you, {PLAYER}.$"

HoennSeek_Text_SafariGuide:
	.string "From the BEACH, paths lead to the\n"
	.string "BRUSH, the MOUNTAIN and the CAVE.\p"
	.string "Some POKéMON only live in one area,\n"
	.string "so look around all four!$"

@ ---- MOSSDEEP: STEVEN's letter (map.json swap) ----------------------------
@ MossdeepCity_StevensHouse_EventScript_Letter, then the EON TICKET that STEVEN
@ used to hand out at the FUCHSIA gate. Every visitor to HOENN is KANTO's
@ champion, so the letter doesn't check.
HoennSeek_EventScript_StevensLetter::
	lockall
	msgbox MossdeepCity_StevensHouse_Text_LetterFromSteven, MSGBOX_DEFAULT
	goto_if_set FLAG_RECEIVED_HM_DIVE, HoennSeek_EventScript_StevensLetterTicket
	msgbox MossdeepCity_StevensHouse_Text_LetterDivePostscript, MSGBOX_DEFAULT
	giveitem ITEM_HM_DIVE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StevensLetterEnd
	setflag FLAG_RECEIVED_HM_DIVE
	msgbox MossdeepCity_StevensHouse_Text_ExplainDiveLetter, MSGBOX_DEFAULT
HoennSeek_EventScript_StevensLetterTicket::
	checkitem ITEM_EON_TICKET
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_StevensLetterEnd
	msgbox HoennSeek_Text_StevensLetterTicket, MSGBOX_DEFAULT
	giveitem ITEM_EON_TICKET
HoennSeek_EventScript_StevensLetterEnd::
	call HoennSeek_EventScript_StevensLetterAron @ 2.3 H63
	releaseall
	end

HoennSeek_Text_StevensLetterTicket:
	.string "There's a second page…\p"
	.string "“P.P.S. Congratulations on becoming\n"
	.string "KANTO's champion.\p"
	.string "I was HOENN's, once. Welcome to the\n"
	.string "club. Take the ticket I left here.\p"
	.string "The sailors at VERMILION know where\n"
	.string "it leads.”$"

@ ---- JOHTO gate: BAOBA (map.json swap) ------------------------------------
@ VAR_BAOBA_QUEST_STATE: 0 before FUCHSIA's call, 1-4 the area to show next
@ (BEACH, BRUSH, MOUNTAIN, CAVE), 5 done. HnS's FUCHSIA call sets 1.
HoennSeek_EventScript_Baoba::
	lock
	faceplayer
	goto_if_ge VAR_BAOBA_QUEST_STATE, 5, HoennSeek_EventScript_BaobaDone
	goto_if_ge VAR_BAOBA_QUEST_STATE, 1, HoennSeek_EventScript_BaobaAsk
	msgbox SafariZoneGate_SafariZoneEntrance_Text_Baoba, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_BaobaAsk::
	copyvar VAR_0x8005, VAR_BAOBA_QUEST_STATE
	special HoennSafariBaobaAreaName
	msgbox HoennSeek_Text_BaobaAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_BaobaLater
	special ChoosePartyMon
	waitstate
	lock
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, HoennSeek_EventScript_BaobaLater
	copyvar VAR_0x8005, VAR_BAOBA_QUEST_STATE
	specialvar VAR_RESULT, HoennSafariBaobaCheck
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_BaobaWrong
	msgbox HoennSeek_Text_BaobaRight, MSGBOX_DEFAULT
	goto_if_eq VAR_BAOBA_QUEST_STATE, 1, HoennSeek_EventScript_BaobaGiftBeach
	goto_if_eq VAR_BAOBA_QUEST_STATE, 2, HoennSeek_EventScript_BaobaGiftBrush
	goto_if_eq VAR_BAOBA_QUEST_STATE, 3, HoennSeek_EventScript_BaobaGiftMountain
	goto HoennSeek_EventScript_BaobaGiftCave

@ A keepsake per area; with no room, he keeps it and asks again next time
@ (the state only moves on once it's in the bag).
HoennSeek_EventScript_BaobaGiftBeach::
	msgbox HoennSeek_Text_BaobaGiftBeach, MSGBOX_DEFAULT
	giveitem ITEM_BIG_PEARL
	goto HoennSeek_EventScript_BaobaGiven

HoennSeek_EventScript_BaobaGiftBrush::
	msgbox HoennSeek_Text_BaobaGiftBrush, MSGBOX_DEFAULT
	giveitem ITEM_LEAF_STONE
	goto HoennSeek_EventScript_BaobaGiven

HoennSeek_EventScript_BaobaGiftMountain::
	msgbox HoennSeek_Text_BaobaGiftMountain, MSGBOX_DEFAULT
	giveitem ITEM_THICK_CLUB
	goto HoennSeek_EventScript_BaobaGiven

HoennSeek_EventScript_BaobaGiftCave::
	msgbox HoennSeek_Text_BaobaGiftCave, MSGBOX_DEFAULT
	giveitem ITEM_DRAGON_SCALE
	goto HoennSeek_EventScript_BaobaGiven

HoennSeek_EventScript_BaobaGiven::
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_BaobaNoRoom
	addvar VAR_BAOBA_QUEST_STATE, 1
	goto_if_ge VAR_BAOBA_QUEST_STATE, 5, HoennSeek_EventScript_BaobaFinished
	copyvar VAR_0x8005, VAR_BAOBA_QUEST_STATE
	special HoennSafariBaobaAreaName
	msgbox HoennSeek_Text_BaobaNext, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_BaobaFinished::
	msgbox HoennSeek_Text_BaobaFinished, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_BaobaNoRoom::
	msgbox HoennSeek_Text_BaobaNoRoom, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_BaobaWrong::
	copyvar VAR_0x8005, VAR_BAOBA_QUEST_STATE
	special HoennSafariBaobaAreaName
	msgbox HoennSeek_Text_BaobaWrong, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_BaobaLater::
	msgbox HoennSeek_Text_BaobaLater, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_BaobaDone::
	msgbox HoennSeek_Text_BaobaDone, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_BaobaAsk:
	.string "Ah, {PLAYER}! Did you bring a\n"
	.string "POKéMON you caught in the {STR_VAR_1}\l"
	.string "of my old SAFARI ZONE?$"

HoennSeek_Text_BaobaRight:
	.string "Oh! Oh, look at it!\p"
	.string "That's a FUCHSIA POKéMON all right.\n"
	.string "I'd know that look anywhere.$"

HoennSeek_Text_BaobaGiftBeach:
	.string "When I ran the place, I'd find\n"
	.string "these on the BEACH. Keep it.$"

HoennSeek_Text_BaobaGiftBrush:
	.string "The EXEGGCUTE in the BRUSH used to\n"
	.string "bring me these. Keep it.$"

HoennSeek_Text_BaobaGiftMountain:
	.string "A CUBONE left this by my office\n"
	.string "door once. Keep it.$"

HoennSeek_Text_BaobaGiftCave:
	.string "This came from deep in the CAVE.\n"
	.string "I've kept it for thirty years.\p"
	.string "It's yours now.$"

HoennSeek_Text_BaobaNext:
	.string "Next, would you show me one from\n"
	.string "the {STR_VAR_1}?$"

HoennSeek_Text_BaobaFinished:
	.string "All four areas!\p"
	.string "My old SAFARI ZONE is just as I\n"
	.string "left it. Thank you, {PLAYER}.$"

HoennSeek_Text_BaobaNoRoom:
	.string "Your BAG is full! Come back when\n"
	.string "you have room.$"

HoennSeek_Text_BaobaWrong:
	.string "Hmm… That one wasn't caught in\n"
	.string "the {STR_VAR_1} of the FUCHSIA\l"
	.string "SAFARI ZONE.$"

HoennSeek_Text_BaobaLater:
	.string "No hurry. Those POKéMON aren't\n"
	.string "going anywhere.$"

HoennSeek_Text_BaobaDone:
	.string "Two SAFARI ZONES, {PLAYER}!\n"
	.string "One old, one new.\p"
	.string "And both just as they should be!\n"
	.string "Ahahahaha, wonderful!$"

@ The two HM pockets in the Fuchsia Safari (Aidan, Dec 10: "things behind HMs
@ is cleaner"): the BEACH's rocky clearing, behind a CUT tree at (22,22), and
@ the CAVE's hidden pool, behind a ROCK SMASH rock in its rim at (38,25).
@ MOON STONE for the NIDORAN that live here, KING'S ROCK for the SLOWPOKE.
HoennSeek_EventScript_SafariClearingItem::
	finditem ITEM_MOON_STONE
	end

HoennSeek_EventScript_SafariPoolItem::
	finditem ITEM_KINGS_ROCK
	end
