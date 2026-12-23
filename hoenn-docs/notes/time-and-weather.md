# Weekdays, time, weather days and festivals

Read this for anything that depends on a weekday, a time of day, the week, or a route's special weather.

Main files: `src/hoenn_time.c` (weekday, week, night, weather days; its header explains the design), `src/hoenn_festivals.c`, `data/hoenn/weather_cycles.json`, `data/scripts/hoenn_weekday.inc`.

**Times of day in this build:** morning 6–10 AM, day 10 AM–6 PM, evening 6–7 PM, night 7 PM–6 AM (`include/constants/rtc.h`). Texts name the time of day, not the hours (`text-and-hints.md`).

## Weekday, week and night helpers (2.0 part 2)

`src/hoenn_time.c` (its header comment explains the design), vars and script constants in part 2's section of `include/constants/hoenn_events.h`.

- **Weekday:** `specialvar VAR_RESULT, GetDayOfWeek` returns `HOENN_SUNDAY` (0) … `HOENN_SATURDAY` (6); `special HoennBufferWeekdayName` puts "MONDAY" in STR_VAR_1. `GetDayOfWeek()` (`src/rtc.c`, one-line hook) adds `VAR_HOENN_WEEKDAY_OFFSET`, so the PokéGear radio follows it too. The day counter itself never moves.
  - **Set the day only with `HoennSetWeekday(weekday)`**: it lets a due weekly reset run first, then re-records the week, so changing the day is never a new week.
- **Weekly flags** reset when a new week starts (Sunday, `HOENN_WEEK_STARTS_ON`): `HoennUpdatePerWeek()` runs in `DoTimeBasedEvents` (`src/clock.c`, one-line hook) right after HnS's daily update, and stores week + 1 in `VAR_HOENN_WEEK_SEEN` (0 = not recorded yet, so a new game or upgraded 1.0 save doesn't reset). Like HnS's daily flags: time running backwards just re-records; going forward past a week start resets. Time checks only run once `FLAG_SYS_CLOCK_SET` is set (New Bark's wall clock scene); **debug saves from `mkbase.sh` don't have it**, so no daily or weekly reset happens there until you start the clock (debug menu prompt or `pt.start_clock`).
- **Nightly flags (41r, Bryan):** a night event's "knocked out tonight, back tomorrow night" daily flag goes in `sNightlyFlags` (`src/hoenn_flags.c`): `HoennClearDailyFlags` skips it at midnight, and `HoennUpdatePerNight()` (`src/hoenn_time.c`, one more hook line in `DoTimeBasedEvents`) clears it when a new night begins, counted noon to noon (`VAR_HOENN_NIGHT_SEEN` = night + 1). So a Pokémon knocked out at 11 PM is still gone at 1 AM and back from noon. In the list: Feebas, Chimecho, the trench guardians, Froslass, Sneasel, the Onix (gone and rumble), the sanctum mural, the AMPHAROS's berry, Jirachi, LAVENDER's music box.
  - **Add a new night event's daily flag there.**
  - **Testing:** `next_week` lands at midnight, so nightly flags clear only after `set_hour` past noon.
- **`HoennNightWeekday()`** (`src/hoenn_cipher.c`, declared in `hoenn.h`) is the weekday a night belongs to: at night before noon it returns the previous day, so a night (7 PM–6 AM) is one weekday. Use it, not `GetDayOfWeek()`, for anything weekly that happens at night.
- **Night weekdays:** `specialvar VAR_RESULT, HoennIsItNightWeekday` (`HoennIsItWeekday` on `HoennNightWeekday()`, `src/hoenn_time.c`) and `specialvar VAR_RESULT, HoennNightWeekday` are the script versions. The Clefairy dance (so Jirachi's white rock), the trench guardians and Zangoose vs. Seviper use them.

## Weekday content and the calendar (2.0 part 3)

Scripts in `data/scripts/hoenn_weekday.inc` (each section explains itself), flags in part 3's section of `include/constants/hoenn_events.h`.

- `specialvar VAR_RESULT, HoennIsItWeekday` (VAR_0x8004 = `HOENN_SUNDAY`…): TRUE if today is that day; puts **that** day's name in STR_VAR_1 either way. `special HoennSetWeekdayFromChoice` sets the weekday from a `MULTI_DAYS_OF_WEEK` answer in VAR_RESULT (EXIT/B leave it). `HOENN_WEEKDAY_COUNT` (7) is also that menu's EXIT index; `HOENN_TIME_NIGHT` is `gettimeofday`'s night value.
- **Weekday siblings** (Routes 29, 32, 36, 37, 40, Lake of Rage, Blackthorn): HnS's "guess my favorite day" riddle is gone. Their meet text names their day; on that day they say so and give the gift, any other day they say to come back then. The old riddle's Nope/Cancel labels are unused.
- **New Bark opening:** the clock scene (`NewBarkTown_PlayersHouse_2F_hns`, both triggers) calls `HoennSeek_EventScript_AskWeekdayAtStart` ("What day is it?", must pick a day; EXIT and B ask again). Emulator-tested on a real new game.
- **Every wall clock:** HnS lets you change the time at the wall clock in any Pokémon Center (its opening help window says so). All 33 wall clocks (26 Pokémon Centers, your New Bark room, Kurt's house, a Lake of Rage house, the Mt. Moon shop, the Melemele house, both Littleroot 2Fs) run `LittlerootTown_BrendansHouse_2F_EventScript_WallClock`, or its `MaysHouse` twin in May's house. A one-line hook in each of those two scripts (`data/scripts/players_house.inc`, after `setvar VAR_0x8004, MALE/FEMALE`, which picks the clock face's colors) jumps to `HoennSeek_EventScript_WallClock` once `FLAG_SET_WALL_CLOCK` is set: "The calendar says it's X. Change the day?", then HnS's clock view. NO, EXIT or B leave the day alone.
  - **Setting the time keeps the day count** (`HoennSetClockTime`, called by `Task_SetClock_Confirmed` in `src/wallclock.c`, Dec 22). Emerald's own code put it back to 0, which moved the weekday you had just picked. Choosing a day never starts a new week, but setting SATURDAY 11:59 PM and letting midnight pass does (`playthrough_fixes_run.py clock`). It doesn't mark the new day as seen either (only the opening's `StartWallClock` runs `InitTimeBasedEvents`), so a daily reset that's due in the BATTLE FRONTIER's CENTER, where no time checks run (`InPokemonCenter`), still comes once you're outside (`center`).
  - **`Special_ViewWallClock` returns with `CB2_ReturnToField`, which ends the script**, so nothing can follow it (`StartWallClock`, the setting screen, does continue the script).
  - **Debug saves** (`mkbase.sh`) skip the opening, so they start with offset 0 and without `FLAG_SET_WALL_CLOCK` (flag 615): set it before testing a wall clock, or you get Emerald's "The clock is stopped" scene.
- **Reset-clock screen** (title screen, B + Select + Left, `src/reset_rtc_screen.c`): only opens after a Mystery Event enables it (`CanResetRTC`, as in Emerald), so it has no weekday row (Bryan's call). When it does set the time, a one-line hook calls `HoennRecordWeekAfterClockReset()`: like HnS's `VarSet(VAR_DAYS, …)` there, the new week is recorded without a weekly reset, and the weekday moves with the day count.
- **Start menu:** the clock shows the weekday ("WED 9:33 PM"; `HoennWriteWeekdayAbbrev`, a hook in `ShowTimeWindow`); its window is 10 tiles wide on HnS (was 6).
- **Sweep:** the seven siblings were HnS's only weekday prompts (no other `MULTI_DAYS_OF_WEEK` or "what day" text).
- **Mt. Moon:** the eight Clefairy objects use `FLAG_HOENN_HIDE_CLEFAIRY_DANCE` instead of `FLAG_NIGHT_POKEMON`; the map's OnTransition shows them only on Monday nights (decided on arrival with `HoennIsItNightWeekday`, so Monday's night runs until dawn on Tuesday).
- **Union Cave B2F Lapras:** OnTransition shows it on Fridays unless `FLAG_HOENN_WEEKLY_LAPRAS_MET` (weekly) is set; catching or knocking it out sets it. HnS's Hall of Fame / Violet resets of `FLAG_HIDE_UNION_CAVE_LAPRAS` no longer matter.

## Bug-Catching Contest days (2.1.3)

Both gate attendants `call HoennSeek_EventScript_BugContestDay` (`specialvar HoennIsBugContestDay`, `src/hoenn_time.c`: TUE, THU, SAT, today's name in STR_VAR_1), and every way into the contest sets `FLAG_DAILY_BUG_CONTEST_COMPLETED`, which HnS checked but never set, so the contest could be replayed all day.

## Weather cycles (2.0 part 5, trimmed in 17r)

50 maps today (Bryan, 17r: only where the weather fits: coasts, seas, lakes, mountains, Route 33, Routes 10/120's storms, Emerald's 119/123). `data/hoenn/weather_cycles.json` → `tools/hoenn/gen_hoenn_weather.py` → `src/data/hoenn_weather_cycles.h`, included as `sWeatherCycleMaps` in `src/hoenn_time.c` (`{map, special weather, offset, emerald}`). Re-run the generator after editing the JSON.

- Hooks: `SetSavedWeatherFromCurrMapHeader` (`src/field_weather_effect.c`) passes the header weather through `HoennCycleMapWeather()`, and `DoCoordEventWeather` (`src/coord_event_weather.c`) returns early when `HoennCycleIgnoresWeatherZones()`. Route 120's OnTransition (`Route120_EventScript_SetWeather`, picks weather by position) skips itself on the storm day.
  - **A map script that runs `setweather` on a cycle map needs the same check** (`specialvar VAR_RESULT, HoennIsSpecialWeatherHere`).
- Routes 119/123 are `emerald` entries: their zones run Emerald's own cycle, the table only answers "is today special here".
- **Weather:** `specialvar VAR_RESULT, HoennIsSpecialWeatherHere`, or `setvar VAR_0x8004, MAP_ROUTE120` + `HoennIsSpecialWeatherOn`: TRUE on a cycle map's special day, `(weatherCycleStage + offset) % 4 == HOENN_SPECIAL_WEATHER_STAGE` (2).
  - **Emerald's cycles live in coord-event weather zones (Route 119/123 headers say SUNNY)**, so the cycle maps are a table, `sWeatherCycleMaps` (generated, see above). `HoennGetWeatherCycleStage` returns the raw stage.
- **Testing:** `e.set_weather_stage(s, out, stage)` then warp; `e.weather(s)` reads `gSaveBlock1Ptr->weather` (+0x32, asserted). Warping onto a weather-zone tile runs that zone, so pick the tile with care. Mon objects' palette tag is `species + OBJ_EVENT_MON` plus the shiny (bit 13) and female (bit 12) bits: compare the tag with the whole graphicsId.

## Hoenn's night lights (Dec 23)

Windows, glass doors and street lamps glow in the evening, at night and in the early morning, as HnS's do in Johto and Kanto. `data/hoenn/night_lights.json` says what's lit, and `gen_hoenn_night_lights.py` writes the tilesets from it. Its header explains both engine tricks (`.pla` files and `swapPalettes`) and every key.

- **A colour glows, not a tile.** Anything else drawn with that colour of that palette lights up too: ROUTE 104's pond shared its blue with the POKéMON CENTER's door. So after adding a block or a map with a Hoenn tileset, look at it at night. General's palettes 1 and 5, colours 9 and 10, are always lit.
- **Dark on purpose:** houses without glass (FORTREE, PACIFIDLOG), BATTLE TENT canvas, awnings, umbrellas, the CONTEST HALL's trim, LAVARIDGE's spring, the cable cars' roof windows.
- **Halos** are `OBJ_EVENT_GFX_SMALL_LIGHT_HNS` objects. RUSTBORO's 17 posts have light type 6 (`LIGHT_TYPE_HOENN_LAMP`), Johto's type 3 but 8 pixels lower. The generator finds the posts by their block, so don't place them by hand.
- **Test:** `tools/hoenn/emu/night_lights.py 22 OUT.png` photographs every kind of light beside Johto's and Kanto's; `walk` does doors, the menu and map edges. By day nothing may change: the generator stops if a step would swap one colour for another.

## Festival days (2.3 P6)

*2.3 P6, Bryan: "definitely"*

`src/hoenn_festivals.c` (its header has the schedule), scripts and texts in `data/scripts/hoenn_festivals.inc`. GOLDENROD's market (SAT/SUN 6 AM–6 PM, a merchant at (46,30) with a mart of held items and other regions' snacks), ECRUTEAK's dance (FRI 6 PM to dawn, three KIMONO GIRLS at (35–37,43); the lead warms your lead Pokémon's friendship by 20 once a week, `FLAG_HOENN_WEEKLY_FESTIVAL_DANCE`), MT. PYRE's lantern night (MON night, the keeper at (27,9) gives CLEANSE TAG / SPELL TAG / DUSK STONE / REAPER CLOTH by `VAR_HOENN_WEEK_SEEN % 4`, `FLAG_HOENN_WEEKLY_FESTIVAL_LANTERN`; two `SMALL_LIGHT_HNS` objects glow on the urns at (21,8)/(25,8)) and SLATEPORT's fish market (TUE/THU/SAT 6–10 AM, a mart of water items at (35,13)). Night festivals count `HoennNightWeekday()`. Every festival's objects share one hide flag (`FLAG_HOENN_FESTIVAL_HIDE_*`) that `HoennUpdateFestivals()` sets on every map load (end of `HoennUpdateLeaderWeekends`, after RYAN); scripts check `specialvar HoennFestivalOn` again before selling or giving.

- **Screen budget:** ECRUTEAK's theater screen and SLATEPORT's seafront were full (`check_screens.py`), so the dancers stand on the tiles of HnS's lass and her EEVEE, who take `FLAG_HOENN_FESTIVAL_AWAY_DANCE` (set while the dance is on), and the fish market is Emerald's TY and GABBY objects (hidden for good after the story; local IDs kept for their dead scene). IDs: shared 2.1 flags +0x0A–0x0F and +0x38–0x3B, 2.1 lane B weekly +0/+1 (2.1's weekly spare belongs to 2.2), call `HOENN_CALL_FESTIVALS` 139 (Brendan, once you've visited SLATEPORT), journal heard flags 101–104 (`FESTIVAL_MARKET/DANCE` on the Johto page, `_LANTERNS/_FISH` on Hoenn's, all with a `when`), hint lines `STORY_FESTIVAL_*` on the GOLDENROD, ECRUTEAK, SLATEPORT and LILYCOVE Pokémon Center hint NPCs, and the radio segment `FESTIVALS` on PLACES AND PEOPLE (`HoennRadioFestivals`, sets the heard flags of the festivals it reads out).
- **Testing:** `set_weekday` + `set_hour`, then warp; merchant talk from (46,31) facing up, lead dancer from (38,43) facing left, keeper from (26,9) facing right, fishmonger from (35,14) facing up.

## Debug menu: time and weather

Utilities → "H&S time & weather…" (`data/scripts/hoenn_debug.inc`): a status box (weekday, time, offset, week, weather stage, special/normal/no cycle here) and SET WEEKDAY, SET HOUR, NEXT WEEK (midnight on the next Sunday: daily + weekly resets run), WEATHER +1 (changes a cycle map's weather on the spot). Time changes reload the map in place (`HoennDebugReloadMap`). Works with the real clock and the fake RTC option. If the clock was never set it offers to start it.
