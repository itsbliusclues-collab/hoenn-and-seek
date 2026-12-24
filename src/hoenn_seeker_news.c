// Hoenn & Seek, Vs. Seeker part 5 (Dec 19): area-news calls.
//
// While you hold the VS. SEEKER, a phone trainer's call is news from the
// trainer's own patch of the world, not small talk: SelectMatchCallMessage
// (src/match_call.c) asks HoennAreaNewsText before it picks a general text
// (it writes the call straight into the call's string, so it costs no EWRAM),
// for the route call and for you calling them from the POKéGEAR alike.
//
// The patch is sNewsNear[rematch slot] (tools/hoenn/gen_hoenn_seeker_news.py):
// the trainer's home map section, the sections two connections away and the
// ones a warp from those (caves, towers). The first topic with something in
// that patch wins:
//   1. an event you haven't heard of (a journal entry, told with its rumor),
//      in a region you've reached, that someone in the world would tell you
//      about now (one of its hint lines holds, or its gate in seeker_news.json).
//      The call marks the entry heard;
//   2. today's swarm;
//   3. a festival today;
//   4. special weather today, then tomorrow;
//   5. a leader's weekend spot, once you have their badge and haven't heard of
//      it (marks the leader's journal row heard);
//   6. an OFFICER JENNY case in a city there;
//   else NULL: the trainer's old small talk.
// Topics 2-4 and 6 are told once a day each (sTold, EWRAM: a power cycle
// forgets it, which only means hearing a swarm twice). Events and leaders stop
// on their own once heard.
//
// The text is an opener in the trainer's voice (by class), the news, and a
// closer, word-wrapped here to the call window (names vary in length), two
// lines a box.

#include "global.h"
#include "event_data.h"
#include "hoenn.h"
#include "hoenn_hints.h"
#include "hoenn_time.h"
#include "malloc.h"
#include "overworld.h"
#include "pokemon.h"
#include "random.h"
#include "region_map.h"
#include "string_util.h"
#include "text.h"
#include "vs_seeker.h"
#include "constants/characters.h"
#include "constants/hoenn_events_2_1.h"
#include "constants/rematches.h"
#include "constants/weather.h"

#if IS_HNS

struct NewsVoice
{
    const u8 *const *openers;
    u8 openerCount;
    const u8 *const *closers;
    u8 closerCount;
};

struct NewsNear
{
    const u8 *secs;
    u8 count;
    u8 home;
    u8 voice;
};

struct NewsEvent
{
    const u8 *rumor;
    const u8 *places;
    u8 placeCount;
    u16 entry; // past 255 since the last content came together (Dec 24)
    u16 heardFlag;
    const struct HoennHintCond *gate;
    u8 gateCount;
    bool8 hasGate;
};

struct NewsLeader
{
    const u8 *name;
    u16 beaten;
    u16 heardFlag;
    u8 sec;
};

enum { NEWS_WEATHER_RAIN, NEWS_WEATHER_STORM, NEWS_WEATHER_FOG, NEWS_WEATHER_SNOW, NEWS_WEATHER_COUNT };

#include "data/hoenn_seeker_news.h"

enum { TOPIC_SWARM = 1, TOPIC_FESTIVAL, TOPIC_WEATHER, TOPIC_JENNY };

#define TOLD_MAX 16
#define WRAP_WIDTH 184 // the call window prints from x 32 in 224 px
#define NEWS_TEXT_SIZE 700

static EWRAM_DATA u16 sToldDay = 0;
static EWRAM_DATA u8 sToldCount = 0;
static EWRAM_DATA u16 sTold[TOLD_MAX] = {0};

static const u8 sFestivalSecs[HOENN_FESTIVAL_COUNT] = {
    [HOENN_FESTIVAL_MARKET] = MAPSEC_GOLDENROD_CITY,
    [HOENN_FESTIVAL_DANCE] = MAPSEC_ECRUTEAK_CITY,
    [HOENN_FESTIVAL_LANTERNS] = MAPSEC_MT_PYRE,
    [HOENN_FESTIVAL_FISH] = MAPSEC_SLATEPORT_CITY,
};

static bool32 IsNear(const struct NewsNear *near, u32 sec)
{
    u32 i;

    for (i = 0; i < near->count; i++)
        if (near->secs[i] == sec)
            return TRUE;
    return FALSE;
}

static u16 ToldKey(u32 topic, u32 item)
{
    return (topic << 12) | (item & 0xFFF);
}

static bool32 ToldToday(u32 topic, u32 item)
{
    u32 i;
    u16 key = ToldKey(topic, item);

    if (sToldDay != VarGet(VAR_DAYS) + 1) // + 1: 0 means never set
    {
        sToldDay = VarGet(VAR_DAYS) + 1;
        sToldCount = 0;
    }
    for (i = 0; i < sToldCount; i++)
        if (sTold[i] == key)
            return TRUE;
    return FALSE;
}

static void NoteTold(u32 topic, u32 item)
{
    if (sToldCount < TOLD_MAX)
        sTold[sToldCount++] = ToldKey(topic, item);
}

static bool32 PageReached(u32 page)
{
    switch (page)
    {
    case HOENN_JOURNAL_PAGE_KANTO:
        return HoennMapSecRegionReached(MAPSEC_PALLET_TOWN);
    case HOENN_JOURNAL_PAGE_HOENN:
        return HoennMapSecRegionReached(MAPSEC_LITTLEROOT_TOWN);
    default:
        return TRUE;
    }
}

static u32 MapSecOf(u8 mapGroup, u8 mapNum)
{
    return Overworld_GetMapHeaderByGroupAndId(mapGroup, mapNum)->regionMapSectionId;
}

static void PlaceName(u8 *dest, u32 sec)
{
    GetMapName(dest, sec, 0);
}

// 1. An event near them you haven't heard of. Starts at a random entry so two
// events near the same trainer take turns.
static const u8 *TryEvent(const struct NewsNear *near)
{
    u32 n = ARRAY_COUNT(sNewsEvents), start = Random() % n, k, p;

    for (k = 0; k < n; k++)
    {
        const struct NewsEvent *e = &sNewsEvents[(start + k) % n];
        bool32 here = FALSE;

        for (p = 0; p < e->placeCount && !here; p++)
            here = IsNear(near, e->places[p]);
        if (!here || HoennJournalEntryState(e->entry) != HOENN_JOURNAL_NOT_HEARD
         || !PageReached(HoennJournalEntryPage(e->entry)))
            continue;
        if (e->hasGate ? !HoennHintConditionsHold(e->gate, e->gateCount) : !HoennJournalFlagCanBeHeard(e->heardFlag))
            continue;
        FlagSet(e->heardFlag);
        return e->rumor;
    }
    return NULL;
}

// 2. Today's swarm.
static const u8 *TrySwarm(const struct NewsNear *near)
{
    u8 group, num;
    u16 species;
    u32 sec;

    if (!HoennSwarmToday(&group, &num, &species))
        return NULL;
    sec = MapSecOf(group, num);
    if (!IsNear(near, sec) || !HoennMapSecRegionReached(sec) || ToldToday(TOPIC_SWARM, sec))
        return NULL;
    NoteTold(TOPIC_SWARM, sec);
    FlagSet(FLAG_HOENN_HEARD_DAILY_SWARM);
    PlaceName(gStringVar1, sec);
    StringCopy(gStringVar2, GetSpeciesName(species));
    return sNewsSwarm[Random() % ARRAY_COUNT(sNewsSwarm)];
}

// 3. A festival today.
static const u8 *TryFestival(const struct NewsNear *near)
{
    u32 f;

    for (f = 0; f < HOENN_FESTIVAL_COUNT; f++)
    {
        if (!HoennFestivalIsToday(f) || !IsNear(near, sFestivalSecs[f])
         || !HoennMapSecRegionReached(sFestivalSecs[f]) || ToldToday(TOPIC_FESTIVAL, f))
            continue;
        NoteTold(TOPIC_FESTIVAL, f);
        FlagSet(HoennFestivalHeardFlag(f));
        return sNewsFestival[f];
    }
    return NULL;
}

static u32 WeatherKind(u8 weather)
{
    switch (weather)
    {
    case WEATHER_RAIN:
    case WEATHER_ROUTE123_CYCLE:
        return NEWS_WEATHER_RAIN;
    case WEATHER_RAIN_THUNDERSTORM:
    case WEATHER_DOWNPOUR:
    case WEATHER_ROUTE119_CYCLE:
        return NEWS_WEATHER_STORM;
    case WEATHER_FOG_HORIZONTAL:
    case WEATHER_FOG_DIAGONAL:
        return NEWS_WEATHER_FOG;
    case WEATHER_SNOW:
        return NEWS_WEATHER_SNOW;
    default:
        return NEWS_WEATHER_COUNT;
    }
}

// 4. Special weather today, else tomorrow, on a cycle map near them.
static const u8 *TryWeather(const struct NewsNear *near)
{
    u32 days, i;

    for (days = 0; days < 2; days++)
    {
        for (i = 0; i < HoennWeatherCycleCount(); i++)
        {
            u8 group, num, weather;
            u32 sec, kind;

            HoennWeatherCycleAt(i, &group, &num, &weather);
            sec = MapSecOf(group, num);
            kind = WeatherKind(weather);
            if (kind == NEWS_WEATHER_COUNT || IsPangeaMapSec(sec) || !IsNear(near, sec)
             || !HoennMapSecRegionReached(sec) || !HoennIsSpecialWeatherInDays(group, num, days)
             || ToldToday(TOPIC_WEATHER, sec))
                continue;
            NoteTold(TOPIC_WEATHER, sec);
            PlaceName(gStringVar1, sec);
            return days == 0 ? sNewsWeather_today[kind] : sNewsWeather_tomorrow[kind];
        }
    }
    return NULL;
}

// 5. A leader's weekend spot near them.
static const u8 *TryLeader(const struct NewsNear *near)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sNewsLeaders); i++)
    {
        const struct NewsLeader *l = &sNewsLeaders[i];

        if (!FlagGet(l->beaten) || FlagGet(l->heardFlag) || !IsNear(near, l->sec) || !HoennMapSecRegionReached(l->sec))
            continue;
        FlagSet(l->heardFlag);
        PlaceName(gStringVar1, l->sec);
        StringCopy(gStringVar2, l->name);
        return sNewsLeaderLines[Random() % ARRAY_COUNT(sNewsLeaderLines)];
    }
    return NULL;
}

// 6. OFFICER JENNY working a case near them.
static const u8 *TryJenny(const struct NewsNear *near)
{
    u32 r;

    for (r = 0; r < HOENN_JENNY_REGIONS; r++)
    {
        u16 city;
        u32 sec;

        if (!HoennJennyNewsCity(r, &city))
            continue;
        sec = MapSecOf(city >> 8, city & 0xFF);
        if (!IsNear(near, sec) || !HoennMapSecRegionReached(sec) || ToldToday(TOPIC_JENNY, sec))
            continue;
        NoteTold(TOPIC_JENNY, sec);
        PlaceName(gStringVar1, sec);
        return sNewsJenny[Random() % ARRAY_COUNT(sNewsJenny)];
    }
    return NULL;
}

static bool32 IsBreak(u8 c)
{
    return c == CHAR_SPACE || c == CHAR_NEWLINE || c == CHAR_PROMPT_SCROLL;
}

#define MAX_WORDS 80

struct NewsWord
{
    const u8 *start;
    u8 len;
    u8 width;
    bool8 lineStart; // the word starts a line
};

static u32 WordWidth(const u8 *start, u32 len)
{
    u8 word[64];

    memcpy(word, start, len);
    word[len] = EOS;
    return GetStringWidth(FONT_NORMAL, word, 0);
}

// Word-wraps src into dest, two lines a box. A CHAR_PROMPT_CLEAR in src starts
// a new box (opener, news, closer); other breaks are spaces. A part never ends
// on a line of one word (the convention for all text): the line before gives
// up its last word.
static void Wrap(u8 *dest, const u8 *src, u32 size)
{
    struct NewsWord *words = Alloc(sizeof(struct NewsWord) * MAX_WORDS);
    u32 space = GetStringWidth(FONT_NORMAL, COMPOUND_STRING(" "), 0);
    u32 out = 0;

    if (words == NULL)
    {
        dest[0] = EOS;
        return;
    }
    while (*src != EOS)
    {
        u32 n = 0, i, lineWidth = 0, line = 0, last = 0, prev = 0;

        // One part: up to the next CHAR_PROMPT_CLEAR.
        while (*src != EOS && *src != CHAR_PROMPT_CLEAR && n < MAX_WORDS)
        {
            u32 len = 0;

            if (IsBreak(*src))
            {
                src++;
                continue;
            }
            words[n].start = src;
            while (*src != EOS && !IsBreak(*src) && *src != CHAR_PROMPT_CLEAR && len < 63)
                src++, len++;
            words[n].len = len;
            words[n].width = WordWidth(words[n].start, len);
            n++;
        }
        while (*src == CHAR_PROMPT_CLEAR)
            src++;
        if (n == 0)
            continue;
        for (i = 0; i < n; i++)
        {
            words[i].lineStart = (i == 0 || lineWidth + space + words[i].width > WRAP_WIDTH);
            if (words[i].lineStart)
            {
                prev = last;
                last = i;
                lineWidth = words[i].width;
            }
            else
            {
                lineWidth += space + words[i].width;
            }
        }
        if (last == n - 1 && last > prev + 1) // a lone word on the last line
        {
            words[last].lineStart = FALSE;
            words[last - 1].lineStart = TRUE;
        }
        if (out > 0)
            dest[out++] = CHAR_PROMPT_CLEAR;
        for (i = 0; i < n && out + words[i].len + 2 < size; i++)
        {
            if (i > 0)
                dest[out++] = words[i].lineStart ? ((++line % 2) ? CHAR_NEWLINE : CHAR_PROMPT_CLEAR) : CHAR_SPACE;
            memcpy(&dest[out], words[i].start, words[i].len);
            out += words[i].len;
        }
    }
    dest[out] = EOS;
    Free(words);
}

// Writes the call text into dest (gStringVar4: up to NEWS_TEXT_SIZE bytes) and
// returns TRUE, or FALSE for the trainer's old small talk.
bool32 HoennAreaNewsText(s32 rematchIdx, u8 *dest)
{
    const struct NewsNear *near;
    const struct NewsVoice *voice;
    const u8 *news;
    u8 *raw;
    u8 *p;

    if (!IsVsSeekerEnabled() || rematchIdx < 0 || rematchIdx >= REMATCH_TABLE_ENTRIES)
        return FALSE;
    near = &sNewsNear[rematchIdx];
    if (near->count == 0)
        return FALSE;
    news = TryEvent(near);
    if (news == NULL)
        news = TrySwarm(near);
    if (news == NULL)
        news = TryFestival(near);
    if (news == NULL)
        news = TryWeather(near);
    if (news == NULL)
        news = TryLeader(near);
    if (news == NULL)
        news = TryJenny(near);
    if (news == NULL)
        return FALSE;

    voice = &sNewsVoices[near->voice];
    PlaceName(gStringVar3, near->home);
    raw = Alloc(NEWS_TEXT_SIZE);
    if (raw == NULL)
        return FALSE;
    p = StringExpandPlaceholders(raw, voice->openers[Random() % voice->openerCount]);
    *p++ = CHAR_PROMPT_CLEAR;
    p = StringExpandPlaceholders(p, news);
    *p++ = CHAR_PROMPT_CLEAR;
    StringExpandPlaceholders(p, voice->closers[Random() % voice->closerCount]);
    Wrap(dest, raw, NEWS_TEXT_SIZE);
    Free(raw);
    return TRUE;
}

#endif // IS_HNS
