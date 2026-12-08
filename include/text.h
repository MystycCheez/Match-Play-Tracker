#ifndef TEXT_H
#define TEXT_H

#include "structs.h"

void SetText(TextStruct* Text, char* str);
bool PlaceChar(TextStruct* Text, char c);
bool PlaceString(TextStruct* Text, char* str);

bool MoveCursor(TextStruct* Text, bool moveDir);
bool MoveCursorToIndex(TextStruct* Text, bool moveDir);

bool SelectChar(TextStruct* Text, bool moveDir);
bool SelectAll(TextStruct* Text);
bool SelectToIndex(TextStruct* Text, size_t index);
void Deselect(TextStruct* Text);

bool DeleteSelection(TextStruct* Text);
bool DeleteChar(TextStruct* Text);

void CopyText(char* text);
size_t countChars(char *text, char c, size_t len);

#endif