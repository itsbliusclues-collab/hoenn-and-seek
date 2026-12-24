// Hoenn & Seek 2.3 P3: saves made inside a room that has since been rebuilt.
//
// OLIVINE's six harbor buildings and ECRUTEAK's dance teacher opened in 2.0 with a plain
// house's room, and got rooms of their own in 2.3 (tools/hoenn/gen_hoenn_interiors.py). A save
// made inside one of them remembers the old room: the layout's number, the tiles around the
// player, and a spot that may now be a wall. The game would draw the old room, but the way out
// is the new room's, on a tile the old one doesn't have, so you'd be locked in.
//
// So, on Continue, a save like that starts at the new room's door mat instead, through the same
// "continue game warp" the Battle Frontier uses. It costs nothing in the save: the old layout's
// number gives it away, or, where the room kept its layout's number (the dance teacher's), the
// tile saved under the player's feet, which isn't the new room's.
#include "global.h"
#include "fieldmap.h"
#include "hoenn_rooms.h"
#include "load_save.h"
#include "overworld.h"
#include "constants/maps.h"

#if IS_HNS

// src/overworld.c defines it without a header declaration.
void SetContinueGameWarp(s8 mapGroup, s8 mapNum, s8 warpId, s16 x, s16 y);

static const u16 sRebuiltRooms[] =
{
    MAP_OLIVINE_CITY_HARBOR_OFFICE_HOENN,
    MAP_OLIVINE_CITY_SAILORS_HOUSE_HOENN,
    MAP_OLIVINE_CITY_CAPTAINS_HOUSE_HOENN,
    MAP_OLIVINE_CITY_TACKLE_SHOP_HOENN,
    MAP_OLIVINE_CITY_SHIPWRIGHT_HOENN,
    MAP_OLIVINE_CITY_KEEPERS_HOUSE_HOENN,
    MAP_ECRUTEAK_CITY_DANCE_TEACHER_HOENN,
};

static bool32 IsSavedInOldRoom(void)
{
    const struct WarpData *location = &gSaveBlock1Ptr->location;
    const struct MapLayout *layout = Overworld_GetMapHeaderByGroupAndId(location->mapGroup, location->mapNum)->mapLayout;
    s32 x = gSaveBlock1Ptr->pos.x, y = gSaveBlock1Ptr->pos.y;

    if (GetMapLayout(gSaveBlock1Ptr->mapLayoutId) != layout)
        return TRUE;
    if (x < 0 || y < 0 || x >= layout->width || y >= layout->height)
        return TRUE;
    // The saved view is the MAP_OFFSET_W x MAP_OFFSET_H blocks around the player.
    return gSaveBlock1Ptr->mapView[MAP_OFFSET * MAP_OFFSET_W + MAP_OFFSET] != layout->map[y * layout->width + x];
}

// Called by CB2_ContinueSavedGame before the map is set up (which uses the saved view up).
void HoennLeaveRebuiltRoom(void)
{
    const struct WarpData *location = &gSaveBlock1Ptr->location;
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sRebuiltRooms); i++)
    {
        if (sRebuiltRooms[i] == ((location->mapGroup << 8) | location->mapNum))
        {
            if (IsSavedInOldRoom())
            {
                SetContinueGameWarp(location->mapGroup, location->mapNum, 0, WARP_ID_NONE, WARP_ID_NONE);
                SetContinueGameWarpStatus();
            }
            return;
        }
    }
}

#endif // IS_HNS
