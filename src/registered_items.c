// Breezy Emerald: key items registered for the SELECT button.
//
// Registering a key item in the Bag adds it to a list of up to
// REGISTERED_ITEMS_MAX items (kept in SaveBlock3). In the overworld:
// - SELECT (released without L or R) uses the only registered item, or
//   opens a small menu listing all of them when there are several;
// - SELECT + L and SELECT + R use the item assigned to that shortcut.
// In the menu: A uses the item, L/R assign (or clear) the shortcut of the
// highlighted item, START moves it to another position, B or SELECT close.

#include "global.h"
#include "registered_items.h"
#include "event_object_lock.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "item.h"
#include "item_menu.h"
#include "list_menu.h"
#include "main.h"
#include "malloc.h"
#include "map_name_popup.h"
#include "menu.h"
#include "script.h"
#include "script_menu.h"
#include "sound.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/items.h"
#include "constants/songs.h"

#define MENU_MAX_SHOWN      6
#define MENU_RIGHT_EDGE     28 // last tile column used by the item list window
#define MENU_TOP            0
#define MARKER_WIDTH        24 // room for the L / R shortcut markers
#define LIST_BASE_BLOCK     100 // base block used by CreateWindowFromRect

struct RegisteredItemsMenu
{
    struct ListMenuItem listItems[REGISTERED_ITEMS_MAX];
    u8 names[REGISTERED_ITEMS_MAX][ITEM_NAME_LENGTH + 8];
    u16 scrollOffset;
    u16 count;
    u8 listTaskId;
    u8 windowId;
    u8 hintWindowId;
    u8 arrowTaskId;
    s8 movingIndex; // -1 when no item is being moved
    u8 windowWidth;
};

static EWRAM_DATA struct RegisteredItemsMenu *sMenu = NULL;

static const u8 sText_ShortcutL[] = _("{L_BUTTON}");
static const u8 sText_ShortcutR[] = _("{R_BUTTON}");
static const u8 sText_MenuHint[] = _("{A_BUTTON}USE {L_BUTTON}{R_BUTTON}SHORTCUT {START_BUTTON}MOVE {B_BUTTON}EXIT");
static const u8 sText_MovingColor[] = _("{COLOR BLUE}");

static void OpenRegisteredItemsMenu(void);
static void Task_RegisteredItemsMenu(u8 taskId);

// ---------------------------------------------------------------------------
// Registered item list
// ---------------------------------------------------------------------------

void ClearRegisteredItems(void)
{
    u32 i;

    for (i = 0; i < REGISTERED_ITEMS_MAX; i++)
        gSaveBlock3Ptr->registeredItems[i] = ITEM_NONE;
    for (i = 0; i < REGISTERED_ITEM_SHORTCUT_COUNT; i++)
        gSaveBlock3Ptr->registeredItemShortcuts[i] = ITEM_NONE;
}

// Drops empty slots and items that are no longer in the Bag, keeping the order,
// and clears shortcuts whose item is no longer registered.
static void TidyRegisteredItems(void)
{
    u32 i, count = 0;

    for (i = 0; i < REGISTERED_ITEMS_MAX; i++)
    {
        u16 itemId = gSaveBlock3Ptr->registeredItems[i];

        if (itemId != ITEM_NONE && CheckBagHasItem(itemId, 1))
            gSaveBlock3Ptr->registeredItems[count++] = itemId;
    }
    for (i = count; i < REGISTERED_ITEMS_MAX; i++)
        gSaveBlock3Ptr->registeredItems[i] = ITEM_NONE;

    for (i = 0; i < REGISTERED_ITEM_SHORTCUT_COUNT; i++)
    {
        if (!IsItemRegistered(gSaveBlock3Ptr->registeredItemShortcuts[i]))
            gSaveBlock3Ptr->registeredItemShortcuts[i] = ITEM_NONE;
    }
}

bool32 IsItemRegistered(u16 itemId)
{
    u32 i;

    if (itemId == ITEM_NONE)
        return FALSE;
    for (i = 0; i < REGISTERED_ITEMS_MAX; i++)
    {
        if (gSaveBlock3Ptr->registeredItems[i] == itemId)
            return TRUE;
    }
    return FALSE;
}

// Returns FALSE if the list is full.
bool32 RegisterItem(u16 itemId)
{
    u32 i;

    if (IsItemRegistered(itemId))
        return TRUE;
    TidyRegisteredItems();
    for (i = 0; i < REGISTERED_ITEMS_MAX; i++)
    {
        if (gSaveBlock3Ptr->registeredItems[i] == ITEM_NONE)
        {
            gSaveBlock3Ptr->registeredItems[i] = itemId;
            return TRUE;
        }
    }
    return FALSE;
}

void UnregisterItem(u16 itemId)
{
    u32 i;

    for (i = 0; i < REGISTERED_ITEMS_MAX; i++)
    {
        if (gSaveBlock3Ptr->registeredItems[i] == itemId)
            gSaveBlock3Ptr->registeredItems[i] = ITEM_NONE;
    }
    TidyRegisteredItems();
}

u32 CountRegisteredItems(void)
{
    u32 i;

    TidyRegisteredItems();
    for (i = 0; i < REGISTERED_ITEMS_MAX; i++)
    {
        if (gSaveBlock3Ptr->registeredItems[i] == ITEM_NONE)
            break;
    }
    return i;
}

u16 GetRegisteredItemShortcut(u32 shortcut)
{
    if (shortcut >= REGISTERED_ITEM_SHORTCUT_COUNT)
        return ITEM_NONE;
    return gSaveBlock3Ptr->registeredItemShortcuts[shortcut];
}

static void ToggleRegisteredItemShortcut(u16 itemId, u32 shortcut)
{
    u32 i;

    if (gSaveBlock3Ptr->registeredItemShortcuts[shortcut] == itemId)
    {
        gSaveBlock3Ptr->registeredItemShortcuts[shortcut] = ITEM_NONE;
        return;
    }
    // An item has at most one shortcut
    for (i = 0; i < REGISTERED_ITEM_SHORTCUT_COUNT; i++)
    {
        if (gSaveBlock3Ptr->registeredItemShortcuts[i] == itemId)
            gSaveBlock3Ptr->registeredItemShortcuts[i] = ITEM_NONE;
    }
    gSaveBlock3Ptr->registeredItemShortcuts[shortcut] = itemId;
}

// ---------------------------------------------------------------------------
// Overworld buttons
// ---------------------------------------------------------------------------

bool32 UseSelectButtonOnField(void)
{
    u32 count = CountRegisteredItems();

    if (count <= 1)
        return UseRegisteredKeyItemOnField(gSaveBlock3Ptr->registeredItems[0]);
    if (!CanUseRegisteredKeyItemOnField())
        return FALSE;
    OpenRegisteredItemsMenu();
    return TRUE;
}

bool32 UseRegisteredItemShortcutOnField(u32 shortcut)
{
    u16 itemId;

    TidyRegisteredItems();
    itemId = GetRegisteredItemShortcut(shortcut);
    if (itemId == ITEM_NONE)
    {
        PlaySE(SE_FAILURE);
        return TRUE;
    }
    return UseRegisteredKeyItemOnField(itemId);
}

// ---------------------------------------------------------------------------
// Overworld menu
// ---------------------------------------------------------------------------

static void BuildMenuItemNames(void)
{
    u32 i;

    for (i = 0; i < sMenu->count; i++)
    {
        u8 *dst = sMenu->names[i];

        if (i == (u32)sMenu->movingIndex)
            dst = StringCopy(dst, sText_MovingColor);
        CopyItemName(gSaveBlock3Ptr->registeredItems[i], dst);
        sMenu->listItems[i].name = sMenu->names[i];
        sMenu->listItems[i].id = i;
    }
}

static void PrintShortcutMarker(u8 windowId, u32 id, u8 y)
{
    u16 itemId;
    const u8 *marker = NULL;

    if (id >= sMenu->count)
        return;
    itemId = gSaveBlock3Ptr->registeredItems[id];
    if (itemId == GetRegisteredItemShortcut(REGISTERED_ITEM_SHORTCUT_L))
        marker = sText_ShortcutL;
    else if (itemId == GetRegisteredItemShortcut(REGISTERED_ITEM_SHORTCUT_R))
        marker = sText_ShortcutR;
    if (marker != NULL)
        AddTextPrinterParameterized(windowId, MENU_FONT, marker, sMenu->windowWidth * 8 - 14, y, TEXT_SKIP_DRAW, NULL);
}

static void CreateMenuListTask(u16 scrollOffset, u16 selectedRow)
{
    gMultiuseListMenuTemplate = (struct ListMenuTemplate)
    {
        .items = sMenu->listItems,
        .itemPrintFunc = PrintShortcutMarker,
        .totalItems = sMenu->count,
        .maxShowed = min(sMenu->count, MENU_MAX_SHOWN),
        .windowId = sMenu->windowId,
        .item_X = 8,
        .upText_Y = 1,
        .cursorPal = 2,
        .fillValue = 1,
        .cursorShadowPal = 3,
        .lettersSpacing = 1,
        .scrollMultiple = LIST_NO_MULTIPLE_SCROLL,
        .fontId = MENU_FONT,
        // Keep 16-pixel rows with the shorter font.
        .itemVerticalPadding = 2,
    };
    sMenu->listTaskId = ListMenuInit(&gMultiuseListMenuTemplate, scrollOffset, selectedRow);
}

static void RefreshMenuList(void)
{
    u16 scrollOffset, selectedRow;

    DestroyListMenuTask(sMenu->listTaskId, &scrollOffset, &selectedRow);
    BuildMenuItemNames();
    CreateMenuListTask(scrollOffset, selectedRow);
    sMenu->scrollOffset = scrollOffset;
    CopyWindowToVram(sMenu->windowId, COPYWIN_FULL);
}

static void OpenRegisteredItemsMenu(void)
{
    u32 i, width = 0, left, height;
    struct WindowTemplate hintTemplate;

    LockPlayerFieldControls();
    FreezeObjectEvents();
    PlayerFreeze();
    StopPlayerAvatar();
    HideMapNamePopUpWindow();

    sMenu = AllocZeroed(sizeof(*sMenu));
    sMenu->count = CountRegisteredItems();
    sMenu->movingIndex = -1;
    sMenu->arrowTaskId = TASK_NONE;
    BuildMenuItemNames();

    for (i = 0; i < sMenu->count; i++)
        width = DisplayTextAndGetWidth(sMenu->names[i], width);
    sMenu->windowWidth = ConvertPixelWidthToTileWidth(width + MARKER_WIDTH);
    height = min(sMenu->count, MENU_MAX_SHOWN) * 2;
    left = MENU_RIGHT_EDGE - sMenu->windowWidth;

    LoadMessageBoxAndBorderGfx();
    sMenu->windowId = CreateWindowFromRect(left - 1, MENU_TOP, sMenu->windowWidth, height);
    SetStandardWindowBorderStyle(sMenu->windowId, FALSE);
    CreateMenuListTask(0, 0);
    CopyWindowToVram(sMenu->windowId, COPYWIN_FULL);

    if (sMenu->count > MENU_MAX_SHOWN)
    {
        struct ScrollArrowsTemplate arrows =
        {
            .firstArrowType = SCROLL_ARROW_UP,
            .firstX = left * 8 + sMenu->windowWidth * 4,
            .firstY = (MENU_TOP + 1) * 8 - 3,
            .secondArrowType = SCROLL_ARROW_DOWN,
            .secondX = left * 8 + sMenu->windowWidth * 4,
            .secondY = (MENU_TOP + 1 + height) * 8 + 3,
            .fullyUpThreshold = 0,
            .fullyDownThreshold = sMenu->count - MENU_MAX_SHOWN,
            .tileTag = 2000,
            .palTag = 100,
            .palNum = 0,
        };
        sMenu->arrowTaskId = AddScrollIndicatorArrowPair(&arrows, &sMenu->scrollOffset);
    }

    // The hint window tiles go right after the list window tiles
    hintTemplate = CreateWindowTemplate(0, 1, 17, 28, 2, 15, LIST_BASE_BLOCK + sMenu->windowWidth * height);
    sMenu->hintWindowId = AddWindow(&hintTemplate);
    PutWindowTilemap(sMenu->hintWindowId);
    SetStandardWindowBorderStyle(sMenu->hintWindowId, FALSE);
    FillWindowPixelBuffer(sMenu->hintWindowId, PIXEL_FILL(1));
    AddTextPrinterParameterized(sMenu->hintWindowId, FONT_SMALL, sText_MenuHint, 0, 1, TEXT_SKIP_DRAW, NULL);
    CopyWindowToVram(sMenu->hintWindowId, COPYWIN_FULL);

    ScheduleBgCopyTilemapToVram(0);
    PlaySE(SE_WIN_OPEN);
    CreateTask(Task_RegisteredItemsMenu, 80);
}

static void CloseRegisteredItemsMenu(u8 taskId, bool32 unlockControls)
{
    DestroyListMenuTask(sMenu->listTaskId, NULL, NULL);
    if (sMenu->arrowTaskId != TASK_NONE)
        RemoveScrollIndicatorArrowPair(sMenu->arrowTaskId);
    ClearStdWindowAndFrameToTransparent(sMenu->windowId, TRUE);
    RemoveWindow(sMenu->windowId);
    ClearStdWindowAndFrameToTransparent(sMenu->hintWindowId, TRUE);
    RemoveWindow(sMenu->hintWindowId);
    ScheduleBgCopyTilemapToVram(0);
    FREE_AND_SET_NULL(sMenu);
    DestroyTask(taskId);
    if (unlockControls)
    {
        ScriptUnfreezeObjectEvents();
        UnlockPlayerFieldControls();
    }
}

static u16 GetMenuSelectedRow(void)
{
    u16 scrollOffset, selectedRow;

    ListMenuGetScrollAndRow(sMenu->listTaskId, &scrollOffset, &selectedRow);
    return scrollOffset + selectedRow;
}

static void MoveRegisteredItem(u32 from, u32 to)
{
    u16 itemId = gSaveBlock3Ptr->registeredItems[from];

    while (from < to)
    {
        gSaveBlock3Ptr->registeredItems[from] = gSaveBlock3Ptr->registeredItems[from + 1];
        from++;
    }
    while (from > to)
    {
        gSaveBlock3Ptr->registeredItems[from] = gSaveBlock3Ptr->registeredItems[from - 1];
        from--;
    }
    gSaveBlock3Ptr->registeredItems[to] = itemId;
}

static void Task_RegisteredItemsMenu(u8 taskId)
{
    s32 input;
    // With the L=A button mode, L also counts as A: only a real A press uses an item
    bool32 pressedL = JOY_NEW(L_BUTTON) && !(gMain.newKeysRaw & A_BUTTON);

    if (sMenu->movingIndex >= 0)
    {
        if (JOY_NEW(START_BUTTON) || (JOY_NEW(A_BUTTON) && !pressedL))
        {
            PlaySE(SE_SELECT);
            MoveRegisteredItem(sMenu->movingIndex, GetMenuSelectedRow());
            sMenu->movingIndex = -1;
            RefreshMenuList();
        }
        else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            sMenu->movingIndex = -1;
            RefreshMenuList();
        }
        else
        {
            ListMenu_ProcessInput(sMenu->listTaskId);
        }
        return;
    }

    if (pressedL || JOY_NEW(R_BUTTON))
    {
        PlaySE(SE_SELECT);
        ToggleRegisteredItemShortcut(gSaveBlock3Ptr->registeredItems[GetMenuSelectedRow()],
                                     pressedL ? REGISTERED_ITEM_SHORTCUT_L : REGISTERED_ITEM_SHORTCUT_R);
        RefreshMenuList();
        return;
    }
    if (JOY_NEW(START_BUTTON))
    {
        PlaySE(SE_SELECT);
        sMenu->movingIndex = GetMenuSelectedRow();
        RefreshMenuList();
        return;
    }
    if (JOY_NEW(SELECT_BUTTON))
    {
        PlaySE(SE_SELECT);
        CloseRegisteredItemsMenu(taskId, TRUE);
        return;
    }

    input = ListMenu_ProcessInput(sMenu->listTaskId);
    switch (input)
    {
    case LIST_NOTHING_CHOSEN:
    case LIST_HEADER:
        break;
    case LIST_CANCEL:
        PlaySE(SE_SELECT);
        CloseRegisteredItemsMenu(taskId, TRUE);
        break;
    default:
    {
        u16 itemId = gSaveBlock3Ptr->registeredItems[input];

        PlaySE(SE_SELECT);
        CloseRegisteredItemsMenu(taskId, FALSE);
        if (!UseRegisteredKeyItemOnField(itemId))
        {
            ScriptUnfreezeObjectEvents();
            UnlockPlayerFieldControls();
        }
        break;
    }
    }
}
