#ifndef GUARD_HOENN_REWARDS_H
#define GUARD_HOENN_REWARDS_H

// Hoenn & Seek (Dec 14, Bryan): what Mom buys with her savings, and the PP UP you get
// for a TM you already own. src/hoenn_rewards.c explains both.

// Mom's gifts are recipes. VAR_MOM_GIFT_ITEM holds HOENN_MOM_GIFT_MARK | the recipe while
// her call is waiting, and VAR_MOM_GIFT_QUANTITY the seed the rolls were made with (never
// 0, which means a decoration), plus HOENN_MOM_GIFT_IN_BAG when some of it went to the BAG.
// The call rolls the same seed again to name what she bought, so nothing more is saved.
#define HOENN_MOM_GIFT_MARK     0xF000
#define HOENN_MOM_GIFT_IN_BAG   0x8000
#define HOENN_MOM_GIFT_BERRIES  15      // recipe of the berry run (0-9 are her ten gifts, in order)
#define HOENN_MOM_MAX_LINES     8
#define HOENN_MOM_LIST_WIDTH    190     // pixels of a phone-window line her list may use

struct HoennMomLine
{
    u16 item;
    u16 quantity;
};

u32 HoennMomGiftLines(u32 recipe, u16 seed, struct HoennMomLine *lines);
u32 HoennMomGiftCost(u32 recipe);
bool32 HoennMomHasRecipe(u32 recipe);

#endif // GUARD_HOENN_REWARDS_H
