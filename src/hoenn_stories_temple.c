// Hoenn & Seek 2.3 H76: the MANAPHY temple, RIPTIDE's second chance.
//
// It starts the day after the ORB story (H69) ends:
//
//   TOLD_CREW     ROUTE 124's rescue crew: the sonar finds a second shrine, at night
//   TOLD_RIPTIDE  RIPTIDE in LILYCOVE asks you along, and waits down there from then on
//   CRADLE_OPEN   the crown turned out to be a cradle. Only matters when your party had
//                 no room for the EGG: RIPTIDE keeps watch until you come back
//   GOT_EGG       over. The door never opens again
//
// The door is ROUTE 129's second one on the sea floor, (32,21). It's part of the map,
// so the map's ON_LOAD walls it up unless HoennTempleDoorOpen() says otherwise. You can
// always leave: the way out lands in front of the door, not in it.
//
// Scenes are in data/scripts/hoenn_stories_temple.inc, the tileset and the crown in
// tools/hoenn/draw_sea_temple.py, the rooms' blocks in data/hoenn/sea_temple/.
#include "global.h"
#include "event_data.h"
#include "hoenn.h"
#include "constants/hoenn_events_2_3.h"
#include "constants/hoenn_phone.h"
#include "constants/map_groups.h"

#if IS_HNS

#define ON_MAP(map) (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(map) && gSaveBlock1Ptr->location.mapNum == MAP_NUM(map))

static void FlagSetTo(u16 flag, bool32 set)
{
    if (set)
        FlagSet(flag);
    else
        FlagClear(flag);
}

static bool32 RiptideIsWaiting(void)
{
    return FlagGet(FLAG_HOENN_TEMPLE_TOLD_RIPTIDE) && !FlagGet(FLAG_HOENN_TEMPLE_GOT_EGG);
}

// specialvar VAR_RESULT, HoennTempleDoorOpen
u16 HoennTempleDoorOpen(void)
{
    return RiptideIsWaiting() && HoennStoryIsNight();
}

// Every map load, before objects spawn.
void HoennUpdateTemple(void)
{
    FlagSetTo(FLAG_HOENN_HIDE_TEMPLE_LIGHT, !HoennTempleDoorOpen());
    FlagSetTo(FLAG_HOENN_HIDE_TEMPLE_RIPTIDE, !RiptideIsWaiting());
    FlagSetTo(FLAG_HOENN_HIDE_HIDEOUT_RIPTIDE, VarGet(VAR_HOENN_ORBS_STATE) < HOENN_ORBS_DONE || RiptideIsWaiting());
}

// From HoennSkyDueCall. Not down there: it's about what people saw from a boat.
u16 HoennTempleDueCall(void)
{
    if (!FlagGet(FLAG_HOENN_BM_PHONE) || !FlagGet(FLAG_HOENN_TEMPLE_GOT_EGG) || FlagGet(FLAG_HOENN_CALL_TEMPLE)
     || ON_MAP(MAP_SEA_TEMPLE_HALL_HOENN) || ON_MAP(MAP_SEA_TEMPLE_STREAMS_HOENN) || ON_MAP(MAP_SEA_TEMPLE_CRADLE_HOENN))
        return HOENN_CALL_NONE;
    return HOENN_CALL_TEMPLE;
}

#else

void HoennUpdateTemple(void) {}
u16 HoennTempleDueCall(void) { return 0; }
u16 HoennTempleDoorOpen(void) { return FALSE; }

#endif // IS_HNS
