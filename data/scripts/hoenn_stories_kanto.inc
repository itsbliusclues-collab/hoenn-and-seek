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
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_HOENN_EEVEE_YOUNGEST_HOME
	removeobject LOCALID_HOENN_EEVEE_YOUNGEST_HOME_MON
	setflag FLAG_HOENN_HIDE_EEVEE_YOUNGEST_HOME
	fadescreen FADE_FROM_BLACK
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
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_HOENN_EEVEE_R7_YOUNGEST
	removeobject LOCALID_HOENN_EEVEE_R7_EEVEE
	removeobject LOCALID_HOENN_EEVEE_R7_JOLTEON_BRO
	removeobject LOCALID_HOENN_EEVEE_R7_JOLTEON
	removeobject LOCALID_HOENN_EEVEE_R7_FLAREON_BRO
	removeobject LOCALID_HOENN_EEVEE_R7_FLAREON
	setflag FLAG_HOENN_HIDE_EEVEE_ROUTE7
	fadescreen FADE_FROM_BLACK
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
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreen FADE_FROM_BLACK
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
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_HOENN_HYPNO_FATHER
	removeobject LOCALID_HOENN_HYPNO_MON
	setflag FLAG_HOENN_HIDE_HYPNO_FATHER
	fadescreen FADE_FROM_BLACK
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
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_HOENN_SCHOOLS_KING
	removeobject LOCALID_HOENN_SCHOOLS_SABRINA
	setflag FLAG_HOENN_HIDE_SCHOOLS_MEETING
	fadescreen FADE_FROM_BLACK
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
	.string "The KARATE KING and SABRINA want\n"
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
	.string "The KARATE KING and SABRINA\n"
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

@ ---------------------------------------------------------------- shared
@ A story character's own Pokémon (TOMMY's EEVEE, the father's HYPNO...): plays its
@ cry like any person's Pokémon. Its own label, so gen_hoenn_peoples_pokemon.py
@ (which replaces every HoennSeek_EventScript_PeoplesPet object) leaves it alone.
HoennSeek_EventScript_StoryMon::
	goto HoennSeek_EventScript_TrainerFollower
