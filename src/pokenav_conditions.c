#include "global.h"
#include "data.h"
#include "decompress.h"
#include "main.h"
#include "menu_specialized.h"
#include "mon_markings.h"
#include "pokenav.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "sound.h"
#include "string_util.h"
#include "strings.h"
#include "text.h"
#include "constants/songs.h"

#define CONDITION_MONS_LOADED 3

struct Pokenav_ConditionMenu
{
    u32 monPal[CONDITION_MONS_LOADED][0x20];
    u8 fill[0x180];
    u32 monPicGfx[CONDITION_MONS_LOADED][MON_PIC_SIZE];
    bool8 inSearchMode;
    s16 toLoadListIndex;
    u32 (*callback)(struct Pokenav_ConditionMenu *);
    u8 fill2[0x18];
    u8 locationText[CONDITION_MONS_LOADED][BOX_NAME_LENGTH + 1];
    u8 nameText[CONDITION_MONS_LOADED][POKEMON_NAME_BUFFER_SIZE];
    u8 levelText[CONDITION_MONS_LOADED][16];
    struct ConditionGraph graph;
    u8 numSparkles[CONDITION_MONS_LOADED];
    u8 monMarks[CONDITION_MONS_LOADED];
    s8 loadId;
    s8 nextLoadIdDown;
    s8 nextLoadIdUp;
    s8 toLoadId;
    u8 state;
};

static void InitPartyConditionListParameters(void);
static void InitSearchResultsConditionList(void);
static u32 HandleConditionMenuInput(struct Pokenav_ConditionMenu *);
static u32 GetConditionReturnCallback(struct Pokenav_ConditionMenu *);
static u32 OpenMarkingsMenu(struct Pokenav_ConditionMenu *);
static u8 ConditionGraphHandleDpadInput(struct Pokenav_ConditionMenu *);
static u8 SwitchConditionSummaryIndex(bool8);
static void CopyMonNameLevelLocation(s16, u8);
static void GetMonConditionGraphData(s16, u8);
static void ConditionGraphDrawMonPic(s16, u8);

bool32 PokenavCallback_Init_ConditionGraph_Party(void)
{
    struct Pokenav_ConditionMenu *menu = AllocSubstruct(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU, sizeof(struct Pokenav_ConditionMenu));

    if (menu == NULL)
        return FALSE;

    ConditionGraph_Init(&menu->graph);
    InitPartyConditionListParameters();
    gKeyRepeatStartDelay = 20;
    menu->callback = HandleConditionMenuInput;
    return TRUE;
}

bool32 PokenavCallback_Init_ConditionGraph_Search(void)
{
    struct Pokenav_ConditionMenu *menu = AllocSubstruct(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU, sizeof(struct Pokenav_ConditionMenu));

    if (menu == NULL)
        return FALSE;

    ConditionGraph_Init(&menu->graph);
    InitSearchResultsConditionList();
    gKeyRepeatStartDelay = 20;
    menu->callback = HandleConditionMenuInput;
    return TRUE;
}

u32 GetConditionGraphMenuCallback(void)
{
    struct Pokenav_ConditionMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU);

    return menu->callback(menu);
}

static u32 HandleConditionMenuInput(struct Pokenav_ConditionMenu *menu)
{
    struct PokenavMonList *monListPtr = GetSubstructPtr(POKENAV_SUBSTRUCT_MON_LIST);
    u32 ret = ConditionGraphHandleDpadInput(menu);

    if (ret == CONDITION_FUNC_NONE)
    {
        if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            menu->callback = GetConditionReturnCallback;
            ret = CONDITION_FUNC_RETURN;
        }
        else if (JOY_NEW(A_BUTTON))
        {
            if (!menu->inSearchMode)
            {
                // In Party mode, pressing A only applies to the Cancel button
                if (monListPtr->currIndex == monListPtr->listCount - 1)
                {
                    // Cancel
                    PlaySE(SE_SELECT);
                    menu->callback = GetConditionReturnCallback;
                    ret = CONDITION_FUNC_RETURN;
                }
            }
            else
            {
                // In Search mode pressing A brings up the markings menu
                PlaySE(SE_SELECT);
                ret = CONDITION_FUNC_ADD_MARKINGS;
                menu->callback = OpenMarkingsMenu;
            }
        }
    }

    return ret;
}

static u32 OpenMarkingsMenu(struct Pokenav_ConditionMenu *menu)
{
    struct PokenavMonList *monListPtr;
    u8 markings;
    u32 ret = CONDITION_FUNC_NONE, boxId, monId;

    if (!HandleMonMarkingsMenuInput())
    {
        menu->monMarks[menu->loadId] = GetMonMarkingsData();
        monListPtr = GetSubstructPtr(POKENAV_SUBSTRUCT_MON_LIST);
        boxId = monListPtr->monData[monListPtr->currIndex].boxId;
        monId = monListPtr->monData[monListPtr->currIndex].monId;
        markings = menu->monMarks[menu->loadId];

        if (boxId == TOTAL_BOXES_COUNT)
            SetMonData(&gParties[B_TRAINER_PLAYER][monId], MON_DATA_MARKINGS, &markings);
        else
            SetBoxMonDataAt(boxId, monId, MON_DATA_MARKINGS, &markings);

        menu->callback = HandleConditionMenuInput;
        ret = CONDITION_FUNC_CLOSE_MARKINGS;
    }

    return ret;
}

static u32 GetConditionReturnCallback(struct Pokenav_ConditionMenu *menu)
{
    if (!menu->inSearchMode)
        return POKENAV_CONDITION_MENU;
    else
        return POKENAV_RETURN_CONDITION_SEARCH;
}

void FreeConditionGraphMenuSubstruct1(void)
{
    struct Pokenav_ConditionMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU);
    if (!menu->inSearchMode)
        FreePokenavSubstruct(POKENAV_SUBSTRUCT_MON_LIST);

    FreePokenavSubstruct(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU);
}

static u8 ConditionGraphHandleDpadInput(struct Pokenav_ConditionMenu *menu)
{
    struct PokenavMonList *monListPtr = GetSubstructPtr(POKENAV_SUBSTRUCT_MON_LIST);
    u8 ret = CONDITION_FUNC_NONE;

    if (JOY_HELD(DPAD_UP))
    {
        // Prevent input wrapping in search mode
        if (!menu->inSearchMode || monListPtr->currIndex != 0)
        {
            PlaySE(SE_SELECT);
            ret = SwitchConditionSummaryIndex(TRUE);
        }
    }
    else if (JOY_HELD(DPAD_DOWN))
    {
        // Prevent input wrapping in search mode
        if (!menu->inSearchMode || monListPtr->currIndex < monListPtr->listCount - 1)
        {
            PlaySE(SE_SELECT);
            ret = SwitchConditionSummaryIndex(FALSE);
        }
    }

    return ret;
}

static u8 SwitchConditionSummaryIndex(u8 moveUp)
{
    u16 newLoadId;
    bool8 wasNotLastMon, isNotLastMon;
    struct Pokenav_ConditionMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU);
    struct PokenavMonList *monListPtr = GetSubstructPtr(POKENAV_SUBSTRUCT_MON_LIST);

    newLoadId = (moveUp) ? menu->nextLoadIdUp : menu->nextLoadIdDown;
    ConditionGraph_SetNewPositions(&menu->graph, menu->graph.savedPositions[menu->loadId], menu->graph.savedPositions[newLoadId]);
    wasNotLastMon = (monListPtr->currIndex != (IsConditionMenuSearchMode() ? monListPtr->listCount : monListPtr->listCount - 1));
    if (moveUp)
    {
        menu->nextLoadIdUp = menu->nextLoadIdDown;
        menu->nextLoadIdDown = menu->loadId;
        menu->loadId = newLoadId;
        menu->toLoadId = menu->nextLoadIdUp;

        monListPtr->currIndex = (monListPtr->currIndex == 0) ? monListPtr->listCount - 1 : monListPtr->currIndex - 1;
        menu->toLoadListIndex = (monListPtr->currIndex != 0) ? monListPtr->currIndex - 1 : monListPtr->listCount - 1;
    }
    else
    {
        menu->nextLoadIdDown = menu->nextLoadIdUp;
        menu->nextLoadIdUp = menu->loadId;
        menu->loadId = newLoadId;
        menu->toLoadId = menu->nextLoadIdDown;

        monListPtr->currIndex = (monListPtr->currIndex < monListPtr->listCount - 1) ? monListPtr->currIndex + 1 : 0;
        menu->toLoadListIndex = (monListPtr->currIndex < monListPtr->listCount - 1) ? monListPtr->currIndex + 1 : 0;
    }

    isNotLastMon = (monListPtr->currIndex != (IsConditionMenuSearchMode() ? monListPtr->listCount : monListPtr->listCount - 1));

    if (!wasNotLastMon)
        return CONDITION_FUNC_NO_TRANSITION;
    else if (!isNotLastMon)
        return CONDITION_FUNC_SLIDE_MON_OUT;
    else
        return CONDITION_FUNC_SLIDE_MON_IN;
}

bool32 LoadConditionGraphMenuGfx(void)
{
    s32 var;
    struct Pokenav_ConditionMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU);
    struct PokenavMonList *monListPtr = GetSubstructPtr(POKENAV_SUBSTRUCT_MON_LIST);

    switch (menu->state)
    {
    case 0:
        CopyMonNameLevelLocation(monListPtr->currIndex, 0);
        break;
    case 1:
        GetMonConditionGraphData(monListPtr->currIndex, 0);
        break;
    case 2:
        ConditionGraphDrawMonPic(monListPtr->currIndex, 0);
        break;
    case 3:
        if (monListPtr->listCount == 1)
        {
            menu->loadId = 0;
            menu->nextLoadIdDown = 0;
            menu->nextLoadIdUp = 0;
            menu->state = 0;
            return TRUE;
        }
        else
        {
            menu->loadId = 0;
            menu->nextLoadIdDown = 1;
            menu->nextLoadIdUp = 2;
        }
        break;
    // These were probably ternaries just like cases 7-9, but couldn't match it any other way.
    case 4:
        var = monListPtr->currIndex + 1;
        if (var >= monListPtr->listCount)
            var = 0;
        CopyMonNameLevelLocation(var, 1);
        break;
    case 5:
        var = monListPtr->currIndex + 1;
        if (var >= monListPtr->listCount)
            var = 0;
        GetMonConditionGraphData(var, 1);
        break;
    case 6:
        var = monListPtr->currIndex + 1;
        if (var >= monListPtr->listCount)
            var = 0;
        ConditionGraphDrawMonPic(var, 1);
        break;
    case 7:
        CopyMonNameLevelLocation((monListPtr->currIndex - 1 >= 0) ? monListPtr->currIndex - 1 : monListPtr->listCount - 1, 2);
        break;
    case 8:
        GetMonConditionGraphData((monListPtr->currIndex - 1 >= 0) ? monListPtr->currIndex - 1 : monListPtr->listCount - 1, 2);
        break;
    case 9:
        ConditionGraphDrawMonPic((monListPtr->currIndex - 1 >= 0) ? monListPtr->currIndex - 1 : monListPtr->listCount - 1, 2);
        menu->state = 0;
        return TRUE;
    }

    menu->state++;
    return FALSE;
}

bool32 LoadNextConditionMenuMonData(u8 mode)
{
    struct Pokenav_ConditionMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU);

    switch (mode)
    {
    case CONDITION_LOAD_MON_INFO:
        CopyMonNameLevelLocation(menu->toLoadListIndex, menu->toLoadId);
        break;
    case CONDITION_LOAD_GRAPH:
        GetMonConditionGraphData(menu->toLoadListIndex, menu->toLoadId);
        break;
    case CONDITION_LOAD_MON_PIC:
        ConditionGraphDrawMonPic(menu->toLoadListIndex, menu->toLoadId);
        return TRUE;
    }

    return FALSE;
}

// The texts of the CANCEL of the party stay empty
static void CopyMonNameLevelLocation(s16 listId, u8 loadId)
{
    u32 boxId, monId, gender, level;
    enum Species species;
    u8 *name;
    struct Pokenav_ConditionMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU);
    struct PokenavMonList *monListPtr = GetSubstructPtr(POKENAV_SUBSTRUCT_MON_LIST);

    name = menu->nameText[loadId];
    name[0] = EOS;
    menu->levelText[loadId][0] = EOS;
    menu->locationText[loadId][0] = EOS;
    if (listId == (IsConditionMenuSearchMode() ? monListPtr->listCount : monListPtr->listCount - 1))
        return;

    boxId = monListPtr->monData[listId].boxId;
    monId = monListPtr->monData[listId].monId;
    if (boxId == TOTAL_BOXES_COUNT)
        StringCopy(menu->locationText[loadId], gText_InParty);
    else
        StringCopy(menu->locationText[loadId], GetBoxNamePtr(boxId));

    if (GetBoxOrPartyMonData(boxId, monId, MON_DATA_IS_EGG, NULL))
    {
        StringCopy(name, gText_EggNickname);
        return;
    }

    GetBoxOrPartyMonData(boxId, monId, MON_DATA_NICKNAME, name);
    StringGet_Nickname(name);
    if (boxId == TOTAL_BOXES_COUNT)
    {
        gender = GetMonGender(&gParties[B_TRAINER_PLAYER][monId]);
        level = GetMonData(&gParties[B_TRAINER_PLAYER][monId], MON_DATA_LEVEL);
    }
    else
    {
        gender = GetBoxMonGender(GetBoxedMonPtr(boxId, monId));
        level = GetLevelFromBoxMonExp(GetBoxedMonPtr(boxId, monId));
    }
    // The name of a Nidoran already has the symbol
    species = GetBoxOrPartyMonData(boxId, monId, MON_DATA_SPECIES, NULL);
    if ((species == SPECIES_NIDORAN_F || species == SPECIES_NIDORAN_M) && !StringCompare(name, GetSpeciesName(species)))
        gender = MON_GENDERLESS;
    CopyMonPageLevel(menu->levelText[loadId], gender, level);
}

static void InitPartyConditionListParameters(void)
{
    u16 i, count;
    struct Pokenav_ConditionMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU);
    struct PokenavMonList *monListPtr = AllocSubstruct(POKENAV_SUBSTRUCT_MON_LIST, sizeof(struct PokenavMonList));

    menu->inSearchMode = FALSE;
    for (i = 0, count = 0; i < CalculatePlayerPartyCount(); i++)
    {
        if (!GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_IS_EGG))
        {
            monListPtr->monData[count].boxId = TOTAL_BOXES_COUNT;
            monListPtr->monData[count].monId = i;
            monListPtr->monData[count].data = 0;
            count++;
        }
    }

    monListPtr->monData[count].boxId = 0;
    monListPtr->monData[count].monId = 0;
    monListPtr->monData[count].data = 0;
    monListPtr->currIndex = 0;
    monListPtr->listCount = count + 1;
    menu->state = 0;
}

static void InitSearchResultsConditionList(void)
{
    struct Pokenav_ConditionMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU);
    menu->inSearchMode = TRUE;
    menu->state = 0;
}

static void GetMonConditionGraphData(s16 listId, u8 loadId)
{
    u16 boxId, monId, i;
    struct Pokenav_ConditionMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU);
    struct PokenavMonList *monListPtr = GetSubstructPtr(POKENAV_SUBSTRUCT_MON_LIST);

    if (listId != (IsConditionMenuSearchMode() ? monListPtr->listCount : monListPtr->listCount - 1))
    {
        boxId = monListPtr->monData[listId].boxId;
        monId = monListPtr->monData[listId].monId;
        menu->graph.conditions[loadId][CONDITION_COOL] = GetBoxOrPartyMonData(boxId, monId, MON_DATA_COOL, NULL);
        menu->graph.conditions[loadId][CONDITION_TOUGH] = GetBoxOrPartyMonData(boxId, monId, MON_DATA_TOUGH, NULL);
        menu->graph.conditions[loadId][CONDITION_SMART] = GetBoxOrPartyMonData(boxId, monId, MON_DATA_SMART, NULL);
        menu->graph.conditions[loadId][CONDITION_CUTE] = GetBoxOrPartyMonData(boxId, monId, MON_DATA_CUTE, NULL);
        menu->graph.conditions[loadId][CONDITION_BEAUTY] = GetBoxOrPartyMonData(boxId, monId, MON_DATA_BEAUTY, NULL);
        menu->numSparkles[loadId] = GET_NUM_CONDITION_SPARKLES(GetBoxOrPartyMonData(boxId, monId, MON_DATA_SHEEN, NULL));
        menu->monMarks[loadId] = GetBoxOrPartyMonData(boxId, monId, MON_DATA_MARKINGS, NULL);
        ConditionGraph_CalcPositions(menu->graph.conditions[loadId], menu->graph.savedPositions[loadId]);
    }
    else
    {
        // Set empty graph point
        for (i = 0; i < CONDITION_COUNT; i++)
        {
            menu->graph.conditions[loadId][i] = 0;
            menu->graph.savedPositions[loadId][i].x = CONDITION_GRAPH_CENTER_X;
            menu->graph.savedPositions[loadId][i].y = CONDITION_GRAPH_CENTER_Y;
        }
    }
}

static void ConditionGraphDrawMonPic(s16 listId, u8 loadId)
{
    struct Pokenav_ConditionMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU);
    struct PokenavMonList *monListPtr = GetSubstructPtr(POKENAV_SUBSTRUCT_MON_LIST);

    if (listId == (IsConditionMenuSearchMode() ? monListPtr->listCount : monListPtr->listCount - 1))
        return;

    u32 boxId = monListPtr->monData[listId].boxId;
    u32 monId = monListPtr->monData[listId].monId;
    enum Species species = GetBoxOrPartyMonData(boxId, monId, MON_DATA_SPECIES, NULL);
    bool32 isShiny = GetBoxOrPartyMonData(boxId, monId, MON_DATA_IS_SHINY, NULL);
    u32 personality = GetBoxOrPartyMonData(boxId, monId, MON_DATA_PERSONALITY, NULL);
    bool32 isEgg = GetBoxOrPartyMonData(boxId, monId, MON_DATA_IS_EGG, NULL);
    LoadSpecialPokePicIsEgg(menu->monPicGfx[loadId], species, personality, TRUE, isEgg);
    memcpy(&menu->monPal[loadId], GetMonSpritePalFromSpeciesAndPersonalityIsEgg(species, isShiny, personality, isEgg), 32);
}

u16 GetMonListCount(void)
{
    struct PokenavMonList *monListPtr = GetSubstructPtr(POKENAV_SUBSTRUCT_MON_LIST);
    return monListPtr->listCount;
}

u16 GetConditionGraphCurrentListIndex(void)
{
    struct PokenavMonList *monListPtr = GetSubstructPtr(POKENAV_SUBSTRUCT_MON_LIST);
    return monListPtr->currIndex;
}

struct ConditionGraph *GetConditionGraphPtr(void)
{
    struct Pokenav_ConditionMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU);
    return &menu->graph;
}

u8 GetConditionGraphMenuCurrentLoadIndex(void)
{
    struct Pokenav_ConditionMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU);
    return menu->loadId;
}

void *GetConditionMonPicGfx(u8 loadId)
{
    struct Pokenav_ConditionMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU);
    return menu->monPicGfx[loadId];
}

void *GetConditionMonPal(u8 loadId)
{
    struct Pokenav_ConditionMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU);
    return menu->monPal[loadId];
}

u8 *GetConditionMonNameText(u8 loadId)
{
    struct Pokenav_ConditionMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU);
    return menu->nameText[loadId];
}

u8 *GetConditionMonLevelText(u8 loadId)
{
    struct Pokenav_ConditionMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU);
    return menu->levelText[loadId];
}

u8 *GetConditionMonLocationText(u8 loadId)
{
    struct Pokenav_ConditionMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU);
    return menu->locationText[loadId];
}

u16 GetConditionMonDataBuffer(void)
{
    struct PokenavMonList *monListPtr = GetSubstructPtr(POKENAV_SUBSTRUCT_MON_LIST);
    return monListPtr->monData[monListPtr->currIndex].data;
}

bool32 IsConditionMenuSearchMode(void)
{
    struct Pokenav_ConditionMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU);
    if (menu->inSearchMode == TRUE)
        return TRUE;
    else
        return FALSE;
}

// Markings are only shown in search mode
u8 TryGetMonMarkId(void)
{
    struct Pokenav_ConditionMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU);
    if (menu->inSearchMode == TRUE)
        return menu->monMarks[menu->loadId];
    else
        return 0;
}

u8 GetNumConditionMonSparkles(void)
{
    struct Pokenav_ConditionMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU);
    return menu->numSparkles[menu->loadId];
}
