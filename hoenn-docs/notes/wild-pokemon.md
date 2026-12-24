# Wild Pokémon, swarms, the living dex and the Safari Zones

Read this before you change where a species is found, add an event Pokémon, or touch roamers, swarms or a Safari Zone.

- **HnS's own tables** (Johto, Kanto, the new maps) are edited by hand in `src/data/wild_encounters.json`: replace the species string on its line, don't re-dump the file.
- **Hoenn's tables** come from `data/hoenn/wild_rules.json` and are generated.
- **Every new event Pokémon** needs three checks: the living dex (`data/hoenn/distribution.json`), coming back after a knockout (`src/hoenn_respawn.c`) and its wild sources (a one-of-a-kind species may have none).

## Hoenn's wild tables (1.0 parts 6, 15)

`tools/hoenn/gen_hoenn_wild.py` turns the Emerald tables of kept maps into `data/hoenn/wild_encounters_hoenn.json` (commit it), using `data/hoenn/wild_rules.json`:

- `bands`: each map (longest name prefix) gets a level band from Lv 35 (Routes 101–104) to 70 (Victory Road). Every table type is stretched onto it (fishing starts 5 lower), and species evolve through `EVO_LEVEL` evolutions the new minimum level reaches (Zigzagoon becomes Linoone, Magikarp becomes Gyarados).
- `rules`: `day`/`night` ops (`swap` species, or replace `slots`). A map with night ops gets a `_Night` table built from the original Emerald table. Day/night pairs replace version exclusives: Solrock/Lunatone in Meteor Falls, Zangoose/Seviper on Route 114, Mawile/Sableye in Granite Cave and Victory Road. Night also brings Volbeat/Illumise (117), Poochyena/Oddish (101–104, 116), Absol/Kecleon/Murkrow/Hoothoot/Spinarak (Petalburg Woods, 119, 120), ghosts (113, 123, Mt. Pyre's exterior, with Misdreavus) and Chinchou on the super rod (124–134).
- `tools/wild_encounters/wild_encounters_to_header.py` appends those `gHoenn_*_hns` tables for HnS and guards the Emerald tables of the same maps with `#ifdef EMERALD`.
- `items`: the same generator upgrades early-game item balls and hidden items on kept maps, in their map.json (Potion → Hyper Potion, Poké/Great Ball → Ultra Ball, status heals → Full Heal, Repels → Max Repel, Ether → Max Ether). All 256 Hoenn item flags are unique Hoenn flags (checked in part 15).

## Weather wild tables (2.0 parts 6a, 6b)

`data/hoenn/weather_wild.json` (rules, extras, per-map fixes; its comment explains them) → `tools/hoenn/gen_hoenn_weather_wild.py` → `data/hoenn/wild_encounters_weather.json` (commit it) and the review list `hoenn-docs/weather-tables.md`. Re-run after changing wild tables, `weather_cycles.json` or the rules.

- Each cycle map's tables (every time of day) get a copy labelled `<base>_Rain|Storm|Fog|Snow[_Night]`: the slots keep rates and levels; species are re-dealt by type (boost ×2, suppress ×0.25, scaled to the slots; anything with a normal share ≥ 5 % keeps a slot), then extras replace the rarest slots (rain: Lotad, Surskit, Castform; storm: Electrike, Plusle, Castform, Minun, Chinchou on water; fog: Shuppet, Duskull, Castform), evolved to the slot's level. Fishing and Rock Smash are copied unchanged.
- `wild_encounters_to_header.py` appends them **after every other table**, so each is a second `WildPokemonHeader` for its map. `GetCurrentMapWildMonHeaderId` (`src/wild_encounter.c`, one-line hook) passes its result through `HoennWeatherWildHeader()` (`src/hoenn_time.c`), which returns the map's later header on its special day. Code that takes the *first* header for a map (radio, match call) sees the normal table; the Pokédex area screen scans all headers, so weather-only species show on their routes.
- **Castform is special-weather only:** HnS's Safari Brush slot 11 and its overworld object are Chimecho now. Route 50's Snowy Castform object stays (that route is always snowy and has no wild Castform).
- **Johto and Kanto (part 6b):** `"regions": ["hoenn", "johto_kanto"]`; maps ending `_hns` read `src/data/wild_encounters.json`. Their extras are Johto/Kanto species (rain Poliwag/Wooper/Marill, Psyduck on water; storm Mareep/Pikachu/Magnemite/Voltorb, Chinchou; fog Gastly/Misdreavus/Murkrow, Slowpoke/Staryu; snow Swinub/Delibird/Jynx, Seel), no Castform. 78 tables in all.
- HnS water tables sometimes list 10 or 12 entries; the engine only rolls the first 5 (`WATER_WILD_COUNT`), so the generator re-deals those and copies the rest. Tables of `SPECIES_NONE` (water with nothing in it) are copied, never given extras.
- **Living dex check:** the generator ends `weather-tables.md` with the species found only on special days (Castform, Masquerain) and **exits with an error if any of them is only in night weather tables**. That's why snow has Jynx, not Snover (Snover evolves at 40, so Route 28 only had it at night).
- The Makefile rule for `src/data/wild_encounters.h` depends on `data/hoenn/wild_encounters_weather.json` (one-word hook), so a changed weather JSON rebuilds the header.
- **Testing:** start the clock, `set_hour`, `set_weather_stage`, warp onto grass, then walk back and forth reading `gBattleMons[1].species` (`gBattleMons + 136`) and the in-battle bit (`gMain + 0x439` & 2); vary the frames waited first so each trial rolls differently.

## Swarms (2.1-07)

`src/hoenn_swarm.c` (its header explains it), `data/hoenn/swarms.json` → `tools/hoenn/gen_hoenn_swarms.py` → `src/data/hoenn_swarms.h` (levels default to the map's first land table: HnS `_hns` tables, then Hoenn's). `VAR_HOENN_SWARM_TODAY` (lane A var +0) = row + 1 (0 = roll on first use), rolled by `HoennSwarmRoll()` from `HoennClearDailyFlags`.

- **Append rows only** (the var saves an index). Hooks: `DoMassOutbreakEncounterTest` → `HoennSwarmHere()` (rate % on the map), `SetUpMassOutbreakEncounter` → `HoennSwarmPick()` + `CreateWildMon` + `HoennSwarmMet()` (`FLAG_HOENN_SWARM_MET`, lane A flag +0x07; land only: both the step and Sweet Scent paths); `TryStartRandomMassOutbreak` (`src/tv.c`) returns at once in HnS. News: `HoennSeek_EventScript_TVSwarm` (called from the TV news before the forecast; sets `FLAG_HOENN_HEARD_DAILY_SWARM`), the radio segment `DAILY_SWARM` (`HoennRadioSwarm`, POKéDEX show) and the journal's `DAILY_SWARM` entry, whose when-text uses `{STR_VAR_1}`/`{STR_VAR_2}` (`src/hoenn_journal.c` calls `HoennSwarmBufferNames` first).
- **Radio segments take `"heard"`** (a `FLAG_HOENN_HEARD_` flag `HoennRadioSegments` sets when the segment plays; `gen_hoenn_radio.py` checks the name). `living_dex.py` counts `swarms.json` rows as `swarm:` sources.
- **Berries:** HnS's `BerryTreeScript` (`data/scripts/berry_tree.inc`, `#if IS_HNS`) has no planting: picking replants the same berry (`sLastPickedBerryType`), so empty soil (stage 0, only Hoenn's 8 soil patches) now goes to `HoennSeek_EventScript_BerrySoil` (`special HoennPlantBerryInSoil`, `src/hoenn_2_1_lane_a.c`).
- **Testing:** `VAR_HOENN_SWARM_TODAY` poke + walk LEFT/RIGHT in grass, read `gBattleMons + 136`; a TV is NewBarkTown_PlayersHouse_1F_hns (5,1), stand at (5,2) facing up; berry trees are 8 bytes at `gSaveBlock1Ptr + 7612` (berry, stage & 7, …; Route 104 soil 2 is tree 9 at (35,6)).
- **Swarms and forecasts only come from regions you've reached** (`HoennMapRegionReached`, `src/hoenn_swarm.c`: HOENN after SLATEPORT or the strait, KANTO after the Johto title; a stored swarm row that isn't reachable is rerolled).

## Living dex and one-of-a-kind species (2.0 part 33)

No game code: wild tables, overworld objects and a check.

- **`tools/hoenn/living_dex.py`** (its docstring explains it) proves every species in scope has a source: HnS's 416 (1–386, Gen 4 species of older families, Gen 4 species something gives; Sinnoh-only lines are out of scope, Bryan's call). It reads every compiled wild table (only the slots the engine rolls), give/battle commands in reachable scripts (a `setvar VAR_0x8004, SPECIES_X` counts when a Hoenn wild special or a give command uses it soon after), `src/data/trade.h`, `givenamedmon` and `data/hoenn/distribution.json`'s `extra_sources` (roamers; each names a file and a text it must contain, and `waits_for` marks one another PR adds). Then evolution and breeding. **`bonus_species`** (RILEY's RIOLU and LUCARIO) can be had but stay outside the 416: PANGEA's unlock asks for the whole scope, and every one of them needs a home in PANGEA, so list a new Sinnoh-only gift there. `one_of_a_kind` lists the species (and families) that may only come from their event; any other source fails the check. `regen_all.sh` runs it last and writes `hoenn-docs/living-dex.md`.
- **When a part adds an event Pokémon whose only source must be the event, add it to `one_of_a_kind`; when it adds a source the parser can't see (C code), add an `extra_sources` entry.** HnS wild slots are edited in `src/data/wild_encounters.json` by hand (keep the file's formatting: replace the species string on its line, don't re-dump the JSON); Hoenn ones through `wild_rules.json` (`day` ops apply to the day table, `night` ops to the night table built from the *original* Emerald table, so a swap needs to be in both). Overworld objects on HnS maps are hand-placed (swap `graphics_id`); Hoenn ones come from `gen_hoenn_ow_mons.py`. Route 18's Kecleon objects are HnS's vanishing scene (`LOCALID_ROUTE18_KECLEON*`), so Kecleon stays there.

## Unique Pokémon come back (2.3 P16)

*2.3 P16, Brock Dec 3: no Pokédex softlock*

`src/hoenn_respawn.c` (its header explains it), flags `FLAG_HOENN_RESPAWN_*` = `HOENN_FLAGS_SPARE` + 0x00–0x1F (2.0's spare block, first use; 0x1C–0x1F are the roamer slots). HnS's one-time encounters (SUDOWOODO, the Vermilion SNORLAX, the spiky-eared PICHU, CELEBI, the Route 25 SUICUNE, HO-OH, LUGIA, MEW, DEOXYS, the Sinjoh Regis and ARCEUS, the Tapus, the 8 Alolan statics) used to hide until the next Hall of Fame once knocked out.

- **Each battle script has two lines right after the battle** (before `GetBattleOutcome`): `setvar VAR_0x8004, FLAG_HOENN_RESPAWN_<NAME>` + `special HoennRespawnBattleEnded` (sets the flag on a knockout or when it flees, clears it on a catch; `VAR_RESULT` is untouched). At midnight `HoennClearDailyFlags` calls `HoennRespawnNewDay`, which for each set flag clears the map's hide flag (`sRespawns`), or HnS's `FLAG_DEFEATED_MEW/DEOXYS`, or sets `VAR_COMPLETED_HO_OH/LUGIA` to 4 (the post-story bird, still gated by parts 35b and 34b). The first CELEBI (the GS BALL's trip to the past) isn't in this system: it can be tried again every dawn until it's caught (`events-legendaries.md`). A save that knocked it out before Dec 23 still gets HnS's second shrine CELEBI (`HoennSeek_EventScript_CelebiComesBack`).
- **Roamers:** `HoennRespawnRoamerBattleEnded` (from `HoennRoamerBattleEnded`, before battle_main's `SetRoamerInactive`) uses battle_main's own test, so a knockout or your ROAR (which also ends a roamer in this engine) notes the slot; the next day the same roamer (IVs, personality, shininess) is active again at full HP on a new route. Absol keeps its own rule. Running away leaves everything as it was.
- **A new one-time encounter adds a flag here and a row in `sRespawns`** (the `STATIC_ASSERT`s check the count), unless it already has its own daily or weekly flag.
- **Testing:** Tapu Koko is (34,26) on `MelemeleIsle_hns` (25/2), sharing its tile with the totem: set `FLAG_HIDE_MELEMELE_TOTEM` and clear `FLAG_HIDE_TAPU_KOKO`; a Master Ball goes into bag pocket 2's first slot (`gBagPockets[2]`), BAG is UP, LEFT, RIGHT, A, then RIGHT twice.

## Roamers

`ROAMER_COUNT` is 4 (save pads to 7). HnS uses three: Raikou and Entei (Johto table, `InitRoamer`) and one Lati (Kanto table, `InitKantoRoamers`, picked from Steven's `MULTI_TV_LATI` question in Vermilion; the other Lati is static on HnS's Southern Island). The Hall of Fame re-inits all of them. Roamers take the first free index, so **find a roamer by species or location table, never by index**. Each location set needs **at least 3 unique maps** or `RoamerMove` loops forever (`src/roamer.c` header comment): ABSOL, who never leaves Route 120, has its own movement rule (`src/hoenn_roamer.c`).

## Gen 5–9 cut (2.3 P5)

*2.3 P5, Bryan Dec 1: "if the Pokémon are used, don't delete them"*

`include/config/species_enabled.h` turns `P_GEN_5_POKEMON` … `P_GEN_9_POKEMON` off and turns the families Hoenn & Seek uses back on, each marked `// Hoenn & Seek 2.3 P5: used, kept`: `P_FAMILY_NOIBAT` (the Ula'ula house, LANCE's rematch team), `P_FAMILY_TAPU_KOKO/LELE/BULU/FINI` (the four islands), `P_FAMILY_REGIELEKI`/`REGIDRAGO` (Sinjoh, the Frontier). Cross-generation evolutions and regional forms of older species stay (the expansion keeps them with their base family).

- **The save doesn't move:** `NATIONAL_DEX_COUNT` and the dex enum don't depend on the generation switches, so `NUM_DEX_FLAG_BYTES` stays 0x88 and every SaveBlock offset is unchanged. The Melemele island house's pets are GROWLITHE and SPEAROW (were Rockruff and Pikipek; `buildings.json`, then `gen_hoenn_buildings.py` and `gen_hoenn_hints.py`), and MAVIS no longer lists Victini's V-CREATE.
- **Before adding a Gen 5+ species anywhere,** turn its family on here, or it builds as `SPECIES_NONE`. The randomizer only picks enabled species (`IsSpeciesEnabled`).

## Classic Safari Zones (Dec 10)

*Dec 10, Aidan; `hoenn-docs/safari-rework.md`*

The Fuchsia Safari is Kanto's own again: four open areas of classic Kanto species (DEVON's Hoenn exhibit went home; BELDUM's only wild source is now METEOR FALLS' STEVEN's CAVE, `wild_rules.json` with `"evolve": false`). Scripts and texts in `src/hoenn_safari_classic.c` + `data/scripts/hoenn_safari_classic.inc` (not `hoenn_safari.inc`, which is 2.0 part 17's Route 121 exit). STEVEN's gate object is the WARDEN (sets `VAR_KANTO_SAFARI_ZONE_PROGRESS` 4 so HnS's stage triggers pass, gives the POKéBLOCK CASE); his EON TICKET comes with his MOSSDEEP letter once you're Kanto champion; BAOBA's quest asks for a Pokémon from each area and pays a keepsake. The Johto ENGINEERS' flag (`FLAG_SAFARI_ZONE_WEST_EXPANSION`) is set at new game and every gate visit.

- **HM gates** are CUT tree / ROCK SMASH objects, each on its own `FLAG_TEMP_n` (connected Safari maps keep temp flags until a warp, so two objects sharing one open together); the two pocket items use `HOENN_FLAGS_SPARE` + 0x23/0x24.
- **Species split:** the Kanto rares (CHANSEY, KANGASKHAN, SCYTHER, PINSIR, TAUROS, DRATINI…) are Kanto-only; the Johto Safari has rare Johto species instead (list in the doc). The CAVE pool is reached by steps up onto its north rim (41,20), metatile 0x3fd of `gTileset_WhirlIslands_Hns` (secondary tiles 266–269), a ledge path with ROCK SMASH rocks at (42,20)/(45,20), then SURF. `check_reach.py` lists the gated balls as unreachable: expected.
- **Testing:** poke var 0x4021 = 250 to stop encounters; surf with 8-frame presses.

## Hoenn's Safari Zone (1.0 part 17)

Route 121's entrance runs on HnS's Safari engine (`EnterSafariMode` gives 30 Safari Balls in the bag). It sets `FLAG_HOENN_IN_SAFARI_ZONE`; the shared exits in `data/scripts/safari_zone.inc` (retire, time up, out of balls, mid-battle) check it first and send you back to Route 121 (`data/scripts/hoenn_safari.inc`), before HnS's Kanto/Johto checks. Safari levels are part 15's band (48–55).
