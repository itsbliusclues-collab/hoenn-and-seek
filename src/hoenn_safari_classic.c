// Hoenn & Seek 2.3: the classic Safari Zones (Dec 10, Aidan).
// Design: hoenn-docs/safari-rework.md; scripts: data/scripts/hoenn_safari_classic.inc.
//
// BAOBA's quest. He asks to see one Pokémon caught in each area of his old
// FUCHSIA SAFARI ZONE, in order: BEACH, BRUSH, MOUNTAIN, CAVE
// (VAR_BAOBA_QUEST_STATE 1-4). HnS's ScrCmd_baobacheckmon (src/scrcmd.c) asked
// for DEVON's HOENN species instead; it's left in place, unused.
//
// A Pokémon counts for an area when it was met in the FUCHSIA SAFARI ZONE's map
// section (every area shares MAPSEC_FUCHSIA_CITY, so the section alone can't
// tell the areas apart) and its species, or the species it evolved from, is on
// that area's wild table (src/data/wild_encounters.json, the four
// MAP_FUCHSIA_CITY_SAFARI_ZONE_*_HNS entries). An evolved catch still counts.
// The lists overlap where the tables do (NIDORINO lives on the BEACH and the
// MOUNTAIN), which only makes BAOBA easier to please.

#include "global.h"
#include "event_data.h"
#include "pokemon.h"
#include "string_util.h"
#include "constants/region_map_sections.h"
#include "constants/species.h"

// The four areas, in VAR_BAOBA_QUEST_STATE order (1-4).
enum {
    AREA_BEACH = 1,
    AREA_BRUSH,
    AREA_MOUNTAIN,
    AREA_CAVE,
};

static const u16 sBeach[] = {
    SPECIES_NIDORAN_F, SPECIES_NIDORAN_M, SPECIES_DODUO, SPECIES_EXEGGCUTE,
    SPECIES_VENONAT, SPECIES_PSYDUCK, SPECIES_CHANSEY, SPECIES_TAUROS,
    SPECIES_TENTACOOL, SPECIES_SLOWPOKE, SPECIES_MAGIKARP, SPECIES_GOLDEEN,
    SPECIES_KRABBY, SPECIES_DRATINI, SPECIES_NONE,
};

static const u16 sBrush[] = {
    SPECIES_PARAS, SPECIES_VENONAT, SPECIES_EXEGGCUTE, SPECIES_SCYTHER,
    SPECIES_PINSIR, SPECIES_TANGELA, SPECIES_KANGASKHAN, SPECIES_LICKITUNG,
    SPECIES_CHANSEY, SPECIES_NONE,
};

static const u16 sMountain[] = {
    SPECIES_RHYHORN, SPECIES_CUBONE, SPECIES_TAUROS, SPECIES_DODUO,
    SPECIES_NIDORAN_F, SPECIES_NIDORAN_M, SPECIES_KANGASKHAN, SPECIES_CHANSEY,
    SPECIES_PSYDUCK, SPECIES_POLIWAG, SPECIES_GOLDEEN, SPECIES_MAGIKARP,
    SPECIES_DRATINI, SPECIES_NONE,
};

static const u16 sCave[] = {
    SPECIES_ZUBAT, SPECIES_GEODUDE, SPECIES_CUBONE, SPECIES_ONIX,
    SPECIES_MACHOP, SPECIES_RHYHORN, SPECIES_SLOWPOKE, SPECIES_PSYDUCK,
    SPECIES_SEEL, SPECIES_MAGIKARP, SPECIES_GOLDEEN, SPECIES_HORSEA,
    SPECIES_DRATINI, SPECIES_NONE,
};

static const u16 *const sAreaSpecies[] = {
    [AREA_BEACH] = sBeach,
    [AREA_BRUSH] = sBrush,
    [AREA_MOUNTAIN] = sMountain,
    [AREA_CAVE] = sCave,
};

static const u8 sText_Beach[] = _("BEACH");
static const u8 sText_Brush[] = _("BRUSH");
static const u8 sText_Mountain[] = _("MOUNTAIN");
static const u8 sText_Cave[] = _("CAVE");

static const u8 *const sAreaNames[] = {
    [AREA_BEACH] = sText_Beach,
    [AREA_BRUSH] = sText_Brush,
    [AREA_MOUNTAIN] = sText_Mountain,
    [AREA_CAVE] = sText_Cave,
};

// Walks a species back to the first stage of its family (BLISSEY -> CHANSEY
// -> ... ; HAPPINY is a baby, so CHANSEY's own entry also matches).
static bool32 InArea(u16 species, const u16 *list)
{
    u32 steps;

    for (steps = 0; steps < 4 && species != SPECIES_NONE; steps++)
    {
        const u16 *s;
        for (s = list; *s != SPECIES_NONE; s++)
        {
            if (*s == species)
                return TRUE;
        }
        species = GetSpeciesPreEvolution(species);
    }
    return FALSE;
}

// special HoennSafariBaobaAreaName: VAR_0x8005 = area (1-4) -> STR_VAR_1.
void HoennSafariBaobaAreaName(void)
{
    u16 area = VarGet(VAR_0x8005);

    if (area < AREA_BEACH || area > AREA_CAVE)
        area = AREA_BEACH;
    StringCopy(gStringVar1, sAreaNames[area]);
}

// specialvar VAR_RESULT, HoennSafariBaobaCheck: VAR_0x8004 = party slot (from
// ChoosePartyMon), VAR_0x8005 = area (1-4). TRUE if that Pokémon was caught
// in that area of the FUCHSIA SAFARI ZONE. Eggs never count.
u16 HoennSafariBaobaCheck(void)
{
    u16 slot = VarGet(VAR_0x8004);
    u16 area = VarGet(VAR_0x8005);
    struct Pokemon *mon;

    if (slot >= PARTY_SIZE || area < AREA_BEACH || area > AREA_CAVE)
        return FALSE;
    mon = &gPlayerParty[slot];
    if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
        return FALSE;
    if (GetMonData(mon, MON_DATA_MET_LOCATION) != MAPSEC_FUCHSIA_CITY)
        return FALSE;
    return InArea(GetMonData(mon, MON_DATA_SPECIES), sAreaSpecies[area]);
}
