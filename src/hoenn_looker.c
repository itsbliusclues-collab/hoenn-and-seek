// Hoenn & Seek (Dec 21): LOOKER and CHARON, the last of the Sinnoh visitors'
// arcs (hoenn-docs/sinnoh-cameos-plan.md, "LOOKER").
//
// LOOKER, as in PLATINUM and the anime: the INTERNATIONAL POLICE's agent, a
// master of disguise in his own mind only, dramatic, kind, a little lost. He
// is after CHARON, TEAM GALACTIC's escaped scientist, and he follows the
// OFFICER JENNY sisters' cases, so he turns up in each region's last JENNY city
// once her five cases there are solved, always in a new disguise:
//   BLACKTHORN  (a HIKER)      CHARON went to KANTO
//   VIRIDIAN    (a SAILOR)     ARCHER's ROCKET is not his case; CHARON sailed south
//   PACIFIDLOG  (a FISHERMAN)  CHARON was seen at the MAGMA HIDEOUT, reading
//                              TEAM MAGMA's notes on GROUDON
// You go ahead into the hideout, since CHARON would run from LOOKER. You find
// CHARON on 4F where GROUDON slept; after your win LOOKER and HOENN's JENNY
// walk in, he arrests CHARON and gives the credit to JENNY, and gives you
// 2 PP MAX and an ABILITY CAPSULE (a full BAG: he waits there with them).
// CHARON doesn't battle in PLATINUM; his team (ROTOM, BRONZONG, MAGNEZONE,
// PORYGON-Z) is a scientist's machines, chosen for flavor.
//
// State: VAR_HOENN_LOOKER (HOENN_LOOKER_*, constants/hoenn_events_sinnoh.h).
// HoennUpdateLooker() decides every hide flag on each map load (after
// HoennUpdateRowan). The visitor table is full (16), so LOOKER is not a visitor
// row: like PROF. ROWAN he has his own code. Scripts and every line are in
// data/scripts/hoenn_looker.inc.

#include "global.h"
#include "event_data.h"
#include "hoenn.h"
#include "battle.h"
#include "data.h"
#include "constants/battle.h"
#include "constants/flags.h"
#include "constants/opponents.h"
#include "constants/vars.h"
#include "constants/hoenn_events_sinnoh.h"

// A region's JENNY tracker once all five of her cases there are solved.
#define JENNY_REGION_SOLVED (5 * HOENN_JENNY_STEPS)

static bool32 JennyRegionDone(u32 var)
{
    return VarGet(var) >= JENNY_REGION_SOLVED;
}

static void SetHidden(u32 flag, bool32 hidden)
{
    if (hidden)
        FlagSet(flag);
    else
        FlagClear(flag);
}

// Every map load (from HoennUpdateVisitors, after HoennUpdateRowan).
void HoennUpdateLooker(void)
{
    u32 stage = VarGet(VAR_HOENN_LOOKER);

    SetHidden(FLAG_HOENN_HIDE_LOOKER_JOHTO,
              stage != HOENN_LOOKER_NONE || !JennyRegionDone(VAR_HOENN_JENNY_JOHTO));
    SetHidden(FLAG_HOENN_HIDE_LOOKER_KANTO,
              stage != HOENN_LOOKER_MET_JOHTO || !JennyRegionDone(VAR_HOENN_JENNY_KANTO));
    SetHidden(FLAG_HOENN_HIDE_LOOKER_HOENN,
              stage != HOENN_LOOKER_MET_KANTO || !JennyRegionDone(VAR_HOENN_JENNY_HOENN));
    SetHidden(FLAG_HOENN_HIDE_CHARON, stage != HOENN_LOOKER_MET_HOENN);
    // After the arrest LOOKER stays only while his reward is owed; JENNY walks
    // CHARON out, so she's only out during the scene.
    SetHidden(FLAG_HOENN_HIDE_LOOKER_HIDEOUT, stage != HOENN_LOOKER_CHARON_BEAT);
    FlagSet(FLAG_HOENN_HIDE_JENNY_HIDEOUT);
}

// src/hoenn_visitors.c: CHARON's battle uses the progress ladder too.
bool32 HoennIsLookerTrainer(const struct Trainer *trainer)
{
    return GetTrainerStructFromId(TRAINER_CYNDY_3) == trainer;
}

// specialvar VAR_RESULT, HoennCharonBattleWon (after the battle): TRUE on a
// win, which moves the hunt on to the arrest.
u16 HoennCharonBattleWon(void)
{
    if (gBattleOutcome != B_OUTCOME_WON)
        return FALSE;
    VarSet(VAR_HOENN_LOOKER, HOENN_LOOKER_CHARON_BEAT);
    return TRUE;
}
