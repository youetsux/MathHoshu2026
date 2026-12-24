#include <DxLib.h>
#include "VectorLab.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    ChangeWindowMode(TRUE);
    SetGraphMode(1024, 768, 32);
    SetMainWindowText(L"Vector Lab - Hoshu 2026");
    if (DxLib_Init() == -1) return -1;
    SetDrawScreen(DX_SCREEN_BACK);

    VectorLab lab;
    while (ProcessMessage() == 0 && CheckHitKey(KEY_INPUT_ESCAPE) == 0)
    {
        ClearDrawScreen();
        lab.Update();
        lab.Draw();
        ScreenFlip();
        WaitTimer(16);
    }
    DxLib_End();
    return 0;
}
