// Hoenn & Seek: SPEED UP (OPTIONS, Dec 13, Bryan).
//
// The game runs its callbacks (CB1 and CB2: the overworld, battles, menus) up to
// two or three times per frame, the way the link code already runs them twice
// (AgbMainLoop, src/main.c). Everything that counts frames goes faster: walking,
// text, battle animations, scripts' delays. Music and cries play from the VBlank
// interrupt, so they keep their pace, and play time (PlayTimeCounter_Update) still
// counts real frames.
//
// Only extra passes that fit before the next VBlank run: the longest pass of
// recent frames (in scanlines, forgotten a line every 2 frames) is the estimate,
// and another pass starts only if that many (plus a margin) are left before line
// 160. A pass can still run long now and then (in a busy city at night a pass
// takes 75-145 of a frame's 228 lines): that frame is then shown twice, like a
// lag frame, and the estimate grows. A busy frame just gets fewer passes, so the
// speed caps out: about x2.4 at x3 on an open route, about x1.3 in GOLDENROD at night.
//
// Extra passes see no new key presses (newKeys and the repeat keys are cleared),
// so a press is handled once; held keys stay held. While an extra pass runs,
// gHoennSpeedUpPass is TRUE: RequestSpriteFrameImageCopy and RequestDma3Copy
// (src/sprite.c, src/dma3_manager.c) then replace or skip a copy that's already
// queued for the same place, so three passes don't fill their queues.
//
// Off while: linked, the Bug-Catching Contest's clock or a TRAINER HILL timer
// runs (both count real frames), the CYCLING ROAD time trial runs (K21, it counts
// play time), and the credits roll (they keep time with the music).
//
// The setting is gSaveBlock2Ptr->optionsGameSpeed (0 off, 1 = x2, 2 = x3) and
// optionsGameSpeedPaused, both in SaveBlock2's spare option bits, so older saves
// read OFF. L in the field switches a set speed off and on (not in L=A mode).

#include "global.h"
#include "main.h"
#include "event_data.h"
#include "gba/io_reg.h"
#include "link.h"
#include "overworld.h"
#include "sound.h"
#include "trainer_hill.h"
#include "constants/songs.h"
#include "constants/flags.h"
#include "constants/hoenn_events_2_3.h"
#include "hoenn.h"

#define LINES_PER_FRAME 228
#define VBLANK_LINE     160
#define SPEEDUP_MARGIN  16 // scanlines left over after the longest pass
#define SPEEDUP_DECAY   2  // the remembered longest pass shrinks a scanline every this many frames

EWRAM_DATA bool8 gHoennSpeedUpPass = FALSE;

static EWRAM_DATA u32 sFrameVBlank = 0;
static EWRAM_DATA u8 sFirstPassStart = 0;
static EWRAM_DATA u8 sLongestPass = 0; // scanlines, the longest pass of recent frames

bool32 HoennCreditsRolling(void); // src/credits_hns.c
bool32 HoennIntroRunning(void); // src/intro_hns.c
bool32 HoennTitleScreenRunning(void); // src/title_screen.c

static u32 LinesBetween(u32 from, u32 to)
{
    return (to + LINES_PER_FRAME - from) % LINES_PER_FRAME;
}

static u32 LinesToVBlank(u32 line)
{
    u32 left = (VBLANK_LINE + LINES_PER_FRAME - line) % LINES_PER_FRAME;
    return left == 0 ? LINES_PER_FRAME : left;
}

// 1 = normal speed.
static u32 SpeedUpPasses(void)
{
    u32 speed;

    if (gSaveBlock2Ptr == NULL)
        return 1;
    speed = gSaveBlock2Ptr->optionsGameSpeed;
    if (speed == 0 || gSaveBlock2Ptr->optionsGameSpeedPaused)
        return 1;
    if (gReceivedRemoteLinkPlayers || gLinkTransferringData || Overworld_RecvKeysFromLinkIsRunning())
        return 1;
    if (FlagGet(FLAG_SYS_BUG_CONTEST_MODE) || FlagGet(FLAG_HOENN_CYCLE_RUNNING))
        return 1;
    if (HoennCreditsRolling() || gTrainerHillVBlankCounter != NULL)
        return 1;
    // The intro and title screen are timed to their music, and the save (with
    // its speed setting) is loaded before them at boot.
    if (HoennIntroRunning() || HoennTitleScreenRunning())
        return 1;
    return speed + 1;
}

// src/main.c, right before the frame's first callback pass.
void HoennSpeedUpFrameStart(void)
{
    sFrameVBlank = gMain.vblankCounter1;
    sFirstPassStart = REG_VCOUNT;
}

// src/main.c, right after the frame's first callback pass: the extra passes.
void HoennSpeedUpExtraPasses(void (*callbacks)(void))
{
    u32 passes = SpeedUpPasses();
    u32 measured, estimate, pass, start, lines;

    if (passes <= 1)
    {
        sLongestPass = 0;
        return;
    }
    if (gMain.vblankCounter1 != sFrameVBlank)
        return; // the first pass already ran into the next frame
    // A pass that crosses a tile (the camera draws a new row of the map) costs
    // more than the ones before it, so the estimate is the longest pass of recent
    // frames, forgotten slowly.
    measured = LinesBetween(sFirstPassStart, REG_VCOUNT);
    for (pass = 1; pass < passes; pass++)
    {
        estimate = measured > sLongestPass ? measured : sLongestPass;
        start = REG_VCOUNT;
        if (LinesToVBlank(start) < estimate + SPEEDUP_MARGIN)
            break;
        gMain.newKeys = 0;
        gMain.newKeysRaw = 0;
        gMain.newAndRepeatedKeys = 0;
        gHoennSpeedUpPass = TRUE;
        callbacks();
        gHoennSpeedUpPass = FALSE;
        if (gMain.vblankCounter1 != sFrameVBlank)
        {
            // It ran into the next frame (one frame shown twice): it took longer than
            // the time that was left, so remember that.
            lines = LinesToVBlank(start) + SPEEDUP_MARGIN;
            if (lines > measured)
                measured = lines;
            break;
        }
        lines = LinesBetween(start, REG_VCOUNT);
        if (lines > measured)
            measured = lines;
    }
    if (measured > sLongestPass)
        sLongestPass = measured;
    else if ((sFrameVBlank % SPEEDUP_DECAY) == 0 && sLongestPass != 0)
        sLongestPass--;
}

// src/overworld.c (DoCB1_Overworld), while the player can move: L switches a set
// speed off and on.
void HoennSpeedUpFieldInput(u16 newKeys)
{
    if (!(newKeys & L_BUTTON) || gSaveBlock2Ptr->optionsGameSpeed == 0)
        return;
    if (gSaveBlock2Ptr->optionsButtonMode == OPTIONS_BUTTON_MODE_L_EQUALS_A)
        return;
    gSaveBlock2Ptr->optionsGameSpeedPaused ^= 1;
    PlaySE(gSaveBlock2Ptr->optionsGameSpeedPaused ? SE_SELECT : SE_PIN);
}
