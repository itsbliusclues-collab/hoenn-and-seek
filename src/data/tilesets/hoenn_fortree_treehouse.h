// Hoenn & Seek 2.3 H6: the tileset of the newlyweds' treehouse in FORTREE CITY.
// Emerald's house furniture on FORTREE's floor: gTileset_GenericBuilding's tiles
// and palettes, with metatiles of its own (tools/hoenn/gen_fortree_treehouse.py
// makes them, and explains why).
#if IS_HNS
const u16 gMetatiles_FortreeTreehouse_hoenn[] = INCBIN_U16("data/tilesets/secondary/fortree_treehouse_hoenn/metatiles.bin");
const u16 gMetatileAttributes_FortreeTreehouse_hoenn[] = INCBIN_U16("data/tilesets/secondary/fortree_treehouse_hoenn/metatile_attributes.bin");

const struct Tileset gTileset_FortreeTreehouse_hoenn =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_GenericBuilding,
    .palettes = gTilesetPalettes_GenericBuilding,
    .metatiles = gMetatiles_FortreeTreehouse_hoenn,
    .metatileAttributes = gMetatileAttributes_FortreeTreehouse_hoenn,
    .callback = NULL,
};
#endif // IS_HNS
