#include "global.h"
#include "bg.h"
#include "breezy_ui.h"
#include "contest.h"
#include "window.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "international_string_util.h"
#include "menu.h"
#include "menu_specialized.h"
#include "mon_markings.h"
#include "palette.h"
#include "pokenav.h"
#include "scanline_effect.h"
#include "string_util.h"
#include "strings.h"
#include "text.h"
#include "constants/rgb.h"

static u32 LoopedTask_TransitionMons(s32);
static u32 LoopedTask_ExitConditionGraphMenu(s32);
static u32 LoopedTask_MoveCursorNoTransition(s32);
static u32 LoopedTask_SlideMonOut(s32);
static u32 LoopedTask_OpenMonMarkingsWindow(s32);
static u32 LoopedTask_CloseMonMarkingsWindow(s32);

static u8 sInitialLoadId; // Never read

const u16 gConditionGraphData_Pal[] = INCGFX_U16("graphics/pokenav/condition/graph_data.pal", ".gbapal");
const u16 gConditionText_Pal[] = INCGFX_U16("graphics/pokenav/condition/text.pal", ".gbapal");
static const u8 sGraphPanel_Gfx[] = INCGFX_U8("graphics/pokenav/condition/graph_panel.png", ".4bpp");
static const u16 sGraphPanel_Pal[] = INCGFX_U16("graphics/pokenav/condition/graph_panel.png", ".gbapal");
static const u16 sMonMarkings_Pal[] = INCGFX_U16("graphics/pokenav/condition/mon_markings.pal", ".gbapal");

// Breezy Emerald: the panels, on the page. The search has the panel of the number at the top left, the party has the
// balls in the panel of the information. The graph is a BG with one color that only shows inside the windows
#define GRAPH_PALETTE_ID      2 // the page, with the colors of the conditions and the graph instead of the ones without use
#define GRAPH_COLOR           MENU_COLOR_BAR_SHADOW

#define PARTY_PICTURE_Y       2
#define PARTY_PICTURE_HEIGHT  81
#define PARTY_INFO_Y          85
#define PARTY_INFO_HEIGHT     58
#define PARTY_SPRITE_Y        (MON_PAGE_SPRITE_Y - 13)
#define PARTY_BALLS_X         10
#define PARTY_BALLS_Y         (PAGE_TOP + PARTY_INFO_Y + 46)
#define PARTY_BALLS_DISTANCE  12
#define PARTY_CANCEL_X        79

#define INFO_X                (MON_PAGE_LEFT_X + 6)
#define INFO_WIDTH            (MON_PAGE_LEFT_WIDTH - 10)

#define GRAPH_WIDTH           128
#define GRAPH_HEIGHT          112
#define GRAPH_CENTER_X        167
#define GRAPH_X               (GRAPH_CENTER_X - 63)
#define GRAPH_Y               16

static const struct {
    u8 x; // of the center
    u8 y;
} sConditionNamePositions[CONTEST_CATEGORIES_COUNT] =
{
    [CONTEST_CATEGORY_COOL]   = {GRAPH_CENTER_X, 16},
    [CONTEST_CATEGORY_BEAUTY] = {GRAPH_CENTER_X + 48, 56},
    [CONTEST_CATEGORY_CUTE]   = {GRAPH_CENTER_X + 26, 108},
    [CONTEST_CATEGORY_SMART]  = {GRAPH_CENTER_X - 26, 108},
    [CONTEST_CATEGORY_TOUGH]  = {GRAPH_CENTER_X - 48, 56},
};

static const LoopedTask sLoopedTaskFuncs[] =
{
    [CONDITION_FUNC_NONE]           = NULL,
    [CONDITION_FUNC_SLIDE_MON_IN]   = LoopedTask_TransitionMons,
    [CONDITION_FUNC_RETURN]         = LoopedTask_ExitConditionGraphMenu,
    [CONDITION_FUNC_NO_TRANSITION]  = LoopedTask_MoveCursorNoTransition,
    [CONDITION_FUNC_SLIDE_MON_OUT]  = LoopedTask_SlideMonOut,
    [CONDITION_FUNC_ADD_MARKINGS]   = LoopedTask_OpenMonMarkingsWindow,
    [CONDITION_FUNC_CLOSE_MARKINGS] = LoopedTask_CloseMonMarkingsWindow
};

typedef u8 ALIGNED(4) TilemapBuffer[BG_SCREEN_SIZE];

struct Pokenav_ConditionMenuGfx
{
    u32 loopedTaskId;
    TilemapBuffer tilemapBuffers[2];
    u8 partyPokeballSpriteIds[PARTY_SIZE];
    u32 (*callback)(void);
    s16 monTransitionX;
    u8 monPicSpriteId;
    u16 monPalIndex;
    u16 monGfxTileStart;
    void *monGfxPtr;
    u8 pageWindowId;
    struct MonMarkingsMenu marksMenu;
    struct Sprite *monMarksSprite;
    struct Sprite *conditionSparkleSprites[MAX_CONDITION_SPARKLES];
};

extern s8 GetConditionGraphMenuCurrentLoadIndex(void); // This function's declaration here is s8 vs. u8 in pokenav_conditions.c

static u32 LoopedTask_OpenConditionGraphMenu(s32);
static u32 GetConditionGraphMenuLoopedTaskActive(void);
static void CreateConditionMonPic(u8);
static void CreateMonMarkingsOrPokeballIndicators(void);
static void DrawConditionPage(struct Pokenav_ConditionMenuGfx *);
static void DrawConditionMonInfo(struct Pokenav_ConditionMenuGfx *, bool32);
static void VBlankCB_PokenavConditionGraph(void);
static void DoConditionGraphEnterTransition(void);
static void DoConditionGraphExitTransition(void);
static void SetExitVBlank(void);
static void ToggleGraphData(bool8);

bool32 OpenConditionGraphMenu(void)
{
    struct Pokenav_ConditionMenuGfx *menu = AllocSubstruct(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU_GFX, sizeof(struct Pokenav_ConditionMenuGfx));

    if (menu == NULL)
        return FALSE;

    menu->monPicSpriteId = SPRITE_NONE;
    menu->loopedTaskId = CreateLoopedTask(LoopedTask_OpenConditionGraphMenu, 1);
    menu->callback = GetConditionGraphMenuLoopedTaskActive;
    return TRUE;
}

void CreateConditionGraphMenuLoopedTask(s32 id)
{
    struct Pokenav_ConditionMenuGfx *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU_GFX);
    menu->loopedTaskId = CreateLoopedTask(sLoopedTaskFuncs[id], 1);
    menu->callback = GetConditionGraphMenuLoopedTaskActive;
}

u32 IsConditionGraphMenuLoopedTaskActive(void)
{
    struct Pokenav_ConditionMenuGfx *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU_GFX);
    return menu->callback();
}

static u32 GetConditionGraphMenuLoopedTaskActive(void)
{
    struct Pokenav_ConditionMenuGfx *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU_GFX);
    return IsLoopedTaskActive(menu->loopedTaskId);
}

static u32 LoopedTask_OpenConditionGraphMenu(s32 state)
{
    struct Pokenav_ConditionMenuGfx *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU_GFX);

    switch (state)
    {
    case 0:
        if (LoadConditionGraphMenuGfx() != TRUE)
            return LT_PAUSE;
        return LT_INC_AND_PAUSE;
    case 1:
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON | DISPCNT_WIN1_ON | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON);
        SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_BG1);
        SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(13, 3));
        menu->pageWindowId = InitMonPage(menu->tilemapBuffers[0]);
        menu->monTransitionX = -80;
        return LT_INC_AND_PAUSE;
    case 2:
        DrawConditionPage(menu);
        return LT_INC_AND_PAUSE;
    case 3:
        BgDmaFill(2, PIXEL_FILL(GRAPH_COLOR), MON_PAGE_OVERLAY_TILE, 1);
        SetBgTilemapBuffer(2, menu->tilemapBuffers[1]);
        FillBgTilemapBufferRect(2, MON_PAGE_OVERLAY_TILE, 0, 0, 32, 32, GRAPH_PALETTE_ID);
        CopyBgTilemapBufferToVram(2);
        GetConditionGraphPtr()->offsetX = GRAPH_CENTER_X - CONDITION_GRAPH_CENTER_X;
        ConditionGraph_InitWindow(2);
        FadeToBlackExceptPrimary();
        return LT_INC_AND_PAUSE;
    case 4:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;
        CreateConditionMonPic(0);
        return LT_INC_AND_PAUSE;
    case 5:
        CreateMonMarkingsOrPokeballIndicators();
        return LT_INC_AND_PAUSE;
    case 6:
        ShowBg(1);
        HideBg(2);
        ShowBg(3);
        DrawPokenavBar(COMPOUND_STRING("CONDITION"), IsConditionMenuSearchMode() ? HELPBAR_CONDITION_MON_STATUS : HELPBAR_CONDITION_PARTY);
        PokenavFadeScreen(POKENAV_FADE_FROM_BLACK);
        return LT_INC_AND_PAUSE;
    case 7:
        if (IsPaletteFadeActive())
            return LT_PAUSE;
        SetVBlankCallback_(VBlankCB_PokenavConditionGraph);
        return LT_INC_AND_PAUSE;
    case 8:
        DoConditionGraphEnterTransition();
        ConditionGraph_InitResetScanline(GetConditionGraphPtr());
        return LT_INC_AND_PAUSE;
    case 9:
        if (ConditionGraph_ResetScanline(GetConditionGraphPtr()))
            return LT_PAUSE;
        return LT_INC_AND_PAUSE;
    case 10:
        ToggleGraphData(TRUE);
        return LT_INC_AND_PAUSE;
    case 11:
        if (!ConditionMenu_UpdateMonEnter(GetConditionGraphPtr(), &menu->monTransitionX))
        {
            ResetConditionSparkleSprites(menu->conditionSparkleSprites);
            if (IsConditionMenuSearchMode() == TRUE || GetConditionGraphCurrentListIndex() != GetMonListCount())
                CreateConditionSparkleSprites(menu->conditionSparkleSprites, menu->monPicSpriteId, GetNumConditionMonSparkles());

            return LT_FINISH;
        }
        return LT_PAUSE;
    }

    return LT_FINISH;
}

static u32 LoopedTask_ExitConditionGraphMenu(s32 state)
{
    struct Pokenav_ConditionMenuGfx *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU_GFX);

    switch (state)
    {
    case 0:
        DoConditionGraphExitTransition();
        DestroyConditionSparkleSprites(menu->conditionSparkleSprites);
        return LT_INC_AND_CONTINUE;
    case 1:
        if (ConditionMenu_UpdateMonExit(GetConditionGraphPtr(), &menu->monTransitionX))
            return 2;
        ToggleGraphData(FALSE);
        return LT_INC_AND_CONTINUE;
    case 2:
        PokenavFadeScreen(POKENAV_FADE_TO_BLACK);
        return LT_INC_AND_PAUSE;
    case 3:
        if (IsPaletteFadeActive())
            return LT_PAUSE;
        FreeConditionSparkles(menu->conditionSparkleSprites);
        HideBg(1);
        HideBg(2);
        HideBg(3);
        return LT_INC_AND_CONTINUE;
    }

    return LT_FINISH;
}

static u32 LoopedTask_TransitionMons(s32 state)
{
    struct Pokenav_ConditionMenuGfx *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU_GFX);
    struct ConditionGraph *graph = GetConditionGraphPtr();

    switch (state)
    {
    case 0:
        LoadNextConditionMenuMonData(CONDITION_LOAD_MON_INFO);
        return LT_INC_AND_CONTINUE;
    case 1:
        LoadNextConditionMenuMonData(CONDITION_LOAD_GRAPH);
        return LT_INC_AND_CONTINUE;
    case 2:
        LoadNextConditionMenuMonData(CONDITION_LOAD_MON_PIC);
        DestroyConditionSparkleSprites(menu->conditionSparkleSprites);
        return LT_INC_AND_CONTINUE;
    case 3:
        ConditionGraph_TryUpdate(graph);
        return LT_INC_AND_CONTINUE;
    case 4:
        if (!MoveConditionMonOffscreen(&menu->monTransitionX))
        {
            CreateConditionMonPic(GetConditionGraphMenuCurrentLoadIndex());
            return LT_INC_AND_CONTINUE;
        }
        return LT_PAUSE;
    case 5:
        DrawConditionMonInfo(menu, TRUE);
        return LT_INC_AND_CONTINUE;
    case 6:
        graph = GetConditionGraphPtr();
        if (!ConditionMenu_UpdateMonEnter(graph, &menu->monTransitionX))
        {
            ResetConditionSparkleSprites(menu->conditionSparkleSprites);
            if (IsConditionMenuSearchMode() != TRUE && GetConditionGraphCurrentListIndex() == GetMonListCount())
                return LT_INC_AND_CONTINUE;

            CreateConditionSparkleSprites(menu->conditionSparkleSprites, menu->monPicSpriteId, GetNumConditionMonSparkles());
            return LT_INC_AND_CONTINUE;
        }
        return LT_PAUSE;
    }

    return LT_FINISH;
}

static u32 LoopedTask_MoveCursorNoTransition(s32 state)
{
    struct Pokenav_ConditionMenuGfx *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU_GFX);

    switch (state)
    {
    case 0:
        LoadNextConditionMenuMonData(CONDITION_LOAD_MON_INFO);
        return LT_INC_AND_CONTINUE;
    case 1:
        LoadNextConditionMenuMonData(CONDITION_LOAD_GRAPH);
        return LT_INC_AND_CONTINUE;
    case 2:
        LoadNextConditionMenuMonData(CONDITION_LOAD_MON_PIC);
        return LT_INC_AND_CONTINUE;
    case 3:
        CreateConditionMonPic(GetConditionGraphMenuCurrentLoadIndex());
        return LT_INC_AND_CONTINUE;
    case 4:
        DrawConditionMonInfo(menu, TRUE);
        return LT_INC_AND_CONTINUE;
    case 5:
        if (!ConditionMenu_UpdateMonEnter(GetConditionGraphPtr(), &menu->monTransitionX))
        {
            ResetConditionSparkleSprites(menu->conditionSparkleSprites);
            CreateConditionSparkleSprites(menu->conditionSparkleSprites, menu->monPicSpriteId, GetNumConditionMonSparkles());
            return LT_INC_AND_CONTINUE;
        }
        return LT_PAUSE;
    }

    return LT_FINISH;
}

static u32 LoopedTask_SlideMonOut(s32 state)
{
    struct Pokenav_ConditionMenuGfx *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU_GFX);

    switch (state)
    {
    case 0:
        LoadNextConditionMenuMonData(CONDITION_LOAD_MON_INFO);
        return LT_INC_AND_CONTINUE;
    case 1:
        LoadNextConditionMenuMonData(CONDITION_LOAD_GRAPH);
        return LT_INC_AND_CONTINUE;
    case 2:
        LoadNextConditionMenuMonData(CONDITION_LOAD_MON_PIC);
        DestroyConditionSparkleSprites(menu->conditionSparkleSprites);
        return LT_INC_AND_CONTINUE;
    case 3:
        if (!ConditionMenu_UpdateMonExit(GetConditionGraphPtr(), &menu->monTransitionX))
            return LT_INC_AND_CONTINUE;
        return LT_PAUSE;
    case 4:
        DrawConditionMonInfo(menu, TRUE);
        return LT_INC_AND_CONTINUE;
    }

    return LT_FINISH;
}

static u32 LoopedTask_OpenMonMarkingsWindow(s32 state)
{
    OpenMonMarkingsMenu(TryGetMonMarkId(), 176, 32);
    DrawPokenavBar(COMPOUND_STRING("CONDITION"), HELPBAR_CONDITION_MARKINGS);
    return LT_FINISH;
}

static u32 LoopedTask_CloseMonMarkingsWindow(s32 state)
{
    FreeMonMarkingsMenu();
    DrawPokenavBar(COMPOUND_STRING("CONDITION"), HELPBAR_CONDITION_MON_STATUS);
    return LT_FINISH;
}

static void DrawConditionPage(struct Pokenav_ConditionMenuGfx *menu)
{
    static const u16 sGraphColor = RGB(7, 23, 13);

    LoadEmeraldPagePalette(GRAPH_PALETTE_ID);
    LoadPalette(&sGraphPanel_Pal[MENU_COLOR_SELECTED], BG_PLTT_ID(GRAPH_PALETTE_ID) + MENU_COLOR_SELECTED, PLTT_SIZEOF(16 - MENU_COLOR_SELECTED));
    LoadPalette(&sGraphColor, BG_PLTT_ID(GRAPH_PALETTE_ID) + GRAPH_COLOR, sizeof(sGraphColor));
    DrawPagePanel(menu->pageWindowId, LIST_PANEL_X, LIST_PANEL_Y, LIST_PANEL_WIDTH, LIST_PANEL_HEIGHT);
    BlitBitmapRectToWindow(menu->pageWindowId, sGraphPanel_Gfx, 0, 0, GRAPH_WIDTH, GRAPH_HEIGHT, GRAPH_X, GRAPH_Y, GRAPH_WIDTH, GRAPH_HEIGHT);
    for (u32 i = 0; i < CONTEST_CATEGORIES_COUNT; i++)
    {
        const u8 *name = gContestCategoryInfo[i].name;
        u32 width = GetStringWidth(FONT_NARROW, name, 0);

        PrintPageText(menu->pageWindowId, FONT_NARROW, name, sConditionNamePositions[i].x - width / 2, sConditionNamePositions[i].y);
    }

    if (IsConditionMenuSearchMode())
    {
        DrawMonPagePicture(menu->pageWindowId, MON_PAGE_PICTURE_Y, MON_PAGE_PICTURE_HEIGHT);
        DrawPagePanel(menu->pageWindowId, MON_PAGE_LEFT_X, MON_PAGE_INFO_Y, MON_PAGE_LEFT_WIDTH, MON_PAGE_INFO_HEIGHT);
    }
    else
    {
        DrawMonPagePicture(menu->pageWindowId, PARTY_PICTURE_Y, PARTY_PICTURE_HEIGHT);
        DrawPagePanel(menu->pageWindowId, MON_PAGE_LEFT_X, PARTY_INFO_Y, MON_PAGE_LEFT_WIDTH, PARTY_INFO_HEIGHT);
    }
    DrawConditionMonInfo(menu, FALSE);

    PutWindowRectTilemapOverridePalette(menu->pageWindowId, LIST_PANEL_X / 8, 0, DISPLAY_TILE_WIDTH - LIST_PANEL_X / 8, DISPLAY_TILE_HEIGHT - PAGE_TOP / 8, GRAPH_PALETTE_ID);
    CopyWindowToVram(menu->pageWindowId, COPYWIN_FULL);
}

static void PrintConditionMonName(struct Pokenav_ConditionMenuGfx *menu, const u8 *name, u32 y)
{
    PrintPageText(menu->pageWindowId, GetFontIdToFit(name, FONT_NORMAL, 0, INFO_WIDTH), name, INFO_X, y);
}

static void DrawConditionMonInfo(struct Pokenav_ConditionMenuGfx *menu, bool32 copyToVram)
{
    u32 id = GetConditionGraphMenuCurrentLoadIndex();
    u32 windowId = menu->pageWindowId;
    u32 y;

    if (IsConditionMenuSearchMode())
    {
        u8 text[8];

        ConvertIntToDecimalStringN(StringCopy(text, COMPOUND_STRING("No. ")), GetConditionMonDataBuffer(), STR_CONV_MODE_LEFT_ALIGN, 3);
        DrawMonPageNumber(windowId, gContestCategoryInfo[GetSelectedConditionSearch()].name, text);
        y = MON_PAGE_INFO_Y;
        FillWindowPixelRect(windowId, PIXEL_FILL(MENU_COLOR_PANEL), MON_PAGE_LEFT_X + 3, y + 2, MON_PAGE_LEFT_WIDTH - 6, MON_PAGE_INFO_HEIGHT - 4);
        PrintConditionMonName(menu, GetConditionMonNameText(id), y + 2);
        PrintPageText(windowId, FONT_NORMAL, GetConditionMonLevelText(id), INFO_X, y + 15);
        PrintPageText(windowId, FONT_NARROW, GetConditionMonLocationText(id), INFO_X, y + 28);
        if (copyToVram)
            CopyMonPageNumberToVram(windowId);
    }
    else
    {
        bool32 isCancel = GetConditionGraphCurrentListIndex() == GetMonListCount() - 1;

        y = PARTY_INFO_Y;
        FillWindowPixelRect(windowId, PIXEL_FILL(MENU_COLOR_PANEL), MON_PAGE_LEFT_X + 3, y + 2, MON_PAGE_LEFT_WIDTH - 6, PARTY_INFO_HEIGHT - 4);
        PrintConditionMonName(menu, isCancel ? COMPOUND_STRING("CANCEL") : GetConditionMonNameText(id), y + 4);
        PrintPageText(windowId, FONT_NORMAL, GetConditionMonLevelText(id), INFO_X, y + 19);
        if (isCancel)
        {
            DrawPageLabel(windowId, FONT_NORMAL, COMPOUND_STRING("×"), PARTY_CANCEL_X, y + 38, 11, TRUE);
        }
        else
        {
            FillWindowPixelRect(windowId, PIXEL_FILL(MENU_COLOR_PALE), PARTY_CANCEL_X, y + 39, 11, 13);
            PrintPageText(windowId, FONT_NORMAL, COMPOUND_STRING("×"), PARTY_CANCEL_X + 3, y + 38);
        }
    }

    if (copyToVram)
        CopyWindowRectToVram(windowId, COPYWIN_GFX, 0, y / 8, LIST_PANEL_X / 8, DISPLAY_TILE_HEIGHT - PAGE_TOP / 8 - y / 8);
}

static void SpriteCB_PartyPokeball(struct Sprite *sprite)
{
    if (sprite->data[0] == GetConditionGraphCurrentListIndex())
        StartSpriteAnim(sprite, CONDITION_ICON_SELECTED);
    else
        StartSpriteAnim(sprite, CONDITION_ICON_UNSELECTED);
}

void MonMarkingsCallback(struct Sprite *sprite)
{
    StartSpriteAnim(sprite, TryGetMonMarkId());
}

static void CreateMonMarkingsOrPokeballIndicators(void)
{
    struct SpriteSheet sprSheets[4];
    struct SpriteTemplate sprTemplate;
    struct SpritePalette sprPals[3];
    struct SpriteSheet sprSheet;
    struct Sprite *sprite;
    u16 i, spriteId;
    struct Pokenav_ConditionMenuGfx *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU_GFX);

    LoadConditionSelectionIcons(sprSheets, &sprTemplate, sprPals);
    if (IsConditionMenuSearchMode() == TRUE)
    {
        // Search Mode, load markings menu
        menu->marksMenu.baseTileTag = TAG_CONDITION_MARKINGS_MENU;
        menu->marksMenu.basePaletteTag = TAG_CONDITION_MARKINGS_MENU;
        InitMonMarkingsMenu(&menu->marksMenu);
        BufferMonMarkingsMenuTiles();
        sprite = CreateMonMarkingAllCombosSprite(TAG_CONDITION_MON_MARKINGS, TAG_CONDITION_MON_MARKINGS, sMonMarkings_Pal);
        sprite->oam.priority = 1;
        sprite->x = MON_PAGE_LEFT_X + MON_PAGE_LEFT_WIDTH - 19;
        sprite->y = PAGE_TOP + MON_PAGE_INFO_Y + 23;
        sprite->callback = MonMarkingsCallback;
        menu->monMarksSprite = sprite;
        PokenavFillPalette(IndexOfSpritePaletteTag(TAG_CONDITION_MON_MARKINGS), 0);
    }
    else
    {
        // Party Mode, load Pokéball selection icons
        LoadSpriteSheets(sprSheets);
        Pokenav_AllocAndLoadPalettes(sprPals);

        // Add icons for occupied slots
        for (i = 0; i < GetMonListCount() - 1; i++)
        {
            spriteId = CreateSpriteUnchecked(&sprTemplate, PARTY_BALLS_X + i * PARTY_BALLS_DISTANCE, PARTY_BALLS_Y, 0);
            if (spriteId != MAX_SPRITES)
            {
                menu->partyPokeballSpriteIds[i] = spriteId;
                gSprites[spriteId].data[0] = i;
                gSprites[spriteId].callback = SpriteCB_PartyPokeball;
            }
            else
            {
                menu->partyPokeballSpriteIds[i] = SPRITE_NONE;
            }
        }

        // Add icons for empty slots
        sprTemplate.tileTag = TAG_CONDITION_BALL_PLACEHOLDER;
        sprTemplate.callback = SpriteCallbackDummy;
        for (; i < PARTY_SIZE; i++)
        {
            spriteId = CreateSpriteUnchecked(&sprTemplate, PARTY_BALLS_X + 4 + i * PARTY_BALLS_DISTANCE, PARTY_BALLS_Y + 4, 0);
            if (spriteId != MAX_SPRITES)
            {
                menu->partyPokeballSpriteIds[i] = spriteId;
                gSprites[spriteId].oam.size = 0;
            }
            else
            {
                menu->partyPokeballSpriteIds[i] = SPRITE_NONE;
            }
        }
    }

    LoadConditionSparkle(&sprSheet, &sprPals[0]);
    LoadSpriteSheet(&sprSheet);
    sprPals[1].data = NULL;
    Pokenav_AllocAndLoadPalettes(sprPals);
}

static void FreeConditionMenuGfx(struct Pokenav_ConditionMenuGfx *menu)
{
    u8 i;

    if (IsConditionMenuSearchMode() == TRUE)
    {
        DestroySprite(menu->monMarksSprite);
        FreeSpriteTilesByTag(TAG_CONDITION_MARKINGS_MENU);
        FreeSpriteTilesByTag(TAG_CONDITION_MON_MARKINGS);
        FreeSpritePaletteByTag(TAG_CONDITION_MARKINGS_MENU);
        FreeSpritePaletteByTag(TAG_CONDITION_MON_MARKINGS);
    }
    else
    {
        for (i = 0; i < PARTY_SIZE; i++)
            DestroySprite(&gSprites[menu->partyPokeballSpriteIds[i]]);

        FreeSpriteTilesByTag(TAG_CONDITION_BALL);
        FreeSpriteTilesByTag(TAG_CONDITION_CANCEL);
        FreeSpriteTilesByTag(TAG_CONDITION_BALL_PLACEHOLDER);
        FreeSpritePaletteByTag(TAG_CONDITION_BALL);
        FreeSpritePaletteByTag(TAG_CONDITION_CANCEL);
    }

    if (menu->monPicSpriteId != SPRITE_NONE)
    {
        DestroySprite(&gSprites[menu->monPicSpriteId]);
        FreeSpriteTilesByTag(TAG_CONDITION_MON);
        FreeSpritePaletteByTag(TAG_CONDITION_MON);
    }
}

void FreeConditionGraphMenuSubstruct2(void)
{
    struct Pokenav_ConditionMenuGfx *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU_GFX);

    RemoveWindow(menu->pageWindowId);

    SetExitVBlank();
    ScanlineEffect_Stop();
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_BG0_ON | DISPCNT_OBJ_1D_MAP);
    FreeConditionMenuGfx(menu);
    FreePokenavSubstruct(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU_GFX);
}

void MonPicGfxSpriteCallback(struct Sprite *sprite)
{
    struct Pokenav_ConditionMenuGfx *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU_GFX);
    sprite->x = menu->monTransitionX + MON_PAGE_SPRITE_X;
}

static void CreateConditionMonPic(u8 id)
{
    struct SpriteTemplate sprTemplate;
    struct SpriteSheet sprSheet;
    struct SpritePalette sprPal;
    u8 spriteId;
    struct Pokenav_ConditionMenuGfx *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU_GFX);

    if (menu->monPicSpriteId == SPRITE_NONE)
    {
        LoadConditionMonPicTemplate(&sprSheet, &sprTemplate, &sprPal);
        sprSheet.data = GetConditionMonPicGfx(id);
        sprPal.data = GetConditionMonPal(id);
        menu->monPalIndex = LoadSpritePalette(&sprPal);
        menu->monGfxTileStart = LoadSpriteSheet(&sprSheet);
        spriteId = CreateSpriteUnchecked(&sprTemplate, MON_PAGE_SPRITE_X, IsConditionMenuSearchMode() ? MON_PAGE_SPRITE_Y : PARTY_SPRITE_Y, 0);
        menu->monPicSpriteId = spriteId;
        if (spriteId == MAX_SPRITES)
        {
            FreeSpriteTilesByTag(TAG_CONDITION_MON);
            FreeSpritePaletteByTag(TAG_CONDITION_MON);
            menu->monPicSpriteId = SPRITE_NONE;
        }
        else
        {
            menu->monPicSpriteId = spriteId;
            gSprites[menu->monPicSpriteId].callback = MonPicGfxSpriteCallback;
            menu->monGfxPtr = (void *)VRAM + BG_VRAM_SIZE + (menu->monGfxTileStart * 32);
            menu->monPalIndex = OBJ_PLTT_ID(menu->monPalIndex);
        }
    }
    else
    {
        DmaCopy16Defvars(3, GetConditionMonPicGfx(id), menu->monGfxPtr, MON_PIC_SIZE);
        LoadPalette(GetConditionMonPal(id), menu->monPalIndex, PLTT_SIZE_4BPP);
    }
}

static void VBlankCB_PokenavConditionGraph(void)
{
    struct ConditionGraph *graph = GetConditionGraphPtr();
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    ConditionGraph_Draw(graph);
    ScanlineEffect_InitHBlankDmaTransfer();
}

static void SetExitVBlank(void)
{
    SetPokenavVBlankCallback();
}

static void ToggleGraphData(bool8 showBg)
{
    if (showBg)
        ShowBg(2);
    else
        HideBg(2);
}

static void DoConditionGraphEnterTransition(void)
{
    struct ConditionGraph *graph = GetConditionGraphPtr();
    u8 id = GetConditionGraphMenuCurrentLoadIndex();

    sInitialLoadId = id;
    ConditionGraph_SetNewPositions(graph, graph->savedPositions[CONDITION_GRAPH_LOAD_MAX - 1], graph->savedPositions[id]);
    ConditionGraph_TryUpdate(graph);
}

// Transition the graph back to empty before exiting.
// This is skipped if the player is in party mode and the cursor
// is on Cancel, in which case the graph is already empty.
static void DoConditionGraphExitTransition(void)
{
    struct ConditionGraph *graph = GetConditionGraphPtr();

    if (IsConditionMenuSearchMode() || GetConditionGraphCurrentListIndex() != GetMonListCount() - 1)
        ConditionGraph_SetNewPositions(graph, graph->savedPositions[GetConditionGraphMenuCurrentLoadIndex()], graph->savedPositions[CONDITION_GRAPH_LOAD_MAX - 1]);
}

u8 GetMonMarkingsData(void)
{
    struct Pokenav_ConditionMenuGfx *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_CONDITION_GRAPH_MENU_GFX);

    if (IsConditionMenuSearchMode() == 1)
        return menu->marksMenu.markings;
    else
        return 0;
}
