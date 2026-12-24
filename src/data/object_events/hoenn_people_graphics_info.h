// Hoenn & Seek 2.2: frame tables and graphics info of RYAN's and DAN's sprites
// (pics in hoenn_people_pics.h). Same shape as HnS's 16x32 people, own palette each.

static const struct SpriteFrameImage sPicTable_Ryan[] = {
    overworld_frame(gObjectEventPic_Ryan, 2, 4, 0),
    overworld_frame(gObjectEventPic_Ryan, 2, 4, 1),
    overworld_frame(gObjectEventPic_Ryan, 2, 4, 2),
    overworld_frame(gObjectEventPic_Ryan, 2, 4, 3),
    overworld_frame(gObjectEventPic_Ryan, 2, 4, 4),
    overworld_frame(gObjectEventPic_Ryan, 2, 4, 5),
    overworld_frame(gObjectEventPic_Ryan, 2, 4, 6),
    overworld_frame(gObjectEventPic_Ryan, 2, 4, 7),
    overworld_frame(gObjectEventPic_Ryan, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Ryan = {TAG_NONE, OBJ_EVENT_PAL_TAG_RYAN, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_Ryan, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_Dan[] = {
    overworld_frame(gObjectEventPic_Dan, 2, 4, 0),
    overworld_frame(gObjectEventPic_Dan, 2, 4, 1),
    overworld_frame(gObjectEventPic_Dan, 2, 4, 2),
    overworld_frame(gObjectEventPic_Dan, 2, 4, 3),
    overworld_frame(gObjectEventPic_Dan, 2, 4, 4),
    overworld_frame(gObjectEventPic_Dan, 2, 4, 5),
    overworld_frame(gObjectEventPic_Dan, 2, 4, 6),
    overworld_frame(gObjectEventPic_Dan, 2, 4, 7),
    overworld_frame(gObjectEventPic_Dan, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Dan = {TAG_NONE, OBJ_EVENT_PAL_TAG_DAN, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_Dan, gDummySpriteAffineAnimTable};

// 2.3 K12: GORDON and NELL, the recolored GENTLEMAN and LASS.
static const struct SpriteFrameImage sPicTable_Gordon[] = {
    overworld_frame(gObjectEventPic_Gordon, 2, 4, 0),
    overworld_frame(gObjectEventPic_Gordon, 2, 4, 1),
    overworld_frame(gObjectEventPic_Gordon, 2, 4, 2),
    overworld_frame(gObjectEventPic_Gordon, 2, 4, 3),
    overworld_frame(gObjectEventPic_Gordon, 2, 4, 4),
    overworld_frame(gObjectEventPic_Gordon, 2, 4, 5),
    overworld_frame(gObjectEventPic_Gordon, 2, 4, 6),
    overworld_frame(gObjectEventPic_Gordon, 2, 4, 7),
    overworld_frame(gObjectEventPic_Gordon, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Gordon = {TAG_NONE, OBJ_EVENT_PAL_TAG_GORDON, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_Gordon, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_Nell[] = {
    overworld_frame(gObjectEventPic_Nell, 2, 4, 0),
    overworld_frame(gObjectEventPic_Nell, 2, 4, 1),
    overworld_frame(gObjectEventPic_Nell, 2, 4, 2),
    overworld_frame(gObjectEventPic_Nell, 2, 4, 3),
    overworld_frame(gObjectEventPic_Nell, 2, 4, 4),
    overworld_frame(gObjectEventPic_Nell, 2, 4, 5),
    overworld_frame(gObjectEventPic_Nell, 2, 4, 6),
    overworld_frame(gObjectEventPic_Nell, 2, 4, 7),
    overworld_frame(gObjectEventPic_Nell, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Nell = {TAG_NONE, OBJ_EVENT_PAL_TAG_NELL, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_Nell, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_Farren[] = {
    overworld_frame(gObjectEventPic_Farren, 2, 4, 0),
    overworld_frame(gObjectEventPic_Farren, 2, 4, 1),
    overworld_frame(gObjectEventPic_Farren, 2, 4, 2),
    overworld_frame(gObjectEventPic_Farren, 2, 4, 3),
    overworld_frame(gObjectEventPic_Farren, 2, 4, 4),
    overworld_frame(gObjectEventPic_Farren, 2, 4, 5),
    overworld_frame(gObjectEventPic_Farren, 2, 4, 6),
    overworld_frame(gObjectEventPic_Farren, 2, 4, 7),
    overworld_frame(gObjectEventPic_Farren, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Farren = {TAG_NONE, OBJ_EVENT_PAL_TAG_FARREN, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_Farren, gDummySpriteAffineAnimTable};

// Hoenn & Seek 2.3: our own characters, from the Gen 4-5 trainer pack by Mashirosakura and Young-Dante.
// Partners share a palette (ELLE has DREW's, TESSA REID's, MIKA KOJI's): their maps are at the screen's palette limit.
static const struct SpriteFrameImage sPicTable_Hiroshi[] = {
    overworld_frame(gObjectEventPic_Hiroshi, 2, 4, 0),
    overworld_frame(gObjectEventPic_Hiroshi, 2, 4, 1),
    overworld_frame(gObjectEventPic_Hiroshi, 2, 4, 2),
    overworld_frame(gObjectEventPic_Hiroshi, 2, 4, 3),
    overworld_frame(gObjectEventPic_Hiroshi, 2, 4, 4),
    overworld_frame(gObjectEventPic_Hiroshi, 2, 4, 5),
    overworld_frame(gObjectEventPic_Hiroshi, 2, 4, 6),
    overworld_frame(gObjectEventPic_Hiroshi, 2, 4, 7),
    overworld_frame(gObjectEventPic_Hiroshi, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Hiroshi = {TAG_NONE, OBJ_EVENT_PAL_TAG_HIROSHI, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_Hiroshi, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_Gus[] = {
    overworld_frame(gObjectEventPic_Gus, 2, 4, 0),
    overworld_frame(gObjectEventPic_Gus, 2, 4, 1),
    overworld_frame(gObjectEventPic_Gus, 2, 4, 2),
    overworld_frame(gObjectEventPic_Gus, 2, 4, 3),
    overworld_frame(gObjectEventPic_Gus, 2, 4, 4),
    overworld_frame(gObjectEventPic_Gus, 2, 4, 5),
    overworld_frame(gObjectEventPic_Gus, 2, 4, 6),
    overworld_frame(gObjectEventPic_Gus, 2, 4, 7),
    overworld_frame(gObjectEventPic_Gus, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Gus = {TAG_NONE, OBJ_EVENT_PAL_TAG_GUS, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_Gus, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_Vance[] = {
    overworld_frame(gObjectEventPic_Vance, 2, 4, 0),
    overworld_frame(gObjectEventPic_Vance, 2, 4, 1),
    overworld_frame(gObjectEventPic_Vance, 2, 4, 2),
    overworld_frame(gObjectEventPic_Vance, 2, 4, 3),
    overworld_frame(gObjectEventPic_Vance, 2, 4, 4),
    overworld_frame(gObjectEventPic_Vance, 2, 4, 5),
    overworld_frame(gObjectEventPic_Vance, 2, 4, 6),
    overworld_frame(gObjectEventPic_Vance, 2, 4, 7),
    overworld_frame(gObjectEventPic_Vance, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Vance = {TAG_NONE, OBJ_EVENT_PAL_TAG_VANCE, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_Vance, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_Hamish[] = {
    overworld_frame(gObjectEventPic_Hamish, 2, 4, 0),
    overworld_frame(gObjectEventPic_Hamish, 2, 4, 1),
    overworld_frame(gObjectEventPic_Hamish, 2, 4, 2),
    overworld_frame(gObjectEventPic_Hamish, 2, 4, 3),
    overworld_frame(gObjectEventPic_Hamish, 2, 4, 4),
    overworld_frame(gObjectEventPic_Hamish, 2, 4, 5),
    overworld_frame(gObjectEventPic_Hamish, 2, 4, 6),
    overworld_frame(gObjectEventPic_Hamish, 2, 4, 7),
    overworld_frame(gObjectEventPic_Hamish, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Hamish = {TAG_NONE, OBJ_EVENT_PAL_TAG_HAMISH, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_Hamish, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_Drew[] = {
    overworld_frame(gObjectEventPic_Drew, 2, 4, 0),
    overworld_frame(gObjectEventPic_Drew, 2, 4, 1),
    overworld_frame(gObjectEventPic_Drew, 2, 4, 2),
    overworld_frame(gObjectEventPic_Drew, 2, 4, 3),
    overworld_frame(gObjectEventPic_Drew, 2, 4, 4),
    overworld_frame(gObjectEventPic_Drew, 2, 4, 5),
    overworld_frame(gObjectEventPic_Drew, 2, 4, 6),
    overworld_frame(gObjectEventPic_Drew, 2, 4, 7),
    overworld_frame(gObjectEventPic_Drew, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Drew = {TAG_NONE, OBJ_EVENT_PAL_TAG_DREW, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_Drew, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_Elle[] = {
    overworld_frame(gObjectEventPic_Elle, 2, 4, 0),
    overworld_frame(gObjectEventPic_Elle, 2, 4, 1),
    overworld_frame(gObjectEventPic_Elle, 2, 4, 2),
    overworld_frame(gObjectEventPic_Elle, 2, 4, 3),
    overworld_frame(gObjectEventPic_Elle, 2, 4, 4),
    overworld_frame(gObjectEventPic_Elle, 2, 4, 5),
    overworld_frame(gObjectEventPic_Elle, 2, 4, 6),
    overworld_frame(gObjectEventPic_Elle, 2, 4, 7),
    overworld_frame(gObjectEventPic_Elle, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Elle = {TAG_NONE, OBJ_EVENT_PAL_TAG_DREW, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_Elle, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_Reid[] = {
    overworld_frame(gObjectEventPic_Reid, 2, 4, 0),
    overworld_frame(gObjectEventPic_Reid, 2, 4, 1),
    overworld_frame(gObjectEventPic_Reid, 2, 4, 2),
    overworld_frame(gObjectEventPic_Reid, 2, 4, 3),
    overworld_frame(gObjectEventPic_Reid, 2, 4, 4),
    overworld_frame(gObjectEventPic_Reid, 2, 4, 5),
    overworld_frame(gObjectEventPic_Reid, 2, 4, 6),
    overworld_frame(gObjectEventPic_Reid, 2, 4, 7),
    overworld_frame(gObjectEventPic_Reid, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Reid = {TAG_NONE, OBJ_EVENT_PAL_TAG_REID, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_Reid, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_Tessa[] = {
    overworld_frame(gObjectEventPic_Tessa, 2, 4, 0),
    overworld_frame(gObjectEventPic_Tessa, 2, 4, 1),
    overworld_frame(gObjectEventPic_Tessa, 2, 4, 2),
    overworld_frame(gObjectEventPic_Tessa, 2, 4, 3),
    overworld_frame(gObjectEventPic_Tessa, 2, 4, 4),
    overworld_frame(gObjectEventPic_Tessa, 2, 4, 5),
    overworld_frame(gObjectEventPic_Tessa, 2, 4, 6),
    overworld_frame(gObjectEventPic_Tessa, 2, 4, 7),
    overworld_frame(gObjectEventPic_Tessa, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Tessa = {TAG_NONE, OBJ_EVENT_PAL_TAG_REID, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_Tessa, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_Koji[] = {
    overworld_frame(gObjectEventPic_Koji, 2, 4, 0),
    overworld_frame(gObjectEventPic_Koji, 2, 4, 1),
    overworld_frame(gObjectEventPic_Koji, 2, 4, 2),
    overworld_frame(gObjectEventPic_Koji, 2, 4, 3),
    overworld_frame(gObjectEventPic_Koji, 2, 4, 4),
    overworld_frame(gObjectEventPic_Koji, 2, 4, 5),
    overworld_frame(gObjectEventPic_Koji, 2, 4, 6),
    overworld_frame(gObjectEventPic_Koji, 2, 4, 7),
    overworld_frame(gObjectEventPic_Koji, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Koji = {TAG_NONE, OBJ_EVENT_PAL_TAG_KOJI, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_Koji, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_Mika[] = {
    overworld_frame(gObjectEventPic_Mika, 2, 4, 0),
    overworld_frame(gObjectEventPic_Mika, 2, 4, 1),
    overworld_frame(gObjectEventPic_Mika, 2, 4, 2),
    overworld_frame(gObjectEventPic_Mika, 2, 4, 3),
    overworld_frame(gObjectEventPic_Mika, 2, 4, 4),
    overworld_frame(gObjectEventPic_Mika, 2, 4, 5),
    overworld_frame(gObjectEventPic_Mika, 2, 4, 6),
    overworld_frame(gObjectEventPic_Mika, 2, 4, 7),
    overworld_frame(gObjectEventPic_Mika, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Mika = {TAG_NONE, OBJ_EVENT_PAL_TAG_KOJI, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_Mika, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_MiaPia[] = {
    overworld_frame(gObjectEventPic_MiaPia, 2, 4, 0),
    overworld_frame(gObjectEventPic_MiaPia, 2, 4, 1),
    overworld_frame(gObjectEventPic_MiaPia, 2, 4, 2),
    overworld_frame(gObjectEventPic_MiaPia, 2, 4, 3),
    overworld_frame(gObjectEventPic_MiaPia, 2, 4, 4),
    overworld_frame(gObjectEventPic_MiaPia, 2, 4, 5),
    overworld_frame(gObjectEventPic_MiaPia, 2, 4, 6),
    overworld_frame(gObjectEventPic_MiaPia, 2, 4, 7),
    overworld_frame(gObjectEventPic_MiaPia, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_MiaPia = {TAG_NONE, OBJ_EVENT_PAL_TAG_MIA_PIA, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_MiaPia, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_MuseumPainter[] = {
    overworld_frame(gObjectEventPic_MuseumPainter, 2, 4, 0),
    overworld_frame(gObjectEventPic_MuseumPainter, 2, 4, 1),
    overworld_frame(gObjectEventPic_MuseumPainter, 2, 4, 2),
    overworld_frame(gObjectEventPic_MuseumPainter, 2, 4, 3),
    overworld_frame(gObjectEventPic_MuseumPainter, 2, 4, 4),
    overworld_frame(gObjectEventPic_MuseumPainter, 2, 4, 5),
    overworld_frame(gObjectEventPic_MuseumPainter, 2, 4, 6),
    overworld_frame(gObjectEventPic_MuseumPainter, 2, 4, 7),
    overworld_frame(gObjectEventPic_MuseumPainter, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_MuseumPainter = {TAG_NONE, OBJ_EVENT_PAL_TAG_MUSEUM_PAINTER, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_MuseumPainter, gDummySpriteAffineAnimTable};

// The SINNOH visitors. WAKE, BYRON, CANDICE, PALMER and RILEY are wider than the others, so their frames are 32x32.
static const struct SpriteFrameImage sPicTable_SinnohRoark[] = {
    overworld_frame(gObjectEventPic_SinnohRoark, 2, 4, 0),
    overworld_frame(gObjectEventPic_SinnohRoark, 2, 4, 1),
    overworld_frame(gObjectEventPic_SinnohRoark, 2, 4, 2),
    overworld_frame(gObjectEventPic_SinnohRoark, 2, 4, 3),
    overworld_frame(gObjectEventPic_SinnohRoark, 2, 4, 4),
    overworld_frame(gObjectEventPic_SinnohRoark, 2, 4, 5),
    overworld_frame(gObjectEventPic_SinnohRoark, 2, 4, 6),
    overworld_frame(gObjectEventPic_SinnohRoark, 2, 4, 7),
    overworld_frame(gObjectEventPic_SinnohRoark, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SinnohRoark = {TAG_NONE, OBJ_EVENT_PAL_TAG_SINNOH_ROARK, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_SinnohRoark, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_SinnohGardenia[] = {
    overworld_frame(gObjectEventPic_SinnohGardenia, 2, 4, 0),
    overworld_frame(gObjectEventPic_SinnohGardenia, 2, 4, 1),
    overworld_frame(gObjectEventPic_SinnohGardenia, 2, 4, 2),
    overworld_frame(gObjectEventPic_SinnohGardenia, 2, 4, 3),
    overworld_frame(gObjectEventPic_SinnohGardenia, 2, 4, 4),
    overworld_frame(gObjectEventPic_SinnohGardenia, 2, 4, 5),
    overworld_frame(gObjectEventPic_SinnohGardenia, 2, 4, 6),
    overworld_frame(gObjectEventPic_SinnohGardenia, 2, 4, 7),
    overworld_frame(gObjectEventPic_SinnohGardenia, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SinnohGardenia = {TAG_NONE, OBJ_EVENT_PAL_TAG_SINNOH_GARDENIA, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_SinnohGardenia, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_SinnohMaylene[] = {
    overworld_frame(gObjectEventPic_SinnohMaylene, 2, 4, 0),
    overworld_frame(gObjectEventPic_SinnohMaylene, 2, 4, 1),
    overworld_frame(gObjectEventPic_SinnohMaylene, 2, 4, 2),
    overworld_frame(gObjectEventPic_SinnohMaylene, 2, 4, 3),
    overworld_frame(gObjectEventPic_SinnohMaylene, 2, 4, 4),
    overworld_frame(gObjectEventPic_SinnohMaylene, 2, 4, 5),
    overworld_frame(gObjectEventPic_SinnohMaylene, 2, 4, 6),
    overworld_frame(gObjectEventPic_SinnohMaylene, 2, 4, 7),
    overworld_frame(gObjectEventPic_SinnohMaylene, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SinnohMaylene = {TAG_NONE, OBJ_EVENT_PAL_TAG_SINNOH_MAYLENE, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_SinnohMaylene, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_SinnohCrasherWake[] = {
    overworld_frame(gObjectEventPic_SinnohCrasherWake, 4, 4, 0),
    overworld_frame(gObjectEventPic_SinnohCrasherWake, 4, 4, 1),
    overworld_frame(gObjectEventPic_SinnohCrasherWake, 4, 4, 2),
    overworld_frame(gObjectEventPic_SinnohCrasherWake, 4, 4, 3),
    overworld_frame(gObjectEventPic_SinnohCrasherWake, 4, 4, 4),
    overworld_frame(gObjectEventPic_SinnohCrasherWake, 4, 4, 5),
    overworld_frame(gObjectEventPic_SinnohCrasherWake, 4, 4, 6),
    overworld_frame(gObjectEventPic_SinnohCrasherWake, 4, 4, 7),
    overworld_frame(gObjectEventPic_SinnohCrasherWake, 4, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SinnohCrasherWake = {TAG_NONE, OBJ_EVENT_PAL_TAG_SINNOH_CRASHER_WAKE, OBJ_EVENT_PAL_TAG_NONE, 512, 32, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_32x32, sOamTables_32x32, sAnimTable_Standard, sPicTable_SinnohCrasherWake, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_SinnohFantina[] = {
    overworld_frame(gObjectEventPic_SinnohFantina, 2, 4, 0),
    overworld_frame(gObjectEventPic_SinnohFantina, 2, 4, 1),
    overworld_frame(gObjectEventPic_SinnohFantina, 2, 4, 2),
    overworld_frame(gObjectEventPic_SinnohFantina, 2, 4, 3),
    overworld_frame(gObjectEventPic_SinnohFantina, 2, 4, 4),
    overworld_frame(gObjectEventPic_SinnohFantina, 2, 4, 5),
    overworld_frame(gObjectEventPic_SinnohFantina, 2, 4, 6),
    overworld_frame(gObjectEventPic_SinnohFantina, 2, 4, 7),
    overworld_frame(gObjectEventPic_SinnohFantina, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SinnohFantina = {TAG_NONE, OBJ_EVENT_PAL_TAG_SINNOH_FANTINA, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_SinnohFantina, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_SinnohByron[] = {
    overworld_frame(gObjectEventPic_SinnohByron, 4, 4, 0),
    overworld_frame(gObjectEventPic_SinnohByron, 4, 4, 1),
    overworld_frame(gObjectEventPic_SinnohByron, 4, 4, 2),
    overworld_frame(gObjectEventPic_SinnohByron, 4, 4, 3),
    overworld_frame(gObjectEventPic_SinnohByron, 4, 4, 4),
    overworld_frame(gObjectEventPic_SinnohByron, 4, 4, 5),
    overworld_frame(gObjectEventPic_SinnohByron, 4, 4, 6),
    overworld_frame(gObjectEventPic_SinnohByron, 4, 4, 7),
    overworld_frame(gObjectEventPic_SinnohByron, 4, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SinnohByron = {TAG_NONE, OBJ_EVENT_PAL_TAG_SINNOH_BYRON, OBJ_EVENT_PAL_TAG_NONE, 512, 32, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_32x32, sOamTables_32x32, sAnimTable_Standard, sPicTable_SinnohByron, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_SinnohCandice[] = {
    overworld_frame(gObjectEventPic_SinnohCandice, 4, 4, 0),
    overworld_frame(gObjectEventPic_SinnohCandice, 4, 4, 1),
    overworld_frame(gObjectEventPic_SinnohCandice, 4, 4, 2),
    overworld_frame(gObjectEventPic_SinnohCandice, 4, 4, 3),
    overworld_frame(gObjectEventPic_SinnohCandice, 4, 4, 4),
    overworld_frame(gObjectEventPic_SinnohCandice, 4, 4, 5),
    overworld_frame(gObjectEventPic_SinnohCandice, 4, 4, 6),
    overworld_frame(gObjectEventPic_SinnohCandice, 4, 4, 7),
    overworld_frame(gObjectEventPic_SinnohCandice, 4, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SinnohCandice = {TAG_NONE, OBJ_EVENT_PAL_TAG_SINNOH_CANDICE, OBJ_EVENT_PAL_TAG_NONE, 512, 32, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_32x32, sOamTables_32x32, sAnimTable_Standard, sPicTable_SinnohCandice, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_SinnohVolkner[] = {
    overworld_frame(gObjectEventPic_SinnohVolkner, 2, 4, 0),
    overworld_frame(gObjectEventPic_SinnohVolkner, 2, 4, 1),
    overworld_frame(gObjectEventPic_SinnohVolkner, 2, 4, 2),
    overworld_frame(gObjectEventPic_SinnohVolkner, 2, 4, 3),
    overworld_frame(gObjectEventPic_SinnohVolkner, 2, 4, 4),
    overworld_frame(gObjectEventPic_SinnohVolkner, 2, 4, 5),
    overworld_frame(gObjectEventPic_SinnohVolkner, 2, 4, 6),
    overworld_frame(gObjectEventPic_SinnohVolkner, 2, 4, 7),
    overworld_frame(gObjectEventPic_SinnohVolkner, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SinnohVolkner = {TAG_NONE, OBJ_EVENT_PAL_TAG_SINNOH_VOLKNER, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_SinnohVolkner, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_SinnohAaron[] = {
    overworld_frame(gObjectEventPic_SinnohAaron, 2, 4, 0),
    overworld_frame(gObjectEventPic_SinnohAaron, 2, 4, 1),
    overworld_frame(gObjectEventPic_SinnohAaron, 2, 4, 2),
    overworld_frame(gObjectEventPic_SinnohAaron, 2, 4, 3),
    overworld_frame(gObjectEventPic_SinnohAaron, 2, 4, 4),
    overworld_frame(gObjectEventPic_SinnohAaron, 2, 4, 5),
    overworld_frame(gObjectEventPic_SinnohAaron, 2, 4, 6),
    overworld_frame(gObjectEventPic_SinnohAaron, 2, 4, 7),
    overworld_frame(gObjectEventPic_SinnohAaron, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SinnohAaron = {TAG_NONE, OBJ_EVENT_PAL_TAG_SINNOH_AARON, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_SinnohAaron, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_SinnohBertha[] = {
    overworld_frame(gObjectEventPic_SinnohBertha, 2, 4, 0),
    overworld_frame(gObjectEventPic_SinnohBertha, 2, 4, 1),
    overworld_frame(gObjectEventPic_SinnohBertha, 2, 4, 2),
    overworld_frame(gObjectEventPic_SinnohBertha, 2, 4, 3),
    overworld_frame(gObjectEventPic_SinnohBertha, 2, 4, 4),
    overworld_frame(gObjectEventPic_SinnohBertha, 2, 4, 5),
    overworld_frame(gObjectEventPic_SinnohBertha, 2, 4, 6),
    overworld_frame(gObjectEventPic_SinnohBertha, 2, 4, 7),
    overworld_frame(gObjectEventPic_SinnohBertha, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SinnohBertha = {TAG_NONE, OBJ_EVENT_PAL_TAG_SINNOH_BERTHA, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_SinnohBertha, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_SinnohFlint[] = {
    overworld_frame(gObjectEventPic_SinnohFlint, 2, 4, 0),
    overworld_frame(gObjectEventPic_SinnohFlint, 2, 4, 1),
    overworld_frame(gObjectEventPic_SinnohFlint, 2, 4, 2),
    overworld_frame(gObjectEventPic_SinnohFlint, 2, 4, 3),
    overworld_frame(gObjectEventPic_SinnohFlint, 2, 4, 4),
    overworld_frame(gObjectEventPic_SinnohFlint, 2, 4, 5),
    overworld_frame(gObjectEventPic_SinnohFlint, 2, 4, 6),
    overworld_frame(gObjectEventPic_SinnohFlint, 2, 4, 7),
    overworld_frame(gObjectEventPic_SinnohFlint, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SinnohFlint = {TAG_NONE, OBJ_EVENT_PAL_TAG_SINNOH_FLINT, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_SinnohFlint, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_SinnohLucian[] = {
    overworld_frame(gObjectEventPic_SinnohLucian, 2, 4, 0),
    overworld_frame(gObjectEventPic_SinnohLucian, 2, 4, 1),
    overworld_frame(gObjectEventPic_SinnohLucian, 2, 4, 2),
    overworld_frame(gObjectEventPic_SinnohLucian, 2, 4, 3),
    overworld_frame(gObjectEventPic_SinnohLucian, 2, 4, 4),
    overworld_frame(gObjectEventPic_SinnohLucian, 2, 4, 5),
    overworld_frame(gObjectEventPic_SinnohLucian, 2, 4, 6),
    overworld_frame(gObjectEventPic_SinnohLucian, 2, 4, 7),
    overworld_frame(gObjectEventPic_SinnohLucian, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SinnohLucian = {TAG_NONE, OBJ_EVENT_PAL_TAG_SINNOH_LUCIAN, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_SinnohLucian, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_SinnohCynthia[] = {
    overworld_frame(gObjectEventPic_SinnohCynthia, 2, 4, 0),
    overworld_frame(gObjectEventPic_SinnohCynthia, 2, 4, 1),
    overworld_frame(gObjectEventPic_SinnohCynthia, 2, 4, 2),
    overworld_frame(gObjectEventPic_SinnohCynthia, 2, 4, 3),
    overworld_frame(gObjectEventPic_SinnohCynthia, 2, 4, 4),
    overworld_frame(gObjectEventPic_SinnohCynthia, 2, 4, 5),
    overworld_frame(gObjectEventPic_SinnohCynthia, 2, 4, 6),
    overworld_frame(gObjectEventPic_SinnohCynthia, 2, 4, 7),
    overworld_frame(gObjectEventPic_SinnohCynthia, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SinnohCynthia = {TAG_NONE, OBJ_EVENT_PAL_TAG_SINNOH_CYNTHIA, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_SinnohCynthia, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_SinnohBarry[] = {
    overworld_frame(gObjectEventPic_SinnohBarry, 2, 4, 0),
    overworld_frame(gObjectEventPic_SinnohBarry, 2, 4, 1),
    overworld_frame(gObjectEventPic_SinnohBarry, 2, 4, 2),
    overworld_frame(gObjectEventPic_SinnohBarry, 2, 4, 3),
    overworld_frame(gObjectEventPic_SinnohBarry, 2, 4, 4),
    overworld_frame(gObjectEventPic_SinnohBarry, 2, 4, 5),
    overworld_frame(gObjectEventPic_SinnohBarry, 2, 4, 6),
    overworld_frame(gObjectEventPic_SinnohBarry, 2, 4, 7),
    overworld_frame(gObjectEventPic_SinnohBarry, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SinnohBarry = {TAG_NONE, OBJ_EVENT_PAL_TAG_SINNOH_BARRY, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_SinnohBarry, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_SinnohLucas[] = {
    overworld_frame(gObjectEventPic_SinnohLucas, 2, 4, 0),
    overworld_frame(gObjectEventPic_SinnohLucas, 2, 4, 1),
    overworld_frame(gObjectEventPic_SinnohLucas, 2, 4, 2),
    overworld_frame(gObjectEventPic_SinnohLucas, 2, 4, 3),
    overworld_frame(gObjectEventPic_SinnohLucas, 2, 4, 4),
    overworld_frame(gObjectEventPic_SinnohLucas, 2, 4, 5),
    overworld_frame(gObjectEventPic_SinnohLucas, 2, 4, 6),
    overworld_frame(gObjectEventPic_SinnohLucas, 2, 4, 7),
    overworld_frame(gObjectEventPic_SinnohLucas, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SinnohLucas = {TAG_NONE, OBJ_EVENT_PAL_TAG_SINNOH_LUCAS, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_SinnohLucas, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_SinnohDawn[] = {
    overworld_frame(gObjectEventPic_SinnohDawn, 2, 4, 0),
    overworld_frame(gObjectEventPic_SinnohDawn, 2, 4, 1),
    overworld_frame(gObjectEventPic_SinnohDawn, 2, 4, 2),
    overworld_frame(gObjectEventPic_SinnohDawn, 2, 4, 3),
    overworld_frame(gObjectEventPic_SinnohDawn, 2, 4, 4),
    overworld_frame(gObjectEventPic_SinnohDawn, 2, 4, 5),
    overworld_frame(gObjectEventPic_SinnohDawn, 2, 4, 6),
    overworld_frame(gObjectEventPic_SinnohDawn, 2, 4, 7),
    overworld_frame(gObjectEventPic_SinnohDawn, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SinnohDawn = {TAG_NONE, OBJ_EVENT_PAL_TAG_SINNOH_DAWN, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_SinnohDawn, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_SinnohPalmer[] = {
    overworld_frame(gObjectEventPic_SinnohPalmer, 4, 4, 0),
    overworld_frame(gObjectEventPic_SinnohPalmer, 4, 4, 1),
    overworld_frame(gObjectEventPic_SinnohPalmer, 4, 4, 2),
    overworld_frame(gObjectEventPic_SinnohPalmer, 4, 4, 3),
    overworld_frame(gObjectEventPic_SinnohPalmer, 4, 4, 4),
    overworld_frame(gObjectEventPic_SinnohPalmer, 4, 4, 5),
    overworld_frame(gObjectEventPic_SinnohPalmer, 4, 4, 6),
    overworld_frame(gObjectEventPic_SinnohPalmer, 4, 4, 7),
    overworld_frame(gObjectEventPic_SinnohPalmer, 4, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SinnohPalmer = {TAG_NONE, OBJ_EVENT_PAL_TAG_SINNOH_PALMER, OBJ_EVENT_PAL_TAG_NONE, 512, 32, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_32x32, sOamTables_32x32, sAnimTable_Standard, sPicTable_SinnohPalmer, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_SinnohRiley[] = {
    overworld_frame(gObjectEventPic_SinnohRiley, 4, 4, 0),
    overworld_frame(gObjectEventPic_SinnohRiley, 4, 4, 1),
    overworld_frame(gObjectEventPic_SinnohRiley, 4, 4, 2),
    overworld_frame(gObjectEventPic_SinnohRiley, 4, 4, 3),
    overworld_frame(gObjectEventPic_SinnohRiley, 4, 4, 4),
    overworld_frame(gObjectEventPic_SinnohRiley, 4, 4, 5),
    overworld_frame(gObjectEventPic_SinnohRiley, 4, 4, 6),
    overworld_frame(gObjectEventPic_SinnohRiley, 4, 4, 7),
    overworld_frame(gObjectEventPic_SinnohRiley, 4, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SinnohRiley = {TAG_NONE, OBJ_EVENT_PAL_TAG_SINNOH_RILEY, OBJ_EVENT_PAL_TAG_NONE, 512, 32, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_32x32, sOamTables_32x32, sAnimTable_Standard, sPicTable_SinnohRiley, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_SinnohRowan[] = {
    overworld_frame(gObjectEventPic_SinnohRowan, 2, 4, 0),
    overworld_frame(gObjectEventPic_SinnohRowan, 2, 4, 1),
    overworld_frame(gObjectEventPic_SinnohRowan, 2, 4, 2),
    overworld_frame(gObjectEventPic_SinnohRowan, 2, 4, 3),
    overworld_frame(gObjectEventPic_SinnohRowan, 2, 4, 4),
    overworld_frame(gObjectEventPic_SinnohRowan, 2, 4, 5),
    overworld_frame(gObjectEventPic_SinnohRowan, 2, 4, 6),
    overworld_frame(gObjectEventPic_SinnohRowan, 2, 4, 7),
    overworld_frame(gObjectEventPic_SinnohRowan, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SinnohRowan = {TAG_NONE, OBJ_EVENT_PAL_TAG_SINNOH_ROWAN, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_SinnohRowan, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_SinnohPaul[] = {
    overworld_frame(gObjectEventPic_SinnohPaul, 2, 4, 0),
    overworld_frame(gObjectEventPic_SinnohPaul, 2, 4, 1),
    overworld_frame(gObjectEventPic_SinnohPaul, 2, 4, 2),
    overworld_frame(gObjectEventPic_SinnohPaul, 2, 4, 3),
    overworld_frame(gObjectEventPic_SinnohPaul, 2, 4, 4),
    overworld_frame(gObjectEventPic_SinnohPaul, 2, 4, 5),
    overworld_frame(gObjectEventPic_SinnohPaul, 2, 4, 6),
    overworld_frame(gObjectEventPic_SinnohPaul, 2, 4, 7),
    overworld_frame(gObjectEventPic_SinnohPaul, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SinnohPaul = {TAG_NONE, OBJ_EVENT_PAL_TAG_SINNOH_PAUL, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_SinnohPaul, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_SinnohLooker[] = {
    overworld_frame(gObjectEventPic_SinnohLooker, 2, 4, 0),
    overworld_frame(gObjectEventPic_SinnohLooker, 2, 4, 1),
    overworld_frame(gObjectEventPic_SinnohLooker, 2, 4, 2),
    overworld_frame(gObjectEventPic_SinnohLooker, 2, 4, 3),
    overworld_frame(gObjectEventPic_SinnohLooker, 2, 4, 4),
    overworld_frame(gObjectEventPic_SinnohLooker, 2, 4, 5),
    overworld_frame(gObjectEventPic_SinnohLooker, 2, 4, 6),
    overworld_frame(gObjectEventPic_SinnohLooker, 2, 4, 7),
    overworld_frame(gObjectEventPic_SinnohLooker, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SinnohLooker = {TAG_NONE, OBJ_EVENT_PAL_TAG_SINNOH_LOOKER, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_SinnohLooker, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_SinnohCharon[] = {
    overworld_frame(gObjectEventPic_SinnohCharon, 2, 4, 0),
    overworld_frame(gObjectEventPic_SinnohCharon, 2, 4, 1),
    overworld_frame(gObjectEventPic_SinnohCharon, 2, 4, 2),
    overworld_frame(gObjectEventPic_SinnohCharon, 2, 4, 3),
    overworld_frame(gObjectEventPic_SinnohCharon, 2, 4, 4),
    overworld_frame(gObjectEventPic_SinnohCharon, 2, 4, 5),
    overworld_frame(gObjectEventPic_SinnohCharon, 2, 4, 6),
    overworld_frame(gObjectEventPic_SinnohCharon, 2, 4, 7),
    overworld_frame(gObjectEventPic_SinnohCharon, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SinnohCharon = {TAG_NONE, OBJ_EVENT_PAL_TAG_SINNOH_CHARON, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_SinnohCharon, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_SinnohZoey[] = {
    overworld_frame(gObjectEventPic_SinnohZoey, 2, 4, 0),
    overworld_frame(gObjectEventPic_SinnohZoey, 2, 4, 1),
    overworld_frame(gObjectEventPic_SinnohZoey, 2, 4, 2),
    overworld_frame(gObjectEventPic_SinnohZoey, 2, 4, 3),
    overworld_frame(gObjectEventPic_SinnohZoey, 2, 4, 4),
    overworld_frame(gObjectEventPic_SinnohZoey, 2, 4, 5),
    overworld_frame(gObjectEventPic_SinnohZoey, 2, 4, 6),
    overworld_frame(gObjectEventPic_SinnohZoey, 2, 4, 7),
    overworld_frame(gObjectEventPic_SinnohZoey, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SinnohZoey = {TAG_NONE, OBJ_EVENT_PAL_TAG_SINNOH_ZOEY, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_SinnohZoey, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_SinnohReggie[] = {
    overworld_frame(gObjectEventPic_SinnohReggie, 2, 4, 0),
    overworld_frame(gObjectEventPic_SinnohReggie, 2, 4, 1),
    overworld_frame(gObjectEventPic_SinnohReggie, 2, 4, 2),
    overworld_frame(gObjectEventPic_SinnohReggie, 2, 4, 3),
    overworld_frame(gObjectEventPic_SinnohReggie, 2, 4, 4),
    overworld_frame(gObjectEventPic_SinnohReggie, 2, 4, 5),
    overworld_frame(gObjectEventPic_SinnohReggie, 2, 4, 6),
    overworld_frame(gObjectEventPic_SinnohReggie, 2, 4, 7),
    overworld_frame(gObjectEventPic_SinnohReggie, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SinnohReggie = {TAG_NONE, OBJ_EVENT_PAL_TAG_SINNOH_REGGIE, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_SinnohReggie, gDummySpriteAffineAnimTable};

// KENJI, SHIN, HOLLIS, PERCY and ANAMARIA (tools/hoenn/draw_last_recolors.py). SHIN shares KENJI's
// palette: their home, CELADON MANSION 2F, has no room for a tenth.
static const struct SpriteFrameImage sPicTable_Kenji[] = {
    overworld_frame(gObjectEventPic_Kenji, 2, 4, 0),
    overworld_frame(gObjectEventPic_Kenji, 2, 4, 1),
    overworld_frame(gObjectEventPic_Kenji, 2, 4, 2),
    overworld_frame(gObjectEventPic_Kenji, 2, 4, 3),
    overworld_frame(gObjectEventPic_Kenji, 2, 4, 4),
    overworld_frame(gObjectEventPic_Kenji, 2, 4, 5),
    overworld_frame(gObjectEventPic_Kenji, 2, 4, 6),
    overworld_frame(gObjectEventPic_Kenji, 2, 4, 7),
    overworld_frame(gObjectEventPic_Kenji, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Kenji = {TAG_NONE, OBJ_EVENT_PAL_TAG_KENJI, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_Kenji, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_Shin[] = {
    overworld_frame(gObjectEventPic_Shin, 2, 4, 0),
    overworld_frame(gObjectEventPic_Shin, 2, 4, 1),
    overworld_frame(gObjectEventPic_Shin, 2, 4, 2),
    overworld_frame(gObjectEventPic_Shin, 2, 4, 3),
    overworld_frame(gObjectEventPic_Shin, 2, 4, 4),
    overworld_frame(gObjectEventPic_Shin, 2, 4, 5),
    overworld_frame(gObjectEventPic_Shin, 2, 4, 6),
    overworld_frame(gObjectEventPic_Shin, 2, 4, 7),
    overworld_frame(gObjectEventPic_Shin, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Shin = {TAG_NONE, OBJ_EVENT_PAL_TAG_KENJI, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_Shin, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_Hollis[] = {
    overworld_frame(gObjectEventPic_Hollis, 2, 4, 0),
    overworld_frame(gObjectEventPic_Hollis, 2, 4, 1),
    overworld_frame(gObjectEventPic_Hollis, 2, 4, 2),
    overworld_frame(gObjectEventPic_Hollis, 2, 4, 3),
    overworld_frame(gObjectEventPic_Hollis, 2, 4, 4),
    overworld_frame(gObjectEventPic_Hollis, 2, 4, 5),
    overworld_frame(gObjectEventPic_Hollis, 2, 4, 6),
    overworld_frame(gObjectEventPic_Hollis, 2, 4, 7),
    overworld_frame(gObjectEventPic_Hollis, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Hollis = {TAG_NONE, OBJ_EVENT_PAL_TAG_HOLLIS, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_Hollis, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_Percy[] = {
    overworld_frame(gObjectEventPic_Percy, 2, 4, 0),
    overworld_frame(gObjectEventPic_Percy, 2, 4, 1),
    overworld_frame(gObjectEventPic_Percy, 2, 4, 2),
    overworld_frame(gObjectEventPic_Percy, 2, 4, 3),
    overworld_frame(gObjectEventPic_Percy, 2, 4, 4),
    overworld_frame(gObjectEventPic_Percy, 2, 4, 5),
    overworld_frame(gObjectEventPic_Percy, 2, 4, 6),
    overworld_frame(gObjectEventPic_Percy, 2, 4, 7),
    overworld_frame(gObjectEventPic_Percy, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Percy = {TAG_NONE, OBJ_EVENT_PAL_TAG_PERCY, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_Percy, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_Anamaria[] = {
    overworld_frame(gObjectEventPic_Anamaria, 2, 4, 0),
    overworld_frame(gObjectEventPic_Anamaria, 2, 4, 1),
    overworld_frame(gObjectEventPic_Anamaria, 2, 4, 2),
    overworld_frame(gObjectEventPic_Anamaria, 2, 4, 3),
    overworld_frame(gObjectEventPic_Anamaria, 2, 4, 4),
    overworld_frame(gObjectEventPic_Anamaria, 2, 4, 5),
    overworld_frame(gObjectEventPic_Anamaria, 2, 4, 6),
    overworld_frame(gObjectEventPic_Anamaria, 2, 4, 7),
    overworld_frame(gObjectEventPic_Anamaria, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Anamaria = {TAG_NONE, OBJ_EVENT_PAL_TAG_ANAMARIA, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_Anamaria, gDummySpriteAffineAnimTable};

// The forest of the past: KURT's grandfather is KURT's own sprite in the red
// clothes of the first NPC palette, so the family likeness shows before anyone
// says it. The light is one frame; the engine walks it around.
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_PastCarpenter = {TAG_NONE, OBJ_EVENT_PAL_TAG_NPC_1_HNS, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 2, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_Kurt_hns, gDummySpriteAffineAnimTable};

static const struct SpriteFrameImage sPicTable_PastLight[] = {
    overworld_frame(gObjectEventPic_PastLight, 2, 2, 0),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_PastLight = {TAG_NONE, OBJ_EVENT_PAL_TAG_PAST_LIGHT, OBJ_EVENT_PAL_TAG_NONE, 128, 16, 16, 5, SHADOW_SIZE_NONE, TRUE, FALSE, TRACKS_NONE, &gObjectEventBaseOam_16x16, sOamTables_16x16, sAnimTable_Inanimate, sPicTable_PastLight, gDummySpriteAffineAnimTable};
// H69, the stolen ORBS (tools/hoenn/draw_orbs_art.py): the two die-hards, the drill, the
// ORBS on their stands and the buoy over the sunken shrine (it bobs between two frames).
static const struct SpriteFrameImage sPicTable_Blaze[] = {
    overworld_ascending_frames(gObjectEventPic_Blaze, 2, 4),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Blaze = {TAG_NONE, OBJ_EVENT_PAL_TAG_BLAZE, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_Blaze, gDummySpriteAffineAnimTable};
static const struct SpriteFrameImage sPicTable_Riptide[] = {
    overworld_ascending_frames(gObjectEventPic_Riptide, 2, 4),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Riptide = {TAG_NONE, OBJ_EVENT_PAL_TAG_RIPTIDE, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_M, FALSE, FALSE, TRACKS_FOOT, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_Riptide, gDummySpriteAffineAnimTable};
static const union AnimCmd sAnim_DiveBuoy[] = {
    ANIMCMD_FRAME(0, 32),
    ANIMCMD_FRAME(1, 32),
    ANIMCMD_JUMP(0),
};
static const union AnimCmd *const sAnimTable_DiveBuoy[] = {
    [ANIM_STD_FACE_SOUTH] = sAnim_DiveBuoy,
};
static const struct SpriteFrameImage sPicTable_MagmaDrill[] = {
    overworld_ascending_frames(gObjectEventPic_MagmaDrill, 8, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_MagmaDrill = {TAG_NONE, OBJ_EVENT_PAL_TAG_MAGMA_DRILL, OBJ_EVENT_PAL_TAG_NONE, 2048, 64, 64, 5, SHADOW_SIZE_NONE, TRUE, FALSE, TRACKS_NONE, &gObjectEventBaseOam_64x64, sOamTables_64x64, sAnimTable_Inanimate, sPicTable_MagmaDrill, gDummySpriteAffineAnimTable};
static const struct SpriteFrameImage sPicTable_StandRedOrb[] = {
    overworld_ascending_frames(gObjectEventPic_StandRedOrb, 2, 2),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_StandRedOrb = {TAG_NONE, OBJ_EVENT_PAL_TAG_STAND_RED_ORB, OBJ_EVENT_PAL_TAG_NONE, 128, 16, 16, 5, SHADOW_SIZE_NONE, TRUE, FALSE, TRACKS_NONE, &gObjectEventBaseOam_16x16, sOamTables_16x16, sAnimTable_Inanimate, sPicTable_StandRedOrb, gDummySpriteAffineAnimTable};
static const struct SpriteFrameImage sPicTable_StandBlueOrb[] = {
    overworld_ascending_frames(gObjectEventPic_StandBlueOrb, 2, 2),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_StandBlueOrb = {TAG_NONE, OBJ_EVENT_PAL_TAG_STAND_BLUE_ORB, OBJ_EVENT_PAL_TAG_NONE, 128, 16, 16, 5, SHADOW_SIZE_NONE, TRUE, FALSE, TRACKS_NONE, &gObjectEventBaseOam_16x16, sOamTables_16x16, sAnimTable_Inanimate, sPicTable_StandBlueOrb, gDummySpriteAffineAnimTable};
static const struct SpriteFrameImage sPicTable_DiveBuoy[] = {
    overworld_ascending_frames(gObjectEventPic_DiveBuoy, 2, 2),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_DiveBuoy = {TAG_NONE, OBJ_EVENT_PAL_TAG_DIVE_BUOY, OBJ_EVENT_PAL_TAG_NONE, 128, 16, 16, 5, SHADOW_SIZE_NONE, TRUE, FALSE, TRACKS_NONE, &gObjectEventBaseOam_16x16, sOamTables_16x16, sAnimTable_DiveBuoy, sPicTable_DiveBuoy, gDummySpriteAffineAnimTable};
// The crown in the sea temple. Scripts pick its frame by turning it: down is closed,
// up is opening, left is open, right is open and empty.
static const union AnimCmd sAnim_SeaCrownClosed[] = {ANIMCMD_FRAME(0, 32), ANIMCMD_JUMP(0)};
static const union AnimCmd sAnim_SeaCrownOpening[] = {ANIMCMD_FRAME(1, 32), ANIMCMD_JUMP(0)};
static const union AnimCmd sAnim_SeaCrownOpen[] = {ANIMCMD_FRAME(2, 32), ANIMCMD_JUMP(0)};
static const union AnimCmd sAnim_SeaCrownEmpty[] = {ANIMCMD_FRAME(3, 32), ANIMCMD_JUMP(0)};
static const union AnimCmd *const sAnimTable_SeaCrown[] = {
    [ANIM_STD_FACE_SOUTH] = sAnim_SeaCrownClosed,
    [ANIM_STD_FACE_NORTH] = sAnim_SeaCrownOpening,
    [ANIM_STD_FACE_WEST] = sAnim_SeaCrownOpen,
    [ANIM_STD_FACE_EAST] = sAnim_SeaCrownEmpty,
};
static const struct SpriteFrameImage sPicTable_SeaCrown[] = {
    overworld_ascending_frames(gObjectEventPic_SeaCrown, 4, 4),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SeaCrown = {TAG_NONE, OBJ_EVENT_PAL_TAG_SEA_CROWN, OBJ_EVENT_PAL_TAG_NONE, 512, 32, 32, 5, SHADOW_SIZE_NONE, FALSE, FALSE, TRACKS_NONE, &gObjectEventBaseOam_32x32, sOamTables_32x32, sAnimTable_SeaCrown, sPicTable_SeaCrown, gDummySpriteAffineAnimTable};
static const struct SpriteFrameImage sPicTable_TempleLight[] = {
    overworld_ascending_frames(gObjectEventPic_TempleLight, 4, 4),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_TempleLight = {TAG_NONE, OBJ_EVENT_PAL_TAG_TEMPLE_LIGHT, OBJ_EVENT_PAL_TAG_NONE, 512, 32, 32, 5, SHADOW_SIZE_NONE, TRUE, FALSE, TRACKS_NONE, &gObjectEventBaseOam_32x32, sOamTables_32x32, sAnimTable_DiveBuoy, sPicTable_TempleLight, gDummySpriteAffineAnimTable};
