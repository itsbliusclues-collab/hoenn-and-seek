// Hoenn & Seek (Dec 19): errands, the small jobs and services people in houses
// give you (hoenn-docs/region-content-plan.md; Kanto first).
//
// Data: data/hoenn/errands.json → tools/hoenn/gen_hoenn_errands.py, which writes
// the table below (src/data/hoenn_errands.h), the flags and ids
// (include/constants/hoenn_errands.h) and one script per errand plus one per
// giver (data/scripts/hoenn_errands.inc). The scripts do everything that can be
// written as script commands (texts, taking and giving items, YES/NO); this file
// only answers "where does this errand stand?", with the hint engine's
// conditions (HoennHintConditionsHold), so an errand can ask for anything a hint
// line can check, plus the four Dec 19 conditions (an item, a party type, KANTO
// badges, the weekday).
//
// An errand's flags:
//   asked  - you've heard its intro (only errands with an intro have one);
//   done   - finished once (for a repeating errand: the first time, so its
//            first-time reward and the "after" lines in other people's mouths work);
//   period - daily or weekly flag: done today / this week (repeating errands, and
//            errands done in steps, one step a day);
//   steps  - for an errand done over several days, one flag per step but the last;
//   hide   - an errand with "show" conditions has a person (or thing) of its own
//            that only turns up for it: HoennUpdateErrands sets this hide flag on
//            every map load unless the errand is open (gate holds, not finished)
//            and its show conditions hold (the CERULEAN burglar comes at night).
// A giver's script calls each of their errands in order; an errand that has
// nothing to say returns, so the giver's own script runs after it.
#include "global.h"
#include "event_data.h"
#include "pokemon.h"
#include "string_util.h"
#include "hoenn_hints.h"
#include "rtc.h"
#include "constants/weather.h"
#include "constants/flags.h"
#include "constants/hoenn_events.h"
#include "constants/moves.h"
#include "constants/pokeball.h"

#if IS_HNS

struct HoennErrandNeed
{
    const struct HoennHintCond *conds;
    u8 count;
};

struct HoennErrand
{
    const struct HoennHintCond *gate;  // all hold, or the errand is silent
    const struct HoennErrandNeed *needs; // any one alternative holds = ready (none = always)
    u16 askedFlag;   // 0: no intro
    u16 doneFlag;
    u16 periodFlag;  // 0: none
    u8 gateCount;
    u8 needCount;
    u8 once:1;       // DONE for good once doneFlag is set
    u8 hasAfter:1;   // has "after" lines (else silent once done)
    u8 hasToday:1;   // has "today" lines (else silent while periodFlag is set)
    const struct HoennHintCond *show; // its own object is out while these hold
    u8 showCount;
    u16 hideFlag;    // 0: no object of its own
};

#include "data/hoenn_errands.h"

// specialvar VAR_RESULT, HoennErrandState (VAR_0x8004 = ERRAND_*):
// HOENN_ERRAND_SILENT / DONE / TODAY / ASK / WAIT / READY.
u16 HoennErrandState(void)
{
    const struct HoennErrand *e;
    u32 i;

    if (gSpecialVar_0x8004 >= ARRAY_COUNT(sHoennErrands))
        return HOENN_ERRAND_SILENT;
    e = &sHoennErrands[gSpecialVar_0x8004];
    if (!HoennHintConditionsHold(e->gate, e->gateCount))
        return HOENN_ERRAND_SILENT;
    if (e->once && FlagGet(e->doneFlag))
        return e->hasAfter ? HOENN_ERRAND_DONE : HOENN_ERRAND_SILENT;
    if (e->periodFlag != 0 && FlagGet(e->periodFlag))
        return e->hasToday ? HOENN_ERRAND_TODAY : HOENN_ERRAND_SILENT;
    if (e->askedFlag != 0 && !FlagGet(e->askedFlag))
        return HOENN_ERRAND_ASK;
    if (e->needCount == 0)
        return HOENN_ERRAND_READY;
    for (i = 0; i < e->needCount; i++)
    {
        if (HoennHintConditionsHold(e->needs[i].conds, e->needs[i].count))
            return HOENN_ERRAND_READY;
    }
    return HOENN_ERRAND_WAIT;
}

// On every map load, before objects spawn (from HoennUpdateStories): each errand
// with an object of its own shows it only while the errand is open.
void HoennUpdateErrands(void)
{
    const struct HoennErrand *e;
    u32 i;
    bool32 out;

    for (i = 0; i < ARRAY_COUNT(sHoennErrands); i++)
    {
        e = &sHoennErrands[i];
        if (e->hideFlag == 0)
            continue;
        out = HoennHintConditionsHold(e->gate, e->gateCount)
           && !(e->once && FlagGet(e->doneFlag))
           && HoennHintConditionsHold(e->show, e->showCount);
        if (out)
            FlagClear(e->hideFlag);
        else
            FlagSet(e->hideFlag);
    }
}

// CINNABAR_GLITCH (the water east of CINNABAR): after HoennSetupProgressWildBattle
// has made the wild PORYGON, give it a garbled name, as if the water had
// scrambled it. Only the name changes; it's an ordinary PORYGON once caught.
void HoennErrandGlitchName(void)
{
    static const u8 sGlitchName[] = _("{PK}{PK}♀▶9×");
    u8 name[POKEMON_NAME_LENGTH + 1];

    StringCopy(name, sGlitchName);
    SetMonData(&gEnemyParty[0], MON_DATA_NICKNAME, name);
}

// The first EGG in the party, or PARTY_SIZE (the hint condition party_egg).
u32 HoennFirstPartyEgg(void)
{
    u32 i;

    // Every slot, as the hint engine's party checks do: gPlayerPartyCount can lag
    // behind the party (debug parties, a slot freed mid-script).
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) != SPECIES_NONE
         && GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
            return i;
    }
    return PARTY_SIZE;
}

// LAVARIDGE_EGG: the old man's wife warms your first EGG in the hot springs.
// An EGG keeps its remaining hatch cycles in MON_DATA_FRIENDSHIP; 0 means it
// hatches within the next 256 steps. Sets VAR_RESULT FALSE if there's no EGG.
void HoennErrandWarmEgg(void)
{
    u32 slot = HoennFirstPartyEgg();
    u8 cycles = 0;

    gSpecialVar_Result = FALSE;
    if (slot >= PARTY_SIZE)
        return;
    SetMonData(&gPlayerParty[slot], MON_DATA_FRIENDSHIP, &cycles);
    gSpecialVar_Result = TRUE;
}

#endif // IS_HNS
