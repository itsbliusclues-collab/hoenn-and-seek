// Hoenn & Seek (Brock, Dec 23, 2026): challenge runs that can't fill the POKéDEX.
//
// PANGEA asks for a full POKéDEX (HOENN_PANGEA_COND_DEX). Some challenge
// settings put that out of reach, so on those runs nothing that waits for a
// full POKéDEX waits any more:
//   - NUZLOCKE (NORMAL or HARD): one catch per area. This reads the setting, not
//     IsNuzlockeActive(): RED on MT. SILVER ends the rules (FLAG_END_NUZLOCKE)
//     long before PANGEA, but a whole game of missed catches is still missing.
//   - ONE TYPE: the other types can't be caught, and a gift goes to the PC for good.
//   - EVO LIMIT: whatever only comes from evolving never comes.
// Not on the list: EASY NUZLOCKE (it only takes fainted POKéMON away), the party
// limit (the rest go to the PC) and the randomizer (it moves POKéMON around, but
// you may catch all you find).
//
// HoennCatchLimitedRun() follows the settings as they are now. Switch the
// challenge off and the POKéDEX counts again, except that PANGEA never closes on
// someone who has been there (src/hoenn_pangea_lane_a.c).
//
// Who asks:
//   - PANGEA's POKéDEX condition, and what the journal's PANGEA tab says about it;
//   - the ILEX shrine, KURT and ELM (data/scripts/hoenn_pangea_lane_a.inc): with
//     no CELEBI in the party, the shrine's own takes you;
//   - the SEEKER'S JOURNAL (src/hoenn_journal.c), which is a PANGEA condition
//     itself: an entry whose "needs_species" (journal.json) can't be had on this
//     run isn't counted. HoennNeedsOutOfReach() decides that. A NUZLOCKE rules out no
//     entry, since catching is free again after RED;
//   - SAMSON OAK in MELEMELE ISLE's villa, whose survey of the Alolan variants is
//     a small POKéDEX of its own (data/scripts/hoenn_catch_limits.inc).
#include "global.h"
#include "challenge_menu.h"
#include "event_data.h"
#include "hoenn.h"
#include "constants/species.h"

#if IS_HNS

static bool32 EvolutionLimited(void)
{
    return gSaveBlock3Ptr->challengeSettings.tx_Challenges_EvoLimit != 0;
}

bool32 HoennCatchLimitedRun(void)
{
    return gSaveBlock3Ptr->challengeSettings.tx_Challenges_Nuzlocke != 0
        || IsOneTypeChallengeActive()
        || EvolutionLimited();
}

// specialvar VAR_RESULT, HoennCatchLimited
u16 HoennCatchLimited(void)
{
    return HoennCatchLimitedRun();
}

// specialvar VAR_RESULT, HoennSpeciesOutOfReach: TRUE if this run can never have VAR_0x8004's species.
u16 HoennSpeciesOutOfReach(void)
{
    return !DoesSpeciesPassOneTypeChallenge(gSpecialVar_0x8004);
}

// Can this run never have what an event needs? `needs` is a list of groups, each
// ended by SPECIES_NONE: one species of every group is needed. `evolving`: one of
// them only comes from evolving a POKéMON that has evolved before (WIGGLYTUFF),
// which either EVO LIMIT rules out.
bool32 HoennNeedsOutOfReach(const u16 *needs, u32 count, bool32 evolving)
{
    u32 i;
    bool32 met = FALSE;

    if (evolving && EvolutionLimited())
        return TRUE;
    if (!IsOneTypeChallengeActive())
        return FALSE;
    for (i = 0; i < count; i++)
    {
        if (needs[i] != SPECIES_NONE)
        {
            met = met || DoesSpeciesPassOneTypeChallenge(needs[i]);
            continue;
        }
        if (!met)
            return TRUE;
        met = FALSE;
    }
    return FALSE;
}

#endif // IS_HNS
