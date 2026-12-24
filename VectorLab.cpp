#include "VectorLab.h"
#include "Input.h"
#include <DxLib.h>
#include <cmath>

namespace
{
    const float PI = 3.14159265358979323846f;
    const float TURN_STEP = PI / 180.0f;
    const float HALF_FOV = PI / 6.0f;
    const float EPS = 0.0001f;
    const float MOVE_STEP = 3.0f;

    // Drawing helpers intentionally avoid every Vec2 TODO.
    // A worksheet can be checked without implementing later functions.
    void Panel(int left, int top, int right, int bottom, const wchar_t* title)
    {
        unsigned int bg = GetColor(29, 38, 53);
        unsigned int border = GetColor(69, 84, 106);
        unsigned int white = GetColor(244, 247, 253);
        DrawBox(left, top, right, bottom, bg, TRUE);
        DrawBox(left, top, right, bottom, border, FALSE);
        DrawString(left + 16, top + 12, title, white);
        DrawLine(left + 12, top + 43, right - 12, top + 43, border, 1);
    }

    void Arrow(float x1, float y1, float x2, float y2, unsigned int color, int width = 3)
    {
        DrawLine((int)x1, (int)y1, (int)x2, (int)y2, color, width);
        float dx = x2 - x1;
        float dy = y2 - y1;
        float length = std::sqrt(dx * dx + dy * dy);
        if (length < EPS) return;
        dx /= length;
        dy /= length;
        float bx = x2 - dx * 11.0f;
        float by = y2 - dy * 11.0f;
        DrawLine((int)x2, (int)y2, (int)(bx - dy * 6.0f), (int)(by + dx * 6.0f), color, width);
        DrawLine((int)x2, (int)y2, (int)(bx + dy * 6.0f), (int)(by - dx * 6.0f), color, width);
    }

    void VectorArrow(float x, float y, const Vec2& v, float scale, unsigned int color)
    {
        Arrow(x, y, x + v.x * scale, y + v.y * scale, color);
    }

    void SmallAxes(float x, float y, float size)
    {
        unsigned int axis = GetColor(74, 88, 109);
        DrawLine((int)(x - size), (int)y, (int)(x + size), (int)y, axis, 1);
        DrawLine((int)x, (int)(y - size), (int)x, (int)(y + size), axis, 1);
    }
}

VectorLab::VectorLab()
    : origin_(930.0f, 688.0f),
      target_(1000.0f, 558.0f),
      angle_(-PI / 2.0f),
      displayLength_(120.0f),
      autoTurn_(false)
{
}

void VectorLab::Update()
{
    Input::KeyStateUpdate();

    // The same keys control the examples in a single screen.
    if (CheckHitKey(KEY_INPUT_LEFT)) angle_ -= TURN_STEP;
    if (CheckHitKey(KEY_INPUT_RIGHT)) angle_ += TURN_STEP;
    if (CheckHitKey(KEY_INPUT_UP)) displayLength_ += 1.0f;
    if (CheckHitKey(KEY_INPUT_DOWN)) displayLength_ -= 1.0f;
    if (displayLength_ < 30.0f) displayLength_ = 30.0f;
    if (displayLength_ > 170.0f) displayLength_ = 170.0f;

    if (CheckHitKey(KEY_INPUT_A)) target_.x -= MOVE_STEP;
    if (CheckHitKey(KEY_INPUT_D)) target_.x += MOVE_STEP;
    if (CheckHitKey(KEY_INPUT_W)) target_.y -= MOVE_STEP;
    if (CheckHitKey(KEY_INPUT_S)) target_.y += MOVE_STEP;

    // Keep the target inside the lower-right panel.
    if (target_.x < 680.0f) target_.x = 680.0f;
    if (target_.x > 1230.0f) target_.x = 1230.0f;
    if (target_.y < 565.0f) target_.y = 565.0f;
    if (target_.y > 825.0f) target_.y = 825.0f;

    if (Input::IsKeyDown(KEY_INPUT_SPACE)) autoTurn_ = !autoTurn_;
    if (Input::IsKeyDown(KEY_INPUT_R))
    {
        angle_ = -PI / 2.0f;
        target_ = Vec2(1000.0f, 558.0f);
        displayLength_ = 120.0f;
        autoTurn_ = false;
    }

    if (autoTurn_)
    {
        // Only the final exercise uses the previously implemented functions.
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
    unsigned int white = GetColor(244, 247, 253);
    unsigned int muted = GetColor(170, 184, 205);
    unsigned int cyan = GetColor(60, 210, 255);
    unsigned int green = GetColor(91, 230, 156);
    unsigned int yellow = GetColor(255, 212, 69);
    unsigned int orange = GetColor(255, 145, 89);

    DrawBox(0, 0, 1280, 900, GetColor(17, 24, 36), TRUE);
    DrawString(24, 16, L"2D VECTOR LAB  /  Vec2補習課題 2026", white);
    DrawString(24, 47, L"青：基準    緑：比較    黄：Vec2の計算結果", muted);
    DrawString(750, 47, L"←→：角度   ↑↓：長さ   WASD：目標   SPACE：追従   R：初期化", muted);

    Panel(20, 85, 625, 474, L"WORK 1   ベクトルの四則演算  [TODO 01～04]");
    Panel(640, 85, 1260, 474, L"WORK 2   長さ・正規化・方向角  [TODO 05,06,09,12]");
    Panel(20, 490, 625, 866, L"WORK 3   内積・外積・なす角  [TODO 07,08,10]");
    Panel(640, 490, 1260, 866, L"WORK 4   視野判定・自動旋回  [TODO 11]");

    // WORK 1: Every row calls only its own operator.
    Vec2 a(3.0f, -2.0f);
    Vec2 b(2.0f, 1.0f);
    const float rowY[4] = {176.0f, 262.0f, 348.0f, 433.0f};
    const float rowX = 222.0f;
    const float scale = 22.0f;
    for (int i = 0; i < 4; ++i)
    {
        Vec2 result;
        float y = rowY[i];
        SmallAxes(rowX, y, 58.0f);
        if (i == 0)
        {
            result = a + b;
            DrawString(38, (int)y - 34, L"01  a + b", white);
        }
        else if (i == 1)
        {
            result = a - b;
            DrawString(38, (int)y - 34, L"02  a - b", white);
        }
        else if (i == 2)
        {
            result = a * 2.0f;
            DrawString(38, (int)y - 34, L"03  a × 2", white);
        }
        else
        {
            result = a / 2.0f;
            DrawString(38, (int)y - 34, L"04  a ÷ 2", white);
        }
        VectorArrow(rowX, y, a, scale, cyan);
        if (i < 2) VectorArrow(rowX, y, b, scale, green);
        VectorArrow(rowX, y, result, scale, yellow);
        DrawFormatString(392, (int)y - 10, yellow, L"結果 (%.1f, %.1f)", result.x, result.y);
    }

    // WORK 2: Four independent results.
    Vec2 source(3.0f, 4.0f);
    float sourceLength = source.Length();
    Vec2 unit = source.Normalized();
    float sourceAngle = source.Angle();
    Vec2 fromAngle = Vec2::FromAngle(angle_);

    DrawString(657, 150, L"05  Length(3,4)", white);
    DrawFormatString(1004, 150, yellow, L"長さ = %.3f", sourceLength);
    DrawString(657, 201, L"06  Normalized(3,4)", white);
    SmallAxes(789.0f, 307.0f, 58.0f);
    VectorArrow(789.0f, 307.0f, source, 17.0f, cyan);
    SmallAxes(990.0f, 307.0f, 58.0f);
    VectorArrow(990.0f, 307.0f, unit, 85.0f, yellow);
    DrawFormatString(1057, 272, yellow, L"(%.2f, %.2f)", unit.x, unit.y);
    DrawString(697, 359, L"09  Angle(3,4)", white);
    DrawFormatString(1010, 359, yellow, L"%.1f度", sourceAngle * 180.0f / PI);
    DrawString(697, 401, L"12  FromAngle(←→)", white);
    SmallAxes(1105.0f, 420.0f, 46.0f);
    VectorArrow(1105.0f, 420.0f, fromAngle, 42.0f, yellow);
    DrawFormatString(697, 434, muted, L"指定角 %.0f度", angle_ * 180.0f / PI);

    // WORK 3: Reference arrows are independent of Dot/Cross/AngleBetween.
    Vec2 dotA(2.0f, 0.0f);
    Vec2 dotB(1.5f * std::cos(angle_), 1.5f * std::sin(angle_));
    SmallAxes(295.0f, 679.0f, 158.0f);
    VectorArrow(295.0f, 679.0f, dotA, 78.0f, cyan);
    VectorArrow(295.0f, 679.0f, dotB, 78.0f, green);
    DrawString(44, 542, L"←→で緑のベクトルを回す", muted);
    DrawFormatString(44, 787, yellow, L"07  Dot = %.3f", dotA.Dot(dotB));
    DrawFormatString(261, 787, yellow, L"08  Cross = %.3f", dotA.Cross(dotB));
    DrawFormatString(44, 826, yellow, L"10  なす角 = %.1f度", dotA.AngleBetween(dotB) * 180.0f / PI);

    // WORK 4: The final integrated demonstration; no mode switching.
    SmallAxes(origin_.x, origin_.y, 146.0f);
    Vec2 forward = Vec2::FromAngle(angle_);
    Vec2 direction = (target_ - origin_).Normalized();
    VectorArrow(origin_.x, origin_.y, forward, displayLength_, yellow);
    Arrow(origin_.x, origin_.y, target_.x, target_.y, cyan, 2);

    // Draw FOV boundaries without using the student's arithmetic operators.
    float lx = std::cos(angle_ - HALF_FOV);
    float ly = std::sin(angle_ - HALF_FOV);
    float rx = std::cos(angle_ + HALF_FOV);
    float ry = std::sin(angle_ + HALF_FOV);
    unsigned int boundary = GetColor(105, 119, 140);
    DrawLine((int)origin_.x, (int)origin_.y,
             (int)(origin_.x + lx * 174.0f), (int)(origin_.y + ly * 174.0f), boundary, 1);
    DrawLine((int)origin_.x, (int)origin_.y,
             (int)(origin_.x + rx * 174.0f), (int)(origin_.y + ry * 174.0f), boundary, 1);

    bool visible = forward.IsWithinAngle(direction, HALF_FOV);
    if (visible) DrawCircle((int)target_.x, (int)target_.y, 10, green, TRUE);
    else DrawCircle((int)target_.x, (int)target_.y, 10, orange, TRUE);

    DrawString(659, 542, L"WASDで目標を動かす / SPACEで自動旋回", muted);
    if (visible) DrawString(659, 787, L"11  視野内 = YES", green);
    else DrawString(659, 787, L"11  視野内 = NO", orange);
    if (autoTurn_) DrawString(944, 787, L"追従 = ON", green);
    else DrawString(944, 787, L"追従 = OFF", muted);
    DrawFormatString(659, 825, yellow, L"向き %.0f度 / 長さ %.0f", angle_ * 180.0f / PI, displayLength_);

    DrawString(24, 877, L"各TODOを1つ完成したら再実行して、黄色の結果や数値の変化を確認する。画面切替は不要です。", muted);
}
