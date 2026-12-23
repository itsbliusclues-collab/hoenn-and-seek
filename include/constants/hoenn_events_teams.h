#ifndef GUARD_CONSTANTS_HOENN_EVENTS_TEAMS_H
#define GUARD_CONSTANTS_HOENN_EVENTS_TEAMS_H

// Hoenn & Seek 2.3: TEAM AQUA and TEAM MAGMA's stories, H70 to H75
// (src/hoenn_stories_teams.c, data/scripts/hoenn_stories_teams.inc). Included
// by hoenn_events_2_3.h. The numbers are the ones hoenn-docs/last-content-plan.md
// reserves for them: 24 of 2.2 lane A's flags (0x24CC-0x24E3), two of 2.3's
// spare HOENN vars (0x7170-0x7171) and weekly flags +0x15 to +0x17.
#define HOENN_TEAMS_FLAGS            (HOENN_22_LANE_A_FLAGS + 0x0C) // 0x24CC
#define HOENN_TEAMS_FLAGS_COUNT      24

// ---- H70: a rescue a week for the LILYCOVE hideout's desk ------------------
#define FLAG_HOENN_HIDE_RESCUE       (HOENN_TEAMS_FLAGS + 0x00) // whoever's in the water (set on every load unless this map has the call)
#define FLAG_HOENN_WEEKLY_RESCUE     (HOENN_23_HOENN_WEEKLY + 0x15) // this week's rescue is paid
// Low 7 bits: the call that's out, plus one (0 = none). Bit 7: solved, not paid
// yet. High byte: how many have been paid.
#define VAR_HOENN_RESCUE             (HOENN_23_HOENN_VARS_SPARE + 0x00) // 0x7170
#define HOENN_RESCUE_CALL_MASK       0x007F
#define HOENN_RESCUE_SOLVED_BIT      0x0080
#define HOENN_RESCUE_PAID_ONE        0x0100 // added per rescue; also "one is done" for the journal
// specialvar VAR_RESULT, HoennRescueState
#define HOENN_RESCUE_NONE            0
#define HOENN_RESCUE_OUT             1
#define HOENN_RESCUE_SOLVED          2
// specialvar VAR_RESULT, HoennRescueCall (sRescueMaps' order)
#define HOENN_RESCUE_ROUTE108        0
#define HOENN_RESCUE_ROUTE126        1
#define HOENN_RESCUE_ROUTE124        2
#define HOENN_RESCUE_ROUTE125        3
#define HOENN_RESCUE_ROUTE107        4
#define HOENN_RESCUE_ROUTE129        5
#define HOENN_RESCUE_ROUTE105        6
#define HOENN_RESCUE_ROUTE122        7
#define HOENN_RESCUE_CALLS           8
// specialvar VAR_0x8009, HoennRescueReward
#define HOENN_RESCUE_PAY_FIRST       0 // the SEA POSTER and DIVE BALLS
#define HOENN_RESCUE_PAY_BALLS       1
#define HOENN_RESCUE_PAY_PEARL       2
#define HOENN_RESCUE_PAY_STAR        3 // every fourth

// ---- H71: the core samples -------------------------------------------------
#define FLAG_HOENN_CORES_TOLD        (HOENN_TEAMS_FLAGS + 0x01) // the camp's scientist asked
#define FLAG_HOENN_CORE_FIERY        (HOENN_TEAMS_FLAGS + 0x02) // HOENN_CORES_COUNT flags in a row (HoennCoreSamples)
#define FLAG_HOENN_CORE_JAGGED       (HOENN_TEAMS_FLAGS + 0x03)
#define FLAG_HOENN_CORE_ASH          (HOENN_TEAMS_FLAGS + 0x04) // ROUTE 113's digger is beaten and gone
#define FLAG_HOENN_CORE_METEOR       (HOENN_TEAMS_FLAGS + 0x05)
#define HOENN_CORES_COUNT            4
#define FLAG_HOENN_CORES_DONE        (HOENN_TEAMS_FLAGS + 0x06)

// People who are on one map at a time share this: H71's digger (ROUTE 113),
// H72's MAXIE and ARCHIE at the tour's stop, H73's match (ROUTE 109).
#define FLAG_HOENN_HIDE_TEAM_SCENE   (HOENN_TEAMS_FLAGS + 0x07)

// ---- H72: the apology tour -------------------------------------------------
#define FLAG_HOENN_TOUR_AWAY         (HOENN_TEAMS_FLAGS + 0x08) // hides MT. CHIMNEY's MAXIE and the hideout's ARCHIE during the tour
#define VAR_HOENN_TOUR               (HOENN_23_HOENN_VARS_SPARE + 0x01) // 0x7171: the next stop
#define HOENN_TOUR_NONE              0
#define HOENN_TOUR_INSTITUTE         1
#define HOENN_TOUR_SPACE_CENTER      2
#define HOENN_TOUR_SOOTOPOLIS        3
#define HOENN_TOUR_MUSEUM            4
#define HOENN_TOUR_DONE              5
// H69, the stolen ORBS (its own PR), keeps MAXIE and ARCHIE busy while its var
// (the next one, 0x7172) is 1 to 5: the tour doesn't start then.
#define HOENN_TOUR_ORBS_VAR          (HOENN_23_HOENN_VARS_SPARE + 0x02)
#define HOENN_TOUR_ORBS_DONE         6

// ---- H73: the match on ROUTE 109 -------------------------------------------
#define FLAG_HOENN_MATCH_DONE        (HOENN_TEAMS_FLAGS + 0x09)

// ---- H74: three ex-grunts in the wrong jobs --------------------------------
#define FLAG_HOENN_JOB_MET_SPRING    (HOENN_TEAMS_FLAGS + 0x0A) // LAVARIDGE's hot spring (ex-MAGMA)
#define FLAG_HOENN_JOB_MET_HARBOR    (HOENN_TEAMS_FLAGS + 0x0B) // SLATEPORT harbor's fish counter (ex-AQUA)
#define FLAG_HOENN_JOB_MET_GYM       (HOENN_TEAMS_FLAGS + 0x0C) // PETALBURG GYM's door (ex-AQUA)
#define FLAG_HOENN_JOB_SET_SPRING    (HOENN_TEAMS_FLAGS + 0x0D) // you found that one a job
#define FLAG_HOENN_JOB_SET_HARBOR    (HOENN_TEAMS_FLAGS + 0x0E)
#define FLAG_HOENN_JOB_SET_GYM       (HOENN_TEAMS_FLAGS + 0x0F)
#define FLAG_HOENN_HIDE_JOBS_OLD     (HOENN_TEAMS_FLAGS + 0x10) // where they start (hidden once all three are set)
#define FLAG_HOENN_HIDE_JOBS_NEW     (HOENN_TEAMS_FLAGS + 0x11) // where they end up

// ---- H75: ARCHIE's old SHARPEDO --------------------------------------------
#define FLAG_HOENN_SHARPEDO_TOLD     (HOENN_TEAMS_FLAGS + 0x12)
#define FLAG_HOENN_SHARPEDO_FOUND    (HOENN_TEAMS_FLAGS + 0x13) // you followed it to its pack
#define FLAG_HOENN_SHARPEDO_DONE     (HOENN_TEAMS_FLAGS + 0x14) // ARCHIE knows
#define FLAG_HOENN_HIDE_SHARPEDO     (HOENN_TEAMS_FLAGS + 0x15) // ROUTE 124 (set on every load unless you're looking for it)

#define FLAG_HOENN_CALL_BEACH_MATCH  (HOENN_TEAMS_FLAGS + 0x16) // MAY's call (HOENN_CALL_BEACH_MATCH)

#endif // GUARD_CONSTANTS_HOENN_EVENTS_TEAMS_H
