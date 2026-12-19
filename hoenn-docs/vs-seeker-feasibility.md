# Vs. Seeker instead of rematch calls (feasibility, Dec 17 2026)

Status: **all five parts built**: 1 (the engine, Dec 18), 2 (getting it and your reputation), 3 (trainer text), 4 (training days) and 5 (area-news calls), all Dec 19 (CLAUDE.md, 2.3 notes, "Vs. Seeker, part 1" to "part 5"). Before that: **study only.** Revised Dec 17 after Aidan's notes: ETHAN or LYRA gives it, it upgrades through rematch wins (trainer reputation), not technology, and trainer calls become news about the caller's own area. Claude Doc: https://claude.ai/artifact/2kn7yyeyQt1tVryeLXjABL (this file is its export).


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
| Johto and Kanto phone trainers (JOEY, WADE, LIZ, ...; KANTO has 12 of them, ROUTES 2 and 12–20) | 40 | HnS rows of `gRematchTable` (`src/battle_setup.c`), hand-written map scripts | Up to 5 teams each; 9 of them also phone about a gift (berries, stones, NUGGET, PP UP) |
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
2. **Getting it, and your reputation. Done: Dec 19 (CLAUDE.md, 2.3 notes, "Vs. Seeker, part 2").** ETHAN or LYRA’s GOLDENROD walk-up (any save with 3 badges or more), the rematch-win counter and milestones, route reputation, the reputation line in the journal, ETHAN or LYRA’s milestone call, BRENDAN or MAY’s Hoenn line, SILVER’s line, NPC lines, WALLY’s talk rematch at Birch’s lab.
3. **Trainer text. Done: Dec 19 (CLAUDE.md, 2.3 notes, "Vs. Seeker, part 3").** Checked first: no “here’s my number” line promised a rematch call (26 mention swapping numbers, the rest “let’s battle again”), and calls stay, so nothing was rewritten. Instead: a VS. SEEKER line after the registration if you hold it (76, `data/hoenn/seeker_talk.json`), the phone small talk (about 180 lines, phone openings cut) said in person after a rematch in turn with the after-rematch line, and the 9 gift trainers’ gifts in person (1 in 4 answers, a heart). Calls keep their small talk until part 5.
4. **Training days. Done: Dec 19 (CLAUDE.md, 2.3 notes, "Vs. Seeker, part 4").** A day and time of day per trainer (`"train"` in `data/hoenn/seeker_talk.json`, not a separate table): morning, day (which also covers the 6–7 PM evening) or night, never two trainers of one map on the same day, kids never at night, at most 4 per day and time. On their day they always answer. While you hold the Seeker, TODAY shows a row per time of day someone you can rematch trains (who and where). Each trainer also says their day in their small talk, and ETHAN or LYRA's how-to and the journal's VS. SEEKER entry mention it. Not HGSS's own days: I didn't have them reliably, so these are a fresh spread (JOEY is SATURDAY morning).
5. **Area-news calls. Done: Dec 19 (CLAUDE.md, 2.3 notes, "Vs. Seeker, part 5").** Built with two changes from this plan: an entry's place comes from the place names in its own rumor (hand `places` where it names none), and the call reads that rumor between an opener and a closer in the caller's voice, instead of a new call line per entry (so the journal and the news never disagree, and new entries need nothing). Entries no hint line feeds (heard from their own scene) are only news where `seeker_news.json` gives them a gate. 125 of 207 entries can be news; `hoenn-docs/seeker-news.md` lists them. Original plan: a `near` list on journal entries plus one call line each, a generator for each trainer’s nearby maps, the topic picker (event, swarm, festival, weather, weekend leader, JENNY case, old small talk), the topic templates in a few voices. A call that names a journal entry marks it heard.

Optional: a hold-it-up player pose and a new item icon, mockups first.

Cost and risk:

- **ROM:** small; a few hundred bytes of code and a few KB of text. The release ROM has 7,353 KB free (Dec 16 merge).
- **Save:** no layout change. Old saves keep their registered flags, which do nothing afterwards.
- **Flags:** one for the Seeker’s charge state, about 77 “beaten in a rematch” bits, a handful for the scenes, and one var for the win counter, from a lane range.
- **Test watch item:** the Seeker freezes trainers on screen while it scans, so check that it can’t start mid-cutscene or while a follower walks.

## Old saves (Dec 18, Aidan asked; the build is in another thread)

Aidan picked the walk-up outside GOLDENROD GYM and asked that it never stack with another event there.

- **No save layout change, no save version bump.** The step counter and `trainerRematches[100]` already exist in SaveBlock1. The Seeker's charge flag, the reputation counter and the "beaten in a rematch" bits come from unused lane ranges, so on an old save they read 0.
- **Don't clear the old rematch bytes (checked Dec 19).** No released build ever ran the Seeker (`I_VS_SEEKER_CHARGING` was 0 until #351), so nothing wrote truncated trainer IDs. The only writer was the phone (`SetRematchIdForTrainer`, `src/battle_setup.c`), which stores the rematch tier, 1 to 5, and part 1 reads any nonzero byte as "wants a rematch". An old save's bytes are real phone-armed rematches, and part 1 already honours them.
- **Getting the Seeker on a save that is already past GOLDENROD.** The walk-up arms whenever you have 3 or more Johto badges and no Vs. Seeker, so it plays on your next visit to GOLDENROD. That holds even after 16 badges, when ETHAN or LYRA has stayed on as OAK's aide: they're "visiting home". A save already in KANTO or HOENN gets it the next time it passes through GOLDENROD.
- **Reputation starts at 0 on old saves.** Nothing recorded past rematch wins. Saves keep every trainer's first-battle flag, so the Seeker works on everyone already beaten.
- **Registered phone numbers stay.** The contact list is unchanged, and the old registration flags still decide who can call. Calls just carry area news instead of rematch requests.
- **A rematch armed by an old call** stays armed: that trainer answers "!!" to the Seeker, or battles when you talk to them, as before.
- **Stacking:** the walk-up object, and the trigger or sight tiles it walks over, have to pass `tools/hoenn/check_stacking.py`. `regen_all.sh` runs it. GOLDENROD already has the market festival, JENNY's takeover standoff, WHITNEY's chain and the GYM's own scenes. If any of those can be out on the walk-up's tile, move the walk-up, or make its arm script skip while the other is on (for example `HoennGoldenrodTakeover`), rather than adding a `stack_exceptions.json` entry. Test it in the emulator during the takeover and on a market weekend.

## Notes for the builder (Dec 19, for parts 2 to 5)

Part 1 is merged (#351). Things that are easy to get wrong in the rest:

- **The marker is nonzero, not a trainer ID.** Part 1 stores 1 (`VSSEEKER_REMATCH_MARK`) in `trainerRematches[]`; the phone stores the tier, 1 to 5. Every check reads "nonzero". Anything new (reputation, route reputation) must keep that and index by rematch table slot.
- **No one-time clear** (see Old saves). WALLY's phone-armed rematch survives part 1 because its clear skips the special slots; when part 2 moves him to a talk rematch, stop his calls arming it in the same part (`HoennPhoneCallText`, `src/hoenn_phone.c`).
- **IDs:** the shared 2.3 spare flags have +0x05 to +0x3F left (59), too few for 77 "beaten in a rematch" bits. Keep them as a bitfield in vars, indexed by `REMATCH_*` slot (76 regular slots, so 5 vars). **`HOENN_23_VARS_SPARE` has only one var free:** its first 8 (0x7168–0x716F) are the shared/Kanto half and +0x00–+0x06 are taken; the other 16 (0x7170–0x717F, `HOENN_23_HOENN_VARS_SPARE`) are the Hoenn stories' reserve, all unused today. Take the win counter from +0x07 and the 5 bitfield vars from the end of the Hoenn reserve (0x717B–0x717F), with a line in `hoenn_events_2_3.h` so the Hoenn thread stops short of them. Slots never move (the enum can't grow, CLAUDE.md part 16c), so bits stay valid across regenerations. Scene flags come from the shared spare.
- **Count a win, not a battle:** only a won rematch adds to reputation (a loss or a forfeit doesn't), and only once per armed rematch.
- **The walk-up:** use `hoenn_neighbor_towns.inc`'s pattern (`OBJ_EVENT_GFX_VAR_E`, `NeighborSetGfx`, `NeighborSpeaker`, sight 4, `HoennNeighborLeaveDir`), but with a **new flag**: GOLDENROD's old town id is retired (`HOENN_NEIGHBOR_TOWN_RETIRED_2`) and saves can have its flag set. Arm it with 3+ Johto badges, their number (`FLAG_HOENN_NEIGHBOR_PHONE_*`) and no Seeker in the bag. GOLDENROD still has no map scripts (`.byte 0`): the takeover, the market and JENNY's standoff are all set in C on map load (`HoennUpdateJenny`, `HoennUpdateFestivals`). Arm the walk-up there too, or in a new ON_TRANSITION; either way there is no order to fight.
- **Never stacked:** the object and its sight tiles must pass `check_stacking.py` and `check_screens.py` (GOLDENROD is already **over** budget on its worst screen and recorded in the baseline at 13 objects (the cap), 11 palettes (of 9) and 748 sprite tiles (of 640); a map fails if any screen gets worse, so the walk-up must stand where it doesn't add to that screen). Skip the walk-up while `HoennGoldenrodTakeover()` is on and keep it clear of the market merchant (46,30) and shopper (48,31), JENNY's standoff (21–24,22) and the base CAMPER (36,37). Test it during the takeover and on a SATURDAY.
- **The key item:** `key_item_audit.py` finds the new `giveitem ITEM_VS_SEEKER` by itself; its lists are only for items the story takes back or never gives, so don't add it. Just check `regen_all.sh` still passes (it fails once the pocket bound is within 5 of 80).
- **Calls and the journal:** today a hint line, rumor or call feeds one journal entry only (`gen_hoenn_journal.py` checks it), and `HoennJournalHeardCall` takes a call ID. Area-news calls name many entries, so give `HoennJournalHeardCall` the entry instead and relax the check for news calls only. Swarms and forecasts already skip regions you haven't reached (`HoennMapRegionReached`): news must too, and must never name an event you can't reach yet. Entry ids are u8 and heard flags stop at 255, so leave room for the region content plan (PR #353).
- **Phone text rules:** Hoenn trainer text comes from `phone_texts.json` through `gen_hoenn_trainers.py` (wrapped at 26 columns). Johto and Kanto text is HnS's match-call text. Every line says how the caller knows. The dialogue pass rules apply (`…`, capitals for weekdays and places, okay). `text_audit.py` must pass.
- **Freeze watch item:** the Seeker stops trainers on screen while it scans, so check it can't run during a cutscene, while a follower walks, or while a PANGEA vignette or a JENNY lead walks off.
- **Every part:** `regen_all.sh --check`, `check_reach.py`, `vs_seeker_run.py` plus a test of the new scenes (one emulator test at a time; retries wait a different number of frames because the answer is `Random()`), a size row in the 2.3 table, CLAUDE.md notes, untested items in `playtest-checklist.md`.

## Decisions for Aidan

Each has a recommendation; building can start on part 1 with these defaults.

1. **Trainer small-talk calls (decided Dec 17, Aidan):** keep them, but as news about what’s happening near the caller (events, swarms, festivals, weather, leaders, JENNY cases). Rematch requests go away.
2. **Who gives it, and how it upgrades (decided Dec 17, Aidan):** ETHAN or LYRA gives it; upgrades come from battling trainers, not technology. Still open: where exactly (recommended: a walk-up outside GOLDENROD GYM after WHITNEY), and the milestone numbers (recommended 10 / 25 / 50 rematch wins plus route reputation).
3. **Which trainers answer?** Recommended for now: the 77 that already have rematch teams. Growing the roster is possible: the save has room for about 10 more rematch slots without a layout change, and more needs a new save scheme. Kanto has 12 of the 40 HnS phone trainers (ROUTES 2 and 12–20; corrected Dec 19, this said none), so a SAFFRON upgrade that adds Kanto trainers would grow a small roster.
4. **Training days (part 4): in or out?** Recommended: in, because it gives the journal’s TODAY tab something to say every day and brings back HGSS’s rhythm without the phone.
