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

// ==== Hoenn stories ======================================================
// (each story line's PR adds its flags here)

#endif // GUARD_CONSTANTS_HOENN_EVENTS_2_3_H
