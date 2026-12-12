// Hoenn & Seek 2.3: the Kanto and Hoenn stories (Brock, Dec 11; the plan and
// build order are in hoenn-docs/2.3-stories/).
//
// Each story is a small chain of scenes in data/scripts/hoenn_stories_kanto.inc
// (or _hoenn.inc), told through the SEEKER'S JOURNAL (data/hoenn/journal.json:
// one entry per story, with progress steps). Flags and vars are in
// constants/hoenn_events_2_3.h. This file holds what scripts can't do well:
//
//   HoennUpdateStories()       every map load (from HoennUpdateLeaderWeekends):
//                              sets each story's hide flags, so its people are
//                              where the story says before the map is drawn
//   HoennIsStoryTrainer()      the stories' trainers scale to your progress
//                              (src/hoenn_scaling.c)
//   HoennScalePartnerMonLevel  the same for a story's battle partner
//                              (src/battle_partner.c)
//   specials                   party checks for the stories
//
// Kanto line 1 (CELADON/SAFFRON): K17 the EEVEE who won't evolve, K19 COPYCAT's
// DITTO, K20 the night the town fell asleep, K22 two schools, one street.
#include "global.h"
#include "battle_setup.h"
#include "data.h"
#include "event_data.h"
#include "hoenn.h"
#include "pokemon.h"
#include "rtc.h"
#include "string_util.h"
#include "constants/battle_partner.h"
#include "constants/flags.h"
#include "constants/vars.h"
#include "constants/species.h"
#include "constants/opponents.h"
#include "constants/hoenn_events_2_3.h"

#if IS_HNS

// ---- Trainers -------------------------------------------------------------

// The stories' trainers are unused Emerald rematch slots, renamed in
// data/hoenn/trainer_parties.party and listed in LATE_TRAINERS
// (tools/hoenn/gen_hoenn_ids.py). Scripts name the TRAINER_ constants
// directly (the generator scans them); these names are for C.
#define HOENN_STORY_TRAINER_EEVEE_JOLTEON TRAINER_ANDRES_2   // K17: the JOLTEON brother
#define HOENN_STORY_TRAINER_EEVEE_FLAREON TRAINER_ANDRES_3   // K17: the FLAREON brother
#define HOENN_STORY_TRAINER_HYPNO_FATHER  TRAINER_BENJAMIN_2 // K20: the tired father
#define HOENN_STORY_TRAINER_DOJO_1        TRAINER_BENJAMIN_3 // K22: the DOJO's two BLACK BELTs
#define HOENN_STORY_TRAINER_DOJO_2        TRAINER_BERNIE_2
#define HOENN_STORY_TRAINER_GYM_1         TRAINER_BERNIE_3   // K22: the GYM's two PSYCHICs
#define HOENN_STORY_TRAINER_GYM_2         TRAINER_BROOKE_2

// Story trainers follow the progress ladder (the cap you'd have with LEVEL CAP
// on), never below their own levels, like OFFICER JENNY's grunts.
static const u16 sStoryTrainers[] = {
    HOENN_STORY_TRAINER_EEVEE_JOLTEON,   // K17
    HOENN_STORY_TRAINER_EEVEE_FLAREON,   // K17
    HOENN_STORY_TRAINER_HYPNO_FATHER,    // K20
    HOENN_STORY_TRAINER_DOJO_1,          // K22
    HOENN_STORY_TRAINER_DOJO_2,
    HOENN_STORY_TRAINER_GYM_1,
    HOENN_STORY_TRAINER_GYM_2,
};

bool32 HoennIsStoryTrainer(const struct Trainer *trainer)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sStoryTrainers); i++)
        if (GetTrainerStructFromId(sStoryTrainers[i]) == trainer)
            return TRUE;
    return FALSE;
}

// A story partner's Pokémon (K17's youngest brother): the progress ace minus
// the gap his party file gives below its strongest (his EEVEE, Lv 50).
#define PARTNER_EEVEE_ACE_IN_FILE 50
u8 HoennScalePartnerMonLevel(u16 partnerId, u8 level)
{
    s32 scaled;

    if (partnerId != PARTNER_EEVEE_BROTHER)
        return level;
    scaled = (s32)HoennScaledAce(HOENN_LADDER_PROGRESS) - 2 - (PARTNER_EEVEE_ACE_IN_FILE - (s32)level);
    if (scaled < (s32)level)
        scaled = level;
    if (scaled > MAX_LEVEL)
        scaled = MAX_LEVEL;
    return scaled;
}

// ---- Map loads ------------------------------------------------------------

static void FlagSetTo(u16 flag, bool32 set)
{
    if (set)
        FlagSet(flag);
    else
        FlagClear(flag);
}

static bool32 IsNight(void)
{
    return GetTimeOfDay() == TIME_NIGHT;
}

void HoennUpdateStories(void)
{
    u16 eevee = VarGet(VAR_HOENN_STORY_EEVEE);
    bool32 hypnoOut = IsNight() && !FlagGet(FLAG_HOENN_HYPNO_DONE);

    // K17: the youngest brother and his EEVEE wait on ROUTE 7 while the two
    // middle brothers are there (state 1); they're all home after the battle.
    FlagSetTo(FLAG_HOENN_HIDE_EEVEE_YOUNGEST_HOME, eevee == HOENN_EEVEE_ON_ROUTE7);
    FlagSetTo(FLAG_HOENN_HIDE_EEVEE_ROUTE7, eevee != HOENN_EEVEE_ON_ROUTE7);
    FlagSetTo(FLAG_HOENN_HIDE_EEVEE_MIDDLE_HOME, eevee < HOENN_EEVEE_WON);

    // K20: SAFFRON's sleepwalking children, the father and his HYPNO are out
    // at night until it's over; a child you've woken has gone home.
    FlagSetTo(FLAG_HOENN_HIDE_HYPNO_FATHER, !hypnoOut);
    FlagSetTo(FLAG_HOENN_HIDE_HYPNO_KID_1, !hypnoOut || FlagGet(FLAG_HOENN_HYPNO_WOKE_1));
    FlagSetTo(FLAG_HOENN_HIDE_HYPNO_KID_2, !hypnoOut || FlagGet(FLAG_HOENN_HYPNO_WOKE_2));
    FlagSetTo(FLAG_HOENN_HIDE_HYPNO_KID_3, !hypnoOut || FlagGet(FLAG_HOENN_HYPNO_WOKE_3));

    // K22: the four students argue in the street until the schools make peace
    // (once SABRINA is beaten); then the KARATE KING and SABRINA wait at the
    // DOJO MASTER's house until you've seen them shake hands.
    FlagSetTo(FLAG_HOENN_HIDE_SCHOOLS_STREET, !FlagGet(FLAG_DEFEATED_SAFFRON_GYM) || FlagGet(FLAG_HOENN_SCHOOLS_DONE));
    FlagSetTo(FLAG_HOENN_HIDE_SCHOOLS_MEETING, !HoennSchoolsAllBeaten() || FlagGet(FLAG_HOENN_SCHOOLS_DONE));
}

// TRUE once all four K22 students have lost to you.
u16 HoennSchoolsAllBeaten(void)
{
    return HasTrainerBeenFought(HOENN_STORY_TRAINER_DOJO_1) && HasTrainerBeenFought(HOENN_STORY_TRAINER_DOJO_2)
        && HasTrainerBeenFought(HOENN_STORY_TRAINER_GYM_1) && HasTrainerBeenFought(HOENN_STORY_TRAINER_GYM_2);
}

// ---- Specials ---------------------------------------------------------------

// K19: the five "big faces" the COPYCAT's DITTO wants to see, in order of the
// flags FLAG_HOENN_DITTO_SAW_FIRST + n.
static const u16 sDittoFaces[] = {
    SPECIES_MR_MIME, SPECIES_SNORLAX, SPECIES_GENGAR, SPECIES_MACHAMP, SPECIES_WIGGLYTUFF,
};
STATIC_ASSERT(ARRAY_COUNT(sDittoFaces) == HOENN_DITTO_FACES, DittoFacesCount);

// specialvar VAR_RESULT, HoennDittoShowFace: the first Pokémon in your party
// whose face DITTO hasn't seen yet. Marks it seen, puts its name in STR_VAR_1
// and returns TRUE; FALSE (STR_VAR_1 untouched) if there's none.
// Eggs don't count; any form of the species does.
u16 HoennDittoShowFace(void)
{
    u32 i, j;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        u16 species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG);

        if (species == SPECIES_NONE || species == SPECIES_EGG)
            continue;
        species = GET_BASE_SPECIES_ID(species);
        for (j = 0; j < ARRAY_COUNT(sDittoFaces); j++)
        {
            if (species == sDittoFaces[j] && !FlagGet(FLAG_HOENN_DITTO_SAW_FIRST + j))
            {
                FlagSet(FLAG_HOENN_DITTO_SAW_FIRST + j);
                StringCopy(gStringVar1, GetSpeciesName(species));
                return TRUE;
            }
        }
    }
    return FALSE;
}

// specialvar VAR_RESULT, HoennDittoFacesSeen: how many of the five it has seen.
u16 HoennDittoFacesSeen(void)
{
    u32 i, n = 0;

    for (i = 0; i < HOENN_DITTO_FACES; i++)
        n += FlagGet(FLAG_HOENN_DITTO_SAW_FIRST + i);
    return n;
}

#endif // IS_HNS
