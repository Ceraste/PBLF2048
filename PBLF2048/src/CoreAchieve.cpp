# include "head.h"

// 全局游戏数据
extern int** board;
extern int boardSize;
extern int score;
extern int highScore;
extern int moveCount;
extern int gameId; // 游戏记录ID，自增
extern GameList* gameRecords;
extern bool recordSaved; // 记录当前游戏是否已保存

// ========================== 移动与合并算法 ==========================

static bool processRowLeft(int row[])
{
    bool moved = false;
    int temp[MAX_SIZE] = { 0 }, idx = 0;
    for (int i = 0; i < boardSize; i++)
    {
        if (row[i] != EMPTY)
        {
            temp[idx++] = row[i];
        }
    }
    int mergedIdx = 0;
    for (int i = 0; i < idx; i++)
    {
        if (i < idx - 1 && temp[i] == temp[i + 1])
        {
            temp[mergedIdx] = temp[i] * 2;
            score += temp[mergedIdx];
            mergedIdx++;
            i++;
            moved = true;
        }
        else
        {
            if (temp[i] != 0 && i != mergedIdx)
            {
                moved = true;
            }
            temp[mergedIdx] = temp[i];
            mergedIdx++;
        }
    }
    bool hasChange = false;
    for (int i = 0; i < boardSize; i++)
    {
        if (i < mergedIdx)
        {
            if (row[i] != temp[i])
            {
                hasChange = true;
            }
            row[i] = temp[i];
        }
        else
        {
            if (row[i] != EMPTY)
            {
                hasChange = true;
            }
            row[i] = EMPTY;
        }
    }
    return moved || hasChange;
}

bool moveLeft()
{
    bool moved = false;
    for (int i = 0; i < boardSize; i++)
    {
        if (processRowLeft(board[i]))
        {
            moved = true;
        }
    }
    return moved;
}

bool moveRight()
{
    bool moved = false;
    for (int i = 0; i < boardSize; i++)
    {
        for (int j = 0; j < boardSize / 2; j++)
        {
            int t = board[i][j];
            board[i][j] = board[i][boardSize - 1 - j];
            board[i][boardSize - 1 - j] = t;
        }
    }
    moved = moveLeft();
    for (int i = 0; i < boardSize; i++)
    {
        for (int j = 0; j < boardSize / 2; j++)
        {
            int t = board[i][j];
            board[i][j] = board[i][boardSize - 1 - j];
            board[i][boardSize - 1 - j] = t;
        }
    }
    return moved;
}

bool moveUp()
{
    bool moved = false;
    int row[MAX_SIZE];
    for (int j = 0; j < boardSize; j++)
    {
        for (int i = 0; i < boardSize; i++)
        {
            row[i] = board[i][j];
        }
        if (processRowLeft(row))
        {
            moved = true;
        }
        for (int i = 0; i < boardSize; i++)
        {
            board[i][j] = row[i];
        }
    }
    return moved;
}

bool moveDown()
{
    bool moved = false;
    int row[MAX_SIZE];
    for (int j = 0; j < boardSize; j++)
    {
        for (int i = 0; i < boardSize; i++)
        {
            row[i] = board[boardSize - 1 - i][j];
        }
        if (processRowLeft(row))
        {
            moved = true;
        }
        for (int i = 0; i < boardSize; i++)
        {
            board[boardSize - 1 - i][j] = row[i];
        }
    }
    return moved;
}
