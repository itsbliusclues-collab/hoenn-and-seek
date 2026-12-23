# Recurring characters: SILVER, ETHAN/LYRA, the friends, ANAMARIA, DAN, RYAN

Read this before you touch a recurring character. The gym leaders are in `leaders-weekends.md`, OFFICER JENNY in `officer-jenny.md`, BRENDAN & MAY and the teams in `hoenn-world.md`, GREEN in `errands-trades-green.md`, CLAUDE in `pangea-systems.md`.

**Other people's words:** Brock wrote BRIDGETTE's lines; Bryan wrote AIDAN's and BROCK's, RYAN's rants and CLAUDE's message. Don't edit them unless their author asks.

## SILVER (2.1-08)

`src/hoenn_silver.c` (its header explains it), teams in `src/data/hoenn_silver.party` (trainerproc → `src/data/hoenn_silver.h`, in `AUTO_GEN_TARGETS` and `.gitignore`; **`.party` comments must be `/* */`**, a `#` line breaks cpp), flags lane A +0x08–0x0B.

- **`HoennTrainerOverride(trainerId, trainer)`** (one hook in `GetTrainerStructFromId`, `include/data.h`) swaps a trainer's whole struct; it's the place for any other trainer whose team changes with progress. `HoennSilverTier()` (0–4; `specialvar HoennSilverTierForScript`) picks the tier; `GetGymRole` returns `GYM_ROLE_SILVER` for `HoennIsSilverScaled` (Indigo `_7` and Mt. Moon `_6` IDs of any difficulty, and every tier struct): ace = `max(HoennScaledAce(HOENN_LADDER_TOP_90), HnS's own top level)`. Indigo's Silver object is a hint NPC (`HintNpc26`) whose `script` is now `HoennSeek_EventScript_IndigoSilver` (tier 0 → HnS's script) and whose `first` is `…SilverCelebiLine`. Ever Grande League 1F: `LOCALID_HOENN_LEAGUE_SILVER` (14,9), `FLAG_HOENN_HIDE_SILVER_LEAGUE` decided by `LeagueSilverArm` in its OnTransition; shares `FLAG_DAILY_BEAT_SILVER`.
- **Testing:** Silver at Indigo is (32,8), talk from (32,9) facing up; the battle is up after ~14 A + 4 A presses; `gBattleMons + 136` species, `+136+44` level.

## SILVER's starter walks with him (2.1-09)

`src/hoenn_silver_starter.c` (its header explains it). `HoennSilverStarterUpdate()` runs every overworld frame (one hook line in `OverworldBasic`, `src/overworld.c`, after `RunTasks`): while a visible `OBJ_EVENT_GFX_SILVER_HNS` object is on the map (not New Bark or Route 22), it keeps a spawned Pokémon object with **`LOCALID_HOENN_SILVER_STARTER` (250)** next to him: spawned behind him (then beside, then in front) on a free tile, and each tile Silver leaves is queued and walked at his speed, so none of HnS's Silver scenes changed. Local IDs from 0xF0 up are looked up without a map, and the object has no template, so **its talk script comes from one hook in `GetObjectEventScriptPointerByLocalIdAndMap`** (`HoennSeek_EventScript_SilverStarter`; a template-less object without it reads a NULL template). The stage is the one in the last Silver battle fought (`HoennSilverStarterSpecies`: `_1` base, `_2`–`_3` middle, `_4` on final; base before any); it swaps on the frame after an evolving battle. Walking back onto it, Silver passes through it, as HGSS followers do. A script that moves Silver more than 2 tiles makes it reappear beside him.

- **Testing:** Rocket Hideout B3F with `VAR_MAHOGANY_TOWN_STATE` 7, step onto (8,13) from (9,13) (Silver walks in and out); mark a battle fought with flag `TRAINER_FLAGS_START + id`.

## SILVER on VERMILION's pier (Dec 13)

*Dec 13, Bryan: a rival scene near the start of KANTO, where nothing else stacks*

`data/scripts/hoenn_silver_port.inc` (its header explains it), flags `HOENN_23_FLAGS_SPARE` + 0x00/0x01. He waits at the west end of `VermilionCity_PortOutside_hns`'s crossbar (11,6) while you're JOHTO CHAMPION with no KANTO BADGE and haven't met him at MT. MOON (`VAR_PEWTER_CITY_STATE` < 2); the map's new ON_TRANSITION arms `VAR_TEMP_1` for three triggers on row 6, x 14–16 (every way off the pier crosses one). Talk only: he came over on the S.S. AQUA, swore he'd never come back to KANTO (a hint at K2's letter), and will have his VICTORY ROAD answer next time. MT. MOON's opening line is a `call HoennSeek_EventScript_MtMoonSilverBefore` that follows on from it once `FLAG_HOENN_SILVER_PORT_MET` is set.

- **Test:** `playtest23/silver_port_run.py`.

## ETHAN or LYRA: the lab, ROUTE 29's demo and calls (2.1-15)

ETHAN or LYRA, the neighbor of the other gender (a boy has LYRA), PROF. ELM's field researcher; **no battles with them** (Aidan, Nov 28). Scripts in the 2.1-15 section of `hoenn_2_1_lane_a.inc`, flags lane A +0x13–0x1F, `VAR_HOENN_NEIGHBOR_STATE` (lane A var +0x04, `HOENN_NEIGHBOR_*`), calls 103–111.

- **Objects take `OBJ_EVENT_GFX_VAR_E`**, set by `HoennSeek_EventScript_NeighborSetGfx` from the map's OnTransition (Kris or Gold).
- **Lab** (`LOCALID_HOENN_LAB_NEIGHBOR`, (9,6)): shown until their number is given; one `call HoennSeek_EventScript_NeighborAfterElm` before each `release` of `NewBarkTown_Lab_EventScript_MrPokemon` sets WAITING, and coord triggers on row 8 (x 5–7, the only way out of the middle room) bring them over if you don't talk first.
- **Route 29 demo:** coord triggers on column 19 (rows 15–17, 19–21: every way east) while state is PHONE run it once lab state ≥ 4; `LOCALID_HOENN_ROUTE29_NEIGHBOR` is placed 8 tiles west on your row with `setobjectxyperm` (vars) and runs up.
- **The catching demo is Emerald's Wally tutorial battle** (`BATTLE_TYPE_CATCH_TUTORIAL`, HnS's catch tutorial controller is Wally's): `special SavePlayerParty`, `HoennLoadNeighborMarill` (Lv 5, TACKLE only, Thick Fat), `HoennStartNeighborDemo` (`VAR_0x8004` = species, Lv 3; it calls `StartWallyTutorialBattle` and swaps the foe before the battle starts), `waitstate`, `HoennEndNeighborDemo`, `LoadPlayerParty`. While it runs, three `#if IS_HNS` hooks give their back pic and name: `WALLY_BACK_PIC`/`WALLY_WHAT_WILL` in `src/battle_controller_wally.c`, `CATCH_TUTORIAL_TRAINER_PIC_BACK` in `src/reshow_battle_screen.c`, and `HoennCatchTutorialString` for `STRINGID_WALLYUSEDITEM` in `BufferStringBattle`'s default case.
- **Calls (two a region since 2.1-36c, Bryan):** `NeighborStageCalls` lists the stages that ring (2, 5, 6, 8, 9: four Johto badges, champion, two and six Kanto badges, WALLACE); a stage that doesn't ring is marked passed quietly so the contact lines move on. `NeighborDueCall` (`src/hoenn_2_1_lane_a.c`) computes a stage (`NeighborStage`, also `specialvar HoennNeighborStage`: 1–4 = 2/4/6/8 Johto badges, 5 champion, 6–8 = 2/4/6 Kanto badges (8 counts as 6), 9 WALLACE) and rings the highest unrung one, marking those below. After 16 badges they decide to stay in Kanto as PROF. OAK's field aide in a lab scene (2.1-16), not a call, so WALLACE is their only Hoenn call. Milestone flags are `FLAG_HOENN_CALL_NEIGHBOR_FIRST + stage − 1`, so the contact rows key on them (plus one on `FLAG_VISITED_SLATEPORT_CITY`).
- **Contacts:** `MC_HEADER_ETHAN`/`MC_HEADER_LYRA` at the end of HnS's enum (`include/pokenav.h`), one phone flag each (`FLAG_HOENN_NEIGHBOR_PHONE_ETHAN` for a girl, `_LYRA` for a boy); `MC_TYPE_RIVAL` would show Silver's name in HnS. Gender-dependent speakers: `call HoennSeek_EventScript_NeighborSpeaker` (`setspeaker` takes a ROM label).
- **Testing:** the base save lacks `FLAG_SYS_POKEMON_GET` (2192), which Elm's errand scene needs; calls block walking until closed, so test a second call from the saved state; Route 29's demo from (17,20) walking RIGHT twice.
- **Route 29's catching demo** walks you into the tall grass at (12–13, 22) first when you're on the path (rows 19–21); from the grass rows (15–17) it starts where you are.

## ETHAN or LYRA in person (2.1-16, 2.3 P2a)

Scripts and texts in `data/scripts/hoenn_neighbor_towns.inc`, C at the end of `src/hoenn_2_1_lane_a.c`. Where you meet them, in order:

| Where | When |
|---|---|
| ELM's lab, MR. POKéMON's house, ROUTE 29's demo | the opening errand |
| ILEX FOREST | the SECRET POWER lesson, from the 2nd Johto badge (`secret-bases.md`) |
| GOLDENROD, by the GYM sign | they give you the VS. SEEKER, from 3 badges (`phone-and-vs-seeker.md`) |
| OLIVINE | before your 6th badge |
| BLACKTHORN (21,51), near the south exit | all 8 Johto badges, before the title: ROUTE 45's one-way ledges back toward NEW BARK |
| VERMILION, CERULEAN, PEWTER | after the Johto title (and their CHAMPION call), before all 8 Kanto badges |
| OAK's lab (`PalletTown_Lab_hns`) | your first visit with all 8 Kanto badges: they decide to stay as OAK's field aide, at (12,12) from then on (`FLAG_HOENN_NEIGHBOR_STAYED`) |
| the ILEX shrine | after PANGEA's credits (`pangea-systems.md`) |

- **How a town walk-up works:** one object per map (`LOCALID_HOENN_<TOWN>_NEIGHBOR`, `OBJ_EVENT_GFX_VAR_E`), hidden by the shared `FLAG_HOENN_HIDE_NEIGHBOR_TOWN`. The map's OnTransition calls `HoennSeek_EventScript_NeighborTownArm<Town>` first (`specialvar HoennNeighborTownArm`, `VAR_0x8004` = town). The object is `TRAINER_TYPE_NORMAL`, sight 4, `MOVEMENT_TYPE_LOOK_AROUND`, with a script that isn't a `trainerbattle`, so the engine walks them up to you. `callnative HoennSeek_NeighborTownText` gives the line and marks the scene done (`FLAG_HOENN_NEIGHBOR_TOWN_FIRST + HOENN_NEIGHBOR_TOWN_*`); `HoennSeek_EventScript_LeaveOffScreen` runs them off screen.
- **Retired towns:** VIOLET, AZALEA, GOLDENROD and ECRUTEAK's walk-ups are gone (Brock, Dec 3: fewer). Town ids 1–3 stay unused; BLACKTHORN took id 0 with a flag of its own (`FLAG_HOENN_NEIGHBOR_TOWN_BLACKTHORN`), because a save may have VIOLET's flag set.
- **MR. POKéMON's** (`LOCALID_HOENN_MRPOKEMON_NEIGHBOR` (6,5), out while `VAR_CHERRYGROVE_CITY_STATE` is 1): they greet you, OAK gives them a POKéDEX too, and they head off to ROUTE 29. The rest of the errand knows: ELM's directions, MR. POKéMON's greeting, OAK's parting and ELM's egg scene each have a version for the two of you that falls back to HnS's line (`HoennSeek_EventScript_ElmNeighborAhead`, `…MrPokemonIntro`, `…MrPokemonOakParting`, `…ElmAfterTheftDex`).
- **Call order (Dec 11, Bryan: "some of her calls are out of order"):** `NeighborDueCall` rings the CHAMPION call (stage 5) first whenever you're at a KANTO stage (6–8) and it hasn't rung; the KANTO walk-ups need that call's flag too, so you hear they're coming before you meet them there. Once `FLAG_HOENN_NEIGHBOR_STAYED` is set, every stage up to the six-badge one is marked passed. A call's text never says how many badges you have, since it can wait behind another.
- **Testing:** state var 3 (`HOENN_NEIGHBOR_DEMO_DONE`), badge flags per town, `FLAG_SYS_GAME_CLEAR` for Kanto; talk from the tile below facing up. `tools/hoenn/emu/playtest23/lyra_calls_run.py`.

## The friend trainers: engine and BRIDGETTE (2.1-12)

`src/hoenn_friends.c` (its header explains it), scripts in the 2.1-12 section of `hoenn_2_1_lane_a.inc`, flags lane A +0x0C–0x11 (met, HARD won), daily +0–2, vars +0x01–0x03 (`VAR_HOENN_FRIEND_LV_*`), `HOENN_FRIEND_*` / `HOENN_NAME_*` in `hoenn_events_2_1.h`. `sFriends` maps each friend to a trainer slot and level var.

- **Trainer slots:** Emerald's unused ones, renamed in `trainer_parties.party` (BRIDGETTE = `TRAINER_KAYLEE`).
- Classes `TRAINER_CLASS_HYPE_BEAST/SKYDIVER/ATHLETE` (`include/constants/trainers.h`, `gTrainerClasses` in `src/battle_main.c`). Levels: `GYM_ROLE_FRIEND` (`HoennIsFriendTrainer`) → `HoennScaledAce(HOENN_LADDER_TOP_90)`, gaps kept.
- **RUN = forfeit:** `HOENN_IS_FRIEND_BATTLE()` (`include/hoenn.h`) joins the Frontier/Trainer Hill checks in three places: the RUN choice asks `BattleScript_AskIfWantsToForfeitMatch`, `HandleEndTurn_RanFromBattle` prints the forfeit without a money loss, and `CB2_EndTrainerBattle` continues the script instead of whiting out, so the script reads `B_OUTCOME_FORFEITED` from `specialvar HoennFriendBattleEnded` (which also stores the ladder level that `HoennFriendTalkState` compares for the "gotten stronger" line). The script clears the trainer flag before `trainerbattle_no_intro`, so she's repeatable; the daily flag is set only on a win. The player's name is compared case-insensitively against AIDAN / BRIDGET / BROCK (`HoennFriendHasNameLine`).
- **Testing:** Bridgette is in Lilycove City (28,7), right of the DEPT. STORE door, talk from (28,8) facing up; in battle, wait for "What will … do?" before pressing DOWN, RIGHT, A for RUN (the forfeit prompt starts on NO); the player's name is the first 8 bytes of SaveBlock2 (AIDAN = BB C3 BE BB C8 FF).

## AIDAN, BROCK and HARD mode (2.1-14)

SKYDIVER AIDAN (`TRAINER_DUDLEY`, Route 119 (10,20), the ledge above the Weather Institute) and ATHLETE BROCK (`TRAINER_TERRY`, Route 115 (12,35), the north end of the beach), both in `LATE_TRAINERS` after KAYLEE (IDs 911–913).

- **All three share `HoennSeek_EventScript_FriendTalk`**: the per-friend entry scripts only set `VAR_0x8004`; `specialvar HoennFriendTalkState` answers FIRST (and sets the met flag) / AGAIN / STRONGER / TODAY, and every line comes from `sFriends` (`src/hoenn_friends.c`) through `friendmsg HOENN_FRIEND_TEXT_*` (`callnative HoennSeek_FriendText` + `.byte`, then `callstd`; the macro is at the top of the section). Only the battle needs one stub per friend (`trainerbattle` takes a constant); `HoennFriendBattleEnded` puts the friend back in `VAR_0x8004` from `TRAINER_BATTLE_PARAM.opponentA` and HARD in `VAR_0x8005`. A new friend is a row in `sFriends`, its texts, a battle stub and a `LATE_TRAINERS` entry.
- **HARD:** once `TRAINER_RED_POSTOBC_HNS` is fought (`HoennFriendHardUnlocked`), the question is a `dynmultichoice` NORMAL / HARD / NO; `special HoennFriendSetHard` (`VAR_0x8005`) sets an EWRAM flag that `HoennScaleTrainerMonLevel` reads (`HoennFriendHardLevel`: every Pokémon `MAX_LEVEL`), cleared when the battle ends; a HARD win sets `FLAG_HOENN_HARD_BEAT_*` and doesn't store a ladder level.
- **BROCK's AI has no Smart Switching** on purpose (Dec 22): with it he gave away about three free hits a battle and was twice as easy as the other two. After changing a friend's team, fight it again with `emu/playtest_cap` (ids f1 to f12); all three should be at roughly 1 win in 5 to 10.
- **Brock:** at the first meeting `HoennSeek_EventScript_BrockTypeQuestion` (18 types) → `specialvar HoennFriendTypeReaction` (`VAR_0x8005` = index; STR_VAR_1 type, STR_VAR_2 his Pokémon of that type, searched from the ace down); his first win sets `FLAG_HOENN_BROCK_BEST_FRIEND` (lane A +0x12), which swaps his AGAIN line (`againBest`).
- **Testing:** Aidan talk from (10,21) facing up, Brock from (11,35) facing right; HARD needs flag `0x500 + 650`; Brock's menu is up on the 3rd A (4th with a name line).

## The friends' battle tricks (2.1-14b)

All in `src/hoenn_friends.c`.

- **Switching:** the script runs `setdynamicswitchaifunc HoennFriendSwitchFunc` before each friend battle (expansion's per-battle switch hook, checked first in `ShouldSwitch`, `src/battle_ai_switch.c`; `ResetDynamicAiFunctions` clears it when the battle ends): if the player's predicted move (`GetIncomingMove`: `AI_FLAG_PREDICT_MOVE`, else their last move) is super effective on the friend's Pokémon, it switches to the party member that takes it best, if one resists it; at most 3 times a battle, singles only.
- **Slides:** `GetTrainerSlideArray` (`src/trainer_slide.c`, one `#if IS_HNS` hook) returns `HoennFriendSlides(trainerId)` for a friend (HnS has no slide table of its own any more, `trainers-and-levels.md`).
- **Switch lines:** one `callnative BS_HoennFriendSwitchTaunt` (inside `#if IS_HNS`) in `BattleScript_DoSwitchOut` (`data/battle_scripts_1.s`, after the switch-in animation) shows a line through `BattleScript_TrainerASlideMsgRet` once a battle: Bridgette's PURSUIT jab when TYRANITAR comes in against a Pokémon weak to Dark, Aidan's and Brock's on their first switch. `HoennFriendSetHard` resets the per-battle counters. Battle strings can't use `*` (not in the charset).
- **Testing:** Aidan's Aerodactyl lead switches to Salamence against Lapras's Surf on the first turn.

## BRIDGETTE as Brock wrote her (Dec 2)

Class `TRAINER_CLASS_HYPE_BEAST`, pic/object `*_HYPE_BEAST_BRIDGETTE`, at Lilycove City (28,7) beside the DEPT. STORE door (elevation 5; the door's own path (27,7) is the hidden rival's tile), texts in the BRIDGETTE section of `hoenn_2_1_lane_a.inc` (Brock wrote them himself, Dec 2; her meet line's "here by {STR_VAR_1}. It's been {STR_VAR_2}." comes from `BufferBridgetteWait` in `HoennSeek_FriendText`: a promised time 20–180 minutes before the game clock, rounded to five minutes, and the real gap), journal `FRIEND_BRIDGETTE` (titles stop at 18 characters, so "BRIDGETTE").

- **Battle-anim bug found on the way:** `AnimTask_RotateMonSpriteToSide`, `AnimTask_RotateMonToSideAndRestore` and `AnimTask_RotateVertically` (`src/battle_anim_mon_movement.c`) had no `SPRITE_NONE` guard; with no sprite, `gSprites[255]` lands in EWRAM's 256 KB mirror at 0x0200084E and each frame cleared bit 2 of `TRAINER_BATTLE_PARAM.opponentA` (911 → 907: "You defeated COOLTRAINER WILTON!", his prize, and `HoennFriendBattleEnded` couldn't find the friend). It showed after STEALTH ROCK went up on the player's side. Found with a scratch harness command that single-steps (`core->step`) until a halfword changes and prints PC + stack; worth adding to `harness.c` if it's needed again.

## The friends' sprites (2.1-13, Dec 9)

- **The trainer pics are commissioned art** from Pixels by Ejay (@ejayfernandez; credited in `CREDITS.md` and `data/hoenn/credits.json`), in the game since Dec 9.
- **To swap in a new pic:**
  1. `tools/hoenn/import_friend_pics.py UNZIPPED_DIR` takes the artist's `CharN/x1/Trainer N.png` (Char1 BROCK, Char2 BRIDGETTE, Char3 AIDAN), cuts each to 15 colours (pixel-weighted merges in Lab space, so small accents survive) and writes `hoenn-docs/2.1-mockups/friends/<name>_front_pic.png`. Or save an indexed 16-colour 64×64 PNG there yourself.
  2. `tools/hoenn/draw_friend_overworlds.py hoenn-docs/2.1-mockups/friends [--mock]` draws the overworld sheets in the pic's colours, as repaints of HnS's COOLTRAINER M (BROCK), LASS (BRIDGETTE) and ENGINEER (AIDAN). `--mock` writes a before/after sheet.
  3. `tools/hoenn/install_friend_sprites.py` copies both into `graphics/hoenn/friends/` (overworld frames restacked 16×320). Rebuild.
- **IDs:** trainer pics `TRAINER_PIC_FRONT_HYPE_BEAST_BRIDGETTE/SKYDIVER_AIDAN/ATHLETE_BROCK` (`Pic: Hype Beast Bridgette` etc. in `trainer_parties.party`); objects `OBJ_EVENT_GFX_*` 548–550, palette tags 0x119D–0x119F, defined in `src/data/object_events/hoenn_friend_pics.h` and `hoenn_friend_graphics_info.h`. Each friend takes a palette slot of its own on screen.
- **The game's own object graphics so far:** 548–550 the friends, 551 CLAUDE, 552 RYAN, 553 DAN, 554 OFFICER JENNY, 555 the Squirtle Squad's leader, 556 ROBIN, 557 DAMIAN, 558 GORDON, 559 NELL, 560 KESSLER, 561 LESTER, 562 FARREN, 563 DUKE, 564 BLAISE, 565–576 the trainer pack's people, 577–600 the SINNOH visitors, 601–605 the last recolors (`NUM_OBJ_EVENT_GFX` 606, palette tags 0x119D–0x11D2). A new one goes after them and moves `OBJ_EVENT_GFX_VAR_*`, which only matters to saves with copied object templates. Trainer pic IDs are two bytes wide since the SINNOH visitors, so they have room.
- `tools/hoenn/draw_friend_mockups.py` drew the first placeholder repaints (2.1-01).

## Sprites from the trainer pack (Dec 23, Aidan)

Aidan sent the "Gen 4-5 Trainers Gen3 OW" pack and left the choice of who gets what to Claude. It's free to use with credit: Mashirosakura, and Young-Dante for DREW's and ELLE's walking sprites (`CREDITS.md`, `data/hoenn/credits.json`).

| Pack sprite | Character |
|---|---|
| HGSS Gentleman | HIROSHI, the HYPNO father (K20) |
| HGSS Burglar | GUS (CERULEAN's burglar errand) |
| DP Ruin Maniac | VANCE, the SAFARI poacher (K18; his class is RUIN MANIAC too) |
| DP Sailor, in navy | HAMISH, the dockers' boss (K4) |
| DP Camper, Picnicker, in rust orange | DREW and ELLE (K11) |
| HGSS Ace Trainers | REID and TESSA (K30) |
| BW Black Belt in a black gi, Battle Girl | KOJI and MIKA (K30) |
| BW Twins | MIA and PIA (H25) |
| DP Painter (walking only) | LILYCOVE MUSEUM's painter (H59) |

- **To add another:** a row in `CAST` in `tools/hoenn/import_trainer_pack.py` (its header explains the conversion; the pack itself isn't in the repo), then the same tables as any object and trainer pic (`grep -rn Hiroshi src include`).
- **Named characters shouldn't look like the regular trainers beside them** (Aidan). The four with a color in the table looked too much like the game's own SAILOR, CAMPER, PICNICKER and BLACK BELT, so `RECOLOR` in the tool changes their clothes, and `KEEP` protects eyes, mouths and the POKé BALL.
- **Partners share a walking palette** (`SHARED` in the tool: ELLE has DREW's, TESSA REID's, MIKA KOJI's), or ROUTE 22 and the FIGHTING DOJO go over the nine palettes a screen has. `check_screens.py` and `ow_sheets.py` read `hoenn_people_graphics_info.h` for this, so write its structs out in full, not with a macro.
- **No automatic name card** for them (`sNamedSprites`): "The thief dropped a sack…" would get GUS's.
- **Left alone:** MAUVILLE's visiting bard calls himself "an old bard", so the young Rocker doesn't fit.

## The last recolors (Dec 23, Aidan)

`tools/hoenn/draw_last_recolors.py` draws all of them from the game's own sprites; its tables hold the colors, so change those and run it again.

| Character | Look |
|---|---|
| KENJI, SHIN (K17's middle brothers) | CAMPERs in JOLTEON's yellow and FLAREON's orange |
| HOLLIS (CHERRYGROVE's guide gent) | gold jacket, white hair on the map too |
| PERCY (GOLDENROD's coached POKéFAN) | plum PIKACHU shirt and jeans, on the map and in battle |
| KOJI, AYA, HANZO, SHIZUKA, RYUJI (JANINE's students, K6) | each gi has the color of their disguise: statue, pond, box, tree, boulder. Battle pictures only. AYA (ponytail) and SHIZUKA (bob, blossom) are girls: heads drawn over the NINJA BOY's (`HEADS` in the script), class NINJA GIRL. Eyes follow the game's own girls (Aidan): two rows tall, white outside, dark inside, no lash bar; brows touch the eyes and dip toward the nose, or they look surprised; mouth like KAREN's |
| ANAMARIA | chestnut hair pinned up with a pencil, teal dress, white apron with a gold label. Walking sprite only, with a name card |

- **SHIN shares KENJI's walking palette**: with it, CELADON MANSION 2F shows exactly the nine palettes a screen has.
- **HOLLIS is the guide gent**, so he has this look from your first visit to CHERRYGROVE, in town and in House 2. His name comes out later, so no automatic name card for him.
- **`Pic: Ninja Koji`**, not `Koji`: that one is the FIGHTING DOJO's KOJI (K30).
- **Test:** `tools/hoenn/emu/playtest23/last_recolors_run.py`.

## ANAMARIA, the organizer (2.1-32)

`src/hoenn_organizer.c` (its header explains the algorithm), scripts and texts in `data/scripts/hoenn_organizer.inc` (its own file), flags lane A +0x2A–0x2B, vars +0x05 (`VAR_HOENN_ORGANIZER_SKIP`, boxes left alone + 1) and +0x06 (`VAR_HOENN_ORGANIZER_NAMED`, a bit per box she named; boxes 17–18 in `…_NAMED_HI`, +0x0A). Cherrygrove House 3's two flavor NPCs are replaced in its map.json (the HnS scripts stay, unused): ANAMARIA (`LOCALID_HOENN_ANAMARIA`, (2,4)), her SKITTY (`HoennSeek_EventScript_HousePet`) and the youngster who lived there (`LOCALID_HOENN_ORGANIZER_YOUNGSTER`, shown until he's complained once).

- **`specialvar VAR_RESULT, HoennOrganizeBoxes`** (`VAR_0x8004` = `HOENN_ORGANIZE_BY_NUMBER/TYPE/LEVEL`, `VAR_0x8005` = boxes to leave alone; result `HOENN_ORGANIZE_DONE/PACKED/EMPTY/FAILED`, count in STR_VAR_1): u64 keys (eggs last; dex number then species ID, so forms follow their base; BY TYPE puts the type group first, BY LEVEL the level), a stable insertion sort, a plan checked to be a permutation of the region, then the cycles applied with one spare `BoxPokemon` (each Pokémon moves once; nothing is copied), then the count and a checksum compared. The heap holds ~6.7 KB while it runs. BY TYPE starts each type in a new box unless it fits in what's left of the current one, packs tightly when the breaks don't fit (PACKED), and names/wallpapers every box it fills from its first Pokémon's type (`sGroupWallpaper`; the wallpaper enum is private to `pokemon_storage_system.c`, so its values are mirrored). A later BY NUMBER/LEVEL sort, or a box she leaves empty, gets `BOX<n>` and its default wallpaper back only if she named it. The party and the fusion storage are never touched. Hint `STORY_ANAMARIA` on the Cherrygrove Pokémon Center gentleman; ETHAN/LYRA's contact line once you've met her.
- **Harness test:** `tools/hoenn/emu/organizer_test/` (README): a test-only ROM fills every slot from a seed, and Python checks every slot against an independent expected order, the result code, the multiset, BY TYPE's names and wallpapers, the rename reset, and a save + reload from flash.
- **Testing in the real ROM:** the debug menu's PC/Bag → Access PC opens the boxes.
- **ANAMARIA's BY NUMBER** asks NATIONAL/JOHTO/KANTO/HOENN (`VAR_0x8007`, `HOENN_ORGANIZE_DEX_*`); species outside a regional dex sort after it by national number.

## DAN, the history broadcaster (2.1-31)

`src/hoenn_dan.c` (its header explains the state), the scene in `data/scripts/hoenn_dan.inc`, every line in `data/hoenn/dan_episodes.json` → `tools/hoenn/gen_hoenn_dan.py` (in `regen_all.sh` before the radio) → `data/scripts/hoenn_dan_texts.inc` + `src/data/hoenn_dan.h`.

- **Episodes are append-only** (`VAR_HOENN_DAN_EPISODE`, lane A var +0x07, saves an index; `VAR_HOENN_DAN_PART` +0x08 counts installments). He stands on PEWTER MUSEUM 2F (12,4) (`LOCALID_HOENN_DAN`), one installment per talk; `specialvar HoennDanState` answers NEW / CONTINUE / WAIT / DONE and moves the vars on to the next episode once the week has turned; `special HoennDanPartDone` sets `FLAG_HOENN_WEEKLY_DAN` (lane A 2.1 weekly +0) on an episode's last part and `FLAG_HOENN_DAN_ALL_TOLD` (+0x2D) after the last episode. Texts go through `callnative HoennSeek_DanText` + `.byte HOENN_DAN_TEXT_*` then `callstd` (like `friendmsg`); the replay menu is `special HoennDanPushEpisodes` + `dynmultistack` (episode in `VAR_0x8005`, part in `VAR_0x8006`, `HoennDanReplayNext`).
- **Radio:** segment `DAN_SHOW` on PLACES AND PEOPLE (Kanto/Hoenn only, `HoennRadioDan`, 8 lines). That station fills every free line itself, so a segment never fitted: `HoennRadioReservedLines(station)` (`src/hoenn_radio.c`) stops its loop short (one hook line in `src/pokenav_radio.c`); any later station that fills itself needs the same line. Brendan's call `HOENN_CALL_DAN` (112, flag +0x2E) after three episodes; hint `STORY_DAN` on the Pewter Pokémon Center teacher; journal `DAN_SHOW` (Kanto page).
- **Testing:** talk from (12,5) facing up; PLACES AND PEOPLE needs `FLAG_KANTO_RADIO_GOT` and a Kanto map, then RADIO is DOWN ×3 and 50 dial steps.

## RYAN (2.1-30, 2.1-36c)

`src/hoenn_ryan.c` (its header explains it), every line in the 2.1-30 section of `hoenn_2_1_lane_b.inc` (the rants are `::` globals the C reads); hanzi, pinyin and English for every box in `hoenn-docs/2.1-ryan.md`. Each FRONTIER lobby (`BattleFrontier_Battle*Lobby_hns`) has a RYAN object (`HoennSeek_EventScript_Ryan`, MAN) with `FLAG_HOENN_RYAN_HIDE_<FACILITY>`; `HoennUpdateRyan()` (end of `HoennUpdateLeaderWeekends`, every map load) clears only today's (`sLobbyOfTheDay` by `GetDayOfWeek`).

- **He only speaks Mandarin** (Bryan, 36c): the first meeting, then eight rants in turn (`callnative HoennSeek_RyanLine`, `VAR_HOENN_RYAN_TURN`, text left in `data[0]` for `callstd MSGBOX_DEFAULT`), each opening with "Wǒ kěyǐ shuō yí jù ma?" and ending with "Zhè jiù shì Dào." ("Such is the Dao.", Bryan).
- **Pinyin:** `tools/hoenn/gen_hoenn_pinyin_glyphs.py` draws the 14 missing toned vowels into both Latin fonts (cells 0x1C1–0x1CE, codes `F9 C1`–`F9 CE`, a marked block at the end of `charmap.txt`; 14 widths in `src/fonts.c`), idempotent but not in `regen_all.sh` (it rewrites upstream PNGs, so run it only on purpose). à á è é ì í ò ó ù ú were already there; uppercase toned vowels don't exist, so don't start a sentence with one. `text_audit.py` measures F9 codes. Tone sandhi of 一 and 不 is marked (yí jù, bú shì). May's call `HOENN_CALL_RYAN` (134) once `FLAG_HOENN_RYAN_MET`; rumor lines `STORY_RYAN_J`/`_H`, journal `RYAN_RUNS` (titled RYAN).
- **Testing:** `pt.set_weekday`, then warp below RYAN (FACTORY (12,10), TOWER (20,8), PIKE (3,7), ARENA (10,10), PALACE (6,10), DOME (8,13), PYRAMID (10,15)) and talk facing UP; the harness decodes the new vowels as `?X`.
- **Rants are played in parts (Dec 2):** `HoennSeek_RyanLine` picks the rant (`VAR_0x8005`), then the script loops `callnative HoennSeek_RyanPart` + `callstd MSGBOX_DEFAULT` while `VAR_0x8004` is TRUE; each rant in `sRants` is a NULL-ended list of texts (`RyanX`, `RyanX2`, …).
- **A message text must stay under 1,000 bytes** (`gStringVar4`, which `message` expands into; toned vowels are 2 bytes): four rants overflowed into STR_VAR_1–3, and a 2,000-byte one ran into the text printer and showed a blank box. `HoennSeek_RyanPart` also sets `gSpeakerName`, so a part can have a name box (the movie rant's AUDIENCE line).

## RYAN's and DAN's sprites (2.2)

*2.2, Bryan's briefs, Nov 30*

`tools/hoenn/draw_ryan_dan_sprites.py` (its header explains it) holds each character's three standing frames as hand-placed pixel grids over an HnS base (RYAN over BALDING MAN, DAN over FISHERMAN) and builds the walking frames from them plus the base's leg pixels; it writes `graphics/hoenn/people/{ryan,dan}_overworld.png` (9 frames stacked 16×288, own 16-colour palette) and the review sheet `hoenn-docs/2.2-mockups/ryan-dan/ryan_dan_mockup.png`. Edit the grids or palettes and re-run it to change a look. Objects `OBJ_EVENT_GFX_RYAN`/`DAN` (552–553, palette tags 0x11A1/0x11A2), defined in `src/data/object_events/hoenn_people_pics.h` and `hoenn_people_graphics_info.h` (two include lines in `src/event_object_movement.c`, two lines each in the pointer and palette tables). Used by RYAN's seven Frontier lobby objects and DAN at the Pewter Museum 2F.
