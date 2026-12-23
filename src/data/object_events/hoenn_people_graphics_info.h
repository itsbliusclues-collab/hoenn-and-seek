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
