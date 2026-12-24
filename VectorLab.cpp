#include "VectorLab.h"
#include "Input.h"
#include <DxLib.h>
#include <cmath>

namespace
{
    const float PI = 3.14159265358979323846f;
    const float TURN_STEP = PI / 180.0f;
    const float HALF_FOV = PI / 6.0f;
    const float MOVE_STEP = 2.0f;
    const float EPS = 0.0001f;

    // The drawing code is independent of the student's Vec2 TODO functions.
    void Panel(int l, int t, int r, int b, const wchar_t* title)
    {
        unsigned int bg = GetColor(30, 40, 55);
        unsigned int edge = GetColor(68, 83, 102);
        unsigned int white = GetColor(240, 245, 250);
        DrawBox(l, t, r, b, bg, TRUE);
        DrawBox(l, t, r, b, edge, FALSE);
        DrawString(l + 12, t + 8, title, white);
        DrawLine(l + 12, t + 33, r - 12, t + 33, edge, 1);
    }

    void Arrow(float x, float y, float tx, float ty, unsigned int color, int width = 2)
    {
        DrawLine((int)x, (int)y, (int)tx, (int)ty, color, width);
        float dx = tx - x;
        float dy = ty - y;
        float d = std::sqrt(dx * dx + dy * dy);
        if (d <= EPS) return;
        dx /= d;
        dy /= d;
        float bx = tx - dx * 9.0f;
        float by = ty - dy * 9.0f;
        DrawLine((int)tx, (int)ty, (int)(bx - dy * 5.0f), (int)(by + dx * 5.0f), color, width);
        DrawLine((int)tx, (int)ty, (int)(bx + dy * 5.0f), (int)(by - dx * 5.0f), color, width);
    }

    void VectorArrow(float x, float y, const Vec2& v, float s, unsigned int color)
    {
        Arrow(x, y, x + v.x * s, y + v.y * s, color);
    }

    void Axis(float x, float y, float half)
    {
        unsigned int c = GetColor(70, 84, 103);
        DrawLine((int)(x - half), (int)y, (int)(x + half), (int)y, c, 1);
        DrawLine((int)x, (int)(y - half), (int)x, (int)(y + half), c, 1);
    }
}

VectorLab::VectorLab()
    : origin_(736.0f, 486.0f), target_(788.0f, 396.0f),
      angle_(-PI / 2.0f), displayLength_(90.0f), autoTurn_(false)
{
}

void VectorLab::Update()
{
    Input::KeyStateUpdate();

    if (CheckHitKey(KEY_INPUT_LEFT)) angle_ -= TURN_STEP;
    if (CheckHitKey(KEY_INPUT_RIGHT)) angle_ += TURN_STEP;
    if (CheckHitKey(KEY_INPUT_UP)) displayLength_ += 1.0f;
    if (CheckHitKey(KEY_INPUT_DOWN)) displayLength_ -= 1.0f;
    if (displayLength_ < 20.0f) displayLength_ = 20.0f;
    if (displayLength_ > 120.0f) displayLength_ = 120.0f;

    if (CheckHitKey(KEY_INPUT_A)) target_.x -= MOVE_STEP;
    if (CheckHitKey(KEY_INPUT_D)) target_.x += MOVE_STEP;
    if (CheckHitKey(KEY_INPUT_W)) target_.y -= MOVE_STEP;
    if (CheckHitKey(KEY_INPUT_S)) target_.y += MOVE_STEP;

    if (target_.x < 505.0f) target_.x = 505.0f;
    if (target_.x > 931.0f) target_.x = 931.0f;
    if (target_.y < 383.0f) target_.y = 383.0f;
    if (target_.y > 555.0f) target_.y = 555.0f;

    if (Input::IsKeyDown(KEY_INPUT_SPACE)) autoTurn_ = !autoTurn_;
    if (Input::IsKeyDown(KEY_INPUT_R))
    {
        angle_ = -PI / 2.0f;
        displayLength_ = 90.0f;
        target_ = Vec2(788.0f, 396.0f);
        autoTurn_ = false;
    }

    if (autoTurn_)
    {
        // WORK 4 uses the functions implemented during earlier worksheets.
        Vec2 toTarget = (target_ - origin_).Normalized();
        Vec2 forward = Vec2::FromAngle(angle_);
        if (toTarget.Length() > 0.0f)
        {
            float dp = forward.Dot(toTarget);
            float cp = forward.Cross(toTarget);
            if (dp < std::cos(TURN_STEP))
            {
                if (cp > EPS) angle_ += TURN_STEP;
                else if (cp < -EPS) angle_ -= TURN_STEP;
                else if (dp < 0.0f) angle_ += TURN_STEP;
            }
        }
    }
}

void VectorLab::Draw()
{
    unsigned int white = GetColor(242, 247, 251);
    unsigned int muted = GetColor(178, 192, 210);
    unsigned int cyan = GetColor(67, 211, 255);
    unsigned int green = GetColor(103, 229, 156);
    unsigned int yellow = GetColor(255, 212, 74);
    unsigned int orange = GetColor(255, 151, 92);
    unsigned int edge = GetColor(70, 84, 103);

    DrawBox(0, 0, 960, 640, GetColor(18, 25, 37), TRUE);
    DrawString(18, 13, L"Vec2 補習課題 2026", white);
    DrawString(18, 36, L"青:基準   緑:比較   黄:計算結果", muted);
    DrawString(530, 13, L"←→ 角度   ↑↓ 長さ   WASD 目標", muted);
    DrawString(530, 36, L"SPACE 自動旋回   R 初期化   ESC 終了", muted);

    Panel(12, 66, 472, 311, L"WORK 1  四則演算");
    Panel(484, 66, 948, 311, L"WORK 2  長さ・正規化・角度");
    Panel(12, 323, 472, 608, L"WORK 3  内積・外積・なす角");
    Panel(484, 323, 948, 608, L"WORK 4  視野判定");

    // WORK 1: independent checks for TODO 01,02,03,04.
    Vec2 a(3.0f, -2.0f);
    Vec2 b(2.0f, 1.0f);
    const float ys[4] = {123.0f, 180.0f, 237.0f, 294.0f};
    for (int i = 0; i < 4; ++i)
    {
        float y = ys[i];
        Vec2 result;
        if (i == 0)
        {
            result = a + b;
            DrawString(26, (int)y - 12, L"01 +", white);
        }
        else if (i == 1)
        {
            result = a - b;
            DrawString(26, (int)y - 12, L"02 -", white);
        }
        else if (i == 2)
        {
            result = a * 2.0f;
            DrawString(26, (int)y - 12, L"03 *", white);
        }
        else
        {
            result = a / 2.0f;
            DrawString(26, (int)y - 12, L"04 /", white);
        }
        Axis(171.0f, y, 37.0f);
        VectorArrow(171.0f, y, a, 15.0f, cyan);
        if (i < 2) VectorArrow(171.0f, y, b, 15.0f, green);
        VectorArrow(171.0f, y, result, 15.0f, yellow);
        DrawFormatString(299, (int)y - 12, yellow, L"(%.1f,%.1f)", result.x, result.y);
    }

    // WORK 2: no prerequisite needed for graphics.
    Vec2 v(3.0f, 4.0f);
    float length = v.Length();
    Vec2 normalized = v.Normalized();
    float directionAngle = v.Angle();
    Vec2 fromAngle = Vec2::FromAngle(angle_);

    DrawString(499, 106, L"05  Length(3,4)", white);
    DrawFormatString(761, 106, yellow, L"%.3f", length);

    DrawString(499, 142, L"06  Normalized(3,4)", white);
    Axis(625.0f, 218.0f, 40.0f);
    VectorArrow(625.0f, 218.0f, v, 9.0f, cyan);
    Axis(760.0f, 218.0f, 40.0f);
    VectorArrow(760.0f, 218.0f, normalized, 45.0f, yellow);
    DrawFormatString(809, 211, yellow, L"%.2f", normalized.x);
    DrawFormatString(809, 231, yellow, L"%.2f", normalized.y);

    DrawFormatString(499, 266, white, L"09  Angle = %.1f deg", directionAngle * 180.0f / PI);
    DrawString(770, 267, L"12", white);
    Axis(866.0f, 276.0f, 28.0f);
    VectorArrow(866.0f, 276.0f, fromAngle, 27.0f, yellow);

    // WORK 3: reference vectors are independent of the TODOs.
    Vec2 dotA(2.0f, 0.0f);
    Vec2 dotB(1.5f * std::cos(angle_), 1.5f * std::sin(angle_));
    DrawString(27, 363, L"←→で緑のベクトルを回転", muted);
    Axis(225.0f, 456.0f, 110.0f);
    VectorArrow(225.0f, 456.0f, dotA, 70.0f, cyan);
    VectorArrow(225.0f, 456.0f, dotB, 70.0f, green);
    DrawFormatString(25, 553, yellow, L"07 Dot = %.3f", dotA.Dot(dotB));
    DrawFormatString(238, 553, yellow, L"08 Cross = %.3f", dotA.Cross(dotB));
    DrawFormatString(25, 581, yellow, L"10 AngleBetween = %.1f deg",
                     dotA.AngleBetween(dotB) * 180.0f / PI);

    // WORK 4: integrates the completed Vec2 functions.
    Vec2 forward = Vec2::FromAngle(angle_);
    Vec2 toTarget = (target_ - origin_).Normalized();
    DrawString(498, 365, L"WASD:目標移動  SPACE:自動旋回", muted);
    Axis(origin_.x, origin_.y, 100.0f);
    VectorArrow(origin_.x, origin_.y, forward, displayLength_, yellow);
    Arrow(origin_.x, origin_.y, target_.x, target_.y, cyan, 2);

    // The FOV boundary lines use plain trigonometry, not student Vec2 functions.
    float la = angle_ - HALF_FOV;
    float ra = angle_ + HALF_FOV;
    DrawLine((int)origin_.x, (int)origin_.y,
             (int)(origin_.x + std::cos(la) * 110.0f),
             (int)(origin_.y + std::sin(la) * 110.0f), edge, 1);
    DrawLine((int)origin_.x, (int)origin_.y,
             (int)(origin_.x + std::cos(ra) * 110.0f),
             (int)(origin_.y + std::sin(ra) * 110.0f), edge, 1);

    bool visible = forward.IsWithinAngle(toTarget, HALF_FOV);
    if (visible)
    {
        DrawCircle((int)target_.x, (int)target_.y, 8, green, TRUE);
        DrawString(500, 565, L"11 視野内: YES", green);
    }
    else
    {
        DrawCircle((int)target_.x, (int)target_.y, 8, orange, TRUE);
        DrawString(500, 565, L"11 視野内: NO", orange);
    }
    if (autoTurn_) DrawString(771, 565, L"自動: ON", green);
    else DrawString(771, 565, L"自動: OFF", muted);

    DrawString(17, 619, L"TODOを実装 → ビルド → 該当の黄色い矢印・数値を確認 （画面切替なし）", muted);
}
