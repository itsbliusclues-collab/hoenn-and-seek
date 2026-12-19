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
//     never move, CLAUDE.md part 16c). WALLY's special slot doesn't count.
//       10 wins: 75 steps to recharge (100 before)
//       25 wins: 50 steps, and trainers answer 50% of the time (31% before)
//       50 wins: trainers who want a rematch see you from 2 tiles further away
//       every rematch trainer on one map beaten again: they always answer
//     The journal's VS_SEEKER entry shows the count; ETHAN or LYRA call at 10,
//     BRENDAN once you carry it in HOENN.
//   - WALLY rematches by talking at PROF. BIRCH's lab once you've beaten him at
//     VICTORY ROAD (no call, no Seeker), so his calls no longer arm a rematch
//     (src/hoenn_phone.c) and his VICTORY ROAD object is gone.
#include "global.h"
#include "battle_setup.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "hoenn.h"
#include "item.h"
#include "overworld.h"
#include "region_map.h"
#include "string_util.h"
#include "vs_seeker.h"
#include "constants/event_objects.h"
#include "constants/hoenn_custom.h"
#include "constants/hoenn_phone.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/rematches.h"
#include "constants/script_commands.h"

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

u8 HoennVsSeekerAnswerPercent(u16 firstBattleTrainerId)
{
    s32 slot = FirstBattleTrainerIdToRematchTableId(gRematchTable, firstBattleTrainerId);

    if (slot >= 0 && slot < REGULAR_SLOTS && RouteOwned(slot))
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
    return HOENN_CALL_NONE;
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

#endif // IS_HNS
