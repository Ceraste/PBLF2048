#include "head.h"

int countEmptyCells()
{
    if (board == NULL)
    {
        return 0;
    }

    int cnt = 0;
    for (int i = 0; i < boardSize; i++)
    {
        for (int j = 0; j < boardSize; j++)
        {
            if (board[i][j] == EMPTY)
            {
                cnt++;
            }
        }
    }
    return cnt;
}

void initBoard(int size)
{
    boardReady = false;

    if (board != NULL)
    {
        for (int i = 0; i < boardSize; i++)
        {
            free(board[i]);
            board[i] = NULL;
        }
        free(board);
        board = NULL;
    }

    boardSize = size;

    board = (int**)malloc(size * sizeof(int*));
    if (board == NULL)
    {
        MessageBox(NULL, _T("Failed to allocate board memory."), _T("PBLF 2048"), MB_OK | MB_ICONERROR);
        return;
    }

    for (int i = 0; i < size; i++)
    {
        board[i] = (int*)malloc(size * sizeof(int));
        if (board[i] == NULL)
        {
            for (int j = 0; j < i; j++)
            {
                free(board[j]);
                board[j] = NULL;
            }
            free(board);
            board = NULL;
            MessageBox(NULL, _T("Failed to allocate row memory."), _T("PBLF 2048"), MB_OK | MB_ICONERROR);
            return;
        }
    }

    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            board[i][j] = EMPTY;
        }
    }
}

bool generateNewNumber()
{
    if (board == NULL)
    {
        return false;
    }

    int ran = rand() % 10 < 2 ? 4 : 2;
    int emptyCount = countEmptyCells();

    if (emptyCount == 0)
    {
        return false;
    }

    int row = 0;
    int col = 0;
    int emptyIndex = 0;
    int targetIndex = rand() % emptyCount;

    while (row < boardSize)
    {
        if (board[row][col] == EMPTY)
        {
            if (emptyIndex == targetIndex)
            {
                board[row][col] = ran;
                return true;
            }
            emptyIndex++;
        }

        col++;
        if (col >= boardSize)
        {
            col = 0;
            row++;
        }
    }

    return false;
}

void initGame(int size)
{
    initBoard(size);
    if (board == NULL)
    {
        boardReady = false;
        return;
    }

    generateNewNumber();
    generateNewNumber();
    score = 0;
    moveCount = 0;
    boardReady = true;
}
