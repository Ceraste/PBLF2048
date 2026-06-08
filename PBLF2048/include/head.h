#ifndef PBLF2048_HEAD_H
#define PBLF2048_HEAD_H

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <stdbool.h>
#include <string.h>
#include <tchar.h>
#include <easyx.h>
#include <graphics.h>

#define DEFAULT_SIZE 4
#define MAX_SIZE 5
#define MIN_SIZE 4
#define EMPTY 0

#define WINDOW_WIDTH 760
#define WINDOW_HEIGHT 920
#define STORAGE_RELATIVE_PATH "build/data/gameinfo.txt"

typedef struct
{
    int id;
    int score;
    int step;
} GameInfo;

typedef struct GameList
{
    GameInfo data;
    struct GameList* next;
} GameList;

typedef struct
{
    RECT rect;
    const TCHAR* label;
} UiButton;

enum Gamestate
{
    RUNNING,
    WIN,
    LOSE,
    PAUSED
};

enum ControlButtonId
{
    CONTROL_NEW,
    CONTROL_PAUSE,
    CONTROL_SIZE,
    CONTROL_HISTORY,
    CONTROL_EXIT,
    CONTROL_BUTTON_COUNT
};

enum DirectionButtonId
{
    DIRECTION_UP,
    DIRECTION_LEFT,
    DIRECTION_DOWN,
    DIRECTION_RIGHT,
    DIRECTION_BUTTON_COUNT
};

extern enum Gamestate gameState;
extern int** board;
extern int boardSize;
extern int score;
extern int highScore;
extern int moveCount;
extern int gameId;
extern GameList* gameRecords;
extern bool recordSaved;
extern bool appRunning;
extern bool showBoardSizeDialog;
extern bool showHistoryDialog;
extern bool boardReady;

extern RECT boardRect;
extern UiButton controlButtons[CONTROL_BUTTON_COUNT];
extern UiButton directionButtons[DIRECTION_BUTTON_COUNT];
extern UiButton sizeButtons[3];
extern UiButton historyCloseButton;
extern UiButton gameOverButtons[3];

void clearGraphicScreen();
void delay(int ms);
void requestQuit();
void closeApp();

int countEmptyCells();
void initBoard(int size);
bool generateNewNumber();
void initGame(int size);

void initState();
void updateState();
void togglePause();

bool moveLeft();
bool moveRight();
bool moveUp();
bool moveDown();

void updateUiLayout();
void openBoardSizeDialog();
void toggleHistoryDialog();
void startGameWithSize(int size);
void restartGame();
void processInput();
void renderFrame();

GameList* init_list();
bool save_to_file(GameList* list);
void output_list(GameList* list);
bool add_to_list(GameList** list, GameInfo gameinfo);
void delete_list(GameList** list);
void delete_list_and_file(GameList** list);
GameInfo transformer(int id, int score, int step);
void saveCurrentGameRecord();
const char* getStoragePath();

#endif
