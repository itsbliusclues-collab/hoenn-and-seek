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
// ROBIN looks the same whoever you play as (OBJ_EVENT_GFX_ROBIN).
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

// K5 Under the MANSION (one MEWTWO, Bryan Dec 12): the stairs the crew found in
// CINNABAR's crater go down to ROCKET's old lab (CinnabarIsland_Lab_hoenn), where
// ROCKET has kept MEWTWO in armor since the night the MANSION burned (PROJECT: M).
// BLAINE guards the stairs until you're KANTO's champion and have the PROJECT: M
// page from GIOVANNI's safe (K1). ROCKET's chief scientist KESSLER wakes MEWTWO
// against you; its armor breaks, it teleports away, JENNY arrests him. Then the
// cameo over the crater, and CERULEAN CAVE (src/hoenn_lane_b.c). The MEWTWO you
// catch there doesn't obey until it trusts you (MR. FUJI, then CINNABAR at night).
#define FLAG_HOENN_HIDE_LAB_BLAINE      (HOENN_23_KANTO_FLAGS + 0x80) // BLAINE at the top of the stairs
#define FLAG_HOENN_HIDE_ARMORED_MEWTWO  (HOENN_23_KANTO_FLAGS + 0x81) // the lab's MEWTWO object
#define FLAG_HOENN_ARMOR_BROKEN         (HOENN_23_KANTO_FLAGS + 0x82) // MEWTWO's armor broke; it teleported away
#define FLAG_HOENN_LAB_TERMINAL         (HOENN_23_KANTO_FLAGS + 0x83) // the terminal's story was read
#define FLAG_HOENN_HIDE_LAB_CHIEF       (HOENN_23_KANTO_FLAGS + 0x84) // KESSLER by the pod (gone once JENNY takes him)
#define FLAG_HOENN_HIDE_LAB_JENNY       (HOENN_23_KANTO_FLAGS + 0x96) // JENNY in the lab (only during the arrest)
#define FLAG_HOENN_MEWTWO_FREED_SEEN    (HOENN_23_KANTO_FLAGS + 0x97) // the cameo over the crater after the lab
#define FLAG_HOENN_MEWTWO_FUJI          (HOENN_23_KANTO_FLAGS + 0x98) // FUJI met your MEWTWO: take it home
#define FLAG_HOENN_MEWTWO_TRUSTS        (HOENN_23_KANTO_FLAGS + 0x99) // MEWTWO chose you on CINNABAR: it obeys
#define FLAG_HOENN_HIDE_LAB_MEWTWO_FREE (HOENN_23_KANTO_FLAGS + 0x9A) // MEWTWO out of its armor (only during the scene)
#define VAR_HOENN_STORY_LAB             (HOENN_23_KANTO_VARS + 0x0E)
#define HOENN_LAB_NONE      0
#define HOENN_LAB_WAIT      1 // BLAINE: not until you're KANTO's champion (and have the page)
#define HOENN_LAB_OPEN      2 // BLAINE stepped aside; go down
#define HOENN_LAB_ADMIN     3 // KESSLER beaten; MEWTWO is awake in its cracked pod
#define HOENN_LAB_DONE      4 // the armor broke, MEWTWO teleported away, JENNY took KESSLER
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

// K7: KOGA's study (FUCHSIA's house by the pond: a hidden stair behind the
// cabinet, a study upstairs, a KOFFING's trail through the SAFARI)
#define FLAG_HOENN_HIDE_STUDY_JANINE    (HOENN_23_KANTO_FLAGS + 0x9B) // JANINE in the study (only with the whole scroll)
#define FLAG_HOENN_HIDE_KOFFING_BEACH   (HOENN_23_KANTO_FLAGS + 0x9C) // the KOFFING on the trail, one per area
#define FLAG_HOENN_HIDE_KOFFING_MOUNTAIN (HOENN_23_KANTO_FLAGS + 0x9D)
#define FLAG_HOENN_HIDE_KOFFING_CAVE    (HOENN_23_KANTO_FLAGS + 0x9E)
#define FLAG_HOENN_HIDE_KOFFING_LAIR    (HOENN_23_KANTO_FLAGS + 0x9F) // ... and where it turns on you (CAVE, by the tunnel)
#define FLAG_HOENN_STUDY_CASE_SEEN      (HOENN_23_KANTO_FLAGS + 0xA0) // you've looked in the empty scroll case
#define FLAG_HOENN_STUDY_WALL_OPEN      (HOENN_23_KANTO_FLAGS + 0xA1) // the painting's switch moved the false wall
#define FLAG_HOENN_KOFFING_SCARE_BEACH  (HOENN_23_KANTO_FLAGS + 0xA2) // the BEACH's two EXEGGCUTE keep off while the KOFFING is out (screen budget)
#define VAR_HOENN_STORY_STUDY           (HOENN_23_VARS_SPARE + 0x01) // Kanto block full
#define HOENN_STUDY_NONE      0
#define HOENN_STUDY_TOLD      1 // JANINE: someone's been in Father's study
#define HOENN_STUDY_OPEN      2 // the cabinet slid aside: the stairs up
#define HOENN_STUDY_TRAIL     3 // the false wall is open: the KOFFING's haze leads into the SAFARI (BEACH)
#define HOENN_STUDY_BEACH     4 // piece 1; the KOFFING went on to the MOUNTAIN
#define HOENN_STUDY_MOUNTAIN  5 // piece 2; into the CAVE
#define HOENN_STUDY_CAVE      6 // piece 3; it waits by the tunnel
#define HOENN_STUDY_SCROLL    7 // piece 4: the whole scroll; KOGA's tunnel is open, JANINE waits in the study
#define HOENN_STUDY_DONE      8 // RAZOR FANG
#define HOENN_STUDY_PIECES    4

// K28: the blackout bet (LT. SURGE and WATTSON; starts once WATTSON's lights are back,
// FLAG_HOENN_LIGHTS_DONE from the Hoenn thread's H39). Kanto var block full: a spare var.
#define FLAG_HOENN_BET_DONE             (HOENN_23_KANTO_FLAGS + 0xA3) // both "lost": ELECTIRIZER (Hoenn's H23 reads this for WATTSON's battery)
#define VAR_HOENN_STORY_BET             (HOENN_23_VARS_SPARE + 0x02)
#define HOENN_BET_TOLD        1 // SURGE: go look at WATTSON's generator
#define HOENN_BET_SPIED       2 // NEW MAUVILLE's generator runs on a cracked coil
#define HOENN_BET_WATTSON     3 // WATTSON: go look at SURGE's
#define HOENN_BET_PLANT       4 // the POWER PLANT's generator has a worn belt
#define HOENN_BET_COIL        5 // SURGE, quietly: fit this coil at NEW MAUVILLE
#define HOENN_BET_FIXED_NM    6 // coil fitted
#define HOENN_BET_BELT        7 // WATTSON, quietly: fit this belt at the POWER PLANT
#define HOENN_BET_FIXED_PP    8 // belt fitted; SURGE's finale next
#define HOENN_BET_DONE        9

// K26: BILL & LANETTE's link (Kanto end: BILL in GOLDENROD; Hoenn end: FLAG_HOENN_LINK_*).
#define FLAG_HOENN_LINK_THANKS          (HOENN_23_KANTO_FLAGS + 0xA4) // BILL thanked you: the LINKED wallpaper

// K27: the fan club feud (Kanto end: VERMILION's chairman; VAR_HOENN_FEUD is shared).
#define FLAG_HOENN_HIDE_FEUD_PORT       (HOENN_23_KANTO_FLAGS + 0xA5) // both chairmen on VERMILION's port (only while SPEECHLESS)
#define FLAG_HOENN_HIDE_FEUD_CLUB       (HOENN_23_KANTO_FLAGS + 0xA6) // VERMILION's chairman is out at the port

// K29: COZMO in MT. MOON (Kanto end; FLAG_HOENN_COZMO_TRIP/HOME are the Hoenn hand-offs).
#define FLAG_HOENN_COZMO_FOUND          (HOENN_23_KANTO_FLAGS + 0xA7) // you found him lost in MT. MOON's cave
#define FLAG_HOENN_HIDE_COZMO_CAVE      (HOENN_23_KANTO_FLAGS + 0xA8) // COZMO lost in the cave (TRIP set, not HOME)
#define FLAG_HOENN_HIDE_COZMO_SQUARE    (HOENN_23_KANTO_FLAGS + 0xA9) // COZMO by the CLEFAIRY ring (while LEADING)
#define FLAG_HOENN_COZMO_LEADING        (HOENN_23_KANTO_FLAGS + 0xAA) // you led him out to the square; he waits there for the dance

// K30: BRENDAN & MAY in KANTO (weekends, once BIRCH gave you their numbers).
#define FLAG_HOENN_TAG_MET_MAY          (HOENN_23_KANTO_FLAGS + 0xAB) // MAY told you about RED (her intro, once)
#define FLAG_HOENN_TAG_MAY_WON          (HOENN_23_KANTO_FLAGS + 0xAC) // won the tag battle with MAY at the CERULEAN CAPE (DESTINY KNOT)
#define FLAG_HOENN_TAG_BRENDAN_WON      (HOENN_23_KANTO_FLAGS + 0xAD) // won the tag battle with BRENDAN at SAFFRON's DOJO
#define FLAG_HOENN_HIDE_TAG_CAPE        (HOENN_23_KANTO_FLAGS + 0xAE) // MAY and her two challengers at the cape
#define FLAG_HOENN_HIDE_TAG_DOJO        (HOENN_23_KANTO_FLAGS + 0xAF) // BRENDAN and his two challengers at the DOJO
#define FLAG_HOENN_TAG_KNOT             (HOENN_23_KANTO_FLAGS + 0xB0) // MAY gave you the DESTINY KNOT (she leaves the cape)
#define FLAG_HOENN_TAG_MET_BRENDAN      (HOENN_23_KANTO_FLAGS + 0xB1) // BRENDAN told you about his dad and NORMAN (his intro, once)
#define HOENN_BET_WATTSON_SAID 10 // WATTSON said his part once; his own talk (rematch) comes back

// ==== Hoenn stories ======================================================
// (each story line's PR adds its flags here; src/hoenn_stories_hoenn.c,
// data/scripts/hoenn_stories_hoenn.inc. The Kanto thread and the Hoenn thread
// split the spares: flags 0x2980-0x29BF Kanto, 0x29C0-0x29FF Hoenn; vars
// 0x7168-0x716F Kanto, 0x7170-0x717F Hoenn.)
#define HOENN_23_HOENN_FLAGS_SPARE    (HOENN_23_FLAGS_SPARE + 0x40) // 0x29C0, 64
// (Dec 19: the Hoenn stories never used it, so it is the Johto errands' block, with
// HOENN_23_HOENN_DAILY/WEEKLY + 0x20..0x27: gen_hoenn_errands.py's FLAG_RANGES.)

// Dec 23: the rest of the NUZLOCKE areas (HOENN_NUZLOCKE_AREAS_1 in hoenn_events_2_2.h), below
// the errands' part of the Hoenn block.
#define HOENN_NUZLOCKE_AREAS_2       (HOENN_23_HOENN_FLAGS + 0x100) // 0x2900-0x291F
#define HOENN_NUZLOCKE_AREAS_2_COUNT 32

// ==== Shared 2.3 flags (HOENN_23_FLAGS_SPARE + 0x00..0x3F) ===============
// SILVER at VERMILION's port (Dec 13, Bryan: a rival scene near the start of
// KANTO): data/scripts/hoenn_silver_port.inc.
#define FLAG_HOENN_HIDE_PORT_SILVER     (HOENN_23_FLAGS_SPARE + 0x00) // his object on the pier (set on every load unless the scene is due)
#define FLAG_HOENN_SILVER_PORT_MET      (HOENN_23_FLAGS_SPARE + 0x01) // the scene played (MT. MOON's opening line follows it)
#define HOENN_23_HOENN_VARS_SPARE     (HOENN_23_VARS_SPARE + 0x08)  // 0x7170, 16
// (its last five, +0x0B..+0x0F, are the Vs. Seeker's: VAR_HOENN_VS_SEEKER_BEATEN_0)

// ---- Line H-1: LITTLEROOT and PETALBURG WOODS

// H24: BIRCH's lost pages (BIRCH's lab; six pages on ROUTES 101-103)
#define FLAG_HOENN_PAGES_TOLD           (HOENN_23_HOENN_FLAGS + 0x00) // BIRCH asked you to find them
#define FLAG_HOENN_PAGE_1               (HOENN_23_HOENN_FLAGS + 0x01) // +0..+5: the pages you've picked up (in the journal's order)
#define FLAG_HOENN_PAGES_DONE           (HOENN_23_HOENN_FLAGS + 0x07) // all six back: MACHO BRACE
#define HOENN_PAGES_COUNT               6

// H25: the twins' race (ROUTE 103's beach, mornings)
#define FLAG_HOENN_HIDE_TWINS_RACE      (HOENN_23_HOENN_FLAGS + 0x08) // the twins and their WINGULL (mornings, until the double)
#define FLAG_HOENN_TWINS_JUDGED_1       (HOENN_23_HOENN_FLAGS + 0x09) // judged a first race
#define FLAG_HOENN_TWINS_JUDGED_2       (HOENN_23_HOENN_FLAGS + 0x0A) // judged a second race
#define FLAG_HOENN_TWINS_DONE           (HOENN_23_HOENN_FLAGS + 0x0B) // the third morning: they raced you (a double): SOFT SAND
#define FLAG_HOENN_DAILY_TWINS          (HOENN_23_HOENN_DAILY + 0x00) // judged a race this morning

// H26: MAY's mother's recipe (MAY's house in LITTLEROOT)
#define FLAG_HOENN_RECIPE_TOLD          (HOENN_23_HOENN_FLAGS + 0x0C) // she asked for PECHA, CHERI and LEPPA BERRIES
#define FLAG_HOENN_RECIPE_DONE          (HOENN_23_HOENN_FLAGS + 0x0D) // you brought them: POKéBLOCKS

// H28: the DEVON researcher, lost again (PETALBURG WOODS, after you've met him once)
#define FLAG_HOENN_HIDE_RESEARCHER      (HOENN_23_HOENN_FLAGS + 0x0E) // he's lost in the woods' east side
#define FLAG_HOENN_RESEARCHER_FOLLOWING (HOENN_23_HOENN_FLAGS + 0x0F) // he's walking behind you to the way out
#define FLAG_HOENN_RESEARCHER_DONE      (HOENN_23_HOENN_FLAGS + 0x10) // out at the north gate: QUICK CLAW
#define FLAG_HOENN_HIDE_RESEARCHER_EXIT (HOENN_23_HOENN_FLAGS + 0x11) // him at the north exit, for the thank-you scene

// H29: the SHROOMISH ring (PETALBURG WOODS' east clearing, ROUTE 104's rain days)
#define FLAG_HOENN_HIDE_SHROOMISH_RING  (HOENN_23_HOENN_FLAGS + 0x12) // the four SHROOMISH (rain days, until today's mushroom)
#define FLAG_HOENN_SHROOMISH_FOUND      (HOENN_23_HOENN_FLAGS + 0x13) // you've stood in the ring once
#define FLAG_HOENN_DAILY_SHROOMISH      (HOENN_23_HOENN_DAILY + 0x01) // today's mushroom is picked

// Line H-2 (PETALBURG, RUSTBORO, ROUTE 116 and VERDANTURF)

// H27: the GYM trainer who wanted to breed (RANDALL, NORMAN's GYM; his shop in PETALBURG)
#define FLAG_HOENN_BREEDER_TOLD         (HOENN_23_HOENN_FLAGS + 0x14) // RANDALL asked you to show NORMAN a Pokémon at max friendship
#define FLAG_HOENN_BREEDER_NORMAN_NEED  (HOENN_23_HOENN_FLAGS + 0x15) // NORMAN wasn't convinced by your lead
#define FLAG_HOENN_BREEDER_BLESSED      (HOENN_23_HOENN_FLAGS + 0x16) // NORMAN let him go: he sells the POWER items
#define FLAG_HOENN_HIDE_RANDALL_GYM     (HOENN_23_HOENN_FLAGS + 0x17) // RANDALL in the GYM's speed room (gone once blessed)
#define FLAG_HOENN_HIDE_RANDALL_SHOP    (HOENN_23_HOENN_FLAGS + 0x18) // RANDALL in PETALBURG's house 1 (until blessed)

// H30: the lost DEVON courier (ROUTE 116)
#define FLAG_HOENN_COURIER_TOLD         (HOENN_23_HOENN_FLAGS + 0x19) // he asked you to look for his package
#define FLAG_HOENN_COURIER_PACKAGE      (HOENN_23_HOENN_FLAGS + 0x1A) // you got it back from the ZIGZAGOON in the west grass
#define FLAG_HOENN_COURIER_DONE         (HOENN_23_HOENN_FLAGS + 0x1B) // handed back: 2 STAR PIECES, SCOPE LENS
#define FLAG_HOENN_HIDE_COURIER         (HOENN_23_HOENN_FLAGS + 0x1C) // him (once he's gone back to RUSTBORO)
#define FLAG_HOENN_HIDE_COURIER_BOX     (HOENN_23_HOENN_FLAGS + 0xF9) // the box and the ZIGZAGOON guarding it (out only while he waits for it)

// H31: the class that wouldn't listen (RUSTBORO's TRAINER'S SCHOOL, TUESDAY mornings)
#define FLAG_HOENN_HIDE_CLASS           (HOENN_23_HOENN_FLAGS + 0x1D) // ROXANNE and her student (TUESDAY mornings after her BADGE)
#define FLAG_HOENN_CLASS_TOLD           (HOENN_23_HOENN_FLAGS + 0x1E) // she explained what she wants
#define FLAG_HOENN_CLASS_DONE           (HOENN_23_HOENN_FLAGS + 0x1F) // you won with a Pokémon his chart says loses: EXPERT BELT

// H32: WANDA's tunnel (WANDA's house, RUSTURF TUNNEL)
#define FLAG_HOENN_RING_TOLD            (HOENN_23_HOENN_FLAGS + 0x20) // her boyfriend told you he dropped the ring
#define FLAG_HOENN_RING_FOUND           (HOENN_23_HOENN_FLAGS + 0x21) // under the third rock
#define FLAG_HOENN_RING_DONE            (HOENN_23_HOENN_FLAGS + 0x22) // given back: a slice of wedding cake (RARE CANDY)
#define FLAG_HOENN_HIDE_RING_ROCK_1     (HOENN_23_HOENN_FLAGS + 0x23) // the three rubble rocks (smashed = set, by removeobject)
#define FLAG_HOENN_HIDE_RING_ROCK_2     (HOENN_23_HOENN_FLAGS + 0x24)
#define FLAG_HOENN_HIDE_RING_ROCK_3     (HOENN_23_HOENN_FLAGS + 0x25)
#define FLAG_HOENN_HIDE_RING_WHISMUR    (HOENN_23_HOENN_FLAGS + 0x26) // the WHISMUR napping by the third rock

// Line H-3 (DEWFORD, GRANITE CAVE, ROUTES 108-109 and the SEASHORE HOUSE)

// H33: the cave tour (DEWFORD's tour kid, GRANITE CAVE B1F)
#define FLAG_HOENN_CAVE_TOLD            (HOENN_23_HOENN_FLAGS + 0x27) // the kid's tourist is lost in the dark
#define FLAG_HOENN_CAVE_FOUND           (HOENN_23_HOENN_FLAGS + 0x28) // you lit the way and led them out
#define FLAG_HOENN_CAVE_DONE            (HOENN_23_HOENN_FLAGS + 0x29) // the kid thanked you: EVERSTONE
#define FLAG_HOENN_HIDE_TOURIST         (HOENN_23_HOENN_FLAGS + 0x2A) // the tourist in GRANITE CAVE B1F

// H34: BRAWLY's surf school (his ROUTE 109 weekend spot; the student on ROUTE 108)
#define FLAG_HOENN_SURF_TOLD            (HOENN_23_HOENN_FLAGS + 0x2B) // BRAWLY's student was pulled out to ROUTE 108
#define FLAG_HOENN_SURF_RESCUED         (HOENN_23_HOENN_FLAGS + 0x2C) // you towed the student back
#define FLAG_HOENN_SURF_DONE            (HOENN_23_HOENN_FLAGS + 0x2D) // BRAWLY thanked you: MUSCLE BAND
#define FLAG_HOENN_HIDE_SURF_STUDENT    (HOENN_23_HOENN_FLAGS + 0x2E) // the student (weekends, while BRAWLY's on ROUTE 109)

// H36: the SEASHORE HOUSE recipe (ROUTE 109)
#define FLAG_HOENN_DRINK_TOLD           (HOENN_23_HOENN_FLAGS + 0x2F) // the owner wants ORAN, PECHA and SITRUS BERRIES
#define FLAG_HOENN_DRINK_MADE           (HOENN_23_HOENN_FLAGS + 0x30) // he mixed the drink: his three regulars battle about it
#define FLAG_HOENN_DRINK_DONE           (HOENN_23_HOENN_FLAGS + 0x31) // all three beaten: TM116, then Emerald's SODA POP

// ---- Line H-4: DEWFORD and SLATEPORT

// H35: DEWFORD's trendy phrase (a new one every week; five towns repeat it)
#define FLAG_HOENN_TREND_SET            (HOENN_23_HOENN_FLAGS + 0x32) // you've started a phrase at DEWFORD HALL's door
#define FLAG_HOENN_WEEKLY_TREND_SET     (HOENN_23_HOENN_WEEKLY + 0x00) // you've started this week's phrase
#define VAR_HOENN_TREND_WEEK            (HOENN_23_HOENN_VARS + 0x00) // VAR_HOENN_WEEK_SEEN of the week this phrase belongs to (0 = none yet)
#define VAR_HOENN_TREND_WORD_1          (HOENN_23_HOENN_VARS + 0x01) // this week's phrase, two EASY CHAT words
#define VAR_HOENN_TREND_WORD_2          (HOENN_23_HOENN_VARS + 0x02)

// H37: the name rater's mix-up (SLATEPORT)
#define FLAG_HOENN_NAMES_TOLD           (HOENN_23_HOENN_FLAGS + 0x33) // he mixed up two nickname files
#define FLAG_HOENN_NAMES_SAILOR         (HOENN_23_HOENN_FLAGS + 0x34) // the POKEMON CENTER sailor told you about his WINGULL
#define FLAG_HOENN_NAMES_FAN            (HOENN_23_HOENN_FLAGS + 0x35) // the fan in SLATEPORT's house told you about his ZIGZAGOON
#define FLAG_HOENN_NAMES_DONE           (HOENN_23_HOENN_FLAGS + 0x36) // files put right: RARE CANDY

// H38: A SKITTY in the market (SLATEPORT; the stall's pet, no new object)
#define FLAG_HOENN_SKITTY_TOLD          (HOENN_23_HOENN_FLAGS + 0x37) // the doll stall's yarn keeps vanishing
#define FLAG_HOENN_SKITTY_RAN           (HOENN_23_HOENN_FLAGS + 0x38) // you caught it with the yarn: it ran to the beach under the pier
#define FLAG_HOENN_SKITTY_FOUND         (HOENN_23_HOENN_FLAGS + 0x39) // you found its box: the yarn and a SILK SCARF
#define FLAG_HOENN_SKITTY_DONE          (HOENN_23_HOENN_FLAGS + 0x3A) // told the stall keeper: the SKITTY stays as the stall's pet
#define FLAG_HOENN_HIDE_MARKET_SKITTY   (HOENN_23_HOENN_FLAGS + 0x3B) // cleared on every load (removeobject sets it when it runs)

// ---- Line H-5: MAUVILLE and NEW MAUVILLE

// H39: the lights go out in MAUVILLE (an ELECTRIKE pack in NEW MAUVILLE's generator room)
#define FLAG_HOENN_LIGHTS_TOLD          (HOENN_23_HOENN_FLAGS + 0x3C) // WATTSON laughed about the nightly blackouts
#define FLAG_HOENN_LIGHTS_BEAT          (HOENN_23_HOENN_FLAGS + 0x3D) // the pack's MANECTRIC beaten: the pack moved to ROUTE 118
#define FLAG_HOENN_LIGHTS_DONE          (HOENN_23_HOENN_FLAGS + 0x3E) // told WATTSON: TM119 (Kanto's K28 waits on this)
#define FLAG_HOENN_HIDE_PACK            (HOENN_23_HOENN_FLAGS + 0x3F) // the pack by the generator (told, not yet beaten)
#define FLAG_HOENN_HIDE_PACK_118        (HOENN_23_HOENN_FLAGS + 0x40) // the pack in ROUTE 118's grass (once beaten)

// H40: WATTSON's apprentice (NEW MAUVILLE's chewed wiring)
#define FLAG_HOENN_POWER_TOLD           (HOENN_23_HOENN_FLAGS + 0x41) // the apprentice gave you his wiring note
#define FLAG_HOENN_POWER_PANEL_1        (HOENN_23_HOENN_FLAGS + 0x42) // west office panel (on BLUE)
#define FLAG_HOENN_POWER_PANEL_2        (HOENN_23_HOENN_FLAGS + 0x43) // middle lab panel (on GREEN)
#define FLAG_HOENN_POWER_PANEL_3        (HOENN_23_HOENN_FLAGS + 0x44) // entrance hall panel (on BLUE)
#define FLAG_HOENN_POWER_DONE           (HOENN_23_HOENN_FLAGS + 0x45) // told him: AIR BALLOON + CELL BATTERY
#define FLAG_HOENN_HIDE_APPRENTICE      (HOENN_23_HOENN_FLAGS + 0x46) // he waits at NEW MAUVILLE's entrance once the pack is gone

// H42: the bard's new song (MAUVILLE's old man; a word from each of six towns)
#define FLAG_HOENN_BARD_TOLD            (HOENN_23_HOENN_FLAGS + 0x47) // he wants a word from six towns' signs
#define FLAG_HOENN_BARD_DONE            (HOENN_23_HOENN_FLAGS + 0x48) // he sang it: TM111
#define FLAG_HOENN_BARD_RADIO           (HOENN_23_HOENN_FLAGS + 0x49) // the song played once on HOENN SOUND
#define VAR_HOENN_BARD_WORDS            (HOENN_23_HOENN_VARS + 0x03) // 2 bits a town (0 none, 1-3 the word), towns in HOENN_BARD_TOWN_* order
#define HOENN_BARD_TOWN_COUNT           6 // RUSTBORO, DEWFORD, SLATEPORT, LAVARIDGE, FORTREE, LILYCOVE (their town signs)
#define FLAG_HOENN_HIDE_STORY_BARD      (HOENN_23_HOENN_FLAGS + 0x58) // the visiting bard in MAUVILLE's POKéMON CENTER (hidden when the old man there is the bard himself)

// Hoenn ends of the Kanto stories K26, K27 and K29 (Dec 13; split agreed with the Kanto
// thread). The Kanto thread builds the Kanto ends; a flag marked "set by Kanto" is set by
// its scripts, every other flag here by the Hoenn end. See hoenn-docs/2.3-stories/kanto.md.
// K26, BILL & LANETTE's link:
#define FLAG_HOENN_LINK_DISK            (HOENN_23_HOENN_FLAGS + 0x4A) // set by Kanto: BILL gave you the link disk
#define FLAG_HOENN_LINK_TESTED          (HOENN_23_HOENN_FLAGS + 0x4B) // LANETTE ran the test: a DITTO is stuck halfway (Kanto: BILL's PC half next)
#define FLAG_HOENN_LINK_BILL_HALF       (HOENN_23_HOENN_FLAGS + 0x4C) // set by Kanto: BILL's half of the DITTO is out
#define FLAG_HOENN_LINK_DONE            (HOENN_23_HOENN_FLAGS + 0x4D) // LANETTE's half is out too: the link works (Kanto: wallpaper, BILL's thanks)
#define FLAG_HOENN_LINK_REWARD          (HOENN_23_HOENN_FLAGS + 0x4E) // LANETTE gave the DUBIOUS DISC
// K27, the fan club feud (VAR_HOENN_FEUD = HOENN_FEUD_*):
#define FLAG_HOENN_FEUD_SCARVES         (HOENN_23_HOENN_FLAGS + 0x4F) // after the feud: SLATEPORT's scarves were put back on offer
// K29, COZMO's moon rock:
#define FLAG_HOENN_COZMO_TRIP           (HOENN_23_HOENN_FLAGS + 0x50) // COZMO left for MT. MOON (Kanto: he's lost in MT. MOON)
#define FLAG_HOENN_COZMO_HOME           (HOENN_23_HOENN_FLAGS + 0x51) // set by Kanto: you walked him to the CLEFAIRY square
#define FLAG_HOENN_COZMO_DONE           (HOENN_23_HOENN_FLAGS + 0x52) // back home: display built, COMET SHARD + MOON STONE given
// K29's Kanto end (COZMO lost in MT. MOON, walked to the CLEFAIRY square) isn't
// built yet. Until it is, COZMO stays home (Dec 13 merge): without it he'd leave
// for MT. MOON and never come back. Set TRUE in the part that builds the Kanto end.
#define HOENN_K29_KANTO_BUILT           1 // 1, not TRUE: the .inc files are preprocessed without TRUE defined

#define VAR_HOENN_FEUD                  (HOENN_23_HOENN_VARS + 0x04)
#define VAR_HOENN_FEUD_MON_LO           (HOENN_23_HOENN_VARS + 0x05) // personality of the Pokémon SLATEPORT's chairman saw
#define VAR_HOENN_FEUD_MON_HI           (HOENN_23_HOENN_VARS + 0x06)
#define HOENN_FEUD_NONE                 0 // Kanto: VERMILION's chairman gives his first letter -> 1
#define HOENN_FEUD_LETTER_1             1 // carrying VERMILION's letter; SLATEPORT reads it, answers -> 2
#define HOENN_FEUD_REPLY_1              2 // carrying SLATEPORT's reply; Kanto: VERMILION answers -> 3
#define HOENN_FEUD_LETTER_2             3 // carrying VERMILION's second letter; SLATEPORT wants to see your
                                          // best-groomed Pokémon (lead at max friendship), records it -> 4
#define HOENN_FEUD_SHOWN                4 // Kanto: VERMILION sees your lead (specialvar HoennFeudSameMon) -> 5
#define HOENN_FEUD_SPEECHLESS           5 // Kanto: the meeting on VERMILION's port -> 6
#define HOENN_FEUD_DONE                 6 // SLATEPORT's chairman gives the scarves out again

// H41: RYDEL's record (Emerald's own ROUTE 110 CYCLING ROAD challenge times a run from the north
// gate down; FinishCyclingRoadChallenge hands each run to HoennRydelRunDone)
#define FLAG_HOENN_RYDEL_TOLD           (HOENN_23_HOENN_FLAGS + 0x53) // RYDEL showed you his board (runs count from now)
#define FLAG_HOENN_RYDEL_REC_TIME       (HOENN_23_HOENN_FLAGS + 0x54) // you beat his fastest time
#define FLAG_HOENN_RYDEL_REC_CLEAN      (HOENN_23_HOENN_FLAGS + 0x55) // you beat his clean run (no bumps, faster)
#define FLAG_HOENN_RYDEL_DOLL           (HOENN_23_HOENN_FLAGS + 0x56) // both records: the PONYTA DOLL
#define FLAG_HOENN_RYDEL_SEEN_RUN       (HOENN_23_HOENN_FLAGS + 0x57) // you've brought him at least one run
#define FLAG_HOENN_WEEKLY_RYDEL_PRIZE   (HOENN_23_HOENN_WEEKLY + 0x01) // this week's target prize is taken
#define VAR_HOENN_RYDEL_TIME            (HOENN_23_HOENN_VARS + 0x07) // your last run not yet shown to RYDEL, in tenths of a second (0 = none)
#define VAR_HOENN_RYDEL_HITS            (HOENN_23_HOENN_VARS + 0x08) // and its bumps

// ---- Hoenn line 6 (VERDANTURF, ROUTES 111-112, 117) -----------------------
// H43: the VOLBEAT light show (FRIDAY nights over ROUTE 117's north pond; the
// day-care yard's four Pokémon objects become the dancers, see HoennVolbeatShowPrepare)
#define FLAG_HOENN_VOLBEAT_MET          (HOENN_23_HOENN_FLAGS + 0x59) // you met the VOLBEAT that can't light up
#define FLAG_HOENN_VOLBEAT_FLOWER       (HOENN_23_HOENN_FLAGS + 0x5A) // the PRETTY PETAL dusted a flower with SILVERPOWDER for it
#define FLAG_HOENN_VOLBEAT_DONE         (HOENN_23_HOENN_FLAGS + 0x5B) // its tail lit
#define FLAG_HOENN_VOLBEAT_REWARD       (HOENN_23_HOENN_FLAGS + 0x63) // the PRETTY PETAL gave TM114
#define HOENN_VOLBEAT_ROLE_NONE         0 // specialvar HoennVolbeatShowRole: the yard Pokémon is itself tonight
#define HOENN_VOLBEAT_ROLE_DANCER       1 // a dancer over the pond
#define HOENN_VOLBEAT_ROLE_DIM          2 // the VOLBEAT that can't light up
// H45: the WINSTRATES' anniversary (VICTOR's son writes from KANTO)
#define FLAG_HOENN_WINSTRATE_TOLD       (HOENN_23_HOENN_FLAGS + 0x5C) // VICTOR told you about the letter
#define FLAG_HOENN_WINSTRATE_LETTER     (HOENN_23_HOENN_FLAGS + 0x5D) // VERMILION's port office gave it to you
#define FLAG_HOENN_WINSTRATE_DONE       (HOENN_23_HOENN_FLAGS + 0x5E) // delivered: WIDE LENS, the weekly family match from now on
#define FLAG_HOENN_WEEKLY_WINSTRATES    (HOENN_23_HOENN_WEEKLY + 0x02) // this week's family match is won
// H46: the cable car's day off (ROUTE 112's rain day)
#define FLAG_HOENN_CABLE_LEADING        (HOENN_23_HOENN_FLAGS + 0x5F) // the stranded family follows you down JAGGED PASS
#define FLAG_HOENN_CABLE_DONE           (HOENN_23_HOENN_FLAGS + 0x60) // they're down: LAVA COOKIES
#define FLAG_HOENN_HIDE_CABLE_TOP       (HOENN_23_HOENN_FLAGS + 0x61) // the family in MT. CHIMNEY's station (rain days, until led)
#define FLAG_HOENN_HIDE_CABLE_BOTTOM    (HOENN_23_HOENN_FLAGS + 0x62) // the family in ROUTE 112's station (while you lead them)

// H44, the NUMEL caravan (Hoenn line 7): a NUMEL lagging behind its caravan
// crosses ROUTE 111's desert in the morning; follow it (src/hoenn_lights.c,
// path NUMEL_CARAVAN) to a crevice in the rocks south of the DESERT RUINS and
// ROUTE111_OASIS_HOENN behind it.
#define FLAG_HOENN_HIDE_CARAVAN_NUMEL   (HOENN_23_HOENN_FLAGS + 0x64) // the guide NUMEL (shown mornings until the oasis is found)
#define FLAG_HOENN_OASIS_FOUND          (HOENN_23_HOENN_FLAGS + 0x65) // the crevice is open (ROUTE 111's ON_LOAD draws it)
#define FLAG_HOENN_OASIS_GIFT           (HOENN_23_HOENN_FLAGS + 0x66) // the herd's CAMERUPT gave SOFT SAND and a HEAT ROCK
// The crevice into the oasis: General's desert-ruins doorway (MB_NON_ANIMATED_DOOR).
#define HOENN_METATILE_OASIS_CREVICE    0x0A7

// H47, the glassblower's orders (Hoenn line 8): once a week the ROUTE 113
// glassblower has a flute to deliver; the five customers take turns (the next
// one is VAR_HOENN_GLASS_DONE % 5). He pays 100 ash a delivery and gives a
// GLASS ORNAMENT after the fifth.
#define FLAG_HOENN_WEEKLY_GLASS_ORDER   (HOENN_23_HOENN_WEEKLY + 0x03) // this week's order is taken
#define VAR_HOENN_GLASS_ORDER           (HOENN_23_HOENN_VARS + 0x09)   // 0 none, 1-5 carrying that customer's flute, HOENN_GLASS_DELIVERED
#define VAR_HOENN_GLASS_DONE            (HOENN_23_HOENN_VARS + 0x0A)   // deliveries paid for
#define FLAG_HOENN_GLASS_ORNAMENT       (HOENN_23_HOENN_FLAGS + 0x67)  // the fifth delivery's GLASS ORNAMENT is given
#define HOENN_GLASS_DELIVERED           0x10                            // delivered, not yet paid
#define HOENN_GLASS_CUSTOMERS           5

// H48, the meteorite thief (Hoenn line 8): COZMO's new meteorite goes missing,
// FALLARBOR blames MAGMA, and a SOLROCK has it in METEOR FALLS (the hidden
// MAGMA grunt object at (14,21), turned into the SOLROCK).
#define VAR_HOENN_STORY_METEOR          (HOENN_23_HOENN_VARS + 0x0B)
#define HOENN_METEOR_MISSING            1 // COZMO told you; the SOLROCK is in METEOR FALLS
#define HOENN_METEOR_TAKEN              2 // you took it back from the SOLROCK
#define HOENN_METEOR_LEFT               3 // you left it with the SOLROCK
#define HOENN_METEOR_DONE_TAKEN         4 // COZMO paid; the meteorite is back in his house
#define HOENN_METEOR_DONE_LEFT          5 // COZMO paid; the SOLROCK keeps it
#define FLAG_HOENN_HIDE_METEOR_SOLROCK  (HOENN_23_HOENN_FLAGS + 0x68)

// H49, ROXANNE's field trip (Hoenn line 8): on her ROUTE 114 weekends she sends
// you to METEOR FALLS for three kinds of rock; her student waits there.
#define FLAG_HOENN_TRIP_TOLD            (HOENN_23_HOENN_FLAGS + 0x69)
#define FLAG_HOENN_TRIP_ROCK_1          (HOENN_23_HOENN_FLAGS + 0x6A) // +0..+2: the crater stone, the smooth pebble, the crystal
#define FLAG_HOENN_TRIP_DONE            (HOENN_23_HOENN_FLAGS + 0x6D) // HARD STONE and SMOOTH ROCK given
#define FLAG_HOENN_HIDE_TRIP_STUDENT    (HOENN_23_HOENN_FLAGS + 0x6E)

// H50, FLANNERY's grandfather (Hoenn line 9): LAVARIDGE's old leader comes home
// to the GYM. FLANNERY spars with you on three days (GYM weekdays), then he
// battles her (you watch) and then you (TRAINER_MIGUEL_2, "BLAISE").
#define VAR_HOENN_STORY_GRANDPA         (HOENN_23_HOENN_VARS + 0x0C)
#define HOENN_GRANDPA_ASKED             1 // FLANNERY asked; spars won = state - 1
#define HOENN_GRANDPA_READY             4 // three spars won: talk to him
#define HOENN_GRANDPA_WATCHED           5 // you watched their battle; his battle is next
#define HOENN_GRANDPA_DONE              6 // you beat him: TM118 and CHARCOAL given
#define FLAG_HOENN_DAILY_GRANDPA_SPAR   (HOENN_23_HOENN_DAILY + 0x02) // sparred with FLANNERY today
#define FLAG_HOENN_HIDE_GRANDPA         (HOENN_23_HOENN_FLAGS + 0x6F) // he's in the GYM once you have FLANNERY's BADGE

// H51, the egg lady's second egg (Hoenn line 9): after the WYNAUT egg she
// tells you about a CHANSEY's egg; the next day it's yours.
#define FLAG_HOENN_EGG2_TOLD            (HOENN_23_HOENN_FLAGS + 0x70)
#define FLAG_HOENN_EGG2_GIVEN           (HOENN_23_HOENN_FLAGS + 0x71) // HAPPINY egg, OVAL STONE, DESTINY KNOT
#define FLAG_HOENN_DAILY_EGG2           (HOENN_23_HOENN_DAILY + 0x03) // she told you today (the egg comes tomorrow)

// H52, the pearl and the SPOINK (Hoenn line 9): a SPOINK on JAGGED PASS lost
// its pearl to a GRUMPIG soaking in LAVARIDGE's hot spring.
#define FLAG_HOENN_SPOINK_TOLD          (HOENN_23_HOENN_FLAGS + 0x72) // you met the fading SPOINK
#define FLAG_HOENN_SPOINK_PEARL         (HOENN_23_HOENN_FLAGS + 0x73) // you beat the GRUMPIG for the pearl
#define FLAG_HOENN_SPOINK_DONE          (HOENN_23_HOENN_FLAGS + 0x74) // the pearl is back: SHELL BELL; the SPOINK moved to the hot spring
#define FLAG_HOENN_HIDE_PASS_SPOINK     (HOENN_23_HOENN_FLAGS + 0x75)
#define FLAG_HOENN_HIDE_SPRING_GRUMPIG  (HOENN_23_HOENN_FLAGS + 0x76)
#define FLAG_HOENN_HIDE_SPRING_SPOINK   (HOENN_23_HOENN_FLAGS + 0x77)

// H53, the LAVA COOKIE stand (Hoenn line 9): MT. CHIMNEY's cookie seller is
// out of flour; FALLARBOR's MART has some. Then a box of cookies every week.
#define FLAG_HOENN_COOKIE_TOLD          (HOENN_23_HOENN_FLAGS + 0x78)
#define FLAG_HOENN_COOKIE_FLOUR         (HOENN_23_HOENN_FLAGS + 0x79) // you're carrying the flour
#define FLAG_HOENN_COOKIE_DONE          (HOENN_23_HOENN_FLAGS + 0x7A) // flour delivered: she sells again
#define FLAG_HOENN_WEEKLY_COOKIES       (HOENN_23_HOENN_WEEKLY + 0x04) // this week's box is taken

// H54, the KECLEON's shop (Hoenn line 10): with the DEVON SCOPE, an invisible
// KECLEON shopkeeper shows up by FORTREE's MART. Three SABLEYE stole its stock;
// win each one's bundle back and its shop opens (battle held items).
#define FLAG_HOENN_KECLEON_SEEN         (HOENN_23_HOENN_FLAGS + 0x7B) // the DEVON SCOPE showed it: visible from now on
#define FLAG_HOENN_KECLEON_TOLD         (HOENN_23_HOENN_FLAGS + 0x7C) // it told you about the SABLEYE
#define FLAG_HOENN_KECLEON_STOCK_1      (HOENN_23_HOENN_FLAGS + 0x7D) // bundles won back: ROUTE 120, FORTREE, ROUTE 119
#define FLAG_HOENN_KECLEON_STOCK_2      (HOENN_23_HOENN_FLAGS + 0x7E)
#define FLAG_HOENN_KECLEON_STOCK_3      (HOENN_23_HOENN_FLAGS + 0x7F)
#define FLAG_HOENN_HIDE_SABLEYE_120     (HOENN_23_HOENN_FLAGS + 0x80) // the thieves, shown while you look for their bundle
#define FLAG_HOENN_HIDE_SABLEYE_FORTREE (HOENN_23_HOENN_FLAGS + 0x81)
#define FLAG_HOENN_HIDE_SABLEYE_119     (HOENN_23_HOENN_FLAGS + 0x82)
#define FLAG_HOENN_KECLEON_DONE         (HOENN_23_HOENN_FLAGS + 0x83) // stock back: TM110 given, the shop is open

// H55, WINONA's lost SWABLU (Hoenn line 10): a SWABLU from her GYM flew off to
// METEOR FALLS' ALTARIA chorus. Find it on a SATURDAY; it stays or comes home.
#define FLAG_HOENN_SWABLU_TOLD          (HOENN_23_HOENN_FLAGS + 0x84) // WINONA asked you
#define FLAG_HOENN_SWABLU_FOUND         (HOENN_23_HOENN_FLAGS + 0x85) // you found it on the clifftop
#define FLAG_HOENN_SWABLU_HOME          (HOENN_23_HOENN_FLAGS + 0x86) // ...and it came home (clear: it stayed with the chorus)
#define FLAG_HOENN_SWABLU_DONE          (HOENN_23_HOENN_FLAGS + 0x87) // WINONA gave TM102: wings on FORTREE's bridges
#define FLAG_HOENN_HIDE_CLIFF_SWABLU    (HOENN_23_HOENN_FLAGS + 0x88)
#define FLAG_HOENN_DAILY_BRIDGE_WING    (HOENN_23_HOENN_DAILY + 0x04) // today's wing is picked up

// ---- Line H-10b: the WEATHER INSTITUTE and FORTREE's bird post (Dec 13)

// H56, the bog readings: the INSTITUTE's field worker (1F) wants readings from
// three gauges on their routes' weather days (ROUTE 119's and ROUTE 120's
// storms, ROUTE 121's rain). A rock per reading, then PEAT BLOCK + LIGHT CLAY,
// then a PEAT BLOCK a week.
#define FLAG_HOENN_BOG_TOLD             (HOENN_23_HOENN_FLAGS + 0x89) // he asked you: the gauges are out
#define FLAG_HOENN_BOG_READ_119         (HOENN_23_HOENN_FLAGS + 0x8A) // readings taken (on the weather day)
#define FLAG_HOENN_BOG_READ_120         (HOENN_23_HOENN_FLAGS + 0x8B)
#define FLAG_HOENN_BOG_READ_121         (HOENN_23_HOENN_FLAGS + 0x8C)
#define FLAG_HOENN_BOG_DONE             (HOENN_23_HOENN_FLAGS + 0x8D) // all three in: PEAT BLOCK and LIGHT CLAY given
#define FLAG_HOENN_HIDE_GAUGES          (HOENN_23_HOENN_FLAGS + 0x8E) // the three gauges (out from TOLD on, for good)
#define VAR_HOENN_BOG_PAID              (HOENN_23_HOENN_VARS + 0x0D)  // readings he has paid a rock for (0-3)
#define FLAG_HOENN_WEEKLY_PEAT          (HOENN_23_HOENN_WEEKLY + 0x05) // this week's PEAT BLOCK is taken

// H57, the CASTFORM test: the INSTITUTE's scientist (2F, who gave you CASTFORM)
// battles your CASTFORM with rain, sun and snow setters to see all its forms.
#define FLAG_HOENN_CASTFORM_TOLD        (HOENN_23_HOENN_FLAGS + 0x8F) // he asked to see it
#define FLAG_HOENN_CASTFORM_TOLD_NEED   (HOENN_23_HOENN_FLAGS + 0x90) // ...and said it has to lead your party
#define FLAG_HOENN_CASTFORM_DONE        (HOENN_23_HOENN_FLAGS + 0x91) // the test is done: a weather rock given

// H58, the PELIPPER post: FORTREE's bird-post lady (House 4) has a sick mail
// PELIPPER. Carry five letters (two in FORTREE, three in LILYCOVE) before
// evening (6 PM) on the day you take them. 3 RETRO MAIL, then a PP UP a week.
#define FLAG_HOENN_POST_TOLD            (HOENN_23_HOENN_FLAGS + 0x92) // she told you about the PELIPPER
#define FLAG_HOENN_POST_DONE            (HOENN_23_HOENN_FLAGS + 0x93) // the first round is done: 3 RETRO MAIL given
#define VAR_HOENN_POST                  (HOENN_23_HOENN_VARS + 0x0E)  // HOENN_POST_CARRYING | a bit per letter delivered
#define HOENN_POST_LETTERS    5
#define HOENN_POST_ALL        0x1F  // all five delivered
#define HOENN_POST_CARRYING   0x20  // you have today's letters
#define HOENN_POST_LATE       0x40  // they were late: back at the bird post until its lady tells you
#define FLAG_HOENN_DAILY_POST           (HOENN_23_HOENN_DAILY + 0x05)  // the round was started today
#define FLAG_HOENN_WEEKLY_POST          (HOENN_23_HOENN_WEEKLY + 0x06) // this week's repeat round is done

// ---- Line H-11: LILYCOVE and MT. PYRE (Dec 13)

// H59, the painter's two dragons: an old painter on the LILYCOVE MUSEUM's 2F
// can't remember the colors of two dragons he saw at dusk. The warm shards on
// SOUTHERN ISLAND (lane B's ENIGMA event) tell him: red and blue. 2 STAR PIECES.
#define FLAG_HOENN_DRAGONS_TOLD         (HOENN_23_HOENN_FLAGS + 0x94) // he told you about his painting
#define FLAG_HOENN_DRAGONS_DONE         (HOENN_23_HOENN_FLAGS + 0x95) // the painting is finished: 2 STAR PIECES given

// H60, a portrait of your partner: then he paints your lead Pokémon in a style
// you pick (the contest painting engine). It hangs on the 2F's right wall; a
// week later he gives you a poster copy. One portrait at a time: the next one
// replaces it once the copy is yours. The portrait itself is kept in the save's
// contestWinners[CONTEST_WINNER_HALL_UNUSED_1 - 1], which nothing else uses.
#define FLAG_HOENN_PORTRAIT_HUNG        (HOENN_23_HOENN_FLAGS + 0x96) // a portrait hangs on the wall
#define FLAG_HOENN_PORTRAIT_COPY        (HOENN_23_HOENN_FLAGS + 0x97) // you have had a poster copy at least once
#define VAR_HOENN_PORTRAIT_WEEK         (HOENN_23_HOENN_VARS + 0x0F)  // 0x8000 | VAR_HOENN_WEEK_SEEN when painted; 0 = no copy owed
#define HOENN_PORTRAIT_FREE     0 // nothing owed: he can paint a new one
#define HOENN_PORTRAIT_WAITING  1 // it hangs for the rest of this week
#define HOENN_PORTRAIT_READY    2 // a new week: the poster copy is yours

// H61, the lottery forgery: someone is cashing forged LOTTERY tickets at the
// DEPT. STORE. Watch the corner at three times of day in one day (a daily flag
// per time of day); the forger, LESTER, turns up on the third. PP MAX, then a
// free extra ticket a week.
#define FLAG_HOENN_FORGERY_TOLD         (HOENN_23_HOENN_FLAGS + 0x98) // the clerk asked you to watch
#define FLAG_HOENN_FORGERY_DONE         (HOENN_23_HOENN_FLAGS + 0x99) // LESTER caught: PP MAX given
#define FLAG_HOENN_HIDE_FORGER          (HOENN_23_HOENN_FLAGS + 0x9A) // LESTER on 1F (only during the scene)
#define FLAG_HOENN_DAILY_WATCH_MORNING  (HOENN_23_HOENN_DAILY + 0x06) // watched the corner this morning
#define FLAG_HOENN_DAILY_WATCH_DAY      (HOENN_23_HOENN_DAILY + 0x07) // ...this afternoon (TIME_DAY)
#define FLAG_HOENN_DAILY_WATCH_EVENING  (HOENN_23_HOENN_DAILY + 0x08)
#define FLAG_HOENN_DAILY_WATCH_NIGHT    (HOENN_23_HOENN_DAILY + 0x09)
#define FLAG_HOENN_WEEKLY_FREE_TICKET   (HOENN_23_HOENN_WEEKLY + 0x07) // this week's free ticket is used

// H62, the visitor from LAVENDER: an old woman on MT. PYRE 1F can't find her
// GROWLITHE's grave. LAVENDER's SOUL HOUSE keeps the record (its caretaker,
// K9's); the stone is on MT. PYRE 2F. CLEANSE TAG and SPELL TAG.
#define FLAG_HOENN_VISITOR_TOLD         (HOENN_23_HOENN_FLAGS + 0x9B) // she told you
#define FLAG_HOENN_VISITOR_RECORDS      (HOENN_23_HOENN_FLAGS + 0x9C) // the caretaker found the record
#define FLAG_HOENN_VISITOR_GRAVE        (HOENN_23_HOENN_FLAGS + 0x9D) // you found the stone on 2F
#define FLAG_HOENN_VISITOR_DONE         (HOENN_23_HOENN_FLAGS + 0x9E) // she's been told: the tags given (also her object flag)

// ---- Line H-12: MOSSDEEP, SHOAL CAVE and SOOTOPOLIS (Dec 14)

// H63, the ARON in STEVEN's house: an ARON from GRANITE CAVE is gnawing the
// display cases in STEVEN's empty house. It follows you (in place of your
// follower, HoennStoriesFollowerOverride) to its mother LAIRON in GRANITE CAVE
// 1F. METAL COAT; STEVEN's letter gains a P.S.
#define FLAG_HOENN_ARON_FOLLOWING       (HOENN_23_HOENN_FLAGS + 0x9F) // the ARON walks behind you
#define FLAG_HOENN_ARON_DONE            (HOENN_23_HOENN_FLAGS + 0xA0) // it's home: METAL COAT given
#define FLAG_HOENN_HIDE_ARON_HOUSE      (HOENN_23_HOENN_FLAGS + 0xA1) // the ARON in STEVEN's house (set by HoennUpdateStoriesHoenn)
#define FLAG_HOENN_HIDE_ARON_FAMILY     (HOENN_23_HOENN_FLAGS + 0xA2) // its mother LAIRON in GRANITE CAVE 1F (shown once the ARON follows you, and for good after)

// H64, the bell for SOOTOPOLIS: SHOAL CAVE's old man makes a big SHELL BELL
// for SOOTOPOLIS's rebuilding from 8 SHOAL SALT and 8 SHOAL SHELLS (two days'
// worth of both tides). A SHELL BELL for you; the big one hangs by SOOTOPOLIS's
// lake (a sign that reads differently once it's there).
#define FLAG_HOENN_BELL_TOLD            (HOENN_23_HOENN_FLAGS + 0xA3) // he asked you
#define FLAG_HOENN_BELL_DONE            (HOENN_23_HOENN_FLAGS + 0xA4) // the bell is made and hung

// H65, the diving dare: a SOOTOPOLIS boy dared his friend to DIVE in the crater
// lake, and the friend never came back up. He's in an air pocket under the
// crater: press B on the bubbles at the west end of the cave under the lake
// (Underwater_SootopolisCity (6,6)) to surface there (SootopolisCity_AirPocket_hoenn).
// KING'S ROCK from the friend, HEART SCALE from the boy.
#define FLAG_HOENN_DARE_TOLD            (HOENN_23_HOENN_FLAGS + 0xA5) // the boy told you
#define FLAG_HOENN_DARE_FOUND           (HOENN_23_HOENN_FLAGS + 0xA6) // you found his friend (his object flag in the pocket)
#define FLAG_HOENN_DARE_DONE            (HOENN_23_HOENN_FLAGS + 0xA7) // the boy thanked you: HEART SCALE

// H66, the door guard retires: once JUAN's weekend chain is done, the man at
// CAVE OF ORIGIN's door hands it over (you're someone JUAN trusts) and moves to
// the lake's west shore (his template moved by HoennUpdateStoriesHoenn).
#define FLAG_HOENN_GUARD_RETIRED        (HOENN_23_HOENN_FLAGS + 0xA8) // he's retired to the shore

// ---- Line H-13: PACIFIDLOG and EVER GRANDE (Dec 14)

// H67, the CORSOLA reef: PACIFIDLOG's reef keeper is regrowing the coral under
// the rafts, and a CORSOLA's visit wakes it. Show her a CORSOLA on three
// different days: BIG PEARL, and two CORSOLA live under the rafts afterwards.
#define VAR_HOENN_STORY_REEF            (HOENN_23_HOENN_VARS + 0x10)  // HOENN_REEF_*
#define HOENN_REEF_NONE                 0
#define HOENN_REEF_TOLD                 1  // she asked you; 2, 3 = visits so far + 1
#define HOENN_REEF_SHOWN_THREE          4  // three visits: the BIG PEARL is owed (no room)
#define HOENN_REEF_DONE                 5  // BIG PEARL given; CORSOLA under the rafts
#define FLAG_HOENN_DAILY_REEF           (HOENN_23_HOENN_DAILY + 0x0A)  // a CORSOLA visited today
#define FLAG_HOENN_HIDE_REEF_CORSOLA    (HOENN_23_HOENN_FLAGS + 0xA9) // the two CORSOLA under the rafts (set by HoennUpdateStoriesHoenn)

// H68, the ELITE FOUR's open house: on SUNDAYS after WALLACE is beaten, the
// ELITE FOUR spend the day out of uniform at the table in EVER GRANDE's
// POKéMON CENTER, and the LEAGUE's door guards turn challengers away.
#define FLAG_HOENN_HIDE_E4_OPEN_HOUSE   (HOENN_23_HOENN_FLAGS + 0xAA) // the four at the table (set by HoennUpdateStoriesHoenn)
#define FLAG_HOENN_E4_OPEN_HOUSE_AWAY   (HOENN_23_HOENN_FLAGS + 0xAB) // the table's usual EXPERT (and his MEDITITE) is out while they sit there
#define FLAG_HOENN_E4_OPEN_HOUSE_MET    (HOENN_23_HOENN_FLAGS + 0xAC) // you talked to one of them

// ---- Hoenn stories H10-H17: the sea (Dec 23; src/hoenn_stories_sea.c) ------
//
// Reserved in hoenn-docs/last-content-plan.md: flags +0xCD..+0xFF, daily
// +0x10..+0x13, weekly +0x0D..+0x11, vars +0x13..+0x15.

// H16, salvage rights: CAPT. STERN (his shipyard, 1F) wants his stolen sub back
// in three pieces: the hull plate, the engine and the log. DEEPSEATOOTH or
// DEEPSEASCALE, and a rudder for BRINEY (H14).
#define FLAG_HOENN_SALVAGE_TOLD         (HOENN_23_HOENN_FLAGS + 0xCD) // he asked you (needs ARCHIE's quest)
#define FLAG_HOENN_SALVAGE_PLATE        (HOENN_23_HOENN_FLAGS + 0xCE) // the hull plate, west of ROUTE 128's trench
#define FLAG_HOENN_SALVAGE_ENGINE       (HOENN_23_HOENN_FLAGS + 0xCF) // the engine, north of it
#define FLAG_HOENN_SALVAGE_LOG          (HOENN_23_HOENN_FLAGS + 0xD0) // the log, aboard the sub by the SEAFLOOR CAVERN
#define FLAG_HOENN_SALVAGE_DONE         (HOENN_23_HOENN_FLAGS + 0xD1) // all three back: reward given, the sub is raised
#define FLAG_HOENN_SALVAGE_TOOK_TOOTH   (HOENN_23_HOENN_FLAGS + 0xD2) // set = you took the DEEPSEATOOTH; clear with DONE = the SCALE (H69 gives the other)

// H13, PEEKO's flight: BRINEY's WINGULL is gone. Follow it down ROUTE 104's
// beach, along ROUTE 106's, to a nest on DEWFORD's cliff. TM101, MYSTIC WATER.
#define FLAG_HOENN_PEEKO_TOLD           (HOENN_23_HOENN_FLAGS + 0xD3) // BRINEY asked you
#define FLAG_HOENN_PEEKO_104            (HOENN_23_HOENN_FLAGS + 0xD4) // followed it down ROUTE 104: it flew south
#define FLAG_HOENN_PEEKO_106            (HOENN_23_HOENN_FLAGS + 0xD5) // followed it along ROUTE 106: it flew to DEWFORD
#define FLAG_HOENN_PEEKO_FOUND          (HOENN_23_HOENN_FLAGS + 0xD6) // you saw the nest
#define FLAG_HOENN_PEEKO_DONE           (HOENN_23_HOENN_FLAGS + 0xD7) // BRINEY knows: rewards given, both WINGULL live with him

// H14, one more sail: timber, sailcloth and a rudder for BRINEY's boat, then the
// voyage to PACIFIDLOG through a storm. Afterwards he sails between four stops.
// VAR_BRINEY_LOCATION (Emerald's) is where he is: HOENN_BRINEY_AT_*.
#define FLAG_HOENN_SAIL_TOLD            (HOENN_23_HOENN_FLAGS + 0xD8) // he asked for the three things
#define FLAG_HOENN_SAIL_TIMBER          (HOENN_23_HOENN_FLAGS + 0xD9) // the tree in PETALBURG WOODS
#define FLAG_HOENN_SAIL_CLOTH           (HOENN_23_HOENN_FLAGS + 0xDA) // SLATEPORT's market
#define FLAG_HOENN_SAIL_RUDDER          (HOENN_23_HOENN_FLAGS + 0xDB) // STERN, once H16 is done
#define FLAG_HOENN_SAIL_DONE            (HOENN_23_HOENN_FLAGS + 0xDC) // you sailed through the storm: the boat route is open
#define HOENN_BRINEY_AT_HOME            1
#define HOENN_BRINEY_AT_DEWFORD         2
#define HOENN_BRINEY_AT_SLATEPORT       3
#define HOENN_BRINEY_AT_PACIFIDLOG      4

// H15, PACIFIDLOG adrift: the storm tore three rafts loose. Two are on ROUTE
// 131, one on ROUTE 132 (drawn on load by HoennSeaMapOnLoad).
#define FLAG_HOENN_RAFTS_TOLD           (HOENN_23_HOENN_FLAGS + 0xDD) // the raft girl told you
#define FLAG_HOENN_RAFT_AZURILL         (HOENN_23_HOENN_FLAGS + 0xDE) // tied up again: the scared AZURILL's raft
#define FLAG_HOENN_RAFT_FISHER          (HOENN_23_HOENN_FLAGS + 0xDF) // ... the fisherman's
#define FLAG_HOENN_RAFT_KID             (HOENN_23_HOENN_FLAGS + 0xE0) // ... the kid's who wanted to stay adrift
#define FLAG_HOENN_RAFT_ROD             (HOENN_23_HOENN_FLAGS + 0xE1) // you fished the fisherman's rod out of the current
#define FLAG_HOENN_RAFTS_DONE           (HOENN_23_HOENN_FLAGS + 0xE2) // the raft girl thanked you: WAILMER DOLL

// H10, the bottle notes: five bottles on five beaches, each with a piece of a
// stranded fisherman's chart. He's on ROUTE 131's flat rock. TM113; he moves to
// DEWFORD. The five NOTE flags are also the bottles' object flags, in a row.
#define FLAG_HOENN_NOTE_1               (HOENN_23_HOENN_FLAGS + 0xE3) // ROUTE 105
#define FLAG_HOENN_NOTE_2               (HOENN_23_HOENN_FLAGS + 0xE4) // ROUTE 109
#define FLAG_HOENN_NOTE_3               (HOENN_23_HOENN_FLAGS + 0xE5) // ROUTE 128
#define FLAG_HOENN_NOTE_4               (HOENN_23_HOENN_FLAGS + 0xE6) // ROUTE 132
#define FLAG_HOENN_NOTE_5               (HOENN_23_HOENN_FLAGS + 0xE7) // ROUTE 134
#define HOENN_NOTE_COUNT                5
#define FLAG_HOENN_CASTAWAY_MET         (HOENN_23_HOENN_FLAGS + 0xE8) // you've talked to him on his rock
#define FLAG_HOENN_CASTAWAY_DONE        (HOENN_23_HOENN_FLAGS + 0xE9) // picked up: TM113 given

// H11, the diver's map: the treasure hunter's map shows five crates under ROUTES
// 124, 126 and 127. The five CRATE flags are in a row.
#define FLAG_HOENN_DIVE_MAP             (HOENN_23_HOENN_FLAGS + 0xEA) // you bought it
#define FLAG_HOENN_CRATE_1              (HOENN_23_HOENN_FLAGS + 0xEB) // ROUTE 124: BIG PEARL
#define FLAG_HOENN_CRATE_2              (HOENN_23_HOENN_FLAGS + 0xEC) // ROUTE 124: STAR PIECE
#define FLAG_HOENN_CRATE_3              (HOENN_23_HOENN_FLAGS + 0xED) // ROUTE 126: PEARL STRING
#define FLAG_HOENN_CRATE_4              (HOENN_23_HOENN_FLAGS + 0xEE) // ROUTE 126: BIG PEARL
#define FLAG_HOENN_CRATE_5              (HOENN_23_HOENN_FLAGS + 0xEF) // ROUTE 127: FOCUS SASH
#define HOENN_CRATE_COUNT               5

// H12, the fishing derby: DEWFORD's OLD ROD fisherman measures one species from
// one sea route a week (HoennDerbyTarget). POWER BELT for the first win.
#define FLAG_HOENN_DERBY_TOLD           (HOENN_23_HOENN_FLAGS + 0xF0) // he explained it
#define FLAG_HOENN_DERBY_WON            (HOENN_23_HOENN_FLAGS + 0xF1) // you've won a week: POWER BELT given
#define FLAG_HOENN_WEEKLY_DERBY         (HOENN_23_HOENN_WEEKLY + 0x0D) // this week's prize is yours

// H17, the last passenger: a name on the S.S. CACTUS's passenger list (museum
// 2F, after H16), read to the DUSKULL on the ABANDONED SHIP's deck at night.
// REAPER CLOTH, and the boy's sea chest (ROOMS 1F) opens: TM103.
#define FLAG_HOENN_PASSENGER_READ       (HOENN_23_HOENN_FLAGS + 0xF2) // you read the list
#define FLAG_HOENN_PASSENGER_BELL       (HOENN_23_HOENN_FLAGS + 0xF3) // the DUSKULL heard the name: the cloth given
#define FLAG_HOENN_PASSENGER_CHEST      (HOENN_23_HOENN_FLAGS + 0xF4) // the chest is empty: TM103 given

// Event calls 205-208 (HoennSeaDueCall).
#define FLAG_HOENN_CALL_PEEKO           (HOENN_23_HOENN_FLAGS + 0xF5) // MAY: BRINEY's WINGULL is missing
#define FLAG_HOENN_CALL_SAIL            (HOENN_23_HOENN_FLAGS + 0xF6) // BRENDAN: BRINEY sails the whole sea again
#define FLAG_HOENN_CALL_BOTTLE          (HOENN_23_HOENN_FLAGS + 0xF7) // MAY: other bottles on other beaches
#define FLAG_HOENN_CALL_LIST            (HOENN_23_HOENN_FLAGS + 0xF8) // BRENDAN: the museum's new passenger list
// (0xF9 is H30's, above; 0xFA-0xFF are free)

// Hide flags for the people and things above. They're FLAG_TEMP_* because the
// update recomputes them from the flags above on every map load, and so cost
// no save space. The whole sea is one connected world, where a temp flag keeps
// its value from map to map, so each name on the surface has its own number, and
// none is used by another map script out there (FLAG_TEMP_E hides the follower,
// 11-1F are cut trees and MIRAGE ISLAND). Underwater and indoors you always warp
// in, so those start over.
#define FLAG_HOENN_SEA_HIDE_AQUA_DIVER  FLAG_TEMP_3  // ROUTE 128's beach (H16)
#define FLAG_HOENN_SEA_HIDE_PEEKO_104   FLAG_TEMP_4  // the WINGULL to follow (H13)
#define FLAG_HOENN_SEA_HIDE_PEEKO_106   FLAG_TEMP_5
#define FLAG_HOENN_SEA_HIDE_NEST        FLAG_TEMP_6  // the two WINGULL on DEWFORD's cliff
#define FLAG_HOENN_SEA_HIDE_RAFT_1      FLAG_TEMP_7  // each drifting raft's people (H15)
#define FLAG_HOENN_SEA_HIDE_RAFT_2      FLAG_TEMP_8
#define FLAG_HOENN_SEA_HIDE_RAFT_3      FLAG_TEMP_9
#define FLAG_HOENN_SEA_HIDE_ROD         FLAG_TEMP_A
#define FLAG_HOENN_SEA_HIDE_RAFT_HOME   FLAG_TEMP_B  // the AZURILL's family back in PACIFIDLOG
#define FLAG_HOENN_SEA_HIDE_CASTAWAY    FLAG_TEMP_C  // the fisherman on ROUTE 131's rock (H10)
#define FLAG_HOENN_SEA_HIDE_CASTAWAY_HOME FLAG_TEMP_D // ... and in DEWFORD
#define FLAG_HOENN_SEA_HIDE_BRINEY_PACIFIDLOG FLAG_TEMP_F // BRINEY and his boat at PACIFIDLOG's south pier
#define FLAG_HOENN_SEA_HIDE_PLATE       FLAG_TEMP_3  // underwater: H16's plate and engine
#define FLAG_HOENN_SEA_HIDE_ENGINE      FLAG_TEMP_4
#define FLAG_HOENN_SEA_HIDE_CRATE_1     FLAG_TEMP_5  // underwater: H11's five crates, in a row
#define FLAG_HOENN_SEA_HIDE_CRATE_2     FLAG_TEMP_6
#define FLAG_HOENN_SEA_HIDE_CRATE_3     FLAG_TEMP_7
#define FLAG_HOENN_SEA_HIDE_CRATE_4     FLAG_TEMP_8
#define FLAG_HOENN_SEA_HIDE_CRATE_5     FLAG_TEMP_9
#define FLAG_HOENN_SEA_HIDE_TIMBER      FLAG_TEMP_3  // PETALBURG WOODS: the tree BRINEY needs (H14)
#define FLAG_HOENN_SEA_HIDE_DUSKULL     FLAG_TEMP_3  // the ABANDONED SHIP's deck (H17)
// H1-H9 (Dec 23, 2026): GABBY & TY, the BERRY growers, the lost history and
// SCOTT. Scenes: data/scripts/hoenn_stories_h1_h9.inc, code:
// src/hoenn_stories_h1_h9.c. Everything countable shares two vars, bit by bit.
//
// H1/H2, GABBY & TY's scoop: they ask about a kind of sight, you name one
// you've found, and they meet you there to film it. H3: after five, they
// interview you.
#define FLAG_HOENN_SCOOP_TOLD           (HOENN_23_HOENN_FLAGS + 0xAD) // GABBY asked you for a scoop
#define FLAG_HOENN_SCOOP_ASSIGNED       (HOENN_23_HOENN_FLAGS + 0xAE) // they're waiting at the spot you named (lead in VAR_HOENN_SCOOP)
#define FLAG_HOENN_HIDE_SCOOP_CREW      (HOENN_23_HOENN_FLAGS + 0xAF) // the pair on the eight filming maps (set by HoennUpdateStoriesH1H9)
#define FLAG_HOENN_SCOOP_FIRST          (HOENN_23_HOENN_FLAGS + 0xB0) // the first scoop aired
#define FLAG_HOENN_SCOOP_INTERVIEW_DUE  (HOENN_23_HOENN_FLAGS + 0xB1) // five scoops aired: the next one is you
#define FLAG_HOENN_SCOOP_INTERVIEWED    (HOENN_23_HOENN_FLAGS + 0xB2) // H3 done: 2 STAR PIECES
#define FLAG_HOENN_SCOOP_INTERVIEW_ON_TV (HOENN_23_HOENN_FLAGS + 0xB3) // the interview hasn't been on TV yet

// H4, the PRETTY PETAL's seeds: six seeds all over HOENN.
#define FLAG_HOENN_SEEDS_TOLD           (HOENN_23_HOENN_FLAGS + 0xB5) // the owner asked you
#define FLAG_HOENN_SEEDS_DONE           (HOENN_23_HOENN_FLAGS + 0xB6) // all six planted: SHINY STONE, she sells BERRIES

// H5, the BERRY MASTER's garden: water his patches on three days.
#define FLAG_HOENN_GARDEN_TOLD          (HOENN_23_HOENN_FLAGS + 0xB7) // he asked you
#define FLAG_HOENN_GARDEN_DONE          (HOENN_23_HOENN_FLAGS + 0xB8) // three days tended: a rare BERRY a day from now on

// H6, the newlyweds' treehouse in FORTREE.
#define FLAG_HOENN_TREEHOUSE_TOLD       (HOENN_23_HOENN_FLAGS + 0xB9) // they asked for flowers and fruit
#define FLAG_HOENN_TREEHOUSE_BOUQUET    (HOENN_23_HOENN_FLAGS + 0xBA) // you're carrying (or gave) the PRETTY PETAL's bouquet
#define FLAG_HOENN_TREEHOUSE_FRUIT      (HOENN_23_HOENN_FLAGS + 0xBB) // ...and the hidden orchard's fruit
#define FLAG_HOENN_TREEHOUSE_BUILT      (HOENN_23_HOENN_FLAGS + 0xBC) // the house stands on the bridge (FORTREE's OnLoad draws it)
#define FLAG_HOENN_TREEHOUSE_WARMED     (HOENN_23_HOENN_FLAGS + 0xBD) // the housewarming: SHELL BELL given
#define FLAG_HOENN_HIDE_NEWLYWEDS       (HOENN_23_HOENN_FLAGS + 0xBE) // the couple and their boxes on the grass (gone once it's built)

// H7, the FOSSIL MANIAC's lost skeleton, in the DESERT UNDERPASS.
#define FLAG_HOENN_SKELETON_TOLD        (HOENN_23_HOENN_FLAGS + 0xBF) // the MANIAC asked you
#define FLAG_HOENN_SKELETON_FOUND       (HOENN_23_HOENN_FLAGS + 0xC0) // you dug through to it
#define FLAG_HOENN_SKELETON_FOSSIL      (HOENN_23_HOENN_FLAGS + 0xC1) // he gave you the FOSSIL you picked
#define FLAG_HOENN_SKELETON_OTHER       (HOENN_23_HOENN_FLAGS + 0xC2) // ...and, after H8, the other one

// H8, the OCEANIC MUSEUM's lost exhibit.
#define FLAG_HOENN_EXHIBIT_TOLD         (HOENN_23_HOENN_FLAGS + 0xC3) // the curator asked you
#define FLAG_HOENN_EXHIBIT_FOSSIL       (HOENN_23_HOENN_FLAGS + 0xC4) // you brought the sea lily up from the trench
#define FLAG_HOENN_EXHIBIT_DONE         (HOENN_23_HOENN_FLAGS + 0xC5) // it's on show on 2F: 2 STAR PIECES
#define FLAG_HOENN_HIDE_SEA_LILY        (HOENN_23_HOENN_FLAGS + 0xC6) // the stone on the trench floor (nights, while you look for it)

// H9, SCOTT's search: five scouts, five tests, any order.
#define FLAG_HOENN_SCOUTS_TOLD          (HOENN_23_HOENN_FLAGS + 0xC7) // SCOTT asked you
#define FLAG_HOENN_SCOUTS_DONE          (HOENN_23_HOENN_FLAGS + 0xC8) // all five passed and told: 3 STAR PIECES
#define FLAG_HOENN_HIDE_SCOUTS          (HOENN_23_HOENN_FLAGS + 0xC9) // the scouts in five cities (between those two)

// Shared.
#define FLAG_HOENN_HIDE_SEEDS           (HOENN_23_HOENN_FLAGS + 0xCA) // H4's seed on the current map (one flag, one seed a map; set by HoennUpdateStoriesH1H9)
#define FLAG_HOENN_CALL_SCOTT_DONE      (HOENN_23_HOENN_FLAGS + 0xCB) // BRENDAN's call about SCOTT
#define FLAG_HOENN_CALL_SCOOP_DONE      (HOENN_23_HOENN_FLAGS + 0xCC) // MAY's call about GABBY & TY

// (0xB4 is this block's spare.)
#define FLAG_HOENN_DAILY_GARDEN         (HOENN_23_HOENN_DAILY + 0x0B)  // H5: today's watering counted
#define FLAG_HOENN_DAILY_RARE_BERRY     (HOENN_23_HOENN_DAILY + 0x0C)  // H5: today's rare BERRY given
#define FLAG_HOENN_WEEKLY_SCOOP         (HOENN_23_HOENN_WEEKLY + 0x08) // H2: this week's scoop aired

// VAR_HOENN_SCOOP: bits 0-2 the lead they're filming (HOENN_SCOOP_*), bits 3-6
// scoops aired (15, then back to 10: it only has to count to five and rotate),
// bits 7-15 H3's answers, one bit for each of 3 questions x 3 answers.
#define VAR_HOENN_SCOOP                 (HOENN_23_HOENN_VARS + 0x11)
#define HOENN_SCOOP_CHORUS              0
#define HOENN_SCOOP_CHIMES              1
#define HOENN_SCOOP_LANTERNS            2
#define HOENN_SCOOP_WAILORD             3
#define HOENN_SCOOP_SKELETON            4
#define HOENN_SCOOP_POND                5
#define HOENN_SCOOP_BAGON               6
#define HOENN_SCOOP_ORCHARD             7
#define HOENN_SCOOP_LEAD_COUNT          8
#define HOENN_SCOOP_AIRED_SHIFT         3
#define HOENN_SCOOP_ANSWER_SHIFT        7
#define HOENN_SCOOPS_FOR_INTERVIEW      5
#define HOENN_SCOOP_THEME_SINGS         0
#define HOENN_SCOOP_THEME_LITTLE        1
#define HOENN_SCOOP_THEME_HUGE          2
#define HOENN_SCOOP_THEME_NIGHT         3
#define HOENN_SCOOP_THEME_HIDDEN        4
#define HOENN_SCOOP_THEME_COUNT         5

// VAR_HOENN_GROWERS: bits 0-5 H4's seeds, bits 6-7 H5's days, bits 8-12 H9's
// scouts passed, bit 13 which FOSSIL you took in H7 (set: ROOT).
#define VAR_HOENN_GROWERS               (HOENN_23_HOENN_VARS + 0x12)
#define HOENN_SEED_RAIN                 0 // ROUTE 119, on its rain day
#define HOENN_SEED_ASH                  1 // ROUTE 113
#define HOENN_SEED_GRAVE                2 // MT. PYRE's slope, at night
#define HOENN_SEED_MASTER               3 // the BERRY MASTER, for H5
#define HOENN_SEED_TREETOP              4 // FORTREE
#define HOENN_SEED_SAFARI               5 // HOENN's SAFARI ZONE
#define HOENN_SEED_COUNT                6
#define HOENN_GARDEN_SHIFT              6
#define HOENN_GARDEN_DAYS               3
#define HOENN_GARDEN_PATCHES            4 // patches to water each day
#define HOENN_SCOUT_SHIFT               8
#define HOENN_SCOUT_ONE                 0 // RUSTBORO: one POKéMON
#define HOENN_SCOUT_FIFTY               1 // FALLARBOR: Lv 50
#define HOENN_SCOUT_LOCAL               2 // LILYCOVE: caught in HOENN
#define HOENN_SCOUT_UNHURT              3 // MOSSDEEP: nobody faints
#define HOENN_SCOUT_PAIR                4 // EVER GRANDE: beside a stranger
#define HOENN_SCOUT_COUNT               5
#define HOENN_GROWERS_ROOT_BIT          13

// KIRK's SHUCKIE (Dec 15, Aidan): HnS's VAR_SHUCKIE is 3 whether you returned
// it or he let you keep it; giving it back now sets this value instead, and
// the SHUCKLE then sits in his CIANWOOD house (data/scripts/hoenn_tweaks.inc).
#define HOENN_SHUCKIE_HOME              4

// The Pokémon you trade away (Dec 16, Aidan's Johto playthrough): each one is
// in its new trainer's house afterwards, with your nickname, and remembers you
// (src/hoenn_trade_memory.c, data/scripts/hoenn_trade_memory.inc). Slots are
// HOENN_TRADE_SLOT_*; the nicknames are in the save blocks (hoenn_layout.h).
#define FLAG_HOENN_HIDE_TRADED_MON      (HOENN_23_FLAGS_SPARE + 0x02) // the traded Pokémon on this map (set on every load unless it's there)
#define FLAG_HOENN_KENYA_FEAROW         (HOENN_23_FLAGS_SPARE + 0x03) // KENYA had evolved when you handed it over
// The Vs. Seeker (2.3, Dec 18; hoenn-docs/vs-seeker-feasibility.md): the engine's
// "charging" flag, set while the trainers it found want a rematch.
// include/config/item.h's I_VS_SEEKER_CHARGING is this number.
#define FLAG_HOENN_VS_SEEKER_CHARGING   (HOENN_23_FLAGS_SPARE + 0x04)
// Part 2 (Dec 19): ETHAN or LYRA give it outside GOLDENROD GYM, and rematch wins
// build your reputation (src/hoenn_vs_seeker.c, data/scripts/hoenn_vs_seeker.inc).
#define FLAG_HOENN_HIDE_SEEKER_NEIGHBOR (HOENN_23_FLAGS_SPARE + 0x05) // their GOLDENROD object (set on every load unless the walk-up is due)
#define FLAG_HOENN_SEEKER_GIVEN         (HOENN_23_FLAGS_SPARE + 0x06) // they gave you the VS. SEEKER
#define FLAG_HOENN_CALL_SEEKER_NAME     (HOENN_23_FLAGS_SPARE + 0x07) // their call at 10 rematch wins (HOENN_CALL_SEEKER_NAME)
#define FLAG_HOENN_CALL_SEEKER_HOENN    (HOENN_23_FLAGS_SPARE + 0x08) // BRENDAN's call once you're in HOENN with it (HOENN_CALL_SEEKER_HOENN)
// GREEN, one step ahead (region content plan part 6, Dec 20): src/hoenn_green.c,
// data/scripts/hoenn_green.inc. Part A: her three notes, the CELADON stranger
// (DITTO), the cape battle.
#define FLAG_HOENN_GREEN_NOTE_MOON      (HOENN_23_FLAGS_SPARE + 0x09) // read her note by MT. MOON's CLEFAIRY dance
#define FLAG_HOENN_GREEN_NOTE_SAFARI    (HOENN_23_FLAGS_SPARE + 0x0A) // ... by the SAFARI BEACH's DRATINI pool
#define FLAG_HOENN_GREEN_NOTE_CAPE      (HOENN_23_FLAGS_SPARE + 0x0B) // ... on ROUTE 25's cape
#define FLAG_HOENN_GREEN_TIP            (HOENN_23_FLAGS_SPARE + 0x0C) // the CELADON stranger gave her tip
#define FLAG_HOENN_GREEN_TIP_CHECKED    (HOENN_23_FLAGS_SPARE + 0x0D) // you looked behind the POKeMON CENTER: nothing
#define FLAG_HOENN_GREEN_DITTO_SEEN     (HOENN_23_FLAGS_SPARE + 0x0E) // the stranger turned into DITTO and hopped off
#define FLAG_HOENN_GREEN_FOUGHT         (HOENN_23_FLAGS_SPARE + 0x0F) // her cape battle has started once
#define FLAG_HOENN_GREEN_MET            (HOENN_23_FLAGS_SPARE + 0x10) // she told you who she is
#define FLAG_HOENN_HIDE_GREEN_STRANGER  (HOENN_23_FLAGS_SPARE + 0x11) // CELADON's stranger (set on every load unless due)
#define FLAG_HOENN_HIDE_GREEN_CAPE      (HOENN_23_FLAGS_SPARE + 0x12) // GREEN on ROUTE 25 (set on every load unless due)
#define FLAG_HOENN_HIDE_GREEN_DITTO     (HOENN_23_FLAGS_SPARE + 0x13) // the DITTO the stranger turns into (only during the scene)
// Part B: ROCKET's ambush on the cape (a tag battle with GREEN), walking her home
// to PALLET, her weekly rematch and rumor at home, her DITTO trade.
#define FLAG_HOENN_GREEN_ROCKETS_WON    (HOENN_23_FLAGS_SPARE + 0x14) // you and GREEN beat the two grunts on the cape
#define FLAG_HOENN_HIDE_GREEN_ROCKETS   (HOENN_23_FLAGS_SPARE + 0x15) // the two grunts (only during the ambush)
#define FLAG_HOENN_GREEN_HOME           (HOENN_23_FLAGS_SPARE + 0x16) // you walked her home: she lives in PALLET House 3
#define FLAG_HOENN_HIDE_GREEN_HOME      (HOENN_23_FLAGS_SPARE + 0x17) // GREEN in PALLET House 3 (set on every load unless home)
#define FLAG_HOENN_GREEN_TRADED         (HOENN_23_FLAGS_SPARE + 0x18) // her DITTO trade is done (traded-mon slot 19)
#define FLAG_HOENN_GREEN_MOM_TOLD       (HOENN_23_FLAGS_SPARE + 0x19) // her mother told you about the daughter who left
#define FLAG_HOENN_GREEN_HOMECOMING     (HOENN_23_FLAGS_SPARE + 0x1A) // the reunion with her mother has played
// Part C: her ties to the people around her (BLUE's visit, OAK, ETHAN or LYRA,
// BRENDAN's call). The other ties are hint lines and one-line hooks.
#define FLAG_HOENN_GREEN_BLUE_SCENE     (HOENN_23_FLAGS_SPARE + 0x1B) // BLUE's visit to her house has played
#define FLAG_HOENN_HIDE_GREEN_BLUE      (HOENN_23_FLAGS_SPARE + 0x1C) // BLUE in PALLET House 3 (only during his visit)
#define FLAG_HOENN_GREEN_NEIGHBOR_NOTE  (HOENN_23_FLAGS_SPARE + 0x1D) // ETHAN or LYRA asked about the note in OAK's files
#define FLAG_HOENN_GREEN_OAK_TOLD       (HOENN_23_FLAGS_SPARE + 0x1E) // OAK told you she used to read his notes
#define FLAG_HOENN_CALL_GREEN_HOME      (HOENN_23_FLAGS_SPARE + 0x1F) // BRENDAN's call once she's home (HOENN_CALL_GREEN_HOME)
#define FLAG_HOENN_WEEKLY_GREEN_BATTLE  (HOENN_23_KANTO_WEEKLY + 0x16) // beat GREEN at home this week
#define FLAG_HOENN_WEEKLY_GREEN_RUMOR   (HOENN_23_KANTO_WEEKLY + 0x17) // she told you this week's rumor
#define VAR_HOENN_VS_SEEKER_WINS        (HOENN_23_VARS_SPARE + 0x07)  // rematches won (the last shared/Kanto spare var)
// "Beaten in a rematch at least once", a bit per regular rematch slot (REMATCH_*,
// 0-75; slots never move). Five vars from the END of the Hoenn stories' spare
// vars (HOENN_23_HOENN_VARS_SPARE + 0x0B..0x0F, 0x717B-0x717F): the Hoenn
// thread takes its vars from +0x00 up and must stop at +0x0A.
#define VAR_HOENN_VS_SEEKER_BEATEN_0    (HOENN_23_VARS_SPARE + 0x08 + 0x0B)
#define HOENN_VS_SEEKER_BEATEN_VARS     5
#define VAR_HOENN_TRADE_BONDS_LO        (HOENN_23_VARS_SPARE + 0x03) // 2 bits a slot (slots 0-7): how close you were (HOENN_TRADE_BOND_*)
#define VAR_HOENN_TRADE_BONDS_HI        (HOENN_23_VARS_SPARE + 0x04) // slots 8-15
#define VAR_HOENN_TRADE_SPECIES_JASMINE (HOENN_23_VARS_SPARE + 0x05) // what you gave JASMINE for RUSTY (she takes anything)
#define VAR_HOENN_TRADE_SPECIES_JESSICA (HOENN_23_VARS_SPARE + 0x06) // what you gave JESSICA for a TAUROS (same)

// Bond, from the Pokémon's friendship when you handed it over. 0 also means
// "not recorded" (a trade made before this change), which reads as fond.
#define HOENN_TRADE_BOND_NONE   0
#define HOENN_TRADE_BOND_FAINT  1 // friendship under 70
#define HOENN_TRADE_BOND_FOND   2 // 70-169
#define HOENN_TRADE_BOND_CLOSE  3 // 170 and up

// Trade slots. 0-12 have a saved nickname (HOENN_TRADE_NAMES_SB1 + _SB3);
// KENYA and SHUCKIE belong to someone else, so their names can't change.
#define HOENN_TRADE_SLOT_ONIX      0  // VIOLET, RUDY: your BELLSPROUT
#define HOENN_TRADE_SLOT_MACHOP    1  // GOLDENROD DEPT. STORE 6F, JOSE: DROWZEE
#define HOENN_TRADE_SLOT_VOLTORB   2  // OLIVINE, TIM: KRABBY
#define HOENN_TRADE_SLOT_STEELIX   3  // OLIVINE GYM, JASMINE: anything
#define HOENN_TRADE_SLOT_MR_MIME   4  // BLACKTHORN, EMY: DODRIO
#define HOENN_TRADE_SLOT_MAGNETON  5  // POWER PLANT, LORENZO: DUGTRIO
#define HOENN_TRADE_SLOT_HAUNTER   6  // PEWTER POKéMON CENTER, MONDO: XATU
#define HOENN_TRADE_SLOT_BONSLY    7  // PEWTER GYM, BROCK: RHYHORN
#define HOENN_TRADE_SLOT_TAUROS    8  // MELEMELE, JESSICA: anything
#define HOENN_TRADE_SLOT_SEEDOT    9  // RUSTBORO: RALTS
#define HOENN_TRADE_SLOT_PLUSLE    10 // FORTREE: VOLBEAT
#define HOENN_TRADE_SLOT_HORSEA    11 // PACIFIDLOG: BAGON
#define HOENN_TRADE_SLOT_MEOWTH    12 // BATTLE FRONTIER lounge: SKITTY
#define HOENN_TRADE_SLOT_KENYA     13 // ROUTE 31's sleepy man: the SPEAROW you delivered
#define HOENN_TRADE_SLOT_SHUCKIE   14 // CIANWOOD, KIRK: the SHUCKLE you gave back
// Plan part 5 trades (Dec 20): named too, in SaveBlock1's tail (hoennTradeNames2).
#define HOENN_TRADE_SLOT_MAGIKARP  15 // VERMILION, the FISHING DUDE: GOLDEEN
#define HOENN_TRADE_SLOT_CORPHISH  16 // RUSTBORO House 3, the old man: LOTAD
#define HOENN_TRADE_SLOT_LUVDISC   17 // SOOTOPOLIS House 4: WAILMER
#define HOENN_TRADE_SLOT_HOOTHOOT  18 // VIOLET House 2, the food-name LASS: SPEAROW
#define HOENN_TRADE_SLOT_DITTO     19 // PALLET House 3, GREEN: CLEFAIRY
#define HOENN_TRADE_SLOTS          20
#define HOENN_TRADE_NAMED_SLOTS    13 // slots 0-12 (the first block of names)
#define HOENN_TRADE_EXTRA_FIRST    15 // slots 15-19 (the second block)
#define HOENN_TRADE_EXTRA_SLOTS    5

// Their done flags: the top of the Kanto stories block (the errand generator
// stops at +0xFB). Each trade can be made once.
#define FLAG_HOENN_TRADE_MAGIKARP_DONE  (HOENN_23_KANTO_FLAGS + 0xFC)
#define FLAG_HOENN_TRADE_CORPHISH_DONE  (HOENN_23_KANTO_FLAGS + 0xFD)
#define FLAG_HOENN_TRADE_LUVDISC_DONE   (HOENN_23_KANTO_FLAGS + 0xFE)
#define FLAG_HOENN_TRADE_HOOTHOOT_DONE  (HOENN_23_KANTO_FLAGS + 0xFF)

// Errands (Dec 19, region content plan): generated flag names and ids.
#include "constants/hoenn_errands.h"

// The Sinnoh visitors (Dec 20): their own save block.
#include "constants/hoenn_events_sinnoh.h"
#include "constants/hoenn_events_orbs.h"

// WALLY and the MOSSDEEP launch (H18-H23, Dec 23): their own row of numbers.
#include "constants/hoenn_events_wally.h"
// CELEBI and the forest of the past (Dec 23).
#include "constants/hoenn_past_forest.h"
// TEAM AQUA and TEAM MAGMA's stories, H70 to H75 (Dec 23).
#include "constants/hoenn_events_teams.h"

// How someone leaves (VAR_0x8005 for HoennSeek_EventScript_LeaveOffScreen,
// data/scripts/hoenn_leave.inc).
#define HOENN_LEAVE_WALK   0
#define HOENN_LEAVE_RUN    1
#define HOENN_LEAVE_FLY    2 // up off the top of the screen, over trees and roofs
#define HOENN_LEAVE_FLOAT  3 // the same, slowly

#endif // GUARD_CONSTANTS_HOENN_EVENTS_2_3_H
