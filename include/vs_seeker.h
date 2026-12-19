#ifndef GUARD_VS_SEEKER_H
#define GUARD_VS_SEEKER_H

#include "global.h"

void Task_InitVsSeekerAndCheckForTrainersOnScreen(u8 taskId);
bool8 UpdateVsSeekerStepCounter(void);
void MapResetTrainerRematches(u16 mapGroup, u16 mapNum);
void ClearRematchMovementByTrainerId(void);
u16 GetRematchTrainerIdVSSeeker(u16 trainerId);
bool32 IsVsSeekerEnabled(void);
void NativeVsSeekerRematchId(struct ScriptContext *ctx);

#if IS_HNS
// Hoenn & Seek (2.3 part 2): your reputation shortens the recharge (100, 75,
// then 50 steps: src/hoenn_vs_seeker.c). The old phone counter's values above
// this never mean a charge, so that check keeps the stock 100.
u8 HoennVsSeekerRechargeSteps(void);
#define VSSEEKER_RECHARGE_STEPS HoennVsSeekerRechargeSteps()
#define VSSEEKER_RECHARGE_STEPS_MAX 100
#else
#define VSSEEKER_RECHARGE_STEPS 100
#define VSSEEKER_RECHARGE_STEPS_MAX 100
#endif

// Hoenn & Seek (2.3, Dec 18): how often a trainer with rematch teams answers
// the Seeker, and whether armed rematch trainers walk up to you (only while
// you hold the Seeker; phone-armed rematches stay talk-to, as before).
#define HOENN_VS_SEEKER_ANSWER_PERCENT 31
#if IS_HNS
#define HNS_VS_SEEKER_APPROACH_OK() IsVsSeekerEnabled()
// Part 2: 31%, 50% from 25 rematch wins, 100% on a route where you've beaten
// every rematch trainer again; +2 tiles of sight for armed trainers from 50.
u8 HoennVsSeekerAnswerPercent(u16 firstBattleTrainerId);
struct ObjectEvent;
u8 HoennVsSeekerSightBonus(struct ObjectEvent *trainerObj);
// Hoenn & Seek (Vs. Seeker part 3): a gift trainer answering has a gift waiting (src/match_call.c).
bool32 HnsVsSeekerGiftAnswer(u16 firstBattleTrainerId);
#else
#define HNS_VS_SEEKER_APPROACH_OK() TRUE
#endif

#endif //GUARD_VS_SEEKER_H
