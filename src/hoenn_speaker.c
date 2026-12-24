// Hoenn & Seek (Dec 14, Aidan): a name card for every named character.
//
// HnS draws a name box above a message whenever gSpeakerName is set
// (`setspeaker` in a script, or the POKéGEAR). Only a handful of scenes set
// it, so instead of editing hundreds of scripts this file picks the speaker
// from the sprite of the person who is talking:
//
//   * When you talk to an object, it becomes the speaker for that script
//     (HoennSpeakerSetPending from GetInteractedObjectEventScript, taken by
//     TryStartInteractionScript once the script has started).
//   * Inside a scene, `applymovement` on an object makes it the speaker, so
//     a cutscene where SILVER walks up and talks gets his card. Moving the
//     player, the camera or your Pokémon doesn't change the speaker.
//   * A trainer who walks up to you after spotting you is the speaker of
//     their intro line.
//   * Every new script starts with no speaker (ScriptContext_SetupScript).
//
// Just before each message is drawn, HoennAutoSpeaker gives the card when
// the speaker's sprite is in sNamedSprites and the text reads as speech.
// It never replaces a card a script set itself (`setspeaker` wins), and it
// leaves narration without one: lines that open with a placeholder and a
// space ("{PLAYER} received…"), with the speaker's own name and a space
// ("KURT is hard at work."), with a "NAME: " label (the text names its own
// speaker), with "(", or with "Obtained", "Received" or "Registered".
//
// Narration that reads like speech ("The KOFFING fled into the dark…") opens with
// {NARRATION} (charmap.txt: a pause of no length, so it draws nothing), on every
// page that needs it. The speaker's card comes back on the next page without it
// (Dec 22 event review).
//
// Text that labels its own speaker ("MAY: Hi!") gets that label as its card
// instead, and the label comes off the text (HoennLabelSpeaker), except on
// signs, TVs and PCs ("EAST: CENTER AREA" stays a sign).
//
// A scene where someone else speaks while a named character is the speaker
// can set the card itself (`setspeaker`), or end the auto card with
// `callnative HoennSeek_NoAutoSpeaker`.
//
// Dec 15 (Aidan's playtest):
//   * One person, one card. Scripts spell some names several ways ("ELM:",
//     "PROF.ELM:", the sprite's "PROF. ELM"); sAliases folds them into one.
//   * The rival's card is "???" until you tell OFFICER JENNY his name in
//     ELM's lab, then the name you gave him (RivalCard), never a fixed
//     "SILVER".
//   * A label holds until someone else speaks: after "ELM: …" ELM's next
//     lines in the same script keep his card (sLabelSpeaker), until a scene
//     moves someone, a new label starts, or the script ends.
//   * Labels that name a role, not a person ("ROCKET:", "KIMONO GIRL:",
//     "PROJECT: M"), never become a card: the label stays in the text, as
//     HnS wrote it (sRoleLabels).

#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_message_box.h"
#include "field_name_box.h"
#include "hoenn.h"
#include "script.h"
#include "string_util.h"
#include "text.h"
#include "window.h"
#include "constants/characters.h"
#include "constants/event_objects.h"
#include "constants/vars.h"

void HoennSeek_NoAutoSpeaker(struct ScriptContext *ctx);

// EWRAM starts zeroed, so these hold graphicsId + 1 (0 = nobody).
static EWRAM_DATA u16 sPendingGfx = 0;
static EWRAM_DATA u16 sSpeakerGfx = 0;
static EWRAM_DATA const u8 *sAutoName = NULL; // the card this file set, if any
static EWRAM_DATA bool8 sPendingIsObject = FALSE;
static EWRAM_DATA bool8 sAfterNarration = FALSE; // the page before opened with {NARRATION}
static EWRAM_DATA bool8 sFromSign = FALSE;   // the script came from a sign, TV, PC…
static EWRAM_DATA const u8 *sLabelSpeaker = NULL; // the last "NAME: " label's card, while it holds
#define LABEL_MAX 16
// Two, because the card on screen points into one of them (gSpeakerName): a new
// label goes into the other, or it would overwrite the name it's compared with
// and "TATE: …\pLIZA: …" would keep TATE's card.
static EWRAM_DATA u8 sLabelNames[2][LABEL_MAX + 1] = {0};

struct NamedSprite
{
    u16 graphicsId;
    const u8 *name;
};

static const u8 sName_Falkner[] = _("FALKNER");
static const u8 sName_Bugsy[] = _("BUGSY");
static const u8 sName_Whitney[] = _("WHITNEY");
static const u8 sName_Morty[] = _("MORTY");
static const u8 sName_Chuck[] = _("CHUCK");
static const u8 sName_Jasmine[] = _("JASMINE");
static const u8 sName_Pryce[] = _("PRYCE");
static const u8 sName_Clair[] = _("CLAIR");
static const u8 sName_Will[] = _("WILL");
static const u8 sName_Koga[] = _("KOGA");
static const u8 sName_Bruno[] = _("BRUNO");
static const u8 sName_Karen[] = _("KAREN");
static const u8 sName_Lance[] = _("LANCE");
static const u8 sName_Brock[] = _("BROCK");
static const u8 sName_Misty[] = _("MISTY");
static const u8 sName_Surge[] = _("LT. SURGE");
static const u8 sName_Erika[] = _("ERIKA");
static const u8 sName_Janine[] = _("JANINE");
static const u8 sName_Sabrina[] = _("SABRINA");
static const u8 sName_Blaine[] = _("BLAINE");
static const u8 sName_Blue[] = _("BLUE");
static const u8 sName_Red[] = _("RED");
static const u8 sName_Silver[] = _("SILVER");
static const u8 sName_Elm[] = _("PROF. ELM");
static const u8 sName_Oak[] = _("PROF. OAK");
static const u8 sName_Birch[] = _("PROF. BIRCH");
static const u8 sName_Kurt[] = _("KURT");
static const u8 sName_Bill[] = _("BILL");
static const u8 sName_Eusine[] = _("EUSINE");
static const u8 sName_Mom[] = _("MOM");
static const u8 sName_Daisy[] = _("DAISY");
static const u8 sName_Fuji[] = _("MR. FUJI");
static const u8 sName_Agatha[] = _("AGATHA");
static const u8 sName_Lorelei[] = _("LORELEI");
static const u8 sName_Giovanni[] = _("GIOVANNI");
static const u8 sName_Archer[] = _("ARCHER");
static const u8 sName_Ariana[] = _("ARIANA");
static const u8 sName_Petrel[] = _("PETREL");
static const u8 sName_Proton[] = _("PROTON");
static const u8 sName_Steven[] = _("STEVEN");
static const u8 sName_Scott[] = _("SCOTT");
static const u8 sName_Anabel[] = _("ANABEL");
static const u8 sName_Brandon[] = _("BRANDON");
static const u8 sName_Greta[] = _("GRETA");
static const u8 sName_Lucy[] = _("LUCY");
static const u8 sName_Noland[] = _("NOLAND");
static const u8 sName_Spenser[] = _("SPENSER");
static const u8 sName_Tucker[] = _("TUCKER");
static const u8 sName_Roxanne[] = _("ROXANNE");
static const u8 sName_Brawly[] = _("BRAWLY");
static const u8 sName_Wattson[] = _("WATTSON");
static const u8 sName_Flannery[] = _("FLANNERY");
static const u8 sName_Norman[] = _("NORMAN");
static const u8 sName_Winona[] = _("WINONA");
static const u8 sName_Tate[] = _("TATE");
static const u8 sName_Liza[] = _("LIZA");
static const u8 sName_Juan[] = _("JUAN");
static const u8 sName_Wallace[] = _("WALLACE");
static const u8 sName_Sidney[] = _("SIDNEY");
static const u8 sName_Phoebe[] = _("PHOEBE");
static const u8 sName_Glacia[] = _("GLACIA");
static const u8 sName_Drake[] = _("DRAKE");
static const u8 sName_Wally[] = _("WALLY");
static const u8 sName_Maxie[] = _("MAXIE");
static const u8 sName_Archie[] = _("ARCHIE");
static const u8 sName_Brendan[] = _("BRENDAN");
static const u8 sName_May[] = _("MAY");
static const u8 sName_Jenny[] = _("JENNY");
static const u8 sName_Bridgette[] = _("BRIDGETTE");
static const u8 sName_Aidan[] = _("AIDAN");
static const u8 sName_Ryan[] = _("RYAN");
static const u8 sName_Dan[] = _("DAN");
static const u8 sName_Robin[] = _("ROBIN");
static const u8 sName_Gordon[] = _("GORDON");
static const u8 sName_Anamaria[] = _("ANAMARIA");
static const u8 sName_Nell[] = _("NELL");

// Sprites that only ever stand for one person. A sprite a script also uses
// for someone else stays out of this list (or that scene sets its own card).
static const struct NamedSprite sNamedSprites[] =
{
    // JOHTO
    { OBJ_EVENT_GFX_FALKNER_HNS, sName_Falkner },
    { OBJ_EVENT_GFX_BUGSY_HNS, sName_Bugsy },
    { OBJ_EVENT_GFX_WHITNEY_HNS, sName_Whitney },
    { OBJ_EVENT_GFX_MORTY_HNS, sName_Morty },
    { OBJ_EVENT_GFX_CHUCK_HNS, sName_Chuck },
    { OBJ_EVENT_GFX_JASMINE_HNS, sName_Jasmine },
    { OBJ_EVENT_GFX_PRYCE_HNS, sName_Pryce },
    { OBJ_EVENT_GFX_CLAIR_HNS, sName_Clair },
    { OBJ_EVENT_GFX_WILL_HNS, sName_Will },
    { OBJ_EVENT_GFX_KOGA_HNS, sName_Koga },
    { OBJ_EVENT_GFX_BRUNO_HNS, sName_Bruno },
    { OBJ_EVENT_GFX_KAREN_HNS, sName_Karen },
    { OBJ_EVENT_GFX_LANCE_HNS, sName_Lance },
    { OBJ_EVENT_GFX_SILVER_HNS, sName_Silver },
    { OBJ_EVENT_GFX_ELM_HNS, sName_Elm },
    { OBJ_EVENT_GFX_KURT_HNS, sName_Kurt },
    { OBJ_EVENT_GFX_KURT_LYING_DOWN_HNS, sName_Kurt },
    { OBJ_EVENT_GFX_EUSINE_HNS, sName_Eusine },
    { OBJ_EVENT_GFX_MOM_HNS, sName_Mom },
    { OBJ_EVENT_GFX_ARCHER_HNS, sName_Archer },
    { OBJ_EVENT_GFX_ARIANA_HNS, sName_Ariana },
    { OBJ_EVENT_GFX_PETREL_HNS, sName_Petrel },
    { OBJ_EVENT_GFX_PROTON_HNS, sName_Proton },
    { OBJ_EVENT_GFX_GIOVANNI_HNS, sName_Giovanni },
    // KANTO
    { OBJ_EVENT_GFX_BROCK_HNS, sName_Brock },
    { OBJ_EVENT_GFX_MISTY_HNS, sName_Misty },
    { OBJ_EVENT_GFX_SURGE_HNS, sName_Surge },
    { OBJ_EVENT_GFX_ERIKA_HNS, sName_Erika },
    { OBJ_EVENT_GFX_JANINE_HNS, sName_Janine },
    { OBJ_EVENT_GFX_SABRINA_HNS, sName_Sabrina },
    { OBJ_EVENT_GFX_BLAINE_HNS, sName_Blaine },
    { OBJ_EVENT_GFX_BLUE_HNS, sName_Blue },
    { OBJ_EVENT_GFX_RED_NORMAL_HNS, sName_Red },
    { OBJ_EVENT_GFX_PROF_OAK_HNS, sName_Oak },
    { OBJ_EVENT_GFX_PROF_OAK, sName_Oak },
    { OBJ_EVENT_GFX_BILL_HNS, sName_Bill },
    { OBJ_EVENT_GFX_BILL, sName_Bill },
    { OBJ_EVENT_GFX_DAISY, sName_Daisy },
    { OBJ_EVENT_GFX_MR_FUJI, sName_Fuji },
    { OBJ_EVENT_GFX_AGATHA, sName_Agatha },
    { OBJ_EVENT_GFX_LORELEI, sName_Lorelei },
    // HOENN
    { OBJ_EVENT_GFX_PROF_BIRCH, sName_Birch },
    { OBJ_EVENT_GFX_STEVEN_HNS, sName_Steven },
    { OBJ_EVENT_GFX_STEVEN, sName_Steven },
    { OBJ_EVENT_GFX_SCOTT_HNS, sName_Scott },
    { OBJ_EVENT_GFX_SCOTT, sName_Scott },
    { OBJ_EVENT_GFX_ROXANNE, sName_Roxanne },
    { OBJ_EVENT_GFX_BRAWLY, sName_Brawly },
    { OBJ_EVENT_GFX_WATTSON, sName_Wattson },
    { OBJ_EVENT_GFX_FLANNERY, sName_Flannery },
    { OBJ_EVENT_GFX_NORMAN, sName_Norman },
    { OBJ_EVENT_GFX_WINONA, sName_Winona },
    { OBJ_EVENT_GFX_TATE, sName_Tate },
    { OBJ_EVENT_GFX_LIZA, sName_Liza },
    { OBJ_EVENT_GFX_JUAN, sName_Juan },
    { OBJ_EVENT_GFX_WALLACE, sName_Wallace },
    { OBJ_EVENT_GFX_SIDNEY, sName_Sidney },
    { OBJ_EVENT_GFX_PHOEBE, sName_Phoebe },
    { OBJ_EVENT_GFX_GLACIA, sName_Glacia },
    { OBJ_EVENT_GFX_DRAKE, sName_Drake },
    { OBJ_EVENT_GFX_WALLY, sName_Wally },
    { OBJ_EVENT_GFX_MAXIE, sName_Maxie },
    { OBJ_EVENT_GFX_ARCHIE, sName_Archie },
    { OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL, sName_Brendan },
    { OBJ_EVENT_GFX_BRENDAN_NORMAL, sName_Brendan },
    { OBJ_EVENT_GFX_RIVAL_MAY_NORMAL, sName_May },
    { OBJ_EVENT_GFX_MAY_NORMAL, sName_May },
    // BATTLE FRONTIER
    { OBJ_EVENT_GFX_ANABEL_HNS, sName_Anabel },
    { OBJ_EVENT_GFX_BRANDON_HNS, sName_Brandon },
    { OBJ_EVENT_GFX_GRETA_HNS, sName_Greta },
    { OBJ_EVENT_GFX_LUCY_HNS, sName_Lucy },
    { OBJ_EVENT_GFX_NOLAND_HNS, sName_Noland },
    { OBJ_EVENT_GFX_SPENSER_HNS, sName_Spenser },
    { OBJ_EVENT_GFX_TUCKER_HNS, sName_Tucker },
    // HOENN & SEEK'S OWN
    { OBJ_EVENT_GFX_OFFICER_JENNY, sName_Jenny },
    { OBJ_EVENT_GFX_HYPE_BEAST_BRIDGETTE, sName_Bridgette },
    { OBJ_EVENT_GFX_SKYDIVER_AIDAN, sName_Aidan },
    { OBJ_EVENT_GFX_ATHLETE_BROCK, sName_Brock },
    { OBJ_EVENT_GFX_RYAN, sName_Ryan },
    { OBJ_EVENT_GFX_DAN, sName_Dan },
    { OBJ_EVENT_GFX_ROBIN, sName_Robin },
    { OBJ_EVENT_GFX_GORDON, sName_Gordon },
    { OBJ_EVENT_GFX_NELL, sName_Nell },
    { OBJ_EVENT_GFX_ANAMARIA, sName_Anamaria },
};

// ---------------------------------------------------------------- one card per person

static const u8 sName_Unknown[] = _("???");
static const u8 sName_Briney[] = _("MR. BRINEY");
static const u8 sName_Cozmo[] = _("COZMO");
static const u8 sName_Baoba[] = _("BAOBA");

// The rival's card. HnS gives him the name "SILVER" from the start, but you
// only learn it when OFFICER JENNY asks you in ELM's lab (the police scene
// moves VAR_NEWBARKTOWN_LABSTATE from 4 to 5 right after NameRival). Before
// that he is "???", like his trainer name in battle; after it, whatever you
// named him.
static const u8 *RivalCard(void)
{
    if (VarGet(VAR_NEWBARKTOWN_LABSTATE) < 5)
        return sName_Unknown;
    return GetExpandedPlaceholder(PLACEHOLDER_ID_RIVAL);
}

struct NameAlias
{
    const u8 *spelling;
    const u8 *card;
};

// Other spellings of a name in the scripts, and the card each one shows.
// The cards match sNamedSprites, so a person reads the same whether the
// card came from their sprite, a label or a phone call.
static const struct NameAlias sAliases[] =
{
    { COMPOUND_STRING("ELM"), sName_Elm },
    { COMPOUND_STRING("PROF.ELM"), sName_Elm },
    { COMPOUND_STRING("OAK"), sName_Oak },
    { COMPOUND_STRING("PROF.OAK"), sName_Oak },
    { COMPOUND_STRING("BIRCH"), sName_Birch },
    { COMPOUND_STRING("SILVER"), sName_Silver },
    { COMPOUND_STRING("SURGE"), sName_Surge },
    { COMPOUND_STRING("MR.FUJI"), sName_Fuji },
    { COMPOUND_STRING("OFFICER JENNY"), sName_Jenny },
    { COMPOUND_STRING("BRINEY"), sName_Briney },
    { COMPOUND_STRING("PROF. COZMO"), sName_Cozmo },
    { COMPOUND_STRING("WARDEN BAOBA"), sName_Baoba },
};

// "NAME: " labels that are a role or a heading, not someone's name. They
// stay in the text and never become a card (Aidan, Dec 15: "a grunt has no
// name tag"). Signs, TVs and PCs keep every label anyway (LabelsAllowed).
static const u8 *const sRoleLabels[] =
{
    // people with no name
    COMPOUND_STRING("ROCKET"), COMPOUND_STRING("GRUNT"), COMPOUND_STRING("KIMONO GIRL"),
    COMPOUND_STRING("MC"), COMPOUND_STRING("FANS"), COMPOUND_STRING("BIG SIS"),
    COMPOUND_STRING("BIG BRO"), COMPOUND_STRING("REFEREE"), COMPOUND_STRING("INTERVIEWER"),
    COMPOUND_STRING("MANAGER"), COMPOUND_STRING("CLERK"), COMPOUND_STRING("GUIDE"),
    COMPOUND_STRING("UNCLE"), COMPOUND_STRING("BEAUTY"), COMPOUND_STRING("FOREMAN"),
    COMPOUND_STRING("DIRECTOR"), COMPOUND_STRING("RUNNER"), COMPOUND_STRING("REPORTER"),
    COMPOUND_STRING("OLD MAN"), COMPOUND_STRING("NURSE"), COMPOUND_STRING("MOTHER"),
    COMPOUND_STRING("CARETAKER"), COMPOUND_STRING("BOY"), COMPOUND_STRING("GIRL"),
    COMPOUND_STRING("BIKER"), COMPOUND_STRING("ANNOUNCER"), COMPOUND_STRING("SCIENTIST"),
    COMPOUND_STRING("SAILOR"), COMPOUND_STRING("MAN"), COMPOUND_STRING("CAPTAIN"),
    COMPOUND_STRING("ATTENDANT"), COMPOUND_STRING("RESEARCHER"), COMPOUND_STRING("WORKER"), COMPOUND_STRING("GENTLEMAN"), COMPOUND_STRING("SECRETARY"),
    COMPOUND_STRING("LINGUIST"), COMPOUND_STRING("ELDER"), COMPOUND_STRING("JUDGE"),
    COMPOUND_STRING("PRESIDENT"), COMPOUND_STRING("CHAIRMAN"), COMPOUND_STRING("GURU"),
    COMPOUND_STRING("VERMILION"), COMPOUND_STRING("SLATEPORT"),
    // headings, not speakers
    COMPOUND_STRING("PROJECT"), COMPOUND_STRING("PASS"), COMPOUND_STRING("RIGHT"),
    COMPOUND_STRING("RADIO"), COMPOUND_STRING("LEADERS"), COMPOUND_STRING("ROOFTOP"),
    COMPOUND_STRING("BATTLE TENT"),
    // H58's list of addresses (HoennSeek_Text_PostLetters)
    COMPOUND_STRING("FORTREE"), COMPOUND_STRING("LILYCOVE"),
};

// The card for a name, whichever way it was spelled.
static const u8 *CardFor(const u8 *name)
{
    u32 i;

    if (name == NULL)
        return NULL;
    for (i = 0; i < ARRAY_COUNT(sAliases); i++)
    {
        if (StringCompare(name, sAliases[i].spelling) == 0)
        {
            name = sAliases[i].card;
            break;
        }
    }
    if (name == sName_Silver)
        return RivalCard();
    return name;
}

static bool32 IsRoleLabel(const u8 *label)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sRoleLabels); i++)
    {
        if (StringCompare(label, sRoleLabels[i]) == 0)
            return TRUE;
    }
    return FALSE;
}

static bool32 SameCard(const u8 *a, const u8 *b)
{
    return StringCompare(CardFor(a), CardFor(b)) == 0;
}

static const u8 *NameOfSprite(u32 stored)
{
    u32 i, graphicsId;

    if (stored == 0)
        return NULL;
    graphicsId = stored - 1;
    for (i = 0; i < ARRAY_COUNT(sNamedSprites); i++)
    {
        if (sNamedSprites[i].graphicsId == graphicsId)
            return CardFor(sNamedSprites[i].name);
    }
    return NULL;
}

static u16 SpriteOfObject(u32 objectEventId)
{
    if (objectEventId >= OBJECT_EVENTS_COUNT || !gObjectEvents[objectEventId].active)
        return 0;
    return gObjectEvents[objectEventId].graphicsId + 1;
}

// Objects that wear a named sprite as a stand-in for something else (HnS
// draws whirlpools, the CELADON elevator, the CERULEAN part, VERMILION's
// SNORLAX and the link attendants with ARCHER, KURT or RED): no card.
extern const u8 EventScript_Whirlpool[];
extern const u8 CeladonDeptElevator_EventScript_Elevator[];
extern const u8 CeruleanCity_Gym_EventScript_MachinePartItem[];
extern const u8 VermilionCity_EventScript_Snorlax[];
extern const u8 Common_EventScript_UnionRoomAttendant[];
extern const u8 Common_EventScript_WirelessClubAttendant[];
extern const u8 Common_EventScript_DirectCornerAttendant[];
extern const u8 UnionRoom_EventScript_Attendant[];

static const u8 *const sStandInScripts[] = {
    EventScript_Whirlpool,
    CeladonDeptElevator_EventScript_Elevator,
    CeruleanCity_Gym_EventScript_MachinePartItem,
    VermilionCity_EventScript_Snorlax,
    Common_EventScript_UnionRoomAttendant,
    Common_EventScript_WirelessClubAttendant,
    Common_EventScript_DirectCornerAttendant,
    UnionRoom_EventScript_Attendant,
};

// GetInteractedObjectEventScript: the object you just talked to.
void HoennSpeakerSetPending(u32 objectEventId, const u8 *script)
{
    u32 i;

    sPendingIsObject = (objectEventId < OBJECT_EVENTS_COUNT);
    for (i = 0; i < ARRAY_COUNT(sStandInScripts); i++)
    {
        if (script == sStandInScripts[i])
        {
            sPendingGfx = 0;
            return;
        }
    }
    sPendingGfx = SpriteOfObject(objectEventId);
}

// TryStartInteractionScript, after the script started: it's that object's.
void HoennSpeakerTakePending(void)
{
    sSpeakerGfx = sPendingGfx;
    sLabelSpeaker = NULL;
    sFromSign = !sPendingIsObject;
    sPendingGfx = 0;
    sPendingIsObject = FALSE;
}

// ScriptContext_SetupScript: a new script starts with no speaker.
void HoennSpeakerOnScriptSetup(void)
{
    sSpeakerGfx = 0;
    sLabelSpeaker = NULL;
    sFromSign = FALSE;
    // A card set by an earlier script (setspeaker, a phone call) that never
    // got a box of its own would otherwise win over this script's speaker.
    if (GetNameboxWindowId() == WINDOW_NONE)
        gSpeakerName = sAutoName = NULL;
}

// A trainer walking up to you after spotting you.
void HoennSpeakerNoteObject(u32 objectEventId)
{
    sSpeakerGfx = SpriteOfObject(objectEventId);
    sLabelSpeaker = NULL;
}

// applymovement: the object a scene moves is the one about to talk. The
// player, the camera and your Pokémon don't count (moving you up to someone
// doesn't change who speaks).
void HoennSpeakerNoteLocalId(u32 localId)
{
    u32 objectEventId;

    if (localId == LOCALID_PLAYER || localId == LOCALID_CAMERA || localId == OBJ_EVENT_ID_FOLLOWER)
        return;
    objectEventId = GetObjectEventIdByLocalId(localId);
    if (objectEventId >= OBJECT_EVENTS_COUNT)
        return;
    if (IS_OW_MON_OBJ(&gObjectEvents[objectEventId]))
        return;
    sSpeakerGfx = SpriteOfObject(objectEventId);
    sLabelSpeaker = NULL; // someone else is about to talk
}

void HoennSeek_NoAutoSpeaker(struct ScriptContext *ctx)
{
    sSpeakerGfx = 0;
    sLabelSpeaker = NULL;
    if (gSpeakerName != NULL && gSpeakerName == sAutoName)
        gSpeakerName = NULL;
}

static bool32 StartsWith(const u8 *str, const u8 *prefix)
{
    while (*prefix != EOS)
    {
        if (*str++ != *prefix++)
            return FALSE;
    }
    return TRUE;
}

static bool32 IsUpperOrPunct(u8 c)
{
    return (c >= CHAR_A && c <= CHAR_Z) || c == CHAR_PERIOD || c == CHAR_SPACE
        || c == CHAR_e_ACUTE || c == CHAR_AMPERSAND || c == CHAR_HYPHEN;
}

static const u8 sObtained[] = _("Obtained");
static const u8 sReceived[] = _("Received");
static const u8 sRegistered[] = _("Registered");
static const u8 sToThePC[] = _("to the PC.");
static const u8 sNicknameAsk[] = _("Do you want to give a nickname");

// Does this page (up to its \p) say so?
static bool32 PageContains(const u8 *str, const u8 *what)
{
    for (; *str != EOS && *str != CHAR_PROMPT_CLEAR; str++)
    {
        if (StartsWith(str, what))
            return TRUE;
    }
    return FALSE;
}

// Does the page open with {NARRATION} (among other codes)?
static bool32 IsMarkedNarration(const u8 *str)
{
    for (; *str == EXT_CTRL_CODE_BEGIN; str += 1 + GetExtCtrlCodeLength(str[1]))
    {
        if (str[1] == EXT_CTRL_CODE_PAUSE && str[2] == 0)
            return TRUE;
    }
    return FALSE;
}

// TRUE if the text reads as the speaker talking, not as narration.
static bool32 IsSpeech(const u8 *str, const u8 *name)
{
    u32 i;

    if (IsMarkedNarration(str))
        return FALSE;
    // Skip text speed, colour and sound codes at the start.
    while (*str == EXT_CTRL_CODE_BEGIN)
        str += 1 + GetExtCtrlCodeLength(str[1]);

    // "{PLAYER} received…", "{STR_VAR_1} grew…"
    if (str[0] == PLACEHOLDER_BEGIN)
        return str[2] != CHAR_SPACE;
    // The same once expanded (a new page is read from expanded text).
    if (StartsWith(str, gSaveBlock2Ptr->playerName)
        && str[StringLength(gSaveBlock2Ptr->playerName)] == CHAR_SPACE)
        return FALSE;
    if (str[0] == CHAR_LEFT_PAREN)
        return FALSE;
    if (StartsWith(str, sObtained) || StartsWith(str, sReceived) || StartsWith(str, sRegistered))
        return FALSE;
    // "The DOLL was transferred to the PC.", "Do you want to give a nickname to this
    // TOTODILE?": the game asks that one, not whoever gave it to you.
    if (PageContains(str, sToThePC) || PageContains(str, sNicknameAsk))
        return FALSE;

    // "KURT is hard at work.", "KESSLER's desk drawer is open." name a
    // character as their subject: narration.
    for (i = 0; i < ARRAY_COUNT(sNamedSprites) + 1; i++)
    {
        const u8 *who = (i == ARRAY_COUNT(sNamedSprites)) ? name : sNamedSprites[i].name;
        u32 len = StringLength(who);
        if (StartsWith(str, who) && (str[len] == CHAR_SPACE || str[len] == CHAR_SGL_QUOTE_RIGHT))
            return FALSE;
    }
    // Any capitalized name followed by "'s" at the very start.
    for (i = 0; i < 14 && str[i] >= CHAR_A && str[i] <= CHAR_Z; i++)
        ;
    if (i >= 2 && str[i] == CHAR_SGL_QUOTE_RIGHT && str[i + 1] == CHAR_s)
        return FALSE;

    // "NAME: …" labels its own speaker.
    for (i = 0; i < 14 && IsUpperOrPunct(str[i]); i++)
        ;
    if (i > 0 && str[i] == CHAR_COLON)
        return FALSE;

    return TRUE;
}

// Called just before a field message is drawn (field_message_box.c).
void HoennAutoSpeaker(const u8 *str)
{
    const u8 *name;

    // A card the script set itself always wins.
    if (gSpeakerName != NULL && gSpeakerName != sAutoName)
        return;

    name = NULL;
    if (ScriptContext_IsEnabled())
    {
        name = NameOfSprite(sSpeakerGfx);
        if (name == NULL)
            name = sLabelSpeaker; // "ELM: …" earlier in this script, still talking
    }
    if (name != NULL && str != NULL && IsSpeech(str, name))
        gSpeakerName = name;
    else
        gSpeakerName = NULL;
    sAutoName = gSpeakerName;
    sAfterNarration = str != NULL && IsMarkedNarration(str);
}

// Called right after the message is expanded into gStringVar4. A line that
// opens with its speaker's label ("MAY: Hi!", most of Emerald's and many of
// Hoenn & Seek's scenes) shows the label as the card instead, and the label
// comes off the text. Signs, TVs and PCs keep theirs ("EAST: CENTER AREA").
// Length of a "NAME: " label at the start of str (0 if none), not counting ": ".
static u32 LabelLength(const u8 *str)
{
    u32 i;

    if (str[0] < CHAR_A || str[0] > CHAR_Z)
        return 0;
    for (i = 0; i < LABEL_MAX && IsUpperOrPunct(str[i]); i++)
        ;
    if (str[i] != CHAR_COLON || str[i + 1] != CHAR_SPACE || str[i - 1] == CHAR_SPACE)
        return 0;
    return i;
}

static bool32 LabelsAllowed(void)
{
    return !sFromSign && !gMsgIsSignPost && ScriptContext_IsEnabled();
}

// Reads a "NAME: " label of length len at str into the sLabelNames buffer that
// isn't on screen. Returns its card (the alias's, the rival's), or NULL for a
// role label.
static const u8 *LabelCard(const u8 *str, u32 len)
{
    u8 *name = sLabelNames[gSpeakerName == sLabelNames[0] || sLabelSpeaker == sLabelNames[0]];

    memcpy(name, str, len);
    name[len] = EOS;
    if (IsRoleLabel(name))
        return NULL;
    return CardFor(name);
}

void HoennLabelSpeaker(u8 *text)
{
    u8 *start = text;
    const u8 *card;
    u32 i;

    if (!LabelsAllowed())
        return;
    while (*start == EXT_CTRL_CODE_BEGIN)
        start += 1 + GetExtCtrlCodeLength(start[1]);
    i = LabelLength(start);
    if (i == 0)
        return;

    card = LabelCard(start, i);
    if (card == NULL)
    {
        // "ROCKET: …": a role, so no card and the label stays. Whoever spoke
        // before has stopped.
        sLabelSpeaker = NULL;
        if (gSpeakerName != NULL && gSpeakerName == sAutoName)
            gSpeakerName = sAutoName = NULL;
        return;
    }

    // A card the script set itself wins over a different label.
    if (gSpeakerName != NULL && gSpeakerName != sAutoName)
    {
        if (!SameCard(gSpeakerName, card))
            return;
    }
    else
    {
        gSpeakerName = card;
        sAutoName = gSpeakerName;
        sLabelSpeaker = card;
        sSpeakerGfx = 0;
    }
    // Take "NAME: " off the text.
    memmove(start, start + i + 2, StringLength(start + i + 2) + 1);
}

// The field message printer cleared the box for a new page (text.c). A page
// that opens with "NAME: " ("…\pMAY: Hi!") switches the card to that name and
// skips the label (a role label drops the card and stays in the text); a page
// of narration (IsSpeech) drops a card this file set. Other pages keep theirs.
void HoennSpeakerNewPage(struct TextPrinter *printer)
{
    const u8 *page = printer->printerTemplate.currentChar;
    const u8 *card;
    bool32 afterNarration = sAfterNarration;
    u32 i;

    if (printer->printerTemplate.windowId != 0 || IsFieldMessageBoxHidden() || !LabelsAllowed())
        return;
    if (gSpeakerName != NULL && gSpeakerName != sAutoName)
        return; // the script's own card
    sAfterNarration = IsMarkedNarration(page);
    while (*page == EXT_CTRL_CODE_BEGIN)
        page += 1 + GetExtCtrlCodeLength(page[1]);

    i = LabelLength(page);
    if (i != 0)
    {
        card = LabelCard(page, i);
        if (card == NULL)
        {
            sLabelSpeaker = NULL;
            if (gSpeakerName != NULL)
            {
                TrySpawnAndShowNamebox(NULL, NAME_BOX_BASE_TILE_NUM);
                sAutoName = NULL;
            }
            return;
        }
        if (gSpeakerName == NULL || !SameCard(gSpeakerName, card))
        {
            TrySpawnAndShowNamebox(card, NAME_BOX_BASE_TILE_NUM);
            sAutoName = gSpeakerName;
        }
        sLabelSpeaker = card;
        sSpeakerGfx = 0;
        printer->printerTemplate.currentChar = page + i + 2;
        return;
    }
    // A page of narration ("{PLAYER} put away…", "KESSLER's desk drawer is
    // open.") drops a card this file set.
    if (gSpeakerName != NULL && !IsSpeech(printer->printerTemplate.currentChar, gSpeakerName))
    {
        TrySpawnAndShowNamebox(NULL, NAME_BOX_BASE_TILE_NUM);
        sAutoName = NULL;
    }
    // After a {NARRATION} page the speaker goes on, card and all. Narration found by
    // its wording doesn't do this: its next page is often more narration.
    else if (gSpeakerName == NULL && afterNarration)
    {
        card = NameOfSprite(sSpeakerGfx);
        if (card == NULL)
            card = sLabelSpeaker;
        if (card != NULL && IsSpeech(printer->printerTemplate.currentChar, card))
        {
            TrySpawnAndShowNamebox(card, NAME_BOX_BASE_TILE_NUM);
            sAutoName = gSpeakerName;
        }
    }
}
