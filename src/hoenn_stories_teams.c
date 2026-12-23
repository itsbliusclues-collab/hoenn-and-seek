// Hoenn & Seek 2.3: TEAM AQUA and TEAM MAGMA's stories, H70 to H75 (Brock's
// list, Dec 11; hoenn-docs/2.3-stories/hoenn-teams.md). They follow the teams'
// own quests (hoenn_teams.inc) and work like the other Hoenn stories
// (src/hoenn_stories_hoenn.c), in files of their own:
//
//   HoennUpdateStoriesTeams()   every map load (from HoennUpdateStories): sets
//                               the hide flags, so people are where the story says
//   HoennIsTeamsStoryTrainer()  their trainers scale to your progress
//   HoennTeamsDueCall()         MAY's call about the match, the last link of the
//                               event-call chain (after HoennSinnohDueCall)
//   specials                    the rescue desk's bookkeeping, and two counts
//
// Why so few flags: only one rescue is ever out, and the people of H71 to H73
// are each on a different map, so one hide flag serves all eight rescues and
// another all of those people. It's worked out again for the map you're on
// every time one loads.
//
// Scenes and texts are in data/scripts/hoenn_stories_teams.inc, flags and vars
// in constants/hoenn_events_teams.h.
#include "global.h"
#include "data.h"
#include "event_data.h"
#include "hoenn.h"
#include "overworld.h"
#include "constants/flags.h"
#include "constants/vars.h"
#include "constants/opponents.h"
#include "constants/hoenn_custom.h"
#include "constants/hoenn_events.h"
#include "constants/hoenn_events_2_3.h"
#include "constants/hoenn_phone.h"
#include "constants/map_groups.h"

#if IS_HNS

STATIC_ASSERT(FLAG_HOENN_CALL_BEACH_MATCH < HOENN_TEAMS_FLAGS + HOENN_TEAMS_FLAGS_COUNT, HoennTeamsFlagsFit);

#define ON_MAP(map) (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(map) && gSaveBlock1Ptr->location.mapNum == MAP_NUM(map))

// Named after reused Emerald trainers (LATE_TRAINERS in gen_hoenn_ids.py).
#define HOENN_TEAMS_TRAINER_DIGGER TRAINER_JACKI_2 // H71: ROUTE 113's MAGMA grunt
#define HOENN_TEAMS_TRAINER_AQUA   TRAINER_JACKI_3 // H73: the beach match's double
#define HOENN_TEAMS_TRAINER_MAGMA  TRAINER_JACKI_4

static const u16 sTeamsTrainers[] =
{
    HOENN_TEAMS_TRAINER_DIGGER,
    HOENN_TEAMS_TRAINER_AQUA,
    HOENN_TEAMS_TRAINER_MAGMA,
};

bool32 HoennIsTeamsStoryTrainer(const struct Trainer *trainer)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sTeamsTrainers); i++)
        if (GetTrainerStructFromId(sTeamsTrainers[i]) == trainer)
            return TRUE;
    return FALSE;
}

static void FlagSetTo(u16 flag, bool32 set)
{
    if (set)
        FlagSet(flag);
    else
        FlagClear(flag);
}

// ---- H70: the rescue desk ---------------------------------------------------

// Where each call is, by HOENN_RESCUE_ROUTE*.
static const u16 sRescueMaps[HOENN_RESCUE_CALLS] =
{
    [HOENN_RESCUE_ROUTE108] = MAP_ROUTE108,
    [HOENN_RESCUE_ROUTE126] = MAP_ROUTE126,
    [HOENN_RESCUE_ROUTE124] = MAP_ROUTE124,
    [HOENN_RESCUE_ROUTE125] = MAP_ROUTE125,
    [HOENN_RESCUE_ROUTE107] = MAP_ROUTE107,
    [HOENN_RESCUE_ROUTE129] = MAP_ROUTE129,
    [HOENN_RESCUE_ROUTE105] = MAP_ROUTE105,
    [HOENN_RESCUE_ROUTE122] = MAP_ROUTE122,
};

// specialvar VAR_RESULT, HoennRescueState: HOENN_RESCUE_NONE, _OUT or _SOLVED.
u16 HoennRescueState(void)
{
    u32 rescue = VarGet(VAR_HOENN_RESCUE);

    if ((rescue & HOENN_RESCUE_CALL_MASK) == 0)
        return HOENN_RESCUE_NONE;
    return (rescue & HOENN_RESCUE_SOLVED_BIT) ? HOENN_RESCUE_SOLVED : HOENN_RESCUE_OUT;
}

// specialvar VAR_RESULT, HoennRescueCall: which call is out (HOENN_RESCUE_ROUTE*).
u16 HoennRescueCall(void)
{
    u32 call = VarGet(VAR_HOENN_RESCUE) & HOENN_RESCUE_CALL_MASK;

    return call == 0 ? 0 : (call - 1) % HOENN_RESCUE_CALLS;
}

// special HoennRescueStart: this week's call goes out. The first eight go in
// order and it starts over after that, so you never get the same one twice in
// a row, however long you stay away.
void HoennRescueStart(void)
{
    u32 paid = VarGet(VAR_HOENN_RESCUE) / HOENN_RESCUE_PAID_ONE;

    VarSet(VAR_HOENN_RESCUE, paid * HOENN_RESCUE_PAID_ONE + paid % HOENN_RESCUE_CALLS + 1);
}

// special HoennRescueSolved: they're safe; the desk owes you.
void HoennRescueSolved(void)
{
    VarSet(VAR_HOENN_RESCUE, VarGet(VAR_HOENN_RESCUE) | HOENN_RESCUE_SOLVED_BIT);
}

// specialvar VAR_0x8009, HoennRescueReward: what this one pays.
u16 HoennRescueReward(void)
{
    u32 number = VarGet(VAR_HOENN_RESCUE) / HOENN_RESCUE_PAID_ONE + 1;

    if (number == 1)
        return HOENN_RESCUE_PAY_FIRST;
    if (number % 4 == 0)
        return HOENN_RESCUE_PAY_STAR;
    return (number % 2 == 0) ? HOENN_RESCUE_PAY_PEARL : HOENN_RESCUE_PAY_BALLS;
}

// special HoennRescuePaid: one more done, and nothing out. The count has one
// byte: from 255 it goes back to 248, which keeps both the order of the calls
// (every 8) and the rewards (every 4) going.
void HoennRescuePaid(void)
{
    u32 paid = VarGet(VAR_HOENN_RESCUE) / HOENN_RESCUE_PAID_ONE + 1;

    if (paid > 255)
        paid = 248;
    VarSet(VAR_HOENN_RESCUE, paid * HOENN_RESCUE_PAID_ONE);
}

static bool32 IsRescueHere(void)
{
    u32 map;

    if (HoennRescueState() != HOENN_RESCUE_OUT)
        return FALSE;
    map = sRescueMaps[HoennRescueCall()];
    return ON_MAP(map);
}

// ---- H71 --------------------------------------------------------------------

// specialvar VAR_RESULT, HoennCoreSamples: how many of the four you have.
u16 HoennCoreSamples(void)
{
    u32 i, n = 0;

    for (i = 0; i < HOENN_CORES_COUNT; i++)
        n += FlagGet(FLAG_HOENN_CORE_FIERY + i);
    return n;
}

// ---- H72 --------------------------------------------------------------------

// specialvar VAR_RESULT, HoennTeamsOrbsRunning: TRUE while H69 (the stolen ORBS)
// has MAXIE and ARCHIE busy. The two stories never run at once.
u16 HoennTeamsOrbsRunning(void)
{
    u32 orbs = VarGet(HOENN_TOUR_ORBS_VAR);

    return orbs != 0 && orbs < HOENN_TOUR_ORBS_DONE;
}

// ---- H71 to H73: who's in the scene on this map -----------------------------

static bool32 IsTeamSceneHere(void)
{
    switch (VarGet(VAR_HOENN_TOUR))
    {
    case HOENN_TOUR_INSTITUTE:
        if (ON_MAP(MAP_ROUTE119_WEATHER_INSTITUTE_1F))
            return TRUE;
        break;
    case HOENN_TOUR_SPACE_CENTER:
        if (ON_MAP(MAP_MOSSDEEP_CITY_SPACE_CENTER_1F))
            return TRUE;
        break;
    case HOENN_TOUR_SOOTOPOLIS:
        if (ON_MAP(MAP_SOOTOPOLIS_CITY))
            return TRUE;
        break;
    case HOENN_TOUR_MUSEUM:
        if (ON_MAP(MAP_SLATEPORT_CITY_OCEANIC_MUSEUM_1F))
            return TRUE;
        break;
    }
    if (ON_MAP(MAP_ROUTE113))
        return FlagGet(FLAG_HOENN_CORES_TOLD) && !FlagGet(FLAG_HOENN_CORE_ASH);
    if (ON_MAP(MAP_ROUTE109))
        return FlagGet(FLAG_HOENN_TEAMS_DOUBLE_WON) && !FlagGet(FLAG_HOENN_MATCH_DONE);
    return FALSE;
}

// ---- H74 --------------------------------------------------------------------

// specialvar VAR_RESULT, HoennJobsSettled: TRUE once all three have the right job.
u16 HoennJobsSettled(void)
{
    return FlagGet(FLAG_HOENN_JOB_SET_SPRING) && FlagGet(FLAG_HOENN_JOB_SET_HARBOR) && FlagGet(FLAG_HOENN_JOB_SET_GYM);
}

// ---- every map load ---------------------------------------------------------

void HoennUpdateStoriesTeams(void)
{
    u32 tour = VarGet(VAR_HOENN_TOUR);
    bool32 touring = tour != HOENN_TOUR_NONE && tour != HOENN_TOUR_DONE;

    FlagSetTo(FLAG_HOENN_HIDE_RESCUE, !IsRescueHere());
    FlagSetTo(FLAG_HOENN_HIDE_TEAM_SCENE, !IsTeamSceneHere());

    // H72: while they're on tour they aren't at MT. CHIMNEY, in the hideout or
    // at MT. PYRE's summit. Before it, the summit is the teams' own quest's
    // business (hoenn_teams.inc), and during H69 that story's, so that flag is
    // only touched outside of both.
    FlagSetTo(FLAG_HOENN_TOUR_AWAY, touring);
    if (tour != HOENN_TOUR_NONE && !HoennTeamsOrbsRunning())
        FlagSetTo(FLAG_HOENN_HIDE_SUMMIT_LEADERS, touring);

    FlagSetTo(FLAG_HOENN_HIDE_JOBS_OLD, HoennJobsSettled());
    FlagSetTo(FLAG_HOENN_HIDE_JOBS_NEW, !HoennJobsSettled());

    FlagSetTo(FLAG_HOENN_HIDE_SHARPEDO, !FlagGet(FLAG_HOENN_SHARPEDO_TOLD) || FlagGet(FLAG_HOENN_SHARPEDO_FOUND));
}

// MAY about the match on the beach, once the teams' MT. PYRE double is won and
// her call about that (HOENN_CALL_TEAMS) has rung.
u16 HoennTeamsDueCall(void)
{
    if (FlagGet(FLAG_HOENN_BM_PHONE) && FlagGet(FLAG_HOENN_TEAMS_DOUBLE_WON) && FlagGet(FLAG_HOENN_CALL_TEAMS)
     && !FlagGet(FLAG_HOENN_MATCH_DONE) && !FlagGet(FLAG_HOENN_CALL_BEACH_MATCH))
        return HOENN_CALL_BEACH_MATCH;
    return HOENN_CALL_NONE;
}

#endif // IS_HNS
