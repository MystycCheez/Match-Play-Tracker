#ifndef ACTIONS_C
#define ACTIONS_C

#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "globals.h"
#include "structs.h"
#include "text.h"
#include "get.h"
#include "io.h"
#include "functions.h"
#include "handler.h"
#include "init.h"
#include "actions.h"

void A_DoNothing()
{
    return;
}

void A_ScopeDecrease()
{
    if (GVARS.scope > 0) GVARS.scope -= 1;
}

void A_SelectChar()
{
    SelectChar(&ActiveCell.text, getMoveDir());
    
}

void A_SelectAll()
{
    A_MoveCursorToStart();
    while (SelectChar(&ActiveCell.text, DIR_RIGHT)) {
        A_DoNothing();
    }
}

void A_SelectAllFromCursorTowardsDir()
{
    SelectToIndex(&ActiveCell.text, ActiveCell.text.capacity);
}

void A_MoveCursor()
{
    MoveCursor(&ActiveCell.text, getMoveDir());
    printf("Cursor: %zu\n", ActiveCell.text.cursor);
}

void A_MoveCursorByToken()
{
    assert(!"TODO: A_MoveCursor_Token");
}

void A_MoveCursorToStart()
{
    MoveCursorToIndex(&ActiveCell.text, 0);
}

void A_MoveCursorToEnd()
{
    MoveCursorToIndex(&ActiveCell.text, ActiveCell.text.capacity);
}

void A_LoadTimes()
{
    if (loadTimes()) {
        UpdateScores();
        printf("Loaded times from times/times.txt\n");
    }
}

void A_SaveTimes()
{
    saveTimes();
    printf("Saved times to times/times.txt\n");
}

void A_ExportTimes()
{
    ExportToBBCode();
    printf("Exported to BBCode\n");
    printf("Copied to clipboard\n");
}

void A_ClearTimes()
{
    ClearTimes();
    UpdateScores();
    printf("Sheet Cleared\n");
}

void A_Deselect_Or_Undo_Backout()
{
    SetText(&ActiveCell.text, "\0");
    GVARS.scope = SCOPE_SHEET;
}

void A_Overwrite_UpdateScore()
{
    if (Sheet.activeCellIndex % 3 == 0) {

    } else {
        CellOverwriteHandler();
        UpdateScores();
    }
    
    A_NavigateToNextCell();
    A_ScopeDecrease();
    if (Sheet.activeCellIndex == 0) {
        GVARS.scope = SCOPE_OVERVIEW;
    } else GVARS.scope = SCOPE_SHEET;
}

void A_NavigateToNextCell()
{
    EnterNavigationHandler();
}

void A_Copy()
{
    CopyText(ActiveCell.text.str);
}

void A_Copy_All()
{
    A_SelectAll();
    A_Copy();
    
}

void A_Cut()
{
    CopyText(ActiveCell.text.str);
    DeleteSelection(&ActiveCell.text);
}

void A_Cut_All()
{
    A_SelectAll();
    A_Copy();
    
    A_DeleteCellText();
}

void A_Paste()
{
    DeleteSelection(&ActiveCell.text);
    PlaceString(&ActiveCell.text, (char*)GetClipboardText());
}

void A_PasteIntoCell()
{
    A_DeleteCellText();
    PlaceString(&ActiveCell.text, (char*)GetClipboardText());
    GVARS.scope = SCOPE_CELL;
}

void A_DeleteCellText()
{
    SetText(&ActiveCell.text, "\0");
    CellOverwriteHandler();
    UpdateScores();
}

void A_DeleteCellTextAndEnterInto()
{
    SetText(&ActiveCell.text, "\0");
    CellOverwriteHandler();
    UpdateScores();
    GVARS.scope = SCOPE_CELL;
}

void A_DeleteSelection()
{
    DeleteSelection(&ActiveCell.text);
}

void A_NavigateLeft()
{
    if (
        (Sheet.cells[Sheet.activeCellIndex - 1].selectable == true) &&
        (Sheet.activeCellIndex % 3 >= 1)
    ) updateSheetIndex(Sheet.activeCellIndex - 1);
}

void A_NavigateRight()
{
    if (
        (Sheet.cells[Sheet.activeCellIndex + 1].selectable == true) &&
        (Sheet.activeCellIndex % 3 <= 1) 
    ) updateSheetIndex(Sheet.activeCellIndex + 1);
}

void A_NavigateUp()
{
    if (
        (Sheet.cells[Sheet.activeCellIndex - 3].selectable == true) &&
        (Sheet.activeCellIndex >= 3)
    ) updateSheetIndex(Sheet.activeCellIndex - 3);
}

void A_NavigateDown()
{
    if (
        (Sheet.cells[Sheet.activeCellIndex + 3].selectable == true) &&
        (Sheet.activeCellIndex <= CELL_COUNT - 6)
    ) updateSheetIndex(Sheet.activeCellIndex + 3);
}

void A_Delete()
{
    if (ActiveCell.text.anchor != ActiveCell.text.cursor) A_DeleteSelection();
    DeleteChar(&ActiveCell.text);
}

void A_SwapVetoColor()
{
    GVARS.vetoFlag = !GVARS.vetoFlag;
    for (size_t i = 4; i < LEVEL_COUNT * 2; i++) {
        if (!(i % 3 == 0)) {
            for (size_t n = 0; n < 3; n++) {
                if (CompareSpecialText(ActiveCell.text.str) == TEXT_VETO) {
                    SetVetoColor(&Sheet.cells[i]);
                }
            }
        }
    }
}

void A_ResetTextColor()
{
    if (Sheet.activeCellIndex % 3 == 0) {
        ActiveCell.color = COLOR_LEVEL;
    } else {
        ActiveCell.color = WHITE;
    }
}

void A_SwapGameText()
{
    GVARS.game = !GVARS.game;
    setGameText();
}

void A_ToggleExpansion()
{
    Window.expand = !Window.expand;
    if (Window.expand) {
        Window.Height += BASE_CELL_HEIGHT * 2 * Window.scaleDPI.y;
    } else {
        Window.Height -= BASE_CELL_HEIGHT * 2 * Window.scaleDPI.y;
    }
    SetWindowSize(Window.Width, Window.Height);
}

void A_ReloadGameText()
{
    setGameText();
    unselectCells();
}

// Action function pointer list
void (*Action_Function[ACTION_COUNT])() = {
    #define ACTION(a,b,c) b,
        ACTION_LIST
    #undef ACTION
};

Action ActionTable[3][KEY_COMBO_COUNT];

#endif