// Hoenn & Seek: SPEED UP (OPTIONS, Dec 13, Bryan).
//
// The game runs its callbacks (CB1 and CB2: the overworld, battles, menus) up to
// two or three times per frame, the way the link code already runs them twice
// (AgbMainLoop, src/main.c). Everything that counts frames goes faster: walking,
// text, battle animations, scripts' delays. Music and cries play from the VBlank
// interrupt, so they keep their pace, and play time (PlayTimeCounter_Update) still
// counts real frames.
//
// Only extra passes that fit before the next VBlank run. The estimate is a
// running average of recent passes (in scanlines) plus a quarter; another pass
// starts only if that many (plus a small margin) are left before line 160.
// Dec 15 (Aidan: "inconsistent, doesn't work in towns"): the estimate used to be
// the longest pass of recent frames, and the longest pass is the one that spawns
// objects coming into view (up to ~115 lines in GOLDENROD, against an average of
// ~55), so busy towns got about x1.4 at both x2 and x3. And a pass that ran past
// VBlank left the rest of that frame unused (WaitForVBlank waited for the next
// one). Now a long pass just runs into the next frame, which starts at once
// (HoennSpeedUpVBlankAlreadyPassed, src/main.c): that VBlank shows the last
// finished pass, as at any lag frame, and nothing is thrown away. Measured
// walking 90 frames (OFF / x2 / x3): Route 29 6 / 11 / 16 tiles, GOLDENROD
// 6 / 11 / 14 (was 6 / 8 / 8); a wild battle's intro 424 / 216 / 152 frames.
// Sound effects, cries and fanfares still play at normal speed, so anything that
// waits for one (level-up jingles, cries in battle) doesn't get faster.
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
// read OFF. L in the field switches a set speed off and on (not in L=A mode),
// and the map-name pop-up says SPEED UP OFF / x2 / x3 (gHoennPopUpText).

#include "global.h"
#include "main.h"
#include "event_data.h"
#include "gba/io_reg.h"
#include "link.h"
#include "map_name_popup.h"
#include "overworld.h"
#include "sound.h"
#include "trainer_hill.h"
#include "constants/songs.h"
#include "constants/flags.h"
#include "constants/hoenn_events_2_3.h"
#include "hoenn.h"

#define LINES_PER_FRAME 228
#define VBLANK_LINE     160
#define SPEEDUP_MARGIN  8 // scanlines left over after the estimated pass

EWRAM_DATA bool8 gHoennSpeedUpPass = FALSE;

static EWRAM_DATA u32 sFrameVBlank = 0;
static EWRAM_DATA u8 sFirstPassStart = 0;
static EWRAM_DATA bool8 sSpedUpFrame = FALSE; // this frame runs with SPEED UP on
static EWRAM_DATA u16 sAveragePass8 = 0; // scanlines x 8, the running average of recent passes

static const u8 sText_SpeedUpOff[] = _("SPEED UP OFF");
static const u8 sText_SpeedUpX2[] = _("SPEED UP x2");
static const u8 sText_SpeedUpX3[] = _("SPEED UP x3");

extern const u8 *gHoennPopUpText; // src/map_name_popup.c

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

// Folds one pass's length (scanlines) into the running average.
static void NotePass(u32 lines)
{
    s32 avg = sAveragePass8;

    if (lines > 255)
        lines = 255;
    avg += ((s32)(lines * 8) - avg) / 4;
    sAveragePass8 = avg;
}

// How long a pass has taken lately (scanlines): the running average plus a quarter.
static u32 PassEstimate(void)
{
    u32 avg = (sAveragePass8 + 7) / 8;
    return avg + avg / 4;
}

// src/main.c, right after the frame's first callback pass: the extra passes.
void HoennSpeedUpExtraPasses(void (*callbacks)(void))
{
    u32 passes = SpeedUpPasses();
    u32 pass, start;

    sSpedUpFrame = (passes > 1);
    if (passes <= 1)
    {
        sAveragePass8 = 0;
        return;
    }
    if (gMain.vblankCounter1 != sFrameVBlank)
        return; // the first pass already ran into the next frame
    NotePass(LinesBetween(sFirstPassStart, REG_VCOUNT));
    for (pass = 1; pass < passes; pass++)
    {
        start = REG_VCOUNT;
        if (LinesToVBlank(start) < PassEstimate() + SPEEDUP_MARGIN)
            break;
        gMain.newKeys = 0;
        gMain.newKeysRaw = 0;
        gMain.newAndRepeatedKeys = 0;
        gHoennSpeedUpPass = TRUE;
        callbacks();
        gHoennSpeedUpPass = FALSE;
        if (gMain.vblankCounter1 != sFrameVBlank)
        {
            // It ran past VBlank: the screen showed the last finished pass, and
            // the next frame starts right away (HoennSpeedUpVBlankAlreadyPassed).
            NotePass(LinesToVBlank(start) + LinesBetween(VBLANK_LINE, REG_VCOUNT));
            break;
        }
        NotePass(LinesBetween(start, REG_VCOUNT));
    }
}

// src/main.c, instead of waiting for VBlank: TRUE when this frame ran sped up and
// its passes already ran past a VBlank (the interrupt has run, so the display was
// updated). Waiting for the next VBlank would leave a whole frame unused, which is
// what made busy towns crawl; the next frame starts at once instead.
bool32 HoennSpeedUpVBlankAlreadyPassed(void)
{
    return sSpedUpFrame && gMain.vblankCounter1 != sFrameVBlank;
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
    // Say so on screen too, in the map-name pop-up: a click alone was easy to miss,
    // and a stray L press looked like SPEED UP had stopped working.
    if (gSaveBlock2Ptr->optionsGameSpeedPaused)
        gHoennPopUpText = sText_SpeedUpOff;
    else
        gHoennPopUpText = gSaveBlock2Ptr->optionsGameSpeed == 1 ? sText_SpeedUpX2 : sText_SpeedUpX3;
    ShowMapNamePopup();
}
