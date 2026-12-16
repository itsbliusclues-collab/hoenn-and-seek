@ Hoenn & Seek (Dec 16, Aidan's Johto playthrough): the Pokémon you traded away
@ live with their new trainers and remember you; a Pokémon you got in a trade
@ knows its old trainer. Design: src/hoenn_trade_memory.c.

@ ---------------------------------------------------------------- the Pokémon at its new home
@ Every home map has one object running this (flag FLAG_HOENN_HIDE_TRADED_MON;
@ its species is written in when the map loads). A sound, then a box that names
@ it ("It's BUDDY, the BELLSPROUT you traded!") and says how it greets you.
HoennSeek_EventScript_TradedMon::
	lock
	faceplayer
	special HoennTradedMonTalk
	copyvar VAR_0x8008, VAR_RESULT
	callnative HoennSeek_TradedMonSound
	callstd MSGBOX_DEFAULT
	goto_if_eq VAR_0x8008, HOENN_TRADE_BOND_FAINT, HoennSeek_EventScript_TradedMonFaint
	applymovement VAR_LAST_TALKED, HoennSeek_Movement_TradedMonHeart
	waitmovement 0
	goto_if_eq VAR_0x8008, HOENN_TRADE_BOND_CLOSE, HoennSeek_EventScript_TradedMonClose
	msgbox HoennSeek_Text_TradedMonFond, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_TradedMonEnd
HoennSeek_EventScript_TradedMonClose:
	msgbox HoennSeek_Text_TradedMonClose, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_TradedMonEnd
HoennSeek_EventScript_TradedMonFaint:
	applymovement VAR_LAST_TALKED, Common_Movement_QuestionMark
	waitmovement 0
	msgbox HoennSeek_Text_TradedMonFaint, MSGBOX_DEFAULT
HoennSeek_EventScript_TradedMonEnd:
	waitmoncry
	release
	end

HoennSeek_Movement_TradedMonHeart:
	emote_heart
	delay_16
	step_end

@ Called by each trader's script right after the trade (and by KIRK's once
@ SHUCKIE is back): the Pokémon you handed over steps out beside them.
HoennSeek_EventScript_TradedMonArrives::
	specialvar VAR_RESULT, HoennTradedMonShow
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_TradedMonArrivesNone
	addobject VAR_RESULT
HoennSeek_EventScript_TradedMonArrivesNone:
	return

@ ---------------------------------------------------------------- your follower and its old trainer
@ Called first in a trader's "after" talk (and RANDY's and KIRK's while you have
@ KENYA or SHUCKIE): if the Pokémon following you came from them, they say so
@ and the talk ends here; otherwise it returns to their usual line.
HoennSeek_EventScript_TradeOwnerSeesFollower::
	specialvar VAR_RESULT, HoennTradeFollowerIsHome
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_TradeOwnerNoFollower
	msgbox HoennSeek_Text_TradeOwnerSeesFollower, MSGBOX_DEFAULT
	closemessage
	call HoennSeek_EventScript_TradedFollowerGreets
	release
	end
HoennSeek_EventScript_TradeOwnerNoFollower:
	return

@ Talking to that follower on its old trainer's map (HoennFollowerScript).
HoennSeek_EventScript_TradedFollower::
	lock
	specialvar VAR_RESULT, HoennTradeFollowerIsHome @ refills STR_VAR_1 and STR_VAR_2
	call HoennSeek_EventScript_TradedFollowerGreets
	release
	end

HoennSeek_EventScript_TradedFollowerGreets:
	playmoncry VAR_0x800A, CRY_MODE_NORMAL @ the follower's species (HoennTradeFollowerIsHome)
	applymovement OBJ_EVENT_ID_FOLLOWER, HoennSeek_Movement_TradedMonHeart
	waitmovement 0
	msgbox HoennSeek_Text_TradedFollowerGreets, MSGBOX_DEFAULT
	waitmoncry
	return

@ ---------------------------------------------------------------- texts
@ STR_VAR_3 (from HoennTradedMonTalk) is "It's BUDDY,\nthe BELLSPROUT you traded!"
@ or "It's the BELLSPROUT\nyou traded!".
HoennSeek_Text_TradedMonClose:
	.string "{STR_VAR_3}\p"
	.string "It bounds over to you and won't\n"
	.string "leave your side. It hasn't\l"
	.string "forgotten you one bit!$"

HoennSeek_Text_TradedMonFond:
	.string "{STR_VAR_3}\p"
	.string "It remembers you, and it looks\n"
	.string "happy to see you again.$"

HoennSeek_Text_TradedMonFaint:
	.string "{STR_VAR_3}\p"
	.string "It looks at you for a long moment…\n"
	.string "It seems to remember you, a little.$"

HoennSeek_Text_TradeOwnerSeesFollower:
	.string "Oh! Is that {STR_VAR_1}?\p"
	.string "It looks so happy with you.\n"
	.string "I knew it was in good hands!$"

HoennSeek_Text_TradedFollowerGreets:
	.string "{STR_VAR_1} spots its old trainer!\p"
	.string "The {STR_VAR_2} looks overjoyed to\n"
	.string "see them again.$"
