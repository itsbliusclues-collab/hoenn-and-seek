#ifndef GUARD_CONSTANTS_HOENN_EVENTS_WALLY_H
#define GUARD_CONSTANTS_HOENN_EVENTS_WALLY_H

// Hoenn & Seek 2.3, Hoenn stories H18-H23 (Dec 23): WALLY's way home and the
// MOSSDEEP launch. The code is src/hoenn_stories_wally.c, the scenes are
// data/scripts/hoenn_stories_wally.inc.
//
// The numbers are this part's row in hoenn-docs/last-content-plan.md: flags
// 0x264C-0x266A (2.2's shared block, all 31 used), vars 0x7166-0x7167, daily
// 0x2AAC-0x2AAF, weekly 0x2AEA-0x2AEC. They're saved, so never renumber them.
// Included by constants/hoenn_events_2_3.h, which has the blocks' bases.

#define HOENN_WALLY_FLAGS  (HOENN_22_FLAGS_SHARED + 0x0C)
#define HOENN_WALLY_DAILY  (HOENN_23_HOENN_DAILY + 0x14)
#define HOENN_WALLY_WEEKLY (HOENN_23_HOENN_WEEKLY + 0x12)

// ---- H18-H20: WALLY's way --------------------------------------------------
// One var runs all three. It starts once you've beaten him at VICTORY ROAD
// (TRAINER_WALLY_VR_2); until then he's Emerald's WALLY.
#define VAR_HOENN_STORY_WALLY (HOENN_23_HOENN_VARS + 0x16)
#define HOENN_WALLY_NONE      0  // at the lab, wants to visit his parents
#define HOENN_WALLY_AT_WANDAS 1  // H18: waiting at his cousin WANDA's house
#define HOENN_WALLY_TUNNEL    2  // waiting (or walking with you) in RUSTURF TUNNEL
#define HOENN_WALLY_ROAD      3  // outside PETALBURG, wants a battle
#define HOENN_WALLY_AT_HOME   4  // at his parents' door: the family scene plays as you come in
#define HOENN_WALLY_TOLD_THEM 5  // H18 done, back at the lab; H19 can start (his mother)
#define HOENN_WALLY_REMEDY    6  // H19: his mother wants LAVARIDGE's remedy
#define HOENN_WALLY_HERBALIST 7  // the herbalist needs the herb and the steam
#define HOENN_WALLY_BREWED    8  // the remedy is in your BAG (no item: the story carries it)
#define HOENN_WALLY_BREATHES  9  // H19 done; H20's call comes on a later day
#define HOENN_WALLY_CALLED    10 // H20: in VICTORY ROAD B1F, under the first ladder
#define HOENN_WALLY_MET       11 // at VICTORY ROAD's far end
#define HOENN_WALLY_WON       12 // H20 done: he lives in EVER GRANDE's POKéMON CENTER

#define FLAG_HOENN_WALLY_FOLLOWING     (HOENN_WALLY_FLAGS + 0x00) // walking behind you in RUSTURF TUNNEL
#define FLAG_HOENN_HIDE_WALLY_TUNNEL   (HOENN_WALLY_FLAGS + 0x01) // by the VERDANTURF entrance
#define FLAG_HOENN_HIDE_WALLY_SCENE    (HOENN_WALLY_FLAGS + 0x02) // his object for the exit scene (addobject)
#define FLAG_HOENN_HIDE_WALLY_WHISMUR  (HOENN_WALLY_FLAGS + 0x03) // the WHISMUR that scares him (addobject)
#define FLAG_HOENN_HIDE_WALLY_ROAD     (HOENN_WALLY_FLAGS + 0x04) // ROUTE 104, by PETALBURG
#define FLAG_HOENN_HIDE_WALLY_HOME     (HOENN_WALLY_FLAGS + 0x05) // his parents' house
#define FLAG_HOENN_WALLY_BELL          (HOENN_WALLY_FLAGS + 0x06) // you have the SOOTHE BELL
#define FLAG_HOENN_HIDE_REMEDY_HERB    (HOENN_WALLY_FLAGS + 0x07) // the herb on ROUTE 119 (after rain)
#define FLAG_HOENN_REMEDY_HERB         (HOENN_WALLY_FLAGS + 0x08) // picked it
#define FLAG_HOENN_REMEDY_STEAM        (HOENN_WALLY_FLAGS + 0x09) // a jar of the spring's steam
#define FLAG_HOENN_HIDE_SPRING_FILM    (HOENN_WALLY_FLAGS + 0x0A) // the CAMERUPT and the director in LAVARIDGE's spring
#define FLAG_HOENN_HIDE_WALLY_HALFWAY  (HOENN_WALLY_FLAGS + 0x0B) // him and his GARDEVOIR, VICTORY ROAD B1F
#define FLAG_HOENN_HIDE_WALLY_CENTER   (HOENN_WALLY_FLAGS + 0x0C) // EVER GRANDE's POKéMON CENTER
#define FLAG_HOENN_CALL_WALLY          (HOENN_WALLY_FLAGS + 0x0D) // his H20 call rang (HOENN_CALL_WALLY)

// Set when a step ends for the day: the call waits for the next one.
#define FLAG_HOENN_DAILY_WALLY  (HOENN_WALLY_DAILY + 0x00)
#define FLAG_HOENN_WEEKLY_WALLY (HOENN_WALLY_WEEKLY + 0x00) // had this week's prize for beating him

// ---- H21-H23: the MOSSDEEP launch ------------------------------------------
#define FLAG_HOENN_GULLS_TOLD        (HOENN_WALLY_FLAGS + 0x0E) // H21: the scientist asked you
#define FLAG_HOENN_HIDE_GULLS_FRONT  (HOENN_WALLY_FLAGS + 0x0F) // each WINGULL pair, gone for good once coaxed off
#define FLAG_HOENN_HIDE_GULLS_CLIFF  (HOENN_WALLY_FLAGS + 0x10)
#define FLAG_HOENN_HIDE_GULLS_BACK   (HOENN_WALLY_FLAGS + 0x11)
#define FLAG_HOENN_GULLS_DONE        (HOENN_WALLY_FLAGS + 0x12) // STAR PIECE
#define FLAG_HOENN_LUNATONE_FOLLOWING (HOENN_WALLY_FLAGS + 0x13) // H22: it floats behind you, until dawn
#define FLAG_HOENN_HIDE_LUNATONE_2F  (HOENN_WALLY_FLAGS + 0x14)
#define FLAG_HOENN_HIDE_LUNATONE_FALLS (HOENN_WALLY_FLAGS + 0x15) // its object for METEOR FALLS' scene (addobject)
#define FLAG_HOENN_LUNATONE_HOME     (HOENN_WALLY_FLAGS + 0x16) // back in METEOR FALLS
#define FLAG_HOENN_LUNATONE_STONE    (HOENN_WALLY_FLAGS + 0x17) // you have its MOON STONE
#define FLAG_HOENN_LUNATONE_TM       (HOENN_WALLY_FLAGS + 0x18) // you have TM120 SIGNAL BEAM
#define FLAG_HOENN_LAUNCH_TOLD       (HOENN_WALLY_FLAGS + 0x19) // H23: the scientist needs two parts
#define FLAG_HOENN_LAUNCH_BATTERY    (HOENN_WALLY_FLAGS + 0x1A) // WATTSON's battery
#define FLAG_HOENN_LAUNCH_CHIP       (HOENN_WALLY_FLAGS + 0x1B) // DEVON's guidance chip
#define FLAG_HOENN_LAUNCH_READY      (HOENN_WALLY_FLAGS + 0x1C) // both handed in
#define FLAG_HOENN_HIDE_LAUNCH_CROWD (HOENN_WALLY_FLAGS + 0x1D) // everyone outside on launch day
#define FLAG_HOENN_LAUNCH_DONE       (HOENN_WALLY_FLAGS + 0x1E) // you've seen the first one; COMET SHARD

// The week (VAR_HOENN_WEEK_SEEN) of the first launch: every fourth week after
// it has another.
#define VAR_HOENN_LAUNCH_WEEK (HOENN_23_HOENN_VARS + 0x17)
#define HOENN_LAUNCH_WEEKS    4

#define FLAG_HOENN_DAILY_LAUNCH_PARTS  (HOENN_WALLY_DAILY + 0x01) // handed the parts in today: not launching today
#define FLAG_HOENN_DAILY_LAUNCH_SIGNAL (HOENN_WALLY_DAILY + 0x02) // launched today: DEOXYS's signal counts double tonight (sNightlyFlags)
#define FLAG_HOENN_WEEKLY_LAUNCH       (HOENN_WALLY_WEEKLY + 0x01) // seen this week's launch
#define FLAG_HOENN_WEEKLY_LAUNCH_CALL  (HOENN_WALLY_WEEKLY + 0x02) // MAY has called about this week's

#endif // GUARD_CONSTANTS_HOENN_EVENTS_WALLY_H
