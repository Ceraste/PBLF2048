#include "head.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
    (void)hInstance;
    (void)hPrevInstance;
    (void)lpCmdLine;
    (void)nShowCmd;

    srand((unsigned int)time(NULL));

    initgraph(WINDOW_WIDTH, WINDOW_HEIGHT);
    setbkcolor(RGB(248, 244, 236));
    cleardevice();
    BeginBatchDraw();

    gameRecords = init_list();
    openBoardSizeDialog();

    while (appRunning)
    {
        processInput();

        if ((gameState == WIN || gameState == LOSE) && !recordSaved)
        {
            saveCurrentGameRecord();
            recordSaved = true;
        }

        renderFrame();
        FlushBatchDraw();
        delay(16);
    }

    closeApp();
    return 0;
}
