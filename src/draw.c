#ifndef DRAW_C
#define DRAW_C

#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

#include "raylib.h"

#include "globals.h"
#include "structs.h"
#include "functions.h"


void DrawSelectionBorders()
{
    if (Sheet.activeCellIndex == 0) return;
    Vector2 cellOrigin = indexToXY(Sheet.activeCellIndex);
    DrawRectangleLinesEx((Rectangle){cellOrigin.x, cellOrigin.y + 1, UI.cellWidth - 1, UI.cellHeight - 1}, 2.0, RAYWHITE);
}

void DrawCursor()
{
    if (Sheet.activeCellIndex == 0) return;
    Vector2 pos = {0};
    pos = GetCellPos(Sheet.activeCellIndex);

    char startToCursor[CELL_TEXT_LENGTH] = {0};
    strncpy(startToCursor, ActiveCell.text.str, ActiveCell.text.cursor);

    float span = MeasureTextEx(UI.font, ActiveCell.text.str, UI.fontSize, 1).x;
    float offset = MeasureTextEx(UI.font, startToCursor, UI.fontSize, 1).x;

    pos.x += (UI.cellWidth / 2) - (span / 2) + offset + 1;
    pos.y += 3;
    DrawLineEx(pos, (Vector2){pos.x, pos.y + UI.cellHeight - 5}, 1.0, LIGHTGRAY);
}

void DrawTextCentered(Vector2 pos, Cell cell)
{
    Vector2 size = MeasureTextEx(UI.font, cell.text.str, UI.fontSize, 1);

    pos.x = round(pos.x + (UI.cellWidth / 2) - (size.x / 2));
    pos.y = round(pos.y + (UI.cellHeight / 2) - (size.y / 2));

    DrawTextEx(UI.font, cell.text.str, pos, UI.fontSize, 1, cell.color);
}

void DrawTextLeftAligned(Vector2 pos, Cell cell)
{
    Vector2 size = MeasureTextEx(UI.font, cell.text.str, UI.fontSize, 1);

    pos.x = round(pos.x + UI.fontSize / 2);
    pos.y = round(pos.y + (UI.cellHeight / 2) - (size.y / 2));

    DrawTextEx(UI.font, cell.text.str, pos, UI.fontSize, 1, cell.color);
}

void DrawTextAligned(Cell cell, size_t cellIndex)
{
    switch (cell.alignment) {
        case ALIGN_LEFT:
            DrawTextLeftAligned(GetCellPos(cellIndex), cell);
            break;
        case ALIGN_CENTER:
            DrawTextCentered(GetCellPos(cellIndex), cell);
            break;
        case ALIGN_RIGHT:
            fprintf(stderr, "TODO: ALIGN_RIGHT");
            break;
        default:
            fprintf(stderr, "Value of cell.alignment is not valid!\n");
    }
}

void DrawTextHighlight()
{
    if (Sheet.activeCellIndex == 0) return;
    Vector2 pos = {0};
    pos = GetCellPos(Sheet.activeCellIndex);
    
    size_t lo = min(ActiveCell.text.cursor, ActiveCell.text.anchor);
    size_t hi = max(ActiveCell.text.cursor, ActiveCell.text.anchor);

    char selectionOffset[CELL_TEXT_LENGTH] = {0};
    strncpy(selectionOffset, ActiveCell.text.str, lo);

    char selectionSpan[CELL_TEXT_LENGTH] = {0};
    strncpy(selectionSpan, ActiveCell.text.str + lo, hi - lo);

    float span = MeasureTextEx(UI.font, ActiveCell.text.str, UI.fontSize, 1).x;
    float offset = MeasureTextEx(UI.font, selectionOffset, UI.fontSize, 1).x;
    float len = MeasureTextEx(UI.font, selectionSpan, UI.fontSize, 1).x;

    pos.x += (UI.cellWidth / 2) - (span / 2) + offset + 1;
    pos.y += 3;
    // DrawLineEx(pos, (Vector2){pos.x, pos.y + UI.cellHeight - 5}, 1.0, LIGHTGRAY);
    DrawRectangleRec((Rectangle){pos.x, pos.y, len + 3, UI.cellHeight - 2}, COLOR_HIGHLIGHT);
}

#endif