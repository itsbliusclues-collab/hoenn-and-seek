// Hoenn & Seek 2.3 P11d: OFFICER JENNY's night patrol (Bryan, Dec 4).
//
// At night each JENNY leaves her post and walks a beat round the city she's working
// in, her GROWLITHE a step behind her where she has one. Talking to her goes as it
// does by day (her cases, src/hoenn_jenny.c); after it she asks for a battle "to stay
// sharp", once a night for each sister.
//
// THE BEAT
//   data/hoenn/jenny_cases.json gives each city's beat as the tiles where it turns
//   ("beat"), the first being the tile she stands on by day. gen_hoenn_jenny.py checks
//   every tile: open ground, nobody's spot, no trigger, never in front of a door (she
//   could be standing there when you come out).
//
// HOW SHE WALKS
//   Like PANGEA's Pokémon (src/hoenn_pangea_behaviour.c): when a map loads at night
//   her template and her GROWLITHE's get MOVEMENT_TYPE_NONE, so the engine leaves them
//   alone, and HoennJennyPatrolUpdate, once an overworld frame, gives each its next
//   step as a held movement. That movement type is also how a patrol is recognized
//   after a save: templates are saved, and no JENNY has it in map.json. Nothing else
//   is saved. Where she is on the beat is worked out from where she stands.
//   Her template follows her, and out of your sight she goes on walking as a template
//   alone, a tile every 16 frames, so she comes back into view on her round instead of
//   waiting at the edge of the screen for you (WalkUnseen).
//   The GROWLITHE walks onto the tile she has just left (sPatrol.lastX, lastY). Heading
//   for her instead would cut corners, and it would end up standing in her way.
//   If you're in her way she stops, faces you, and goes on when you move.
//   When morning comes she finishes the round and stays at her post.
//
// WHEN SHE DOESN'T
//   HoennJennyBeat: she isn't on this map (the takeover too), AZALEA's grunt still has
//   the GYM's door, VIRIDIAN's gauntlet is waiting. LOOKER: once a region is done he
//   stands next to her until you've talked to him, so she keeps him company.
//
// TALKING TO SOMEONE WHO WALKS
//   `lock` can't freeze an object in the middle of a held step, nor `faceplayer` turn
//   it. HoennSeek_JennyHalt (callnative) comes before `lock` in her scripts and in the
//   people's pets' script, and waits until both have finished their step.
//
// THE BATTLE
//   Five teams, picked by the region and (JOHTO, the only one you see before the
//   LEAGUE) your badges. Levels are SILVER's ladder (src/hoenn_scaling.c). Singles:
//   she has no back sprite, so no tag battles.
#include "global.h"
#include "data.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "field_player_avatar.h"
#include "hoenn.h"
#include "overworld.h"
#include "random.h"
#include "rtc.h"
#include "script.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/hoenn_events.h"
#include "constants/opponents.h"

#if IS_HNS

extern const u8 HoennSeek_EventScript_PeoplesPet[];

#define STEP_UNKNOWN 0xFF // which leg she's on hasn't been worked out

static EWRAM_DATA struct
{
    bool8 looked;    // this map has been searched for a JENNY on patrol
    u8 jenny;        // her local ID, LOCALID_NONE if nobody is on patrol here
    u8 pet;          // her GROWLITHE's, or LOCALID_NONE
    u8 region;       // HOENN_JENNY_*
    u8 step;         // the corner of the beat she's walking to
    u8 wait;         // frames until she moves on
    u8 lastX, lastY; // the tile she left with her last step (0, 0: none yet)
} sPatrol = {0};

static bool32 IsNight(void)
{
    return GetTimeOfDay() == TIME_NIGHT;
}

static u16 LookerFlag(u32 region)
{
    static const u16 sFlags[HOENN_JENNY_REGIONS] = {
        [HOENN_JENNY_JOHTO] = FLAG_HOENN_HIDE_LOOKER_JOHTO,
        [HOENN_JENNY_KANTO] = FLAG_HOENN_HIDE_LOOKER_KANTO,
        [HOENN_JENNY_HOENN] = FLAG_HOENN_HIDE_LOOKER_HOENN,
    };
    return sFlags[region];
}

// The region whose JENNY is on this map with a beat to walk, or HOENN_JENNY_REGIONS.
static u32 RegionWithBeat(void)
{
    u32 i, len;

    for (i = 0; i < HOENN_JENNY_REGIONS; i++)
        if (HoennJennyBeat(i, &len) != NULL)
            return i;
    return HOENN_JENNY_REGIONS;
}

// Every map load, once every hide flag is set and before the objects spawn
// (HoennUpdateLeaderWeekends): whether she's walking or standing at her post.
void HoennUpdateJennyPatrol(void)
{
    struct ObjectEventTemplate *templates = gSaveBlock1Ptr->objectEventTemplates;
    u32 i, region = RegionWithBeat();

    sPatrol.looked = FALSE;
    if (region == HOENN_JENNY_REGIONS || !IsNight() || !FlagGet(LookerFlag(region)))
        return;
    for (i = 0; i < gMapHeader.events->objectEventCount; i++)
        if (templates[i].flagId == HoennJennyHideFlag(region)) // hers, and her GROWLITHE's
            templates[i].movementType = MOVEMENT_TYPE_NONE;
}

static void LookForPatrol(void)
{
    const struct ObjectEventTemplate *templates = gSaveBlock1Ptr->objectEventTemplates;
    u32 i;

    sPatrol.looked = TRUE;
    sPatrol.jenny = sPatrol.pet = LOCALID_NONE;
    sPatrol.step = STEP_UNKNOWN;
    sPatrol.wait = 0;
    sPatrol.lastX = sPatrol.lastY = 0;
    sPatrol.region = RegionWithBeat();
    if (sPatrol.region == HOENN_JENNY_REGIONS)
        return;
    for (i = 0; i < gMapHeader.events->objectEventCount; i++)
    {
        if (templates[i].flagId != HoennJennyHideFlag(sPatrol.region) || templates[i].movementType != MOVEMENT_TYPE_NONE)
            continue;
        if (templates[i].script == HoennSeek_EventScript_PeoplesPet)
            sPatrol.pet = templates[i].localId;
        else
            sPatrol.jenny = templates[i].localId;
    }
}

static struct ObjectEvent *ObjectOf(u32 localId)
{
    u32 id;

    if (localId == LOCALID_NONE)
        return NULL;
    id = GetObjectEventIdByLocalIdAndMap(localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
    return id < OBJECT_EVENTS_COUNT ? &gObjectEvents[id] : NULL;
}

// Standing still, with its last step done and cleared away.
static bool32 Ready(struct ObjectEvent *obj)
{
    return !obj->frozen && (!ObjectEventIsMovementOverridden(obj) || ObjectEventClearHeldMovementIfFinished(obj));
}

static u32 DirectionTo(s32 x, s32 y, s32 tx, s32 ty)
{
    if (abs(tx - x) >= abs(ty - y))
        return tx > x ? DIR_EAST : DIR_WEST;
    return ty > y ? DIR_SOUTH : DIR_NORTH;
}

static bool32 TryStep(struct ObjectEvent *obj, u32 dir)
{
    s16 x = obj->currentCoords.x, y = obj->currentCoords.y;

    MoveCoords(dir, &x, &y);
    if (GetCollisionAtCoords(obj, x, y, dir) != COLLISION_NONE)
        return FALSE;
    ObjectEventSetHeldMovement(obj, GetWalkNormalMovementAction(dir));
    return TRUE;
}

// The corner at the end of the leg (x, y) is on; the first if she's off the beat
// (she can't be, but a changed beat could leave an old save there).
static u32 FindStep(const u8 (*beat)[2], u32 len, s32 x, s32 y)
{
    u32 i;

    for (i = 0; i < len; i++)
    {
        const u8 *a = beat[i], *b = beat[(i + 1) % len];

        if (x >= min(a[0], b[0]) && x <= max(a[0], b[0]) && y >= min(a[1], b[1]) && y <= max(a[1], b[1])
         && !(x == b[0] && y == b[1]))
            return (i + 1) % len;
    }
    return 0;
}

static u32 TilesBetween(const struct ObjectEvent *a, const struct ObjectEvent *b)
{
    return abs(a->currentCoords.x - b->currentCoords.x) + abs(a->currentCoords.y - b->currentCoords.y);
}

// The GROWLITHE steps onto the tile she just left.
static void MovePet(struct ObjectEvent *pet, const struct ObjectEvent *jenny)
{
    s32 x = pet->currentCoords.x - MAP_OFFSET, y = pet->currentCoords.y - MAP_OFFSET;
    s32 tx = sPatrol.lastX, ty = sPatrol.lastY;
    u32 dir;

    if (!Ready(pet) || TilesBetween(pet, jenny) <= 1 || (tx == 0 && ty == 0) || (x == tx && y == ty))
        return;
    dir = DirectionTo(x, y, tx, ty);
    if (TryStep(pet, dir))
        return;
    // It got left behind and something's in between: the other way round, if there is one.
    if ((dir == DIR_EAST || dir == DIR_WEST) && y != ty)
        TryStep(pet, ty > y ? DIR_SOUTH : DIR_NORTH);
    else if ((dir == DIR_NORTH || dir == DIR_SOUTH) && x != tx)
        TryStep(pet, tx > x ? DIR_EAST : DIR_WEST);
}

// Never expected, but the two would stand nose to nose for good: a GROWLITHE on the
// tile she's heading for goes on ahead, or to one side.
static void PetMakesWay(struct ObjectEvent *pet, u32 dir)
{
    bool32 upDown = (dir == DIR_NORTH || dir == DIR_SOUTH);

    if (Ready(pet) && !TryStep(pet, upDown ? DIR_WEST : DIR_NORTH) && !TryStep(pet, upDown ? DIR_EAST : DIR_SOUTH))
        TryStep(pet, dir);
}

static void MoveJenny(struct ObjectEvent *jenny, struct ObjectEvent *pet, const u8 (*beat)[2], u32 len)
{
    const struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    s32 x = jenny->currentCoords.x - MAP_OFFSET, y = jenny->currentCoords.y - MAP_OFFSET;
    u32 dir;

    if (sPatrol.wait)
    {
        sPatrol.wait--;
        return;
    }
    if (!Ready(jenny))
        return;
    if (sPatrol.step >= len)
        sPatrol.step = FindStep(beat, len, x, y);
    if (x == beat[sPatrol.step][0] && y == beat[sPatrol.step][1])
    {
        if (sPatrol.step == 0 && !IsNight()) // the shift's over: back at her post
        {
            ObjectEventSetHeldMovement(jenny, GetFaceDirectionMovementAction(DIR_SOUTH));
            sPatrol.jenny = LOCALID_NONE;
            return;
        }
        sPatrol.step = (sPatrol.step + 1) % len;
        if (Random() % 2) // a look round at the corner
        {
            ObjectEventSetHeldMovement(jenny, GetFaceDirectionMovementAction(DIR_SOUTH + Random() % 4));
            sPatrol.wait = 40 + Random() % 60;
            return;
        }
    }
    // She doesn't leave her GROWLITHE behind (you, or someone else, may be in its way).
    if (pet != NULL && TilesBetween(pet, jenny) > 2)
        return;
    dir = DirectionTo(x, y, beat[sPatrol.step][0], beat[sPatrol.step][1]);
    if (TryStep(jenny, dir))
    {
        sPatrol.lastX = x;
        sPatrol.lastY = y;
    }
    else
    {
        // Somebody's in the way. She waits, looking at you if it's you.
        s16 px = jenny->currentCoords.x, py = jenny->currentCoords.y;

        MoveCoords(dir, &px, &py);
        if (jenny->facingDirection != dir && px == player->currentCoords.x && py == player->currentCoords.y)
            ObjectEventSetHeldMovement(jenny, GetFaceDirectionMovementAction(dir));
        else if (pet != NULL && px == pet->currentCoords.x && py == pet->currentCoords.y)
        {
            PetMakesWay(pet, dir);
            return; // and she goes on as soon as it's out of the way
        }
        sPatrol.wait = 16;
    }
}

static void TemplateFollows(const struct ObjectEvent *obj)
{
    SetObjEventTemplateCoords(obj->localId, obj->currentCoords.x - MAP_OFFSET, obj->currentCoords.y - MAP_OFFSET);
}

// Off the 15x10 tiles of the screen, with a tile to spare for a sprite's height, but
// inside the engine's object window (TrySpawnObjectEvents): somebody can appear at map
// tile (x, y) without you seeing it, and stay.
static bool32 InTheWings(s32 x, s32 y)
{
    s32 dx = x - gSaveBlock1Ptr->pos.x, dy = y - gSaveBlock1Ptr->pos.y;

    return dx >= -9 && dx <= 10 && dy >= -7 && dy <= 9 && (abs(dx) > 8 || dy < -6 || dy > 7);
}

static void SpawnAt(u32 localId, s32 x, s32 y)
{
    SetObjEventTemplateCoords(localId, x, y);
    if (InTheWings(x, y) && GetObjectEventIdByXY(x + MAP_OFFSET, y + MAP_OFFSET) == OBJECT_EVENTS_COUNT)
        TrySpawnObjectEvent(localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
}

// She's out of view: her template goes on along the beat at her pace, her GROWLITHE's
// a tile behind, and they're objects again once they reach the edge of your view.
static void WalkUnseen(const u8 (*beat)[2], u32 len)
{
    const struct ObjectEventTemplate *t = GetObjectEventTemplateByLocalIdAndMap(sPatrol.jenny, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
    s16 x, y;

    if (sPatrol.wait)
    {
        sPatrol.wait--;
        return;
    }
    if (t == NULL)
        return;
    sPatrol.wait = 15;
    x = t->x;
    y = t->y;
    if (sPatrol.step >= len)
        sPatrol.step = FindStep(beat, len, x, y);
    if (x == beat[sPatrol.step][0] && y == beat[sPatrol.step][1])
    {
        if (sPatrol.step == 0 && !IsNight())
        {
            sPatrol.jenny = LOCALID_NONE;
            return;
        }
        sPatrol.step = (sPatrol.step + 1) % len;
    }
    sPatrol.lastX = x;
    sPatrol.lastY = y;
    MoveCoords(DirectionTo(x, y, beat[sPatrol.step][0], beat[sPatrol.step][1]), &x, &y);
    SpawnAt(sPatrol.jenny, x, y);
    if (sPatrol.pet != LOCALID_NONE)
        SetObjEventTemplateCoords(sPatrol.pet, sPatrol.lastX, sPatrol.lastY);
}

// Once an overworld frame (OverworldBasic, src/overworld.c).
void HoennJennyPatrolUpdate(void)
{
    struct ObjectEvent *jenny, *pet;
    const u8 (*beat)[2];
    u32 len;

    if (sPatrol.looked && sPatrol.jenny == LOCALID_NONE)
        return;
    if (ArePlayerFieldControlsLocked()) // a script, a menu, a warp
        return;
    if (!sPatrol.looked)
    {
        LookForPatrol();
        return;
    }
    beat = HoennJennyBeat(sPatrol.region, &len);
    if (beat == NULL) // she's moved on to her next city
    {
        sPatrol.jenny = LOCALID_NONE;
        return;
    }
    jenny = ObjectOf(sPatrol.jenny);
    pet = ObjectOf(sPatrol.pet);
    if (jenny == NULL)
    {
        if (pet == NULL) // else it's just about to go out of view too
            WalkUnseen(beat, len);
        return;
    }
    MoveJenny(jenny, pet, beat, len); // first, so she takes the tile a GROWLITHE cleared for her
    if (pet != NULL)
        MovePet(pet, jenny);
    TemplateFollows(jenny);
    // Either can go out of view, or come back into it, before the other.
    if (pet != NULL)
        TemplateFollows(pet);
    else if (sPatrol.pet != LOCALID_NONE && sPatrol.lastX != 0 && InTheWings(sPatrol.lastX, sPatrol.lastY)
          && !(jenny->currentCoords.x - MAP_OFFSET == sPatrol.lastX && jenny->currentCoords.y - MAP_OFFSET == sPatrol.lastY))
        SpawnAt(sPatrol.pet, sPatrol.lastX, sPatrol.lastY);
}

// ---------------------------------------------------------------------------
// Scripts (data/scripts/hoenn_jenny_patrol.inc)

static bool8 PatrolHalted(void)
{
    struct ObjectEvent *jenny = ObjectOf(sPatrol.jenny), *pet = ObjectOf(sPatrol.pet);
    bool32 done = TRUE;

    if (jenny != NULL && !Ready(jenny))
        done = FALSE;
    if (pet != NULL && !Ready(pet))
        done = FALSE;
    return done;
}

// callnative HoennSeek_JennyHalt, before `lock`: both finish the step they're on.
// Nothing to wait for when nobody is on patrol. (The script engine has locked your
// controls by now, so HoennJennyPatrolUpdate gives no new step.)
void HoennSeek_JennyHalt(struct ScriptContext *ctx)
{
    if (sPatrol.looked && sPatrol.jenny != LOCALID_NONE && !PatrolHalted())
        SetupNativeScript(ctx, PatrolHalted);
}

static u32 JohtoBadges(void)
{
    u32 i, n = 0;

    for (i = 0; i < 8; i++)
        n += FlagGet(FLAG_BADGE01_GET + i);
    return n;
}

// specialvar VAR_RESULT, HoennJennySparTeam: the team she'd battle you with now
// (HOENN_JENNY_SPAR_*), or HOENN_JENNY_SPAR_NONE if she won't ask: she isn't on
// patrol, it isn't night any more, or you've had tonight's battle.
u16 HoennJennySparTeam(void)
{
    if (!sPatrol.looked || sPatrol.jenny == LOCALID_NONE || !IsNight()
     || FlagGet(FLAG_HOENN_DAILY_JENNY_SPAR + sPatrol.region))
        return HOENN_JENNY_SPAR_NONE;
    switch (sPatrol.region)
    {
    case HOENN_JENNY_KANTO:
        return HOENN_JENNY_SPAR_KANTO;
    case HOENN_JENNY_HOENN:
        return HOENN_JENNY_SPAR_HOENN;
    default:
        if (JohtoBadges() < 3)
            return HOENN_JENNY_SPAR_JOHTO_1;
        return JohtoBadges() < 8 ? HOENN_JENNY_SPAR_JOHTO_2 : HOENN_JENNY_SPAR_JOHTO_3;
    }
}

// Whether region `region`'s JENNY would be walking tonight, wherever she is, and still
// has a battle for you (her POKéGEAR line).
bool32 HoennJennySparTonight(u32 region)
{
    return IsNight() && !FlagGet(FLAG_HOENN_DAILY_JENNY_SPAR + region) && FlagGet(LookerFlag(region))
        && HoennJennyBeatOpen(region) && !(region == HOENN_JENNY_JOHTO && HoennJennyTakeover());
}

// From Hoenn21LaneBDueCall (src/hoenn_2_1_lane_b.c): the first night after her first
// case (that's when she takes your number), she says she walks a beat now.
bool32 HoennJennyPatrolCallDue(void)
{
    return FlagGet(FLAG_HOENN_JENNY_PHONE) && !FlagGet(FLAG_HOENN_CALL_JENNY_PATROL) && IsNight() && !HoennJennyTakeover();
}

bool32 HoennIsJennySparTrainer(const struct Trainer *trainer)
{
    static const u16 sTrainers[] = {
        TRAINER_VALERIE_2, TRAINER_VALERIE_3, TRAINER_VALERIE_4, TRAINER_SAWYER_2, TRAINER_SAWYER_3,
    };
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sTrainers); i++)
        if (GetTrainerStructFromId(sTrainers[i]) == trainer)
            return TRUE;
    return FALSE;
}

#endif // IS_HNS
