# Starter, species and small hidden events (2.0 parts 15a–21)

Read this before you touch the starters' scenes, the Squirtle Squad, or the smaller hidden events (Mudkip's pond, Ralts, Machamp, Scizor, Gengar, Slowking, Munchlax, Spinda, Slaking, Tropius, Feebas, Zangoose and Seviper).

| Event | Where and when | Script file |
|---|---|---|
| Chikorita, Cyndaquil, Totodile | ROUTE 46's meadow (morning, day), BURNED TOWER (night), LAKE OF RAGE (not at night) | `hoenn_starters.inc` |
| Bulbasaur, Charmander, Squirtle | ROUTE 25's garden (morning), ROUTE 24 (evening), ROUTE 6 | `hoenn_kanto_starters.inc` |
| Mudkip's pond, Ralts, Kiyo's Machamp, Scizor, Gengar, Slowking | ROUTE 102 mornings, MT. MORTAR, NATIONAL PARK, LAVENDER at night, SLOWPOKE WELL | `hoenn_species.inc` |
| Munchlax, Spinda, Slaking, Tropius, Feebas, the feud | ROUTE 113, PETALBURG WOODS, ROUTES 119 and 114 | `hoenn_hidden.inc` |

Birch's own Mudkip, Treecko and Torchic gifts are in `hoenn-world.md`.

## Johto starters (2.0 parts 15a, 15b, 17r)

`data/scripts/hoenn_starters.inc` (its header explains the design), flags in part 15a's section of `hoenn_events.h`.

**Each scene plays one of three versions by `VAR_STARTER_MON`** (0 Chikorita, 1 Cyndaquil, 2 Totodile), from the start of Johto (no gate, Bryan):

- **your own species:** a family to watch, nothing to catch. Watching it ticks the journal entry (`HoennStarterWatchedFixup`, `src/hoenn_species.c`).
- **your rival's species** (Cyndaquil if you chose Chikorita, Totodile if Cyndaquil, Chikorita if Totodile): a wild one at the area's level (`HoennSeek_EventScript_StarterSetWild`: Chikorita 6, Cyndaquil 17, Totodile 18). Knocked out = back next visit, ran = stays.
- **the unclaimed one:** an **escapee from ELM's lab** (tag on its leg) that joins you at Lv 5 with an egg move: Chikorita AROMATHERAPY, Cyndaquil EXTRASENSORY, Totodile DRAGON DANCE. Elm calls about it, and again once it's with you (`phone-and-vs-seeker.md`). Its journal entry has a progress step on `FLAG_HOENN_CALL_ELM` + `VAR_STARTER_MON`, so the call makes it heard.

Elm's table no longer gives the other two starters, and Route 26/27's wild and overworld starters are gone. Each scene's hide flags are decided on every arrival.

- **Chikorita:** `Route46_Meadow_hoenn` (24 rows), behind Route 46's old fake cave door (25,33). The dark green "bush" at (20,33) is the CUT tree that opens the way: intended. The aroma triggers are at x 17, rows 30–33.
- **Cyndaquil:** Burned Tower B1F at night; one OnTransition `call` in HnS's script arms trigger tiles in the pit (`VAR_TEMP_4`) for the first sighting.
- **Totodile:** Lake of Rage's south cove. If you chose Totodile, the cove family is there to watch. Otherwise the fisherman ANDRE (25,38) runs `HoennSeek_EventScript_LakeAndre`: his trainer script until he's beaten, then by day his bait thief bites a GOOD or SUPER ROD (`checkitem`, no fishing engine). The Totodile you meet hops onto the shore (28,38), because an object in water can't be talked to from land.
- **Hints:** `npc_hints.json` lines `STORY_SILVER_*`, `STORY_MOM_*`, `STORY_AIDE_*`.
- **Test:** `tools/hoenn/emu/playtest23/elm_escapee_call_run.py`.

### Your partner meets its family (2.3, Dec 9 notes section 2)

`data/scripts/hoenn_starter_family.inc` and `src/hoenn_starter_family.c`; Aidan approved the text on Dec 23.

- **Who counts:** the Pokémon walking behind you, if it's any stage of your `VAR_STARTER_MON` line (`HoennFollowerKin`). It doesn't have to be the one ELM gave you. With the FOLLOWER option off nobody walks, so there's no meeting.
- **When:** right after the first sighting, or on any later visit by the same trigger tiles, or by talking to one of the family. The triggers stay armed until `FLAG_HOENN_STARTER_FAMILY_MET`. BURNED TOWER's family stays put instead of walking off if your partner is out.
- **The gift** (MIRACLE SEED, CHARCOAL or MYSTIC WATER) has its own flag, so with a full BAG the parent keeps it until you talk to it again (at the LAKE OF RAGE, to the TOTODILE on the shore).
- **Moving:** `HoennFamilyWalkUp` and `HoennFamilyWalkHome` find a way round objects and stop the parent at your partner's corner. FERALIGATR stays in the water.
- **Findable by:** MOM and ELM's aide (`STORY_MOM_OWN_KIND`, `STORY_AIDE_OWN_KIND`). No journal entry of its own: it's part of the family's.
- **Test:** `tools/hoenn/emu/playtest23/starter_family_mew_run.py` (also MEW's).

## Kanto starters A: Bulbasaur and Charmander (2.0 part 16)

Scripts and the design in `data/scripts/hoenn_kanto_starters.inc`, flags/var in part 16's section of `hoenn_events.h`. No gate; Lv 5.

- **Bulbasaur:** `Route25_Garden_hoenn` (composed map, `gMapGroup_SpecialArea2_Hns`), mornings. Its way in is a gap at the top of Route 25's cape overlook (98–99, 9): coord triggers (`VAR_TEMP_5` 0) `warpsilent` with the player's x (garden x = Route 25 x − 88), and the garden's bottom row (10–11, 15) warps back. The first morning's ceremony (`VAR_TEMP_1` triggers on row 13) swaps three Bulbasaur objects for Ivysaur (`removeobject` + `addobject`); the runt joins after three mornings of gifts.
- **The runt (Dec 11, Aidan):** the Bulbasaur that joins is the runt: it sits in the ring under the Venusaur before the ceremony (`setobjectxyperm` (10,9)), glows and fizzles, then walks to (16,11). `VAR_HOENN_RUNT_STATE` (D vars + 0x0F: 1 BERRY, 2 PROTEIN, 3 MIRACLE SEED, 4 trusts you) and `FLAG_HOENN_DAILY_RUNT_GIFT` (lane B daily + 0x13), both taken from the top of their blocks; one gift a morning, `removeitem` on YES; after the seed the Venusaur nods and it joins at Lv 5 with the seed and `HoennMaxFriendshipOfGift` (no Everstone). A save from before (scene seen, var 0) starts at 1 on the next visit. The Venusaur greets a Bulbasaur/Ivysaur/Venusaur lead.
  - **The ring's trees are whole HnS trees** (`composed_maps.json`): a lone tree is tip `00e/00f` over grass, crown `01a/01b`, trunk `022/023`; a forest stacks every two rows like Route 1 (crowns `01c/01d`, `014/015` = trunk above + tip below, ends `01e/012` and `01f/013`, last row `024/025`), and the border is Route 1's `01c,01d,014,015`.
- **Charmander:** Route 24 (24,5), evenings only since 17r (`gettimeofday` == `HOENN_TIME_EVENING`, HnS's 6–7 PM); one OnTransition `call` shows it and sets rain. YES warps you to the Cerulean Pokémon Center (7,4) with `VAR_HOENN_CHARMANDER_STATE` 1, and the Center's frame table (one hook line) plays what follows.
  - **`special HoennMaxFriendshipOfGift`** right after `givemon` maxes the friendship of the Pokémon it just gave (party or PC).
- **DAMIAN**, its old trainer, is Emerald's unused `TRAINER_LEROY` renamed in `trainer_parties.party`; `src/hoenn_scaling.c` (`GYM_ROLE_PROGRESS`) sets his ace to your progress level cap (`HoennGetPostJohtoLevelCap(56, FALSE)`, 85 after Wallace), gaps kept. He stands outside the Cerulean Gym (37,32) while he has claimed it (one OnTransition `call` in Cerulean).
  - **Since Dec 11 (Aidan) Charmander is only yours once you beat him:** after the nurse heals it he walks into the Center (`LOCALID_HOENN_CHARMANDER_TRAINER_PC`, hidden by `FLAG_TEMP_1`, which the Center's OnTransition sets; `addobject` after `clearflag`), claims it and leaves; lose and you white out, he stays. `VAR_HOENN_CHARMANDER_STATE`: 0 not met, 1 rushing it to the Center, 2 claimed (DAMIAN out), 3 beaten with no room (the Center's frame table hands it over on your next visit), 4 joined.
  - **His look (Dec 22, Aidan):** COOLTRAINER M with blue hair, by palette alone: `graphics/hoenn/damian/damian_front_pic.pal` (`TRAINER_PIC_FRONT_DAMIAN`, hair = colours 9–11) and `damian_overworld.pal` (`OBJ_EVENT_GFX_DAMIAN`, hair = 8–10; 10 is also the navy trim of his clothes) over the COOLTRAINER's own pics. To change the blue, edit those lines and rebuild. Regular COOLTRAINERS are unchanged.
  - **Emulator:** `tools/hoenn/emu/playtest23/charmander_damian_run.py` (losing = RUN in the battle menu, then YES to HnS's give-up prompt).
- **Hints:** Bill's grandpa and the Cerulean Pokémon Center gentleman; May's event call `HOENN_CALL_KANTO_STARTER`, with a text of its own for Squirtle.

## Kanto starters B: the Squirtle Squad (2.0 part 17, Dec 11)

*2.0 part 17, reworked Dec 11 2026 for Aidan*

The Squirtle Squad, in the same scripts file. `VAR_HOENN_SQUIRTLE_STATE` = `HOENN_SQUAD_*` (`hoenn_events.h`): 0 not met, 1 falling, 2 met, 3 sick, 4 medicine, 5 healed, 6 promised (healed one waiting: no room), 7 done; `FLAG_HOENN_SQUIRTLE_DONE` is checked first (pre-rework saves had 3 = joined; `SquadNormalizeState` moves them to 7). The healed SQUIRTLE is Lv 5 with MYSTIC WATER.

- **Route 6, mornings and days:** the squad south of the pond (one OnTransition `call` in HnS's script, plus an ON_LOAD and an ON_FRAME table). The leader is `OBJ_EVENT_GFX_SQUAD_LEADER` (555, palette 0x11A4; a SQUIRTLE in sunglasses, `tools/hoenn/draw_squad_leader.py`).
  - **The pit is a real tile at (39,26):** a pile of leaves (`METATILE_HOENN_SQUAD_LEAVES`) until the first fall, then an open hole (`…_HOLE`, `MB_MT_PYRE_HOLE` + Route 6 warp 6, so stepping on it drops you like Dunsparce's burrow), then the squad's garden: Route 6's own blue flowers (`METATILE_HOENN_SQUAD_FLOWERS`, Kanto_General's 0x004, walkable, so the hole's warp no longer fires) over the whole grass strip south of the pond, x 29–39 rows 25–26 (Aidan: the game's own flowers, the whole section; `FLAG_HOENN_DAILY_SQUAD_PLANTED` is unused). The 2 metatiles (leaves, hole) are appended to `gTileset_Vermilion_Hns` by `tools/hoenn/gen_hoenn_squad_tiles.py` (in `regen_all.sh` after the base spots; `include/constants/hoenn_squad_tiles.h`, slots in `data/hoenn/squad_tile_slots.json`; `--mock` renders Route 6's states). The first fall is the trigger at (39,26) (`VAR_TEMP_1` 1): the leaves give way, `setwarp` + `special DoFallWarp`.
  - **Bedtime (Aidan, Dec 11):** in the evening and at night, once the garden is theirs (PROMISED or DONE), `Route6Bedtime` shows the squad huddled in the flowers at (34,25), (33,26), (35,26) (and the waiting healed one at (36,25)); `HoennSeek_EventScript_SquadAsleep` makes the leader's and the first two squirtles' talk a snore and a sleeping line without turning them (the waiting one still wakes and joins). Before the garden they're in the hideout at those hours.
- **`Route6_Hideout_hoenn`:** a composed map (the dead end of Diglett's Cave's tunnel, `gMapGroup_SpecialArea2_Hns`). OnTransition places the squad by state; its frame script plays the first meeting (state 1) and the second fall (state 2 → 3: the leader blocks you, then shows you the sick one, `LOCALID_HOENN_HIDEOUT_SQUAD_3`). Its ladder warps to Route 6 warp 5.
- **The medicine:** VERMILION's Pokémon Center nurse (`HoennSeek_EventScript_SquadNurse`, map.json swap, then her usual heal) asks for BELLOSSOM petals (`FLAG_HOENN_SQUAD_NURSE_ASKED`); the House 2 lady (`…SquadPetalLady`, swap) gives them (`FLAG_HOENN_SQUAD_PETALS`); the nurse makes the medicine (state 4). Giving it in the hideout (YES) sets state 5 and warps to Route 6, whose ON_FRAME plays the homecoming: NURSE JOY, the lady and her BELLOSSOM (and OFFICER JENNY while `VAR_HOENN_JENNY_KANTO` is 1–3) wait on the path (`FLAG_HOENN_HIDE_SQUAD_TOWNSFOLK`/`_JENNY`), the squad promises to stop pranking, plants the seeds and the healed one joins (no room: state 6, and it waits by the bed until you talk to it). The townsfolk walk off and are removed.
- **Follower reactions:** `specialvar VAR_RESULT, HoennSquadFollowerKind` (`src/hoenn_specials.c`): NONE / SQUIRTLE / WARTORTLE / BLASTOISE / OURS (the squad's own: DONE, met on Route 6 at Lv 5, your OT); nickname in STR_VAR_1. `HoennSeek_EventScript_SquadReact` (squirtle in `VAR_0x8008`: 0 leader, 1 the watering one, 2 the prankster, 3 the shy one) gives each squirtle its own line per kind.
- Hint: VERMILION's officer is OFFICER JENNY's KANTO case object (`HoennSeek_EventScript_JennyVermilion` → `…VermilionOfficer` while she waits), with lines by state.

## Species events A (2.0 part 18)

Scripts and the design in `data/scripts/hoenn_species.inc`, code in `src/hoenn_species.c`, flags/var in part 18's section of `hoenn_events.h` (`HOENN_FLAGS_D_SPECIES`, daily flags 0x2302–0x2306, `VAR_HOENN_RALTS_MORNINGS`). Each scene is one OnTransition `call` (Route 102 had no map scripts, so it got an ON_TRANSITION entry) that shows the objects and arms `VAR_TEMP_*` trigger tiles.

- **Route 102 mornings:** Mudkip pond (row-8 triggers; `setweather WEATHER_RAIN` after the dive, skipped on the route's rain day) and the Gardevoir/Ralts (triggers on every open tile two steps from them, so you can't get closer without crossing one).
- Kiyo's object has `LOCALID_HOENN_KIYO`, the National Park's two overworld Scyther `LOCALID_HOENN_PARK_SCYTHER_1/2` (added to HnS's map.json). The Scizor scene reuses `StarterPanTo`/`StarterPanBack`.
- Calls come from `HoennSpeciesDueCall()`. Wally's needs `FLAG_HOENN_WALLY_PHONE`.
- **Testing:** the base save has no Running Shoes (`FLAG_SYS_B_DASH`, 2197). `tools/hoenn/emu/mon.py` sets a party Pokémon's friendship (it decrypts the BoxPokemon: `secure` at +32, XOR personality ^ otId, substruct order `sSubstructOffsets[type][personality % 24]`, friendship = substruct 0 byte 9, checksum at +28).

## Species events B (2.0 part 19)

Same files.

- **Gengar:** `VAR_HOENN_GENGAR_STATE` 0–4, nights only; `HoennSeek_EventScript_GengarArm` (stage in `VAR_0x8004`) arms `VAR_TEMP_4` for an ON_FRAME entry. Hooks: a `call` in Lavender's and Route 8's OnTransition, Lavender's ON_FRAME table entry, and map-script lines in `Route8_TunnelEntrance_hns` and `LavenderTown_RadioStation_hns` (both had none). Route 8's coord triggers (x 10 and 14, rows 19–23). The Radio Tower's Gengar object is `LOCALID_HOENN_GENGAR` (flag `FLAG_HOENN_HIDE_GENGAR`, set on every arrival).
- **Slowking:** its object script is `HoennSeek_EventScript_SlowkingSage` (falls back to HnS's until `FLAG_ITEM_SLOWPOKE_WELL_RAIN_DANCE`); riddle flags are `FLAG_HOENN_SLOWKING_RIDDLE_SUN + HOENN_<DAY>`, `VAR_HOENN_SLOWKING_LINES` counts lines, `FLAG_HOENN_SLOWKING_PROPHECY` is the Lugia chain's input. `dynmultichoice` returns `MULTI_B_PRESSED` on B.
- **Testing a riddle:** after `A` to talk, the menu appears on the 4th A (the riddle box scrolls); press DOWN only then.

## Hidden events A (2.0 part 20)

Scripts in `data/scripts/hoenn_hidden.inc`, code in `src/hoenn_hidden.c`, flags in part 20's section of `hoenn_events.h`.

- **Glass Flute** (`ITEM_GLASS_FLUTE`, key item after `ITEM_TIDAL_TICKET`): the glassblower (object script swap) trades 500 ash for it once the workshop state is 2 and you have the Soot Sack; otherwise Emerald's script runs. The Munchlax on Route 113 (14,14 since 21r, on open ash where the treetops don't hide it) wakes to it and joins (Lv 42, Leftovers); the gap behind it (14,16) is a trigger into `Route113_Grotto_hoenn` (composed map, `gMapGroup_SpecialArea2_Hns`).
- **Spinda:** Route 113 (66,4), mornings, once a week (`FLAG_HOENN_WEEKLY_SPINDA`), a ring of `VAR_TEMP_4` triggers.
- **Slaking:** Petalburg Woods (26,7) blocks the way into a new clearing (rows 2–5); battle only at hour 12, once a day, gone once caught.
- The grotto's exit triggers are (6–9,13). Calls come from `HoennHiddenDueCall()`.

## Hidden events B (2.0 part 21)

- **Tropius:** `Route119_Orchard_hoenn` (composed map), entered by walking into the tree trunk at Route 119 (26,21) (collision cleared), mornings, once a day until caught. The fruit tree (bg events) gives `specialvar HoennOrchardBerry` once a day, mornings only since 21r, after the first battle.
- **Feebas:** bg events on the pond at Route 119 (11–12, 67–68), evening/night, Old Rod (`checkitem`, no fishing engine), daily, a fixed Lv 19 (Bryan); Emerald's six random tiles are off: `CheckFeebas` (`src/wild_encounter.c`) returns FALSE in HnS (one-line hook).
- **Zangoose/Seviper:** Route 114's lake island, Sundays from 6 PM, weekly; `VAR_TEMP_4` triggers on every island tile.
- Labels say `Feud`, not `Rivals`: `hoenn_teams.inc` already uses `HoennSeek_Text_Rivals*` for Brendan & May.
- **Testing:** the debug save has no rods: `e.give_item` with `ITEM_OLD_ROD` (709), pocket 5.
