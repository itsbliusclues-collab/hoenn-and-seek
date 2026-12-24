// Hoenn & Seek 2.3: Hoenn stories H1-H9 (Dec 23, 2026), the first of the bigger
// ones Brock pitched (hoenn-docs/2.3-stories/hoenn.md):
//
//   H1-H3  GABBY & TY film a sight you've found, then interview you
//   H4     the PRETTY PETAL's six seeds
//   H5     three days in the BERRY MASTER's garden
//   H6     the newlyweds' treehouse in FORTREE
//   H7     the FOSSIL MANIAC's lost skeleton
//   H8     the OCEANIC MUSEUM's lost exhibit
//   H9     SCOTT's five scouts
//
// HoennUpdateStoriesH1H9() runs on every map load (from HoennUpdateStories,
// before objects spawn) and sets the hide flags, so everybody is where their
// story says. The rest is what the scenes in
// data/scripts/hoenn_stories_h1_h9.inc can't do well: counting bits, menus and
// changing the party for SCOTT's tests.
//
// There was no room for new save fields, so everything countable shares two
// vars: VAR_HOENN_SCOOP (H1-H3) and VAR_HOENN_GROWERS (H4, H5, H7, H9). Their
// layout is in constants/hoenn_events_2_3.h.
#include "global.h"
#include "battle.h"
#include "battle_setup.h"
#include "berry.h"
#include "data.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "event_scripts.h"
#include "hoenn.h"
#include "hoenn_time.h"
#include "item.h"
#include "list_menu.h"
#include "load_save.h"
#include "malloc.h"
#include "overworld.h"
#include "pokemon.h"
#include "random.h"
#include "rtc.h"
#include "script_menu.h"
#include "script_pokemon_util.h"
#include "string_util.h"
#include "constants/battle_setup.h"
#include "constants/berry.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/hoenn_events.h"
#include "constants/hoenn_events_2_3.h"
#include "constants/hoenn_phone.h"
#include "constants/items.h"
#include "constants/map_groups.h"
#include "constants/opponents.h"
#include "constants/vars.h"

#if IS_HNS

#define MAP_HERE ((gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum)

static void FlagSetTo(u16 flag, bool32 set)
{
    if (set)
        FlagSet(flag);
    else
        FlagClear(flag);
}

// `width` bits of a var, starting at bit `shift`.
static u32 VarBits(u16 var, u32 shift, u32 width)
{
    return (VarGet(var) >> shift) & ((1 << width) - 1);
}

static void SetVarBits(u16 var, u32 shift, u32 width, u32 value)
{
    u32 mask = ((1 << width) - 1) << shift;

    VarSet(var, (VarGet(var) & ~mask) | ((value << shift) & mask));
}

static u32 CountBits(u32 bits)
{
    u32 n = 0;

    for (; bits != 0; bits &= bits - 1)
        n++;
    return n;
}

// ---- H1-H3: GABBY & TY ------------------------------------------------------
//
// After the first battle you win against them, GABBY asks for a sight of one
// kind (a theme) once a week. You pick from the ones you've really found, they
// run ahead, and they're at the spot whenever the sight would be there. Talking
// to them there films it; HOENN's TVs show it for the rest of the week.
// The two roadside pairs stay hidden meanwhile (HoennSeek_EventScript_ScoopRoads).
//
// ABSOL and the desert song aren't leads: both have quests of their own that a
// film crew would walk into.

struct ScoopLead
{
    const u8 *name; // in the menu, 14 characters at most
    u16 found;      // the flag that says you've seen it
    u16 map;
    bool8 (*isOn)(void); // when it can be filmed; NULL: any time
};

static bool8 IsMorning(void)
{
    return GetTimeOfDay() == TIME_MORNING;
}

static bool8 IsNight(void)
{
    return GetTimeOfDay() == TIME_NIGHT;
}

static bool8 IsChorusMorning(void)
{
    return IsMorning() && GetDayOfWeek() == HOENN_SATURDAY;
}

static bool8 IsLanternNight(void)
{
    return IsNight() && HoennNightWeekday() == HOENN_MONDAY;
}

static const struct ScoopLead sScoopLeads[HOENN_SCOOP_LEAD_COUNT] =
{
    [HOENN_SCOOP_CHORUS]   = {COMPOUND_STRING("ALTARIA CHORUS"), FLAG_HOENN_CHORUS_WATCHED,        MAP_METEOR_FALLS_CLIFFTOP_HOENN, IsChorusMorning},
    [HOENN_SCOOP_CHIMES]   = {COMPOUND_STRING("NIGHT CHIMES"),   FLAG_HOENN_CHIMECHO_MET,          MAP_MT_PYRE_SUMMIT,              IsNight},
    [HOENN_SCOOP_LANTERNS] = {COMPOUND_STRING("LANTERN NIGHT"),  FLAG_HOENN_FESTIVAL_SEEN_LANTERNS, MAP_MT_PYRE_SUMMIT,             IsLanternNight},
    [HOENN_SCOOP_WAILORD]  = {COMPOUND_STRING("WAILORD LAGOON"), FLAG_HOENN_WAILORD_MOVED,         MAP_ROUTE131_ATOLL_HOENN,        NULL},
    [HOENN_SCOOP_SKELETON] = {COMPOUND_STRING("OLD SKELETON"),   FLAG_HOENN_SKELETON_FOUND,        MAP_DESERT_UNDERPASS,            NULL},
    [HOENN_SCOOP_POND]     = {COMPOUND_STRING("MUDKIP POND"),    FLAG_HOENN_POND_SEEN,             MAP_ROUTE102,                    IsMorning},
    [HOENN_SCOOP_BAGON]    = {COMPOUND_STRING("LEAPING BAGON"),  FLAG_HOENN_BAGON_MET,             MAP_METEOR_FALLS_B1F_2R,         IsMorning},
    [HOENN_SCOOP_ORCHARD]  = {COMPOUND_STRING("HIDDEN ORCHARD"), FLAG_HOENN_TROPIUS_MET,           MAP_ROUTE119_ORCHARD_HOENN,      IsMorning},
};

#define LEAD(x) (1 << HOENN_SCOOP_##x)
static const u8 sScoopThemes[HOENN_SCOOP_THEME_COUNT] =
{
    [HOENN_SCOOP_THEME_SINGS]  = LEAD(CHORUS) | LEAD(CHIMES),
    [HOENN_SCOOP_THEME_LITTLE] = LEAD(POND) | LEAD(BAGON),
    [HOENN_SCOOP_THEME_HUGE]   = LEAD(WAILORD) | LEAD(SKELETON),
    [HOENN_SCOOP_THEME_NIGHT]  = LEAD(CHIMES) | LEAD(LANTERNS),
    [HOENN_SCOOP_THEME_HIDDEN] = LEAD(ORCHARD) | LEAD(WAILORD) | LEAD(SKELETON),
};
#undef LEAD

static u32 ScoopsAired(void)
{
    return VarBits(VAR_HOENN_SCOOP, HOENN_SCOOP_AIRED_SHIFT, 4);
}

static u32 FoundLeads(u32 theme)
{
    u32 i, leads = 0;

    for (i = 0; i < HOENN_SCOOP_LEAD_COUNT; i++)
        if ((sScoopThemes[theme] & (1 << i)) && FlagGet(sScoopLeads[i].found))
            leads |= 1 << i;
    return leads;
}

// specialvar VAR_RESULT, HoennScoopTheme: this scoop's theme. They take turns;
// one you've found nothing for is skipped. HOENN_SCOOP_THEME_COUNT if you've
// found nothing they could film yet.
u16 HoennScoopTheme(void)
{
    u32 i, theme;

    for (i = 0; i < HOENN_SCOOP_THEME_COUNT; i++)
    {
        theme = (ScoopsAired() + i) % HOENN_SCOOP_THEME_COUNT;
        if (FoundLeads(theme) != 0)
            return theme;
    }
    return HOENN_SCOOP_THEME_COUNT;
}

// special HoennScoopPushLeads: the dynmultistack entries for theme VAR_0x8004,
// ids HOENN_SCOOP_*. The menu frees the names, so each one is a copy.
void HoennScoopPushLeads(void)
{
    u32 i, leads = FoundLeads(gSpecialVar_0x8004);
    struct ListMenuItem entry;

    for (i = 0; i < HOENN_SCOOP_LEAD_COUNT; i++)
    {
        if (!(leads & (1 << i)))
            continue;
        u8 *name = Alloc(StringLength(sScoopLeads[i].name) + 1);
        StringCopy(name, sScoopLeads[i].name);
        entry.name = name;
        entry.id = i;
        MultichoiceDynamic_PushElement(entry);
    }
}

// special HoennScoopAssign: they're off to film lead VAR_0x8004.
void HoennScoopAssign(void)
{
    SetVarBits(VAR_HOENN_SCOOP, 0, HOENN_SCOOP_AIRED_SHIFT, gSpecialVar_0x8004);
    FlagSet(FLAG_HOENN_SCOOP_ASSIGNED);
}

// specialvar VAR_RESULT, HoennScoopLead: the lead they're filming, or filmed last.
u16 HoennScoopLead(void)
{
    return VarBits(VAR_HOENN_SCOOP, 0, HOENN_SCOOP_AIRED_SHIFT);
}

// specialvar VAR_RESULT, HoennScoopReward: what they pay for this one. The
// useful items come first; from the sixth on, STAR PIECES and rare BERRIES.
u16 HoennScoopReward(void)
{
    static const u16 sFirst[] = {ITEM_SCOPE_LENS, ITEM_WIDE_LENS, ITEM_STAR_PIECE, ITEM_ZOOM_LENS, ITEM_STAR_PIECE};
    static const u16 sLater[] = {ITEM_STAR_PIECE, ITEM_LANSAT_BERRY, ITEM_STAR_PIECE, ITEM_STARF_BERRY};
    u32 aired = ScoopsAired();

    if (aired < ARRAY_COUNT(sFirst))
        return sFirst[aired];
    return sLater[(aired - ARRAY_COUNT(sFirst)) % ARRAY_COUNT(sLater)];
}

// special HoennScoopAir: filmed. On TV this week; the fifth makes H3 due.
void HoennScoopAir(void)
{
    u32 aired = ScoopsAired() + 1;

    if (aired > 15)
        aired = 11; // 16 and 11 are the same turn of the five themes
    SetVarBits(VAR_HOENN_SCOOP, HOENN_SCOOP_AIRED_SHIFT, 4, aired);
    FlagClear(FLAG_HOENN_SCOOP_ASSIGNED);
    FlagSet(FLAG_HOENN_SCOOP_FIRST);
    FlagSet(FLAG_HOENN_WEEKLY_SCOOP);
    if (aired >= HOENN_SCOOPS_FOR_INTERVIEW && !FlagGet(FLAG_HOENN_SCOOP_INTERVIEWED))
        FlagSet(FLAG_HOENN_SCOOP_INTERVIEW_DUE);
}

// specialvar VAR_RESULT, HoennScoopOnTV: this week's scoop, or the interview, on
// HOENN's TVs (JOHTO's and KANTO's have their own shows), or the scoop they're
// waiting to film. The lead's name is in STR_VAR_1.
u16 HoennScoopOnTV(void)
{
    StringCopy(gStringVar1, sScoopLeads[HoennScoopLead()].name);
    return IsHoennMapSec(gMapHeader.regionMapSectionId)
        && (FlagGet(FLAG_HOENN_SCOOP_ASSIGNED) || FlagGet(FLAG_HOENN_WEEKLY_SCOOP) || FlagGet(FLAG_HOENN_SCOOP_INTERVIEW_ON_TV));
}

// special HoennScoopAnswer: H3, answer VAR_0x8005 (0-2) to question VAR_0x8004
// (0-2). One bit each, so a hint line can ask for one ({"var", "bit"}).
void HoennScoopAnswer(void)
{
    u32 shift = HOENN_SCOOP_ANSWER_SHIFT + gSpecialVar_0x8004 * 3;

    SetVarBits(VAR_HOENN_SCOOP, shift, 3, 1 << min(gSpecialVar_0x8005, 2));
}

// special HoennScoopRoadPair: GABBY's local ID in VAR_0x8004 and TY's in
// VAR_0x8005, whichever of Emerald's roadside pairs is out on this map.
// (GetGabbyAndTyLocalIds goes by the battle count, which has already moved on
// if you've just won.)
void HoennScoopRoadPair(void)
{
    u32 i;

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (!gObjectEvents[i].active)
            continue;
        if (gObjectEvents[i].graphicsId == OBJ_EVENT_GFX_REPORTER_F)
            gSpecialVar_0x8004 = gObjectEvents[i].localId;
        else if (gObjectEvents[i].graphicsId == OBJ_EVENT_GFX_CAMERAMAN)
            gSpecialVar_0x8005 = gObjectEvents[i].localId;
    }
}

static bool32 IsCrewHere(void)
{
    const struct ScoopLead *lead = &sScoopLeads[HoennScoopLead()];

    return FlagGet(FLAG_HOENN_SCOOP_ASSIGNED) && MAP_HERE == lead->map && (lead->isOn == NULL || lead->isOn());
}

// ---- H4: the PRETTY PETAL's seeds -------------------------------------------

#define ALL_SEEDS ((1 << HOENN_SEED_COUNT) - 1)

static bool32 HasSeed(u32 seed)
{
    return VarGet(VAR_HOENN_GROWERS) & (1 << seed);
}

// Is this map's seed out now? (The BERRY MASTER's isn't on the ground.)
static bool32 IsSeedHere(void)
{
    if (!FlagGet(FLAG_HOENN_SEEDS_TOLD) || FlagGet(FLAG_HOENN_SEEDS_DONE))
        return FALSE;
    switch (MAP_HERE)
    {
    case MAP_ROUTE119:
        return !HasSeed(HOENN_SEED_RAIN) && HoennIsSpecialWeatherDay(MAP_GROUP(MAP_ROUTE119), MAP_NUM(MAP_ROUTE119));
    case MAP_ROUTE113:
        return !HasSeed(HOENN_SEED_ASH);
    case MAP_MT_PYRE_EXTERIOR:
        return !HasSeed(HOENN_SEED_GRAVE) && IsNight();
    case MAP_FORTREE_CITY:
        return !HasSeed(HOENN_SEED_TREETOP);
    case MAP_SAFARI_ZONE_SOUTH:
        return !HasSeed(HOENN_SEED_SAFARI);
    }
    return FALSE;
}

// specialvar VAR_RESULT, HoennSeedCount: how many you've found, also in STR_VAR_1.
u16 HoennSeedCount(void)
{
    u32 n = CountBits(VarGet(VAR_HOENN_GROWERS) & ALL_SEEDS);

    ConvertIntToDecimalStringN(gStringVar1, n, STR_CONV_MODE_LEFT_ALIGN, 1);
    return n;
}

// specialvar VAR_RESULT, HoennSeedTake: seed VAR_0x8004 is yours; the count.
u16 HoennSeedTake(void)
{
    VarSet(VAR_HOENN_GROWERS, VarGet(VAR_HOENN_GROWERS) | (1 << gSpecialVar_0x8004));
    return HoennSeedCount();
}

// ---- H5: the BERRY MASTER's garden ------------------------------------------

// The twelve patches in front of his house on ROUTE 123.
static const u8 sGardenPatches[] =
{
    BERRY_TREE_ROUTE_123_POMEG_1, BERRY_TREE_ROUTE_123_POMEG_2, BERRY_TREE_ROUTE_123_POMEG_3, BERRY_TREE_ROUTE_123_POMEG_4,
    BERRY_TREE_ROUTE_123_GREPA_1, BERRY_TREE_ROUTE_123_GREPA_2, BERRY_TREE_ROUTE_123_GREPA_3, BERRY_TREE_ROUTE_123_GREPA_4,
    BERRY_TREE_ROUTE_123_QUALOT_1, BERRY_TREE_ROUTE_123_QUALOT_2, BERRY_TREE_ROUTE_123_QUALOT_3, BERRY_TREE_ROUTE_123_QUALOT_4,
};

// Watered since it reached the stage it's in (ObjectEventInteractionWaterBerryTree
// keeps a bit for each stage, and the three middle stages share one).
static bool32 IsPatchWatered(const struct BerryTree *tree)
{
    switch (tree->stage)
    {
    case BERRY_STAGE_PLANTED:
        return (tree->watered & (1 << 0)) != 0;
    case BERRY_STAGE_SPROUTED:
        return (tree->watered & (1 << 1)) != 0;
    case BERRY_STAGE_TALLER:
    case BERRY_STAGE_TRUNK:
    case BERRY_STAGE_BUDDING:
        return (tree->watered & (1 << 2)) != 0;
    case BERRY_STAGE_FLOWERING:
        return (tree->watered & (1 << 3)) != 0;
    }
    return FALSE;
}

// specialvar VAR_RESULT, HoennGardenWatered: patches growing with wet soil, also in STR_VAR_1.
u16 HoennGardenWatered(void)
{
    u32 i, n = 0;

    for (i = 0; i < ARRAY_COUNT(sGardenPatches); i++)
        if (IsPatchWatered(GetBerryTreeInfo(sGardenPatches[i])))
            n++;
    ConvertIntToDecimalStringN(gStringVar1, n, STR_CONV_MODE_LEFT_ALIGN, 2);
    return n;
}

// specialvar VAR_RESULT, HoennGardenDays: days tended so far.
u16 HoennGardenDays(void)
{
    return VarBits(VAR_HOENN_GROWERS, HOENN_GARDEN_SHIFT, 2);
}

// specialvar VAR_RESULT, HoennGardenDayDone: today counts; days tended with it.
u16 HoennGardenDayDone(void)
{
    u32 days = min(HoennGardenDays() + 1, HOENN_GARDEN_DAYS);

    SetVarBits(VAR_HOENN_GROWERS, HOENN_GARDEN_SHIFT, 2, days);
    FlagSet(FLAG_HOENN_DAILY_GARDEN);
    return days;
}

// specialvar VAR_RESULT, HoennRareBerry: one of the BERRIES that don't grow
// wild in HOENN, for his daily thank-you.
u16 HoennRareBerry(void)
{
    static const u16 sRare[] = {
        ITEM_LIECHI_BERRY, ITEM_GANLON_BERRY, ITEM_SALAC_BERRY, ITEM_PETAYA_BERRY, ITEM_APICOT_BERRY,
    };

    return sRare[Random() % ARRAY_COUNT(sRare)];
}

// ---- H7: which FOSSIL you took ----------------------------------------------

// special HoennFossilPicked: VAR_0x8004 is the FOSSIL he handed over.
void HoennFossilPicked(void)
{
    SetVarBits(VAR_HOENN_GROWERS, HOENN_GROWERS_ROOT_BIT, 1, gSpecialVar_0x8004 == ITEM_ROOT_FOSSIL);
}

// specialvar VAR_RESULT, HoennFossilOther: the one you left with him.
u16 HoennFossilOther(void)
{
    return VarBits(VAR_HOENN_GROWERS, HOENN_GROWERS_ROOT_BIT, 1) ? ITEM_CLAW_FOSSIL : ITEM_ROOT_FOSSIL;
}

// ---- H9: SCOTT's scouts -----------------------------------------------------
//
// Two of the tests change your party, so it's saved first (SavePlayerParty) and
// put back afterwards. What a Pokémon learned in the battle is kept wherever it
// fought at its own level; losing never costs anything (the scripts use a battle
// that doesn't white out).

#define FIFTY 50

// Scaled to your progress (src/hoenn_scaling.c asks through HoennIsStoryTrainer).
// FALLARBOR's scout isn't here: he's always Lv 50, like you.
static const u16 sScaledTrainers[] = {
    TRAINER_ANDRES_4,        // RUSTBORO: ROSCO
    TRAINER_BERNIE_4,        // LILYCOVE: ODETTA
    TRAINER_ANNA_AND_MEG_2,  // MOSSDEEP: CASPIAN
    TRAINER_ANNA_AND_MEG_3,  // EVER GRANDE: TULLY
    TRAINER_ANNA_AND_MEG_4,  // EVER GRANDE: FREYA
    // GABBY & TY, by the road (H1)
    TRAINER_GABBY_AND_TY_1,
    TRAINER_GABBY_AND_TY_2,
    TRAINER_GABBY_AND_TY_3,
    TRAINER_GABBY_AND_TY_4,
    TRAINER_GABBY_AND_TY_5,
    TRAINER_GABBY_AND_TY_6,
};

bool32 HoennIsH1H9Trainer(const struct Trainer *trainer)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sScaledTrainers); i++)
        if (GetTrainerStructFromId(sScaledTrainers[i]) == trainer)
            return TRUE;
    return FALSE;
}

// specialvar VAR_RESULT, HoennScoutsPassed: how many, also in STR_VAR_1.
u16 HoennScoutsPassed(void)
{
    u32 n = CountBits(VarBits(VAR_HOENN_GROWERS, HOENN_SCOUT_SHIFT, HOENN_SCOUT_COUNT));

    ConvertIntToDecimalStringN(gStringVar1, n, STR_CONV_MODE_LEFT_ALIGN, 1);
    return n;
}

// specialvar VAR_RESULT, HoennScoutIsPassed: scout VAR_0x8004's test.
u16 HoennScoutIsPassed(void)
{
    return VarBits(VAR_HOENN_GROWERS, HOENN_SCOUT_SHIFT + gSpecialVar_0x8004, 1);
}

// specialvar VAR_RESULT, HoennScoutPass: scout VAR_0x8004 is happy; the count.
u16 HoennScoutPass(void)
{
    SetVarBits(VAR_HOENN_GROWERS, HOENN_SCOUT_SHIFT + gSpecialVar_0x8004, 1, 1);
    return HoennScoutsPassed();
}

// SCOTT's four single battles are RIVAL_BATTLE_HEAL_AFTER: win or lose, everybody is
// rested up again. So a faint there isn't a NUZLOCKE death (battle_main.c asks). It
// couldn't be: ROSCO's and HALDEN's parties are only made for the test, and burying
// someone closes the gap, so the Done functions below would copy the wrong Pokémon
// back. And losing one would leave you standing there without a party.
bool32 HoennFaintedAreHealedAfter(void)
{
    return (gBattleTypeFlags & BATTLE_TYPE_TRAINER) && GetTrainerBattleMode() == TRAINER_BATTLE_EARLY_RIVAL
        && (GetRivalBattleFlags() & RIVAL_BATTLE_HEAL_AFTER);
}

// special HoennScoutOnlyMon: party slot VAR_0x8004 goes in alone.
void HoennScoutOnlyMon(void)
{
    struct Pokemon *mon = GetSavedPlayerPartyMon(gSpecialVar_0x8004);
    u32 i;

    SavePlayerParty();
    gPlayerParty[0] = *mon;
    for (i = 1; i < PARTY_SIZE; i++)
        ZeroMonData(&gPlayerParty[i]);
    CalculatePlayerPartyCount();
    HealPlayerParty();
}

// special HoennScoutOnlyMonDone: the rest of the party is back, and the one that
// fought (slot VAR_0x8004) keeps what it learned.
void HoennScoutOnlyMonDone(void)
{
    struct Pokemon fought = gPlayerParty[0];

    LoadPlayerParty();
    gPlayerParty[gSpecialVar_0x8004] = fought;
}

// special HoennScoutFifty: everybody above Lv 50 battles at Lv 50.
void HoennScoutFifty(void)
{
    u32 i;

    SavePlayerParty();
    for (i = 0; i < gPlayerPartyCount; i++)
    {
        struct Pokemon *mon = &gPlayerParty[i];
        u32 exp;

        if (GetMonData(mon, MON_DATA_IS_EGG) || GetMonData(mon, MON_DATA_LEVEL) <= FIFTY)
            continue;
        exp = gExperienceTables[gSpeciesInfo[GetMonData(mon, MON_DATA_SPECIES)].growthRate][FIFTY];
        SetMonData(mon, MON_DATA_EXP, &exp);
        CalculateMonStats(mon);
    }
    HealPlayerParty();
}

// special HoennScoutFiftyDone: those are back at their own level, just as they
// were. One that was Lv 50 or below keeps what it learned (or became).
void HoennScoutFiftyDone(void)
{
    struct Pokemon *fought = Alloc(sizeof(struct Pokemon) * PARTY_SIZE);
    u32 i;

    memcpy(fought, gPlayerParty, sizeof(struct Pokemon) * PARTY_SIZE);
    LoadPlayerParty();
    for (i = 0; i < gPlayerPartyCount; i++)
        if (!GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG) && GetMonData(&gPlayerParty[i], MON_DATA_LEVEL) <= FIFTY)
            gPlayerParty[i] = fought[i];
    Free(fought);
}

// specialvar VAR_RESULT, HoennScoutAllLocal: TRUE if every Pokémon with you was
// met in HOENN (EGGS don't count either way). If not, the first one that wasn't
// is in STR_VAR_1.
u16 HoennScoutAllLocal(void)
{
    u32 i;

    for (i = 0; i < gPlayerPartyCount; i++)
    {
        struct Pokemon *mon = &gPlayerParty[i];

        if (GetMonData(mon, MON_DATA_IS_EGG) || IsHoennMapSec(GetMonData(mon, MON_DATA_MET_LOCATION)))
            continue;
        GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
        StringGet_Nickname(gStringVar1);
        return FALSE;
    }
    return TRUE;
}

// specialvar VAR_RESULT, HoennScoutNobodyFell: nobody on your side fainted in
// the battle that just ended.
u16 HoennScoutNobodyFell(void)
{
    return gBattleResults.playerFaintCounter == 0;
}

// ---- Map loads and calls ----------------------------------------------------

void HoennUpdateStoriesH1H9(void)
{
    FlagSetTo(FLAG_HOENN_HIDE_SCOOP_CREW, !IsCrewHere());
    FlagSetTo(FLAG_HOENN_HIDE_SEEDS, !IsSeedHere());
    // The newlyweds live out on the grass, among their boxes, until the house is up.
    FlagSetTo(FLAG_HOENN_HIDE_NEWLYWEDS, FlagGet(FLAG_HOENN_TREEHOUSE_BUILT));
    // The sea lily glints on the trench's floor at night, once the curator has asked.
    FlagSetTo(FLAG_HOENN_HIDE_SEA_LILY, !FlagGet(FLAG_HOENN_EXHIBIT_TOLD) || FlagGet(FLAG_HOENN_EXHIBIT_FOSSIL) || !IsNight());
    // The scouts wait in their cities until SCOTT has heard about all five.
    FlagSetTo(FLAG_HOENN_HIDE_SCOUTS, !FlagGet(FLAG_HOENN_SCOUTS_TOLD) || FlagGet(FLAG_HOENN_SCOUTS_DONE));
}

// From HoennStoriesDueCall. SCOTT's comes after WALLACE, GABBY & TY's once
// you've found something worth filming; neither if you're already on it.
u16 HoennStoriesH1H9DueCall(void)
{
    if (!FlagGet(FLAG_HOENN_BM_PHONE))
        return HOENN_CALL_NONE;
    if (FlagGet(FLAG_HOENN_STAMP_WALLACE) && !FlagGet(FLAG_HOENN_CALL_SCOTT_DONE) && !FlagGet(FLAG_HOENN_SCOUTS_TOLD))
        return HOENN_CALL_SCOTT;
    if (!FlagGet(FLAG_HOENN_CALL_SCOOP_DONE) && !FlagGet(FLAG_HOENN_SCOOP_TOLD) && HoennScoopTheme() != HOENN_SCOOP_THEME_COUNT)
        return HOENN_CALL_SCOOP;
    return HOENN_CALL_NONE;
}

#endif // IS_HNS
