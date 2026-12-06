#ifndef FUNCTIONS_C
#define FUNCTIONS_C

#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <math.h>

#include "defines.h"
#include "globals.h"
#include "handler.h"
#include "functions.h"
#include "text.h"

// #include "linked_list.h"
// #define malloc(X) debug_malloc(X, __FILE__, __LINE__, __FUNCTION__)
// #define free(X) debug_free(X)

void ClearTimes()
{
    for (size_t i = 1; i < CELL_COUNT - 3; i++) {
        if ((i % 3 == 2) || (i % 3 == 1)) {
            SetText(&Sheet.cells[i].text, "\0");

            CellOverwriteHandler();
        }
    }
    SetText(&Sheet.cells[1].text, Sheet.players.p1);
    SetText(&Sheet.cells[2].text, Sheet.players.p2);
}

// Returns TEXT_VETO or TEXT_DNF if found
// Returns TEXT_NA if special text not found
Text_Type CompareSpecialText(char *text)
{
    Text_Type returnVal = TEXT_NA;
    for (size_t i = 0; i < GVARS.specials.count; i++) {
        if (strcmp(text, GVARS.specials.text[i]) == 0) {
            if (i < 4)
                returnVal = TEXT_VETO;
            if (i > 3)
                returnVal = TEXT_DNF;
        }
        else if (strcmp(text, GVARS.specials.text[i]) == 0)
            return returnVal;
    }
    return returnVal;
}

// Gets the index of the opposite cell (same row) of the current cell index
size_t getOppositeCellIndex()
{
    if (Sheet.activeCellIndex % 3 == 1) {
        return Sheet.activeCellIndex + 1;
    } else return Sheet.activeCellIndex - 1;
}

// Gets the opposite cell (same row) of the current cell
Cell getOppositeCell()
{
    return Sheet.cells[getOppositeCellIndex()];
}

// Returns top left corner of cell
Vector2 GetCellPos(size_t index)
{
    Vector2 pos;
    pos.x = UI.cellWidth * (index % 3);
    pos.y = (UI.cellHeight * (size_t)(index / 3)) + UI.topBarHeight; 
    return pos;
}

// Expects format: "xx:ss"
size_t timeToSecs(char *time)
{
    size_t timeLen = strlen(time);
    assert(timeLen < 6 && "use filterCellText");
    if (timeLen < 3) {
        return atoi(time);
    }
    else {
        char *a = strCreate(timeLen - 2);
        char *b = strCreate(3);
        strncpy(a, time, timeLen - 2);
        strncpy(b, time + timeLen - 2, 2);
        size_t minutes = atoi(a);
        size_t seconds = atoi(b);
        free(a);
        free(b);
        return seconds + (minutes * 60);
    }
}

// Formats to mm:ss or 0:ss / Expects total number of seconds
char *secsToTime(size_t totalSecs)
{
    if (totalSecs == 0) return "\0";
    char *time = strCreate(CELL_TEXT_LENGTH);
    size_t minutes = totalSecs / 60 < 100 ? totalSecs / 60 : 59;
    size_t secs = totalSecs % 60;
    sprintf(time, "%zu:%02zu", minutes, secs);
    return time;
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

void setCellTextColor(char* text)
{
    ActiveCell.color = HexToColor(text);
}

// TODO: Revist this function to deal with this silly dummy text
// Filters string to be converted into time / Outputs "mm:ss" or "m:ss"
char *filterCellText(char* text)
{
    // Do these need to be static?
    static const char* dummy = "\0";
    static const char* text_veto = "Veto";
    static const char* text_dnf = "DNF";

    char *filtered = strCreate(CELL_TEXT_LENGTH);

    tryagain:
    (void)0;

    int special = CompareSpecialText(text);
    if (special == TEXT_VETO) {
        SetVetoColor(&ActiveCell);
        sprintf(filtered, "%s", text_veto);
        return filtered;
    }
    if (special == TEXT_DNF) {
        sprintf(filtered, "%s", text_dnf);
        return filtered;
    }

    size_t textLen = strlen(text);

    if (strpbrk(text, ":1234567890") == NULL) {
        sprintf(filtered, "%s", dummy);
        return filtered;
    }

    size_t cCount = countChars(text, ':', textLen);
    if (cCount > 2) {
        sprintf(filtered, "%s", dummy);
        return filtered;
    }
    switch (cCount) {
    case 0:
        switch (textLen) {
        case 1: // x
            sprintf(filtered, "0:0%s", text);
            break;
        case 2: // xx
            sprintf(filtered, "0:%s", text);
            break;
        case 3: // xxx
            sprintf(filtered, "%c:%s", text[0], text + 1);
            break;
        case 4: // xxxx
            if (text[0] != '0') {
                sprintf(filtered, "%c%c:%s", text[0], text[1], text + 2);
            }
            else
                sprintf(filtered, "%c:%s", text[1], text + 2);
            break;
        default:
            sprintf(filtered, "%s", dummy);
        return filtered;
        }
        return secsToTime(timeToSecs(filtered));
    case 1:
        if (text[textLen - 3] != ':') {
            sprintf(filtered, "%s", dummy);
            return filtered;
        }
        switch (textLen) {
        case 3: // :xx
            sprintf(filtered, "0%s", text);
            break;
        case 4: // x:xx
            sprintf(filtered, "%s", text);
            break;
        case 5: // xx:xx
            sprintf(filtered, "%s", text);
            break;
        default:
            sprintf(filtered, "%s", dummy);
        return filtered;
        }
        return secsToTime(timeToSecs(filtered));
    case 2: // TODO: two colons (xx:xx:xx)
        if (text[textLen - 6] != ':')
            sprintf(filtered, "%s", dummy);
        return filtered;
        if (!(textLen <= 8 && textLen >= 6))
            sprintf(filtered, "%s", dummy);
        return filtered;
        sprintf(filtered, "%s", text + textLen - 5);
        text = filtered;
        goto tryagain;
    default:
        sprintf(filtered, "%s", dummy);
        return filtered;
    }
}

// Compares two cells in a row and returns a pair of ints representing who won or lost
// Also checks for special cases
Int2 CompareTimes(size_t row)
{
    size_t cellL = crToIndex((Vector2){1, (float)row});
    size_t cellR = crToIndex((Vector2){2, (float)row});

    Text_Type specialL = CompareSpecialText(Sheet.cells[cellL].text.str);
    Text_Type specialR = CompareSpecialText(Sheet.cells[cellR].text.str);

    size_t timeL = -1;
    size_t timeR = -1;
    if (specialL == -1) timeL = timeToSecs(Sheet.cells[cellL].text.str);
    if (specialR == -1) timeR = timeToSecs(Sheet.cells[cellR].text.str);

    if (Sheet.cells[cellL].text.str[0] == 0 || Sheet.cells[cellR].text.str[0] == 0 || specialL == TEXT_VETO || specialR == TEXT_VETO) {
        Sheet.cells[cellL].highlight = TRANSPARENT;
        Sheet.cells[cellR].highlight = TRANSPARENT;
        return (Int2){-1, -1}; // Indicates Veto
    }
    if ((timeL == timeR) || (specialL == TEXT_DNF && specialR == TEXT_DNF)) {
        Sheet.cells[cellL].highlight = TRANSPARENT;
        Sheet.cells[cellR].highlight = TRANSPARENT;
        return (Int2){0, 0}; // Indicates Tie
    }
    if ((timeL < timeR) || (specialR == TEXT_DNF)) { // Why doesn't this work????
        Sheet.cells[cellL].highlight = COLOR_WIN;
        Sheet.cells[cellR].highlight = COLOR_LOSE;
        return (Int2){1, 0};
    }
    if ((timeL > timeR) || (specialL == TEXT_DNF)) {
        Sheet.cells[cellL].highlight = COLOR_LOSE;
        Sheet.cells[cellR].highlight = COLOR_WIN;
        return (Int2){0, 1};
    }
    // TODO: player gets WR as time and is highlighted GOLD (unlikely, but would like this feature) - UNTIEDS too
    fprintf(stderr, "Shouldn't have reached here!\n");
    fprintf(stderr, "%s:%d\n", __FILE__, __LINE__);
    exit(-1);
}

// Compares times in each row and calculates the scores, overwriting the text
void UpdateScores()
{
    size_t tieCounter = 0;
    bool win_set = false;
    SetText(&Sheet.cells[CELL_COUNT - 2].text, "0");
    SetText(&Sheet.cells[CELL_COUNT - 1].text, "0");
    Int2 *wins = malloc(sizeof(Int2) * LEVEL_COUNT);
    for (size_t i = 0; i < LEVEL_COUNT; i++) {
        wins[i] = CompareTimes(i + 1);
        if (wins[i].a == 0 && wins[i].b == 0) {
            tieCounter++;
        }
        char* scoreAtieBreak = i_toStr(wins[i].a + atoi(Sheet.cells[CELL_COUNT - 2].text.str) + tieCounter);
        char* scoreBtieBreak = i_toStr(wins[i].b + atoi(Sheet.cells[CELL_COUNT - 1].text.str) + tieCounter);
        char* scoreA = i_toStr(wins[i].a + atoi(Sheet.cells[CELL_COUNT - 2].text.str));
        char* scoreB = i_toStr(wins[i].b + atoi(Sheet.cells[CELL_COUNT - 1].text.str));
        if (wins[i].a > 0 && tieCounter > 0) {
            SetText(&Sheet.cells[CELL_COUNT - 2].text, scoreAtieBreak);
            tieCounter = 0;
        } else if (wins[i].b > 0 && tieCounter > 0) {
            SetText(&Sheet.cells[CELL_COUNT - 1].text, scoreBtieBreak);
            tieCounter = 0;
        } else if (wins[i].a > 0 || wins[i].b > 0) {
            SetText(&Sheet.cells[CELL_COUNT - 2].text, scoreA);
            SetText(&Sheet.cells[CELL_COUNT - 1].text, scoreB);
        }
        if (!win_set) {
            if ((atoi(Sheet.cells[CELL_COUNT - 1].text.str) >= 9) || (atoi(Sheet.cells[CELL_COUNT - 2].text.str) >= 9)) {
                free(Sheet.level_win);
                Sheet.level_win = Sheet.cells[crToIndex((Vector2){0, i + 1})].text.str;
                win_set = true;
            }
        }
        free(scoreA);
        free(scoreB);
        free(scoreAtieBreak);
        free(scoreBtieBreak);
    }
    free(wins);
}

// XY being the top left corner of the cell index
Vector2 indexToXY(size_t index)
{
    Vector2 xy = {0};
    xy.x = (index % COLUMNS) * UI.cellWidth;
    xy.y = (size_t)(index / COLUMNS) * UI.cellHeight + UI.topBarHeight;
    return xy;
}

// CR being column/row
Vector2 indexToCR(size_t index)
{
    Vector2 cr = {0};
    cr.x = index % COLUMNS;
    cr.y = (size_t)(index / COLUMNS);
    return cr;
}

// XY being anywhere within a cell
size_t xyToIndex(Vector2 xy)
{
    size_t index = 0;
    xy.y = xy.y - UI.topBarHeight;
    Vector2 rounded = {xy.x - fmodf(xy.x, UI.cellWidth), xy.y - fmodf(xy.y, UI.cellHeight)};
    rounded.x = rounded.x / UI.cellWidth;
    rounded.y = rounded.y / UI.cellHeight;
    index = rounded.x + (rounded.y * COLUMNS);
    return index;
}

size_t xToCursorIndex(float inputX)
{
    float charX = GetCellPos(Sheet.activeCellIndex).x;
    float span = MeasureTextEx(UI.font, ActiveCell.text.str, UI.fontSize, 1).x;
    charX += (UI.cellWidth / 2) - (span / 2);
    
    size_t index = 0;
    char* tmp = strCreate(2);
    memset(tmp, 0, 2);
    for (size_t i = 0; ActiveCell.text.str[i] != '\0'; i++) {
        if (inputX >= charX) {
            index = i;
        }
        sprintf(tmp, "%c", ActiveCell.text.str[i]);
        charX += MeasureTextEx(UI.font, tmp, UI.fontSize, 1).x;
    }
    
    free(tmp);
    return index;
}

// CR being column/row
size_t crToIndex(Vector2 cr)
{
    return (size_t)(cr.x + (cr.y * COLUMNS));
}

char* ColorToHexText(Color color)
{
    char* colorText = strCreate(8);
    snprintf(colorText + 0, 2, "#");
    snprintf(colorText + 1, 3, "%02x", color.r);
    snprintf(colorText + 3, 3, "%02x", color.g);
    snprintf(colorText + 5, 3, "%02x", color.b);
    return colorText;
}

Color HexToColor(char* text)
{
    char* r = strCreate(2);
    char* g = strCreate(2);
    char* b = strCreate(2);
    strncpy(r, text + 1, 2);
    strncpy(g, text + 3, 2);
    strncpy(b, text + 5, 2);
    int R = strtol(r, NULL, 16);
    int G = strtol(g, NULL, 16);
    int B = strtol(b, NULL, 16);
    Color color = {R, G, B, 0xFF};
    free(r);
    free(g);
    free(b);
    return color;
}

void chrswap(char* ptr1, char* ptr2)
{
    char tmp = *ptr2;
    *ptr2 = *ptr1;
    *ptr1 = tmp;
}

char* i_toStr(int num)
{
    // TODO: make more portable or just use itoa in place of this
    char* str = strCreate(CELL_TEXT_LENGTH);
    sprintf(str, "%d", num);
    return str;
}

void updateSheetIndex(size_t newIndex)
{
    Sheet.activeCellIndex = newIndex;
    // ActiveCell = &ActiveCell;
}

void unselectCells()
{
    GVARS.scope = SCOPE_OVERVIEW;
    updateSheetIndex(0);
}

void CleanUp()
{
    printf("---------------------------------\n");
    printf("Clean Up\n");
    printf("---------------------------------\n");
    UnloadFont(UI.font);
    UnloadTexture(TitleBar.texture);
    UnloadTexture(Window.IconTexture);
    UnloadTexture(UI.buttons[BTN_EXIT].texture);
    UnloadTexture(UI.buttons[BTN_MINIMIZE].texture);
    for (size_t i = 0; i < 2; i++) {
        UnloadTexture(UI.buttons[i].texture);
    }
    TraceLog(LOG_INFO, "free(UI.buttons);");
    free(UI.buttons);
    TraceLog(LOG_INFO, "free(Sheet.level_win);");
    free(Sheet.level_win);
    TraceLog(LOG_INFO, "free(Sheet.cells);");
    free(Sheet.cells);
    TraceLog(LOG_INFO, "Loop: free(GVARS.specials.text[i]);");
    for (size_t i = 0; i < GVARS.specials.count; i++) {
        free(GVARS.specials.text[i]);
    }
    TraceLog(LOG_INFO, "free(GVARS.specials.text);");
    free(GVARS.specials.text);
}

void SetVetoColor(Cell* cell)
{
    cell->color = GVARS.vetoFlag ? COLOR_LEVEL : WHITE;
}

char* strCreate(size_t len)
{
    char* str = malloc(len);
    memset(str, 0, len);
    return str;
}

#endif