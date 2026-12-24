// Hoenn & Seek H76: the sea temple's tileset, WALLACE's gym in sea green with pools,
// streams and an archway. Made by tools/hoenn/draw_sea_temple.py; the waterfalls keep
// the gym's tile numbers, so the gym's animation moves them.
const u32 gTilesetTiles_SeaTempleHoenn[] = INCBIN_U32("data/tilesets/secondary/sea_temple_hoenn/tiles.4bpp.fastSmol");
const u16 gTilesetPalettes_SeaTempleHoenn[][16] =
{
    INCBIN_U16("data/tilesets/secondary/sea_temple_hoenn/palettes/00.gbapal"),
    INCBIN_U16("data/tilesets/secondary/sea_temple_hoenn/palettes/01.gbapal"),
    INCBIN_U16("data/tilesets/secondary/sea_temple_hoenn/palettes/02.gbapal"),
    INCBIN_U16("data/tilesets/secondary/sea_temple_hoenn/palettes/03.gbapal"),
    INCBIN_U16("data/tilesets/secondary/sea_temple_hoenn/palettes/04.gbapal"),
    INCBIN_U16("data/tilesets/secondary/sea_temple_hoenn/palettes/05.gbapal"),
    INCBIN_U16("data/tilesets/secondary/sea_temple_hoenn/palettes/06.gbapal"),
    INCBIN_U16("data/tilesets/secondary/sea_temple_hoenn/palettes/07.gbapal"),
    INCBIN_U16("data/tilesets/secondary/sea_temple_hoenn/palettes/08.gbapal"),
    INCBIN_U16("data/tilesets/secondary/sea_temple_hoenn/palettes/09.gbapal"),
    INCBIN_U16("data/tilesets/secondary/sea_temple_hoenn/palettes/10.gbapal"),
    INCBIN_U16("data/tilesets/secondary/sea_temple_hoenn/palettes/11.gbapal"),
    INCBIN_U16("data/tilesets/secondary/sea_temple_hoenn/palettes/12.gbapal"),
    INCBIN_U16("data/tilesets/secondary/sea_temple_hoenn/palettes/13.gbapal"),
    INCBIN_U16("data/tilesets/secondary/sea_temple_hoenn/palettes/14.gbapal"),
    INCBIN_U16("data/tilesets/secondary/sea_temple_hoenn/palettes/15.gbapal"),
};
const u16 gMetatiles_SeaTempleHoenn[] = INCBIN_U16("data/tilesets/secondary/sea_temple_hoenn/metatiles.bin");
const u16 gMetatileAttributes_SeaTempleHoenn[] = INCBIN_U16("data/tilesets/secondary/sea_temple_hoenn/metatile_attributes.bin");
const struct Tileset gTileset_SeaTempleHoenn =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SeaTempleHoenn,
    .palettes = gTilesetPalettes_SeaTempleHoenn,
    .metatiles = gMetatiles_SeaTempleHoenn,
    .metatileAttributes = gMetatileAttributes_SeaTempleHoenn,
    .callback = InitTilesetAnim_SootopolisGym,
};
