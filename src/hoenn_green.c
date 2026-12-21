// Hoenn & Seek (Dec 20): GREEN, one step ahead (hoenn-docs/region-content-plan.md,
// part 6). GREEN grew up in PALLET and left years ago to chase rumors, the same
// kind your journal collects. Once you're KANTO's CHAMPION you keep finding that
// she got there first.
//
// Part A, the first three beats:
//   1. "Too slow!": three notes signed G, by MT. MOON's CLEFAIRY dance, the SAFARI
//      BEACH's DRATINI pool and ROUTE 25's cape (sign bg events beside each event;
//      the events themselves are untouched, she never takes a reward).
//   2. The fake lead: once all three are read, a helpful stranger in CELADON
//      (51,13) sends you to the alley beside the POKéMON CENTER. Nothing's there;
//      go back and the stranger flashes white, turns into DITTO and hops off.
//   3. Caught up: the DITTO's note sends you to ROUTE 25's cape at night, where
//      GREEN (91,22) battles you (TRAINER_CORY_5, SILVER's top-90 ladder in
//      src/hoenn_scaling.c; RUN forfeits like a friend battle, src/hoenn_friends.c)
//      and then says who she is.
//
// The scripts are in data/scripts/hoenn_green.inc. This file only decides who is
// out (HoennUpdateGreen, on every map load from HoennUpdateStories) and counts
// the notes. Flags: HOENN_23_FLAGS_SPARE + 0x09..0x13 (hoenn_events_2_3.h).
//
// Part C, her ties: BLUE drops by her house once after the homecoming (a frame
// scene in House 3, FLAG_HOENN_HIDE_GREEN_BLUE decided here), PROF. OAK, ETHAN or
// LYRA at the lab, JENNY's case file, DAISY, BILL's GRANDPA and SILVER mention
// her, and BRENDAN calls once she's home (HoennGreenDueCall, HOENN_CALL_GREEN_HOME).

#include "global.h"
#include "event_data.h"
#include "hoenn.h"
#include "rtc.h"
#include "constants/flags.h"
#include "constants/hoenn_phone.h"
#include "constants/hoenn_events_2_3.h"

static void FlagSetTo(u16 flag, bool32 set)
{
    if (set)
        FlagSet(flag);
    else
        FlagClear(flag);
}

static u32 GreenNoteCount(void)
{
    return FlagGet(FLAG_HOENN_GREEN_NOTE_MOON)
         + FlagGet(FLAG_HOENN_GREEN_NOTE_SAFARI)
         + FlagGet(FLAG_HOENN_GREEN_NOTE_CAPE);
}

// specialvar VAR_RESULT, HoennGreenNoteCount: her notes you've read (0-3).
u16 HoennGreenNoteCount(void)
{
    return GreenNoteCount();
}

void HoennUpdateGreen(void)
{
    bool32 champion = FlagGet(FLAG_IS_KANTO_CHAMPION);
    bool32 night = GetTimeOfDay() == TIME_NIGHT;

    // The stranger waits in CELADON from the third note until she's been found out.
    FlagSetTo(FLAG_HOENN_HIDE_GREEN_STRANGER,
              !(champion && GreenNoteCount() == 3 && !FlagGet(FLAG_HOENN_GREEN_DITTO_SEEN)));
    // The DITTO is only out during that scene.
    FlagSet(FLAG_HOENN_HIDE_GREEN_DITTO);
    // GREEN is on the cape at night once the DITTO left its note.
    // K30's weekend tag battle stands on the same cape (HoennUpdateStories decides
    // FLAG_HOENN_HIDE_TAG_CAPE first); GREEN keeps away while MAY's party is there,
    // or the cape's screen runs out of sprite palettes.
    // Once she's home in PALLET (part B), she isn't on the cape any more.
    FlagSetTo(FLAG_HOENN_HIDE_GREEN_CAPE, !(FlagGet(FLAG_HOENN_GREEN_DITTO_SEEN) && night
                                            && FlagGet(FLAG_HOENN_HIDE_TAG_CAPE)
                                            && !FlagGet(FLAG_HOENN_GREEN_HOME)));
    // The ROCKET grunts only exist during the cape scene, which shows them itself.
    FlagSet(FLAG_HOENN_HIDE_GREEN_ROCKETS);
    // GREEN is at home from the night you walk her there.
    FlagSetTo(FLAG_HOENN_HIDE_GREEN_HOME, !FlagGet(FLAG_HOENN_GREEN_HOME));
    // BLUE visits once, the first time you come back after the homecoming.
    FlagSetTo(FLAG_HOENN_HIDE_GREEN_BLUE, !(FlagGet(FLAG_HOENN_GREEN_HOMECOMING)
                                            && !FlagGet(FLAG_HOENN_GREEN_BLUE_SCENE)));
}

// BRENDAN's call once she's home (he heard it from PROF. OAK, through BIRCH).
u16 HoennGreenDueCall(void)
{
    if (!FlagGet(FLAG_HOENN_CALL_GREEN_HOME) && FlagGet(FLAG_HOENN_GREEN_HOME)
     && FlagGet(FLAG_HOENN_BM_PHONE))
        return HOENN_CALL_GREEN_HOME;
    return HoennSinnohDueCall(); // the SINNOH visitors' (src/hoenn_visitors.c)
}
