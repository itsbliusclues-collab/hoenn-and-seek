// Hoenn & Seek 2.3 H69: the stolen ORBS, the road to KYOGRE and GROUDON.
//
// Some of MAXIE's and ARCHIE's old followers never changed. BLAZE (MAGMA) and
// RIPTIDE (AQUA) steal the ORBS from MT. PYRE to call the titans home:
//
//   1 HUNT      the old man's stands are empty. The RED ORB is on a drill in an
//               old dig under the MAGMA HIDEOUT, the BLUE ORB in a sunken shrine
//               under ROUTE 129; either half first. TABITHA and ROUTE 124's
//               rescue crew point the way.
//   2 SEAFOAM   both are safe. The thieves took the ferry to KANTO, and their old
//               leaders went after them.
//   3 STORM     rain on ROUTE 19 and burning sun on ROUTE 20, every day until the
//               double battle on SEAFOAM's beach.
//   6 DONE      you keep the ORBS (FLAG_HOENN_GOT_ORBS), and the titans' fog days
//               work as they always have (2.0 part 36, src/hoenn_lane_b.c).
//
// Someone who had the ORBS before this story was added keeps them, and their
// fog days: FLAG_HOENN_ORBS_LEGACY makes the thieves cut copies instead, so the
// two halves give no items.
//
// Hooks: HoennUpdateOrbs() on every map load (from HoennUpdateStories),
// HoennOrbsStormWeather() in HoennCycleMapWeather (src/hoenn_time.c),
// HoennOrbsDueCall() at the end of the event-call chain. Scenes are in
// data/scripts/hoenn_stories_orbs.inc, sprites and vents in
// tools/hoenn/draw_orbs_art.py, the maps' blocks in data/hoenn/orbs/.
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "event_scripts.h"
#include "field_camera.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "hoenn.h"
#include "script.h"
#include "sound.h"
#include "task.h"
#include "constants/hoenn_events_2_3.h"
#include "constants/hoenn_phone.h"
#include "constants/map_groups.h"
#include "constants/songs.h"
#include "constants/weather.h"

#if IS_HNS

extern const u8 HoennSeek_EventScript_DigSteam[];

#define ON_MAP(map) (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(map) && gSaveBlock1Ptr->location.mapNum == MAP_NUM(map))

static void FlagSetTo(u16 flag, bool32 set)
{
    if (set)
        FlagSet(flag);
    else
        FlagClear(flag);
}

static bool32 OrbsStormOn(void)
{
    u32 state = VarGet(VAR_HOENN_ORBS_STATE);

    return state == HOENN_ORBS_SEAFOAM || state == HOENN_ORBS_STORM;
}

// Every map load, before objects spawn.
void HoennUpdateOrbs(void)
{
    u32 state = VarGet(VAR_HOENN_ORBS_STATE);

    FlagSetTo(FLAG_HOENN_HIDE_ORBS_BUOY, !FlagGet(FLAG_HOENN_ORBS_TOLD_CREW) || state >= HOENN_ORBS_DONE);
    FlagSetTo(FLAG_HOENN_HIDE_ORBS_THIEVES, !OrbsStormOn());
    FlagSet(FLAG_HOENN_HIDE_ORBS_LEADERS);
    FlagSetTo(FLAG_HOENN_HIDE_ORBS_REFORMED, state < HOENN_ORBS_DONE);
    // MAXIE and ARCHIE are on their way to SEAFOAM. The last scene clears this.
    if (OrbsStormOn())
    {
        FlagSet(FLAG_HOENN_HIDE_SUMMIT_LEADERS);
        FlagSet(FLAG_HOENN_WEEKEND_SPOT_MISTY); // she'd be standing in the middle of it
    }
}

// The start of every map load's weather (HoennCycleMapWeather): the split sky,
// whatever the day. WEATHER_NONE when the story has nothing to say.
u8 HoennOrbsStormWeather(void)
{
    if (!OrbsStormOn())
        return WEATHER_NONE;
    if (ON_MAP(MAP_ROUTE19_HNS))
        return WEATHER_DOWNPOUR;
    if (ON_MAP(MAP_ROUTE20_HNS))
        return WEATHER_DROUGHT;
    return WEATHER_NONE;
}

// Near the end of the event-call chain (src/hoenn_phone.c).
u16 HoennOrbsDueCall(void)
{
    u32 state = VarGet(VAR_HOENN_ORBS_STATE);

    if (!FlagGet(FLAG_HOENN_BM_PHONE))
        return HOENN_CALL_NONE;
    if (state == HOENN_ORBS_HUNT && !FlagGet(FLAG_HOENN_CALL_ORBS_STOLEN) && !ON_MAP(MAP_MT_PYRE_SUMMIT))
        return HOENN_CALL_ORBS_STOLEN;
    if (state == HOENN_ORBS_DONE && !FlagGet(FLAG_HOENN_CALL_ORBS_SAFE) && !ON_MAP(MAP_ROUTE20_HNS))
        return HOENN_CALL_ORBS_SAFE;
    return HoennSkyDueCall(); // src/hoenn_stories_sky.c
}

// ---- The dig's steam vents ---------------------------------------------------
//
// Three rows of vents close the dig's two narrow places. Each row blows for half
// of its cycle, and neighbors blow at different times. A row is drawn by swapping
// its blocks for the steaming ones, which stay walkable: stand in the steam and
// the script pushes you back south, the way you came in. The task goes with every
// battle and menu, so the map's ON_RESUME starts it again.

#define METATILE_DIG_VENT       0x3B9
#define METATILE_DIG_VENT_STEAM 0x3BE // and 0x3BF, the cloud's other step

#define STEAM_CYCLE 192 // frames
#define STEAM_ON     96

static const struct { u8 x, y, width, offset; } sVentRows[] =
{
    { 8, 31, 4,   0},
    { 8, 29, 4,  96},
    {15, 17, 4,  48},
};

#define tTimer data[0]
#define tDrawn data[1] // a bit per row: which ones are drawn steaming
#define STEAM_BILLOW 16 // frames per step of the cloud

static bool32 RowIsSteaming(u32 row, u32 timer)
{
    return (timer + sVentRows[row].offset) % STEAM_CYCLE < STEAM_ON;
}

static void DrawVentRow(u32 row, bool32 steam, u32 step)
{
    u32 i;

    for (i = 0; i < sVentRows[row].width; i++)
    {
        s16 x = sVentRows[row].x + i + MAP_OFFSET, y = sVentRows[row].y + MAP_OFFSET;

        MapGridSetMetatileIdAt(x, y, steam ? METATILE_DIG_VENT_STEAM + ((i + step) & 1) : METATILE_DIG_VENT);
        CurrentMapDrawMetatileAt(x, y);
    }
}

static void Task_DigVents(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 row;
    s16 x, y;

    if (!ON_MAP(MAP_MAGMA_DIG_HOENN))
    {
        DestroyTask(taskId);
        return;
    }
    tTimer = (tTimer + 1) % STEAM_CYCLE;
    PlayerGetDestCoords(&x, &y);
    x -= MAP_OFFSET;
    y -= MAP_OFFSET;
    for (row = 0; row < ARRAY_COUNT(sVentRows); row++)
    {
        bool32 steam = RowIsSteaming(row, tTimer);

        if (steam != ((tDrawn >> row) & 1) || (steam && tTimer % STEAM_BILLOW == 0))
        {
            DrawVentRow(row, steam, tTimer / STEAM_BILLOW);
            tDrawn = (tDrawn & ~(1 << row)) | (steam << row);
        }
        if (steam && y == sVentRows[row].y && x >= sVentRows[row].x && x < sVentRows[row].x + sVentRows[row].width
         && gPlayerAvatar.tileTransitionState == T_NOT_MOVING && !ArePlayerFieldControlsLocked() && !ScriptContext_IsEnabled())
        {
            LockPlayerFieldControls();
            ScriptContext_SetupScript(HoennSeek_EventScript_DigSteam);
        }
    }
}

// special HoennDigVentsStart: from the dig's ON_RESUME.
void HoennDigVentsStart(void)
{
    u32 row;
    u8 taskId;

    if (FuncIsActiveTask(Task_DigVents))
        return;
    taskId = CreateTask(Task_DigVents, 80);
    for (row = 0; row < ARRAY_COUNT(sVentRows); row++)
        if (MapGridGetMetatileIdAt(sVentRows[row].x + MAP_OFFSET, sVentRows[row].y + MAP_OFFSET) != METATILE_DIG_VENT)
            gTasks[taskId].tDrawn |= 1 << row;
}

#undef tTimer
#undef tDrawn

#endif // IS_HNS
