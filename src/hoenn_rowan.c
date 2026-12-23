// Hoenn & Seek (Dec 21): PROF. ROWAN, LUCAS and DAWN, the Sinnoh visitors'
// tour of the professors (hoenn-docs/sinnoh-cameos-plan.md, "LUCAS + DAWN"
// and "PROF. ROWAN").
//
// ROWAN, SINNOH's evolution professor, gruff and few-worded in both the games
// and the anime, tours ELM's, OAK's and BIRCH's labs with his two assistants,
// one region at a time:
//   ELM's lab    once you're JOHTO CHAMPION
//   OAK's lab    once you're KANTO CHAMPION and the JOHTO visit is done
//   BIRCH's lab  once WALLACE is beaten and the KANTO visit is done
// In each lab LUCAS (calm, studious) battles you for ROWAN's test, then asks to
// see an evolution of the lab's kind (friendship in JOHTO, trading in KANTO,
// the newer evolutions in HOENN), and gives an item that helps with it. DAWN
// ("No need to worry!") cheers you both on. After the third, ROWAN gives an
// EVERSTONE and a DAWN STONE, and DAWN stays behind in HOENN for the contests:
// visitor 15 in LILYCOVE's CONTEST LOBBY (src/hoenn_visitors.c).
//
// State: VAR_HOENN_ROWAN (constants/hoenn_events_sinnoh.h), a bit per test, a
// bit per evolution seen and one for the gift. HoennUpdateRowan() decides the
// three labs' hide flags on every map load (after HoennUpdateBarry). Scripts
// and every line are in data/scripts/hoenn_rowan.inc.

#include "global.h"
#include "event_data.h"
#include "hoenn.h"
#include "battle.h"
#include "data.h"
#include "pokemon.h"
#include "string_util.h"
#include "constants/battle.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/opponents.h"
#include "constants/species.h"
#include "constants/hoenn_events_sinnoh.h"

#define LABS 3

struct HoennRowanLab
{
    u16 trainerId;   // LUCAS's battle
    u16 hideFlag;    // the trio in this lab
    u16 rewardItem;  // LUCAS's item for the evolution
    const u16 *species; // what he wants to see, SPECIES_NONE-ended
};

// JOHTO: evolutions by friendship (ELM studies how POKéMON bond).
static const u16 sFriendship[] = {
    SPECIES_CROBAT, SPECIES_ESPEON, SPECIES_UMBREON, SPECIES_BLISSEY, SPECIES_TOGETIC,
    SPECIES_TOGEKISS, SPECIES_LUCARIO, SPECIES_PICHU, SPECIES_CLEFFA, SPECIES_IGGLYBUFF,
    SPECIES_AZURILL, SPECIES_BUDEW, SPECIES_CHINGLING, SPECIES_MUNCHLAX, SPECIES_RIOLU, SPECIES_NONE,
};
// KANTO: evolutions by trading (OAK's lab is where trading was studied first).
static const u16 sTrade[] = {
    SPECIES_ALAKAZAM, SPECIES_MACHAMP, SPECIES_GOLEM, SPECIES_GENGAR, SPECIES_STEELIX,
    SPECIES_SCIZOR, SPECIES_KINGDRA, SPECIES_SLOWKING, SPECIES_POLITOED, SPECIES_PORYGON2,
    SPECIES_HUNTAIL, SPECIES_GOREBYSS, SPECIES_RHYPERIOR, SPECIES_ELECTIVIRE, SPECIES_MAGMORTAR,
    SPECIES_PORYGON_Z, SPECIES_DUSKNOIR, SPECIES_NONE,
};
// HOENN: the evolutions found since SINNOH's (ROWAN's own field).
static const u16 sSinnoh[] = {
    SPECIES_TOGEKISS, SPECIES_MAMOSWINE, SPECIES_GLISCOR, SPECIES_WEAVILE, SPECIES_HONCHKROW,
    SPECIES_MISMAGIUS, SPECIES_RHYPERIOR, SPECIES_ELECTIVIRE, SPECIES_MAGMORTAR, SPECIES_LEAFEON,
    SPECIES_GLACEON, SPECIES_GALLADE, SPECIES_FROSLASS, SPECIES_DUSKNOIR, SPECIES_PROBOPASS,
    SPECIES_MAGNEZONE, SPECIES_LICKILICKY, SPECIES_TANGROWTH, SPECIES_YANMEGA, SPECIES_AMBIPOM,
    SPECIES_PORYGON_Z, SPECIES_ROSERADE, SPECIES_NONE,
};

static const struct HoennRowanLab sLabs[LABS] =
{
    [HOENN_ROWAN_JOHTO] = { TRAINER_CATHERINE_2, FLAG_HOENN_HIDE_ROWAN_JOHTO, ITEM_SOOTHE_BELL, sFriendship },
    [HOENN_ROWAN_KANTO] = { TRAINER_CATHERINE_3, FLAG_HOENN_HIDE_ROWAN_KANTO, ITEM_METAL_COAT, sTrade },
    [HOENN_ROWAN_HOENN] = { TRAINER_CATHERINE_4, FLAG_HOENN_HIDE_ROWAN_HOENN, ITEM_RAZOR_FANG, sSinnoh },
};

static bool32 LabDone(u32 state, u32 lab)
{
    u32 bits = HOENN_ROWAN_TEST(lab) | HOENN_ROWAN_SHOWN(lab);

    return (state & bits) == bits;
}

static void SetHidden(u32 flag, bool32 hidden)
{
    if (hidden)
        FlagSet(flag);
    else
        FlagClear(flag);
}

// Every map load (from HoennUpdateVisitors, after HoennUpdateBarry). The trio
// is in one lab at a time; in BIRCH's lab they stay until ROWAN's gift.
void HoennUpdateRowan(void)
{
    u32 state = VarGet(VAR_HOENN_ROWAN);
    bool32 johto = LabDone(state, HOENN_ROWAN_JOHTO);
    bool32 kanto = LabDone(state, HOENN_ROWAN_KANTO);

    SetHidden(FLAG_HOENN_HIDE_ROWAN_JOHTO, !FlagGet(FLAG_SYS_GAME_CLEAR) || johto);
    SetHidden(FLAG_HOENN_HIDE_ROWAN_KANTO, !FlagGet(FLAG_IS_KANTO_CHAMPION) || !johto || kanto);
    SetHidden(FLAG_HOENN_HIDE_ROWAN_HOENN, !FlagGet(FLAG_HOENN_STAMP_WALLACE) || !kanto
                                           || (state & HOENN_ROWAN_GIFT));
    // DAWN stays in HOENN once the tour is over (her visitor row decides the hours).
    if (!(state & HOENN_ROWAN_GIFT))
        FlagSet(FLAG_HOENN_HIDE_VISITOR_DAWN);
    // Two of LILYCOVE's lobby twins step out while DAWN is in (check_screens' EXCLUSIVE).
    SetHidden(FLAG_HOENN_VISITOR_LILYCOVE_LOBBY_AWAY, !FlagGet(FLAG_HOENN_HIDE_VISITOR_DAWN));
}

// src/hoenn_visitors.c: LUCAS's battles use the progress ladder too.
bool32 HoennIsRowanTrainer(const struct Trainer *trainer)
{
    u32 i;

    for (i = 0; i < LABS; i++)
        if (GetTrainerStructFromId(sLabs[i].trainerId) == trainer)
            return TRUE;
    return FALSE;
}

// specialvar VAR_RESULT, HoennRowanLabState (VAR_0x8004 = lab):
//   0 LUCAS's test to do, 1 the evolution to show, 2 this lab done.
u16 HoennRowanLabState(void)
{
    u32 lab = VarGet(VAR_0x8004), state = VarGet(VAR_HOENN_ROWAN);

    if (lab >= LABS)
        return 2;
    if (!(state & HOENN_ROWAN_TEST(lab)))
        return 0;
    if (!(state & HOENN_ROWAN_SHOWN(lab)))
        return 1;
    return 2;
}

// specialvar VAR_RESULT, HoennRowanTourState: 0 not finished, 1 ROWAN's gift
// is ready (all three labs done), 2 the gift was given.
u16 HoennRowanTourState(void)
{
    u32 state = VarGet(VAR_HOENN_ROWAN), lab;

    if (state & HOENN_ROWAN_GIFT)
        return 2;
    for (lab = 0; lab < LABS; lab++)
        if (!LabDone(state, lab))
            return 0;
    return 1;
}

// specialvar VAR_RESULT, HoennLucasTestWon (VAR_0x8004 = lab, after the battle):
// TRUE on a win, which records the test.
u16 HoennLucasTestWon(void)
{
    u32 lab = VarGet(VAR_0x8004);

    if (lab >= LABS || gBattleOutcome != B_OUTCOME_WON)
        return FALSE;
    VarSet(VAR_HOENN_ROWAN, VarGet(VAR_HOENN_ROWAN) | HOENN_ROWAN_TEST(lab));
    return TRUE;
}

// Does it evolve straight into one of the lab's Pokémon?
static bool32 WouldEvolveInto(u32 species, const u16 *wanted)
{
    const struct Evolution *evos = GetSpeciesEvolutions(species);
    u32 i, j;

    if (evos == NULL)
        return FALSE;
    for (i = 0; evos[i].method != EVOLUTIONS_END; i++)
        for (j = 0; wanted[j] != SPECIES_NONE; j++)
            if (evos[i].targetSpecies == wanted[j])
                return TRUE;
    return FALSE;
}

// specialvar VAR_RESULT, HoennLucasEvoLimited: the EVO LIMIT setting is on, so the player's
// Pokémon may not be able to evolve. LUCAS then also takes one that would have.
u16 HoennLucasEvoLimited(void)
{
    return gSaveBlock3Ptr->challengeSettings.tx_Challenges_EvoLimit != 0;
}

// specialvar VAR_RESULT, HoennLucasShowMe (VAR_0x8004 = lab): TRUE if a party
// Pokémon (not an egg) is one he wants to see; its species name goes in
// STR_VAR_1 and his item in VAR_0x8005. The script gives the item, then
// special HoennLucasShowDone.
u16 HoennLucasShowMe(void)
{
    u32 lab = VarGet(VAR_0x8004), i, j;

    if (lab >= LABS)
        return FALSE;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        u32 species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG);

        if (species == SPECIES_NONE || species == SPECIES_EGG)
            continue;
        for (j = 0; sLabs[lab].species[j] != SPECIES_NONE; j++)
        {
            if (sLabs[lab].species[j] == species)
            {
                StringCopy(gStringVar1, GetSpeciesName(species));
                gSpecialVar_0x8005 = sLabs[lab].rewardItem;
                return TRUE;
            }
        }
        if (HoennLucasEvoLimited() && WouldEvolveInto(species, sLabs[lab].species))
        {
            StringCopy(gStringVar1, GetSpeciesName(species));
            gSpecialVar_0x8005 = sLabs[lab].rewardItem;
            return TRUE;
        }
    }
    return FALSE;
}

// special HoennLucasShowDone (VAR_0x8004 = lab).
void HoennLucasShowDone(void)
{
    u32 lab = VarGet(VAR_0x8004);

    if (lab < LABS)
    {
        VarSet(VAR_HOENN_ROWAN, VarGet(VAR_HOENN_ROWAN) | HOENN_ROWAN_SHOWN(lab));
        FlagSet(FLAG_HOENN_ROWAN_DONE_FIRST + lab);
    }
}

// special HoennRowanGiftDone: the tour is over (DAWN shows in LILYCOVE from the
// next map load).
void HoennRowanGiftDone(void)
{
    VarSet(VAR_HOENN_ROWAN, VarGet(VAR_HOENN_ROWAN) | HOENN_ROWAN_GIFT);
    FlagSet(FLAG_HOENN_ROWAN_GIFT_GIVEN);
}

// specialvar VAR_RESULT, HoennRowanLabsDone: labs finished (the journal).
u16 HoennRowanLabsDone(void)
{
    u32 state = VarGet(VAR_HOENN_ROWAN), lab, n = 0;

    for (lab = 0; lab < LABS; lab++)
        if (LabDone(state, lab))
            n++;
    return n;
}
