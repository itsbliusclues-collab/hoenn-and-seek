// Hoenn & Seek 2.3, Hoenn stories H18-H23 (Dec 23): WALLY's way, and the
// MOSSDEEP launch. The plan is hoenn-docs/2.3-stories/hoenn.md; the scenes are
// data/scripts/hoenn_stories_wally.inc; the flags and vars, with what each
// story step means, are constants/hoenn_events_wally.h.
//
// WALLY's way starts once you've beaten him at VICTORY ROAD:
//   H18  he wants to visit his parents. Walk him through RUSTURF TUNNEL at his
//        pace, battle him outside PETALBURG, and be there when he tells them
//        what he wants. (SOOTHE BELL)
//   H19  his mother wants LAVARIDGE's remedy for his breathing: an herb from
//        ROUTE 119 after rain, and steam from a spring a CAMERUPT won't leave.
//   H20  he walks VICTORY ROAD alone, as he promised his father. (DAWN STONE;
//        he lives in EVER GRANDE's POKéMON CENTER from then on)
//
// The launch, open to anyone who reaches MOSSDEEP:
//   H21  three pairs of WINGULL are nesting around the launch pad. (STAR PIECE)
//   H22  a LUNATONE stares out of the SPACE CENTER's window at night. (MOON
//        STONE, TM120 SIGNAL BEAM)
//   H23  after both, a battery from WATTSON (once K28's bet is over) and a chip
//        from DEVON: the rocket goes up the next SUNDAY. (COMET SHARD)
//
// The rocket itself has no sprite, so it's never on screen when it goes up: the
// crowd stands in front of the SPACE CENTER, and the pad is behind and above it
// (the map draws a rocket there; "the next one" is always already on the pad).
//
// How it hooks in:
//   HoennUpdateStoriesWally()     every map load, after HoennUpdateVsSeeker,
//                                 which puts WALLY at the lab: this has the last word
//   HoennWallyFollower...()       WALLY and the LUNATONE walk behind you in
//                                 place of your lead (HoennStoriesFollowerOverride)
//   HoennWallyOnStep()            each step: WALLY's rests, the WHISMUR, the
//                                 tunnel's end, and METEOR FALLS for the LUNATONE.
//                                 No coord triggers, so nothing to stack on a tile
//   HoennWallyDueCall()           the two calls
#include "global.h"
#include "battle_setup.h"
#include "data.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_effect.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "hoenn.h"
#include "hoenn_time.h"
#include "item.h"
#include "overworld.h"
#include "party_menu.h"
#include "pokeblock.h"
#include "pokemon.h"
#include "rtc.h"
#include "script.h"
#include "string_util.h"
#include "constants/event_objects.h"
#include "constants/field_effects.h"
#include "constants/flags.h"
#include "constants/hoenn_events.h"
#include "constants/hoenn_events_2_3.h"
#include "constants/hoenn_phone.h"
#include "constants/items.h"
#include "constants/map_event_ids.h"
#include "constants/map_groups.h"
#include "constants/moves.h"
#include "constants/opponents.h"
#include "constants/vars.h"

#if IS_HNS

extern const u8 HoennSeek_EventScript_WallyRest[];
extern const u8 HoennSeek_EventScript_WallyWhismur[];
extern const u8 HoennSeek_EventScript_WallyTunnelEnd[];
extern const u8 HoennSeek_EventScript_WallyFollower[];
extern const u8 HoennSeek_EventScript_LunatoneFollower[];
extern const u8 HoennSeek_EventScript_LunatoneFalls[];

#define ON_MAP(map) (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(map) && gSaveBlock1Ptr->location.mapNum == MAP_NUM(map))

// ---- Trainers -------------------------------------------------------------

// Unused Emerald rematch slots, renamed in data/hoenn/trainer_parties.party and
// listed in LATE_TRAINERS (tools/hoenn/gen_hoenn_ids.py). On the stories'
// ladder: your progress, and never below their own levels.
#define HOENN_STORY_TRAINER_WALLY_ROAD  TRAINER_ERNEST_2 // H18: outside PETALBURG
#define HOENN_STORY_TRAINER_WALLY_FINAL TRAINER_ERNEST_3 // H20: VICTORY ROAD's end, and his rematches in EVER GRANDE

bool32 HoennIsWallyStoryTrainer(const struct Trainer *trainer)
{
    return trainer == GetTrainerStructFromId(HOENN_STORY_TRAINER_WALLY_ROAD)
        || trainer == GetTrainerStructFromId(HOENN_STORY_TRAINER_WALLY_FINAL);
}

// ---- Every map load ---------------------------------------------------------

static void FlagSetTo(u16 flag, bool32 set)
{
    if (set)
        FlagSet(flag);
    else
        FlagClear(flag);
}

static bool32 IsNightNow(void)
{
    return GetTimeOfDay() == TIME_NIGHT;
}

// H23: is there a launch today that you haven't seen? The first is on the first
// SUNDAY after the day you handed the parts in; then every fourth SUNDAY.
static bool32 IsLaunchDay(void)
{
    if (!FlagGet(FLAG_HOENN_LAUNCH_READY) || GetDayOfWeek() != HOENN_SUNDAY || IsNightNow())
        return FALSE;
    if (FlagGet(FLAG_HOENN_DAILY_LAUNCH_PARTS) || FlagGet(FLAG_HOENN_WEEKLY_LAUNCH))
        return FALSE;
    if (!FlagGet(FLAG_HOENN_LAUNCH_DONE))
        return TRUE;
    return (u16)(VarGet(VAR_HOENN_WEEK_SEEN) - VarGet(VAR_HOENN_LAUNCH_WEEK)) % HOENN_LAUNCH_WEEKS == 0;
}

static void UpdateWally(void)
{
    u32 step = VarGet(VAR_HOENN_STORY_WALLY);

    // H18: leave the tunnel without him and he goes back to its entrance.
    if (FlagGet(FLAG_HOENN_WALLY_FOLLOWING) && (step != HOENN_WALLY_TUNNEL || !ON_MAP(MAP_RUSTURF_TUNNEL)))
        FlagClear(FLAG_HOENN_WALLY_FOLLOWING);

    // Where he is. The lab is HoennUpdateVsSeeker's (from VICTORY ROAD on);
    // here he's only away from it while his story has him somewhere else.
    if ((step >= HOENN_WALLY_AT_WANDAS && step <= HOENN_WALLY_AT_HOME) || step >= HOENN_WALLY_CALLED)
        FlagSet(FLAG_HOENN_HIDE_LAB_WALLY);
    FlagSetTo(FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLY, step != HOENN_WALLY_AT_WANDAS);
    FlagSetTo(FLAG_HOENN_HIDE_WALLY_TUNNEL, step != HOENN_WALLY_TUNNEL || FlagGet(FLAG_HOENN_WALLY_FOLLOWING));
    FlagSetTo(FLAG_HOENN_HIDE_WALLY_ROAD, step != HOENN_WALLY_ROAD);
    FlagSetTo(FLAG_HOENN_HIDE_WALLY_HOME, step != HOENN_WALLY_AT_HOME);
    FlagSetTo(FLAG_HOENN_HIDE_WALLY_HALFWAY, step != HOENN_WALLY_CALLED);
    if (step >= HOENN_WALLY_AT_WANDAS) // before that it's Emerald's, for the first battle
        FlagSetTo(FLAG_HIDE_VICTORY_ROAD_EXIT_WALLY, step != HOENN_WALLY_MET);
    FlagSetTo(FLAG_HOENN_HIDE_WALLY_CENTER, step != HOENN_WALLY_WON);
    FlagSet(FLAG_HOENN_HIDE_WALLY_SCENE);
    FlagSet(FLAG_HOENN_HIDE_WALLY_WHISMUR);

    // H19: the herb comes up on ROUTE 119's storm day and is still there the
    // day after. The cycle is four days long, so "yesterday" is three days on.
    FlagSetTo(FLAG_HOENN_HIDE_REMEDY_HERB, step != HOENN_WALLY_HERBALIST || FlagGet(FLAG_HOENN_REMEDY_HERB)
              || !(HoennIsSpecialWeatherDay(MAP_GROUP(MAP_ROUTE119), MAP_NUM(MAP_ROUTE119))
                || HoennIsSpecialWeatherInDays(MAP_GROUP(MAP_ROUTE119), MAP_NUM(MAP_ROUTE119), 3)));
    // The film: in LAVARIDGE's spring until the CAMERUPT has had its close-up.
    // Not while BERTHA has her soak: the screen can't hold them all (and the
    // herbalist says so).
    FlagSetTo(FLAG_HOENN_HIDE_SPRING_FILM, step != HOENN_WALLY_HERBALIST || FlagGet(FLAG_HOENN_REMEDY_STEAM)
              || !FlagGet(FLAG_HOENN_HIDE_VISITOR_BERTHA));
}

static void UpdateLaunch(void)
{
    // H22: at the window every night until it's home. Dawn sends it back there.
    if (FlagGet(FLAG_HOENN_LUNATONE_FOLLOWING) && !IsNightNow())
        FlagClear(FLAG_HOENN_LUNATONE_FOLLOWING);
    FlagSetTo(FLAG_HOENN_HIDE_LUNATONE_2F, !IsNightNow() || FlagGet(FLAG_HOENN_LUNATONE_FOLLOWING)
                                           || FlagGet(FLAG_HOENN_LUNATONE_HOME));
    FlagSet(FLAG_HOENN_HIDE_LUNATONE_FALLS);

    FlagSetTo(FLAG_HOENN_HIDE_LAUNCH_CROWD, !IsLaunchDay());
}

void HoennUpdateStoriesWally(void)
{
    UpdateWally();
    UpdateLaunch();
}

// ---- Walking with you ---------------------------------------------------------

bool32 HoennWallyFollowerOverride(u32 *species, bool32 *shiny, bool32 *female)
{
    if (FlagGet(FLAG_HOENN_WALLY_FOLLOWING))
        *species = SPECIES_NONE; // HoennIsWallyFollowGfx draws WALLY for it
    else if (FlagGet(FLAG_HOENN_LUNATONE_FOLLOWING))
        *species = SPECIES_LUNATONE;
    else
        return FALSE;
    *shiny = FALSE;
    *female = FALSE;
    return TRUE;
}

const u8 *HoennWallyFollowerScript(void)
{
    if (FlagGet(FLAG_HOENN_WALLY_FOLLOWING))
        return HoennSeek_EventScript_WallyFollower;
    return FlagGet(FLAG_HOENN_LUNATONE_FOLLOWING) ? HoennSeek_EventScript_LunatoneFollower : NULL;
}

// SpeciesToGraphicsInfo: a follower object only knows its species, so WALLY is
// "no species" while he follows you, like the KANGASKHAN baby (hoenn_lane_b.c).
bool32 HoennIsWallyFollowGfx(u32 species)
{
    return species == SPECIES_NONE && FlagGet(FLAG_HOENN_WALLY_FOLLOWING);
}

// His pace: a rest every WALLY_REST_STEPS steps, and running tires him twice as
// fast. These start over with each walk, so they aren't saved: reload halfway
// and he's just rested.
#define WALLY_REST_STEPS   20
#define WALLY_WHISMUR_X    17 // the WHISMUR (13,4) jumps out as you pass this column
#define WALLY_CORRIDOR_Y   5  // the long corridor is rows 4 and 5
#define WALLY_END_X        4  // the first tile of the west room, before ROUTE 116
#define WALLY_END_Y        7

static EWRAM_DATA u8 sWallySteps = 0;
static EWRAM_DATA u8 sWallyRests = 0;
static EWRAM_DATA bool8 sWallyScared = FALSE;

// special HoennWallyWalkStart
void HoennWallyWalkStart(void)
{
    sWallySteps = 0;
    sWallyRests = 0;
    sWallyScared = FALSE;
}

bool32 HoennWallyOnStep(void)
{
    s16 x, y;

    if (FlagGet(FLAG_HOENN_LUNATONE_FOLLOWING))
    {
        if (!ON_MAP(MAP_METEOR_FALLS_1F_1R) || (gPlayerAvatar.flags & PLAYER_AVATAR_FLAG_SURFING))
            return FALSE;
        ScriptContext_SetupScript(HoennSeek_EventScript_LunatoneFalls);
        return TRUE;
    }
    if (!FlagGet(FLAG_HOENN_WALLY_FOLLOWING))
        return FALSE;

    PlayerGetDestCoords(&x, &y);
    x -= MAP_OFFSET;
    y -= MAP_OFFSET;
    if (x == WALLY_END_X && y == WALLY_END_Y)
    {
        ScriptContext_SetupScript(HoennSeek_EventScript_WallyTunnelEnd);
        return TRUE;
    }
    if (!sWallyScared && x == WALLY_WHISMUR_X && y <= WALLY_CORRIDOR_Y)
    {
        sWallyScared = TRUE;
        sWallySteps = 0; // the scene is a rest
        ScriptContext_SetupScript(HoennSeek_EventScript_WallyWhismur);
        return TRUE;
    }
    sWallySteps += (gPlayerAvatar.flags & PLAYER_AVATAR_FLAG_DASH) ? 2 : 1;
    if (sWallySteps < WALLY_REST_STEPS)
        return FALSE;
    sWallySteps = 0;
    gSpecialVar_0x8004 = sWallyRests; // which line; the script stays on its last
    if (sWallyRests < 0xFF)
        sWallyRests++;
    ScriptContext_SetupScript(HoennSeek_EventScript_WallyRest);
    return TRUE;
}

// special HoennPlaceWhereFollowerIs: moves VAR_0x8004's object template to the
// tile your follower stands on, so addobject puts it exactly there and the
// follower can turn back into your Pokémon. With followers switched off it's
// the tile you just left.
void HoennPlaceWhereFollowerIs(void)
{
    struct ObjectEvent *follower = GetFollowerObject();
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    struct Coords16 at = player->previousCoords;

    if (follower != NULL && !follower->invisible)
        at = follower->currentCoords;
    SetObjEventTemplateCoords(gSpecialVar_0x8004, at.x - MAP_OFFSET, at.y - MAP_OFFSET);
}

// ---- H19 ------------------------------------------------------------------------

// specialvar VAR_RESULT, HoennSpringLightIsRight: what the CAMERUPT thinks of the
// light. 0: not yet. 1: it's evening. 2: a Pokémon in your party knows SUNNY DAY
// (its name goes in STR_VAR_1).
u16 HoennSpringLightIsRight(void)
{
    u32 i;

    if (GetTimeOfDay() == TIME_EVENING)
        return 1;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        u32 species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG);

        if (species == SPECIES_NONE || species == SPECIES_EGG || !MonKnowsMove(&gPlayerParty[i], MOVE_SUNNY_DAY))
            continue;
        GetMonNickname(&gPlayerParty[i], gStringVar1);
        return 2;
    }
    return 0;
}

// ---- H20 ------------------------------------------------------------------------

// special HoennWallyWeeklyPrize: VAR_0x8009 = this week's prize for beating
// WALLY in EVER GRANDE.
void HoennWallyWeeklyPrize(void)
{
    static const u16 sPrizes[] = {ITEM_RARE_CANDY, ITEM_PP_UP, ITEM_STAR_PIECE, ITEM_MAX_REVIVE};

    gSpecialVar_0x8009 = sPrizes[VarGet(VAR_HOENN_WEEK_SEEN) % ARRAY_COUNT(sPrizes)];
}

// ---- H21 ------------------------------------------------------------------------

// specialvar VAR_RESULT, HoennTakePokeblock: takes the first POKéBLOCK in your
// case. FALSE if there's none.
u16 HoennTakePokeblock(void)
{
    u32 i;

    for (i = 0; i < POKEBLOCKS_COUNT; i++)
        if (TryClearPokeblock(i))
            return TRUE;
    return FALSE;
}

// special HoennGiveGullPokeblock: the scientist's own, a plain blue one.
void HoennGiveGullPokeblock(void)
{
    static const struct Pokeblock sBlock = {PBLOCK_CLR_BLUE, 0, 15, 0, 0, 0, 20};

    AddPokeblock(&sBlock);
}

u16 HoennHasAnyRod(void)
{
    return CheckBagHasItem(ITEM_OLD_ROD, 1) || CheckBagHasItem(ITEM_GOOD_ROD, 1) || CheckBagHasItem(ITEM_SUPER_ROD, 1);
}

// specialvar VAR_RESULT, HoennPartyCanSplash: 0: nothing to splash the WINGULL
// with. 1: a WAILMER or WAILORD in your party (its name goes in STR_VAR_1).
// 2: a WAILMER PAIL.
u16 HoennPartyCanSplash(void)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        u32 species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG);

        if (species != SPECIES_WAILMER && species != SPECIES_WAILORD)
            continue;
        GetMonNickname(&gPlayerParty[i], gStringVar1);
        return 1;
    }
    return CheckBagHasItem(ITEM_WAILMER_PAIL, 1) ? 2 : 0;
}

// ---- H23 ------------------------------------------------------------------------

u16 HoennLaunchIsToday(void)
{
    return IsLaunchDay();
}

// special HoennLaunchBegun: the rocket is up. Remembers the first launch's week
// (the later ones count from it), and marks this week's and tonight's.
void HoennLaunchBegun(void)
{
    if (!FlagGet(FLAG_HOENN_LAUNCH_DONE))
        VarSet(VAR_HOENN_LAUNCH_WEEK, VarGet(VAR_HOENN_WEEK_SEEN));
    FlagSet(FLAG_HOENN_WEEKLY_LAUNCH);
    FlagSet(FLAG_HOENN_DAILY_LAUNCH_SIGNAL);
}

// special HoennLaunchSmoke: one round of the launch, drawn over the SPACE
// CENTER's roof. VAR_0x8004 = the round: 0-2 are smoke spreading out from the
// middle, 3 and up a spark climbing a tile a round (the rocket's light).
void HoennLaunchSmoke(void)
{
    // The building is columns 60 to 68; its roof line as you see it from the lawn.
    static const u8 sPuffs[][3] = {{64, 63, 65}, {62, 66, 64}, {61, 67, 63}};
    u32 i, round = gSpecialVar_0x8004;

    if (round < ARRAY_COUNT(sPuffs))
    {
        for (i = 0; i < ARRAY_COUNT(sPuffs[0]); i++)
        {
            gFieldEffectArguments[0] = sPuffs[round][i] + MAP_OFFSET;
            gFieldEffectArguments[1] = 12 - (i & 1) + MAP_OFFSET;
            gFieldEffectArguments[2] = 0;
            gFieldEffectArguments[3] = 1; // over the building
            FieldEffectStart(FLDEFF_ROCK_CLIMB_DUST);
        }
        return;
    }
    gFieldEffectArguments[0] = 64; // FldEff_Sparkle adds MAP_OFFSET itself
    gFieldEffectArguments[1] = 13 - (round - ARRAY_COUNT(sPuffs));
    gFieldEffectArguments[2] = 1;
    FieldEffectStart(FLDEFF_SPARKLE);
}

// ---- Calls ------------------------------------------------------------------------

// H20: WALLY, the day after his mother gives him the remedy (his talk at the lab
// does the same if you go there first). H23: MAY on the first launch's day, once
// a week until you've seen it.
u16 HoennWallyDueCall(void)
{
    if (VarGet(VAR_HOENN_STORY_WALLY) == HOENN_WALLY_BREATHES && !FlagGet(FLAG_HOENN_DAILY_WALLY)
     && !FlagGet(FLAG_HOENN_CALL_WALLY) && FlagGet(FLAG_HOENN_WALLY_PHONE))
        return HOENN_CALL_WALLY;
    if (FlagGet(FLAG_HOENN_BM_PHONE) && !FlagGet(FLAG_HOENN_LAUNCH_DONE) && !FlagGet(FLAG_HOENN_WEEKLY_LAUNCH_CALL)
     && IsLaunchDay() && !ON_MAP(MAP_MOSSDEEP_CITY))
        return HOENN_CALL_LAUNCH;
    return HOENN_CALL_NONE;
}

#endif // IS_HNS
