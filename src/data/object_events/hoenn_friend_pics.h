// Hoenn & Seek 2.1-13: overworld sprites of the three friend trainers.
// The PNGs in graphics/hoenn/friends/ come from tools/hoenn/install_friend_sprites.py
// (10 frames of 16x32 stacked vertically, each with its own 16-colour palette).
// They are 2.1-01's placeholder repaints until Bryan's designs replace them.
const u32 gObjectEventPic_HypeBeastBridgette[] = INCBIN_U32("graphics/hoenn/friends/bridgette_overworld.4bpp");
const u32 gObjectEventPic_SkydiverAidan[] = INCBIN_U32("graphics/hoenn/friends/aidan_overworld.4bpp");
const u32 gObjectEventPic_AthleteBrock[] = INCBIN_U32("graphics/hoenn/friends/brock_overworld.4bpp");
const u16 gObjectEventPal_HypeBeastBridgette[] = INCBIN_U16("graphics/hoenn/friends/bridgette_overworld.gbapal");
const u16 gObjectEventPal_SkydiverAidan[] = INCBIN_U16("graphics/hoenn/friends/aidan_overworld.gbapal");
const u16 gObjectEventPal_AthleteBrock[] = INCBIN_U16("graphics/hoenn/friends/brock_overworld.gbapal");
// Hoenn & Seek 2.3 P11: OFFICER JENNY, by Teraneck (compiled from kalarie); 9 frames of 16x32
// written by tools/hoenn/install_jenny_sprites.py.
const u32 gObjectEventPic_OfficerJenny[] = INCBIN_U32("graphics/hoenn/jenny/jenny_overworld.4bpp");
const u16 gObjectEventPal_OfficerJenny[] = INCBIN_U16("graphics/hoenn/jenny/jenny_overworld.gbapal");
// Hoenn & Seek 2.3: the Squirtle Squad's leader, SQUIRTLE's own overworld sheet with
// sunglasses drawn on (tools/hoenn/draw_squad_leader.py): six 32x32 frames (down,
// down, up, up, side, side) stacked in one column, SQUIRTLE's normal palette.
const u32 gObjectEventPic_SquadLeader[] = INCBIN_U32("graphics/hoenn/squad/leader_overworld.4bpp");
const u16 gObjectEventPal_SquadLeader[] = INCBIN_U16("graphics/hoenn/squad/leader_overworld.gbapal");
// Hoenn & Seek 2.3 K11: ROBIN, by RichardPT and Remer; 9 frames of 16x32 written by
// tools/hoenn/install_robin_sprites.py.
const u32 gObjectEventPic_Robin[] = INCBIN_U32("graphics/hoenn/robin/robin_overworld.4bpp");
const u16 gObjectEventPal_Robin[] = INCBIN_U16("graphics/hoenn/robin/robin_overworld.gbapal");
// Hoenn & Seek 2.3: DAMIAN, CHARMANDER's old trainer, is HnS's COOLTRAINER M
// (gObjectEventPic_CooltrainerM_hns) in this palette: blue hair (colours 8-10; the
// darkest is also the navy trim of the clothes), everything else unchanged.
const u16 gObjectEventPal_Damian[] = INCBIN_U16("graphics/hoenn/damian/damian_overworld.gbapal");
// Hoenn & Seek: KESSLER, by OgJazz; 12 frames of 16x32 (the usual nine, then three facing
// right) written by tools/hoenn/install_kessler_sprites.py.
const u32 gObjectEventPic_Kessler[] = INCBIN_U32("graphics/hoenn/kessler/kessler_overworld.4bpp");
const u16 gObjectEventPal_Kessler[] = INCBIN_U16("graphics/hoenn/kessler/kessler_overworld.gbapal");
// Hoenn & Seek 2.3, H61: LESTER, the GENTLEMAN thirty years younger in his own colours
// (tools/hoenn/draw_lester.py); 9 frames of 16x32.
const u32 gObjectEventPic_Lester[] = INCBIN_U32("graphics/hoenn/people/lester_overworld.4bpp");
const u16 gObjectEventPal_Lester[] = INCBIN_U16("graphics/hoenn/people/lester_overworld.gbapal");
// Hoenn & Seek 2.3: DUKE, the CYCLING ROAD gang's leader, drawn by tools/hoenn/draw_duke.py
// over HnS's BIKER: the same 10 frames of 32x32, stacked in one column.
const u32 gObjectEventPic_Duke[] = INCBIN_U32("graphics/hoenn/duke/duke_overworld.4bpp");
const u16 gObjectEventPal_Duke[] = INCBIN_U16("graphics/hoenn/duke/duke_overworld.gbapal");
// Hoenn & Seek 2.3 H50: BLAISE, FLANNERY's grandfather: EXPERT M in red robes with a gray
// beard (tools/hoenn/draw_blaise_sprites.py), nine 16x32 frames stacked in one column.
const u32 gObjectEventPic_Blaise[] = INCBIN_U32("graphics/hoenn/blaise/overworld.4bpp");
const u16 gObjectEventPal_Blaise[] = INCBIN_U16("graphics/hoenn/blaise/overworld.gbapal");
