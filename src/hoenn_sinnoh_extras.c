// Hoenn & Seek (Dec 21): the Sinnoh visitors' one-offs (hoenn-docs/sinnoh-cameos-plan.md,
// "Tier 3"), characterized from both the games and the anime:
//   PAUL    on the BATTLE FRONTIER's dock, once you're KANTO CHAMPION: cold, blunt, always
//           after strength. Ace ELECTIVIRE (his anime ace). A battle a week, no gift.
//   REGGIE  PAUL's older brother, a gentle breeder, at the ROUTE 34 DAY-CARE once you're
//           JOHTO CHAMPION. He talks about PAUL; once you've beaten PAUL he gives a
//           DESTINY KNOT. Talk only (in the anime he retired from battling).
//   ZOEY    in LILYCOVE's CONTEST HALL once you've met DAWN: DAWN's friend and contest
//           rival from SNOWPOINT, CANDICE's town. Fair, cool, encouraging. A battle a week
//           after WALLACE; the first win gives a ZOOM LENS.
//   RILEY   at MT. SILVER with his LUCARIO: calm, reads auras (here: your lead's strongest
//           IV). A battle a week; the first win gives a RIOLU EGG, as in PLATINUM.
// PAUL and REGGIE are brothers in the anime, so they talk about each other; nobody else
// shares a scene (Aidan's rule: only characters who meet in the games, anime or Masters).
//
// They aren't visitor rows (src/hoenn_visitors.c's table is full): their flags are 2.0's
// spare block and their weekly battles are a var each holding the week of the last one
// (constants/hoenn_events_sinnoh.h). HoennUpdateSinnohExtras() decides the hide flags on
// every map load (after HoennUpdateLooker). Scripts and every line are in
// data/scripts/hoenn_sinnoh_extras.inc.

#include "global.h"
#include "event_data.h"
#include "hoenn.h"
#include "battle.h"
#include "data.h"
#include "pokemon.h"
#include "string_util.h"
#include "constants/battle.h"
#include "constants/flags.h"
#include "constants/opponents.h"
#include "constants/vars.h"
#include "constants/hoenn_events_sinnoh.h"

#define WEEK_MARK 0x8000 // a stored week is never 0 (0 = never battled)

struct SinnohExtra
{
    u16 trainer;
    u16 weekVar;
    u16 metFlag;
    u16 beatFlag;
};

static const struct SinnohExtra sExtras[HOENN_SINNOH_EXTRA_COUNT] =
{
    [HOENN_SINNOH_EXTRA_PAUL]  = { TRAINER_STEVE_2, VAR_HOENN_PAUL_WEEK,  FLAG_HOENN_MET_PAUL,  FLAG_HOENN_BEAT_PAUL },
    [HOENN_SINNOH_EXTRA_ZOEY]  = { TRAINER_CYNDY_4, VAR_HOENN_ZOEY_WEEK,  FLAG_HOENN_MET_ZOEY,  FLAG_HOENN_BEAT_ZOEY },
    [HOENN_SINNOH_EXTRA_RILEY] = { TRAINER_STEVE_3, VAR_HOENN_RILEY_WEEK, FLAG_HOENN_MET_RILEY, FLAG_HOENN_BEAT_RILEY },
};

static void SetHidden(u32 flag, bool32 hidden)
{
    if (hidden)
        FlagSet(flag);
    else
        FlagClear(flag);
}

static u16 ThisWeek(void)
{
    return VarGet(VAR_HOENN_WEEK_SEEN) | WEEK_MARK;
}

// Every map load (from HoennUpdateVisitors, after HoennUpdateLooker).
void HoennUpdateSinnohExtras(void)
{
    SetHidden(FLAG_HOENN_HIDE_PAUL, !FlagGet(FLAG_IS_KANTO_CHAMPION));
    SetHidden(FLAG_HOENN_HIDE_REGGIE, !FlagGet(FLAG_SYS_GAME_CLEAR));
    SetHidden(FLAG_HOENN_HIDE_ZOEY, !FlagGet(FLAG_HOENN_MET_VISITOR_DAWN));
    SetHidden(FLAG_HOENN_ZOEY_HALL_AWAY, !FlagGet(FLAG_HOENN_HIDE_ZOEY));
    // MT. SILVER's gate already waits for BRENDAN & MAY.
    SetHidden(FLAG_HOENN_HIDE_RILEY, FALSE);
}

// src/hoenn_visitors.c: their battles use the visitors' progress ladder.
bool32 HoennIsSinnohExtrasTrainer(const struct Trainer *trainer)
{
    u32 i;

    for (i = 0; i < HOENN_SINNOH_EXTRA_COUNT; i++)
    {
        if (GetTrainerStructFromId(sExtras[i].trainer) == trainer)
            return TRUE;
    }
    return FALSE;
}

// specialvar VAR_RESULT, HoennSinnohExtraState (VAR_0x8004 = HOENN_SINNOH_EXTRA_*):
// HOENN_EXTRA_FIRST (sets the met flag), _LOCKED (ZOEY before WALLACE), _CHALLENGE, _WAIT.
u16 HoennSinnohExtraState(void)
{
    u32 who = gSpecialVar_0x8004;

    if (who >= HOENN_SINNOH_EXTRA_COUNT)
        return HOENN_EXTRA_LOCKED;
    if (!FlagGet(sExtras[who].metFlag))
    {
        FlagSet(sExtras[who].metFlag);
        return HOENN_EXTRA_FIRST;
    }
    if (who == HOENN_SINNOH_EXTRA_ZOEY && !FlagGet(FLAG_HOENN_STAMP_WALLACE))
        return HOENN_EXTRA_LOCKED;
    if (VarGet(sExtras[who].weekVar) == ThisWeek())
        return HOENN_EXTRA_WAIT;
    return HOENN_EXTRA_CHALLENGE;
}

// specialvar VAR_RESULT, HoennSinnohExtraBattleEnded (VAR_0x8004 = who), after the battle:
// 0 lost (try again), 1 won again, 2 first win (the script gives the gift). A win uses
// up the week.
u16 HoennSinnohExtraBattleEnded(void)
{
    u32 who = gSpecialVar_0x8004;

    if (who >= HOENN_SINNOH_EXTRA_COUNT || gBattleOutcome != B_OUTCOME_WON)
        return 0;
    VarSet(sExtras[who].weekVar, ThisWeek());
    if (FlagGet(sExtras[who].beatFlag))
        return 1;
    FlagSet(sExtras[who].beatFlag);
    return 2;
}

static const u8 sText_Hp[]    = _("HP");
static const u8 sText_Atk[]   = _("ATTACK");
static const u8 sText_Def[]   = _("DEFENSE");
static const u8 sText_Spe[]   = _("SPEED");
static const u8 sText_SpAtk[] = _("SP. ATK");
static const u8 sText_SpDef[] = _("SP. DEF");

static const u8 *const sIvNames[NUM_STATS] = { sText_Hp, sText_Atk, sText_Def, sText_Spe, sText_SpAtk, sText_SpDef };

// specialvar VAR_RESULT, HoennRileyAuraRead: RILEY reads your lead's aura. FALSE with no
// Pokémon; else its nickname in STR_VAR_1 and its strongest IV's stat in STR_VAR_2
// (the first one on a tie, in summary order).
u16 HoennRileyAuraRead(void)
{
    u32 i, slot, best = 0, bestIv = 0;
    struct Pokemon *mon = NULL;

    for (slot = 0; slot < PARTY_SIZE; slot++)
    {
        if (GetMonData(&gPlayerParty[slot], MON_DATA_SPECIES) != SPECIES_NONE
         && !GetMonData(&gPlayerParty[slot], MON_DATA_IS_EGG))
        {
            mon = &gPlayerParty[slot];
            break;
        }
    }
    if (mon == NULL)
        return FALSE;
    for (i = 0; i < NUM_STATS; i++)
    {
        u32 iv = GetMonData(mon, MON_DATA_HP_IV + i);
        if (i == 0 || iv > bestIv)
        {
            best = i;
            bestIv = iv;
        }
    }
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
    StringCopy(gStringVar2, sIvNames[best]);
    return TRUE;
}
