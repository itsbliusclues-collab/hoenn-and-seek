// Hoenn & Seek (Dec 23): the forest of the past's tilesets, included at the end
// of src/tilesets.c. ILEX FOREST's own, in older, mossier colors; the second one
// also has the great trees and the carpenter's timber. The files are painted by
// tools/hoenn/gen_hoenn_past_forest.py.

const u16 gTilesetPalettes_JohtoSouth_PastHoenn[][16] =
{
    INCBIN_U16("data/tilesets/primary/johto_south_past_hoenn/palettes/00.gbapal"),
    INCBIN_U16("data/tilesets/primary/johto_south_past_hoenn/palettes/01.gbapal"),
    INCBIN_U16("data/tilesets/primary/johto_south_past_hoenn/palettes/02.gbapal"),
    INCBIN_U16("data/tilesets/primary/johto_south_past_hoenn/palettes/03.gbapal"),
    INCBIN_U16("data/tilesets/primary/johto_south_past_hoenn/palettes/04.gbapal"),
    INCBIN_U16("data/tilesets/primary/johto_south_past_hoenn/palettes/05.gbapal"),
    INCBIN_U16("data/tilesets/primary/johto_south_past_hoenn/palettes/06.gbapal"),
    INCBIN_U16("data/tilesets/primary/johto_south_past_hoenn/palettes/07.gbapal"),
    INCBIN_U16("data/tilesets/primary/johto_south_past_hoenn/palettes/08.gbapal"),
    INCBIN_U16("data/tilesets/primary/johto_south_past_hoenn/palettes/09.gbapal"),
    INCBIN_U16("data/tilesets/primary/johto_south_past_hoenn/palettes/10.gbapal"),
    INCBIN_U16("data/tilesets/primary/johto_south_past_hoenn/palettes/11.gbapal"),
    INCBIN_U16("data/tilesets/primary/johto_south_past_hoenn/palettes/12.gbapal"),
    INCBIN_U16("data/tilesets/primary/johto_south_past_hoenn/palettes/13.gbapal"),
    INCBIN_U16("data/tilesets/primary/johto_south_past_hoenn/palettes/14.gbapal"),
    INCBIN_U16("data/tilesets/primary/johto_south_past_hoenn/palettes/15.gbapal"),
};
const struct Tileset gTileset_JohtoSouth_PastHoenn =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_Johto_South_Hns,
    .palettes = gTilesetPalettes_JohtoSouth_PastHoenn,
    .metatiles = gMetatiles_Johto_South_Hns,
    .metatileAttributes = gMetatileAttributes_Johto_South_Hns,
    .callback = InitTilesetAnim_JohtoGeneral,
};

const u32 gTilesetTiles_IlexForest_PastHoenn[] = INCBIN_U32("data/tilesets/secondary/ilex_forest_past_hoenn/tiles.4bpp.fastSmol");
const u16 gTilesetPalettes_IlexForest_PastHoenn[][16] =
{
    INCBIN_U16("data/tilesets/secondary/ilex_forest_past_hoenn/palettes/00.gbapal"),
    INCBIN_U16("data/tilesets/secondary/ilex_forest_past_hoenn/palettes/01.gbapal"),
    INCBIN_U16("data/tilesets/secondary/ilex_forest_past_hoenn/palettes/02.gbapal"),
    INCBIN_U16("data/tilesets/secondary/ilex_forest_past_hoenn/palettes/03.gbapal"),
    INCBIN_U16("data/tilesets/secondary/ilex_forest_past_hoenn/palettes/04.gbapal"),
    INCBIN_U16("data/tilesets/secondary/ilex_forest_past_hoenn/palettes/05.gbapal"),
    INCBIN_U16("data/tilesets/secondary/ilex_forest_past_hoenn/palettes/06.gbapal"),
    INCBIN_U16("data/tilesets/secondary/ilex_forest_past_hoenn/palettes/07.gbapal"),
    INCBIN_U16("data/tilesets/secondary/ilex_forest_past_hoenn/palettes/08.gbapal"),
    INCBIN_U16("data/tilesets/secondary/ilex_forest_past_hoenn/palettes/09.gbapal"),
    INCBIN_U16("data/tilesets/secondary/ilex_forest_past_hoenn/palettes/10.gbapal"),
    INCBIN_U16("data/tilesets/secondary/ilex_forest_past_hoenn/palettes/11.gbapal"),
    INCBIN_U16("data/tilesets/secondary/ilex_forest_past_hoenn/palettes/12.gbapal"),
    INCBIN_U16("data/tilesets/secondary/ilex_forest_past_hoenn/palettes/13.gbapal"),
    INCBIN_U16("data/tilesets/secondary/ilex_forest_past_hoenn/palettes/14.gbapal"),
    INCBIN_U16("data/tilesets/secondary/ilex_forest_past_hoenn/palettes/15.gbapal"),
};
const u16 gMetatiles_IlexForest_PastHoenn[] = INCBIN_U16("data/tilesets/secondary/ilex_forest_past_hoenn/metatiles.bin");
const u16 gMetatileAttributes_IlexForest_PastHoenn[] = INCBIN_U16("data/tilesets/secondary/ilex_forest_past_hoenn/metatile_attributes.bin");
const struct Tileset gTileset_IlexForest_PastHoenn =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_IlexForest_PastHoenn,
    .palettes = gTilesetPalettes_IlexForest_PastHoenn,
    .metatiles = gMetatiles_IlexForest_PastHoenn,
    .metatileAttributes = gMetatileAttributes_IlexForest_PastHoenn,
    .callback = NULL,
};
