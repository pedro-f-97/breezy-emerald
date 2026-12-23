#ifndef GUARD_BATTLE_MENU_H
#define GUARD_BATTLE_MENU_H

void DrawActionMenu(u32 selectedButton);
void DrawActionButton(u32 button, bool32 selected);
void DrawMoveMenuBackground(void);
void DrawMoveButton(enum MoveSlot slot, bool32 selected, const u8 *name, enum Type type, const u8 *mark, u32 pp, u32 maxPP);
void DrawMoveMenuText(const u8 *text);
void DrawBattleOptionCursor(u32 windowId, u32 option);
void ClearBattleOptionCursor(u32 windowId, u32 option);

#endif // GUARD_BATTLE_MENU_H
