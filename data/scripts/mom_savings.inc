@ Hoenn & Seek (Dec 3): Mom buys 15 of an item and 75 berries at a time, so her calls
@ name what she bought and how many (VAR_MOM_GIFT_ITEM / VAR_MOM_GIFT_QUANTITY), as
@ "SUPER POTION ×15" like the bag shows it (this engine's plural names come out as
@ "SUPER POTIONs" and "Persim Berries").
EventScript_MomGiftCall_Item::
	lockall
	buffernumberstring STR_VAR_1, VAR_MOM_GIFT_QUANTITY
	bufferitemname STR_VAR_2, VAR_MOM_GIFT_ITEM
	pokenavcall Mom_Text_GiftCall_Item
	waitmessage
	delay 30
	clearflag FLAG_MOM_HAS_GIFT
	releaseall
	end

EventScript_MomGiftCall_Berry::
	lockall
	buffernumberstring STR_VAR_1, VAR_MOM_GIFT_QUANTITY
	bufferitemname STR_VAR_2, VAR_MOM_GIFT_ITEM
	pokenavcall Mom_Text_GiftCall_Berry
	waitmessage
	delay 30
	clearflag FLAG_MOM_HAS_GIFT
	releaseall
	end

@ Since Dec 14 (Bryan) most of her gifts are recipes (src/hoenn_rewards.c): a mix of
@ items she lists in the call. Mom_BufferGiftList rolls the gift's seed again to name
@ them in STR_VAR_1; VAR_RESULT is TRUE when the PC was full and some went to the BAG,
@ VAR_0x8004 TRUE for a berry run. The two scripts above stay for calls a save made
@ before then.
EventScript_MomGiftCall_Mix::
	lockall
	special Mom_BufferGiftList
	goto_if_eq VAR_0x8004, TRUE, EventScript_MomGiftCall_MixBerries
	goto_if_eq VAR_RESULT, TRUE, EventScript_MomGiftCall_MixBag
	pokenavcall Mom_Text_GiftCall_Mix
	goto EventScript_MomGiftCall_MixEnd

EventScript_MomGiftCall_MixBag:
	pokenavcall Mom_Text_GiftCall_MixBag
	goto EventScript_MomGiftCall_MixEnd

EventScript_MomGiftCall_MixBerries:
	goto_if_eq VAR_RESULT, TRUE, EventScript_MomGiftCall_MixBerriesBag
	pokenavcall Mom_Text_GiftCall_MixBerries
	goto EventScript_MomGiftCall_MixEnd

EventScript_MomGiftCall_MixBerriesBag:
	pokenavcall Mom_Text_GiftCall_MixBerriesBag
EventScript_MomGiftCall_MixEnd:
	waitmessage
	delay 30
	clearflag FLAG_MOM_HAS_GIFT
	releaseall
	end

EventScript_MomGiftCall_Decoration::
	lockall
	bufferdecorationname STR_VAR_1, VAR_MOM_GIFT_ITEM
	pokenavcall Mom_Text_GiftCall_Decoration
	waitmessage
	delay 30
	clearflag FLAG_MOM_HAS_GIFT
	releaseall
	end

Mom_Text_GiftCall_Item:
	.string "MOM: Hi, sweetie!\p"
	.string "Your savings added up, so I\n"
	.string "stocked up on something nice!\p"
	.string "{STR_VAR_2} ×{STR_VAR_1}!\p"
	.string "I sent them to your PC.\n"
	.string "Take care!$"

Mom_Text_GiftCall_Berry:
	.string "MOM: Hi, sweetie!\p"
	.string "The store had a big sale on\n"
	.string "BERRIES, so I stocked up!\p"
	.string "{STR_VAR_2} ×{STR_VAR_1}!\p"
	.string "I sent them to your PC.\n"
	.string "Take care!$"

Mom_Text_GiftCall_Decoration:
	.string "MOM: Hi, sweetie!\p"
	.string "I bought a {STR_VAR_1}\n"
	.string "for your room!\p"
	.string "Check your DECORATIONS when you\n"
	.string "come home. Take care!$"

Mom_Text_GiftCall_Mix:
	.string "MOM: Hi, sweetie!\p"
	.string "Your savings added up, so I\n"
	.string "picked up a few things for you!\p"
	.string "{STR_VAR_1}\p"
	.string "I sent them to your PC.\n"
	.string "Take care!$"

Mom_Text_GiftCall_MixBag:
	.string "MOM: Hi, sweetie!\p"
	.string "Your savings added up, so I\n"
	.string "picked up a few things for you!\p"
	.string "{STR_VAR_1}\p"
	.string "Your PC was full, so some of\n"
	.string "them went in your BAG. Take care!$"

Mom_Text_GiftCall_MixBerries:
	.string "MOM: Hi, sweetie!\p"
	.string "The store had a big sale on\n"
	.string "BERRIES, so I got a mix!\p"
	.string "{STR_VAR_1}\p"
	.string "I sent them to your PC.\n"
	.string "Take care!$"

Mom_Text_GiftCall_MixBerriesBag:
	.string "MOM: Hi, sweetie!\p"
	.string "The store had a big sale on\n"
	.string "BERRIES, so I got a mix!\p"
	.string "{STR_VAR_1}\p"
	.string "Your PC was full, so some of\n"
	.string "them went in your BAG. Take care!$"
