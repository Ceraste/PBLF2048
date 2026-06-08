#include "head.h"

void initState()
{
    score = 0;
    moveCount = 0;
    gameState = RUNNING;
}

static bool checkWin()
{
    if (!boardReady || board == NULL)
    {
        return false;
    }

    int target = 0;
    if (boardSize == 4)
    {
        target = 2048;
    }
    else if (boardSize == 5)
    {
        target = 4096;
    }
    else
    {
        return false;
    }

    for (int i = 0; i < boardSize; i++)
    {
        for (int j = 0; j < boardSize; j++)
        {
            if (board[i][j] >= target)
            {
                return true;
            }
        }
    }

    return false;
}

static bool checkLose()
{
    if (!boardReady || board == NULL)
    {
        return false;
    }

    if (countEmptyCells() > 0)
    {
        return false;
    }

    for (int i = 0; i < boardSize; i++)
    {
        for (int j = 0; j < boardSize - 1; j++)
        {
            if (board[i][j] == board[i][j + 1])
            {
                return false;
            }
        }
    }

    for (int j = 0; j < boardSize; j++)
    {
        for (int i = 0; i < boardSize - 1; i++)
        {
            if (board[i][j] == board[i + 1][j])
            {
                return false;
            }
        }
    }

    return true;
}

void updateState()
{
    if (!boardReady || board == NULL || gameState != RUNNING)
    {
        return;
    }

    if (score > highScore)
    {
        highScore = score;
    }

    if (checkWin())
    {
        gameState = WIN;
        recordSaved = false;
        return;
    }

    if (checkLose())
    {
        gameState = LOSE;
        recordSaved = false;
        return;
    }
}

void togglePause()
{
    if (gameState == RUNNING)
    {
        gameState = PAUSED;
    }
    else if (gameState == PAUSED)
    {
        gameState = RUNNING;
    }
}
