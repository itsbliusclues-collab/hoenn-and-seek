#ifndef GUARD_HOENN_HINTS_H
#define GUARD_HOENN_HINTS_H

// Hoenn & Seek 2.0 (part 7): NPC hint lines, rumors, field notes and forecasts.
// Code and design: src/hoenn_hints.c. Data: data/hoenn/npc_hints.json.

#if IS_HNS
// Conditions, shared by the hint tables and the radio segment table (2.1-02):
// the generators write them from the JSON's "if" lists (gen_hoenn_hints.py's
// cond_c, which gen_hoenn_radio.py reuses).
enum HoennHintCondType
{
    HINT_IF_FLAG,
    HINT_IF_NOT_FLAG,
    HINT_IF_VAR_MIN,
    HINT_IF_VAR_BELOW,
    HINT_IF_STAMPS_MIN,   // Hoenn gym badges (stamp flags)
    HINT_IF_STAMPS_BELOW,
    HINT_IF_BADGES_MIN,   // HnS's 16 Johto + Kanto badges
    HINT_IF_BADGES_BELOW,
    HINT_IF_CAUGHT,       // Pokédex caught flag
    HINT_IF_NOT_CAUGHT,
    HINT_IF_LEVEL_CAP,    // HnS's LEVEL CAP challenge setting is on
    HINT_IF_FOLLOWER,     // 2.1-21: the Pokémon following you is this species
    HINT_IF_PARTY,        // 2.1-21: this species is in your party (not an egg)
    HINT_IF_DEFEATED,     // 2.1-21: you've beaten this trainer (HasTrainerBeenFought)
    // 2.3 P8 (people who react to you):
    HINT_IF_FOLLOWER_TYPE,   // the Pokémon following you has this type (id = TYPE_X)
    HINT_IF_FOLLOWER_ANY,    // a Pokémon is following you
    HINT_IF_FOLLOWER_SHINY,  // the Pokémon following you is shiny
    HINT_IF_TIME,            // GetTimeOfDay() == id (TIME_MORNING...)
    HINT_IF_WEATHER,         // the weather here is in group id (HINT_WEATHER_*)
    HINT_IF_JOURNAL_MIN,     // at least value SEEKER'S JOURNAL entries found
    HINT_IF_IN_HOENN,        // value TRUE: in Hoenn; FALSE: in Johto/Kanto (or elsewhere)
    // Dec 19 (errands, src/hoenn_errands.c):
    HINT_IF_ITEM,             // at least value of item id in the BAG
    HINT_IF_PARTY_TYPE,       // a party Pokémon (not an egg) has type id
    HINT_IF_KANTO_BADGES_MIN, // at least value KANTO badges (FLAG_BADGE09_GET..16)
    HINT_IF_WEEKDAY,          // GetDayOfWeek() == id (HOENN_SUNDAY...)
    HINT_IF_PARTY_TYPE_KINDS, // at least value different species of type id in the party
    HINT_IF_PARTY_BALL,       // a party Pokémon (not an egg) was caught in ball id (BALL_X)
    HINT_IF_KNOWS_MOVE,       // a party Pokémon (not an egg) knows move id
    HINT_IF_DOLLS_MIN,        // at least value dolls owned (decoration PC, DECORCAT_DOLL)
    HINT_IF_PARTY_EGG,        // an EGG in the party
    HINT_IF_DEX_CAUGHT_MIN,   // at least value species caught (national POKéDEX)
    HINT_IF_BASE_DECOR_MIN,   // at least value decorations placed in your own SECRET BASE
    HINT_IF_PARTY_RIBBON,     // a party Pokémon (not an egg) has a contest RIBBON
    HINT_IF_UNOWN_LETTERS_MIN, // at least value different UNOWN letters in the party and the PC boxes
    HINT_IF_PARTY_HATCHED,    // a party Pokémon hatched from an EGG (met at level 0); id a TYPE, or TYPE_NONE for any
    HINT_IF_STARTER_PARTY,    // a Pokémon of your starter's line is in the party; its nickname is in STR_VAR_1
    HINT_IF_VAR_BITS,         // bits of var id hold a number (HINT_VAR_BITS): a story that packs several counts in one var
};

// HINT_IF_VAR_BITS's value: `width` bits (1-4) from bit `shift` equal `value`.
#define HINT_VAR_BITS(shift, width, value) ((shift) | (((width) - 1) << 4) | ((value) << 8))

// HINT_IF_WEATHER's groups (gen_hoenn_hints.py's WEATHER_GROUPS).
enum HoennHintWeather
{
    HINT_WEATHER_RAIN,  // rain, thunderstorm, downpour
    HINT_WEATHER_SNOW,
    HINT_WEATHER_FOG,
    HINT_WEATHER_SAND,
    HINT_WEATHER_ASH,
    HINT_WEATHER_SUN,   // drought (harsh sun)
};

struct HoennHintCond
{
    u8 type;
    u16 id;     // flag, var or species
    u16 value;  // var / badge threshold
};

bool32 HoennHintConditionsHold(const struct HoennHintCond *conds, u32 count);

struct ScriptContext;
// callnatives used by data/scripts/hoenn_hints.inc (generated)
void HoennSeek_NpcHint(struct ScriptContext *ctx);
void HoennSeek_FieldNotesCount(struct ScriptContext *ctx);
void HoennSeek_FieldNotesHint(struct ScriptContext *ctx);
void HoennSeek_Forecast(struct ScriptContext *ctx);
#endif

#endif // GUARD_HOENN_HINTS_H
