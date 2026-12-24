// Hoenn & Seek 2.3: the sky's answer, RAYQUAZA's story after the stolen ORBS (H69).
//
// Before this, SKY PILLAR's carving simply handed out the JADE ORB. Now RAYQUAZA has
// a reason to come: KYOGRE and GROUDON, who slept a sea apart, travel with one trainer,
// and the weather doesn't know what to do about it.
//
//   RESTLESS  MAY calls about the WEATHER INSTITUTE. MAXIE and ARCHIE leave MT. PYRE
//             and wait outside SKY PILLAR. With both titans in the party, the carving
//             plays the meeting and gives the JADE ORB
//   SHOWN     you've seen RAYQUAZA fly west; the two outside want to talk about it
//   WEST      they've gone home. RAYQUAZA is in the EMBEDDED TOWER at noon (part 36's
//             rules, src/hoenn_lane_b.c), and the first time it comes down in a scene
//   ENDING    it's yours: the old man on MT. PYRE has to change his legend
//   OWED      he told it, but your BAG had no room for the thanks
//   DONE
//
// Only talking to the pair moves SHOWN to WEST. The tower doesn't ask for it, so a
// player who flies off the roof is never stuck, and catching RAYQUAZA jumps to ENDING
// from anywhere (also for a save that caught it long ago). The story waits for the
// ORB story's very end, and for MAXIE and ARCHIE to be on MT. PYRE: another story that
// sends them away sets FLAG_HOENN_HIDE_SUMMIT_LEADERS too.
//
// Scenes are in data/scripts/hoenn_stories_sky.inc.
#include "global.h"
#include "event_data.h"
#include "field_weather.h"
#include "hoenn.h"
#include "palette.h"
#include "script.h"
#include "task.h"
#include "constants/hoenn_events_2_3.h"
#include "constants/hoenn_phone.h"
#include "constants/rgb.h"

#if IS_HNS

static bool32 LeadersAtPillar(void)
{
    u32 state = VarGet(VAR_HOENN_SKY_STATE);

    return state == HOENN_SKY_RESTLESS || state == HOENN_SKY_SHOWN;
}

// Every map load, right after HoennUpdateOrbs and before objects spawn.
void HoennUpdateSky(void)
{
    u32 state = VarGet(VAR_HOENN_SKY_STATE);

    if (state < HOENN_SKY_ENDING && FlagGet(FLAG_HOENN_CAUGHT_KYOGRE) && FlagGet(FLAG_HOENN_CAUGHT_GROUDON)
     && VarGet(VAR_HOENN_ORBS_STATE) == HOENN_ORBS_DONE && FlagGet(FLAG_HOENN_ORBS_REWARDED))
    {
        if (FlagGet(FLAG_HOENN_CAUGHT_RAYQUAZA))
        {
            if (LeadersAtPillar())
                FlagClear(FLAG_HOENN_HIDE_SUMMIT_LEADERS);
            VarSet(VAR_HOENN_SKY_STATE, HOENN_SKY_ENDING);
        }
        else if (state == HOENN_SKY_NOT_STARTED && !FlagGet(FLAG_HOENN_HIDE_SUMMIT_LEADERS))
        {
            VarSet(VAR_HOENN_SKY_STATE, HOENN_SKY_RESTLESS);
        }
    }
    if (LeadersAtPillar())
    {
        FlagSet(FLAG_HOENN_HIDE_SUMMIT_LEADERS);
        FlagClear(FLAG_HOENN_HIDE_PILLAR_LEADERS);
    }
    else
    {
        FlagSet(FLAG_HOENN_HIDE_PILLAR_LEADERS);
    }
    FlagSet(FLAG_HOENN_HIDE_SKY_TRIO); // only the carving's scenes show them
}

// From HoennOrbsDueCall: MAY about the WEATHER INSTITUTE.
u16 HoennSkyDueCall(void)
{
    if (FlagGet(FLAG_HOENN_BM_PHONE) && VarGet(VAR_HOENN_SKY_STATE) == HOENN_SKY_RESTLESS && !FlagGet(FLAG_HOENN_CALL_SKY))
        return HOENN_CALL_SKY;
    return HoennTempleDueCall(); // src/hoenn_stories_temple.c
}

// ---- The green light in the tower ---------------------------------------------

#define SKY_LIGHT RGB(10, 31, 16)
#define SKY_LIGHT_PEAK 12 // of 16
#define tStep data[0]

// A normal palette fade starts from the bare palettes, so it would drop the cave's
// shade for good. This lays the light over the shaded colors instead.
static u16 Lit(u32 color, s32 coeff)
{
    s32 r = GET_R(color), g = GET_G(color), b = GET_B(color);

    return RGB(r + (GET_R(SKY_LIGHT) - r) * coeff / 16,
               g + (GET_G(SKY_LIGHT) - g) * coeff / 16,
               b + (GET_B(SKY_LIGHT) - b) * coeff / 16);
}

static void Task_SkyLight(u8 taskId)
{
    s32 step = ++gTasks[taskId].tStep;
    s32 coeff = step <= SKY_LIGHT_PEAK ? step : SKY_LIGHT_PEAK - (step - SKY_LIGHT_PEAK) / 3;
    u32 i;

    if (coeff < 0)
        coeff = 0;
    ApplyWeatherColorMapToPals(0, 32); // the room as it always looks…
    for (i = 0; i < PLTT_BUFFER_SIZE; i++) // …and the light over it
        gPlttBufferFaded[i] = Lit(gPlttBufferFaded[i], coeff);
    if (step > SKY_LIGHT_PEAK && coeff == 0)
    {
        DestroyTask(taskId);
        ScriptContext_Enable();
    }
}

// special HoennSkyLight, then waitstate: a green light passes over the whole screen.
void HoennSkyLight(void)
{
    CreateTask(Task_SkyLight, 80);
}

#else

void HoennUpdateSky(void) {}
u16 HoennSkyDueCall(void) { return 0; }
void HoennSkyLight(void) {}

#endif
