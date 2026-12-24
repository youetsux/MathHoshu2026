#include "VectorLab.h"
#include "Input.h"
#include <DxLib.h>
#include <cmath>

namespace
{
    const int WIDTH = 1024;
    const int HEIGHT = 768;
    const float PI = 3.14159265358979323846f;
    const float MOVE_STEP = 3.0f;
    const float TURN_STEP = PI / 180.0f;
    const float HALF_FOV = PI / 6.0f;
    const float EPS = 0.0001f;

    // Draw without depending on any student TODO in Vec2.
    void SimpleArrow(float x1, float y1, float x2, float y2, unsigned int color)
    {
        DrawLine((int)x1, (int)y1, (int)x2, (int)y2, color, 3);
        float dx = x2 - x1;
        float dy = y2 - y1;
        float len = std::sqrt(dx * dx + dy * dy);
        if (len < EPS) return;
        dx /= len;
        dy /= len;
        float bx = x2 - dx * 12.0f;
        float by = y2 - dy * 12.0f;
        DrawLine((int)x2, (int)y2, (int)(bx - dy * 7.0f), (int)(by + dx * 7.0f), color, 3);
        DrawLine((int)x2, (int)y2, (int)(bx + dy * 7.0f), (int)(by - dx * 7.0f), color, 3);
    }
    void VectorArrow(float ox, float oy, const Vec2& v, float scale, unsigned int color)
    {
        SimpleArrow(ox, oy, ox + v.x * scale, oy + v.y * scale, color);
    }
}

VectorLab::VectorLab()
    : origin_(WIDTH * 0.5f, HEIGHT * 0.5f),
      target_(760.0f, 210.0f), angle_(-PI / 2.0f),
      displayLength_(130.0f), autoTurn_(false), workMode_(1)
{
}

Vec2 VectorLab::Forward()
{
    return Vec2::FromAngle(angle_);
}

Vec2 VectorLab::ToTarget()
{
    return (target_ - origin_).Normalized();
}

void VectorLab::Update()
{
    Input::KeyStateUpdate();
    if (Input::IsKeyDown(KEY_INPUT_1)) workMode_ = 1;
    if (Input::IsKeyDown(KEY_INPUT_2)) workMode_ = 2;
    if (Input::IsKeyDown(KEY_INPUT_3)) workMode_ = 3;
    if (Input::IsKeyDown(KEY_INPUT_4)) workMode_ = 4;

    if (Input::IsKeyDown(KEY_INPUT_R))
    {
        angle_ = -PI / 2.0f;
        target_ = Vec2(760.0f, 210.0f);
        displayLength_ = 130.0f;
        autoTurn_ = false;
    }
    if (CheckHitKey(KEY_INPUT_UP)) displayLength_ += 1.0f;
    if (CheckHitKey(KEY_INPUT_DOWN)) displayLength_ -= 1.0f;
    if (displayLength_ < 20.0f) displayLength_ = 20.0f;
    if (displayLength_ > 220.0f) displayLength_ = 220.0f;

    if (workMode_ != 4)
    {
        if (CheckHitKey(KEY_INPUT_LEFT)) angle_ -= TURN_STEP;
        if (CheckHitKey(KEY_INPUT_RIGHT)) angle_ += TURN_STEP;
        return;
    }

    if (CheckHitKey(KEY_INPUT_A)) target_.x -= MOVE_STEP;
    if (CheckHitKey(KEY_INPUT_D)) target_.x += MOVE_STEP;
    if (CheckHitKey(KEY_INPUT_W)) target_.y -= MOVE_STEP;
    if (CheckHitKey(KEY_INPUT_S)) target_.y += MOVE_STEP;
    if (Input::IsKeyDown(KEY_INPUT_SPACE)) autoTurn_ = !autoTurn_;

    if (!autoTurn_)
    {
        if (CheckHitKey(KEY_INPUT_LEFT)) angle_ -= TURN_STEP;
        if (CheckHitKey(KEY_INPUT_RIGHT)) angle_ += TURN_STEP;
    }
    else
    {
        Vec2 dir = ToTarget();
        if (dir.Length() > 0.0f)
        {
            float dp = Forward().Dot(dir);
            float cp = Forward().Cross(dir);
            if (dp < std::cos(TURN_STEP))
            {
                if (cp > EPS) angle_ += TURN_STEP;
                else if (cp < -EPS) angle_ -= TURN_STEP;
                else if (dp < 0.0f) angle_ += TURN_STEP;
            }
        }
    }
}

void VectorLab::DrawArrow(const Vec2& start, const Vec2& end, unsigned int color, int thickness)
{
    // Independent of Vec2::Normalized(), operator+/-/*, and Length().
    DrawLine((int)start.x, (int)start.y, (int)end.x, (int)end.y, color, thickness);
    float dx = end.x - start.x;
    float dy = end.y - start.y;
    float len = std::sqrt(dx * dx + dy * dy);
    if (len < EPS) return;
    dx /= len;
    dy /= len;
    float bx = end.x - dx * 12.0f;
    float by = end.y - dy * 12.0f;
    DrawLine((int)end.x, (int)end.y, (int)(bx - dy * 7.0f), (int)(by + dx * 7.0f), color, thickness);
    DrawLine((int)end.x, (int)end.y, (int)(bx + dy * 7.0f), (int)(by - dx * 7.0f), color, thickness);
}

void VectorLab::Draw()
{
    unsigned int axis = GetColor(75, 75, 85);
    unsigned int white = GetColor(240, 240, 240);
    unsigned int yellow = GetColor(250, 215, 60);
    unsigned int cyan = GetColor(60, 210, 255);
    unsigned int green = GetColor(80, 240, 100);
    unsigned int orange = GetColor(255, 120, 75);

    DrawString(16, 16, L"VECTOR LAB / HOSHU 2026", white);
    DrawString(16, 40, L"1:WORK1  2:WORK2  3:WORK3  4:WORK4  /  R:RESET  ESC:EXIT", white);

    if (workMode_ == 1)
    {
        // Each row calls only the operator being tested.
        // The blue/green reference arrows are drawn without Vec2 operations.
        const Vec2 a(3.0f, -2.0f);
        const Vec2 b(2.0f, 1.0f);
        const float scale = 32.0f;
        const float ox = 210.0f;
        for (int i = 0; i < 4; ++i)
        {
            float y = 160.0f + i * 145.0f;
            DrawLine(65, (int)y, 600, (int)y, axis);
            DrawLine((int)ox, (int)(y - 90), (int)ox, (int)(y + 90), axis);
            Vec2 result;
            if (i == 0)
            {
                result = a + b;
                DrawString(16, (int)y - 105, L"TODO 01: a + b  /  a=(3,-2), b=(2,1)", white);
                VectorArrow(ox, y, a, scale, cyan);
                VectorArrow(ox, y, b, scale, green);
            }
            else if (i == 1)
            {
                result = a - b;
                DrawString(16, (int)y - 105, L"TODO 02: a - b  /  a=(3,-2), b=(2,1)", white);
                VectorArrow(ox, y, a, scale, cyan);
                VectorArrow(ox, y, b, scale, green);
            }
            else if (i == 2)
            {
                result = a * 2.0f;
                DrawString(16, (int)y - 105, L"TODO 03: a * 2  /  a=(3,-2)", white);
                VectorArrow(ox, y, a, scale, cyan);
            }
            else
            {
                result = a / 2.0f;
                DrawString(16, (int)y - 105, L"TODO 04: a / 2  /  a=(3,-2)", white);
                VectorArrow(ox, y, a, scale, cyan);
            }
            VectorArrow(ox, y, result, scale, yellow);
            DrawFormatString(650, (int)y - 20, white, L"RESULT (%.1f, %.1f)", result.x, result.y);
        }
        DrawString(650, 105, cyan == 0 ? L"" : L"BLUE: a   GREEN: b", cyan);
        DrawString(650, 128, L"YELLOW: calculated result", yellow);
        DrawString(650, 680, L"Implement one operator, then run again.", white);
        return;
    }

    if (workMode_ == 2)
    {
        Vec2 test(3.0f, 4.0f);
        float len = test.Length();
        Vec2 unit = test.Normalized();
        float vectorAngle = test.Angle();
        Vec2 forward = Vec2::FromAngle(angle_);
        DrawString(16, 81, L"WORK 2: Length / Normalized / Angle / FromAngle", white);
        DrawString(16, 107, L"LEFT RIGHT: change angle  /  UP DOWN: change arrow length", white);

        DrawString(16, 160, L"TODO 05: Length of (3,4) should be 5", white);
        DrawFormatString(16, 188, yellow, L"Length = %.4f", len);

        DrawString(16, 250, L"TODO 06: Normalized (3,4) should be (0.6,0.8)", white);
        VectorArrow(250, 345, test, 22.0f, cyan);
        VectorArrow(250, 345, unit, 110.0f, yellow);
        DrawFormatString(420, 345, white, L"unit = (%.3f, %.3f)", unit.x, unit.y);

        DrawString(16, 450, L"TODO 09: atan2(4,3) / TODO 12: FromAngle", white);
        DrawFormatString(16, 480, white, L"Angle(3,4)=%.2f deg", vectorAngle * 180.0f / PI);
        DrawLine(520, 610, 930, 610, axis);
        DrawLine(725, 440, 725, 738, axis);
        VectorArrow(725, 610, forward, displayLength_, yellow);
        DrawFormatString(530, 520, white, L"Facing %.1f deg  length %.0f", angle_ * 180.0f / PI, displayLength_);
        DrawFormatString(530, 546, white, L"FromAngle=(%.3f, %.3f)", forward.x, forward.y);
        return;
    }

    if (workMode_ == 3)
    {
        Vec2 a(3.0f, 0.0f);
        Vec2 b(2.0f * std::cos(angle_), 2.0f * std::sin(angle_));
        float dp = a.Dot(b);
        float cp = a.Cross(b);
        float between = a.AngleBetween(b);
        DrawString(16, 81, L"WORK 3: Dot / Cross / AngleBetween", white);
        DrawString(16, 107, L"LEFT RIGHT: rotate green reference vector", white);
        DrawLine(90, 430, 900, 430, axis);
        DrawLine(470, 180, 470, 685, axis);
        VectorArrow(470, 430, a, 90.0f, cyan);
        VectorArrow(470, 430, b, 90.0f, green);
        DrawFormatString(16, 650, yellow, L"TODO 07 Dot = %.4f  /  TODO 08 Cross = %.4f", dp, cp);
        DrawFormatString(16, 680, yellow, L"TODO 10 AngleBetween = %.2f deg", between * 180.0f / PI);
        DrawString(16, 710, L"Compare the signs and angle as the green arrow moves.", white);
        return;
    }

    // WORK 4: all earlier functions are expected to be implemented.
    DrawLine(80, (int)origin_.y, WIDTH - 80, (int)origin_.y, axis);
    DrawLine((int)origin_.x, 76, (int)origin_.x, HEIGHT - 90, axis);
    DrawCircle((int)origin_.x, (int)origin_.y, 100, axis, FALSE);

    Vec2 forward = Forward();
    Vec2 dir = ToTarget();
    Vec2 tip = origin_ + forward * displayLength_;
    DrawArrow(origin_, tip, yellow, 3);
    DrawArrow(origin_, target_, cyan, 2);
    DrawCircle((int)origin_.x, (int)origin_.y, 12, white, TRUE);

    float dp = forward.Dot(dir);
    float cp = forward.Cross(dir);
    bool seen = forward.IsWithinAngle(dir, HALF_FOV);
    DrawCircle((int)target_.x, (int)target_.y, 12, seen ? green : orange, TRUE);
    if (dir.Length() > 0.0f)
    {
        Vec2 left = Vec2::FromAngle(angle_ - HALF_FOV);
        Vec2 right = Vec2::FromAngle(angle_ + HALF_FOV);
        DrawLine((int)origin_.x, (int)origin_.y,
                 (int)(origin_.x + left.x * 300), (int)(origin_.y + left.y * 300), axis);
        DrawLine((int)origin_.x, (int)origin_.y,
                 (int)(origin_.x + right.x * 300), (int)(origin_.y + right.y * 300), axis);
    }
    DrawString(16, 81, L"WORK 4: FOV (cos comparison) / WASD: target / SPACE: auto-turn", white);
    DrawFormatString(16, 110, white, L"Facing: %.1f deg  /  Arrow length: %.0f", angle_ * 180.0f / PI, displayLength_);
    DrawFormatString(16, 139, white, L"Dot: %.4f  Cross: %.4f", dp, cp);
    DrawFormatString(16, 168, white, L"In FOV +/-30 deg: %s  /  AutoTurn: %s", seen ? L"YES" : L"NO", autoTurn_ ? L"ON" : L"OFF");
    DrawString(16, HEIGHT - 48, L"YELLOW: facing  /  CYAN: target direction  /  GREEN: visible", white);
}
