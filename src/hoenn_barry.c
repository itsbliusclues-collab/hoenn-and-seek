// Hoenn & Seek (Dec 21): BARRY and PALMER, the Sinnoh visitors' first arc
// (hoenn-docs/sinnoh-cameos-plan.md, "BARRY").
//
// BARRY is on a "training trip" through every region, as loud as in Platinum and
// the anime: he runs everywhere, crashes into you, threatens to fine you 10
// million, and talks about his dad PALMER, SINNOH's TOWER TYCOON, nonstop.
//
// He waits once per region, on a route the player crosses early there, until you
// beat him there. One region at a time, in this order, because his lines, his
// team and the hint lines about him all follow from the last battle ("You
// again?!", "My PRINPLUP evolved!", "See ya in KANTO!"):
//   JOHTO  ROUTE 38 (39,19)   once you hold 4 JOHTO BADGES
//   KANTO  ROUTE 7 (11,12)    once you hold 4 KANTO BADGES and beat him in JOHTO
//   HOENN  ROUTE 102 (21,8)   once you hold 4 HOENN BADGES and beat him in KANTO
// He walks up to you when he sees you (the walk-up pattern of ETHAN/LYRA's town
// scenes: sight 4, a script that isn't a trainerbattle). Lose and you white out
// as usual; he stays. Win and he gives you something and runs off to the next
// region.
//
// Once all three are beaten he waits in the BATTLE TOWER's lobby (the FRONTIER)
// for a weekly final battle, and after the first win PALMER, who came to watch,
// battles you there once a week too. Those two are ordinary visitors
// (src/hoenn_visitors.c, numbers 13 and 14): the weekly battle, the first-win
// gift and the VS. SEEKER's daily battle come from that engine. This file only
// opens them: FLAG_HOENN_BARRY_ALL_BEATEN is BARRY's gate, his first win
// (FLAG_HOENN_BEAT_VISITOR_BARRY) is PALMER's.
//
// State (constants/hoenn_events_sinnoh.h): HIDE_BARRY_<REGION>, BEAT_BARRY_<REGION>
// and BARRY_ALL_BEATEN. HoennUpdateBarry() sets them on every map load (last in
// HoennUpdateVisitors, so it overrides the engine's hide flags for 13 and 14).
// Scripts and every line are in data/scripts/hoenn_barry.inc.

#include "global.h"
#include "event_data.h"
#include "hoenn.h"
#include "battle.h"
#include "battle_setup.h"
#include "data.h"
#include "string_util.h"
#include "constants/battle.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/opponents.h"
#include "constants/hoenn_events_sinnoh.h"

enum
{
    BARRY_JOHTO,
    BARRY_KANTO,
    BARRY_HOENN,
    BARRY_REGIONS,
};

struct HoennBarryRegion
{
    u16 trainerId;
    u16 hideFlag;
    u16 beatFlag;
    u16 rewardItem;
    u16 rewardCount;
};

static const struct HoennBarryRegion sRegions[BARRY_REGIONS] =
{
    [BARRY_JOHTO] = { TRAINER_ISABEL_2, FLAG_HOENN_HIDE_BARRY_JOHTO, FLAG_HOENN_BEAT_BARRY_JOHTO, ITEM_QUICK_CLAW, 1 },
    [BARRY_KANTO] = { TRAINER_ISABEL_3, FLAG_HOENN_HIDE_BARRY_KANTO, FLAG_HOENN_BEAT_BARRY_KANTO, ITEM_PP_UP, 2 },
    [BARRY_HOENN] = { TRAINER_ISABEL_4, FLAG_HOENN_HIDE_BARRY_HOENN, FLAG_HOENN_BEAT_BARRY_HOENN, ITEM_STAR_PIECE, 2 },
};

static u32 CountFlags(u32 first, u32 last)
{
    u32 flag, n = 0;

    for (flag = first; flag <= last; flag++)
        if (FlagGet(flag))
            n++;
    return n;
}

static u32 RegionBadges(u32 region)
{
    switch (region)
    {
    case BARRY_JOHTO: return CountFlags(FLAG_BADGE01_GET, FLAG_BADGE08_GET);
    case BARRY_KANTO: return CountFlags(FLAG_BADGE09_GET, FLAG_BADGE16_GET);
    default:          return HoennGetStampCount();
    }
}

static bool32 AllRegionsBeaten(void)
{
    u32 i;

    for (i = 0; i < BARRY_REGIONS; i++)
        if (!FlagGet(sRegions[i].beatFlag))
            return FALSE;
    return TRUE;
}

static void SetHidden(u32 flag, bool32 hidden)
{
    if (hidden)
        FlagSet(flag);
    else
        FlagClear(flag);
}

// Every map load (from HoennUpdateVisitors).
void HoennUpdateBarry(void)
{
    u32 i;

    for (i = 0; i < BARRY_REGIONS; i++)
        SetHidden(sRegions[i].hideFlag, FlagGet(sRegions[i].beatFlag) || RegionBadges(i) < 4
                                        || (i > 0 && !FlagGet(sRegions[i - 1].beatFlag)));
    SetHidden(FLAG_HOENN_BARRY_ALL_BEATEN, AllRegionsBeaten()); // set = open (a visitor gate)
    // The BATTLE TOWER lobby, every day: BARRY once all three are beaten,
    // PALMER once BARRY has lost to you there.
    SetHidden(FLAG_HOENN_HIDE_VISITOR_BARRY, !AllRegionsBeaten());
    SetHidden(FLAG_HOENN_HIDE_VISITOR_PALMER, !FlagGet(FLAG_HOENN_BEAT_VISITOR_BARRY));
}

// src/hoenn_visitors.c: BARRY's region battles use the story trainers'
// progress ladder, never below the levels in their party file (the finale and
// PALMER are visitors already).
bool32 HoennIsBarryTrainer(const struct Trainer *trainer)
{
    u32 i;

    for (i = 0; i < BARRY_REGIONS; i++)
        if (GetTrainerStructFromId(sRegions[i].trainerId) == trainer)
            return TRUE;
    return FALSE;
}

// special HoennBarryBufferBadges (VAR_0x8004 = region): how many of its BADGES
// you hold, in words, in STR_VAR_1. He asks for four, but you can walk past him
// with any number ("the kid with seven JOHTO BADGES").
static const u8 *const sBadgeWords[] =
{
    COMPOUND_STRING("four"), COMPOUND_STRING("five"), COMPOUND_STRING("six"),
    COMPOUND_STRING("seven"), COMPOUND_STRING("eight"),
};

void HoennBarryBufferBadges(void)
{
    u32 badges = RegionBadges(VarGet(VAR_0x8004));

    StringCopy(gStringVar1, sBadgeWords[min(max(badges, 4), 8) - 4]);
}

// specialvar VAR_RESULT, HoennBarryRegionWon (VAR_0x8004 = region, after the
// battle): TRUE on a win, with his gift in VAR_0x8005 and its count in
// VAR_0x8006. The script gives it, then special HoennBarrySetBeaten.
u16 HoennBarryRegionWon(void)
{
    u32 region = VarGet(VAR_0x8004);

    if (region >= BARRY_REGIONS || gBattleOutcome != B_OUTCOME_WON)
        return FALSE;
    gSpecialVar_0x8005 = sRegions[region].rewardItem;
    gSpecialVar_0x8006 = sRegions[region].rewardCount;
    return TRUE;
}

// special HoennBarrySetBeaten (VAR_0x8004 = region): he's off to the next one.
void HoennBarrySetBeaten(void)
{
    u32 region = VarGet(VAR_0x8004);

    if (region < BARRY_REGIONS)
        FlagSet(sRegions[region].beatFlag);
}

// specialvar VAR_RESULT, HoennBarryRegionsBeaten: how many regions you've beaten
// him in (his lines and the journal).
u16 HoennBarryRegionsBeaten(void)
{
    return CountFlags(FLAG_HOENN_BEAT_BARRY_JOHTO, FLAG_HOENN_BEAT_BARRY_HOENN);
}
