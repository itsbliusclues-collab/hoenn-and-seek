#include "global.h"
#include "event_data.h"
#include "item.h"
#include "script.h"
#include "string_util.h"
#include "hoenn_rewards.h"
#include "constants/items.h"

// Hoenn & Seek (Dec 14, Bryan): rewards that shouldn't pile up.
//
// MOM'S GIFTS. Since 2.1.4 she shops 15x less often and buys 15x as much, which made
// sense for potions but not for 15 SILK SCARVES or 75 of one BERRY. Each of her gifts is
// now a recipe:
//   - things you use up (potions, repels, berries, evolution stones) are rolled from a
//     weighted list, as if she shopped for them one at a time: 15 rolls of a medicine
//     list, 15 rolls of 5 berries, 6 stones with no more than 2 of a kind;
//   - things a Pokemon holds are bought in the numbers a party can use: SILK SCARF plus
//     2 other type items (no repeats), 2 LEFTOVERS, one each of the CHOICE items, and
//     3 MASTER BALLS (Bryan: "3 is more than enough").
// The rolls come from a 15-bit seed kept in VAR_MOM_GIFT_QUANTITY, so her call can roll
// them again to say what she bought (src/mom_savings.c, Mom_BufferGiftList).
//
// TMs YOU ALREADY HAVE. With INFINITE TMs on, a second copy of a TM is nothing, so the
// give, item-ball and hidden-item scripts (data/scripts/obtain_item.inc) call
// HoennSeek_SwapOwnedTm first: a TM that's already in your BAG or PC becomes a PP UP,
// and "You already have TM05, so you got a PP UP instead!" comes first.

struct MomPick
{
    u16 item;
    u8 weight;
};

struct MomRecipe
{
    const struct HoennMomLine *fixed;   // always bought
    u8 fixedCount;
    const struct MomPick *pool;         // rolled from
    u8 poolCount;
    u8 rolls;
    u8 perRoll;                         // bought per roll
    u8 maxEach;                         // most of one item from the rolls (0 = no limit)
    u32 cost;                           // what the whole gift costs her
};

#define FIXED(arr) .fixed = arr, .fixedCount = ARRAY_COUNT(arr)
#define POOL(arr)  .pool = arr, .poolCount = ARRAY_COUNT(arr)

// 0: the first gift (13,500 saved): a medicine run.
static const struct MomPick sPool_Medicine[] = {
    {ITEM_SUPER_POTION,  5},
    {ITEM_ANTIDOTE,      1},
    {ITEM_PARALYZE_HEAL, 1},
    {ITEM_AWAKENING,     1},
    {ITEM_BURN_HEAL,     1},
    {ITEM_ICE_HEAL,      1},
};

// 1: repels of every strength.
static const struct MomPick sPool_Repels[] = {
    {ITEM_REPEL,       2},
    {ITEM_SUPER_REPEL, 2},
    {ITEM_MAX_REPEL,   1},
};

// 2: the SILK SCARF and two other type items.
static const struct HoennMomLine sFixed_SilkScarf[] = {{ITEM_SILK_SCARF, 1}};
static const struct MomPick sPool_TypeItems[] = {
    {ITEM_CHARCOAL,       1},
    {ITEM_MYSTIC_WATER,   1},
    {ITEM_MIRACLE_SEED,   1},
    {ITEM_MAGNET,         1},
    {ITEM_NEVER_MELT_ICE, 1},
    {ITEM_BLACK_BELT,     1},
    {ITEM_POISON_BARB,    1},
    {ITEM_SOFT_SAND,      1},
    {ITEM_SHARP_BEAK,     1},
    {ITEM_TWISTED_SPOON,  1},
    {ITEM_SILVER_POWDER,  1},
    {ITEM_HARD_STONE,     1},
    {ITEM_SPELL_TAG,      1},
    {ITEM_DRAGON_FANG,    1},
    {ITEM_BLACK_GLASSES,  1},
    {ITEM_METAL_COAT,     1},
};

// 4: evolution stones.
static const struct MomPick sPool_Stones[] = {
    {ITEM_MOON_STONE,    1},
    {ITEM_FIRE_STONE,    1},
    {ITEM_WATER_STONE,   1},
    {ITEM_THUNDER_STONE, 1},
    {ITEM_LEAF_STONE,    1},
    {ITEM_SUN_STONE,     1},
};

// 5: the late-game medicine run.
static const struct MomPick sPool_BigMedicine[] = {
    {ITEM_HYPER_POTION, 3},
    {ITEM_FULL_HEAL,    2},
    {ITEM_REVIVE,       2},
    {ITEM_MAX_POTION,   1},
};

static const struct HoennMomLine sFixed_Leftovers[] = {{ITEM_LEFTOVERS, 2}};
static const struct HoennMomLine sFixed_Choice[] = {
    {ITEM_CHOICE_BAND,  1},
    {ITEM_CHOICE_SPECS, 1},
    {ITEM_CHOICE_SCARF, 1},
};
static const struct HoennMomLine sFixed_MasterBalls[] = {{ITEM_MASTER_BALL, 3}};

// The berry run: 15 rolls of 5, every 34,500 she saves from battles.
static const struct MomPick sPool_Berries[] = {
    {ITEM_PECHA_BERRY,  1},
    {ITEM_RAWST_BERRY,  1},
    {ITEM_CHERI_BERRY,  1},
    {ITEM_ORAN_BERRY,   1},
    {ITEM_CHESTO_BERRY, 1},
    {ITEM_ASPEAR_BERRY, 1},
    {ITEM_PERSIM_BERRY, 1},
};

// Indexed like sMomGifts_Sequential (src/mom_savings.c); the two dolls (3 and 8) have no
// recipe. The costs are what HnS charged per item times how many she now buys.
static const struct MomRecipe sRecipes[HOENN_MOM_GIFT_BERRIES + 1] = {
    [0] = { POOL(sPool_Medicine), .rolls = 15, .perRoll = 1, .cost = 15 * 600 },
    [1] = { POOL(sPool_Repels), .rolls = 15, .perRoll = 1, .cost = 15 * 270 },
    [2] = { FIXED(sFixed_SilkScarf), POOL(sPool_TypeItems), .rolls = 2, .perRoll = 1, .maxEach = 1, .cost = 3 * 600 },
    [4] = { POOL(sPool_Stones), .rolls = 6, .perRoll = 1, .maxEach = 2, .cost = 6 * 2100 },
    [5] = { POOL(sPool_BigMedicine), .rolls = 15, .perRoll = 1, .cost = 15 * 1200 },
    [6] = { FIXED(sFixed_Leftovers), .cost = 2 * 1500 },
    [7] = { FIXED(sFixed_Choice), .cost = 3 * 100 },
    [9] = { FIXED(sFixed_MasterBalls), .cost = 3 * 50000 },
    [HOENN_MOM_GIFT_BERRIES] = { POOL(sPool_Berries), .rolls = 15, .perRoll = 5, .cost = 15 * 100 },
};

// HoennMomGiftLines counts rolls in an array the size of the longest pool.
STATIC_ASSERT(ARRAY_COUNT(sPool_TypeItems) >= ARRAY_COUNT(sPool_Medicine)
           && ARRAY_COUNT(sPool_TypeItems) >= ARRAY_COUNT(sPool_Berries)
           && ARRAY_COUNT(sPool_TypeItems) >= ARRAY_COUNT(sPool_BigMedicine), MomCountsBigEnough);

bool32 HoennMomHasRecipe(u32 recipe)
{
    return recipe < ARRAY_COUNT(sRecipes) && (sRecipes[recipe].fixedCount || sRecipes[recipe].poolCount);
}

u32 HoennMomGiftCost(u32 recipe)
{
    return HoennMomHasRecipe(recipe) ? sRecipes[recipe].cost : 0;
}

// The same seed always gives the same rolls.
static u16 NextRoll(u32 *state)
{
    *state = *state * 1103515245 + 12345;
    return *state >> 16;
}

// What gift `recipe` is made of for this seed: the fixed items first, then the rolled
// ones in their list's order, each item once with its total. Returns how many lines.
u32 HoennMomGiftLines(u32 recipe, u16 seed, struct HoennMomLine *lines)
{
    const struct MomRecipe *r;
    u16 counts[ARRAY_COUNT(sPool_TypeItems)] = {0};
    u32 state, total = 0, n = 0, i;

    if (!HoennMomHasRecipe(recipe))
        return 0;
    r = &sRecipes[recipe];

    for (i = 0; i < r->poolCount; i++)
        total += r->pool[i].weight;

    state = seed * 0x9E3779B1u + recipe;
    for (i = 0; i < r->rolls; i++)
    {
        u32 pick = NextRoll(&state) % total, k;

        for (k = 0; k < r->poolCount && pick >= r->pool[k].weight; k++)
            pick -= r->pool[k].weight;
        // At its limit: take the next item down the list that isn't (the lists are long
        // enough that one always is).
        if (r->maxEach)
        {
            u32 tries;
            for (tries = 0; tries < r->poolCount && counts[k] >= r->maxEach * r->perRoll; tries++)
                k = (k + 1) % r->poolCount;
        }
        counts[k] += r->perRoll;
    }

    for (i = 0; i < r->fixedCount && n < HOENN_MOM_MAX_LINES; i++)
        lines[n++] = r->fixed[i];
    for (i = 0; i < r->poolCount && n < HOENN_MOM_MAX_LINES; i++)
    {
        if (counts[i])
        {
            lines[n].item = r->pool[i].item;
            lines[n].quantity = counts[i];
            n++;
        }
    }
    return n;
}

// ---- TMs you already have ----

// callnative HoennSeek_SwapOwnedTm + .2byte item var, .2byte quantity var.
// VAR_RESULT TRUE: the TM was swapped for a PP UP and its name is in STR_VAR_1.
void HoennSeek_SwapOwnedTm(struct ScriptContext *ctx)
{
    u16 itemVar = ScriptReadHalfword(ctx);
    u16 quantityVar = ScriptReadHalfword(ctx);
    u16 item = VarGet(itemVar);
    u32 tm = GetItemTMHMIndex(item);

    gSpecialVar_Result = FALSE;
    if (gSaveBlock3Ptr->challengeSettings.tx_Mode_InfiniteTMs != 1)
        return;
    if (tm < 1 || tm > NUM_TECHNICAL_MACHINES)
        return;     // not a TM (HMs come with their own flags)
    if (!CheckBagHasItem(item, 1) && !CheckPCHasItem(item, 1))
        return;

    CopyItemName(item, gStringVar1);
    VarSet(itemVar, ITEM_PP_UP);
    VarSet(quantityVar, 1);
    gSpecialVar_Result = TRUE;
}
