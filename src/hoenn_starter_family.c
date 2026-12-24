// Hoenn & Seek 2.3 (Bryan's Dec 9 notes, section 2; text approved by Aidan,
// Dec 23): your starter meets its family.
//
// Each Johto starter has a family of its own to watch (hoenn_starters.inc), and
// you only ever see your own starter's. If a Pokémon of that line is walking
// behind you, the family notices it: it steps up beside you, a little one hops
// over, the parent comes to look and leaves a gift. The scene plays once,
// right after the first sighting or on any later visit
// (data/scripts/hoenn_starter_family.inc).
//
// The player can stand on any of the scene's trigger tiles, or start it by
// talking, so nobody's steps can be written down in advance. This file works
// them out:
//  - HoennStarterFamilyDue: is everyone here, and how grown is your partner?
//  - HoennFollowerStepsUp: your partner walks from behind you to your side.
//  - HoennFamilyWalkUp / HoennFamilyWalkHome: someone walks (or hops) as close
//    as they can to your partner, by a small breadth-first search, and back to
//    where they stood.
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "hoenn.h"
#include "malloc.h"
#include "metatile_behavior.h"
#include "pokemon.h"
#include "script_movement.h"
#include "string_util.h"

#if IS_HNS
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/hoenn_events.h"
#include "constants/species.h"

#define WALK_MAX_STEPS 10
#define WALK_GRID      (WALK_MAX_STEPS * 2 + 1)
#define WALK_CELL(dx, dy) (((dy) + WALK_MAX_STEPS) * WALK_GRID + (dx) + WALK_MAX_STEPS)

// Who has left their place: the little one and the parent at most. Movement
// scripts are read while they play, so the steps have to live in RAM.
struct FamilyWalk
{
    s16 homeX, homeY;
    u8 localId;
    u8 homeDir;
    u8 moves[WALK_MAX_STEPS + 2]; // the steps, a turn, STEP_END
};

static EWRAM_DATA struct FamilyWalk sWalks[2] = {0};
static EWRAM_DATA u8 sFollowerMoves[4] = {0};

static const s8 sStep[][2] = {
    [DIR_SOUTH] = {0, 1}, [DIR_NORTH] = {0, -1}, [DIR_WEST] = {-1, 0}, [DIR_EAST] = {1, 0},
};

static const u16 sStarterLines[][3] = { // by VAR_STARTER_MON
    {SPECIES_CHIKORITA, SPECIES_BAYLEEF, SPECIES_MEGANIUM},
    {SPECIES_CYNDAQUIL, SPECIES_QUILAVA, SPECIES_TYPHLOSION},
    {SPECIES_TOTODILE, SPECIES_CROCONAW, SPECIES_FERALIGATR},
};

// 0: not of your starter's line, 1: its first stage, 2: evolved.
static u32 StarterLineStage(u32 species)
{
    u32 starter = VarGet(VAR_STARTER_MON), i;

    if (starter >= ARRAY_COUNT(sStarterLines))
        return HOENN_KIN_NONE;
    for (i = 0; i < ARRAY_COUNT(sStarterLines[0]); i++)
        if (sStarterLines[starter][i] == species)
            return i == 0 ? HOENN_KIN_YOUNG : HOENN_KIN_GROWN;
    return HOENN_KIN_NONE;
}

static void BufferNickname(struct Pokemon *mon)
{
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
}

// The Pokémon you can see walking behind you, if it's this party's own: some
// scenes lend you a follower that isn't (HoennFollowerOverride), and it's
// invisible while you surf, ride or have just come through a door.
struct Pokemon *HoennVisibleFollowerMon(void)
{
    struct ObjectEvent *follower = GetFollowerObject();
    struct Pokemon *mon = GetFirstLiveMon();

    if (follower == NULL || follower->invisible || mon == NULL)
        return NULL;
    return OW_SPECIES(follower) == GetMonData(mon, MON_DATA_SPECIES) ? mon : NULL;
}

// specialvar VAR_RESULT, HoennFollowerKin: HOENN_KIN_* for the Pokémon behind
// you, with its nickname in STR_VAR_1 when it's of your starter's line.
u16 HoennFollowerKin(void)
{
    struct Pokemon *mon = HoennVisibleFollowerMon();
    u32 stage;

    if (mon == NULL)
        return HOENN_KIN_NONE;
    stage = StarterLineStage(GetMonData(mon, MON_DATA_SPECIES));
    if (stage != HOENN_KIN_NONE)
        BufferNickname(mon);
    return stage;
}

// For MOM's hint line (HINT_IF_STARTER_PARTY, src/hoenn_hints.c): TRUE if one of
// your starter's line is in the party, with its nickname in STR_VAR_1.
bool32 HoennBufferStarterPartner(void)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        u32 species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG);

        if (species != SPECIES_NONE && StarterLineStage(species) != HOENN_KIN_NONE)
        {
            BufferNickname(&gPlayerParty[i]);
            return TRUE;
        }
    }
    return FALSE;
}

static struct ObjectEvent *FindObject(u32 localId)
{
    u32 id;

    if (localId == OBJ_EVENT_ID_FOLLOWER)
        return GetFollowerObject();
    id = GetObjectEventIdByLocalIdAndMap(localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
    return id < OBJECT_EVENTS_COUNT ? &gObjectEvents[id] : NULL;
}

// The screen shows 7 columns each side of you, 4 rows above and 5 below.
bool32 HoennTileOnScreen(s32 x, s32 y)
{
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    s32 dx = x - player->currentCoords.x, dy = y - player->currentCoords.y;

    return abs(dx) <= 7 && dy >= -4 && dy <= 5;
}

// specialvar VAR_RESULT, HoennStarterFamilyDue: HOENN_KIN_NONE unless the
// meeting can play right now (once, with your partner out and both the parent,
// VAR_0x8008, and the little one, VAR_0x8009, on screen). STR_VAR_1 as above.
u16 HoennStarterFamilyDue(void)
{
    struct ObjectEvent *parent = FindObject(gSpecialVar_0x8008);
    struct ObjectEvent *young = FindObject(gSpecialVar_0x8009);

    if (FlagGet(FLAG_HOENN_STARTER_FAMILY_MET) || parent == NULL || young == NULL)
        return HOENN_KIN_NONE;
    if (!HoennTileOnScreen(parent->currentCoords.x, parent->currentCoords.y)
     || !HoennTileOnScreen(young->currentCoords.x, young->currentCoords.y))
        return HOENN_KIN_NONE;
    return HoennFollowerKin();
}

// From one tile toward another, along the longer side.
u32 HoennDirToward(s32 x, s32 y, s32 toX, s32 toY)
{
    s32 dx = toX - x, dy = toY - y;

    if (abs(dx) > abs(dy))
        return dx < 0 ? DIR_WEST : DIR_EAST;
    return dy < 0 ? DIR_NORTH : DIR_SOUTH;
}

// Can this one stand there? A swimmer stays in the water, everyone else on land.
bool32 HoennOpenTileFor(struct ObjectEvent *obj, s32 x, s32 y)
{
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    u32 elevation, id;
    bool32 swims;

    if (x < MAP_OFFSET || y < MAP_OFFSET
     || x >= gMapHeader.mapLayout->width + MAP_OFFSET || y >= gMapHeader.mapLayout->height + MAP_OFFSET)
        return FALSE;
    if (MapGridGetCollisionAt(x, y))
        return FALSE;
    swims = MetatileBehavior_IsSurfableWaterOrUnderwater(MapGridGetMetatileBehaviorAt(obj->currentCoords.x, obj->currentCoords.y));
    if (swims != MetatileBehavior_IsSurfableWaterOrUnderwater(MapGridGetMetatileBehaviorAt(x, y)))
        return FALSE;
    elevation = MapGridGetElevationAt(x, y);
    if (elevation != 0 && elevation != 15 && obj->currentElevation != 0 && elevation != obj->currentElevation)
        return FALSE;
    if (x == player->currentCoords.x && y == player->currentCoords.y)
        return FALSE;
    id = GetObjectEventIdByXY(x, y);
    return id == OBJECT_EVENTS_COUNT || &gObjectEvents[id] == obj;
}

// As applymovement does: a Pokémon object's own animation is cleared first.
void HoennStartMoves(struct ObjectEvent *obj, const u8 *moves)
{
    ClearObjectEventMovement(obj, &gSprites[obj->spriteId]);
    gSprites[obj->spriteId].animCmdIndex = 0;
    obj->directionOverwrite = DIR_NONE;
    ScriptMovement_StartObjectMovementScript(obj->localId, obj->mapNum, obj->mapGroup, moves);
}

// Breadth-first from where `obj` stands to the open tile nearest to (toX, toY),
// at most WALK_MAX_STEPS away. Writes the directions to `path` and returns how
// many there are (0: it's already as close as it gets). `corner`: a tile
// diagonal to it is near enough, so a big parent doesn't walk all the way
// around your partner just to stand on top of it.
static u32 FindWay(struct ObjectEvent *obj, s32 toX, s32 toY, bool32 corner, u8 *path)
{
    u8 *from = AllocZeroed(WALK_GRID * WALK_GRID); // 0 = unseen, else the DIR_* it was reached by
    u8 *depth = AllocZeroed(WALK_GRID * WALK_GRID);
    u16 *queue = Alloc(WALK_GRID * WALK_GRID * sizeof(u16));
    s32 x0 = obj->currentCoords.x, y0 = obj->currentCoords.y;
    s32 best = abs(toX - x0) + abs(toY - y0), dx, dy;
    u32 head = 0, tail = 0, bestCell = WALK_CELL(0, 0), steps = 0, k, dir;

    if (corner && abs(toX - x0) <= 1 && abs(toY - y0) <= 1)
        best = 0;
    if (from != NULL && depth != NULL && queue != NULL)
    {
        from[bestCell] = 0xFF;
        queue[tail++] = bestCell;
    }
    while (head < tail && best > 0)
    {
        u32 cell = queue[head++];

        if (depth[cell] == WALK_MAX_STEPS)
            continue;
        for (dir = DIR_SOUTH; dir <= DIR_EAST; dir++)
        {
            u32 next;
            s32 left;

            dx = (s32)(cell % WALK_GRID) - WALK_MAX_STEPS + sStep[dir][0];
            dy = (s32)(cell / WALK_GRID) - WALK_MAX_STEPS + sStep[dir][1];
            next = WALK_CELL(dx, dy); // never off the grid: depth stops first
            if (from[next] != 0 || !HoennOpenTileFor(obj, x0 + dx, y0 + dy))
                continue;
            from[next] = dir;
            depth[next] = depth[cell] + 1;
            queue[tail++] = next;
            left = abs(toX - x0 - dx) + abs(toY - y0 - dy);
            if (corner && best > 0 && abs(toX - x0 - dx) == 1 && abs(toY - y0 - dy) == 1)
                left = 0; // close enough: stop looking
            if (left < best)
            {
                best = left;
                bestCell = next;
            }
        }
    }
    if (tail != 0)
    {
        steps = depth[bestCell];
        for (k = steps; k > 0; k--)
        {
            dir = from[bestCell];
            path[k - 1] = dir;
            bestCell -= sStep[dir][1] * WALK_GRID + sStep[dir][0];
        }
    }
    TRY_FREE_AND_SET_NULL(from);
    TRY_FREE_AND_SET_NULL(depth);
    TRY_FREE_AND_SET_NULL(queue);
    return steps;
}

// Walks (or hops) to the tile nearest (x, y), then turns toward it, or to
// `endDir` if that isn't DIR_NONE. `corner` as in FindWay.
static void WalkNear(struct ObjectEvent *obj, u8 *moves, s32 x, s32 y, bool32 hops, bool32 corner, u32 endDir)
{
    u8 path[WALK_MAX_STEPS];
    u32 steps = FindWay(obj, x, y, corner, path), k;
    s32 endX = obj->currentCoords.x, endY = obj->currentCoords.y;

    for (k = 0; k < steps; k++)
    {
        endX += sStep[path[k]][0];
        endY += sStep[path[k]][1];
        moves[k] = hops ? GetJumpMovementAction(path[k]) : GetWalkNormalMovementAction(path[k]);
    }
    if (endDir == DIR_NONE)
        endDir = HoennDirToward(endX, endY, x, y);
    moves[k++] = GetFaceDirectionMovementAction(endDir);
    moves[k] = MOVEMENT_ACTION_STEP_END;
    HoennStartMoves(obj, moves);
}

// special HoennFamilyWalkUp: VAR_0x8004 (a local ID) comes up to the Pokémon
// behind you; VAR_0x8005 TRUE = hopping. Always starts a movement, so the
// script can waitmovement VAR_0x8004.
void HoennFamilyWalkUp(void)
{
    struct ObjectEvent *obj = FindObject(gSpecialVar_0x8004);
    struct ObjectEvent *follower = GetFollowerObject();
    struct FamilyWalk *walk = &sWalks[gSpecialVar_0x8004 == gSpecialVar_0x8008 ? 0 : 1];

    if (obj == NULL || follower == NULL)
        return;
    walk->localId = obj->localId;
    walk->homeX = obj->currentCoords.x;
    walk->homeY = obj->currentCoords.y;
    walk->homeDir = obj->facingDirection;
    WalkNear(obj, walk->moves, follower->currentCoords.x, follower->currentCoords.y, gSpecialVar_0x8005, !gSpecialVar_0x8005, DIR_NONE);
}

// special HoennFamilyWalkHome: back to where HoennFamilyWalkUp found them, so
// nobody ends up standing in your way.
void HoennFamilyWalkHome(void)
{
    struct ObjectEvent *obj = FindObject(gSpecialVar_0x8004);
    struct FamilyWalk *walk = &sWalks[gSpecialVar_0x8004 == gSpecialVar_0x8008 ? 0 : 1];

    if (obj == NULL || walk->localId != obj->localId)
        return;
    WalkNear(obj, walk->moves, walk->homeX, walk->homeY, gSpecialVar_0x8005, FALSE, walk->homeDir);
}

// special HoennFollowerStepsUp: your partner walks from behind you to your
// side, as seen facing the parent (VAR_0x8008), and turns to it. If it can't
// get there, it only turns.
void HoennFollowerStepsUp(void)
{
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    struct ObjectEvent *follower = GetFollowerObject();
    struct ObjectEvent *parent = FindObject(gSpecialVar_0x8008);
    s32 px = player->currentCoords.x, py = player->currentCoords.y, fx, fy;
    u32 ahead, k = 0, i, side;

    if (follower == NULL || parent == NULL)
        return;
    fx = follower->currentCoords.x, fy = follower->currentCoords.y;
    ahead = HoennDirToward(px, py, parent->currentCoords.x, parent->currentCoords.y);
    // Already beside you if it isn't on the line between you and the parent.
    if (abs(fx - px) + abs(fy - py) == 1
     && ((ahead == DIR_NORTH || ahead == DIR_SOUTH) ? fx == px : fy == py))
    {
        for (i = 0; i < 2 && k == 0; i++)
        {
            if (ahead == DIR_NORTH || ahead == DIR_SOUTH)
                side = i == 0 ? DIR_EAST : DIR_WEST;
            else
                side = i == 0 ? DIR_SOUTH : DIR_NORTH;
            if (!HoennOpenTileFor(follower, fx + sStep[side][0], fy + sStep[side][1])
             || !HoennOpenTileFor(follower, px + sStep[side][0], py + sStep[side][1]))
                continue;
            sFollowerMoves[k++] = GetWalkNormalMovementAction(side);
            sFollowerMoves[k++] = GetWalkNormalMovementAction(HoennDirToward(fx, fy, px, py));
        }
    }
    sFollowerMoves[k++] = GetFaceDirectionMovementAction(ahead);
    sFollowerMoves[k] = MOVEMENT_ACTION_STEP_END;
    HoennStartMoves(follower, sFollowerMoves);
}

#endif // IS_HNS
