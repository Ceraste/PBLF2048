#include "head.h"

static void setButton(UiButton* button, int left, int top, int width, int height, const TCHAR* label)
{
    button->rect.left = left;
    button->rect.top = top;
    button->rect.right = left + width;
    button->rect.bottom = top + height;
    button->label = label;
}

static bool pointInRect(int x, int y, const RECT* rect)
{
    return x >= rect->left && x <= rect->right && y >= rect->top && y <= rect->bottom;
}

static bool performMoveAction(bool (*moveAction)())
{
    if (!boardReady || gameState != RUNNING)
    {
        return false;
    }

    if (!moveAction())
    {
        return false;
    }

    moveCount++;
    generateNewNumber();
    updateState();
    return true;
}

static void handleMouseClick(int x, int y)
{
    updateUiLayout();

    if (showBoardSizeDialog)
    {
        if (pointInRect(x, y, &sizeButtons[0].rect))
        {
            startGameWithSize(4);
        }
        else if (pointInRect(x, y, &sizeButtons[1].rect))
        {
            startGameWithSize(5);
        }
        else if (pointInRect(x, y, &sizeButtons[2].rect))
        {
            if (boardReady)
            {
                showBoardSizeDialog = false;
            }
            else
            {
                requestQuit();
            }
        }
        return;
    }

    if (showHistoryDialog)
    {
        if (pointInRect(x, y, &historyCloseButton.rect))
        {
            showHistoryDialog = false;
        }
        return;
    }

    if (gameState == WIN || gameState == LOSE)
    {
        if (pointInRect(x, y, &gameOverButtons[0].rect))
        {
            restartGame();
        }
        else if (pointInRect(x, y, &gameOverButtons[1].rect))
        {
            toggleHistoryDialog();
        }
        else if (pointInRect(x, y, &gameOverButtons[2].rect))
        {
            requestQuit();
        }
        return;
    }

    for (int i = 0; i < CONTROL_BUTTON_COUNT; i++)
    {
        if (!pointInRect(x, y, &controlButtons[i].rect))
        {
            continue;
        }

        switch (i)
        {
        case CONTROL_NEW:
            restartGame();
            return;
        case CONTROL_PAUSE:
            togglePause();
            return;
        case CONTROL_SIZE:
            openBoardSizeDialog();
            return;
        case CONTROL_HISTORY:
            toggleHistoryDialog();
            return;
        case CONTROL_EXIT:
            requestQuit();
            return;
        default:
            return;
        }
    }

    if (pointInRect(x, y, &directionButtons[DIRECTION_UP].rect))
    {
        performMoveAction(moveUp);
    }
    else if (pointInRect(x, y, &directionButtons[DIRECTION_LEFT].rect))
    {
        performMoveAction(moveLeft);
    }
    else if (pointInRect(x, y, &directionButtons[DIRECTION_DOWN].rect))
    {
        performMoveAction(moveDown);
    }
    else if (pointInRect(x, y, &directionButtons[DIRECTION_RIGHT].rect))
    {
        performMoveAction(moveRight);
    }
}

static void handleVirtualKey(USHORT vkcode)
{
    if (showBoardSizeDialog)
    {
        if (vkcode == '4' || vkcode == VK_NUMPAD4)
        {
            startGameWithSize(4);
            return;
        }

        if (vkcode == '5' || vkcode == VK_NUMPAD5)
        {
            startGameWithSize(5);
            return;
        }

        if (vkcode == 'K' || vkcode == VK_ESCAPE)
        {
            if (boardReady)
            {
                showBoardSizeDialog = false;
            }
            else
            {
                requestQuit();
            }
        }
        return;
    }

    if (showHistoryDialog)
    {
        if (vkcode == 'H' || vkcode == VK_ESCAPE || vkcode == VK_RETURN)
        {
            showHistoryDialog = false;
        }
        return;
    }

    if (gameState == WIN || gameState == LOSE)
    {
        if (vkcode == 'R' || vkcode == VK_RETURN)
        {
            restartGame();
        }
        else if (vkcode == 'H')
        {
            toggleHistoryDialog();
        }
        else if (vkcode == 'Q' || vkcode == VK_ESCAPE)
        {
            requestQuit();
        }
        return;
    }

    switch (vkcode)
    {
    case 'W':
    case VK_UP:
        performMoveAction(moveUp);
        return;
    case 'A':
    case VK_LEFT:
        performMoveAction(moveLeft);
        return;
    case 'S':
    case VK_DOWN:
        performMoveAction(moveDown);
        return;
    case 'D':
    case VK_RIGHT:
        performMoveAction(moveRight);
        return;
    case 'R':
        restartGame();
        return;
    case 'P':
        togglePause();
        return;
    case 'H':
        toggleHistoryDialog();
        return;
    case 'K':
        openBoardSizeDialog();
        return;
    case 'Q':
    case VK_ESCAPE:
        requestQuit();
        return;
    default:
        return;
    }
}

void updateUiLayout()
{
    const int boardPixels = boardSize == 5 ? 520 : 500;
    const int boardLeft = (WINDOW_WIDTH - boardPixels) / 2;
    const int boardTop = 235;
    const int controlTop = 170;
    const int controlWidth = 128;
    const int controlHeight = 42;
    const int controlGap = 10;
    const int controlTotalWidth = CONTROL_BUTTON_COUNT * controlWidth + (CONTROL_BUTTON_COUNT - 1) * controlGap;
    const int controlLeft = (WINDOW_WIDTH - controlTotalWidth) / 2;
    const int padTop = boardTop + boardPixels + 28;
    const int padCenterX = WINDOW_WIDTH / 2;
    const int padWidth = 92;
    const int padHeight = 46;
    const int padGap = 12;
    const int padRowLeft = padCenterX - (padWidth * 3 + padGap * 2) / 2;

    boardRect.left = boardLeft;
    boardRect.top = boardTop;
    boardRect.right = boardLeft + boardPixels;
    boardRect.bottom = boardTop + boardPixels;

    setButton(&controlButtons[CONTROL_NEW], controlLeft, controlTop, controlWidth, controlHeight, _T("New Game"));
    setButton(&controlButtons[CONTROL_PAUSE], controlLeft + (controlWidth + controlGap), controlTop, controlWidth, controlHeight, gameState == PAUSED ? _T("Resume") : _T("Pause"));
    setButton(&controlButtons[CONTROL_SIZE], controlLeft + 2 * (controlWidth + controlGap), controlTop, controlWidth, controlHeight, _T("Board Size"));
    setButton(&controlButtons[CONTROL_HISTORY], controlLeft + 3 * (controlWidth + controlGap), controlTop, controlWidth, controlHeight, _T("History"));
    setButton(&controlButtons[CONTROL_EXIT], controlLeft + 4 * (controlWidth + controlGap), controlTop, controlWidth, controlHeight, _T("Exit"));

    setButton(&directionButtons[DIRECTION_UP], padCenterX - (padWidth / 2), padTop, padWidth, padHeight, _T("UP"));
    setButton(&directionButtons[DIRECTION_LEFT], padRowLeft, padTop + padHeight + padGap, padWidth, padHeight, _T("LEFT"));
    setButton(&directionButtons[DIRECTION_DOWN], padRowLeft + padWidth + padGap, padTop + padHeight + padGap, padWidth, padHeight, _T("DOWN"));
    setButton(&directionButtons[DIRECTION_RIGHT], padRowLeft + 2 * (padWidth + padGap), padTop + padHeight + padGap, padWidth, padHeight, _T("RIGHT"));

    setButton(&sizeButtons[0], 200, 420, 160, 56, _T("4 x 4"));
    setButton(&sizeButtons[1], 400, 420, 160, 56, _T("5 x 5"));
    setButton(&sizeButtons[2], 280, 500, 200, 48, boardReady ? _T("Keep Current Board") : _T("Exit Game"));

    setButton(&historyCloseButton, 280, 690, 200, 48, _T("Close"));

    setButton(&gameOverButtons[0], 205, 470, 150, 48, _T("Try Again"));
    setButton(&gameOverButtons[1], 385, 470, 150, 48, _T("Records"));
    setButton(&gameOverButtons[2], 295, 535, 150, 48, _T("Exit"));
}

void openBoardSizeDialog()
{
    showHistoryDialog = false;
    showBoardSizeDialog = true;
}

void toggleHistoryDialog()
{
    showBoardSizeDialog = false;
    showHistoryDialog = !showHistoryDialog;
}

void startGameWithSize(int size)
{
    if (size < MIN_SIZE || size > MAX_SIZE)
    {
        return;
    }

    initGame(size);
    if (!boardReady)
    {
        return;
    }

    initState();
    recordSaved = false;
    showBoardSizeDialog = false;
    showHistoryDialog = false;
    updateUiLayout();
}

void restartGame()
{
    const int size = boardSize >= MIN_SIZE ? boardSize : DEFAULT_SIZE;
    startGameWithSize(size);
}

void processInput()
{
    ExMessage message;

    while (peekmessage(&message, EX_MOUSE | EX_KEY))
    {
        if (message.message == WM_KEYDOWN)
        {
            handleVirtualKey(message.vkcode);
        }
        else if (message.message == WM_LBUTTONDOWN)
        {
            handleMouseClick(message.x, message.y);
        }
    }
}
