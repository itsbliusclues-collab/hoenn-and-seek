#ifndef GUARD_CONSTANTS_HOENN_EVENTS_ORBS_H
#define GUARD_CONSTANTS_HOENN_EVENTS_ORBS_H

// Hoenn & Seek 2.3 H69: the stolen ORBS (src/hoenn_stories_orbs.c). RAYQUAZA's
// story and H76 (the MANAPHY temple) take the rest of these ranges.
//
//   event flags 0x24E4-0x24FF (2.2 lane A's block, free since 2.2)
//   vars        0x7172-0x7173
//   daily       0x26A8-0x26AB      weekly 0x26E0-0x26E3
//
// Included from constants/hoenn_events_2_3.h. The numbers were reserved in
// hoenn-docs/last-content-plan.md, because eight parts were built at once.

#define HOENN_ORBS_FLAGS 0x24E4 // 28

#define FLAG_HOENN_ORBS_LEGACY          (HOENN_ORBS_FLAGS + 0x00) // you had the ORBS before this story: the thieves cut copies
#define FLAG_HOENN_ORBS_RED_BACK        (HOENN_ORBS_FLAGS + 0x01) // you took the RED ORB back (also hides it on its clamp)
#define FLAG_HOENN_ORBS_BLUE_BACK       (HOENN_ORBS_FLAGS + 0x02) // the BLUE ORB (also hides it on its stand)
#define FLAG_HOENN_ORBS_TOLD_TABITHA    (HOENN_ORBS_FLAGS + 0x03) // TABITHA told you about the old dig
#define FLAG_HOENN_ORBS_TOLD_CREW       (HOENN_ORBS_FLAGS + 0x04) // ROUTE 124's crew left a buoy on ROUTE 129
#define FLAG_HOENN_ORBS_BLAZE_GONE      (HOENN_ORBS_FLAGS + 0x05) // beaten: BLAZE and the dig's grunts have left
#define FLAG_HOENN_ORBS_RIPTIDE_GONE    (HOENN_ORBS_FLAGS + 0x06) // beaten: RIPTIDE and the shrine's grunts have left
#define FLAG_HOENN_CALL_ORBS_STOLEN     (HOENN_ORBS_FLAGS + 0x07) // MAY called: the ORBS are gone
#define FLAG_HOENN_CALL_ORBS_SAFE       (HOENN_ORBS_FLAGS + 0x08) // BRENDAN called: MAXIE said thank you
#define FLAG_HOENN_HIDE_ORBS_BUOY       (HOENN_ORBS_FLAGS + 0x09) // ROUTE 129's buoy (set every map load)
#define FLAG_HOENN_HIDE_ORBS_THIEVES    (HOENN_ORBS_FLAGS + 0x0A) // BLAZE and RIPTIDE at SEAFOAM (set every map load)
#define FLAG_HOENN_HIDE_ORBS_LEADERS    (HOENN_ORBS_FLAGS + 0x0B) // MAXIE and ARCHIE at SEAFOAM: only their scene shows them
#define FLAG_HOENN_HIDE_ORBS_REFORMED   (HOENN_ORBS_FLAGS + 0x0C) // BLAZE at MT. CHIMNEY, RIPTIDE in LILYCOVE (set every map load)
#define FLAG_HOENN_ORBS_REWARDED        (HOENN_ORBS_FLAGS + 0x0D) // the STAR PIECES didn't fit until now

// RAYQUAZA's story (src/hoenn_stories_sky.c)
#define FLAG_HOENN_CALL_SKY             (HOENN_ORBS_FLAGS + 0x0E) // MAY called: the WEATHER INSTITUTE is losing its mind
#define FLAG_HOENN_HIDE_PILLAR_LEADERS  (HOENN_ORBS_FLAGS + 0x0F) // MAXIE and ARCHIE outside SKY PILLAR (set every map load)
#define FLAG_HOENN_HIDE_SKY_TRIO        (HOENN_ORBS_FLAGS + 0x10) // KYOGRE, GROUDON and RAYQUAZA on its roof: only the carving's scenes show them
#define FLAG_HOENN_SKY_TOWER_SEEN       (HOENN_ORBS_FLAGS + 0x11) // RAYQUAZA came down in the EMBEDDED TOWER once

// H76, the MANAPHY temple (src/hoenn_stories_temple.c). These are the block's last.
#define FLAG_HOENN_TEMPLE_TOLD_CREW     (HOENN_ORBS_FLAGS + 0x12) // ROUTE 124's crew told you about the second shrine
#define FLAG_HOENN_TEMPLE_TOLD_RIPTIDE  (HOENN_ORBS_FLAGS + 0x13) // RIPTIDE is waiting down there: the door opens at night
#define FLAG_HOENN_TEMPLE_CRADLE_OPEN   (HOENN_ORBS_FLAGS + 0x14) // you've seen what the crown is, but not taken the EGG yet
#define FLAG_HOENN_TEMPLE_GOT_EGG       (HOENN_ORBS_FLAGS + 0x15)
#define FLAG_HOENN_CALL_TEMPLE          (HOENN_ORBS_FLAGS + 0x16) // BRENDAN called: jumping WAILMER
#define FLAG_HOENN_HIDE_TEMPLE_LIGHT    (HOENN_ORBS_FLAGS + 0x17) // the light over ROUTE 129's door (set every map load)
#define FLAG_HOENN_HIDE_TEMPLE_RIPTIDE  (HOENN_ORBS_FLAGS + 0x18) // RIPTIDE by the crown (set every map load)
#define FLAG_HOENN_HIDE_HIDEOUT_RIPTIDE (HOENN_ORBS_FLAGS + 0x19) // RIPTIDE in LILYCOVE (set every map load)
#define FLAG_HOENN_TEMPLE_TOLD_ARCHIE   (HOENN_ORBS_FLAGS + 0x1A) // ARCHIE has said how proud he is
#define FLAG_HOENN_TEMPLE_PRINCE_SHOWN  (HOENN_ORBS_FLAGS + 0x1B) // RIPTIDE has met MANAPHY

#define FLAG_HOENN_DAILY_SKY_CHART 0x26A8 // the WEATHER INSTITUTE's scientist showed you the chart today
#define FLAG_HOENN_DAILY_ORBS_OVER 0x26A9 // the ORB story ended today: H76 starts tomorrow

#define VAR_HOENN_ORBS_STATE 0x7172
#define HOENN_ORBS_NOT_STARTED 0
#define HOENN_ORBS_HUNT        1 // both halves are open, in either order
#define HOENN_ORBS_SEAFOAM     2 // both ORBS back; MAXIE and ARCHIE left for SEAFOAM
#define HOENN_ORBS_STORM       3 // you've seen the split sky over ROUTES 19 and 20
#define HOENN_ORBS_DONE        6 // 4 and 5 are free (H72 treats 1 to 5 as "running")

#define VAR_HOENN_SKY_STATE 0x7173 // the states are explained in src/hoenn_stories_sky.c
#define HOENN_SKY_NOT_STARTED 0
#define HOENN_SKY_RESTLESS    1
#define HOENN_SKY_SHOWN       2
#define HOENN_SKY_WEST        3
#define HOENN_SKY_ENDING      4
#define HOENN_SKY_OWED        5
#define HOENN_SKY_DONE        6

#endif // GUARD_CONSTANTS_HOENN_EVENTS_ORBS_H
