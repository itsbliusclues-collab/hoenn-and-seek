// Hoenn & Seek (Dec 23, 2026): CELEBI and the forest of the past.
//
// The story, and how its parts fit together, is at the top of
// data/scripts/hoenn_past_forest.inc; the light you follow is
// src/hoenn_lights.c's. This file has the text box on the white screen, and decides
// when ETHAN or LYRA call.
#include "global.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "hoenn.h"
#include "constants/vars.h"

#if IS_HNS
#include "constants/hoenn_events.h"
#include "constants/hoenn_phone.h"

// special HoennPastForestShowTextBox, after fadescreenswapbuffers FADE_TO_WHITE:
// leaves the next message readable on an empty white screen. That fade lightens
// every layer in hardware and then blanks the display, so this takes the text
// boxes' layer (BG 0) out of it and turns the display back on. Shadows ignore the
// fade, so sprites stay off. Only for right before a warp, which resets it all.
void HoennPastForestShowTextBox(void)
{
    ClearGpuRegBits(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG0);
    ClearGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_FORCED_BLANK);
}

// KURT felt the shrine wake when you laid the BERRIES down, and told PROF. ELM.
// The last link of the event-call chain (after HoennSinnohDueCall).
u16 HoennPastForestDueCall(void)
{
    if (FlagGet(FLAG_HOENN_SHRINE_OFFERED) && VarGet(VAR_AZALEA_TOWN_STATE) == 9
     && !FlagGet(FLAG_HOENN_CALL_PAST_FOREST) && !FlagGet(FLAG_HOENN_DAILY_PAST_FOREST)
     && (FlagGet(FLAG_HOENN_NEIGHBOR_PHONE_ETHAN) || FlagGet(FLAG_HOENN_NEIGHBOR_PHONE_LYRA)))
        return HOENN_CALL_PAST_FOREST;
    return HOENN_CALL_NONE;
}

#endif // IS_HNS
