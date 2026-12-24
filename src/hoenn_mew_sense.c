// Hoenn & Seek 2.3 (Bryan's Dec 9 notes, section 3; text approved by Aidan,
// Dec 23): MEW, with MEWTWO beside you.
//
// MEWTWO was cloned from MEW, so it senses MEW before you do. The dawn blurs on
// ROUTE 1, ROUTE 22 and ROUTE 101 (2.0 part 35a, hoenn_lane_b.inc) no longer
// just sit there: they stay hidden until MEWTWO, walking behind you, comes
// within a screen of one. It stops, turns to the grass, and only then does the
// blur show (data/scripts/hoenn_mew_sense.inc). Everything after that, the ring
// of triggers, the dash and the chart's pieces, is part 35a's.
//
// It's checked on every step rather than on arrival, so it doesn't matter where
// you come in, or whether you only send MEWTWO out once you're there. Pieces
// found before this was added still count.
//
// With HnS's FOLLOWER option off nobody walks behind you, so a MEWTWO at the
// front of the party does instead: its POKé BALL shakes.
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "hoenn.h"
#include "overworld.h"
#include "pokemon.h"
#include "rtc.h"
#include "script.h"

#if IS_HNS
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/hoenn_events.h"
#include "constants/map_groups.h"
#include "constants/map_event_ids.h"
#include "constants/maps.h"
#include "constants/species.h"

extern const u8 HoennSeek_EventScript_MewtwoSenses[];

static const struct
{
    u16 map;
    u8 localId;
} sBlurs[HOENN_MEW_SIGHTINGS] = { // by HOENN_MEW_*
    [HOENN_MEW_ROUTE1]   = {MAP_ROUTE1_HNS, LOCALID_HOENN_MEW_BLUR_ROUTE1},
    [HOENN_MEW_ROUTE22]  = {MAP_ROUTE22_HNS, LOCALID_HOENN_MEW_BLUR_ROUTE22},
    [HOENN_MEW_ROUTE101] = {MAP_ROUTE101, LOCALID_HOENN_MEW_BLUR_ROUTE101},
};

static EWRAM_DATA u8 sMewtwoMoves[2] = {0};

// Which of the three this map is, or HOENN_MEW_SIGHTINGS.
static u32 BlurHere(void)
{
    u32 i, map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;

    for (i = 0; i < HOENN_MEW_SIGHTINGS; i++)
        if (sBlurs[i].map == map)
            break;
    return i;
}

// The blur's tile, whether or not it's showing.
static bool32 BlurTile(u32 place, s32 *x, s32 *y)
{
    const struct ObjectEventTemplate *t;

    if (place >= HOENN_MEW_SIGHTINGS)
        return FALSE;
    t = GetObjectEventTemplateByLocalIdAndMap(sBlurs[place].localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
    if (t == NULL)
        return FALSE;
    *x = t->x + MAP_OFFSET;
    *y = t->y + MAP_OFFSET;
    return TRUE;
}

static u32 MewtwoWithYou(void)
{
    struct Pokemon *mon = HoennVisibleFollowerMon();

    if (mon != NULL)
        return GetMonData(mon, MON_DATA_SPECIES) == SPECIES_MEWTWO ? HOENN_MEWTWO_FOLLOWS : HOENN_MEWTWO_AWAY;
    if (gSaveBlock3Ptr->challengeSettings.followerEnable == 1 // the option is off (sic: 1 = disabled)
     && (mon = GetFirstLiveMon()) != NULL && GetMonData(mon, MON_DATA_SPECIES) == SPECIES_MEWTWO)
        return HOENN_MEWTWO_IN_BALL;
    return HOENN_MEWTWO_AWAY;
}

// specialvar VAR_RESULT, HoennMewtwoWatches: is MEWTWO with you (HOENN_MEWTWO_*)?
// If it's walking behind you, it turns to where the blur is, or was.
u16 HoennMewtwoWatches(void)
{
    u32 with = MewtwoWithYou();
    struct ObjectEvent *follower = GetFollowerObject();
    s32 x, y;

    if (with == HOENN_MEWTWO_FOLLOWS && BlurTile(BlurHere(), &x, &y))
    {
        sMewtwoMoves[0] = GetFaceDirectionMovementAction(HoennDirToward(follower->currentCoords.x, follower->currentCoords.y, x, y));
        sMewtwoMoves[1] = MOVEMENT_ACTION_STEP_END;
        HoennStartMoves(follower, sMewtwoMoves);
    }
    return with;
}

// special HoennMewtwoStepsAfter: one step after the blur (VAR_0x8005 FALSE), or
// back again (TRUE). VAR_RESULT: whether it moved; it won't if something's in
// the way, and then there's no step back either.
void HoennMewtwoStepsAfter(void)
{
    struct ObjectEvent *follower = GetFollowerObject();
    u32 dir;
    s32 dx = 0, dy = 0;

    gSpecialVar_Result = FALSE;
    if (MewtwoWithYou() != HOENN_MEWTWO_FOLLOWS)
        return;
    dir = follower->facingDirection;
    if (gSpecialVar_0x8005)
        dir = GetOppositeDirection(dir);
    dx = dir == DIR_EAST ? 1 : dir == DIR_WEST ? -1 : 0;
    dy = dir == DIR_SOUTH ? 1 : dir == DIR_NORTH ? -1 : 0;
    if (!HoennOpenTileFor(follower, follower->currentCoords.x + dx, follower->currentCoords.y + dy))
        return;
    sMewtwoMoves[0] = GetWalkNormalMovementAction(dir);
    sMewtwoMoves[1] = MOVEMENT_ACTION_STEP_END;
    HoennStartMoves(follower, sMewtwoMoves);
    gSpecialVar_Result = TRUE;
}

// One hook line in TryStartStepCountScript (src/field_control_avatar.c).
bool32 HoennMewSenseOnStep(void)
{
    u32 place = BlurHere();
    s32 x, y;

    if (place >= HOENN_MEW_SIGHTINGS || !FlagGet(FLAG_HOENN_HIDE_MEW_BLUR))
        return FALSE; // not here, or it's out already
    if (!HoennMewBlurDue(place) || MewtwoWithYou() == HOENN_MEWTWO_AWAY)
        return FALSE;
    if (!BlurTile(place, &x, &y) || !HoennTileOnScreen(x, y))
        return FALSE;
    gSpecialVar_0x8004 = sBlurs[place].localId;
    ScriptContext_SetupScript(HoennSeek_EventScript_MewtwoSenses);
    return TRUE;
}

#endif // IS_HNS
