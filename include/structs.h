#ifndef STRUCTS_H
#define STRUCTS_H

#include <stddef.h>

#include "raylib.h"

#include "enums.h"
#include "defines.h"

// 4 components: x1, y1, x2, y2
typedef struct Line {
    float x1;
    float y1;
    float x2;
    float y2;
} Line;

// For needing pairs of Ints instead of a Vector2
// 2 components: a/b
typedef struct Int2 {
    int a;
    int b;
} Int2;

// EXIT
// MINIMIZE
// TITLEBAR
// SHEET
typedef struct CollisionMap {
    bool exit;
    bool minimize;
    bool titleBar;
    bool sheet;
} CollisionMap;

typedef struct MouseState {
    enum Collider current;
    enum Collider startDrag;
    bool down;
    bool pressed;
    bool released;
    Vector2 pos;
    Vector2 startDragPos;
    Vector2 absolutePos;
    Vector2 absoluteStartDragPos;
    CollisionMap Collision;
} MouseState;

typedef struct KeyboardState {
    int pressed;
    bool shift;
    bool ctrl;
    bool alt;
} KeyboardState;

typedef struct TextStruct {
    char str[CELL_TEXT_LENGTH];
    size_t capacity;
    size_t cursor;
    size_t anchor;
} TextStruct;

// 5 components: gapStr, color, highlight, alignment, selectable
typedef struct Cell {
    TextStruct text;
    Alignment alignment : 2;
    Color color;
    Color highlight;
    bool selectable;
} Cell;

// 4 components: p1, p2, s1, s2
typedef struct Players {
    char* p1;
    char* p2;
    size_t s1;
    size_t s2;
} Players;

// List of veto/dnf variations and how many
typedef struct Specials {
    char** text;
    size_t count;
} Specials;

typedef struct Button {
    Vector2 pos;
    Vector2 size;
    Texture2D texture;
    Button_State state : 2;
} Button;

typedef struct Globals {
    Specials specials;
    Scope_Level scope;
    bool game;
    bool vetoFlag;
    bool shouldExit;
} Globals;

typedef struct Sheet_Struct {
    Cell* cells;
    size_t activeCellIndex;
    char* level_win;
    Players players;
} Sheet_Struct;

typedef struct UI_Elements {
    Line borders[COLUMNS + ROWS];
    Button *buttons;
    float cellWidth;
    float cellHeight;
    float fontSize;
    int topBarHeight;
    Font font;
    Vector2 TextPos;
} UI_Elements;

typedef struct Window_Elements {
    Vector2 scaleDPI;
    Vector2 pos;
    Vector2 startDragPos;
    float Width;
    float Height;
    Image Icon;
    Texture IconTexture;
    bool expand;
} Window_Elements;

typedef struct TitleBar_Elements {
    Texture texture;
    NPatchInfo NPatch;
    Rectangle Rec;
    Image Image;
} TitleBar_Elements;

typedef struct Cursor_Elements {
    MouseCursor type;
    int timer;
} Cursor_Elements;

#endif