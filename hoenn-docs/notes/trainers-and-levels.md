# Trainers, gyms, the League and level scaling

Read this before you add a trainer, change a team or its levels, or touch gyms, the League or the level caps.

- **Teams:** HnS's trainers are in `src/data/trainers_hns.party`, Hoenn & Seek's in `data/hoenn/trainer_parties.party`, SILVER's in `src/data/hoenn_silver.party`. Comments in these files are `/* */`, never `#`.
- **Levels in our party files are often placeholders**: `src/hoenn_scaling.c` raises a team to your progress and keeps the gaps.
- **Adding a trainer** starts in `ids-and-saves.md` ("Trainer IDs").

## Which level a trainer gets

`GetGymRole` (`src/hoenn_scaling.c`) picks one of these; the ace gets the level, the others keep their gap below it. Trainers with no role (HnS's own, Hoenn's `battle` role) fight at the levels in their party.

| Who | Ace |
|---|---|
| Hoenn gym leaders | 68 at 0 Hoenn badges to 78 at 7, 85 after WALLACE (`HoennGymAceLevel`) |
| Hoenn gym trainers | the leader's ace − 4 |
| Route trainers `strong` / `hopeful` | the leader's ace − 6 / − 14 |
| Phone rematches in Hoenn | the leader's ace, no gaps |
| Elites | the next leader's ace − 1 (`HOENN_LADDER_ELITE`) |
| DAMIAN | your progress level (`HOENN_LADDER_PROGRESS`) |
| JENNY's trainers and the 2.3 stories' (`HoennIsStoryTrainer`) | your progress level, never below their own |
| The SINNOH visitors (`HoennIsVisitorTrainer`) | the same as the stories' |
| SILVER at INDIGO and MT. MOON, GREEN | `HOENN_LADDER_TOP_90`, never below HnS's own |
| The friends (BRIDGETTE, AIDAN, BROCK) | `HOENN_LADDER_TOP_90`; HARD mode is all Lv 100 |
| Partners in tag battles | `HoennScalePartnerMonLevel` (`src/hoenn_stories.c`) |

**A new story trainer** goes in `sStoryTrainers` (`src/hoenn_stories.c`), a Hoenn one in `src/hoenn_stories_hoenn.c`. **To swap a trainer's whole team by progress**, use `HoennTrainerOverride` (`src/hoenn_silver.c`, hooked into `GetTrainerStructFromId`); SILVER and CYNTHIA do.

## Trainer curation (1.0 part 14)

`data/hoenn/trainer_curation.json` gives every Hoenn trainer a role (defaults by class, overrides by name, `_Gym` maps always `keep`). Run `tools/hoenn/gen_hoenn_trainers.py` **before** `gen_hoenn_ids.py`.

- Roles: `keep` (gyms, E4, Winstrates, Wally, Steven, special scripts), `battle` (clueless, Emerald team), `hopeful` (stamp curve − 14), `strong` (curve − 6), `fake:follower|autograph|cheer|foresee|song`, `npc`, `drop` (hidden story trainers, S.S. Tidal). `elite` is below.
- The generator writes `data/scripts/hoenn_trainers.inc`, swaps object scripts in map.json (NPCs also get `TRAINER_TYPE_NONE`, sight 0), and writes `data/hoenn/trainer_roles.json` (read by `gen_hoenn_ids.py`) and `src/data/hoenn_scaled_trainers.h` (read by `src/hoenn_scaling.c`). `data/hoenn/trainer_objects.json` records each object's **original** script so re-runs are idempotent; delete it only on a clean tree.
- `gen_hoenn_ids.py` fully evolves hopeful/strong teams and drops their Emerald movesets; `data/hoenn/trainer_parties.party` replaces teams outright (gyms, leaders, Wally VR, Steven). Gym levels there are placeholders; scaling keeps the gaps.
- **Fake fights** use the engine's sight dry run: a script that reaches a non-`trainerbattle` effect makes the trainer walk up and run it. Once done (flag `HOENN_FAKE_FLAGS_START + n`, 0x1F00+, above all trainer flags), the talk path starts with `callnative HoennSeek_EndScriptIfSeeing, requests_effects=1`, which ends only the sight dry run (`ctx->breakOnTrainerBattle`). The talk dry run (`Script_HasNoEffect`) must keep going, or talking does nothing.
- Autograph and song fakes set `VAR_HOENN_NEWS`; `EventScript_TV` calls `HoennSeek_EventScript_TVNews` first, which shows it once.

## Stamps and gym scaling (1.0 part 9)

- Hoenn gym scripts set and check `FLAG_HOENN_STAMP_GYM_1..8` instead of `FLAG_BADGE0x_GET` (43 references in 20 kept Hoenn maps were rewritten once; new Emerald scripts brought in later need the same rewrite).
- Trainer card: the back shows the 8 stamps (Emerald's badge art, loaded after HnS's 16 badges at BG3 tile 192+64) on tile rows 8–9, above the Kanto row. Rows 8–9 only overlap the link-trades stat line.
- `src/hoenn_scaling.c`: `HoennScaleTrainerMonLevel()` is called from the one `CreateMon` in `CreateNPCTrainerPartyFromTrainer` (`HOENN_TRAINER_MON_LEVEL`). For Hoenn gym leaders the ace is 68 at 0 stamps up to 78 at 7 (`HoennGymAceLevel`); gym trainers get ace − 4; each mon keeps its Emerald gap below the ace. Moves without custom sets come from the new level.
- `tools/hoenn/gen_hoenn_gyms.py` writes `src/data/hoenn_gym_trainers.h` (8 leaders, 57 gym trainers from maps whose name contains `_Gym`). Re-run after `gen_hoenn_ids.py`.

## Scaled-opponent ladders (2.1-02)

`HoennScaledAce(ladder)` (`src/hoenn_scaling.c`, `specialvar VAR_RESULT, HoennScaledAceForScript` with the ladder in `VAR_0x8004`). `HOENN_LADDER_PROGRESS`: HnS's Normal Johto caps by badge count (10–42), then `HoennGetPostJohtoLevelCap` (56 → Kanto badges → 70 → Hoenn badges → 84), 85 after Wallace; DAMIAN and the Johto/Kanto wild events use it. `HOENN_LADDER_TOP_90`: the same, then 87 after Brendan & May (`FLAG_HOENN_BEAT_BM`) and 90 after Red (`TRAINER_RED_HNS`), for SILVER, GREEN and the friends. `HOENN_LADDER_ELITE`: the next Hoenn leader's ace − 1, 83 with eight badges, 84 after Wallace. All 11 stages were checked in the emulator.

## Level caps (2.0 part 4a)

`src/hoenn_caps.c` (its header comment has the table and the reasoning). Caps only apply with HnS's challenge setting LEVEL CAP on (`challengeSettings.tx_Challenges_LevelCap`: 0 off, 1 Normal, 2 Hard; SaveBlock3 +24, bits 5–6). `GetCurrentLevelCap()` (`src/caps.c`, HnS branch) hands over at 8 Johto badges to `HoennGetPostJohtoLevelCap()`; Johto's own Normal/Hard tables are HnS's and unchanged.

- The player gets the **highest cap of every stage reached**, so it never goes down in any order: Johto champion + n Kanto badges → 60, 62, 63, 64, 66, 66, 67, 69, 70 (the Kanto leaders' aces, lowest first, then the E4 rematch); Kanto champion → 70; n Hoenn badges (counted once Kanto champion or any stamp) → the next Hoenn leader's ace from `HoennGymAceLevel()`, at least 70 + n (70, 71, 72, 73, 74, 75, 77, 78); 8 Hoenn badges → 84 (Wallace); beating Wallace → no cap. Hard = Normal − 2 for all of these.
- **Changed from HnS:** Johto champion used to jump straight to 70 and Kanto champion removed the cap. Everything after Wallace (Mt. Silver, the Sinjoh story and its Lv 70–79 rematch teams) stays uncapped, because Mt. Silver opens on beating Brendan & May (part 16a).
- The cap isn't shown anywhere in-game.
  - **Testing:** a test-only ROM recorded `GetCurrentLevelCap()` for all three settings on every time check (24 stages, all as planned); on the real ROM, a Rare Candy took a Lv 70 Lapras to 71 at cap 71 and then had no effect.

## Gyms and League (1.0 part 13b)

Scripts in `data/scripts/hoenn_gyms.inc`; flags `FLAG_HOENN_COZMO_GAVE_METEORITE`, `FLAG_HOENN_METEORITE_DELIVERED`, `FLAG_HOENN_WINONA_BACK`, `FLAG_HOENN_WINONA_GYM_HIDDEN`, var `VAR_HOENN_E4_STATE` (`hoenn_custom.h`). The text says BADGE; the flags are still `FLAG_HOENN_STAMP_*`.

- Prerequisites, each a `call` at the top of the leader's script: Norman needs 4 Hoenn badges; Wattson hands over the Basement Key and only battles once `VAR_NEW_MAUVILLE_STATE` is 2; Tate & Liza need Cozmo's meteorite delivered to the Space Center 1F scientist (Cozmo's and the scientist's scripts are map.json swaps); Winona waits outside the Weather Institute on Route 119 (new object, flag `FLAG_HOENN_WINONA_BACK`) and Fortree Gym's OnTransition hides her gym object until then.
- Each leader's defeat script calls `HoennSeek_EventScript_GymRareCandies` (3 Rare Candies). Gym TMs are Emerald's (all are in HnS's TM list).
- **League:** the door guards want 8 Hoenn badges; the lobby's OnTransition resets the run (`HoennSeek_EventScript_ResetHoennE4`). The E4 rooms use `VAR_HOENN_E4_STATE`, not HnS's `VAR_ELITE_4_STATE`. After Wallace: the League badge (`FLAG_HOENN_STAMP_WALLACE`), the Hall of Fame machine, then back to the lobby.
  - **No `GameClear` and no Emerald game-clear flags** (that's HnS's ending). The HoF script waits on `FLDEFF_HALL_OF_FAME_RECORD_FRLG`: HnS's record effect removes that ID, so waiting on the Emerald one hangs.
- E4 (Lv 76–81) and Wallace (Lv 80–84) have fixed teams in `trainer_parties.party`.
- **Rematches:** after Wallace, talking to a leader offers a rematch (`HoennSeek_EventScript_Rematch<Leader>`, which clears the trainer flag). `HoennGymAceLevel` returns 85 once `FLAG_HOENN_STAMP_WALLACE` is set, so leaders and gym trainers scale up.

## Elite trainers (2.1-10, 11)

A new role **`elite`** in `data/hoenn/trainer_curation.json` (by name: CAROLINA 108, LEONEL 120, MARCEL 121, BRAXTON and FREDRICK 123, AURON 125, ATHENA 127, RUBEN 128, PAXTON 132, CONOR 133, AARON 134, QUINCY and KATELYNN VR 1F, SAMUEL VR B1F, VITO VR B2F). `gen_hoenn_trainers.py` gives them the `elite` intro pool (they say your name), lists them in `sHoennEliteTrainers` (`src/data/hoenn_scaled_trainers.h`) and **refuses an elite that is an Emerald rematch (phone) trainer or battles as a double** (a phone trainer leaving the list would move every rematch slot after it). Their teams are blocks at the end of `data/hoenn/trainer_parties.party` (6 Pokémon, held items, 31 IVs, Smart AI, 2 Full Restores; no type theme, Bryan); levels there are placeholders: `GetGymRole` returns `GYM_ROLE_ELITE` and the ace is `HoennScaledAce(HOENN_LADDER_ELITE)` (next leader's ace − 1: 67 at 0 badges, 83 with 8, 84 after Wallace), gaps kept. `gen_hoenn_ids.py` evolves an elite team like a strong one if it ever has no block. Emerald's sight lines put QUINCY and KATELYNN in view of one tile, so they can start a two-trainer double (6 + 6).

- **Testing:** CAROLINA is at Route 108 (41,5), talk from (42,5) facing left.

## Trainer builds (Nov 29)

*Nov 29, after the full playtest; Aidan*

`tools/hoenn/gen_trainer_builds.py` (its header explains the rules) gives the trainers listed in `data/hoenn/trainer_builds.json` (Kanto and Hoenn leaders with their rematches, the Kanto E4 + LANCE rematch at 70, the Hoenn E4 + WALLACE, MAXIE, ARCHIE (+ SHELLY's summit half), the 15 elites, RED, BRENDAN & MAY; Johto is left out) EVs (partial: 252 in the attacking stat, 128 in Speed or HP; support sets 252 HP + 128 in a defence), a nature and one item each (no item twice per team), from the moves and base stats. It writes `EVs:`/`Nature:`/item into `src/data/trainers_hns.party` and `data/hoenn/trainer_parties.party`, always starting from the EV/nature/item lines saved in `data/hoenn/trainer_builds_originals.json` (so it is idempotent; it never touches species, levels, moves or the trainer header), and keeps any Pokémon HnS already gave EVs. `--report hoenn-docs/trainer-builds.md` writes the table. `overrides` in the JSON pin a Pokémon's build. Brendan & May are in `rebuild` (their old competitive sets are replaced) and were toned down by hand in the party file (Lv 82–84, one Full Restore each).

- **TRAINER EVs (HnS's challenge setting):** SCALE/HARD/EXTREM used to overwrite every trainer Pokémon's EVs (X in HP, Speed, the higher attack and defence), wiping `gen_trainer_builds.py`'s builds. `HoennApplyTrainerEvSetting` (`src/hoenn_scaling.c`, one `#if IS_HNS` block in `battle_main.c`) gives each of those stats the higher of the setting and the build. OFF's description now says only gym leaders and other key trainers have EVs. Setting byte: SaveBlock3 +26, bits 5–6.

## Trainer slides (2.2-02)

HnS filled neither `sTrainerSlides` nor `sFrontierTrainerSlides` (`src/trainer_slide.c`), so both are gone (`#if IS_HNS`) and `GetTrainerSlideArray` returns the friends' rows (`HoennFriendSlides`, outside the Frontier) or one empty row, `sNoTrainerSlides`. Same behaviour, 209 KB freed.

- **Slides an upstream HnS merge adds to those tables are ignored in HnS**: give a trainer slides the friends' way (a lookup that returns a `TRAINER_SLIDE_COUNT` row). The TESTING build still uses `sTestTrainerSlides`. Checked in the emulator: AIDAN's first-down and last-switch-in slides play, CAROLINA's battle runs with none.

## Red (1.0 part 19)

His teams are HnS's own entries in `src/data/trainers_hns.party`. `TRAINER_RED_HNS` keeps HnS's team and moves at Lv 86–95 (Pikachu 95, Charizard 90) with Smart AI; `TRAINER_RED_POSTOBC_HNS` (battled after the Sinjoh storyline, `VAR_SINJOH_STORYLINE` ≥ 13 + `FLAG_IS_KANTO_CHAMPION`) is all Lv 100, 31 IVs, 252 EVs in every stat (trainers aren't capped at 510) and one illegal move each (Extreme Speed, Slack Off, Shell Smash, Spore/Quiver Dance, Recover, Victory Dance). The sets were designed in Bryan's claude.ai Project "Pokemon" (`claude/hns-hoenn-teams.md`), which only his account can open.
