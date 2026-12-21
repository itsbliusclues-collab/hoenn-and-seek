// Hoenn & Seek (Dec 16, Aidan's Johto playthrough): the Pokémon you trade away
// don't vanish. Each one lives with its new trainer afterwards, in their house
// (or beside them, for the people who don't have one), under the nickname you
// gave it, and it remembers you: how warmly depends on how close you were when
// you handed it over. The other way round works too: walk a Pokémon you got in
// a trade back to its old trainer and both of them notice.
//
// Who counts (sTradedMonHomes): every in-game trade a player can reach, plus two
// Pokémon that were only ever yours to look after: KENYA, the SPEAROW (or FEAROW,
// if it evolved on the way) you carry to ROUTE 31's sleepy man, and SHUCKIE,
// KIRK's SHUCKLE, once you give it back. STEVEN's BELDUM trade in FUCHSIA isn't
// here: the SAFARI rework (2.3) put the WARDEN where he stood, so nobody can
// make it. The FRLG maps' trades are on maps HnS never links to.
//
// What's saved, per slot (HOENN_TRADE_SLOT_*, include/constants/hoenn_events_2_3.h):
//   - the nickname, 12 bytes, raw. Slots 0-6 are in SaveBlock1's spare roamer
//     slots, 7-12 at the end of SaveBlock3 (hoenn_layout.h says why). All zero
//     means "not recorded": a trade made on a save from before this change.
//   - the bond, 2 bits in VAR_HOENN_TRADE_BONDS_LO/HI, from its friendship.
//   - the species, only where the trade takes anything (JASMINE, JESSICA); the
//     rest take one species, so the table knows it. KENYA's is one flag.
// KENYA and SHUCKIE can't be renamed (another trainer's OT), so they have no
// name slot. Plan part 5's four trades (Dec 20, slots 15-18) keep their names
// and bonds in SaveBlock1's tail (hoennTradeNames2, hoennTradeBonds2), since
// both vars' 16 bits were taken.
//
// How it shows: each home map has one object running HoennSeek_EventScript_TradedMon,
// hidden by FLAG_HOENN_HIDE_TRADED_MON. HoennUpdateTradedMons (map load, before
// objects spawn) decides the flag and writes the species into the object's
// template, so one object serves any species. Right after a trade the trader's
// script calls HoennSeek_EventScript_TradedMonArrives, which does the same and
// adds the object while you watch.
//
// Talking to it (HoennTradedMonTalk): its cry, a sound (happy, or puzzled if it
// barely remembers you), then a box that names it and says how it greets you.
// Your follower: HoennTradeMemoryFollowerScript gives a Pokémon you got in a
// trade its own line on its old trainer's map, and the traders' "after" talks
// first call HoennSeek_EventScript_TradeOwnerSeesFollower.

#include "global.h"
#include "move.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "hoenn.h"
#include "overworld.h"
#include "party_menu.h"
#include "pokemon.h"
#include "script.h"
#include "sound.h"
#include "string_util.h"
#include "text.h"
#include "trade.h"
#include "constants/event_objects.h"
#include "constants/hoenn_custom.h"
#include "constants/hoenn_weekends.h"
#include "constants/maps.h"
#include "constants/moves.h"
#include "constants/species.h"
#include "constants/trade.h"

extern const u8 HoennSeek_EventScript_TradedMon[];
extern const u8 HoennSeek_EventScript_TradedFollower[];

// What kind of home: a trade (named slot), or one of the two loaned Pokémon.
enum { HOME_TRADE, HOME_KENYA, HOME_SHUCKIE };

#define NO_TRADE 0xFF

struct TradedMonHome
{
    u16 map;          // MAP_*: where it lives (and where its trader is)
    u8 slot;          // HOENN_TRADE_SLOT_*
    u8 kind;          // HOME_*
    u8 tradeId;       // INGAME_TRADE_*, or NO_TRADE
    u16 doneFlag;     // the trade's own "done" flag, for saves from before this change; 0 if it has none
    u16 awayFlag;     // also hidden while this is set (a leader's weekend away), or 0
    u16 speciesVar;   // the species you gave, for trades that take anything, or 0
    u16 species;      // what the trade takes otherwise
};

// Two entries can share a slot: the BATTLE FRONTIER lounge exists twice (HnS's
// and Emerald's, one trade flag), and JESSICA trades any of three TAUROS.
static const struct TradedMonHome sTradedMonHomes[] = {
    { MAP_VIOLET_CITY_HOUSE1_HNS,                 HOENN_TRADE_SLOT_ONIX,     HOME_TRADE, INGAME_TRADE_ONIX,     FLAG_VIOLET_NPC_TRADE_COMPLETED,     0, 0, SPECIES_BELLSPROUT },
    { MAP_GOLDENROD_CITY_DEPARTMENT_STORE_6F_HNS, HOENN_TRADE_SLOT_MACHOP,   HOME_TRADE, INGAME_TRADE_MACHOP,   FLAG_GOLDENROD_NPC_TRADE_COMPLETED,  0, 0, SPECIES_DROWZEE },
    { MAP_OLIVINE_CITY_HOUSE1_HNS,                HOENN_TRADE_SLOT_VOLTORB,  HOME_TRADE, INGAME_TRADE_VOLTORB,  FLAG_OLIVINE_NPC_TRADE_COMPLETED,    0, 0, SPECIES_KRABBY },
    { MAP_OLIVINE_CITY_GYM_HNS,                   HOENN_TRADE_SLOT_STEELIX,  HOME_TRADE, INGAME_TRADE_STEELIX,  FLAG_OLIVINE_GYM_NPC_TRADE_COMPLETED, FLAG_HOENN_WEEKEND_GYM_JASMINE, VAR_HOENN_TRADE_SPECIES_JASMINE, SPECIES_NONE },
    { MAP_BLACKTHORN_CITY_HOUSE2_HNS,             HOENN_TRADE_SLOT_MR_MIME,  HOME_TRADE, INGAME_TRADE_MR_MIME,  FLAG_BLACKTHORN_NPC_TRADE_COMPLETED, 0, 0, SPECIES_DODRIO },
    { MAP_ROUTE10_POWER_PLANT_ENTRANCE_HNS,       HOENN_TRADE_SLOT_MAGNETON, HOME_TRADE, INGAME_TRADE_MAGNETON, FLAG_POWERPLANT_NPC_TRADE_COMPLETED, 0, 0, SPECIES_DUGTRIO },
    { MAP_PEWTER_CITY_POKEMON_CENTER_HNS,         HOENN_TRADE_SLOT_HAUNTER,  HOME_TRADE, INGAME_TRADE_HAUNTER,  FLAG_PEWTER_NPC_TRADE_COMPLETED,     0, 0, SPECIES_XATU },
    { MAP_PEWTER_CITY_GYM_HNS,                    HOENN_TRADE_SLOT_BONSLY,   HOME_TRADE, INGAME_TRADE_BONSLY,   FLAG_PEWTER_GYM_NPC_TRADE_COMPLETED, FLAG_HOENN_WEEKEND_GYM_BROCK, 0, SPECIES_RHYHORN },
    { MAP_MELEMELE_HOUSE_HNS,                     HOENN_TRADE_SLOT_TAUROS,   HOME_TRADE, INGAME_TRADE_TAUROS_WATER, FLAG_COMPLETED_TAUROS_TRADE,     0, VAR_HOENN_TRADE_SPECIES_JESSICA, SPECIES_NONE },
    { MAP_MELEMELE_HOUSE_HNS,                     HOENN_TRADE_SLOT_TAUROS,   HOME_TRADE, INGAME_TRADE_TAUROS_FIGHT, FLAG_COMPLETED_TAUROS_TRADE,     0, VAR_HOENN_TRADE_SPECIES_JESSICA, SPECIES_NONE },
    { MAP_MELEMELE_HOUSE_HNS,                     HOENN_TRADE_SLOT_TAUROS,   HOME_TRADE, INGAME_TRADE_TAUROS_FIRE,  FLAG_COMPLETED_TAUROS_TRADE,     0, VAR_HOENN_TRADE_SPECIES_JESSICA, SPECIES_NONE },
    // Emerald's three Hoenn trades can be made again and again (HnS has no flag
    // for them), so the house shows the last one; with no flag, a save from before
    // this change shows nothing until you trade again.
    { MAP_RUSTBORO_CITY_HOUSE1,                   HOENN_TRADE_SLOT_SEEDOT,   HOME_TRADE, INGAME_TRADE_SEEDOT,   0, 0, 0, SPECIES_RALTS },
    { MAP_FORTREE_CITY_HOUSE1,                    HOENN_TRADE_SLOT_PLUSLE,   HOME_TRADE, INGAME_TRADE_PLUSLE,   0, 0, 0, SPECIES_VOLBEAT },
    { MAP_PACIFIDLOG_TOWN_HOUSE3,                 HOENN_TRADE_SLOT_HORSEA,   HOME_TRADE, INGAME_TRADE_HORSEA,   0, 0, 0, SPECIES_BAGON },
    { MAP_BATTLE_FRONTIER_LOUNGE6_HNS,            HOENN_TRADE_SLOT_MEOWTH,   HOME_TRADE, INGAME_TRADE_MEOWTH,   FLAG_BATTLE_FRONTIER_TRADE_DONE,     0, 0, SPECIES_SKITTY },
    { MAP_BATTLE_FRONTIER_LOUNGE6,                HOENN_TRADE_SLOT_MEOWTH,   HOME_TRADE, INGAME_TRADE_MEOWTH,   FLAG_BATTLE_FRONTIER_TRADE_DONE,     0, 0, SPECIES_SKITTY },
    // KENYA lives with the man it carried mail to; RANDY, who lent it to you,
    // waits at the ROUTE 35 gate (that's where your following KENYA knows him).
    { MAP_ROUTE31_HNS,                            HOENN_TRADE_SLOT_KENYA,    HOME_KENYA,   NO_TRADE, 0, 0, 0, SPECIES_SPEAROW },
    { MAP_CIANWOOD_HOUSE3_HNS,                    HOENN_TRADE_SLOT_SHUCKIE,  HOME_SHUCKIE, NO_TRADE, 0, 0, 0, SPECIES_SHUCKLE },
    // Plan part 5 (Dec 20): one trade each, data/scripts/hoenn_trades_23.inc.
    { MAP_VERMILION_CITY_HOUSE1_HNS,              HOENN_TRADE_SLOT_MAGIKARP, HOME_TRADE, INGAME_TRADE_MAGIKARP, FLAG_HOENN_TRADE_MAGIKARP_DONE,  0, 0, SPECIES_GOLDEEN },
    { MAP_RUSTBORO_CITY_HOUSE3,                   HOENN_TRADE_SLOT_CORPHISH, HOME_TRADE, INGAME_TRADE_CORPHISH, FLAG_HOENN_TRADE_CORPHISH_DONE,  0, 0, SPECIES_LOTAD },
    { MAP_SOOTOPOLIS_CITY_HOUSE4,                 HOENN_TRADE_SLOT_LUVDISC,  HOME_TRADE, INGAME_TRADE_LUVDISC,  FLAG_HOENN_TRADE_LUVDISC_DONE,   0, 0, SPECIES_WAILMER },
    { MAP_VIOLET_CITY_HOUSE2_HNS,                 HOENN_TRADE_SLOT_HOOTHOOT, HOME_TRADE, INGAME_TRADE_HOOTHOOT, FLAG_HOENN_TRADE_HOOTHOOT_DONE,  0, 0, SPECIES_SPEAROW },
    { MAP_PALLET_TOWN_HOUSE3_HNS,                 HOENN_TRADE_SLOT_DITTO,    HOME_TRADE, INGAME_TRADE_DITTO,    FLAG_HOENN_GREEN_TRADED,         0, 0, SPECIES_CLEFAIRY },
};

// The two loaned Pokémon's trainers, as givenamedmon (src/scrcmd.c) writes them.
#define KENYA_OT_ID    61225
#define SHUCKIE_OT_ID  4336
static const u8 sKenyaOtName[] = _("RUDY"); // givenamedmon's; the gate officer is RANDY in his lines
static const u8 sShuckieOtName[] = _("KIRK");

STATIC_ASSERT(HOENN_TRADE_NAMES_SB1 + HOENN_TRADE_NAMES_SB3 == HOENN_TRADE_NAMED_SLOTS, HoennTradeNameSlots);
STATIC_ASSERT(HOENN_TRADE_EXTRA_FIRST > HOENN_TRADE_SLOT_SHUCKIE && HOENN_TRADE_EXTRA_FIRST + HOENN_TRADE_EXTRA_SLOTS == HOENN_TRADE_SLOTS, HoennTradeExtraSlots);
STATIC_ASSERT(HOENN_TRADE_EXTRA_FIRST <= 16 && HOENN_TRADE_EXTRA_SLOTS * 2 <= 16, HoennTradeBondBits); // 2 bits a slot: two vars, then hoennTradeBonds2
STATIC_ASSERT(sizeof(((struct SaveBlock1 *)0)->hoennTradeNames) + sizeof(((struct SaveBlock1 *)0)->roamerPadding)
              == sizeof(struct Roamer) * (7 - ROAMER_COUNT), HoennTradeNamesKeepSaveBlock1Layout);

static u32 PlaceTradedMon(void);

// ---- Saved data -------------------------------------------------------------

static bool32 IsExtraSlot(u32 slot)
{
    return slot >= HOENN_TRADE_EXTRA_FIRST && slot < HOENN_TRADE_SLOTS;
}

static u8 *NameSlot(u32 slot)
{
    if (IsExtraSlot(slot))
        return gSaveBlock1Ptr->hoennTradeNames2[slot - HOENN_TRADE_EXTRA_FIRST];
    if (slot < HOENN_TRADE_NAMES_SB1)
        return gSaveBlock1Ptr->hoennTradeNames[slot];
    return gSaveBlock3Ptr->hoennTradeNames[slot - HOENN_TRADE_NAMES_SB1];
}

static bool32 NameRecorded(u32 slot)
{
    const u8 *name;
    u32 i;

    if (slot >= HOENN_TRADE_NAMED_SLOTS && !IsExtraSlot(slot))
        return FALSE;
    name = NameSlot(slot);
    for (i = 0; i < POKEMON_NAME_LENGTH; i++)
        if (name[i] != 0)
            return TRUE;
    return FALSE;
}

static u32 GetBond(u32 slot)
{
    u16 bits;

    if (IsExtraSlot(slot))
        return (gSaveBlock1Ptr->hoennTradeBonds2 >> ((slot - HOENN_TRADE_EXTRA_FIRST) * 2)) & 3;
    bits = VarGet(slot < 8 ? VAR_HOENN_TRADE_BONDS_LO : VAR_HOENN_TRADE_BONDS_HI);
    return (bits >> ((slot % 8) * 2)) & 3;
}

static void SetBond(u32 slot, u32 bond)
{
    u16 var = slot < 8 ? VAR_HOENN_TRADE_BONDS_LO : VAR_HOENN_TRADE_BONDS_HI;
    u32 shift = (slot % 8) * 2;

    if (IsExtraSlot(slot))
    {
        shift = (slot - HOENN_TRADE_EXTRA_FIRST) * 2;
        gSaveBlock1Ptr->hoennTradeBonds2 = (gSaveBlock1Ptr->hoennTradeBonds2 & ~(3 << shift)) | (bond << shift);
        return;
    }

    VarSet(var, (VarGet(var) & ~(3 << shift)) | (bond << shift));
}

static u32 BondFromFriendship(u32 friendship)
{
    if (friendship >= 170)
        return HOENN_TRADE_BOND_CLOSE;
    if (friendship >= 70)
        return HOENN_TRADE_BOND_FOND;
    return HOENN_TRADE_BOND_FAINT;
}

// New game, and the save version 11 upgrade (older saves never wrote these bytes).
// The bonds and species are 2.3 vars, which HoennClearAllFlagsAndVars covers.
void HoennTradeMemoryClear(void)
{
    memset(gSaveBlock1Ptr->hoennTradeNames, 0, sizeof(gSaveBlock1Ptr->hoennTradeNames));
    memset(gSaveBlock3Ptr->hoennTradeNames, 0, sizeof(gSaveBlock3Ptr->hoennTradeNames));
    memset(gSaveBlock1Ptr->hoennTradeNames2, 0, sizeof(gSaveBlock1Ptr->hoennTradeNames2));
    gSaveBlock1Ptr->hoennTradeBonds2 = 0;
}

static const struct TradedMonHome *HomeForTrade(u32 tradeId)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sTradedMonHomes); i++)
        if (sTradedMonHomes[i].tradeId == tradeId)
            return &sTradedMonHomes[i];
    return NULL;
}

// Hook in CreateInGameTradePokemonInternal (src/trade.c): `boxmon` is the one
// you're about to hand over. Its nickname is copied whole (12 bytes; a shorter
// one ends in EOS, as the box keeps it).
void HoennTradeMemoryRecord(u32 tradeId, struct BoxPokemon *boxmon)
{
    const struct TradedMonHome *home = HomeForTrade(tradeId);
    u8 name[POKEMON_NAME_LENGTH + 1];

    if (home == NULL)
        return;
    memset(name, EOS, sizeof(name));
    GetBoxMonData(boxmon, MON_DATA_NICKNAME, name);
    memcpy(NameSlot(home->slot), name, POKEMON_NAME_LENGTH);
    SetBond(home->slot, BondFromFriendship(GetBoxMonData(boxmon, MON_DATA_FRIENDSHIP)));
    if (home->speciesVar != 0)
        VarSet(home->speciesVar, GetBoxMonData(boxmon, MON_DATA_SPECIES));
    PlaceTradedMon(); // so it's already beside them when the trade scene fades back in
}

// Hook in ScrCmd_removenamedmon (src/scrcmd.c): KENYA (gift 1) handed to the
// sleepy man, SHUCKIE (gift 2) given back to KIRK.
void HoennTradeMemoryRecordNamed(u32 giftId, struct Pokemon *mon)
{
    u32 slot = (giftId == 1) ? HOENN_TRADE_SLOT_KENYA : HOENN_TRADE_SLOT_SHUCKIE;

    SetBond(slot, BondFromFriendship(GetMonData(mon, MON_DATA_FRIENDSHIP)));
    if (giftId == 1)
    {
        if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_FEAROW)
            FlagSet(FLAG_HOENN_KENYA_FEAROW);
        else
            FlagClear(FLAG_HOENN_KENYA_FEAROW);
    }
}

// Hook at the end of CreateInGameTradePokemonInternal (src/trade.c), on the
// Pokémon you receive: what the table can't say. CORPHY knows CRABHAMMER (first
// empty move slot, else the last), and NOCTY is the shiny HOOTHOOT the plan
// promised (the table's personality alone isn't shiny against your trainer ID
// either way: the flag is what counts).
void HoennTradeMemoryTuneReceived(u32 tradeId, struct Pokemon *mon)
{
    u32 i;
    u16 move;
    u8 pp;
    bool8 shiny = TRUE;

    switch (tradeId)
    {
    case INGAME_TRADE_CORPHISH:
        // At ELMER's level it may already know CRABHAMMER from its learnset.
        if (MonKnowsMove(mon, MOVE_CRABHAMMER))
            break;
        for (i = 0; i < MAX_MON_MOVES - 1; i++)
            if (GetMonData(mon, MON_DATA_MOVE1 + i) == MOVE_NONE)
                break;
        move = MOVE_CRABHAMMER;
        pp = GetMovePP(move);
        SetMonData(mon, MON_DATA_MOVE1 + i, &move);
        SetMonData(mon, MON_DATA_PP1 + i, &pp);
        break;
    case INGAME_TRADE_HOOTHOOT:
        SetMonData(mon, MON_DATA_IS_SHINY, &shiny);
        break;
    }
}

// ---- Who lives where ----------------------------------------------------------

static u16 HomeSpecies(const struct TradedMonHome *home)
{
    if (home->kind == HOME_KENYA)
        return FlagGet(FLAG_HOENN_KENYA_FEAROW) ? SPECIES_FEAROW : SPECIES_SPEAROW;
    if (home->speciesVar != 0)
        return VarGet(home->speciesVar);
    return home->species;
}

static bool32 HomeOccupied(const struct TradedMonHome *home)
{
    if (home->awayFlag != 0 && FlagGet(home->awayFlag))
        return FALSE;
    switch (home->kind)
    {
    case HOME_KENYA:
        return VarGet(VAR_KENYA) >= 2; // 2 delivered, 3 RANDY has thanked you
    case HOME_SHUCKIE:
        return VarGet(VAR_SHUCKIE) == HOENN_SHUCKIE_HOME;
    default:
        if (HomeSpecies(home) == SPECIES_NONE)
            return FALSE; // JASMINE or JESSICA traded before this change: unknown
        return NameRecorded(home->slot) || (home->doneFlag != 0 && FlagGet(home->doneFlag));
    }
}

static bool32 OnMap(u16 map)
{
    return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(map) && gSaveBlock1Ptr->location.mapNum == MAP_NUM(map);
}

// The current map's occupied home (the first, where entries share a map), or NULL.
static const struct TradedMonHome *CurrentHome(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sTradedMonHomes); i++)
        if (OnMap(sTradedMonHomes[i].map) && HomeOccupied(&sTradedMonHomes[i]))
            return &sTradedMonHomes[i];
    return NULL;
}

// The current map's TradedMon object template (in SaveBlock1, where objects
// spawn from), or NULL.
static struct ObjectEventTemplate *TradedMonTemplate(void)
{
    u32 i;

    for (i = 0; i < gMapHeader.events->objectEventCount && i < OBJECT_EVENT_TEMPLATES_COUNT; i++)
        if (gSaveBlock1Ptr->objectEventTemplates[i].script == HoennSeek_EventScript_TradedMon)
            return &gSaveBlock1Ptr->objectEventTemplates[i];
    return NULL;
}

// Shows or hides this map's object and gives it the right species. Returns its
// local ID if it's there, 0 if not.
static u32 PlaceTradedMon(void)
{
    const struct TradedMonHome *home = CurrentHome();
    struct ObjectEventTemplate *template = TradedMonTemplate();

    if (template == NULL)
        return 0;
    if (home == NULL)
    {
        FlagSet(FLAG_HOENN_HIDE_TRADED_MON);
        return 0;
    }
    template->graphicsId = OBJ_EVENT_GFX_MON_BASE + HomeSpecies(home);
    FlagClear(FLAG_HOENN_HIDE_TRADED_MON);
    return template->localId;
}

// Map load, before objects spawn (HoennUpdateLeaderWeekends' list, src/hoenn_2_1_lane_b.c).
void HoennUpdateTradedMons(void)
{
    PlaceTradedMon();
}

// specialvar VAR_RESULT, HoennTradedMonShow: right after a trade (or KIRK
// taking SHUCKIE back), the local ID to `addobject`, or 0.
u16 HoennTradedMonShow(void)
{
    return PlaceTradedMon();
}

// ---- Talking to it ------------------------------------------------------------

static EWRAM_DATA const u8 *sTradedMonSound = NULL;

static const u8 sVerbTraded[] = _("traded");
static const u8 sVerbDelivered[] = _("delivered");
static const u8 sVerbBroughtHome[] = _("brought home");

// special HoennTradedMonTalk, for HoennSeek_EventScript_TradedMon: plays its cry,
// readies the sound for HoennSeek_TradedMonSound and puts "It's BUDDY, the
// BELLSPROUT you traded!" (with a line break that fits) in STR_VAR_3.
// VAR_RESULT = its bond (HOENN_TRADE_BOND_*; not recorded counts as FOND).
void HoennTradedMonTalk(void)
{
    const struct TradedMonHome *home = CurrentHome();
    u8 name[POKEMON_NAME_LENGTH + 1];
    const u8 *verb;
    u16 species;
    u32 bond;
    u8 *p;

    if (home == NULL) // never: the object is only out when the home is occupied
        home = &sTradedMonHomes[0];
    species = HomeSpecies(home);
    bond = GetBond(home->slot);
    if (bond == HOENN_TRADE_BOND_NONE)
        bond = HOENN_TRADE_BOND_FOND;

    // Its name: the saved nickname, KENYA's or SHUCKIE's own, or none at all
    // (a trade from before this change).
    name[0] = EOS;
    if (home->kind == HOME_KENYA)
        StringCopy(name, COMPOUND_STRING("KENYA"));
    else if (home->kind == HOME_SHUCKIE)
        StringCopy(name, COMPOUND_STRING("SHUCKIE"));
    else if (NameRecorded(home->slot))
    {
        memcpy(name, NameSlot(home->slot), POKEMON_NAME_LENGTH);
        name[POKEMON_NAME_LENGTH] = EOS;
    }
    if (StringCompare(name, GetSpeciesName(species)) == 0)
        name[0] = EOS; // never nicknamed: "the BELLSPROUT you traded"

    if (home->kind == HOME_KENYA)
        verb = sVerbDelivered;
    else if (home->kind == HOME_SHUCKIE)
        verb = sVerbBroughtHome;
    else
        verb = sVerbTraded;

    // "It's BUDDY,\nthe BELLSPROUT you traded!" or "It's the BELLSPROUT\nyou traded!"
    p = StringCopy(gStringVar3, COMPOUND_STRING("It's "));
    if (name[0] != EOS)
    {
        p = StringCopy(p, name);
        p = StringCopy(p, COMPOUND_STRING(",\nthe "));
        p = StringCopy(p, GetSpeciesName(species));
        p = StringCopy(p, COMPOUND_STRING(" you "));
    }
    else
    {
        p = StringCopy(p, COMPOUND_STRING("the "));
        p = StringCopy(p, GetSpeciesName(species));
        p = StringCopy(p, COMPOUND_STRING("\nyou "));
    }
    p = StringCopy(p, verb);
    StringCopy(p, COMPOUND_STRING("!"));

    PlayCry_Normal(species, 0);
    sTradedMonSound = HoennMonGreetingSound(species, bond != HOENN_TRADE_BOND_FAINT);
    gSpecialVar_Result = bond;
}

// callnative HoennSeek_TradedMonSound: the sound HoennTradedMonTalk readied, in
// the script's data[0] for `callstd MSGBOX_DEFAULT` (as HoennSeek_MonTalkText).
void HoennSeek_TradedMonSound(struct ScriptContext *ctx)
{
    ctx->data[0] = (uintptr_t)sTradedMonSound;
}

// ---- Your follower and its old trainer -----------------------------------------

static bool32 OtMatches(struct Pokemon *mon, u32 otId, const u8 *otName)
{
    u8 name[PLAYER_NAME_LENGTH + 1];

    if (GetMonData(mon, MON_DATA_OT_ID) != otId)
        return FALSE;
    GetMonData(mon, MON_DATA_OT_NAME, name);
    return StringCompare(name, otName) == 0;
}

// TRUE if your follower came from someone on this map: a trade made here (or
// what it evolved into), KENYA at RANDY's gate, SHUCKIE in KIRK's house. Its
// nickname goes in STR_VAR_1, its species' name in STR_VAR_2 and its species
// in VAR_0x800A.
static bool32 FollowerIsFromHere(void)
{
    struct Pokemon *mon;
    bool32 match = FALSE;
    u32 i;

    if (GetFollowerObject() == NULL || (mon = GetFirstLiveMon()) == NULL)
        return FALSE;
    if (OnMap(MAP_GATE_GOLDENROD_CITY_ROUTE35_HNS))
        match = OtMatches(mon, KENYA_OT_ID, sKenyaOtName);
    else if (OnMap(MAP_CIANWOOD_HOUSE3_HNS))
        match = OtMatches(mon, SHUCKIE_OT_ID, sShuckieOtName);
    for (i = 0; !match && i < ARRAY_COUNT(sTradedMonHomes); i++)
    {
        const struct TradedMonHome *home = &sTradedMonHomes[i];
        if (home->tradeId != NO_TRADE && OnMap(home->map)
         && !(home->awayFlag != 0 && FlagGet(home->awayFlag))
         && HoennIsInGameTradeMon(mon, home->tradeId))
            match = TRUE;
    }
    if (!match)
        return FALSE;
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
    gSpecialVar_0x800A = GetMonData(mon, MON_DATA_SPECIES); // for the script's cry
    StringCopy(gStringVar2, GetSpeciesName(gSpecialVar_0x800A));
    return TRUE;
}

// specialvar VAR_RESULT, HoennTradeFollowerIsHome: for the traders' own talks.
u16 HoennTradeFollowerIsHome(void)
{
    return FollowerIsFromHere();
}

// HoennFollowerScript (src/hoenn_lane_b.c): talking to that follower here.
const u8 *HoennTradeMemoryFollowerScript(void)
{
    return FollowerIsFromHere() ? HoennSeek_EventScript_TradedFollower : NULL;
}
