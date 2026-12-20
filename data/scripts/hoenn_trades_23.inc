@ Hoenn & Seek, region content plan part 5 (Dec 20): four in-game trades.
@
@ Each trader is an existing NPC whose map.json script now points here; their
@ old line stays as the opener (or the after line). The trades themselves are
@ rows in src/data/trade.h (INGAME_TRADE_MAGIKARP ... HOOTHOOT); what the table
@ can't say (CORPHY's CRABHAMMER, NOCTY's shiny) is HoennTradeMemoryTuneReceived
@ in src/hoenn_trade_memory.c. Each trade is once (FLAG_HOENN_TRADE_<X>_DONE),
@ and the Pokémon you gave shows up beside the trader afterwards, as every other
@ traded Pokémon does (HoennSeek_EventScript_TradedMonArrives).
@
@   VERMILION House 1: the FISHING DUDE, his SALESMAN MAGIKARP for a GOLDEEN.
@   RUSTBORO House 3:  the nickname man, CORPHY the CORPHISH for a LOTAD.
@   SOOTOPOLIS House 4: the diver's wife, SWEETIE the LUVDISC (HEART SCALE) for a WAILMER.
@   VIOLET House 2:    the food-name girl, NOCTY the shiny HOOTHOOT for a SPEAROW.

@ ---------------------------------------------------------------- VERMILION: MAGIKARP
HoennSeek_EventScript_TradeFishingDude::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_TRADE_MAGIKARP_DONE, HoennSeek_EventScript_TradeFishingDudeDone
	msgbox VermilionCity_House1_Text_FishingDude, MSGBOX_DEFAULT
	ingame_trade INGAME_TRADE_MAGIKARP, HoennSeek_Text_TradeFishingDudeAsk, HoennSeek_EventScript_TradeFishingDudeNo, HoennSeek_EventScript_TradeFishingDudeWrong, HoennSeek_Text_TradeFishingDudeThanks
	setflag FLAG_HOENN_TRADE_MAGIKARP_DONE
	call HoennSeek_EventScript_TradedMonArrives
	release
	end

HoennSeek_EventScript_TradeFishingDudeNo::
	msgbox HoennSeek_Text_TradeFishingDudeNo, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_TradeFishingDudeWrong::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox HoennSeek_Text_TradeFishingDudeWrong, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_TradeFishingDudeDone::
	call HoennSeek_EventScript_TradeOwnerSeesFollower
	msgbox HoennSeek_Text_TradeFishingDudeAfter, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_TradeFishingDudeAsk:
	.string "Say, I named my MAGIKARP SALESMAN.\n"
	.string "I bought him from one, years ago.\p"
	.string "He's strong, but I've always wanted\n"
	.string "a GOLDEEN for my tank.\p"
	.string "Would you trade me a {STR_VAR_1}\n"
	.string "for my {STR_VAR_2}?$"

HoennSeek_Text_TradeFishingDudeThanks:
	.string "A {STR_VAR_1}! Look at those fins!\p"
	.string "SALESMAN, you show the world\n"
	.string "what a MAGIKARP can do!$"

HoennSeek_Text_TradeFishingDudeNo:
	.string "No? Well, the offer stands.\n"
	.string "A fisher is a patient man.$"

HoennSeek_Text_TradeFishingDudeWrong:
	.string "That's no {STR_VAR_1}, friend.\n"
	.string "I'd know one from a mile off.$"

HoennSeek_Text_TradeFishingDudeAfter:
	.string "My GOLDEEN loves its new tank.\p"
	.string "SALESMAN was a good fish.\n"
	.string "Is he behaving for you?$"

@ ---------------------------------------------------------------- RUSTBORO: CORPHISH
HoennSeek_EventScript_TradeNicknameMan::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_TRADE_CORPHISH_DONE, HoennSeek_EventScript_TradeNicknameManDone
	msgbox RustboroCity_House3_Text_IGivePerfectlySuitedNicknames, MSGBOX_DEFAULT
	ingame_trade INGAME_TRADE_CORPHISH, HoennSeek_Text_TradeNicknameManAsk, HoennSeek_EventScript_TradeNicknameManNo, HoennSeek_EventScript_TradeNicknameManWrong, HoennSeek_Text_TradeNicknameManThanks
	setflag FLAG_HOENN_TRADE_CORPHISH_DONE
	call HoennSeek_EventScript_TradedMonArrives
	release
	end

HoennSeek_EventScript_TradeNicknameManNo::
	msgbox HoennSeek_Text_TradeNicknameManNo, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_TradeNicknameManWrong::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox HoennSeek_Text_TradeNicknameManWrong, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_TradeNicknameManDone::
	call HoennSeek_EventScript_TradeOwnerSeesFollower
	msgbox HoennSeek_Text_TradeNicknameManAfter, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_TradeNicknameManAsk:
	.string "Take my CORPHISH, CORPHY.\n"
	.string "A perfectly suited name!\p"
	.string "He snaps his claws all day, and\n"
	.string "he hits hard with CRABHAMMER.\p"
	.string "Now I'd love a {STR_VAR_1}. Such a\n"
	.string "cheerful POKéMON!\p"
	.string "Will you trade me a {STR_VAR_1}\n"
	.string "for my {STR_VAR_2}?$"

HoennSeek_Text_TradeNicknameManThanks:
	.string "A {STR_VAR_1}! And a fine one.\n"
	.string "I'll treasure it.\p"
	.string "CORPHY, you mind your claws!$"

HoennSeek_Text_TradeNicknameManNo:
	.string "No? Pity. Come back if you\n"
	.string "change your mind.$"

HoennSeek_Text_TradeNicknameManWrong:
	.string "That's not a {STR_VAR_1}!\n"
	.string "The name wouldn't fit at all.$"

HoennSeek_Text_TradeNicknameManAfter:
	.string "My LOTAD and I get along\n"
	.string "just splendidly.\p"
	.string "Is CORPHY still snapping at\n"
	.string "everything in sight?$"

@ ---------------------------------------------------------------- SOOTOPOLIS: LUVDISC
HoennSeek_EventScript_TradeDiverWife::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_TRADE_LUVDISC_DONE, HoennSeek_EventScript_TradeDiverWifeDone
	msgbox SootopolisCity_House4_Text_StrollUnderwaterWithPokemon, MSGBOX_DEFAULT
	ingame_trade INGAME_TRADE_LUVDISC, HoennSeek_Text_TradeDiverWifeAsk, HoennSeek_EventScript_TradeDiverWifeNo, HoennSeek_EventScript_TradeDiverWifeWrong, HoennSeek_Text_TradeDiverWifeThanks
	setflag FLAG_HOENN_TRADE_LUVDISC_DONE
	call HoennSeek_EventScript_TradedMonArrives
	release
	end

HoennSeek_EventScript_TradeDiverWifeNo::
	msgbox HoennSeek_Text_TradeDiverWifeNo, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_TradeDiverWifeWrong::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox HoennSeek_Text_TradeDiverWifeWrong, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_TradeDiverWifeDone::
	call HoennSeek_EventScript_TradeOwnerSeesFollower
	msgbox HoennSeek_Text_TradeDiverWifeAfter, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_TradeDiverWifeAsk:
	.string "My LUVDISC, SWEETIE, is lovely,\n"
	.string "but she's too small to carry me.\p"
	.string "A {STR_VAR_1} could take me all\n"
	.string "the way down to the ruins.\p"
	.string "SWEETIE found a HEART SCALE on\n"
	.string "the seabed. She'd bring it along.\p"
	.string "Would you trade me a {STR_VAR_1}\n"
	.string "for my {STR_VAR_2}?$"

HoennSeek_Text_TradeDiverWifeThanks:
	.string "A {STR_VAR_1}! We'll dive together\n"
	.string "this very evening!\p"
	.string "SWEETIE, be good, dear!$"

HoennSeek_Text_TradeDiverWifeNo:
	.string "Oh well. The sea will still be\n"
	.string "there tomorrow.$"

HoennSeek_Text_TradeDiverWifeWrong:
	.string "Oh, that's not a {STR_VAR_1}.\n"
	.string "I'd need one big enough to ride.$"

HoennSeek_Text_TradeDiverWifeAfter:
	.string "My WAILMER and I swim every\n"
	.string "evening now. It's beautiful.\p"
	.string "How is SWEETIE?$"

@ ---------------------------------------------------------------- VIOLET: HOOTHOOT
HoennSeek_EventScript_TradeFoodNameGirl::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_TRADE_HOOTHOOT_DONE, HoennSeek_EventScript_TradeFoodNameGirlDone
	msgbox VioletCity_NicknameHouse_Text_Lass, MSGBOX_DEFAULT
	ingame_trade INGAME_TRADE_HOOTHOOT, HoennSeek_Text_TradeFoodNameGirlAsk, HoennSeek_EventScript_TradeFoodNameGirlNo, HoennSeek_EventScript_TradeFoodNameGirlWrong, HoennSeek_Text_TradeFoodNameGirlThanks
	setflag FLAG_HOENN_TRADE_HOOTHOOT_DONE
	call HoennSeek_EventScript_TradedMonArrives
	release
	end

HoennSeek_EventScript_TradeFoodNameGirlNo::
	msgbox HoennSeek_Text_TradeFoodNameGirlNo, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_TradeFoodNameGirlWrong::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox HoennSeek_Text_TradeFoodNameGirlWrong, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_TradeFoodNameGirlDone::
	call HoennSeek_EventScript_TradeOwnerSeesFollower
	msgbox HoennSeek_Text_TradeFoodNameGirlAfter, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_TradeFoodNameGirlAsk:
	.string "I have a HOOTHOOT too, but she\n"
	.string "doesn't fit my names at all.\p"
	.string "Her feathers are an odd color, and\n"
	.string "she only wakes up at night, so\l"
	.string "I named her NOCTY. Not a food!\p"
	.string "I want a {STR_VAR_1}. It would\n"
	.string "look so cute next to STRAWBERRY!\p"
	.string "Will you trade me a {STR_VAR_1}\n"
	.string "for my {STR_VAR_2}?$"

HoennSeek_Text_TradeFoodNameGirlThanks:
	.string "A {STR_VAR_1}! Hello, cutie!\p"
	.string "NOCTY, stay up as late as you like!$"

HoennSeek_Text_TradeFoodNameGirlNo:
	.string "Aww. STRAWBERRY wanted a\n"
	.string "friend, too.$"

HoennSeek_Text_TradeFoodNameGirlWrong:
	.string "Silly! That isn't a\n"
	.string "{STR_VAR_1} at all!$"

HoennSeek_Text_TradeFoodNameGirlAfter:
	.string "STRAWBERRY and my SPEAROW are\n"
	.string "best friends now!\p"
	.string "Does NOCTY still stay up all night?$"
