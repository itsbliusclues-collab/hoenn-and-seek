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
#include "global.h"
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
#include "hoenn_time.h"

#if IS_HNS

// ---- Trainers -------------------------------------------------------------

// Unused Emerald rematch slots from M to Z (the Kanto stories take A to L),
// renamed in data/hoenn/trainer_parties.party and listed in LATE_TRAINERS
// (tools/hoenn/gen_hoenn_ids.py).
#define HOENN_STORY_TRAINER_TWINS TRAINER_MADELINE_2 // H25: the twins' double

static const u16 sHoennStoryTrainers[] = {
    HOENN_STORY_TRAINER_TWINS,   // H25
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

#endif // IS_HNS
