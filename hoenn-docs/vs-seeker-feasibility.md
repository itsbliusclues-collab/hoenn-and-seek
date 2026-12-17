# Vs. Seeker instead of rematch calls (feasibility, Dec 17 2026)

Status: **study only, nothing built.** Aidan asked what replacing trainer
rematch calls with a Vs. Seeker would look like and how to make it part of the
world. Full write-up (Claude Doc):
https://claude.ai/artifact/2kn7yyeyQt1tVryeLXjABL

## Findings

- The expansion's Vs. Seeker is already in the tree (`src/vs_seeker.c`,
  `ITEM_VS_SEEKER`, `FLDEFF_USE_VS_SEEKER`), off because
  `I_VS_SEEKER_CHARGING` is 0 (`include/config/item.h`). Its value must be a
  free flag.
- No save layout change: `trainerRematchStepCounter` and
  `trainerRematches[MAX_REMATCH_ENTRIES]` (100, 90 used) are already in SaveBlock1.
- The use animation borrows the player's field-move pose (Gold/Kris have it).
- 77 trainers can rematch today: 40 Johto/Kanto HnS rows, 36 Hoenn generated
  rows, WALLY (special slot). All 77 scripts start with `trainerbattle_single`,
  so the Seeker finds them without `vsseeker_rematchid`.
- Must fix before turning it on:
  1. `GetRematchTrainerIdVSSeeker` counts Emerald story flags (usually 0) and
     then reads `trainerIds[-1]`. Return a marker and let HnS's
     `GetRematchTrainerIdFromTable` (badge ceiling) pick the team.
  2. `trainerRematches` is u8 but the Seeker stores the trainer ID: Hoenn IDs
     653–909 wrap (768 → 0), and `ClearCurrentTrainerWantRematchVsSeeker`
     never matches an ID over 255. Store 1.
  3. `IsValidLocationForVsSeeker` (`src/item_use.c`) allows outdoors + Emerald
     gyms only; METEOR FALLS 1F 2R, VICTORY ROAD 1F and both ABANDONED SHIP
     rooms are `MAP_TYPE_UNDERGROUND` maps with rematch trainers.
  4. `HnsUpdateRouteStepCounter` (`src/match_call.c`) and WALLY's calls
     (`src/hoenn_phone.c`) still arm rematches; Emerald's
     `UpdateRandomTrainerRematches` already stops when the bag has the Seeker.
  5. WALLY's special slot would get a gym-leader level: rematch him by talking
     (Birch's lab), like the leaders.
  6. Trainers outside the rematch table show `X`; show no reaction instead.
- Today, turning calls off in OPTIONS (`disableMatchCall`) also turns rematches
  off (the route counter stops). The Seeker removes that link.

## Proposed design (awaiting Aidan)

- SILPH CO. field tester gives a trial unit in the GOLDENROD POKéMON CENTER at
  3 badges (when rematches unlock, `OW_REMATCH_BADGE_COUNT`); SAFFRON SILPH
  upgrades the charge (100 → ~60 steps); DEVON in RUSTBORO licensed it for Hoenn.
- Register lines become "ping me with your Vs. Seeker"; phone small talk moves
  to after-rematch lines; the 9 gift trainers hand items over in person.
- Training days (HGSS style): 100% answer on the trainer's day/time, 31% other
  days, listed on the journal's TODAY tab.
- Story and event calls (100 `HOENN_CALL_*`) stay.

## Parts if approved

1. Engine (fixes 1–6, one flag, emulator test on JOEY / ROSE / NICOLAS + an old save).
2. Giver scenes and world lines (SILPH, SAFFRON, DEVON, SILVER, radio, WALLY).
3. Trainer text (40 hand scripts, Hoenn via `gen_hoenn_trainers.py`).
4. Training days + journal rows.

Open decisions: remove small-talk calls too (rec. yes); giver (rec. SILPH
tester, alt. JOEY); roster (rec. the 77 now, ~10 spare slots without a save
change); training days (rec. in).
