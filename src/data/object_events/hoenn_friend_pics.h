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
// Hoenn & Seek 2.3 H50: BLAISE, FLANNERY's grandfather: EXPERT M in red robes with a gray
// beard (tools/hoenn/draw_blaise_sprites.py), nine 16x32 frames stacked in one column.
const u32 gObjectEventPic_Blaise[] = INCBIN_U32("graphics/hoenn/blaise/overworld.4bpp");
const u16 gObjectEventPal_Blaise[] = INCBIN_U16("graphics/hoenn/blaise/overworld.gbapal");
