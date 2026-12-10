#ifndef GUARD_REGISTERED_ITEMS_H
#define GUARD_REGISTERED_ITEMS_H

// Breezy Emerald: list of key items registered for the SELECT button,
// with two shortcuts (SELECT + L and SELECT + R).

void ClearRegisteredItems(void);
bool32 IsItemRegistered(u16 itemId);
bool32 RegisterItem(u16 itemId);
void UnregisterItem(u16 itemId);
u32 CountRegisteredItems(void);
u16 GetRegisteredItemShortcut(u32 shortcut);
bool32 UseSelectButtonOnField(void);
bool32 UseRegisteredItemShortcutOnField(u32 shortcut);

#endif // GUARD_REGISTERED_ITEMS_H
