// Hoenn & Seek 2.3 P11: OFFICER JENNY's city cases (design: hoenn-docs/2.3-jenny.md).
//
// Three OFFICER JENNYs, sisters, one per region. Each is posted in one city at a
// time with one small case; once you've solved it she moves on to the next city
// and calls you from there. Johto's cases follow TEAM ROCKET's story (the WELL,
// the RADIO TOWER...), so a case can wait on the story: its "gate".
//
// THE DATA
//   data/hoenn/jenny_cases.json → tools/hoenn/gen_hoenn_jenny.py →
//   src/data/hoenn_jenny.h (the tables below) and data/scripts/hoenn_jenny_cases.inc
//   (every text, and one script per case "lead"). The generator also places her
//   objects (one per case city, LOCALID_HOENN_JENNY_<KEY>) and the lead
//   objects (LOCALID_HOENN_JENNY_LEAD_<KEY>) in the maps. Her own talk script is
//   hand-written: data/scripts/hoenn_jenny.inc.
//
// ONE TRACKER PER REGION
//   VAR_HOENN_JENNY_<REGION> = cases solved * HOENN_JENNY_STEPS + step, where the
//   step is NEW (not briefed), BRIEFED (the lead is out) or LEAD (the lead is
//   done; report back). The case she's on is the region's case number "solved";
//   once all are solved she stays at the last case's city for good. The journal
//   reads the tracker directly (each case's row: heard = briefed, found = solved),
//   so a case needs no flag of its own.
//
// WHERE SHE IS
//   HoennUpdateJenny() runs on every map load (after the festivals,
//   src/hoenn_2_1_lane_b.c). All of a region's JENNY objects share one hide flag,
//   and all its lead objects another: the flag is cleared only on the map where the
//   current one should be. So she disappears from her old city and appears in the
//   new one with no flag per city.
//
// LEADS
//   talk (a person or Pokémon to find), trainer (a suspect to beat), wild (a
//   Pokémon culprit to catch or knock out) or event (an event the game already
//   has; the case's "done" conditions say when it happened, which may be before
//   she asked). The generated lead scripts end in HoennSeek_EventScript_JennyLeadDone,
//   which calls HoennJennyLeadDone.
//
// THE TAKEOVER
//   While TEAM ROCKET holds GOLDENROD (VAR_GOLDENROD_CITY_STATE 6-9) and
//   JOHTO's cases aren't finished, she's in GOLDENROD's street with her ARCANINE,
//   facing a grunt and his KOFFING (FLAG_HOENN_JENNY_HIDE_STANDOFF, hand-placed
//   objects LOCALID_HOENN_STANDOFF_*), not in her case city. Her case leads stay.
//
// THE CALL
//   HOENN_CALL_JENNY rings after each case but the region's last: she calls from the
//   new city (the case's "call" text). VAR_HOENN_JENNY_CALLS keeps 4 bits per region,
//   the number of cases she has called about. Brock (Dec 6): it rang right after the
//   report and felt immediate, so it now waits until you're near her new city: in
//   it or on a map connected to it (the case's call maps, see "call_near").
//
// TEXTS THAT KNOW THE STORY
//   Any of a case's texts can have variants, each with hint-engine conditions; the
//   first that holds wins, else the plain text. Brock (Dec 6): when she says she's
//   off to a city whose TEAM ROCKET you've already beaten (the SLOWPOKE WELL, the
//   RADIO TOWER, CERULEAN's thief), she and her call from there say so.
//
// LEAVING
//   After the report she walks off (HoennJennyLeave), and her GROWLITHE (the people's
//   pet the pet generator gives her, same hide flag, next to her) follows her out
//   (Brock, Dec 7: it used to stay behind until the next map load).
#include "global.h"
#include "event_data.h"
#include "hoenn.h"
#include "hoenn_hints.h"
#include "rtc.h"
#include "script.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "field_player_avatar.h"
#include "metatile_behavior.h"
#include "script_movement.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "data.h"
#include "constants/items.h"
#include "constants/opponents.h"
#include "constants/hoenn_events.h"
#include "constants/hoenn_events_2_1.h"
#include "constants/region_map_sections.h"
#include "string_util.h"
#include "regions.h"
#include "region_map.h"
#include "overworld.h"
#include "malloc.h"

#if IS_HNS

enum
{
    JENNY_LEAD_TALK,
    JENNY_LEAD_TRAINER,
    JENNY_LEAD_WILD,
    JENNY_LEAD_EVENT,
};

#define HOENN_JENNY_TEXT_COUNT (HOENN_JENNY_TEXT_CALL + 1)

// A text that replaces one of the case's HOENN_JENNY_TEXT_* while its conditions hold.
struct HoennJennyVariant
{
    u8 slot; // HOENN_JENNY_TEXT_*
    u8 condCount;
    const struct HoennHintCond *conds;
    const u8 *text;
};

struct HoennJennyCase
{
    u16 cityMap;  // MAP_* (group << 8 | num) where she stands for this case
    u16 leadMap;  // MAP_* of the lead object (event leads: MAP_UNDEFINED)
    u8 leadKind;  // JENNY_LEAD_*
    u8 rewardCount;
    u16 rewardItem;
    u8 leaveDir; // DIR_*: the way she walks off after her report (DIR_NONE: away from you)
    u8 leadLeaveDir; // DIR_*: the way a talk or trainer lead walks off (DIR_NONE: away from you)
    const struct HoennHintCond *appears; // she's only in the city once these hold
    u8 appearsCount;
    const struct HoennHintCond *gate; // the case opens when these hold
    u8 gateCount;
    const struct HoennHintCond *done; // event leads: done when these hold
    u8 doneCount;
    const struct HoennHintCond *leadAppears; // the lead object is only out while these hold (P11b: PETREL at night)
    u8 leadAppearsCount;
    const struct HoennJennyVariant *variants; // checked in order before texts[]
    u8 variantCount;
    const u16 *callMaps; // MAP_*: her call from this city only rings on these (NULL: anywhere)
    u8 callMapCount;
    const u8 (*beat)[2]; // the tiles where her night walk turns (P11d, src/hoenn_jenny_patrol.c)
    u8 beatLen;
    bool8 beatQuiet; // she only walks it while no case is open here
    const struct HoennHintCond *beatIf; // ...and while these hold
    u8 beatIfCount;
    const u8 *texts[HOENN_JENNY_TEXT_COUNT]; // HOENN_JENNY_TEXT_* (TEXT_DONE comes from the region)
};

struct HoennJennyRegion
{
    u16 var;      // the tracker
    u16 hideFlag; // shared by every JENNY object of the region
    u16 leadFlag; // shared by every lead object of the region
    u8 firstCase; // index in sJennyCases
    u8 caseCount;
    const u8 *doneText;
};

#include "data/hoenn_jenny.h"

STATIC_ASSERT(ARRAY_COUNT(sJennyRegions) == HOENN_JENNY_REGIONS, JennyRegionCount);

static u32 GetRegionId(void)
{
    return gSpecialVar_0x8004 < HOENN_JENNY_REGIONS ? gSpecialVar_0x8004 : HOENN_JENNY_JOHTO;
}

static u32 Solved(const struct HoennJennyRegion *r)
{
    u32 solved = VarGet(r->var) / HOENN_JENNY_STEPS;
    return solved < r->caseCount ? solved : r->caseCount;
}

static u32 Step(const struct HoennJennyRegion *r)
{
    return Solved(r) < r->caseCount ? VarGet(r->var) % HOENN_JENNY_STEPS : HOENN_JENNY_STEP_NEW;
}

// The case she's on (or, once every case is solved, the last one: she stays there).
static const struct HoennJennyCase *CurrentCase(const struct HoennJennyRegion *r)
{
    u32 n = Solved(r);

    if (n >= r->caseCount)
        n = r->caseCount - 1;
    return &sJennyCases[r->firstCase + n];
}

static bool32 LeadDone(const struct HoennJennyRegion *r, const struct HoennJennyCase *c)
{
    if (c->leadKind == JENNY_LEAD_EVENT)
        return HoennHintConditionsHold(c->done, c->doneCount);
    return Step(r) == HOENN_JENNY_STEP_LEAD;
}

static u16 CurrentMap(void)
{
    return (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
}

// On every map load (HoennUpdateLeaderWeekends): only the current JENNY and her
// current lead are out.
// TEAM ROCKET holds GOLDENROD: MAHOGANY sets state 6 (and shows the grunts), the
// RADIO TOWER's rescue sets 10. (FLAG_HIDE_GOLDENROD_ROCKETS alone won't do: it's
// clear until your first visit to GOLDENROD too.)
static bool32 RocketTakeover(void)
{
    u16 state = VarGet(VAR_GOLDENROD_CITY_STATE);
    return state >= 6 && state < 10;
}

void HoennUpdateJenny(void)
{
    u32 i;
    u16 map = CurrentMap();
    bool32 takeover = RocketTakeover();

    for (i = 0; i < HOENN_JENNY_REGIONS; i++)
    {
        const struct HoennJennyRegion *r = &sJennyRegions[i];
        const struct HoennJennyCase *c;

        FlagSet(r->hideFlag);
        FlagSet(r->leadFlag);
        if (r->caseCount == 0) // a region with no cases yet (P11b, P11c)
            continue;
        c = CurrentCase(r);
        // During the takeover JOHTO's JENNY is in GOLDENROD's street, holding off a
        // grunt with her ARCANINE (the standoff objects), not in her case city.
        if (c->cityMap == map && HoennHintConditionsHold(c->appears, c->appearsCount)
         && !(i == HOENN_JENNY_JOHTO && takeover && Solved(r) < r->caseCount))
            FlagClear(r->hideFlag);
        if (Solved(r) < r->caseCount && Step(r) == HOENN_JENNY_STEP_BRIEFED
         && c->leadKind != JENNY_LEAD_EVENT && c->leadMap == map
         && HoennHintConditionsHold(c->leadAppears, c->leadAppearsCount))
            FlagClear(r->leadFlag);
    }
    // Dec 11: her POKéGEAR contact. She takes your number with the first case's
    // report (SENTRET's says so); a save from before gets it on its next map load.
    if (!FlagGet(FLAG_HOENN_JENNY_PHONE))
    {
        for (i = 0; i < HOENN_JENNY_REGIONS; i++)
        {
            if (Solved(&sJennyRegions[i]) != 0)
                FlagSet(FLAG_HOENN_JENNY_PHONE);
        }
    }
    // P11b: VIRIDIAN's gauntlet objects only come out during its scene (hoenn_jenny.inc).
    FlagSet(FLAG_HOENN_JENNY_HIDE_GAUNTLET_1);
    FlagSet(FLAG_HOENN_JENNY_HIDE_GAUNTLET_2);
    FlagSet(FLAG_HOENN_JENNY_HIDE_GAUNTLET_3);
    FlagSet(FLAG_HOENN_JENNY_HIDE_GAUNTLET_4);
    // Aidan, Dec 4: she isn't idle while ROCKET holds the city.
    if (takeover && Solved(&sJennyRegions[HOENN_JENNY_JOHTO]) < sJennyRegions[HOENN_JENNY_JOHTO].caseCount)
        FlagClear(FLAG_HOENN_JENNY_HIDE_STANDOFF);
    else
        FlagSet(FLAG_HOENN_JENNY_HIDE_STANDOFF);
}

// P11d: the round `region`'s JENNY walks at night on this map, or NULL if she isn't
// here or has a reason to stay where she is (src/hoenn_jenny_patrol.c).
const u8 (*HoennJennyBeat(u32 region, u32 *len))[2]
{
    const struct HoennJennyRegion *r = &sJennyRegions[region];
    const struct HoennJennyCase *c;

    if (FlagGet(r->hideFlag) || !HoennJennyBeatOpen(region))
        return NULL;
    c = CurrentCase(r);
    if (c->cityMap != CurrentMap())
        return NULL;
    *len = c->beatLen;
    return c->beat;
}

// Whether nothing in the story keeps `region`'s JENNY at her post, whichever map you're on.
bool32 HoennJennyBeatOpen(u32 region)
{
    const struct HoennJennyRegion *r = &sJennyRegions[region];
    const struct HoennJennyCase *c;

    if (r->caseCount == 0)
        return FALSE;
    c = CurrentCase(r);
    if (!HoennHintConditionsHold(c->appears, c->appearsCount) || !HoennHintConditionsHold(c->beatIf, c->beatIfCount))
        return FALSE;
    return !(c->beatQuiet && Solved(r) < r->caseCount
          && (Step(r) != HOENN_JENNY_STEP_NEW || HoennHintConditionsHold(c->gate, c->gateCount)));
}

u16 HoennJennyHideFlag(u32 region)
{
    return sJennyRegions[region].hideFlag;
}

// Whether she's holding off TEAM ROCKET in GOLDENROD (no time for a call, or a beat).
bool32 HoennJennyTakeover(void)
{
    return RocketTakeover();
}

// Vs. Seeker part 5: the city of a region's current case while she's working
// on it (briefing you, or waiting for your lead), for trainers' news. FALSE
// while she's waiting on the story, done, or holding off ROCKET in GOLDENROD.
bool32 HoennJennyNewsCity(u32 region, u16 *cityMap)
{
    const struct HoennJennyRegion *r;
    const struct HoennJennyCase *c;

    if (region >= HOENN_JENNY_REGIONS)
        return FALSE;
    r = &sJennyRegions[region];
    if (r->caseCount == 0 || Solved(r) >= r->caseCount)
        return FALSE;
    if (region == HOENN_JENNY_JOHTO && RocketTakeover())
        return FALSE;
    c = CurrentCase(r);
    if (!HoennHintConditionsHold(c->appears, c->appearsCount))
        return FALSE;
    if (Step(r) == HOENN_JENNY_STEP_NEW && !HoennHintConditionsHold(c->gate, c->gateCount))
        return FALSE;
    *cityMap = c->cityMap;
    return TRUE;
}

// P11b: KANTO's executives and grunts (Emerald's unused slots, gen_hoenn_ids.py's
// LATE_TRAINERS). src/hoenn_scaling.c gives them the progress ladder, never below
// their own levels (60-71), so a case done late still fights at your level.
static const u16 sJennyTrainers[] = {
    TRAINER_LUCAS_2, TRAINER_MIKE_1, TRAINER_GRUNT_UNUSED, TRAINER_CINDY_2, TRAINER_GINA_AND_MIA_2,
    TRAINER_AMY_AND_LIV_3, TRAINER_BRENDAN_PLACEHOLDER, TRAINER_LEAF,
};

bool32 HoennIsJennyTrainer(const struct Trainer *trainer)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sJennyTrainers); i++)
        if (GetTrainerStructFromId(sJennyTrainers[i]) == trainer)
            return TRUE;
    return FALSE;
}

// specialvar VAR_RESULT, HoennJennyState (VAR_0x8004 = HOENN_JENNY_<REGION>):
// what talking to her does now (HOENN_JENNY_WAIT ... HOENN_JENNY_DONE).
u16 HoennJennyState(void)
{
    const struct HoennJennyRegion *r = &sJennyRegions[GetRegionId()];
    const struct HoennJennyCase *c;

    if (r->caseCount == 0 || Solved(r) >= r->caseCount)
        return HOENN_JENNY_DONE;
    c = CurrentCase(r);
    switch (Step(r))
    {
    case HOENN_JENNY_STEP_NEW:
        if (!HoennHintConditionsHold(c->gate, c->gateCount))
            return HOENN_JENNY_WAIT;
        if (c->leadKind == JENNY_LEAD_EVENT && LeadDone(r, c))
            return HOENN_JENNY_BRIEF_DONE;
        return HOENN_JENNY_BRIEF;
    case HOENN_JENNY_STEP_BRIEFED:
        return LeadDone(r, c) ? HOENN_JENNY_REPORT : HOENN_JENNY_REMIND;
    default:
        return HOENN_JENNY_REPORT;
    }
}

// A case's HOENN_JENNY_TEXT_* text: the first variant of it whose conditions hold,
// else the plain one (NULL if the case has none).
static const u8 *CaseText(const struct HoennJennyCase *c, u32 kind)
{
    u32 i;

    for (i = 0; i < c->variantCount; i++)
    {
        if (c->variants[i].slot == kind
         && HoennHintConditionsHold(c->variants[i].conds, c->variants[i].condCount))
            return c->variants[i].text;
    }
    return kind < HOENN_JENNY_TEXT_COUNT ? c->texts[kind] : NULL;
}

// callnative HoennSeek_JennyText, .byte HOENN_JENNY_TEXT_* (VAR_0x8004 = region):
// that text of her current case in data[0], for `callstd MSGBOX_DEFAULT` or
// `pokenavcall 0`.
void HoennSeek_JennyText(struct ScriptContext *ctx)
{
    u32 kind = ScriptReadByte(ctx);
    const struct HoennJennyRegion *r = &sJennyRegions[GetRegionId()];
    const struct HoennJennyCase *c;
    const u8 *text = NULL;

    if (r->caseCount == 0)
    {
        ctx->data[0] = (u32)r->doneText;
        return;
    }
    c = CurrentCase(r);
    if (kind == HOENN_JENNY_TEXT_DONE)
    {
        text = r->doneText;
    }
    else if (kind < HOENN_JENNY_TEXT_COUNT)
    {
        text = CaseText(c, kind);
    }
    ctx->data[0] = (u32)(text != NULL ? text : r->doneText); // the generator fills every text a case can reach
}

// special HoennJennyBriefed (VAR_0x8004 = region): the lead is out.
void HoennJennyBriefed(void)
{
    const struct HoennJennyRegion *r = &sJennyRegions[GetRegionId()];

    if (Solved(r) < r->caseCount && Step(r) == HOENN_JENNY_STEP_NEW)
        VarSet(r->var, Solved(r) * HOENN_JENNY_STEPS + HOENN_JENNY_STEP_BRIEFED);
    HoennUpdateJenny(); // a lead on this very map comes out once you move (P11b: PETREL)
}

// special HoennJennyLeadDone (VAR_0x8004 = region): the lead's script finished
// (found it, won, caught it). Its object stays hidden from now on.
void HoennJennyLeadDone(void)
{
    const struct HoennJennyRegion *r = &sJennyRegions[GetRegionId()];

    if (Solved(r) < r->caseCount && Step(r) == HOENN_JENNY_STEP_BRIEFED)
        VarSet(r->var, Solved(r) * HOENN_JENNY_STEPS + HOENN_JENNY_STEP_LEAD);
    FlagSet(r->leadFlag);
}

// specialvar VAR_RESULT, HoennJennyReward (VAR_0x8004 = region): the current
// case's reward in VAR_0x8005 (item) and VAR_0x8006 (count); FALSE if it has none.
bool16 HoennJennyReward(void)
{
    const struct HoennJennyCase *c = CurrentCase(&sJennyRegions[GetRegionId()]);

    gSpecialVar_0x8005 = c->rewardItem;
    gSpecialVar_0x8006 = c->rewardCount;
    return c->rewardItem != ITEM_NONE && c->rewardCount != 0;
}

// specialvar VAR_RESULT, HoennJennySolve (VAR_0x8004 = region): the current case
// is solved and she moves on. TRUE if it was the region's last case.
bool16 HoennJennySolve(void)
{
    const struct HoennJennyRegion *r = &sJennyRegions[GetRegionId()];
    u32 solved = Solved(r);

    if (solved < r->caseCount)
        VarSet(r->var, (solved + 1) * HOENN_JENNY_STEPS);
    FlagSet(FLAG_HOENN_JENNY_PHONE); // Dec 11: she has your number now
    return Solved(r) >= r->caseCount;
}

// specialvar VAR_RESULT, HoennJennyFinale (VAR_0x8004 = region): which thank-you
// a finished region gives: 0 = the first (the GROWLITHE DOLL), 1 = the second (a
// FIRE STONE), 2 = the third, 3 = all given. Each region gives one, in the order you finish them.
u16 HoennJennyFinale(void)
{
    if (!FlagGet(FLAG_HOENN_JENNY_GOT_DOLL))
        return 0;
    if (!FlagGet(FLAG_HOENN_JENNY_GOT_SECOND))
        return 1;
    if (!FlagGet(FLAG_HOENN_JENNY_GOT_THIRD))
        return 2;
    return 3;
}

// specialvar VAR_RESULT, HoennJennyFinaleOwed (VAR_0x8004 = region): TRUE while a
// finished region's thank-you couldn't be given yet (no room in the PC for the doll, or a full BAG).
// Counted: finished regions vs thank-yous given.
bool16 HoennJennyFinaleOwed(void)
{
    u32 i, finished = 0, given = 0;

    for (i = 0; i < HOENN_JENNY_REGIONS; i++)
    {
        if (sJennyRegions[i].caseCount != 0 && Solved(&sJennyRegions[i]) >= sJennyRegions[i].caseCount)
            finished++;
    }
    given = FlagGet(FLAG_HOENN_JENNY_GOT_DOLL) + FlagGet(FLAG_HOENN_JENNY_GOT_SECOND) + FlagGet(FLAG_HOENN_JENNY_GOT_THIRD);
    return given < finished;
}

// ---------------------------------------------------------------------------
// The move-on call (HOENN_CALL_JENNY).

static u32 CallsRung(u32 region)
{
    return (VarGet(VAR_HOENN_JENNY_CALLS) >> (region * 4)) & 0xF;
}

static void SetCallsRung(u32 region, u32 count)
{
    u16 calls = VarGet(VAR_HOENN_JENNY_CALLS) & ~(0xF << (region * 4));

    VarSet(VAR_HOENN_JENNY_CALLS, calls | ((count & 0xF) << (region * 4)));
}

// Brock (Dec 6): her call from a city waits until you're near it (the case's call
// maps: the city and the maps joined to it), so it doesn't ring the moment she leaves.
static bool32 NearCallCity(const struct HoennJennyCase *c)
{
    u32 i;
    u16 map = CurrentMap();

    if (c->callMaps == NULL)
        return TRUE;
    for (i = 0; i < c->callMapCount; i++)
    {
        if (c->callMaps[i] == map)
            return TRUE;
    }
    return FALSE;
}

// The region whose call is due, or HOENN_JENNY_REGIONS. A call is due once she has
// moved on (cases solved > calls rung), isn't done with the region (the last
// case's goodbye is said in person, so it's marked rung without a call) and you're
// near her new city. If you reach her and she briefs you before the call rings
// (calls wait for each other), the call would be old news: it's marked rung
// without ringing.
static u32 DueCallRegion(void)
{
    u32 i;

    for (i = 0; i < HOENN_JENNY_REGIONS; i++)
    {
        const struct HoennJennyRegion *r = &sJennyRegions[i];
        u32 solved = Solved(r);

        if (r->caseCount == 0 || CallsRung(i) >= solved)
            continue;
        if (solved >= r->caseCount || Step(r) != HOENN_JENNY_STEP_NEW)
        {
            SetCallsRung(i, solved);
            continue;
        }
        if (!NearCallCity(CurrentCase(r)))
            continue;
        return i;
    }
    return HOENN_JENNY_REGIONS;
}

// From Hoenn21LaneBDueCall (src/hoenn_2_1_lane_b.c).
bool32 HoennJennyCallDue(void)
{
    return DueCallRegion() < HOENN_JENNY_REGIONS;
}

// special HoennJennyCallBegin, from the call's script: VAR_0x8004 = the region
// calling, and its call is marked rung.
void HoennJennyCallBegin(void)
{
    u32 region = DueCallRegion();

    if (region >= HOENN_JENNY_REGIONS)
        region = HOENN_JENNY_JOHTO; // can't happen: the call only starts when one is due
    else
        SetCallsRung(region, Solved(&sJennyRegions[region]));
    gSpecialVar_0x8004 = region;
}

// specialvar VAR_RESULT, HoennJennyLeave: after her report, the JENNY you talked to
// (or, since Dec 14, a talk or trainer lead once its scene is done)
// walks off over open land until she's off screen, and her people's pet, if one
// stands within 2 tiles with her hide flag, steps onto her tile and follows one step
// behind. Which way: her case's "leave" direction first (VERMILION: north, toward
// CERULEAN), else away from you, then the sides, then back past you. A way counts
// only if both of them get off screen on it (Aidan, Dec 11: she used to vanish 4
// tiles away, in plain view). VAR_0x8004 = her local ID, VAR_0x8005 = the pet's
// (LOCALID_NONE if she has none). FALSE when no way gets her off screen: the script
// fades both out. The script waits for both and removes them.
extern const u8 HoennSeek_EventScript_PeoplesPet[];

#define JENNY_LEAVE_MIN_STEPS 4
#define JENNY_LEAVE_MAX_STEPS 16
// The screen is 15x10 tiles around the player: 7 columns each side, 4 rows above and
// 5 below. A person's sprite is two tiles tall, so going down she's gone one row
// later, going up one row sooner; one more row/column each way for good measure.
#define JENNY_OFF_SCREEN_X 9
#define JENNY_OFF_SCREEN_UP 6
#define JENNY_OFF_SCREEN_DOWN 7

static EWRAM_DATA u8 sJennyLeaveMoves[JENNY_LEAVE_MAX_STEPS + 1] = {0};
static EWRAM_DATA u8 sJennyPetMoves[JENNY_LEAVE_MAX_STEPS + 1] = {0};
// HoennLeaveOffScreen's own, so three can leave side by side (the SHROOMISH ring).
static EWRAM_DATA u8 sLeaveMoves[3][JENNY_LEAVE_MAX_STEPS + 1] = {0};
static EWRAM_DATA u8 sLeaveSlot = 0;

static bool32 JennyOpenLand(s32 x, s32 y, u32 ignoreObj)
{
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    u32 id;

    // Stay on this map: a step over its edge would take her into the next map's tiles.
    if (x < MAP_OFFSET || y < MAP_OFFSET
     || x >= gMapHeader.mapLayout->width + MAP_OFFSET || y >= gMapHeader.mapLayout->height + MAP_OFFSET)
        return FALSE;
    if (MapGridGetCollisionAt(x, y))
        return FALSE;
    if (MetatileBehavior_IsSurfableWaterOrUnderwater(MapGridGetMetatileBehaviorAt(x, y)))
        return FALSE;
    if (x == player->currentCoords.x && y == player->currentCoords.y)
        return FALSE;
    id = GetObjectEventIdByXY(x, y);
    return id == OBJECT_EVENTS_COUNT || id == ignoreObj;
}

static bool32 JennyOffScreen(s32 x, s32 y)
{
    // The middle of the screen: your tile, or the camera's while a scene has panned away.
    s32 dx = x - (gSaveBlock1Ptr->pos.x + MAP_OFFSET), dy = y - (gSaveBlock1Ptr->pos.y + MAP_OFFSET);

    return dx >= JENNY_OFF_SCREEN_X || dx <= -JENNY_OFF_SCREEN_X
        || dy <= -JENNY_OFF_SCREEN_UP || dy >= JENNY_OFF_SCREEN_DOWN;
}

static void JennyStartMoves(struct ObjectEvent *obj, const u8 *moves)
{
    // As applymovement does: a Pokémon object's own animation is cleared first.
    if (IS_OW_MON_OBJ(obj))
    {
        ClearObjectEventMovement(obj, &gSprites[obj->spriteId]);
        gSprites[obj->spriteId].animCmdIndex = 0;
    }
    obj->directionOverwrite = DIR_NONE;
    ScriptMovement_StartObjectMovementScript(obj->localId, obj->mapNum, obj->mapGroup, moves);
}

// Off screen on one side of it (DIR_NONE: any side).
static bool32 JennyOffScreenSide(s32 x, s32 y, u32 side)
{
    // The middle of the screen: your tile, or the camera's while a scene has panned away.
    s32 dx = x - (gSaveBlock1Ptr->pos.x + MAP_OFFSET), dy = y - (gSaveBlock1Ptr->pos.y + MAP_OFFSET);

    switch (side)
    {
    case DIR_SOUTH: return dy >= JENNY_OFF_SCREEN_DOWN;
    case DIR_NORTH: return dy <= -JENNY_OFF_SCREEN_UP;
    case DIR_WEST:  return dx <= -JENNY_OFF_SCREEN_X;
    case DIR_EAST:  return dx >= JENNY_OFF_SCREEN_X;
    default:        return JennyOffScreen(x, y);
    }
}

// The way this city's case says she leaves, or this map's lead (DIR_NONE: none named).
static u32 CaseLeaveDir(bool32 lead)
{
    u32 i;
    u16 map = CurrentMap();

    for (i = 0; i < ARRAY_COUNT(sJennyCases); i++)
    {
        if (!lead && sJennyCases[i].cityMap == map)
            return sJennyCases[i].leaveDir;
        if (lead && sJennyCases[i].leadMap == map)
            return sJennyCases[i].leadLeaveDir;
    }
    return DIR_NONE;
}

// The fallback when no straight line gets her off screen (Dec 14 polish playthrough:
// Route 30's SENTRET lead stands in a nook with a wall 5 tiles north, so it faded out
// in place): a breadth-first search over open land within JENNY_LEAVE_MAX_STEPS of
// her, trying the ways in `order` first at every tile, for the nearest tile where she
// is off screen and (with a pet a step or two behind) so is the pet. With `side` set
// (the case's "leave" way), only a tile off screen on that side counts (Aidan, Dec 14:
// the SENTRET should run south, home to CHERRYGROVE, even when north is nearer). The
// moves go in sJennyLeaveMoves; returns the step count, or 0 if there's no such tile.
#define JENNY_BFS_SIZE (JENNY_LEAVE_MAX_STEPS * 2 + 1)
#define JENNY_BFS_CELL(dx, dy) (((dy) + JENNY_LEAVE_MAX_STEPS) * JENNY_BFS_SIZE + (dx) + JENNY_LEAVE_MAX_STEPS)
static u32 JennySearchWayOff(s32 x0, s32 y0, const u8 *order, u32 orderCount, bool32 hasPet, u32 petApproach, u32 side)
{
    static const s8 sStep[][2] = {
        [DIR_SOUTH] = {0, 1}, [DIR_NORTH] = {0, -1}, [DIR_WEST] = {-1, 0}, [DIR_EAST] = {1, 0},
    };
    u8 *from = AllocZeroed(JENNY_BFS_SIZE * JENNY_BFS_SIZE); // 0 = unseen, else the DIR_* + 1 it was reached by
    u8 *depth = AllocZeroed(JENNY_BFS_SIZE * JENNY_BFS_SIZE);
    u16 *queue = Alloc(JENNY_BFS_SIZE * JENNY_BFS_SIZE * sizeof(u16));
    u32 head = 0, tail = 0, steps = 0, i, k;
    bool32 found = FALSE;
    s32 cx, cy;
    u8 path[JENNY_LEAVE_MAX_STEPS];

    if (from != NULL && depth != NULL && queue != NULL)
    {
        from[JENNY_BFS_CELL(0, 0)] = 0xFF;
        queue[tail++] = JENNY_BFS_CELL(0, 0);
    }
    while (head < tail && !found)
    {
        u32 cell = queue[head++];
        s32 dx = (s32)(cell % JENNY_BFS_SIZE) - JENNY_LEAVE_MAX_STEPS;
        s32 dy = (s32)(cell / JENNY_BFS_SIZE) - JENNY_LEAVE_MAX_STEPS;

        if (depth[cell] >= JENNY_LEAVE_MAX_STEPS)
            continue;
        for (i = 0; i < orderCount && !found; i++)
        {
            u32 d = order[i];
            s32 nx = dx + sStep[d][0], ny = dy + sStep[d][1];
            u32 next;

            if (nx < -JENNY_LEAVE_MAX_STEPS || nx > JENNY_LEAVE_MAX_STEPS
             || ny < -JENNY_LEAVE_MAX_STEPS || ny > JENNY_LEAVE_MAX_STEPS)
                continue;
            next = JENNY_BFS_CELL(nx, ny);
            if (from[next] != 0 || !JennyOpenLand(x0 + nx, y0 + ny, OBJECT_EVENTS_COUNT))
                continue;
            from[next] = d + 1;
            depth[next] = depth[cell] + 1;
            queue[tail++] = next;
            if (depth[next] < JENNY_LEAVE_MIN_STEPS || !JennyOffScreenSide(x0 + nx, y0 + ny, side))
                continue;
            // Walk the path back; the pet ends petApproach tiles behind her on it.
            steps = depth[next];
            cx = nx, cy = ny;
            for (k = steps; k > 0; k--)
            {
                u32 dd = from[JENNY_BFS_CELL(cx, cy)] - 1;
                path[k - 1] = dd;
                cx -= sStep[dd][0];
                cy -= sStep[dd][1];
            }
            if (hasPet)
            {
                cx = 0, cy = 0;
                for (k = 0; k + petApproach < steps; k++)
                    cx += sStep[path[k]][0], cy += sStep[path[k]][1];
                if (!JennyOffScreen(x0 + cx, y0 + cy))
                    continue;
            }
            found = TRUE;
        }
    }
    if (found)
    {
        for (k = 0; k < steps; k++)
            sJennyLeaveMoves[k] = GetWalkNormalMovementAction(path[k]);
        sJennyLeaveMoves[k] = MOVEMENT_ACTION_STEP_END;
    }
    else
    {
        steps = 0;
    }
    TRY_FREE_AND_SET_NULL(from);
    TRY_FREE_AND_SET_NULL(depth);
    TRY_FREE_AND_SET_NULL(queue);
    return steps;
}

static bool16 JennyLeave(bool32 lead, bool32 fast, u8 *moves);

bool16 HoennJennyLeave(void)
{
    return JennyLeave(FALSE, FALSE, sJennyLeaveMoves);
}

// specialvar VAR_RESULT, HoennJennyLeadLeave: the same walk off for the lead you just
// dealt with (the lead's "leave" way first). A lead has no pet.
bool16 HoennJennyLeadLeave(void)
{
    return JennyLeave(TRUE, FALSE, sJennyLeaveMoves);
}

// Up and off the top of the screen, over treetops and roofs (sideways if you're
// standing right above it). Nothing on the ground is in its way.
static bool16 FlyOffScreen(u32 localId, bool32 fast, u8 *moves)
{
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    struct ObjectEvent *obj;
    u32 dir = DIR_NORTH, k, count = 0;
    u32 id = GetObjectEventIdByLocalIdAndMap(localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);

    if (id >= OBJECT_EVENTS_COUNT)
        return FALSE;
    obj = &gObjectEvents[id];
    if (obj->currentCoords.x == player->currentCoords.x && obj->currentCoords.y > player->currentCoords.y)
        dir = DIR_WEST;
    // In front of the map's top layer from here on, so it's never behind a tree.
    obj->fixedPriority = TRUE;
    gSprites[obj->spriteId].oam.priority = 1;
    moves[count++] = GetJumpInPlaceMovementAction(dir);
    for (k = 0; k < JENNY_OFF_SCREEN_X * 2 - 4; k++)
    {
        // As far as it takes from where it is (JENNY_LEAVE_MAX_STEPS holds a flight
        // from the far edge of the screen).
        if (JennyOffScreen(obj->currentCoords.x - (dir == DIR_WEST ? k : 0), obj->currentCoords.y - (dir == DIR_NORTH ? k : 0)))
            break;
        moves[count++] = fast ? GetWalkFastMovementAction(dir) : GetWalkNormalMovementAction(dir);
    }
    moves[count] = MOVEMENT_ACTION_STEP_END;
    JennyStartMoves(obj, moves);
    return TRUE;
}

// specialvar VAR_RESULT, HoennLeaveOffScreen: anyone else's way out (Dec 22 event
// review: about twenty people and Pokémon "left" by blinking out in front of you).
// VAR_0x8004 = who (local ID), VAR_0x8005 = how (HOENN_LEAVE_*). FALSE: walled in, so
// fade them out. Scripts go through HoennSeek_EventScript_LeaveOffScreen, which waits
// and removes the object too.
bool16 HoennLeaveOffScreen(void)
{
    u32 who = gSpecialVar_0x8004, how = gSpecialVar_0x8005, lastTalked = gSpecialVar_LastTalked;
    u8 *moves = sLeaveMoves[sLeaveSlot];
    bool32 left;

    sLeaveSlot = (sLeaveSlot + 1) % ARRAY_COUNT(sLeaveMoves);

    if (how == HOENN_LEAVE_FLY || how == HOENN_LEAVE_FLOAT)
        return FlyOffScreen(who, how == HOENN_LEAVE_FLY, moves);
    gSpecialVar_LastTalked = who;
    left = JennyLeave(TRUE, how == HOENN_LEAVE_RUN, moves);
    gSpecialVar_LastTalked = lastTalked;
    gSpecialVar_0x8004 = who;
    return left;
}

static bool16 JennyLeave(bool32 lead, bool32 fast, u8 *moves)
{
    static const s8 sDeltas[][2] = {
        [DIR_SOUTH] = {0, 1}, [DIR_NORTH] = {0, -1}, [DIR_WEST] = {-1, 0}, [DIR_EAST] = {1, 0},
    };
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    struct ObjectEvent *jenny, *pet = NULL;
    const struct ObjectEventTemplate *jt, *t;
    u32 jennyId, i, j, k, away, first, steps = 0, dir = DIR_NONE, petApproach = 0;
    u8 order[5];
    s32 x, y, px = 0, py = 0;

    gSpecialVar_0x8005 = LOCALID_NONE;
    jennyId = GetObjectEventIdByLocalIdAndMap(gSpecialVar_LastTalked, gSaveBlock1Ptr->location.mapNum,
                                              gSaveBlock1Ptr->location.mapGroup);
    if (jennyId >= OBJECT_EVENTS_COUNT)
        return FALSE;
    jenny = &gObjectEvents[jennyId];
    gSpecialVar_0x8004 = jenny->localId;
    x = jenny->currentCoords.x;
    y = jenny->currentCoords.y;
    jt = GetObjectEventTemplateByLocalIdAndMap(jenny->localId, jenny->mapNum, jenny->mapGroup);

    // Her pet: a people's pet with her hide flag, 2 tiles away at most.
    for (i = 0; !lead && jt != NULL && i < OBJECT_EVENTS_COUNT; i++)
    {
        struct ObjectEvent *o = &gObjectEvents[i];

        if (!o->active || i == jennyId || o->mapNum != jenny->mapNum || o->mapGroup != jenny->mapGroup)
            continue;
        if (abs(o->currentCoords.x - x) + abs(o->currentCoords.y - y) > 2)
            continue;
        t = GetObjectEventTemplateByLocalIdAndMap(o->localId, o->mapNum, o->mapGroup);
        if (t != NULL && t->script == HoennSeek_EventScript_PeoplesPet && t->flagId == jt->flagId)
        {
            pet = o;
            gSpecialVar_0x8005 = o->localId;
            break;
        }
    }

    // The pet's way to her tile (one step if it's beside her, else two).
    if (pet != NULL)
    {
        px = pet->currentCoords.x;
        py = pet->currentCoords.y;
        while ((px != x || py != y) && petApproach < 2)
        {
            u32 d;
            if (px != x && JennyOpenLand(px + (x > px ? 1 : -1), py, jennyId))
                d = x > px ? DIR_EAST : DIR_WEST;
            else if (py != y)
                d = y > py ? DIR_SOUTH : DIR_NORTH;
            else
                d = x > px ? DIR_EAST : DIR_WEST;
            sJennyPetMoves[petApproach++] = GetWalkNormalMovementAction(d);
            px += sDeltas[d][0];
            py += sDeltas[d][1];
        }
    }

    if (x < player->currentCoords.x)
        away = DIR_WEST;
    else if (x > player->currentCoords.x)
        away = DIR_EAST;
    else if (y < player->currentCoords.y)
        away = DIR_NORTH;
    else
        away = DIR_SOUTH;
    first = CaseLeaveDir(lead);
    i = 0;
    if (first != DIR_NONE)
        order[i++] = first;
    order[i++] = away;
    order[i] = (away == DIR_NORTH || away == DIR_SOUTH) ? DIR_WEST : DIR_NORTH;
    order[i + 1] = GetOppositeDirection(order[i]);
    i += 2;
    order[i++] = GetOppositeDirection(away);
    for (j = 0; j < i && dir == DIR_NONE; j++)
    {
        s32 dx = sDeltas[order[j]][0], dy = sDeltas[order[j]][1];

        if (j > 0 && order[j] == first)
            continue;
        for (k = 1; k <= JENNY_LEAVE_MAX_STEPS; k++)
        {
            if (!JennyOpenLand(x + dx * k, y + dy * k, OBJECT_EVENTS_COUNT))
                break;
            // Done once she's off screen and so is the pet, which ends k - petApproach
            // tiles along her path (a step or two behind her).
            if (k >= JENNY_LEAVE_MIN_STEPS && JennyOffScreen(x + dx * k, y + dy * k)
             && (pet == NULL || JennyOffScreen(x + dx * (s32)(k - petApproach), y + dy * (s32)(k - petApproach))))
            {
                dir = order[j];
                steps = k;
                break;
            }
        }
    }
    if (dir != DIR_NONE)
    {
        for (k = 0; k < steps; k++)
            sJennyLeaveMoves[k] = GetWalkNormalMovementAction(dir);
        sJennyLeaveMoves[k] = MOVEMENT_ACTION_STEP_END;
    }
    else
    {
        // No straight way: the shortest winding one over open land, if any, off screen
        // on the named side first.
        steps = 0;
        if (first != DIR_NONE)
            steps = JennySearchWayOff(x, y, order, i, pet != NULL, petApproach, first);
        if (steps == 0)
            steps = JennySearchWayOff(x, y, order, i, pet != NULL, petApproach, DIR_NONE);
        if (steps == 0)
            return FALSE;
    }
    for (k = 0; k <= steps; k++)
    {
        moves[k] = sJennyLeaveMoves[k];
        for (dir = DIR_SOUTH; fast && dir <= DIR_EAST; dir++)
            if (sJennyLeaveMoves[k] == GetWalkNormalMovementAction(dir))
                moves[k] = GetWalkFastMovementAction(dir);
    }
    JennyStartMoves(jenny, moves);

    // The pet takes the way to her tile, then her steps, so it ends a step or two behind her.
    if (pet != NULL)
    {
        k = petApproach;
        for (j = 0; k < steps; j++)
            sJennyPetMoves[k++] = sJennyLeaveMoves[j];
        sJennyPetMoves[k] = MOVEMENT_ACTION_STEP_END;
        JennyStartMoves(pet, sJennyPetMoves);
    }
    return TRUE;
}

// ---------------------------------------------------------------------------
// Dec 11 (Bryan: "need to be able to call officer jenny, so we can see where she
// is at and what to do"): her POKéGEAR contact (MC_HEADER_JENNY,
// src/pokenav_match_call_data.c, FLAG_HOENN_JENNY_PHONE). One contact for the
// three sisters: the one for the region you're in answers if she still has cases
// (if you haven't met her yet, the sister you know says where she's posted);
// otherwise a sister you've met with a case still open; otherwise one who's done.
// The contact list shows the city she's in, and the call says what to do next,
// from the same texts she uses in person.

extern const u8 HoennSeek_Text_JennyPhoneName[];
extern const u8 HoennSeek_Text_JennyPhoneHello[];
extern const u8 HoennSeek_Text_JennyPhoneTakeover[];
extern const u8 HoennSeek_Text_JennyPhoneSister[];
extern const u8 HoennSeek_Text_JennyPhoneCome[];
extern const u8 HoennSeek_Text_JennyPhoneRemind[];
extern const u8 HoennSeek_Text_JennyPhoneReport[];
extern const u8 HoennSeek_Text_JennyPhonePatrol[]; // P11d

static u32 RegionOfMap(void)
{
    u32 sec = gMapHeader.regionMapSectionId;

    if (IsHoennMapSec(sec))
        return HOENN_JENNY_HOENN;
    switch (GetRegionForSectionId(sec))
    {
    case REGION_KANTO:
        return HOENN_JENNY_KANTO;
    case REGION_JOHTO:
        return HOENN_JENNY_JOHTO;
    default:
        return HOENN_JENNY_REGIONS;
    }
}

static bool32 RegionOpen(u32 i)
{
    return sJennyRegions[i].caseCount != 0 && Solved(&sJennyRegions[i]) < sJennyRegions[i].caseCount;
}

static bool32 RegionMet(u32 i)
{
    return VarGet(sJennyRegions[i].var) != 0;
}

static u32 PhoneRegion(void)
{
    u32 i, here = RegionOfMap();

    if (here < HOENN_JENNY_REGIONS && RegionOpen(here))
        return here;
    for (i = 0; i < HOENN_JENNY_REGIONS; i++)
        if (RegionMet(i) && RegionOpen(i))
            return i;
    if (here < HOENN_JENNY_REGIONS && RegionMet(here))
        return here;
    for (i = 0; i < HOENN_JENNY_REGIONS; i++)
        if (RegionMet(i))
            return i;
    return HOENN_JENNY_JOHTO;
}

static bool32 PhoneTakeover(u32 region)
{
    return region == HOENN_JENNY_JOHTO && RocketTakeover() && RegionOpen(region);
}

// The contact list's location: the city the answering sister is in.
u8 HoennJennyPhoneMapSec(void)
{
    u32 region = PhoneRegion();
    const struct HoennJennyCase *c;

    if (sJennyRegions[region].caseCount == 0)
        return MAPSEC_CHERRYGROVE_CITY;
    if (PhoneTakeover(region))
        return MAPSEC_GOLDENROD_CITY;
    c = CurrentCase(&sJennyRegions[region]);
    return Overworld_GetMapHeaderByGroupAndId(c->cityMap >> 8, c->cityMap & 0xFF)->regionMapSectionId;
}

void HoennJennyPhoneMessage(u8 *dest)
{
    u32 region = PhoneRegion();
    const struct HoennJennyRegion *r = &sJennyRegions[region];
    const struct HoennJennyCase *c;
    const u8 *text = NULL;
    u8 *end;
    u16 saved, state;

    GetMapName(gStringVar1, HoennJennyPhoneMapSec(), 0);
    if (r->caseCount == 0 || !RegionOpen(region))
    {
        end = StringExpandPlaceholders(dest, HoennSeek_Text_JennyPhoneHello);
        end = StringExpandPlaceholders(end, r->doneText);
        if (r->caseCount != 0 && HoennJennySparTonight(region))
            StringExpandPlaceholders(end, HoennSeek_Text_JennyPhonePatrol);
        return;
    }
    // Her own case texts (wait, call) fill the box's lines, so "JENNY: " gets a
    // greeting page of its own before them; the phone texts start after it.
    end = StringExpandPlaceholders(dest, HoennSeek_Text_JennyPhoneName);
    if (PhoneTakeover(region))
    {
        StringExpandPlaceholders(end, HoennSeek_Text_JennyPhoneTakeover);
        return;
    }
    if (!RegionMet(region))
    {
        // You haven't met this region's sister: the one you know says where she is.
        StringExpandPlaceholders(end, HoennSeek_Text_JennyPhoneSister);
        return;
    }
    c = CurrentCase(r);
    saved = gSpecialVar_0x8004;
    gSpecialVar_0x8004 = region; // HoennJennyState reads the region from it
    state = HoennJennyState();
    gSpecialVar_0x8004 = saved;
    switch (state)
    {
    case HOENN_JENNY_WAIT:
        text = CaseText(c, HOENN_JENNY_TEXT_WAIT);
        break;
    case HOENN_JENNY_BRIEF:
    case HOENN_JENNY_BRIEF_DONE:
        text = CaseText(c, HOENN_JENNY_TEXT_CALL); // "I'm in X now, come by"
        if (text == NULL)
            text = HoennSeek_Text_JennyPhoneCome;
        break;
    case HOENN_JENNY_REMIND:
        end = StringExpandPlaceholders(end, HoennSeek_Text_JennyPhoneRemind); // "Any luck? I'm in X."
        text = CaseText(c, HOENN_JENNY_TEXT_REMIND);
        break;
    case HOENN_JENNY_REPORT:
        text = HoennSeek_Text_JennyPhoneReport;
        break;
    }
    if (text == NULL)
        text = HoennSeek_Text_JennyPhoneCome;
    if (text != HoennSeek_Text_JennyPhoneCome && text != HoennSeek_Text_JennyPhoneReport
     && state != HOENN_JENNY_REMIND)
        end = StringExpandPlaceholders(dest, HoennSeek_Text_JennyPhoneHello);
    end = StringExpandPlaceholders(end, text);
    // P11d: she's walking her beat, with a battle for you if you find her.
    if ((state == HOENN_JENNY_WAIT || state == HOENN_JENNY_REMIND) && HoennJennySparTonight(region))
        StringExpandPlaceholders(end, HoennSeek_Text_JennyPhonePatrol);
}

#endif // IS_HNS
