#include "global.h"
#include "mom_savings.h"
#include "main.h"
#include "item.h"
#include "random.h"
#include "constants/items.h"
#include "constants/decorations.h"
#include "constants/vars.h"
#include "constants/flags.h"
#include "event_data.h"
#include "string_util.h"
#include "strings.h"
#include "script.h"
#include "menu_helpers.h"
#include "money.h"
#include "menu.h"
#include "task.h"
#include "sound.h"
#include "constants/songs.h"
#include "text_window.h"
#include "palette.h"
#include "window.h"
#include "bg.h"
#include "fieldmap.h"
#include "constants/map_types.h"
#include "decoration_inventory.h"
#include "randomizer.h"
#include "hoenn_rewards.h"

extern const u8 EventScript_MomGiftCall_Item[];
extern const u8 EventScript_MomGiftCall_Berry[];
extern const u8 EventScript_MomGiftCall_Decoration[];
extern const u8 EventScript_MomGiftCall_Mix[];

#define MAX_PLAYER_MONEY 9999999
#define MOM_GIFT_STARTER_DOLL 0xFFFF

// Hoenn & Seek (Brock, Dec 3): how often Mom shops.
//
// 2.1.3 capped her at one gift a day and berries once a week, because late-game prize
// money had her calling after nearly every battle. Brock preferred fewer, bigger
// purchases to a hard cap, so every threshold below is multiplied by MOM_BULK_FACTOR (15),
// and berries come once per 34,500 saved from battles. Her last two gifts have their own
// lower thresholds (Mom_GiftThreshold): 300,000 for the SNORLAX DOLL, 500,000 for the
// MASTER BALLS.
//
// What she buys (Bryan, Dec 14) is a recipe from src/hoenn_rewards.c, not 15 of one item:
// mixes of things you use up, and only as many held items as a party can use. The cost
// column below is only used for the two dolls (one each, at their normal price); a
// recipe has its own cost.

static const struct MomGiftSequential sMomGifts_Sequential[] = {
    {ITEM_SUPER_POTION,      900,    600,   FALSE},
    {ITEM_REPEL,             4000,   270,   FALSE},
    {ITEM_SILK_SCARF,        7000,   600,   FALSE},
    {MOM_GIFT_STARTER_DOLL,  10000,  1000,   TRUE},
    {ITEM_MOON_STONE,        15000,  2100,  FALSE},
    {ITEM_HYPER_POTION,      19000,  1200,  FALSE},
    {ITEM_LEFTOVERS,         30000,  1500,  FALSE},
    {ITEM_CHOICE_BAND,       40000,  100,   FALSE},
    {DECOR_SNORLAX_DOLL,     50000,  22800, TRUE},
    {ITEM_MASTER_BALL,       100000, 50000, FALSE},
};

#define MOM_ITEMS_SEQUENTIAL_COUNT ARRAY_COUNT(sMomGifts_Sequential)

static const u16 sMomGifts_Berries[] = {
    ITEM_PECHA_BERRY,
    ITEM_RAWST_BERRY,
    ITEM_CHERI_BERRY,
    ITEM_ORAN_BERRY,
    ITEM_CHESTO_BERRY,
    ITEM_ASPEAR_BERRY,
    ITEM_PERSIM_BERRY,
};

#define MOM_BERRIES_COUNT ARRAY_COUNT(sMomGifts_Berries)

static bool8 Mom_CheckSequentialGifts(u32 balance, u16 *purchasedItem);
static bool8 Mom_CheckRandomBerries(u32 newBalance, u32 oldBalance, u16 *purchasedItem);
#if IS_HNS
static void Mom_CountBerrySavings(u32 newBalance, u32 oldBalance);
#endif
static void Mom_AddItemToPC(u16 itemId, u16 quantity, bool8 isDecoration);

void InitMomSavings(void)
{
    struct MomSavingsData *mom = &gSaveBlock1Ptr->momSavings;
    mom->momsMoney = 0;
    mom->normalGiftFlags = 0;
    mom->isSavingMoney = FALSE;
    mom->isInitialized = TRUE;
}

void Mom_EnsureInitialized(void)
{
    struct MomSavingsData *mom = &gSaveBlock1Ptr->momSavings;

    if (mom->isInitialized == TRUE)
        return;

    mom->momsMoney = 0;
    mom->normalGiftFlags = 0;
    mom->isSavingMoney = FALSE;
    mom->isInitialized = TRUE;
}

void Mom_EnableSaving(bool8 enable)
{
    gSaveBlock1Ptr->momSavings.isSavingMoney = enable;
}

bool8 Mom_IsSavingEnabled(void)
{
    return gSaveBlock1Ptr->momSavings.isSavingMoney;
}

u32 Mom_GetBalance(void)
{
    return gSaveBlock1Ptr->momSavings.momsMoney;
}

bool8 Mom_TryDepositMoney(u32 amount)
{
    struct MomSavingsData *mom = &gSaveBlock1Ptr->momSavings;
    u32 oldBalance = mom->momsMoney;

    mom->momsMoney += amount;
    if (mom->momsMoney > MOM_MAX_MONEY)
        mom->momsMoney = MOM_MAX_MONEY;

    Mom_CheckForGiftPurchase(mom->momsMoney, oldBalance, FALSE);
    return TRUE;
}

bool8 Mom_AutoDepositFromBattle(u32 amount)
{
    struct MomSavingsData *mom = &gSaveBlock1Ptr->momSavings;
    u32 oldBalance = mom->momsMoney;

    mom->momsMoney += amount;
    if (mom->momsMoney > MOM_MAX_MONEY)
        mom->momsMoney = MOM_MAX_MONEY;

    Mom_CheckForGiftPurchase(mom->momsMoney, oldBalance, TRUE);
    return TRUE;
}

bool8 Mom_TryWithdrawMoney(u32 amount)
{
    struct MomSavingsData *mom = &gSaveBlock1Ptr->momSavings;

    if (mom->momsMoney < amount)
        return FALSE;

    mom->momsMoney -= amount;
    return TRUE;
}

bool8 Mom_CheckForGiftPurchase(u32 newBalance, u32 oldBalance, bool8 isAutomatic)
{
    u16 purchasedItem = ITEM_NONE;

#if IS_HNS
    // Count battle savings even while a gift call is still waiting, so none are lost.
    if (isAutomatic)
        Mom_CountBerrySavings(newBalance, oldBalance);
#endif
    if (FlagGet(FLAG_MOM_HAS_GIFT))
        return FALSE;

    // A recipe gift is delivered inside Mom_CheckSequentialGifts; a doll comes back here.
    if (Mom_CheckSequentialGifts(newBalance, &purchasedItem))
    {
        if (purchasedItem == MOM_GIFT_STARTER_DOLL)
        {
            switch (VarGet(VAR_STARTER_MON))
            {
                case 0:
                    purchasedItem = DECOR_CHIKORITA_DOLL;
                    break;
                case 1:
                    purchasedItem = DECOR_CYNDAQUIL_DOLL;
                    break;
                case 2:
                    purchasedItem = DECOR_TOTODILE_DOLL;
                    break;
                default:
                    purchasedItem = DECOR_TOGEPI_DOLL;
                    break;
            }
        }

        Mom_AddItemToPC(purchasedItem, 1, TRUE);
        VarSet(VAR_MOM_GIFT_ITEM, purchasedItem);
        VarSet(VAR_MOM_GIFT_QUANTITY, 0);
        FlagSet(FLAG_MOM_HAS_GIFT);
        return TRUE;
    }
    if (FlagGet(FLAG_MOM_HAS_GIFT))
        return TRUE;

    if (isAutomatic && Mom_CheckRandomBerries(newBalance, oldBalance, &purchasedItem))
        return TRUE;

    return FALSE;
}

// The savings Mom waits for before buying gift i: 15x HnS's, capped at what she can hold,
// except her last two (Bryan, Dec 14). At 15x they needed 750,000 and 999,999 saved at
// once, which battle deposits (a quarter of the prize) never reach; now they're end-game
// goals a player gets to by depositing some winnings.
#if IS_HNS
static const u32 sMomLateThresholds[][2] = {
    {DECOR_SNORLAX_DOLL, 300000},
    {ITEM_MASTER_BALL,   500000},
};
#endif

static u32 Mom_GiftThreshold(u32 i)
{
    u32 threshold = sMomGifts_Sequential[i].threshold * MOM_BULK_FACTOR;

#if IS_HNS
    for (u32 k = 0; k < ARRAY_COUNT(sMomLateThresholds); k++)
    {
        if (sMomGifts_Sequential[i].itemId == sMomLateThresholds[k][0])
            return sMomLateThresholds[k][1];
    }
#endif
    return min(threshold, (u32)MOM_MAX_MONEY);
}

// The lines of a recipe, each randomized like a found item when the randomizer is on.
static u32 Mom_GiftLines(u32 recipe, u16 seed, struct HoennMomLine *lines)
{
    u32 n = HoennMomGiftLines(recipe, seed, lines);

#if RANDOMIZER_AVAILABLE
    if (RandomizerFeatureEnabled(RANDOMIZE_FIELD_ITEMS))
    {
        for (u32 i = 0; i < n; i++)
            lines[i].item = RandomizeFoundItem(lines[i].item, 0, 0, 0);
    }
#endif
    return n;
}

// Puts a recipe's items in the PC, or in the BAG where the PC has no room. Everything is
// checked first: if a line fits neither, nothing is delivered (FALSE) and she tries
// again after the next deposit. *usedBag says whether any of it went to the BAG.
static bool8 Mom_DeliverLines(const struct HoennMomLine *lines, u32 n, bool8 *usedBag)
{
    bool8 toBag[HOENN_MOM_MAX_LINES];
    u32 freePcSlots = PC_ITEMS_COUNT - CountUsedPCItemSlots();

    *usedBag = FALSE;
    for (u32 i = 0; i < n; i++)
    {
        toBag[i] = FALSE;
        if (CheckPCHasItem(lines[i].item, 1))
            continue;       // joins its stack
        if (freePcSlots > 0)
        {
            freePcSlots--;
            continue;
        }
        if (!CheckBagHasSpace(lines[i].item, lines[i].quantity))
            return FALSE;
        toBag[i] = TRUE;
    }

    for (u32 i = 0; i < n; i++)
    {
        if (toBag[i] || !AddPCItem(lines[i].item, lines[i].quantity))
        {
            AddBagItem(lines[i].item, lines[i].quantity);
            *usedBag = TRUE;
        }
    }
    return TRUE;
}

// Buys recipe `recipe` for `cost` if it can be delivered, and leaves her call waiting with
// the recipe and the seed, which is all Mom_BufferGiftList needs to name the items.
static bool8 Mom_BuyRecipe(u32 recipe, u32 cost)
{
    struct HoennMomLine lines[HOENN_MOM_MAX_LINES];
    u16 seed = (Random() & 0x7FFF) | 1;
    bool8 usedBag;
    u32 n = Mom_GiftLines(recipe, seed, lines);

    if (n == 0 || !Mom_DeliverLines(lines, n, &usedBag))
        return FALSE;

    gSaveBlock1Ptr->momSavings.momsMoney -= cost;
    VarSet(VAR_MOM_GIFT_ITEM, HOENN_MOM_GIFT_MARK | recipe);
    VarSet(VAR_MOM_GIFT_QUANTITY, seed | (usedBag ? HOENN_MOM_GIFT_IN_BAG : 0));
    FlagSet(FLAG_MOM_HAS_GIFT);
    return TRUE;
}

// Her next gift, in order. A doll is paid for here and returned (TRUE). A recipe is
// bought and delivered here (FALSE, with FLAG_MOM_HAS_GIFT set); one that doesn't fit yet
// waits, and so does everything after it.
static bool8 Mom_CheckSequentialGifts(u32 balance, u16 *purchasedItem)
{
    struct MomSavingsData *mom = &gSaveBlock1Ptr->momSavings;

    for (u32 i = 0; i < MOM_ITEMS_SEQUENTIAL_COUNT; i++)
    {
        if (mom->normalGiftFlags & (1 << i))
            continue;

        if (balance < Mom_GiftThreshold(i))
            continue;

        if (!sMomGifts_Sequential[i].isDecoration)
        {
            if (mom->momsMoney >= HoennMomGiftCost(i) && Mom_BuyRecipe(i, HoennMomGiftCost(i)))
                mom->normalGiftFlags |= (1 << i);
            return FALSE;
        }

        mom->normalGiftFlags |= (1 << i);
        mom->momsMoney -= sMomGifts_Sequential[i].cost;
        *purchasedItem = sMomGifts_Sequential[i].itemId;
        return TRUE;
    }

    return FALSE;
}

// For her call: STR_VAR_1 gets what she bought ("SUPER POTION ×9, ANTIDOTE ×2 and
// AWAKENING ×4"), wrapped to the phone window with a new box every two lines. VAR_RESULT
// is TRUE when some went to the BAG, VAR_0x8004 TRUE for a berry run.
void Mom_BufferGiftList(void)
{
    struct HoennMomLine lines[HOENN_MOM_MAX_LINES];
    u16 quantityVar = VarGet(VAR_MOM_GIFT_QUANTITY);
    u32 recipe = VarGet(VAR_MOM_GIFT_ITEM) & ~HOENN_MOM_GIFT_MARK;
    u32 n = Mom_GiftLines(recipe, quantityVar & ~HOENN_MOM_GIFT_IN_BAG, lines);
    u8 *end = gStringVar1;
    u8 piece[48];
    u32 lineWidth = 0, lineCount = 0;

    gSpecialVar_Result = (quantityVar & HOENN_MOM_GIFT_IN_BAG) != 0;
    gSpecialVar_0x8004 = (recipe == HOENN_MOM_GIFT_BERRIES);
    *end = EOS;

    for (u32 i = 0; i < n; i++)
    {
        u8 *p = piece;
        u32 width;

        p = CopyItemName(lines[i].item, p);
        if (lines[i].quantity > 1)
        {
            *p++ = CHAR_SPACE;
            *p++ = CHAR_MULT_SIGN;
            p = ConvertIntToDecimalStringN(p, lines[i].quantity, STR_CONV_MODE_LEFT_ALIGN, 3);
        }
        if (i + 2 < n)
            *p++ = CHAR_COMMA;
        else if (i + 2 == n)
            p = StringCopy(p, COMPOUND_STRING(" and"));
        *p = EOS;

        width = GetStringWidth(FONT_NORMAL, piece, 0);
        if (lineWidth > 0)
        {
            u32 space = GetStringWidth(FONT_NORMAL, COMPOUND_STRING(" "), 0);
            if (lineWidth + space + width > HOENN_MOM_LIST_WIDTH)
            {
                *end++ = (++lineCount % 2) ? CHAR_NEWLINE : CHAR_PROMPT_CLEAR;
                lineWidth = 0;
            }
            else
            {
                *end++ = CHAR_SPACE;
                lineWidth += space;
            }
        }
        end = StringCopy(end, piece);
        lineWidth += width;
    }
    *end++ = CHAR_EXCL_MARK;
    *end = EOS;
}

#if IS_HNS
// Adds what the last battle put in her savings to VAR_HOENN_MOM_BERRY_SAVED, capped at
// one berry run's worth (34,500 fits a u16).
//
// HnS bought berries whenever the balance crossed another multiple of the threshold.
// Paying for them dropped the balance back under that multiple when she'd only just
// crossed it, so the next small deposit crossed it again: two runs for one threshold's
// worth of savings, and more again after every withdrawal. Counting deposits instead
// makes it exactly one run per 34,500 saved, whatever the balance does.
static void Mom_CountBerrySavings(u32 newBalance, u32 oldBalance)
{
    u32 saved = VarGet(VAR_HOENN_MOM_BERRY_SAVED);

    if (newBalance > oldBalance)
        saved += newBalance - oldBalance;
    if (saved > MOM_RANDOM_THRESHOLD)
        saved = MOM_RANDOM_THRESHOLD;
    VarSet(VAR_HOENN_MOM_BERRY_SAVED, saved);
}
#endif

static bool8 Mom_CheckRandomBerries(u32 newBalance, u32 oldBalance, u16 *purchasedItem)
{
    struct MomSavingsData *mom = &gSaveBlock1Ptr->momSavings;

#if IS_HNS
    // One run per MOM_RANDOM_THRESHOLD saved from battles (Mom_CountBerrySavings), and
    // only when she can pay for it and it fits. Otherwise the savings wait.
    if (VarGet(VAR_HOENN_MOM_BERRY_SAVED) < MOM_RANDOM_THRESHOLD || mom->momsMoney < MOM_BERRY_COST)
        return FALSE;
    if (!Mom_BuyRecipe(HOENN_MOM_GIFT_BERRIES, MOM_BERRY_COST))
        return FALSE;
    VarSet(VAR_HOENN_MOM_BERRY_SAVED, 0);
    return TRUE;
#else
    u32 newTier = newBalance / MOM_RANDOM_THRESHOLD;
    u32 oldTier = oldBalance / MOM_RANDOM_THRESHOLD;

    if (newTier <= oldTier)
        return FALSE;

    u16 berryId = sMomGifts_Berries[Random() % MOM_BERRIES_COUNT];

    mom->momsMoney -= MOM_BERRY_COST;
    *purchasedItem = berryId;
    Mom_AddItemToPC(berryId, MOM_BERRY_QUANTITY, FALSE);
    VarSet(VAR_MOM_GIFT_ITEM, berryId);
    VarSet(VAR_MOM_GIFT_QUANTITY, MOM_BERRY_QUANTITY);
    FlagSet(FLAG_MOM_HAS_GIFT);
    return TRUE;
#endif
}

static bool8 Mom_GiftIsBerry(void)
{
    u16 item = VarGet(VAR_MOM_GIFT_ITEM);
    return (item >= ITEM_CHERI_BERRY && item <= ITEM_ENIGMA_BERRY);
}

static bool8 Mom_GiftIsDecoration(void)
{
    return (VarGet(VAR_MOM_GIFT_QUANTITY) == 0);
}

bool8 Mom_TryTriggerGiftCall(void)
{
    u8 mapType = gMapHeader.mapType;

    if (!FlagGet(FLAG_MOM_HAS_GIFT))
        return FALSE;

    // Mom uses the phone, so respect the Match Call option being turned off.
    if (gSaveBlock3Ptr->challengeSettings.disableMatchCall)
        return FALSE;

    if (mapType != MAP_TYPE_ROUTE && mapType != MAP_TYPE_OCEAN_ROUTE
     && mapType != MAP_TYPE_CITY && mapType != MAP_TYPE_TOWN)
        return FALSE;

    if (VarGet(VAR_MOM_GIFT_ITEM) >= HOENN_MOM_GIFT_MARK)
        ScriptContext_SetupScript(EventScript_MomGiftCall_Mix);
    else if (Mom_GiftIsDecoration())
        ScriptContext_SetupScript(EventScript_MomGiftCall_Decoration);
    else if (Mom_GiftIsBerry())
        ScriptContext_SetupScript(EventScript_MomGiftCall_Berry);
    else
        ScriptContext_SetupScript(EventScript_MomGiftCall_Item);

    return TRUE;
}

// ===== Money Input UI =====

#define MOM_MAX_INPUT 999999

enum {
    WIN_MOM_MONEY,
    WIN_MOM_INPUT,
    WIN_MOM_MESSAGE,
};

static const struct WindowTemplate sMomInputWindowTemplates[] = {
    [WIN_MOM_MONEY] = {
        .bg = 0,
        .tilemapLeft = 1,
        .tilemapTop = 1,
        .width = 10,
        .height = 2,
        .paletteNum = 15,
        .baseBlock = 0x001E,
    },
    [WIN_MOM_INPUT] = {
        .bg = 0,
        .tilemapLeft = 19,
        .tilemapTop = 11,
        .width = 9,
        .height = 2,
        .paletteNum = 15,
        .baseBlock = 0x018E,
    },
    [WIN_MOM_MESSAGE] = {
        .bg = 0,
        .tilemapLeft = 2,
        .tilemapTop = 15,
        .width = 27,
        .height = 4,
        .paletteNum = 15,
        .baseBlock = 0x01A2,
    },
    DUMMY_WIN_TEMPLATE
};

static u32 sMomInputAmount = 0;
static u32 sMomInputMaxAmount = 0;

#define tIsDeposit      data[0]
#define tWindowMoney    data[1]
#define tWindowInput    data[2]
#define tWindowMessage  data[3]

static void Task_MomInput_ShowMessage(u8 taskId);
static void Task_MomInput_InitAmountDialogue(u8 taskId);
static void Task_MomInput_HandleInput(u8 taskId);
static void MomInput_CleanupWindows(u8 taskId);

static void MomInput_DisplayMessage(u8 taskId, const u8 *text, TaskFunc callback)
{
    s16 *data = gTasks[taskId].data;
    DisplayMessageAndContinueTask(taskId, tWindowMessage, 10, 14, FONT_NORMAL, GetPlayerTextSpeedDelay(), text, callback);
    ScheduleBgCopyTilemapToVram(0);
}

static void MomInput_PrintAmount(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    FillWindowPixelBuffer(tWindowInput, PIXEL_FILL(1));
    PrintMoneyAmount(tWindowInput, 0, 1, sMomInputAmount, 0);
}

static void Task_MomInput_ShowMessage(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    const u8 *text = tIsDeposit ? gText_MomHowMuchDeposit : gText_MomHowMuchWithdraw;
    MomInput_DisplayMessage(taskId, text, Task_MomInput_InitAmountDialogue);
}

static void Task_MomInput_InitAmountDialogue(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    DrawStdFrameWithCustomTileAndPalette(tWindowInput, FALSE, 1, 13);
    MomInput_PrintAmount(taskId);
    ScheduleBgCopyTilemapToVram(0);

    gTasks[taskId].func = Task_MomInput_HandleInput;
}

static void Task_MomInput_HandleInput(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (AdjustQuantityAccordingToDPadInput_MomVersion(&sMomInputAmount, sMomInputMaxAmount) == TRUE)
    {
        MomInput_PrintAmount(taskId);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        gSpecialVar_0x8000 = sMomInputAmount;

        if (tIsDeposit)
        {
            RemoveMoney(&gSaveBlock1Ptr->money, sMomInputAmount);
            Mom_TryDepositMoney(sMomInputAmount);
        }
        else
        {
            Mom_TryWithdrawMoney(sMomInputAmount);
            AddMoney(&gSaveBlock1Ptr->money, sMomInputAmount);
        }

        MomInput_CleanupWindows(taskId);
        DestroyTask(taskId);
        ScriptContext_Enable();
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        gSpecialVar_0x8000 = 0;

        MomInput_CleanupWindows(taskId);
        DestroyTask(taskId);
        ScriptContext_Enable();
    }
}

static void MomInput_CleanupWindows(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    RemoveMoneyLabelObject();

    ClearStdWindowAndFrameToTransparent(tWindowMoney, FALSE);
    ClearWindowTilemap(tWindowMoney);
    RemoveWindow(tWindowMoney);

    ClearStdWindowAndFrameToTransparent(tWindowInput, FALSE);
    ClearWindowTilemap(tWindowInput);
    RemoveWindow(tWindowInput);

    ClearDialogWindowAndFrameToTransparent(tWindowMessage, FALSE);
    ClearWindowTilemap(tWindowMessage);
    RemoveWindow(tWindowMessage);

    ScheduleBgCopyTilemapToVram(0);
}

static void MomInput_Open(bool8 isDeposit)
{
    u8 taskId = CreateTask(Task_MomInput_ShowMessage, 8);
    s16 *data = gTasks[taskId].data;

    tWindowMoney = AddWindow(&sMomInputWindowTemplates[WIN_MOM_MONEY]);
    tWindowInput = AddWindow(&sMomInputWindowTemplates[WIN_MOM_INPUT]);
    tWindowMessage = AddWindow(&sMomInputWindowTemplates[WIN_MOM_MESSAGE]);

    DeactivateAllTextPrinters();
    LoadUserWindowBorderGfx(tWindowMoney, 1, BG_PLTT_ID(13));
    LoadMessageBoxGfx(tWindowMoney, 0xA, BG_PLTT_ID(14));
    PutWindowTilemap(tWindowMoney);
    PutWindowTilemap(tWindowMessage);

    tIsDeposit = isDeposit;
    sMomInputAmount = 1;

    if (isDeposit)
        PrintMoneyAmountInMoneyBoxWithBorder(tWindowMoney, 1, 13, GetMoney(&gSaveBlock1Ptr->money));
    else
        PrintMoneyAmountInMoneyBoxWithBorder(tWindowMoney, 1, 13, Mom_GetBalance());

    AddMoneyLabelObject(19, 11);

    if (isDeposit)
    {
        u32 momsRemainingCapacity = MOM_MAX_MONEY - Mom_GetBalance();
        u32 playersAvailableMoney = GetMoney(&gSaveBlock1Ptr->money);
        sMomInputMaxAmount = min(MOM_MAX_INPUT, min(playersAvailableMoney, momsRemainingCapacity));
    }
    else
    {
        u32 playersWalletCapacity = MAX_PLAYER_MONEY - GetMoney(&gSaveBlock1Ptr->money);
        u32 momsAvailableMoney = Mom_GetBalance();
        sMomInputMaxAmount = min(MOM_MAX_INPUT, min(momsAvailableMoney, playersWalletCapacity));
    }

    ScriptContext_Stop();
}

static void Mom_AddItemToPC(u16 itemId, u16 quantity, bool8 isDecoration)
{
    if (isDecoration)
        DecorationAdd(itemId);
    else
        AddPCItem(itemId, quantity);
}

void Special_MomEnableSaving(void)
{
    Mom_EnableSaving(TRUE);
}

void Special_MomDisableSaving(void)
{
    Mom_EnableSaving(FALSE);
}

void Special_MomGetBalance(void)
{
    u32 balance = Mom_GetBalance();
    ConvertIntToDecimalStringN(gStringVar1, balance, STR_CONV_MODE_LEFT_ALIGN, 6);
    StringExpandPlaceholders(gStringVar2, gText_PokedollarVar1);
    gSpecialVar_Result = balance;
}

void Special_MomDeposit(void)
{
    u32 amount = gSpecialVar_0x8000;
    bool8 success = Mom_TryDepositMoney(amount);
    gSpecialVar_Result = success;
}

void Special_MomWithdraw(void)
{
    u32 amount = gSpecialVar_0x8000;
    bool8 success = Mom_TryWithdrawMoney(amount);
    gSpecialVar_Result = success;
}

void Special_MomIsSavingEnabled(void)
{
    gSpecialVar_Result = Mom_IsSavingEnabled();
}

void Special_MomEnsureInitialized(void)
{
    Mom_EnsureInitialized();
}

void Special_MomOpenDepositInput(void)
{
    MomInput_Open(TRUE);
}

void Special_MomOpenWithdrawInput(void)
{
    MomInput_Open(FALSE);
}

#undef tIsDeposit
#undef tWindowMoney
#undef tWindowInput
#undef tWindowMessage
