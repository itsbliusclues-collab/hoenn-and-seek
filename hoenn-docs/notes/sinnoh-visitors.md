# The SINNOH visitors

Read this before you touch a SINNOH character: the GYM LEADERS and ELITE FOUR on their days off, CYNTHIA, BARRY and PALMER, PROF. ROWAN with LUCAS and DAWN, LOOKER and CHARON, PAUL and REGGIE, ZOEY, RILEY.

The plan, who's who, where each trait comes from and Aidan's decisions are in `hoenn-docs/sinnoh-cameos-plan.md`. 

**Sprites (Dec 22, Aidan):** 21 of them have their own battle picture, `Sinnoh <Name>` in the `.party` file. They're Diamond, Pearl and Platinum's own, brought from 80x80 to 64x64 by `tools/hoenn/install_sinnoh_pics.py`: it drops the body rows nobody misses instead of shrinking, so faces and lines stay sharp. PAUL is EPaulM's (credited), and ZOEY is drawn over Diamond/Pearl's RANGER. ROWAN, REGGIE and LOOKER don't battle, so they have none. Test: `sinnoh_pics_run.py`.

**Walking sprites (Dec 23, Aidan):** all 24 have their own, `OBJ_EVENT_GFX_SINNOH_<NAME>`, made by `tools/hoenn/install_sinnoh_walkers.py` from Platinum's sheets (PAUL's from EPaulM's). Aidan wanted them trimmed to our people's size, so rows come out of the hair and columns out of the width, and nothing is shrunk. WAKE, BYRON, CANDICE, PALMER and RILEY keep a 32x32 frame, because at 16 wide they lose their shape; it costs 16 sprite tiles instead of 8. LOOKER, CHARON, ZOEY and REGGIE aren't on any sheet and are drawn over someone similar. Nothing describes REGGIE's clothes, so his green apron is a guess. LOOKER only looks like himself in the MAGMA HIDEOUT: the hiker, the sailor and the fisherman are his disguises, so leave those. Test: `sinnoh_walkers_run.py`.

## Rules for the cast (Aidan, Dec 20)

- **True to both the games and the anime.** Check a new line against both.
- **Two characters share a scene only if they meet in the games, the anime or Pokémon Masters** (CYNTHIA and STEVEN, ROARK and BROCK, PAUL and REGGIE). Everyone else just stands in a place, and the local leader mentions them.
- **Weekend spots only for the fan favorites:** VOLKNER and FANTINA.
- **BRIDGETTE's late friends are never SINNOH characters.**

## Where they are

Each stands with a partner Pokémon where there's room. "Battles from" is the title that starts their weekly battle; before it they only talk.

| Who | Where | When | Battles from |
|---|---|---|---|
| MAYLENE, WAKE, FANTINA, CANDICE, AARON | CIANWOOD, LAKE OF RAGE, ECRUTEAK's dance teacher's house, MAHOGANY, NATIONAL PARK | days and times in `sVisitors` | JOHTO CHAMPION |
| ROARK, GARDENIA, LUCIAN | PEWTER MUSEUM, CELADON, SAFFRON | 〃 | KANTO CHAMPION |
| BYRON, BERTHA | RUSTBORO, LAVARIDGE | 〃 | WALLACE beaten |
| FLINT, VOLKNER | MAUVILLE by the GAME CORNER, NEW MAUVILLE's generator room | weekday evenings and nights | WALLACE beaten |
| CYNTHIA | RUINS OF ALPH lab on weekdays (talk), SKY PILLAR's door on weekends | mornings and days | all three titles |
| BARRY | ROUTE 38, ROUTE 7, ROUTE 102; then the BATTLE TOWER lobby with PALMER | always | each region's fourth BADGE, one region at a time |
| ROWAN, LUCAS, DAWN | ELM's, OAK's, then BIRCH's lab; DAWN stays in LILYCOVE's CONTEST LOBBY | always | each region's title |
| LOOKER, CHARON | BLACKTHORN, VIRIDIAN, PACIFIDLOG; MAGMA HIDEOUT 4F | always | each region's five JENNY cases |
| REGGIE | ROUTE 34 DAY-CARE | always | talk only, from the JOHTO title |
| PAUL | BATTLE FRONTIER's west dock | always | KANTO CHAMPION |
| ZOEY | LILYCOVE's CONTEST HALL | once you've met DAWN | WALLACE beaten |
| RILEY | MT. SILVER, outside | always | from the first talk |

## IDs

`include/constants/hoenn_events_sinnoh.h` (its header maps the block) and `ids-and-saves.md`.

- **They have a save block of their own**, flags 0x2B00–0x2B7F and vars 0x7180–0x7187 (save version 12). **The flags are full**, so the newest ones are at `HOENN_FLAGS_SPARE` + 0x60–0x6E. Vars are free from 0x7185.
- **Visitor numbers are saved through the flags: only append.** All 16 are taken, so a new character needs code of their own, like LOOKER's and PAUL's.
- **Visitors appear before their gate** (the gate is only for the battle), so a first line can't assume the story there is done. WAKE has a second one, `HoennSeek_Text_VisitorWakeFirstEarly`, until you've met the red GYARADOS (`RedGyaradosMet`).
- **Trainers** are unused Emerald slots at the end of `LATE_TRAINERS`, all on the progress ladder: each file's `HoennIs…Trainer` is asked by `HoennIsVisitorTrainer`. A trainer's name holds 10 characters (CRASHER WAKE is WAKE; trainerproc's error is "excess elements in array initializer").

## The visitor engine

`src/hoenn_visitors.c` (its header explains it), scripts and lines in `data/scripts/hoenn_visitors.inc`. A visitor is a row in `sVisitors`: days, times, gate, trainer, first-win gift, texts.

- **Every map load:** `HoennUpdateVisitors()` (from `HoennUpdateStories`, after `HoennUpdateGreen`) sets the hide flags, then calls the other files' updates in order: BARRY, ROWAN, LOOKER, the one-offs. A night time counts `HoennNightWeekday()`.
- **The talk:** the object sets `VAR_0x8004` and runs the shared script. `specialvar HoennVisitorTalkState` answers FIRST, AGAIN, CHALLENGE, DONE, or SEEKER (beaten this week, not yet today, and the VS. SEEKER is in the BAG: one more battle a day). Lines go through `visitormsg HOENN_VISITOR_TEXT_*`.
- **The battle:** a stub per visitor (`trainerbattle` takes a constant), then `specialvar HoennVisitorBattleEnded`. With no room for the gift, it waits for the next win.
- **Mentions:** `visitormention <Name>` makes `HoennSeek_EventScript_VisitorMention<Name>`, one `call` after the local leader's after-battle line. It's a hint, so it's said once and only until you've met the visitor. In a `.macro`, `::` labels don't work (preproc converts them before the macro expands), so it writes `.global` and one colon.
- **The call:** ETHAN or LYRA, once you're JOHTO CHAMPION (`HOENN_CALL_SINNOH`, `HoennSinnohDueCall`, the end of the call chain). It also makes PROF. ROWAN's journal entry heard.
- **Crowded rooms:** VIRIDIAN's and LILYCOVE's CONTEST LOBBIES and LILYCOVE's CONTEST HALL were at their sprite budget, so someone steps out while a visitor is in (`FLAG_HOENN_VISITOR_LOBBY_BLACK_BELT_AWAY`, `…LILYCOVE_LOBBY_AWAY`, `FLAG_HOENN_ZOEY_HALL_AWAY`), each an `EXCLUSIVE` pair in `check_screens.py`.
- **Tests:** `playtest23/sinnoh_s1_run.py` (Johto's five), `sinnoh_s2_run.py` (the rest, mentions, the VS. SEEKER). After `next_week`, warp before `set_weekday` and again before `set_hour`.

## VOLKNER, FLINT and CYNTHIA

In `src/hoenn_visitors.c`.

- **The duo:** VOLKNER only battles once FLINT is beaten. Once both are, FLINT stands beside him (31,6) and the challenge is a tag battle with two trainer slots of its own (`TRAINER_LYDIA_2/3`, 3 Pokémon each). It counts as both visitors' battle that week; the first win gives an ELECTIRIZER and a MAGMARIZER.
- **VOLKNER keeps out of the generator room while H39's ELECTRIKE pack is in it.** It's behind NEW MAUVILLE's barrier puzzle, so `check_reach.py` lists its three objects.
- **Weekend spots**, once you've met them: VOLKNER in the POWER PLANT's back room, FANTINA in VIRIDIAN's CONTEST LOBBY. Each is a second object with its own hide flag (`UpdateWeekendSpots`).
- **CYNTHIA has two teams** (Dec 23, Brock). Once RED is beaten (`TRAINER_RED_HNS`), `HoennCynthiaOverride` swaps in `src/data/hoenn_cynthia.party`: the same six at the same levels, with EVs (252 / 128) and natures. Her trainer ID stays the same, so nothing in the save changes. **Change both parties together.** Why: see "CYNTHIA" in `combat-playthrough.md`.
- **CYNTHIA joins STEVEN's SINJOH scene** for the last plate with one line, if you've met her. HnS gave her part there to STEVEN, and he still leads it.
- **Tests:** `sinnoh_s5_run.py`, `sinnoh_s6_run.py`. A foe that faints from its own recoil while the test keeps writing its HP hangs the battle: write it once.

## BARRY and PALMER

`src/hoenn_barry.c`, `data/scripts/hoenn_barry.inc`. He says how many of the region's BADGES you hold (`HoennBarryBufferBadges`, "four" to "eight" in STR_VAR_1). BARRY walks up to you (sight 4, a script that isn't a `trainerbattle`). Lose and he stays; win and he runs off. He goes JOHTO, KANTO, HOENN: each waits for the one before, because his lines do ("You again?!"). With all three regions done (`FLAG_HOENN_BARRY_ALL_BEATEN`, set on the next map load) he's visitor 13 in the BATTLE TOWER lobby, and his first loss there brings PALMER, visitor 14 (class TOWER TYCOON). Test: `sinnoh_barry_run.py`.

## PROF. ROWAN, LUCAS and DAWN

`src/hoenn_rowan.c`, `data/scripts/hoenn_rowan.inc`, progress in `VAR_HOENN_ROWAN`. They're in one lab at a time. LUCAS battles you, then asks to see a party Pokémon that evolved by friendship (JOHTO), by trade (KANTO) or into one of SINNOH's newer evolutions (HOENN; the lists are in the C file). With EVO LIMIT on, the stage before is fine too. After the third lab ROWAN gives an EVERSTONE and a DAWN STONE, and DAWN becomes visitor 15.

- **Test:** `sinnoh_rowan_run.py` walks to them, because a warp reloads the map. After a walk, turn with a 3-frame press before `E.talk`: its 2-frame tap doesn't always turn you.

## LOOKER and CHARON

`src/hoenn_looker.c`, `data/scripts/hoenn_looker.inc`, progress in `VAR_HOENN_LOOKER`. LOOKER turns up, badly disguised, in each region's last JENNY city once her five cases there are solved. The third sighting puts CHARON in the MAGMA HIDEOUT; beat him and LOOKER and JENNY walk in for the arrest.

- **JENNY's object there is `LOCALID_HOENN_HIDEOUT_JENNY`.** `gen_hoenn_jenny.py` deletes every object whose local ID starts with `LOCALID_HOENN_JENNY` and isn't one of her cases.
- **Test:** `sinnoh_looker_run.py` (CHARON from (17,21) facing left, PACIFIDLOG's LOOKER from (11,17) facing up).

## The one-offs: PAUL, REGGIE, ZOEY and RILEY

`src/hoenn_sinnoh_extras.c`, `data/scripts/hoenn_sinnoh_extras.inc`. A battle a week; `VAR_HOENN_PAUL/ZOEY/RILEY_WEEK` hold the week of the last win (`VAR_HOENN_WEEK_SEEN | 0x8000`, so 0 means never).

- **REGGIE** gives a DESTINY KNOT once you've beaten PAUL, his younger brother. PAUL gives nothing.
- **ZOEY** stands on the tile of the hall's SAILOR, who is away while she's in. First win: a ZOOM LENS (with no room, the win doesn't count as the first).
- **RILEY** names the stat of your lead's best IV (`HoennRileyAuraRead`). First win: a RIOLU EGG, which waits until the party has room. RIOLU and LUCARIO are `bonus_species` in `distribution.json`, so PANGEA's unlock doesn't ask for them.
- **Test:** `sinnoh_extras_run.py`. The Dec 22 review's fixes (BARRY's order, ZOEY with a full BAG, ROWAN after his gift): `sinnoh_review_run.py`.
