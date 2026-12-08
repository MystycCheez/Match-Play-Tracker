#ifndef HANDLER_C
#define HANDLER_C

#include <stdbool.h>
#include <string.h>
#include <stdio.h>

#include "globals.h"
#include "structs.h"
#include "functions.h"
#include "text.h"
#include "get.h"
#include "handler.h"
#include "actions.h"

// TODO: Add save reminder dialog
void ExitHandler()
{
    GVARS.shouldExit = true;
}

void MouseMoveHandler()
{
    updateCollider();
    for (int i = 0; i < BTN_COUNT; i++) {
        if (i == Mouse.current) {
            UI.buttons[i].state = STATE_BTN_HIGHLIGHTED;
        } else UI.buttons[i].state = STATE_BTN_UNHIGHLIGHTED;
    }
}

#ifdef PLATFORM_WINDOWS
void WindowDragHandler()
{
    Vector2 windowPos = GetWindowPosition();
    windowPos.x += Mouse.pos.x - Mouse.startDragPos.x;
    windowPos.y += Mouse.pos.y - Mouse.startDragPos.y;
    SetWindowPosition(windowPos.x, windowPos.y);
}
#endif
#ifdef PLATFORM_LINUX
// TODO
void WindowDragHandler()
{
    Window.pos.x = Window.startDragPos.x + ((Mouse.pos.x - Mouse.startDragPos.x) * 2);
    Window.pos.y = Window.startDragPos.y + ((Mouse.pos.y - Mouse.startDragPos.y) * 2);
    SetWindowPosition(Window.pos.x, Window.pos.y);
}
#endif

void TextDragHandler()
{
    size_t index = xToCursorIndex(Mouse.pos.x);
    SelectToIndex(&ActiveCell.text, index);
}

void MouseDragHandler()
{
    updateCollisionMap();
    updateCollider();
    if (Mouse.startDrag == TITLEBAR) {
        WindowDragHandler();
    } else if (Mouse.startDrag == SHEET) {
        if (GVARS.scope == SCOPE_SHEET) {
            // TODO: Dragging cells
        } else {
            if (Mouse.pos.x != Mouse.startDragPos.x)
            TextDragHandler();
        }
    } 
}

void MouseSheetHandler()
{
    size_t index = xyToIndex(Mouse.pos);
    if (Sheet.cells[index].selectable) {
        if (index == Sheet.activeCellIndex) {
            GVARS.scope = SCOPE_CELL;
        } else {
            GVARS.scope = SCOPE_SHEET;
            if ((Sheet.activeCellIndex % 3 != 0) && (Sheet.activeCellIndex > 3)) {
                // char* cellText = gapStrToStr(ActiveCell.text);
                if (ActiveCell.text.capacity > 0) {
                    CellOverwriteHandler();
                    UpdateScores();
                }
                // free(cellText);
            }
            updateSheetIndex(index);
        }
    } else unselectCells();
}

void MouseReleaseHandler()
{
    if (Mouse.current == EXIT) {
        UI.buttons[BTN_EXIT].state = STATE_BTN_PRESSED;
        ExitHandler();
    } else if (Mouse.current == MINIMIZE) {
        UI.buttons[BTN_MINIMIZE].state = STATE_BTN_PRESSED;
        MinimizeWindow();
    } else if (Mouse.current == TITLEBAR) {
        A_Deselect_Or_Undo_Backout();
        unselectCells();
    } else if (Mouse.current == SHEET) {
        // TODO: Multiple cell selection?
    }
}

void MousePressedHandler()
{
    Mouse.startDrag = Mouse.current;
    Mouse.startDragPos = Mouse.pos;
    Mouse.absoluteStartDragPos = Mouse.absolutePos;
    Window.startDragPos = Window.pos;
    if (Mouse.current == SHEET) {
        MouseSheetHandler();
    }
    if (GVARS.scope == SCOPE_CELL) {
        size_t start_index = xToCursorIndex(Mouse.pos.x);
        MoveCursorToIndex(&ActiveCell.text, start_index);
    }
}

void MouseCollisionHandler()
{
    if (Mouse.pressed) {
        MousePressedHandler();
    } else if (Mouse.down && !Mouse.pressed) {
        MouseDragHandler();
    } else if (Mouse.released) {
        MouseReleaseHandler();
    } else {
        MouseMoveHandler();
    }
}

void updateCollider()
{
    if      (Mouse.Collision.exit)     {Mouse.current = EXIT;}
    else if (Mouse.Collision.minimize) {Mouse.current = MINIMIZE;}
    else if (Mouse.Collision.titleBar) {Mouse.current = TITLEBAR;}
    else                               {Mouse.current = SHEET;}
}

void updateCollisionMap()
{
    Mouse.Collision = (CollisionMap) {
        CheckCollisionPointRec(Mouse.pos, getButtonRect(BTN_EXIT)),
        CheckCollisionPointRec(Mouse.pos, getButtonRect(BTN_MINIMIZE)),
        CheckCollisionPointRec(Mouse.pos, TitleBar.Rec),
        CheckCollisionPointRec(Mouse.pos, getSheetRect())
    };
}

void MouseHandler()
{
    Mouse.pos = GetMousePosition();
    Mouse.absolutePos = (Vector2){GetMousePosition().x + GetWindowPosition().x, GetMousePosition().y + GetWindowPosition().y};
    Mouse.down = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    Mouse.pressed = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    Mouse.released = IsMouseButtonReleased(MOUSE_BUTTON_LEFT);

    updateCollisionMap();
    MouseCollisionHandler();
}

void EnterNavigationHandler()
{
    if (Sheet.activeCellIndex % 3 == 0) {
        if (Sheet.activeCellIndex + 3 == CELL_COUNT - 3) {
            unselectCells();
        } else updateSheetIndex(Sheet.activeCellIndex + 3);
        return;
    }
    if (Sheet.activeCellIndex == CELL_COUNT - 5) {
        if (getOppositeCell().text.str[0] != 0) {
            unselectCells();
        } else updateSheetIndex(getOppositeCellIndex());
        return;
    } else if (Sheet.activeCellIndex == CELL_COUNT - 4) {
        if (getOppositeCell().text.str[0] != 0) {
            unselectCells();
        } else updateSheetIndex(getOppositeCellIndex());
        return;
    } 
    if (Sheet.activeCellIndex % 3 == 2) {
        if (getOppositeCell().text.str[0] == 0) {
            updateSheetIndex(getOppositeCellIndex());
        } else updateSheetIndex(Sheet.activeCellIndex + 2);
    } else if (Sheet.activeCellIndex % 3 == 1) {
        if (getOppositeCell().text.str[0] == 0) {
            updateSheetIndex(getOppositeCellIndex());
        } else updateSheetIndex(Sheet.activeCellIndex + 3);
    }
}

void CellOverwriteHandler()
{
    if (ActiveCell.text.str[0] == '\0') {
        return;
    }
    if (ActiveCell.text.str[0] == '#') {
        setCellTextColor(ActiveCell.text.str);
    }
    if (Sheet.activeCellIndex > 2 && Sheet.activeCellIndex < CELL_COUNT - 3) {
        char filteredText[CELL_TEXT_LENGTH];
        strcpy(filteredText, filterCellText(ActiveCell.text.str));
        SetText(&ActiveCell.text, filteredText);
    }
    printf("CellOverwriteHandler\n");
}

void CellInputHandler()
{
    if (GVARS.scope == SCOPE_OVERVIEW) return;
    if (Sheet.activeCellIndex == 0) return;
    char key_char = 0;

    while ((key_char = GetCharPressed()) > 0) {
        // printf("%c\n", key_char);
        if ((key_char >= 32) && (key_char <= 125)) {
            if (GVARS.scope == SCOPE_CELL) {
                if (ActiveCell.text.capacity > 0) {
                    DeleteSelection(&ActiveCell.text);
                    PlaceChar(&ActiveCell.text, key_char);
                } else PlaceChar(&ActiveCell.text, key_char);
            } else {
                GVARS.scope = SCOPE_CELL;
                SetText(&ActiveCell.text, "\0");
                CellOverwriteHandler();
                UpdateScores();
                PlaceChar(&ActiveCell.text, key_char);
            }
        }
        printf("%s\n", ActiveCell.text.str);
    }
}

// GetKeyPressed() does not act the same as GetCharPressed()
// GetCharPressed() handles holding down a key to repeat an input
// GetKeyPressed() does not do this!
void KeyHandler()
{
    while ((KeyData.pressed = GetKeyPressed()) > 0) {
        KeyData.ctrl = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
        KeyData.shift = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);
        KeyData.alt = IsKeyDown(KEY_LEFT_ALT) || IsKeyDown(KEY_RIGHT_ALT);
        
        int KeyIndex = GetKeyIndex(KeyData.pressed);
        if (KeyIndex == -1) return;
        int KeyCombo = GetKeyComboIndex(KeyIndex, GetModifier());
        if (KeyCombo == UNUSED_KEY_COMBO) return;
        Action CurrentAction = ActionTable[GVARS.scope][KeyCombo];
        if (CurrentAction == A_DONOTHING) return;
        Action_Function[CurrentAction]();
        
        printf("%s\n", GetActionText(CurrentAction));
    }
}

void CursorHandler()
{
    if (Cursor.type == MOUSE_CURSOR_DEFAULT) {
        if (GVARS.scope == SCOPE_CELL) {
            if (CheckCollisionPointRec(Mouse.pos, getCellRect(Sheet.activeCellIndex))) {
                SetMouseCursor(MOUSE_CURSOR_IBEAM);
                Cursor.type = MOUSE_CURSOR_IBEAM;
            }
        }
    } else if (
        (GVARS.scope != SCOPE_CELL) || 
        (!CheckCollisionPointRec(Mouse.pos, getCellRect(Sheet.activeCellIndex)))
    ) {
        SetMouseCursor(MOUSE_CURSOR_DEFAULT);
        Cursor.type = MOUSE_CURSOR_DEFAULT;
    } 
}

#endif