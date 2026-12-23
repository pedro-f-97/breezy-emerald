#include "global.h"
#include "bg.h"
#include "breezy_ui.h"
#include "data.h"
#include "decompress.h"
#include "dma3.h"
#include "gpu_regs.h"
#include "international_string_util.h"
#include "main.h"
#include "match_call.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "pokenav.h"
#include "region_map.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "trig.h"
#include "window.h"
#include "constants/game_stat.h"
#include "constants/region_map_sections.h"
#include "constants/songs.h"

#define GFXTAG_TRAINER_PIC 8
#define PALTAG_TRAINER_PIC 13

// Breezy Emerald: a page with the place, the numbers or options on the left and a frame for the list, which is on a
// BG of its own over it. The top bar and the call window are on BG 0
#define PAGE_PALETTE_ID        1
#define BACKGROUND_PALETTE_ID  3
#define CALL_WINDOW_PALETTE_ID 4
#define POKEBALL_PALETTE_ID    5
#define BACKGROUND_BASE_TILE   96
#define POKEBALL_BASE_TILE     402 // after the background
#define LIST_BASE_TILE         (POKEBALL_BASE_TILE + 3)
#define CALL_WINDOW_BASE_TILE  0x92 // after the top bar
#define CALL_WINDOW_TILE_Y     14

#define LEFT_X                 1
#define LEFT_WIDTH             93
#define LOCATION_Y             2
#define LOCATION_HEIGHT        20
#define INFO_Y                 24
#define INFO_HEIGHT            119
#define INFO_LABEL_X           (LEFT_X + 4)
#define INFO_LABEL_WIDTH       (LEFT_WIDTH - 8)
#define TRAINER_BG_WIDTH       96
#define TRAINER_BG_HEIGHT      120
#define OPTIONS_Y              (INFO_Y + 5)
#define OPTION_HEIGHT          18
#define LIST_X                 96
#define LIST_WIDTH             143
#define LIST_TILE_X            13
#define LIST_TILE_Y            3
#define LIST_ROWS              8
#define LIST_TILE_WIDTH        17 // the last column has the Poké Ball icons
#define LIST_SCROLL_X          (4 << 8)

struct Pokenav_MatchCallGfx
{
    bool32 (*isTaskActiveCB)(void);
    u32 loopTaskId;
    u8 filler8[6];
    bool8 skipHangUpSE;
    bool8 newRematchRequest;
    u16 pageWindowId;
    u8 optionsCursorPos;
    u16 msgBoxWindowId;
    s16 pageDelta;
    u8 unused18;
    u8 unused19;
    u16 trainerPicPalOffset;
    struct Sprite *trainerPicSprite;
    ALIGNED(4) u8 pageTilemapBuffer[BG_SCREEN_SIZE];
    u8 *trainerPicGfxPtr;
    u8 trainerPicGfx[TRAINER_PIC_SIZE];
    u8 trainerPicPal[0x20];
};

static bool32 GetCurrentLoopedTaskActive(void);
static u32 LoopedTask_OpenMatchCall(s32);
static void CreateMatchCallList(struct Pokenav_MatchCallGfx *);
static void DestroyMatchCallList(void);
static void FreeMatchCallSprites(void);
static void DrawMatchCallPage(struct Pokenav_MatchCallGfx *);
static void ClearMatchCallInfoBox(struct Pokenav_MatchCallGfx *);
static void UpdateMatchCallInfoBox(struct Pokenav_MatchCallGfx *);
static void PrintMatchCallLocation(struct Pokenav_MatchCallGfx *, int);
static void AllocMatchCallSprites(void);
static void SetPokeballIconsFlashing(bool32);
static void ShowListInsidePanelOnly(void);
static void PrintMatchCallSelectionOptions(struct Pokenav_MatchCallGfx *);
static void DrawMatchCallOption(struct Pokenav_MatchCallGfx *, u32);
static bool32 IsDma3ManagerBusyWithBgCopy1(struct Pokenav_MatchCallGfx *);
static void UpdateWindowsReturnToTrainerList(struct Pokenav_MatchCallGfx *);
static void DrawMsgBoxForMatchCallMsg(struct Pokenav_MatchCallGfx *);
static bool32 IsDma3ManagerBusyWithBgCopy2(struct Pokenav_MatchCallGfx *);
static void PrintCallingDots(struct Pokenav_MatchCallGfx *);
static bool32 WaitForCallingDotsText(struct Pokenav_MatchCallGfx *);
static void PrintMatchCallMessage(struct Pokenav_MatchCallGfx *);
static bool32 WaitForMatchCallMessageText(struct Pokenav_MatchCallGfx *);
static void DrawMsgBoxForCloseByMsg(struct Pokenav_MatchCallGfx *);
static void PrintTrainerIsCloseBy(struct Pokenav_MatchCallGfx *);
static bool32 WaitForTrainerIsCloseByText(struct Pokenav_MatchCallGfx *);
static void EraseCallMessageBox(struct Pokenav_MatchCallGfx *);
static bool32 WaitForCallMessageBoxErase(struct Pokenav_MatchCallGfx *);
static void UpdateWindowsToShowCheckPage(struct Pokenav_MatchCallGfx *);
static void LoadCheckPageTrainerPic(struct Pokenav_MatchCallGfx *);
static bool32 WaitForTrainerPic(struct Pokenav_MatchCallGfx *);
static void TrainerPicSlideOffscreen(struct Pokenav_MatchCallGfx *);
static void Task_FlashPokeballIcons(u8);
static void TryDrawRematchPokeballIcon(u16, u32, u32);
static void PrintMatchCallInfoNumber(struct Pokenav_MatchCallGfx *, const u8 *, u32, u32);
static struct Sprite *CreateTrainerPicSprite(void);
static void SpriteCB_TrainerPicSlideOnscreen(struct Sprite *);
static void SpriteCB_TrainerPicSlideOffscreen(struct Sprite *);
static u32 MatchCallListCursorDown(s32);
static u32 MatchCallListCursorUp(s32);
static u32 MatchCallListPageDown(s32);
static u32 MatchCallListPageUp(s32);
static u32 SelectMatchCallEntry(s32);
static u32 MoveMatchCallOptionsCursor(s32);
static u32 CancelMatchCallSelection(s32);
static u32 DoMatchCallMessage(s32);
static u32 DoTrainerCloseByMessage(s32);
static u32 CloseMatchCallMessage(s32);
static u32 ShowCheckPage(s32);
static u32 ShowCheckPageUp(s32);
static u32 ShowCheckPageDown(s32);
static u32 ExitCheckPage(s32);
static u32 ExitMatchCall(s32);

static const u8 sTrainerBackground_Gfx[] = INCGFX_U8("graphics/pokenav/match_call/trainer_bg.png", ".4bpp");
static const u16 sPokeball_Pal[] = INCGFX_U16("graphics/pokenav/match_call/pokeball.pal", ".gbapal");
static const u32 sPokeball_Gfx[] = INCGFX_U32("graphics/pokenav/match_call/pokeball.png", ".4bpp.smol");

static const u8 gText_TrainerCloseBy[] = _("That TRAINER is close by.\nTalk to the TRAINER in person!");
static const u8 gText_Unknown[] = _("UNKNOWN");
static const u8 gText_MatchCall[] = _("MATCH CALL");

static const struct BgTemplate sMatchCallBgTemplates[] =
{
    {
        .bg = 1,
        .charBaseIndex = 1,
        .mapBaseIndex = 6,
        .priority = 2,
    },
    {
        .bg = 2,
        .charBaseIndex = 2,
        .mapBaseIndex = 0x1F,
        .priority = 1,
    },
    {
        .bg = 3,
        .charBaseIndex = 2,
        .mapBaseIndex = 7,
        .priority = 3,
    },
};

static const LoopedTask sMatchCallLoopTaskFuncs[] =
{
    [POKENAV_MC_FUNC_NONE]                = NULL,
    [POKENAV_MC_FUNC_DOWN]                = MatchCallListCursorDown,
    [POKENAV_MC_FUNC_UP]                  = MatchCallListCursorUp,
    [POKENAV_MC_FUNC_PG_DOWN]             = MatchCallListPageDown,
    [POKENAV_MC_FUNC_PG_UP]               = MatchCallListPageUp,
    [POKENAV_MC_FUNC_SELECT]              = SelectMatchCallEntry,
    [POKENAV_MC_FUNC_MOVE_OPTIONS_CURSOR] = MoveMatchCallOptionsCursor,
    [POKENAV_MC_FUNC_CANCEL]              = CancelMatchCallSelection,
    [POKENAV_MC_FUNC_CALL_MSG]            = DoMatchCallMessage,
    [POKENAV_MC_FUNC_NEARBY_MSG]          = DoTrainerCloseByMessage,
    [POKENAV_MC_FUNC_EXIT_CALL]           = CloseMatchCallMessage,
    [POKENAV_MC_FUNC_SHOW_CHECK_PAGE]     = ShowCheckPage,
    [POKENAV_MC_FUNC_CHECK_PAGE_UP]       = ShowCheckPageUp,
    [POKENAV_MC_FUNC_CHECK_PAGE_DOWN]     = ShowCheckPageDown,
    [POKENAV_MC_FUNC_EXIT_CHECK_PAGE]     = ExitCheckPage,
    [POKENAV_MC_FUNC_EXIT]                = ExitMatchCall
};

static const struct WindowTemplate sPageWindowTemplate = PAGE_WINDOW(1, PAGE_PALETTE_ID);

static const u8 *const sMatchCallOptionTexts[MATCH_CALL_OPTION_COUNT] =
{
    [MATCH_CALL_OPTION_CALL]   = COMPOUND_STRING("CALL"),
    [MATCH_CALL_OPTION_CHECK]  = COMPOUND_STRING("CHECK"),
    [MATCH_CALL_OPTION_CANCEL] = COMPOUND_STRING("CANCEL")
};

// The series of 5 dots that appear when someone is called with Match Call
static const u8 sText_CallingDots[] = _("·{PAUSE 4}·{PAUSE 4}·{PAUSE 4}·{PAUSE 4}·\p");

static const struct WindowTemplate sCallMsgBoxWindowTemplate =
{
    .bg = 0,
    .tilemapLeft = 1,
    .tilemapTop = CALL_WINDOW_TILE_Y + 1,
    .width = 28,
    .height = 4,
    .paletteNum = PAGE_PALETTE_ID,
    .baseBlock = CALL_WINDOW_BASE_TILE + 8
};

static const struct OamData sTrainerPicOamData =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x64),
    .x = 0,
    .size = SPRITE_SIZE(64x64),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
};

static const struct SpriteTemplate sTrainerPicSpriteTemplate =
{
    .tileTag = GFXTAG_TRAINER_PIC,
    .paletteTag = PALTAG_TRAINER_PIC,
    .oam = &sTrainerPicOamData,
};

bool32 OpenMatchCall(void)
{
    struct Pokenav_MatchCallGfx *gfx = AllocSubstruct(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN, sizeof(struct Pokenav_MatchCallGfx));
    if (!gfx)
        return FALSE;

    gfx->unused19 = 0;
    gfx->loopTaskId = CreateLoopedTask(LoopedTask_OpenMatchCall, 1);
    gfx->isTaskActiveCB = GetCurrentLoopedTaskActive;
    return TRUE;
}

void CreateMatchCallLoopedTask(s32 index)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    gfx->loopTaskId = CreateLoopedTask(sMatchCallLoopTaskFuncs[index], 1);
    gfx->isTaskActiveCB = GetCurrentLoopedTaskActive;
}

bool32 IsMatchCallLoopedTaskActive(void)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    return gfx->isTaskActiveCB();
}

void FreeMatchCallSubstruct2(void)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    FreeMatchCallSprites();
    DestroyMatchCallList();
    RemoveWindow(gfx->pageWindowId);
    RemoveWindow(gfx->msgBoxWindowId);
    ClearGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON);
    FreePokenavSubstruct(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
}

static bool32 GetCurrentLoopedTaskActive(void)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    return IsLoopedTaskActive(gfx->loopTaskId);
}

static u32 LoopedTask_OpenMatchCall(s32 state)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    switch (state)
    {
    case 0:
        InitBgTemplates(sMatchCallBgTemplates, ARRAY_COUNT(sMatchCallBgTemplates));
        ChangeBgX(1, 0, BG_COORD_SET);
        ChangeBgY(1, 0, BG_COORD_SET);
        ChangeBgX(3, 0, BG_COORD_SET);
        ChangeBgY(3, 0, BG_COORD_SET);
        LoadEmeraldBackground(3, BACKGROUND_BASE_TILE, BACKGROUND_PALETTE_ID);
        LoadEmeraldPagePalette(PAGE_PALETTE_ID);
        DrawMatchCallPage(gfx);
        return LT_INC_AND_PAUSE;
    case 1:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;

        gfx->msgBoxWindowId = AddWindow(&sCallMsgBoxWindowTemplate);
        LoadMatchCallWindowGfx(gfx->msgBoxWindowId, CALL_WINDOW_BASE_TILE, CALL_WINDOW_PALETTE_ID);
        DecompressAndCopyTileDataToVram(2, sPokeball_Gfx, 0, POKEBALL_BASE_TILE, 0);
        CopyPaletteIntoBufferUnfaded(sPokeball_Pal, BG_PLTT_ID(POKEBALL_PALETTE_ID), PLTT_SIZE_4BPP);
        FadeToBlackExceptPrimary();
        return LT_INC_AND_PAUSE;
    case 2:
        if (FreeTempTileDataBuffersIfPossible() || !IsMatchCallListInitFinished())
            return LT_PAUSE;

        CreateMatchCallList(gfx);
        return LT_INC_AND_PAUSE;
    case 3:
        if (IsCreatePokenavListTaskActive())
            return LT_PAUSE;

        ChangeBgX(2, LIST_SCROLL_X, BG_COORD_SET);
        UpdateMatchCallInfoBox(gfx);
        PrintMatchCallLocation(gfx, 0);
        return LT_INC_AND_PAUSE;
    case 4:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;

        ShowListInsidePanelOnly();
        ShowBg(1);
        ShowBg(2);
        ShowBg(3);
        AllocMatchCallSprites();
        DrawPokenavBar(gText_MatchCall, HELPBAR_MC_TRAINER_LIST);
        PokenavFadeScreen(POKENAV_FADE_FROM_BLACK);
        return LT_INC_AND_PAUSE;
    case 5:
        if (IsPaletteFadeActive())
            return LT_PAUSE;

        SetPokeballIconsFlashing(TRUE);
        return LT_FINISH;
    default:
        return LT_FINISH;
    }
}

static u32 MatchCallListCursorDown(s32 state)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    switch (state)
    {
    case 0:
        switch (PokenavList_MoveCursorDown())
        {
        case 0:
            break;
        case 1:
            PlaySE(SE_SELECT);
            return LT_SET_STATE(2);
        case 2:
            PlaySE(SE_SELECT);
            [[fallthrough]];
        default:
            return LT_INC_AND_PAUSE;
        }
        break;
    case 1:
        if (PokenavList_IsMoveWindowTaskActive())
            return LT_PAUSE;

        PrintMatchCallLocation(gfx, 0);
        return LT_INC_AND_PAUSE;
    case 2:
        PrintMatchCallLocation(gfx, 0);
        return LT_INC_AND_PAUSE;
    case 3:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

static u32 MatchCallListCursorUp(s32 state)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    switch (state)
    {
    case 0:
        switch (PokenavList_MoveCursorUp())
        {
        case 0:
            break;
        case 1:
            PlaySE(SE_SELECT);
            return LT_SET_STATE(2);
        case 2:
            PlaySE(SE_SELECT);
            [[fallthrough]];
        default:
            return LT_INC_AND_PAUSE;
        }
        break;
    case 1:
        if (PokenavList_IsMoveWindowTaskActive())
            return LT_PAUSE;

        PrintMatchCallLocation(gfx, 0);
        return LT_INC_AND_PAUSE;
    case 2:
        PrintMatchCallLocation(gfx, 0);
        return LT_INC_AND_PAUSE;
    case 3:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

static u32 MatchCallListPageDown(s32 state)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    switch (state)
    {
    case 0:
        switch (PokenavList_PageDown())
        {
        case 0:
            break;
        case 1:
            PlaySE(SE_SELECT);
            return LT_SET_STATE(2);
        case 2:
            PlaySE(SE_SELECT);
            [[fallthrough]];
        default:
            return LT_INC_AND_PAUSE;
        }
        break;
    case 1:
        if (PokenavList_IsMoveWindowTaskActive())
            return LT_PAUSE;

        PrintMatchCallLocation(gfx, 0);
        return LT_INC_AND_PAUSE;
    case 2:
        PrintMatchCallLocation(gfx, 0);
        return LT_INC_AND_PAUSE;
    case 3:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

static u32 MatchCallListPageUp(s32 state)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    switch (state)
    {
    case 0:
        switch (PokenavList_PageUp())
        {
        case 0:
            break;
        case 1:
            PlaySE(SE_SELECT);
            return LT_SET_STATE(2);
        case 2:
            PlaySE(SE_SELECT);
            [[fallthrough]];
        default:
            return LT_INC_AND_PAUSE;
        }
        break;
    case 1:
        if (PokenavList_IsMoveWindowTaskActive())
            return LT_PAUSE;

        PrintMatchCallLocation(gfx, 0);
        return LT_INC_AND_PAUSE;
    case 2:
        PrintMatchCallLocation(gfx, 0);
        return LT_INC_AND_PAUSE;
    case 3:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

static u32 SelectMatchCallEntry(s32 state)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    switch (state)
    {
    case 0:
        PlaySE(SE_SELECT);
        PrintMatchCallSelectionOptions(gfx);
        DrawPokenavBar(gText_MatchCall, HELPBAR_MC_CALL_MENU);
        return LT_INC_AND_PAUSE;
    case 1:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;
        break;
    }

    return LT_FINISH;
}

static u32 MoveMatchCallOptionsCursor(s32 state)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    u32 previousPos = gfx->optionsCursorPos;

    PlaySE(SE_SELECT);
    gfx->optionsCursorPos = GetMatchCallOptionCursorPos();
    DrawMatchCallOption(gfx, previousPos);
    DrawMatchCallOption(gfx, gfx->optionsCursorPos);
    CopyWindowToVram(gfx->pageWindowId, COPYWIN_GFX);
    return LT_FINISH;
}

static u32 CancelMatchCallSelection(s32 state)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    switch (state)
    {
    case 0:
        PlaySE(SE_SELECT);
        UpdateWindowsReturnToTrainerList(gfx);
        DrawPokenavBar(gText_MatchCall, HELPBAR_MC_TRAINER_LIST);
        return LT_INC_AND_PAUSE;
    case 1:
        if (IsDma3ManagerBusyWithBgCopy1(gfx))
            return LT_PAUSE;
        break;
    }

    return LT_FINISH;
}

static u32 DoMatchCallMessage(s32 state)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    switch (state)
    {
    case 0:
        PokenavList_ToggleVerticalArrows(TRUE);
        DrawMsgBoxForMatchCallMsg(gfx);
        DrawPokenavBar(gText_MatchCall, HELPBAR_MC_MESSAGE);
        return LT_INC_AND_PAUSE;
    case 1:
        if (IsDma3ManagerBusyWithBgCopy2(gfx))
            return LT_PAUSE;

        PrintCallingDots(gfx);
        PlaySE(SE_POKENAV_CALL);
        gfx->skipHangUpSE = FALSE;
        return LT_INC_AND_PAUSE;
    case 2:
        if (WaitForCallingDotsText(gfx))
            return LT_PAUSE;

        PrintMatchCallMessage(gfx);
        return LT_INC_AND_PAUSE;
    case 3:
        if (WaitForMatchCallMessageText(gfx))
            return LT_PAUSE;
        break;
    }

    return LT_FINISH;
}

static u32 DoTrainerCloseByMessage(s32 state)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    switch (state)
    {
    case 0:
        PlaySE(SE_SELECT);
        DrawMsgBoxForCloseByMsg(gfx);
        DrawPokenavBar(gText_MatchCall, HELPBAR_MC_MESSAGE);
        PokenavList_ToggleVerticalArrows(TRUE);
        gfx->skipHangUpSE = TRUE;
        return LT_INC_AND_PAUSE;
    case 1:
        if (IsDma3ManagerBusyWithBgCopy2(gfx))
            return LT_PAUSE;

        PrintTrainerIsCloseBy(gfx);
        return LT_INC_AND_PAUSE;
    case 2:
        if (WaitForTrainerIsCloseByText(gfx))
            return LT_PAUSE;
        break;
    }

    return LT_FINISH;
}

static u32 CloseMatchCallMessage(s32 state)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    u32 result = LT_INC_AND_PAUSE;

    switch (state)
    {
    case 0:
        if (!gfx->skipHangUpSE)
            PlaySE(SE_POKENAV_HANG_UP);

        PlaySE(SE_SELECT);
        break;
    case 1:
        EraseCallMessageBox(gfx);
        break;
    case 2:
        if (WaitForCallMessageBoxErase(gfx))
            result = LT_PAUSE;
        break;
    case 3:
        UpdateWindowsReturnToTrainerList(gfx);
        break;
    case 4:
        if (IsDma3ManagerBusyWithBgCopy1(gfx))
            result = LT_PAUSE;

        DrawPokenavBar(gText_MatchCall, HELPBAR_MC_TRAINER_LIST);
        break;
    case 5:
        if (gfx->newRematchRequest)
        {
            // This call was a new rematch request,
            // add the Pokéball icon to their entry
            PokenavList_DrawCurrentItemIcon();
            result = LT_INC_AND_CONTINUE;
        }
        else
        {
            PokenavList_ToggleVerticalArrows(FALSE);
            result = LT_FINISH;
        }
        break;
    case 6:
        if (IsDma3ManagerBusyWithBgCopy())
        {
            result = LT_PAUSE;
        }
        else
        {
            PokenavList_ToggleVerticalArrows(FALSE);
            result = LT_FINISH;
        }
        break;
    }

    return result;
}

static u32 ShowCheckPage(s32 state)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    switch (state)
    {
    case 0:
        PlaySE(SE_SELECT);
        PokenavList_EraseListForCheckPage();
        UpdateWindowsToShowCheckPage(gfx);
        return LT_INC_AND_PAUSE;
    case 1:
        if (PokenavList_IsTaskActive() || IsDma3ManagerBusyWithBgCopy1(gfx))
            return LT_PAUSE;

        DrawPokenavBar(gText_MatchCall, HELPBAR_MC_CHECK_PAGE);
        return LT_INC_AND_PAUSE;
    case 2:
        PrintCheckPageInfo(0);
        LoadCheckPageTrainerPic(gfx);
        return LT_INC_AND_PAUSE;
    case 3:
        if (PokenavList_IsTaskActive() || WaitForTrainerPic(gfx))
            return LT_PAUSE;
        break;
    }

    return LT_FINISH;
}

static u32 ShowCheckPageDown(s32 state)
{
    int topId;
    int delta;
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    switch (state)
    {
    case 0:
        topId = PokenavList_GetTopIndex();
        delta = GetIndexDeltaOfNextCheckPageDown(topId);
        if (delta)
        {
            PlaySE(SE_SELECT);
            gfx->pageDelta = delta;
            TrainerPicSlideOffscreen(gfx);
            return LT_INC_AND_PAUSE;
        }
        break;
    case 1:
        if (WaitForTrainerPic(gfx))
            return LT_PAUSE;

        PrintMatchCallLocation(gfx, gfx->pageDelta);
        return LT_INC_AND_PAUSE;
    case 2:
        PrintCheckPageInfo(gfx->pageDelta);
        return LT_INC_AND_PAUSE;
    case 3:
        LoadCheckPageTrainerPic(gfx);
        return LT_INC_AND_PAUSE;
    case 4:
        if (PokenavList_IsTaskActive() || WaitForTrainerPic(gfx))
            return LT_PAUSE;
        break;
    }

    return LT_FINISH;
}

static u32 ExitCheckPage(s32 state)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    switch (state)
    {
    case 0:
        PlaySE(SE_SELECT);
        TrainerPicSlideOffscreen(gfx);
        PokenavList_ReshowListFromCheckPage();
        return LT_INC_AND_PAUSE;
    case 1:
        if (PokenavList_IsTaskActive() || WaitForTrainerPic(gfx))
            return LT_PAUSE;

        DrawPokenavBar(gText_MatchCall, HELPBAR_MC_TRAINER_LIST);
        UpdateMatchCallInfoBox(gfx);
        return LT_INC_AND_PAUSE;
    case 2:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;
        break;
    }

    return LT_FINISH;
}

static u32 ShowCheckPageUp(s32 state)
{
    int topId;
    int delta;
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    switch (state)
    {
    case 0:
        topId = PokenavList_GetTopIndex();
        delta = GetIndexDeltaOfNextCheckPageUp(topId);
        if (delta)
        {
            PlaySE(SE_SELECT);
            gfx->pageDelta = delta;
            TrainerPicSlideOffscreen(gfx);
            return LT_INC_AND_PAUSE;
        }
        break;
    case 1:
        if (WaitForTrainerPic(gfx))
            return LT_PAUSE;

        PrintMatchCallLocation(gfx, gfx->pageDelta);
        return LT_INC_AND_PAUSE;
    case 2:
        PrintCheckPageInfo(gfx->pageDelta);
        return LT_INC_AND_PAUSE;
    case 3:
        LoadCheckPageTrainerPic(gfx);
        return LT_INC_AND_PAUSE;
    case 4:
        if (PokenavList_IsTaskActive() || WaitForTrainerPic(gfx))
            return LT_PAUSE;
        break;
    }

    return LT_FINISH;
}

static u32 ExitMatchCall(s32 state)
{
    switch (state)
    {
    case 0:
        PlaySE(SE_SELECT);
        SetPokeballIconsFlashing(FALSE);
        PokenavFadeScreen(POKENAV_FADE_TO_BLACK);
        return LT_INC_AND_PAUSE;
    case 1:
        if (IsPaletteFadeActive())
            return LT_PAUSE;
        break;
    }

    return LT_FINISH;
}

static void CreateMatchCallList(struct Pokenav_MatchCallGfx *gfx)
{
    struct PokenavListTemplate template;
    template.list = (struct PokenavListItem *)GetMatchCallList();
    template.count = GetNumberRegistered();
    template.itemSize = sizeof(struct PokenavListItem);
    template.startIndex = 0;
    template.item_X = LIST_TILE_X;
    template.windowWidth = LIST_TILE_WIDTH;
    template.listTop = LIST_TILE_Y;
    template.maxShowed = LIST_ROWS;
    template.fillValue = PAGE_PALETTE_ID;
    template.fontId = FONT_NARROW;
    template.pageWindowId = gfx->pageWindowId;
    template.bufferItemFunc = (PokenavListBufferItemFunc)BufferMatchCallNameAndDesc;
    template.iconDrawFunc = TryDrawRematchPokeballIcon;
    CreatePokenavList(&sMatchCallBgTemplates[1], &template, LIST_BASE_TILE);
    CreateTask(Task_FlashPokeballIcons, 7);
}

static void DestroyMatchCallList(void)
{
    DestroyPokenavList();
    DestroyTask(FindTaskIdByFunc(Task_FlashPokeballIcons));
}

#define tSinIdx data[0]
#define tSinVal data[1]
#define tActive data[15]

static void SetPokeballIconsFlashing(bool32 active)
{
    u8 taskId = FindTaskIdByFunc(Task_FlashPokeballIcons);
    if (taskId != TASK_NONE)
        gTasks[taskId].tActive = active;
}

static void Task_FlashPokeballIcons(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    if (tActive)
    {
        tSinIdx += 4;
        tSinIdx &= 0x7F;
        tSinVal = gSineTable[tSinIdx] >> 4;
        PokenavCopyPalette(sPokeball_Pal, &sPokeball_Pal[0x10], 0x10, 0x10, tSinVal, &gPlttBufferUnfaded[BG_PLTT_ID(POKEBALL_PALETTE_ID)]);
        if (!gPaletteFade.active)
            CpuCopy32(&gPlttBufferUnfaded[BG_PLTT_ID(POKEBALL_PALETTE_ID)], &gPlttBufferFaded[BG_PLTT_ID(POKEBALL_PALETTE_ID)], PLTT_SIZE_4BPP);
    }
}

#undef tSinIdx
#undef tSinVal
#undef tActive

static void SetPokeballIcon(u16 windowId, u32 row, bool32 visible)
{
    u16 *tilemap;

    // The icon takes the place of the last column of the window
    PutWindowRectTilemap(windowId, LIST_TILE_WIDTH - 1, row * 2, 1, 2);
    if (visible)
    {
        tilemap = GetBgTilemapBuffer(GetWindowAttribute(windowId, WINDOW_BG));
        tilemap += row * 64 + LIST_TILE_X + LIST_TILE_WIDTH - 1;
        tilemap[0] = (POKEBALL_PALETTE_ID << 12) | POKEBALL_BASE_TILE;
        tilemap[0x20] = (POKEBALL_PALETTE_ID << 12) | (POKEBALL_BASE_TILE + 1);
    }
}

static void TryDrawRematchPokeballIcon(u16 windowId, u32 rematchId, u32 tileOffset)
{
    SetPokeballIcon(windowId, tileOffset, ShouldDrawRematchPokeballIcon(rematchId));
}

void ClearRematchPokeballIcon(u16 windowId, u32 tileOffset)
{
    SetPokeballIcon(windowId, tileOffset, FALSE);
}

// The rows above and under the visible ones hold old text and are only shown by the scrolling
static void ShowListInsidePanelOnly(void)
{
    SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(LIST_X + 2, LIST_X + LIST_WIDTH - 2));
    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(LIST_TILE_Y * 8, (LIST_TILE_Y + LIST_ROWS * 2) * 8));
    SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_BG_ALL | WININ_WIN0_OBJ | WININ_WIN0_CLR);
    SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG0 | WINOUT_WIN01_BG1 | WINOUT_WIN01_BG3 | WINOUT_WIN01_OBJ | WINOUT_WIN01_CLR);
    SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON);
}

static void DrawMatchCallPage(struct Pokenav_MatchCallGfx *gfx)
{
    CpuFill16(0, gfx->pageTilemapBuffer, sizeof(gfx->pageTilemapBuffer));
    SetBgTilemapBuffer(1, gfx->pageTilemapBuffer);
    gfx->pageWindowId = AddWindow(&sPageWindowTemplate);
    FillWindowPixelBuffer(gfx->pageWindowId, PIXEL_FILL(0));
    PutWindowTilemap(gfx->pageWindowId);
    DrawPagePanel(gfx->pageWindowId, LEFT_X, LOCATION_Y, LEFT_WIDTH, LOCATION_HEIGHT);
    DrawPagePanel(gfx->pageWindowId, LEFT_X, INFO_Y, LEFT_WIDTH, INFO_HEIGHT);
    DrawPagePanel(gfx->pageWindowId, LIST_X, LOCATION_Y, LIST_WIDTH, INFO_Y + INFO_HEIGHT - LOCATION_Y);
    CopyWindowToVram(gfx->pageWindowId, COPYWIN_FULL);
}

static void ClearMatchCallInfoBox(struct Pokenav_MatchCallGfx *gfx)
{
    DrawPagePanel(gfx->pageWindowId, LEFT_X, INFO_Y, LEFT_WIDTH, INFO_HEIGHT);
}

static void UpdateMatchCallInfoBox(struct Pokenav_MatchCallGfx *gfx)
{
    u32 numTrainerBattles = min(GetGameStat(GAME_STAT_TRAINER_BATTLES), 99999);

    ClearMatchCallInfoBox(gfx);
    PrintMatchCallInfoNumber(gfx, COMPOUND_STRING("REGISTERED"), GetNumberRegistered(), INFO_Y + 4);
    PrintMatchCallInfoNumber(gfx, COMPOUND_STRING("BATTLES"), numTrainerBattles, INFO_Y + 38);
    CopyWindowToVram(gfx->pageWindowId, COPYWIN_GFX);
}

static void PrintMatchCallInfoNumber(struct Pokenav_MatchCallGfx *gfx, const u8 *label, u32 number, u32 y)
{
    u8 str[6];

    ConvertIntToDecimalStringN(str, number, STR_CONV_MODE_LEFT_ALIGN, 5);
    DrawPageLabel(gfx->pageWindowId, FONT_NARROW, label, INFO_LABEL_X, y, INFO_LABEL_WIDTH, TRUE);
    PrintPageText(gfx->pageWindowId, FONT_NORMAL, str, INFO_LABEL_X + GetStringRightAlignXOffset(FONT_NORMAL, str, INFO_LABEL_WIDTH - 2), y + 15);
}

static void PrintMatchCallLocation(struct Pokenav_MatchCallGfx *gfx, int delta)
{
    u8 mapName[32];
    u32 fontId, x;
    int index = PokenavList_GetSelectedIndex() + delta;
    mapsec_s32_t mapSec = GetMatchCallMapSec(index);
    if (mapSec != MAPSEC_NONE)
        GetMapName(mapName, mapSec, 0);
    else
        StringCopy(mapName, gText_Unknown);

    fontId = GetFontIdToFit(mapName, FONT_NARROW, 0, INFO_LABEL_WIDTH);
    x = INFO_LABEL_X + GetStringCenterAlignXOffset(fontId, mapName, INFO_LABEL_WIDTH);
    FillWindowPixelRect(gfx->pageWindowId, PIXEL_FILL(MENU_COLOR_PANEL), LEFT_X + 3, LOCATION_Y + 2, LEFT_WIDTH - 6, LOCATION_HEIGHT - 4);
    PrintPageText(gfx->pageWindowId, fontId, mapName, x, LOCATION_Y + 2);
    CopyWindowRectToVram(gfx->pageWindowId, COPYWIN_GFX, 0, 0, 12, 3);
}

static void PrintMatchCallSelectionOptions(struct Pokenav_MatchCallGfx *gfx)
{
    gfx->optionsCursorPos = GetMatchCallOptionCursorPos();
    ClearMatchCallInfoBox(gfx);
    for (u32 i = 0; i < MATCH_CALL_OPTION_COUNT; i++)
        DrawMatchCallOption(gfx, i);
    CopyWindowToVram(gfx->pageWindowId, COPYWIN_GFX);
}

static void DrawMatchCallOption(struct Pokenav_MatchCallGfx *gfx, u32 pos)
{
    u32 option = GetMatchCallOptionId(pos);
    u32 y = OPTIONS_Y + pos * OPTION_HEIGHT;

    if (option == MATCH_CALL_OPTION_COUNT)
        return;

    DrawPageRow(gfx->pageWindowId, LEFT_X + 3, y, LEFT_WIDTH - 6, pos == gfx->optionsCursorPos);
    PrintPageText(gfx->pageWindowId, FONT_NORMAL, sMatchCallOptionTexts[option], LEFT_X + 14, y);
}

static void UpdateWindowsReturnToTrainerList(struct Pokenav_MatchCallGfx *gfx)
{
    UpdateMatchCallInfoBox(gfx);
}

static bool32 IsDma3ManagerBusyWithBgCopy1(struct Pokenav_MatchCallGfx *gfx)
{
    return IsDma3ManagerBusyWithBgCopy();
}

static void UpdateWindowsToShowCheckPage(struct Pokenav_MatchCallGfx *gfx)
{
    BlitBitmapRectToWindow(gfx->pageWindowId, sTrainerBackground_Gfx, 0, 0, TRAINER_BG_WIDTH, TRAINER_BG_HEIGHT,
                           LEFT_X + 2, INFO_Y + 2, LEFT_WIDTH - 4, INFO_HEIGHT - 4);
    CopyWindowToVram(gfx->pageWindowId, COPYWIN_GFX);
}

static void DrawCallMsgBox(struct Pokenav_MatchCallGfx *gfx)
{
    DrawMatchCallTextBoxBorder(gfx->msgBoxWindowId, CALL_WINDOW_BASE_TILE, CALL_WINDOW_PALETTE_ID);
    FillWindowPixelBuffer(gfx->msgBoxWindowId, PIXEL_FILL(MENU_COLOR_PANEL));
    PutWindowTilemap(gfx->msgBoxWindowId);
    CopyWindowToVram(gfx->msgBoxWindowId, COPYWIN_FULL);
}

static void DrawMsgBoxForMatchCallMsg(struct Pokenav_MatchCallGfx *gfx)
{
    struct Sprite *sprite;

    DrawCallMsgBox(gfx);
    sprite = GetSpinningPokenavSprite();
    sprite->x = 24;
    sprite->y = 136;
    sprite->y2 = 0;
}

static void DrawMsgBoxForCloseByMsg(struct Pokenav_MatchCallGfx *gfx)
{
    DrawCallMsgBox(gfx);
}

static bool32 IsDma3ManagerBusyWithBgCopy2(struct Pokenav_MatchCallGfx *gfx)
{
    return IsDma3ManagerBusyWithBgCopy();
}

static void PrintCallingDots(struct Pokenav_MatchCallGfx *gfx)
{
    AddTextPrinterParameterized(gfx->msgBoxWindowId, FONT_NORMAL, sText_CallingDots, 32, 1, 1, NULL);
}

static bool32 WaitForCallingDotsText(struct Pokenav_MatchCallGfx *gfx)
{
    RunTextPrinters();
    return IsTextPrinterActiveOnWindow(gfx->msgBoxWindowId);
}

static void PrintTrainerIsCloseBy(struct Pokenav_MatchCallGfx *gfx)
{
    AddTextPrinterParameterized(gfx->msgBoxWindowId, FONT_NORMAL, gText_TrainerCloseBy, 0, 1, 1, NULL);
}

static bool32 WaitForTrainerIsCloseByText(struct Pokenav_MatchCallGfx *gfx)
{
    RunTextPrinters();
    return IsTextPrinterActiveOnWindow(gfx->msgBoxWindowId);
}

static void PrintMatchCallMessage(struct Pokenav_MatchCallGfx *gfx)
{
    int index = PokenavList_GetSelectedIndex();
    const u8 *str = GetMatchCallMessageText(index, &gfx->newRematchRequest);
    u8 speed = GetPlayerTextSpeedDelay();
    AddTextPrinterParameterized(gfx->msgBoxWindowId, FONT_NORMAL, str, 32, 1, speed, NULL);
}

static bool32 WaitForMatchCallMessageText(struct Pokenav_MatchCallGfx *gfx)
{
    if (JOY_HELD(A_BUTTON))
        gTextFlags.canABSpeedUpPrint = TRUE;
    else
        gTextFlags.canABSpeedUpPrint = FALSE;

    RunTextPrinters();
    return IsTextPrinterActiveOnWindow(gfx->msgBoxWindowId);
}

static void EraseCallMessageBox(struct Pokenav_MatchCallGfx *gfx)
{
    HideSpinningPokenavSprite();
    FillBgTilemapBufferRect_Palette0(0, 0, 0, CALL_WINDOW_TILE_Y, DISPLAY_TILE_WIDTH, 6);
    CopyBgTilemapBufferToVram(0);
}

static bool32 WaitForCallMessageBoxErase(struct Pokenav_MatchCallGfx *gfx)
{
    return IsDma3ManagerBusyWithBgCopy();
}

static void AllocMatchCallSprites(void)
{
    u8 paletteNum;
    struct SpriteSheet spriteSheet;
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);

    // Load trainer pic gfx
    spriteSheet.data = gfx->trainerPicGfx;
    spriteSheet.size = sizeof(gfx->trainerPicGfx);
    spriteSheet.tag = GFXTAG_TRAINER_PIC;
    gfx->trainerPicGfxPtr = (u8 *)OBJ_VRAM0 + LoadSpriteSheet(&spriteSheet) * 0x20;
    paletteNum = AllocSpritePalette(PALTAG_TRAINER_PIC);
    gfx->trainerPicPalOffset = OBJ_PLTT_ID(paletteNum);
    gfx->trainerPicSprite = CreateTrainerPicSprite();
    gfx->trainerPicSprite->invisible = TRUE;
}

static void FreeMatchCallSprites(void)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    if (gfx->trainerPicSprite)
        DestroySprite(gfx->trainerPicSprite);

    FreeSpriteTilesByTag(GFXTAG_TRAINER_PIC);
    FreeSpritePaletteByTag(PALTAG_TRAINER_PIC);
}

static struct Sprite *CreateTrainerPicSprite(void)
{
    u8 spriteId = CreateSprite(&sTrainerPicSpriteTemplate, 47, 100, 6);
    return &gSprites[spriteId];
}

static void LoadCheckPageTrainerPic(struct Pokenav_MatchCallGfx *gfx)
{
    u16 cursor;
    enum TrainerPicID trainerPic = GetMatchCallTrainerPic(PokenavList_GetSelectedIndex());
    if (trainerPic >= 0)
    {
        DecompressDataWithHeaderWram(GetTrainerFrontPicData(trainerPic), gfx->trainerPicGfx);
        memcpy(gfx->trainerPicPal, GetTrainerFrontPicPalette(trainerPic), 32);
        cursor = RequestDma3Copy(gfx->trainerPicGfx, gfx->trainerPicGfxPtr, sizeof(gfx->trainerPicGfx), 1);
        LoadPalette(gfx->trainerPicPal, gfx->trainerPicPalOffset, sizeof(gfx->trainerPicPal));
        gfx->trainerPicSprite->data[0] = 0;
        gfx->trainerPicSprite->data[7] = cursor;
        gfx->trainerPicSprite->callback = SpriteCB_TrainerPicSlideOnscreen;
    }
}

static void TrainerPicSlideOffscreen(struct Pokenav_MatchCallGfx *gfx)
{
    gfx->trainerPicSprite->callback = SpriteCB_TrainerPicSlideOffscreen;
}

static bool32 WaitForTrainerPic(struct Pokenav_MatchCallGfx *gfx)
{
    return gfx->trainerPicSprite->callback != SpriteCallbackDummy;
}

static void SpriteCB_TrainerPicSlideOnscreen(struct Sprite *sprite)
{
    switch (sprite->data[0])
    {
    case 0:
        if (CheckForSpaceForDma3Request(sprite->data[7]) != -1)
        {
            sprite->x2 = -80;
            sprite->invisible = FALSE;
            sprite->data[0]++;
        }
        break;
    case 1:
        sprite->x2 += 8;
        if (sprite->x2 >= 0)
        {
            sprite->x2 = 0;
            sprite->callback = SpriteCallbackDummy;
        }
        break;
    }
}

static void SpriteCB_TrainerPicSlideOffscreen(struct Sprite *sprite)
{
    sprite->x2 -= 8;
    if (sprite->x2 <= -80)
    {
        sprite->invisible = TRUE;
        sprite->callback = SpriteCallbackDummy;
    }
}
