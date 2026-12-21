// Hoenn & Seek (Dec 20): the Sinnoh visitors (hoenn-docs/sinnoh-cameos-plan.md).
//
// SINNOH's GYM LEADERS and ELITE FOUR come over on their days off. Each visitor
// stands in one place with their partner Pokémon beside them, on certain days at
// certain times of day (sVisitors). Before you hold JOHTO's title they only talk;
// after it, each offers a battle once a week, and the first win earns a gift.
//
// Part S1 is the engine and JOHTO's five: MAYLENE in CIANWOOD (with CHUCK, her
// teacher in the anime's spirit), CRASHER WAKE at the LAKE OF RAGE, FANTINA at
// ECRUTEAK's dance teacher's house, CANDICE in MAHOGANY on her way to the ICE PATH, and
// AARON at the NATIONAL PARK on Bug-Catching Contest days.
//
// State (constants/hoenn_events_sinnoh.h, the Sinnoh save block):
//   HIDE + i    the visitor and their Pokémon are away (set on every map load)
//   MET + i     you've talked to them once
//   BEAT + i    you've won once and got their gift
//   WEEKLY + i  battled this week (cleared when a new week starts)
// Visitor numbers are saved through these flags: append new visitors, never
// renumber one.
//
// Scripts and every line are in data/scripts/hoenn_visitors.inc. The person runs
// HoennSeek_EventScript_Visitor<Name> (sets VAR_0x8004, then the shared talk
// script); the Pokémon runs HoennSeek_EventScript_VisitorMon.

#include "global.h"
#include "event_data.h"
#include "hoenn.h"
#include "rtc.h"
#include "script.h"
#include "battle.h"
#include "battle_setup.h"
#include "data.h"
#include "constants/battle.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/opponents.h"
#include "constants/rtc.h"
#include "constants/hoenn_events.h"
#include "constants/hoenn_events_2_3.h"

#define DAY(d)   (1 << HOENN_##d)
#define TIMES(t) (1 << TIME_##t)

struct HoennVisitor
{
    u16 trainerId;
    u16 rewardItem;
    u8 days;          // bit per weekday, HOENN_SUNDAY = bit 0
    u8 times;         // bit per TIME_* (rtc.h)
    const u8 *texts[HOENN_VISITOR_TEXT_COUNT];
};

#define VISITOR_TEXTS(name) {                         \
    HoennSeek_Text_Visitor##name##First,              \
    HoennSeek_Text_Visitor##name##Again,              \
    HoennSeek_Text_Visitor##name##Challenge,          \
    HoennSeek_Text_Visitor##name##Won,                \
    HoennSeek_Text_Visitor##name##Rematch,            \
    HoennSeek_Text_Visitor##name##Done,               \
    HoennSeek_Text_Visitor##name##No,                 \
}

#define VISITOR_TEXT_DECLS(name)                              \
    extern const u8 HoennSeek_Text_Visitor##name##First[];    \
    extern const u8 HoennSeek_Text_Visitor##name##Again[];    \
    extern const u8 HoennSeek_Text_Visitor##name##Challenge[];\
    extern const u8 HoennSeek_Text_Visitor##name##Won[];      \
    extern const u8 HoennSeek_Text_Visitor##name##Rematch[];  \
    extern const u8 HoennSeek_Text_Visitor##name##Done[];     \
    extern const u8 HoennSeek_Text_Visitor##name##No[];

VISITOR_TEXT_DECLS(Maylene)
VISITOR_TEXT_DECLS(Wake)
VISITOR_TEXT_DECLS(Fantina)
VISITOR_TEXT_DECLS(Candice)
VISITOR_TEXT_DECLS(Aaron)

static const struct HoennVisitor sVisitors[HOENN_VISITOR_COUNT] =
{
    // MAYLENE trains with CHUCK's students at dawn, like she does at VEILSTONE.
    [HOENN_VISITOR_MAYLENE] = {
        .trainerId = TRAINER_GABRIELLE_2, .rewardItem = ITEM_FOCUS_SASH,
        .days = DAY(MONDAY) | DAY(WEDNESDAY) | DAY(FRIDAY),
        .times = TIMES(MORNING) | TIMES(DAY),
        .texts = VISITOR_TEXTS(Maylene),
    },
    // CRASHER WAKE wants to see the lake that made a GYARADOS red.
    [HOENN_VISITOR_WAKE] = {
        .trainerId = TRAINER_GABRIELLE_3, .rewardItem = ITEM_CHOICE_BAND,
        .days = DAY(TUESDAY) | DAY(SATURDAY),
        .times = TIMES(DAY) | TIMES(EVENING),
        .texts = VISITOR_TEXTS(Wake),
    },
    // FANTINA watches the dance teacher's students, evenings and nights only, in
    // the teacher's house (the DANCE THEATER had no palette or object to spare).
    // Not on weekends, when MORTY's chain can bring him to that house, and not on
    // FRIDAY, the KIMONO GIRLS' festival night.
    [HOENN_VISITOR_FANTINA] = {
        .trainerId = TRAINER_GABRIELLE_4, .rewardItem = ITEM_DUSK_STONE,
        .days = DAY(TUESDAY) | DAY(THURSDAY),
        .times = TIMES(EVENING) | TIMES(NIGHT),
        .texts = VISITOR_TEXTS(Fantina),
    },
    // CANDICE stops in MAHOGANY on the way to the ICE PATH, any time but night.
    [HOENN_VISITOR_CANDICE] = {
        .trainerId = TRAINER_GABRIELLE_5, .rewardItem = ITEM_ICY_ROCK,
        .days = DAY(WEDNESDAY) | DAY(SATURDAY) | DAY(SUNDAY),
        .times = TIMES(MORNING) | TIMES(DAY) | TIMES(EVENING),
        .texts = VISITOR_TEXTS(Candice),
    },
    // AARON comes for the Bug-Catching Contest (TUESDAY, THURSDAY, SATURDAY).
    [HOENN_VISITOR_AARON] = {
        .trainerId = TRAINER_THALIA_2, .rewardItem = ITEM_BRIGHT_POWDER,
        .days = DAY(TUESDAY) | DAY(THURSDAY) | DAY(SATURDAY),
        .times = TIMES(MORNING) | TIMES(DAY),
        .texts = VISITOR_TEXTS(Aaron),
    },
};

STATIC_ASSERT(HOENN_VISITOR_COUNT <= HOENN_VISITOR_MAX, HoennVisitorCount);
STATIC_ASSERT(HOENN_VISITOR_WEEKLY_FLAGS + HOENN_VISITOR_MAX - 1 <= HOENN_SINNOH_WEEKLY_FLAGS_END, HoennVisitorWeekly);

static bool32 VisitorOutNow(const struct HoennVisitor *v)
{
    u32 time = GetTimeOfDay();
    // A night belongs to the weekday it started on (HoennNightWeekday).
    u32 weekday = (time == TIME_NIGHT) ? HoennNightWeekday() : GetDayOfWeek();

    return (v->days & (1 << weekday)) && (v->times & (1 << time));
}

// On every map load (from HoennUpdateStories): who is out today.
void HoennUpdateVisitors(void)
{
    u32 i;

    for (i = 0; i < HOENN_VISITOR_COUNT; i++)
    {
        if (VisitorOutNow(&sVisitors[i]))
            FlagClear(HOENN_VISITOR_HIDE_FLAGS + i);
        else
            FlagSet(HOENN_VISITOR_HIDE_FLAGS + i);
    }
}

static s32 VisitorOfTrainer(u32 trainerId)
{
    u32 i;

    for (i = 0; i < HOENN_VISITOR_COUNT; i++)
        if (sVisitors[i].trainerId == trainerId)
            return i;
    return -1;
}

// src/hoenn_stories.c: visitors use the story trainers' progress ladder, never
// below the levels in their party file.
bool32 HoennIsVisitorTrainer(const struct Trainer *trainer)
{
    u32 i;

    for (i = 0; i < HOENN_VISITOR_COUNT; i++)
        if (GetTrainerStructFromId(sVisitors[i].trainerId) == trainer)
            return TRUE;
    return FALSE;
}

static u32 ScriptVisitor(void)
{
    u32 i = VarGet(VAR_0x8004);
    return i < HOENN_VISITOR_COUNT ? i : 0;
}

// specialvar VAR_RESULT, HoennVisitorTalkState (VAR_0x8004 = visitor):
// HOENN_VISITOR_TALK_*. The first talk also marks them met.
u16 HoennVisitorTalkState(void)
{
    u32 i = ScriptVisitor();

    if (!FlagGet(HOENN_VISITOR_MET_FLAGS + i))
    {
        FlagSet(HOENN_VISITOR_MET_FLAGS + i);
        return HOENN_VISITOR_TALK_FIRST;
    }
    if (!FlagGet(FLAG_SYS_GAME_CLEAR))
        return HOENN_VISITOR_TALK_AGAIN;
    if (FlagGet(HOENN_VISITOR_WEEKLY_FLAGS + i))
        return HOENN_VISITOR_TALK_DONE;
    return HOENN_VISITOR_TALK_CHALLENGE;
}

// callnative HoennSeek_VisitorText, .byte HOENN_VISITOR_TEXT_*: data[0] = that
// line of visitor VAR_0x8004 (for callstd MSGBOX_*, like the friends).
void HoennSeek_VisitorText(struct ScriptContext *ctx)
{
    u32 which = ScriptReadByte(ctx);

    if (which >= HOENN_VISITOR_TEXT_COUNT)
        which = HOENN_VISITOR_TEXT_AGAIN;
    ctx->data[0] = (uintptr_t)sVisitors[ScriptVisitor()].texts[which];
}

// specialvar VAR_RESULT, HoennVisitorBattleEnded: after the battle (a loss
// whites out and never gets here). Puts the visitor back in VAR_0x8004 and their
// gift in VAR_0x8005, marks the week, and answers 2 for a first win (give the
// gift, then special HoennVisitorSetBeaten), 1 for a later win, 0 otherwise.
u16 HoennVisitorBattleEnded(void)
{
    s32 i = VisitorOfTrainer(TRAINER_BATTLE_PARAM.opponentA);

    if (i < 0 || gBattleOutcome != B_OUTCOME_WON)
        return 0;
    gSpecialVar_0x8004 = i;
    gSpecialVar_0x8005 = sVisitors[i].rewardItem;
    FlagSet(HOENN_VISITOR_WEEKLY_FLAGS + i);
    return FlagGet(HOENN_VISITOR_BEAT_FLAGS + i) ? 1 : 2;
}

// special HoennVisitorSetBeaten: the gift is in the BAG (VAR_0x8004 = visitor).
void HoennVisitorSetBeaten(void)
{
    FlagSet(HOENN_VISITOR_BEAT_FLAGS + ScriptVisitor());
}
