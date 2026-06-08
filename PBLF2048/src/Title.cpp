#include "head.h"

static void drawCenteredText(const RECT* rect, const TCHAR* text, int fontSize, COLORREF color, const TCHAR* fontName)
{
    settextstyle(fontSize, 0, fontName);
    settextcolor(color);
    setbkmode(TRANSPARENT);
    outtextxy(
        rect->left + ((rect->right - rect->left) - textwidth(text)) / 2,
        rect->top + ((rect->bottom - rect->top) - textheight(text)) / 2,
        text
    );
}

static void drawCenteredTextBox(int left, int top, int right, int bottom, const TCHAR* text, int fontSize, COLORREF color, const TCHAR* fontName)
{
    RECT rect = { left, top, right, bottom };
    drawCenteredText(&rect, text, fontSize, color, fontName);
}

static void drawPanel(const RECT* rect, COLORREF fillColor, COLORREF borderColor)
{
    setlinecolor(borderColor);
    setfillcolor(fillColor);
    solidrectangle(rect->left, rect->top, rect->right, rect->bottom);
    rectangle(rect->left, rect->top, rect->right, rect->bottom);
}

static void drawButton(const UiButton* button, COLORREF fillColor, COLORREF borderColor, COLORREF textColor)
{
    drawPanel(&button->rect, fillColor, borderColor);
    drawCenteredText(&button->rect, button->label, 18, textColor, _T("Segoe UI Semibold"));
}

static COLORREF getTileColor(int value)
{
    switch (value)
    {
    case 0: return RGB(205, 193, 180);
    case 2: return RGB(238, 228, 218);
    case 4: return RGB(237, 224, 200);
    case 8: return RGB(242, 177, 121);
    case 16: return RGB(245, 149, 99);
    case 32: return RGB(246, 124, 95);
    case 64: return RGB(246, 94, 59);
    case 128: return RGB(237, 207, 114);
    case 256: return RGB(237, 204, 97);
    case 512: return RGB(237, 200, 80);
    case 1024: return RGB(237, 197, 63);
    case 2048: return RGB(237, 194, 46);
    default: return RGB(60, 58, 50);
    }
}

static COLORREF getTileTextColor(int value)
{
    if (value <= 4)
    {
        return RGB(119, 110, 101);
    }
    return RGB(249, 246, 242);
}

static void drawBackground()
{
    for (int y = 0; y < WINDOW_HEIGHT; y++)
    {
        const int red = 248 - (y / 20);
        const int green = 244 - (y / 45);
        const int blue = 236 - (y / 70);
        setlinecolor(RGB(red, green, blue));
        line(0, y, WINDOW_WIDTH, y);
    }
}

static void drawStatCard(const RECT* rect, const TCHAR* title, int value, COLORREF fillColor)
{
    TCHAR numberText[32];
    RECT titleRect = *rect;
    RECT valueRect = *rect;

    drawPanel(rect, fillColor, RGB(120, 96, 72));

    titleRect.top += 8;
    titleRect.bottom = titleRect.top + 18;
    valueRect.top += 26;

    drawCenteredText(&titleRect, title, 14, RGB(255, 248, 240), _T("Segoe UI"));
    _stprintf_s(numberText, 32, _T("%d"), value);
    drawCenteredText(&valueRect, numberText, 24, RGB(255, 255, 255), _T("Segoe UI Black"));
}

static void drawTitleArea()
{
    RECT titleRect = { 36, 24, 230, 86 };
    RECT subtitleRect = { 34, 88, 270, 116 };
    RECT stateRect = { 36, 118, 236, 156 };
    RECT scoreRect = { 290, 28, 406, 106 };
    RECT bestRect = { 422, 28, 538, 106 };
    RECT moveRect = { 554, 28, 670, 106 };
    const TCHAR* stateText = _T("READY");
    COLORREF stateColor = RGB(85, 110, 76);

    drawCenteredText(&titleRect, _T("2048"), 46, RGB(119, 110, 101), _T("Segoe UI Black"));
    drawCenteredText(&subtitleRect, _T("Keyboard or mouse, your choice."), 15, RGB(134, 124, 116), _T("Segoe UI"));

    drawStatCard(&scoreRect, _T("SCORE"), score, RGB(187, 173, 160));
    drawStatCard(&bestRect, _T("BEST"), highScore, RGB(173, 153, 133));
    drawStatCard(&moveRect, _T("MOVES"), moveCount, RGB(162, 137, 116));

    if (showBoardSizeDialog)
    {
        stateText = _T("PICK SIZE");
        stateColor = RGB(166, 123, 91);
    }
    else if (showHistoryDialog)
    {
        stateText = _T("RECORDS");
        stateColor = RGB(113, 126, 148);
    }
    else if (gameState == WIN)
    {
        stateText = _T("YOU WIN");
        stateColor = RGB(132, 156, 69);
    }
    else if (gameState == LOSE)
    {
        stateText = _T("GAME OVER");
        stateColor = RGB(160, 92, 78);
    }
    else if (gameState == PAUSED)
    {
        stateText = _T("PAUSED");
        stateColor = RGB(74, 108, 140);
    }

    drawPanel(&stateRect, stateColor, RGB(98, 82, 67));
    drawCenteredText(&stateRect, stateText, 18, RGB(255, 255, 255), _T("Segoe UI Black"));
}

static void drawBoardTiles()
{
    int size = boardReady ? boardSize : DEFAULT_SIZE;
    int boardPixels = boardRect.right - boardRect.left;
    int gap = size == 5 ? 10 : 14;
    int tileSize = (boardPixels - (size + 1) * gap) / size;

    drawPanel(&boardRect, RGB(187, 173, 160), RGB(160, 144, 132));

    for (int row = 0; row < size; row++)
    {
        for (int col = 0; col < size; col++)
        {
            RECT tileRect;
            TCHAR valueText[32];
            int value = 0;
            int digits = 1;
            int fontSize = 34;

            if (boardReady && board != NULL && row < boardSize && col < boardSize)
            {
                value = board[row][col];
            }

            tileRect.left = boardRect.left + gap + col * (tileSize + gap);
            tileRect.top = boardRect.top + gap + row * (tileSize + gap);
            tileRect.right = tileRect.left + tileSize;
            tileRect.bottom = tileRect.top + tileSize;

            drawPanel(&tileRect, getTileColor(value), RGB(176, 160, 146));

            if (value == 0)
            {
                continue;
            }

            _stprintf_s(valueText, 32, _T("%d"), value);
            digits = (int)_tcslen(valueText);
            if (digits >= 5)
            {
                fontSize = 20;
            }
            else if (digits == 4)
            {
                fontSize = 24;
            }
            else if (digits == 3)
            {
                fontSize = 28;
            }

            drawCenteredText(&tileRect, valueText, fontSize, getTileTextColor(value), _T("Segoe UI Black"));
        }
    }
}

static void drawControlRow()
{
    drawButton(&controlButtons[CONTROL_NEW], RGB(242, 177, 121), RGB(196, 128, 79), RGB(255, 255, 255));
    drawButton(&controlButtons[CONTROL_PAUSE], RGB(110, 148, 191), RGB(70, 103, 142), RGB(255, 255, 255));
    drawButton(&controlButtons[CONTROL_SIZE], RGB(224, 211, 190), RGB(175, 154, 133), RGB(96, 84, 72));
    drawButton(&controlButtons[CONTROL_HISTORY], RGB(196, 205, 216), RGB(133, 145, 163), RGB(70, 83, 100));
    drawButton(&controlButtons[CONTROL_EXIT], RGB(198, 112, 99), RGB(146, 71, 61), RGB(255, 255, 255));
}

static void drawDirectionPad()
{
    RECT hintRect = { 180, boardRect.bottom + 12, 580, boardRect.bottom + 36 };

    drawCenteredText(&hintRect, _T("Move with W A S D, arrow keys, or the buttons below."), 15, RGB(133, 122, 112), _T("Segoe UI"));
    drawButton(&directionButtons[DIRECTION_UP], RGB(234, 229, 220), RGB(177, 168, 157), RGB(90, 82, 72));
    drawButton(&directionButtons[DIRECTION_LEFT], RGB(234, 229, 220), RGB(177, 168, 157), RGB(90, 82, 72));
    drawButton(&directionButtons[DIRECTION_DOWN], RGB(234, 229, 220), RGB(177, 168, 157), RGB(90, 82, 72));
    drawButton(&directionButtons[DIRECTION_RIGHT], RGB(234, 229, 220), RGB(177, 168, 157), RGB(90, 82, 72));
}

static void drawPauseBanner()
{
    RECT banner = { 228, 430, 532, 496 };
    drawPanel(&banner, RGB(93, 128, 160), RGB(58, 88, 118));
    drawCenteredText(&banner, _T("Game paused. Press Pause again to resume."), 18, RGB(255, 255, 255), _T("Segoe UI Semibold"));
}

static void drawHistoryOverlay()
{
    RECT modal = { 120, 170, 640, 760 };
    GameInfo recentRecords[10];
    int totalCount = 0;
    int storedCount = 0;

    drawPanel(&modal, RGB(251, 248, 240), RGB(124, 110, 98));
    drawCenteredTextBox(180, 190, 580, 230, _T("Game Records"), 30, RGB(108, 92, 80), _T("Segoe UI Black"));
    drawCenteredTextBox(170, 235, 590, 264, _T("Recent runs are shown below."), 16, RGB(142, 130, 120), _T("Segoe UI"));

    for (GameList* node = gameRecords; node != NULL; node = node->next)
    {
        recentRecords[totalCount % 10] = node->data;
        totalCount++;
    }

    storedCount = totalCount < 10 ? totalCount : 10;

    drawCenteredTextBox(160, 292, 260, 320, _T("ID"), 18, RGB(110, 96, 84), _T("Segoe UI Semibold"));
    drawCenteredTextBox(290, 292, 450, 320, _T("SCORE"), 18, RGB(110, 96, 84), _T("Segoe UI Semibold"));
    drawCenteredTextBox(470, 292, 600, 320, _T("MOVES"), 18, RGB(110, 96, 84), _T("Segoe UI Semibold"));
    line(160, 328, 600, 328);

    if (storedCount == 0)
    {
        drawCenteredTextBox(180, 400, 580, 440, _T("No records yet."), 22, RGB(150, 136, 124), _T("Segoe UI Semibold"));
    }
    else
    {
        for (int i = 0; i < storedCount; i++)
        {
            TCHAR idText[32];
            TCHAR scoreText[32];
            TCHAR moveText[32];
            RECT rowRect = { 150, 348 + i * 42, 610, 382 + i * 42 };
            int index = (totalCount - 1 - i + 10) % 10;

            drawPanel(&rowRect, i % 2 == 0 ? RGB(244, 239, 231) : RGB(236, 229, 219), RGB(210, 201, 192));

            _stprintf_s(idText, 32, _T("%d"), recentRecords[index].id);
            _stprintf_s(scoreText, 32, _T("%d"), recentRecords[index].score);
            _stprintf_s(moveText, 32, _T("%d"), recentRecords[index].step);

            drawCenteredTextBox(160, rowRect.top, 260, rowRect.bottom, idText, 18, RGB(88, 78, 70), _T("Segoe UI"));
            drawCenteredTextBox(290, rowRect.top, 450, rowRect.bottom, scoreText, 18, RGB(88, 78, 70), _T("Segoe UI"));
            drawCenteredTextBox(470, rowRect.top, 600, rowRect.bottom, moveText, 18, RGB(88, 78, 70), _T("Segoe UI"));
        }
    }

    drawButton(&historyCloseButton, RGB(206, 162, 112), RGB(146, 107, 63), RGB(255, 255, 255));
}

static void drawBoardSizeOverlay()
{
    RECT modal = { 130, 240, 630, 600 };

    drawPanel(&modal, RGB(252, 248, 239), RGB(126, 111, 99));
    drawCenteredTextBox(180, 280, 580, 330, _T("Choose your board"), 34, RGB(112, 97, 85), _T("Segoe UI Black"));
    drawCenteredTextBox(170, 340, 590, 370, _T("4 x 4 is faster. 5 x 5 is deeper and harder."), 17, RGB(144, 132, 123), _T("Segoe UI"));
    drawButton(&sizeButtons[0], RGB(239, 197, 124), RGB(186, 139, 61), RGB(255, 255, 255));
    drawButton(&sizeButtons[1], RGB(225, 167, 91), RGB(178, 121, 51), RGB(255, 255, 255));
    drawButton(&sizeButtons[2], RGB(201, 186, 171), RGB(147, 129, 111), RGB(86, 73, 62));
}

static void drawGameOverOverlay()
{
    RECT modal = { 150, 300, 610, 620 };
    const TCHAR* headline = gameState == WIN ? _T("You reached the target.") : _T("No moves left.");
    const TCHAR* subline = gameState == WIN ? _T("Save the run and start another one.") : _T("Your score has been recorded.");
    COLORREF bannerColor = gameState == WIN ? RGB(128, 154, 76) : RGB(161, 92, 77);
    RECT bannerRect = { 195, 336, 565, 398 };

    drawPanel(&modal, RGB(251, 247, 239), RGB(126, 110, 96));
    drawPanel(&bannerRect, bannerColor, RGB(96, 80, 68));
    drawCenteredText(&bannerRect, headline, 24, RGB(255, 255, 255), _T("Segoe UI Black"));
    drawCenteredTextBox(185, 418, 575, 450, subline, 17, RGB(134, 121, 111), _T("Segoe UI"));
    drawButton(&gameOverButtons[0], RGB(239, 177, 108), RGB(183, 123, 62), RGB(255, 255, 255));
    drawButton(&gameOverButtons[1], RGB(171, 188, 209), RGB(118, 138, 162), RGB(57, 72, 90));
    drawButton(&gameOverButtons[2], RGB(204, 115, 101), RGB(143, 74, 64), RGB(255, 255, 255));
}

void renderFrame()
{
    clearGraphicScreen();
    updateUiLayout();
    drawBackground();
    drawTitleArea();
    drawControlRow();
    drawBoardTiles();
    drawDirectionPad();

    drawCenteredTextBox(150, 885, 610, 910, _T("R restart, P pause, H history, K board size, Q exit."), 16, RGB(140, 129, 118), _T("Segoe UI"));

    if (gameState == PAUSED && !showBoardSizeDialog && !showHistoryDialog)
    {
        drawPauseBanner();
    }

    if (showHistoryDialog)
    {
        drawHistoryOverlay();
    }
    else if (showBoardSizeDialog)
    {
        drawBoardSizeOverlay();
    }
    else if (boardReady && (gameState == WIN || gameState == LOSE))
    {
        drawGameOverOverlay();
    }
}
