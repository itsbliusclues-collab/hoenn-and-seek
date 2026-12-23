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
