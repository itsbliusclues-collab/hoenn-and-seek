// Hoenn & Seek 2.3, Vs. Seeker part 2 (Dec 19; hoenn-docs/vs-seeker-feasibility.md).
//
// Part 1 switched the expansion's Vs. Seeker on (src/vs_seeker.c). This part is
// how you get it and how it gets better:
//
//   - ETHAN or LYRA give it to you outside GOLDENROD GYM: their object is out
//     there on any save with 3 or more JOHTO BADGES, their number and no Seeker,
//     except during ROCKET's takeover. HoennUpdateVsSeeker (every map load, from
//     the leaders' weekend update) decides it and gives the object their sprite.
//   - Reputation: every rematch you win (CB2_EndRematchBattle) adds one to
//     VAR_HOENN_VS_SEEKER_WINS and marks that trainer's rematch slot "beaten in a
//     rematch" (a bit per regular slot in VAR_HOENN_VS_SEEKER_BEATEN_0..4; slots
//     never move, 1.0 part 16c). WALLY's special slot doesn't count.
//       10 wins: 75 steps to recharge (100 before)
//       25 wins: 50 steps, and trainers answer 50% of the time (31% before)
//       50 wins: trainers who want a rematch see you from 2 tiles further away
//       every rematch trainer on one map beaten again: they always answer
//     The journal's VS_SEEKER entry shows the count; ETHAN or LYRA call at 10,
//     BRENDAN once you carry it in HOENN.
//   - WALLY rematches by talking at PROF. BIRCH's lab once you've beaten him at
//     VICTORY ROAD (no call, no Seeker), so his calls no longer arm a rematch
//     (src/hoenn_phone.c) and his VICTORY ROAD object is gone.
//
// Part 3 (Dec 19) is what the 76 phone trainers say (data/hoenn/seeker_talk.json,
// tools/hoenn/gen_hoenn_seeker_talk.py):
//   - a VS. SEEKER line after "Registered … in the POKéGEAR" if you hold it then
//     (HoennSeek_SeekerNumberLine, called from Std_RegisteredInMatchCall);
//   - once you've beaten one of their rematch teams, talking to them goes through
//     their old phone small talk and their after-rematch line, one per talk
//     (HoennSeek_RematchTalk, called by every phone trainer's talk script);
//   - the 9 gift trainers can have a gift when they answer the Seeker
//     (HnsVsSeekerGiftAnswer, src/match_call.c): a heart instead of !!.
//
// Part 4 (Dec 19), training days: every phone trainer has a day and time of
// day ("train" in data/hoenn/seeker_talk.json). Then they always answer the
// Seeker (HoennVsSeekerAnswerPercent). The DAY time also covers the evening, and
// a night belongs to the weekday it began (HoennNightWeekday), like the
// journal's night entries. While you hold the Seeker, the journal's TODAY tab
// gets a row for each time of day someone you can rematch trains today
// (HOENN_SEEKER_ROW_*, src/hoenn_journal_page.c), listing who and where.
#include "global.h"
#include "battle_setup.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "hoenn.h"
#include "item.h"
#include "overworld.h"
#include "region_map.h"
#include "rtc.h"
#include "string_util.h"
#include "vs_seeker.h"
#include "constants/characters.h"
#include "constants/event_objects.h"
#include "constants/hoenn_custom.h"
#include "constants/hoenn_phone.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/rematches.h"
#include "constants/script_commands.h"
#include "data.h"
#include "pokemon.h"
#include "script.h"

#if IS_HNS

#define REGULAR_SLOTS REMATCH_SPECIAL_TRAINER_START

STATIC_ASSERT(REGULAR_SLOTS <= HOENN_VS_SEEKER_BEATEN_VARS * 16, VsSeekerBeatenBitsFit);
STATIC_ASSERT(VAR_HOENN_VS_SEEKER_BEATEN_0 + HOENN_VS_SEEKER_BEATEN_VARS - 1 == HOENN_23_VARS_SPARE + 0x17, VsSeekerBeatenVarsEndTheBlock);

#define WINS_FASTER   10 // 75 steps
#define WINS_KNOWN    25 // 50 steps, 50% answers
#define WINS_SOUGHT   50 // +2 tiles of sight

static void FlagSetTo(u16 flag, bool32 set)
{
    if (set)
        FlagSet(flag);
    else
        FlagClear(flag);
}

static u32 Wins(void)
{
    return VarGet(VAR_HOENN_VS_SEEKER_WINS);
}

static bool32 BeatenInRematch(u32 slot)
{
    return (VarGet(VAR_HOENN_VS_SEEKER_BEATEN_0 + slot / 16) >> (slot % 16)) & 1;
}

static bool32 SameMap(u32 a, u32 b)
{
    return gRematchTable[a].mapGroup == gRematchTable[b].mapGroup
        && gRematchTable[a].mapNum == gRematchTable[b].mapNum;
}

// Every regular rematch trainer on this slot's map has been beaten again.
static bool32 RouteOwned(u32 slot)
{
    u32 i;

    for (i = 0; i < REGULAR_SLOTS; i++)
        if (SameMap(i, slot) && !BeatenInRematch(i))
            return FALSE;
    return TRUE;
}

static u32 OwnedRouteCount(void)
{
    u32 i, j, n = 0;

    for (i = 0; i < REGULAR_SLOTS; i++)
    {
        for (j = 0; j < i; j++)
            if (SameMap(i, j))
                break;
        if (j == i && RouteOwned(i)) // the first slot on its map
            n++;
    }
    return n;
}

u8 HoennVsSeekerRechargeSteps(void)
{
    if (Wins() >= WINS_KNOWN)
        return 50;
    if (Wins() >= WINS_FASTER)
        return 75;
    return VSSEEKER_RECHARGE_STEPS_MAX;
}

static bool32 TrainingNow(u16 firstBattleTrainerId);

u8 HoennVsSeekerAnswerPercent(u16 firstBattleTrainerId)
{
    s32 slot = FirstBattleTrainerIdToRematchTableId(gRematchTable, firstBattleTrainerId);

    if (slot >= 0 && slot < REGULAR_SLOTS && RouteOwned(slot))
        return 100;
    if (TrainingNow(firstBattleTrainerId)) // part 4
        return 100;
    if (Wins() >= WINS_KNOWN)
        return 50;
    return HOENN_VS_SEEKER_ANSWER_PERCENT;
}

// Two more tiles of sight for a trainer whose rematch is armed, from 50 wins,
// while you carry the Seeker (trainer_see.c). Rematch trainers' scripts start
// with their trainerbattle; any other script gets no bonus.
u8 HoennVsSeekerSightBonus(struct ObjectEvent *trainerObj)
{
    const u8 *script;

    if (Wins() < WINS_SOUGHT || !IsVsSeekerEnabled())
        return 0;
    script = GetObjectEventScriptPointerByObjectEventId(trainerObj - gObjectEvents);
    if (script == NULL || script[0] != SCR_OP_TRAINERBATTLE)
        return 0;
    if (!GetTrainerFlagFromScriptPointer(script) || !GetRematchFromScriptPointer(script))
        return 0;
    return 2;
}

// A rematch was won (CB2_EndRematchBattle, so only an armed rematch, once).
void HoennVsSeekerRematchWon(u16 rematchTrainerId)
{
    s32 slot = TrainerIdToRematchTableId(gRematchTable, rematchTrainerId);
    u16 var;

    if (slot < 0 || slot >= REGULAR_SLOTS)
        return;
    if (Wins() < 0xFFFF)
        VarSet(VAR_HOENN_VS_SEEKER_WINS, Wins() + 1);
    var = VAR_HOENN_VS_SEEKER_BEATEN_0 + slot / 16;
    VarSet(var, VarGet(var) | (1 << (slot % 16)));
}

static u32 JohtoBadgeCount(void)
{
    u32 i, n = 0;

    for (i = 0; i < 8; i++)
        if (FlagGet(FLAG_BADGE01_GET + i))
            n++;
    return n;
}

static bool32 HasNeighborNumber(void)
{
    return FlagGet(FLAG_HOENN_NEIGHBOR_PHONE_ETHAN) || FlagGet(FLAG_HOENN_NEIGHBOR_PHONE_LYRA);
}

static bool32 WalkUpDue(void)
{
    if (FlagGet(FLAG_HOENN_SEEKER_GIVEN) || CheckBagHasItem(ITEM_VS_SEEKER, 1))
        return FALSE;
    if (!HasNeighborNumber() || JohtoBadgeCount() < 3)
        return FALSE;
    return !HoennGoldenrodTakeover();
}

// Every map load (end of HoennUpdateLeaderWeekends, before objects spawn).
void HoennUpdateVsSeeker(void)
{
    bool32 due = WalkUpDue();

    FlagSetTo(FLAG_HOENN_HIDE_SEEKER_NEIGHBOR, !due);
    if (due && ((gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum) == MAP_GOLDENROD_CITY_HNS)
        VarSet(VAR_OBJ_GFX_ID_E, gSaveBlock2Ptr->playerGender == FEMALE ? OBJ_EVENT_GFX_GOLD_NORMAL_HNS : OBJ_EVENT_GFX_KRIS_NORMAL_HNS);

    // WALLY: once beaten at VICTORY ROAD he's at PROF. BIRCH's lab for good, and
    // a rematch an old call armed is dropped (his lab rematch doesn't need one).
    if (HasTrainerBeenFought(TRAINER_WALLY_VR_2))
    {
        FlagSet(FLAG_HIDE_VICTORY_ROAD_EXIT_WALLY);
        FlagClear(FLAG_HOENN_HIDE_LAB_WALLY);
        gSaveBlock1Ptr->trainerRematches[REMATCH_WALLY_VR] = 0;
    }
}

u16 HoennVsSeekerDueCall(void)
{
    if (!FlagGet(FLAG_HOENN_CALL_SEEKER_NAME) && Wins() >= WINS_FASTER && HasNeighborNumber())
        return HOENN_CALL_SEEKER_NAME;
    if (!FlagGet(FLAG_HOENN_CALL_SEEKER_HOENN) && FlagGet(FLAG_HOENN_SEEKER_GIVEN)
     && FlagGet(FLAG_HOENN_BM_PHONE) && IsHoennMapSec(gMapHeader.regionMapSectionId))
        return HOENN_CALL_SEEKER_HOENN;
    if (HoennWallyDueCall() != HOENN_CALL_NONE) // 2.3 H20, H23 (src/hoenn_stories_wally.c)
        return HoennWallyDueCall();
    return HoennGreenDueCall(); // GREEN's call comes after these (src/hoenn_green.c)
}

// special HoennVsSeekerBufferRoute: STR_VAR_1 = the map where you've beaten the
// most rematch trainers again (the first, on a tie), for ETHAN or LYRA's call.
void HoennVsSeekerBufferRoute(void)
{
    u32 i, j, n, best = 0, bestSlot = 0;

    for (i = 0; i < REGULAR_SLOTS; i++)
    {
        n = 0;
        for (j = 0; j < REGULAR_SLOTS; j++)
            if (SameMap(i, j) && BeatenInRematch(j))
                n++;
        if (n > best)
        {
            best = n;
            bestSlot = i;
        }
    }
    GetMapName(gStringVar1, Overworld_GetMapHeaderByGroupAndId(gRematchTable[bestSlot].mapGroup, gRematchTable[bestSlot].mapNum)->regionMapSectionId, 0);
}

// The journal's VS_SEEKER entry (found text): STR_VAR_1 rematches won,
// STR_VAR_2 maps where you've beaten every rematch trainer again.
void HoennVsSeekerBufferJournal(void)
{
    ConvertIntToDecimalStringN(gStringVar1, Wins(), STR_CONV_MODE_LEFT_ALIGN, 5);
    ConvertIntToDecimalStringN(gStringVar2, OwnedRouteCount(), STR_CONV_MODE_LEFT_ALIGN, 2);
}

// ---- Part 3: the phone trainers' VS. SEEKER lines --------------------------

struct HoennSeekerTalk
{
    u16 trainerId;
    const u8 *number;
    const u8 *const *talk;
    u8 count;
    u8 day;  // part 4: training day (SUNDAY 0 … SATURDAY 6)
    u8 time; // TIME_MORNING, TIME_DAY (and the evening) or TIME_NIGHT
};

#include "data/hoenn_seeker_talk.h"

// Which line comes next. Not saved: talking again gives the next one.
static EWRAM_DATA u8 sSeekerTalkTurn = 0;

static const struct HoennSeekerTalk *FindSeekerTalk(u16 firstBattleTrainerId)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sSeekerTalk); i++)
    {
        if (sSeekerTalk[i].trainerId == firstBattleTrainerId)
            return &sSeekerTalk[i];
    }
    return NULL;
}

// You've won against one of their rematch teams (any of the table's later tiers).
static bool32 BeatenARematchTeam(u16 firstBattleTrainerId)
{
    s32 slot = FirstBattleTrainerIdToRematchTableId(gRematchTable, firstBattleTrainerId);
    u32 i;

    if (slot < 0)
        return FALSE;
    for (i = 1; i < REMATCHES_COUNT; i++)
    {
        u16 id = gRematchTable[slot].trainerIds[i];
        if (id != 0 && id != firstBattleTrainerId && HasTrainerBeenFought(id))
            return TRUE;
    }
    return FALSE;
}

// From Std_RegisteredInMatchCall (VAR_0x8000 = the trainer): their VS. SEEKER line,
// if you hold it. VAR_RESULT TRUE = the text is in data[0] for callstd.
void HoennSeek_SeekerNumberLine(struct ScriptContext *ctx)
{
    const struct HoennSeekerTalk *e = FindSeekerTalk(VarGet(VAR_0x8000));

    gSpecialVar_Result = FALSE;
    if (e == NULL || !IsVsSeekerEnabled())
        return;
    ctx->data[0] = (uintptr_t)e->number;
    gSpecialVar_Result = TRUE;
}

// From a phone trainer's talk script, after its rematch check (the trainer is the
// one trainerbattle just loaded). VAR_RESULT TRUE = their next line is in data[0],
// with a Pokémon from the team you last beat in STR_VAR_3, as their calls do.
void HoennSeek_RematchTalk(struct ScriptContext *ctx)
{
    u16 trainerId = TRAINER_BATTLE_PARAM.opponentA;
    const struct HoennSeekerTalk *e = FindSeekerTalk(trainerId);
    u16 lastBeaten;
    const struct TrainerMon *party;

    gSpecialVar_Result = FALSE;
    if (e == NULL || !BeatenARematchTeam(trainerId))
        return;
    lastBeaten = GetLastBeatenRematchTrainerId(trainerId);
    party = GetTrainerPartyFromId(lastBeaten);
    if (party != NULL)
        StringCopy(gStringVar3, GetSpeciesName(party[sSeekerTalkTurn % GetTrainerPartySizeFromId(lastBeaten)].species));
    else
        StringCopy(gStringVar3, GetSpeciesName(SPECIES_NONE));
    ctx->data[0] = (uintptr_t)e->talk[sSeekerTalkTurn % e->count];
    sSeekerTalkTurn++;
    gSpecialVar_Result = TRUE;
}

// ---- Part 4: training days ------------------------------------------------

static const u8 sText_TrainingMorning[] = _("Morning training");
static const u8 sText_TrainingDay[] = _("Daytime training");
static const u8 sText_TrainingNight[] = _("Night training");
static const u8 sText_WhenMorning[] = _("6 to 10 AM.");
static const u8 sText_WhenDay[] = _("10 AM to 7 PM.");
static const u8 sText_WhenNight[] = _("From 7 PM until dawn.");
static const u8 sText_TrainingPlace[] = _(", ");

static const u8 sTrainingTimes[] = { TIME_MORNING, TIME_DAY, TIME_NIGHT };

// The weekday a training time of today belongs to: a night is the day it began.
static u32 TrainingWeekday(u32 time)
{
    return (time == TIME_NIGHT) ? HoennNightWeekday() : GetDayOfWeek();
}

static bool32 TrainingNow(u16 firstBattleTrainerId)
{
    const struct HoennSeekerTalk *e = FindSeekerTalk(firstBattleTrainerId);
    u32 now = GetTimeOfDay();

    if (e == NULL)
        return FALSE;
    if (now == TIME_EVENING)
        now = TIME_DAY;
    return e->time == now && e->day == TrainingWeekday(e->time);
}

// Someone you can rematch with the Seeker (fought, and a team for your badges).
static bool32 TrainsToday(const struct HoennSeekerTalk *e, u32 time)
{
    return e->time == time
        && e->day == TrainingWeekday(time)
        && HasTrainerBeenFought(e->trainerId)
        && GetRematchTrainerIdVSSeeker(e->trainerId) != 0;
}

u32 HoennVsSeekerJournalTodayRows(u16 *rows)
{
    u32 t, i, n = 0;

    if (!IsVsSeekerEnabled())
        return 0;
    for (t = 0; t < ARRAY_COUNT(sTrainingTimes); t++)
    {
        for (i = 0; i < ARRAY_COUNT(sSeekerTalk); i++)
        {
            if (TrainsToday(&sSeekerTalk[i], sTrainingTimes[t]))
            {
                rows[n++] = HOENN_SEEKER_ROW_MORNING + t;
                break;
            }
        }
    }
    return n;
}

const u8 *HoennVsSeekerJournalRowName(u32 row)
{
    if (row == HOENN_SEEKER_ROW_MORNING)
        return sText_TrainingMorning;
    if (row == HOENN_SEEKER_ROW_DAY)
        return sText_TrainingDay;
    return sText_TrainingNight;
}

const u8 *HoennVsSeekerJournalRowWhen(u32 row)
{
    if (row == HOENN_SEEKER_ROW_MORNING)
        return sText_WhenMorning;
    if (row == HOENN_SEEKER_ROW_DAY)
        return sText_WhenDay;
    return sText_WhenNight;
}

// "JOEY, ROUTE 30", one line each, into dest (at most 6: the entry box holds
// 8 lines with the name and the when line; no day has more than 4).
const u8 *HoennVsSeekerJournalRowText(u32 row, u8 *dest)
{
    u32 time = sTrainingTimes[row - HOENN_SEEKER_ROW_MORNING];
    u32 i, lines = 0;
    u8 *end = dest;
    s32 slot;

    *end = EOS;
    for (i = 0; i < ARRAY_COUNT(sSeekerTalk) && lines < 6; i++)
    {
        const struct HoennSeekerTalk *e = &sSeekerTalk[i];

        if (!TrainsToday(e, time))
            continue;
        slot = FirstBattleTrainerIdToRematchTableId(gRematchTable, e->trainerId);
        if (slot < 0)
            continue;
        if (lines > 0)
            *end++ = CHAR_NEWLINE;
        end = StringCopy(end, GetTrainerNameFromId(e->trainerId));
        end = StringCopy(end, sText_TrainingPlace);
        end = GetMapName(end, Overworld_GetMapHeaderByGroupAndId(gRematchTable[slot].mapGroup, gRematchTable[slot].mapNum)->regionMapSectionId, 0);
        lines++;
    }
    return dest;
}

#endif // IS_HNS
