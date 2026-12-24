@ Hoenn & Seek 2.3: the Kanto stories (Brock, Dec 11; the plan is hoenn-docs/2.3-stories/).
@ Each story's flags are in constants/hoenn_events_2_3.h, its journal entry (with a step
@ for each part of it) in data/hoenn/journal.json, and what scripts can't do in
@ src/hoenn_stories.c (HoennUpdateStories puts each story's people where it says on
@ every map load). Story trainers follow your progress like JENNY's grunts.

@ ==================================================================== line 1
@ CELADON / SAFFRON: K17, K19, K20, K22.

@ ---------------------------------------------------------------- K17
@ The EEVEE who won't evolve (from "The Battling Eevee Brothers"). CELADON MANSION
@ 2F: the eldest brother (VAPOREON) and TOMMY, the youngest (EEVEE). TOMMY asks you
@ to meet him on ROUTE 7, where the middle brothers (JOLTEON, FLAREON) train; you and
@ he beat them in a partner double. Back home the eldest says why they pushed.
@ VAR_HOENN_STORY_EEVEE: 0 not met, 1 on ROUTE 7, 2 won.

HoennSeek_EventScript_EeveeEldest::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_EEVEE_DONE, HoennSeek_EventScript_EeveeEldestAfter
	goto_if_ge VAR_HOENN_STORY_EEVEE, HOENN_EEVEE_WON, HoennSeek_EventScript_EeveeEldestReward
	goto_if_eq VAR_HOENN_STORY_EEVEE, HOENN_EEVEE_ON_ROUTE7, HoennSeek_EventScript_EeveeEldestWaiting
	msgbox HoennSeek_Text_EeveeEldestIntro, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_EeveeEldestWaiting:
	msgbox HoennSeek_Text_EeveeEldestWaiting, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_EeveeEldestReward:
	msgbox HoennSeek_Text_EeveeEldestTwist, MSGBOX_DEFAULT
	giveitem ITEM_EVERSTONE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	giveitem ITEM_EVIOLITE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	setflag FLAG_HOENN_EEVEE_DONE
	msgbox HoennSeek_Text_EeveeEldestGift, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_EeveeEldestAfter:
	msgbox HoennSeek_Text_EeveeEldestAfter, MSGBOX_DEFAULT
	release
	end

@ TOMMY at home: before ROUTE 7 (state 0) and after the win.
HoennSeek_EventScript_EeveeYoungest::
	lock
	faceplayer
	goto_if_ge VAR_HOENN_STORY_EEVEE, HOENN_EEVEE_WON, HoennSeek_EventScript_EeveeYoungestAfter
	msgbox HoennSeek_Text_EeveeYoungestIntro, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_EEVEE, HOENN_EEVEE_ON_ROUTE7
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_EEVEE_YOUNGEST_HOME
	removeobject LOCALID_HOENN_EEVEE_YOUNGEST_HOME_MON
	setflag FLAG_HOENN_HIDE_EEVEE_YOUNGEST_HOME
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

HoennSeek_EventScript_EeveeYoungestAfter:
	msgbox HoennSeek_Text_EeveeYoungestAfter, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_EeveeMiddleHome::
	lock
	faceplayer
	msgbox HoennSeek_Text_EeveeMiddleHome, MSGBOX_DEFAULT
	release
	end

@ ROUTE 7: the middle brothers just talk; TOMMY starts the battle.
HoennSeek_EventScript_EeveeRoute7Brother::
	lock
	faceplayer
	msgbox HoennSeek_Text_EeveeRoute7Brother, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_EeveeRoute7::
	lock
	faceplayer
	msgbox HoennSeek_Text_EeveeRoute7Ready, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_EeveeRoute7Later
	msgbox HoennSeek_Text_EeveeRoute7Choose, MSGBOX_DEFAULT
	special SavePlayerParty
	fadescreen FADE_TO_BLACK
	special ChooseHalfPartyForBattle
	waitstate
	goto_if_ne VAR_RESULT, 0, HoennSeek_EventScript_EeveeRoute7Battle
	special LoadPlayerParty
	goto HoennSeek_EventScript_EeveeRoute7Later

HoennSeek_EventScript_EeveeRoute7Later:
	msgbox HoennSeek_Text_EeveeRoute7Later, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_EeveeRoute7Battle:
	multi_2_vs_2 TRAINER_ANDRES_2, HoennSeek_Text_EeveeJolteonDefeat, TRAINER_ANDRES_3, HoennSeek_Text_EeveeFlareonDefeat, PARTNER_EEVEE_BROTHER
	switch VAR_RESULT
	case B_OUTCOME_WON, HoennSeek_EventScript_EeveeRoute7Won
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	waitstate

HoennSeek_EventScript_EeveeRoute7Won:
	setvar VAR_HOENN_STORY_EEVEE, HOENN_EEVEE_WON
	msgbox HoennSeek_Text_EeveeRoute7Won, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_EEVEE_R7_YOUNGEST
	removeobject LOCALID_HOENN_EEVEE_R7_EEVEE
	removeobject LOCALID_HOENN_EEVEE_R7_JOLTEON_BRO
	removeobject LOCALID_HOENN_EEVEE_R7_JOLTEON
	removeobject LOCALID_HOENN_EEVEE_R7_FLAREON_BRO
	removeobject LOCALID_HOENN_EEVEE_R7_FLAREON
	setflag FLAG_HOENN_HIDE_EEVEE_ROUTE7
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

@ Shared: a story reward that didn't fit in the bag (nothing is marked done).
HoennSeek_EventScript_StoryBagFull::
	msgbox HoennSeek_Text_StoryBagFull, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_StoryBagFull:
	.string "Oh, your BAG is full.\n"
	.string "Come back when you've made room.$"

HoennSeek_Text_EeveeEldestIntro:
	.string "My youngest brother, TOMMY, won't\n"
	.string "let his EEVEE evolve.\p"
	.string "We've each got a stone for it.\n"
	.string "WATER, THUNDER, FIRE… his pick!\p"
	.string "But he just hugs that EEVEE and\n"
	.string "says it's fine the way it is.$"

HoennSeek_Text_EeveeEldestWaiting:
	.string "TOMMY ran off to ROUTE 7, where\n"
	.string "the other two train?\p"
	.string "He wants to beat them with an\n"
	.string "EEVEE? Good luck to him…$"

HoennSeek_Text_EeveeEldestTwist:
	.string "TOMMY beat them? With you, and\n"
	.string "with EEVEE as it is?\p"
	.string "… … …\p"
	.string "You know, we never cared what\n"
	.string "it turned into.\p"
	.string "We only wanted it strong enough\n"
	.string "to keep our little brother safe.\p"
	.string "Looks like it already is.\n"
	.string "Here, these are for you.$"

HoennSeek_Text_EeveeEldestGift:
	.string "An EVERSTONE stops a POKéMON\n"
	.string "from evolving.\p"
	.string "An EVIOLITE makes one that can\n"
	.string "still evolve much sturdier.\p"
	.string "That's what TOMMY figured out\n"
	.string "long before we did.$"

HoennSeek_Text_EeveeEldestAfter:
	.string "We put the stones away.\n"
	.string "TOMMY's EEVEE stays an EEVEE.$"

HoennSeek_Text_EeveeYoungestIntro:
	.string "TOMMY: My brothers keep telling\n"
	.string "me to evolve my EEVEE.\p"
	.string "But EEVEE likes being EEVEE!\n"
	.string "And I like it the way it is.\p"
	.string "I'm going to show them it's\n"
	.string "strong enough already.\p"
	.string "My middle brothers train on\n"
	.string "ROUTE 7. Will you come with me?\p"
	.string "I'll meet you there!$"

HoennSeek_Text_EeveeYoungestAfter:
	.string "TOMMY: We did it, EEVEE!\n"
	.string "Thanks for battling with us!$"

HoennSeek_Text_EeveeMiddleHome:
	.string "You and TOMMY beat us fair and\n"
	.string "square. That EEVEE's tough!$"

HoennSeek_Text_EeveeRoute7Brother:
	.string "TOMMY wants to battle us with an\n"
	.string "EEVEE? Go on, talk to him.$"

HoennSeek_Text_EeveeRoute7Ready:
	.string "TOMMY: You came! My brothers will\n"
	.string "take us both on in a double.\p"
	.string "Are you ready?$"

HoennSeek_Text_EeveeRoute7Choose:
	.string "TOMMY: Pick three POKéMON to\n"
	.string "battle with me and EEVEE!$"

HoennSeek_Text_EeveeRoute7Later:
	.string "TOMMY: Okay, I'll wait here.\n"
	.string "EEVEE and I will keep practicing!$"

HoennSeek_Text_EeveeJolteonDefeat:
	.string "KENJI: That EEVEE…\n"
	.string "It's faster than I thought!$"

HoennSeek_Text_EeveeFlareonDefeat:
	.string "SHIN: Okay, okay!\n"
	.string "You made your point, TOMMY.$"

HoennSeek_Text_EeveeRoute7Won:
	.string "TOMMY: We won! EEVEE, we won!\p"
	.string "KENJI: Let's go home. Our big\n"
	.string "brother should hear about this.\p"
	.string "TOMMY: Come with us, {PLAYER}!\n"
	.string "CELADON MANSION, second floor!$"

@ ---------------------------------------------------------------- K19
@ COPYCAT's DITTO (from "Ditto's Mysterious Mansion"): it copies anything but keeps
@ its dot eyes. Show it five POKéMON with big faces (HoennDittoShowFace marks the
@ first new one in your party each time, src/hoenn_stories.c); after the fifth it
@ gets a face right.

HoennSeek_EventScript_CopycatDitto::
	lock
	faceplayer
	playmoncry SPECIES_DITTO, CRY_MODE_NORMAL
	goto_if_set FLAG_HOENN_DITTO_DONE, HoennSeek_EventScript_CopycatDittoAfter
	goto_if_set FLAG_HOENN_DITTO_TOLD, HoennSeek_EventScript_CopycatDittoStudy
	msgbox HoennSeek_Text_CopycatDittoFirst, MSGBOX_DEFAULT
	setflag FLAG_HOENN_DITTO_TOLD
HoennSeek_EventScript_CopycatDittoStudy:
	setvar VAR_0x8008, FALSE @ TRUE once it has studied a face this time
HoennSeek_EventScript_CopycatDittoNext:
	specialvar VAR_RESULT, HoennDittoShowFace
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_CopycatDittoNoFace
	setvar VAR_0x8008, TRUE
	msgbox HoennSeek_Text_CopycatDittoStudies, MSGBOX_DEFAULT
	specialvar VAR_RESULT, HoennDittoFacesSeen
	goto_if_lt VAR_RESULT, HOENN_DITTO_FACES, HoennSeek_EventScript_CopycatDittoNext
	msgbox HoennSeek_Text_CopycatDittoGotIt, MSGBOX_DEFAULT
	giveitem ITEM_METAL_POWDER
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	giveitem ITEM_TM123
	setflag FLAG_HOENN_DITTO_DONE
	msgbox HoennSeek_Text_CopycatDittoGift, MSGBOX_DEFAULT
	waitmoncry
	release
	end

HoennSeek_EventScript_CopycatDittoNoFace:
	goto_if_eq VAR_0x8008, TRUE, HoennSeek_EventScript_CopycatDittoStudied
	msgbox HoennSeek_Text_CopycatDittoNoFace, MSGBOX_DEFAULT
	waitmoncry
	release
	end

HoennSeek_EventScript_CopycatDittoStudied:
	msgbox HoennSeek_Text_CopycatDittoStudied, MSGBOX_DEFAULT
	waitmoncry
	release
	end

HoennSeek_EventScript_CopycatDittoAfter:
	msgbox HoennSeek_Text_CopycatDittoAfter, MSGBOX_DEFAULT
	waitmoncry
	release
	end

HoennSeek_Text_CopycatDittoFirst:
	.string "DITTO transformed into the\n"
	.string "CLEFAIRY DOLL on the shelf…\p"
	.string "…but it kept its own little dot\n"
	.string "eyes. It looks embarrassed.\p"
	.string "It's peering at your POKé BALLS.\n"
	.string "It wants to study a real face!$"

HoennSeek_Text_CopycatDittoStudies:
	.string "DITTO stared at {STR_VAR_1}'s\n"
	.string "face for a long, long time…$"

HoennSeek_Text_CopycatDittoStudied:
	.string "DITTO tried that face… Almost!\n"
	.string "It still needs more practice.$"

HoennSeek_Text_CopycatDittoNoFace:
	.string "DITTO looked over your POKéMON,\n"
	.string "but didn't see a face it liked.\p"
	.string "It seems to want POKéMON with big,\n"
	.string "famous faces.$"

HoennSeek_Text_CopycatDittoGotIt:
	.string "DITTO wobbled… and turned into\n"
	.string "a perfect copy of you!\p"
	.string "Face and all!\p"
	.string "It turned back and pushed some\n"
	.string "things it had hidden toward you.$"

HoennSeek_Text_CopycatDittoGift:
	.string "A METAL POWDER makes DITTO much\n"
	.string "harder to hurt.\p"
	.string "MAGIC COAT bounces moves back.\n"
	.string "Just like a good copycat!$"

HoennSeek_Text_CopycatDittoAfter:
	.string "DITTO keeps copying your face.\n"
	.string "It's very proud of itself.$"

@ ---------------------------------------------------------------- K20
@ The night the town fell asleep (from "Hypno's Naptime"). At night three of
@ SAFFRON's children sleepwalk in the street. A tired father's HYPNO helped them
@ sleep too well; beat it to break the trance, wake each child, and the father
@ thanks you. Everyone's out only at night until it's over (HoennUpdateStories).

HoennSeek_EventScript_HypnoKid1::
	lock
	call HoennSeek_EventScript_HypnoKidTalk
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryRelease
	setflag FLAG_HOENN_HYPNO_WOKE_1
	goto HoennSeek_EventScript_HypnoKidWoke

HoennSeek_EventScript_HypnoKid2::
	lock
	call HoennSeek_EventScript_HypnoKidTalk
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryRelease
	setflag FLAG_HOENN_HYPNO_WOKE_2
	goto HoennSeek_EventScript_HypnoKidWoke

HoennSeek_EventScript_HypnoKid3::
	lock
	call HoennSeek_EventScript_HypnoKidTalk
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryRelease
	setflag FLAG_HOENN_HYPNO_WOKE_3
	goto HoennSeek_EventScript_HypnoKidWoke

@ VAR_RESULT = TRUE once the trance is broken (the child wakes up).
HoennSeek_EventScript_HypnoKidTalk:
	setflag FLAG_HOENN_HYPNO_TOLD
	goto_if_defeated TRAINER_BENJAMIN_2, HoennSeek_EventScript_HypnoKidCanWake
	msgbox HoennSeek_Text_HypnoKidAsleep, MSGBOX_DEFAULT
	setvar VAR_RESULT, FALSE
	return

HoennSeek_EventScript_HypnoKidCanWake:
	faceplayer
	msgbox HoennSeek_Text_HypnoKidWakes, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

HoennSeek_EventScript_HypnoKidWoke:
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

HoennSeek_EventScript_StoryRelease::
	release
	end

HoennSeek_EventScript_HypnoFather::
	lock
	faceplayer
	setflag FLAG_HOENN_HYPNO_TOLD
	goto_if_defeated TRAINER_BENJAMIN_2, HoennSeek_EventScript_HypnoFatherBeaten
	msgbox HoennSeek_Text_HypnoFatherIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_BENJAMIN_2, HoennSeek_Text_HypnoFatherDefeat
	msgbox HoennSeek_Text_HypnoFatherAfterBattle, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_HypnoFatherBeaten:
	goto_if_unset FLAG_HOENN_HYPNO_WOKE_1, HoennSeek_EventScript_HypnoFatherWaiting
	goto_if_unset FLAG_HOENN_HYPNO_WOKE_2, HoennSeek_EventScript_HypnoFatherWaiting
	goto_if_unset FLAG_HOENN_HYPNO_WOKE_3, HoennSeek_EventScript_HypnoFatherWaiting
	msgbox HoennSeek_Text_HypnoFatherThanks, MSGBOX_DEFAULT
	giveitem ITEM_TM105
	setflag FLAG_HOENN_HYPNO_DONE
	msgbox HoennSeek_Text_HypnoFatherGoodnight, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_HYPNO_FATHER
	removeobject LOCALID_HOENN_HYPNO_MON
	setflag FLAG_HOENN_HIDE_HYPNO_FATHER
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

HoennSeek_EventScript_HypnoFatherWaiting:
	msgbox HoennSeek_Text_HypnoFatherWaiting, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_HypnoKidAsleep:
	.string "Zzz… Swing… swing…\p"
	.string "The child is sleepwalking, eyes\n"
	.string "shut tight. They won't wake up!$"

HoennSeek_Text_HypnoKidWakes:
	.string "{PLAYER} gently shook the child.\p"
	.string "Huh? Why am I outside?\n"
	.string "I want to go home to bed!$"

HoennSeek_Text_HypnoFatherIntro:
	.string "Yawn… Oh no. The kids are\n"
	.string "walking around asleep again.\p"
	.string "My HYPNO helped my little one\n"
	.string "fall asleep. Then the neighbors'\l"
	.string "kids too. It worked too well!\p"
	.string "Now it won't stop swinging.\n"
	.string "Please, battle us. Snap it out!$"

HoennSeek_Text_HypnoFatherDefeat:
	.string "HYPNO dropped its pendulum!\n"
	.string "The trance is broken!$"

HoennSeek_Text_HypnoFatherAfterBattle:
	.string "Thank you! The kids should wake\n"
	.string "up now if someone shakes them.\p"
	.string "I'm too tired to chase them all.\n"
	.string "Could you wake them for me?$"

HoennSeek_Text_HypnoFatherWaiting:
	.string "There are still kids out in the\n"
	.string "street. Please wake them up!$"

HoennSeek_Text_HypnoFatherThanks:
	.string "All the kids are home in bed?\n"
	.string "You're a lifesaver!\p"
	.string "Here. My HYPNO knows this trick\n"
	.string "too well. Maybe yours will like it.$"

HoennSeek_Text_HypnoFatherGoodnight:
	.string "No more bedtime help for us.\n"
	.string "Goodnight, {PLAYER}!$"

@ ---------------------------------------------------------------- K22
@ Two schools, one street (from "Showdown at Dark City"). After SABRINA is beaten,
@ two of the FIGHTING DOJO's BLACK BELTs and two of SABRINA's PSYCHICs fight in the
@ street outside, each side wanting you to beat the other. Beat all four; then the
@ KARATE KING and SABRINA meet at the DOJO MASTER's house and agree to a joint class.

HoennSeek_EventScript_SchoolDojo1::
	lock
	faceplayer
	setflag FLAG_HOENN_SCHOOLS_TOLD
	goto_if_defeated TRAINER_BENJAMIN_3, HoennSeek_EventScript_SchoolsAfter
	msgbox HoennSeek_Text_SchoolDojoIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_BENJAMIN_3, HoennSeek_Text_SchoolDojoDefeat
	goto HoennSeek_EventScript_SchoolsAfter

HoennSeek_EventScript_SchoolDojo2::
	lock
	faceplayer
	setflag FLAG_HOENN_SCHOOLS_TOLD
	goto_if_defeated TRAINER_BERNIE_2, HoennSeek_EventScript_SchoolsAfter
	msgbox HoennSeek_Text_SchoolDojoIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_BERNIE_2, HoennSeek_Text_SchoolDojoDefeat
	goto HoennSeek_EventScript_SchoolsAfter

HoennSeek_EventScript_SchoolGym1::
	lock
	faceplayer
	setflag FLAG_HOENN_SCHOOLS_TOLD
	goto_if_defeated TRAINER_BERNIE_3, HoennSeek_EventScript_SchoolsAfter
	msgbox HoennSeek_Text_SchoolGymIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_BERNIE_3, HoennSeek_Text_SchoolGymDefeat
	goto HoennSeek_EventScript_SchoolsAfter

HoennSeek_EventScript_SchoolGym2::
	lock
	faceplayer
	setflag FLAG_HOENN_SCHOOLS_TOLD
	goto_if_defeated TRAINER_BROOKE_2, HoennSeek_EventScript_SchoolsAfter
	msgbox HoennSeek_Text_SchoolGymIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_BROOKE_2, HoennSeek_Text_SchoolGymDefeat
	goto HoennSeek_EventScript_SchoolsAfter

HoennSeek_EventScript_SchoolsAfter:
	specialvar VAR_RESULT, HoennSchoolsAllBeaten
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_SchoolsAllBeaten
	msgbox HoennSeek_Text_SchoolsKeepGoing, MSGBOX_DEFAULT
	release
	end

@ The student turns to look toward the DOJO MASTER's house (south). Moving the one
@ you talked to also keeps gen_hoenn_peoples_pokemon.py from giving them a pet.
HoennSeek_EventScript_SchoolsAllBeaten:
	msgbox HoennSeek_Text_SchoolsAllBeaten, MSGBOX_DEFAULT
	applymovement VAR_LAST_TALKED, Common_Movement_FaceDown
	waitmovement 0
	release
	end

@ The DOJO MASTER's house: either of them starts the scene.
HoennSeek_EventScript_SchoolsMeeting::
	lock
	faceplayer
	msgbox HoennSeek_Text_SchoolsMeeting, MSGBOX_DEFAULT
	turnobject LOCALID_HOENN_SCHOOLS_KING, DIR_EAST
	turnobject LOCALID_HOENN_SCHOOLS_SABRINA, DIR_WEST
	msgbox HoennSeek_Text_SchoolsHandshake, MSGBOX_DEFAULT
	giveitem ITEM_BLACK_BELT
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	giveitem ITEM_TM109
	setflag FLAG_HOENN_SCHOOLS_DONE
	msgbox HoennSeek_Text_SchoolsGift, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_SCHOOLS_KING
	removeobject LOCALID_HOENN_SCHOOLS_SABRINA
	setflag FLAG_HOENN_HIDE_SCHOOLS_MEETING
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

HoennSeek_Text_SchoolDojoIntro:
	.string "Hey, you! Those PSYCHICs say a\n"
	.string "bent spoon beats a strong fist.\p"
	.string "Prove you're tough enough to\n"
	.string "take their side!$"

HoennSeek_Text_SchoolDojoDefeat:
	.string "Oof! A real fighter!$"

HoennSeek_Text_SchoolGymIntro:
	.string "I foresaw you'd come. The DOJO\n"
	.string "says the mind is weak.\p"
	.string "Show me your strength, then\n"
	.string "go teach those brutes!$"

HoennSeek_Text_SchoolGymDefeat:
	.string "I didn't foresee that…$"

HoennSeek_Text_SchoolsKeepGoing:
	.string "Beat the other side's best, and\n"
	.string "then we'll see who's right!$"

HoennSeek_Text_SchoolsAllBeaten:
	.string "You beat both sides?\n"
	.string "Then nobody's right…\p"
	.string "{NARRATION}The KARATE KING and SABRINA want\n"
	.string "to talk. At the DOJO MASTER's\l"
	.string "house, by the POKéMON CENTER.$"

HoennSeek_Text_SchoolsMeeting:
	.string "KARATE KING: So you're the one\n"
	.string "who beat my students AND hers.\p"
	.string "SABRINA: Strength without a mind\n"
	.string "to guide it is just noise.\p"
	.string "KARATE KING: And a mind with no\n"
	.string "strength behind it is a dream!\p"
	.string "… … …\p"
	.string "SABRINA: Then perhaps each needs\n"
	.string "the other.$"

HoennSeek_Text_SchoolsHandshake:
	.string "{NARRATION}The KARATE KING and SABRINA\n"
	.string "shook hands.\p"
	.string "KARATE KING: A joint class, every\n"
	.string "week. No more fights in the street!\p"
	.string "SABRINA: You brought us here.\n"
	.string "These are from both of us.$"

HoennSeek_Text_SchoolsGift:
	.string "KARATE KING: A BLACK BELT, to power\n"
	.string "up fighting moves.\p"
	.string "SABRINA: And VACUUM WAVE. It always\n"
	.string "strikes first, like a good mind.$"

@ ================================================================ LAVENDER (line 2)
@ K8 A home for everyone: on SUNDAYS a CELADON family waits at MR. FUJI's house;
@ you pick one of three Pokémon for them. One family a week, four in all
@ (src/hoenn_stories.c places them). Each picks a FRIEND BALL; after the
@ fourth, FUJI's granddaughter gives a POWER BAND and a SLOWPOKE DOLL.

@ FUJI's granddaughter (LavenderTown_House1_hns's girl).
HoennSeek_EventScript_FujiGranddaughter::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_FAMILIES_DONE, HoennSeek_EventScript_FujiGranddaughterAfter
	goto_if_set FLAG_HOENN_FAMILIES_TOLD, HoennSeek_EventScript_FujiGranddaughterWeek
	msgbox HoennSeek_Text_FujiGranddaughterIntro, MSGBOX_DEFAULT
	setflag FLAG_HOENN_FAMILIES_TOLD
	release
	end

HoennSeek_EventScript_FujiGranddaughterWeek:
	buffernumberstring STR_VAR_1, VAR_HOENN_STORY_FAMILIES
	msgbox HoennSeek_Text_FujiGranddaughterWeek, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_FujiGranddaughterAfter:
	msgbox HoennSeek_Text_FujiGranddaughterAfter, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_FamilyVisit1::
	lock
	faceplayer
	msgbox HoennSeek_Text_FamilyOldManIntro, MSGBOX_DEFAULT
	message HoennSeek_Text_FamilyWhich
	waitmessage
	dynmultichoice 18, 5, TRUE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_FamilyOldManPick1, HoennSeek_Text_FamilyOldManPick2, HoennSeek_Text_FamilyOldManPick3
	copyvar VAR_0x8004, VAR_RESULT
	addvar VAR_0x8004, 1
	switch VAR_0x8004
	case 1, HoennSeek_EventScript_FamilyOldManReact1
	case 2, HoennSeek_EventScript_FamilyOldManReact2
	msgbox HoennSeek_Text_FamilyOldManReact3, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_FamilyAdopt
HoennSeek_EventScript_FamilyOldManReact1:
	msgbox HoennSeek_Text_FamilyOldManReact1, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_FamilyAdopt
HoennSeek_EventScript_FamilyOldManReact2:
	msgbox HoennSeek_Text_FamilyOldManReact2, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_FamilyAdopt

HoennSeek_EventScript_FamilyVisit2::
	lock
	faceplayer
	msgbox HoennSeek_Text_FamilyMotherIntro, MSGBOX_DEFAULT
	message HoennSeek_Text_FamilyWhich
	waitmessage
	dynmultichoice 18, 5, TRUE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_FamilyMotherPick1, HoennSeek_Text_FamilyMotherPick2, HoennSeek_Text_FamilyMotherPick3
	copyvar VAR_0x8004, VAR_RESULT
	addvar VAR_0x8004, 1
	switch VAR_0x8004
	case 1, HoennSeek_EventScript_FamilyMotherReact1
	case 2, HoennSeek_EventScript_FamilyMotherReact2
	msgbox HoennSeek_Text_FamilyMotherReact3, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_FamilyAdopt
HoennSeek_EventScript_FamilyMotherReact1:
	msgbox HoennSeek_Text_FamilyMotherReact1, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_FamilyAdopt
HoennSeek_EventScript_FamilyMotherReact2:
	msgbox HoennSeek_Text_FamilyMotherReact2, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_FamilyAdopt

HoennSeek_EventScript_FamilyVisit3::
	lock
	faceplayer
	msgbox HoennSeek_Text_FamilyRunnerIntro, MSGBOX_DEFAULT
	message HoennSeek_Text_FamilyWhich
	waitmessage
	dynmultichoice 18, 5, TRUE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_FamilyRunnerPick1, HoennSeek_Text_FamilyRunnerPick2, HoennSeek_Text_FamilyRunnerPick3
	copyvar VAR_0x8004, VAR_RESULT
	addvar VAR_0x8004, 1
	switch VAR_0x8004
	case 1, HoennSeek_EventScript_FamilyRunnerReact1
	case 2, HoennSeek_EventScript_FamilyRunnerReact2
	msgbox HoennSeek_Text_FamilyRunnerReact3, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_FamilyAdopt
HoennSeek_EventScript_FamilyRunnerReact1:
	msgbox HoennSeek_Text_FamilyRunnerReact1, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_FamilyAdopt
HoennSeek_EventScript_FamilyRunnerReact2:
	msgbox HoennSeek_Text_FamilyRunnerReact2, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_FamilyAdopt

HoennSeek_EventScript_FamilyVisit4::
	lock
	faceplayer
	msgbox HoennSeek_Text_FamilyBoyIntro, MSGBOX_DEFAULT
	message HoennSeek_Text_FamilyWhich
	waitmessage
	dynmultichoice 18, 5, TRUE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_FamilyBoyPick1, HoennSeek_Text_FamilyBoyPick2, HoennSeek_Text_FamilyBoyPick3
	copyvar VAR_0x8004, VAR_RESULT
	addvar VAR_0x8004, 1
	switch VAR_0x8004
	case 1, HoennSeek_EventScript_FamilyBoyReact1
	case 2, HoennSeek_EventScript_FamilyBoyReact2
	msgbox HoennSeek_Text_FamilyBoyReact3, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_FamilyAdopt
HoennSeek_EventScript_FamilyBoyReact1:
	msgbox HoennSeek_Text_FamilyBoyReact1, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_FamilyAdopt
HoennSeek_EventScript_FamilyBoyReact2:
	msgbox HoennSeek_Text_FamilyBoyReact2, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_FamilyAdopt

@ VAR_0x8004 = the pick (1-3). Room for the FRIEND BALL is checked first, so a full BAG
@ leaves the family waiting rather than losing the gift.
HoennSeek_EventScript_FamilyAdopt:
	goto_if_eq VAR_HOENN_STORY_FAMILIES, 3, HoennSeek_EventScript_FamilyAdoptLast
	checkitemspace ITEM_FRIEND_BALL
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	goto HoennSeek_EventScript_FamilyGoHome

HoennSeek_EventScript_FamilyAdoptLast:
	checkitemspace ITEM_POWER_BAND
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	checkitemspace ITEM_FRIEND_BALL
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
HoennSeek_EventScript_FamilyGoHome:
	msgbox HoennSeek_Text_FamilyThanks, MSGBOX_DEFAULT
	giveitem ITEM_FRIEND_BALL
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	special HoennFamilyAdopt
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_BLACK
	goto_if_lt VAR_HOENN_STORY_FAMILIES, 4, HoennSeek_EventScript_StoryRelease
	msgbox HoennSeek_Text_FamiliesAllHome, MSGBOX_DEFAULT
	giveitem ITEM_POWER_BAND
	givedecoration DECOR_SLOWPOKE_DOLL
	setflag FLAG_HOENN_FAMILIES_DONE
	msgbox HoennSeek_Text_FamiliesGift, MSGBOX_DEFAULT
	release
	end

@ The oldman at home in CELADON, with the Pokémon you picked.
HoennSeek_EventScript_FamilyHome1::
	lock
	faceplayer
	goto_if_unset FLAG_HOENN_HIDE_FAMILY_PET_1, HoennSeek_EventScript_FamilyOldManHome1
	goto_if_unset FLAG_HOENN_HIDE_FAMILY_PET_1 + 1, HoennSeek_EventScript_FamilyOldManHome2
	msgbox HoennSeek_Text_FamilyOldManHome3, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_FamilyOldManHome1:
	msgbox HoennSeek_Text_FamilyOldManHome1, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_FamilyOldManHome2:
	msgbox HoennSeek_Text_FamilyOldManHome2, MSGBOX_DEFAULT
	release
	end

@ The mother at home in CELADON, with the Pokémon you picked.
HoennSeek_EventScript_FamilyHome2::
	lock
	faceplayer
	goto_if_unset FLAG_HOENN_HIDE_FAMILY_PET_1 + 3, HoennSeek_EventScript_FamilyMotherHome1
	goto_if_unset FLAG_HOENN_HIDE_FAMILY_PET_1 + 4, HoennSeek_EventScript_FamilyMotherHome2
	msgbox HoennSeek_Text_FamilyMotherHome3, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_FamilyMotherHome1:
	msgbox HoennSeek_Text_FamilyMotherHome1, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_FamilyMotherHome2:
	msgbox HoennSeek_Text_FamilyMotherHome2, MSGBOX_DEFAULT
	release
	end

@ The runner at home in CELADON, with the Pokémon you picked.
HoennSeek_EventScript_FamilyHome3::
	lock
	faceplayer
	goto_if_unset FLAG_HOENN_HIDE_FAMILY_PET_1 + 6, HoennSeek_EventScript_FamilyRunnerHome1
	goto_if_unset FLAG_HOENN_HIDE_FAMILY_PET_1 + 7, HoennSeek_EventScript_FamilyRunnerHome2
	msgbox HoennSeek_Text_FamilyRunnerHome3, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_FamilyRunnerHome1:
	msgbox HoennSeek_Text_FamilyRunnerHome1, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_FamilyRunnerHome2:
	msgbox HoennSeek_Text_FamilyRunnerHome2, MSGBOX_DEFAULT
	release
	end

@ The boy at home in CELADON, with the Pokémon you picked.
HoennSeek_EventScript_FamilyHome4::
	lock
	faceplayer
	goto_if_unset FLAG_HOENN_HIDE_FAMILY_PET_1 + 9, HoennSeek_EventScript_FamilyBoyHome1
	goto_if_unset FLAG_HOENN_HIDE_FAMILY_PET_1 + 10, HoennSeek_EventScript_FamilyBoyHome2
	msgbox HoennSeek_Text_FamilyBoyHome3, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_FamilyBoyHome1:
	msgbox HoennSeek_Text_FamilyBoyHome1, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_FamilyBoyHome2:
	msgbox HoennSeek_Text_FamilyBoyHome2, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_FujiGranddaughterIntro:
	.string "GRANDPA spends his days at the\n"
	.string "SOUL HOUSE, so I look after the\l"
	.string "POKéMON here.\p"
	.string "On SUNDAYS, people come from\n"
	.string "CELADON to adopt one. They can\l"
	.string "never decide!\p"
	.string "If you're here on a SUNDAY, would\n"
	.string "you help them choose?$"

HoennSeek_Text_FujiGranddaughterWeek:
	.string "{STR_VAR_1} of the four families on our\n"
	.string "list have taken a POKéMON home.\p"
	.string "The next one comes on SUNDAY.\n"
	.string "Will you help them choose?$"

HoennSeek_Text_FujiGranddaughterAfter:
	.string "Every family on our list has a\n"
	.string "POKéMON now. GRANDPA says it's the\l"
	.string "best year the house has had.$"

HoennSeek_Text_FamilyWhich:
	.string "Which POKéMON should they take home?$"

HoennSeek_Text_FamilyThanks:
	.string "Thank you! We'll take good care of\n"
	.string "it. Please take this, from all of us.$"

HoennSeek_Text_FamiliesAllHome:
	.string "FUJI's granddaughter came over.\p"
	.string "That's all four families! GRANDPA\n"
	.string "asked me to give you these.$"

HoennSeek_Text_FamiliesGift:
	.string "The POWER BAND helps a POKéMON grow\n"
	.string "its ATTACK. And GRANDPA's favorite\l"
	.string "doll. SLOWPOKE taught him patience.$"

HoennSeek_Text_FamilyOldManIntro:
	.string "OLD MAN: My wife and I always had\n"
	.string "a POKéMON. She's gone now, and\l"
	.string "the house is far too quiet.\p"
	.string "I make tea every afternoon and\n"
	.string "read by the window.\p"
	.string "I'd like a friend who doesn't mind\n"
	.string "slow days. Which one, do you think?$"

HoennSeek_Text_FamilyOldManPick1:
	.string "SLOWPOKE$"

HoennSeek_Text_FamilyOldManReact1:
	.string "SLOWPOKE? Ha! It's slower than\n"
	.string "I am. We'll get along fine.$"

HoennSeek_Text_FamilyOldManHome1:
	.string "OLD MAN: SLOWPOKE sits by the\n"
	.string "window with me every afternoon.\l"
	.string "Neither of us is in a hurry.$"

HoennSeek_Text_FamilyOldManPick2:
	.string "CHANSEY$"

HoennSeek_Text_FamilyOldManReact2:
	.string "CHANSEY. My wife would have\n"
	.string "liked that. It'll look after me\l"
	.string "more than I look after it!$"

HoennSeek_Text_FamilyOldManHome2:
	.string "OLD MAN: CHANSEY makes sure I eat\n"
	.string "lunch. The house isn't so quiet\l"
	.string "these days.$"

HoennSeek_Text_FamilyOldManPick3:
	.string "PSYDUCK$"

HoennSeek_Text_FamilyOldManReact3:
	.string "PSYDUCK. It looks as worried as\n"
	.string "I feel. We'll worry together.$"

HoennSeek_Text_FamilyOldManHome3:
	.string "OLD MAN: PSYDUCK gets headaches when\n"
	.string "the kettle whistles. So I bought a\l"
	.string "quiet kettle.$"

HoennSeek_Text_FamilyMotherIntro:
	.string "MOTHER: It's for my daughter.\n"
	.string "She's five, and she's asked for a\l"
	.string "POKéMON every day for a year.\p"
	.string "We live in an apartment, so\n"
	.string "nothing too big. And gentle,\l"
	.string "please. Which one should we take?$"

HoennSeek_Text_FamilyMotherPick1:
	.string "CLEFAIRY$"

HoennSeek_Text_FamilyMotherReact1:
	.string "CLEFAIRY! She'll dance with it\n"
	.string "all day long. Thank you!$"

HoennSeek_Text_FamilyMotherHome1:
	.string "MOTHER: My daughter and CLEFAIRY\n"
	.string "dance every night before bed.\l"
	.string "The neighbors don't mind. Much.$"

HoennSeek_Text_FamilyMotherPick2:
	.string "JIGGLYPUFF$"

HoennSeek_Text_FamilyMotherReact2:
	.string "JIGGLYPUFF. It can sing her to\n"
	.string "sleep! Oh, that would be a gift.$"

HoennSeek_Text_FamilyMotherHome2:
	.string "MOTHER: JIGGLYPUFF sings her to\n"
	.string "sleep. Sometimes me too.$"

HoennSeek_Text_FamilyMotherPick3:
	.string "PIKACHU$"

HoennSeek_Text_FamilyMotherReact3:
	.string "PIKACHU! She has a PIKACHU doll\n"
	.string "already. Now she'll have the\l"
	.string "real one.$"

HoennSeek_Text_FamilyMotherHome3:
	.string "MOTHER: PIKACHU and the doll sleep\n"
	.string "side by side. She says they're\l"
	.string "the twins.$"

HoennSeek_Text_FamilyRunnerIntro:
	.string "RUNNER: I run on CYCLING ROAD\n"
	.string "every morning before work.\p"
	.string "I want a partner who can keep up\n"
	.string "and doesn't mind getting up early.\l"
	.string "Which one would you pick?$"

HoennSeek_Text_FamilyRunnerPick1:
	.string "GROWLITHE$"

HoennSeek_Text_FamilyRunnerReact1:
	.string "GROWLITHE! Loyal and fast. It'll\n"
	.string "drag me out of bed, I bet.$"

HoennSeek_Text_FamilyRunnerHome1:
	.string "RUNNER: GROWLITHE wakes me at five\n"
	.string "every morning. I've never run\l"
	.string "this far in my life!$"

HoennSeek_Text_FamilyRunnerPick2:
	.string "PONYTA$"

HoennSeek_Text_FamilyRunnerReact2:
	.string "PONYTA? I'll never beat it, but\n"
	.string "I'll never stop trying!$"

HoennSeek_Text_FamilyRunnerHome2:
	.string "RUNNER: PONYTA wins every race.\n"
	.string "I still came second in the\l"
	.string "CELADON fun run, though!$"

HoennSeek_Text_FamilyRunnerPick3:
	.string "DODUO$"

HoennSeek_Text_FamilyRunnerReact3:
	.string "DODUO! Two heads, and both of them\n"
	.string "will want to race. Perfect.$"

HoennSeek_Text_FamilyRunnerHome3:
	.string "RUNNER: DODUO's heads argue about\n"
	.string "which way to run. We go both ways.$"

HoennSeek_Text_FamilyBoyIntro:
	.string "BOY: I've never had a POKéMON.\n"
	.string "Not once. Everyone at school\l"
	.string "has one but me.\p"
	.string "I like science, and puzzles, and\n"
	.string "the fountain in the park.\l"
	.string "Which one should I take?$"

HoennSeek_Text_FamilyBoyPick1:
	.string "ODDISH$"

HoennSeek_Text_FamilyBoyReact1:
	.string "ODDISH! I'll plant it in the\n"
	.string "park every morning. It'll be the\l"
	.string "best-watered ODDISH ever!$"

HoennSeek_Text_FamilyBoyHome1:
	.string "BOY: ODDISH and I go to the park\n"
	.string "every morning. Now everyone at\l"
	.string "school asks ME about POKéMON.$"

HoennSeek_Text_FamilyBoyPick2:
	.string "POLIWAG$"

HoennSeek_Text_FamilyBoyReact2:
	.string "POLIWAG! It can swim in the\n"
	.string "fountain. Look at its swirl!$"

HoennSeek_Text_FamilyBoyHome2:
	.string "BOY: POLIWAG swims in the fountain\n"
	.string "after school. The park man lets it.$"

HoennSeek_Text_FamilyBoyPick3:
	.string "ABRA$"

HoennSeek_Text_FamilyBoyReact3:
	.string "ABRA? It sleeps all day, like a\n"
	.string "cat that does science. I love it!$"

HoennSeek_Text_FamilyBoyHome3:
	.string "BOY: ABRA teleported into the\n"
	.string "teacher's desk. I got in trouble,\l"
	.string "but it was worth it.$"


@ ---------------------------------------------------------------- K9
@ K9 The CUBONE who waited: FUJI's quiet MAROWAK (the CUBONE from the old
@ tower, grown up) slips out every night to its mother's grave, a stone whose
@ name wore off when the graves were moved to the SOUL HOUSE. Brock read the
@ scene text first (hoenn-docs/2.3-stories/kanto.md); no ghost battle, and the
@ player chooses whether MAROWAK comes along. VAR_HOENN_STORY_MAROWAK's states
@ are in constants/hoenn_events_2_3.h.

@ Called first from FUJI's SOUL HOUSE script (HoennSeek_EventScript_FujiJournal):
@ it takes over when the story has something for him to say.
HoennSeek_EventScript_FujiMarowak::
	goto_if_eq VAR_HOENN_STORY_MAROWAK, HOENN_MAROWAK_PAGE, HoennSeek_EventScript_FujiMarowakTruth
	goto_if_ge VAR_HOENN_STORY_MAROWAK, HOENN_MAROWAK_DONE, HoennSeek_EventScript_FujiMarowakAfter
	goto_if_ge VAR_HOENN_STORY_MAROWAK, HOENN_MAROWAK_ASKED, HoennSeek_EventScript_FujiMarowakWaiting
	goto_if_eq VAR_HOENN_STORY_FAMILIES, 0, HoennSeek_EventScript_FujiMarowakReturn
	msgbox HoennSeek_Text_FujiMarowakAsk, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_MAROWAK, HOENN_MAROWAK_ASKED
	release
	end
HoennSeek_EventScript_FujiMarowakReturn:
	return

HoennSeek_EventScript_FujiMarowakWaiting:
	msgbox HoennSeek_Text_FujiMarowakWaiting, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_FujiMarowakAfter:
	call_if_unset FLAG_HOENN_MAROWAK_JOINED, HoennSeek_EventScript_FujiMarowakAfterStayed
	call_if_set FLAG_HOENN_MAROWAK_JOINED, HoennSeek_EventScript_FujiMarowakAfterJoined
	release
	end
HoennSeek_EventScript_FujiMarowakAfterStayed:
	msgbox HoennSeek_Text_FujiMarowakAfter, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_FujiMarowakAfterJoined:
	msgbox HoennSeek_Text_FujiMarowakAfterJoined, MSGBOX_DEFAULT
	return

HoennSeek_EventScript_FujiMarowakTruth:
	msgbox HoennSeek_Text_FujiMarowakTruth, MSGBOX_DEFAULT
	playmoncry SPECIES_MAROWAK, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_FujiMarowakArrives, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_FujiMarowakOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_FujiMarowakStays
	checkitemspace ITEM_TM104
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	specialvar VAR_0x8004, HoennStoryGiftLevel
	givemon SPECIES_MAROWAK, VAR_0x8004, ITEM_THICK_CLUB
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, HoennSeek_EventScript_FujiMarowakNoRoom
	playfanfare MUS_OBTAIN_ITEM
	message HoennSeek_Text_FujiMarowakJoined
	waitfanfare
	waitmessage
	setflag FLAG_HOENN_MAROWAK_JOINED
	msgbox HoennSeek_Text_FujiMarowakClub, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_FujiMarowakTm

HoennSeek_EventScript_FujiMarowakNoRoom:
	msgbox HoennSeek_Text_FujiMarowakNoRoom, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_FujiMarowakStays:
	checkitemspace ITEM_TM104
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_FujiMarowakStays, MSGBOX_DEFAULT
HoennSeek_EventScript_FujiMarowakTm:
	giveitem ITEM_TM104
	setvar VAR_HOENN_STORY_MAROWAK, HOENN_MAROWAK_DONE
	msgbox HoennSeek_Text_FujiMarowakHealBell, MSGBOX_DEFAULT
	release
	end

@ LAVENDER at night, state 1: MAROWAK outside FUJI's door walks off.
HoennSeek_EventScript_MarowakDoor::
	lock
	playmoncry SPECIES_MAROWAK, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_MarowakDoor, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	applymovement LOCALID_HOENN_MAROWAK_DOOR, HoennSeek_Movement_MarowakLeaves
	waitmovement 0
	removeobject LOCALID_HOENN_MAROWAK_DOOR
	setvar VAR_HOENN_STORY_MAROWAK, HOENN_MAROWAK_FOLLOW
	setflag FLAG_HOENN_HIDE_MAROWAK_DOOR
	release
	end

HoennSeek_Movement_MarowakLeaves:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	step_end

@ The SOUL HOUSE at night: MAROWAK at the stone (talking to it or the stone
@ is the same scene).
HoennSeek_EventScript_MarowakGrave::
	lock
	playmoncry SPECIES_MAROWAK, CRY_MODE_NORMAL
	waitmoncry
HoennSeek_EventScript_NamelessStone::
	lockall
	goto_if_ge VAR_HOENN_STORY_MAROWAK, HOENN_MAROWAK_DONE, HoennSeek_EventScript_NamedStone
	goto_if_lt VAR_HOENN_STORY_MAROWAK, HOENN_MAROWAK_FOLLOW, HoennSeek_EventScript_PlainStone
	msgbox HoennSeek_Text_NamelessStone, MSGBOX_DEFAULT
	goto_if_ge VAR_HOENN_STORY_MAROWAK, HOENN_MAROWAK_STONE, HoennSeek_EventScript_StoneEnd
	setvar VAR_HOENN_STORY_MAROWAK, HOENN_MAROWAK_STONE
HoennSeek_EventScript_StoneEnd:
	releaseall
	end
HoennSeek_EventScript_PlainStone:
	msgbox HoennSeek_Text_PlainStone, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_NamedStone:
	msgbox HoennSeek_Text_NamedStone, MSGBOX_DEFAULT
	releaseall
	end

@ The SOUL HOUSE's caretaker (its ENGINEER, LavenderTownSoulHouse_EventScript_Teacher):
@ K9's burial book, then K10's waiting maiden.
HoennSeek_EventScript_SoulHouseCaretaker::
	lock
	faceplayer
	goto_if_eq VAR_HOENN_STORY_MAROWAK, HOENN_MAROWAK_STONE, HoennSeek_EventScript_CaretakerMarowak
	call HoennSeek_EventScript_CaretakerVisitor
	goto_if_unset FLAG_HOENN_MAIDEN_MET, HoennSeek_EventScript_CaretakerPlain
	goto_if_set FLAG_HOENN_MAIDEN_DONE, HoennSeek_EventScript_CaretakerMaidenAfter
	goto_if_set FLAG_HOENN_MAIDEN_KEEPER, HoennSeek_EventScript_CaretakerMaidenAgain
	msgbox HoennSeek_Text_CaretakerMaiden, MSGBOX_DEFAULT
	setflag FLAG_HOENN_MAIDEN_KEEPER
	release
	end
HoennSeek_EventScript_CaretakerMaidenAgain:
	msgbox HoennSeek_Text_CaretakerMaidenAgain, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_CaretakerMaidenAfter:
	msgbox HoennSeek_Text_CaretakerMaidenAfter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_CaretakerMarowak:
	msgbox HoennSeek_Text_CaretakerMarowak, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_MAROWAK, HOENN_MAROWAK_BOOK
	release
	end
HoennSeek_EventScript_CaretakerPlain:
	msgbox SoulHouse_Text_Teacher, MSGBOX_DEFAULT
	release
	end

@ LAVENDER RADIO TOWER's reference shelf (LavenderTown_RadioStation_EventScript_Library).
HoennSeek_EventScript_RadioLibrary::
	lockall
	goto_if_ne VAR_HOENN_STORY_MAROWAK, HOENN_MAROWAK_BOOK, HoennSeek_EventScript_RadioLibraryPlain
	msgbox HoennSeek_Text_BurialBook, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_MAROWAK, HOENN_MAROWAK_PAGE
	releaseall
	end
HoennSeek_EventScript_RadioLibraryPlain:
	msgbox LavenderTown_RadioStation_Text_ReferenceLibrary, MSGBOX_DEFAULT
	releaseall
	end

@ FUJI's MAROWAK at home, once the story is over.
HoennSeek_EventScript_FujiHomeMarowak::
	goto_if_lt VAR_HOENN_STORY_MAROWAK, HOENN_MAROWAK_DONE, LavenderTown_House1_EventScript_MarowakPlain
	lock
	faceplayer
	playmoncry SPECIES_MAROWAK, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_FujiHomeMarowak, MSGBOX_DEFAULT
	waitmoncry
	release
	end

@ ---------------------------------------------------------------- K10
@ K10 The ghost of the waiting maiden (the anime's "The Ghost of Maiden's
@ Peak"): a woman in a kimono waits on ROUTE 12's pier all night for a sailor's
@ ship. The SOUL HOUSE caretaker knows her story; VERMILION's port office still
@ has the sailor's last letter. When she reads it she fades, and a GASTLY is
@ left on the pier (a scaled wild battle you can catch). DUSK STONE + TM112.
HoennSeek_EventScript_Maiden::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_MAIDEN_LETTER, HoennSeek_EventScript_MaidenLetter
	goto_if_set FLAG_HOENN_MAIDEN_MET, HoennSeek_EventScript_MaidenAgain
	msgbox HoennSeek_Text_MaidenFirst, MSGBOX_DEFAULT
	setflag FLAG_HOENN_MAIDEN_MET
	release
	end
HoennSeek_EventScript_MaidenAgain:
	msgbox HoennSeek_Text_MaidenAgain, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_MaidenLetter:
	checkitemspace ITEM_TM112
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_MaidenReads, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_MAIDEN, HoennSeek_Movement_MaidenTurns
	waitmovement 0
	msgbox HoennSeek_Text_MaidenThanks, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_HOENN_MAIDEN
	setflag FLAG_HOENN_MAIDEN_DONE
	setflag FLAG_HOENN_HIDE_MAIDEN
	fadescreenswapbuffers FADE_FROM_WHITE
	msgbox HoennSeek_Text_MaidenGone, MSGBOX_DEFAULT
	giveitem ITEM_DUSK_STONE
	giveitem ITEM_TM112
	msgbox HoennSeek_Text_MaidenGifts, MSGBOX_DEFAULT
	playmoncry SPECIES_GASTLY, CRY_MODE_ENCOUNTER
	msgbox HoennSeek_Text_MaidenGastly, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setvar VAR_0x8004, SPECIES_GASTLY
	special HoennSetupScaledWildBattle
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	release
	end

HoennSeek_Movement_MaidenTurns:
	face_right
	delay_16
	delay_16
	face_player
	step_end

@ VERMILION's port office (VermilionPortIndoor_EventScript_Teacher): the lost-mail box.
HoennSeek_EventScript_PortLetter::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_MAIDEN_LETTER, HoennSeek_EventScript_PortLetterAfter
	goto_if_unset FLAG_HOENN_MAIDEN_KEEPER, VermilionPortIndoor_EventScript_TeacherPlain
	msgbox HoennSeek_Text_PortLetter, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message HoennSeek_Text_PortLetterGot
	waitfanfare
	waitmessage
	setflag FLAG_HOENN_MAIDEN_LETTER
	msgbox HoennSeek_Text_PortLetterRead, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_PortLetterAfter:
	goto_if_set FLAG_HOENN_MAIDEN_DONE, VermilionPortIndoor_EventScript_TeacherPlain
	msgbox HoennSeek_Text_PortLetterAfter, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- K9 texts
HoennSeek_Text_FujiMarowakAsk:
	.string "MR. FUJI: You helped a family take\n"
	.string "a POKéMON home. Thank you.\p"
	.string "There's one at my house I never\n"
	.string "found a home for. My MAROWAK.\l"
	.string "It came to me as a little CUBONE.\p"
	.string "Every night it slips out the door\n"
	.string "and comes back before dawn.\l"
	.string "I'm too old to follow it now.\p"
	.string "If you're out late, would you see\n"
	.string "where it goes?$"

HoennSeek_Text_FujiMarowakWaiting:
	.string "MR. FUJI: My MAROWAK leaves my\n"
	.string "house after dark.\p"
	.string "Wherever it goes, it has gone\n"
	.string "there for years.$"

HoennSeek_Text_FujiMarowakTruth:
	.string "MR. FUJI: … … …\p"
	.string "So that's where it goes.\p"
	.string "Yes. I buried her myself. It was\n"
	.string "the night TEAM ROCKET was in the\l"
	.string "old tower. She stood between them\l"
	.string "and her child.\p"
	.string "I took the little one in. It grew\n"
	.string "up wearing her skull, and I always\l"
	.string "meant to tell it where she rests.\p"
	.string "I never found the words, so I said\n"
	.string "nothing at all.\p"
	.string "It found her anyway.\p"
	.string "Tomorrow, I'll carve her name\n"
	.string "on the stone.$"

HoennSeek_Text_FujiMarowakArrives:
	.string "{NARRATION}MAROWAK walked in and stood\n"
	.string "beside MR. FUJI.$"

HoennSeek_Text_FujiMarowakOffer:
	.string "MR. FUJI: It trusts you, I think.\n"
	.string "It could go with you, if it wants\l"
	.string "to see the world.\p"
	.string "Or it can stay here with an old\n"
	.string "man. Either is a good home.\p"
	.string "Will you take MAROWAK with you?$"

HoennSeek_Text_FujiMarowakJoined:
	.string "{NARRATION}MAROWAK joined you!$"

HoennSeek_Text_FujiMarowakNoRoom:
	.string "MR. FUJI: You have no room for it\n"
	.string "right now. It'll wait here.$"

HoennSeek_Text_FujiMarowakClub:
	.string "MR. FUJI: It's holding a THICK\n"
	.string "CLUB. It was hers.$"

HoennSeek_Text_FujiMarowakStays:
	.string "MR. FUJI: Then we'll visit her\n"
	.string "together on SUNDAYS.\p"
	.string "Please, take this for all\n"
	.string "your trouble.$"

HoennSeek_Text_FujiMarowakHealBell:
	.string "MR. FUJI: Play HEAL BELL when\n"
	.string "anyone's heart needs calming.$"

HoennSeek_Text_FujiMarowakAfter:
	.string "MR. FUJI: MAROWAK and I go to the\n"
	.string "SOUL HOUSE on SUNDAYS now.\p"
	.string "It's quieter than I remembered.$"

HoennSeek_Text_FujiMarowakAfterJoined:
	.string "MR. FUJI: I carved her name on the\n"
	.string "stone. Bring MAROWAK to see it\l"
	.string "sometimes, won't you?$"

HoennSeek_Text_MarowakDoor:
	.string "MAROWAK looked at you, then walked\n"
	.string "off toward the SOUL HOUSE.$"

HoennSeek_Text_NamelessStone:
	.string "MAROWAK is sitting in front of\n"
	.string "a stone with no name on it.\p"
	.string "It doesn't look up.$"

HoennSeek_Text_PlainStone:
	.string "An old stone. The name on it\n"
	.string "has worn away.$"

HoennSeek_Text_NamedStone:
	.string "“MAROWAK. A mother who stood her\n"
	.string "ground.”$"

HoennSeek_Text_CaretakerMarowak:
	.string "CARETAKER: That MAROWAK comes every\n"
	.string "night. Always the same stone.\p"
	.string "When the old tower came down for\n"
	.string "the RADIO TOWER, we carried every\l"
	.string "grave here. Some of the names wore\l"
	.string "off on the way.\p"
	.string "The old tower's burial book went to\n"
	.string "the RADIO TOWER. If the name is\l"
	.string "anywhere, it's in there.$"

HoennSeek_Text_BurialBook:
	.string "A shelf of old binders. One is\n"
	.string "labeled POKéMON TOWER, BURIALS.\p"
	.string "Near the end, in neat handwriting:\p"
	.string "“MAROWAK. Mother of one. Lost on\n"
	.string "the sixth floor, protecting her\l"
	.string "child. Buried by M. FUJI.”\p"
	.string "The stone's number matches the one\n"
	.string "at the SOUL HOUSE.$"

HoennSeek_Text_FujiHomeMarowak:
	.string "MAROWAK looks calmer than before.$"

@ ---------------------------------------------------------------- K10 texts
HoennSeek_Text_MaidenFirst:
	.string "Excuse me… Have you seen a ship\n"
	.string "come in? A sailor's ship?\p"
	.string "He promised he'd come back to this\n"
	.string "pier. I said I'd wait for him.\p"
	.string "I've been waiting such a\n"
	.string "long time.$"

HoennSeek_Text_MaidenAgain:
	.string "He'll come. He promised.\p"
	.string "The sea is so dark tonight…$"

HoennSeek_Text_CaretakerMaiden:
	.string "CARETAKER: A woman on ROUTE 12's\n"
	.string "pier, at night? In a kimono?\p"
	.string "… … …\p"
	.string "Fifty years ago a woman waited\n"
	.string "there for a sailor. His ship went\l"
	.string "down in a storm off VERMILION.\p"
	.string "She waited every night until she\n"
	.string "died. Her stone is here, but his\l"
	.string "body was never found.\p"
	.string "They say he wrote her one last\n"
	.string "letter before he sailed. It never\l"
	.string "reached her. Maybe VERMILION's port\l"
	.string "office still has it.$"

HoennSeek_Text_CaretakerMaidenAgain:
	.string "CARETAKER: If the sailor's letter\n"
	.string "is anywhere, it's in VERMILION's\l"
	.string "port office.$"

HoennSeek_Text_CaretakerMaidenAfter:
	.string "CARETAKER: I put fresh flowers on\n"
	.string "her stone. It felt like the right\l"
	.string "thing to do.$"

HoennSeek_Text_PortLetter:
	.string "A letter from fifty years ago?\n"
	.string "To a woman in LAVENDER?\p"
	.string "There's an old lost-mail box in the\n"
	.string "back. Nobody's opened it in ages.\p"
	.string "… … …\p"
	.string "Here! It's addressed to “the girl\n"
	.string "on ROUTE 12's pier.” The ink's\l"
	.string "barely there.$"

HoennSeek_Text_PortLetterGot:
	.string "{PLAYER} got the SAILOR's LETTER!$"

HoennSeek_Text_PortLetterRead:
	.string "If you know who it's for, please\n"
	.string "take it to her.$"

HoennSeek_Text_PortLetterAfter:
	.string "Did the letter find its way home?$"

HoennSeek_Text_MaidenReads:
	.string "You handed her the SAILOR's LETTER.\p"
	.string "“The sea is rough, and I can't\n"
	.string "promise the ship will make it.\p"
	.string "If I don't come back, don't wait\n"
	.string "for me. Live a long, happy life.\l"
	.string "That's all I want.”$"

HoennSeek_Text_MaidenThanks:
	.string "… … …\p"
	.string "He told me not to wait.\n"
	.string "And I waited anyway.\p"
	.string "Thank you. I think I can\n"
	.string "rest now.$"

HoennSeek_Text_MaidenGone:
	.string "She was gone. Where she stood,\n"
	.string "something was left on the pier.$"

HoennSeek_Text_MaidenGifts:
	.string "A DUSK STONE, and a TM for PAIN\n"
	.string "SPLIT. Gifts for the one who\l"
	.string "brought the letter, maybe.$"

HoennSeek_Text_MaidenGastly:
	.string "A GASTLY was floating right\n"
	.string "where she'd stood!$"

@ ================================================================ ROCKET's leftovers (line 3)
@ K1 The unopened safe: once JENNY's KANTO cases are done and you have the
@ EARTH BADGE, she tells you about a safe found in BLUE's GYM wall. Its three
@ numbers are where only GIOVANNI's people would look: under the GYM's statue,
@ SILPH CO.'s lost-and-found, the GAME CORNER's back counter. Inside: an AMULET
@ COIN, a TM case (TM115 NASTY PLOT), a sealed letter "to my son" (K2) and a lab
@ page, PROJECT: M, CINNABAR (BLAINE wants it before he lets you down, K5).

@ JENNY in VIRIDIAN once her cases are done (from HoennSeek_EventScript_JennyViridian).
HoennSeek_EventScript_JennySafe::
	goto_if_unset FLAG_BADGE16_GET, HoennSeek_EventScript_Jenny
	callnative HoennSeek_JennyHalt @ 2.3 P11d: she may be walking her beat
	lock
	faceplayer
	goto_if_set FLAG_HOENN_SAFE_OPEN, HoennSeek_EventScript_JennySafeAfter
	goto_if_set FLAG_HOENN_SAFE_TOLD, HoennSeek_EventScript_JennySafeWaiting
	msgbox HoennSeek_Text_JennySafe, MSGBOX_DEFAULT
	setflag FLAG_HOENN_SAFE_TOLD
	goto HoennSeek_EventScript_JennyPatrol @ 2.3 P11d
HoennSeek_EventScript_JennySafeWaiting:
	msgbox HoennSeek_Text_JennySafeWaiting, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_JennyPatrol @ 2.3 P11d
HoennSeek_EventScript_JennySafeAfter:
	goto_if_ge VAR_HOENN_STORY_LAB, HOENN_LAB_DONE, HoennSeek_EventScript_JennySafeLabDone
	msgbox HoennSeek_Text_JennySafeAfter, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_JennyPatrol @ 2.3 P11d
HoennSeek_EventScript_JennySafeLabDone:
	call HoennSeek_EventScript_JennyGreenFile
	msgbox HoennSeek_Text_JennySafeLabDone, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_JennyPatrol @ 2.3 P11d

@ The GYM's statues (called first from ViridianCity_Gym_EventScript_GymStatue).
HoennSeek_EventScript_SafeStatue::
	goto_if_unset FLAG_HOENN_SAFE_TOLD, HoennSeek_EventScript_SafeReturn
	goto_if_set FLAG_HOENN_SAFE_NUM_1, HoennSeek_EventScript_SafeReturn
	msgbox HoennSeek_Text_SafeStatue, MSGBOX_DEFAULT
	setflag FLAG_HOENN_SAFE_NUM_1
	releaseall
	end
HoennSeek_EventScript_SafeReturn:
	return

@ SILPH CO.'s receptionist keeps the lost-and-found.
HoennSeek_EventScript_SafeSilph::
	lock
	faceplayer
	goto_if_unset FLAG_HOENN_SAFE_TOLD, SaffronCity_SilphCo_EventScript_ReceptionistPlain
	goto_if_set FLAG_HOENN_SAFE_NUM_2, SaffronCity_SilphCo_EventScript_ReceptionistPlain
	msgbox HoennSeek_Text_SafeSilph, MSGBOX_DEFAULT
	setflag FLAG_HOENN_SAFE_NUM_2
	release
	end

@ The GAME CORNER's back counter (a bg event on the prize counter's glass).
HoennSeek_EventScript_SafeCounter::
	lockall
	goto_if_unset FLAG_HOENN_SAFE_TOLD, HoennSeek_EventScript_SafeCounterPlain
	goto_if_set FLAG_HOENN_SAFE_NUM_3, HoennSeek_EventScript_SafeCounterPlain
	msgbox HoennSeek_Text_SafeCounter, MSGBOX_DEFAULT
	setflag FLAG_HOENN_SAFE_NUM_3
	releaseall
	end
HoennSeek_EventScript_SafeCounterPlain:
	msgbox HoennSeek_Text_SafeCounterPlain, MSGBOX_DEFAULT
	releaseall
	end

@ The safe, behind a loose panel in the GYM's back wall.
HoennSeek_EventScript_SafeWall::
	lockall
	goto_if_set FLAG_HOENN_SAFE_OPEN, HoennSeek_EventScript_SafeWallEmpty
	goto_if_unset FLAG_HOENN_SAFE_TOLD, HoennSeek_EventScript_SafeWallPlain
	goto_if_unset FLAG_HOENN_SAFE_NUM_1, HoennSeek_EventScript_SafeWallLocked
	goto_if_unset FLAG_HOENN_SAFE_NUM_2, HoennSeek_EventScript_SafeWallLocked
	goto_if_unset FLAG_HOENN_SAFE_NUM_3, HoennSeek_EventScript_SafeWallLocked
	checkitemspace ITEM_TM115
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_SafeOpens, MSGBOX_DEFAULT
	giveitem ITEM_AMULET_COIN
	giveitem ITEM_TM115
	setflag FLAG_HOENN_SAFE_OPEN
	setflag FLAG_HOENN_HEARD_ARMOR_LAB
	msgbox HoennSeek_Text_SafeLetter, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_SafeWallLocked:
	msgbox HoennSeek_Text_SafeWallLocked, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_SafeWallPlain:
	msgbox HoennSeek_Text_SafeWallPlain, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_SafeWallEmpty:
	msgbox HoennSeek_Text_SafeWallEmpty, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_Text_JennySafe:
	.string "JENNY: One more thing, {PLAYER}.\p"
	.string "BLUE's builders found a safe in his\n"
	.string "GYM's back wall. GIOVANNI's.\p"
	.string "BLUE wants it gone. I want it open.\n"
	.string "It's evidence.\p"
	.string "It takes three numbers. GIOVANNI\n"
	.string "hid them where only his people\l"
	.string "would look: his GYM, SILPH CO.,\l"
	.string "and the GAME CORNER.\p"
	.string "Find them, and we'll see what\n"
	.string "he left behind.$"

HoennSeek_Text_JennySafeWaiting:
	.string "JENNY: Three numbers: his GYM,\n"
	.string "SILPH CO. and the GAME CORNER.\l"
	.string "The safe's in BLUE's back wall.$"

HoennSeek_Text_JennySafeAfter:
	.string "JENNY: The page says\n"
	.string "PROJECT: M, CINNABAR.\p"
	.string "BLAINE built something under that\n"
	.string "island years ago. He'd know what\l"
	.string "this is. Ask him.$"

HoennSeek_Text_JennySafeLabDone:
	.string "JENNY: KESSLER is talking. Most of\n"
	.string "it is about MEWTWO.\p"
	.string "I'm glad it's free.$"

HoennSeek_Text_SafeStatue:
	.string "There's something scratched under\n"
	.string "the statue's base, almost hidden.\p"
	.string "“1st: 17”$"

HoennSeek_Text_SafeSilph:
	.string "A ROCKET visitor's pass? Oh, the\n"
	.string "lost-and-found is full of them.\p"
	.string "… … …\p"
	.string "Here's one with a number written\n"
	.string "on the back. “2nd: 04.”$"

HoennSeek_Text_SafeCounter:
	.string "Under the counter's glass, someone\n"
	.string "taped a slip of paper long ago.\p"
	.string "“3rd: 33. Never forget it.”$"

HoennSeek_Text_SafeCounterPlain:
	.string "The prize counter's glass.\n"
	.string "It's been polished spotless.$"

HoennSeek_Text_SafeWallLocked:
	.string "A safe behind a loose panel. It\n"
	.string "takes three numbers. You don't\l"
	.string "have them all yet.$"

HoennSeek_Text_SafeWallPlain:
	.string "One panel of the wall is loose.$"

HoennSeek_Text_SafeWallEmpty:
	.string "The safe is empty now.$"

HoennSeek_Text_SafeOpens:
	.string "17… 04… 33…\p"
	.string "Click. The safe swung open!\p"
	.string "Inside: an AMULET COIN, a TM case\n"
	.string "that was never opened, a sealed\l"
	.string "letter and a page from a lab file.$"

HoennSeek_Text_SafeLetter:
	.string "The page says PROJECT: M,\n"
	.string "CINNABAR. JENNY will want it\l"
	.string "as her evidence.\p"
	.string "The letter is addressed “To my\n"
	.string "son.” It was never sent.\p"
	.string "GIOVANNI's son… They say a\n"
	.string "red-haired boy trains on ROUTE 22\l"
	.string "at night.$"

@ K2 A letter never sent: the letter from K1's safe, "To my son". SILVER waits
@ on ROUTE 22 at night (FLAG_HOENN_HIDE_SILVER_LETTER, HoennUpdateStories). He
@ won't touch it; you read it out (GIOVANNI's words, approved by Brock, Dec 12:
@ one line a box), then give it to him or tear it up as he asks. Either way he
@ battles you (his INDIGO battle: the 2.1-08 ladder and milestone teams) and you
@ get 2 STAR PIECES. Afterwards he stands outside VIRIDIAN's GYM some nights,
@ with one line for each choice.
HoennSeek_EventScript_SilverLetter::
	lock
	faceplayer
	checkitemspace ITEM_STAR_PIECE, 2
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_SilverLetterMeet, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_SilverLetterRead, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_GiovanniLetter1, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_GiovanniLetter2, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_GiovanniLetter3, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_GiovanniLetter4, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_GiovanniLetter5, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_GiovanniLetter6, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_GiovanniLetter7, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_SilverLetterSilence, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_SilverLetterChoice, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_SilverLetterTear
	msgbox HoennSeek_Text_SilverLetterGive, MSGBOX_DEFAULT
	setflag FLAG_HOENN_LETTER_GIVEN
	goto HoennSeek_EventScript_SilverLetterBattle
HoennSeek_EventScript_SilverLetterTear:
	msgbox HoennSeek_Text_SilverLetterTear, MSGBOX_DEFAULT
HoennSeek_EventScript_SilverLetterBattle:
	closemessage
	call HoennSeek_EventScript_SilverBattle
	setflag FLAG_HOENN_LETTER_DONE
	goto_if_set FLAG_HOENN_LETTER_GIVEN, HoennSeek_EventScript_SilverLetterKept
	msgbox HoennSeek_Text_SilverLetterAfterTorn, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_SilverLetterReward
HoennSeek_EventScript_SilverLetterKept:
	msgbox HoennSeek_Text_SilverLetterAfterGiven, MSGBOX_DEFAULT
HoennSeek_EventScript_SilverLetterReward:
	giveitem ITEM_STAR_PIECE, 2
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_SILVER_LETTER
	setflag FLAG_HOENN_HIDE_SILVER_LETTER
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

@ Outside VIRIDIAN's GYM, MON/WED/FRI nights once the letter is settled.
HoennSeek_EventScript_SilverGym::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_LETTER_GIVEN, HoennSeek_EventScript_SilverGymKept
	msgbox HoennSeek_Text_SilverGymTorn, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_SilverGymKept:
	msgbox HoennSeek_Text_SilverGymKept, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_SilverLetterMeet:
	.string "SILVER: …What do you want?\p"
	.string "A letter? From him?\n"
	.string "I'm not touching it.\p"
	.string "Read it if you want.\n"
	.string "I don't care.$"

HoennSeek_Text_SilverLetterRead:
	.string "{NARRATION}You opened the letter and read it\n"
	.string "out loud.$"

HoennSeek_Text_GiovanniLetter1:
	.string "{NARRATION}“To my son,$"

HoennSeek_Text_GiovanniLetter2:
	.string "{NARRATION}A child beat me today. The third\n"
	.string "time. I think he'll be the last.$"

HoennSeek_Text_GiovanniLetter3:
	.string "{NARRATION}I told you that strength was the\n"
	.string "only thing that mattered. I built\l"
	.string "everything I have on that, and I\l"
	.string "made you watch me do it.$"

HoennSeek_Text_GiovanniLetter4:
	.string "{NARRATION}It isn't true. Today I watched that\n"
	.string "child's POKéMON get up again and\l"
	.string "again for him, and I couldn't name\l"
	.string "one of mine that would do the same\l"
	.string "for me.$"

HoennSeek_Text_GiovanniLetter5:
	.string "{NARRATION}I'm leaving. I won't ask you to\n"
	.string "forgive me. I won't ask you to\l"
	.string "follow me.$"

HoennSeek_Text_GiovanniLetter6:
	.string "{NARRATION}Don't become what I was.\n"
	.string "Become something I couldn't.$"

HoennSeek_Text_GiovanniLetter7:
	.string "{NARRATION}Your father”$"

HoennSeek_Text_SilverLetterSilence:
	.string "SILVER: …\p"
	.string "…Doesn't change anything.$"

HoennSeek_Text_SilverLetterChoice:
	.string "{NARRATION}Give SILVER the letter?\n"
	.string "(NO: tear it up, as he asks.)$"

HoennSeek_Text_SilverLetterGive:
	.string "SILVER took it from you\n"
	.string "without a word.\p"
	.string "…Battle me. Now.$"

HoennSeek_Text_SilverLetterTear:
	.string "SILVER: Tear it up.\p"
	.string "{NARRATION}You tore the letter in half,\n"
	.string "then in half again.\p"
	.string "SILVER: …Battle me. Now.$"

HoennSeek_Text_SilverLetterAfterGiven:
	.string "SILVER: I'm keeping it.\n"
	.string "Not because of him.\p"
	.string "Here. Take these. I don't want\n"
	.string "to owe you anything.$"

HoennSeek_Text_SilverLetterAfterTorn:
	.string "SILVER: Good.\p"
	.string "…Thanks.\p"
	.string "Here. Take these. I don't want\n"
	.string "to owe you anything.$"

HoennSeek_Text_SilverGymKept:
	.string "SILVER: He trained here.\n"
	.string "I come to see what's left.\p"
	.string "…Nothing much. That's fine.$"

HoennSeek_Text_SilverGymTorn:
	.string "SILVER: Don't ask why I'm here.\p"
	.string "…I just like it better now\n"
	.string "that it's BLUE's.$"

@ ================================================================ routes and side towns (line 4)
@ K14 Lost in DIGLETT'S CAVE: a PEWTER mother's daughter walked into the cave
@ to see the ships at VERMILION. Halfway through, a DUGTRIO keeps popping up in
@ front of her (a scaled wild battle you can catch); then she goes on to
@ VERMILION and phones home from the POKéMON CENTER. TM106 SUPER FANG.
HoennSeek_EventScript_LostMother::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_LOST_DONE, HoennSeek_EventScript_LostMotherAfter
	goto_if_set FLAG_HOENN_LOST_TOLD, HoennSeek_EventScript_LostMotherWaiting
	msgbox HoennSeek_Text_LostMother, MSGBOX_DEFAULT
	setflag FLAG_HOENN_LOST_TOLD
	release
	end
HoennSeek_EventScript_LostMotherWaiting:
	msgbox HoennSeek_Text_LostMotherWaiting, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_LostMotherAfter:
	msgbox HoennSeek_Text_LostMotherAfter, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_LostCave::
	lockall
	applymovement LOCALID_HOENN_LOST_CAVE, Common_Movement_FacePlayer
	waitmovement 0
	msgbox HoennSeek_Text_LostCave, MSGBOX_DEFAULT
	playmoncry SPECIES_DUGTRIO, CRY_MODE_ENCOUNTER
	msgbox HoennSeek_Text_LostDugtrio, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setvar VAR_0x8004, SPECIES_DUGTRIO
	special HoennSetupScaledWildBattle
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	removeobject LOCALID_HOENN_LOST_DUGTRIO
	msgbox HoennSeek_Text_LostThanks, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_LOST_CAVE
	setflag FLAG_HOENN_LOST_FOUND
	setflag FLAG_HOENN_HIDE_LOST_CAVE
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

HoennSeek_EventScript_LostPhone::
	lock
	faceplayer
	checkitemspace ITEM_TM106
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_LostPhone, MSGBOX_DEFAULT
	giveitem ITEM_TM106
	setflag FLAG_HOENN_LOST_DONE
	msgbox HoennSeek_Text_LostPhoneBye, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_HOENN_HIDE_LOST_PC
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

HoennSeek_EventScript_LostHome::
	msgbox HoennSeek_Text_LostHome, MSGBOX_NPC
	end

HoennSeek_Text_LostMother:
	.string "My daughter went off to see the\n"
	.string "big ships in VERMILION.\p"
	.string "Through DIGLETT'S CAVE! On her own!\n"
	.string "She's only seven!\p"
	.string "Please, if you're going that way,\n"
	.string "would you look for her?$"

HoennSeek_Text_LostMotherWaiting:
	.string "She took the cave east of here.\n"
	.string "Please find her!$"

HoennSeek_Text_LostMotherAfter:
	.string "She called me from VERMILION!\n"
	.string "Thank you for getting her there.\p"
	.string "She still talks about the ships.$"

HoennSeek_Text_LostCave:
	.string "That DUGTRIO won't let me past!\n"
	.string "Every time I move, it pops up\l"
	.string "right in front of me!$"

HoennSeek_Text_LostDugtrio:
	.string "DUGTRIO popped up again!$"

HoennSeek_Text_LostThanks:
	.string "You did it! I can see the light\n"
	.string "at the end from here.\p"
	.string "I'll call Mom from VERMILION's\n"
	.string "POKéMON CENTER. Meet me there!$"

HoennSeek_Text_LostPhone:
	.string "I called Mom! She was really mad,\n"
	.string "and then really happy.\p"
	.string "She said to give you this. It was\n"
	.string "hers, from when she was a TRAINER.$"

HoennSeek_Text_LostPhoneBye:
	.string "SUPER FANG cuts anything's HP in\n"
	.string "half. Mom says it's not fair.\p"
	.string "I saw the ships! Now I'm going\n"
	.string "home the long way round.$"

HoennSeek_Text_LostHome:
	.string "I'm not allowed in the cave anymore.\n"
	.string "But I saw the ships!$"

@ ---------------------------------------------------------------- K13
@ K13 Off the rails: once the MAGNET TRAIN runs, SAFFRON station's engineer
@ says it keeps stopping between stations. A SILPH test PORYGON got into the
@ ticket gates' computers: it jumps from SAFFRON's gate to GOLDENROD's and back,
@ until the engineer cuts the line and it's stuck (a scaled wild battle, holding
@ an UP-GRADE). The station master's thanks: free rides for life (Brock: the
@ train takes a PASS, so it's symbolic).
HoennSeek_EventScript_RailsEngineer::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_RAILS_DONE, HoennSeek_EventScript_RailsEngineerAfter
	goto_if_set FLAG_HOENN_RAILS_TOLD, HoennSeek_EventScript_RailsEngineerWaiting
	msgbox HoennSeek_Text_RailsEngineer, MSGBOX_DEFAULT
	setflag FLAG_HOENN_RAILS_TOLD
	release
	end
HoennSeek_EventScript_RailsEngineerWaiting:
	msgbox HoennSeek_Text_RailsEngineerWaiting, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_RailsEngineerAfter:
	msgbox HoennSeek_Text_RailsEngineerAfter, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_RailsGateSaffron::
	lockall
	goto_if_set FLAG_HOENN_RAILS_DONE, HoennSeek_EventScript_RailsGatePlain
	goto_if_unset FLAG_HOENN_RAILS_TOLD, HoennSeek_EventScript_RailsGatePlain
	goto_if_set FLAG_HOENN_RAILS_CHASE_2, HoennSeek_EventScript_RailsCaught
	goto_if_set FLAG_HOENN_RAILS_CHASE_1, HoennSeek_EventScript_RailsGateEmpty
	msgbox HoennSeek_Text_RailsJumpWest, MSGBOX_DEFAULT
	setflag FLAG_HOENN_RAILS_CHASE_1
	releaseall
	end

HoennSeek_EventScript_RailsGateGoldenrod::
	lockall
	goto_if_set FLAG_HOENN_RAILS_DONE, HoennSeek_EventScript_RailsGatePlain
	goto_if_unset FLAG_HOENN_RAILS_CHASE_1, HoennSeek_EventScript_RailsGatePlain
	goto_if_set FLAG_HOENN_RAILS_CHASE_2, HoennSeek_EventScript_RailsGateEmpty
	msgbox HoennSeek_Text_RailsJumpEast, MSGBOX_DEFAULT
	setflag FLAG_HOENN_RAILS_CHASE_2
	releaseall
	end

HoennSeek_EventScript_RailsCaught:
	msgbox HoennSeek_Text_RailsCaught, MSGBOX_DEFAULT
	playmoncry SPECIES_PORYGON, CRY_MODE_ENCOUNTER
	waitmoncry
	closemessage
	setflag FLAG_HOENN_RAILS_DONE
	setvar VAR_0x8004, SPECIES_PORYGON
	special HoennSetupScaledWildBattle
	setvar VAR_0x8005, MOVE_NONE
	setvar VAR_0x8006, FALSE
	setvar VAR_0x8007, ITEM_UP_GRADE
	special HoennTuneWildMon
	dowildbattle
	msgbox HoennSeek_Text_RailsThanks, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_RailsGateEmpty:
	msgbox HoennSeek_Text_RailsGateEmpty, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_RailsGatePlain:
	msgbox HoennSeek_Text_RailsGatePlain, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_Text_RailsEngineer:
	.string "The MAGNET TRAIN keeps stopping\n"
	.string "dead between stations.\p"
	.string "SILPH CO. says it's a “software\n"
	.string "issue.” I say something's living\l"
	.string "in the ticket gate's computer.\p"
	.string "Go on, take a look at the gate.$"

HoennSeek_Text_RailsEngineerWaiting:
	.string "Check the ticket gates' computers.\n"
	.string "Here, and in GOLDENROD.$"

HoennSeek_Text_RailsEngineerAfter:
	.string "A PORYGON in the gates! SILPH CO.\n"
	.string "owes me a new keyboard.\p"
	.string "The station master says you ride\n"
	.string "free, for life. You've earned it.$"

HoennSeek_Text_RailsJumpWest:
	.string "The gate's screen is full of\n"
	.string "pink and blue blocks…\p"
	.string "A PORYGON's face flashed up, and\n"
	.string "it zipped down the line!\p"
	.string "The screen now says:\n"
	.string "NOW ARRIVING, GOLDENROD.$"

HoennSeek_Text_RailsJumpEast:
	.string "There it is, in GOLDENROD's gate!\p"
	.string "PORYGON blinked at you and shot\n"
	.string "back down the line.\p"
	.string "The screen now says:\n"
	.string "NOW ARRIVING, SAFFRON.$"

HoennSeek_Text_RailsCaught:
	.string "PORYGON is back in SAFFRON's gate!\p"
	.string "The engineer yanked the cable out\n"
	.string "of the wall. PORYGON is stuck!\p"
	.string "It popped out of the screen!$"

HoennSeek_Text_RailsThanks:
	.string "The trains are running\n"
	.string "on time again.\p"
	.string "The station master stamped your\n"
	.string "PASS: FREE RIDES, FOR LIFE.$"

HoennSeek_Text_RailsGateEmpty:
	.string "The screen just says: CHECKING…$"

HoennSeek_Text_RailsGatePlain:
	.string "The ticket gate's computer.\n"
	.string "It's humming quietly.$"

@ ---------------------------------------------------------------- K15
@ K15 DIGLETT's last stand (the anime's "Dig Those Diglett!"): ROUTE 11's
@ crew wants to blast a road through DIGLETT'S CAVE, and their machines break
@ every night. A DIGLETT in the tunnel shows why: the blast would bring down the
@ forest above the tunnels. No battle: PEWTER MUSEUM lends you the cave map, and
@ the foreman reroutes. ROCKY HELMET (the crew's) and SOFT SAND (the DIGLETT's).
HoennSeek_EventScript_DiglettForeman::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_DIGLETT_DONE, HoennSeek_EventScript_DiglettForemanAfter
	goto_if_set FLAG_HOENN_DIGLETT_MAP, HoennSeek_EventScript_DiglettForemanMap
	goto_if_set FLAG_HOENN_DIGLETT_TOLD, HoennSeek_EventScript_DiglettForemanWaiting
	msgbox HoennSeek_Text_DiglettForeman, MSGBOX_DEFAULT
	setflag FLAG_HOENN_DIGLETT_TOLD
	release
	end
HoennSeek_EventScript_DiglettForemanWaiting:
	msgbox HoennSeek_Text_DiglettForemanWaiting, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DiglettForemanMap:
	checkitemspace ITEM_ROCKY_HELMET
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_DiglettForemanMap, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_DiglettForemanGifts, MSGBOX_DEFAULT
	giveitem ITEM_ROCKY_HELMET
	giveitem ITEM_SOFT_SAND
	setflag FLAG_HOENN_DIGLETT_DONE
	release
	end
HoennSeek_EventScript_DiglettForemanAfter:
	msgbox HoennSeek_Text_DiglettForemanAfter, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_DiglettTunnel::
	lock
	faceplayer
	playmoncry SPECIES_DIGLETT, CRY_MODE_NORMAL
	waitmoncry
	goto_if_unset FLAG_HOENN_DIGLETT_TOLD, HoennSeek_EventScript_DiglettTunnelPlain
	goto_if_set FLAG_HOENN_DIGLETT_DONE, HoennSeek_EventScript_DiglettTunnelAfter
	msgbox HoennSeek_Text_DiglettTunnel, MSGBOX_DEFAULT
	setflag FLAG_HOENN_DIGLETT_SEEN
	release
	end
HoennSeek_EventScript_DiglettTunnelPlain:
	msgbox HoennSeek_Text_DiglettTunnelPlain, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DiglettTunnelAfter:
	msgbox HoennSeek_Text_DiglettTunnelAfter, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_DiglettMuseum::
	lock
	faceplayer
	goto_if_unset FLAG_HOENN_DIGLETT_SEEN, PewterCity_Museum_1F_EventScript_ReceptionistPlain
	goto_if_set FLAG_HOENN_DIGLETT_MAP, PewterCity_Museum_1F_EventScript_ReceptionistPlain
	msgbox HoennSeek_Text_DiglettMuseum, MSGBOX_DEFAULT
	setflag FLAG_HOENN_DIGLETT_MAP
	release
	end

HoennSeek_Text_DiglettForeman:
	.string "FOREMAN: We're blasting a road\n"
	.string "through DIGLETT'S CAVE to PEWTER.\l"
	.string "It'll save everyone an hour!\p"
	.string "Only, every night our machines get\n"
	.string "wrecked. Holes all round the site.\p"
	.string "If you're going through the cave,\n"
	.string "find out who's digging, will you?$"

HoennSeek_Text_DiglettForemanWaiting:
	.string "FOREMAN: Holes again last night.\n"
	.string "Someone in that cave knows why.$"

HoennSeek_Text_DiglettForemanMap:
	.string "FOREMAN: The DIGLETT? And the\n"
	.string "forest's sitting on their tunnels?\p"
	.string "… … …\p"
	.string "That map doesn't lie. One blast,\n"
	.string "and the whole woods comes down.\p"
	.string "Fine. We'll go round. It's a\n"
	.string "longer road, but it's a road.$"

HoennSeek_Text_DiglettForemanGifts:
	.string "FOREMAN: Here. The crew's spare\n"
	.string "helmet. And the DIGLETT left this\l"
	.string "sand on the bulldozer.$"

HoennSeek_Text_DiglettForemanAfter:
	.string "FOREMAN: The road goes round the\n"
	.string "forest now. Not one hole since.$"

HoennSeek_Text_DiglettTunnel:
	.string "The DIGLETT pointed its nose at the\n"
	.string "ceiling, then toward ROUTE 11.\p"
	.string "Roots hang down through the rock\n"
	.string "here. There's a forest right above\l"
	.string "these tunnels.\p"
	.string "If the crew blasts through, it\n"
	.string "comes down. So they've been\l"
	.string "digging under the machines.\p"
	.string "PEWTER MUSEUM keeps a map of the\n"
	.string "cave. That would prove it.$"

HoennSeek_Text_DiglettTunnelPlain:
	.string "Dig dig!$"

HoennSeek_Text_DiglettTunnelAfter:
	.string "The DIGLETT looks very\n"
	.string "pleased with itself.$"

HoennSeek_Text_DiglettMuseum:
	.string "A map of DIGLETT'S CAVE? We have\n"
	.string "the old survey, with the forest\l"
	.string "drawn above it.\p"
	.string "Take it to the crew, by all means.\n"
	.string "Just bring it back!$"

@ ---------------------------------------------------------------- K24
@ K24 The CLEFAIRY's ship (the anime's "Clefairy Tales"): on a dance night
@ (Monday, FLAG_HOENN_HIDE_CLEFAIRY_DANCE clear), a CLEFAIRY in MT. MOON's
@ square (MtMoon_Outside_hns, in the sand south of the ring) tugs at you and shows you the pile of rocks and scrap they've stacked
@ for years: their ship home. It needs something that shines like the moon: a
@ MOON STONE on top. STARDUST and a CLEFAIRY DOLL.
HoennSeek_EventScript_ShipClefairy::
	lock
	faceplayer
	playmoncry SPECIES_CLEFAIRY, CRY_MODE_NORMAL
	waitmoncry
	goto_if_set FLAG_HOENN_SHIP_DONE, HoennSeek_EventScript_ShipClefairyAfter
	goto_if_set FLAG_HOENN_HIDE_CLEFAIRY_DANCE, HoennSeek_EventScript_StoryRelease
	goto_if_set FLAG_HOENN_SHIP_TOLD, HoennSeek_EventScript_ShipClefairyWaiting
	msgbox HoennSeek_Text_ShipClefairy, MSGBOX_DEFAULT
	setflag FLAG_HOENN_SHIP_TOLD
	release
	end
HoennSeek_EventScript_ShipClefairyWaiting:
	msgbox HoennSeek_Text_ShipClefairyWaiting, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ShipClefairyAfter:
	msgbox HoennSeek_Text_ShipClefairyAfter, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_ShipPile::
	lockall
	goto_if_set FLAG_HOENN_SHIP_DONE, HoennSeek_EventScript_ShipPileDone
	goto_if_unset FLAG_HOENN_SHIP_TOLD, HoennSeek_EventScript_ShipPilePlain
	checkitem ITEM_MOON_STONE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ShipPileNeeds
	msgbox HoennSeek_Text_ShipPileAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_StoryReleaseAll
	checkitemspace ITEM_STARDUST, 3
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	removeitem ITEM_MOON_STONE
	playse SE_SHINY
	msgbox HoennSeek_Text_ShipPileStone, MSGBOX_DEFAULT
	playmoncry SPECIES_CLEFAIRY, CRY_MODE_NORMAL
	waitmoncry
	giveitem ITEM_STARDUST, 3
	givedecoration DECOR_CLEFAIRY_DOLL
	setflag FLAG_HOENN_SHIP_DONE
	msgbox HoennSeek_Text_ShipPileThanks, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_ShipPileNeeds:
	msgbox HoennSeek_Text_ShipPileNeeds, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_ShipPilePlain:
	msgbox HoennSeek_Text_ShipPilePlain, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_ShipPileDone:
	msgbox HoennSeek_Text_ShipPileDone, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_StoryReleaseAll::
	releaseall
	end

HoennSeek_Text_ShipClefairy:
	.string "CLEFAIRY tugged at your sleeve and\n"
	.string "pointed at a pile of rocks and scrap\l"
	.string "in the sand.\p"
	.string "It waved its arms at the night sky.\n"
	.string "Up! Up, toward the moon!$"

HoennSeek_Text_ShipClefairyWaiting:
	.string "CLEFAIRY keeps pointing at its pile,\n"
	.string "then at the moon.$"

HoennSeek_Text_ShipClefairyAfter:
	.string "CLEFAIRY is polishing the MOON\n"
	.string "STONE on top of its ship.$"

HoennSeek_Text_ShipPilePlain:
	.string "A pile of rocks and old scrap,\n"
	.string "stacked very carefully.$"

HoennSeek_Text_ShipPileNeeds:
	.string "The CLEFAIRY's ship. There's a\n"
	.string "round gap right on top.\p"
	.string "Something that shines like the moon\n"
	.string "would fit there.$"

HoennSeek_Text_ShipPileAsk:
	.string "The CLEFAIRY's ship. There's a\n"
	.string "round gap right on top.\p"
	.string "Put a MOON STONE there?$"

HoennSeek_Text_ShipPileStone:
	.string "The MOON STONE fit perfectly. The\n"
	.string "whole pile seemed to glow!$"

HoennSeek_Text_ShipPileThanks:
	.string "The CLEFAIRY danced around their\n"
	.string "ship and left gifts at your feet.$"

HoennSeek_Text_ShipPileDone:
	.string "The CLEFAIRY's ship, with a MOON\n"
	.string "STONE shining on top.$"

@ ---------------------------------------------------------------- K12
@ K12 The old challenger: GORDON, a veteran with a TAUROS, camps by VICTORY
@ ROAD's side cave on ROUTE 23 once you have 8 KANTO BADGES. Eleven times he's
@ walked into the LEAGUE and out again. Three SATURDAYS he battles you, each
@ team stronger (BROOKE_3, BROOKE_4, CALVIN_2); then he's gone. The next week
@ INDIGO's POKéMON CENTER says he got to AGATHA, and on SATURDAY he's back at
@ camp, packing, for one last battle (CALVIN_3): TM122 DOUBLE-EDGE. He retires
@ to his daughter's house on ROUTE 2, where his granddaughter NELL battles you
@ once with the young TAUROS he gave her (CALVIN_4).
HoennSeek_EventScript_GordonCamp::
	lock
	faceplayer
	goto_if_eq VAR_HOENN_STORY_GORDON, HOENN_GORDON_HEARD, HoennSeek_EventScript_GordonLast
	goto_if_ge VAR_HOENN_STORY_GORDON, HOENN_GORDON_WON_3, HoennSeek_EventScript_GordonGone
	goto_if_ne VAR_HOENN_STORY_GORDON, HOENN_GORDON_NONE, HoennSeek_EventScript_GordonCheckDay
	msgbox HoennSeek_Text_GordonMeet, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_GORDON, HOENN_GORDON_MET
HoennSeek_EventScript_GordonCheckDay:
	specialvar VAR_RESULT, GetDayOfWeek
	goto_if_ne VAR_RESULT, HOENN_SATURDAY, HoennSeek_EventScript_GordonNotSaturday
	goto_if_set FLAG_HOENN_WEEKLY_GORDON, HoennSeek_EventScript_GordonNextWeek
	goto_if_eq VAR_HOENN_STORY_GORDON, HOENN_GORDON_WON_1, HoennSeek_EventScript_GordonBattle2
	goto_if_eq VAR_HOENN_STORY_GORDON, HOENN_GORDON_WON_2, HoennSeek_EventScript_GordonBattle3
	msgbox HoennSeek_Text_GordonRule1, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_BROOKE_3, HoennSeek_Text_GordonDefeat1
	setflag FLAG_HOENN_WEEKLY_GORDON
	setvar VAR_HOENN_STORY_GORDON, HOENN_GORDON_WON_1
	msgbox HoennSeek_Text_GordonAfter1, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GordonBattle2:
	msgbox HoennSeek_Text_GordonRule2, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_BROOKE_4, HoennSeek_Text_GordonDefeat2
	setflag FLAG_HOENN_WEEKLY_GORDON
	setvar VAR_HOENN_STORY_GORDON, HOENN_GORDON_WON_2
	msgbox HoennSeek_Text_GordonAfter2, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GordonBattle3:
	msgbox HoennSeek_Text_GordonRule3, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_CALVIN_2, HoennSeek_Text_GordonDefeat3
	setflag FLAG_HOENN_WEEKLY_GORDON
	setvar VAR_HOENN_STORY_GORDON, HOENN_GORDON_WON_3
	msgbox HoennSeek_Text_GordonAfter3, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GordonNotSaturday:
	msgbox HoennSeek_Text_GordonNotSaturday, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GordonNextWeek:
	msgbox HoennSeek_Text_GordonNextWeek, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GordonGone:
	msgbox HoennSeek_Text_GordonAfter3Again, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GordonLast:
	msgbox HoennSeek_Text_GordonBack, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_GordonLastLater
	checkitemspace ITEM_TM122
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_GordonLastRule, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_CALVIN_3, HoennSeek_Text_GordonDefeatLast
	msgbox HoennSeek_Text_GordonLastAfter, MSGBOX_DEFAULT
	giveitem ITEM_TM122
	setflag FLAG_HOENN_WEEKLY_GORDON
	setvar VAR_HOENN_STORY_GORDON, HOENN_GORDON_RETIRED
	msgbox HoennSeek_Text_GordonGoodbye, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_GORDON
	removeobject LOCALID_HOENN_GORDON_TAUROS
	setflag FLAG_HOENN_HIDE_GORDON_CAMP
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end
HoennSeek_EventScript_GordonLastLater:
	msgbox HoennSeek_Text_GordonLastLater, MSGBOX_DEFAULT
	release
	end

@ The INDIGO POKéMON CENTER's COOLTRAINER (map.json script unchanged, one goto).
HoennSeek_EventScript_GordonIndigo::
	goto_if_ne VAR_HOENN_STORY_GORDON, HOENN_GORDON_WON_3, IndigoPlateau_EventScript_CooltrainerPlain
	goto_if_set FLAG_HOENN_WEEKLY_GORDON, IndigoPlateau_EventScript_CooltrainerPlain
	lock
	faceplayer
	msgbox HoennSeek_Text_GordonIndigo, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_GORDON, HOENN_GORDON_HEARD
	release
	end

@ ROUTE 2's house, once he's retired.
HoennSeek_EventScript_GordonHome::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_STAMP_WALLACE, HoennSeek_EventScript_GordonHomeChampion
	goto_if_set FLAG_IS_KANTO_CHAMPION, HoennSeek_EventScript_GordonHomeKanto
	msgbox HoennSeek_Text_GordonHome, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GordonHomeKanto:
	msgbox HoennSeek_Text_GordonHomeKanto, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GordonHomeChampion:
	msgbox HoennSeek_Text_GordonHomeChampion, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_GordonGranddaughter::
	lock
	faceplayer
	goto_if_defeated TRAINER_CALVIN_4, HoennSeek_EventScript_GordonGranddaughterAfter
	msgbox HoennSeek_Text_NellIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_CALVIN_4, HoennSeek_Text_NellDefeat
	msgbox HoennSeek_Text_NellAfterBattle, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GordonGranddaughterAfter:
	msgbox HoennSeek_Text_NellAfter, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_GordonMeet:
	.string "Eleven times I've walked into that\n"
	.string "LEAGUE. Eleven times I've walked out.\p"
	.string "Name's GORDON. Me and my TAUROS\n"
	.string "have been camping here a long while.\p"
	.string "You've got eight BADGES, I can tell.\n"
	.string "Battle me on SATURDAYS, would you?\p"
	.string "One day a week, I need someone to\n"
	.string "show me what I'm doing wrong.$"

HoennSeek_Text_GordonNotSaturday:
	.string "SATURDAYS, kid. The rest of the week\n"
	.string "I think about what went wrong.$"

HoennSeek_Text_GordonNextWeek:
	.string "That's enough for one week.\n"
	.string "Same time next SATURDAY.$"

HoennSeek_Text_GordonRule1:
	.string "SATURDAY! Good.\p"
	.string "This week's rule: I don't switch.\n"
	.string "I always pull out too early. Not today.$"

HoennSeek_Text_GordonDefeat1:
	.string "Stayed in, and lost anyway.\n"
	.string "Still, it felt more honest.$"

HoennSeek_Text_GordonAfter1:
	.string "One of three, I figure. Come back\n"
	.string "next SATURDAY. I'll be ready.$"

HoennSeek_Text_GordonRule2:
	.string "This week, hit my weaknesses. Every\n"
	.string "one. LANCE won't go easy on them.$"

HoennSeek_Text_GordonDefeat2:
	.string "So that's what they look like from\n"
	.string "the other side.$"

HoennSeek_Text_GordonAfter2:
	.string "Two of three. Next SATURDAY,\n"
	.string "don't hold anything back.$"

HoennSeek_Text_GordonRule3:
	.string "Last one. Go all out, kid.\n"
	.string "My TAUROS never learned to wait.\l"
	.string "Same as me.$"

HoennSeek_Text_GordonDefeat3:
	.string "Ha! Now THAT was a battle.$"

HoennSeek_Text_GordonAfter3:
	.string "That's it. I'm going in again.\n"
	.string "Twelfth time.\p"
	.string "If you're up at INDIGO next week,\n"
	.string "ask around. Somebody will know\l"
	.string "how far I got.$"

HoennSeek_Text_GordonAfter3Again:
	.string "Twelfth time's the charm.\n"
	.string "Or it's the last. One or the other.$"

HoennSeek_Text_GordonIndigo:
	.string "The old guy with the TAUROS?\n"
	.string "GORDON? He came through last week.\p"
	.string "He got to AGATHA this time. Furthest\n"
	.string "he's ever gone, he said.\p"
	.string "He asked me to tell you. Said he'd be\n"
	.string "at his camp on SATURDAY, packing up.$"

HoennSeek_Text_GordonBack:
	.string "AGATHA. Twelve tries, and I got to\n"
	.string "AGATHA. She's something else.\p"
	.string "I'm done, kid. I'm too old to keep\n"
	.string "sleeping in a tent.\p"
	.string "But I've got my best team with me.\n"
	.string "One last battle?$"

HoennSeek_Text_GordonLastLater:
	.string "No rush. I'll be packing all day.$"

HoennSeek_Text_GordonLastRule:
	.string "No rules this time.\n"
	.string "Just the two of us. Let's go!$"

HoennSeek_Text_GordonDefeatLast:
	.string "…Thank you, kid. That's how I\n"
	.string "wanted to finish.$"

HoennSeek_Text_GordonLastAfter:
	.string "Here. My TAUROS's favorite move.\n"
	.string "It's never once held back.$"

HoennSeek_Text_GordonGoodbye:
	.string "My daughter's got a house on ROUTE 2.\n"
	.string "She's kept a room for me for years.\p"
	.string "Drop by sometime. My granddaughter's\n"
	.string "going to want to meet you.$"

HoennSeek_Text_GordonHome:
	.string "GORDON: You found the place!\p"
	.string "From this window you can see the\n"
	.string "road to the LEAGUE. I like knowing\l"
	.string "it's there. I don't need to walk it.$"

HoennSeek_Text_GordonHomeKanto:
	.string "GORDON: The CHAMPION of KANTO, in my\n"
	.string "daughter's kitchen!\p"
	.string "You got further in one try than I did\n"
	.string "in twelve. I couldn't be prouder.$"

HoennSeek_Text_GordonHomeChampion:
	.string "GORDON: I read about HOENN's LEAGUE\n"
	.string "in the paper. Two regions, kid!\p"
	.string "You got further than I ever did.\n"
	.string "I tell everyone I battled you first.$"

HoennSeek_Text_NellIntro:
	.string "You're the trainer Grandpa talks\n"
	.string "about! He gave me his TAUROS's calf.\p"
	.string "I'm going to the LEAGUE one day.\n"
	.string "Battle me!$"

HoennSeek_Text_NellDefeat:
	.string "Aw… Grandpa said you'd be tough.$"

HoennSeek_Text_NellAfterBattle:
	.string "I'll train every day. Not just on\n"
	.string "SATURDAYS, like Grandpa did!$"

HoennSeek_Text_NellAfter:
	.string "My TAUROS charges at everything.\n"
	.string "Grandpa says it's a family thing.$"

@ ---------------------------------------------------------------- K31
@ K31 The NUGGET BRIDGE reunion: every SATURDAY the old NUGGET BRIDGE five line
@ up on ROUTE 24 again (FLAG_HOENN_HIDE_NUGGET_FIVE; HoennUpdateStories clears
@ their trainer flags on the first map load of each SATURDAY). The man at the
@ end recruits for VERMILION's POKéMON FAN CLUB and gives a NUGGET once a week
@ to whoever beats all five.
HoennSeek_EventScript_Nugget1::
	trainerbattle_single TRAINER_ROSE_2, HoennSeek_Text_Nugget1Seen, HoennSeek_Text_Nugget1Beaten, HoennSeek_EventScript_NuggetBeaten
	msgbox HoennSeek_Text_Nugget1After, MSGBOX_AUTOCLOSE
	end
HoennSeek_EventScript_Nugget2::
	trainerbattle_single TRAINER_ROSE_3, HoennSeek_Text_Nugget2Seen, HoennSeek_Text_Nugget2Beaten, HoennSeek_EventScript_NuggetBeaten
	msgbox HoennSeek_Text_Nugget2After, MSGBOX_AUTOCLOSE
	end
HoennSeek_EventScript_Nugget3::
	trainerbattle_single TRAINER_DUSTY_2, HoennSeek_Text_Nugget3Seen, HoennSeek_Text_Nugget3Beaten, HoennSeek_EventScript_NuggetBeaten
	msgbox HoennSeek_Text_Nugget3After, MSGBOX_AUTOCLOSE
	end
HoennSeek_EventScript_Nugget4::
	trainerbattle_single TRAINER_DUSTY_3, HoennSeek_Text_Nugget4Seen, HoennSeek_Text_Nugget4Beaten, HoennSeek_EventScript_NuggetBeaten
	msgbox HoennSeek_Text_Nugget4After, MSGBOX_AUTOCLOSE
	end
HoennSeek_EventScript_Nugget5::
	trainerbattle_single TRAINER_LOLA_2, HoennSeek_Text_Nugget5Seen, HoennSeek_Text_Nugget5Beaten, HoennSeek_EventScript_NuggetBeaten
	msgbox HoennSeek_Text_Nugget5After, MSGBOX_AUTOCLOSE
	end
HoennSeek_EventScript_NuggetBeaten::
	setflag FLAG_HOENN_NUGGET_TOLD
	release
	end

HoennSeek_EventScript_NuggetRecruiter::
	lock
	faceplayer
	setflag FLAG_HOENN_NUGGET_TOLD
	goto_if_set FLAG_HOENN_WEEKLY_NUGGET_PRIZE, HoennSeek_EventScript_NuggetRecruiterDone
	goto_if_not_defeated TRAINER_ROSE_2, HoennSeek_EventScript_NuggetRecruiterNotYet
	goto_if_not_defeated TRAINER_ROSE_3, HoennSeek_EventScript_NuggetRecruiterNotYet
	goto_if_not_defeated TRAINER_DUSTY_2, HoennSeek_EventScript_NuggetRecruiterNotYet
	goto_if_not_defeated TRAINER_DUSTY_3, HoennSeek_EventScript_NuggetRecruiterNotYet
	goto_if_not_defeated TRAINER_LOLA_2, HoennSeek_EventScript_NuggetRecruiterNotYet
	msgbox HoennSeek_Text_NuggetRecruiterPrize, MSGBOX_DEFAULT
	giveitem ITEM_NUGGET
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	setflag FLAG_HOENN_WEEKLY_NUGGET_PRIZE
	setflag FLAG_HOENN_NUGGET_WON
	msgbox HoennSeek_Text_NuggetRecruiterPitch, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_NuggetRecruiterNotYet:
	msgbox HoennSeek_Text_NuggetRecruiterNotYet, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_NuggetRecruiterDone:
	msgbox HoennSeek_Text_NuggetRecruiterDone, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_Nugget1Seen:
	.string "We were the NUGGET BRIDGE five,\n"
	.string "years ago. Every SATURDAY we\l"
	.string "line up again. I'm first!$"

HoennSeek_Text_Nugget1Beaten:
	.string "Still the first to fall.$"

HoennSeek_Text_Nugget1After:
	.string "Same time next SATURDAY? We'll\n"
	.string "all be here.$"

HoennSeek_Text_Nugget2Seen:
	.string "Remember us? No? We remember\n"
	.string "everyone who got past us!$"

HoennSeek_Text_Nugget2Beaten:
	.string "Okay, we remember you now.$"

HoennSeek_Text_Nugget2After:
	.string "We used to battle for a NUGGET.\n"
	.string "Now we do it for fun.$"

HoennSeek_Text_Nugget3Seen:
	.string "I was in shorts back then.\n"
	.string "Still am, on SATURDAYS!$"

HoennSeek_Text_Nugget3Beaten:
	.string "Shorts don't help, it turns out.$"

HoennSeek_Text_Nugget3After:
	.string "Next week I'm bringing a\n"
	.string "different team. Probably.$"

HoennSeek_Text_Nugget4Seen:
	.string "Four down is where most people\n"
	.string "gave up. Will you?$"

HoennSeek_Text_Nugget4Beaten:
	.string "You didn't give up.$"

HoennSeek_Text_Nugget4After:
	.string "We're the same five every week.\n"
	.string "Funny how that works.$"

HoennSeek_Text_Nugget5Seen:
	.string "Last one! Beat me and the man\n"
	.string "at the end has something for you.$"

HoennSeek_Text_Nugget5Beaten:
	.string "Go on, he's waiting!$"

HoennSeek_Text_Nugget5After:
	.string "The man at the end recruits for\n"
	.string "VERMILION's FAN CLUB now.$"

HoennSeek_Text_NuggetRecruiterNotYet:
	.string "Every SATURDAY the NUGGET BRIDGE\n"
	.string "five line up again, just like old times.\p"
	.string "Beat all five and I'll give you\n"
	.string "a NUGGET. Once a week, mind!$"

HoennSeek_Text_NuggetRecruiterPrize:
	.string "All five! Congratulations!\n"
	.string "Here's your prize.$"

HoennSeek_Text_NuggetRecruiterPitch:
	.string "I used to recruit for something\n"
	.string "else up here. Never mind what.\p"
	.string "These days it's VERMILION's POKéMON\n"
	.string "FAN CLUB. Much nicer people!$"

HoennSeek_Text_NuggetRecruiterDone:
	.string "That's this week's NUGGET.\n"
	.string "See you next SATURDAY!$"

@ ---------------------------------------------------------------- K11
@ K11 A kid from PALLET: ROBIN (one look whoever you play as; "they" in every
@ text) wants to be a trainer but
@ PROF. OAK has no POKéMON left. You watch them catch a PIDGEY on ROUTE 1,
@ then they're a step ahead of you: VIRIDIAN (a battle, 1 POKéMON), PEWTER's
@ GYM door (2), CERULEAN (3, a BADGE: POWER ANKLET and their number). Then they
@ train with you on ROUTE 22 (three tag battles, below). The day after the third,
@ they call from INDIGO PLATEAU (HoennStoriesDueCall); then they're home
@ on ROUTE 1 with a PIDGEOT and a RARE CANDY for you. VAR_HOENN_STORY_ROBIN is
@ HOENN_ROBIN_*. Their teams stay low on purpose: soft battles (Brock, Dec 11).
HoennSeek_EventScript_RobinPallet::
	lock
	faceplayer
	goto_if_eq VAR_HOENN_STORY_ROBIN, HOENN_ROBIN_DONE, HoennSeek_EventScript_RobinEvening
	callnative HoennSeek_NoAutoSpeaker @ no name card yet: they tell you their name here
	msgbox HoennSeek_Text_RobinMeet, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_RobinMeetNo
	msgbox HoennSeek_Text_RobinMeetYes, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_ROBIN
	setflag FLAG_HOENN_HIDE_ROBIN_PALLET
	setvar VAR_HOENN_STORY_ROBIN, HOENN_ROBIN_MET
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end
HoennSeek_EventScript_RobinMeetNo:
	msgbox HoennSeek_Text_RobinMeetNo, MSGBOX_DEFAULT
	release
	end

@ The end: back on ROUTE 1 with their PIDGEOT.
HoennSeek_EventScript_RobinHome::
	lock
	faceplayer
	goto_if_eq VAR_HOENN_STORY_ROBIN, HOENN_ROBIN_DONE, HoennSeek_EventScript_RobinHomeAfter
	checkitemspace ITEM_RARE_CANDY
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_RobinHome, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY
	setvar VAR_HOENN_STORY_ROBIN, HOENN_ROBIN_DONE
	msgbox HoennSeek_Text_RobinHomeGive, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_RobinHomeAfter:
	msgbox HoennSeek_Text_RobinHomeAfter, MSGBOX_DEFAULT
	release
	end

@ ROBIN's schedule once it's over (src/hoenn_stories.c, RobinPlace): OAK's lab on
@ MONDAY, WEDNESDAY and FRIDAY days, PALLET in the evening on the way home.
HoennSeek_EventScript_RobinLab::
	lock
	faceplayer
	msgbox HoennSeek_Text_RobinLab, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_RobinEvening:
	msgbox HoennSeek_Text_RobinEvening, MSGBOX_DEFAULT
	release
	end

@ ROUTE 1: talk to ROBIN or the PIDGEY and you watch the catch.
HoennSeek_EventScript_RobinRoute1::
	lock
	msgbox HoennSeek_Text_RobinWatch, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_ROBIN_R1, Common_Movement_FaceRight
	waitmovement 0
	playse SE_BALL_THROW
	msgbox HoennSeek_Text_RobinThrow1, MSGBOX_DEFAULT
	playse SE_BALL_OPEN
	waitse
	msgbox HoennSeek_Text_RobinBroke1, MSGBOX_DEFAULT
	playse SE_BALL_THROW
	msgbox HoennSeek_Text_RobinThrow2, MSGBOX_DEFAULT
	playse SE_BALL_OPEN
	waitse
	msgbox HoennSeek_Text_RobinBroke2, MSGBOX_DEFAULT
	playse SE_BALL_THROW
	msgbox HoennSeek_Text_RobinThrow3, MSGBOX_DEFAULT
	closemessage
	removeobject LOCALID_HOENN_ROBIN_PIDGEY
	playfanfare MUS_LEVEL_UP
	msgbox HoennSeek_Text_RobinCaught, MSGBOX_DEFAULT
	waitfanfare
	msgbox HoennSeek_Text_RobinCaughtAfter, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_ROBIN_R1
	setflag FLAG_HOENN_HIDE_ROBIN_ROUTE1
	setvar VAR_HOENN_STORY_ROBIN, HOENN_ROBIN_CAUGHT
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

@ VIRIDIAN, PEWTER and CERULEAN: one battle each (the girl's slots for a boy
@ player, the boy's for a girl).
HoennSeek_EventScript_RobinViridian::
	lock
	faceplayer
	goto_if_ne VAR_HOENN_STORY_ROBIN, HOENN_ROBIN_CAUGHT, HoennSeek_EventScript_RobinViridianAfter
	msgbox HoennSeek_Text_RobinViridian, MSGBOX_DEFAULT
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, HoennSeek_EventScript_RobinViridianGirl
	trainerbattle_no_intro TRAINER_LOLA_3, HoennSeek_Text_RobinViridianDefeat
	goto HoennSeek_EventScript_RobinViridianWon
HoennSeek_EventScript_RobinViridianGirl:
	trainerbattle_no_intro TRAINER_RICKY_2, HoennSeek_Text_RobinViridianDefeat
HoennSeek_EventScript_RobinViridianWon:
	setvar VAR_HOENN_STORY_ROBIN, HOENN_ROBIN_VIRIDIAN
HoennSeek_EventScript_RobinViridianAfter:
	msgbox HoennSeek_Text_RobinViridianAfter, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_RobinPewter::
	lock
	faceplayer
	goto_if_ne VAR_HOENN_STORY_ROBIN, HOENN_ROBIN_VIRIDIAN, HoennSeek_EventScript_RobinPewterAfter
	msgbox HoennSeek_Text_RobinPewter, MSGBOX_DEFAULT
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, HoennSeek_EventScript_RobinPewterGirl
	trainerbattle_no_intro TRAINER_LOLA_4, HoennSeek_Text_RobinPewterDefeat
	goto HoennSeek_EventScript_RobinPewterWon
HoennSeek_EventScript_RobinPewterGirl:
	trainerbattle_no_intro TRAINER_RICKY_3, HoennSeek_Text_RobinPewterDefeat
HoennSeek_EventScript_RobinPewterWon:
	setvar VAR_HOENN_STORY_ROBIN, HOENN_ROBIN_PEWTER
HoennSeek_EventScript_RobinPewterAfter:
	msgbox HoennSeek_Text_RobinPewterAfter, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_RobinCerulean::
	lock
	faceplayer
	goto_if_ne VAR_HOENN_STORY_ROBIN, HOENN_ROBIN_PEWTER, HoennSeek_EventScript_RobinCeruleanAfter
	checkitemspace ITEM_POWER_ANKLET
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_RobinCerulean, MSGBOX_DEFAULT
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, HoennSeek_EventScript_RobinCeruleanGirl
	trainerbattle_no_intro TRAINER_ROSE_4, HoennSeek_Text_RobinCeruleanDefeat
	goto HoennSeek_EventScript_RobinCeruleanWon
HoennSeek_EventScript_RobinCeruleanGirl:
	trainerbattle_no_intro TRAINER_RICKY_4, HoennSeek_Text_RobinCeruleanDefeat
HoennSeek_EventScript_RobinCeruleanWon:
	msgbox HoennSeek_Text_RobinCeruleanGift, MSGBOX_DEFAULT
	giveitem ITEM_POWER_ANKLET
	setvar VAR_HOENN_STORY_ROBIN, HOENN_ROBIN_CERULEAN
	setflag FLAG_HOENN_DAILY_ROBIN
	msgbox HoennSeek_Text_RobinCeruleanNumber, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_RobinCeruleanAfter:
	msgbox HoennSeek_Text_RobinCeruleanAfter, MSGBOX_DEFAULT
	release
	end

@ ROUTE 22, after CERULEAN (Bryan, Dec 12: keep ROBIN weak, team up to train
@ them): ROBIN trains in the yard by the LEAGUE gate. Once a day you and ROBIN
@ take on DREW and ELLE, two LEAGUE hopefuls, in a tag battle (you pick three).
@ The hopefuls are at ROBIN's level (HoennRobinSparAce), and every session won
@ adds 3 levels to ROBIN's team (HoennScalePartnerMonLevel); the PIDGEOTTO
@ evolves after the second. After the third, ROBIN heads for INDIGO PLATEAU and
@ the call comes the next day. VAR_HOENN_ROBIN_TRAINED counts the sessions.
HoennSeek_EventScript_RobinRoute22::
	lock
	faceplayer
	goto_if_ge VAR_HOENN_ROBIN_TRAINED, HOENN_ROBIN_SESSIONS, HoennSeek_EventScript_RobinTrainReady
	goto_if_set FLAG_HOENN_DAILY_ROBIN_TRAIN, HoennSeek_EventScript_RobinTrainTired
	goto_if_ne VAR_HOENN_ROBIN_TRAINED, 0, HoennSeek_EventScript_RobinTrainAgain
	msgbox HoennSeek_Text_RobinTrainIntro, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_RobinTrainAsk
HoennSeek_EventScript_RobinTrainAgain:
	msgbox HoennSeek_Text_RobinTrainAgain, MSGBOX_DEFAULT
HoennSeek_EventScript_RobinTrainAsk:
	msgbox HoennSeek_Text_RobinTrainAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_RobinTrainLater
	msgbox HoennSeek_Text_RobinTrainChoose, MSGBOX_DEFAULT
	special SavePlayerParty
	fadescreen FADE_TO_BLACK
	special ChooseHalfPartyForBattle
	waitstate
	goto_if_ne VAR_RESULT, 0, HoennSeek_EventScript_RobinTrainBattle
	special LoadPlayerParty
HoennSeek_EventScript_RobinTrainLater:
	msgbox HoennSeek_Text_RobinTrainLater, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_RobinTrainBattle:
	cleartrainerflag TRAINER_JESSICA_2
	cleartrainerflag TRAINER_WINSTON_2
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, HoennSeek_EventScript_RobinTrainBattleGirl
	multi_2_vs_2 TRAINER_JESSICA_2, HoennSeek_Text_SparDrewDefeat, TRAINER_WINSTON_2, HoennSeek_Text_SparElleDefeat, PARTNER_ROBIN_BOY
	goto HoennSeek_EventScript_RobinTrainResult
HoennSeek_EventScript_RobinTrainBattleGirl:
	multi_2_vs_2 TRAINER_JESSICA_2, HoennSeek_Text_SparDrewDefeat, TRAINER_WINSTON_2, HoennSeek_Text_SparElleDefeat, PARTNER_ROBIN_GIRL
HoennSeek_EventScript_RobinTrainResult:
	switch VAR_RESULT
	case B_OUTCOME_WON, HoennSeek_EventScript_RobinTrainWon
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	waitstate

HoennSeek_EventScript_RobinTrainWon:
	setflag FLAG_HOENN_DAILY_ROBIN_TRAIN
	addvar VAR_HOENN_ROBIN_TRAINED, 1
	switch VAR_HOENN_ROBIN_TRAINED
	case 1, HoennSeek_EventScript_RobinTrainWon1
	case 2, HoennSeek_EventScript_RobinTrainWon2
	goto HoennSeek_EventScript_RobinTrainWon3

HoennSeek_EventScript_RobinTrainWon1:
	msgbox HoennSeek_Text_RobinTrainWon1, MSGBOX_DEFAULT
	giveitem ITEM_PP_UP, 2
	msgbox HoennSeek_Text_RobinTrainTomorrow, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_RobinTrainWon2:
	msgbox HoennSeek_Text_RobinTrainWon2, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_PIDGEOT, CRY_MODE_NORMAL
	playfanfare MUS_EVOLVED
	msgbox HoennSeek_Text_RobinTrainEvolved, MSGBOX_DEFAULT
	waitfanfare
	waitmoncry
	msgbox HoennSeek_Text_RobinTrainWon2After, MSGBOX_DEFAULT
	giveitem ITEM_SHARP_BEAK
	msgbox HoennSeek_Text_RobinTrainTomorrow, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_RobinTrainWon3:
	msgbox HoennSeek_Text_RobinTrainWon3, MSGBOX_DEFAULT
	giveitem ITEM_MACHO_BRACE
	setflag FLAG_HOENN_DAILY_ROBIN @ the INDIGO call waits a day
	msgbox HoennSeek_Text_RobinTrainBye, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_ROBIN_R22
	removeobject LOCALID_HOENN_SPAR_DREW
	removeobject LOCALID_HOENN_SPAR_ELLE
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

HoennSeek_EventScript_RobinTrainTired:
	msgbox HoennSeek_Text_RobinTrainTired, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_RobinTrainReady:
	msgbox HoennSeek_Text_RobinTrainBye, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_SparDrew::
	lock
	faceplayer
	msgbox HoennSeek_Text_SparDrew, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_SparElle::
	lock
	faceplayer
	msgbox HoennSeek_Text_SparElle, MSGBOX_DEFAULT
	release
	end

@ The POKéGEAR call (HOENN_CALL_ROBIN), the day after the third training session.
HoennSeek_EventScript_CallRobin::
	setvar VAR_HOENN_STORY_ROBIN, HOENN_ROBIN_CALLED
	setspeaker HoennSeek_Text_NameRobin
	pokenavcall HoennSeek_Text_CallRobin
	goto HoennSeek_EventScript_CallEnd

@ The 2.3 stories' event calls (after 2.2 lane B's, the end of the chain).
HoennSeek_EventScript_PhoneEventStories::
	switch VAR_0x8004
	case HOENN_CALL_ROBIN, HoennSeek_EventScript_CallRobin
	case HOENN_CALL_PEEKO, HoennSeek_EventScript_CallPeeko @ H10-H17: hoenn_stories_sea.inc
	case HOENN_CALL_SAIL, HoennSeek_EventScript_CallSail
	case HOENN_CALL_BOTTLE, HoennSeek_EventScript_CallBottle
	case HOENN_CALL_LIST, HoennSeek_EventScript_CallList
	case HOENN_CALL_SCOTT, HoennSeek_EventScript_CallScott @ H9 (hoenn_stories_h1_h9.inc)
	case HOENN_CALL_SCOOP, HoennSeek_EventScript_CallScoop @ H1
	goto HoennSeek_EventScript_PhoneEventVsSeeker @ the Vs. Seeker's calls (hoenn_vs_seeker.inc), the end of the chain

HoennSeek_Text_NameRobin::
	.string "ROBIN$"

HoennSeek_Text_RobinMeet:
	.string "PROF. OAK gave his last POKéMON\n"
	.string "away. To kids like you, I bet.\p"
	.string "That's okay! I'll catch my own.\n"
	.string "I've got three POKé BALLS!\p"
	.string "I'm ROBIN. Will you come and\n"
	.string "watch? It's just on ROUTE 1!$"

HoennSeek_Text_RobinMeetYes:
	.string "Yes! Meet me in the tall grass\n"
	.string "just outside town!$"

HoennSeek_Text_RobinMeetNo:
	.string "Oh. Maybe later, then.\n"
	.string "I'm not going anywhere. Yet!$"

HoennSeek_Text_RobinWatch:
	.string "ROBIN: There's one! A PIDGEY!\n"
	.string "Okay. Okay. Here goes!$"

HoennSeek_Text_RobinThrow1:
	.string "ROBIN threw a POKé BALL!$"

HoennSeek_Text_RobinBroke1:
	.string "Aww, it broke free!$"

HoennSeek_Text_RobinThrow2:
	.string "ROBIN threw another POKé BALL!$"

HoennSeek_Text_RobinBroke2:
	.string "No! So close!\n"
	.string "Last one…$"

HoennSeek_Text_RobinThrow3:
	.string "ROBIN threw the last POKé BALL!$"

HoennSeek_Text_RobinCaught:
	.string "Gotcha! PIDGEY was caught!$"

HoennSeek_Text_RobinCaughtAfter:
	.string "I did it! My very first POKéMON!\p"
	.string "Thanks for watching. Next stop,\n"
	.string "VIRIDIAN! See you there!$"

HoennSeek_Text_RobinViridian:
	.string "ROBIN: My PIDGEY's been training\n"
	.string "all morning. Battle us, please!$"

HoennSeek_Text_RobinViridianDefeat:
	.string "PIDGEY did its best!$"

HoennSeek_Text_RobinViridianAfter:
	.string "I'm going through VIRIDIAN FOREST\n"
	.string "next. PEWTER has a GYM!$"

HoennSeek_Text_RobinPewter:
	.string "ROBIN: Oh! It's you!\n"
	.string "I'm about to go into the GYM…\p"
	.string "Will you battle me first?\n"
	.string "For practice. I'm a bit nervous.$"

HoennSeek_Text_RobinPewterDefeat:
	.string "Okay. Okay! I'm ready now.$"

HoennSeek_Text_RobinPewterAfter:
	.string "BROCK's ONIX is so big. But my\n"
	.string "PIDGEOTTO is fast. I can do this!$"

HoennSeek_Text_RobinCerulean:
	.string "ROBIN: Look! My first BADGE!\n"
	.string "I beat BROCK on my third try!\p"
	.string "I've got three POKéMON now.\n"
	.string "Let's battle, for real this time!$"

HoennSeek_Text_RobinCeruleanDefeat:
	.string "Still not as good as you!$"

HoennSeek_Text_RobinCeruleanGift:
	.string "My mom said to give you this\n"
	.string "for helping me get started.$"

HoennSeek_Text_RobinCeruleanNumber:
	.string "Let's swap POKéGEAR numbers!\n"
	.string "I'll call when I get to the LEAGUE.\p"
	.string "First I'm going to train by the\n"
	.string "LEAGUE gate on ROUTE 22.\p"
	.string "Come and help me if you can.\n"
	.string "See you there!$"

HoennSeek_Text_RobinCeruleanAfter:
	.string "I'm off to ROUTE 22 to train.\n"
	.string "Come and find me there!$"

HoennSeek_Text_RobinTrainIntro:
	.string "You came! DREW and ELLE train here\n"
	.string "every day. They want the LEAGUE too.\p"
	.string "They beat me every time. My\n"
	.string "POKéMON just can't keep up yet.\p"
	.string "But with you on my side, they'd get\n"
	.string "to really battle. And learn!$"

HoennSeek_Text_RobinTrainAgain:
	.string "Hi! DREW and ELLE are here.\n"
	.string "My team's ready this time!$"

HoennSeek_Text_RobinTrainAsk:
	.string "Will you team up with me against\n"
	.string "DREW and ELLE?$"

HoennSeek_Text_RobinTrainChoose:
	.string "Pick three of your POKéMON!\n"
	.string "I'll bring my three.$"

HoennSeek_Text_RobinTrainLater:
	.string "Okay. I'll be right here, training\n"
	.string "on my own!$"

HoennSeek_Text_RobinTrainWon1:
	.string "We won! Did you see my PIDGEOTTO?\n"
	.string "It hung on the whole time!\p"
	.string "Here, my mom packed these. Your\n"
	.string "POKéMON earned them.$"

HoennSeek_Text_RobinTrainTomorrow:
	.string "My POKéMON need a rest now.\n"
	.string "Same time tomorrow?$"

HoennSeek_Text_RobinTrainWon2:
	.string "We won again! Hey, PIDGEOTTO?\n"
	.string "What's happening?$"

HoennSeek_Text_RobinTrainEvolved:
	.string "ROBIN's PIDGEOTTO evolved\n"
	.string "into PIDGEOT!$"

HoennSeek_Text_RobinTrainWon2After:
	.string "PIDGEOT! It's huge! It was that\n"
	.string "tiny PIDGEY on ROUTE 1!\p"
	.string "PIDGEOTTO used to hold this.\n"
	.string "I want you to have it.$"

HoennSeek_Text_RobinTrainWon3:
	.string "Three in a row! DREW and ELLE said\n"
	.string "I'm ready for VICTORY ROAD.\p"
	.string "This was my training gear.\n"
	.string "It's heavy, but it works!$"

HoennSeek_Text_RobinTrainBye:
	.string "I'm going to INDIGO PLATEAU!\n"
	.string "I'll call you when I get there!$"

HoennSeek_Text_RobinTrainTired:
	.string "My POKéMON are worn out from\n"
	.string "today. Same time tomorrow?$"

HoennSeek_Text_SparDrew:
	.string "DREW: ROBIN shows up every day,\n"
	.string "win or lose. I respect that.$"

HoennSeek_Text_SparElle:
	.string "ELLE: We're LEAGUE hopefuls too.\n"
	.string "Training's more fun with company!$"

HoennSeek_Text_SparDrewDefeat:
	.string "That kid's getting good. So are\n"
	.string "you, obviously.$"

HoennSeek_Text_SparElleDefeat:
	.string "Again tomorrow, okay?$"

HoennSeek_Text_CallRobin:
	.string "Hi! It's ROBIN, from PALLET!\p"
	.string "Guess where I am? INDIGO PLATEAU!\n"
	.string "I didn't get in. Not yet!\p"
	.string "But I got here! All that training\n"
	.string "on ROUTE 22 paid off.\p"
	.string "I'm going home to train. Come see\n"
	.string "us on ROUTE 1, where it started.\l"
	.string "I've got something for you!$"

HoennSeek_Text_RobinHome:
	.string "ROBIN: You came! Meet PIDGEOT!\n"
	.string "Remember that tiny PIDGEY?\p"
	.string "I wanted to say thanks for\n"
	.string "watching that day. Here!$"

HoennSeek_Text_RobinHomeGive:
	.string "PROF. OAK says I can help out at\n"
	.string "the lab while I train.\p"
	.string "One day I'll be the kid from PALLET\n"
	.string "everyone talks about. You'll see!$"

HoennSeek_Text_RobinHomeAfter:
	.string "PIDGEOT and I train here every\n"
	.string "morning. This is where it all began!\p"
	.string "MONDAYS, WEDNESDAYS and FRIDAYS,\n"
	.string "I help at PROF. OAK's lab after.\l"
	.string "The other days we stay out here!$"

HoennSeek_Text_RobinLab:
	.string "ROBIN: Oh, hi! PROF. OAK has me\n"
	.string "sorting field notes today.\p"
	.string "He says good trainers know how\n"
	.string "their POKéMON live, not just how\l"
	.string "they battle.\p"
	.string "PIDGEOT is napping in its BALL.\n"
	.string "We'll be back on ROUTE 1 tomorrow!$"

HoennSeek_Text_RobinEvening:
	.string "ROBIN: Heading home for dinner!\n"
	.string "PIDGEOT is resting in its BALL.\p"
	.string "See you on ROUTE 1 in the\n"
	.string "morning, {PLAYER}!$"

@ ---------------------------------------------------------------- K32, K18
@ K32 The WARDEN's teeth (an homage to RED and BLUE's WARDEN): FUCHSIA's SAFARI
@ WARDEN lost his teeth; the BRUSH area's KANGASKHAN mother (2.0 part 30a) has
@ them in her pouch. POWER BRACER.
@ K18 The legend of DRATINI: then the WARDEN tells you someone fishes the
@ BEACH's cove at night with a net. At night he takes you in after closing (a
@ warp, no SAFARI game): the poacher is there, you battle him, and a DRATINI and
@ a DRAGONAIR surface. DRAGON SCALE, TM100 OUTRAGE. The family is there at night
@ afterwards (not catchable: Brock's default, Dec 11). VAR_HOENN_STORY_DRATINI
@ is HOENN_DRATINI_*.

@ Called from the WARDEN's script (hoenn_safari_classic.inc) after the
@ POKéBLOCK CASE: ends the talk when a story speaks, returns otherwise.
HoennSeek_EventScript_WardenStories::
	setvar VAR_0x8004, HOENN_GARDEN_SEED_SAFARI @ K34: a seed for ERIKA's garden
	call HoennSeek_EventScript_GardenSeed
	goto_if_unset FLAG_HOENN_TEETH_DONE, HoennSeek_EventScript_WardenTeeth
	goto_if_eq VAR_HOENN_STORY_DRATINI, HOENN_DRATINI_NONE, HoennSeek_EventScript_WardenDratiniTell
	goto_if_eq VAR_HOENN_STORY_DRATINI, HOENN_DRATINI_TOLD, HoennSeek_EventScript_WardenDratiniNight
	return
HoennSeek_EventScript_WardenTeeth:
	goto_if_set FLAG_HOENN_TEETH_FOUND, HoennSeek_EventScript_WardenTeethBack
	msgbox HoennSeek_Text_WardenTeethLost, MSGBOX_DEFAULT
	setflag FLAG_HOENN_TEETH_TOLD
	release
	end
HoennSeek_EventScript_WardenTeethBack:
	checkitemspace ITEM_POWER_BRACER
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_WardenTeethBack, MSGBOX_DEFAULT
	giveitem ITEM_POWER_BRACER
	setflag FLAG_HOENN_TEETH_DONE
	msgbox HoennSeek_Text_WardenTeethAfter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_WardenDratiniTell:
	msgbox HoennSeek_Text_WardenDratiniTell, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_DRATINI, HOENN_DRATINI_TOLD
	release
	end
HoennSeek_EventScript_WardenDratiniNight:
	specialvar VAR_RESULT, HoennStoryIsNight
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_WardenDratiniDay
	msgbox HoennSeek_Text_WardenDratiniGo, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_WardenDratiniLater
	msgbox HoennSeek_Text_WardenDratiniFollow, MSGBOX_DEFAULT
	closemessage
	setvar VAR_HOENN_STORY_DRATINI, HOENN_DRATINI_STAKEOUT
	warp MAP_FUCHSIA_CITY_SAFARI_ZONE_BEACH_HNS, 33, 40
	waitstate
	release
	end
HoennSeek_EventScript_WardenDratiniDay:
	msgbox HoennSeek_Text_WardenDratiniDay, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_WardenDratiniLater:
	msgbox HoennSeek_Text_WardenDratiniLater, MSGBOX_DEFAULT
	release
	end

@ Called first from the BRUSH area's KANGASKHAN mother (hoenn_lane_b.inc).
HoennSeek_EventScript_TeethKanga::
	goto_if_unset FLAG_HOENN_TEETH_TOLD, HoennSeek_EventScript_TeethKangaReturn
	goto_if_set FLAG_HOENN_TEETH_FOUND, HoennSeek_EventScript_TeethKangaReturn
	waitmoncry
	msgbox HoennSeek_Text_TeethKanga, MSGBOX_DEFAULT
	setflag FLAG_HOENN_TEETH_FOUND
	release
	end
HoennSeek_EventScript_TeethKangaReturn:
	return

@ The cove, on arrival (the BEACH's ON_FRAME table, state STAKEOUT).
HoennSeek_EventScript_DratiniCove::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox HoennSeek_Text_DratiniCoveWarden, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_DRATINI_POACHER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox HoennSeek_Text_DratiniPoacher, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_RICKY_5, HoennSeek_Text_DratiniPoacherDefeat
	msgbox HoennSeek_Text_DratiniPoacherAfter, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_DRATINI_POACHER
	setflag FLAG_HOENN_HIDE_DRATINI_POACHER
	setvar VAR_HOENN_STORY_DRATINI, HOENN_DRATINI_DONE
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox HoennSeek_Text_DratiniWait, MSGBOX_DEFAULT
	closemessage
	delay 30
	clearflag FLAG_HOENN_HIDE_DRATINI_FAMILY
	addobject LOCALID_HOENN_DRAGONAIR
	playmoncry SPECIES_DRAGONAIR, CRY_MODE_NORMAL
	waitmoncry
	delay 20
	addobject LOCALID_HOENN_DRATINI
	playmoncry SPECIES_DRATINI, CRY_MODE_NORMAL
	waitmoncry
	msgbox HoennSeek_Text_DratiniFamily, MSGBOX_DEFAULT
	checkitemspace ITEM_TM100
	call_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_DratiniReward
	msgbox HoennSeek_Text_DratiniBack, MSGBOX_DEFAULT
	closemessage
	warp MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE_HNS, 12, 6
	waitstate
	releaseall
	end
HoennSeek_EventScript_DratiniReward:
	giveitem ITEM_DRAGON_SCALE
	giveitem ITEM_TM100
	return

@ (The poacher and the WARDEN are only there during the scene above.)
HoennSeek_EventScript_DratiniPoacher::
	end

HoennSeek_Text_WardenTeethLost:
	.string "WARDEN: Mmf! Ah'm tho thorry,\n"
	.string "ah can't thpeak properly!\p"
	.string "Ah lotht my teeth! My gold teeth!\n"
	.string "Thomewhere in the THAFARI…\p"
	.string "The KANGATHKHAN wath thniffing\n"
	.string "around me thith morning…$"

HoennSeek_Text_TeethKanga:
	.string "{NARRATION}The KANGASKHAN reached into her\n"
	.string "pouch and pulled out…\p"
	.string "{NARRATION}…a set of gold teeth!\n"
	.string "She looks very pleased with herself.$"

HoennSeek_Text_WardenTeethBack:
	.string "WARDEN: My teeth! The KANGATHKHAN\n"
	.string "had them? Hold on…\p"
	.string "…There! Much better!\p"
	.string "I've been mumbling all week. Nobody\n"
	.string "understood a word. Take this!$"

HoennSeek_Text_WardenTeethAfter:
	.string "Every SAFARI WARDEN loses his teeth\n"
	.string "at least once. It's tradition!$"

HoennSeek_Text_WardenDratiniTell:
	.string "WARDEN: Now that I can talk again,\n"
	.string "something's been bothering me.\p"
	.string "Someone's been fishing the BEACH's\n"
	.string "cove after closing. With a net.\p"
	.string "There's something in that cove\n"
	.string "worth protecting. Come back tonight\l"
	.string "and I'll let you in.$"

HoennSeek_Text_WardenDratiniDay:
	.string "WARDEN: Not now. Whoever it is\n"
	.string "only comes after dark.$"

HoennSeek_Text_WardenDratiniGo:
	.string "WARDEN: It's dark. The SAFARI's\n"
	.string "closed. Shall we go to the cove?$"

HoennSeek_Text_WardenDratiniFollow:
	.string "Quietly, now. Follow me.$"

HoennSeek_Text_WardenDratiniLater:
	.string "Don't wait too long. Every night\n"
	.string "that net goes back in the water.$"

HoennSeek_Text_DratiniCoveWarden:
	.string "WARDEN: Look! At the water's edge!\n"
	.string "Stop right there!$"

HoennSeek_Text_DratiniPoacher:
	.string "Huh? Nobody's supposed to be here\n"
	.string "after dark!\p"
	.string "Do you know what's in this cove?\n"
	.string "Collectors pay a fortune for them.\l"
	.string "Get lost, kid!$"

HoennSeek_Text_DratiniPoacherDefeat:
	.string "Fine! Fine! Keep your cove!$"

HoennSeek_Text_DratiniPoacherAfter:
	.string "I'm going! Take the stupid net!$"

HoennSeek_Text_DratiniWait:
	.string "WARDEN: Wait. Don't move.\n"
	.string "Watch the water.$"

HoennSeek_Text_DratiniFamily:
	.string "{NARRATION}A DRAGONAIR and a little DRATINI\n"
	.string "surfaced in the moonlight!\p"
	.string "WARDEN: There's been a DRAGONAIR\n"
	.string "in this cove since before I was\l"
	.string "WARDEN. Now she has a little one.\p"
	.string "That's who the net was for.\n"
	.string "Thank you. Please, take these.$"

HoennSeek_Text_DratiniBack:
	.string "WARDEN: They come up most nights.\n"
	.string "Come and see them, but let them be.$"

@ ---------------------------------------------------------------- K23
@ K23 The voice from the sea (from the anime's lighthouse DRAGONITE): BILL's
@ GRANDPA plays a call BILL recorded years ago out to sea at night. Something
@ answers. Three nights at ROUTE 25's cape (a bg event at its tip, one night a
@ step: FLAG_HOENN_DAILY_DRAGONITE): a cry, a shape, then a DRAGONITE surfaces,
@ the last of its group, hoping for others. No battle, no catch (Brock's
@ default). GRANDPA gives a RED CARD; the DRAGONITE comes back some nights.
@ VAR_HOENN_STORY_DRAGONITE is HOENN_DRAGONITE_*.

@ GRANDPA's hint wrapper calls this first (npc_hints.json "first"): ends the
@ talk when it speaks, returns otherwise. Tells the story at night; the reward
@ after the third night.
HoennSeek_EventScript_GrampsDragonite::
	goto_if_eq VAR_HOENN_STORY_DRAGONITE, HOENN_DRAGONITE_SURFACED, HoennSeek_EventScript_GrampsDragoniteReward
	goto_if_ne VAR_HOENN_STORY_DRAGONITE, HOENN_DRAGONITE_NONE, HoennSeek_EventScript_GrampsDragoniteReturn
	specialvar VAR_RESULT, HoennStoryIsNight
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_GrampsDragoniteReturn
	lock
	faceplayer
	msgbox HoennSeek_Text_GrampsDragonite, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_DRAGONITE, HOENN_DRAGONITE_TOLD
	release
	end
HoennSeek_EventScript_GrampsDragoniteReward:
	lock
	faceplayer
	checkitemspace ITEM_RED_CARD
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_GrampsDragoniteSaw, MSGBOX_DEFAULT
	giveitem ITEM_RED_CARD
	setvar VAR_HOENN_STORY_DRAGONITE, HOENN_DRAGONITE_DONE
	msgbox HoennSeek_Text_GrampsDragoniteAfter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GrampsDragoniteReturn:
	return

@ The cape's tip (a bg event facing the sea).
HoennSeek_EventScript_CapeSea::
	lockall
	goto_if_eq VAR_HOENN_STORY_DRAGONITE, HOENN_DRAGONITE_NONE, HoennSeek_EventScript_CapeSeaPlain
	goto_if_ge VAR_HOENN_STORY_DRAGONITE, HOENN_DRAGONITE_SURFACED, HoennSeek_EventScript_CapeSeaAfter
	specialvar VAR_RESULT, HoennStoryIsNight
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_CapeSeaDay
	goto_if_set FLAG_HOENN_DAILY_DRAGONITE, HoennSeek_EventScript_CapeSeaTonight
	setflag FLAG_HOENN_DAILY_DRAGONITE
	msgbox HoennSeek_Text_CapeSeaCall, MSGBOX_DEFAULT
	goto_if_eq VAR_HOENN_STORY_DRAGONITE, HOENN_DRAGONITE_NIGHT_1, HoennSeek_EventScript_CapeSeaNight2
	goto_if_eq VAR_HOENN_STORY_DRAGONITE, HOENN_DRAGONITE_NIGHT_2, HoennSeek_EventScript_CapeSeaNight3
	playmoncry SPECIES_DRAGONITE, CRY_MODE_WEAK
	waitmoncry
	msgbox HoennSeek_Text_CapeSeaNight1, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_DRAGONITE, HOENN_DRAGONITE_NIGHT_1
	releaseall
	end
HoennSeek_EventScript_CapeSeaNight2:
	playmoncry SPECIES_DRAGONITE, CRY_MODE_NORMAL
	waitmoncry
	msgbox HoennSeek_Text_CapeSeaNight2, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_DRAGONITE, HOENN_DRAGONITE_NIGHT_2
	releaseall
	end
HoennSeek_EventScript_CapeSeaNight3:
	msgbox HoennSeek_Text_CapeSeaNight3Wait, MSGBOX_DEFAULT
	closemessage
	delay 30
	clearflag FLAG_HOENN_HIDE_SEA_DRAGONITE
	addobject LOCALID_HOENN_SEA_DRAGONITE
	playmoncry SPECIES_DRAGONITE, CRY_MODE_NORMAL
	waitmoncry
	msgbox HoennSeek_Text_CapeSeaNight3, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_DRAGONITE, HOENN_DRAGONITE_SURFACED
	releaseall
	end
HoennSeek_EventScript_CapeSeaDay:
	msgbox HoennSeek_Text_CapeSeaDay, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_CapeSeaTonight:
	msgbox HoennSeek_Text_CapeSeaTonight, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_CapeSeaAfter:
	msgbox HoennSeek_Text_CapeSeaAfter, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_CapeSeaPlain:
	msgbox HoennSeek_Text_CapeSeaPlain, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_Text_GrampsDragonite:
	.string "Oh, you're up late too?\p"
	.string "Years ago, BILL recorded the call\n"
	.string "of a wild DRAGONITE for his work.\p"
	.string "I play it out to sea at night, from\n"
	.string "the tip of the cape. Lately…\l"
	.string "something has been answering.\p"
	.string "My old ears can't be sure. Would\n"
	.string "you go and listen for me? It only\l"
	.string "answers after dark.$"

HoennSeek_Text_GrampsDragoniteSaw:
	.string "A DRAGONITE? Out there?\p"
	.string "Then it's been answering BILL's\n"
	.string "recording all this time, hoping\l"
	.string "it was one of its own…\p"
	.string "Thank you for listening for me.\n"
	.string "BILL found this in a box. Take it.$"

HoennSeek_Text_GrampsDragoniteAfter:
	.string "I'll keep playing it music at night.\n"
	.string "Something nicer than a recording.$"

HoennSeek_Text_CapeSeaCall:
	.string "From BILL's house, the recorded\n"
	.string "call drifts out over the dark sea…$"

HoennSeek_Text_CapeSeaNight1:
	.string "…Far away, something answered!\n"
	.string "Come back tomorrow night.$"

HoennSeek_Text_CapeSeaNight2:
	.string "The answer is closer tonight.\p"
	.string "Something huge moved under the\n"
	.string "waves, then it was gone.\l"
	.string "Come back tomorrow night.$"

HoennSeek_Text_CapeSeaNight3Wait:
	.string "The call drifts out. This time,\n"
	.string "the water starts to churn…$"

HoennSeek_Text_CapeSeaNight3:
	.string "A DRAGONITE surfaced!\p"
	.string "It looked at the cape, at the\n"
	.string "house, then out to sea…\p"
	.string "It's alone. It was hoping the call\n"
	.string "was one of its own.\p"
	.string "Better tell BILL's GRANDPA.$"

HoennSeek_Text_CapeSeaDay:
	.string "The sea is calm. The call only\n"
	.string "gets an answer after dark.$"

HoennSeek_Text_CapeSeaTonight:
	.string "Nothing more tonight. Come back\n"
	.string "tomorrow night.$"

HoennSeek_Text_CapeSeaAfter:
	.string "The sea at the end of the cape.\n"
	.string "Some nights, a DRAGONITE comes\l"
	.string "to listen to the music.$"

HoennSeek_Text_CapeSeaPlain:
	.string "The sea stretches away from the\n"
	.string "tip of the cape.$"

@ ---------------------------------------------------------------- K33
@ K33 The ROUTE 3 rockslide: after PEWTER's GYM, two boulders block ROUTE 3's
@ narrow road north. GYM LEADER BROCK's little brothers FORREST and TOMMY
@ (canon siblings) are clearing it with their GEODUDE: theirs breaks the first;
@ the last needs ROCK SMASH (or their big brother's ONIX, if you haven't got
@ it). HARD STONE, WEAKNESS POLICY. Talking to either brother or a boulder
@ runs it.
HoennSeek_EventScript_Rockslide::
	lock
	faceplayer
	checkitemspace ITEM_WEAKNESS_POLICY
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_Rockslide1, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_GEODUDE, CRY_MODE_NORMAL
	waitmoncry
	playse SE_M_ROCK_THROW
	removeobject LOCALID_HOENN_ROCKSLIDE_1
	waitse
	msgbox HoennSeek_Text_Rockslide2, MSGBOX_DEFAULT
	checkfieldmove FIELD_MOVE_ROCK_SMASH, TRUE
	goto_if_eq VAR_RESULT, PARTY_SIZE, HoennSeek_EventScript_RockslideOnix
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	msgbox HoennSeek_Text_RockslideSmash, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_RockslideClear
HoennSeek_EventScript_RockslideOnix:
	msgbox HoennSeek_Text_RockslideOnix, MSGBOX_DEFAULT
HoennSeek_EventScript_RockslideClear:
	closemessage
	playse SE_M_ROCK_THROW
	removeobject LOCALID_HOENN_ROCKSLIDE_2
	waitse
	setflag FLAG_HOENN_ROCKSLIDE_DONE
	msgbox HoennSeek_Text_RockslideThanks, MSGBOX_DEFAULT
	giveitem ITEM_HARD_STONE
	giveitem ITEM_WEAKNESS_POLICY
	msgbox HoennSeek_Text_RockslideAfter, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_Rockslide1:
	.string "FORREST: A rockslide came down\n"
	.string "last night! Nobody can get through\l"
	.string "to MT. MOON!\p"
	.string "TOMMY: Our big brother runs the GYM\n"
	.string "in PEWTER. We're helping!\p"
	.string "FORREST: Okay, GEODUDE! Smash it!$"

HoennSeek_Text_Rockslide2:
	.string "TOMMY: One down! But this one's\n"
	.string "too big for our GEODUDE…$"

HoennSeek_Text_RockslideSmash:
	.string "{STR_VAR_1} used ROCK SMASH!$"

HoennSeek_Text_RockslideOnix:
	.string "FORREST: Don't worry, I've got\n"
	.string "BROCK's spare ONIX ball. Go!$"

HoennSeek_Text_RockslideThanks:
	.string "TOMMY: The road's clear!\p"
	.string "FORREST: BROCK says always pay back\n"
	.string "a favor. Here, from his collection!$"

HoennSeek_Text_RockslideAfter:
	.string "FORREST: Don't tell BROCK we took\n"
	.string "the ONIX ball out, okay?$"

@ ---------------------------------------------------------------- K25
@ K25 JYNX's long way home (from the anime's Holiday Hi-Jynx): on the SEAFOAM
@ waters' fog day a JYNX is stranded in SEAFOAM 1F, pointing south. She walks
@ behind you (in place of your follower, HoennStoriesFollowerOverride) to
@ FUCHSIA's south end, where a VERMILION sailor's boat takes her north.
@ RAZOR CLAW, TM117 ICE FANG. (The plan's melting timer was left out: walking
@ her across ROUTE 20 by SURF is the journey.)
HoennSeek_EventScript_JynxSeafoam::
	lock
	faceplayer
	playmoncry SPECIES_JYNX, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_JynxSeafoam, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_JynxAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_JynxStays
	msgbox HoennSeek_Text_JynxFollows, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HOENN_JYNX_FOLLOWING
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_JYNX
	setflag FLAG_HOENN_HIDE_JYNX_SEAFOAM
	updatefollowingmon
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end
HoennSeek_EventScript_JynxStays:
	msgbox HoennSeek_Text_JynxStays, MSGBOX_DEFAULT
	release
	end

@ Talking to her while she follows.
HoennSeek_EventScript_JynxFollower::
	lock
	playmoncry SPECIES_JYNX, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_JynxFollower, MSGBOX_DEFAULT
	waitmoncry
	release
	end

@ The sailor at FUCHSIA's south end (only while she follows). Until Dec 23 he stood in the
@ ROUTE 19 gate, a map no door leads to, so nobody could finish this.
HoennSeek_EventScript_JynxSailor::
	lock
	faceplayer
	checkitemspace ITEM_TM117
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_JynxSailor, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	clearflag FLAG_HOENN_JYNX_FOLLOWING
	setflag FLAG_HOENN_JYNX_DONE
	updatefollowingmon
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox HoennSeek_Text_JynxSailorThanks, MSGBOX_DEFAULT
	giveitem ITEM_RAZOR_CLAW
	giveitem ITEM_TM117
	msgbox HoennSeek_Text_JynxSailorAfter, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_JYNX_SAILOR
	setflag FLAG_HOENN_HIDE_JYNX_SAILOR
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

HoennSeek_Text_JynxSeafoam:
	.string "A JYNX is huddled in the cold air\n"
	.string "near the exit, looking lost.\p"
	.string "She keeps pointing south, toward\n"
	.string "FUCHSIA, then at you.$"

HoennSeek_Text_JynxAsk:
	.string "Take the JYNX with you?$"

HoennSeek_Text_JynxFollows:
	.string "The JYNX clapped her hands and\n"
	.string "fell in step behind you!$"

HoennSeek_Text_JynxStays:
	.string "The JYNX sniffles and stays in\n"
	.string "the cold.$"

HoennSeek_Text_JynxFollower:
	.string "The JYNX hums a tune and points\n"
	.string "south, toward FUCHSIA CITY.$"

HoennSeek_Text_JynxSailor:
	.string "SAILOR: Well, I'll be! That's the\n"
	.string "JYNX that missed my boat!\p"
	.string "I carry them north from VERMILION\n"
	.string "every year. She must have wandered\l"
	.string "off at SEAFOAM.\p"
	.string "Come on, lass. Home you go.$"

HoennSeek_Text_JynxSailorThanks:
	.string "The JYNX waved goodbye and\n"
	.string "followed the SAILOR!\p"
	.string "SAILOR: Thanks for walking her\n"
	.string "all this way. These are yours.$"

HoennSeek_Text_JynxSailorAfter:
	.string "SAILOR: Next year I'll count them\n"
	.string "twice before I cast off!$"

@ K6 The hidden students: after FUCHSIA's GYM, JANINE (her ROUTE 15 weekend
@ spot) dares you to find her five students. They hide in disguise around
@ FUCHSIA and ROUTE 15: a statue in the garden, a fisherman at its pond, a box
@ with feet, a tree on the wrong tile, a boulder that blinks. Each one is a
@ talk-to trainer (her weekend spot's "chain" in leader_weekends.json runs
@ HoennSeek_EventScript_JanineNinjas first); beaten, it's "found" for the week (HoennUpdateStories hides
@ beaten ones and brings them all back each week). The first full find gives
@ TM107 BATON PASS, later weeks a SMOKE BALL or a POISON BARB. (The plan's five
@ weekly layouts were cut to one: the spots stay, the students come back.)
HoennSeek_EventScript_JanineNinjas::
	goto_if_unset FLAG_DEFEATED_FUCHSIA_GYM, HoennSeek_EventScript_JanineNinjasNone
	goto_if_unset FLAG_HOENN_NINJA_TOLD, HoennSeek_EventScript_JanineNinjasDare
	goto_if_eq VAR_HOENN_STORY_NINJA, HOENN_NINJA_COUNT, HoennSeek_EventScript_JanineNinjasAll
	goto_if_set FLAG_HOENN_NINJA_DONE, HoennSeek_EventScript_JanineStudy @ K7
	buffernumberstring STR_VAR_1, VAR_HOENN_STORY_NINJA
	msgbox HoennSeek_Text_JanineNinjasCount, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_JanineNinjasNone:
	setvar VAR_RESULT, FALSE
	return
HoennSeek_EventScript_JanineNinjasDare:
	msgbox HoennSeek_Text_JanineNinjasDare, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HOENN_NINJA_TOLD
	setflag FLAG_HOENN_WEEKLY_NINJA_RESET
	setvar VAR_HOENN_STORY_NINJA, 0
	fadescreenswapbuffers FADE_TO_BLACK
	clearflag FLAG_HOENN_HIDE_NINJA_3
	clearflag FLAG_HOENN_HIDE_NINJA_4
	clearflag FLAG_HOENN_HIDE_NINJA_5
	addobject LOCALID_HOENN_NINJA_3
	addobject LOCALID_HOENN_NINJA_4
	addobject LOCALID_HOENN_NINJA_5
	delay 30
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox HoennSeek_Text_JanineNinjasHidden, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_JanineNinjasAll:
	goto_if_set FLAG_HOENN_WEEKLY_NINJA_PRIZE, HoennSeek_EventScript_JanineStudy @ K7 (returns when it has nothing to say)
	goto_if_set FLAG_HOENN_NINJA_DONE, HoennSeek_EventScript_JanineNinjasWeekly
	checkitemspace ITEM_TM107
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_JanineNinjasFirst, MSGBOX_DEFAULT
	giveitem ITEM_TM107
	setflag FLAG_HOENN_NINJA_DONE
	setflag FLAG_HOENN_WEEKLY_NINJA_PRIZE
	msgbox HoennSeek_Text_JanineNinjasAfter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_JanineNinjasWeekly:
	msgbox HoennSeek_Text_JanineNinjasAgain, MSGBOX_DEFAULT
	random 2
	goto_if_eq VAR_RESULT, 1, HoennSeek_EventScript_JanineNinjasBarb
	giveitem ITEM_SMOKE_BALL
	goto HoennSeek_EventScript_JanineNinjasGiven
HoennSeek_EventScript_JanineNinjasBarb:
	giveitem ITEM_POISON_BARB
HoennSeek_EventScript_JanineNinjasGiven:
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	setflag FLAG_HOENN_WEEKLY_NINJA_PRIZE
	msgbox HoennSeek_Text_JanineNinjasAfter, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_Ninja1::
	trainerbattle_single TRAINER_ABIGAIL_2, HoennSeek_Text_Ninja1Seen, HoennSeek_Text_Ninja1Beaten, HoennSeek_EventScript_NinjaFound
	release
	end
HoennSeek_EventScript_Ninja2::
	trainerbattle_single TRAINER_ABIGAIL_3, HoennSeek_Text_Ninja2Seen, HoennSeek_Text_Ninja2Beaten, HoennSeek_EventScript_NinjaFound
	release
	end
HoennSeek_EventScript_Ninja3::
	trainerbattle_single TRAINER_ABIGAIL_4, HoennSeek_Text_Ninja3Seen, HoennSeek_Text_Ninja3Beaten, HoennSeek_EventScript_NinjaFound
	release
	end
HoennSeek_EventScript_Ninja4::
	trainerbattle_single TRAINER_ABIGAIL_5, HoennSeek_Text_Ninja4Seen, HoennSeek_Text_Ninja4Beaten, HoennSeek_EventScript_NinjaFound
	release
	end
HoennSeek_EventScript_Ninja5::
	trainerbattle_single TRAINER_CAMERON_2, HoennSeek_Text_Ninja5Seen, HoennSeek_Text_Ninja5Beaten, HoennSeek_EventScript_NinjaFound
	release
	end

@ After each battle: a puff of smoke and the student is gone for the week.
HoennSeek_EventScript_NinjaFound::
	lock
	playse SE_M_DOUBLE_TEAM
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_WHITE
	addvar VAR_HOENN_STORY_NINJA, 1
	goto_if_eq VAR_HOENN_STORY_NINJA, HOENN_NINJA_COUNT, HoennSeek_EventScript_NinjaFoundAll
	buffernumberstring STR_VAR_1, VAR_HOENN_STORY_NINJA
	msgbox HoennSeek_Text_NinjaFound, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_NinjaFoundAll:
	msgbox HoennSeek_Text_NinjaFoundAll, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_JanineNinjasDare:
	.string "JANINE: My students say no outsider\n"
	.string "could ever find them.\p"
	.string "Want to prove them wrong? All five\n"
	.string "are hiding between here and FUCHSIA.$"

HoennSeek_Text_JanineNinjasHidden:
	.string "JANINE: There. They're in place.\n"
	.string "Look for what doesn't belong!$"

HoennSeek_Text_JanineNinjasCount:
	.string "JANINE: You've found {STR_VAR_1} of my\n"
	.string "five students. Keep looking!$"

HoennSeek_Text_JanineNinjasFirst:
	.string "JANINE: All five? Even the boulder?\n"
	.string "Father will laugh at us for weeks.\p"
	.string "Here, you've earned a ninja's move.$"

HoennSeek_Text_JanineNinjasAgain:
	.string "JANINE: All five again! My students\n"
	.string "have a lot to learn. Take this.$"

HoennSeek_Text_JanineNinjasAfter:
	.string "JANINE: They'll be hiding again next\n"
	.string "week. Better hiding, I promise.$"

HoennSeek_Text_Ninja1Seen:
	.string "This statue wasn't here yesterday.\n"
	.string "Is it… breathing?\p"
	.string "KOJI: You saw through me? Then you\n"
	.string "will battle me!$"

HoennSeek_Text_Ninja1Beaten:
	.string "KOJI: I held still for six hours!$"

HoennSeek_Text_Ninja2Seen:
	.string "This fisherman's line isn't even\n"
	.string "in the water…\p"
	.string "AYA: Not one bite all morning. Mine\n"
	.string "will be on you instead!$"

HoennSeek_Text_Ninja2Beaten:
	.string "AYA: I should have used real bait.$"

HoennSeek_Text_Ninja3Seen:
	.string "This cardboard box has feet. And\n"
	.string "it's shuffling away…\p"
	.string "HANZO: No one ever looks in boxes!\n"
	.string "Why did you look in me?$"

HoennSeek_Text_Ninja3Beaten:
	.string "HANZO: Next time I'll be a much\n"
	.string "smaller box.$"

HoennSeek_Text_Ninja4Seen:
	.string "This tree is on the wrong tile.\n"
	.string "Trees don't move…\p"
	.string "SHIZUKA: This one does! Hyaah!$"

HoennSeek_Text_Ninja4Beaten:
	.string "SHIZUKA: I was leaning on purpose.$"

HoennSeek_Text_Ninja5Seen:
	.string "The boulder blinked.\p"
	.string "RYUJI: I did not blink! You blinked!\n"
	.string "Have at you!$"

HoennSeek_Text_Ninja5Beaten:
	.string "RYUJI: My eyes were so dry…$"

HoennSeek_Text_NinjaFound:
	.string "{NARRATION}The student vanished in a puff of\n"
	.string "smoke! Found: {STR_VAR_1} of 5.$"

HoennSeek_Text_NinjaFoundAll:
	.string "{NARRATION}The student vanished in a puff of\n"
	.string "smoke! That's all five.\p"
	.string "{NARRATION}Better go tell JANINE on ROUTE 15.$"

@ K21 The CYCLING ROAD gang: on weekends a biker gang hangs around both
@ CYCLING ROAD gates. Their starter at ROUTE 16's gate times you from the gate's
@ road side (the shared gate trigger, Gate_CeladonCity_Route16_EnterCyclingRoad,
@ calls HoennSeek_EventScript_CycleEnter) to ROUTE 18's gate (..._ExitCyclingRoad
@ calls HoennSeek_EventScript_CycleExit). Under a minute, and their leader DUKE
@ battles you for a POWER WEIGHT. After that, the weekly board: a new target each
@ week (45-60 s), and beating it gives a prize once a week. The clock is the play
@ time, so battles on the way count (the road's own bikers cost time).
HoennSeek_EventScript_CycleStarter::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_CYCLE_RUNNING, HoennSeek_EventScript_CycleStarterGo
	special HoennCyclingBufferTarget
	goto_if_set FLAG_HOENN_CYCLE_DONE, HoennSeek_EventScript_CycleStarterBoard
	msgbox HoennSeek_Text_CycleStarterIntro, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_CycleStarterAsk
HoennSeek_EventScript_CycleStarterBoard:
	msgbox HoennSeek_Text_CycleStarterBoard, MSGBOX_DEFAULT
HoennSeek_EventScript_CycleStarterAsk:
	msgbox HoennSeek_Text_CycleStarterAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_CycleStarterNo
	setflag FLAG_HOENN_CYCLE_ARMED
	msgbox HoennSeek_Text_CycleStarterArmed, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_CycleStarterNo:
	clearflag FLAG_HOENN_CYCLE_ARMED
	msgbox HoennSeek_Text_CycleStarterNo, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_CycleStarterGo:
	msgbox HoennSeek_Text_CycleStarterGo, MSGBOX_DEFAULT
	release
	end

@ Riding out onto the road (either gate). From ROUTE 16's, the clock starts
@ if you took the challenge; from ROUTE 18's, a run in progress is off.
HoennSeek_EventScript_CycleEnter::
	specialvar VAR_RESULT, HoennCyclingGate
	goto_if_eq VAR_RESULT, HOENN_CYCLE_GATE_FINISH, HoennSeek_EventScript_CycleVoid
	goto_if_unset FLAG_HOENN_CYCLE_ARMED, HoennSeek_EventScript_CycleNothing
	clearflag FLAG_HOENN_CYCLE_ARMED
	setflag FLAG_HOENN_CYCLE_RUNNING
	msgbox HoennSeek_Text_CycleGo, MSGBOX_DEFAULT
	closemessage
	special HoennCyclingStart
	return
HoennSeek_EventScript_CycleVoid:
	clearflag FLAG_HOENN_CYCLE_RUNNING
HoennSeek_EventScript_CycleNothing:
	return

@ Riding off the road (either gate). Into ROUTE 18's: the clock stops.
HoennSeek_EventScript_CycleExit::
	goto_if_unset FLAG_HOENN_CYCLE_RUNNING, HoennSeek_EventScript_CycleNothing
	clearflag FLAG_HOENN_CYCLE_RUNNING
	specialvar VAR_RESULT, HoennCyclingGate
	goto_if_ne VAR_RESULT, HOENN_CYCLE_GATE_FINISH, HoennSeek_EventScript_CycleTurnedBack
	specialvar VAR_RESULT, HoennCyclingFinish
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_CycleSlow
	goto_if_unset FLAG_HOENN_CYCLE_DONE, HoennSeek_EventScript_CycleLeader
	msgbox HoennSeek_Text_CycleBoardBeat, MSGBOX_DEFAULT
	goto_if_set FLAG_HOENN_WEEKLY_CYCLE_PRIZE, HoennSeek_EventScript_CycleNothing
	call HoennSeek_EventScript_CyclePrize
	return
HoennSeek_EventScript_CycleSlow:
	msgbox HoennSeek_Text_CycleSlow, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_CycleTurnedBack:
	msgbox HoennSeek_Text_CycleTurnedBack, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_CycleLeader:
	msgbox HoennSeek_Text_CycleFast, MSGBOX_DEFAULT
	call HoennSeek_EventScript_CycleDukeBattle
	return

@ DUKE's battle, from the finish line or by talking to him afterwards.
HoennSeek_EventScript_CycleDukeBattle:
	msgbox HoennSeek_Text_CycleDukeIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_CAMERON_3, HoennSeek_Text_CycleDukeDefeat
	msgbox HoennSeek_Text_CycleDukeWon, MSGBOX_DEFAULT
	giveitem ITEM_POWER_WEIGHT
	setflag FLAG_HOENN_CYCLE_DONE
	setflag FLAG_HOENN_WEEKLY_CYCLE_PRIZE
	msgbox HoennSeek_Text_CycleDukeBoard, MSGBOX_DEFAULT
	return

HoennSeek_EventScript_CyclePrize:
	random 3
	switch VAR_RESULT
	case 0, HoennSeek_EventScript_CyclePrizeCarbos
	case 1, HoennSeek_EventScript_CyclePrizePPUp
	giveitem ITEM_STAR_PIECE
	goto HoennSeek_EventScript_CyclePrizeGiven
HoennSeek_EventScript_CyclePrizeCarbos:
	giveitem ITEM_CARBOS
	goto HoennSeek_EventScript_CyclePrizeGiven
HoennSeek_EventScript_CyclePrizePPUp:
	giveitem ITEM_PP_UP
HoennSeek_EventScript_CyclePrizeGiven:
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_CycleNothing
	setflag FLAG_HOENN_WEEKLY_CYCLE_PRIZE
	return

@ DUKE himself, in ROUTE 18's gate.
HoennSeek_EventScript_CycleDuke::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_CYCLE_DONE, HoennSeek_EventScript_CycleDukeAfter
	goto_if_eq VAR_HOENN_CYCLE_BEST, 0, HoennSeek_EventScript_CycleDukeNotYet
	goto_if_gt VAR_HOENN_CYCLE_BEST, HOENN_CYCLE_FIRST_TARGET, HoennSeek_EventScript_CycleDukeNotYet
	call HoennSeek_EventScript_CycleDukeBattle
	release
	end
HoennSeek_EventScript_CycleDukeNotYet:
	msgbox HoennSeek_Text_CycleDukeNotYet, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_CycleDukeAfter:
	special HoennCyclingBufferTarget
	msgbox HoennSeek_Text_CycleDukeAfter, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_CycleStarterIntro:
	.string "This road's ours on weekends. You\n"
	.string "want down it? Beat our time.\p"
	.string "Ride from here to the FUCHSIA gate in\n"
	.string "{STR_VAR_1} seconds. DUKE waits there.\p"
	.string "The clock doesn't stop for battles,\n"
	.string "so watch out for the road's bikers.$"

HoennSeek_Text_CycleStarterBoard:
	.string "This week's time on the board:\n"
	.string "{STR_VAR_1} seconds. Think you can?$"

HoennSeek_Text_CycleStarterAsk:
	.string "Want me to start the clock when\n"
	.string "you ride out of the gate?$"

HoennSeek_Text_CycleStarterArmed:
	.string "Get on your bike. The clock starts\n"
	.string "the moment you hit the road!$"

HoennSeek_Text_CycleStarterNo:
	.string "Then stay off our road, slowpoke.$"

HoennSeek_Text_CycleStarterGo:
	.string "What are you doing back here?\n"
	.string "The clock's running! Go, go!$"

HoennSeek_Text_CycleGo:
	.string "BIKER: Three, two, one… GO!$"

HoennSeek_Text_CycleSlow:
	.string "BIKER: {STR_VAR_1} seconds. The time to\n"
	.string "beat is {STR_VAR_2}. Too slow!\p"
	.string "Your best is {STR_VAR_3}. Try again from\n"
	.string "the ROUTE 16 gate.$"

HoennSeek_Text_CycleTurnedBack:
	.string "You turned back? The clock's off.\n"
	.string "No time for you.$"

HoennSeek_Text_CycleFast:
	.string "BIKER: {STR_VAR_1} seconds! Under\n"
	.string "{STR_VAR_2}! DUKE, this one's fast!$"

HoennSeek_Text_CycleDukeIntro:
	.string "DUKE: Fast on wheels, huh? Let's see\n"
	.string "if your POKéMON keep up!$"

HoennSeek_Text_CycleDukeDefeat:
	.string "Eating my own dust…$"

HoennSeek_Text_CycleDukeWon:
	.string "DUKE: Fine, fine. The road's yours\n"
	.string "too. Take this, it builds legs.$"

HoennSeek_Text_CycleDukeBoard:
	.string "DUKE: We put a new time on the board\n"
	.string "every week. Beat it for a prize!$"

HoennSeek_Text_CycleDukeNotYet:
	.string "DUKE: Nobody battles me till they\n"
	.string "beat our time down the road.\p"
	.string "Talk to my buddy at the ROUTE 16\n"
	.string "gate. He'll time you.$"

HoennSeek_Text_CycleDukeAfter:
	.string "DUKE: This week's time is {STR_VAR_1}\n"
	.string "seconds. Start at the ROUTE 16 gate!$"

HoennSeek_Text_CycleBoardBeat:
	.string "BIKER: {STR_VAR_1} seconds! That beats\n"
	.string "this week's {STR_VAR_2}!\p"
	.string "Here's your prize.$"

@ K16 The song of JIGGLYPUFF: a sulking JIGGLYPUFF visits one Kanto town a day
@ (HoennUpdateStories, by weekday) and sings there by day. Talk to it and it
@ sings: unless your lead
@ can stay awake (INSOMNIA, VITAL SPIRIT, SWEET VEIL, a CHESTO or LUM BERRY, or
@ SLEEP TALK: HoennLeadStaysAwake), you fall asleep and wake up with a drawing
@ on your face; it's gone for the day. Stay awake and it's so happy someone
@ heard the whole song that it joins you, with a SOOTHE BELL; TM108. (The plan's
@ battle where it only uses SING was cut: the song is the test. Its sleeping
@ townspeople were cut too: the towns' screens had no sprite room for them.)
HoennSeek_EventScript_Puff::
	lock
	faceplayer
	setflag FLAG_HOENN_PUFF_HEARD
	playmoncry SPECIES_JIGGLYPUFF, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_PuffSings, MSGBOX_DEFAULT
	waitmoncry
	specialvar VAR_RESULT, HoennLeadStaysAwake
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_PuffAwake
	msgbox HoennSeek_Text_PuffAsleep, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	msgbox HoennSeek_Text_PuffWakeUp, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HOENN_DAILY_PUFF_SANG
	special HoennDebugReloadMap
	waitstate
	release
	end
HoennSeek_EventScript_PuffAwake:
	msgbox HoennSeek_Text_PuffStayedAwake, MSGBOX_DEFAULT
	checkitemspace ITEM_TM108
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	specialvar VAR_0x8004, HoennStoryGiftLevel
	givemon SPECIES_JIGGLYPUFF, VAR_0x8004, ITEM_SOOTHE_BELL
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, HoennSeek_EventScript_PuffNoRoom
	playfanfare MUS_OBTAIN_ITEM
	message HoennSeek_Text_PuffJoined
	waitfanfare
	waitmessage
	setflag FLAG_HOENN_PUFF_DONE
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox HoennSeek_Text_PuffSleepersWake, MSGBOX_DEFAULT
	giveitem ITEM_TM108
	release
	end
HoennSeek_EventScript_PuffNoRoom:
	msgbox HoennSeek_Text_PuffNoRoom, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_PuffSings:
	.string "The JIGGLYPUFF puffs up its cheeks\n"
	.string "and grabs a marker like a microphone.\p"
	.string "Jiggly… jigglypuff… puuuff…$"

HoennSeek_Text_PuffAsleep:
	.string "Its song is so soothing… Your eyes\n"
	.string "are getting heavy…$"

HoennSeek_Text_PuffWakeUp:
	.string "…You wake up a while later.\p"
	.string "The JIGGLYPUFF is gone. Everyone\n"
	.string "slept through its song again.\p"
	.string "It must have been upset. Somebody\n"
	.string "drew on your face!$"

HoennSeek_Text_PuffStayedAwake:
	.string "{STR_VAR_1} stayed wide awake through\n"
	.string "the whole song!\p"
	.string "The JIGGLYPUFF is overjoyed! Someone\n"
	.string "finally heard all of it!\p"
	.string "It wants to come along with you!$"

HoennSeek_Text_PuffJoined:
	.string "The JIGGLYPUFF joined you, marker\n"
	.string "and all!$"

HoennSeek_Text_PuffSleepersWake:
	.string "Townspeople are waking up all over,\n"
	.string "with doodles on their faces.\p"
	.string "One of them gave you something for\n"
	.string "dealing with the JIGGLYPUFF.$"

HoennSeek_Text_PuffNoRoom:
	.string "The JIGGLYPUFF wants to come, but\n"
	.string "you have no room. It waits here.$"

@ K3 BLAINE's lost quiz: at his weekend spot (CINNABAR's POKéMON CENTER; his
@ entry's "chain" in leader_weekends.json runs HoennSeek_EventScript_BlaineQuiz
@ first), BLAINE has lost his riddle book and left himself a trail of riddles
@ he can't solve. Each riddle names a place; a scroll there (a bg event) gives
@ the next: the crater (CINNABAR), the islet's east side (ROUTE 20), where the
@ ice meets the sea (SEAFOAM 1F), the grass on the water (ROUTE 21). The fifth
@ has no place: CINNABAR's NURSE has had the book all along. MAGMARIZER, and
@ BLAINE sells them on weekends afterwards.
HoennSeek_EventScript_BlaineQuiz::
	switch VAR_HOENN_STORY_QUIZ
	case HOENN_QUIZ_NONE, HoennSeek_EventScript_BlaineQuizStart
	case HOENN_QUIZ_BOOK, HoennSeek_EventScript_BlaineQuizBook
	case HOENN_QUIZ_DONE, HoennSeek_EventScript_BlaineQuizShop
	msgbox HoennSeek_Text_BlaineQuizStuck, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_BlaineQuizStart:
	msgbox HoennSeek_Text_BlaineQuizStart, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_QuizRiddle1, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_QUIZ, HOENN_QUIZ_RIDDLE_1
	release
	end
HoennSeek_EventScript_BlaineQuizBook:
	checkitemspace ITEM_MAGMARIZER
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_BlaineQuizBook, MSGBOX_DEFAULT
	giveitem ITEM_MAGMARIZER
	setvar VAR_HOENN_STORY_QUIZ, HOENN_QUIZ_DONE
	msgbox HoennSeek_Text_BlaineQuizAfter, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_BlaineForeman, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_BlaineQuizShop:
	msgbox HoennSeek_Text_BlaineQuizShop, MSGBOX_DEFAULT
	pokemart HoennSeek_BlaineQuizMart
	msgbox HoennSeek_Text_BlaineQuizShopBye, MSGBOX_DEFAULT
	release
	end

	.align 2
HoennSeek_BlaineQuizMart:
	.2byte ITEM_MAGMARIZER
	.2byte ITEM_NONE
	release
	end

@ The scrolls: the one for the riddle you're on gives the next riddle; one
@ you've already found shows its riddle again; the rest are just scenery.
HoennSeek_EventScript_QuizScroll1::
	setvar VAR_0x8004, HOENN_QUIZ_RIDDLE_1
	goto HoennSeek_EventScript_QuizScroll
HoennSeek_EventScript_QuizScroll2::
	setvar VAR_0x8004, HOENN_QUIZ_RIDDLE_2
	goto HoennSeek_EventScript_QuizScroll
HoennSeek_EventScript_QuizScroll3::
	setvar VAR_0x8004, HOENN_QUIZ_RIDDLE_3
	goto HoennSeek_EventScript_QuizScroll
HoennSeek_EventScript_QuizScroll4::
	setvar VAR_0x8004, HOENN_QUIZ_RIDDLE_4
HoennSeek_EventScript_QuizScroll:
	lockall
	goto_if_lt VAR_HOENN_STORY_QUIZ, VAR_0x8004, HoennSeek_EventScript_QuizScrollNone
	goto_if_eq VAR_HOENN_STORY_QUIZ, VAR_0x8004, HoennSeek_EventScript_QuizScrollFound
	msgbox HoennSeek_Text_QuizScrollAgain, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_QuizScrollRead
HoennSeek_EventScript_QuizScrollFound:
	playse SE_RG_CARD_FLIP
	msgbox HoennSeek_Text_QuizScrollFound, MSGBOX_DEFAULT
	addvar VAR_HOENN_STORY_QUIZ, 1
HoennSeek_EventScript_QuizScrollRead:
	switch VAR_0x8004
	case HOENN_QUIZ_RIDDLE_1, HoennSeek_EventScript_QuizRead2
	case HOENN_QUIZ_RIDDLE_2, HoennSeek_EventScript_QuizRead3
	case HOENN_QUIZ_RIDDLE_3, HoennSeek_EventScript_QuizRead4
	msgbox HoennSeek_Text_QuizRiddle5, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_QuizRead2:
	msgbox HoennSeek_Text_QuizRiddle2, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_QuizRead3:
	msgbox HoennSeek_Text_QuizRiddle3, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_QuizRead4:
	msgbox HoennSeek_Text_QuizRiddle4, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_QuizScrollNone:
	releaseall
	end

@ CINNABAR's NURSE (map.json swap): she has the book once you reach the fifth
@ riddle; otherwise HnS's nurse script as before.
HoennSeek_EventScript_CinnabarNurse::
	goto_if_ne VAR_HOENN_STORY_QUIZ, HOENN_QUIZ_RIDDLE_5, OldaleTown_PokemonCenter_1F_EventScript_Nurse
	lock
	faceplayer
	msgbox HoennSeek_Text_QuizNurse, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_QUIZ, HOENN_QUIZ_BOOK
	release
	end

HoennSeek_Text_BlaineQuizStart:
	.string "BLAINE: Ever since the eruption, I\n"
	.string "miss my quiz!\p"
	.string "I wrote all my riddles in one book,\n"
	.string "and now it's lost on these islands.\p"
	.string "I left myself a trail of riddles\n"
	.string "to find it… and I can't solve my\l"
	.string "own riddles! Hah! You try. Ready?$"

HoennSeek_Text_QuizRiddle1:
	.string "QUESTION ONE!\p"
	.string "I stood where my GYM stood. The fire\n"
	.string "took my roof, but what's left of me\l"
	.string "is still warm. Where am I?$"

HoennSeek_Text_QuizRiddle2:
	.string "QUESTION TWO!\p"
	.string "Between CINNABAR and SEAFOAM, a\n"
	.string "little island keeps its head above\l"
	.string "the waves.\p"
	.string "Read me on the side of it that\n"
	.string "faces the sunrise!$"

HoennSeek_Text_QuizRiddle3:
	.string "QUESTION THREE!\p"
	.string "Cold enough to freeze a fire GYM\n"
	.string "LEADER. I hid my GYM there once!\p"
	.string "Find me by its old door, where the\n"
	.string "ice meets the sea.$"

HoennSeek_Text_QuizRiddle4:
	.string "QUESTION FOUR!\p"
	.string "South of PALLET, grass grows where\n"
	.string "no grass should: on the water!\p"
	.string "Look for me in it.$"

HoennSeek_Text_QuizRiddle5:
	.string "FINAL QUESTION!\p"
	.string "This one has no place in it. Who has\n"
	.string "been on CINNABAR every single day,\l"
	.string "through the fire and after?\p"
	.string "Ask her for my book!$"

HoennSeek_Text_QuizScrollFound:
	.string "There's a scroll tucked in here!\n"
	.string "It's BLAINE's handwriting…$"

HoennSeek_Text_QuizScrollAgain:
	.string "BLAINE's scroll is still here.$"

HoennSeek_Text_BlaineQuizStuck:
	.string "BLAINE: Still on my riddles? Don't\n"
	.string "look at me, I can't solve them!\p"
	.string "Your JOURNAL has the one you're on.$"

HoennSeek_Text_QuizNurse:
	.string "Oh! BLAINE's riddle book? He gave it\n"
	.string "to me years ago, for safekeeping.\p"
	.string "…He forgot, didn't he? Of course\n"
	.string "he did. Please take it back\l"
	.string "to him.$"

HoennSeek_Text_BlaineQuizBook:
	.string "BLAINE: My riddle book! The NURSE\n"
	.string "had it the whole time?\p"
	.string "So the answer to the last riddle\n"
	.string "was: it was never lost! Hah!\p"
	.string "You've earned a prize. Fire on!$"

HoennSeek_Text_BlaineQuizAfter:
	.string "BLAINE: I'll have a whole new quiz\n"
	.string "ready by the time my GYM's rebuilt!$"

HoennSeek_Text_BlaineQuizShop:
	.string "BLAINE: I found a box of MAGMARIZERS\n"
	.string "in the ash! Want to buy one?$"

HoennSeek_Text_BlaineQuizShopBye:
	.string "BLAINE: Come back next weekend!$"

@ ---------------------------------------------------------------- K4
@ K4 Bricks for CINNABAR: after BLAINE's quiz (K3), a foreman on CINNABAR's
@ beach wants the island back on the map. Four jobs, and the island changes
@ after each (tile swaps on load: HoennCinnabarStages, src/hoenn_stories.c):
@ 1 beat the VERMILION dockers' boss (the crew camps on the beach), 2 the
@ timber order from CELADON DEPT. STORE to the dockers (a pier, and a boat from
@ VERMILION), 3 five HARD STONES (a house), 4 move the WEEZING off the MART's
@ spot (the MART opens). Digging its foundation, the crew finds stairs, and
@ BLAINE knows where they go (K5). PROTECTOR.
HoennSeek_EventScript_Foreman::
	lock
	faceplayer
	switch VAR_HOENN_STORY_BRICKS
	case HOENN_BRICKS_NONE, HoennSeek_EventScript_ForemanStart
	case HOENN_BRICKS_CREW, HoennSeek_EventScript_ForemanCrew
	case HOENN_BRICKS_TIMBER, HoennSeek_EventScript_ForemanTimber
	case HOENN_BRICKS_SLIP, HoennSeek_EventScript_ForemanSlip
	case HOENN_BRICKS_STONE, HoennSeek_EventScript_ForemanStone
	case HOENN_BRICKS_SQUATTER, HoennSeek_EventScript_ForemanSquatter
	case HOENN_BRICKS_DIG, HoennSeek_EventScript_ForemanDig
	msgbox HoennSeek_Text_ForemanDone, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ForemanStart:
	goto_if_unset FLAG_BADGE16_GET, HoennSeek_EventScript_ForemanBadges
	msgbox HoennSeek_Text_ForemanStart, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_BRICKS, HOENN_BRICKS_CREW
	release
	end
HoennSeek_EventScript_ForemanBadges:
	msgbox HoennSeek_Text_ForemanBadges, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ForemanCrew:
	msgbox HoennSeek_Text_ForemanCrew, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ForemanTimber:
	msgbox HoennSeek_Text_ForemanTimber, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ForemanSlip:
	msgbox HoennSeek_Text_ForemanSlip, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ForemanStone:
	checkitem ITEM_HARD_STONE, 5
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ForemanNoStone
	msgbox HoennSeek_Text_ForemanStoneGive, MSGBOX_DEFAULT
	removeitem ITEM_HARD_STONE, 5
	setvar VAR_HOENN_STORY_BRICKS, HOENN_BRICKS_SQUATTER
	msgbox HoennSeek_Text_ForemanHouse, MSGBOX_DEFAULT
	closemessage
	special HoennDebugReloadMap
	waitstate
	release
	end
HoennSeek_EventScript_ForemanNoStone:
	msgbox HoennSeek_Text_ForemanStone, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ForemanSquatter:
	msgbox HoennSeek_Text_ForemanSquatter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ForemanDig:
	checkitemspace ITEM_PROTECTOR
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_ForemanDig, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	clearflag FLAG_HOENN_HIDE_BRICKS_BLAINE
	addobject LOCALID_BRICKS_BLAINE
	fadescreenswapbuffers FADE_FROM_BLACK
	applymovement LOCALID_BRICKS_FOREMAN, Common_Movement_FaceLeft
	waitmovement 0
	msgbox HoennSeek_Text_ForemanBlaine, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_ForemanThanks, MSGBOX_DEFAULT
	giveitem ITEM_PROTECTOR
	setvar VAR_HOENN_STORY_BRICKS, HOENN_BRICKS_DONE
	msgbox HoennSeek_Text_ForemanMart, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HOENN_HIDE_BRICKS_BLAINE
	special HoennDebugReloadMap
	waitstate
	release
	end

@ Job 1: the dockers' boss, in VERMILION's bunkhouse.
HoennSeek_EventScript_DockBoss::
	lock
	faceplayer
	goto_if_eq VAR_HOENN_STORY_BRICKS, HOENN_BRICKS_CREW, HoennSeek_EventScript_DockBossCrew
	goto_if_eq VAR_HOENN_STORY_BRICKS, HOENN_BRICKS_SLIP, HoennSeek_EventScript_DockBossSlip
	goto_if_ge VAR_HOENN_STORY_BRICKS, HOENN_BRICKS_STONE, HoennSeek_EventScript_DockBossAfter
	goto_if_ge VAR_HOENN_STORY_BRICKS, HOENN_BRICKS_TIMBER, HoennSeek_EventScript_DockBossTimber
	msgbox HoennSeek_Text_DockBossIdle, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DockBossCrew:
	msgbox HoennSeek_Text_DockBossIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DALTON_2, HoennSeek_Text_DockBossDefeat
	setvar VAR_HOENN_STORY_BRICKS, HOENN_BRICKS_TIMBER
	msgbox HoennSeek_Text_DockBossWon, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DockBossTimber:
	msgbox HoennSeek_Text_DockBossTimber, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DockBossSlip:
	msgbox HoennSeek_Text_DockBossSlip, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_BRICKS, HOENN_BRICKS_STONE
	msgbox HoennSeek_Text_DockBossPier, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_DockBossAfter:
	msgbox HoennSeek_Text_DockBossAfter, MSGBOX_DEFAULT
	release
	end

@ Job 2: CELADON DEPT. STORE's receptionist has the timber order.
HoennSeek_EventScript_TimberOrder::
	lock
	faceplayer
	msgbox HoennSeek_Text_TimberOrder, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_BRICKS, HOENN_BRICKS_SLIP
	release
	end

@ Job 4: the WEEZING where the MART goes. A SMOKE BALL lures it away; or battle it.
HoennSeek_EventScript_Squatter::
	lock
	faceplayer
	playmoncry SPECIES_WEEZING, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_Squatter, MSGBOX_DEFAULT
	waitmoncry
	checkitem ITEM_SMOKE_BALL
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_SquatterBattle
	msgbox HoennSeek_Text_SquatterSmoke, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_SquatterBattle
	msgbox HoennSeek_Text_SquatterLured, MSGBOX_DEFAULT
	closemessage
	@ It drifts off west over the sea until it's off screen (polish pass,
	@ Dec 14: it used to vanish where it floated). From the tile west of
	@ it you'd be in the way, so it rises a row first.
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_lt VAR_0x8004, 40, HoennSeek_EventScript_SquatterDriftUp
	applymovement LOCALID_BRICKS_SQUATTER, HoennSeek_Movement_SquatterDrift
	waitmovement 0
	goto HoennSeek_EventScript_SquatterGone
HoennSeek_EventScript_SquatterDriftUp:
	applymovement LOCALID_BRICKS_SQUATTER, HoennSeek_Movement_SquatterDriftUp
	waitmovement 0
	goto HoennSeek_EventScript_SquatterGone
HoennSeek_EventScript_SquatterBattle:
	closemessage
	setwildbattle SPECIES_WEEZING, 50
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, HoennSeek_EventScript_SquatterGone
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, HoennSeek_EventScript_SquatterGone
	msgbox HoennSeek_Text_SquatterStays, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_SquatterGone:
	setvar VAR_HOENN_STORY_BRICKS, HOENN_BRICKS_DIG
	setflag FLAG_HOENN_HIDE_SQUATTER
	removeobject LOCALID_BRICKS_SQUATTER
	msgbox HoennSeek_Text_SquatterGone, MSGBOX_DEFAULT
	release
	end

@ The boat between VERMILION's harbor and CINNABAR's new pier (from job 2 on).
HoennSeek_EventScript_BoatCinnabar::
	lock
	faceplayer
	msgbox HoennSeek_Text_BoatToVermilion, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_BoatNo
	msgbox HoennSeek_Text_BoatGo, MSGBOX_DEFAULT
	closemessage
	warp MAP_VERMILION_CITY_HNS, 44, 35
	waitstate
	end
HoennSeek_EventScript_BoatVermilion::
	lock
	faceplayer
	msgbox HoennSeek_Text_BoatToCinnabar, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_BoatNo
	msgbox HoennSeek_Text_BoatGo, MSGBOX_DEFAULT
	closemessage
	warp MAP_CINNABAR_ISLAND_HNS, 40, 35
	waitstate
	end
HoennSeek_EventScript_BoatNo:
	msgbox HoennSeek_Text_BoatNo, MSGBOX_DEFAULT
	release
	end

@ The new buildings' people.
HoennSeek_EventScript_ForemanWife::
	msgbox HoennSeek_Text_ForemanWife, MSGBOX_NPC
	end
HoennSeek_EventScript_CinnabarMartCrew::
	msgbox HoennSeek_Text_CinnabarMartCrew, MSGBOX_NPC
	end
HoennSeek_EventScript_CinnabarMartClerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart HoennSeek_CinnabarMart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
HoennSeek_CinnabarMart:
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_FIRE_STONE
	.2byte ITEM_CHARCOAL
	.2byte ITEM_HEAT_ROCK
	.2byte ITEM_FLAME_ORB
	.2byte ITEM_NONE
	release
	end

HoennSeek_Text_BlaineForeman:
	.string "One more thing. A FOREMAN came over\n"
	.string "on the last boat. He wants to\l"
	.string "rebuild CINNABAR.\p"
	.string "He's on the beach.\n"
	.string "Go and hear him out.$"

HoennSeek_Text_ForemanBadges:
	.string "Name's the FOREMAN. I want CINNABAR\n"
	.string "back on the map.\p"
	.string "But my crews only listen to a\n"
	.string "trainer with all eight KANTO BADGES.\l"
	.string "Come back when you've got them.$"

HoennSeek_Text_ForemanStart:
	.string "Name's the FOREMAN. BLAINE told me\n"
	.string "about you.\p"
	.string "I want CINNABAR back on the map.\n"
	.string "Houses, a MART, maybe a GYM one day.\p"
	.string "First I need a crew. The dockers in\n"
	.string "VERMILION have strong MACHOKE.\p"
	.string "Their boss won't send them to a\n"
	.string "“dead island”. Change his mind.\p"
	.string "He lives in the bunkhouse by\n"
	.string "VERMILION's harbor.$"

HoennSeek_Text_ForemanCrew:
	.string "The dockers' boss is in VERMILION's\n"
	.string "bunkhouse, by the harbor.\p"
	.string "He respects strength. Show him some.$"

HoennSeek_Text_ForemanTimber:
	.string "The crew's here! Look at those\n"
	.string "MACHOKE go.\p"
	.string "Now we need timber. I ordered it\n"
	.string "from CELADON DEPT. STORE.\p"
	.string "Ask at the front desk for the\n"
	.string "CINNABAR order.$"

HoennSeek_Text_ForemanSlip:
	.string "Got the order slip? Give it to the\n"
	.string "dockers' boss in VERMILION.\p"
	.string "His crew will ship the timber here.$"

HoennSeek_Text_ForemanStone:
	.string "The pier's done, and the boat runs!\p"
	.string "Next, a house. I need five HARD\n"
	.string "STONES for the foundation.\p"
	.string "Try ROCK TUNNEL or VICTORY ROAD.\n"
	.string "Rocks break off all the time.$"

HoennSeek_Text_ForemanStoneGive:
	.string "Five HARD STONES! That's a\n"
	.string "foundation if I ever saw one.$"

HoennSeek_Text_ForemanHouse:
	.string "Give us a little while…\p"
	.string "There! The first house on CINNABAR\n"
	.string "since the eruption. My family's\l"
	.string "moving in.\p"
	.string "Next is the MART. But a WEEZING has\n"
	.string "made a nest right where it goes.\p"
	.string "It's in the grass by the POKéMON\n"
	.string "CENTER. Get it to move on, will you?$"

HoennSeek_Text_ForemanSquatter:
	.string "That WEEZING is still in the grass\n"
	.string "by the POKéMON CENTER.\p"
	.string "Battle it, or lure it away. They\n"
	.string "say WEEZING love a SMOKE BALL.$"

HoennSeek_Text_ForemanDig:
	.string "The WEEZING's gone? Then we dig!\p"
	.string "…\p"
	.string "Hold on. Digging out the old\n"
	.string "crater, the crew broke into\l"
	.string "something hollow.\p"
	.string "Stairs. Old stone stairs, going\n"
	.string "down under the island.$"

HoennSeek_Text_ForemanBlaine:
	.string "BLAINE: …\p"
	.string "I heard the crew shouting.\n"
	.string "Let me see.\p"
	.string "…\p"
	.string "I know what's down there.\p"
	.string "Leave the stairs alone for now.\n"
	.string "I'll tell you when you're ready.$"

HoennSeek_Text_ForemanThanks:
	.string "FOREMAN: Well…\n"
	.string "We'll build around them.\p"
	.string "You did all of this. Take this. It\n"
	.string "kept me safe on every job.$"

HoennSeek_Text_ForemanMart:
	.string "The MART opens today. CINNABAR's on\n"
	.string "the map again!$"

HoennSeek_Text_ForemanDone:
	.string "A pier, a house, a MART. CINNABAR's\n"
	.string "coming back to life.\p"
	.string "BLAINE won't say what's under those\n"
	.string "stairs. He just stares at them.$"

HoennSeek_Text_DockBossIdle:
	.string "We're dockers. We load ships, we\n"
	.string "eat, we sleep. Simple life.$"

HoennSeek_Text_DockBossIntro:
	.string "Send my crew to CINNABAR? It's a\n"
	.string "dead island!\p"
	.string "My MACHOKE work for someone who can\n"
	.string "beat them. You want them? Earn them!$"

HoennSeek_Text_DockBossDefeat:
	.string "Ha! Fine, fine!$"

HoennSeek_Text_DockBossWon:
	.string "A deal's a deal. My crew sails for\n"
	.string "CINNABAR today.\p"
	.string "They'll camp on the beach till the\n"
	.string "job's done.$"

HoennSeek_Text_DockBossTimber:
	.string "My crew's on CINNABAR. Don't worry,\n"
	.string "they're tough.$"

HoennSeek_Text_DockBossSlip:
	.string "The CINNABAR timber order? It came\n"
	.string "in on this morning's boat.\p"
	.string "We'll load it right away.$"

HoennSeek_Text_DockBossPier:
	.string "My crew will build a pier with the\n"
	.string "first load.\p"
	.string "And I'll put a boat on the run.\n"
	.string "Talk to my boatman on the harbor.$"

HoennSeek_Text_DockBossAfter:
	.string "Never thought I'd see CINNABAR come\n"
	.string "back. My crew loves the work.$"

HoennSeek_Text_TimberOrder:
	.string "The CINNABAR order? Yes, the timber\n"
	.string "is all packed!\p"
	.string "It ships from VERMILION. Here's the\n"
	.string "slip. Give it to the dockers' boss.$"

HoennSeek_Text_Squatter:
	.string "The WEEZING puffs out thick smoke.\n"
	.string "It won't move from its nest!$"

HoennSeek_Text_SquatterSmoke:
	.string "Hold up the SMOKE BALL\n"
	.string "to lure it away?$"

HoennSeek_Movement_SquatterDriftUp:
	walk_up
HoennSeek_Movement_SquatterDrift:
	face_left
	walk_slow_left
	walk_slow_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

HoennSeek_Text_SquatterLured:
	.string "The WEEZING follows the smoke, all\n"
	.string "the way out to sea…$"

HoennSeek_Text_SquatterStays:
	.string "The WEEZING settles\n"
	.string "back into its nest.$"

HoennSeek_Text_SquatterGone:
	.string "The WEEZING's nest is empty. Go tell\n"
	.string "the FOREMAN.$"

HoennSeek_Text_BoatToVermilion:
	.string "Boat to VERMILION? Hop on!$"

HoennSeek_Text_BoatToCinnabar:
	.string "Boat to CINNABAR? Hop on!$"

HoennSeek_Text_BoatGo:
	.string "Off we go!$"

HoennSeek_Text_BoatNo:
	.string "Whenever you're ready.$"

HoennSeek_Text_ForemanWife:
	.string "My husband builds, and I cook. This\n"
	.string "island's getting a second chance.$"

HoennSeek_Text_CinnabarMartCrew:
	.string "We built this MART in a week! The\n"
	.string "MACHOKE did most of the lifting.$"

@ ================================================================ CINNABAR's lab (line 5c)
@ K5 Under the MANSION (one MEWTWO, Bryan Dec 12): the stairs the crew found in
@ CINNABAR's crater (K4) go down to ROCKET's old lab. FUJI and BLAINE made MEWTWO
@ from MEW's DNA; the night the MANSION burned, ROCKET caught it in the smoke,
@ bolted armor onto it (PROJECT: M) and has kept it down here ever since; the
@ armor makes it obey whoever holds the lab.
@ BLAINE stands at the top of the stairs: he lets you down once you're KANTO's
@ champion and have the PROJECT: M page from GIOVANNI's safe (K1, after JENNY's
@ KANTO cases), and he calls JENNY. Two scientists guard the lab; ROCKET's chief
@ scientist KESSLER stands at the back with MEWTWO beside him. Beat him and he
@ orders it to attack (SPECIES_MEWTWO_ARMORED: no ball holds it; knocked out, its
@ armor falls off). KESSLER begs it to protect him and it teleports away at once,
@ and JENNY arrives and takes him in. Then
@ the cameo over the crater (lane B) and CERULEAN CAVE. The terminal holds FUJI's
@ first journal page. A save that caught MEWTWO before 2.3 finds KESSLER alone,
@ fights him and reads on the terminal how MEWTWO got away years ago.
@
@ The MEWTWO you catch doesn't obey until it trusts you (src/hoenn_stories.c):
@ after every battle it was in, you say what to do (HoennSeek_EventScript_
@ MewtwoWontListen). MR. FUJI meets it (FLAG_HOENN_MEWTWO_FUJI), then on CINNABAR
@ at night it chooses you (HoennSeek_EventScript_MewtwoChooses, FLAG_HOENN_
@ MEWTWO_TRUSTS).

@ BLAINE at the top of the stairs (CINNABAR, 40,21).
HoennSeek_EventScript_LabBlaine::
	lock
	faceplayer
	goto_if_unset FLAG_IS_KANTO_CHAMPION, HoennSeek_EventScript_LabBlaineNotYet
	goto_if_set FLAG_HOENN_SAFE_OPEN, HoennSeek_EventScript_LabBlaineOpen
	msgbox HoennSeek_Text_LabBlaineNoName, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_LabBlaineWaiting
HoennSeek_EventScript_LabBlaineNotYet:
	msgbox HoennSeek_Text_LabBlaineWait, MSGBOX_DEFAULT
HoennSeek_EventScript_LabBlaineWaiting:
	goto_if_ge VAR_HOENN_STORY_LAB, HOENN_LAB_WAIT, HoennSeek_EventScript_StoryRelease
	setvar VAR_HOENN_STORY_LAB, HOENN_LAB_WAIT
	release
	end
HoennSeek_EventScript_LabBlaineOpen:
	msgbox HoennSeek_Text_LabBlaineOpen, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LAB_BLAINE, HoennSeek_Movement_LabBlaineAside
	waitmovement 0
	setvar VAR_HOENN_STORY_LAB, HOENN_LAB_OPEN
	setflag FLAG_HOENN_HIDE_LAB_BLAINE
	msgbox HoennSeek_Text_LabBlaineGo, MSGBOX_DEFAULT
	release
	end

HoennSeek_Movement_LabBlaineAside:
	walk_left
	face_right
	step_end

HoennSeek_EventScript_LabScientist1::
	trainerbattle_single TRAINER_DALTON_3, HoennSeek_Text_LabScientist1Seen, HoennSeek_Text_LabScientist1Beaten
	msgbox HoennSeek_Text_LabScientist1After, MSGBOX_AUTOCLOSE
	end

HoennSeek_EventScript_LabScientist2::
	trainerbattle_single TRAINER_DALTON_4, HoennSeek_Text_LabScientist2Seen, HoennSeek_Text_LabScientist2Beaten
	msgbox HoennSeek_Text_LabScientist2After, MSGBOX_AUTOCLOSE
	end

@ KESSLER, ROCKET's chief scientist, at the back (12,2), with the armored MEWTWO
@ beside him (13,2). The armor makes it obey him. He spots you right in front of
@ him (sight 1, so he never walks away from it); talk to MEWTWO first and he
@ turns on you (HoennSeek_EventScript_LabMewtwo).
HoennSeek_EventScript_LabChief::
	trainerbattle_single TRAINER_DALTON_5, HoennSeek_Text_LabChiefSeen, HoennSeek_Text_LabChiefBeaten, HoennSeek_EventScript_LabChiefBeaten
	goto_if_ge VAR_HOENN_STORY_LAB, HOENN_LAB_ADMIN, HoennSeek_EventScript_LabChiefAgain
	goto HoennSeek_EventScript_LabChiefBeaten
@ You ran from MEWTWO: talking to him again sends it at you again.
HoennSeek_EventScript_LabChiefAgain:
	lock
	faceplayer
	msgbox HoennSeek_Text_LabChiefAgain, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_LabMewtwoAttacks

@ After you beat him he orders MEWTWO to attack (or, if a trainer caught it years
@ ago, there's nothing left to send and JENNY comes straight down).
HoennSeek_EventScript_LabChiefBeaten::
	lock
	goto_if_set FLAG_HOENN_CAUGHT_MEWTWO, HoennSeek_EventScript_LabChiefNoMewtwo
	setvar VAR_HOENN_STORY_LAB, HOENN_LAB_ADMIN
	msgbox HoennSeek_Text_LabChiefOrders, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_LabMewtwoAttacks
HoennSeek_EventScript_LabChiefNoMewtwo:
	msgbox HoennSeek_Text_LabChiefNoMewtwo, MSGBOX_DEFAULT
	closemessage
	goto HoennSeek_EventScript_LabJennyArrives

@ The armored MEWTWO beside him (13,2).
HoennSeek_EventScript_LabMewtwo::
	lock
	goto_if_ge VAR_HOENN_STORY_LAB, HOENN_LAB_ADMIN, HoennSeek_EventScript_LabMewtwoAgain
	applymovement LOCALID_LAB_CHIEF, Common_Movement_FacePlayer
	waitmovement 0
	msgbox HoennSeek_Text_LabChiefStop, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_LabMewtwoAgain:
	applymovement LOCALID_LAB_CHIEF, Common_Movement_FacePlayer
	waitmovement 0
	msgbox HoennSeek_Text_LabChiefAgain, MSGBOX_DEFAULT
@ KESSLER turns to MEWTWO and gives the order; it turns on you and attacks.
HoennSeek_EventScript_LabMewtwoAttacks:
	closemessage
	applymovement LOCALID_LAB_CHIEF, Common_Movement_FaceRight
	waitmovement 0
	applymovement LOCALID_LAB_MEWTWO, Common_Movement_FacePlayer
	waitmovement 0
	playmoncry SPECIES_MEWTWO, CRY_MODE_ENCOUNTER
	waitmoncry
	special HoennSetupArmoredMewtwo
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_MON_TELEPORTED, HoennSeek_EventScript_LabMewtwoGone
	applymovement LOCALID_LAB_MEWTWO, Common_Movement_FaceDown
	waitmovement 0
	msgbox HoennSeek_Text_LabMewtwoBack, MSGBOX_DEFAULT
	release
	end
@ Knocked out, its armor breaks: the armored sprite flashes white and gives way
@ to MEWTWO's own, KESSLER begs it to protect him, and it's gone at once.
HoennSeek_EventScript_LabMewtwoGone:
	setflag FLAG_HOENN_ARMOR_BROKEN
	delay 20
	setvar VAR_0x8004, LOCALID_LAB_MEWTWO
	setvar VAR_0x8005, 3
	special HoennFlashObjectWhite
	waitstate
	playse SE_BREAKABLE_DOOR
	removeobject LOCALID_LAB_MEWTWO
	clearflag FLAG_HOENN_HIDE_LAB_MEWTWO_FREE
	addobject LOCALID_LAB_MEWTWO_FREE
	waitse
	msgbox HoennSeek_Text_LabChiefBegs, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TELEPORT
	applymovement LOCALID_LAB_MEWTWO_FREE, HoennSeek_Movement_Teleport
	waitmovement 0
	removeobject LOCALID_LAB_MEWTWO_FREE
	waitse
	applymovement LOCALID_LAB_CHIEF, Common_Movement_FaceDown
	waitmovement 0
	msgbox HoennSeek_Text_LabMewtwoShards, MSGBOX_DEFAULT
	closemessage
@ BLAINE called JENNY when he let you down; she arrives once it's over.
HoennSeek_EventScript_LabJennyArrives:
	fadescreenswapbuffers FADE_TO_BLACK
	clearflag FLAG_HOENN_HIDE_LAB_JENNY
	addobject LOCALID_LAB_JENNY
	applymovement LOCALID_LAB_CHIEF, Common_Movement_FaceDown
	waitmovement 0
	fadescreenswapbuffers FADE_FROM_BLACK
	applymovement LOCALID_LAB_JENNY, Common_Movement_FacePlayer
	waitmovement 0
	msgbox HoennSeek_Text_LabJennyHere, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LAB_JENNY, Common_Movement_FaceUp
	waitmovement 0
	msgbox HoennSeek_Text_LabJennyArrest, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LAB_JENNY, Common_Movement_FacePlayer
	waitmovement 0
	msgbox HoennSeek_Text_LabJennyDone, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_LAB_JENNY
	removeobject LOCALID_LAB_CHIEF
	setvar VAR_HOENN_STORY_LAB, HOENN_LAB_DONE
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox HoennSeek_Text_LabChiefDesk, MSGBOX_DEFAULT
	giveitem ITEM_STAR_PIECE, 3
	release
	end

@ The terminal: FUJI's first page, then PROJECT: M's log.
HoennSeek_EventScript_LabTerminal::
	lockall
	goto_if_unset FLAG_HOENN_JOURNAL_PAGE_1, HoennSeek_EventScript_LabTerminalPage
	setflag FLAG_HOENN_LAB_TERMINAL
	goto_if_set FLAG_HOENN_ARMOR_BROKEN, HoennSeek_EventScript_LabTerminalAfter
	goto_if_set FLAG_HOENN_CAUGHT_MEWTWO, HoennSeek_EventScript_LabTerminalCaught
	msgbox HoennSeek_Text_LabTerminalLog, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_LabTerminalPage:
	msgbox HoennSeek_Text_LabTerminalPage, MSGBOX_DEFAULT
	setflag FLAG_HOENN_JOURNAL_PAGE_1
	msgbox HoennSeek_Text_JournalPage1, MSGBOX_DEFAULT
	call HoennSeek_EventScript_JournalCount
	releaseall
	end
HoennSeek_EventScript_LabTerminalAfter:
	msgbox HoennSeek_Text_LabTerminalAfter, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_LabTerminalCaught:
	msgbox HoennSeek_Text_LabTerminalCaught, MSGBOX_DEFAULT
	releaseall
	end

@ The monitors behind MEWTWO (they were a pod's until Dec 12).
HoennSeek_EventScript_LabPod::
	lockall
	msgbox HoennSeek_Text_LabPod, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_LabMachine::
	lockall
	msgbox HoennSeek_Text_LabMachine, MSGBOX_DEFAULT
	releaseall
	end

@ ---- Your MEWTWO doesn't trust you yet --------------------------------------------

@ After every battle your MEWTWO was in (src/hoenn_stories.c starts it).
HoennSeek_EventScript_MewtwoWontListen::
	lockall
	random 2
	goto_if_set FLAG_HOENN_MEWTWO_FUJI, HoennSeek_EventScript_MewtwoWontListenHome
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_MewtwoWontListenFuji2
	msgbox HoennSeek_Text_MewtwoWontListenFuji1, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_MewtwoWontListenFuji2:
	msgbox HoennSeek_Text_MewtwoWontListenFuji2, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_MewtwoWontListenHome:
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_MewtwoWontListenHome2
	msgbox HoennSeek_Text_MewtwoWontListenHome1, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_MewtwoWontListenHome2:
	msgbox HoennSeek_Text_MewtwoWontListenHome2, MSGBOX_DEFAULT
	releaseall
	end

@ MR. FUJI, called first from his journal script (lane B): he meets your MEWTWO.
@ Returns when there's nothing to say about it.
HoennSeek_EventScript_FujiMewtwo::
	goto_if_set FLAG_HOENN_MEWTWO_TRUSTS, HoennSeek_EventScript_FujiMewtwoNone
	goto_if_unset FLAG_HOENN_CAUGHT_MEWTWO, HoennSeek_EventScript_FujiMewtwoNone
	goto_if_unset FLAG_HOENN_ARMOR_BROKEN, HoennSeek_EventScript_FujiMewtwoNone
	goto_if_set FLAG_HOENN_MEWTWO_FUJI, HoennSeek_EventScript_FujiMewtwoAgain
	specialvar VAR_RESULT, HoennMewtwoInParty
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_FujiMewtwoBring
	msgbox HoennSeek_Text_FujiMewtwoMeets, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_MEWTWO, CRY_MODE_NORMAL
	waitmoncry
	msgbox HoennSeek_Text_FujiMewtwoSorry, MSGBOX_DEFAULT
	setflag FLAG_HOENN_MEWTWO_FUJI
	msgbox HoennSeek_Text_FujiMewtwoHome, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_StoryRelease
HoennSeek_EventScript_FujiMewtwoAgain:
	msgbox HoennSeek_Text_FujiMewtwoHome, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_StoryRelease
HoennSeek_EventScript_FujiMewtwoBring:
	msgbox HoennSeek_Text_FujiMewtwoBring, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_StoryRelease
HoennSeek_EventScript_FujiMewtwoNone:
	return

@ CINNABAR at night, once FUJI has met it: it chooses you (Cinnabar's ON_FRAME,
@ VAR_TEMP_5 2, armed by lane B's HoennSeek_EventScript_CinnabarMewtwoOnTransition).
HoennSeek_EventScript_MewtwoChooses::
	lockall
	setvar VAR_TEMP_5, 0
	msgbox HoennSeek_Text_MewtwoBallShakes, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8008, 40
	setvar VAR_0x8009, 22
	call HoennSeek_EventScript_StarterPanTo
	clearflag FLAG_HOENN_HIDE_CINNABAR_MEWTWO
	addobject LOCALID_HOENN_CINNABAR_MEWTWO
	playse SE_M_TELEPORT
	applymovement LOCALID_HOENN_CINNABAR_MEWTWO, HoennSeek_Movement_TeleportIn
	waitmovement 0
	waitse
	msgbox HoennSeek_Text_MewtwoChoosesRuins, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_MEWTWO, CRY_MODE_NORMAL
	waitmoncry
	msgbox HoennSeek_Text_MewtwoChoosesVoice, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TELEPORT
	applymovement LOCALID_HOENN_CINNABAR_MEWTWO, HoennSeek_Movement_Teleport
	waitmovement 0
	removeobject LOCALID_HOENN_CINNABAR_MEWTWO
	waitse
	call HoennSeek_EventScript_StarterPanBack
	setflag FLAG_HOENN_MEWTWO_TRUSTS
	msgbox HoennSeek_Text_MewtwoChoosesDone, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_Text_LabBlaineWait:
	.string "BLAINE: Those stairs go down to a\n"
	.string "lab. I helped build it, long ago.\p"
	.string "What's down there isn't for a\n"
	.string "trainer still climbing.\p"
	.string "Come back when KANTO calls you\n"
	.string "its champion.$"

HoennSeek_Text_LabBlaineNoName:
	.string "BLAINE: Champion, then. But you\n"
	.string "don't know what's down there, and\l"
	.string "I won't be the one to tell you.\p"
	.string "ROCKET left a lot behind. JENNY\n"
	.string "in VIRIDIAN has been going\l"
	.string "through all of it.\p"
	.string "If she finds a name for what's\n"
	.string "under this island, bring it to me.$"

HoennSeek_Text_LabBlaineOpen:
	.string "BLAINE: That page… PROJECT: M.\n"
	.string "So GIOVANNI kept a copy.\p"
	.string "Years ago, FUJI and I made a\n"
	.string "POKéMON from MEW's DNA. MEWTWO.\p"
	.string "We wanted the strongest POKéMON\n"
	.string "there ever was. We got it. And it\l"
	.string "hated us for it.\p"
	.string "The night the MANSION burned,\n"
	.string "ROCKET was waiting in the smoke.\p"
	.string "They bolted armor onto it and\n"
	.string "dragged it down there. FUJI thinks\l"
	.string "it died in the fire.\p"
	.string "I've known all these years.\n"
	.string "I never went down.$"

HoennSeek_Text_LabBlaineGo:
	.string "BLAINE: I can't face it.\n"
	.string "Break that armor. Set it free.\p"
	.string "I'll call JENNY. She should know\n"
	.string "where you've gone.$"

HoennSeek_Text_LabScientist1Seen:
	.string "Visitors? The lab is closed!\n"
	.string "Especially to you!$"

HoennSeek_Text_LabScientist1Beaten:
	.string "My readings! You've wrecked\n"
	.string "my readings!$"

HoennSeek_Text_LabScientist1After:
	.string "The armor holds its power in and\n"
	.string "makes it obey. Without the armor,\l"
	.string "nothing could hold MEWTWO.$"

HoennSeek_Text_LabScientist2Seen:
	.string "ROCKET paid for this lab. ROCKET\n"
	.string "is gone. The bills aren't.$"

HoennSeek_Text_LabScientist2Beaten:
	.string "I should've been a dentist.$"

HoennSeek_Text_LabScientist2After:
	.string "KESSLER is at the back with\n"
	.string "MEWTWO. He still thinks GIOVANNI\l"
	.string "will come back for it.$"

HoennSeek_Text_LabChiefSeen:
	.string "KESSLER: No one comes down here.\n"
	.string "No one!\p"
	.string "This is GIOVANNI's lab, and I'm\n"
	.string "the last one keeping it.$"

HoennSeek_Text_LabChiefStop:
	.string "KESSLER: Get away from it!\n"
	.string "It answers to me, not to you.\p"
	.string "You want MEWTWO? You'll have to\n"
	.string "go through me.$"

HoennSeek_Text_LabChiefBeaten:
	.string "KESSLER: Impossible…$"

HoennSeek_Text_LabChiefOrders:
	.string "KESSLER: You think that's the end\n"
	.string "of it? You haven't seen anything.\p"
	.string "MEWTWO! Attack!$"

HoennSeek_Text_LabChiefAgain:
	.string "KESSLER: Back for more?\p"
	.string "MEWTWO! Again!$"

HoennSeek_Text_LabChiefNoMewtwo:
	.string "KESSLER: Twenty years of work,\n"
	.string "and a trainer walked off with it.\p"
	.string "There's nothing left down here\n"
	.string "but me.$"

HoennSeek_Text_LabMewtwoBack:
	.string "KESSLER: Ha! Running already?\p"
	.string "{NARRATION}MEWTWO steps back to his side.\n"
	.string "Its armor is covered in cracks.$"

HoennSeek_Text_LabChiefBegs:
	.string "KESSLER: No… no, no, no!\p"
	.string "MEWTWO! Protect me!$"

HoennSeek_Text_LabMewtwoShards:
	.string "MEWTWO is gone. Pieces of its\n"
	.string "armor lie where it stood.\p"
	.string "KESSLER sank to his knees.$"

HoennSeek_Text_LabJennyHere:
	.string "JENNY: {PLAYER}. BLAINE told me\n"
	.string "you'd gone down. Are you hurt?\p"
	.string "…Good.$"

HoennSeek_Text_LabJennyArrest:
	.string "JENNY: KESSLER. Your name is on\n"
	.string "every page of PROJECT: M.\l"
	.string "You're coming with me.\p"
	.string "KESSLER: GIOVANNI said he'd come\n"
	.string "back for it.\p"
	.string "JENNY: He isn't coming back.\n"
	.string "Not for it, and not for you.$"

HoennSeek_Text_LabJennyDone:
	.string "JENNY: That was the last ROCKET\n"
	.string "file I had open in KANTO.\p"
	.string "It's closed now. Thank you,\n"
	.string "{PLAYER}.$"

HoennSeek_Text_LabChiefDesk:
	.string "KESSLER's desk drawer is open.\n"
	.string "Something glitters inside.$"

HoennSeek_Text_LabTerminalPage:
	.string "The terminal is still on. A page is\n"
	.string "taped to the screen…\p"
	.string "A scorched page from a journal!$"

HoennSeek_Text_LabTerminalLog:
	.string "PROJECT: M. Subject secured the\n"
	.string "night of the fire.\p"
	.string "The armor holds its psychic power\n"
	.string "in and makes it obey. Subject\l"
	.string "hostile without it. Never remove.$"

HoennSeek_Text_LabTerminalAfter:
	.string "PROJECT: M.\n"
	.string "Subject status: ESCAPED.\p"
	.string "The last entry is a single line:\n"
	.string "“The armor won't hold much longer.”$"

HoennSeek_Text_LabTerminalCaught:
	.string "PROJECT: M.\n"
	.string "Subject status: ESCAPED.\p"
	.string "It broke the armor years ago and\n"
	.string "fled to the north-east. ROCKET\l"
	.string "never found it again.\p"
	.string "Last entry: “A trainer caught it\n"
	.string "in CERULEAN CAVE. It's over.”$"

HoennSeek_Text_LabPod:
	.string "Monitors track a single POKéMON's\n"
	.string "vital signs. The label reads\l"
	.string "PROJECT: M.$"

HoennSeek_Text_LabMachine:
	.string "The screen shows a heartbeat.\n"
	.string "It's very, very slow.$"

HoennSeek_Text_MewtwoWontListenFuji1:
	.string "{PLAYER}: MEWTWO wouldn't listen\n"
	.string "to a thing I said.\p"
	.string "It isn't weak. It just doesn't\n"
	.string "trust me.\p"
	.string "MR. FUJI in LAVENDER made it.\n"
	.string "Maybe he knows what's wrong.$"

HoennSeek_Text_MewtwoWontListenFuji2:
	.string "{PLAYER}: MEWTWO ignored me again.\p"
	.string "MR. FUJI made it. I should take it\n"
	.string "to LAVENDER and ask him why.$"

HoennSeek_Text_MewtwoWontListenHome1:
	.string "{PLAYER}: MEWTWO still won't\n"
	.string "listen to me.\p"
	.string "MR. FUJI said to take it home:\n"
	.string "CINNABAR, at night, where the\l"
	.string "MANSION stood.$"

HoennSeek_Text_MewtwoWontListenHome2:
	.string "{PLAYER}: It looked away again.\p"
	.string "FUJI said it has to choose for\n"
	.string "itself. CINNABAR, at night…$"

HoennSeek_Text_FujiMewtwoMeets:
	.string "MR. FUJI: That POKé BALL…\n"
	.string "May I see it?\p"
	.string "… … …\p"
	.string "MEWTWO. You caught it.\p"
	.string "It won't listen to you, will it?\n"
	.string "It never listened to us, either.$"

HoennSeek_Text_FujiMewtwoSorry:
	.string "MR. FUJI: The first thing it ever\n"
	.string "saw was men who wanted a weapon.\p"
	.string "Why would it trust a trainer\n"
	.string "just for holding a ball?\p"
	.string "…I'm sorry, MEWTWO.\n"
	.string "I should have said that long ago.$"

HoennSeek_Text_FujiMewtwoHome:
	.string "MR. FUJI: Take it home. Not to\n"
	.string "the lab. To CINNABAR, where the\l"
	.string "MANSION stood.\p"
	.string "Go at night, when it's quiet, and\n"
	.string "let it decide for itself.$"

HoennSeek_Text_FujiMewtwoBring:
	.string "MR. FUJI: You caught MEWTWO?\p"
	.string "Then please, bring it here.\n"
	.string "I would like to see it, once.$"

HoennSeek_Text_MewtwoBallShakes:
	.string "MEWTWO's POKé BALL is shaking…$"

HoennSeek_Text_MewtwoChoosesRuins:
	.string "MEWTWO floats over the crater,\n"
	.string "where the MANSION used to be.\p"
	.string "It's quiet for a long time.$"

HoennSeek_Text_MewtwoChoosesVoice:
	.string "A voice speaks, right inside\n"
	.string "{PLAYER}'s head.\p"
	.string "…I was made here. Not born. Made.\p"
	.string "They made me to be a weapon. FUJI\n"
	.string "made me to answer a question.\l"
	.string "No one asked what I wanted.\p"
	.string "You broke the armor, and you did\n"
	.string "not ask me for anything.\p"
	.string "I will stay with you.\n"
	.string "That is my choice.$"

HoennSeek_Text_MewtwoChoosesDone:
	.string "MEWTWO went back into its\n"
	.string "POKé BALL on its own.\p"
	.string "It looks like MEWTWO will listen\n"
	.string "to {PLAYER} now.$"

@ ================================================================ ERIKA's garden (line 5d)
@ K34 ERIKA's garden: after JENNY's CELADON case (the GAME CORNER's back door), ERIKA
@ stands in the hedged lot east of CELADON. She wants it as a community garden: ten
@ names on her petition (seven people in CELADON, three in SAFFRON: their own scripts
@ call HoennSeek_EventScript_GardenSign first) and three seeds (the CELADON florist,
@ the SAFARI's WARDEN, the granny in CERULEAN's house with the KANGASKHAN). Then the
@ lot is dug, planted and fenced with flowers (HoennCeladonGarden), with 4 berry trees.

HoennSeek_EventScript_GardenErika::
	lock
	faceplayer
	goto_if_eq VAR_HOENN_STORY_GARDEN, HOENN_GARDEN_DONE, HoennSeek_EventScript_GardenErikaDone
	goto_if_eq VAR_HOENN_STORY_GARDEN, HOENN_GARDEN_ASKED, HoennSeek_EventScript_GardenErikaCount
	msgbox HoennSeek_Text_GardenErikaAsk, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_GARDEN, HOENN_GARDEN_ASKED
	release
	end
HoennSeek_EventScript_GardenErikaCount:
	specialvar VAR_RESULT, HoennGardenCounts
	goto_if_ne VAR_RESULT, HOENN_GARDEN_SIGNS, HoennSeek_EventScript_GardenErikaNotYet
	goto_if_ne VAR_0x8005, HOENN_GARDEN_SEEDS, HoennSeek_EventScript_GardenErikaNotYet
	checkitemspace ITEM_STAR_PIECE, 2
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_GardenErikaReady, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	setvar VAR_HOENN_STORY_GARDEN, HOENN_GARDEN_DONE
	setberrytree BERRY_TREE_KELPSY_3, ITEM_TO_BERRY(ITEM_ORAN_BERRY), BERRY_STAGE_BERRIES
	setberrytree BERRY_TREE_QUALOT_3, ITEM_TO_BERRY(ITEM_PECHA_BERRY), BERRY_STAGE_BERRIES
	setberrytree BERRY_TREE_HONDEW_3, ITEM_TO_BERRY(ITEM_CHERI_BERRY), BERRY_STAGE_BERRIES
	setberrytree BERRY_TREE_GREPA_3, ITEM_TO_BERRY(ITEM_SITRUS_BERRY), BERRY_STAGE_BERRIES
	special HoennCeladonGarden @ soil and flowers (the map's ON_LOAD draws them from now on)
	clearflag FLAG_HOENN_HIDE_GARDEN_TREES
	addobject LOCALID_GARDEN_TREE_1
	addobject LOCALID_GARDEN_TREE_2
	addobject LOCALID_GARDEN_TREE_3
	addobject LOCALID_GARDEN_TREE_4
	special DrawWholeMapView
	playse SE_M_SWEET_SCENT
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox HoennSeek_Text_GardenErikaThanks, MSGBOX_DEFAULT
	giveitem ITEM_STAR_PIECE, 2
	release
	end
HoennSeek_EventScript_GardenErikaNotYet:
	msgbox HoennSeek_Text_GardenErikaCount, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GardenErikaDone:
	msgbox HoennSeek_Text_GardenErikaDone, MSGBOX_DEFAULT
	release
	end

@ Called first by ten CELADON and SAFFRON NPCs (VAR_0x8004 = which one): ends the
@ talk with a signature while ERIKA collects names, otherwise returns.
HoennSeek_EventScript_GardenSign::
	specialvar VAR_RESULT, HoennGardenSign
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_ErikaGardenReturn
	lock
	faceplayer
	buffernumberstring STR_VAR_1, VAR_RESULT
	goto_if_eq VAR_RESULT, HOENN_GARDEN_SIGNS, HoennSeek_EventScript_GardenSignLast
	msgbox HoennSeek_Text_GardenSign, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_GardenSignLast:
	msgbox HoennSeek_Text_GardenSignLast, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ErikaGardenReturn:
	return

@ Called first by the three seed givers (VAR_0x8004 = HOENN_GARDEN_SEED_*).
HoennSeek_EventScript_GardenSeed::
	copyvar VAR_0x8006, VAR_0x8004
	specialvar VAR_RESULT, HoennGardenSeed
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ErikaGardenReturn
	lock
	faceplayer
	switch VAR_0x8006
	case HOENN_GARDEN_SEED_FLORIST, HoennSeek_EventScript_GardenSeedFlorist
	case HOENN_GARDEN_SEED_SAFARI, HoennSeek_EventScript_GardenSeedSafari
	msgbox HoennSeek_Text_GardenSeedGranny, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_GardenSeedGot
HoennSeek_EventScript_GardenSeedFlorist:
	msgbox HoennSeek_Text_GardenSeedFlorist, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_GardenSeedGot
HoennSeek_EventScript_GardenSeedSafari:
	msgbox HoennSeek_Text_GardenSeedSafari, MSGBOX_DEFAULT
HoennSeek_EventScript_GardenSeedGot:
	specialvar VAR_RESULT, HoennGardenCounts
	msgbox HoennSeek_Text_GardenSeedGot, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_GardenErikaAsk:
	.string "ERIKA: Oh, {PLAYER}. JENNY told me\n"
	.string "about the GAME CORNER's back door.\p"
	.string "I've had enough of that place.\n"
	.string "CELADON needs something that grows.\p"
	.string "This lot could be a garden for\n"
	.string "everyone. The city wants a petition\l"
	.string "first: ten names, from people in\l"
	.string "CELADON and SAFFRON.\p"
	.string "And seeds. The florist here, the\n"
	.string "SAFARI's WARDEN and an old lady in\l"
	.string "CERULEAN all promised me some.\p"
	.string "Would you gather them for me?$"

HoennSeek_Text_GardenErikaCount:
	.string "ERIKA: Names on the petition: {STR_VAR_1}\n"
	.string "of 10. Seeds: {STR_VAR_2} of 3.\p"
	.string "Ask the people of CELADON and\n"
	.string "SAFFRON. They're kinder than the\l"
	.string "GAME CORNER makes them look.$"

HoennSeek_Text_GardenErikaReady:
	.string "ERIKA: Ten names and three seeds!\n"
	.string "Then let's begin.$"

HoennSeek_Text_GardenErikaThanks:
	.string "ERIKA: Oh, look at it…\p"
	.string "ORAN, PECHA, CHERI and SITRUS.\n"
	.string "Anyone may pick them.\p"
	.string "Thank you, {PLAYER}. Please take\n"
	.string "these. A garden should give back.$"

HoennSeek_Text_GardenErikaDone:
	.string "ERIKA: The berries come back\n"
	.string "every few days. Help yourself.\p"
	.string "The children of CELADON come here\n"
	.string "now, instead of the GAME CORNER.$"

HoennSeek_Text_GardenSign:
	.string "A garden from ERIKA?\n"
	.string "Of course I'll sign!\p"
	.string "That's {STR_VAR_1} of ten names on\n"
	.string "her petition now.$"

HoennSeek_Text_GardenSignLast:
	.string "A garden from ERIKA?\n"
	.string "Of course I'll sign!\p"
	.string "That makes ten names.\n"
	.string "Go and tell her!$"

HoennSeek_Text_GardenSeedFlorist:
	.string "Seeds for ERIKA's garden? Of\n"
	.string "course! Here, my best ones.$"

HoennSeek_Text_GardenSeedSafari:
	.string "WARDEN: For ERIKA? Here, take 'em!\n"
	.string "They grow on any old dirt.$"

HoennSeek_Text_GardenSeedGranny:
	.string "Seeds for ERIKA? I've grown berries\n"
	.string "on my windowsill for fifty years.\p"
	.string "Take some of mine, dear.$"

HoennSeek_Text_GardenSeedGot:
	.string "{NARRATION}You got seeds for ERIKA's garden!\n"
	.string "That's {STR_VAR_2} of 3.$"

@ K7 The stolen scroll: after K6, JANINE (her weekend chain) says her father
@ kept a study above FUCHSIA's house by the pond. A latch under the lamp
@ slides the cabinet over the window and uncovers stairs (special
@ HoennKogaSlide, one column a step). Upstairs (FuchsiaCity_House1_2F_hoenn):
@ the scroll case is empty, purple smudges lead to the painting, its switch
@ slides a false wall off an open window, and a loose board drops you back
@ downstairs. A KOFFING took the scroll: follow it (src/hoenn_lights.c paths
@ KOFFING_BEACH / _MOUNTAIN / _CAVE; SAFARI steps don't count on the trail) to
@ a ledge in the CAVE, where it's a Safari encounter for the last piece. The
@ pieces are KOGA's map of a tunnel back to the study; JANINE waits there with
@ his RAZOR FANG. VAR_HOENN_STORY_STUDY is HOENN_STUDY_*.
HoennSeek_EventScript_JanineStudy::
	goto_if_ne VAR_HOENN_STORY_STUDY, HOENN_STUDY_NONE, HoennSeek_EventScript_JanineStudyLater
	msgbox HoennSeek_Text_JanineStudyTell, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_STUDY, HOENN_STUDY_TOLD
	release
	end
HoennSeek_EventScript_JanineStudyLater:
	goto_if_ge VAR_HOENN_STORY_STUDY, HOENN_STUDY_SCROLL, HoennSeek_EventScript_JanineNinjasNone
	msgbox HoennSeek_Text_JanineStudyAgain, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_KogaStudyOnLoad::
	special HoennKogaStudyOnLoad
	end

@ FUCHSIA house 1F: the cabinet and lamp (8-10, 1).
HoennSeek_EventScript_StudyCabinet::
	lockall
	goto_if_ge VAR_HOENN_STORY_STUDY, HOENN_STUDY_OPEN, HoennSeek_EventScript_StudyStairs
	goto_if_eq VAR_HOENN_STORY_STUDY, HOENN_STUDY_NONE, HoennSeek_EventScript_StudyCabinetPlain
	msgbox HoennSeek_Text_StudyCabinetDraft, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_StudyRelease
	closemessage
	playse SE_CLICK
	waitse
	applymovement OBJ_EVENT_ID_PLAYER, HoennSeek_Movement_StudyStepBack
	waitmovement 0
	setvar VAR_0x8004, 0
	call HoennSeek_EventScript_StudySlide3
	setvar VAR_HOENN_STORY_STUDY, HOENN_STUDY_OPEN
	msgbox HoennSeek_Text_StudyCabinetSlid, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_StudyCabinetPlain:
	msgbox HoennSeek_Text_StudyCabinetPlain, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_StudyStairs:
	msgbox HoennSeek_Text_StudyStairs, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_StudyRelease:
	releaseall
	end

@ The slide: one column a step under one long scrape (VAR_0x8004 = the piece).
HoennSeek_EventScript_StudySlide3::
	playse SE_M_STRENGTH
	setvar VAR_0x8005, 1
	special HoennKogaSlide
	special DrawWholeMapView
	delay 12
	setvar VAR_0x8005, 2
	special HoennKogaSlide
	special DrawWholeMapView
	delay 12
	goto_if_ne VAR_0x8004, 0, HoennSeek_EventScript_StudySlideEnd
	setvar VAR_0x8005, 3
	special HoennKogaSlide
	special DrawWholeMapView
HoennSeek_EventScript_StudySlideEnd:
	waitse
	return

HoennSeek_Movement_StudyStepBack:
	lock_facing_direction
	walk_down
	unlock_facing_direction
	step_end

@ KOGA's study (2F).
HoennSeek_EventScript_StudyShelf::
	msgbox HoennSeek_Text_StudyShelf, MSGBOX_SIGN
	end

HoennSeek_EventScript_StudyWallLeft::
	goto_if_set FLAG_HOENN_STUDY_WALL_OPEN, HoennSeek_EventScript_StudyMovedShelf
	msgbox HoennSeek_Text_StudyBareWall, MSGBOX_SIGN
	end
HoennSeek_EventScript_StudyMovedShelf:
	msgbox HoennSeek_Text_StudyMovedShelf, MSGBOX_SIGN
	end

HoennSeek_EventScript_StudyFalseWall::
	goto_if_unset FLAG_HOENN_STUDY_WALL_OPEN, HoennSeek_EventScript_StudyShelf
	goto_if_eq VAR_HOENN_STORY_STUDY, HOENN_STUDY_TRAIL, HoennSeek_EventScript_StudyWindowHaze
	msgbox HoennSeek_Text_StudyWindow, MSGBOX_SIGN
	end
HoennSeek_EventScript_StudyWindowHaze:
	msgbox HoennSeek_Text_StudyHaze, MSGBOX_SIGN
	end

HoennSeek_EventScript_StudyPainting::
	lockall
	goto_if_set FLAG_HOENN_STUDY_WALL_OPEN, HoennSeek_EventScript_StudyPaintingUsed
	goto_if_unset FLAG_HOENN_STUDY_CASE_SEEN, HoennSeek_EventScript_StudyPaintingPlain
	msgbox HoennSeek_Text_StudySwitch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_StudyRelease
	closemessage
	playse SE_CLICK
	waitse
	delay 8
	setvar VAR_0x8004, 1
	call HoennSeek_EventScript_StudySlide3
	setflag FLAG_HOENN_STUDY_WALL_OPEN
	msgbox HoennSeek_Text_StudyWallSlid, MSGBOX_DEFAULT
	goto_if_ne VAR_HOENN_STORY_STUDY, HOENN_STUDY_OPEN, HoennSeek_EventScript_StudyRelease
	setvar VAR_HOENN_STORY_STUDY, HOENN_STUDY_TRAIL
	msgbox HoennSeek_Text_StudyHaze, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_StudyPaintingPlain:
	msgbox HoennSeek_Text_StudyPainting, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_StudyPaintingUsed:
	msgbox HoennSeek_Text_StudyPaintingUsed, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_StudyCase::
	lockall
	goto_if_eq VAR_HOENN_STORY_STUDY, HOENN_STUDY_DONE, HoennSeek_EventScript_StudyCaseFull
	setflag FLAG_HOENN_STUDY_CASE_SEEN
	msgbox HoennSeek_Text_StudyCaseEmpty, MSGBOX_DEFAULT
	goto_if_set FLAG_HOENN_STUDY_WALL_OPEN, HoennSeek_EventScript_StudyRelease
	msgbox HoennSeek_Text_StudyCaseSmudges, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_StudyCaseFull:
	msgbox HoennSeek_Text_StudyCaseFull, MSGBOX_DEFAULT
	releaseall
	end

@ The loose board (3,6): a fall back to 1F (the trick room from "The Ninja
@ Poké-Showdown").
HoennSeek_EventScript_StudyTrapdoor::
	lockall
	playse SE_CLICK
	msgbox HoennSeek_Text_StudyTrapdoor, MSGBOX_DEFAULT
	closemessage
	warphole MAP_FUCHSIA_CITY_HOUSE1_HNS
	waitstate
	releaseall
	end

HoennSeek_EventScript_StudyJanine::
	lock
	faceplayer
	goto_if_eq VAR_HOENN_STORY_STUDY, HOENN_STUDY_DONE, HoennSeek_EventScript_StudyJanineAfter
	checkitemspace ITEM_RAZOR_FANG
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	msgbox HoennSeek_Text_StudyJanine, MSGBOX_DEFAULT
	giveitem ITEM_RAZOR_FANG
	setvar VAR_HOENN_STORY_STUDY, HOENN_STUDY_DONE
	msgbox HoennSeek_Text_StudyJanineAfter, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_StudyJanineAfter:
	msgbox HoennSeek_Text_StudyJanineAfter, MSGBOX_DEFAULT
	release
	end

@ The trail (light objects; their talk script).
HoennSeek_EventScript_TrailKoffing::
	lock
	playmoncry SPECIES_KOFFING, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_TrailKoffing, MSGBOX_DEFAULT
	waitmoncry
	release
	end

HoennSeek_EventScript_KoffingBeachEnd::
	lockall
	call HoennSeek_EventScript_KoffingPiece
	closemessage
	setvar VAR_0x8004, LOCALID_HOENN_KOFFING_BEACH
	setvar VAR_0x8005, HOENN_LEAVE_FLOAT
	call HoennSeek_EventScript_LeaveOffScreen
	setflag FLAG_HOENN_HIDE_KOFFING_BEACH
	setvar VAR_HOENN_STORY_STUDY, HOENN_STUDY_BEACH
	clearflag FLAG_HOENN_HIDE_KOFFING_MOUNTAIN
	msgbox HoennSeek_Text_KoffingToMountain, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_KoffingMountainEnd::
	lockall
	call HoennSeek_EventScript_KoffingPiece
	applymovement LOCALID_HOENN_KOFFING_MOUNTAIN, HoennSeek_Movement_KoffingIntoCave
	waitmovement 0
	removeobject LOCALID_HOENN_KOFFING_MOUNTAIN
	setflag FLAG_HOENN_HIDE_KOFFING_MOUNTAIN
	setvar VAR_HOENN_STORY_STUDY, HOENN_STUDY_MOUNTAIN
	clearflag FLAG_HOENN_HIDE_KOFFING_CAVE
	msgbox HoennSeek_Text_KoffingToCave, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_KoffingCaveEnd::
	lockall
	call HoennSeek_EventScript_KoffingPiece
	applymovement LOCALID_HOENN_KOFFING_CAVE, HoennSeek_Movement_KoffingUpLedge
	waitmovement 0
	removeobject LOCALID_HOENN_KOFFING_CAVE
	setflag FLAG_HOENN_HIDE_KOFFING_CAVE
	setvar VAR_HOENN_STORY_STUDY, HOENN_STUDY_CAVE
	clearflag FLAG_HOENN_HIDE_KOFFING_LAIR
	addobject LOCALID_HOENN_KOFFING_LAIR
	msgbox HoennSeek_Text_KoffingToLedge, MSGBOX_DEFAULT
	releaseall
	end

@ Polish playthrough (Dec 14, Aidan: sprites leave, they don't vanish): each
@ KOFFING now floats where its line says it went before it's removed: off the
@ BEACH's north edge, into the MOUNTAIN's cave mouth behind the rock, up onto
@ the CAVE's ledge (where the lair KOFFING then appears).
HoennSeek_Movement_KoffingIntoCave:
	walk_slow_up
	walk_slow_up
	step_end

HoennSeek_Movement_KoffingUpLedge:
	walk_slow_up
	step_end

@ A piece drops where the KOFFING stopped: the cry, then the count.
HoennSeek_EventScript_KoffingPiece:
	playmoncry SPECIES_KOFFING, CRY_MODE_NORMAL
	waitmoncry
	playfanfare MUS_OBTAIN_ITEM
	specialvar VAR_RESULT, HoennKogaPieces
	addvar VAR_RESULT, 1
	buffernumberstring STR_VAR_1, VAR_RESULT
	msgbox HoennSeek_Text_KoffingPiece, MSGBOX_DEFAULT
	waitfanfare
	return

@ The ledge by the tunnel (CAVE (14,5)): the KOFFING won't give up the last
@ piece. A Safari encounter (no battles with your own Pokémon in the SAFARI);
@ caught or fled, it lets the piece go. Outside SAFARI mode (tests) a wild battle.
HoennSeek_EventScript_KoffingLair::
	lock
	faceplayer
	playmoncry SPECIES_KOFFING, CRY_MODE_ENCOUNTER
	msgbox HoennSeek_Text_KoffingLair, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setvar VAR_0x8004, SPECIES_KOFFING
	setvar VAR_0x8005, 30
	special HoennSetupProgressWildBattle
	goto_if_unset FLAG_IN_KANTO_SAFARI_ZONE, HoennSeek_EventScript_KoffingLairWild
	special HoennStartScriptedSafariBattle
	waitstate
	goto HoennSeek_EventScript_KoffingLairEnd
HoennSeek_EventScript_KoffingLairWild:
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
HoennSeek_EventScript_KoffingLairEnd:
	specialvar VAR_0x8006, GetBattleOutcome
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_KOFFING_LAIR
	setflag FLAG_HOENN_HIDE_KOFFING_LAIR
	fadescreenswapbuffers FADE_FROM_BLACK
	goto_if_eq VAR_0x8006, B_OUTCOME_CAUGHT, HoennSeek_EventScript_KoffingLairCaught
	msgbox HoennSeek_Text_KoffingLairFled, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_KoffingLairPiece
HoennSeek_EventScript_KoffingLairCaught:
	msgbox HoennSeek_Text_KoffingLairCaught, MSGBOX_DEFAULT
HoennSeek_EventScript_KoffingLairPiece:
	playfanfare MUS_OBTAIN_ITEM
	msgbox HoennSeek_Text_KoffingLastPiece, MSGBOX_DEFAULT
	waitfanfare
	setvar VAR_HOENN_STORY_STUDY, HOENN_STUDY_SCROLL
	msgbox HoennSeek_Text_KoffingScrollMap, MSGBOX_DEFAULT
	release
	@ Caught with the last Safari Ball: now the Safari ends, as it would have.
	goto_if_unset FLAG_IN_KANTO_SAFARI_ZONE, HoennSeek_EventScript_StudyEnd
	specialvar VAR_RESULT, HoennSafariBallsLeft
	goto_if_eq VAR_RESULT, 0, SafariZone_EventScript_OutOfBalls
HoennSeek_EventScript_StudyEnd:
	end

@ The ledge's wall (CAVE (14,4)): the dark tunnel above it, KOGA's way home.
HoennSeek_EventScript_KogaTunnel::
	lockall
	goto_if_lt VAR_HOENN_STORY_STUDY, HOENN_STUDY_SCROLL, HoennSeek_EventScript_KogaTunnelHigh
	msgbox HoennSeek_Text_KogaTunnelClimb, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_StudyRelease
	closemessage
	goto_if_unset FLAG_IN_KANTO_SAFARI_ZONE, HoennSeek_EventScript_KogaTunnelGo
	clearflag FLAG_IN_KANTO_SAFARI_ZONE
	special ExitSafariMode
	setvar VAR_SAFARI_ZONE_STATE, 1
HoennSeek_EventScript_KogaTunnelGo:
	playse SE_EXIT
	warp MAP_FUCHSIA_CITY_HOUSE1_2F_HOENN, 5, 2
	waitstate
	releaseall
	end
HoennSeek_EventScript_KogaTunnelHigh:
	msgbox HoennSeek_Text_KogaTunnelHigh, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_Text_JanineStudyTell:
	.string "JANINE: You found all of my\n"
	.string "students. I owe you a secret, then.\p"
	.string "Father kept a study above the house\n"
	.string "by FUCHSIA's pond. The stairs are\l"
	.string "hidden. Only he and I knew.\p"
	.string "I went up yesterday, and…\n"
	.string "someone's been in it.\p"
	.string "Look under the lamp downstairs.\n"
	.string "Tell me what you find.$"

HoennSeek_Text_JanineStudyAgain:
	.string "JANINE: Father's study is above the\n"
	.string "house by the pond. Look under the\l"
	.string "lamp, then follow whatever you find.$"

HoennSeek_Text_StudyCabinetPlain:
	.string "A heavy cabinet. The lamp on top\n"
	.string "of it is warm.$"

HoennSeek_Text_StudyCabinetDraft:
	.string "A cold draft comes from behind the\n"
	.string "cabinet… There's a latch under\l"
	.string "the lamp!\p"
	.string "Pull it?$"

HoennSeek_Text_StudyCabinetSlid:
	.string "The cabinet slid aside on a hidden\n"
	.string "track! Stairs lead up.$"

HoennSeek_Text_StudyStairs:
	.string "The stairs up to KOGA's study.$"

HoennSeek_Text_StudyShelf:
	.string "Books on poison, on smoke,\n"
	.string "and on patience.$"

HoennSeek_Text_StudyBareWall:
	.string "A bare stretch of wall. The floor\n"
	.string "in front of it is scuffed.$"

HoennSeek_Text_StudyMovedShelf:
	.string "A bookshelf on a hidden track.\n"
	.string "It hides the window when it's shut.$"

HoennSeek_Text_StudyWindow:
	.string "An open window over the\n"
	.string "roofs of FUCHSIA.$"

HoennSeek_Text_StudyHaze:
	.string "A thin purple haze drifts out over\n"
	.string "the roofs, toward the SAFARI ZONE.\p"
	.string "Whatever took the scroll went\n"
	.string "that way.$"

HoennSeek_Text_StudyPainting:
	.string "A painting of FUCHSIA's pond.\n"
	.string "It hangs a little crooked.$"

HoennSeek_Text_StudySwitch:
	.string "The purple smudges stop at the\n"
	.string "painting. There's a switch behind it!\p"
	.string "Press it?$"

HoennSeek_Text_StudyWallSlid:
	.string "The bookshelf slid aside!\n"
	.string "Behind it is an open window.$"

HoennSeek_Text_StudyPaintingUsed:
	.string "A painting of FUCHSIA's pond, with\n"
	.string "a switch behind it.$"

HoennSeek_Text_StudyCaseEmpty:
	.string "KOGA's scroll case. It's empty.\n"
	.string "It smells of poison ink.$"

HoennSeek_Text_StudyCaseSmudges:
	.string "Purple smudges lead from the case\n"
	.string "across the floor to the painting.$"

HoennSeek_Text_StudyCaseFull:
	.string "KOGA's scroll is back in its case.$"

HoennSeek_Text_StudyTrapdoor:
	.string "Click! The floor tips!$"

HoennSeek_Text_StudyJanine:
	.string "JANINE: I heard you on the roof.\n"
	.string "Is that… Father's scroll!\p"
	.string "A KOFFING took it? It must have\n"
	.string "liked the poison ink. Father\l"
	.string "always said it smelled of home.\p"
	.string "And it's a map. A way out of the\n"
	.string "SAFARI, all the way to this room.\l"
	.string "So that's how he always beat me back!\p"
	.string "Here. He'd want you to have this.$"

HoennSeek_Text_StudyJanineAfter:
	.string "JANINE: The tunnel is yours to use.\n"
	.string "Just don't tell my students.$"

HoennSeek_Text_TrailKoffing:
	.string "The KOFFING puffs purple smoke and\n"
	.string "drifts away from you.$"

HoennSeek_Text_KoffingPiece:
	.string "The KOFFING dropped a piece of\n"
	.string "KOGA's scroll! That's {STR_VAR_1} of 4.$"

HoennSeek_Text_KoffingLastPiece:
	.string "{NARRATION}You picked up the last piece of\n"
	.string "KOGA's scroll! That's 4 of 4.$"

HoennSeek_Text_KoffingToMountain:
	.string "The KOFFING floats off north,\n"
	.string "toward the MOUNTAIN.$"

HoennSeek_Text_KoffingToCave:
	.string "The KOFFING squeezed behind the\n"
	.string "rock, into the cave!$"

HoennSeek_Text_KoffingToLedge:
	.string "The KOFFING floats up onto the\n"
	.string "ledge. It still has the last piece!$"

HoennSeek_Text_KoffingLair:
	.string "{NARRATION}Kofff!\p"
	.string "{NARRATION}It won't give up the last piece!$"

HoennSeek_Text_KoffingLairFled:
	.string "{NARRATION}The KOFFING fled into the dark\n"
	.string "and let go of the last piece.$"

HoennSeek_Text_KoffingLairCaught:
	.string "The KOFFING still had the last\n"
	.string "piece of the scroll.$"

HoennSeek_Text_KoffingScrollMap:
	.string "{NARRATION}The pieces fit together: it's a\n"
	.string "map! A tunnel runs from this ledge\l"
	.string "back to the study in FUCHSIA.$"

HoennSeek_Text_KogaTunnelClimb:
	.string "KOGA's map marks footholds up to the\n"
	.string "dark tunnel.\p"
	.string "Follow it back to FUCHSIA?$"

HoennSeek_Text_KogaTunnelHigh:
	.string "A dark tunnel high up in the rock.\n"
	.string "There's no way up.$"

@ ---------------------------------------------------------------- K28
@ The blackout bet. Once WATTSON's lights are back (FLAG_HOENN_LIGHTS_DONE, the
@ Hoenn thread's H39), LT. SURGE (weekend spot, VERMILION's port) and WATTSON
@ bet whose city keeps its lights on longer. Each sends you to look at the
@ other's generator, then each quietly sends you to fix it ("not like THAT"),
@ and in the end both cities go dark for an hour on the same night: they both
@ lose on purpose. Hooks: SURGE's weekend "chain", one call in WATTSON's talk
@ (after the H39 call), one call in NEW MAUVILLE's generator, two bg events on
@ the POWER PLANT's generator. VAR_HOENN_STORY_BET (spare var +2).

@ SURGE's weekend spot. VAR_RESULT FALSE: not his turn, his usual line follows.
HoennSeek_EventScript_SurgeBet::
	goto_if_unset FLAG_HOENN_LIGHTS_DONE, HoennSeek_EventScript_BetNone
	switch VAR_HOENN_STORY_BET
	case 0, HoennSeek_EventScript_SurgeBetStart
	case HOENN_BET_TOLD, HoennSeek_EventScript_SurgeBetWaiting
	case HOENN_BET_SPIED, HoennSeek_EventScript_SurgeBetWaiting
	case HOENN_BET_WATTSON, HoennSeek_EventScript_SurgeBetWaiting
	case HOENN_BET_PLANT, HoennSeek_EventScript_SurgeBetCoil
	case HOENN_BET_COIL, HoennSeek_EventScript_SurgeBetCoilAgain
	case HOENN_BET_FIXED_PP, HoennSeek_EventScript_SurgeBetEnd
	case HOENN_BET_DONE, HoennSeek_EventScript_BetNone
	case HOENN_BET_WATTSON_SAID, HoennSeek_EventScript_BetNone
	msgbox HoennSeek_Text_SurgeBetMid, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_BetRelease
HoennSeek_EventScript_BetNone:
	setvar VAR_RESULT, FALSE
	return
HoennSeek_EventScript_SurgeBetStart:
	msgbox HoennSeek_Text_SurgeBetStart, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_BET, HOENN_BET_TOLD
	goto HoennSeek_EventScript_BetRelease
HoennSeek_EventScript_SurgeBetWaiting:
	msgbox HoennSeek_Text_SurgeBetWaiting, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_BetRelease
HoennSeek_EventScript_SurgeBetCoil:
	msgbox HoennSeek_Text_SurgeBetCoil, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_BET, HOENN_BET_COIL
	goto HoennSeek_EventScript_BetRelease
HoennSeek_EventScript_SurgeBetCoilAgain:
	msgbox HoennSeek_Text_SurgeBetCoilAgain, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_BetRelease
HoennSeek_EventScript_SurgeBetEnd:
	msgbox HoennSeek_Text_SurgeBetEnd, MSGBOX_DEFAULT
	giveitem ITEM_ELECTIRIZER
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_SurgeBetBagFull
	setvar VAR_HOENN_STORY_BET, HOENN_BET_DONE
	setflag FLAG_HOENN_BET_DONE
	msgbox HoennSeek_Text_SurgeBetAfter, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_BetRelease
HoennSeek_EventScript_SurgeBetBagFull:
	msgbox HoennSeek_Text_SurgeBetBagFull, MSGBOX_DEFAULT
HoennSeek_EventScript_BetRelease:
	release
	end

@ WATTSON, after the H39 call (which returns silently once its story is done).
@ Returns to his own talk when the bet has nothing to say.
HoennSeek_EventScript_WattsonBet::
	goto_if_unset FLAG_HOENN_LIGHTS_DONE, HoennSeek_EventScript_WattsonBetReturn
	switch VAR_HOENN_STORY_BET
	case HOENN_BET_TOLD, HoennSeek_EventScript_WattsonBetTold
	case HOENN_BET_SPIED, HoennSeek_EventScript_WattsonBetSpied
	case HOENN_BET_WATTSON, HoennSeek_EventScript_WattsonBetWaiting
	case HOENN_BET_PLANT, HoennSeek_EventScript_WattsonBetWaiting
	case HOENN_BET_COIL, HoennSeek_EventScript_WattsonBetWaiting
	case HOENN_BET_FIXED_NM, HoennSeek_EventScript_WattsonBetBelt
	case HOENN_BET_BELT, HoennSeek_EventScript_WattsonBetBeltAgain
	case HOENN_BET_FIXED_PP, HoennSeek_EventScript_WattsonBetBeltAgain
	case HOENN_BET_DONE, HoennSeek_EventScript_WattsonBetDone
HoennSeek_EventScript_WattsonBetReturn:
	return
HoennSeek_EventScript_WattsonBetTold:
	msgbox HoennSeek_Text_WattsonBetTold, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_BetRelease
HoennSeek_EventScript_WattsonBetSpied:
	msgbox HoennSeek_Text_WattsonBetSpied, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_BET, HOENN_BET_WATTSON
	goto HoennSeek_EventScript_BetRelease
HoennSeek_EventScript_WattsonBetWaiting:
	msgbox HoennSeek_Text_WattsonBetWaiting, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_BetRelease
HoennSeek_EventScript_WattsonBetBelt:
	msgbox HoennSeek_Text_WattsonBetBelt, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_BET, HOENN_BET_BELT
	goto HoennSeek_EventScript_BetRelease
HoennSeek_EventScript_WattsonBetBeltAgain:
	msgbox HoennSeek_Text_WattsonBetBeltAgain, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_BetRelease
HoennSeek_EventScript_WattsonBetDone:
	@ Said once: after this his own talk (and his rematch after WALLACE) comes back.
	msgbox HoennSeek_Text_WattsonBetDone, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_BET, HOENN_BET_WATTSON_SAID
	goto HoennSeek_EventScript_BetRelease

@ NEW MAUVILLE's generator (Emerald's bg events). Returns when there's nothing to do.
HoennSeek_EventScript_BetMauvilleGenerator::
	goto_if_eq VAR_HOENN_STORY_BET, HOENN_BET_TOLD, HoennSeek_EventScript_BetMauvilleSpy
	goto_if_eq VAR_HOENN_STORY_BET, HOENN_BET_COIL, HoennSeek_EventScript_BetMauvilleFix
	return
HoennSeek_EventScript_BetMauvilleSpy:
	msgbox HoennSeek_Text_BetMauvilleSpy, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_BET, HOENN_BET_SPIED
	releaseall
	end
HoennSeek_EventScript_BetMauvilleFix:
	msgbox HoennSeek_Text_BetFitCoil, MSGBOX_DEFAULT
	playse SE_PIN
	waitse
	playse SE_M_THUNDER_WAVE
	waitse
	msgbox HoennSeek_Text_BetMauvilleFixed, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_BET, HOENN_BET_FIXED_NM
	releaseall
	end

@ The POWER PLANT's generator (back room, (10,4) and (12,4), read from below).
HoennSeek_EventScript_BetPlantGenerator::
	lockall
	goto_if_eq VAR_HOENN_STORY_BET, HOENN_BET_WATTSON, HoennSeek_EventScript_BetPlantSpy
	goto_if_eq VAR_HOENN_STORY_BET, HOENN_BET_BELT, HoennSeek_EventScript_BetPlantFix
	msgbox HoennSeek_Text_BetPlantHum, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_BetPlantSpy:
	msgbox HoennSeek_Text_BetPlantSpy, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_BET, HOENN_BET_PLANT
	releaseall
	end
HoennSeek_EventScript_BetPlantFix:
	msgbox HoennSeek_Text_BetFitBelt, MSGBOX_DEFAULT
	playse SE_PIN
	waitse
	playse SE_M_THUNDER_WAVE
	waitse
	msgbox HoennSeek_Text_BetPlantFixed, MSGBOX_DEFAULT
	setvar VAR_HOENN_STORY_BET, HOENN_BET_FIXED_PP
	releaseall
	end

HoennSeek_Text_SurgeBetStart:
	.string "LT. SURGE: Hey, kid! Guess who\n"
	.string "called me. WATTSON!\p"
	.string "Says MAUVILLE's lights are back on,\n"
	.string "and they'll stay on longer than\l"
	.string "VERMILION's. Ha!\p"
	.string "So we made a bet. Whoever's city\n"
	.string "goes dark first loses.\p"
	.string "Do me a favor. Go take a look at\n"
	.string "his generator in NEW MAUVILLE.\l"
	.string "Just a look. Recon!$"

HoennSeek_Text_SurgeBetWaiting:
	.string "LT. SURGE: How's WATTSON's generator\n"
	.string "holding up, kid? Go see for me.$"

HoennSeek_Text_SurgeBetMid:
	.string "LT. SURGE: Our bet's still on, kid.\n"
	.string "VERMILION's lights are holding!$"

HoennSeek_Text_SurgeBetCoil:
	.string "LT. SURGE: A cracked coil, huh?\n"
	.string "Then MAUVILLE's on borrowed time.\p"
	.string "…Listen, kid. Keep your voice down.\p"
	.string "If MAUVILLE goes dark because of a\n"
	.string "busted coil, I didn't win anything.\l"
	.string "I don't want to win like THAT.\p"
	.string "Here. A spare coil from my old\n"
	.string "unit. Fit it in his generator.\p"
	.string "And don't tell WATTSON it was me!$"

HoennSeek_Text_SurgeBetCoilAgain:
	.string "LT. SURGE: The coil goes in\n"
	.string "NEW MAUVILLE's generator, kid.\l"
	.string "And not a word to WATTSON!$"

HoennSeek_Text_SurgeBetEnd:
	.string "LT. SURGE: Kid! Funny thing.\p"
	.string "VERMILION went dark for an hour\n"
	.string "last night. Just one hour.\l"
	.string "Guess I lost the bet.\p"
	.string "Then WATTSON calls. MAUVILLE went\n"
	.string "dark too. Same night, same hour!\l"
	.string "He says he lost first. Ha!\p"
	.string "Nobody won, nobody has to say\n"
	.string "thanks. That's how it should be.\p"
	.string "Here. For all that running around.$"

HoennSeek_Text_SurgeBetAfter:
	.string "LT. SURGE: Next bet, I'm picking\n"
	.string "something I can actually lose!$"

HoennSeek_Text_SurgeBetBagFull:
	.string "LT. SURGE: Your bag's full, kid!\n"
	.string "Make room, then come see me.$"

HoennSeek_Text_WattsonBetTold:
	.string "WATTSON: Wahahah! SURGE sent you,\n"
	.string "didn't he? Go on, have a look!\p"
	.string "My generator's in NEW MAUVILLE.\n"
	.string "It'll outlast his any day!$"

HoennSeek_Text_WattsonBetSpied:
	.string "WATTSON: A cracked coil? Bah, it'll\n"
	.string "hold! Wahahah!\p"
	.string "Now then. Fair's fair. Go peek at\n"
	.string "SURGE's generator for me.\p"
	.string "It's in KANTO's POWER PLANT, on\n"
	.string "ROUTE 10. I'll bet it's older than me!$"

HoennSeek_Text_WattsonBetWaiting:
	.string "WATTSON: Wahahah! How's that bet\n"
	.string "going? Keep me posted!$"

HoennSeek_Text_WattsonBetBelt:
	.string "WATTSON: My coil… was fixed? By a\n"
	.string "mystery helper? Wahahah! Imagine!\p"
	.string "And SURGE's belt is worn, you say?\p"
	.string "…Hm. If VERMILION goes dark on a\n"
	.string "worn belt, that's no win for me.\l"
	.string "I don't want to win like THAT.\p"
	.string "Take this belt. Fit it on his\n"
	.string "generator at the POWER PLANT.\p"
	.string "And not a word to SURGE!$"

HoennSeek_Text_WattsonBetBeltAgain:
	.string "WATTSON: The belt goes on the POWER\n"
	.string "PLANT's generator, on ROUTE 10.\l"
	.string "Shh! Wahahah!$"

HoennSeek_Text_WattsonBetDone:
	.string "WATTSON: I lost the bet! MAUVILLE\n"
	.string "went dark first! Wahahah!\p"
	.string "My best battery is going to\n"
	.string "MOSSDEEP's SPACE CENTER. They asked\l"
	.string "for one for their next launch!$"

HoennSeek_Text_BetMauvilleSpy:
	.string "The generator hums along, but one\n"
	.string "coil has a crack in it. The pack\l"
	.string "must have chewed on it.\p"
	.string "It works, for now.$"

HoennSeek_Text_BetFitCoil:
	.string "You fit SURGE's spare coil in place\n"
	.string "of the cracked one…$"

HoennSeek_Text_BetMauvilleFixed:
	.string "The generator's hum is steady now.$"

HoennSeek_Text_BetPlantHum:
	.string "A huge generator. It hums so loud\n"
	.string "you can feel it in your feet.$"

HoennSeek_Text_BetPlantSpy:
	.string "The generator runs, but its belt\n"
	.string "is worn thin. Now and then it\l"
	.string "lets out a squeal.\p"
	.string "It works, for now.$"

HoennSeek_Text_BetFitBelt:
	.string "You fit WATTSON's belt in place of\n"
	.string "the worn one…$"

HoennSeek_Text_BetPlantFixed:
	.string "The squeal is gone. The generator\n"
	.string "hums smoothly.$"

@ ---------------------------------------------------------------- K26
@ BILL & LANETTE's link (Kanto end; the Hoenn end is in hoenn_stories_hoenn.inc).
@ After K13 (the SILPH engineer named LANETTE), BILL in GOLDENROD gives you a
@ link disk (FLAG_HOENN_LINK_DISK). LANETTE's test traps a DITTO halfway
@ (FLAG_HOENN_LINK_TESTED): BILL's half is in his PC (top-left of his house),
@ a scaled wild DITTO (FLAG_HOENN_LINK_BILL_HALF). Once LANETTE's half is out
@ (FLAG_HOENN_LINK_DONE), BILL thanks you: the LINKED box wallpaper.
@ Hook: one call in HoennSeek_EventScript_BillBirds after faceplayer.
HoennSeek_EventScript_BillLink::
	goto_if_unset FLAG_HOENN_RAILS_DONE, HoennSeek_EventScript_BillLinkReturn
	goto_if_set FLAG_HOENN_LINK_THANKS, HoennSeek_EventScript_BillLinkReturn
	goto_if_set FLAG_HOENN_LINK_DONE, HoennSeek_EventScript_BillLinkThanks
	goto_if_set FLAG_HOENN_LINK_BILL_HALF, HoennSeek_EventScript_BillLinkHerHalf
	goto_if_set FLAG_HOENN_LINK_TESTED, HoennSeek_EventScript_BillLinkStuck
	goto_if_set FLAG_HOENN_LINK_DISK, HoennSeek_EventScript_BillLinkWaiting
	msgbox HoennSeek_Text_BillLinkDisk, MSGBOX_DEFAULT
	setflag FLAG_HOENN_LINK_DISK
	playfanfare MUS_OBTAIN_ITEM
	msgbox HoennSeek_Text_BillLinkGotDisk, MSGBOX_DEFAULT
	waitfanfare
	msgbox HoennSeek_Text_BillLinkWhere, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_BillLinkReturn:
	return
HoennSeek_EventScript_BillLinkWaiting:
	msgbox HoennSeek_Text_BillLinkWhere, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_BillLinkStuck:
	msgbox HoennSeek_Text_BillLinkStuck, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_BillLinkHerHalf:
	msgbox HoennSeek_Text_BillLinkHerHalf, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_BillLinkThanks:
	msgbox HoennSeek_Text_BillLinkThanks, MSGBOX_DEFAULT
	setflag FLAG_HOENN_LINK_THANKS
	playfanfare MUS_OBTAIN_ITEM
	msgbox HoennSeek_Text_BillLinkWallpaper, MSGBOX_DEFAULT
	waitfanfare
	release
	end

@ BILL's PC (bg event at (0,1)): his half of the DITTO while it's stuck.
HoennSeek_EventScript_BillPC::
	lockall
	goto_if_unset FLAG_HOENN_LINK_TESTED, HoennSeek_EventScript_BillPCPlain
	goto_if_set FLAG_HOENN_LINK_BILL_HALF, HoennSeek_EventScript_BillPCPlain
	msgbox HoennSeek_Text_BillPCDitto, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_DITTO, CRY_MODE_NORMAL
	waitmoncry
	setvar VAR_0x8004, SPECIES_DITTO
	special HoennSetupScaledWildBattle
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, HoennSeek_EventScript_BillPCDittoOut
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, HoennSeek_EventScript_BillPCDittoOut
	msgbox HoennSeek_Text_BillPCDittoStays, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_BillPCDittoOut:
	setflag FLAG_HOENN_LINK_BILL_HALF
	msgbox HoennSeek_Text_BillPCDittoOut, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_BillPCPlain:
	msgbox HoennSeek_Text_BillPCPlain, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_Text_BillLinkDisk:
	.string "BILL: Hey! I heard you caught that\n"
	.string "PORYGON in the MAGNET TRAIN's PCs.\p"
	.string "The SILPH engineer told me about\n"
	.string "LANETTE. She runs HOENN's PC boxes!\p"
	.string "I've always wanted to link my\n"
	.string "system with hers. Imagine it!\l"
	.string "One box, two regions!\p"
	.string "I wrote a link program. Would you\n"
	.string "take this disk to her?$"

HoennSeek_Text_BillLinkGotDisk:
	.string "{PLAYER} got BILL's link disk!$"

HoennSeek_Text_BillLinkWhere:
	.string "BILL: LANETTE lives on ROUTE 114,\n"
	.string "north of FALLARBOR in HOENN.\p"
	.string "Give her the disk. She'll know\n"
	.string "what to do with it!$"

HoennSeek_Text_BillLinkStuck:
	.string "BILL: A DITTO, stuck halfway?\n"
	.string "LANETTE wrote me about it.\p"
	.string "Its back half is in my PC right\n"
	.string "now. You can see it wobbling!\p"
	.string "Could you get it out? The PC's in\n"
	.string "the corner.$"

HoennSeek_Text_BillLinkHerHalf:
	.string "BILL: My half's out! Now LANETTE\n"
	.string "has the other half in her PC.\p"
	.string "Go and help her out on ROUTE 114!$"

HoennSeek_Text_BillLinkThanks:
	.string "BILL: The link works! I opened one\n"
	.string "of LANETTE's boxes from right here.\p"
	.string "She says hi, by the way. And that\n"
	.string "DITTO is fine. Both halves of it!\p"
	.string "Here, I made a box wallpaper for\n"
	.string "the occasion.$"

HoennSeek_Text_BillLinkWallpaper:
	.string "{NARRATION}The LINKED wallpaper can now be\n"
	.string "used in the PC's JOHTO-KANTO list!$"

HoennSeek_Text_BillPCDitto:
	.string "BILL's PC. The screen is bulging\n"
	.string "like a balloon…\p"
	.string "Half a DITTO squeezes out!$"

HoennSeek_Text_BillPCDittoStays:
	.string "The DITTO slipped back into the PC.$"

HoennSeek_Text_BillPCDittoOut:
	.string "The screen is flat again. BILL's\n"
	.string "half of the DITTO is out!$"

HoennSeek_Text_BillPCPlain:
	.string "BILL's PC. Its screen is full of\n"
	.string "notes about storage boxes.$"

@ ---------------------------------------------------------------- K27
@ The fan club feud (Kanto end; SLATEPORT's end is in hoenn_stories_hoenn.inc).
@ VAR_HOENN_FEUD is shared: VERMILION's chairman writes letter 1 (0->1) once
@ you've been to SLATEPORT, answers SLATEPORT's reply (2->3), and at 4 looks at
@ your lead: the same POKeMON SLATEPORT's chairman saw (specialvar
@ HoennFeudSameMon) leaves him speechless (4->5). Then both chairmen meet on
@ VERMILION's port, swap portraits and give the SOOTHE BELL (5->6).
@ Hook: one call in VERMILION's chairman script after faceplayer, once he's told
@ his RAPIDASH story (VAR_FAN_CLUB_GUY 1). Returns unless he spoke.
HoennSeek_EventScript_VermilionFeud::
	goto_if_ne VAR_FAN_CLUB_GUY, 1, HoennSeek_EventScript_VermilionFeudReturn
	goto_if_unset FLAG_VISITED_SLATEPORT_CITY, HoennSeek_EventScript_VermilionFeudReturn
	switch VAR_HOENN_FEUD
	case HOENN_FEUD_NONE, HoennSeek_EventScript_VermilionFeudLetter1
	case HOENN_FEUD_LETTER_1, HoennSeek_EventScript_VermilionFeudWaiting
	case HOENN_FEUD_REPLY_1, HoennSeek_EventScript_VermilionFeudLetter2
	case HOENN_FEUD_LETTER_2, HoennSeek_EventScript_VermilionFeudWaiting
	case HOENN_FEUD_SHOWN, HoennSeek_EventScript_VermilionFeudShow
HoennSeek_EventScript_VermilionFeudReturn:
	return
HoennSeek_EventScript_VermilionFeudLetter1:
	msgbox HoennSeek_Text_VermilionFeudLetter1, MSGBOX_DEFAULT
	setvar VAR_HOENN_FEUD, HOENN_FEUD_LETTER_1
	release
	end
HoennSeek_EventScript_VermilionFeudWaiting:
	msgbox HoennSeek_Text_VermilionFeudWaiting, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_VermilionFeudLetter2:
	msgbox HoennSeek_Text_VermilionFeudLetter2, MSGBOX_DEFAULT
	setvar VAR_HOENN_FEUD, HOENN_FEUD_LETTER_2
	release
	end
HoennSeek_EventScript_VermilionFeudShow:
	msgbox HoennSeek_Text_VermilionFeudLook, MSGBOX_DEFAULT
	specialvar VAR_RESULT, HoennFeudSameMon
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_VermilionFeudOther
	msgbox HoennSeek_Text_VermilionFeudSpeechless, MSGBOX_DEFAULT
	closemessage
	setvar VAR_HOENN_FEUD, HOENN_FEUD_SPEECHLESS
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_HOENN_HIDE_FEUD_CLUB
	clearflag FLAG_HOENN_HIDE_FEUD_PORT
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end
HoennSeek_EventScript_VermilionFeudOther:
	msgbox HoennSeek_Text_VermilionFeudOther, MSGBOX_DEFAULT
	release
	end

@ Either chairman on VERMILION's port (while SPEECHLESS): the meeting.
HoennSeek_EventScript_FeudPort::
	lock
	faceplayer
	msgbox HoennSeek_Text_FeudPortMeet, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_FEUD_VERMILION, Common_Movement_FaceRight
	applymovement LOCALID_HOENN_FEUD_SLATEPORT, Common_Movement_FaceLeft
	waitmovement 0
	msgbox HoennSeek_Text_FeudPortSwap, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	msgbox HoennSeek_Text_FeudPortThanks, MSGBOX_DEFAULT
	giveitem ITEM_SOOTHE_BELL
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_FeudPortBagFull
	setvar VAR_HOENN_FEUD, HOENN_FEUD_DONE
	msgbox HoennSeek_Text_FeudPortBye, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_FEUD_VERMILION
	removeobject LOCALID_HOENN_FEUD_SLATEPORT
	setflag FLAG_HOENN_HIDE_FEUD_PORT
	clearflag FLAG_HOENN_HIDE_FEUD_CLUB
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end
HoennSeek_EventScript_FeudPortBagFull:
	msgbox HoennSeek_Text_FeudPortBagFull, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_VermilionFeudLetter1:
	.string "CHAIRMAN: You've been to SLATEPORT?\n"
	.string "Then you've seen their so-called\l"
	.string "fan club!\p"
	.string "Their chairman and I were pen pals\n"
	.string "once. Now he claims HIS club is the\l"
	.string "real one. Preposterous!\p"
	.string "Take him this letter. It says ours\n"
	.string "is the oldest and the best!$"

HoennSeek_Text_VermilionFeudWaiting:
	.string "CHAIRMAN: Have you delivered my\n"
	.string "letter to SLATEPORT yet?$"

HoennSeek_Text_VermilionFeudLetter2:
	.string "CHAIRMAN: His reply? Let me see…\p"
	.string "“Our members are better groomed.”\n"
	.string "Better groomed! Hah!\p"
	.string "My members groom their POKéMON\n"
	.string "best, and everyone knows it!\p"
	.string "Here, take my answer to him.$"

HoennSeek_Text_VermilionFeudLook:
	.string "CHAIRMAN: So he's seen the POKéMON\n"
	.string "you care for most, has he?\p"
	.string "Well, let me see it too!$"

HoennSeek_Text_VermilionFeudSpeechless:
	.string "………\p"
	.string "That coat… that shine… The way it\n"
	.string "looks at you…\p"
	.string "And he saw this very POKéMON? Then\n"
	.string "we've both seen the same thing.\p"
	.string "…I have nothing to say. Perhaps he\n"
	.string "doesn't either.\p"
	.string "I'll be at the port. I think it's\n"
	.string "time we met.$"

HoennSeek_Text_VermilionFeudOther:
	.string "A fine POKéMON! But is this the one\n"
	.string "SLATEPORT's chairman saw?\p"
	.string "Bring me the very same one, and\n"
	.string "we'll settle this.$"

HoennSeek_Text_FeudPortMeet:
	.string "CHAIRMAN: Ah, there you are! He\n"
	.string "came all the way on the ferry.$"

HoennSeek_Text_FeudPortSwap:
	.string "SLATEPORT: …It's been\n"
	.string "thirty years.\p"
	.string "VERMILION: Thirty-one.\p"
	.string "SLATEPORT: I brought you a portrait\n"
	.string "of our members.\p"
	.string "VERMILION: And I brought you ours.\p"
	.string "The two chairmen swapped portraits!$"

HoennSeek_Text_FeudPortThanks:
	.string "VERMILION: Two fan clubs, one\n"
	.string "friendship again. Thanks to you!\p"
	.string "Take this. A POKéMON that loves you\n"
	.string "that much deserves it.$"

HoennSeek_Text_FeudPortBye:
	.string "SLATEPORT: Come and see my club's\n"
	.string "scarves again. We'll be giving\l"
	.string "them out once more!$"

HoennSeek_Text_FeudPortBagFull:
	.string "VERMILION: Your bag's too full!\n"
	.string "We'll wait right here.$"

@ ---------------------------------------------------------------- K29
@ COZMO's moon rock (Kanto end; FALLARBOR's end is in hoenn_stories_hoenn.inc).
@ Once COZMO has left FALLARBOR (FLAG_HOENN_COZMO_TRIP) he's lost in MT. MOON's
@ cave (east pocket, (46,28)). He wants to see the CLEFAIRY dance: on a MONDAY
@ night (the square's own clock check) he follows you
@ out to the square (a fade and a warp; he waits by the ring, (13,17)). Talk to
@ him there on a dance night: he watches, then heads home (FLAG_HOENN_COZMO_HOME),
@ where the Hoenn end gives the COMET SHARD and MOON STONE.
HoennSeek_EventScript_CozmoCave::
	lock
	faceplayer
	setflag FLAG_HOENN_COZMO_FOUND
	@ The dance flag is only decided on arriving at the square, so ask the clock
	@ the same way (HoennSeek_MtMoon_Outside_OnTransition): a MONDAY night.
	gettimeofday
	goto_if_ne VAR_0x8000, HOENN_TIME_NIGHT, HoennSeek_EventScript_CozmoCaveLost
	setvar VAR_0x8004, HOENN_MONDAY
	specialvar VAR_RESULT, HoennIsItNightWeekday
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_CozmoCaveLead
HoennSeek_EventScript_CozmoCaveLost:
	msgbox HoennSeek_Text_CozmoCaveLost, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_CozmoCaveLead:
	msgbox HoennSeek_Text_CozmoCaveLead, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HOENN_COZMO_LEADING
	warp MAP_MT_MOON_OUTSIDE_HNS, 12, 17
	waitstate
	end

HoennSeek_EventScript_CozmoSquare::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_HIDE_CLEFAIRY_DANCE, HoennSeek_EventScript_CozmoSquareWait
	msgbox HoennSeek_Text_CozmoSquareDance, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_COZMO_SQUARE, Common_Movement_FaceUp
	waitmovement 0
	playmoncry SPECIES_CLEFAIRY, CRY_MODE_NORMAL
	waitmoncry
	delay 30
	playmoncry SPECIES_CLEFABLE, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_HOENN_COZMO_SQUARE, Common_Movement_FacePlayer
	waitmovement 0
	msgbox HoennSeek_Text_CozmoSquareAfter, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HOENN_COZMO_HOME
	clearflag FLAG_HOENN_COZMO_LEADING
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_COZMO_SQUARE
	setflag FLAG_HOENN_HIDE_COZMO_SQUARE
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end
HoennSeek_EventScript_CozmoSquareWait:
	msgbox HoennSeek_Text_CozmoSquareWait, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_CozmoCaveLost:
	.string "COZMO: {PLAYER}? Thank goodness!\n"
	.string "I've been going in circles for days.\p"
	.string "These rocks are just like METEOR\n"
	.string "FALLS'. I had to see them up close!\p"
	.string "They say the CLEFAIRY dance here on\n"
	.string "MONDAY nights. I'd love to see that.\p"
	.string "Could you come back for me then and\n"
	.string "show me the way?$"

HoennSeek_Text_CozmoCaveLead:
	.string "COZMO: {PLAYER}! It's a MONDAY night,\n"
	.string "isn't it? The CLEFAIRY dance!\p"
	.string "Lead the way. I'll stay right behind\n"
	.string "you this time, I promise!$"

HoennSeek_Text_CozmoSquareWait:
	.string "COZMO: I'll wait here for the\n"
	.string "CLEFAIRY. They come on MONDAY nights.\p"
	.string "There's plenty of moonlight to\n"
	.string "study rocks by!$"

HoennSeek_Text_CozmoSquareDance:
	.string "COZMO: Look! They're coming out!\n"
	.string "Shh, shh…$"

HoennSeek_Text_CozmoSquareAfter:
	.string "COZMO: …Wonderful. They dance around\n"
	.string "the stone that fell from the sky.\p"
	.string "Now I know what I want to build\n"
	.string "back home. A display of both rocks!\p"
	.string "I'm heading back to FALLARBOR.\n"
	.string "Come and see it, {PLAYER}!$"

@ ---------------------------------------------------------------- shared
@ A story character's own Pokémon (TOMMY's EEVEE, the father's HYPNO...): plays its
@ cry like any person's Pokémon. Its own label, so gen_hoenn_peoples_pokemon.py
@ (which replaces every HoennSeek_EventScript_PeoplesPet object) leaves it alone.
HoennSeek_EventScript_StoryMon::
	goto HoennSeek_EventScript_TrainerFollower

@ ---- K30: BRENDAN & MAY in KANTO -----------------------------------------
@ Weekends, once BIRCH gave you their numbers (src/hoenn_stories.c shows them):
@ MAY at the CERULEAN CAPE, BRENDAN at SAFFRON's DOJO, each with two locals who
@ want a double battle. You're the partner: pick three POKéMON, tag battle.
@ MAY gives the DESTINY KNOT; each leaves KANTO after their battle.

HoennSeek_EventScript_TagMay::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_TAG_MAY_WON, HoennSeek_EventScript_TagMayKnot
	goto_if_set FLAG_HOENN_TAG_MET_MAY, HoennSeek_EventScript_TagMayAsk
	setflag FLAG_HOENN_TAG_MET_MAY
	msgbox HoennSeek_Text_TagMayIntro, MSGBOX_DEFAULT
HoennSeek_EventScript_TagMayAsk:
	msgbox HoennSeek_Text_TagMayAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_TagMayLater
	msgbox HoennSeek_Text_TagChoose, MSGBOX_DEFAULT
	special SavePlayerParty
	fadescreen FADE_TO_BLACK
	special ChooseHalfPartyForBattle
	waitstate
	goto_if_ne VAR_RESULT, 0, HoennSeek_EventScript_TagMayBattle
	special LoadPlayerParty
HoennSeek_EventScript_TagMayLater:
	msgbox HoennSeek_Text_TagMayLater, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_TagMayBattle:
	multi_2_vs_2 TRAINER_CRISTIN_2, HoennSeek_Text_TagReidDefeat, TRAINER_CRISTIN_3, HoennSeek_Text_TagTessaDefeat, PARTNER_MAY_KANTO
	switch VAR_RESULT
	case B_OUTCOME_WON, HoennSeek_EventScript_TagMayWon
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	waitstate

HoennSeek_EventScript_TagMayWon:
	setflag FLAG_HOENN_TAG_MAY_WON
	msgbox HoennSeek_Text_TagMayWon, MSGBOX_DEFAULT
HoennSeek_EventScript_TagMayKnot:
	msgbox HoennSeek_Text_TagMayKnot, MSGBOX_DEFAULT
	giveitem ITEM_DESTINY_KNOT
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_StoryBagFull
	setflag FLAG_HOENN_TAG_KNOT
	goto_if_set FLAG_HOENN_TAG_BRENDAN_WON, HoennSeek_EventScript_TagMayBye
	msgbox HoennSeek_Text_TagMayBrendan, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_TagMayLeave
HoennSeek_EventScript_TagMayBye:
	msgbox HoennSeek_Text_TagMayBye, MSGBOX_DEFAULT
HoennSeek_EventScript_TagMayLeave:
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_TAG_MAY
	removeobject LOCALID_HOENN_TAG_REID
	removeobject LOCALID_HOENN_TAG_TESSA
	setflag FLAG_HOENN_HIDE_TAG_CAPE
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

HoennSeek_EventScript_TagCapePair::
	lock
	faceplayer
	msgbox HoennSeek_Text_TagCapePair, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_TagBrendan::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_TAG_MET_BRENDAN, HoennSeek_EventScript_TagBrendanAsk
	setflag FLAG_HOENN_TAG_MET_BRENDAN
	msgbox HoennSeek_Text_TagBrendanIntro, MSGBOX_DEFAULT
HoennSeek_EventScript_TagBrendanAsk:
	msgbox HoennSeek_Text_TagBrendanAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_TagBrendanLater
	msgbox HoennSeek_Text_TagChoose, MSGBOX_DEFAULT
	special SavePlayerParty
	fadescreen FADE_TO_BLACK
	special ChooseHalfPartyForBattle
	waitstate
	goto_if_ne VAR_RESULT, 0, HoennSeek_EventScript_TagBrendanBattle
	special LoadPlayerParty
HoennSeek_EventScript_TagBrendanLater:
	msgbox HoennSeek_Text_TagBrendanLater, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_TagBrendanBattle:
	multi_2_vs_2 TRAINER_DYLAN_2, HoennSeek_Text_TagKojiDefeat, TRAINER_DYLAN_3, HoennSeek_Text_TagMikaDefeat, PARTNER_BRENDAN_KANTO
	switch VAR_RESULT
	case B_OUTCOME_WON, HoennSeek_EventScript_TagBrendanWon
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	waitstate

HoennSeek_EventScript_TagBrendanWon:
	setflag FLAG_HOENN_TAG_BRENDAN_WON
	msgbox HoennSeek_Text_TagBrendanWon, MSGBOX_DEFAULT
	goto_if_set FLAG_HOENN_TAG_KNOT, HoennSeek_EventScript_TagBrendanBye
	msgbox HoennSeek_Text_TagBrendanMay, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_TagBrendanLeave
HoennSeek_EventScript_TagBrendanBye:
	msgbox HoennSeek_Text_TagBrendanBye, MSGBOX_DEFAULT
HoennSeek_EventScript_TagBrendanLeave:
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_TAG_BRENDAN
	removeobject LOCALID_HOENN_TAG_KOJI
	removeobject LOCALID_HOENN_TAG_MIKA
	setflag FLAG_HOENN_HIDE_TAG_DOJO
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

HoennSeek_EventScript_TagDojoPair::
	lock
	faceplayer
	msgbox HoennSeek_Text_TagDojoPair, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_TagMayIntro:
	.string "MAY: {PLAYER}! Fancy meeting you\n"
	.string "all the way out in KANTO!\p"
	.string "BRENDAN and I train here on\n"
	.string "weekends. He's at SAFFRON's DOJO.\p"
	.string "Everyone says RED is up on\n"
	.string "MT. SILVER. But nobody's ever\l"
	.string "seen him come down.\p"
	.string "If he ever does, I want to be\n"
	.string "ready for him.$"

HoennSeek_Text_TagMayAsk:
	.string "MAY: These two challenged me to a\n"
	.string "double battle, but I'm on my own.\p"
	.string "Will you be my partner?$"

HoennSeek_Text_TagChoose:
	.string "Great! Pick three POKéMON.$"

HoennSeek_Text_TagMayLater:
	.string "MAY: Okay! I'll be here all\n"
	.string "weekend, so come back anytime.$"

HoennSeek_Text_TagReidDefeat:
	.string "REID: We train on this cape every\n"
	.string "weekend, and we still lost!$"

HoennSeek_Text_TagTessaDefeat:
	.string "TESSA: You two fight like you've\n"
	.string "been partners for years.$"

HoennSeek_Text_TagMayWon:
	.string "MAY: We did it! You're a great\n"
	.string "partner, {PLAYER}.$"

HoennSeek_Text_TagMayKnot:
	.string "MAY: Here, take this. It's a\n"
	.string "DESTINY KNOT.\p"
	.string "It ties two POKéMON together.\n"
	.string "Kind of like a good team!$"

HoennSeek_Text_TagMayBrendan:
	.string "MAY: Go and see BRENDAN at the\n"
	.string "DOJO. He could use a partner too.\p"
	.string "I'm off to train somewhere new.\n"
	.string "See you around, {PLAYER}!$"

HoennSeek_Text_TagMayBye:
	.string "MAY: BRENDAN told me you helped\n"
	.string "him at the DOJO too.\p"
	.string "I'm off to train somewhere new.\n"
	.string "See you around, {PLAYER}!$"

HoennSeek_Text_TagCapePair:
	.string "We challenged MAY to a double\n"
	.string "battle. She's looking for a partner.$"

HoennSeek_Text_TagBrendanIntro:
	.string "BRENDAN: {PLAYER}? You're in KANTO\n"
	.string "too? MAY dragged me here to train.\l"
	.string "She's out at the CERULEAN CAPE.\p"
	.string "Dad calls every week to ask if\n"
	.string "I've eaten. Every single week!\p"
	.string "Then NORMAN gets on the line and\n"
	.string "asks how my training is going.\p"
	.string "…I did skip lunch today, though.$"

HoennSeek_Text_TagBrendanAsk:
	.string "BRENDAN: These two from the DOJO\n"
	.string "want a double battle. You in?$"

HoennSeek_Text_TagBrendanLater:
	.string "BRENDAN: No rush.\n"
	.string "I'm here all weekend.$"

HoennSeek_Text_TagKojiDefeat:
	.string "KOJI: Our master is going to\n"
	.string "hear about this!$"

HoennSeek_Text_TagMikaDefeat:
	.string "MIKA: Your timing was perfect.\n"
	.string "We have a lot to learn.$"

HoennSeek_Text_TagBrendanWon:
	.string "BRENDAN: Ha! We make a good team,\n"
	.string "{PLAYER}.$"

HoennSeek_Text_TagBrendanMay:
	.string "BRENDAN: Go and see MAY at the\n"
	.string "CERULEAN CAPE. She's got something\l"
	.string "for you.\p"
	.string "I'm going to find some lunch.\n"
	.string "Dad would be proud.$"

HoennSeek_Text_TagBrendanBye:
	.string "BRENDAN: MAY said you beat the\n"
	.string "cape's best pair with her too.\p"
	.string "I'm going to find some lunch.\n"
	.string "Dad would be proud.$"

HoennSeek_Text_TagDojoPair:
	.string "We're from the DOJO. We want a\n"
	.string "double battle with BRENDAN, but\l"
	.string "he needs a partner first.$"
