// Hoenn & Seek (Dec 23): CELEBI and the forest of the past
// (data/scripts/hoenn_past_forest.inc has the story and how it fits together).
// The flags are 2.0's HOENN_FLAGS_SPARE + 0x50-0x5F, the var one of 2.3's spares.
#ifndef GUARD_CONSTANTS_HOENN_PAST_FOREST_H
#define GUARD_CONSTANTS_HOENN_PAST_FOREST_H

#define HOENN_PAST_FOREST_FLAGS         (HOENN_FLAGS_SPARE + 0x50) // 0x22E0, 16

// Hidden objects, in the old forest
#define FLAG_HOENN_HIDE_PAST_LIGHT      (HOENN_PAST_FOREST_FLAGS + 0x00) // the green light you follow
#define FLAG_HOENN_HIDE_PAST_CELEBI     (HOENN_PAST_FOREST_FLAGS + 0x01) // CELEBI in the ring of sun
#define FLAG_HOENN_HIDE_PAST_CARPENTER  (HOENN_PAST_FOREST_FLAGS + 0x02) // the carpenter, once he catches up with you there

// This trip (all cleared when CELEBI takes you)
#define FLAG_HOENN_PAST_MET             (HOENN_PAST_FOREST_FLAGS + 0x03) // the carpenter's scene has played, and the light is out
#define FLAG_HOENN_PAST_HALFWAY         (HOENN_PAST_FOREST_FLAGS + 0x04) // the light waited for you halfway
#define FLAG_HOENN_PAST_LOST            (HOENN_PAST_FOREST_FLAGS + 0x05) // you lost the light: on the next load he says so
#define FLAG_HOENN_PAST_WRONG_TURN      (HOENN_PAST_FOREST_FLAGS + 0x06) // a wrong turn: on the next load you're told
#define FLAG_HOENN_PAST_INSIDE          (HOENN_PAST_FOREST_FLAGS + 0x07) // you're there now (the journal)

// Coming home: which scene waits at the shrine on the next load
#define FLAG_HOENN_PAST_BACK_CAUGHT     (HOENN_PAST_FOREST_FLAGS + 0x08) // you caught CELEBI: the shrine, then KURT
#define FLAG_HOENN_PAST_BACK_GONE       (HOENN_PAST_FOREST_FLAGS + 0x09) // you didn't: another dawn
#define FLAG_HOENN_PAST_BACK_OVER       (HOENN_PAST_FOREST_FLAGS + 0x0A) // you didn't, and this run never can (ONE TYPE)

#define FLAG_HOENN_PAST_FOREST_DONE     (HOENN_PAST_FOREST_FLAGS + 0x0B) // you've been, and KURT has heard about it
#define FLAG_HOENN_CALL_PAST_FOREST     (HOENN_PAST_FOREST_FLAGS + 0x0C) // ETHAN or LYRA called about the glow (HOENN_CALL_PAST_FOREST)

// One trip each dawn (0x26A3, a 2.1/2.2 daily)
#define FLAG_HOENN_DAILY_PAST_FOREST    (HOENN_22_LANE_A_DAILY + 3)

// Which stop the light is at (src/hoenn_lights.c). Saved, unlike the other
// paths' VAR_TEMPs: a wrong turn reloads the map, and the light has to be
// where you left it.
#define VAR_HOENN_PAST_LIGHT            (HOENN_23_HOENN_VARS_SPARE + 0x06) // 0x7176

#endif // GUARD_CONSTANTS_HOENN_PAST_FOREST_H
