// Hoenn & Seek 2.3: the Hoenn stories of the sea, H10-H17 (Brock's plan, built
// Dec 23; hoenn-docs/2.3-stories/hoenn.md, notes in hoenn-docs/notes/stories-sea.md).
//
//   H10 the bottle notes      five bottles, one torn chart, one stranded fisherman
//   H11 the diver's map       five sunken crates under ROUTES 124, 126 and 127
//   H12 the fishing derby     one species, one sea route a week, measured in DEWFORD
//   H13 PEEKO's flight        follow the WINGULL down two beaches (hoenn_lights.c)
//   H14 one more sail         three parts, a storm, and MR. BRINEY's boat route
//   H15 PACIFIDLOG adrift     three rafts the storm tore loose
//   H16 salvage rights        CAPT. STERN's sub, in three pieces on the seafloor
//   H17 the last passenger    a name from the S.S. CACTUS's list, read to a DUSKULL
//
// They hang together: H16's rudder is part of H14's boat, H14's storm sets off
// H15, H10's fisherman goes home on H14's boat and joins H12's derby, and H16's
// log names the ship H17 is about. No story waits on another's end otherwise.
//
// HoennUpdateStoriesSea() runs on every map load, like the other stories: it
// decides who stands where. Most of these people are only somewhere for a short
// while, so their hide flags are FLAG_TEMP_* (constants/hoenn_events_2_3.h says
// how those are shared out) and are worked out again on every load.
//
// Scenes are in data/scripts/hoenn_stories_sea.inc.
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "hoenn.h"
#include "hoenn_cruise.h"
#include "hoenn_time.h"
#include "data.h"
#include "item.h"
#include "overworld.h"
#include "pokemon.h"
#include "pokemon_size_record.h"
#include "region_map.h"
#include "script.h"
#include "string_util.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/hoenn_custom.h"
#include "constants/hoenn_events.h"
#include "constants/hoenn_events_2_1.h"
#include "constants/hoenn_events_2_3.h"
#include "constants/hoenn_phone.h"
#include "constants/items.h"
#include "constants/map_event_ids.h"
#include "constants/map_groups.h"
#include "constants/opponents.h"
#include "constants/vars.h"

#if IS_HNS

#define ON_MAP(map) (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(map) && gSaveBlock1Ptr->location.mapNum == MAP_NUM(map))

static void FlagSetTo(u16 flag, bool32 set)
{
    if (set)
        FlagSet(flag);
    else
        FlagClear(flag);
}

// ---- Trainers -------------------------------------------------------------

// The kid on H15's third raft is the only trainer here (LATE_TRAINERS).
bool32 HoennIsSeaStoryTrainer(const struct Trainer *trainer)
{
    return GetTrainerStructFromId(TRAINER_CINDY_3) == trainer;
}

// ---- H13, H14: MR. BRINEY and his boat ---------------------------------------
//
// Emerald moved BRINEY with scripts that walked his boat across four connected
// maps, and its lines are about a LETTER and DEVON's GOODS that nobody hands you
// here. He's ours now: VAR_BRINEY_LOCATION says which of four stops he's at, the
// update puts him and his boat there, and a trip is a few shots of the boat at
// sea with the S.S. TIDAL's voyage engine (src/hoenn_cruise.c).
//
// Until the voyage (FLAG_HOENN_SAIL_DONE) he only runs between his cottage and
// DEWFORD, and he sails home once you've left him there. After it he works all
// four stops, and is at whichever one you come to.

static const struct CruiseShot sBrineyStops[] = {
    [HOENN_BRINEY_AT_HOME - 1]       = {MAP_ROUTE104_MR_BRINEYS_HOUSE,  5,  4, 0, 0, 0, 0, HOENN_CRUISE_SHOT_BRINEY},
    [HOENN_BRINEY_AT_DEWFORD - 1]    = {MAP_DEWFORD_TOWN,              11,  9, 0, 0, 0, 0, HOENN_CRUISE_SHOT_BRINEY},
    [HOENN_BRINEY_AT_SLATEPORT - 1]  = {MAP_ROUTE109,                  20, 24, 0, 0, 0, 0, HOENN_CRUISE_SHOT_BRINEY},
    [HOENN_BRINEY_AT_PACIFIDLOG - 1] = {MAP_PACIFIDLOG_TOWN,            8, 27, 0, 0, 0, 0, HOENN_CRUISE_SHOT_BRINEY},
};
#define BRINEY_STOPS ARRAY_COUNT(sBrineyStops)

// The sea between one stop and the next, sailed either way.
static const struct CruiseShot sBrineyLegs[BRINEY_STOPS - 1][2] = {
    {{MAP_ROUTE105, 21, 28, 24, 20, DIR_SOUTH, 17, HOENN_CRUISE_SHOT_PASS},
     {MAP_ROUTE105, 21, 28, 24, 36, DIR_NORTH, 17, HOENN_CRUISE_SHOT_PASS}},
    {{MAP_ROUTE107, 24,  7, 14,  9, DIR_EAST,  21, HOENN_CRUISE_SHOT_PASS},
     {MAP_ROUTE107, 24,  7, 34,  9, DIR_WEST,  21, HOENN_CRUISE_SHOT_PASS}},
    {{MAP_ROUTE134, 40, 18, 30, 20, DIR_EAST,  21, HOENN_CRUISE_SHOT_PASS},
     {MAP_ROUTE134, 40, 18, 50, 20, DIR_WEST,  21, HOENN_CRUISE_SHOT_PASS}},
};

// H14's voyage: the same three, then ROUTE 132 in the storm. That one is sailed in
// two halves of `tiles` each, with the storm's scene (BrineyStorm) between them.
static const struct CruiseShot sBrineyStormShot = {MAP_ROUTE132, 40, 19, 30, 18, DIR_EAST, 11, HOENN_CRUISE_SHOT_STORM};

// For the voyage engine: shot `n` (from 0) of one of BRINEY's trips.
const struct CruiseShot *HoennBrineyShot(u32 trip, u32 n)
{
    u32 from, to, legs;

    if (trip == HOENN_CRUISE_BRINEY_STORM)
    {
        if (n < BRINEY_STOPS - 1)
            return &sBrineyLegs[n][0];
        if (n == BRINEY_STOPS - 1)
            return &sBrineyStormShot;
        return n == BRINEY_STOPS ? &sBrineyStops[HOENN_BRINEY_AT_PACIFIDLOG - 1] : NULL;
    }
    if (trip < HOENN_CRUISE_BRINEY_FIRST || trip >= HOENN_CRUISE_BRINEY_FIRST + BRINEY_STOPS * BRINEY_STOPS)
        return NULL;
    from = (trip - HOENN_CRUISE_BRINEY_FIRST) / BRINEY_STOPS;
    to = (trip - HOENN_CRUISE_BRINEY_FIRST) % BRINEY_STOPS;
    legs = from < to ? to - from : from - to;
    if (n < legs)
        return from < to ? &sBrineyLegs[from + n][0] : &sBrineyLegs[from - 1 - n][1];
    return n == legs ? &sBrineyStops[to] : NULL;
}

static const u8 *const sBrineyStopNames[BRINEY_STOPS] = {
    [HOENN_BRINEY_AT_HOME - 1]       = COMPOUND_STRING("ROUTE 104"),
    [HOENN_BRINEY_AT_DEWFORD - 1]    = COMPOUND_STRING("DEWFORD TOWN"),
    [HOENN_BRINEY_AT_SLATEPORT - 1]  = COMPOUND_STRING("SLATEPORT CITY"),
    [HOENN_BRINEY_AT_PACIFIDLOG - 1] = COMPOUND_STRING("PACIFIDLOG TOWN"),
};

// STR_VAR_1 = the stop BRINEY is at.
void HoennBrineyBufferStop(void)
{
    u32 at = VarGet(VAR_BRINEY_LOCATION) - 1;

    StringCopy(gStringVar1, sBrineyStopNames[at < BRINEY_STOPS ? at : 0]);
}

// special HoennBrineySail (then waitstate): VAR_0x8005 = the stop to sail to
// (HOENN_BRINEY_AT_*), or 0 for H14's voyage. He's there from now on.
void HoennBrineySail(void)
{
    u32 from = VarGet(VAR_BRINEY_LOCATION) - 1, to = gSpecialVar_0x8005 - 1, trip;

    if (gSpecialVar_0x8005 == 0)
    {
        trip = HOENN_CRUISE_BRINEY_STORM;
        to = HOENN_BRINEY_AT_PACIFIDLOG - 1;
    }
    else
    {
        if (from >= BRINEY_STOPS)
            from = 0;
        trip = HOENN_CRUISE_BRINEY_FIRST + from * BRINEY_STOPS + to;
    }
    VarSet(VAR_BRINEY_LOCATION, to + 1);
    VarSet(VAR_HOENN_CRUISE_SCENE, (trip << 4) | 1);
    HoennCruiseWarpToShot(HoennBrineyShot(trip, 0));
}

static void UpdateBriney(void)
{
    bool32 route = FlagGet(FLAG_HOENN_SAIL_DONE);
    u32 at = VarGet(VAR_BRINEY_LOCATION);

    if (ON_MAP(MAP_ROUTE104) || ON_MAP(MAP_ROUTE104_MR_BRINEYS_HOUSE) || at < HOENN_BRINEY_AT_HOME || at > HOENN_BRINEY_AT_PACIFIDLOG)
        at = HOENN_BRINEY_AT_HOME;
    else if (route && ON_MAP(MAP_DEWFORD_TOWN))
        at = HOENN_BRINEY_AT_DEWFORD;
    else if (route && ON_MAP(MAP_ROUTE109))
        at = HOENN_BRINEY_AT_SLATEPORT;
    else if (route && ON_MAP(MAP_PACIFIDLOG_TOWN))
        at = HOENN_BRINEY_AT_PACIFIDLOG;
    VarSet(VAR_BRINEY_LOCATION, at);

    FlagSet(FLAG_HIDE_ROUTE_104_MR_BRINEY); // Emerald's boarding scene: he's in his cottage
    FlagSetTo(FLAG_HIDE_ROUTE_104_MR_BRINEY_BOAT, at != HOENN_BRINEY_AT_HOME);
    FlagSetTo(FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY, at != HOENN_BRINEY_AT_HOME);
    // Both WINGULL, once H13 is done. They sail with him.
    FlagSetTo(FLAG_HIDE_BRINEYS_HOUSE_PEEKO, at != HOENN_BRINEY_AT_HOME || !FlagGet(FLAG_HOENN_PEEKO_DONE));
    FlagSetTo(FLAG_HIDE_MR_BRINEY_DEWFORD_TOWN, at != HOENN_BRINEY_AT_DEWFORD);
    FlagSetTo(FLAG_HIDE_MR_BRINEY_BOAT_DEWFORD_TOWN, at != HOENN_BRINEY_AT_DEWFORD);
    FlagSetTo(FLAG_HIDE_ROUTE_109_MR_BRINEY, at != HOENN_BRINEY_AT_SLATEPORT);
    FlagSetTo(FLAG_HIDE_ROUTE_109_MR_BRINEY_BOAT, at != HOENN_BRINEY_AT_SLATEPORT);
    if (ON_MAP(MAP_PACIFIDLOG_TOWN))
        FlagSetTo(FLAG_HOENN_SEA_HIDE_BRINEY_PACIFIDLOG, at != HOENN_BRINEY_AT_PACIFIDLOG);
}

// ---- H15: the drifting rafts -------------------------------------------------
//
// PACIFIDLOG and ROUTES 131 and 132 share a tileset, so a drifting raft is
// PACIFIDLOG's own deck, two tiles wide, painted onto the water when the map
// loads. Nobody can step on it: you talk to its people from your Pokémon, so
// you're never standing on a raft that's towed away under you. The deck's four
// tiles are elevation 0, which is what lets someone surfing talk to them.

struct DriftingRaft
{
    u16 map;
    u8 x, y; // its top left tile
    u16 flag; // set once it's tied up in town again
};

static const struct DriftingRaft sRafts[] = {
    {MAP_ROUTE131, 15, 22, FLAG_HOENN_RAFT_AZURILL},
    {MAP_ROUTE131, 37, 25, FLAG_HOENN_RAFT_FISHER},
    {MAP_ROUTE132, 60, 18, FLAG_HOENN_RAFT_KID},
};

#define RAFT_WATER(tile) ((tile) | (1 << MAPGRID_ELEVATION_SHIFT))
#define RAFT_DECK(tile)  ((tile) | (1 << MAPGRID_COLLISION_SHIFT))

static const u16 sRaftBlocks[4][2] = {
    {RAFT_WATER(0x208), RAFT_WATER(0x20C)},
    {RAFT_DECK(0x210), RAFT_DECK(0x214)},
    {RAFT_DECK(0x220), RAFT_DECK(0x224)},
    {RAFT_WATER(0x228), RAFT_WATER(0x22C)},
};

static bool32 RaftAdrift(const struct DriftingRaft *raft)
{
    return FlagGet(FLAG_HOENN_SAIL_DONE) && !FlagGet(raft->flag);
}

// special HoennSeaMapOnLoad: ROUTES 131 and 132, MAP_SCRIPT_ON_LOAD, and again
// after a raft is towed home (then DrawWholeMapView): paints each raft that's
// adrift, and puts the map's own water back where one no longer is.
void HoennSeaMapOnLoad(void)
{
    u32 i, x, y;

    for (i = 0; i < ARRAY_COUNT(sRafts); i++)
    {
        const struct DriftingRaft *raft = &sRafts[i];

        if (raft->map != ((gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum))
            continue;
        for (y = 0; y < 4; y++)
        {
            for (x = 0; x < 2; x++)
            {
                u32 mapX = raft->x + x, mapY = raft->y + y;
                u16 block = RaftAdrift(raft) ? sRaftBlocks[y][x]
                                             : gMapHeader.mapLayout->map[mapY * gMapHeader.mapLayout->width + mapX];

                MapGridSetMetatileEntryAt(mapX + MAP_OFFSET, mapY + MAP_OFFSET, block);
            }
        }
    }
}

// specialvar VAR_RESULT, HoennRaftsHome: how many of the three are tied up again.
u16 HoennRaftsHome(void)
{
    u32 i, home = 0;

    for (i = 0; i < ARRAY_COUNT(sRafts); i++)
        home += FlagGet(sRafts[i].flag) ? 1 : 0;
    return home;
}

// ---- H10 and H11 --------------------------------------------------------------

// specialvar VAR_RESULT, HoennNotesFound: how many of the five bottles you've read.
u16 HoennNotesFound(void)
{
    u32 i, found = 0;

    for (i = 0; i < HOENN_NOTE_COUNT; i++)
        found += FlagGet(FLAG_HOENN_NOTE_1 + i) ? 1 : 0;
    return found;
}

// specialvar VAR_RESULT, HoennCratesFound: how many of the map's five crates you've opened.
u16 HoennCratesFound(void)
{
    u32 i, found = 0;

    for (i = 0; i < HOENN_CRATE_COUNT; i++)
        found += FlagGet(FLAG_HOENN_CRATE_1 + i) ? 1 : 0;
    return found;
}

// ---- H12: the fishing derby ----------------------------------------------------
//
// Each week has a species and the sea route it must come from. A Pokémon's size
// is Emerald's SEEDOT and LOTAD measure (src/pokemon_size_record.c): a number
// made from its IVs and personality, so it never changes and a wild one is as
// likely to be any size. The mark to beat is the size only a third of them reach.

#define DERBY_MARK_HASH 43690 // two thirds of the way through 0-65535

static const struct { u16 species; u16 map; } sDerbyWeeks[] = {
    {SPECIES_WAILMER,   MAP_ROUTE107},
    {SPECIES_TENTACOOL, MAP_ROUTE108},
    {SPECIES_SHARPEDO,  MAP_ROUTE124},
    {SPECIES_PELIPPER,  MAP_ROUTE106},
    {SPECIES_LUVDISC,   MAP_ROUTE128},
    {SPECIES_MAGIKARP,  MAP_ROUTE109},
    {SPECIES_HORSEA,    MAP_ROUTE133},
    {SPECIES_CORSOLA,   MAP_ROUTE128},
    {SPECIES_WINGULL,   MAP_ROUTE105},
};

static const u16 sDerbyPrizes[] = {ITEM_BIG_PEARL, ITEM_DAMP_ROCK, ITEM_STAR_PIECE, ITEM_HEAT_ROCK, ITEM_PEARL_STRING};

static u32 DerbyWeek(void)
{
    return VarGet(VAR_HOENN_WEEK_SEEN) % ARRAY_COUNT(sDerbyWeeks);
}

static mapsec_u16_t DerbyMapSec(void)
{
    u16 map = sDerbyWeeks[DerbyWeek()].map;

    return Overworld_GetMapHeaderByGroupAndId(map >> 8, map & 0xFF)->regionMapSectionId;
}

// special HoennDerbyTarget: STR_VAR_1 = this week's species, STR_VAR_2 = its sea
// route, STR_VAR_3 = the size to beat, VAR_0x8006 = this week's prize.
void HoennDerbyTarget(void)
{
    u16 species = sDerbyWeeks[DerbyWeek()].species;

    StringCopy(gStringVar1, GetSpeciesName(species));
    GetMapNameGeneric(gStringVar2, DerbyMapSec());
    HoennFormatMonSize(gStringVar3, HoennMonSizeFromHash(species, DERBY_MARK_HASH));
    gSpecialVar_0x8006 = sDerbyPrizes[VarGet(VAR_HOENN_WEEK_SEEN) % ARRAY_COUNT(sDerbyPrizes)];
}

// specialvar VAR_RESULT, HoennDerbyJudge: the party Pokémon in VAR_0x8004.
// 0 another species, 1 not caught on this week's route, 2 too small, 3 it wins.
// From 2 on, STR_VAR_2 = its size (STR_VAR_1 and _3 as HoennDerbyTarget).
u16 HoennDerbyJudge(void)
{
    struct Pokemon *mon = &gPlayerParty[gSpecialVar_0x8004];
    u16 species = sDerbyWeeks[DerbyWeek()].species;
    u32 size;

    HoennDerbyTarget();
    if (gSpecialVar_0x8004 >= PARTY_SIZE || GetMonData(mon, MON_DATA_SPECIES_OR_EGG) != species)
        return 0;
    if (GetMonData(mon, MON_DATA_MET_LOCATION) != DerbyMapSec())
        return 1;
    size = HoennMonSize(&mon->box);
    HoennFormatMonSize(gStringVar2, size);
    // Compared as they're shown, in tenths of a meter: "0.9 m" never loses to "0.9 m".
    return size / 100 >= HoennMonSizeFromHash(species, DERBY_MARK_HASH) / 100 ? 3 : 2;
}

// ---- Map loads ------------------------------------------------------------------

void HoennUpdateStoriesSea(void)
{
    u32 i;

    UpdateBriney();

    if (ON_MAP(MAP_ROUTE104))
    {
        // H13: PEEKO waits on the beach below the cottage, until it flies south.
        FlagSetTo(FLAG_HOENN_SEA_HIDE_PEEKO_104, !FlagGet(FLAG_HOENN_PEEKO_TOLD) || FlagGet(FLAG_HOENN_PEEKO_104)
                                                 || FlagGet(FLAG_HOENN_PEEKO_FOUND));
        VarSet(VAR_TEMP_A, 0); // the trail's stop: the map's templates start over on every load, so it does too
    }
    if (ON_MAP(MAP_ROUTE106))
    {
        FlagSetTo(FLAG_HOENN_SEA_HIDE_PEEKO_106, !FlagGet(FLAG_HOENN_PEEKO_104) || FlagGet(FLAG_HOENN_PEEKO_106)
                                                 || FlagGet(FLAG_HOENN_PEEKO_FOUND));
        VarSet(VAR_TEMP_B, 0);
    }
    if (ON_MAP(MAP_DEWFORD_TOWN))
    {
        // The nest is empty again once BRINEY has them both.
        FlagSetTo(FLAG_HOENN_SEA_HIDE_NEST, !FlagGet(FLAG_HOENN_PEEKO_106) || FlagGet(FLAG_HOENN_PEEKO_DONE));
        FlagSetTo(FLAG_HOENN_SEA_HIDE_CASTAWAY_HOME, !FlagGet(FLAG_HOENN_CASTAWAY_DONE));
    }
    if (ON_MAP(MAP_ROUTE131))
    {
        FlagSetTo(FLAG_HOENN_SEA_HIDE_RAFT_1, !RaftAdrift(&sRafts[0]));
        FlagSetTo(FLAG_HOENN_SEA_HIDE_RAFT_2, !RaftAdrift(&sRafts[1]));
        FlagSetTo(FLAG_HOENN_SEA_HIDE_ROD, !RaftAdrift(&sRafts[1]) || FlagGet(FLAG_HOENN_RAFT_ROD));
        FlagSetTo(FLAG_HOENN_SEA_HIDE_CASTAWAY, FlagGet(FLAG_HOENN_CASTAWAY_DONE));
    }
    if (ON_MAP(MAP_ROUTE132))
        FlagSetTo(FLAG_HOENN_SEA_HIDE_RAFT_3, !RaftAdrift(&sRafts[2]));
    if (ON_MAP(MAP_PACIFIDLOG_TOWN))
        FlagSetTo(FLAG_HOENN_SEA_HIDE_RAFT_HOME, !FlagGet(FLAG_HOENN_RAFT_AZURILL));
    if (ON_MAP(MAP_ROUTE128))
        FlagSetTo(FLAG_HOENN_SEA_HIDE_AQUA_DIVER, !FlagGet(FLAG_HOENN_SALVAGE_TOLD) || FlagGet(FLAG_HOENN_SALVAGE_DONE));
    if (ON_MAP(MAP_UNDERWATER_ROUTE128))
    {
        FlagSetTo(FLAG_HOENN_SEA_HIDE_PLATE, !FlagGet(FLAG_HOENN_SALVAGE_TOLD) || FlagGet(FLAG_HOENN_SALVAGE_PLATE));
        FlagSetTo(FLAG_HOENN_SEA_HIDE_ENGINE, !FlagGet(FLAG_HOENN_SALVAGE_TOLD) || FlagGet(FLAG_HOENN_SALVAGE_ENGINE));
    }
    if (ON_MAP(MAP_UNDERWATER_ROUTE124) || ON_MAP(MAP_UNDERWATER_ROUTE126) || ON_MAP(MAP_UNDERWATER_ROUTE127))
    {
        for (i = 0; i < HOENN_CRATE_COUNT; i++)
            FlagSetTo(FLAG_HOENN_SEA_HIDE_CRATE_1 + i, !FlagGet(FLAG_HOENN_DIVE_MAP) || FlagGet(FLAG_HOENN_CRATE_1 + i));
    }
    if (ON_MAP(MAP_PETALBURG_WOODS))
        FlagSetTo(FLAG_HOENN_SEA_HIDE_TIMBER, !FlagGet(FLAG_HOENN_SAIL_TOLD) || FlagGet(FLAG_HOENN_SAIL_TIMBER));
    if (ON_MAP(MAP_ABANDONED_SHIP_DECK))
        FlagSetTo(FLAG_HOENN_SEA_HIDE_DUSKULL, !HoennStoryIsNight() || FlagGet(FLAG_HOENN_PASSENGER_BELL));
}

// ---- Event calls (from HoennStoriesDueCall, src/hoenn_stories.c) -------------------

u16 HoennSeaDueCall(void)
{
    if (!FlagGet(FLAG_HOENN_BM_PHONE))
        return HOENN_CALL_NONE;
    if (FlagGet(FLAG_VISITED_DEWFORD_TOWN) && !FlagGet(FLAG_HOENN_PEEKO_TOLD) && !FlagGet(FLAG_HOENN_CALL_PEEKO))
        return HOENN_CALL_PEEKO;
    if (FlagGet(FLAG_HOENN_SAIL_DONE) && !FlagGet(FLAG_HOENN_RAFTS_DONE) && !FlagGet(FLAG_HOENN_CALL_SAIL))
        return HOENN_CALL_SAIL;
    if (HoennNotesFound() != 0 && HoennNotesFound() < HOENN_NOTE_COUNT && !FlagGet(FLAG_HOENN_CASTAWAY_DONE) && !FlagGet(FLAG_HOENN_CALL_BOTTLE))
        return HOENN_CALL_BOTTLE;
    if (FlagGet(FLAG_HOENN_SALVAGE_DONE) && !FlagGet(FLAG_HOENN_PASSENGER_READ) && !FlagGet(FLAG_HOENN_CALL_LIST))
        return HOENN_CALL_LIST;
    return HOENN_CALL_NONE;
}

#endif // IS_HNS
