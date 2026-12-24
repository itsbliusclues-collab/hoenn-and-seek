#ifndef GUARD_HOENN_H
#define GUARD_HOENN_H

// Hoenn & Seek: runtime "is this Hoenn?" helpers for the HnS build.
#include "constants/region_map_sections.h"
#include "constants/hoenn_mapsecs.h"

#if IS_HNS
// True for the map sections of the Hoenn maps added by Hoenn & Seek.
// Unlike GetRegionForSectionId() == REGION_HOENN, this is false for HnS's own
// out-of-range sections (its Battle Frontier, Trainer Hill, event islands...).
static inline bool32 IsHoennMapSec(u32 mapSecId)
{
    static const mapsec_u16_t sShared[] = { HOENN_SHARED_MAPSECS };
    u32 i;
    if (mapSecId >= HOENN_MAPSEC_FIRST && mapSecId <= HOENN_MAPSEC_LAST)
        return TRUE;
    for (i = 0; i < ARRAY_COUNT(sShared); i++)
        if (sShared[i] == mapSecId)
            return TRUE;
    return FALSE;
}

// 2.2 (Pangea): true for the twelve biome sections (2.2-01). They sit after
// every Hoenn section, so IsHoennMapSec is FALSE for them.
static inline bool32 IsPangeaMapSec(u32 mapSecId)
{
    return mapSecId >= HOENN_PANGEA_MAPSEC_FIRST && mapSecId <= HOENN_PANGEA_MAPSEC_LAST;
}
#else
static inline bool32 IsHoennMapSec(u32 mapSecId) { (void)mapSecId; return FALSE; }
static inline bool32 IsPangeaMapSec(u32 mapSecId) { (void)mapSecId; return FALSE; }
#endif

// Trainer card stamps and gym level scaling (src/hoenn_scaling.c, part 9).
#define HOENN_GYM_COUNT 8
struct Trainer;
#if IS_HNS
u32 HoennCountStamps(void);
u32 HoennGymAceLevel(void);
u32 HoennScaledAce(u32 ladder); // 2.1-02: HOENN_LADDER_* (constants/hoenn_events_2_1.h)
#define HOENN_SCALED_WILD_GAP 8 // scripted wild battles: gym-ace level - 8 (60-70, 77 after Wallace)
u8 HoennScaleTrainerMonLevel(const struct Trainer *trainer, u8 level);
struct Pokemon;
void HoennApplyHardTrainerStats(struct Pokemon *mon); // TRAINER STATS: HARD
void HoennSetupScaledWildBattle(void);
u16 HoennGetStampCount(void);
bool32 HoennIsPetalburgGymDoor(u8 metatileBehavior); // 1.1 fix: Petalburg Gym's room doors (src/hoenn_specials.c)
u16 HoennBufferFollower(void);
u16 HoennSquadFollowerKind(void);
void HoennPushStoneList(void);
u16 HoennStoneFromIndex(void);
void HoennPushIVList(void);
u16 HoennCheckIV(void);
u16 HoennMaxIV(void);
void HoennPushAbilityList(void);
u16 HoennCountOtherAbilities(void);
void HoennBufferAbilitySlot(void);
void HoennSetAbilitySlot(void);
// Party checks (2.0 part 2)
u16 HoennLeadIsSpecies(void);
u16 HoennFindPartySpecies(void);
// PokéGear (src/hoenn_phone.c, part 16d)
bool32 HoennTryEventCall(void);
u16 HoennSpeciesDueCall(void);
u16 HoennHiddenDueCall(void);
u16 HoennLaneADueCall(void); // src/hoenn_lane_a.c (lane setup, Nov 27)
u32 HoennObjectPaletteSpecies(u32 species); // src/hoenn_lane_a.c (part 27b)
struct ObjectEvent;
bool32 HoennPangeaPassesThrough(const struct ObjectEvent *obj); // src/hoenn_pangea_stream.c (2.2 fixes, Dec 4)
// Your starter meets its family (2.3, src/hoenn_starter_family.c)
struct ObjectEvent;
struct Pokemon *HoennVisibleFollowerMon(void);
bool32 HoennBufferStarterPartner(void);
bool32 HoennTileOnScreen(s32 x, s32 y);
u32 HoennDirToward(s32 x, s32 y, s32 toX, s32 toY);
bool32 HoennOpenTileFor(struct ObjectEvent *obj, s32 x, s32 y);
void HoennStartMoves(struct ObjectEvent *obj, const u8 *moves);
// MEWTWO senses MEW (2.3, src/hoenn_mew_sense.c)
bool32 HoennMewBlurDue(u32 place); // src/hoenn_lane_b.c
bool32 HoennMewSenseOnStep(void);
bool32 HoennLaneAOnStep(void); // src/hoenn_lane_a.c (part 32: the Ampharos ride)
bool32 HoennLaneAFollowerOverride(u32 *species, bool32 *shiny, bool32 *female); // src/hoenn_lane_a.c (part 32)
u16 HoennLaneBDueCall(void); // src/hoenn_lane_b.c
u16 Hoenn21LaneADueCall(void); // src/hoenn_2_1_lane_a.c (2.1-02)
u16 HoennNeighborStage(void);                // 2.1-15: specialvar, your progress stage for ETHAN/LYRA's lines
u16 HoennNeighborTownArm(void);             // 2.1-16: specialvar, shows/hides ETHAN/LYRA in town VAR_0x8004
u16 HoennCatchTutorialBackPic(void);         // 2.1-15: the catch-tutorial back pic (WALLY's unless it's your friend's demo)
const u8 *HoennCatchTutorialString(u32 stringId, const u8 *str);
const u8 *HoennCatchTutorialWhatWill(const u8 *str);
void HoennUpdateLeaderWeekends(void); // 2.1-18: leaders' weekends (src/hoenn_2_1_lane_b.c)
u16 Hoenn21LaneBDueCall(void); // src/hoenn_2_1_lane_b.c (2.1-02)
// 2.2 (Pangea, hoenn-docs/2.2-plan.md)
void HoennPangeaOnMapLoad(void);        // 2.2-01: every map load, before OnTransition (src/hoenn_pangea.c)
void HoennPangeaStreamOnMapLoad(void); // 2.2-07, src/hoenn_pangea_stream.c
void HoennPangeaStreamUpdate(void);
bool32 HoennInPangea(void);             // 2.2-01: the current map is a Pangea biome map
u16 HoennPangeaVisitedCount(void);      // 2.2-01: specialvar, biomes visited (THE HEART counts too)
s32 HoennPangeaForcedHour(void);        // 2.2-38: the hour CELEBI's flip shows in PANGEA, or -1
void HoennPangeaTimeOnMapLoad(void);    // 2.2-38: leaving PANGEA clears the flip
bool32 HoennPangeaIsTimeCelebi(u16 graphicsId); // 2.2-38: THE HEART's CELEBI
u16 Hoenn22LaneADueCall(void);          // src/hoenn_pangea_lane_a.c (2.2-01)
u16 Hoenn22LaneBDueCall(void);          // src/hoenn_pangea_lane_b.c (2.2-01)
u16 HoennStoriesDueCall(void);          // src/hoenn_stories.c (2.3 stories: the end of the event-call chain)
u16 HoennPangeaHeartGate(void);          // src/hoenn_pangea_lane_a.c (2.2-22): specialvar, the heart's gate is open; STR_VAR_1 = biomes visited
// 2.2-11, src/hoenn_pangea_lane_a.c: the unlock (bit n = HOENN_PANGEA_COND_n) and the journal's PANGEA tab
// Row ids are u16, and the journal's entry ids stay below HOENN_JOURNAL_MAX_ENTRIES
// (src/hoenn_journal.c asserts it). Dec 19: moved up from 0xE0, which capped
// the journal at 224 entries. Never saved, so they can move freely.
#define HOENN_PANGEA_ROW_COND  0x8000 // journal row ids of the PANGEA tab: the five conditions,
#define HOENN_PANGEA_ROW_BIOME 0x8008 // then the twelve biomes
#define HOENN_PANGEA_ROW_NIGHT 0x8014 // 2.2-37, TODAY rows: Pangea by night,
#define HOENN_PANGEA_ROW_SHINY 0x8015 // and where today's shiny is
#define HOENN_SEEKER_ROW_MORNING 0x8016 // Vs. Seeker part 4, TODAY rows: who trains this morning,
#define HOENN_SEEKER_ROW_DAY     0x8017 // during the day (and evening),
#define HOENN_SEEKER_ROW_NIGHT   0x8018 // and tonight (src/hoenn_vs_seeker.c)
u32 HoennVsSeekerJournalTodayRows(u16 *rows);
const u8 *HoennVsSeekerJournalRowName(u32 row);
const u8 *HoennVsSeekerJournalRowWhen(u32 row);
const u8 *HoennVsSeekerJournalRowText(u32 row, u8 *dest);
u32 HoennPangeaJournalTodayRows(u16 *rows);   // 2.2-37: TODAY's Pangea rows
s32 HoennPangeaShinyBiomeToday(void);        // 2.2-37, src/hoenn_pangea_stream.c: a visited biome with a shiny out today, or -1
u32 HoennPangeaUnlockMask(void);
u16 HoennPangeaUnlockState(void);          // specialvar: conditions met (5 = open)
void HoennPangeaDebugUnlock(void);         // special (debug menu)
bool32 HoennPangeaJournalShown(void);
const u8 *HoennPangeaJournalTabName(void);
u32 HoennPangeaJournalRows(u16 *rows);
bool32 HoennPangeaJournalRowDone(u32 row);
const u8 *HoennPangeaJournalRowName(u32 row, u8 *dest);
const u8 *HoennPangeaJournalRowText(u32 row);
void HoennPangeaJournalInfo(u8 *ready, u8 *seen);
void HoennPangeaRollCredits(void);         // 2.2-30, special: save (wake at VAR_0x8004's HOENN_PANGEA_WAKE_*), then the credits
bool32 HoennPangeaCelebiFollowerOverride(u32 *species, bool32 *shiny, bool32 *female); // 2.2-40: your CELEBI follows you in PANGEA
const u8 *HoennPangeaCelebiFollowerScript(void); // 2.2-40: its talk script there, else NULL
u16 HoennPangeaCelebiFollows(void);           // 2.2-40, specialvar: a CELEBI in the party and followers on
u8 HoennCreditsPageCount(void);            // 2.2-30, src/credits_hns.c: Hoenn & Seek's pages before HnS's (0 unless rolled from THE HEART)
const u8 *HoennCreditsLine(u8 page, u8 line, bool8 *isTitle);
// 2.1-21 to 23: fan-favorite chains (src/hoenn_fan_chains.c)
void HoennUpdateFanChains(void);
bool32 HoennChainCallDue(u32 chain, u16 callFlag);
u16 HoennChainStepReady(void); // specialvar
bool32 HoennGoldenrodTakeover(void);
u16 HoennGoldenrodTakeoverForScript(void); // specialvar
void HoennChainStepDone(void);  // special
struct ScriptContext;
void HoennSeek_ChainPoolLine(struct ScriptContext *ctx); // callnative
// 2.1-30: RYAN and THE LIBRARIAN (src/hoenn_ryan.c)
void HoennUpdateRyan(void);
void HoennUpdateFestivals(void); // 2.3 P6: festival days (src/hoenn_festivals.c)
// 2.3 P16: unique Pokémon come back the day after a knockout (src/hoenn_respawn.c)
void HoennRespawnBattleEnded(void);
void HoennRespawnRoamerBattleEnded(u32 roamerIndex);
void HoennRespawnNewDay(void);
// 2.3 P11: OFFICER JENNY's city cases (src/hoenn_jenny.c)
void HoennUpdateJenny(void);
void HoennStarterWatchedFixup(void);
bool32 HoennJennyCallDue(void);
void HoennSeek_JennyText(struct ScriptContext *ctx); // callnative
const u8 (*HoennJennyBeat(u32 region, u32 *len))[2];
bool32 HoennJennyBeatOpen(u32 region);
u16 HoennJennyHideFlag(u32 region);
bool32 HoennJennyTakeover(void);
// 2.3 P11d: her night patrol (src/hoenn_jenny_patrol.c)
void HoennUpdateJennyPatrol(void);
void HoennJennyPatrolUpdate(void);
void HoennSeek_JennyHalt(struct ScriptContext *ctx); // callnative
u16 HoennJennySparTeam(void); // specialvar
bool32 HoennJennySparTonight(u32 region);
bool32 HoennJennyPatrolCallDue(void);
bool32 HoennIsJennySparTrainer(const struct Trainer *trainer);
void HoennRyanMet(void); // special
void HoennSeek_RyanLine(struct ScriptContext *ctx);      // callnative
// 2.1-05: the SEEKER'S JOURNAL (src/hoenn_journal.c, lane A)
void HoennJournalHeardCall(u16 call); // an event call rang (HoennTryEventCall)
// 2.1-06b: the POKéGEAR page's reading of the journal (src/hoenn_journal_page.c).
enum { HOENN_JOURNAL_NOT_HEARD, HOENN_JOURNAL_HEARD, HOENN_JOURNAL_FOUND };
u32 HoennJournalPageEntries(u32 page, u16 *entries); // entry ids on a page (TODAY too); returns how many
u32 HoennJournalEntryCount(void);
u32 HoennJournalEntryState(u32 entry);
const u8 *HoennJournalEntryName(u32 entry);  // ??? / its question / its title
const u8 *HoennJournalEntryText(u32 entry);  // its rumor or found line
const u8 *HoennJournalEntryWhen(u32 entry);  // its TODAY line, or NULL
void HoennJournalPageCounts(u32 page, u32 *found, u32 *total);
const u8 *HoennJournalPageName(u32 page);
// 2.1-06: the field notes, the professors' rewards.
u32 HoennJournalCountFound(u32 *total);
const u8 *HoennJournalFieldNote(void);
bool32 HoennJournalPageComplete(u32 page);
u16 HoennJournalPageDone(void); // specialvar, page in VAR_0x8004
// Challenge runs that can't fill the POKéDEX (src/hoenn_catch_limits.c)
bool32 HoennCatchLimitedRun(void);
u16 HoennCatchLimited(void); // specialvar
u16 HoennSpeciesOutOfReach(void); // specialvar, species in VAR_0x8004
bool32 HoennNeedsOutOfReach(const u16 *needs, u32 count, bool32 evolving);
// 2.1-07: the daily swarm (src/hoenn_swarm.c) and soil planting (src/hoenn_2_1_lane_a.c)
bool32 HoennMapRegionReached(u8 mapGroup, u8 mapNum); // polish playthrough: KANTO after the JOHTO title, HOENN once visited
void HoennSwarmRoll(void);
bool32 HoennSwarmHere(void);
// Vs. Seeker part 5: area-news calls (src/hoenn_seeker_news.c) and what they read.
bool32 HoennAreaNewsText(s32 rematchIdx, u8 *dest);
bool32 HoennMapSecRegionReached(u32 sec);
bool32 HoennSwarmToday(u8 *mapGroup, u8 *mapNum, u16 *species);
bool32 HoennFestivalIsToday(u32 festival);
u16 HoennFestivalHeardFlag(u32 festival);
u32 HoennWeatherCycleCount(void);
void HoennWeatherCycleAt(u32 i, u8 *mapGroup, u8 *mapNum, u8 *weather);
u32 HoennJournalEntryPage(u32 entry);
bool32 HoennJennyNewsCity(u32 region, u16 *cityMap);
bool32 HoennJournalFlagCanBeHeard(u16 heardFlag);
void HoennSwarmPick(u16 *species, u8 *level);
void HoennSwarmMet(void);
void HoennSwarmBufferNames(void); // special: STR_VAR_1 species, STR_VAR_2 map
void HoennPlantBerryInSoil(void); // special: VAR_ITEM_ID into the soil patch you talked to
// 2.1-08: SILVER's ladder and milestone teams (src/hoenn_silver.c)
u32 HoennSilverTier(void);
u16 HoennSilverTierForScript(void); // specialvar
// 2.1-09: SILVER's starter walks behind him (src/hoenn_silver_starter.c)
#define LOCALID_HOENN_SILVER_STARTER 250 // spawned, no template (IDs from 0xF0 need no map)
#define LOCALID_HOENN_CRUISE_SHIP_SPAWN 246 // 2.3 P17: the S.S. TIDAL sailing through a voyage shot (spawned, no template)
void HoennSilverStarterUpdate(void);
// 2.3 P17 (src/hoenn_cruise.c): the S.S. TIDAL's weekend cruise.
void HoennCruiseUpdate(void);
// 2.3 K5 (src/hoenn_stories.c): your MEWTWO doesn't obey until it trusts you.
bool32 HoennMewtwoDisobeys(u32 battler);
void HoennMewtwoNoteBattle(void);
void HoennMewtwoAfterBattleUpdate(void);
bool16 HoennMewtwoInParty(void); // specialvar
void HoennFlashObjectWhite(void); // special
void HoennUpdateCruise(void);
u16 HoennSilverStarterSpecies(void);
u16 HoennSilverStarterForScript(void); // specialvar
extern const u8 HoennSeek_EventScript_SilverStarter[];
// 2.1.1: every Pokémon object talks (src/hoenn_specials.c)
extern const u8 HoennSeek_EventScript_OWMon[];
const u8 *HoennMonTalkScript(u8 objectEventId, const u8 *script);
// Name cards for named characters (src/hoenn_speaker.c).
void HoennSpeakerSetPending(u32 objectEventId, const u8 *script);
void HoennLabelSpeaker(u8 *text);
struct TextPrinter;
void HoennSpeakerNewPage(struct TextPrinter *printer);
void HoennSpeakerTakePending(void);
void HoennSpeakerOnScriptSetup(void);
void HoennSpeakerNoteObject(u32 objectEventId);
void HoennSpeakerNoteLocalId(u32 localId);
void HoennAutoSpeaker(const u8 *str);
void HoennPangeaMonVoiceLine(u16 species, const u8 *vignetteLine, const u8 **text); // 2.2-35b, 2.2-40
void HoennClearMonTalkNarration(void); // 2.2-40
// 2.1-12: the friend trainers (src/hoenn_friends.c)
struct Trainer;
bool32 HoennIsFriendTrainer(const struct Trainer *trainer);
bool32 HoennIsFriendBattle(void);
#if IS_HNS
#define HOENN_IS_FRIEND_BATTLE() HoennIsFriendBattle()
#else
#define HOENN_IS_FRIEND_BATTLE() FALSE
#endif
// Nov 29: MAVIS's egg and event moves in the move relearner (src/hoenn_move_tutor.c)
struct BoxPokemon;
u32 HoennEventTutorMoves(struct BoxPokemon *mon, u16 *moves);
bool32 HoennHasEventTutorMoves(struct BoxPokemon *mon);
#if IS_HNS
#define HOENN_TUTOR_EGG_ON() FlagGet(FLAG_HOENN_TUTOR_EGG)
#else
#define HOENN_TUTOR_EGG_ON() FALSE
#endif
u32 HoennFriendHardLevel(void);   // MAX_LEVEL in a HARD friend battle, else 0
u16 HoennFriendTalkState(void);   // specialvar
u16 HoennFriendHardUnlocked(void); // specialvar
void HoennFriendSetHard(void);    // special
u16 HoennFriendBattleEnded(void); // specialvar
u16 HoennFriendHasNameLine(void); // specialvar
u16 HoennFriendTypeReaction(void); // specialvar
bool32 HoennDanCallDue(void);      // 2.1-31 (src/hoenn_dan.c): Brendan's call about DAN's show
bool32 HoennWallpaperUnlocked(u32 wallpaper);  // 2.1-33 (src/hoenn_wallpapers.c): box wallpapers
u32 HoennWallpaperSetList(u32 set, u8 *out);   //   a set's wallpapers shown now (room for 7)
bool32 HoennWallpaperSetShown(u32 set);
const u8 *const *HoennFriendSlides(u32 trainerId); // the friend's trainer slides, or NULL
bool32 HoennFriendSwitchFunc(u32 battler);         // setdynamicswitchaifunc
void BS_HoennFriendSwitchTaunt(void);              // battle script callnative
bool32 HoennIsSilverScaled(const struct Trainer *trainer);
// Teleport to your secret base (src/hoenn_2_1_lane_b.c, 2.1-34)
void HoennRecordBaseEntrance(u32 secretBaseId);
bool32 HoennCanTeleportToBase(void);
bool32 HoennTeleportOffersBase(void);
bool32 HoennTeleportBaseDestination(void);
void HoennPrepareOwnSecretBaseWarp(void); // src/secret_base.c
// The Kangaskhan baby as your follower (src/hoenn_lane_b.c, 2.0 part 30a)
bool32 HoennIsKangaBabyGfx(u32 species);
u32 HoennFollowerPaletteSpecies(u32 species);
bool32 HoennFollowerOverride(u32 *species, bool32 *shiny, bool32 *female);
bool32 HoennSafariScriptedBattleEnd(void); // 2.0 part 30b: CB2_EndSafariBattle hook
const u8 *HoennFollowerScript(void);
extern const u8 HoennSeek_EventScript_StampedeHit[];
extern const u8 HoennSeek_EventScript_KangaBabyFollower[];
extern const u8 HoennSeek_EventScript_PangeaFollowerCelebi[]; // 2.2-40, hoenn_pangea_lane_a.inc
bool8 HoennMirageTowerRung(void); // 2.0 part 24b
u16 HoennCipherDueCall(void);      // 2.0 part 27a (src/hoenn_cipher.c)
u32 HoennNightWeekday(void);       // 27r: a night's weekday, dusk to dawn (src/hoenn_cipher.c)
// 2.0 part 35b (src/hoenn_johto_legends.c)
void HoennJohtoBeastBattleEnded(u32 roamerIndex);
u16 HoennEusineState(void);
u16 HoennHoOhClue(void);
u16 HoennForestSoilState(void);
void HoennForestSoilPlant(void);
void HoennForestSoilTake(void);
u16 HoennForestOfferings(void);
bool32 HoennLightsOnStep(void); // follow-the-lights (src/hoenn_lights.c, 2.0 part 25a)
void HoennLightsRestore(void);
void HoennTuneWildMon(void);
void HoennTuneWildMonSlot(void);
void HoennSetupScaledWildDouble(void);
u16 HoennOrchardBerry(void);
bool8 HoennPlayerIsRushing(void);
bool32 HoennIsCallableSpecialSlot(u32 rematchIdx);
bool32 HoennSpecialCallerAnswers(s32 rematchIdx);
const u8 *HoennPhoneCallText(u16 trainerId, bool32 *newRematchRequest);
// Absol, the Route 120 roamer (src/hoenn_roamer.c, part 22a). The hooks in
// src/roamer.c need these in every build, so the #else branch stubs them.
#define HOENN_ROAMER_TABLE_ABSOL 0xA5 // its Roamer.locationTableId: no location table
struct Pokemon;
bool32 HoennIsAbsolRoamer(u32 roamerIndex);
bool32 HoennAbsolIsAt(u32 roamerIndex, u8 mapGroup, u8 mapNum);
void HoennGetAbsolLocation(u8 *mapGroup, u8 *mapNum);
void HoennAbsolWander(void);
bool32 HoennRoamerSlotReserved(u32 roamerIndex);
void HoennTuneRoamerMon(u32 roamerIndex, struct Pokemon *mon);
void HoennRoamerBattleEnded(u32 roamerIndex);
u16 HoennAbsolState(void);
u16 HoennWakeAbsol(void);
u16 HoennAbsolIsOut(void);
#define HOENN_TRAINER_MON_LEVEL(trainer, level) HoennScaleTrainerMonLevel(trainer, level)
bool32 HoennIsJennyTrainer(const struct Trainer *trainer); // 2.3 P11b: JENNY's KANTO cases (src/hoenn_jenny.c)
// 2.3 stories (src/hoenn_stories.c; hoenn-docs/2.3-stories/)
bool32 HoennIsStoryTrainer(const struct Trainer *trainer);
u8 HoennScalePartnerMonLevel(u16 partnerId, u8 level);
u16 HoennPartnerMonSpecies(u16 partnerId, u16 species);
s32 HoennRobinSparAce(const struct Trainer *trainer);
void HoennUpdateStories(void);
void HoennUpdateErrands(void);
void HoennUpdateGreen(void); // src/hoenn_green.c
u16 HoennGreenDueCall(void);  // src/hoenn_green.c: BRENDAN's call once she's home
void HoennUpdateVisitors(void); // src/hoenn_visitors.c (the Sinnoh visitors)
u16 HoennSinnohDueCall(void); // src/hoenn_visitors.c: ETHAN or LYRA about the SINNOH visitors
u16 HoennPastForestDueCall(void); // src/hoenn_past_forest.c: ETHAN or LYRA about the ILEX shrine (end of the call chain)
bool32 HoennIsVisitorTrainer(const struct Trainer *trainer);
const struct Trainer *HoennCynthiaOverride(const struct Trainer *trainer);
void HoennUpdateBarry(void); // src/hoenn_barry.c (BARRY's region battles)
bool32 HoennIsBarryTrainer(const struct Trainer *trainer);
void HoennUpdateRowan(void); // src/hoenn_rowan.c (PROF. ROWAN, LUCAS and DAWN)
bool32 HoennIsRowanTrainer(const struct Trainer *trainer);
void HoennUpdateLooker(void); // src/hoenn_looker.c (LOOKER and CHARON)
bool32 HoennIsLookerTrainer(const struct Trainer *trainer);
void HoennUpdateSinnohExtras(void); // src/hoenn_sinnoh_extras.c (PAUL + REGGIE, ZOEY, RILEY)
bool32 HoennIsSinnohExtrasTrainer(const struct Trainer *trainer);
u32 HoennFirstPartyEgg(void);
u16 HoennSchoolsAllBeaten(void);
u16 HoennStoryIsNight(void);
u16 HoennCyclingGate(void);
void HoennCyclingStart(void);
void HoennCyclingBufferTarget(void);
u16 HoennCyclingFinish(void);
u16 HoennLeadStaysAwake(void);
void HoennCinnabarStages(void);             // 2.3 K4: CINNABAR's ON_LOAD
void HoennSetupArmoredMewtwo(void);         // 2.3 K5: the lab's armored MEWTWO
u16 HoennGardenSign(void);                  // 2.3 K34: ERIKA's garden
bool16 HoennGardenSeed(void);
u16 HoennGardenCounts(void);
void HoennCeladonGarden(void);
void HoennKogaSlide(void);
void HoennKogaStudyOnLoad(void);
bool32 HoennKogaTrailPausesSafari(void);
u16 HoennKogaPieces(void);
bool32 HoennStoriesFollowerOverride(u32 *species, bool32 *shiny, bool32 *female); // src/hoenn_stories.c (K25)
const u8 *HoennStoriesFollowerScript(void);
u16 HoennDittoShowFace(void);
u16 HoennDittoFacesSeen(void);
void HoennFamilyAdopt(void);                // 2.3 K8: VAR_0x8004 = the pick (1-3)
u16 HoennStoryGiftLevel(void);            // 2.3 K9: a story gift Pokémon's level
// 2.3 Hoenn stories of the sea, H10-H17 (src/hoenn_stories_sea.c)
bool32 HoennIsSeaStoryTrainer(const struct Trainer *trainer);
void HoennUpdateStoriesSea(void);
u16 HoennSeaDueCall(void);
void HoennBrineySail(void);               // H14
void HoennSeaMapOnLoad(void);             // H15
u16 HoennRaftsHome(void);                 // H15
u16 HoennNotesFound(void);                // H10
u16 HoennCratesFound(void);               // H11
void HoennDerbyTarget(void);              // H12
u16 HoennDerbyJudge(void);                // H12
// 2.3 Hoenn stories H1-H9 (src/hoenn_stories_h1_h9.c)
bool32 HoennIsH1H9Trainer(const struct Trainer *trainer); // H9
u16 HoennScoopTheme(void);
void HoennScoopPushLeads(void);
void HoennScoopAssign(void);
u16 HoennScoopLead(void);
u16 HoennScoopReward(void);
void HoennScoopAir(void);
u16 HoennScoopOnTV(void);
void HoennScoopAnswer(void);
void HoennScoopRoadPair(void);
u16 HoennSeedCount(void);
u16 HoennSeedTake(void);
u16 HoennGardenWatered(void);
u16 HoennGardenDays(void);
u16 HoennGardenDayDone(void);
u16 HoennRareBerry(void);
void HoennFossilPicked(void);
u16 HoennFossilOther(void);
u16 HoennScoutsPassed(void);
u16 HoennScoutIsPassed(void);
u16 HoennScoutPass(void);
void HoennScoutOnlyMon(void);
void HoennScoutOnlyMonDone(void);
void HoennScoutFifty(void);
void HoennScoutFiftyDone(void);
bool32 HoennFaintedAreHealedAfter(void);
u16 HoennScoutAllLocal(void);
u16 HoennScoutNobodyFell(void);
void HoennUpdateStoriesH1H9(void);
u16 HoennStoriesH1H9DueCall(void);
// 2.3 Hoenn stories (src/hoenn_stories_hoenn.c)
bool32 HoennIsHoennStoryTrainer(const struct Trainer *trainer);
void HoennUpdateStoriesHoenn(void);

// 2.3 Hoenn stories H18-H23: WALLY and the MOSSDEEP launch (src/hoenn_stories_wally.c)
void HoennUpdateStoriesWally(void);        // every map load, after HoennUpdateVsSeeker
bool32 HoennIsWallyStoryTrainer(const struct Trainer *trainer);
bool32 HoennWallyFollowerOverride(u32 *species, bool32 *shiny, bool32 *female);
const u8 *HoennWallyFollowerScript(void);
bool32 HoennIsWallyFollowGfx(u32 species); // SpeciesToGraphicsInfo
bool32 HoennWallyOnStep(void);             // TryStartStepCountScript
u16 HoennWallyDueCall(void);               // the event-call chain
bool32 HoennIsTeamsStoryTrainer(const struct Trainer *trainer); // src/hoenn_stories_teams.c: H70-H75
void HoennUpdateStoriesTeams(void);
u16 HoennTeamsDueCall(void);
u16 HoennPagesFound(void);                // H24
u16 HoennTwinsRaceWinner(void);           // H25
void HoennGiveRecipePokeblocks(void);     // H26
u16 HoennShroomishFacingIn(void);         // H29
u16 HoennLeadWeakToStudent(void);         // H31
void HoennTrendSubmitted(const u16 *phrase); // H35 (easy_chat.c hook)
void HoennTrendStart(void);               // H35
void HoennTrendUpdate(void);              // H35 (also dewford_trend.c's daily update)
u16 HoennTrendTurn(void);                 // H35
u16 HoennPowerPanelsDone(void);           // H40
void HoennFeudRecordLead(void);           // K27 (Hoenn end)
u16 HoennFeudSameMon(void);               // K27 (for the Kanto end)
void HoennRydelRunDone(u32 frames, u8 hits); // H41 (hook in FinishCyclingRoadChallenge)
void HoennRydelBufferBoard(void);         // H41
u16 HoennRydelWeeklyItem(void);           // H41
u16 HoennRydelJudge(void);                // H41
void HoennVolbeatShowPrepare(void);       // H43
u16 HoennVolbeatShowRole(void);           // H43
bool16 HoennVolbeatShowIsOn(void);        // H43
bool16 HoennIsCableCarClosed(void);       // H46
void HoennKecleonShopReveal(void);       // H54
u16 HoennBogReadings(void);              // H56
u16 HoennCastformRock(void);             // H57
bool16 HoennPostCheckLate(void);         // H58
bool16 HoennPostDeliver(void);
u16 HoennPostLettersLeft(void);
bool16 HoennPostCanStart(void);
void HoennPortraitBufferLead(void);
void HoennPortraitPaint(void);
u16 HoennPortraitState(void);
u16 HoennPortraitPoster(void);
void HoennPortraitShow(void);
u16 HoennForgeryWatch(void);
bool32 HoennE4OpenHouseToday(void);     // H68
u16 HoennE4OpenHouse(void);              // H68
void HoennUpdateOrbs(void);                // H69 (src/hoenn_stories_orbs.c)
u8 HoennOrbsStormWeather(void);
u16 HoennOrbsDueCall(void);
void HoennDigVentsStart(void);
void HoennUpdateSky(void);                 // RAYQUAZA's story (src/hoenn_stories_sky.c)
u16 HoennSkyDueCall(void);
void HoennSkyLight(void);
void HoennUpdateTemple(void);              // H76 (src/hoenn_stories_temple.c)
u16 HoennTempleDueCall(void);
u16 HoennTempleDoorOpen(void);
u16 HoennBardTownHasWord(void);           // H42
u16 HoennBardSetWord(void);               // H42
u16 HoennBardWordCount(void);             // H42
void HoennBardBufferVerse(void);          // H42
#else
static inline bool32 HoennIsAbsolRoamer(u32 roamerIndex) { (void)roamerIndex; return FALSE; }
static inline bool32 HoennAbsolIsAt(u32 roamerIndex, u8 mapGroup, u8 mapNum) { return FALSE; }
static inline void HoennGetAbsolLocation(u8 *mapGroup, u8 *mapNum) { }
static inline void HoennAbsolWander(void) { }
static inline bool32 HoennRoamerSlotReserved(u32 roamerIndex) { return FALSE; }
static inline void HoennTuneRoamerMon(u32 roamerIndex, struct Pokemon *mon) { }
static inline void HoennRoamerBattleEnded(u32 roamerIndex) { }
#define HOENN_TRAINER_MON_LEVEL(trainer, level) (level)
#endif


// Traded-away Pokémon at their new homes (Dec 16, src/hoenn_trade_memory.c)
struct BoxPokemon;
struct Pokemon;
void HoennTradeMemoryClear(void);
void HoennTradeMemoryRecord(u32 tradeId, struct BoxPokemon *boxmon);
void HoennTradeMemoryRecordNamed(u32 giftId, struct Pokemon *mon);
void HoennTradeMemoryTuneReceived(u32 tradeId, struct Pokemon *mon);
void HoennUpdateTradedMons(void);
const u8 *HoennTradeMemoryFollowerScript(void);
bool32 HoennIsInGameTradeMon(struct Pokemon *mon, u32 tradeId); // src/trade.c
const u8 *HoennMonGreetingSound(u16 species, bool32 happy);     // src/hoenn_specials.c

// SPEED UP (OPTIONS, src/hoenn_speedup.c)
struct SpriteFrameImage;
extern bool8 gHoennSpeedUpPass; // TRUE during an extra callback pass
void HoennSpeedUpFrameStart(void);
void HoennSpeedUpExtraPasses(void (*callbacks)(void));
bool32 HoennSpeedUpVBlankAlreadyPassed(void);
void HoennSpeedUpFieldInput(u16 newKeys);
bool32 HoennSpeedUpReplaceSpriteCopy(u16 index, u16 tileNum, const struct SpriteFrameImage *images);

// 2.3 Vs. Seeker part 2 (src/hoenn_vs_seeker.c)
void HoennUpdateVsSeeker(void);               // map load: the GOLDENROD walk-up, WALLY at the lab
void HoennVsSeekerRematchWon(u16 rematchTrainerId); // CB2_EndRematchBattle
u16 HoennVsSeekerDueCall(void);               // end of the event-call chain
void HoennVsSeekerBufferJournal(void);        // the journal's VS_SEEKER found text
void HoennVsSeekerBufferRoute(void);          // special: STR_VAR_1 = your best rematch route
struct ScriptContext;
void HoennSeek_SeekerNumberLine(struct ScriptContext *ctx); // Vs. Seeker part 3: a phone trainer's VS. SEEKER line
void HoennSeek_RematchTalk(struct ScriptContext *ctx);      // and their small talk after a rematch

#endif // GUARD_HOENN_H
