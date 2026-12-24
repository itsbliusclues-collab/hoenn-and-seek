#ifndef GUARD_HOENN_CRUISE_H
#define GUARD_HOENN_CRUISE_H

// The voyage engine's shots (src/hoenn_cruise.c explains it): each is a warp to a
// sea map with you hidden at the anchor (the camera) while a ship sails past.
struct CruiseShot
{
    u16 map;
    s16 anchorX, anchorY;   // where you (hidden) stand: the camera
    s16 shipX, shipY;       // where the ship starts
    u8 dir;                 // DIR_*: which way it sails
    u8 tiles;               // how far it sails
    u8 kind;                // HOENN_CRUISE_SHOT_*
};

void HoennCruiseWarpToShot(const struct CruiseShot *shot);

// MR. BRINEY's boat (2.3 H14, src/hoenn_stories_sea.c).
const struct CruiseShot *HoennBrineyShot(u32 trip, u32 shot); // NULL past the last one
void HoennBrineyBufferStop(void);                             // STR_VAR_1 = where he is

#endif // GUARD_HOENN_CRUISE_H
