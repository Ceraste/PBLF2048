#include "head.h"

enum Gamestate gameState = RUNNING;

int** board = NULL;
int boardSize = 0;
int score = 0;
int highScore = 0;
int moveCount = 0;
int gameId = 1;
GameList* gameRecords = NULL;
bool recordSaved = false;
bool appRunning = true;
bool showBoardSizeDialog = true;
bool showHistoryDialog = false;
bool boardReady = false;

RECT boardRect = { 0, 0, 0, 0 };
UiButton controlButtons[CONTROL_BUTTON_COUNT];
UiButton directionButtons[DIRECTION_BUTTON_COUNT];
UiButton sizeButtons[3];
UiButton historyCloseButton;
UiButton gameOverButtons[3];

static void freeBoardMemory()
{
    if (board == NULL)
    {
        return;
    }

    for (int i = 0; i < boardSize; i++)
    {
        free(board[i]);
        board[i] = NULL;
    }

    free(board);
    board = NULL;
}

void clearGraphicScreen()
{
    cleardevice();
}

void delay(int ms)
{
    Sleep(ms);
}

void requestQuit()
{
    appRunning = false;
}

void closeApp()
{
    save_to_file(gameRecords);
    delete_list(&gameRecords);
    freeBoardMemory();
    EndBatchDraw();
    closegraph();
}
