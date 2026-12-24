// Hoenn & Seek 2.3 (H19): the wild REVIVAL HERB on ROUTE 119. HnS draws no berry
// sprouts (its sprout_hns.png is empty), so Emerald's own sprout is free to be the
// herb: OBJ_EVENT_GFX_BERRY_TREE_EARLY_STAGES shows it on any object that isn't a
// berry tree. Facing up is the sprout's animation (frames 1 and 2), so its map
// object uses MOVEMENT_TYPE_FACE_UP. Included from src/event_object_movement.c.
#if IS_HNS
static const u32 sHoennHerbPic[] = INCBIN_U32("graphics/object_events/pics/berry_trees/sprout.4bpp");

static const struct SpriteFrameImage sPicTable_HoennHerb[] = {
    overworld_frame(sHoennHerbPic, 2, 2, 0),
    overworld_frame(sHoennHerbPic, 2, 2, 0),
    overworld_frame(sHoennHerbPic, 2, 2, 1),
};
#endif
