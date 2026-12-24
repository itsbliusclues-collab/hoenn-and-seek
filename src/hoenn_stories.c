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
// Kanto line 4f (the SAFARI): K32 the WARDEN's teeth, K18 the legend of DRATINI.
// Kanto line 4g: K23 the voice from the sea, K33 the ROUTE 3 rockslide.
// Kanto line 4h: K25 JYNX's long way home.
// Kanto line 4i: K6 the hidden students.
// Kanto line 4j: K21 the CYCLING ROAD gang.
// Kanto line 4k: K16 the song of JIGGLYPUFF.
// Kanto line 5 (CINNABAR): K3 BLAINE's lost quiz, K4 bricks for CINNABAR.
// Kanto line 6 (cross-region): K28 the blackout bet, K26 BILL & LANETTE, K27 the
// fan club feud, K29 COZMO in MT. MOON, K30 BRENDAN & MAY in KANTO.
#include "global.h"
#include "battle.h"
#include "battle_setup.h"
#include "data.h"
#include "event_data.h"
#include "hoenn.h"
#include "palette.h"
#include "pokemon.h"
#include "rtc.h"
#include "script.h"
#include "string_util.h"
#include "constants/battle_partner.h"
#include "constants/flags.h"
#include "constants/vars.h"
#include "constants/species.h"
#include "constants/opponents.h"
#include "constants/characters.h"
#include "constants/hoenn_events_2_3.h"
#include "constants/hoenn_phone.h"
#include "constants/event_objects.h"
#include "constants/map_groups.h"
#include "hoenn_time.h"
#include "fieldmap.h"
#include "script_pokemon_util.h"
#include "constants/moves.h"
#include "constants/items.h"
#include "constants/hoenn_events_2_1.h"
#include "constants/hoenn_events.h"
#include "event_object_movement.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "util.h"
#include "constants/rgb.h"
#include "constants/songs.h"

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
#define HOENN_STORY_TRAINER_POACHER       TRAINER_RICKY_5    // K18: the SAFARI cove's poacher
#define HOENN_STORY_TRAINER_NINJA_1       TRAINER_ABIGAIL_2  // K6: JANINE's five students
#define HOENN_STORY_TRAINER_NINJA_2       TRAINER_ABIGAIL_3
#define HOENN_STORY_TRAINER_NINJA_3       TRAINER_ABIGAIL_4
#define HOENN_STORY_TRAINER_NINJA_4       TRAINER_ABIGAIL_5
#define HOENN_STORY_TRAINER_NINJA_5       TRAINER_CAMERON_2
#define HOENN_STORY_TRAINER_CYCLE_LEADER  TRAINER_CAMERON_3  // K21: DUKE
#define HOENN_STORY_TRAINER_DOCK_BOSS     TRAINER_DALTON_2   // K4: HAMISH, the dockers' boss
#define HOENN_STORY_TRAINER_LAB_1         TRAINER_DALTON_3   // K5: the CINNABAR lab's scientists
#define HOENN_STORY_TRAINER_LAB_2         TRAINER_DALTON_4
#define HOENN_STORY_TRAINER_LAB_ADMIN     TRAINER_DALTON_5   // K5: ARIANA
#define HOENN_STORY_TRAINER_CAPE_1        TRAINER_CRISTIN_2  // K30: REID and TESSA at the CERULEAN CAPE
#define HOENN_STORY_TRAINER_CAPE_2        TRAINER_CRISTIN_3
#define HOENN_STORY_TRAINER_TAG_DOJO_1    TRAINER_DYLAN_2    // K30: KOJI and MIKA at SAFFRON's DOJO
#define HOENN_STORY_TRAINER_TAG_DOJO_2    TRAINER_DYLAN_3
#define HOENN_STORY_TRAINER_BURGLAR       TRAINER_CORY_2     // Errands, Kanto B: CERULEAN's night burglar
#define HOENN_STORY_TRAINER_HOTSHOT       TRAINER_CORY_3     // Errands, Johto A: CHERRYGROVE's old hotshot
#define HOENN_STORY_TRAINER_GREEN_ROCKET_1 TRAINER_EDWIN_2   // GREEN part B: the cape ambush
#define HOENN_STORY_TRAINER_GREEN_ROCKET_2 TRAINER_EDWIN_3
// (Errands, Johto A's PERCY, TRAINER_CORY_4, keeps his own low levels: you're coaching him.)
// (K12's granddaughter, TRAINER_CALVIN_4, keeps her own levels: she's just starting out.)
// K11's ROBIN (TRAINER_LOLA_3, LOLA_4, ROSE_4 if you're a girl, TRAINER_RICKY_2..4 if you're a boy;
// UpdateRobin says why there are two sets) keeps low levels too: a beginner's soft battles.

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
    HOENN_STORY_TRAINER_POACHER,         // K18
    HOENN_STORY_TRAINER_NINJA_1,         // K6
    HOENN_STORY_TRAINER_NINJA_2,
    HOENN_STORY_TRAINER_NINJA_3,
    HOENN_STORY_TRAINER_NINJA_4,
    HOENN_STORY_TRAINER_NINJA_5,
    HOENN_STORY_TRAINER_CYCLE_LEADER,    // K21
    HOENN_STORY_TRAINER_DOCK_BOSS,       // K4
    HOENN_STORY_TRAINER_LAB_1,           // K5
    HOENN_STORY_TRAINER_LAB_2,
    HOENN_STORY_TRAINER_LAB_ADMIN,
    HOENN_STORY_TRAINER_CAPE_1,          // K30
    HOENN_STORY_TRAINER_CAPE_2,
    HOENN_STORY_TRAINER_TAG_DOJO_1,
    HOENN_STORY_TRAINER_TAG_DOJO_2,
    HOENN_STORY_TRAINER_BURGLAR,         // Errands, Kanto B
    HOENN_STORY_TRAINER_HOTSHOT,         // Errands, Johto A
    HOENN_STORY_TRAINER_GREEN_ROCKET_1,  // GREEN part B
    HOENN_STORY_TRAINER_GREEN_ROCKET_2,
};

bool32 HoennIsStoryTrainer(const struct Trainer *trainer)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sStoryTrainers); i++)
        if (GetTrainerStructFromId(sStoryTrainers[i]) == trainer)
            return TRUE;
    if (HoennIsWallyStoryTrainer(trainer)) // H18, H20 (src/hoenn_stories_wally.c)
        return TRUE;
    if (HoennIsVisitorTrainer(trainer)) // the Sinnoh visitors (src/hoenn_visitors.c)
        return TRUE;
    if (HoennIsSeaStoryTrainer(trainer)) // H10-H17 (src/hoenn_stories_sea.c)
        return TRUE;
    if (HoennIsTeamsStoryTrainer(trainer)) // AQUA and MAGMA's, H70-H75 (src/hoenn_stories_teams.c)
        return TRUE;
    if (HoennIsH1H9Trainer(trainer)) // GABBY & TY, SCOTT's scouts (src/hoenn_stories_h1_h9.c)
        return TRUE;
    return HoennIsHoennStoryTrainer(trainer); // the Hoenn stories' (src/hoenn_stories_hoenn.c)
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
// K30's BRENDAN and MAY: their ace (Lv 52 in the file) at your progress ace,
// no gap: they're as strong as you. GREEN (plan part 6) and H9's JULES
// scale the same way.
#define PARTNER_EEVEE_ACE_IN_FILE 50
#define PARTNER_BM_ACE_IN_FILE    52
u8 HoennScalePartnerMonLevel(u16 partnerId, u8 level)
{
    s32 scaled;

    if (partnerId == PARTNER_ROBIN_BOY || partnerId == PARTNER_ROBIN_GIRL)
        return level + RobinLevelBonus();
    if (partnerId == PARTNER_BRENDAN_KANTO || partnerId == PARTNER_MAY_KANTO || partnerId == PARTNER_GREEN || partnerId == PARTNER_JULES)
        scaled = (s32)HoennScaledAce(HOENN_LADDER_PROGRESS) - (PARTNER_BM_ACE_IN_FILE - (s32)level);
    else if (partnerId == PARTNER_EEVEE_BROTHER)
        scaled = (s32)HoennScaledAce(HOENN_LADDER_PROGRESS) - 2 - (PARTNER_EEVEE_ACE_IN_FILE - (s32)level);
    else
        return level;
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

// K6: once JANINE has dared you, her five students hide around FUCHSIA and
// ROUTE 15 in disguise. Each one found (beaten) stays gone for the week; the
// first map load of a new week clears the count and their trainer flags, so
// they're all back in hiding.
static const u16 sNinjas[HOENN_NINJA_COUNT] = {
    HOENN_STORY_TRAINER_NINJA_1, HOENN_STORY_TRAINER_NINJA_2, HOENN_STORY_TRAINER_NINJA_3,
    HOENN_STORY_TRAINER_NINJA_4, HOENN_STORY_TRAINER_NINJA_5,
};

static void UpdateNinjas(void)
{
    u32 i;
    bool32 told = FlagGet(FLAG_HOENN_NINJA_TOLD);

    if (told && !FlagGet(FLAG_HOENN_WEEKLY_NINJA_RESET))
    {
        for (i = 0; i < HOENN_NINJA_COUNT; i++)
            ClearTrainerFlag(sNinjas[i]);
        VarSet(VAR_HOENN_STORY_NINJA, 0);
        FlagSet(FLAG_HOENN_WEEKLY_NINJA_RESET);
    }
    for (i = 0; i < HOENN_NINJA_COUNT; i++)
        FlagSetTo(FLAG_HOENN_HIDE_NINJA_1 + i, !told || HasTrainerBeenFought(sNinjas[i]));
}

// K11: ROBIN, the kid from PALLET, is a step ahead of you: PALLET (before it
// starts), ROUTE 1's grass, VIRIDIAN, PEWTER's GYM door, CERULEAN, then back
// on ROUTE 1 with a PIDGEOT once they've called from INDIGO PLATEAU (Brock:
// "see them in the overworld afterwards with a PIDGEOT"; ROUTE 1, not PALLET,
// whose screen has no palette left for the PIDGEOT).
//
// ROBIN looks the same whoever you play as, and everyone says "they" (Aidan,
// Dec 22: one androgynous sprite, OBJ_EVENT_GFX_ROBIN). Two sets of trainers are
// left from when ROBIN was the other gender from you (see sStoryTrainers): they
// differ only in the NIDORINO or NIDORINA, and saves hold their flags.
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
    u8 place = RobinPlace(robin);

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
    if (HoennSeaDueCall() != HOENN_CALL_NONE) // H10-H17 (src/hoenn_stories_sea.c)
        return HoennSeaDueCall();
    if (HoennStoriesH1H9DueCall() != HOENN_CALL_NONE)
        return HoennStoriesH1H9DueCall(); // SCOTT, GABBY & TY (src/hoenn_stories_h1_h9.c)
    return HoennVsSeekerDueCall(); // 2.3: the Vs. Seeker's calls come last (src/hoenn_vs_seeker.c)
}

// K4: the foreman waits on CINNABAR's beach once BLAINE has his quiz book
// back; the WEEZING squatter sits where the MART goes during job 4; the
// boatmen run between VERMILION and CINNABAR's pier once it's built.
static void UpdateBricks(void)
{
    u16 bricks = VarGet(VAR_HOENN_STORY_BRICKS);

    FlagSetTo(FLAG_HOENN_HIDE_FOREMAN, VarGet(VAR_HOENN_STORY_QUIZ) != HOENN_QUIZ_DONE);
    FlagSetTo(FLAG_HOENN_HIDE_SQUATTER, bricks != HOENN_BRICKS_SQUATTER);
    FlagSet(FLAG_HOENN_HIDE_BRICKS_BLAINE); // only shown during the last scene
    FlagSetTo(FLAG_HOENN_HIDE_BOAT_CINNABAR, bricks < HOENN_BRICKS_STONE);
    FlagSetTo(FLAG_HOENN_HIDE_BOAT_VERMILION, bricks < HOENN_BRICKS_STONE);

    // K5: BLAINE waits at the top of the stairs until he lets you down; MEWTWO
    // stands beside KESSLER until its armor breaks (and never once it's caught:
    // a save that caught it before 2.3 reads on the terminal how it got away).
    // KESSLER stays until JENNY takes him; JENNY is only out for the arrest.
    // He stands on BLUE's tile (40,21), where BLUE looks over the burned GYM until
    // you talk to him with 15 BADGES; K5 needs the KANTO title, so BLUE is long gone,
    // but the check keeps the two apart whatever the order (check_stacking.py).
    FlagSetTo(FLAG_HOENN_HIDE_LAB_BLAINE, bricks != HOENN_BRICKS_DONE
                                         || VarGet(VAR_HOENN_STORY_LAB) >= HOENN_LAB_OPEN
                                         || !FlagGet(FLAG_HIDE_CINNABAR_BLUE));
    FlagSetTo(FLAG_HOENN_HIDE_ARMORED_MEWTWO, FlagGet(FLAG_HOENN_ARMOR_BROKEN)
                                             || FlagGet(FLAG_HOENN_CAUGHT_MEWTWO));
    FlagSetTo(FLAG_HOENN_HIDE_LAB_CHIEF, VarGet(VAR_HOENN_STORY_LAB) >= HOENN_LAB_DONE);
    FlagSet(FLAG_HOENN_HIDE_LAB_JENNY);
    FlagSet(FLAG_HOENN_HIDE_LAB_MEWTWO_FREE);

    // A MEWTWO caught before 2.3 (it never wore the armor here) obeys as it did:
    // it counts as trusting you (HoennMewtwoDisobeys, the journal's entry).
    if (FlagGet(FLAG_HOENN_CAUGHT_MEWTWO) && !FlagGet(FLAG_HOENN_ARMOR_BROKEN))
        FlagSet(FLAG_HOENN_MEWTWO_TRUSTS);

    // K34: ERIKA waits in the lot once JENNY's CELADON case is solved, and tends
    // the garden after; the berry trees are there once it's planted. HnS's own
    // ERIKA by the fountain moves to the FIGHTING DOJO then, so there's one ERIKA.
    FlagSetTo(FLAG_HOENN_HIDE_GARDEN_ERIKA, VarGet(VAR_HOENN_JENNY_KANTO) < HOENN_GARDEN_JENNY_DONE);
    FlagSetTo(FLAG_HOENN_HIDE_GARDEN_TREES, VarGet(VAR_HOENN_STORY_GARDEN) != HOENN_GARDEN_DONE);
    if (!FlagGet(FLAG_HOENN_HIDE_GARDEN_ERIKA) && !FlagGet(FLAG_HIDE_FOUNTAIN_ERIKA))
    {
        FlagSet(FLAG_HIDE_FOUNTAIN_ERIKA);
        FlagClear(FLAG_HIDE_DOJO_ERIKA);
    }
    // K7: JANINE waits in KOGA's study with the whole scroll; the KOFFING shows
    // in the one SAFARI area the trail has reached.
    {
        u32 study = VarGet(VAR_HOENN_STORY_STUDY);

        FlagSetTo(FLAG_HOENN_HIDE_STUDY_JANINE, study != HOENN_STUDY_SCROLL);
        FlagSetTo(FLAG_HOENN_HIDE_KOFFING_BEACH, study != HOENN_STUDY_TRAIL);
        FlagSetTo(FLAG_HOENN_KOFFING_SCARE_BEACH, study == HOENN_STUDY_TRAIL); // its smell keeps the EXEGGCUTE off (sprite budget)
        FlagSetTo(FLAG_HOENN_HIDE_KOFFING_MOUNTAIN, study != HOENN_STUDY_BEACH);
        FlagSetTo(FLAG_HOENN_HIDE_KOFFING_CAVE, study != HOENN_STUDY_MOUNTAIN);
        FlagSetTo(FLAG_HOENN_HIDE_KOFFING_LAIR, study != HOENN_STUDY_CAVE);
    }
    // K27: VERMILION's chairman leaves his club for the port while the two
    // chairmen meet there (VAR_HOENN_FEUD is shared with the Hoenn end).
    FlagSetTo(FLAG_HOENN_HIDE_FEUD_PORT, VarGet(VAR_HOENN_FEUD) != HOENN_FEUD_SPEECHLESS);
    FlagSetTo(FLAG_HOENN_HIDE_FEUD_CLUB, VarGet(VAR_HOENN_FEUD) == HOENN_FEUD_SPEECHLESS);
    // K29: COZMO is lost in MT. MOON's cave from the day he leaves FALLARBOR
    // until you lead him out to the CLEFAIRY square, where he waits for the
    // dance; once he's seen it he goes home (FLAG_HOENN_COZMO_HOME).
    {
        bool32 away = FlagGet(FLAG_HOENN_COZMO_TRIP) && !FlagGet(FLAG_HOENN_COZMO_HOME);

        FlagSetTo(FLAG_HOENN_HIDE_COZMO_CAVE, !away || FlagGet(FLAG_HOENN_COZMO_LEADING));
        FlagSetTo(FLAG_HOENN_HIDE_COZMO_SQUARE, !away || !FlagGet(FLAG_HOENN_COZMO_LEADING));
    }
    // K30: BRENDAN and MAY train in KANTO on weekends once BIRCH has given you
    // their numbers (FLAG_HOENN_BM_PHONE), until you've won the tag battle with
    // each (MAY stays until she has given you the DESTINY KNOT). (The plan's "before WALLACE" is dropped so the story can't be missed.)
    {
        u8 weekday = GetDayOfWeek();
        bool32 here = FlagGet(FLAG_HOENN_BM_PHONE) && (weekday == WEEKDAY_SAT || weekday == WEEKDAY_SUN);

        bool32 inKanto = here && (!FlagGet(FLAG_HOENN_TAG_KNOT) || !FlagGet(FLAG_HOENN_TAG_BRENDAN_WON));

        FlagSetTo(FLAG_HOENN_HIDE_TAG_CAPE, !here || FlagGet(FLAG_HOENN_TAG_KNOT));
        FlagSetTo(FLAG_HOENN_HIDE_TAG_DOJO, !here || FlagGet(FLAG_HOENN_TAG_BRENDAN_WON));
        // Back in HOENN after WALLACE, they're away from LITTLEROOT on the
        // weekends they're still training in KANTO, so they're never in two
        // places. LITTLEROOT's objects (parts 16a/16d): outside once MAY has
        // called, until you beat them; at home after that.
        if (FlagGet(FLAG_HOENN_BM_BACK_CALLED))
        {
            FlagSetTo(FLAG_HOENN_HIDE_BM_OUTSIDE, inKanto || FlagGet(FLAG_HOENN_BEAT_BM));
            FlagSetTo(FLAG_HOENN_HIDE_BM_HOME, inKanto || !FlagGet(FLAG_HOENN_BEAT_BM));
        }
    }
    // HnS's own BLAINE (on the island after the 16th badge until you talk to him)
    // moves to the FIGHTING DOJO once he's at the stairs, so there's one BLAINE.
    if (!FlagGet(FLAG_HOENN_HIDE_LAB_BLAINE) && !FlagGet(FLAG_HIDE_CINNABAR_BLAINE))
    {
        FlagSet(FLAG_HIDE_CINNABAR_BLAINE);
        FlagClear(FLAG_HIDE_DOJO_BLAINE);
    }
}

void HoennUpdateStories(void)
{
    u16 eevee = VarGet(VAR_HOENN_STORY_EEVEE);
    bool32 hypnoOut = IsNight() && !FlagGet(FLAG_HOENN_HYPNO_DONE);

    HoennUpdateStoriesHoenn(); // the Hoenn stories (src/hoenn_stories_hoenn.c)
    HoennUpdateStoriesSea();   // ... and the sea's, H10-H17 (src/hoenn_stories_sea.c)
    HoennUpdateStoriesTeams(); // AQUA and MAGMA's, H70-H75 (src/hoenn_stories_teams.c)
    HoennUpdateStoriesH1H9();  // the bigger ones, H1-H9 (src/hoenn_stories_h1_h9.c)
    HoennUpdateErrands();      // errands' own people (src/hoenn_errands.c)
    HoennUpdateGreen();        // GREEN, one step ahead (src/hoenn_green.c)
    HoennUpdateVisitors();     // the Sinnoh visitors (src/hoenn_visitors.c)
    HoennUpdateOrbs();         // H69, the stolen ORBS (src/hoenn_stories_orbs.c)
    HoennUpdateSky();          // RAYQUAZA's story, after it (src/hoenn_stories_sky.c)
    HoennUpdateTemple();       // H76, the MANAPHY temple (src/hoenn_stories_temple.c)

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
    UpdateNinjas();
    UpdateBricks();

    // K21: the CYCLING ROAD gang hangs around both gates on weekends.
    FlagSetTo(FLAG_HOENN_HIDE_CYCLE_GANG, GetDayOfWeek() != WEEKDAY_SAT && GetDayOfWeek() != WEEKDAY_SUN);

    // K16: JIGGLYPUFF visits one town a day, by day of the week (SUNDAY VIRIDIAN,
    // MONDAY PEWTER ... SATURDAY FUCHSIA; the flags are in that order), and
    // sings there by day (near the POKéMON CENTER where the screen has room). Once it has sung you to sleep it
    // moves on for the day; once it's joined you, it's done.
    {
        u32 i, today = GetDayOfWeek();
        bool32 away = IsNight() || FlagGet(FLAG_HOENN_DAILY_PUFF_SANG) || FlagGet(FLAG_HOENN_PUFF_DONE);

        for (i = 0; i < 7; i++)
            FlagSetTo(FLAG_HOENN_HIDE_PUFF_VIRIDIAN + i, away || i != today);
    }

    // K2: SILVER waits on ROUTE 22 at night once K1's safe is open, until the
    // letter is settled; then some nights (MON, WED, FRI) he stands outside
    // VIRIDIAN's GYM. HoennNightWeekday: a night counts from its evening.
    FlagSetTo(FLAG_HOENN_HIDE_SILVER_LETTER, !IsNight() || !FlagGet(FLAG_HOENN_SAFE_OPEN) || FlagGet(FLAG_HOENN_LETTER_DONE));
    {
        u32 night = HoennNightWeekday();
        bool32 gymNight = night == WEEKDAY_MON || night == WEEKDAY_WED || night == WEEKDAY_FRI;
        FlagSetTo(FLAG_HOENN_HIDE_SILVER_GYM, !IsNight() || !gymNight || !FlagGet(FLAG_HOENN_LETTER_DONE));
    }

    // K18: the poacher stands at the SAFARI BEACH's cove only during the
    // stake-out; the DRATINI and DRAGONAIR surface there at night afterwards
    // (the scene itself adds them with addobject).
    FlagSetTo(FLAG_HOENN_HIDE_DRATINI_POACHER, VarGet(VAR_HOENN_STORY_DRATINI) != HOENN_DRATINI_STAKEOUT);
    FlagSetTo(FLAG_HOENN_HIDE_DRATINI_FAMILY, !IsNight() || VarGet(VAR_HOENN_STORY_DRATINI) != HOENN_DRATINI_DONE);

    // K23: once it has surfaced, the DRAGONITE comes back off ROUTE 25's cape at night.
    FlagSetTo(FLAG_HOENN_HIDE_SEA_DRAGONITE, !IsNight() || VarGet(VAR_HOENN_STORY_DRAGONITE) < HOENN_DRAGONITE_SURFACED);

    // K33: after PEWTER's GYM, a rockslide blocks ROUTE 3's road north (the
    // two-tile gap to MT. MOON and ROUTE 4) until you help BROCK's brothers
    // clear it. ROUTE 4 is still reachable from CERULEAN's side meanwhile.
    FlagSetTo(FLAG_HOENN_HIDE_ROCKSLIDE, !FlagGet(FLAG_DEFEATED_PEWTER_GYM) || FlagGet(FLAG_HOENN_ROCKSLIDE_DONE));

    // K25: a JYNX is stranded in SEAFOAM on the SEAFOAM waters' fog day (the
    // weather cycle of ROUTES 19 and 20; the game has no months, so this stands
    // in for HGSS's "December"). While she follows you, a VERMILION sailor
    // waits at FUCHSIA's south end to take her north.
    FlagSetTo(FLAG_HOENN_HIDE_JYNX_SEAFOAM, !HoennIsSpecialWeatherDay(MAP_GROUP(MAP_ROUTE20_HNS), MAP_NUM(MAP_ROUTE20_HNS))
                                            || FlagGet(FLAG_HOENN_JYNX_FOLLOWING) || FlagGet(FLAG_HOENN_JYNX_DONE));
    FlagSetTo(FLAG_HOENN_HIDE_JYNX_SAILOR, !FlagGet(FLAG_HOENN_JYNX_FOLLOWING));
}

// K25: the JYNX walks behind you in place of your lead's follower Pokémon
// (HoennFollowerOverride, src/hoenn_lane_b.c), until the sailor takes her.
extern const u8 HoennSeek_EventScript_JynxFollower[];

// H63: STEVEN's ARON walks behind you the same way, until its family takes it.
extern const u8 HoennSeek_EventScript_AronFollower[];

bool32 HoennStoriesFollowerOverride(u32 *species, bool32 *shiny, bool32 *female)
{
    if (HoennWallyFollowerOverride(species, shiny, female)) // H18 WALLY, H22 the LUNATONE
        return TRUE;
    if (FlagGet(FLAG_HOENN_ARON_FOLLOWING))
    {
        *species = SPECIES_ARON;
        *shiny = FALSE;
        *female = FALSE;
        return TRUE;
    }
    if (!FlagGet(FLAG_HOENN_JYNX_FOLLOWING))
        return FALSE;
    *species = SPECIES_JYNX;
    *shiny = FALSE;
    *female = FALSE; // JYNX is all female; its sprite has no female variant
    return TRUE;
}

// Talking to her while she follows.
const u8 *HoennStoriesFollowerScript(void)
{
    if (HoennWallyFollowerScript() != NULL)
        return HoennWallyFollowerScript();
    if (FlagGet(FLAG_HOENN_ARON_FOLLOWING))
        return HoennSeek_EventScript_AronFollower;
    return FlagGet(FLAG_HOENN_JYNX_FOLLOWING) ? HoennSeek_EventScript_JynxFollower : NULL;
}

// specialvar: TRUE at night (K18's WARDEN only goes to the cove after dark).
u16 HoennStoryIsNight(void)
{
    return IsNight();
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

// ---- K21: the CYCLING ROAD time trial --------------------------------------
// The clock is the play time (it runs in battles too, so the road's own bikers
// cost time: the gang says so). The start is stored as seconds mod 32768 plus
// the frame, so a run is timed right across any hour; times are in tenths.
#define CYCLE_SECONDS_WRAP 32768

static u32 CyclePlaySeconds(void)
{
    return ((u32)gSaveBlock2Ptr->playTimeHours * 3600 + gSaveBlock2Ptr->playTimeMinutes * 60
            + gSaveBlock2Ptr->playTimeSeconds) % CYCLE_SECONDS_WRAP;
}

// Which CYCLING ROAD gate you're in (the two gates share their trigger script).
u16 HoennCyclingGate(void)
{
    if (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_GATE_CELADON_CITY_ROUTE16_HNS)
     && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_GATE_CELADON_CITY_ROUTE16_HNS))
        return HOENN_CYCLE_GATE_START;
    if (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_GATE_FUCHSIA_CITY_ROUTE18_HNS)
     && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_GATE_FUCHSIA_CITY_ROUTE18_HNS))
        return HOENN_CYCLE_GATE_FINISH;
    return HOENN_CYCLE_GATE_NONE;
}

// The target, in tenths: a minute until the leader is beaten, then the weekly
// board's time (45, 50, 55 or 60 seconds, by the week).
static u16 CycleTarget(void)
{
    static const u16 sWeekly[] = {450, 550, 500, 600};

    if (!FlagGet(FLAG_HOENN_CYCLE_DONE))
        return HOENN_CYCLE_FIRST_TARGET;
    return sWeekly[VarGet(VAR_HOENN_WEEK_SEEN) % ARRAY_COUNT(sWeekly)];
}

static void BufferTenths(u8 *dest, u16 tenths)
{
    u8 *end = ConvertIntToDecimalStringN(dest, tenths / 10, STR_CONV_MODE_LEFT_ALIGN, 4);
    *end++ = CHAR_PERIOD;
    ConvertIntToDecimalStringN(end, tenths % 10, STR_CONV_MODE_LEFT_ALIGN, 1);
}

void HoennCyclingStart(void)
{
    VarSet(VAR_HOENN_CYCLE_START, CyclePlaySeconds());
    VarSet(VAR_HOENN_CYCLE_START_VB, gSaveBlock2Ptr->playTimeVBlanks);
}

// Puts the target in STR_VAR_1 (for the gang's challenge line).
void HoennCyclingBufferTarget(void)
{
    BufferTenths(gStringVar1, CycleTarget());
}

// Stops the clock: STR_VAR_1 = your time, STR_VAR_2 = the target, STR_VAR_3 =
// your best. Returns TRUE if you beat the target.
u16 HoennCyclingFinish(void)
{
    s32 frames = (s32)((CyclePlaySeconds() + CYCLE_SECONDS_WRAP - VarGet(VAR_HOENN_CYCLE_START)) % CYCLE_SECONDS_WRAP) * 60
               + (s32)gSaveBlock2Ptr->playTimeVBlanks - (s32)VarGet(VAR_HOENN_CYCLE_START_VB);
    u32 tenths = frames < 0 ? 0 : (u32)frames / 6;
    u16 target = CycleTarget();

    if (tenths > 9999)
        tenths = 9999;
    if (VarGet(VAR_HOENN_CYCLE_BEST) == 0 || tenths < VarGet(VAR_HOENN_CYCLE_BEST))
        VarSet(VAR_HOENN_CYCLE_BEST, tenths);
    BufferTenths(gStringVar1, tenths);
    BufferTenths(gStringVar2, target);
    BufferTenths(gStringVar3, VarGet(VAR_HOENN_CYCLE_BEST));
    return tenths <= target;
}


// ---- K4: CINNABAR's rebuild stages -----------------------------------------

// Each stage is a list of blocks to swap (tools/hoenn/gen_cinnabar_stages.py,
// from tiles HnS already has); the stages add up as the foreman's jobs get done.
struct HoennStageBlock
{
    u8 x, y;
    u16 block; // metatile, collision and elevation, as in a map.bin
};

struct HoennStage
{
    const struct HoennStageBlock *blocks;
    u16 count;
};

#include "data/hoenn_cinnabar_stages.h"

// CINNABAR's ON_LOAD: 1 the crew's camp (the beach cleared), 2 the pier, 3 the
// house, 4 the MART.
void HoennCinnabarStages(void)
{
    u32 bricks = VarGet(VAR_HOENN_STORY_BRICKS);
    u32 stages, i, j;

    if (bricks >= HOENN_BRICKS_DONE)
        stages = 4;
    else if (bricks >= HOENN_BRICKS_SQUATTER)
        stages = 3;
    else if (bricks >= HOENN_BRICKS_STONE)
        stages = 2;
    else if (bricks >= HOENN_BRICKS_TIMBER)
        stages = 1;
    else
        stages = 0;
    for (i = 0; i < stages; i++)
        for (j = 0; j < sCinnabarStages[i].count; j++)
            MapGridSetMetatileEntryAt(sCinnabarStages[i].blocks[j].x + MAP_OFFSET,
                                      sCinnabarStages[i].blocks[j].y + MAP_OFFSET,
                                      sCinnabarStages[i].blocks[j].block);
}

// ---------------------------------------------------------------------------
// K5: special HoennSetupArmoredMewtwo. The lab's MEWTWO at the ladder level
// (never under HOENN_ARMORED_MEWTWO_MIN_LEVEL), with its own moves. Follow it
// with BattleSetup_StartLegendaryBattle. It can't be caught and teleports away
// when knocked out (battle_script_commands.c, SPECIES_MEWTWO_ARMORED).
void HoennSetupArmoredMewtwo(void)
{
    static const u16 sMoves[MAX_MON_MOVES] = {MOVE_PSYSTRIKE, MOVE_AURA_SPHERE, MOVE_IRON_DEFENSE, MOVE_RECOVER};
    u32 i, level = HoennScaledAce(HOENN_LADDER_TOP_90);

    if (level < HOENN_ARMORED_MEWTWO_MIN_LEVEL)
        level = HOENN_ARMORED_MEWTWO_MIN_LEVEL;
    CreateScriptedWildMon(SPECIES_MEWTWO_ARMORED, level, ITEM_NONE);
    for (i = 0; i < MAX_MON_MOVES; i++)
        SetMonMoveSlot(&gEnemyParty[0], sMoves[i], i);
}

// ---------------------------------------------------------------------------
// K34: ERIKA's garden.

static u32 CountFlags(u32 first, u32 count)
{
    u32 i, n = 0;

    for (i = 0; i < count; i++)
        n += FlagGet(first + i);
    return n;
}

// specialvar VAR_RESULT, HoennGardenSign: VAR_0x8004 = the signer (0-9). While ERIKA
// collects names, a new signer signs: returns the names so far (1-10). Otherwise 0
// (not collecting, or already signed), and the NPC says their usual line.
u16 HoennGardenSign(void)
{
    u32 who = gSpecialVar_0x8004;

    if (VarGet(VAR_HOENN_STORY_GARDEN) != HOENN_GARDEN_ASKED || who >= HOENN_GARDEN_SIGNS
     || FlagGet(FLAG_HOENN_GARDEN_SIGN_1 + who))
        return 0;
    FlagSet(FLAG_HOENN_GARDEN_SIGN_1 + who);
    return CountFlags(FLAG_HOENN_GARDEN_SIGN_1, HOENN_GARDEN_SIGNS);
}

// specialvar VAR_RESULT, HoennGardenSeed: VAR_0x8004 = the giver (HOENN_GARDEN_SEED_*).
// TRUE if they hand over their seed now (ERIKA is collecting, not given yet).
bool16 HoennGardenSeed(void)
{
    u32 who = gSpecialVar_0x8004;

    if (VarGet(VAR_HOENN_STORY_GARDEN) != HOENN_GARDEN_ASKED || who >= HOENN_GARDEN_SEEDS
     || FlagGet(FLAG_HOENN_GARDEN_SEED_1 + who))
        return FALSE;
    FlagSet(FLAG_HOENN_GARDEN_SEED_1 + who);
    return TRUE;
}

// specialvar VAR_RESULT, HoennGardenCounts: names in VAR_RESULT, seeds in VAR_0x8005;
// both buffered in STR_VAR_1 / STR_VAR_2.
u16 HoennGardenCounts(void)
{
    u32 names = CountFlags(FLAG_HOENN_GARDEN_SIGN_1, HOENN_GARDEN_SIGNS);
    u32 seeds = CountFlags(FLAG_HOENN_GARDEN_SEED_1, HOENN_GARDEN_SEEDS);

    gSpecialVar_0x8005 = seeds;
    ConvertIntToDecimalStringN(gStringVar1, names, STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar2, seeds, STR_CONV_MODE_LEFT_ALIGN, 1);
    return names;
}

// special HoennCeladonGarden (CELADON's ON_LOAD): once planted, the lot's two outer
// rows get soil under the 4 berry trees and flowers elsewhere, kept off the big
// tree's tiles and the grass right above and below it (Brock, Dec 12).
#define GARDEN_SOIL   0x042E // the soil under CELADON's own berry tree (55,30), collision on
#define GARDEN_FLOWER (0x004 | (3 << MAPGRID_ELEVATION_SHIFT))
static const struct { u8 x, y; } sGardenSoil[] = {{54, 23}, {56, 23}, {56, 26}, {54, 28}};
void HoennCeladonGarden(void)
{
    u32 x, y, i;

    if (VarGet(VAR_HOENN_STORY_GARDEN) != HOENN_GARDEN_DONE)
        return;
    for (y = 22; y <= 29; y++)
    {
        for (x = 54; x <= 56; x += 2)
        {
            if (x == 54 && y >= 24 && y <= 27) // the tree (53-54, 25-26) and a grass row each side
                continue;
            MapGridSetMetatileEntryAt(x + MAP_OFFSET, y + MAP_OFFSET, GARDEN_FLOWER);
        }
    }
    for (i = 0; i < ARRAY_COUNT(sGardenSoil); i++)
        MapGridSetMetatileEntryAt(sGardenSoil[i].x + MAP_OFFSET, sGardenSoil[i].y + MAP_OFFSET, GARDEN_SOIL);
}

// ---------------------------------------------------------------------------
// K5's follow-up (Bryan, Dec 12): the MEWTWO you catch in CERULEAN CAVE doesn't
// trust you yet. Until MR. FUJI has met it and it has chosen you on CINNABAR
// (FLAG_HOENN_MEWTWO_TRUSTS), it ignores orders far more than the badge rule
// would (battle_util.c asks HoennMewtwoDisobeys), and after every battle it took
// part in, even one it didn't finish, you say what to do about it (a script from
// the overworld frame). Only your own MEWTWO counts: a traded one, a partner's
// or one at the BATTLE FRONTIER doesn't. A MEWTWO caught before 2.3 never wore
// the armor and trusts you already (HoennUpdateStories).

extern const u8 HoennSeek_EventScript_MewtwoWontListen[];

static EWRAM_DATA bool8 sMewtwoFought = FALSE;

static bool32 MewtwoQuestOpen(void)
{
    return FlagGet(FLAG_HOENN_CAUGHT_MEWTWO)
        && FlagGet(FLAG_HOENN_ARMOR_BROKEN)
        && !FlagGet(FLAG_HOENN_MEWTWO_TRUSTS);
}

static bool32 IsOwnMewtwo(struct Pokemon *mon)
{
    u8 otName[PLAYER_NAME_LENGTH + 1];

    if (GetMonData(mon, MON_DATA_SPECIES_OR_EGG) != SPECIES_MEWTWO)
        return FALSE;
    GetMonData(mon, MON_DATA_OT_NAME, otName);
    return !IsOtherTrainer(GetMonData(mon, MON_DATA_OT_ID), otName);
}

bool32 HoennMewtwoDisobeys(u32 battler)
{
    if (!MewtwoQuestOpen())
        return FALSE;
    if (gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_FRONTIER | BATTLE_TYPE_RECORDED))
        return FALSE;
    if (GetBattlerSide(battler) != B_SIDE_PLAYER)
        return FALSE;
    if (gBattleTypeFlags & BATTLE_TYPE_INGAME_PARTNER && GetBattlerPosition(battler) == B_POSITION_PLAYER_RIGHT)
        return FALSE;
    return IsOwnMewtwo(&gPlayerParty[gBattlerPartyIndexes[battler]]);
}

// Every battle frame (BattleMainCB2): was your MEWTWO out at any point?
void HoennMewtwoNoteBattle(void)
{
    u32 battler;

    if (sMewtwoFought || !MewtwoQuestOpen())
        return;
    for (battler = 0; battler < gBattlersCount; battler++)
    {
        if (HoennMewtwoDisobeys(battler))
        {
            sMewtwoFought = TRUE;
            return;
        }
    }
}

// Every overworld frame: once the battle's own scripts are done, say it.
void HoennMewtwoAfterBattleUpdate(void)
{
    if (!sMewtwoFought)
        return;
    if (ScriptContext_IsEnabled() || ArePlayerFieldControlsLocked() || gPaletteFade.active)
        return;
    sMewtwoFought = FALSE;
    if (!MewtwoQuestOpen())
        return;
    ScriptContext_SetupScript(HoennSeek_EventScript_MewtwoWontListen);
}

// specialvar VAR_RESULT, HoennMewtwoInParty: your own MEWTWO is in the party
// (FUJI and CINNABAR's scene need it with you, not in a box).
bool16 HoennMewtwoInParty(void)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
        if (IsOwnMewtwo(&gPlayerParty[i]))
            return TRUE;
    return FALSE;
}

// special HoennFlashObjectWhite (K5, Bryan Dec 12): the object with local ID
// VAR_0x8004 on this map flashes white VAR_0x8005 times (a crack sound each),
// then stays white; the script waits (waitstate) and swaps it for another
// object, whose own palette loads normally. The armored MEWTWO uses it when its
// armor falls off. Only the object's own palette slot is blended.
#define FLASH_FRAMES 16 // one flash: 8 frames up to white, 8 back

static void Task_FlashObjectWhite(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u8 objectId;
    u16 palOffset;
    u32 t, coeff;

    // data[0] local ID, data[1] flashes left, data[2] frame in the flash
    if (TryGetObjectEventIdByLocalIdAndMap(data[0], gSaveBlock1Ptr->location.mapNum,
                                           gSaveBlock1Ptr->location.mapGroup, &objectId))
    {
        DestroyTask(taskId);
        ScriptContext_Enable();
        return;
    }
    if (gPaletteFade.active) // e.g. the screen still fading in after a battle
        return;
    palOffset = OBJ_PLTT_ID(gSprites[gObjectEvents[objectId].spriteId].oam.paletteNum);

    t = data[2];
    if (t == 0 && data[1] > 0)
        PlaySE(SE_ICE_CRACK);
    if (data[1] == 0)
    {
        // the last flash: up to white and hold there
        coeff = (t >= 8) ? 16 : t * 2;
        BlendPalette(palOffset, 16, coeff, RGB_WHITE);
        if (++data[2] > 20)
        {
            DestroyTask(taskId);
            ScriptContext_Enable();
        }
        return;
    }
    if (t < 8)
        coeff = t * 2;
    else if (t < FLASH_FRAMES)
        coeff = (FLASH_FRAMES - t) * 2;
    else
        coeff = 0; // the pause between flashes
    BlendPalette(palOffset, 16, coeff, RGB_WHITE);
    if (++data[2] >= FLASH_FRAMES + 6) // a short pause between flashes
    {
        data[2] = 0;
        data[1]--;
    }
}

void HoennFlashObjectWhite(void)
{
    u8 taskId = CreateTask(Task_FlashObjectWhite, 80);

    gTasks[taskId].data[0] = gSpecialVar_0x8004;
    gTasks[taskId].data[1] = gSpecialVar_0x8005;
    gTasks[taskId].data[2] = 0;
}

// ---- K7: KOGA's study ----------------------------------------------------
// Two sliding pieces of furniture, drawn one tile at a time so the move reads
// as a slide (Brock, Dec 12: "if you can make the transition good"): the
// script calls special HoennKogaSlide with VAR_0x8004 = which piece and
// VAR_0x8005 = 1, 2, ... with a sound, a DrawWholeMapView and a short delay
// between steps. Each step moves the piece one column left and shows one more
// column of what was behind it. The maps' ON_LOAD (special HoennKogaStudyOnLoad)
// draws the last step once the piece has moved. Raw block values (metatile,
// collision, elevation), from FuchsiaCity_House1_hns and PalletTown_RedsHouse_2F_hns.
struct KogaSlide
{
    const u16 *piece;  // w x h: the furniture
    const u16 *behind; // w x behindRows: what it uncovers, same columns
    u8 x, y, w, h, behindRows, steps;
};
// 1F: the cabinet and lamp (8-10, 0-2) slide over the window to (5-7, 0-2) and
// uncover a staircase (rows 2-3) with its mat at (10,2) (the stair warp).
static const u16 sKogaCabinet[] = {
    0x4a8, 0x746, 0x747,
    0x4b3, 0x4b4, 0x4b5,
    0x30bb, 0x30bc, 0x30bd,
};
static const u16 sKogaStairs[] = {
    0x4a8, 0x4a8, 0x4a8,
    0x4b0, 0x4b0, 0x4b0,
    0x4da, 0x4db, 0x30dc,
    0x4e2, 0x4e3, 0x30e4,
};
// 2F: the false wall (a bookshelf at 5-6, 0-2) slides to (3-4, 0-2) and uncovers
// an open window: the KOFFING's way out over the roofs.
static const u16 sKogaShelf[] = {
    0x30dd, 0x30de,
    0x433, 0x434,
    0x30ed, 0x30ee,
};
static const u16 sKogaWindow[] = {
    0x4b8, 0x4d7,
    0x4c0, 0x4d9,
    0x30b1, 0x30b1,
};
static const struct KogaSlide sKogaSlides[] = {
    {sKogaCabinet, sKogaStairs, 8, 0, 3, 3, 4, 3},
    {sKogaShelf, sKogaWindow, 5, 0, 2, 3, 3, 2},
};

static void DrawKogaSlide(const struct KogaSlide *s, u32 step)
{
    u32 i, y;

    for (y = 0; y < s->behindRows; y++)
        for (i = s->w - step; i < s->w; i++)
            MapGridSetMetatileEntryAt(s->x + i + MAP_OFFSET, s->y + y + MAP_OFFSET, s->behind[y * s->w + i]);
    for (y = 0; y < s->h; y++)
        for (i = 0; i < s->w; i++)
            MapGridSetMetatileEntryAt(s->x - step + i + MAP_OFFSET, s->y + y + MAP_OFFSET, s->piece[y * s->w + i]);
}

void HoennKogaSlide(void)
{
    const struct KogaSlide *s = &sKogaSlides[gSpecialVar_0x8004 ? 1 : 0];

    DrawKogaSlide(s, min(gSpecialVar_0x8005, s->steps));
}

static bool32 InMap(u16 map)
{
    return gSaveBlock1Ptr->location.mapGroup == (map >> 8) && gSaveBlock1Ptr->location.mapNum == (map & 0xFF);
}

void HoennKogaStudyOnLoad(void)
{
    if (InMap(MAP_FUCHSIA_CITY_HOUSE1_HNS) && VarGet(VAR_HOENN_STORY_STUDY) >= HOENN_STUDY_OPEN)
        DrawKogaSlide(&sKogaSlides[0], sKogaSlides[0].steps);
    else if (InMap(MAP_FUCHSIA_CITY_HOUSE1_2F_HOENN) && FlagGet(FLAG_HOENN_STUDY_WALL_OPEN))
        DrawKogaSlide(&sKogaSlides[1], sKogaSlides[1].steps);
}

// SafariZoneTakeStep (src/safari_zone.c): the KOFFING trail doesn't cost SAFARI
// steps (the plan's default) in the area where the KOFFING is out.
bool32 HoennKogaTrailPausesSafari(void)
{
    switch (VarGet(VAR_HOENN_STORY_STUDY))
    {
    case HOENN_STUDY_TRAIL:
        return InMap(MAP_FUCHSIA_CITY_SAFARI_ZONE_BEACH_HNS);
    case HOENN_STUDY_BEACH:
        return InMap(MAP_FUCHSIA_CITY_SAFARI_ZONE_MOUNTAIN_HNS);
    case HOENN_STUDY_MOUNTAIN:
    case HOENN_STUDY_CAVE:
        return InMap(MAP_FUCHSIA_CITY_SAFARI_ZONE_CAVE_HNS);
    }
    return FALSE;
}

// specialvar VAR_RESULT, HoennKogaPieces: scroll pieces found so far (STR_VAR_1 too).
u16 HoennKogaPieces(void)
{
    u32 state = VarGet(VAR_HOENN_STORY_STUDY), pieces = 0;

    if (state > HOENN_STUDY_TRAIL)
        pieces = min(state, HOENN_STUDY_SCROLL) - HOENN_STUDY_TRAIL;
    ConvertIntToDecimalStringN(gStringVar1, pieces, STR_CONV_MODE_LEFT_ALIGN, 1);
    return pieces;
}
