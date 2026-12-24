@ Hoenn & Seek 2.3 H76: the MANAPHY temple. src/hoenn_stories_temple.c explains the
@ story and its flags. Aidan approved the scene text (hoenn-docs/2.3-scene-drafts-orbs.md).

@ ---------------------------------------------------------------- The call

HoennSeek_EventScript_CallTemple::
	setflag FLAG_HOENN_CALL_TEMPLE
	setspeaker HoennSeek_Text_NameBrendan
	pokenavcall HoennSeek_Text_CallTemple
	goto HoennSeek_EventScript_CallEnd

HoennSeek_Text_CallTemple:
	.string "{PLAYER}! An AQUA boat just radioed\n"
	.string "that every WAILMER off ROUTE 129\l"
	.string "was jumping at once.\p"
	.string "Any idea what they were\n"
	.string "so happy about?$"

@ ---------------------------------------------------------------- An echo on the sonar

@ `call` from ROUTE 124's rescuer: tells the story and ends, or returns.
HoennSeek_EventScript_TempleCrew::
	goto_if_ne VAR_HOENN_ORBS_STATE, HOENN_ORBS_DONE, Common_EventScript_NopReturn
	goto_if_set FLAG_HOENN_DAILY_ORBS_OVER, Common_EventScript_NopReturn
	goto_if_set FLAG_HOENN_TEMPLE_GOT_EGG, Common_EventScript_NopReturn
	lock
	faceplayer
	goto_if_set FLAG_HOENN_TEMPLE_TOLD_CREW, HoennSeek_EventScript_TempleCrewAgain
	msgbox HoennSeek_Text_TempleCrew, MSGBOX_DEFAULT
	setflag FLAG_HOENN_TEMPLE_TOLD_CREW
HoennSeek_EventScript_TempleCrewAgain:
	msgbox HoennSeek_Text_TempleCrewAsk, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_TempleCrew:
	.string "When we looked for the ORB's\n"
	.string "shrine, the sonar found two of\l"
	.string "them. We thought it was an echo.\p"
	.string "It isn't. The second one is only\n"
	.string "there at night.$"

HoennSeek_Text_TempleCrewAsk:
	.string "RIPTIDE's been asking to go down.\n"
	.string "The boss says only if you go too.$"

@ `call` from RIPTIDE in the LILYCOVE hideout (HoennSeek_EventScript_RiptideHideout),
@ already locked, facing you and named.
HoennSeek_EventScript_TempleRiptideHideout::
	goto_if_set FLAG_HOENN_TEMPLE_GOT_EGG, HoennSeek_EventScript_TemplePrince
	goto_if_unset FLAG_HOENN_TEMPLE_TOLD_CREW, Common_EventScript_NopReturn
	msgbox HoennSeek_Text_TempleRiptideAsks, MSGBOX_DEFAULT
	setflag FLAG_HOENN_TEMPLE_TOLD_RIPTIDE @ on the next map load RIPTIDE is on the way there
	release
	end

HoennSeek_Text_TempleRiptideAsks:
	.string "There's an old story on that chart.\p"
	.string "A temple with a prince asleep\n"
	.string "inside, and a crown that the whole\l"
	.string "sea listens to.\p"
	.string "I know what you're thinking. A\n"
	.string "month ago, I'd have been down\l"
	.string "there already.\p"
	.string "That's why I want you along. If I\n"
	.string "look at that crown for too long,\l"
	.string "say something.\p"
	.string "ROUTE 129, east side, once it's\n"
	.string "dark. Look for the light.$"

@ ---------------------------------------------------------------- The door on the sea floor

@ Underwater ROUTE 129 (ON_LOAD). The map has the door; a wall unless it's open.
HoennSeek_EventScript_TempleDoorOnLoad::
	specialvar VAR_RESULT, HoennTempleDoorOpen
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_TempleEnd
	setmetatile 32, 20, 0x21E, TRUE
	setmetatile 32, 21, 0x284, TRUE
HoennSeek_EventScript_TempleEnd::
	end

@ A in front of the door's place.
HoennSeek_EventScript_TempleDoor::
	goto_if_set FLAG_HOENN_TEMPLE_GOT_EGG, HoennSeek_EventScript_TempleDoorAfter
	goto_if_unset FLAG_HOENN_TEMPLE_TOLD_CREW, HoennSeek_EventScript_TempleEnd
	specialvar VAR_RESULT, HoennTempleDoorOpen
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_TempleEnd
	msgbox HoennSeek_Text_TempleDoorDay, MSGBOX_SIGN
	end
HoennSeek_EventScript_TempleDoorAfter:
	msgbox HoennSeek_Text_TempleDoorAfter, MSGBOX_SIGN
	end

HoennSeek_Text_TempleDoorDay:
	.string "A wall of smooth stone. You could\n"
	.string "swear there was a door here in\l"
	.string "the chart.$"

HoennSeek_Text_TempleDoorAfter:
	.string "Smooth stone. Somewhere behind it,\n"
	.string "the sea is keeping its breath.$"

@ The cave behind the door, and the hall above it.
HoennSeek_EventScript_TempleDiveOnResume::
	setdivewarp MAP_SEA_TEMPLE_HALL_HOENN, 9, 13
	end
HoennSeek_EventScript_TempleHallOnResume::
	setdivewarp MAP_UNDERWATER_SEA_TEMPLE_HOENN, 9, 7
@ ESCAPE ROPE and DIG from the inner rooms lead to the same place.
HoennSeek_EventScript_TempleRoomOnResume::
	setescapewarp MAP_UNDERWATER_SEA_TEMPLE_HOENN, 9, 7
	end

HoennSeek_EventScript_TempleCarvingWave::
	msgbox HoennSeek_Text_TempleCarvingWave, MSGBOX_SIGN
	end
HoennSeek_EventScript_TempleCarvingCrown::
	msgbox HoennSeek_Text_TempleCarvingCrown, MSGBOX_SIGN
	end

HoennSeek_Text_TempleCarvingWave:
	.string "“The people of the water built\n"
	.string "this for the one who calms\l"
	.string "the waves.”$"

HoennSeek_Text_TempleCarvingCrown:
	.string "“Whoever comes for the crown will\n"
	.string "find the sea.\p"
	.string "Whoever comes for the prince will\n"
	.string "find the way out.”$"

@ ---------------------------------------------------------------- The crown

@ You left with a full party: the crown is still open, and RIPTIDE hasn't moved.
HoennSeek_EventScript_TempleCradleOnTransition::
	goto_if_unset FLAG_HOENN_TEMPLE_CRADLE_OPEN, HoennSeek_EventScript_TempleEnd
	goto_if_set FLAG_HOENN_TEMPLE_GOT_EGG, HoennSeek_EventScript_TempleEnd
	setobjectmovementtype LOCALID_HOENN_TEMPLE_CROWN, MOVEMENT_TYPE_FACE_LEFT
	setobjectxyperm LOCALID_HOENN_TEMPLE_RIPTIDE, 7, 5
	setobjectmovementtype LOCALID_HOENN_TEMPLE_RIPTIDE, MOVEMENT_TYPE_FACE_RIGHT
	end

@ Talking to RIPTIDE, or trying the crown. One scene, wherever you stand.
HoennSeek_EventScript_TempleCrown::
	lockall
	goto_if_set FLAG_HOENN_TEMPLE_GOT_EGG, HoennSeek_EventScript_TempleLeaveCrown
	goto HoennSeek_EventScript_TempleScene
HoennSeek_EventScript_TempleRiptide::
	lockall
	goto_if_set FLAG_HOENN_TEMPLE_GOT_EGG, HoennSeek_EventScript_TempleLeaveCrownFace
HoennSeek_EventScript_TempleScene:
	setspeaker HoennSeek_Text_NameRiptide
	goto_if_set FLAG_HOENN_TEMPLE_CRADLE_OPEN, HoennSeek_EventScript_TempleTakeEgg
	hidefollower
	fadeoutbgm 1
	msgbox HoennSeek_Text_TempleThereItIs, MSGBOX_DEFAULT
	closemessage
	delay 50
	setspeaker HoennSeek_Text_NameRiptide
	msgbox HoennSeek_Text_TempleFunnyShape, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_0x8008, VAR_0x8009
	call_if_eq VAR_0x8008, 7, HoennSeek_EventScript_TempleRiptideRight
	call_if_ne VAR_0x8008, 7, HoennSeek_EventScript_TempleRiptideLeft
	delay 20
	playse SE_M_MOONLIGHT
	turnobject LOCALID_HOENN_TEMPLE_CROWN, DIR_NORTH
	delay 24
	turnobject LOCALID_HOENN_TEMPLE_CROWN, DIR_WEST
	delay 60
	setflag FLAG_HOENN_TEMPLE_CRADLE_OPEN
	setspeaker HoennSeek_Text_NameRiptide
	msgbox HoennSeek_Text_TempleCradle, MSGBOX_DEFAULT
	closemessage
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 12 @ number of shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	setspeaker HoennSeek_Text_NameRiptide
	msgbox HoennSeek_Text_TempleBreath, MSGBOX_DEFAULT
HoennSeek_EventScript_TempleTakeEgg:
	specialvar VAR_0x8004, GetMaxPartySize @ tx_randomizer_and_challenges
	getpartysize
	goto_if_ge VAR_RESULT, VAR_0x8004, HoennSeek_EventScript_TempleNoRoom
	setspeaker HoennSeek_Text_NameRiptide
	msgbox HoennSeek_Text_TempleGoOn, MSGBOX_DEFAULT
	closemessage
	hidefollower
	call HoennSeek_EventScript_TempleWalkUp
	delay 30
	giveegg SPECIES_MANAPHY
	setmonmove PARTY_SIZE, 3, MOVE_HEART_SWAP @ past the end is the newest; it hatches with TAIL GLOW already
	setflag FLAG_HOENN_TEMPLE_GOT_EGG
	playfanfare MUS_OBTAIN_ITEM
	turnobject LOCALID_HOENN_TEMPLE_CROWN, DIR_EAST @ empty
	message HoennSeek_Text_TempleGotEgg
	waitfanfare
	waitmessage
	msgbox HoennSeek_Text_TempleEgg, MSGBOX_DEFAULT
	closemessage
	delay 24
	turnobject LOCALID_HOENN_TEMPLE_CROWN, DIR_SOUTH
	delay 40
	fadeinbgm 1
	applymovement LOCALID_HOENN_TEMPLE_RIPTIDE, Common_Movement_FacePlayer
	waitmovement 0
	msgbox HoennSeek_Text_TempleShakingStops, MSGBOX_DEFAULT
HoennSeek_EventScript_TempleLeaveCrown:
	setspeaker HoennSeek_Text_NameRiptide
	msgbox HoennSeek_Text_TempleLeaveCrown, MSGBOX_DEFAULT
	releaseall
	end
HoennSeek_EventScript_TempleLeaveCrownFace:
	applymovement LOCALID_HOENN_TEMPLE_RIPTIDE, Common_Movement_FacePlayer
	waitmovement 0
	goto HoennSeek_EventScript_TempleLeaveCrown

HoennSeek_EventScript_TempleNoRoom:
	setspeaker HoennSeek_Text_NameRiptide
	msgbox HoennSeek_Text_TempleNoRoom, MSGBOX_DEFAULT
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end

HoennSeek_EventScript_TempleRiptideLeft:
	applymovement LOCALID_HOENN_TEMPLE_RIPTIDE, HoennSeek_Movement_TempleRiptideLeft
	waitmovement 0
	return
HoennSeek_EventScript_TempleRiptideRight:
	applymovement LOCALID_HOENN_TEMPLE_RIPTIDE, HoennSeek_Movement_TempleRiptideRight
	waitmovement 0
	return

@ Up to the crown, (8,4), from the tiles you can talk from. From anywhere else (you
@ came back, and RIPTIDE stands to the side) you just reach out.
HoennSeek_EventScript_TempleWalkUp:
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_eq VAR_0x8009, 3, HoennSeek_EventScript_TempleWalkFromSide
	goto_if_eq VAR_0x8009, 6, HoennSeek_EventScript_TempleWalkFromBelow
	goto_if_ne VAR_0x8009, 5, Common_EventScript_NopReturn
	goto_if_eq VAR_0x8008, 8, HoennSeek_EventScript_TempleWalkOne
	goto_if_eq VAR_0x8008, 7, HoennSeek_EventScript_TempleWalkFromLeft
	goto_if_eq VAR_0x8008, 9, HoennSeek_EventScript_TempleWalkFromRight
	return
HoennSeek_EventScript_TempleWalkFromBelow:
	goto_if_ne VAR_0x8008, 8, Common_EventScript_NopReturn
	applymovement LOCALID_PLAYER, HoennSeek_Movement_TempleUpTwo
	waitmovement 0
	return
HoennSeek_EventScript_TempleWalkOne:
	applymovement LOCALID_PLAYER, HoennSeek_Movement_TempleUpOne
	waitmovement 0
	return
HoennSeek_EventScript_TempleWalkFromLeft:
	applymovement LOCALID_PLAYER, HoennSeek_Movement_TempleRightUp
	waitmovement 0
	return
HoennSeek_EventScript_TempleWalkFromRight:
	applymovement LOCALID_PLAYER, HoennSeek_Movement_TempleLeftUp
	waitmovement 0
	return
HoennSeek_EventScript_TempleWalkFromSide:
	return @ beside the crown already

HoennSeek_Movement_TempleRiptideLeft:
	walk_slow_left
	face_right
	step_end
HoennSeek_Movement_TempleRiptideRight:
	walk_slow_right
	face_left
	step_end
HoennSeek_Movement_TempleUpTwo:
	walk_up
HoennSeek_Movement_TempleUpOne:
	walk_up
	step_end
HoennSeek_Movement_TempleRightUp:
	walk_right
	walk_up
	step_end
HoennSeek_Movement_TempleLeftUp:
	walk_left
	walk_up
	step_end

HoennSeek_Text_TempleThereItIs:
	.string "There it is. Every wave there is,\n"
	.string "and it'd fit in my bag.\p"
	.string "…$"

HoennSeek_Text_TempleFunnyShape:
	.string "It's a funny shape, though.\n"
	.string "Look at the inside. It isn't\l"
	.string "made for a head.$"

HoennSeek_Text_TempleCradle:
	.string "It's a cradle. All those stories,\n"
	.string "and it's a cradle.\p"
	.string "ARCHIE and I nearly drowned the\n"
	.string "world for less than this.\p"
	.string "And it's just somebody who isn't\n"
	.string "born yet.$"

HoennSeek_Text_TempleBreath:
	.string "This place has been holding its\n"
	.string "breath for a long time.\p"
	.string "I'd say it's waiting for someone\n"
	.string "to take over.$"

HoennSeek_Text_TempleGoOn:
	.string "Not me. It went bright when you\n"
	.string "came in.\p"
	.string "Go on. Both hands.$"

HoennSeek_Text_TempleNoRoom:
	.string "You'll need a free hand for it.\p"
	.string "I'll stand right here. I won't\n"
	.string "touch a thing. I mean it.$"

HoennSeek_Text_TempleGotEgg:
	.string "{PLAYER} received the EGG!$"

HoennSeek_Text_TempleEgg:
	.string "The EGG is cool and smooth.\p"
	.string "Something inside it is turning,\n"
	.string "slowly, like a tide.$"

HoennSeek_Text_TempleShakingStops:
	.string "The shaking stops. The crown\n"
	.string "closes again.$"

HoennSeek_Text_TempleLeaveCrown:
	.string "Leave the crown. Nobody needs to\n"
	.string "know about the crown.$"

@ ---------------------------------------------------------------- After

@ LILYCOVE's hideout: MANAPHY is only out during its scene.
HoennSeek_EventScript_TempleHideoutOnTransition::
	setflag FLAG_TEMP_1
	end

@ RIPTIDE meets it, once: MANAPHY is in your party.
HoennSeek_EventScript_TemplePrince:
	goto_if_set FLAG_HOENN_TEMPLE_PRINCE_SHOWN, Common_EventScript_NopReturn
	checkspecies SPECIES_MANAPHY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	hidefollower
	getplayerxy VAR_0x8008, VAR_0x8009
	setobjectxyperm LOCALID_HOENN_HIDEOUT_MANAPHY, 14, 10
	call_if_eq VAR_0x8008, 16, HoennSeek_EventScript_TemplePrinceRight
	clearflag FLAG_TEMP_1
	playse SE_BALL_OPEN
	addobject LOCALID_HOENN_HIDEOUT_MANAPHY
	turnobject LOCALID_HOENN_HIDEOUT_MANAPHY, DIR_NORTH
	playmoncry SPECIES_MANAPHY, CRY_MODE_NORMAL
	waitmoncry
	turnobject LOCALID_HOENN_HIDEOUT_RIPTIDE, DIR_SOUTH
	msgbox HoennSeek_Text_TemplePrince, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_HIDEOUT_MANAPHY, HoennSeek_Movement_TempleManaphyHops
	waitmovement 0
	setspeaker HoennSeek_Text_NameRiptide
	msgbox HoennSeek_Text_TempleSaltWater, MSGBOX_DEFAULT
	closemessage
	playse SE_BALL
	removeobject LOCALID_HOENN_HIDEOUT_MANAPHY
	setflag FLAG_HOENN_TEMPLE_PRINCE_SHOWN
	release
	end
HoennSeek_EventScript_TemplePrinceRight:
	setobjectxyperm LOCALID_HOENN_HIDEOUT_MANAPHY, 16, 10
	return

HoennSeek_Movement_TempleManaphyHops:
	jump_in_place_up
	jump_in_place_up
	emote_heart
	delay_16
	delay_16
	step_end

HoennSeek_Text_TemplePrince:
	.string "So that's the prince. You're very\n"
	.string "small, Your Highness.$"

HoennSeek_Text_TempleSaltWater:
	.string "…I'm fine. There's salt water in my\n"
	.string "eye. It's a hazard of the job.$"

@ `call` from ARCHIE in the hideout, once.
HoennSeek_EventScript_TempleArchie::
	goto_if_unset FLAG_HOENN_TEMPLE_GOT_EGG, Common_EventScript_NopReturn
	goto_if_set FLAG_HOENN_TEMPLE_TOLD_ARCHIE, Common_EventScript_NopReturn
	msgbox HoennSeek_Text_TempleArchie, MSGBOX_DEFAULT
	setflag FLAG_HOENN_TEMPLE_TOLD_ARCHIE
	release
	end

HoennSeek_Text_TempleArchie:
	.string "RIPTIDE came back with empty hands\n"
	.string "and the biggest grin\l"
	.string "I've ever seen.\p"
	.string "Best report anyone's given me.$"
