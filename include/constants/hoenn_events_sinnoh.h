// Hoenn & Seek (Dec 20): the Sinnoh visitors (hoenn-docs/sinnoh-cameos-plan.md).
//
// Their own save block (constants/hoenn_layout.h, save version 12):
//   flags 0x2B00-0x2B7F   0x2B00 + i  visitor i's hide flag (person and Pokémon)
//                         0x2B20 + i  visitor i met (talked to once)
//                         0x2B40 + i  visitor i beaten once (the first-win gift)
//                         0x2B60-0x2B6F daily   (spare)
//                         0x2B70 + i  visitor i battled this week (weekly)
//   vars  0x7180-0x7187   spare
// 32 visitors fit the event flags, 16 the weekly ones. Visitor numbers are saved
// through these flags: never renumber one, only append (src/hoenn_visitors.c).

#ifndef GUARD_CONSTANTS_HOENN_EVENTS_SINNOH_H
#define GUARD_CONSTANTS_HOENN_EVENTS_SINNOH_H

#include "constants/hoenn_layout.h"

#define HOENN_VISITOR_HIDE_FLAGS    (HOENN_SINNOH_FLAGS_START + 0x00)
#define HOENN_VISITOR_MET_FLAGS     (HOENN_SINNOH_FLAGS_START + 0x20)
#define HOENN_VISITOR_BEAT_FLAGS    (HOENN_SINNOH_FLAGS_START + 0x40)
#define HOENN_VISITOR_WEEKLY_FLAGS  (HOENN_SINNOH_WEEKLY_FLAGS_START)
#define HOENN_VISITOR_MAX           16

// Visitor numbers (part S1: JOHTO).
#define HOENN_VISITOR_MAYLENE   0
#define HOENN_VISITOR_WAKE      1
#define HOENN_VISITOR_FANTINA   2
#define HOENN_VISITOR_CANDICE   3
#define HOENN_VISITOR_AARON     4
#define HOENN_VISITOR_COUNT     5

#define FLAG_HOENN_HIDE_VISITOR_MAYLENE (HOENN_VISITOR_HIDE_FLAGS + HOENN_VISITOR_MAYLENE)
#define FLAG_HOENN_HIDE_VISITOR_WAKE    (HOENN_VISITOR_HIDE_FLAGS + HOENN_VISITOR_WAKE)
#define FLAG_HOENN_HIDE_VISITOR_FANTINA (HOENN_VISITOR_HIDE_FLAGS + HOENN_VISITOR_FANTINA)
#define FLAG_HOENN_HIDE_VISITOR_CANDICE (HOENN_VISITOR_HIDE_FLAGS + HOENN_VISITOR_CANDICE)
#define FLAG_HOENN_HIDE_VISITOR_AARON   (HOENN_VISITOR_HIDE_FLAGS + HOENN_VISITOR_AARON)

#define FLAG_HOENN_MET_VISITOR_MAYLENE  (HOENN_VISITOR_MET_FLAGS + HOENN_VISITOR_MAYLENE)
#define FLAG_HOENN_MET_VISITOR_WAKE     (HOENN_VISITOR_MET_FLAGS + HOENN_VISITOR_WAKE)
#define FLAG_HOENN_MET_VISITOR_FANTINA  (HOENN_VISITOR_MET_FLAGS + HOENN_VISITOR_FANTINA)
#define FLAG_HOENN_MET_VISITOR_CANDICE  (HOENN_VISITOR_MET_FLAGS + HOENN_VISITOR_CANDICE)
#define FLAG_HOENN_MET_VISITOR_AARON    (HOENN_VISITOR_MET_FLAGS + HOENN_VISITOR_AARON)

#define FLAG_HOENN_BEAT_VISITOR_MAYLENE (HOENN_VISITOR_BEAT_FLAGS + HOENN_VISITOR_MAYLENE)
#define FLAG_HOENN_BEAT_VISITOR_WAKE    (HOENN_VISITOR_BEAT_FLAGS + HOENN_VISITOR_WAKE)
#define FLAG_HOENN_BEAT_VISITOR_FANTINA (HOENN_VISITOR_BEAT_FLAGS + HOENN_VISITOR_FANTINA)
#define FLAG_HOENN_BEAT_VISITOR_CANDICE (HOENN_VISITOR_BEAT_FLAGS + HOENN_VISITOR_CANDICE)
#define FLAG_HOENN_BEAT_VISITOR_AARON   (HOENN_VISITOR_BEAT_FLAGS + HOENN_VISITOR_AARON)

// specialvar HoennVisitorTalkState answers:
#define HOENN_VISITOR_TALK_FIRST     0 // never talked to: their introduction
#define HOENN_VISITOR_TALK_AGAIN     1 // met, no battle yet (before the Johto title)
#define HOENN_VISITOR_TALK_CHALLENGE 2 // a battle is on offer this week
#define HOENN_VISITOR_TALK_DONE      3 // battled this week

// callnative HoennSeek_VisitorText, .byte HOENN_VISITOR_TEXT_*:
#define HOENN_VISITOR_TEXT_FIRST     0
#define HOENN_VISITOR_TEXT_AGAIN     1
#define HOENN_VISITOR_TEXT_CHALLENGE 2
#define HOENN_VISITOR_TEXT_WON       3 // after the first win, with the gift
#define HOENN_VISITOR_TEXT_REMATCH   4 // after a later win
#define HOENN_VISITOR_TEXT_DONE      5 // battled this week
#define HOENN_VISITOR_TEXT_NO        6 // you said NO
#define HOENN_VISITOR_TEXT_COUNT     7

#endif // GUARD_CONSTANTS_HOENN_EVENTS_SINNOH_H
