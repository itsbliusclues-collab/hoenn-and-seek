# Vs. Seeker instead of rematch calls (feasibility, Dec 17 2026)

Status: **part 1 (the engine) built Dec 18** (CLAUDE.md, 2.3 notes, "Vs. Seeker, part 1"); parts 2–5 not started, and nothing gives the Seeker until part 2. Before that: **study only.** Revised Dec 17 after Aidan's notes: ETHAN or LYRA gives it, it upgrades through rematch wins (trainer reputation), not technology, and trainer calls become news about the caller's own area. Claude Doc: https://claude.ai/artifact/2kn7yyeyQt1tVryeLXjABL (this file is its export).


## Short answer

Feasible, and cheaper than it sounds: the Vs. Seeker is already in our codebase (`src/vs_seeker.c`, the item, the field effect, the save fields), switched off by one config line. Turning it on is about 2 small parts of code; making it feel like part of the world is 2 to 3 more parts of scripts and text.

- **No save layout change.** The step counter and the “wants a rematch” bytes already sit in SaveBlock1 (`trainerRematchStepCounter`, `trainerRematches[100]`). Old saves keep working; old phone registrations just stop mattering.
- **No new art needed.** The use animation borrows the player’s field-move pose, which ETHAN and LYRA (Gold/Kris sprites) already have. A proper “holding it up” pose and a new item icon are optional extras, mockups first.
- **The phone stays, and gets more useful.** Trainer calls stop asking for rematches. Instead they tell you what is going on near the caller: a swarm on their route, a festival in their town, something odd they keep seeing. All 100 story and event calls (BRENDAN & MAY, ELM, the neighbor, MOM, the weekend and medium calls) keep ringing as they are.
- **Six things in the stock code need fixing for Hoenn & Seek** (next sections): it picks rematch teams by Emerald story flags, it truncates trainer IDs into one byte, it refuses to work in caves, HnS’s own “255 steps on a route” call still arms rematches, WALLY’s special slot, and trainers who can never rematch show a no.

## How rematch calls work today

A rematch only happens after the trainer phones you, and 77 trainers can do it.

| Group | Count | Where it lives | Notes |
| --- | --- | --- | --- |
| Johto and Kanto phone trainers (JOEY, WADE, LIZ, ...) | 40 | HnS rows of `gRematchTable` (`src/battle_setup.c`), hand-written map scripts | Up to 5 teams each; 9 of them also phone about a gift (berries, stones, NUGGET, PP UP) |
| Hoenn phone trainers (ROSE, ETHAN, DIANA, ...) | 36 | Generated: `hoenn_rematches.h`, `hoenn_trainers.inc` | One fully evolved team, scaled to the gym-ace level |
| WALLY | 1 | Special slot, `src/hoenn_phone.c` | Arms his rematch on half his calls |

The chain for one trainer:

1. You beat them once; they give you their number (`register_matchcall`, a registered flag per rematch slot).
2. From 3 badges (`OW_REMATCH_BADGE_COUNT`), a rematch gets armed two ways: Emerald’s random check on map load (31% per registered trainer on that map), or HnS’s route counter, where 255 steps on one map makes a registered trainer there phone you with a battle request (`HnsUpdateRouteStepCounter`, `src/match_call.c`).
3. Talking to them runs `trainerbattle_rematch`, and HnS picks the team by badges: the highest stage whose top level fits under the badge ceiling (`GetMaxRematchStageForBadges`, 25 at 3 badges up to 67 at 15, no limit after the Kanto champion).

Two side effects matter for the switch. Turning calls off in OPTIONS also turns rematches off today, since the route counter stops. And the slot enum can’t grow, because each slot’s registered flag is at a fixed offset (CLAUDE.md, part 16c).

## What the built-in Vs. Seeker gives us, and what breaks

Setting `I_VS_SEEKER_CHARGING` (`include/config/item.h`) to a free flag turns the whole thing on. Out of the box it already does most of the job:

- Use it from the bag or SELECT. Every trainer within 7 tiles across and 5 up or down reacts: `!!` and a spin means they want a rematch, `X` means not today, `!` means you haven’t fought them yet. Each trainer has a 31% chance.
- It recharges over 100 steps and tells you how many are left. Leaving the map clears every “wants a rematch” state.
- A trainer who wants a rematch walks up to you when you’re in their sight, like a first battle.
- All 77 of our rematch scripts start with `trainerbattle_single`, which is what the Seeker reads to find the trainer (checked JOEY on Route 30 and the generated ROSE script). None needs a `vsseeker_rematchid` line.
- Once you hold it, Emerald’s random map-load rematch check already turns itself off.

What needs fixing for our game:

| Problem | Cause | Fix |
| --- | --- | --- |
| Wrong rematch team, and an out-of-bounds read | `GetRematchTrainerIdVSSeeker` counts Emerald story flags (LAVARIDGE visited, FORTREE visited, game clear, METEOR FALLS STEVEN), so it is usually 0, then reads `trainerIds[-1]` | Return a plain “yes” and let our existing badge-gated picker choose the team when the battle starts |
| Rematch states lost or stuck | The rematch byte (`trainerRematches`, u8) stores the full trainer ID. Hoenn IDs are 653 to 909, so they wrap; 768 wraps to 0 (“no rematch”), and the after-battle clear never matches any ID over 255 | Store 1 as the marker |
| Doesn’t work in caves | It only works outdoors plus a list of Emerald gyms and the Safari Zone. METEOR FALLS 1F, VICTORY ROAD 1F and both ABANDONED SHIP rooms are cave maps with rematch trainers | Also allow cave and ship maps (`MAP_TYPE_UNDERGROUND`); buildings stay off |
| Calls still arm rematches | HnS’s 255-step route call (`HnsUpdateRouteStepCounter`) and WALLY’s calls don’t check for the Seeker | Remove rematch arming from both; see Decisions for chit-chat and gift calls |
| WALLY breaks | He is a special slot, so the Seeker would hand him a gym leader level | Rematch him by talking, like the leaders, at Birch’s lab |
| 1,440 other trainers say no | Only trainers in the rematch table can ever say yes; everyone else shows `X` | Show no reaction for them instead of `X`, or grow the roster (Decisions) |

## Making it part of the world

The frame (revised Dec 17 after Aidan’s notes): your childhood friend hands it to you, and it gets better because of who you are, not because of a software update. Trainers answer the signal because they remember battling you, and the more of them you beat again, the more of them are watching for it.

### LYRA (or ETHAN) gives it, your reputation grows it

LYRA for a boy player, ETHAN for a girl player, as everywhere else.

| When | Where | What happens |
| --- | --- | --- |
| WHITNEY’s badge (3 Johto badges), the moment rematches unlock today | A new walk-up just outside GOLDENROD GYM, the same kind as OLIVINE’s and BLACKTHORN’s (they spot you, walk over, talk, walk off) | As ELM’s field researcher they have been tracking down trainers to interview, and an old trainer on ROUTE 34 lent them a Vs. Seeker to call people back. “You’re the one beating everybody. You need this more than I do.” They show you once: the ROUTE 34 trainers you’ve beaten answer. A save already past GOLDENROD gets the walk-up on its next visit there. |
| Rematch wins add up (see the next table) | Anywhere | No new parts, no lab: the signal reaches further and trainers answer faster because your name gets around. ETHAN or LYRA calls at the first milestone (“Trainers on ROUTE 32 keep asking me about you”). |
| Hoenn arrival | The first Hoenn rematch trainer you beat | Hoenn’s trainers already know the signal (“Everybody in KANTO uses those”). BRENDAN or MAY mention it once in a call. No DEVON, no SILPH. |

**How it gets better: trainer reputation.** One counter of rematches won, plus a bit per rematch trainer for “beaten in a rematch at least once”.

| Milestone | What changes | Why, in the world |
| --- | --- | --- |
| Start | 100 steps to recharge, each trainer answers 31% of the time (the stock values) | They half remember you |
| 10 rematches won | 75 steps | Word gets around; trainers keep an eye out for your signal |
| 25 rematches won | 50 steps, answer chance 50% | You have a name now; people want a shot at you |
| 50 rematches won | Trainers who want a rematch spot you from 2 tiles further away | They come looking for you |
| Every rematch trainer on one route beaten in a rematch | That route’s trainers always answer | That route is “yours”: they treat you as the regular to beat |

The journal can show your reputation on its JOHTO, KANTO and HOENN pages (“Rematches won: 18. Next: 25”), so the progress is visible without a menu.

### Trainers who know about it

- **Their after-battle lines change.** “Here’s my number” becomes “Got a Vs. Seeker? Ping me next time you’re through.” 40 Johto scripts by hand; the 36 Hoenn texts come from the generator.
- **Training days, from HGSS.** Each rematch trainer gets a day and time of day (JOEY: Monday mornings). On their day they always answer the Seeker; other days it’s the usual 31%. The journal’s TODAY tab lists who is training where, so the world has a rhythm you can plan around. This follows the evening-from-6-PM rule, no hours named.
- **Gifts in person.** The 9 trainers who used to phone about a gift (WADE’s berries, ALAN’s stones, DEREK’s NUGGET, KENJI’s PP UP...) show a `!` when the Seeker pings them, and hand it over when you talk to them, with their old “found something” line.
- **Old small talk survives as dialogue.** Each trainer’s current phone small talk (2 to 3 lines) becomes what they say after a rematch, so none of that writing is lost; their calls get the new area news below instead.

### Calls that tell you about the world

Trainers keep calling (the same timed random call HnS uses now), but what they say is news from **their own patch of the world**, not yours. JOEY on ROUTE 30 talks about ROUTE 30, CHERRYGROVE and the routes next to it, wherever you happen to be. So a call from someone you beat hours ago can send you back to where they live.

Each call picks the first topic that has something to say near the caller:

| Topic | Source (already in the game) | Example |
| --- | --- | --- |
| An event near them you haven’t heard of | The journal (`journal.json`), with a new `near` list of map folders per entry | “Every MONDAY night there’s weird music from the top of MT. MOON. My brother swears it’s CLEFAIRY.” The call marks that journal entry as heard, so trainers become a way to discover events. |
| Today’s swarm, if it’s near them | The daily swarm (`hoenn_swarm.c`), only in regions you’ve reached | “ROUTE 35 is crawling with YANMA today. I’ve never seen so many.” |
| A festival in their town this week | The festivals (`hoenn_festivals.c`) | “GOLDENROD’s market is on this weekend. They sell snacks from HOENN!” |
| Special weather coming to their route | The weather cycles and forecasts | “Big storm on ROUTE 120 tomorrow night. Stay out of the grass, I mean it.” |
| A leader spending the weekend nearby | The leaders’ weekend spots | “WHITNEY was at MOOMOO FARM last SATURDAY, just hanging out with the MILTANK.” |
| An OFFICER JENNY case in their city | The JENNY cases | “There’s a police officer in AZALEA asking everyone about a missing SLOWPOKE.” |
| Nothing near them | Their old small talk | As today |

How “near” is decided: the caller’s home map (from the rematch table), the maps connected to it, and the maps connected to those (two steps). A generator writes that list per trainer, so nothing is guessed at runtime.

Rules that keep it honest:

- A trainer never tells you about a region you haven’t reached yet, or an event you have already found.
- The same topic doesn’t come up twice in a row from different callers.
- Lines are short templates per topic in a few voices by trainer class (youngster, lass, hiker, fisher, and so on), with the place and the Pokémon filled in; journal entries get one written “call” line each.
- Gift trainers (WADE’s berries and the rest) hand their gift over in person once the Seeker pings them, so their calls are news too.
- No call asks for a rematch any more.

### Small touches around it

- SILVER scoffs at it once (“I don’t need a gadget to find someone worth beating”).
- A POKéMON CENTER NPC or two talk about trainers answering each other’s signals, and once your reputation is up, about you.
- WALLY rematches you by talking at Birch’s lab (“I don’t need a signal, I’ll always battle you”), like the leaders.
- Friend trainers (BRIDGETTE, AIDAN, BROCK) and the leaders’ weekend spots keep their in-person rematches and could also answer the Seeker later.
- Optional art: a hold-it-up player pose and a new item icon, mockups first. Without them it uses the field-move pose.

## Build plan

Five parts, each ending with our usual deliverables (release and debug builds, the size row in CLAUDE.md, an emulator screenshot grid, the debug .ups, docs, a PR into `hoenn`). Part 1 alone already replaces the calls; 2 to 4 make it feel native.

1. **Engine (code only, small). Done: PR #351, Dec 18; its CLAUDE.md note (2.3 notes, "Vs. Seeker, part 1") is the reference.** Turn the Seeker on with one free flag. Fix the four problems above: our badge-gated team picker, a 1-byte marker, caves and the ship, no rematch arming from the route call or WALLY’s calls. Trainers outside the rematch table show no reaction. Test in the emulator on JOEY (Route 30), ROSE (Route 118) and NICOLAS (METEOR FALLS), plus an old save loaded into the new build.
2. **Getting it, and your reputation.** ETHAN or LYRA’s GOLDENROD walk-up (any save with 3 badges or more), the rematch-win counter and milestones, route reputation, the reputation line in the journal, ETHAN or LYRA’s milestone call, BRENDAN or MAY’s Hoenn line, SILVER’s line, NPC lines, WALLY’s talk rematch at Birch’s lab.
3. **Trainer text.** 76 “here’s my number” lines rewritten, phone small talk moved to after-rematch lines, the 9 gift trainers handing items over in person. The Hoenn half is a generator change (`gen_hoenn_trainers.py`, `phone_texts.json`).
4. **Training days.** A day and time of day per trainer (a small table in `data/hoenn/`), 100% on their day, and TODAY rows in the journal.
5. **Area-news calls.** A `near` list on journal entries plus one call line each, a generator for each trainer’s nearby maps, the topic picker (event, swarm, festival, weather, weekend leader, JENNY case, old small talk), the topic templates in a few voices. A call that names a journal entry marks it heard.

Optional: a hold-it-up player pose and a new item icon, mockups first.

Cost and risk:

- **ROM:** small; a few hundred bytes of code and a few KB of text. The release ROM has 7,353 KB free (Dec 16 merge).
- **Save:** no layout change. Old saves keep their registered flags, which do nothing afterwards.
- **Flags:** one for the Seeker’s charge state, about 77 “beaten in a rematch” bits, a handful for the scenes, and one var for the win counter, from a lane range.
- **Test watch item:** the Seeker freezes trainers on screen while it scans, so check that it can’t start mid-cutscene or while a follower walks.

## Old saves (Dec 18, Aidan asked; the build is in another thread)

Aidan picked the walk-up outside GOLDENROD GYM and asked that it never stack with another event there.

- **No save layout change, no save version bump.** The step counter and `trainerRematches[100]` already exist in SaveBlock1. The Seeker's charge flag, the reputation counter and the "beaten in a rematch" bits come from unused lane ranges, so on an old save they read 0.
- **Clear the old rematch bytes once.** The old code stored truncated trainer IDs in `trainerRematches`, so an old save can carry stale "wants a rematch" states. Clear the array on the first map load of the new build, using a one-time flag. That way no bump is needed.
- **Getting the Seeker on a save that is already past GOLDENROD.** The walk-up arms whenever you have 3 or more Johto badges and no Vs. Seeker, so it plays on your next visit to GOLDENROD. That holds even after 16 badges, when ETHAN or LYRA has stayed on as OAK's aide: they're "visiting home". A save already in KANTO or HOENN gets it the next time it passes through GOLDENROD.
- **Reputation starts at 0 on old saves.** Nothing recorded past rematch wins. Saves keep every trainer's first-battle flag, so the Seeker works on everyone already beaten.
- **Registered phone numbers stay.** The contact list is unchanged, and the old registration flags still decide who can call. Calls just carry area news instead of rematch requests.
- **A rematch armed by an old call** is lost once the bytes are cleared. The Seeker finds it again on its first use.
- **Stacking:** the walk-up object, and the trigger or sight tiles it walks over, have to pass `tools/hoenn/check_stacking.py`. `regen_all.sh` runs it. GOLDENROD already has the market festival, JENNY's takeover standoff, WHITNEY's chain and the GYM's own scenes. If any of those can be out on the walk-up's tile, move the walk-up, or make its arm script skip while the other is on (for example `HoennGoldenrodTakeover`), rather than adding a `stack_exceptions.json` entry. Test it in the emulator during the takeover and on a market weekend.

## Notes for the builder (Dec 19, for parts 2 to 5)

Part 1 is merged (#351). Things that are easy to get wrong in the rest:

- **The marker is 1, not a trainer ID.** Part 1 stores `VSSEEKER_REMATCH_MARK` in `trainerRematches[]` and every check reads "nonzero". Anything new (reputation, route reputation, the one-time clear) must keep that and index by rematch table slot.
- **The one-time clear on old saves** must skip the special slots, as part 1's clear does, or WALLY's phone-armed rematch is lost before part 2 moves him to a talk rematch. Do the clear and the WALLY change in the same part.
- **IDs:** the shared 2.3 spare flags have +0x05 to +0x3F left (59), too few for 77 "beaten in a rematch" bits. Keep them as a bitfield in `HOENN_23_VARS_SPARE` (5 vars hold 80 bits), indexed by `REMATCH_*` slot. Slots never move (the enum can't grow, CLAUDE.md part 16c), so bits stay valid across regenerations. The win counter is one more var. Scene flags come from the shared spare.
- **Count a win, not a battle:** only a won rematch adds to reputation (a loss or a forfeit doesn't), and only once per armed rematch.
- **The walk-up:** use `hoenn_neighbor_towns.inc`'s pattern (`OBJ_EVENT_GFX_VAR_E`, `NeighborSetGfx`, `NeighborSpeaker`, sight 4, `HoennNeighborLeaveDir`), but with a **new flag**: GOLDENROD's old town id is retired (`HOENN_NEIGHBOR_TOWN_RETIRED_2`) and saves can have its flag set. Arm it with 3+ Johto badges, their number (`FLAG_HOENN_NEIGHBOR_PHONE_*`) and no Seeker in the bag. GOLDENROD had no map scripts before 2.3, so check its ON_TRANSITION order against the takeover, the market and JENNY's standoff.
- **Never stacked:** the object and its sight tiles must pass `check_stacking.py` and `check_screens.py` (GOLDENROD's street is near its palette and tile budgets: baseline 748 tiles). Skip the walk-up while `HoennGoldenrodTakeover()` is on and keep it clear of the market merchant (46,30) and JENNY's standoff (24,22). Test it during the takeover and on a SATURDAY.
- **The key item:** add `ITEM_VS_SEEKER` to `key_item_audit.py`'s lists. `regen_all.sh` fails once the pocket bound is within 5 of 80.
- **Calls and the journal:** today a hint line, rumor or call feeds one journal entry only (`gen_hoenn_journal.py` checks it), and `HoennJournalHeardCall` takes a call ID. Area-news calls name many entries, so give `HoennJournalHeardCall` the entry instead and relax the check for news calls only. Swarms and forecasts already skip regions you haven't reached (`HoennMapRegionReached`): news must too, and must never name an event you can't reach yet. Entry ids are u8 and heard flags stop at 255, so leave room for the region content plan (PR #353).
- **Phone text rules:** Hoenn trainer text comes from `phone_texts.json` through `gen_hoenn_trainers.py` (wrapped at 26 columns). Johto and Kanto text is HnS's match-call text. Every line says how the caller knows. The dialogue pass rules apply (`…`, capitals for weekdays and places, okay). `text_audit.py` must pass.
- **Freeze watch item:** the Seeker stops trainers on screen while it scans, so check it can't run during a cutscene, while a follower walks, or while a PANGEA vignette or a JENNY lead walks off.
- **Every part:** `regen_all.sh --check`, `check_reach.py`, `vs_seeker_run.py` plus a test of the new scenes (one emulator test at a time; retries wait a different number of frames because the answer is `Random()`), a size row in the 2.3 table, CLAUDE.md notes, untested items in `playtest-checklist.md`.

## Decisions for Aidan

Each has a recommendation; building can start on part 1 with these defaults.

1. **Trainer small-talk calls (decided Dec 17, Aidan):** keep them, but as news about what’s happening near the caller (events, swarms, festivals, weather, leaders, JENNY cases). Rematch requests go away.
2. **Who gives it, and how it upgrades (decided Dec 17, Aidan):** ETHAN or LYRA gives it; upgrades come from battling trainers, not technology. Still open: where exactly (recommended: a walk-up outside GOLDENROD GYM after WHITNEY), and the milestone numbers (recommended 10 / 25 / 50 rematch wins plus route reputation).
3. **Which trainers answer?** Recommended for now: the 77 that already have rematch teams. Growing the roster is possible: the save has room for about 10 more rematch slots without a layout change, and more needs a new save scheme. Kanto has no phone trainers today, so a SAFFRON upgrade that adds Kanto trainers is the natural place to grow it.
4. **Training days (part 4): in or out?** Recommended: in, because it gives the journal’s TODAY tab something to say every day and brings back HGSS’s rhythm without the phone.
