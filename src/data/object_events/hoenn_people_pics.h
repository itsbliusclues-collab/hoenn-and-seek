// Hoenn & Seek 2.2: overworld sprites of RYAN (the streamer in the Frontier lobbies)
// and DAN (the history broadcaster at the Pewter Museum), drawn by
// tools/hoenn/draw_ryan_dan_sprites.py. 9 frames of 16x32 each, own palette each.
const u32 gObjectEventPic_Ryan[] = INCBIN_U32("graphics/hoenn/people/ryan_overworld.4bpp");
const u32 gObjectEventPic_Dan[] = INCBIN_U32("graphics/hoenn/people/dan_overworld.4bpp");
const u16 gObjectEventPal_Ryan[] = INCBIN_U16("graphics/hoenn/people/ryan_overworld.gbapal");
const u16 gObjectEventPal_Dan[] = INCBIN_U16("graphics/hoenn/people/dan_overworld.gbapal");
// Hoenn & Seek 2.3 K12: GORDON and NELL, HnS's GENTLEMAN and LASS recolored by
// tools/hoenn/draw_gordon_nell.py. 9 frames of 16x32 each, own palette each.
const u32 gObjectEventPic_Gordon[] = INCBIN_U32("graphics/hoenn/people/gordon_overworld.4bpp");
const u16 gObjectEventPal_Gordon[] = INCBIN_U16("graphics/hoenn/people/gordon_overworld.gbapal");
const u32 gObjectEventPic_Nell[] = INCBIN_U32("graphics/hoenn/people/nell_overworld.4bpp");
const u16 gObjectEventPal_Nell[] = INCBIN_U16("graphics/hoenn/people/nell_overworld.gbapal");
// Hoenn & Seek 2.3: FARREN, the WEATHER INSTITUTE's CASTFORM scientist (H57), recoloured by
// tools/hoenn/draw_farren_sprites.py. 9 frames of 16x32, own palette.
const u32 gObjectEventPic_Farren[] = INCBIN_U32("graphics/hoenn/people/farren_overworld.4bpp");
const u16 gObjectEventPal_Farren[] = INCBIN_U16("graphics/hoenn/people/farren_overworld.gbapal");
// Hoenn & Seek 2.3: our own characters, from the Gen 4-5 trainer pack by Mashirosakura and Young-Dante.
// 9 frames of 16x32 each, written by tools/hoenn/import_trainer_pack.py. ELLE, TESSA and
// MIKA use the palette of the partner they stand beside (DREW, REID, KOJI).
const u32 gObjectEventPic_Hiroshi[] = INCBIN_U32("graphics/hoenn/people/hiroshi_overworld.4bpp");
const u16 gObjectEventPal_Hiroshi[] = INCBIN_U16("graphics/hoenn/people/hiroshi_overworld.gbapal");
const u32 gObjectEventPic_Gus[] = INCBIN_U32("graphics/hoenn/people/gus_overworld.4bpp");
const u16 gObjectEventPal_Gus[] = INCBIN_U16("graphics/hoenn/people/gus_overworld.gbapal");
const u32 gObjectEventPic_Vance[] = INCBIN_U32("graphics/hoenn/people/vance_overworld.4bpp");
const u16 gObjectEventPal_Vance[] = INCBIN_U16("graphics/hoenn/people/vance_overworld.gbapal");
const u32 gObjectEventPic_Hamish[] = INCBIN_U32("graphics/hoenn/people/hamish_overworld.4bpp");
const u16 gObjectEventPal_Hamish[] = INCBIN_U16("graphics/hoenn/people/hamish_overworld.gbapal");
const u32 gObjectEventPic_Drew[] = INCBIN_U32("graphics/hoenn/people/drew_overworld.4bpp");
const u16 gObjectEventPal_Drew[] = INCBIN_U16("graphics/hoenn/people/drew_overworld.gbapal");
const u32 gObjectEventPic_Elle[] = INCBIN_U32("graphics/hoenn/people/elle_overworld.4bpp");
const u32 gObjectEventPic_Reid[] = INCBIN_U32("graphics/hoenn/people/reid_overworld.4bpp");
const u16 gObjectEventPal_Reid[] = INCBIN_U16("graphics/hoenn/people/reid_overworld.gbapal");
const u32 gObjectEventPic_Tessa[] = INCBIN_U32("graphics/hoenn/people/tessa_overworld.4bpp");
const u32 gObjectEventPic_Koji[] = INCBIN_U32("graphics/hoenn/people/koji_overworld.4bpp");
const u16 gObjectEventPal_Koji[] = INCBIN_U16("graphics/hoenn/people/koji_overworld.gbapal");
const u32 gObjectEventPic_Mika[] = INCBIN_U32("graphics/hoenn/people/mika_overworld.4bpp");
const u32 gObjectEventPic_MiaPia[] = INCBIN_U32("graphics/hoenn/people/mia_pia_overworld.4bpp");
const u16 gObjectEventPal_MiaPia[] = INCBIN_U16("graphics/hoenn/people/mia_pia_overworld.gbapal");
const u32 gObjectEventPic_MuseumPainter[] = INCBIN_U32("graphics/hoenn/people/painter_overworld.4bpp");
const u16 gObjectEventPal_MuseumPainter[] = INCBIN_U16("graphics/hoenn/people/painter_overworld.gbapal");
// Hoenn & Seek: the SINNOH visitors, from Platinum's sheets; PAUL by EPaulM (tools/hoenn/install_sinnoh_walkers.py)
const u32 gObjectEventPic_SinnohRoark[] = INCBIN_U32("graphics/hoenn/sinnoh/roark_overworld.4bpp");
const u16 gObjectEventPal_SinnohRoark[] = INCBIN_U16("graphics/hoenn/sinnoh/roark_overworld.gbapal");
const u32 gObjectEventPic_SinnohGardenia[] = INCBIN_U32("graphics/hoenn/sinnoh/gardenia_overworld.4bpp");
const u16 gObjectEventPal_SinnohGardenia[] = INCBIN_U16("graphics/hoenn/sinnoh/gardenia_overworld.gbapal");
const u32 gObjectEventPic_SinnohMaylene[] = INCBIN_U32("graphics/hoenn/sinnoh/maylene_overworld.4bpp");
const u16 gObjectEventPal_SinnohMaylene[] = INCBIN_U16("graphics/hoenn/sinnoh/maylene_overworld.gbapal");
const u32 gObjectEventPic_SinnohCrasherWake[] = INCBIN_U32("graphics/hoenn/sinnoh/crasher_wake_overworld.4bpp");
const u16 gObjectEventPal_SinnohCrasherWake[] = INCBIN_U16("graphics/hoenn/sinnoh/crasher_wake_overworld.gbapal");
const u32 gObjectEventPic_SinnohFantina[] = INCBIN_U32("graphics/hoenn/sinnoh/fantina_overworld.4bpp");
const u16 gObjectEventPal_SinnohFantina[] = INCBIN_U16("graphics/hoenn/sinnoh/fantina_overworld.gbapal");
const u32 gObjectEventPic_SinnohByron[] = INCBIN_U32("graphics/hoenn/sinnoh/byron_overworld.4bpp");
const u16 gObjectEventPal_SinnohByron[] = INCBIN_U16("graphics/hoenn/sinnoh/byron_overworld.gbapal");
const u32 gObjectEventPic_SinnohCandice[] = INCBIN_U32("graphics/hoenn/sinnoh/candice_overworld.4bpp");
const u16 gObjectEventPal_SinnohCandice[] = INCBIN_U16("graphics/hoenn/sinnoh/candice_overworld.gbapal");
const u32 gObjectEventPic_SinnohVolkner[] = INCBIN_U32("graphics/hoenn/sinnoh/volkner_overworld.4bpp");
const u16 gObjectEventPal_SinnohVolkner[] = INCBIN_U16("graphics/hoenn/sinnoh/volkner_overworld.gbapal");
const u32 gObjectEventPic_SinnohAaron[] = INCBIN_U32("graphics/hoenn/sinnoh/aaron_overworld.4bpp");
const u16 gObjectEventPal_SinnohAaron[] = INCBIN_U16("graphics/hoenn/sinnoh/aaron_overworld.gbapal");
const u32 gObjectEventPic_SinnohBertha[] = INCBIN_U32("graphics/hoenn/sinnoh/bertha_overworld.4bpp");
const u16 gObjectEventPal_SinnohBertha[] = INCBIN_U16("graphics/hoenn/sinnoh/bertha_overworld.gbapal");
const u32 gObjectEventPic_SinnohFlint[] = INCBIN_U32("graphics/hoenn/sinnoh/flint_overworld.4bpp");
const u16 gObjectEventPal_SinnohFlint[] = INCBIN_U16("graphics/hoenn/sinnoh/flint_overworld.gbapal");
const u32 gObjectEventPic_SinnohLucian[] = INCBIN_U32("graphics/hoenn/sinnoh/lucian_overworld.4bpp");
const u16 gObjectEventPal_SinnohLucian[] = INCBIN_U16("graphics/hoenn/sinnoh/lucian_overworld.gbapal");
const u32 gObjectEventPic_SinnohCynthia[] = INCBIN_U32("graphics/hoenn/sinnoh/cynthia_overworld.4bpp");
const u16 gObjectEventPal_SinnohCynthia[] = INCBIN_U16("graphics/hoenn/sinnoh/cynthia_overworld.gbapal");
const u32 gObjectEventPic_SinnohBarry[] = INCBIN_U32("graphics/hoenn/sinnoh/barry_overworld.4bpp");
const u16 gObjectEventPal_SinnohBarry[] = INCBIN_U16("graphics/hoenn/sinnoh/barry_overworld.gbapal");
const u32 gObjectEventPic_SinnohLucas[] = INCBIN_U32("graphics/hoenn/sinnoh/lucas_overworld.4bpp");
const u16 gObjectEventPal_SinnohLucas[] = INCBIN_U16("graphics/hoenn/sinnoh/lucas_overworld.gbapal");
const u32 gObjectEventPic_SinnohDawn[] = INCBIN_U32("graphics/hoenn/sinnoh/dawn_overworld.4bpp");
const u16 gObjectEventPal_SinnohDawn[] = INCBIN_U16("graphics/hoenn/sinnoh/dawn_overworld.gbapal");
const u32 gObjectEventPic_SinnohPalmer[] = INCBIN_U32("graphics/hoenn/sinnoh/palmer_overworld.4bpp");
const u16 gObjectEventPal_SinnohPalmer[] = INCBIN_U16("graphics/hoenn/sinnoh/palmer_overworld.gbapal");
const u32 gObjectEventPic_SinnohRiley[] = INCBIN_U32("graphics/hoenn/sinnoh/riley_overworld.4bpp");
const u16 gObjectEventPal_SinnohRiley[] = INCBIN_U16("graphics/hoenn/sinnoh/riley_overworld.gbapal");
const u32 gObjectEventPic_SinnohRowan[] = INCBIN_U32("graphics/hoenn/sinnoh/rowan_overworld.4bpp");
const u16 gObjectEventPal_SinnohRowan[] = INCBIN_U16("graphics/hoenn/sinnoh/rowan_overworld.gbapal");
const u32 gObjectEventPic_SinnohPaul[] = INCBIN_U32("graphics/hoenn/sinnoh/paul_overworld.4bpp");
const u16 gObjectEventPal_SinnohPaul[] = INCBIN_U16("graphics/hoenn/sinnoh/paul_overworld.gbapal");
const u32 gObjectEventPic_SinnohLooker[] = INCBIN_U32("graphics/hoenn/sinnoh/looker_overworld.4bpp");
const u16 gObjectEventPal_SinnohLooker[] = INCBIN_U16("graphics/hoenn/sinnoh/looker_overworld.gbapal");
const u32 gObjectEventPic_SinnohCharon[] = INCBIN_U32("graphics/hoenn/sinnoh/charon_overworld.4bpp");
const u16 gObjectEventPal_SinnohCharon[] = INCBIN_U16("graphics/hoenn/sinnoh/charon_overworld.gbapal");
const u32 gObjectEventPic_SinnohZoey[] = INCBIN_U32("graphics/hoenn/sinnoh/zoey_overworld.4bpp");
const u16 gObjectEventPal_SinnohZoey[] = INCBIN_U16("graphics/hoenn/sinnoh/zoey_overworld.gbapal");
const u32 gObjectEventPic_SinnohReggie[] = INCBIN_U32("graphics/hoenn/sinnoh/reggie_overworld.4bpp");
const u16 gObjectEventPal_SinnohReggie[] = INCBIN_U16("graphics/hoenn/sinnoh/reggie_overworld.gbapal");
// KENJI, SHIN, HOLLIS, PERCY and ANAMARIA (tools/hoenn/draw_last_recolors.py); SHIN's palette is KENJI's
const u32 gObjectEventPic_Kenji[] = INCBIN_U32("graphics/hoenn/people/kenji_overworld.4bpp");
const u16 gObjectEventPal_Kenji[] = INCBIN_U16("graphics/hoenn/people/kenji_overworld.gbapal");
const u32 gObjectEventPic_Shin[] = INCBIN_U32("graphics/hoenn/people/shin_overworld.4bpp");
const u32 gObjectEventPic_Hollis[] = INCBIN_U32("graphics/hoenn/people/hollis_overworld.4bpp");
const u16 gObjectEventPal_Hollis[] = INCBIN_U16("graphics/hoenn/people/hollis_overworld.gbapal");
const u32 gObjectEventPic_Percy[] = INCBIN_U32("graphics/hoenn/people/percy_overworld.4bpp");
const u16 gObjectEventPal_Percy[] = INCBIN_U16("graphics/hoenn/people/percy_overworld.gbapal");
const u32 gObjectEventPic_Anamaria[] = INCBIN_U32("graphics/hoenn/people/anamaria_overworld.4bpp");
const u16 gObjectEventPal_Anamaria[] = INCBIN_U16("graphics/hoenn/people/anamaria_overworld.gbapal");
// The light in the forest of the past (tools/hoenn/draw_past_light.py)
const u32 gObjectEventPic_PastLight[] = INCBIN_U32("graphics/hoenn/people/past_light.4bpp");
const u16 gObjectEventPal_PastLight[] = INCBIN_U16("graphics/hoenn/people/past_light.gbapal");
// H69's BLAZE, RIPTIDE, drill, ORBS on their stands and buoy (tools/hoenn/draw_orbs_art.py)
const u32 gObjectEventPic_Blaze[] = INCBIN_U32("graphics/hoenn/orbs/blaze_overworld.4bpp");
const u16 gObjectEventPal_Blaze[] = INCBIN_U16("graphics/hoenn/orbs/blaze_overworld.gbapal");
const u32 gObjectEventPic_Riptide[] = INCBIN_U32("graphics/hoenn/orbs/riptide_overworld.4bpp");
const u16 gObjectEventPal_Riptide[] = INCBIN_U16("graphics/hoenn/orbs/riptide_overworld.gbapal");
const u32 gObjectEventPic_MagmaDrill[] = INCBIN_U32("graphics/hoenn/orbs/drill.4bpp");
const u16 gObjectEventPal_MagmaDrill[] = INCBIN_U16("graphics/hoenn/orbs/drill.gbapal");
const u32 gObjectEventPic_StandRedOrb[] = INCBIN_U32("graphics/hoenn/orbs/orb_red.4bpp");
const u16 gObjectEventPal_StandRedOrb[] = INCBIN_U16("graphics/hoenn/orbs/orb_red.gbapal");
const u32 gObjectEventPic_StandBlueOrb[] = INCBIN_U32("graphics/hoenn/orbs/orb_blue.4bpp");
const u16 gObjectEventPal_StandBlueOrb[] = INCBIN_U16("graphics/hoenn/orbs/orb_blue.gbapal");
const u32 gObjectEventPic_DiveBuoy[] = INCBIN_U32("graphics/hoenn/orbs/buoy.4bpp");
const u16 gObjectEventPal_DiveBuoy[] = INCBIN_U16("graphics/hoenn/orbs/buoy.gbapal");
const u32 gObjectEventPic_SeaCrown[] = INCBIN_U32("graphics/hoenn/sea_temple/crown.4bpp");
const u16 gObjectEventPal_SeaCrown[] = INCBIN_U16("graphics/hoenn/sea_temple/crown.gbapal");
const u32 gObjectEventPic_TempleLight[] = INCBIN_U32("graphics/hoenn/sea_temple/light.4bpp");
const u16 gObjectEventPal_TempleLight[] = INCBIN_U16("graphics/hoenn/sea_temple/light.gbapal");
