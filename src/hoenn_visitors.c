// Hoenn & Seek (Dec 20): the Sinnoh visitors (hoenn-docs/sinnoh-cameos-plan.md).
//
// SINNOH's GYM LEADERS and ELITE FOUR come over on their days off. Each visitor
// stands in one place with their partner Pokémon beside them, on certain days at
// certain times of day (sVisitors). Before you hold JOHTO's title they only talk;
// after it, each offers a battle once a week, and the first win earns a gift.
//
// Part S1 was the engine and JOHTO's five: MAYLENE in CIANWOOD (with CHUCK, her
// teacher in the anime's spirit), CRASHER WAKE at the LAKE OF RAGE, FANTINA at
// ECRUTEAK's dance teacher's house, CANDICE in MAHOGANY on her way to the ICE PATH, and
// AARON at the NATIONAL PARK on Bug-Catching Contest days.
// Part S2 adds KANTO's three (ROARK at the PEWTER MUSEUM, GARDENIA by ERIKA's
// GYM, LUCIAN by SABRINA's) and HOENN's two (BYRON in RUSTBORO, BERTHA at
// LAVARIDGE's hot springs). Each region's visitors battle once you hold that
// region's title (gate). With the VS. SEEKER in the BAG, a visitor you've
// beaten once battles again once a day after the week's battle.
//
// State (constants/hoenn_events_sinnoh.h, the Sinnoh save block):
//   HIDE + i    the visitor and their Pokémon are away (set on every map load)
//   MET + i     you've talked to them once
//   BEAT + i    you've won once and got their gift
//   MENTION + i a local character has told you about them (data/scripts)
//   DAILY + i   battled today through the VS. SEEKER (cleared every day)
//   WEEKLY + i  battled this week (cleared when a new week starts)
// Visitor numbers are saved through these flags: append new visitors, never
// renumber one.
//
// Scripts and every line are in data/scripts/hoenn_visitors.inc. The person runs
// HoennSeek_EventScript_Visitor<Name> (sets VAR_0x8004, then the shared talk
// script); the Pokémon runs HoennSeek_EventScript_VisitorMon.
//
// Part S5 starts the arcs. FLINT and VOLKNER, SUNYSHORE's old friends, came
// to HOENN after WALLACE, on weekday evenings and nights. FLINT waits outside
// MAUVILLE's GAME CORNER; VOLKNER, bored as ever, tinkers with NEW MAUVILLE's
// generator (not while TEAM ELECTRIKE's pack is in it: story H39). Once you've
// beaten both, FLINT drags VOLKNER into a tag battle with him in NEW MAUVILLE
// ("the duo": two trainer slots of their own, a first-win gift of an
// ELECTIRIZER and a MAGMARIZER). On weekends VOLKNER visits KANTO's POWER
// PLANT and FANTINA VIRIDIAN's CONTEST LOBBY (Aidan: weekend spots only for
// the fan favorites), once you've met them; each has a second object with a
// hide flag of its own there.

#include "global.h"
#include "event_data.h"
#include "hoenn.h"
#include "rtc.h"
#include "script.h"
#include "battle.h"
#include "battle_setup.h"
#include "data.h"
#include "item.h"
#include "battle_transition.h"
#include "trainer_pools.h"
#include "constants/abilities.h"
#include "constants/battle.h"
#include "constants/battle_ai.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/opponents.h"
#include "constants/pokeball.h"
#include "constants/rtc.h"
#include "constants/trainers.h"
#include "constants/hoenn_events.h"
#include "constants/hoenn_events_2_3.h"
#include "constants/hoenn_phone.h"
#include "constants/maps.h"

#define DAY(d)   (1 << HOENN_##d)
#define TIMES(t) (1 << TIME_##t)

struct HoennVisitor
{
    u16 trainerId;
    u16 rewardItem;
    u8 days;          // bit per weekday, HOENN_SUNDAY = bit 0
    u8 times;         // bit per TIME_* (rtc.h)
    u16 gate;         // the flag that unlocks their battle (their region's title)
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
VISITOR_TEXT_DECLS(Roark)
VISITOR_TEXT_DECLS(Gardenia)
VISITOR_TEXT_DECLS(Lucian)
VISITOR_TEXT_DECLS(Byron)
VISITOR_TEXT_DECLS(Bertha)
VISITOR_TEXT_DECLS(Flint)
VISITOR_TEXT_DECLS(Volkner)
VISITOR_TEXT_DECLS(Cynthia)
VISITOR_TEXT_DECLS(Barry)
VISITOR_TEXT_DECLS(Palmer)
VISITOR_TEXT_DECLS(Dawn)

// CYNTHIA's RUINS OF ALPH lab lines, and SKY PILLAR's before all three titles.
extern const u8 HoennSeek_Text_VisitorWakeFirstEarly[];
extern const u8 HoennSeek_Text_VisitorCynthiaAlphFirst[];
extern const u8 HoennSeek_Text_VisitorCynthiaAlphAgain[];
extern const u8 HoennSeek_Text_VisitorCynthiaAlphPillar[];
extern const u8 HoennSeek_Text_VisitorCynthiaPillarWait[];

// The duo's own lines, said by VOLKNER while FLINT stands beside him.
extern const u8 HoennSeek_Text_VisitorDuoChallenge[];
extern const u8 HoennSeek_Text_VisitorDuoRematch[];
extern const u8 HoennSeek_Text_VisitorDuoDone[];
extern const u8 HoennSeek_Text_VisitorDuoNo[];

// VOLKNER's and FANTINA's weekend spots have their own small talk (their
// weekday lines are about MAUVILLE's generator and ECRUTEAK's dancers).
extern const u8 HoennSeek_Text_VisitorVolknerWeekendAgain[];
extern const u8 HoennSeek_Text_VisitorVolknerWeekendDone[];
extern const u8 HoennSeek_Text_VisitorVolknerWeekendNo[];
extern const u8 HoennSeek_Text_VisitorFantinaWeekendAgain[];
extern const u8 HoennSeek_Text_VisitorFantinaWeekendDone[];
extern const u8 HoennSeek_Text_VisitorFantinaWeekendNo[];

// The duo's trainer slots (data/hoenn/trainer_parties.party: 3 each).
#define DUO_VOLKNER TRAINER_LYDIA_2
#define DUO_FLINT   TRAINER_LYDIA_3

#define JOHTO_TITLE FLAG_SYS_GAME_CLEAR
#define KANTO_TITLE FLAG_IS_KANTO_CHAMPION
#define HOENN_TITLE FLAG_HOENN_STAMP_WALLACE

static const struct HoennVisitor sVisitors[HOENN_VISITOR_COUNT] =
{
    // MAYLENE trains with CHUCK's students at dawn, like she does at VEILSTONE.
    [HOENN_VISITOR_MAYLENE] = {
        .trainerId = TRAINER_GABRIELLE_2, .rewardItem = ITEM_FOCUS_SASH,
        .days = DAY(MONDAY) | DAY(WEDNESDAY) | DAY(FRIDAY),
        .times = TIMES(MORNING) | TIMES(DAY),
        .gate = JOHTO_TITLE,
        .texts = VISITOR_TEXTS(Maylene),
    },
    // CRASHER WAKE wants to see the lake that made a GYARADOS red.
    [HOENN_VISITOR_WAKE] = {
        .trainerId = TRAINER_GABRIELLE_3, .rewardItem = ITEM_CHOICE_BAND,
        .days = DAY(TUESDAY) | DAY(SATURDAY),
        .times = TIMES(DAY) | TIMES(EVENING),
        .gate = JOHTO_TITLE,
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
        .gate = JOHTO_TITLE,
        .texts = VISITOR_TEXTS(Fantina),
    },
    // CANDICE stops in MAHOGANY on the way to the ICE PATH, any time but night.
    [HOENN_VISITOR_CANDICE] = {
        .trainerId = TRAINER_GABRIELLE_5, .rewardItem = ITEM_ICY_ROCK,
        .days = DAY(WEDNESDAY) | DAY(SATURDAY) | DAY(SUNDAY),
        .times = TIMES(MORNING) | TIMES(DAY) | TIMES(EVENING),
        .gate = JOHTO_TITLE,
        .texts = VISITOR_TEXTS(Candice),
    },
    // AARON comes for the Bug-Catching Contest (TUESDAY, THURSDAY, SATURDAY).
    [HOENN_VISITOR_AARON] = {
        .trainerId = TRAINER_THALIA_2, .rewardItem = ITEM_BRIGHT_POWDER,
        .days = DAY(TUESDAY) | DAY(THURSDAY) | DAY(SATURDAY),
        .times = TIMES(MORNING) | TIMES(DAY),
        .gate = JOHTO_TITLE,
        .texts = VISITOR_TEXTS(Aaron),
    },
    // ROARK spends weekends at the PEWTER MUSEUM's fossils, with BROCK (his
    // weekend spot is the same room: the two met in the DP anime).
    [HOENN_VISITOR_ROARK] = {
        .trainerId = TRAINER_THALIA_3, .rewardItem = ITEM_WEAKNESS_POLICY,
        .days = DAY(SATURDAY) | DAY(SUNDAY),
        .times = TIMES(MORNING) | TIMES(DAY),
        .gate = KANTO_TITLE,
        .texts = VISITOR_TEXTS(Roark),
    },
    // GARDENIA waits outside ERIKA's GYM hoping for a look at her garden.
    [HOENN_VISITOR_GARDENIA] = {
        .trainerId = TRAINER_THALIA_4, .rewardItem = ITEM_BIG_ROOT,
        .days = DAY(MONDAY) | DAY(WEDNESDAY) | DAY(FRIDAY),
        .times = TIMES(MORNING) | TIMES(DAY),
        .gate = KANTO_TITLE,
        .texts = VISITOR_TEXTS(Gardenia),
    },
    // LUCIAN reads on SAFFRON's south street in the quiet hours.
    [HOENN_VISITOR_LUCIAN] = {
        .trainerId = TRAINER_THALIA_5, .rewardItem = ITEM_WISE_GLASSES,
        .days = DAY(TUESDAY) | DAY(THURSDAY) | DAY(SUNDAY),
        .times = TIMES(EVENING) | TIMES(NIGHT),
        .gate = KANTO_TITLE,
        .texts = VISITOR_TEXTS(Lucian),
    },
    // BYRON came to see DEVON's steel; RUSTBORO on weekdays by day.
    [HOENN_VISITOR_BYRON] = {
        .trainerId = TRAINER_KATELYN_2, .rewardItem = ITEM_ASSAULT_VEST,
        .days = DAY(MONDAY) | DAY(TUESDAY) | DAY(THURSDAY),
        .times = TIMES(MORNING) | TIMES(DAY),
        .gate = HOENN_TITLE,
        .texts = VISITOR_TEXTS(Byron),
    },
    // BERTHA soaks in LAVARIDGE's hot springs, evenings mostly.
    [HOENN_VISITOR_BERTHA] = {
        .trainerId = TRAINER_KATELYN_3, .rewardItem = ITEM_LEFTOVERS,
        .days = DAY(WEDNESDAY) | DAY(FRIDAY) | DAY(SATURDAY),
        .times = TIMES(DAY) | TIMES(EVENING),
        .gate = HOENN_TITLE,
        .texts = VISITOR_TEXTS(Bertha),
    },
    // FLINT, SINNOH's fiery ELITE FOUR, came for MAUVILLE's GAME CORNER and to
    // drag VOLKNER out of his slump, as in the games and the anime.
    [HOENN_VISITOR_FLINT] = {
        .trainerId = TRAINER_KATELYN_4, .rewardItem = ITEM_LIFE_ORB,
        .days = DAY(MONDAY) | DAY(TUESDAY) | DAY(WEDNESDAY) | DAY(THURSDAY) | DAY(FRIDAY),
        .times = TIMES(EVENING) | TIMES(NIGHT),
        .gate = HOENN_TITLE,
        .texts = VISITOR_TEXTS(Flint),
    },
    // VOLKNER, SUNYSHORE's bored GYM LEADER, tinkers with NEW MAUVILLE's
    // generator. Weekends: KANTO's POWER PLANT (UpdateWeekendSpots).
    [HOENN_VISITOR_VOLKNER] = {
        .trainerId = TRAINER_KATELYN_5, .rewardItem = ITEM_CHOICE_SPECS,
        .days = DAY(MONDAY) | DAY(TUESDAY) | DAY(WEDNESDAY) | DAY(THURSDAY) | DAY(FRIDAY),
        .times = TIMES(EVENING) | TIMES(NIGHT),
        .gate = HOENN_TITLE,
        .texts = VISITOR_TEXTS(Volkner),
    },
    // CYNTHIA, SINNOH's CHAMPION and an archaeologist at heart: weekdays she
    // studies the UNOWN at the RUINS OF ALPH lab (this row's days, talk only).
    // Her SKY PILLAR weekends and her battle are in UpdateCynthia; the row's
    // texts are SKY PILLAR's, the lab's come from CynthiaText.
    [HOENN_VISITOR_CYNTHIA] = {
        .trainerId = TRAINER_LYDIA_4, .rewardItem = ITEM_SHINY_STONE,
        .days = DAY(MONDAY) | DAY(TUESDAY) | DAY(WEDNESDAY) | DAY(THURSDAY) | DAY(FRIDAY),
        .times = TIMES(MORNING) | TIMES(DAY),
        .gate = HOENN_TITLE,
        .texts = VISITOR_TEXTS(Cynthia),
    },
    // BARRY's finale in the BATTLE TOWER's lobby, once you've beaten him in
    // all three regions (src/hoenn_barry.c opens it and sets his hide flag).
    [HOENN_VISITOR_BARRY] = {
        .trainerId = TRAINER_ISABEL_5, .rewardItem = ITEM_CHOICE_BAND,
        .days = 0x7F, .times = TIMES(MORNING) | TIMES(DAY) | TIMES(EVENING) | TIMES(NIGHT),
        .gate = FLAG_HOENN_BARRY_ALL_BEATEN,
        .texts = VISITOR_TEXTS(Barry),
    },
    // PALMER, SINNOH's TOWER TYCOON, came to watch his son; he battles once
    // BARRY has lost to you here.
    [HOENN_VISITOR_PALMER] = {
        .trainerId = TRAINER_LYDIA_5, .rewardItem = ITEM_LEFTOVERS,
        .days = 0x7F, .times = TIMES(MORNING) | TIMES(DAY) | TIMES(EVENING) | TIMES(NIGHT),
        .gate = FLAG_HOENN_BEAT_VISITOR_BARRY,
        .texts = VISITOR_TEXTS(Palmer),
    },
    // DAWN stays in HOENN for the contests once PROF. ROWAN's tour is over
    // (src/hoenn_rowan.c keeps her hidden until then): LILYCOVE's CONTEST
    // LOBBY, every day from morning to evening.
    [HOENN_VISITOR_DAWN] = {
        .trainerId = TRAINER_CYNDY_2, .rewardItem = ITEM_MYSTIC_WATER,
        .days = 0x7F, .times = TIMES(MORNING) | TIMES(DAY) | TIMES(EVENING),
        .gate = HOENN_TITLE,
        .texts = VISITOR_TEXTS(Dawn),
    },
};

STATIC_ASSERT(HOENN_VISITOR_COUNT <= HOENN_VISITOR_MAX, HoennVisitorCount);
STATIC_ASSERT(HOENN_VISITOR_WEEKLY_FLAGS + HOENN_VISITOR_MAX - 1 <= HOENN_SINNOH_WEEKLY_FLAGS_END, HoennVisitorWeekly);
STATIC_ASSERT(HOENN_VISITOR_DAILY_FLAGS + HOENN_VISITOR_MAX - 1 <= HOENN_SINNOH_DAILY_FLAGS_END, HoennVisitorDaily);
STATIC_ASSERT(HOENN_VISITOR_MENTION_FLAGS + HOENN_VISITOR_MAX - 1 < HOENN_VISITOR_MET_FLAGS, HoennVisitorMention);

static bool32 VisitorOutNow(const struct HoennVisitor *v)
{
    u32 time = GetTimeOfDay();
    // A night belongs to the weekday it started on (HoennNightWeekday).
    u32 weekday = (time == TIME_NIGHT) ? HoennNightWeekday() : GetDayOfWeek();

    return (v->days & (1 << weekday)) && (v->times & (1 << time));
}

static void SetHidden(u32 flag, bool32 hidden)
{
    if (hidden)
        FlagSet(flag);
    else
        FlagClear(flag);
}

static bool32 IsWeekend(u32 time)
{
    u32 weekday = (time == TIME_NIGHT) ? HoennNightWeekday() : GetDayOfWeek();
    return weekday == HOENN_SATURDAY || weekday == HOENN_SUNDAY;
}

// Both beaten once: FLINT stands beside VOLKNER in NEW MAUVILLE.
static bool32 DuoFormed(void)
{
    return FlagGet(FLAG_HOENN_BEAT_VISITOR_FLINT) && FlagGet(FLAG_HOENN_BEAT_VISITOR_VOLKNER);
}

static bool32 OnMap(u32 group, u32 num);

static bool32 OnSkyPillar(void)
{
    return OnMap(MAP_GROUP(MAP_SKY_PILLAR_OUTSIDE), MAP_NUM(MAP_SKY_PILLAR_OUTSIDE));
}

// CYNTHIA only battles holding all three titles: she's SINNOH's CHAMPION and
// wants to meet the one who beat JOHTO's, KANTO's and HOENN's LEAGUES.
static bool32 HasAllTitles(void)
{
    return FlagGet(JOHTO_TITLE) && FlagGet(KANTO_TITLE) && FlagGet(HOENN_TITLE);
}

// CYNTHIA's second team: the same six Pokémon with EVs and natures, once you've
// beaten RED on MT. SILVER. The first team is fair right after WALLACE (Lv 85)
// but too easy at Lv 90 (hoenn-docs/combat-playthrough.md).
enum { HOENN_CYNTHIA_AFTER_RED, HOENN_CYNTHIA_TEAM_COUNT };
static const struct Trainer sCynthiaTeams[DIFFICULTY_COUNT][HOENN_CYNTHIA_TEAM_COUNT] =
{
#include "data/hoenn_cynthia.h"
};

// From HoennTrainerOverride (src/hoenn_silver.c): the team TRAINER_LYDIA_4 fights with.
const struct Trainer *HoennCynthiaOverride(const struct Trainer *trainer)
{
    if (HasTrainerBeenFought(TRAINER_RED_HNS))
        return &sCynthiaTeams[DIFFICULTY_NORMAL][HOENN_CYNTHIA_AFTER_RED];
    return trainer;
}

// CYNTHIA's other two places. SKY PILLAR on weekend mornings and days, once
// WALLACE is beaten (HOENN's legends are what she came for). SINJOH's lab only
// for the last plate (VAR_SINJOH_STORYLINE 7), beside STEVEN, and only if
// you've met her (a stranger in his scene would make no sense).
static void UpdateCynthia(u32 time)
{
    bool32 sinjoh = VarGet(VAR_SINJOH_STORYLINE) == 7
                 && FlagGet(FLAG_HOENN_MET_VISITOR_CYNTHIA);

    SetHidden(FLAG_HOENN_HIDE_VISITOR_CYNTHIA_SINJOH, !sinjoh);
    SetHidden(FLAG_HOENN_HIDE_VISITOR_CYNTHIA_PILLAR,
              !(IsWeekend(time) && (time == TIME_MORNING || time == TIME_DAY)
                && FlagGet(HOENN_TITLE) && !sinjoh));
    if (sinjoh)
        FlagSet(FLAG_HOENN_HIDE_VISITOR_CYNTHIA);
}

// On every map load (from HoennUpdateStories): who is out today.
void HoennUpdateVisitors(void)
{
    u32 i, time = GetTimeOfDay();
    bool32 volknerOut, fantinaOut;

    for (i = 0; i < HOENN_VISITOR_COUNT; i++)
        SetHidden(HOENN_VISITOR_HIDE_FLAGS + i, !VisitorOutNow(&sVisitors[i]));

    // VOLKNER keeps out of the generator room while the ELECTRIKE pack is in
    // it (story H39: WATTSON asked you to drive it out).
    volknerOut = !FlagGet(FLAG_HOENN_HIDE_VISITOR_VOLKNER)
              && !(FlagGet(FLAG_HOENN_LIGHTS_TOLD) && !FlagGet(FLAG_HOENN_LIGHTS_BEAT));
    SetHidden(FLAG_HOENN_HIDE_VISITOR_VOLKNER, !volknerOut);
    // The duo: FLINT is with VOLKNER, not at the GAME CORNER.
    SetHidden(FLAG_HOENN_HIDE_VISITOR_FLINT_DUO, !(volknerOut && DuoFormed()));
    if (volknerOut && DuoFormed())
        FlagSet(FLAG_HOENN_HIDE_VISITOR_FLINT);

    // Weekend spots, once you've met them there on a weekday.
    SetHidden(FLAG_HOENN_HIDE_VISITOR_VOLKNER_WEEKEND,
              !(IsWeekend(time) && time != TIME_NIGHT && FlagGet(FLAG_HOENN_MET_VISITOR_VOLKNER)));
    fantinaOut = IsWeekend(time) && (time == TIME_DAY || time == TIME_EVENING)
              && FlagGet(FLAG_HOENN_MET_VISITOR_FANTINA);
    SetHidden(FLAG_HOENN_HIDE_VISITOR_FANTINA_WEEKEND, !fantinaOut);
    // The CONTEST LOBBY has no sprite palette to spare, so its BLACK BELT is
    // out (training, he says nothing about it) while she's there.
    SetHidden(FLAG_HOENN_VISITOR_LOBBY_BLACK_BELT_AWAY, fantinaOut);

    UpdateCynthia(time);
    HoennUpdateBarry();
    HoennUpdateRowan();
    HoennUpdateLooker();
    HoennUpdateSinnohExtras();
}

// specialvar VAR_RESULT, HoennVisitorDuoReady: TRUE when talking to VOLKNER
// in NEW MAUVILLE with FLINT beside him (the duo's lines and tag battle).

static bool32 DuoHere(void)
{
    return DuoFormed() && OnMap(MAP_GROUP(MAP_NEW_MAUVILLE_INSIDE), MAP_NUM(MAP_NEW_MAUVILLE_INSIDE));
}

u16 HoennVisitorDuoReady(void)
{
    return DuoHere();
}

static bool32 OnMap(u32 group, u32 num)
{
    return gSaveBlock1Ptr->location.mapGroup == group && gSaveBlock1Ptr->location.mapNum == num;
}

// The weekend line of visitor i for text `which`, or NULL.
static const u8 *WeekendText(u32 i, u32 which)
{
    if (i == HOENN_VISITOR_VOLKNER
     && OnMap(MAP_GROUP(MAP_ROUTE10_POWER_PLANT_BACK_ROOM_HNS), MAP_NUM(MAP_ROUTE10_POWER_PLANT_BACK_ROOM_HNS)))
    {
        switch (which)
        {
        case HOENN_VISITOR_TEXT_AGAIN: return HoennSeek_Text_VisitorVolknerWeekendAgain;
        case HOENN_VISITOR_TEXT_DONE:  return HoennSeek_Text_VisitorVolknerWeekendDone;
        case HOENN_VISITOR_TEXT_NO:    return HoennSeek_Text_VisitorVolknerWeekendNo;
        }
    }
    if (i == HOENN_VISITOR_FANTINA
     && OnMap(MAP_GROUP(MAP_LILYCOVE_CITY_CONTEST_LOBBY_HNS), MAP_NUM(MAP_LILYCOVE_CITY_CONTEST_LOBBY_HNS)))
    {
        switch (which)
        {
        case HOENN_VISITOR_TEXT_AGAIN: return HoennSeek_Text_VisitorFantinaWeekendAgain;
        case HOENN_VISITOR_TEXT_DONE:  return HoennSeek_Text_VisitorFantinaWeekendDone;
        case HOENN_VISITOR_TEXT_NO:    return HoennSeek_Text_VisitorFantinaWeekendNo;
        }
    }
    return NULL;
}

// CYNTHIA's lab lines (the row's texts are SKY PILLAR's), or NULL.
static const u8 *CynthiaText(u32 which)
{
    if (OnSkyPillar())
    {
        if (which == HOENN_VISITOR_TEXT_AGAIN && !HasAllTitles())
            return HoennSeek_Text_VisitorCynthiaPillarWait;
        return NULL;
    }
    if (which == HOENN_VISITOR_TEXT_FIRST)
        return HoennSeek_Text_VisitorCynthiaAlphFirst;
    if (FlagGet(HOENN_TITLE))
        return HoennSeek_Text_VisitorCynthiaAlphPillar;
    return HoennSeek_Text_VisitorCynthiaAlphAgain;
}

// WAKE can be at the LAKE OF RAGE before the red GYARADOS is, and mustn't give
// it away. Its battle there moves VAR_MAHOGANY_TOWN_STATE to 2 (LakeOfRage_hns).
static bool32 RedGyaradosMet(void)
{
    return VarGet(VAR_MAHOGANY_TOWN_STATE) >= 2;
}

static s32 VisitorOfTrainer(u32 trainerId)
{
    u32 i;

    if (trainerId == DUO_VOLKNER || trainerId == DUO_FLINT)
        return HOENN_VISITOR_VOLKNER;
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

    if (GetTrainerStructFromId(DUO_VOLKNER) == trainer || GetTrainerStructFromId(DUO_FLINT) == trainer)
        return TRUE;
    for (i = 0; i < HOENN_VISITOR_COUNT; i++)
        if (GetTrainerStructFromId(sVisitors[i].trainerId) == trainer)
            return TRUE;
    return HoennIsBarryTrainer(trainer) || HoennIsRowanTrainer(trainer)
        || HoennIsLookerTrainer(trainer)
        || HoennIsSinnohExtrasTrainer(trainer);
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

    if (i == HOENN_VISITOR_CYNTHIA)
    {
        // Talk only at the lab; SKY PILLAR has its own introduction.
        if (!OnSkyPillar())
        {
            if (!FlagGet(HOENN_VISITOR_MET_FLAGS + i))
            {
                FlagSet(HOENN_VISITOR_MET_FLAGS + i);
                return HOENN_VISITOR_TALK_FIRST;
            }
            return HOENN_VISITOR_TALK_AGAIN;
        }
        FlagSet(HOENN_VISITOR_MET_FLAGS + i);
        if (!FlagGet(FLAG_HOENN_VISITOR_CYNTHIA_PILLAR_MET))
        {
            FlagSet(FLAG_HOENN_VISITOR_CYNTHIA_PILLAR_MET);
            return HOENN_VISITOR_TALK_FIRST;
        }
        if (!HasAllTitles())
            return HOENN_VISITOR_TALK_AGAIN;
    }
    if (!FlagGet(HOENN_VISITOR_MET_FLAGS + i))
    {
        FlagSet(HOENN_VISITOR_MET_FLAGS + i);
        return HOENN_VISITOR_TALK_FIRST;
    }
    if (!FlagGet(sVisitors[i].gate))
        return HOENN_VISITOR_TALK_AGAIN;
    // VOLKNER only battles once you've beaten FLINT (the plan's order).
    if (i == HOENN_VISITOR_VOLKNER && !FlagGet(FLAG_HOENN_BEAT_VISITOR_FLINT))
        return HOENN_VISITOR_TALK_AGAIN;
    if (!FlagGet(HOENN_VISITOR_WEEKLY_FLAGS + i))
        return HOENN_VISITOR_TALK_CHALLENGE;
    // The week's battle is done. A VS. SEEKER (Vs. Seeker part 2: ETHAN or
    // LYRA give it) gets a beaten visitor to battle again, once a day.
    if (FlagGet(HOENN_VISITOR_BEAT_FLAGS + i)
     && !FlagGet(HOENN_VISITOR_DAILY_FLAGS + i)
     && CheckBagHasItem(ITEM_VS_SEEKER, 1))
        return HOENN_VISITOR_TALK_SEEKER;
    return HOENN_VISITOR_TALK_DONE;
}

// callnative HoennSeek_VisitorText, .byte HOENN_VISITOR_TEXT_*: data[0] = that
// line of visitor VAR_0x8004 (for callstd MSGBOX_*, like the friends).
void HoennSeek_VisitorText(struct ScriptContext *ctx)
{
    u32 which = ScriptReadByte(ctx);

    if (which >= HOENN_VISITOR_TEXT_COUNT)
        which = HOENN_VISITOR_TEXT_AGAIN;
    if (ScriptVisitor() == HOENN_VISITOR_VOLKNER && DuoHere())
    {
        // The duo's first win has its own scene (VisitorDuoFirstWin).
        switch (which)
        {
        case HOENN_VISITOR_TEXT_CHALLENGE: ctx->data[0] = (uintptr_t)HoennSeek_Text_VisitorDuoChallenge; return;
        case HOENN_VISITOR_TEXT_REMATCH:   ctx->data[0] = (uintptr_t)HoennSeek_Text_VisitorDuoRematch;   return;
        case HOENN_VISITOR_TEXT_DONE:      ctx->data[0] = (uintptr_t)HoennSeek_Text_VisitorDuoDone;      return;
        case HOENN_VISITOR_TEXT_NO:        ctx->data[0] = (uintptr_t)HoennSeek_Text_VisitorDuoNo;        return;
        }
    }
    if (ScriptVisitor() == HOENN_VISITOR_CYNTHIA && CynthiaText(which) != NULL)
    {
        ctx->data[0] = (uintptr_t)CynthiaText(which);
        return;
    }
    if (ScriptVisitor() == HOENN_VISITOR_WAKE && which == HOENN_VISITOR_TEXT_FIRST && !RedGyaradosMet())
    {
        ctx->data[0] = (uintptr_t)HoennSeek_Text_VisitorWakeFirstEarly;
        return;
    }
    if (WeekendText(ScriptVisitor(), which) != NULL)
    {
        ctx->data[0] = (uintptr_t)WeekendText(ScriptVisitor(), which);
        return;
    }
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
    if (TRAINER_BATTLE_PARAM.opponentA == DUO_VOLKNER)
    {
        // The tag battle counts as both of their battles this week.
        if (FlagGet(HOENN_VISITOR_WEEKLY_FLAGS + i))
            FlagSet(HOENN_VISITOR_DAILY_FLAGS + i);
        FlagSet(HOENN_VISITOR_WEEKLY_FLAGS + HOENN_VISITOR_FLINT);
        FlagSet(HOENN_VISITOR_WEEKLY_FLAGS + i);
        return FlagGet(FLAG_HOENN_VISITOR_DUO_WON) ? 1 : 2;
    }
    gSpecialVar_0x8005 = sVisitors[i].rewardItem;
    if (FlagGet(HOENN_VISITOR_WEEKLY_FLAGS + i))
        FlagSet(HOENN_VISITOR_DAILY_FLAGS + i); // the VS. SEEKER's battle
    FlagSet(HOENN_VISITOR_WEEKLY_FLAGS + i);
    return FlagGet(HOENN_VISITOR_BEAT_FLAGS + i) ? 1 : 2;
}

// special HoennVisitorSetBeaten: the gift is in the BAG (VAR_0x8004 = visitor).
void HoennVisitorSetBeaten(void)
{
    FlagSet(HOENN_VISITOR_BEAT_FLAGS + ScriptVisitor());
}

// ETHAN or LYRA's call once you're JOHTO CHAMPION, the title that starts JOHTO's
// visitors battling and PROF. ROWAN's tour: PROF. ELM told them about both. In the
// event-call chain after HoennGreenDueCall, before HoennPastForestDueCall.
// visitors battling and PROF. ROWAN's tour: PROF. ELM told them about both. In
// the event-call chain after HoennGreenDueCall, before HoennTeamsDueCall.
u16 HoennSinnohDueCall(void)
{
    if (FlagGet(FLAG_SYS_GAME_CLEAR) && !FlagGet(FLAG_HOENN_CALL_SINNOH)
     && (FlagGet(FLAG_HOENN_NEIGHBOR_PHONE_ETHAN) || FlagGet(FLAG_HOENN_NEIGHBOR_PHONE_LYRA)))
        return HOENN_CALL_SINNOH;
    if (HoennPastForestDueCall() != HOENN_CALL_NONE) // CELEBI's dawn (src/hoenn_past_forest.c)
        return HoennPastForestDueCall();
    if (HoennTeamsDueCall() != HOENN_CALL_NONE) // MAY about ROUTE 109's match (src/hoenn_stories_teams.c)
        return HoennTeamsDueCall();
    return HoennOrbsDueCall(); // 2.3 H69 (src/hoenn_stories_orbs.c)
}
