// Hoenn & Seek 2.3: the Hoenn stories (H1-H68; Brock, Dec 11; the plan and
// build order are in hoenn-docs/2.3-stories/). The Kanto stories are in
// src/hoenn_stories.c, which calls in here; both follow the same pattern:
//
//   HoennUpdateStoriesHoenn()     every map load (from HoennUpdateStories):
//                                 sets each story's hide flags, so its people
//                                 are where the story says before the map is drawn
//   HoennIsHoennStoryTrainer()    the stories' trainers scale to your progress
//                                 (src/hoenn_scaling.c, via HoennIsStoryTrainer)
//   specials                      what scripts can't do well
//
// Scenes are in data/scripts/hoenn_stories_hoenn.inc; flags and vars below the
// "Hoenn stories" marker in constants/hoenn_events_2_3.h; journal entries in
// data/hoenn/journal.json (heard numbers 164 and up).
//
// Line H-1 (LITTLEROOT and PETALBURG WOODS): H24 BIRCH's lost pages, H25 the
// twins' race, H26 MAY's mother's recipe, H28 the DEVON researcher, lost again,
// H29 the SHROOMISH ring.
//
// Line H-2 (PETALBURG, RUSTBORO, ROUTE 116, VERDANTURF): H27 the GYM trainer
// who wanted to breed, H30 the lost DEVON courier, H31 the class that wouldn't
// listen, H32 WANDA's tunnel.
//
// Line H-3 (DEWFORD, GRANITE CAVE, ROUTES 108-109): H33 the cave tour, H34
// BRAWLY's surf school, H36 the SEASHORE HOUSE's summer drink.
//
// Line H-4 (DEWFORD and SLATEPORT): H35 DEWFORD's trendy phrase, H37 the name
// rater's mix-up, H38 a SKITTY in the market.
//
// Line H-5 (MAUVILLE and NEW MAUVILLE): H39 the lights go out in MAUVILLE
// (Kanto's K28 waits on it), H40 WATTSON's apprentice.
//
// Line H-5b (MAUVILLE): H41 RYDEL's CYCLING ROAD board (Emerald's own ROUTE 110
// challenge times the run; FinishCyclingRoadChallenge hands it to
// HoennRydelRunDone), H42 the bard's song (a word from six town signs).
//
// Line H-6 (VERDANTURF, ROUTES 111-112, 117): H43 the VOLBEAT light show (the
// day-care yard's Pokémon objects become the dancers on FRIDAY nights), H45 the
// WINSTRATES' anniversary (a letter from KANTO, then a weekly family match),
// H46 the cable car's day off (ROUTE 112's rain day).
//
// Line H-7 (ROUTE 111): H44 the NUMEL caravan and its oasis.
//
// Line H-8 (FALLARBOR, ROUTES 113-114, METEOR FALLS): H47 the glassblower's
// orders, H48 the meteorite thief, H49 ROXANNE's field trip.
//
// Line H-9 (LAVARIDGE, JAGGED PASS, MT. CHIMNEY): H50 FLANNERY's grandfather,
// H51 the egg lady's second egg, H52 the pearl and the SPOINK, H53 the LAVA
// COOKIE stand.
//
// Line H-10a (FORTREE, ROUTES 119-120, METEOR FALLS): H54 the KECLEON's shop,
// H55 WINONA's lost SWABLU.
//
// Line H-10b (the WEATHER INSTITUTE, ROUTES 119-121, FORTREE to LILYCOVE): H56
// the bog readings, H57 the CASTFORM test, H58 the PELIPPER post.
//
// Line H-11 (LILYCOVE and MT. PYRE): H59 the painter's two dragons, H60 a
// portrait of your partner, H61 the LOTTERY forgery, H62 the visitor from
// LAVENDER.
#include "global.h"
#include "constants/characters.h"
#include "battle_util.h"
#include "field_specials.h"
#include "battle_setup.h"
#include "data.h"
#include "dewford_trend.h"
#include "easy_chat.h"
#include "overworld.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "hoenn.h"
#include "pokeblock.h"
#include "pokemon.h"
#include "random.h"
#include "string_util.h"
#include "rtc.h"
#include "constants/flags.h"
#include "constants/vars.h"
#include "constants/opponents.h"
#include "constants/hoenn_events_2_3.h"
#include "constants/map_groups.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/map_event_ids.h"
#include "constants/hoenn_custom.h"
#include "constants/hoenn_events.h"
#include "constants/hoenn_weekends.h"
#include "hoenn_time.h"
#include "hoenn_radio.h"
#include "hoenn_bag.h"
#include "item.h"
#include "mauville_old_man.h"
#include "constants/items.h"
#include "constants/mauville_old_man.h"
#include "contest.h"
#include "constants/contest.h"
#include "constants/decorations.h"

#if IS_HNS

// ---- Trainers -------------------------------------------------------------

// Unused Emerald rematch slots from M to Z (the Kanto stories take A to L),
// renamed in data/hoenn/trainer_parties.party and listed in LATE_TRAINERS
// (tools/hoenn/gen_hoenn_ids.py).
#define HOENN_STORY_TRAINER_TWINS TRAINER_MADELINE_2 // H25: the twins' double
#define HOENN_STORY_TRAINER_CLASS TRAINER_NICOLAS_2  // H31: ROXANNE's show-off student
#define HOENN_STORY_TRAINER_DWAYNE TRAINER_NICOLAS_3 // H36: the SEASHORE HOUSE tasters
#define HOENN_STORY_TRAINER_JOHANNA TRAINER_MADELINE_3
#define HOENN_STORY_TRAINER_SIMON TRAINER_NICOLAS_4
#define HOENN_STORY_TRAINER_VICTOR TRAINER_PABLO_2 // H45: the WINSTRATES' weekly family match
#define HOENN_STORY_TRAINER_VICTORIA TRAINER_PABLO_3
#define HOENN_STORY_TRAINER_VIVI TRAINER_PABLO_4
#define HOENN_STORY_TRAINER_VICKY TRAINER_PABLO_5
#define HOENN_STORY_TRAINER_GRANDPA TRAINER_MIGUEL_2 // H50: FLANNERY's grandfather, BLAISE
#define HOENN_STORY_TRAINER_FORGER TRAINER_MIGUEL_4  // H61: LESTER, the LOTTERY forger

static const u16 sHoennStoryTrainers[] = {
    HOENN_STORY_TRAINER_TWINS,   // H25
    HOENN_STORY_TRAINER_CLASS,   // H31
    HOENN_STORY_TRAINER_DWAYNE,  // H36
    HOENN_STORY_TRAINER_JOHANNA, // H36
    HOENN_STORY_TRAINER_SIMON,   // H36
    HOENN_STORY_TRAINER_VICTOR,  // H45
    HOENN_STORY_TRAINER_VICTORIA,
    HOENN_STORY_TRAINER_VIVI,
    HOENN_STORY_TRAINER_VICKY,
    HOENN_STORY_TRAINER_GRANDPA, // H50
    HOENN_STORY_TRAINER_FORGER,  // H61
    // H69 (src/hoenn_stories_orbs.c): the grunts, BLAZE and RIPTIDE
    TRAINER_MARIELA, TRAINER_GEORGIA, TRAINER_JAMES_2, TRAINER_JAMES_3,
    TRAINER_MARTHA, TRAINER_MARIA_2, TRAINER_MARIA_3, TRAINER_MARIA_4,
};

bool32 HoennIsHoennStoryTrainer(const struct Trainer *trainer)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sHoennStoryTrainers); i++)
        if (GetTrainerStructFromId(sHoennStoryTrainers[i]) == trainer)
            return TRUE;
    return FALSE;
}


// ---- H35: DEWFORD's trendy phrase -------------------------------------------
//
// Emerald's trend engine (src/dewford_trend.c) keeps five phrases and sorts
// them by "trendiness" every day, so the phrase people repeat could change any
// morning, or never. Here the phrase is the week's: VAR_HOENN_TREND_WORD_1/2
// hold it and VAR_HOENN_TREND_WEEK the week it belongs to. On the first map
// load of a new week a new one is rolled (the same word groups Emerald's new
// game uses), unless you started one at DEWFORD HALL's door this week; every
// load puts the week's phrase first in Emerald's list, so DEWFORD HALL and the
// five towns' people all say the same thing.

#define HOENN_SKITTY_BEACH_X 29 // H38: by the crate under the pier
#define HOENN_SKITTY_BEACH_Y 58

static void RollTrend(void)
{
    VarSet(VAR_HOENN_TREND_WORD_1, GetRandomEasyChatWordFromGroup(EC_GROUP_CONDITIONS));
    if (Random() & 1)
        VarSet(VAR_HOENN_TREND_WORD_2, GetRandomEasyChatWordFromGroup(EC_GROUP_LIFESTYLE));
    else
        VarSet(VAR_HOENN_TREND_WORD_2, GetRandomEasyChatWordFromGroup(EC_GROUP_HOBBIES));
}

static void PutTrendFirst(void)
{
    struct DewfordTrend *trends = gSaveBlock1Ptr->dewfordTrends;
    u16 w1 = VarGet(VAR_HOENN_TREND_WORD_1), w2 = VarGet(VAR_HOENN_TREND_WORD_2);
    u32 i;

    for (i = 0; i < SAVED_TRENDS_COUNT; i++)
    {
        if (trends[i].words[0] == w1 && trends[i].words[1] == w2)
        {
            if (i != 0)
            {
                struct DewfordTrend temp;
                SWAP(trends[0], trends[i], temp);
            }
            return;
        }
    }
    trends[0].words[0] = w1;
    trends[0].words[1] = w2;
}

// Also from one hook line at the end of UpdateDewfordTrendPerDay
// (src/dewford_trend.c): Emerald's daily sort mustn't move the week's phrase.
void HoennTrendUpdate(void)
{
    u16 week = VarGet(VAR_HOENN_WEEK_SEEN);

    if (week == 0) // the clock was never set: no weeks yet
        return;
    if (VarGet(VAR_HOENN_TREND_WEEK) != week)
    {
        RollTrend();
        VarSet(VAR_HOENN_TREND_WEEK, week);
    }
    PutTrendFirst();
}

// One hook line in easy_chat.c's SetSpecialEasyChatResult: the two words you
// just gave DEWFORD HALL's door boy, for HoennTrendStart.
void HoennTrendSubmitted(const u16 *phrase)
{
    gSpecialVar_0x8005 = phrase[0];
    gSpecialVar_0x8006 = phrase[1];
}

// special HoennTrendStart: after the EASY CHAT screen (VAR_RESULT TRUE), your
// phrase is the week's, whatever Emerald's trendiness rules thought of it.
void HoennTrendStart(void)
{
    VarSet(VAR_HOENN_TREND_WORD_1, gSpecialVar_0x8005);
    VarSet(VAR_HOENN_TREND_WORD_2, gSpecialVar_0x8006);
    if (VarGet(VAR_HOENN_WEEK_SEEN) != 0)
        VarSet(VAR_HOENN_TREND_WEEK, VarGet(VAR_HOENN_WEEK_SEEN));
    FlagSet(FLAG_HOENN_TREND_SET);
    FlagSet(FLAG_HOENN_WEEKLY_TREND_SET);
    PutTrendFirst();
}

// specialvar VAR_RESULT, HoennTrendTurn: the five towns' people take turns
// between their own line and the phrase (TRUE = say the phrase this time).
// One toggle for all of them, not saved.
static EWRAM_DATA u8 sTrendTurn = 0;

u16 HoennTrendTurn(void)
{
    if (VarGet(VAR_HOENN_TREND_WEEK) == 0)
        return FALSE;
    sTrendTurn ^= 1;
    return sTrendTurn;
}

// ---- Map loads ------------------------------------------------------------

static void FlagSetTo(u16 flag, bool32 set)
{
    if (set)
        FlagSet(flag);
    else
        FlagClear(flag);
}

// ---- H46: the cable car's day off --------------------------------------------

// specialvar VAR_RESULT, HoennIsCableCarClosed: ROUTE 112's rain day (its
// weather cycle, data/hoenn/weather_cycles.json). Both stations' attendants ask.
bool16 HoennIsCableCarClosed(void)
{
    return HoennIsSpecialWeatherDay(MAP_GROUP(MAP_ROUTE112), MAP_NUM(MAP_ROUTE112));
}

#define ON_MAP(map) (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(map) && gSaveBlock1Ptr->location.mapNum == MAP_NUM(map))

// The maps between the two stations: leading the family, you may only be here.
static bool32 OnCableWayDown(void)
{
    return ON_MAP(MAP_MT_CHIMNEY) || ON_MAP(MAP_MT_CHIMNEY_CABLE_CAR_STATION) || ON_MAP(MAP_JAGGED_PASS)
        || ON_MAP(MAP_ROUTE112) || ON_MAP(MAP_ROUTE112_CABLE_CAR_STATION);
}

void HoennUpdateStoriesHoenn(void)
{
    // H25: the twins race their WINGULL on ROUTE 103's beach every morning
    // until the morning they race you.
    FlagSetTo(FLAG_HOENN_HIDE_TWINS_RACE, GetTimeOfDay() != TIME_MORNING || FlagGet(FLAG_HOENN_TWINS_DONE));

    // H28: the DEVON researcher is lost in PETALBURG WOODS until you've led him
    // out (while he follows, he's off the map: the exit scene adds him back).
    // Leave the woods another way and he's lost again, back where he was.
    if (FlagGet(FLAG_HOENN_RESEARCHER_FOLLOWING)
     && (gSaveBlock1Ptr->location.mapGroup != MAP_GROUP(MAP_PETALBURG_WOODS)
      || gSaveBlock1Ptr->location.mapNum != MAP_NUM(MAP_PETALBURG_WOODS)))
        FlagClear(FLAG_HOENN_RESEARCHER_FOLLOWING);
    FlagSetTo(FLAG_HOENN_HIDE_RESEARCHER, FlagGet(FLAG_HOENN_RESEARCHER_FOLLOWING) || FlagGet(FLAG_HOENN_RESEARCHER_DONE));
    FlagSet(FLAG_HOENN_HIDE_RESEARCHER_EXIT);

    // H29: on ROUTE 104's rain days the SHROOMISH stand in a ring in the
    // woods' east clearing, until you've had today's mushroom.
    FlagSetTo(FLAG_HOENN_HIDE_SHROOMISH_RING, !HoennIsSpecialWeatherDay(MAP_GROUP(MAP_ROUTE104), MAP_NUM(MAP_ROUTE104))
                                              || FlagGet(FLAG_HOENN_DAILY_SHROOMISH));

    // H27: RANDALL is in NORMAN's GYM until NORMAN lets him go, then in his
    // shop in PETALBURG's house 1.
    FlagSetTo(FLAG_HOENN_HIDE_RANDALL_GYM, FlagGet(FLAG_HOENN_BREEDER_BLESSED));
    FlagSetTo(FLAG_HOENN_HIDE_RANDALL_SHOP, !FlagGet(FLAG_HOENN_BREEDER_BLESSED));

    // H30: the DEVON courier waits on ROUTE 116 until he has his package back.
    FlagSetTo(FLAG_HOENN_HIDE_COURIER, FlagGet(FLAG_HOENN_COURIER_DONE));
    // His box and the ZIGZAGOON guarding it are in the west grass from when he
    // asks until you have it. (His script shows them too: you walk there from
    // him without a map load.)
    FlagSetTo(FLAG_HOENN_HIDE_COURIER_BOX, !FlagGet(FLAG_HOENN_COURIER_TOLD) || FlagGet(FLAG_HOENN_COURIER_PACKAGE));

    // H31: ROXANNE's TUESDAY morning class, once she's given you her BADGE and
    // until her student has learned his lesson. While she teaches, her GYM
    // object (and its follower, which shares the flag) is hidden; this runs
    // after the weekend update, so it has the last word.
    {
        bool32 classOn = FlagGet(FLAG_HOENN_STAMP_GYM_1) && !FlagGet(FLAG_HOENN_CLASS_DONE)
                      && GetDayOfWeek() == HOENN_TUESDAY && GetTimeOfDay() == TIME_MORNING;

        FlagSetTo(FLAG_HOENN_HIDE_CLASS, !classOn);
        if (classOn)
            FlagSet(FLAG_HOENN_WEEKEND_GYM_ROXANNE);
    }

    // H32: the rubble rocks and the WHISMUR are only in RUSTURF TUNNEL while
    // you're looking for the ring (smashing a rock, or the WHISMUR wandering
    // off, sets its flag through removeobject).
    if (!FlagGet(FLAG_HOENN_RING_TOLD) || FlagGet(FLAG_HOENN_RING_DONE))
    {
        FlagSet(FLAG_HOENN_HIDE_RING_ROCK_1);
        FlagSet(FLAG_HOENN_HIDE_RING_ROCK_2);
        FlagSet(FLAG_HOENN_HIDE_RING_ROCK_3);
        FlagSet(FLAG_HOENN_HIDE_RING_WHISMUR);
    }

    // H33: the lost tourist is in GRANITE CAVE B1F once the kid in DEWFORD
    // has asked you, until you've led her out.
    FlagSetTo(FLAG_HOENN_HIDE_TOURIST, !FlagGet(FLAG_HOENN_CAVE_TOLD) || FlagGet(FLAG_HOENN_CAVE_FOUND));

    // H34: BRAWLY's student is stranded on ROUTE 108 while BRAWLY is at his
    // weekend spot (so on weekends only), once BRAWLY has asked you.
    FlagSetTo(FLAG_HOENN_HIDE_SURF_STUDENT, !FlagGet(FLAG_HOENN_SURF_TOLD) || FlagGet(FLAG_HOENN_SURF_RESCUED)
                                            || FlagGet(FLAG_HOENN_WEEKEND_SPOT_BRAWLY));

    // H35: DEWFORD's trendy phrase is the week's phrase (see HoennTrendUpdate).
    HoennTrendUpdate();

    // H38: the market's SKITTY is the doll stall's pet. Once you've caught it
    // with the yarn it waits on the beach under the pier until you've found
    // its box (the template moves; its object is never a new one).
    FlagClear(FLAG_HOENN_HIDE_MARKET_SKITTY);
    if (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_SLATEPORT_CITY)
     && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_SLATEPORT_CITY)
     && FlagGet(FLAG_HOENN_SKITTY_RAN) && !FlagGet(FLAG_HOENN_SKITTY_FOUND))
        SetObjEventTemplateCoords(LOCALID_HOENN_MARKET_SKITTY, HOENN_SKITTY_BEACH_X, HOENN_SKITTY_BEACH_Y);

    // H39: once WATTSON has told you about the blackouts, the ELECTRIKE pack
    // sits by NEW MAUVILLE's generator; once its MANECTRIC is beaten, the pack
    // lives in ROUTE 118's grass.
    FlagSetTo(FLAG_HOENN_HIDE_PACK, !FlagGet(FLAG_HOENN_LIGHTS_TOLD) || FlagGet(FLAG_HOENN_LIGHTS_BEAT));
    FlagSetTo(FLAG_HOENN_HIDE_PACK_118, !FlagGet(FLAG_HOENN_LIGHTS_BEAT));

    // H40: WATTSON's apprentice waits in NEW MAUVILLE's entrance hall once the
    // pack is gone, until the wiring is fixed.
    FlagSetTo(FLAG_HOENN_HIDE_APPRENTICE, !FlagGet(FLAG_HOENN_LIGHTS_BEAT) || FlagGet(FLAG_HOENN_POWER_DONE));

    // K29 (Hoenn end): COZMO is away from FALLARBOR while he's off to MT. MOON
    // and not yet walked to the CLEFAIRY square (the Kanto end sets HOME).
    FlagSetTo(FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO, FlagGet(FLAG_HOENN_COZMO_TRIP) && !FlagGet(FLAG_HOENN_COZMO_HOME));

    // H42: MAUVILLE's old man is one of five people, by your TRAINER ID. When
    // he isn't the bard, a visiting bard stands in the POKéMON CENTER instead,
    // so everyone can have the song written.
    FlagSetTo(FLAG_HOENN_HIDE_STORY_BARD, GetCurrentMauvilleOldMan() == MAUVILLE_MAN_BARD);

    // H46: on ROUTE 112's rain day the cable car stops and a family waits in
    // MT. CHIMNEY's station. Led down JAGGED PASS, they wait in ROUTE 112's
    // station; leave the way down (Fly, a warp elsewhere) and they go back up.
    if (FlagGet(FLAG_HOENN_CABLE_LEADING) && !OnCableWayDown())
        FlagClear(FLAG_HOENN_CABLE_LEADING);
    FlagSetTo(FLAG_HOENN_HIDE_CABLE_TOP, !HoennIsCableCarClosed() || FlagGet(FLAG_HOENN_CABLE_LEADING)
                                         || FlagGet(FLAG_HOENN_CABLE_DONE));
    FlagSetTo(FLAG_HOENN_HIDE_CABLE_BOTTOM, !FlagGet(FLAG_HOENN_CABLE_LEADING) || FlagGet(FLAG_HOENN_CABLE_DONE));

    // H48: the SOLROCK sits by METEOR FALLS' crater with COZMO's meteorite
    // while it's missing, and for good if you left it the meteorite.
    {
        u16 meteor = VarGet(VAR_HOENN_STORY_METEOR);
        FlagSetTo(FLAG_HOENN_HIDE_METEOR_SOLROCK, meteor != HOENN_METEOR_MISSING && meteor != HOENN_METEOR_LEFT
                                                  && meteor != HOENN_METEOR_DONE_LEFT);
    }

    // H49: ROXANNE's student waits in METEOR FALLS while ROXANNE is at her
    // weekend spot (so on weekends only), until the three rocks are found.
    FlagSetTo(FLAG_HOENN_HIDE_TRIP_STUDENT, !FlagGet(FLAG_HOENN_TRIP_TOLD) || FlagGet(FLAG_HOENN_TRIP_DONE)
                                            || FlagGet(FLAG_HOENN_WEEKEND_SPOT_ROXANNE));

    // H50: FLANNERY's grandfather is home (in her GYM) once you have her BADGE.
    FlagSetTo(FLAG_HOENN_HIDE_GRANDPA, !FlagGet(FLAG_HOENN_STAMP_GYM_4));

    // H52: the fading SPOINK waits on JAGGED PASS and the GRUMPIG soaks in the
    // hot spring with its pearl; once the pearl is back, the SPOINK lives in
    // the hot spring instead (the GRUMPIG's tile).
    FlagSetTo(FLAG_HOENN_HIDE_PASS_SPOINK, FlagGet(FLAG_HOENN_SPOINK_DONE));
    FlagSetTo(FLAG_HOENN_HIDE_SPRING_GRUMPIG, FlagGet(FLAG_HOENN_SPOINK_PEARL));
    FlagSetTo(FLAG_HOENN_HIDE_SPRING_SPOINK, !FlagGet(FLAG_HOENN_SPOINK_DONE));

    // H53: the LAVA COOKIE seller is back at her stand on MT. CHIMNEY (Emerald
    // hid her until its story; she has no flour until you bring some).
    FlagClear(FLAG_HIDE_MT_CHIMNEY_LAVA_COOKIE_LADY);

    // H54: the KECLEON by FORTREE's MART is invisible until the DEVON SCOPE
    // has shown it once; the three SABLEYE sit on their stolen bundles while
    // you're looking for them.
    if (FlagGet(FLAG_HOENN_KECLEON_SEEN) && ON_MAP(MAP_FORTREE_CITY))
        SetObjEventTemplateMovementType(LOCALID_HOENN_KECLEON_SHOP, MOVEMENT_TYPE_FACE_DOWN);
    FlagSetTo(FLAG_HOENN_HIDE_SABLEYE_120, !FlagGet(FLAG_HOENN_KECLEON_TOLD) || FlagGet(FLAG_HOENN_KECLEON_STOCK_1));
    FlagSetTo(FLAG_HOENN_HIDE_SABLEYE_FORTREE, !FlagGet(FLAG_HOENN_KECLEON_TOLD) || FlagGet(FLAG_HOENN_KECLEON_STOCK_2));
    FlagSetTo(FLAG_HOENN_HIDE_SABLEYE_119, !FlagGet(FLAG_HOENN_KECLEON_TOLD) || FlagGet(FLAG_HOENN_KECLEON_STOCK_3));

    // H55: WINONA's SWABLU waits on METEOR FALLS' clifftop on SATURDAYS, but
    // not while the ALTARIA chorus sings there (SATURDAY mornings until it has
    // sung this week): it stays behind once the chorus has gone.
    {
        bool32 chorusOut = GetTimeOfDay() == TIME_MORNING && !FlagGet(FLAG_HOENN_WEEKLY_CHORUS);

        FlagSetTo(FLAG_HOENN_HIDE_CLIFF_SWABLU, !FlagGet(FLAG_HOENN_SWABLU_TOLD) || FlagGet(FLAG_HOENN_SWABLU_FOUND)
                                                || GetDayOfWeek() != HOENN_SATURDAY || chorusOut);
    }

    // H56: the WEATHER INSTITUTE's three gauges stand on ROUTES 119, 120 and
    // 121 from the day its field worker asks you (and stay: they're his).
    FlagSetTo(FLAG_HOENN_HIDE_GAUGES, !FlagGet(FLAG_HOENN_BOG_TOLD));
    FlagSet(FLAG_HOENN_HIDE_FORGER);

    // H63: the ARON gnaws STEVEN's display cases until you walk it home;
    // its mother LAIRON is in GRANITE CAVE 1F from then on.
    FlagSetTo(FLAG_HOENN_HIDE_ARON_HOUSE, FlagGet(FLAG_HOENN_ARON_FOLLOWING) || FlagGet(FLAG_HOENN_ARON_DONE));
    FlagSetTo(FLAG_HOENN_HIDE_ARON_FAMILY, !FlagGet(FLAG_HOENN_ARON_FOLLOWING) && !FlagGet(FLAG_HOENN_ARON_DONE));

    // H67: the CORSOLA under PACIFIDLOG's rafts, once the reef has woken.
    FlagSetTo(FLAG_HOENN_HIDE_REEF_CORSOLA, VarGet(VAR_HOENN_STORY_REEF) < HOENN_REEF_DONE);

    // H68: SUNDAYS after WALLACE, the ELITE FOUR sit at the POKéMON CENTER's
    // table, and the man who usually sits there is out.
    {
        bool32 openHouse = HoennE4OpenHouseToday();

        FlagSetTo(FLAG_HOENN_HIDE_E4_OPEN_HOUSE, !openHouse);
        FlagSetTo(FLAG_HOENN_E4_OPEN_HOUSE_AWAY, openHouse);
    }

    // H58: letters you still carry at evening, or on a later day, are late.
    HoennPostCheckLate();
}

// ---- H56: the bog readings --------------------------------------------------

// specialvar VAR_RESULT, HoennBogReadings: gauges read but not yet paid for. The
// field worker pays a rock for each (VAR_HOENN_BOG_PAID counts the paid ones). The
// sum is done here because a script compare can't take a Hoenn var as its value.
u16 HoennBogReadings(void)
{
    u16 read = FlagGet(FLAG_HOENN_BOG_READ_119) + FlagGet(FLAG_HOENN_BOG_READ_120) + FlagGet(FLAG_HOENN_BOG_READ_121);
    u16 paid = VarGet(VAR_HOENN_BOG_PAID);

    return read > paid ? read - paid : 0;
}

// ---- H57: the CASTFORM test -------------------------------------------------

// specialvar VAR_RESULT, HoennCastformRock: the first weather rock you don't
// have in the bag (HEAT, ICY, DAMP, SMOOTH), or a HEAT ROCK if you have them all.
u16 HoennCastformRock(void)
{
    static const u16 sRocks[] = {ITEM_HEAT_ROCK, ITEM_ICY_ROCK, ITEM_DAMP_ROCK, ITEM_SMOOTH_ROCK};
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sRocks); i++)
        if (!CheckBagHasItem(sRocks[i], 1))
            return sRocks[i];
    return ITEM_HEAT_ROCK;
}

// ---- H58: the PELIPPER post -------------------------------------------------
//
// VAR_HOENN_POST holds the round: HOENN_POST_CARRYING while you have the
// letters, plus a bit per letter delivered (1 << n, n = 0..4). The letters have
// to arrive before evening on the day you took them (FLAG_HOENN_DAILY_POST is
// set when you take them and clears at midnight). Late letters go back to the
// bird post: the var becomes HOENN_POST_LATE until its lady has told you.

// specialvar VAR_RESULT, HoennPostCheckLate (also every map load): TRUE if the
// round you're carrying is late; it ends it (HOENN_POST_LATE).
bool16 HoennPostCheckLate(void)
{
    u16 post = VarGet(VAR_HOENN_POST);
    enum TimeOfDay time = GetTimeOfDay();

    if (!(post & HOENN_POST_CARRYING))
        return FALSE;
    if (FlagGet(FLAG_HOENN_DAILY_POST) && (time == TIME_MORNING || time == TIME_DAY))
        return FALSE;
    VarSet(VAR_HOENN_POST, HOENN_POST_LATE);
    return TRUE;
}

// specialvar VAR_RESULT, HoennPostDeliver (VAR_0x8004 = the letter, 0-4): TRUE
// if you're carrying that letter and it isn't delivered yet; marks it delivered.
bool16 HoennPostDeliver(void)
{
    u16 post = VarGet(VAR_HOENN_POST), bit = 1 << gSpecialVar_0x8004;

    if (!(post & HOENN_POST_CARRYING) || (post & bit))
        return FALSE;
    VarSet(VAR_HOENN_POST, post | bit);
    return TRUE;
}

// specialvar VAR_RESULT, HoennPostLettersLeft: letters still in your bag.
u16 HoennPostLettersLeft(void)
{
    u16 post = VarGet(VAR_HOENN_POST);
    u32 i, left = 0;

    if (!(post & HOENN_POST_CARRYING))
        return 0;
    for (i = 0; i < HOENN_POST_LETTERS; i++)
        if (!(post & (1 << i)))
            left++;
    return left;
}

// specialvar VAR_RESULT, HoennPostCanStart: TRUE if a round can start now
// (morning or day, none started today).
bool16 HoennPostCanStart(void)
{
    enum TimeOfDay time = GetTimeOfDay();

    return !FlagGet(FLAG_HOENN_DAILY_POST) && (time == TIME_MORNING || time == TIME_DAY);
}

// ---- H60: a portrait of your partner ----------------------------------------
//
// The portrait is a struct ContestWinner kept in the save's contest winners, in
// the slot Emerald left for an unused seventh hall painting (nothing reads or
// writes it but the new-game reset). It's shown the way the contest's artist
// shows a fresh painting: the museum frame and art filter of its style, and no
// caption (contest_painting.c is untouched).

#define PORTRAIT_SLOT (CONTEST_WINNER_HALL_UNUSED_1 - 1)

// special HoennPortraitBufferLead: your lead Pokémon's nickname in STR_VAR_1.
void HoennPortraitBufferLead(void)
{
    struct Pokemon *mon = GetFirstLiveMon();

    gStringVar1[0] = EOS;
    if (mon == NULL)
        return;
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
}

// special HoennPortraitPaint (VAR_0x8004 = the style, a CONTEST_CATEGORY_*):
// paints your lead Pokémon, hangs it and starts the week until the copy.
void HoennPortraitPaint(void)
{
    struct ContestWinner *portrait = &gSaveBlock1Ptr->contestWinners[PORTRAIT_SLOT];
    struct Pokemon *mon = GetFirstLiveMon();
    u8 nickname[POKEMON_NAME_BUFFER_SIZE];
    u32 style = gSpecialVar_0x8004 % CONTEST_CATEGORIES_COUNT;

    if (mon == NULL)
        return;
    portrait->personality = GetMonData(mon, MON_DATA_PERSONALITY);
    portrait->trainerId = GetMonData(mon, MON_DATA_OT_ID);
    portrait->species = GetMonData(mon, MON_DATA_SPECIES);
    portrait->contestCategory = style * NUM_PAINTING_CAPTIONS + Random() % NUM_PAINTING_CAPTIONS;
    GetMonData(mon, MON_DATA_NICKNAME, nickname);
    StringGet_Nickname(nickname);
    StringCopyN(portrait->monName, nickname, VANILLA_POKEMON_NAME_LENGTH);
    portrait->monName[VANILLA_POKEMON_NAME_LENGTH] = EOS;
    StringCopy(portrait->trainerName, gSaveBlock2Ptr->playerName);
    portrait->contestRank = CONTEST_RANK_NORMAL;
    portrait->isShiny = GetMonData(mon, MON_DATA_IS_SHINY);
    FlagSet(FLAG_HOENN_PORTRAIT_HUNG);
    VarSet(VAR_HOENN_PORTRAIT_WEEK, 0x8000 | VarGet(VAR_HOENN_WEEK_SEEN));
}

// specialvar VAR_RESULT, HoennPortraitState: HOENN_PORTRAIT_FREE (none hangs,
// or its copy is already yours), _WAITING (painted this week) or _READY. The
// portrait's name is in STR_VAR_1 either way.
u16 HoennPortraitState(void)
{
    u16 painted = VarGet(VAR_HOENN_PORTRAIT_WEEK);

    StringCopy(gStringVar1, gSaveBlock1Ptr->contestWinners[PORTRAIT_SLOT].monName);
    if (!FlagGet(FLAG_HOENN_PORTRAIT_HUNG) || painted == 0)
        return HOENN_PORTRAIT_FREE;
    if ((painted & 0x7FFF) == VarGet(VAR_HOENN_WEEK_SEEN))
        return HOENN_PORTRAIT_WAITING;
    return HOENN_PORTRAIT_READY;
}

// specialvar VAR_RESULT, HoennPortraitPoster: the poster copy of the portrait,
// by its style.
u16 HoennPortraitPoster(void)
{
    static const u8 sPosters[CONTEST_CATEGORIES_COUNT] = {
        [CONTEST_CATEGORY_COOL] = DECOR_BLUE_POSTER,
        [CONTEST_CATEGORY_BEAUTY] = DECOR_SEA_POSTER,
        [CONTEST_CATEGORY_CUTE] = DECOR_CUTE_POSTER,
        [CONTEST_CATEGORY_SMART] = DECOR_GREEN_POSTER,
        [CONTEST_CATEGORY_TOUGH] = DECOR_RED_POSTER,
    };
    u32 style = gSaveBlock1Ptr->contestWinners[PORTRAIT_SLOT].contestCategory / NUM_PAINTING_CAPTIONS;

    return sPosters[style % CONTEST_CATEGORIES_COUNT];
}

// special HoennPortraitShow: loads the portrait for `showcontestpainting
// CONTEST_WINNER_ARTIST`.
void HoennPortraitShow(void)
{
    gCurContestWinner = gSaveBlock1Ptr->contestWinners[PORTRAIT_SLOT];
    gCurContestWinnerIsForArtist = TRUE;
    gCurContestWinnerSaveIdx = MUSEUM_CONTEST_WINNERS_START
                             + (gCurContestWinner.contestCategory / NUM_PAINTING_CAPTIONS) % CONTEST_CATEGORIES_COUNT;
}

// ---- H61: the LOTTERY forgery -----------------------------------------------

// specialvar VAR_RESULT, HoennForgeryWatch: marks this time of day as watched
// today (a daily flag each: morning, afternoon, evening, night). 0 if it already
// was (unless three are watched: then LESTER is due, a retry after a loss),
// else how many times of day you've watched today.
STATIC_ASSERT(FLAG_HOENN_DAILY_WATCH_DAY == FLAG_HOENN_DAILY_WATCH_MORNING + TIME_DAY
           && FLAG_HOENN_DAILY_WATCH_EVENING == FLAG_HOENN_DAILY_WATCH_MORNING + TIME_EVENING
           && FLAG_HOENN_DAILY_WATCH_NIGHT == FLAG_HOENN_DAILY_WATCH_MORNING + TIME_NIGHT, HoennWatchFlagsByTimeOfDay);

u16 HoennForgeryWatch(void)
{
    enum TimeOfDay time = GetTimeOfDay();
    u32 i, watched = 0;

    bool32 already = FlagGet(FLAG_HOENN_DAILY_WATCH_MORNING + time);

    FlagSet(FLAG_HOENN_DAILY_WATCH_MORNING + time);
    for (i = 0; i < TIMES_OF_DAY_COUNT; i++)
        watched += FlagGet(FLAG_HOENN_DAILY_WATCH_MORNING + i);
    // A retry after losing to LESTER: three watched already, so he's due again.
    if (already && watched < 3)
        return 0;
    return watched;
}

// H54: the KECLEON sells battle held items, and nothing it sells costs more
// than 10,000 (the tables' Gen 9 prices go to 50,000). One hook in
// GetItemPrice (src/item.c), so a MART never pays more for one than it costs.
#define HOENN_KECLEON_PRICE 10000

static const u16 sKecleonStock[] = {
    ITEM_ROCKY_HELMET, ITEM_EVIOLITE, ITEM_WEAKNESS_POLICY, ITEM_RED_CARD, ITEM_AIR_BALLOON,
    ITEM_ASSAULT_VEST, ITEM_FOCUS_SASH, ITEM_EXPERT_BELT, ITEM_LIGHT_CLAY,
};

// H54: the shop KECLEON was Emerald's invisible object (MOVEMENT_TYPE_INVISIBLE),
// whose Step0 hides it again whenever its movement restarts, so after the
// DEVON SCOPE's reveal the live object and its template both stand facing down.
void HoennKecleonShopReveal(void)
{
    u8 id;

    SetObjEventTemplateMovementType(LOCALID_HOENN_KECLEON_SHOP, MOVEMENT_TYPE_FACE_DOWN);
    if (TryGetObjectEventIdByLocalIdAndMap(LOCALID_HOENN_KECLEON_SHOP, gSaveBlock1Ptr->location.mapNum,
                                           gSaveBlock1Ptr->location.mapGroup, &id))
        return;
    SetTrainerMovementType(&gObjectEvents[id], MOVEMENT_TYPE_FACE_DOWN);
    gObjectEvents[id].invisible = FALSE;
}

u32 HoennItemPrice(u16 itemId, u32 price)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sKecleonStock); i++)
        if (sKecleonStock[i] == itemId)
            return min(price, HOENN_KECLEON_PRICE);
    return price;
}

// ---- Specials ---------------------------------------------------------------

// ---- H43: the VOLBEAT light show ----------------------------------------------
//
// On FRIDAY nights (dusk to dawn, HoennNightWeekday) VOLBEAT and ILLUMISE dance
// over ROUTE 117's north pond. ROUTE 117 is over its object budget, so the show
// takes no new objects: the four Pokémon in the day-care yard (Emerald's
// ZIGZAGOON, KECLEON, AZUMARILL and PIKACHU, LOCALID_HOENN_YARD_MON_1..4) are
// redrawn and moved for the night in the map's RAM templates, before the
// objects spawn (special HoennVolbeatShowPrepare, ROUTE 117's OnTransition).
// The next map load copies the templates back from the header. The fourth is
// the VOLBEAT that can't light up, on the bank, until its tail is lit.

struct VolbeatDancer
{
    u8 localId;
    u16 species;
    s16 x, y;
    u8 movementType;
};

static const struct VolbeatDancer sVolbeatDancers[] = {
    {LOCALID_HOENN_YARD_MON_1, SPECIES_VOLBEAT,  23, 2, MOVEMENT_TYPE_WALK_IN_PLACE_DOWN},
    {LOCALID_HOENN_YARD_MON_2, SPECIES_ILLUMISE, 26, 2, MOVEMENT_TYPE_WALK_IN_PLACE_LEFT},
    {LOCALID_HOENN_YARD_MON_3, SPECIES_ILLUMISE, 28, 5, MOVEMENT_TYPE_WALK_IN_PLACE_UP},
    {LOCALID_HOENN_YARD_MON_4, SPECIES_VOLBEAT,  21, 3, MOVEMENT_TYPE_FACE_RIGHT}, // the dim one, on the bank
};
#define VOLBEAT_DIM (ARRAY_COUNT(sVolbeatDancers) - 1)

static bool32 VolbeatShowTonight(void)
{
    return GetTimeOfDay() == TIME_NIGHT && HoennNightWeekday() == HOENN_FRIDAY;
}

static struct ObjectEventTemplate *YardTemplate(u8 localId)
{
    u32 i;
    struct ObjectEventTemplate *templates = gSaveBlock1Ptr->objectEventTemplates;

    for (i = 0; i < gMapHeader.events->objectEventCount; i++)
        if (templates[i].localId == localId)
            return &templates[i];
    return NULL;
}

void HoennVolbeatShowPrepare(void)
{
    u32 i;

    if (!VolbeatShowTonight())
        return;
    for (i = 0; i < ARRAY_COUNT(sVolbeatDancers); i++)
    {
        struct ObjectEventTemplate *t = YardTemplate(sVolbeatDancers[i].localId);
        if (t == NULL)
            continue;
        t->graphicsId = OBJ_EVENT_GFX_MON_BASE + sVolbeatDancers[i].species;
        t->x = sVolbeatDancers[i].x;
        t->y = sVolbeatDancers[i].y;
        t->movementType = sVolbeatDancers[i].movementType;
        // Lit, the last one joins the dance where it stands.
        if (i == VOLBEAT_DIM && FlagGet(FLAG_HOENN_VOLBEAT_DONE))
            t->movementType = MOVEMENT_TYPE_WALK_IN_PLACE_RIGHT;
    }
}

// specialvar VAR_RESULT, HoennVolbeatShowRole: what the yard Pokémon you
// talked to is tonight. HOENN_VOLBEAT_ROLE_NONE: its usual self (the show
// isn't on, or it began after you came); _DANCER; _DIM: the one on the bank.
u16 HoennVolbeatShowRole(void)
{
    struct ObjectEventTemplate *t = YardTemplate(gSpecialVar_LastTalked);
    u32 i;

    if (t == NULL)
        return HOENN_VOLBEAT_ROLE_NONE;
    for (i = 0; i < ARRAY_COUNT(sVolbeatDancers); i++)
    {
        if (sVolbeatDancers[i].localId != gSpecialVar_LastTalked)
            continue;
        if (t->graphicsId != OBJ_EVENT_GFX_MON_BASE + sVolbeatDancers[i].species)
            return HOENN_VOLBEAT_ROLE_NONE;
        StringCopy(gStringVar1, GetSpeciesName(sVolbeatDancers[i].species));
        return i == VOLBEAT_DIM ? HOENN_VOLBEAT_ROLE_DIM : HOENN_VOLBEAT_ROLE_DANCER;
    }
    return HOENN_VOLBEAT_ROLE_NONE;
}

// specialvar VAR_RESULT, HoennVolbeatShowIsOn: for the PRETTY PETAL's owner and
// the hint line ("tonight" or "on FRIDAY").
bool16 HoennVolbeatShowIsOn(void)
{
    return VolbeatShowTonight();
}


// H40: how many of NEW MAUVILLE's three panels you've re-wired (in STR_VAR_1 too).
u16 HoennPowerPanelsDone(void)
{
    u16 count = FlagGet(FLAG_HOENN_POWER_PANEL_1) + FlagGet(FLAG_HOENN_POWER_PANEL_2) + FlagGet(FLAG_HOENN_POWER_PANEL_3);

    ConvertIntToDecimalStringN(gStringVar1, count, STR_CONV_MODE_LEFT_ALIGN, 1);
    return count;
}

// K27: your lead Pokémon (the first one that isn't an Egg and can still
// battle: the one that follows you), or NULL.
static struct Pokemon *FeudLeadMon(void)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gPlayerParty[i];
        if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && !GetMonData(mon, MON_DATA_IS_EGG)
         && GetMonData(mon, MON_DATA_HP) != 0)
            return mon;
    }
    return NULL;
}

// K27: SLATEPORT's chairman remembers the Pokémon he saw (its personality),
// so VERMILION's chairman can tell whether you brought him the same one.
void HoennFeudRecordLead(void)
{
    struct Pokemon *mon = FeudLeadMon();
    u32 personality = mon ? GetMonData(mon, MON_DATA_PERSONALITY) : 0;

    VarSet(VAR_HOENN_FEUD_MON_LO, personality & 0xFFFF);
    VarSet(VAR_HOENN_FEUD_MON_HI, personality >> 16);
}

// K27 (for the Kanto end): specialvar VAR_RESULT, HoennFeudSameMon is TRUE when
// your lead is the Pokémon SLATEPORT's chairman saw.
u16 HoennFeudSameMon(void)
{
    struct Pokemon *mon = FeudLeadMon();
    u32 personality;

    if (mon == NULL)
        return FALSE;
    personality = GetMonData(mon, MON_DATA_PERSONALITY);
    return (personality & 0xFFFF) == VarGet(VAR_HOENN_FEUD_MON_LO)
        && (personality >> 16) == VarGet(VAR_HOENN_FEUD_MON_HI);
}

// H24: specialvar VAR_RESULT, HoennPagesFound: how many of BIRCH's six pages
// you've picked up.
u16 HoennPagesFound(void)
{
    u32 i, n = 0;

    for (i = 0; i < HOENN_PAGES_COUNT; i++)
        n += FlagGet(FLAG_HOENN_PAGE_1 + i);
    return n;
}

// H25: specialvar VAR_RESULT, HoennTwinsRaceWinner: which WINGULL wins this
// morning's race (0 = the left one, 1 = the right one, 2 = a dead heat).
u16 HoennTwinsRaceWinner(void)
{
    return Random() % 3;
}

// H26: special HoennGiveRecipePokeblocks: MAY's mother's batch, five
// POKéBLOCKS (two pink, two red and a gold one) into your POKéBLOCK CASE.
// The script makes sure you have the case first.
void HoennGiveRecipePokeblocks(void)
{
    static const struct Pokeblock sBatch[] = {
        {PBLOCK_CLR_PINK, 0, 0, 30, 0, 0, 20},
        {PBLOCK_CLR_PINK, 0, 0, 30, 0, 0, 20},
        {PBLOCK_CLR_RED,  30, 0, 0, 0, 0, 20},
        {PBLOCK_CLR_RED,  30, 0, 0, 0, 0, 20},
        {PBLOCK_CLR_GOLD, 25, 25, 25, 25, 25, 30},
    };
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sBatch); i++)
        AddPokeblock(&sBatch[i]);
}

// H29: specialvar VAR_RESULT, HoennShroomishFacingIn: TRUE when at least two
// of the three SHROOMISH (LOCALID_HOENN_SHROOMISH_N/E/W around the clearing's
// middle tile; each turns between two directions, one of them inwards) are
// facing it as you step in.
u16 HoennShroomishFacingIn(void)
{
    static const u8 sFacingIn[] = {DIR_SOUTH, DIR_WEST, DIR_EAST}; // N, E, W of the middle
    u32 i, in = 0;

    for (i = 0; i < ARRAY_COUNT(sFacingIn); i++)
    {
        u8 objectId;

        if (TryGetObjectEventIdByLocalIdAndMap(LOCALID_HOENN_SHROOMISH_N + i, gSaveBlock1Ptr->location.mapNum,
                                               gSaveBlock1Ptr->location.mapGroup, &objectId))
            continue;
        if (gObjectEvents[objectId].facingDirection == sFacingIn[i])
            in++;
    }
    return in >= 2;
}

// H31: specialvar VAR_RESULT, HoennLeadWeakToStudent: TRUE if ROCK or GROUND
// moves are super effective on your lead Pokémon (the student's team is ROCK
// and GROUND), so his type chart says he wins.
u16 HoennLeadWeakToStudent(void)
{
    struct Pokemon *mon = &gPlayerParty[GetLeadMonIndex()];

    return GetOverworldTypeEffectiveness(mon, TYPE_ROCK) > UQ_4_12(1.0)
        || GetOverworldTypeEffectiveness(mon, TYPE_GROUND) > UQ_4_12(1.0);
}

// ---- H41: RYDEL's record ----------------------------------------------------
// Emerald's ROUTE 110 challenge (from the north gate on the MACH BIKE, which
// HnS's bicycle is in its fast gear) ends at the biker by the south gate, where
// FinishCyclingRoadChallenge (src/field_specials.c, one hook) hands the run here.
// RYDEL judges the last run you bring him: this week's target (a rotation of
// four, by the week) and his two records. The record times are estimates that
// Brock's playtest should check (Emerald's own "best" grade is 10 seconds).

#define RYDEL_RECORD_TIME   110  // tenths: his fastest run, bumps and all
#define RYDEL_RECORD_CLEAN  140  // tenths: his best run with no bumps

struct RydelTarget { u16 tenths; u8 hits; u16 item; };
static const struct RydelTarget sRydelTargets[4] =
{
    {200, 10, ITEM_CARBOS},
    {160,  5, ITEM_PP_UP},
    {250,  0, ITEM_CARBOS},
    {140, 20, ITEM_STAR_PIECE},
};

static const struct RydelTarget *RydelTarget(void)
{
    return &sRydelTargets[VarGet(VAR_HOENN_WEEK_SEEN) % ARRAY_COUNT(sRydelTargets)];
}

void HoennRydelRunDone(u32 frames, u8 hits)
{
    u32 tenths = frames / 6;

    if (!FlagGet(FLAG_HOENN_RYDEL_TOLD))
        return;
    if (tenths > 6000)
        tenths = 6000;
    if (tenths == 0)
        tenths = 1;
    VarSet(VAR_HOENN_RYDEL_TIME, tenths);
    VarSet(VAR_HOENN_RYDEL_HITS, hits);
}

// "12.3" from tenths of a second.
static void BufferTenths(u8 *dst, u16 tenths)
{
    dst = ConvertIntToDecimalStringN(dst, tenths / 10, STR_CONV_MODE_LEFT_ALIGN, 3);
    *dst++ = CHAR_PERIOD;
    ConvertIntToDecimalStringN(dst, tenths % 10, STR_CONV_MODE_LEFT_ALIGN, 1);
}

// This week's target: STR_VAR_1 the time, STR_VAR_2 the bumps, STR_VAR_3 the prize.
void HoennRydelBufferBoard(void)
{
    const struct RydelTarget *target = RydelTarget();

    BufferTenths(gStringVar1, target->tenths);
    ConvertIntToDecimalStringN(gStringVar2, target->hits, STR_CONV_MODE_LEFT_ALIGN, 2);
    CopyItemName(target->item, gStringVar3);
}

u16 HoennRydelWeeklyItem(void)
{
    return RydelTarget()->item;
}

// The last run you brought (TRUE if there was one; STR_VAR_1 its time, STR_VAR_2
// its bumps). VAR_0x8005: this week's target met and its prize not yet taken
// (the script sets the weekly flag once the item fits); VAR_0x8006: a new
// fastest time; VAR_0x8007: a new clean run (both records are set here). The
// run is used up.
u16 HoennRydelJudge(void)
{
    const struct RydelTarget *target = RydelTarget();
    u16 tenths = VarGet(VAR_HOENN_RYDEL_TIME);
    u16 hits = VarGet(VAR_HOENN_RYDEL_HITS);

    gSpecialVar_0x8005 = gSpecialVar_0x8006 = gSpecialVar_0x8007 = FALSE;
    if (tenths == 0)
        return FALSE;
    BufferTenths(gStringVar1, tenths);
    ConvertIntToDecimalStringN(gStringVar2, hits, STR_CONV_MODE_LEFT_ALIGN, 2);
    if (tenths <= target->tenths && hits <= target->hits && !FlagGet(FLAG_HOENN_WEEKLY_RYDEL_PRIZE))
        gSpecialVar_0x8005 = TRUE;
    if (tenths < RYDEL_RECORD_TIME && !FlagGet(FLAG_HOENN_RYDEL_REC_TIME))
    {
        FlagSet(FLAG_HOENN_RYDEL_REC_TIME);
        gSpecialVar_0x8006 = TRUE;
    }
    if (hits == 0 && tenths < RYDEL_RECORD_CLEAN && !FlagGet(FLAG_HOENN_RYDEL_REC_CLEAN))
    {
        FlagSet(FLAG_HOENN_RYDEL_REC_CLEAN);
        gSpecialVar_0x8007 = TRUE;
    }
    FlagSet(FLAG_HOENN_RYDEL_SEEN_RUN);
    VarSet(VAR_HOENN_RYDEL_TIME, 0);
    VarSet(VAR_HOENN_RYDEL_HITS, 0);
    return TRUE;
}

// ---- H42: the bard's song ---------------------------------------------------
// One word from each of six town signs (three words a town, chosen in
// data/scripts/hoenn_stories_hoenn.inc; the menu labels are these same texts).
// VAR_HOENN_BARD_WORDS keeps 2 bits a town: 0 none, 1-3 the word.

extern const u8 HoennSeek_Text_BardWordRustboro1[], HoennSeek_Text_BardWordRustboro2[], HoennSeek_Text_BardWordRustboro3[];
extern const u8 HoennSeek_Text_BardWordDewford1[], HoennSeek_Text_BardWordDewford2[], HoennSeek_Text_BardWordDewford3[];
extern const u8 HoennSeek_Text_BardWordSlateport1[], HoennSeek_Text_BardWordSlateport2[], HoennSeek_Text_BardWordSlateport3[];
extern const u8 HoennSeek_Text_BardWordLavaridge1[], HoennSeek_Text_BardWordLavaridge2[], HoennSeek_Text_BardWordLavaridge3[];
extern const u8 HoennSeek_Text_BardWordFortree1[], HoennSeek_Text_BardWordFortree2[], HoennSeek_Text_BardWordFortree3[];
extern const u8 HoennSeek_Text_BardWordLilycove1[], HoennSeek_Text_BardWordLilycove2[], HoennSeek_Text_BardWordLilycove3[];

static const u8 *const sBardWords[HOENN_BARD_TOWN_COUNT][3] =
{
    {HoennSeek_Text_BardWordRustboro1, HoennSeek_Text_BardWordRustboro2, HoennSeek_Text_BardWordRustboro3},
    {HoennSeek_Text_BardWordDewford1, HoennSeek_Text_BardWordDewford2, HoennSeek_Text_BardWordDewford3},
    {HoennSeek_Text_BardWordSlateport1, HoennSeek_Text_BardWordSlateport2, HoennSeek_Text_BardWordSlateport3},
    {HoennSeek_Text_BardWordLavaridge1, HoennSeek_Text_BardWordLavaridge2, HoennSeek_Text_BardWordLavaridge3},
    {HoennSeek_Text_BardWordFortree1, HoennSeek_Text_BardWordFortree2, HoennSeek_Text_BardWordFortree3},
    {HoennSeek_Text_BardWordLilycove1, HoennSeek_Text_BardWordLilycove2, HoennSeek_Text_BardWordLilycove3},
};

static const u8 *const sBardTowns[HOENN_BARD_TOWN_COUNT] =
{
    COMPOUND_STRING("RUSTBORO"), COMPOUND_STRING("DEWFORD"), COMPOUND_STRING("SLATEPORT"),
    COMPOUND_STRING("LAVARIDGE"), COMPOUND_STRING("FORTREE"), COMPOUND_STRING("LILYCOVE"),
};

static u32 BardWordOf(u32 town)
{
    return (VarGet(VAR_HOENN_BARD_WORDS) >> (town * 2)) & 3;
}

// VAR_0x8004 = town: TRUE if it already has a word (the word in STR_VAR_1).
u16 HoennBardTownHasWord(void)
{
    u32 town = gSpecialVar_0x8004, word;

    if (town >= HOENN_BARD_TOWN_COUNT)
        return FALSE;
    word = BardWordOf(town);
    if (word == 0)
        return FALSE;
    StringCopy(gStringVar1, sBardWords[town][word - 1]);
    return TRUE;
}

// VAR_0x8004 = town, VAR_RESULT = the menu's pick (0-2): note the word
// (STR_VAR_1). Returns how many towns have a word now (in STR_VAR_2 too).
u16 HoennBardSetWord(void)
{
    u32 town = gSpecialVar_0x8004, pick = gSpecialVar_Result, i, count = 0;
    u16 words = VarGet(VAR_HOENN_BARD_WORDS);

    if (town < HOENN_BARD_TOWN_COUNT && pick < 3)
    {
        words = (words & ~(3 << (town * 2))) | ((pick + 1) << (town * 2));
        VarSet(VAR_HOENN_BARD_WORDS, words);
        StringCopy(gStringVar1, sBardWords[town][pick]);
    }
    for (i = 0; i < HOENN_BARD_TOWN_COUNT; i++)
        count += (BardWordOf(i) != 0);
    ConvertIntToDecimalStringN(gStringVar2, count, STR_CONV_MODE_LEFT_ALIGN, 1);
    return count;
}

// How many towns have a word (STR_VAR_1), and the towns still missing
// (STR_VAR_2: "A, B and C", a scrolling line break after the third).
u16 HoennBardWordCount(void)
{
    u32 i, count = 0, missing = 0, left;
    u8 *dst = gStringVar2;

    for (i = 0; i < HOENN_BARD_TOWN_COUNT; i++)
        count += (BardWordOf(i) != 0);
    left = HOENN_BARD_TOWN_COUNT - count;
    *dst = EOS;
    for (i = 0; i < HOENN_BARD_TOWN_COUNT; i++)
    {
        if (BardWordOf(i) != 0)
            continue;
        if (missing > 0 && missing == left - 1)
            dst = StringCopy(dst, missing == 3 ? COMPOUND_STRING("\land ") : COMPOUND_STRING(" and "));
        else if (missing > 0)
            dst = StringCopy(dst, missing == 3 ? COMPOUND_STRING(",\l") : COMPOUND_STRING(", "));
        dst = StringCopy(dst, sBardTowns[i]);
        missing++;
    }
    ConvertIntToDecimalStringN(gStringVar1, count, STR_CONV_MODE_LEFT_ALIGN, 1);
    return count;
}

// VAR_0x8004 = verse 0 or 1: the words of its three towns in STR_VAR_1-3.
void HoennBardBufferVerse(void)
{
    u32 first = (gSpecialVar_0x8004 ? 3 : 0), i;
    u8 *const bufs[3] = {gStringVar1, gStringVar2, gStringVar3};

    for (i = 0; i < 3; i++)
    {
        u32 word = BardWordOf(first + i);
        StringCopy(bufs[i], word ? sBardWords[first + i][word - 1] : sBardWords[first + i][0]);
    }
}

static const u8 sBardRadioHeading[] = _("MAUVILLE's bard, a new song!");

// The radio: HOENN SOUND plays the song once, the first time you tune in after
// he's sung it (radio_segments.json: BARD_SONG). A heading and six lines.
u32 HoennRadioBardSong(const u8 **lines, u8 *bufs)
{
    u32 i;

    if (!FlagGet(FLAG_HOENN_BARD_DONE) || FlagGet(FLAG_HOENN_BARD_RADIO))
        return 0;
    FlagSet(FLAG_HOENN_BARD_RADIO);
    lines[0] = sBardRadioHeading;
    for (i = 0; i < HOENN_BARD_TOWN_COUNT; i++)
    {
        u8 *dst = bufs + i * HOENN_RADIO_BUF_SIZE;
        u32 word = BardWordOf(i);

        dst = StringCopy(dst, COMPOUND_STRING("{EMOJI_NOTE}The "));
        dst = StringCopy(dst, word ? sBardWords[i][word - 1] : sBardWords[i][0]);
        dst = StringCopy(dst, COMPOUND_STRING(" of "));
        StringCopy(dst, sBardTowns[i]);
        lines[1 + i] = bufs + i * HOENN_RADIO_BUF_SIZE;
    }
    return 1 + HOENN_BARD_TOWN_COUNT;
}

#endif // IS_HNS

// ---- H68: the ELITE FOUR's open house ---------------------------------------

// TRUE on SUNDAYS once WALLACE is beaten (GetDayOfWeek, so the calendar the
// wall clocks set counts). The LEAGUE's door guards and EVER GRANDE's POKéMON
// CENTER both ask: the four are never in their rooms and at the table at once.
bool32 HoennE4OpenHouseToday(void)
{
    return FlagGet(FLAG_HOENN_STAMP_WALLACE) && GetDayOfWeek() == HOENN_SUNDAY;
}

// specialvar VAR_RESULT, HoennE4OpenHouse
u16 HoennE4OpenHouse(void)
{
    return HoennE4OpenHouseToday();
}
