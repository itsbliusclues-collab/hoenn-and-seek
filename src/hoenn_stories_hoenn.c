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
#include "global.h"
#include "battle_util.h"
#include "field_specials.h"
#include "battle_setup.h"
#include "data.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "hoenn.h"
#include "pokeblock.h"
#include "random.h"
#include "rtc.h"
#include "constants/flags.h"
#include "constants/vars.h"
#include "constants/opponents.h"
#include "constants/hoenn_events_2_3.h"
#include "constants/map_groups.h"
#include "constants/event_object_movement.h"
#include "constants/map_event_ids.h"
#include "constants/hoenn_custom.h"
#include "constants/hoenn_events.h"
#include "constants/hoenn_weekends.h"
#include "hoenn_time.h"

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

static const u16 sHoennStoryTrainers[] = {
    HOENN_STORY_TRAINER_TWINS,   // H25
    HOENN_STORY_TRAINER_CLASS,   // H31
    HOENN_STORY_TRAINER_DWAYNE,  // H36
    HOENN_STORY_TRAINER_JOHANNA, // H36
    HOENN_STORY_TRAINER_SIMON,   // H36
};

bool32 HoennIsHoennStoryTrainer(const struct Trainer *trainer)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sHoennStoryTrainers); i++)
        if (GetTrainerStructFromId(sHoennStoryTrainers[i]) == trainer)
            return TRUE;
    return FALSE;
}

// ---- Map loads ------------------------------------------------------------

static void FlagSetTo(u16 flag, bool32 set)
{
    if (set)
        FlagSet(flag);
    else
        FlagClear(flag);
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
}

// ---- Specials ---------------------------------------------------------------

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

#endif // IS_HNS
