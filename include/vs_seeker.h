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

#define VSSEEKER_RECHARGE_STEPS 100

// Hoenn & Seek (2.3, Dec 18): how often a trainer with rematch teams answers
// the Seeker, and whether armed rematch trainers walk up to you (only while
// you hold the Seeker; phone-armed rematches stay talk-to, as before).
#define HOENN_VS_SEEKER_ANSWER_PERCENT 31
#if IS_HNS
#define HNS_VS_SEEKER_APPROACH_OK() IsVsSeekerEnabled()
#else
#define HNS_VS_SEEKER_APPROACH_OK() TRUE
#endif

#endif //GUARD_VS_SEEKER_H
