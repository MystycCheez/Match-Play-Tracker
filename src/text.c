#ifndef TEXT_C
#define TEXT_C

#include <string.h>
#include <stdio.h>

#include "raylib.h"

#include "structs.h"

void SetText(TextStruct* Text, char* str)
{
    memset(Text->str, '\0', CELL_TEXT_LENGTH);
    strcpy(Text->str, str);
    Text->cursor = 0;
    Text->anchor = 0;
}

// Returns true if movement occured
bool ShiftTextRight(TextStruct* Text)
{
    size_t offset = 0;
    if (Text->str[Text->capacity - 1] != '\0') return false;
    if ((Text->capacity - offset) > Text->cursor) {
        while ((Text->capacity - offset) > Text->cursor) {
            Text->str[Text->capacity - offset] = Text->str[Text->capacity - offset - 1];
            offset++;
        }
        return true;
    } else return false;
}

// Returns true if movement occured
bool ShiftTextLeft(TextStruct* Text)
{
    size_t offset = 0;
    if (Text->cursor > 0) {
        while ((Text->cursor + offset) <= Text->capacity) {
            Text->str[Text->cursor + offset - 1] = Text->str[Text->cursor + offset];
            offset++;
        }
        Text->str[Text->cursor + offset] = '\0';
        return true;
    } else return false;
}

// Returns true if there was room to append
bool PlaceChar(TextStruct* Text, char c)
{
    if ((Text->cursor) < Text->capacity) {
        if (Text->str[Text->cursor] != '\0') {
            if (!ShiftTextRight(Text)) return false;
        }
        Text->str[Text->cursor++] = c;
        Text->anchor++;
        return true;
    } else return false;
}

// Returns true if there was room to append
bool PlaceString(TextStruct* Text, char* str)
{
    size_t index = 0;

    // another example of where while else would be a great language feature
    if (index < Text->capacity) {
        while (index < Text->capacity && str[index] != '\0') {
            Text->str[Text->cursor++] = str[index++];
        }
        return true;
    } else return false;
}

// Returns true if movement occured
bool MoveCursor(TextStruct* Text, bool moveDir)
{
    if (Text->anchor != Text->cursor) {
        if (moveDir == DIR_RIGHT) {         // Put the cursor on the right of the selection
            if (Text->anchor < Text->cursor) Text->anchor = Text->cursor; else Text->cursor = Text->anchor;
        } else if (moveDir == DIR_LEFT) {   // Put the cursor on the left of the selection
            if (Text->anchor > Text->cursor) Text->anchor = Text->cursor; else Text->cursor = Text->anchor;
        }
        // Unsure if this should return true or false
        // False for now because it doesn't advance the cursor to a "new" place
        // It is just somewhere within the boundary of the selection
        return false;
    } else if ((moveDir == DIR_RIGHT) && (Text->str[Text->cursor] != '\0')) {
        Text->cursor++;
        Text->anchor++;
        return true;
    } else if ((moveDir == DIR_LEFT) && (Text->cursor > 0)) {
        Text->cursor--;
        Text->anchor--;
        return true;
    } else return false;
}

// Returns true if movement occured
bool MoveCursorToIndex(TextStruct* Text, bool moveDir)
{
    // another example of where while else would be a great language feature
    if (MoveCursor(Text, moveDir)) {
        while (MoveCursor(Text, moveDir)) ; 
        return true;
    } else return false;
}

// Returns true if movement occured
bool SelectChar(TextStruct* Text, bool moveDir)
{
    if (moveDir == DIR_LEFT) {
        if (Text->anchor == 0) return false;
        Text->anchor--;
        return true;
    } else {
        if (Text->anchor == Text->capacity) return false;
        Text->anchor++;
        return true;
    }
}

// Returns true if movement occured
bool SelectAll(TextStruct* Text)
{
    Text->cursor = 0;
    Text->anchor = 0;

    // another example of where while else would be a great language feature
    if (Text->cursor != Text->capacity) {
        while (Text->cursor < Text->capacity) {
            Text->cursor++;
        }
        return true;
    } else return false;
}

// Returns true if movement occured
bool SelectToIndex(TextStruct* Text, size_t index)
{
    if (Text->capacity != index) {
        Text->cursor = index;
        if (Text->cursor > Text->capacity) Text->cursor = Text->capacity;
        return true;
    } else return false;
}

void Deselect(TextStruct* Text)
{
    Text->cursor = Text->anchor;
}

// Returns true if movement occured
bool DeleteChar(TextStruct* Text) 
{
    if (!ShiftTextLeft(Text)) return false;
    Text->cursor--;
    Text->anchor--;
    return true;
}

// Returns true if movement occured
bool DeleteSelection(TextStruct* Text)
{
    if (Text->anchor == Text->cursor) return false;
    while (Text->anchor != Text->cursor) {
        if (Text->anchor > Text->cursor) {
            ShiftTextLeft(Text);
            Text->anchor--;
        } else {
            ShiftTextLeft(Text);
            Text->cursor--;
        }
    }
    return true;
}

void CopyText(char* text)
{
    SetClipboardText(text);
}

// Count how many times char c appears in text limited by len
size_t countChars(char *text, char c, size_t len)
{
    size_t count = 0;
    char *p;
    p = memchr(text, c, len);
    while (p != NULL) {
        p = memchr(p + 1, c, len);
        count++;
    }
    return count;
}

#endif