#ifndef GUARD_CONSTANTS_HOENN_EVENTS_2_3_H
#define GUARD_CONSTANTS_HOENN_EVENTS_2_3_H

// Hoenn & Seek 2.3: the Kanto and Hoenn stories' flags and vars (Brock, Dec 11:
// "Kanto and Hoenn feel empty"; the story list is K1-K34 and H1-H76 in
// hoenn-docs/2.3-stories/).
//
// 2.1's and 2.2's blocks are full, so the stories get a range of their own
// (constants/hoenn_layout.h): flags 0x2700-0x2AFF and vars 0x7140-0x717F, in
// SaveBlock3's hoenn23Flags / hoenn23Vars (save version 10 clears them on
// older saves).
//
//   event flags  0x2700 Kanto stories (256) | 0x2800 Hoenn stories (384)
//                0x2980 spare (128) | 0x2A00 journal heard flags, second block (128)
//   daily        0x2A80 (64)      weekly  0x2AC0 (64)
//   vars         0x7140 Kanto (16) | 0x7150 Hoenn (24) | 0x7168 spare (24)
//
// Rules (2.1's, constants/hoenn_events_2_1.h):
// - Names start with FLAG_HOENN_ / VAR_HOENN_ (gen_hoenn_ids.py skips them).
// - Each story takes its flags as BLOCK + n under a "// K12: ..." comment,
//   in the order the stories are built. Never move a flag: numbers are saved.
// - A story's journal steps (data/hoenn/journal.json "progress") read these
//   flags and vars. A "you still need X" step is just a flag the person who
//   told you sets (FLAG_HOENN_<STORY>_TOLD_NEED), so the journal never names a
//   requirement you haven't heard of yet.
// - A night event's daily flag also goes in sNightlyFlags (src/hoenn_flags.c).
// - src/hoenn_flags.c checks at build time that the blocks sit in order.

#include "constants/hoenn_layout.h"

// ---- Event flags ---------------------------------------------------------
#define HOENN_23_KANTO_FLAGS          (HOENN_23_FLAGS_START + 0x000) // 0x2700, 256
#define HOENN_23_KANTO_FLAGS_COUNT    0x100
#define HOENN_23_HOENN_FLAGS          (HOENN_23_FLAGS_START + 0x100) // 0x2800, 384
#define HOENN_23_HOENN_FLAGS_COUNT    0x180
#define HOENN_23_FLAGS_SPARE          (HOENN_23_FLAGS_START + 0x280) // 0x2980, 128
#define HOENN_23_JOURNAL_FLAGS        (HOENN_23_FLAGS_START + 0x300) // 0x2A00, 128 (generated)
#define HOENN_23_JOURNAL_FLAGS_COUNT  0x80

// ---- Daily and weekly flags ---------------------------------------------
#define HOENN_23_KANTO_DAILY          (HOENN_23_DAILY_FLAGS_START + 0x00)  // 24
#define HOENN_23_HOENN_DAILY          (HOENN_23_DAILY_FLAGS_START + 0x18)  // 40
#define HOENN_23_KANTO_WEEKLY         (HOENN_23_WEEKLY_FLAGS_START + 0x00) // 24
#define HOENN_23_HOENN_WEEKLY         (HOENN_23_WEEKLY_FLAGS_START + 0x18) // 40

// ---- Vars ----------------------------------------------------------------
#define HOENN_23_KANTO_VARS           (HOENN_23_VARS_START + 0x00) // 0x7140, 16
#define HOENN_23_HOENN_VARS           (HOENN_23_VARS_START + 0x10) // 0x7150, 24
#define HOENN_23_VARS_SPARE           (HOENN_23_VARS_START + 0x28) // 0x7168, 24

// ==== Kanto stories ======================================================
// (each story line's PR adds its flags here)

// ---- Line 1: CELADON / SAFFRON (src/hoenn_stories.c, data/scripts/hoenn_stories_kanto.inc)

// K17: the EEVEE who won't evolve (CELADON MANSION 2F, ROUTE 7)
#define FLAG_HOENN_HIDE_EEVEE_YOUNGEST_HOME (HOENN_23_KANTO_FLAGS + 0x00) // the youngest and his EEVEE (out on ROUTE 7 in state 1)
#define FLAG_HOENN_HIDE_EEVEE_ROUTE7        (HOENN_23_KANTO_FLAGS + 0x01) // all four brothers' ROUTE 7 scene (only in state 1)
#define FLAG_HOENN_HIDE_EEVEE_MIDDLE_HOME   (HOENN_23_KANTO_FLAGS + 0x02) // the two middle brothers, home once you've won
#define FLAG_HOENN_EEVEE_DONE               (HOENN_23_KANTO_FLAGS + 0x03) // the eldest gave you the EVERSTONE and EVIOLITE
#define VAR_HOENN_STORY_EEVEE               (HOENN_23_KANTO_VARS + 0x00)
#define HOENN_EEVEE_NONE      0
#define HOENN_EEVEE_ON_ROUTE7 1 // the youngest asked you to meet him on ROUTE 7
#define HOENN_EEVEE_WON       2 // you and he beat the middle brothers

// K19: COPYCAT's DITTO (SAFFRON, the COPYCAT's house 2F)
#define FLAG_HOENN_DITTO_TOLD       (HOENN_23_KANTO_FLAGS + 0x04) // you've seen it get the face wrong
#define FLAG_HOENN_DITTO_DONE       (HOENN_23_KANTO_FLAGS + 0x05) // it copied a face right; reward given
#define FLAG_HOENN_DITTO_SAW_FIRST  (HOENN_23_KANTO_FLAGS + 0x06) // +0..+4: faces it has studied (src/hoenn_stories.c)
#define HOENN_DITTO_FACES           5

// K20: the night the town fell asleep (SAFFRON at night)
#define FLAG_HOENN_HYPNO_TOLD       (HOENN_23_KANTO_FLAGS + 0x0B) // you found a sleepwalking child
#define FLAG_HOENN_HYPNO_DONE       (HOENN_23_KANTO_FLAGS + 0x0C) // the father thanked you (TM105)
#define FLAG_HOENN_HYPNO_WOKE_1     (HOENN_23_KANTO_FLAGS + 0x0D) // the three children you've woken
#define FLAG_HOENN_HYPNO_WOKE_2     (HOENN_23_KANTO_FLAGS + 0x0E)
#define FLAG_HOENN_HYPNO_WOKE_3     (HOENN_23_KANTO_FLAGS + 0x0F)
#define FLAG_HOENN_HIDE_HYPNO_FATHER (HOENN_23_KANTO_FLAGS + 0x10) // he and HYPNO (out at night until it's over)
#define FLAG_HOENN_HIDE_HYPNO_KID_1 (HOENN_23_KANTO_FLAGS + 0x11)
#define FLAG_HOENN_HIDE_HYPNO_KID_2 (HOENN_23_KANTO_FLAGS + 0x12)
#define FLAG_HOENN_HIDE_HYPNO_KID_3 (HOENN_23_KANTO_FLAGS + 0x13)

// K22: two schools, one street (SAFFRON, after SABRINA)
#define FLAG_HOENN_SCHOOLS_TOLD          (HOENN_23_KANTO_FLAGS + 0x14) // a student tried to recruit you
#define FLAG_HOENN_SCHOOLS_DONE          (HOENN_23_KANTO_FLAGS + 0x15) // the KARATE KING and SABRINA shook hands
#define FLAG_HOENN_HIDE_SCHOOLS_STREET   (HOENN_23_KANTO_FLAGS + 0x16) // the four students
#define FLAG_HOENN_HIDE_SCHOOLS_MEETING  (HOENN_23_KANTO_FLAGS + 0x17) // the KARATE KING and SABRINA at the DOJO MASTER's house

// ---- Line 2: LAVENDER (src/hoenn_stories.c, data/scripts/hoenn_stories_kanto.inc)

// K8: a home for everyone (FUJI's house on SUNDAYS; the families' homes in CELADON)
#define FLAG_HOENN_FAMILIES_TOLD        (HOENN_23_KANTO_FLAGS + 0x18) // FUJI's granddaughter told you about SUNDAYS
#define FLAG_HOENN_FAMILIES_DONE        (HOENN_23_KANTO_FLAGS + 0x19) // all four families adopted; her POWER BAND and doll given
#define FLAG_HOENN_HIDE_FAMILY_VISIT_1  (HOENN_23_KANTO_FLAGS + 0x1A) // +0..+3: this SUNDAY's family at FUJI's house
#define FLAG_HOENN_HIDE_FAMILY_HOME_1   (HOENN_23_KANTO_FLAGS + 0x1E) // +0..+3: each family at home in CELADON, once they've adopted
#define FLAG_HOENN_HIDE_FAMILY_PET_1    (HOENN_23_KANTO_FLAGS + 0x22) // +0..+11: family n's pick p (n * 3 + p) beside them
#define FLAG_HOENN_WEEKLY_FUJI_FAMILY   (HOENN_23_KANTO_WEEKLY + 0x00) // a family adopted this week
#define VAR_HOENN_STORY_FAMILIES        (HOENN_23_KANTO_VARS + 0x01) // how many families have adopted (0-4)
#define VAR_HOENN_FAMILY_PICKS          (HOENN_23_KANTO_VARS + 0x02) // 2 bits per family: the pick (1-3), 0 = not yet
#define HOENN_FAMILIES       4
#define HOENN_FAMILY_CHOICES 3

// K9: the CUBONE who waited (FUJI's MAROWAK; the SOUL HOUSE; the RADIO TOWER's archive)
#define FLAG_HOENN_HIDE_MAROWAK_HOME    (HOENN_23_KANTO_FLAGS + 0x2E) // FUJI's MAROWAK at home (out at night during the story; gone if it joined you)
#define FLAG_HOENN_HIDE_MAROWAK_DOOR    (HOENN_23_KANTO_FLAGS + 0x2F) // outside FUJI's door at night (state 1)
#define FLAG_HOENN_HIDE_MAROWAK_GRAVE   (HOENN_23_KANTO_FLAGS + 0x30) // at the nameless stone at night (states 2-5)
#define FLAG_HOENN_MAROWAK_JOINED       (HOENN_23_KANTO_FLAGS + 0x31) // you took MAROWAK with you
#define VAR_HOENN_STORY_MAROWAK         (HOENN_23_KANTO_VARS + 0x03)
#define HOENN_MAROWAK_NONE    0
#define HOENN_MAROWAK_ASKED   1 // FUJI asked you to follow it at night
#define HOENN_MAROWAK_FOLLOW  2 // it walked off toward the SOUL HOUSE
#define HOENN_MAROWAK_STONE   3 // you saw it at the stone with no name
#define HOENN_MAROWAK_BOOK    4 // the caretaker said the burial book went to the RADIO TOWER
#define HOENN_MAROWAK_PAGE    5 // you found its mother's page
#define HOENN_MAROWAK_DONE    6 // FUJI told you the rest

// K10: the ghost of the waiting maiden (ROUTE 12's pier at night)
#define FLAG_HOENN_MAIDEN_MET           (HOENN_23_KANTO_FLAGS + 0x32) // she asked you about a sailor's ship
#define FLAG_HOENN_MAIDEN_KEEPER        (HOENN_23_KANTO_FLAGS + 0x33) // the SOUL HOUSE caretaker told her story
#define FLAG_HOENN_MAIDEN_LETTER        (HOENN_23_KANTO_FLAGS + 0x34) // VERMILION's port office gave you the sailor's letter
#define FLAG_HOENN_MAIDEN_DONE          (HOENN_23_KANTO_FLAGS + 0x35) // she read it and faded; rewards given
#define FLAG_HOENN_HIDE_MAIDEN          (HOENN_23_KANTO_FLAGS + 0x36) // she's on the pier at night until it's over

// ---- Line 3: ROCKET's leftovers (data/scripts/hoenn_stories_kanto.inc)

// K1: the unopened safe (VIRIDIAN GYM's wall; after JENNY's KANTO cases and the EARTH BADGE)
#define FLAG_HOENN_SAFE_TOLD            (HOENN_23_KANTO_FLAGS + 0x37) // JENNY asked you to find the code
#define FLAG_HOENN_SAFE_NUM_1           (HOENN_23_KANTO_FLAGS + 0x38) // under the GYM's statue
#define FLAG_HOENN_SAFE_NUM_2           (HOENN_23_KANTO_FLAGS + 0x39) // SILPH CO.'s lost-and-found
#define FLAG_HOENN_SAFE_NUM_3           (HOENN_23_KANTO_FLAGS + 0x3A) // the GAME CORNER's back counter
#define FLAG_HOENN_SAFE_OPEN            (HOENN_23_KANTO_FLAGS + 0x3B) // opened: AMULET COIN, TM115, the letter (K2), the lab page (K5)

// ---- Line 4: routes and side towns (src/hoenn_stories.c, data/scripts/hoenn_stories_kanto.inc)

// K14: lost in DIGLETT'S CAVE (PEWTER's mother; her daughter in the tunnel; VERMILION's POKéMON CENTER)
#define FLAG_HOENN_LOST_TOLD            (HOENN_23_KANTO_FLAGS + 0x3C) // the mother asked you to find her
#define FLAG_HOENN_LOST_FOUND           (HOENN_23_KANTO_FLAGS + 0x3D) // you beat the DUGTRIO; she went on to VERMILION
#define FLAG_HOENN_LOST_DONE            (HOENN_23_KANTO_FLAGS + 0x3E) // she phoned home; TM106 given
#define FLAG_HOENN_HIDE_LOST_CAVE       (HOENN_23_KANTO_FLAGS + 0x3F) // the girl in the tunnel
#define FLAG_HOENN_HIDE_LOST_PC         (HOENN_23_KANTO_FLAGS + 0x40) // the girl in VERMILION's POKéMON CENTER
#define FLAG_HOENN_HIDE_LOST_HOME       (HOENN_23_KANTO_FLAGS + 0x41) // the girl back home in PEWTER

// K13: off the rails (the MAGNET TRAIN stations' ticket-gate computers; once the train runs)
#define FLAG_HOENN_RAILS_TOLD           (HOENN_23_KANTO_FLAGS + 0x42) // SAFFRON station's engineer told you about the stops
#define FLAG_HOENN_RAILS_CHASE_1        (HOENN_23_KANTO_FLAGS + 0x43) // PORYGON jumped from SAFFRON's gate to GOLDENROD's
#define FLAG_HOENN_RAILS_CHASE_2        (HOENN_23_KANTO_FLAGS + 0x44) // ... and back to SAFFRON's
#define FLAG_HOENN_RAILS_DONE           (HOENN_23_KANTO_FLAGS + 0x45) // the line was cut and you battled it

// K15: DIGLETT's last stand (ROUTE 11's crew; a DIGLETT in the tunnel; PEWTER MUSEUM's cave map)
#define FLAG_HOENN_DIGLETT_TOLD         (HOENN_23_KANTO_FLAGS + 0x46) // the foreman told you about the broken machines
#define FLAG_HOENN_DIGLETT_SEEN         (HOENN_23_KANTO_FLAGS + 0x47) // a DIGLETT in the tunnel showed you why
#define FLAG_HOENN_DIGLETT_MAP          (HOENN_23_KANTO_FLAGS + 0x48) // PEWTER MUSEUM lent you the cave map
#define FLAG_HOENN_DIGLETT_DONE         (HOENN_23_KANTO_FLAGS + 0x49) // the foreman rerouted; ROCKY HELMET + SOFT SAND

// K24: the CLEFAIRY's ship (MT. MOON's square, on a dance night)
#define FLAG_HOENN_SHIP_TOLD            (HOENN_23_KANTO_FLAGS + 0x4A) // a CLEFAIRY showed you its pile
#define FLAG_HOENN_SHIP_DONE            (HOENN_23_KANTO_FLAGS + 0x4B) // you gave it a MOON STONE

// K12: the old challenger (GORDON's camp by VICTORY ROAD's side cave on ROUTE 23;
// INDIGO's POKéMON CENTER; his daughter's house on ROUTE 2)
#define FLAG_HOENN_HIDE_GORDON_CAMP     (HOENN_23_KANTO_FLAGS + 0x4C) // GORDON and his TAUROS at the camp
#define FLAG_HOENN_HIDE_GORDON_HOME     (HOENN_23_KANTO_FLAGS + 0x4D) // GORDON, his TAUROS, his granddaughter and hers on ROUTE 2
#define FLAG_HOENN_WEEKLY_GORDON        (HOENN_23_KANTO_WEEKLY + 0x01) // battled GORDON this week
#define VAR_HOENN_STORY_GORDON          (HOENN_23_KANTO_VARS + 0x04)
#define HOENN_GORDON_NONE    0 // not met (he camps there once you have 8 KANTO BADGES)
#define HOENN_GORDON_MET     1 // he asked for SATURDAY battles
#define HOENN_GORDON_WON_1   2
#define HOENN_GORDON_WON_2   3
#define HOENN_GORDON_WON_3   4 // he's gone to try the LEAGUE again
#define HOENN_GORDON_HEARD   5 // INDIGO's CENTER says he reached AGATHA; he's back at camp on SATURDAY
#define HOENN_GORDON_RETIRED 6 // the last battle; he lives on ROUTE 2 now

// K31: the NUGGET BRIDGE reunion (ROUTE 24, SATURDAYS)
#define FLAG_HOENN_HIDE_NUGGET_FIVE     (HOENN_23_KANTO_FLAGS + 0x4E) // the five trainers and the FAN CLUB man (shown on SATURDAYS)
#define FLAG_HOENN_NUGGET_TOLD          (HOENN_23_KANTO_FLAGS + 0x4F) // a bridge trainer or the man told you about the reunion
#define FLAG_HOENN_NUGGET_WON           (HOENN_23_KANTO_FLAGS + 0x50) // you've won the NUGGET at least once
#define FLAG_HOENN_WEEKLY_NUGGET_RESET  (HOENN_23_KANTO_WEEKLY + 0x02) // this SATURDAY's line-up is back (their trainer flags cleared)
#define FLAG_HOENN_WEEKLY_NUGGET_PRIZE  (HOENN_23_KANTO_WEEKLY + 0x03) // this week's NUGGET is given

// K11: a kid from PALLET (ROBIN; PALLET, ROUTE 1, VIRIDIAN, PEWTER, CERULEAN)
// ROBIN is the other gender from the player: VAR_OBJ_GFX_ID_D, set by HoennUpdateStories.
#define FLAG_HOENN_HIDE_ROBIN_PALLET    (HOENN_23_KANTO_FLAGS + 0x51) // ROBIN by OAK's lab (until you say you'll watch)
#define FLAG_HOENN_HIDE_ROBIN_ROUTE1    (HOENN_23_KANTO_FLAGS + 0x52) // ROBIN and the wild PIDGEY in ROUTE 1's grass
#define FLAG_HOENN_HIDE_ROBIN_VIRIDIAN  (HOENN_23_KANTO_FLAGS + 0x53) // ROBIN at VIRIDIAN's south road
#define FLAG_HOENN_HIDE_ROBIN_PEWTER    (HOENN_23_KANTO_FLAGS + 0x54) // ROBIN at PEWTER's GYM door
#define FLAG_HOENN_HIDE_ROBIN_CERULEAN  (HOENN_23_KANTO_FLAGS + 0x55) // ROBIN by CERULEAN's GYM
#define FLAG_HOENN_HIDE_ROBIN_PIDGEOT   (HOENN_23_KANTO_FLAGS + 0x56) // ROBIN and their PIDGEOT back on ROUTE 1, at the end
#define FLAG_HOENN_DAILY_ROBIN          (HOENN_23_KANTO_DAILY + 0x00) // you battled ROBIN in CERULEAN today (the call waits a day)
#define VAR_HOENN_STORY_ROBIN           (HOENN_23_KANTO_VARS + 0x05)
#define HOENN_ROBIN_NONE     0
#define HOENN_ROBIN_MET      1 // ROBIN asked you to watch on ROUTE 1
#define HOENN_ROBIN_CAUGHT   2 // you watched them catch their PIDGEY
#define HOENN_ROBIN_VIRIDIAN 3 // battled in VIRIDIAN (1 Pokémon)
#define HOENN_ROBIN_PEWTER   4 // battled at PEWTER's GYM door (2)
#define HOENN_ROBIN_CERULEAN 5 // battled in CERULEAN (3, a BADGE); POWER ANKLET, their number
#define HOENN_ROBIN_CALLED   6 // they called from INDIGO PLATEAU; they're back on ROUTE 1
#define HOENN_ROBIN_DONE     7 // the RARE CANDY on ROUTE 1
// ROBIN's training (Bryan, Dec 12: keep them weak, team up to train them): after
// CERULEAN they train by the LEAGUE gate on ROUTE 22, once a day, in tag battles
// with you against two LEAGUE hopefuls; three sessions, then the INDIGO call.
#define FLAG_HOENN_HIDE_ROBIN_ROUTE22   (HOENN_23_KANTO_FLAGS + 0x5B) // ROBIN and the two hopefuls in front of the LEAGUE gate
#define FLAG_HOENN_HIDE_ROBIN_LAB       (HOENN_23_KANTO_FLAGS + 0x5C) // ROBIN helping in OAK's lab (MON/WED/FRI days, once it's over)
#define FLAG_HOENN_DAILY_ROBIN_TRAIN    (HOENN_23_KANTO_DAILY + 0x01) // you trained with ROBIN today
#define VAR_HOENN_ROBIN_TRAINED         (HOENN_23_KANTO_VARS + 0x06)  // training sessions won (0-3)
#define HOENN_ROBIN_SESSIONS 3

// K2: a letter never sent (ROUTE 22 at night, after K1's safe; then VIRIDIAN's GYM some nights)
#define FLAG_HOENN_HIDE_SILVER_LETTER   (HOENN_23_KANTO_FLAGS + 0x57) // SILVER on ROUTE 22 (nights, safe open, letter not settled)
#define FLAG_HOENN_HIDE_SILVER_GYM      (HOENN_23_KANTO_FLAGS + 0x58) // SILVER outside VIRIDIAN's GYM afterwards (MON/WED/FRI nights)
#define FLAG_HOENN_LETTER_GIVEN         (HOENN_23_KANTO_FLAGS + 0x59) // you gave him the letter (unset + DONE: you tore it up)
#define FLAG_HOENN_LETTER_DONE          (HOENN_23_KANTO_FLAGS + 0x5A) // the letter is settled; 2 STAR PIECES

// K32: the WARDEN's teeth (FUCHSIA's SAFARI gate, the KANGASKHAN mother in the BRUSH area)
#define FLAG_HOENN_TEETH_TOLD           (HOENN_23_KANTO_FLAGS + 0x94) // the WARDEN lost his teeth
#define FLAG_HOENN_TEETH_FOUND          (HOENN_23_KANTO_FLAGS + 0x95) // the KANGASKHAN mother had them in her pouch
#define FLAG_HOENN_TEETH_DONE           (HOENN_23_KANTO_FLAGS + 0x5D) // given back: POWER BRACER

// K18: the legend of DRATINI (after K32; the SAFARI BEACH's cove at night)
#define FLAG_HOENN_HIDE_DRATINI_POACHER (HOENN_23_KANTO_FLAGS + 0x5E) // the poacher at the cove (only during the stake-out)
#define FLAG_HOENN_HIDE_DRATINI_FAMILY  (HOENN_23_KANTO_FLAGS + 0x5F) // the DRATINI and DRAGONAIR (the scene's end; then nights)
#define VAR_HOENN_STORY_DRATINI         (HOENN_23_VARS_SPARE + 0x00) // Kanto block full (moved off ROBIN_TRAINED in the Dec 12 merge)
#define HOENN_DRATINI_NONE     0
#define HOENN_DRATINI_TOLD     1 // the WARDEN told you about the net in the cove
#define HOENN_DRATINI_STAKEOUT 2 // he let you in after closing (the cove scene plays on arrival)
#define HOENN_DRATINI_DONE     3 // the poacher's gone; DRAGON SCALE, TM100

// K23: the voice from the sea (BILL's GRANDPA, ROUTE 25's cape at night)
#define FLAG_HOENN_HIDE_SEA_DRAGONITE   (HOENN_23_KANTO_FLAGS + 0x60) // the DRAGONITE off the cape (the third night, then nights)
#define FLAG_HOENN_DAILY_DRAGONITE      (HOENN_23_KANTO_DAILY + 0x03) // listened at the cape tonight (one night a step)
#define VAR_HOENN_STORY_DRAGONITE       (HOENN_23_KANTO_VARS + 0x07)
#define HOENN_DRAGONITE_NONE     0
#define HOENN_DRAGONITE_TOLD     1 // GRANDPA plays BILL's recording out to sea at night
#define HOENN_DRAGONITE_NIGHT_1  2 // a cry answered
#define HOENN_DRAGONITE_NIGHT_2  3 // a shape in the waves
#define HOENN_DRAGONITE_SURFACED 4 // the third night: a DRAGONITE surfaced
#define HOENN_DRAGONITE_DONE     5 // told GRANDPA: RED CARD

// K33: the ROUTE 3 rockslide (MT. MOON's road north; GYM LEADER BROCK's little brothers)
#define FLAG_HOENN_HIDE_ROCKSLIDE       (HOENN_23_KANTO_FLAGS + 0x61) // the two boulders, the brothers and their GEODUDE
#define FLAG_HOENN_ROCKSLIDE_DONE       (HOENN_23_KANTO_FLAGS + 0x62) // cleared: HARD STONE, WEAKNESS POLICY

// K25: JYNX's long way home (SEAFOAM on ROUTE 20's fog day -> FUCHSIA's ROUTE 19 gate)
#define FLAG_HOENN_JYNX_FOLLOWING       (HOENN_23_KANTO_FLAGS + 0x63) // the JYNX walks behind you (in place of your lead's follower)
#define FLAG_HOENN_HIDE_JYNX_SEAFOAM    (HOENN_23_KANTO_FLAGS + 0x64) // the stranded JYNX in SEAFOAM 1F (the fog day)
#define FLAG_HOENN_HIDE_JYNX_SAILOR     (HOENN_23_KANTO_FLAGS + 0x65) // the VERMILION sailor in the ROUTE 19 gate (while she follows)
#define FLAG_HOENN_JYNX_DONE            (HOENN_23_KANTO_FLAGS + 0x66) // she sailed north: RAZOR CLAW, TM117

// K6: the hidden students (JANINE's five ninja students around FUCHSIA and ROUTE 15)
#define FLAG_HOENN_NINJA_TOLD           (HOENN_23_KANTO_FLAGS + 0x67) // JANINE dared you to find them (her ROUTE 15 weekend spot)
#define FLAG_HOENN_NINJA_DONE           (HOENN_23_KANTO_FLAGS + 0x68) // found all five the first time: TM107
#define FLAG_HOENN_HIDE_NINJA_1         (HOENN_23_KANTO_FLAGS + 0x69) // the statue in FUCHSIA's garden
#define FLAG_HOENN_HIDE_NINJA_2         (HOENN_23_KANTO_FLAGS + 0x6A) // the fisherman at the garden's pond
#define FLAG_HOENN_HIDE_NINJA_3         (HOENN_23_KANTO_FLAGS + 0x6B) // the cardboard box with feet (ROUTE 15 west)
#define FLAG_HOENN_HIDE_NINJA_4         (HOENN_23_KANTO_FLAGS + 0x6C) // the tree on the wrong tile (ROUTE 15 middle)
#define FLAG_HOENN_HIDE_NINJA_5         (HOENN_23_KANTO_FLAGS + 0x6D) // the boulder that blinks (ROUTE 15 east)
#define FLAG_HOENN_WEEKLY_NINJA_RESET   (HOENN_23_KANTO_WEEKLY + 0x04) // this week's students are back in hiding (count and trainer flags cleared)
#define FLAG_HOENN_WEEKLY_NINJA_PRIZE   (HOENN_23_KANTO_WEEKLY + 0x05) // this week's prize from JANINE is given
#define VAR_HOENN_STORY_NINJA           (HOENN_23_KANTO_VARS + 0x08) // students found this week, 0-5
#define HOENN_NINJA_COUNT        5

// K21: the CYCLING ROAD gang (a time trial from ROUTE 16's gate down ROUTE 17 to ROUTE 18's gate)
#define FLAG_HOENN_HIDE_CYCLE_GANG      (HOENN_23_KANTO_FLAGS + 0x6E) // the gang in both CYCLING ROAD gates (weekends)
#define FLAG_HOENN_CYCLE_ARMED          (HOENN_23_KANTO_FLAGS + 0x6F) // you took the challenge: the clock starts at the ROUTE 16 gate's road side
#define FLAG_HOENN_CYCLE_RUNNING        (HOENN_23_KANTO_FLAGS + 0x70) // the clock is running
#define FLAG_HOENN_CYCLE_DONE           (HOENN_23_KANTO_FLAGS + 0x71) // beat the target, then the leader: POWER WEIGHT
#define FLAG_HOENN_WEEKLY_CYCLE_PRIZE   (HOENN_23_KANTO_WEEKLY + 0x06) // beat this week's target time
#define VAR_HOENN_CYCLE_START           (HOENN_23_KANTO_VARS + 0x09) // play time at the start, in seconds (mod 32768)
#define VAR_HOENN_CYCLE_START_VB        (HOENN_23_KANTO_VARS + 0x0A) // ...and its frame (0-59)
#define VAR_HOENN_CYCLE_BEST            (HOENN_23_KANTO_VARS + 0x0B) // best time in tenths of a second (0 = none)
#define HOENN_CYCLE_FIRST_TARGET 600 // tenths: one minute
#define HOENN_CYCLE_GATE_NONE    0
#define HOENN_CYCLE_GATE_START   1 // Gate_CeladonCity_Route16_hns
#define HOENN_CYCLE_GATE_FINISH  2 // Gate_FuchsiaCity_Route18_hns

// K16: the song of JIGGLYPUFF (a sulking singer visits one Kanto town a day, by weekday from SUNDAY)
#define FLAG_HOENN_HIDE_PUFF_VIRIDIAN  (HOENN_23_KANTO_FLAGS + 0x72) // the JIGGLYPUFF in VIRIDIAN (its day)
#define FLAG_HOENN_HIDE_PUFF_PEWTER    (HOENN_23_KANTO_FLAGS + 0x73) // the JIGGLYPUFF in PEWTER (its day)
#define FLAG_HOENN_HIDE_PUFF_CERULEAN  (HOENN_23_KANTO_FLAGS + 0x74) // the JIGGLYPUFF in CERULEAN (its day)
#define FLAG_HOENN_HIDE_PUFF_VERMILION (HOENN_23_KANTO_FLAGS + 0x75) // the JIGGLYPUFF in VERMILION (its day)
#define FLAG_HOENN_HIDE_PUFF_LAVENDER  (HOENN_23_KANTO_FLAGS + 0x76) // the JIGGLYPUFF in LAVENDER (its day)
#define FLAG_HOENN_HIDE_PUFF_CELADON   (HOENN_23_KANTO_FLAGS + 0x77) // the JIGGLYPUFF in CELADON (its day)
#define FLAG_HOENN_HIDE_PUFF_FUCHSIA   (HOENN_23_KANTO_FLAGS + 0x78) // the JIGGLYPUFF in FUCHSIA (its day)
#define FLAG_HOENN_PUFF_HEARD         (HOENN_23_KANTO_FLAGS + 0x79) // heard its song (the journal's heard flag)
#define FLAG_HOENN_PUFF_DONE          (HOENN_23_KANTO_FLAGS + 0x7A) // someone stayed awake for the whole song: it joined, TM108
#define FLAG_HOENN_DAILY_PUFF_SANG    (HOENN_23_KANTO_DAILY + 0x02) // it sang you to sleep today and moved on

// K3: BLAINE's lost quiz (five riddles around CINNABAR, ROUTE 20, SEAFOAM and ROUTE 21)
#define VAR_HOENN_STORY_QUIZ            (HOENN_23_KANTO_VARS + 0x0C)
#define HOENN_QUIZ_NONE      0
#define HOENN_QUIZ_RIDDLE_1  1 // BLAINE's first riddle: the crater (CINNABAR)
#define HOENN_QUIZ_RIDDLE_2  2 // scroll 1 found: the islet's east side (ROUTE 20)
#define HOENN_QUIZ_RIDDLE_3  3 // scroll 2 found: where the ice meets the sea (SEAFOAM 1F)
#define HOENN_QUIZ_RIDDLE_4  4 // scroll 3 found: the grass on the water (ROUTE 21)
#define HOENN_QUIZ_RIDDLE_5  5 // scroll 4 found: no place: ask CINNABAR's NURSE
#define HOENN_QUIZ_BOOK      6 // the NURSE gave back the book
#define HOENN_QUIZ_DONE      7 // BLAINE: MAGMARIZER (and he sells them on weekends)

// K4: bricks for CINNABAR (the foreman's four jobs; the island changes after each,
// tiles swapped on load by HoennCinnabarStages, src/hoenn_stories.c)
#define FLAG_HOENN_HIDE_FOREMAN         (HOENN_23_KANTO_FLAGS + 0x7B) // the foreman on CINNABAR's beach (once K3 is done)
#define FLAG_HOENN_HIDE_SQUATTER        (HOENN_23_KANTO_FLAGS + 0x7C) // the WEEZING nesting where the MART goes (job 4)
#define FLAG_HOENN_HIDE_BRICKS_BLAINE   (HOENN_23_KANTO_FLAGS + 0x7D) // BLAINE at the stairwell (shown in the last scene)
#define FLAG_HOENN_HIDE_BOAT_CINNABAR   (HOENN_23_KANTO_FLAGS + 0x7E) // the boatman at CINNABAR's new pier
#define FLAG_HOENN_HIDE_BOAT_VERMILION  (HOENN_23_KANTO_FLAGS + 0x7F) // the boatman on VERMILION's harbor
#define VAR_HOENN_STORY_BRICKS          (HOENN_23_KANTO_VARS + 0x0D)
#define HOENN_BRICKS_NONE     0
#define HOENN_BRICKS_CREW     1 // job 1: beat the VERMILION dockers' boss
#define HOENN_BRICKS_TIMBER   2 // job 2: the crew camps on the beach; fetch the timber order (CELADON DEPT. STORE)
#define HOENN_BRICKS_SLIP     3 // the order's slip: take it to the dockers' boss
#define HOENN_BRICKS_STONE    4 // the pier is built (the boat runs); job 3: 5 HARD STONES
#define HOENN_BRICKS_SQUATTER 5 // a house goes up; job 4: move the WEEZING on
#define HOENN_BRICKS_DIG      6 // the WEEZING's gone; the foreman's crew digs the MART's foundation
#define HOENN_BRICKS_DONE     7 // the MART is open; the crew found stairs; BLAINE knows (PROTECTOR)

// K5 Under the MANSION: the stairs the crew found in CINNABAR's crater go down to
// ROCKET's old lab (CinnabarIsland_Lab_hoenn), where an armored MEWTWO is kept.
// BLAINE guards the stairs until you're KANTO's champion. The lab's terminal holds
// FUJI's first journal page (moved there from the crater), and CERULEAN CAVE's
// MEWTWO waits only once the armor is broken (src/hoenn_lane_b.c).
#define FLAG_HOENN_HIDE_LAB_BLAINE      (HOENN_23_KANTO_FLAGS + 0x80) // BLAINE at the top of the stairs
#define FLAG_HOENN_HIDE_ARMORED_MEWTWO  (HOENN_23_KANTO_FLAGS + 0x81) // the lab's MEWTWO object
#define FLAG_HOENN_ARMOR_BROKEN         (HOENN_23_KANTO_FLAGS + 0x82) // MEWTWO's armor broke; it teleported away
#define FLAG_HOENN_LAB_TERMINAL         (HOENN_23_KANTO_FLAGS + 0x83) // the terminal's story was read
#define FLAG_HOENN_HIDE_LAB_ARIANA      (HOENN_23_KANTO_FLAGS + 0x84) // ARIANA at the lab's gate (gone once beaten)
#define VAR_HOENN_STORY_LAB             (HOENN_23_KANTO_VARS + 0x0E)
#define HOENN_LAB_NONE      0
#define HOENN_LAB_WAIT      1 // BLAINE: not until you're KANTO's champion
#define HOENN_LAB_OPEN      2 // BLAINE stepped aside; go down
#define HOENN_LAB_ADMIN     3 // ARIANA beaten; MEWTWO's pod is cracking
#define HOENN_LAB_DONE      4 // the armor broke and MEWTWO teleported away
#define HOENN_ARMORED_MEWTWO_MIN_LEVEL 70

// K34 ERIKA's garden: after JENNY's CELADON case (VAR_HOENN_JENNY_KANTO past BACK_ROOM),
// ERIKA stands in the hedged lot east of CELADON and wants it as a community garden:
// 10 names on her petition (CELADON and SAFFRON NPCs, HoennGardenSign) and 3 seeds
// (the CELADON florist, the SAFARI's WARDEN, CERULEAN's granny). Then the lot gets soil
// and flowers (HoennCeladonGarden on load) and 4 berry trees (berry tree slots HnS
// plants on a new game but never places).
#define FLAG_HOENN_GARDEN_SIGN_1        (HOENN_23_KANTO_FLAGS + 0x85) // +0..+9: who signed
#define FLAG_HOENN_GARDEN_SEED_1        (HOENN_23_KANTO_FLAGS + 0x8F) // +0..+2: the seeds
#define FLAG_HOENN_HIDE_GARDEN_ERIKA    (HOENN_23_KANTO_FLAGS + 0x92) // ERIKA in the lot
#define FLAG_HOENN_HIDE_GARDEN_TREES    (HOENN_23_KANTO_FLAGS + 0x93) // the garden's 4 berry trees
#define VAR_HOENN_STORY_GARDEN          (HOENN_23_KANTO_VARS + 0x0F)
#define HOENN_GARDEN_NONE    0
#define HOENN_GARDEN_ASKED   1 // collecting names and seeds
#define HOENN_GARDEN_DONE    2 // the garden is planted
#define HOENN_GARDEN_SIGNS   10
#define HOENN_GARDEN_SEEDS   3
#define HOENN_GARDEN_SEED_FLORIST 0
#define HOENN_GARDEN_SEED_SAFARI  1
#define HOENN_GARDEN_SEED_GRANNY  2
#define HOENN_GARDEN_JENNY_DONE   12 // VAR_HOENN_JENNY_KANTO once BACK_ROOM (KANTO's 3rd case) is solved

// ==== Hoenn stories ======================================================
// (each story line's PR adds its flags here)

#endif // GUARD_CONSTANTS_HOENN_EVENTS_2_3_H
