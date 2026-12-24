#include <DxLib.h>
#include "VectorLab.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    // Keep the window small enough to move on a laptop display.
    // Draw at the original logical resolution and shrink the result.
    const int WINDOW_WIDTH = 960;
    const int WINDOW_HEIGHT = 675;
    const int DRAW_WIDTH = 1280;
    const int DRAW_HEIGHT = 900;

    ChangeWindowMode(TRUE);
    SetGraphMode(WINDOW_WIDTH, WINDOW_HEIGHT, 32);
    SetMainWindowText(L"Vec2 補習課題 2026");
    if (DxLib_Init() == -1) return -1;

    int workScreen = MakeScreen(DRAW_WIDTH, DRAW_HEIGHT, TRUE);
    if (workScreen == -1)
    {
        DxLib_End();
        return -1;
    }

    SetFontSize(18);
    SetDrawScreen(DX_SCREEN_BACK);

    VectorLab lab;
    while (ProcessMessage() == 0 && CheckHitKey(KEY_INPUT_ESCAPE) == 0)
    {
        lab.Update();

        // Off-screen render at 1280x900.
        SetDrawScreen(workScreen);
        ClearDrawScreen();
        lab.Draw();

        // Show the complete view inside the 960x675 window.
        SetDrawScreen(DX_SCREEN_BACK);
        ClearDrawScreen();
        DrawExtendGraph(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, workScreen, FALSE);
        ScreenFlip();
        WaitTimer(16);
    }

    DeleteGraph(workScreen);
    DxLib_End();
    return 0;
}
