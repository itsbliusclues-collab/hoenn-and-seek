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
// Kanto line 2 (LAVENDER): K8 a home for everyone, K9 the CUBONE who waited,
// K10 the ghost of the waiting maiden.
// Kanto line 4 (routes and side towns): K14 lost in DIGLETT'S CAVE, K13 off the
// rails, K15 DIGLETT's last stand, K24 the CLEFAIRY's ship, K12 the old challenger, K31 the NUGGET BRIDGE reunion,
// K11 a kid from PALLET.
// Kanto line 4e (ROCKET's leftovers, continued): K2 a letter never sent.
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
#include "constants/hoenn_phone.h"
#include "constants/event_objects.h"
#include "constants/map_groups.h"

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
#define HOENN_STORY_TRAINER_GORDON_1      TRAINER_BROOKE_3   // K12: GORDON's three SATURDAYS
#define HOENN_STORY_TRAINER_GORDON_2      TRAINER_BROOKE_4
#define HOENN_STORY_TRAINER_GORDON_3      TRAINER_CALVIN_2
#define HOENN_STORY_TRAINER_GORDON_LAST   TRAINER_CALVIN_3   // K12: his last battle
#define HOENN_STORY_TRAINER_NUGGET_1      TRAINER_ROSE_2     // K31: the NUGGET BRIDGE five
#define HOENN_STORY_TRAINER_NUGGET_2      TRAINER_ROSE_3
#define HOENN_STORY_TRAINER_NUGGET_3      TRAINER_DUSTY_2
#define HOENN_STORY_TRAINER_NUGGET_4      TRAINER_DUSTY_3
#define HOENN_STORY_TRAINER_NUGGET_5      TRAINER_LOLA_2
#define HOENN_STORY_TRAINER_SPAR_1        TRAINER_JESSICA_2  // K11: DREW and ELLE, ROBIN's sparring
#define HOENN_STORY_TRAINER_SPAR_2        TRAINER_WINSTON_2  // partners on ROUTE 22 (at ROBIN's level)
// (K12's granddaughter, TRAINER_CALVIN_4, keeps her own levels: she's just starting out.)
// K11's ROBIN (TRAINER_LOLA_3, LOLA_4, ROSE_4 as a boy, TRAINER_RICKY_2..4 as a girl) keeps
// low levels too: a beginner's soft battles.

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
    HOENN_STORY_TRAINER_GORDON_1,        // K12
    HOENN_STORY_TRAINER_GORDON_2,
    HOENN_STORY_TRAINER_GORDON_3,
    HOENN_STORY_TRAINER_GORDON_LAST,
    HOENN_STORY_TRAINER_NUGGET_1,        // K31
    HOENN_STORY_TRAINER_NUGGET_2,
    HOENN_STORY_TRAINER_NUGGET_3,
    HOENN_STORY_TRAINER_NUGGET_4,
    HOENN_STORY_TRAINER_NUGGET_5,
    HOENN_STORY_TRAINER_SPAR_1,          // K11 (HoennRobinSparAce: ROBIN's level, not yours)
    HOENN_STORY_TRAINER_SPAR_2,
};

bool32 HoennIsStoryTrainer(const struct Trainer *trainer)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sStoryTrainers); i++)
        if (GetTrainerStructFromId(sStoryTrainers[i]) == trainer)
            return TRUE;
    return FALSE;
}

// K11's training (Bryan, Dec 12: "the kid should be weak... double battles with
// him to help train him"): after CERULEAN, ROBIN trains by the LEAGUE gate on
// ROUTE 22 in tag battles, you and ROBIN against two LEAGUE hopefuls. The
// hopefuls are pitched at ROBIN's level, not yours, so ROBIN's Pokémon can keep
// up while yours carry the fight. Each session won adds 3 levels to ROBIN's team
// (Lv 38 in CERULEAN: 38, 41, 44 across the three sessions, never past 45), and
// the PIDGEOTTO is a PIDGEOT from the third.
#define ROBIN_ACE_IN_FILE    38 // ROBIN's PIDGEOTTO in CERULEAN and in the partner file
#define ROBIN_LEVELS_PER_SESSION 3
#define ROBIN_LEVEL_CAP      45
#define ROBIN_EVOLVES_AFTER  2  // sessions won before the PIDGEOTTO evolves

static s32 RobinLevelBonus(void)
{
    s32 bonus = (s32)VarGet(VAR_HOENN_ROBIN_TRAINED) * ROBIN_LEVELS_PER_SESSION;

    if (ROBIN_ACE_IN_FILE + bonus > ROBIN_LEVEL_CAP)
        bonus = ROBIN_LEVEL_CAP - ROBIN_ACE_IN_FILE;
    return bonus;
}

// The hopefuls' ace is ROBIN's ace today (their own gaps kept); 0 = not a hopeful.
s32 HoennRobinSparAce(const struct Trainer *trainer)
{
    if (GetTrainerStructFromId(HOENN_STORY_TRAINER_SPAR_1) != trainer
     && GetTrainerStructFromId(HOENN_STORY_TRAINER_SPAR_2) != trainer)
        return 0;
    return ROBIN_ACE_IN_FILE + RobinLevelBonus();
}

u16 HoennPartnerMonSpecies(u16 partnerId, u16 species)
{
    if ((partnerId == PARTNER_ROBIN_BOY || partnerId == PARTNER_ROBIN_GIRL)
     && species == SPECIES_PIDGEOTTO && VarGet(VAR_HOENN_ROBIN_TRAINED) >= ROBIN_EVOLVES_AFTER)
        return SPECIES_PIDGEOT;
    return species;
}

// A story partner's Pokémon (K17's youngest brother): the progress ace minus
// the gap his party file gives below its strongest (his EEVEE, Lv 50). ROBIN's
// grow with training instead (above).
#define PARTNER_EEVEE_ACE_IN_FILE 50
u8 HoennScalePartnerMonLevel(u16 partnerId, u8 level)
{
    s32 scaled;

    if (partnerId == PARTNER_ROBIN_BOY || partnerId == PARTNER_ROBIN_GIRL)
        return level + RobinLevelBonus();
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

// K8: on SUNDAY the next family waits at FUJI's house, unless one already
// adopted this week. A family that has adopted is at home in CELADON with the
// Pokémon they picked (each home has all three picks as objects; only the
// one they took shows).
static u32 FamilyPick(u32 family)
{
    return (VarGet(VAR_HOENN_FAMILY_PICKS) >> (family * 2)) & 3;
}

static void UpdateFamilies(void)
{
    u32 done = VarGet(VAR_HOENN_STORY_FAMILIES);
    bool32 visiting = FlagGet(FLAG_HOENN_FAMILIES_TOLD) && GetDayOfWeek() == WEEKDAY_SUN
                   && !FlagGet(FLAG_HOENN_WEEKLY_FUJI_FAMILY);
    u32 family, pick;

    for (family = 0; family < HOENN_FAMILIES; family++)
    {
        FlagSetTo(FLAG_HOENN_HIDE_FAMILY_VISIT_1 + family, !(visiting && family == done));
        FlagSetTo(FLAG_HOENN_HIDE_FAMILY_HOME_1 + family, FamilyPick(family) == 0);
        for (pick = 0; pick < HOENN_FAMILY_CHOICES; pick++)
            FlagSetTo(FLAG_HOENN_HIDE_FAMILY_PET_1 + family * HOENN_FAMILY_CHOICES + pick,
                      FamilyPick(family) != pick + 1);
    }
}

// K9: FUJI's MAROWAK is out at night while you're following it: outside his
// door the first night (state 1), then at its mother's stone in the SOUL HOUSE
// until FUJI has told you the rest. It's home by day, and for good if it
// stayed with him.
static void UpdateMarowak(void)
{
    u16 state = VarGet(VAR_HOENN_STORY_MAROWAK);
    bool32 night = IsNight();
    bool32 out = night && state >= HOENN_MAROWAK_ASKED && state < HOENN_MAROWAK_DONE;

    FlagSetTo(FLAG_HOENN_HIDE_MAROWAK_HOME, FlagGet(FLAG_HOENN_MAROWAK_JOINED) || out);
    FlagSetTo(FLAG_HOENN_HIDE_MAROWAK_DOOR, !(out && state == HOENN_MAROWAK_ASKED));
    FlagSetTo(FLAG_HOENN_HIDE_MAROWAK_GRAVE, !(out && state >= HOENN_MAROWAK_FOLLOW));
}

// K12: GORDON camps by VICTORY ROAD once you have 8 KANTO BADGES, until his
// third SATURDAY battle sends him back to the LEAGUE. Once INDIGO's CENTER
// has told you he reached AGATHA, he's back at camp on SATURDAY, packing up,
// for one last battle; then he lives in his daughter's house on ROUTE 2.
static void UpdateGordon(void)
{
    u16 gordon = VarGet(VAR_HOENN_STORY_GORDON);
    bool32 camp = FlagGet(FLAG_BADGE16_GET) && gordon <= HOENN_GORDON_WON_2;

    if (gordon == HOENN_GORDON_HEARD && GetDayOfWeek() == WEEKDAY_SAT)
        camp = TRUE;
    FlagSetTo(FLAG_HOENN_HIDE_GORDON_CAMP, !camp);
    FlagSetTo(FLAG_HOENN_HIDE_GORDON_HOME, gordon < HOENN_GORDON_RETIRED);
}

// K31: the five NUGGET BRIDGE trainers line up again every SATURDAY, morning
// and day (they've gone home by evening, when the CHARMANDER waits on ROUTE 24's
// cape: tools/hoenn/check_screens.py counts them as never on screen together).
// The first map load of a SATURDAY clears their trainer flags, so each week is
// a fresh run.
static const u16 sNuggetFive[] = {
    HOENN_STORY_TRAINER_NUGGET_1, HOENN_STORY_TRAINER_NUGGET_2, HOENN_STORY_TRAINER_NUGGET_3,
    HOENN_STORY_TRAINER_NUGGET_4, HOENN_STORY_TRAINER_NUGGET_5,
};

static void UpdateNuggetBridge(void)
{
    u32 i;
    bool32 saturday = GetDayOfWeek() == WEEKDAY_SAT;

    if (saturday && !FlagGet(FLAG_HOENN_WEEKLY_NUGGET_RESET))
    {
        for (i = 0; i < ARRAY_COUNT(sNuggetFive); i++)
            ClearTrainerFlag(sNuggetFive[i]);
        FlagSet(FLAG_HOENN_WEEKLY_NUGGET_RESET);
    }
    FlagSetTo(FLAG_HOENN_HIDE_NUGGET_FIVE, !saturday || GetTimeOfDay() == TIME_EVENING || IsNight());
}

// K11: ROBIN, the kid from PALLET, is a step ahead of you: PALLET (before it
// starts), ROUTE 1's grass, VIRIDIAN, PEWTER's GYM door, CERULEAN, then back
// on ROUTE 1 with a PIDGEOT once they've called from INDIGO PLATEAU (Brock:
// "see them in the overworld afterwards with a PIDGEOT"; ROUTE 1, not PALLET,
// whose screen has no palette left for the PIDGEOT). They're
// the other gender from the player (VAR_OBJ_GFX_ID_D, only set on their maps:
// secret bases use it too).
//
// Once you've had the RARE CANDY, ROBIN keeps a schedule (Bryan, Dec 12):
// mornings on ROUTE 1 with PIDGEOT; days at OAK's lab on MONDAY, WEDNESDAY
// and FRIDAY, ROUTE 1 the rest of the week; evenings in PALLET on their way
// home (without PIDGEOT, for PALLET's palette); at night, asleep at home.
// Before the RARE CANDY they wait on ROUTE 1 at any hour, so you can find them.
enum
{
    ROBIN_AWAY,
    ROBIN_AT_ROUTE1,
    ROBIN_AT_LAB,
    ROBIN_AT_PALLET,
};

static u8 RobinPlace(u16 robin)
{
    u8 weekday;

    if (robin == HOENN_ROBIN_CALLED)
        return ROBIN_AT_ROUTE1;
    if (robin != HOENN_ROBIN_DONE)
        return ROBIN_AWAY;
    switch (GetTimeOfDay())
    {
    case TIME_MORNING:
        return ROBIN_AT_ROUTE1;
    case TIME_DAY:
        weekday = GetDayOfWeek();
        if (weekday == WEEKDAY_MON || weekday == WEEKDAY_WED || weekday == WEEKDAY_FRI)
            return ROBIN_AT_LAB;
        return ROBIN_AT_ROUTE1;
    case TIME_EVENING:
        return ROBIN_AT_PALLET;
    default:
        return ROBIN_AWAY;
    }
}

static void UpdateRobin(void)
{
    u16 robin = VarGet(VAR_HOENN_STORY_ROBIN);
    u16 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    u8 place = RobinPlace(robin);

    if (map == MAP_PALLET_TOWN_HNS || map == MAP_ROUTE1_HNS || map == MAP_VIRIDIAN_CITY_HNS
     || map == MAP_PEWTER_CITY_HNS || map == MAP_CERULEAN_CITY_HNS || map == MAP_ROUTE22_HNS
     || map == MAP_PALLET_TOWN_LAB_HNS)
        VarSet(VAR_OBJ_GFX_ID_D, gSaveBlock2Ptr->playerGender == MALE ? OBJ_EVENT_GFX_LASS : OBJ_EVENT_GFX_YOUNGSTER);
    FlagSetTo(FLAG_HOENN_HIDE_ROBIN_PALLET, robin != HOENN_ROBIN_NONE && place != ROBIN_AT_PALLET);
    FlagSetTo(FLAG_HOENN_HIDE_ROBIN_LAB, place != ROBIN_AT_LAB);
    FlagSetTo(FLAG_HOENN_HIDE_ROBIN_ROUTE1, robin != HOENN_ROBIN_MET);
    FlagSetTo(FLAG_HOENN_HIDE_ROBIN_VIRIDIAN, robin != HOENN_ROBIN_CAUGHT);
    FlagSetTo(FLAG_HOENN_HIDE_ROBIN_PEWTER, robin != HOENN_ROBIN_VIRIDIAN);
    FlagSetTo(FLAG_HOENN_HIDE_ROBIN_CERULEAN, robin != HOENN_ROBIN_PEWTER);
    FlagSetTo(FLAG_HOENN_HIDE_ROBIN_PIDGEOT, place != ROBIN_AT_ROUTE1);
    // Training by the LEAGUE gate: from CERULEAN until the third session is won.
    FlagSetTo(FLAG_HOENN_HIDE_ROBIN_ROUTE22, robin != HOENN_ROBIN_CERULEAN
                                          || VarGet(VAR_HOENN_ROBIN_TRAINED) >= HOENN_ROBIN_SESSIONS);
}

// The 2.3 stories' POKéGEAR calls: the last link of the event-call chain
// (after Hoenn22LaneBDueCall). K11: ROBIN calls from INDIGO PLATEAU the day
// after your third training session (the last session sets the daily flag),
// once you've left ROUTE 22.
u16 HoennStoriesDueCall(void)
{
    if (VarGet(VAR_HOENN_STORY_ROBIN) == HOENN_ROBIN_CERULEAN && !FlagGet(FLAG_HOENN_DAILY_ROBIN)
     && VarGet(VAR_HOENN_ROBIN_TRAINED) >= HOENN_ROBIN_SESSIONS
     && ((gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum) != MAP_ROUTE22_HNS)
        return HOENN_CALL_ROBIN;
    return HOENN_CALL_NONE;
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

    UpdateFamilies();
    UpdateMarowak();

    // K14: the girl is in DIGLETT'S CAVE once her mother has asked, in
    // VERMILION's POKéMON CENTER after the DUGTRIO, and home once she's phoned.
    FlagSetTo(FLAG_HOENN_HIDE_LOST_CAVE, !FlagGet(FLAG_HOENN_LOST_TOLD) || FlagGet(FLAG_HOENN_LOST_FOUND));
    FlagSetTo(FLAG_HOENN_HIDE_LOST_PC, !FlagGet(FLAG_HOENN_LOST_FOUND) || FlagGet(FLAG_HOENN_LOST_DONE));
    FlagSetTo(FLAG_HOENN_HIDE_LOST_HOME, !FlagGet(FLAG_HOENN_LOST_DONE));

    // K10: the waiting maiden stands on ROUTE 12's pier all night (Brock,
    // Dec 11: "let's do all night") until she's read the sailor's letter.
    FlagSetTo(FLAG_HOENN_HIDE_MAIDEN, !IsNight() || FlagGet(FLAG_HOENN_MAIDEN_DONE));

    UpdateGordon();
    UpdateNuggetBridge();
    UpdateRobin();

    // K2: SILVER waits on ROUTE 22 at night once K1's safe is open, until the
    // letter is settled; then some nights (MON, WED, FRI) he stands outside
    // VIRIDIAN's GYM. HoennNightWeekday: a night counts from its evening.
    FlagSetTo(FLAG_HOENN_HIDE_SILVER_LETTER, !IsNight() || !FlagGet(FLAG_HOENN_SAFE_OPEN) || FlagGet(FLAG_HOENN_LETTER_DONE));
    {
        u32 night = HoennNightWeekday();
        bool32 gymNight = night == WEEKDAY_MON || night == WEEKDAY_WED || night == WEEKDAY_FRI;
        FlagSetTo(FLAG_HOENN_HIDE_SILVER_GYM, !IsNight() || !gymNight || !FlagGet(FLAG_HOENN_LETTER_DONE));
    }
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

// K8: special HoennFamilyAdopt with VAR_0x8004 = the pick (1-3): the waiting
// family takes it home. Records the pick, counts the family and marks the week.
void HoennFamilyAdopt(void)
{
    u32 family = VarGet(VAR_HOENN_STORY_FAMILIES);
    u32 pick = gSpecialVar_0x8004;

    if (family >= HOENN_FAMILIES || pick < 1 || pick > HOENN_FAMILY_CHOICES)
        return;
    VarSet(VAR_HOENN_FAMILY_PICKS, VarGet(VAR_HOENN_FAMILY_PICKS) | (pick << (family * 2)));
    VarSet(VAR_HOENN_STORY_FAMILIES, family + 1);
    FlagSet(FLAG_HOENN_WEEKLY_FUJI_FAMILY);
    UpdateFamilies();
}

// specialvar VAR_RESULT, HoennStoryGiftLevel: the level a story's gift Pokémon
// joins at (K9's MAROWAK): five under the progress ace, at least 30.
u16 HoennStoryGiftLevel(void)
{
    s32 level = (s32)HoennScaledAce(HOENN_LADDER_PROGRESS) - 5;

    if (level < 30)
        level = 30;
    if (level > MAX_LEVEL)
        level = MAX_LEVEL;
    return level;
}

#endif // IS_HNS
