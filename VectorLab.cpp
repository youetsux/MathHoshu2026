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
    const float TURN_STEP = PI / 180.0f; // 1 degree per frame
    const float HALF_FOV = PI / 6.0f;    // 30 degrees
    const float EPS = 0.0001f;
}

VectorLab::VectorLab()
    : origin_(WIDTH * 0.5f, HEIGHT * 0.5f),
      target_(760.0f, 210.0f), angle_(-PI / 2.0f),
      displayLength_(130.0f), autoTurn_(false)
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
    // This portion is provided. Keyboard input must use Input.h.
    Input::KeyStateUpdate();

    if (CheckHitKey(KEY_INPUT_A)) target_.x -= MOVE_STEP;
    if (CheckHitKey(KEY_INPUT_D)) target_.x += MOVE_STEP;
    if (CheckHitKey(KEY_INPUT_W)) target_.y -= MOVE_STEP;
    if (CheckHitKey(KEY_INPUT_S)) target_.y += MOVE_STEP;
    if (CheckHitKey(KEY_INPUT_UP)) displayLength_ += 1.0f;
    if (CheckHitKey(KEY_INPUT_DOWN)) displayLength_ -= 1.0f;
    if (displayLength_ < 20.0f) displayLength_ = 20.0f;
    if (displayLength_ > 220.0f) displayLength_ = 220.0f;
    if (Input::IsKeyDown(KEY_INPUT_SPACE)) autoTurn_ = !autoTurn_;
    if (Input::IsKeyDown(KEY_INPUT_R))
    {
        angle_ = -PI / 2.0f;
        target_ = Vec2(760.0f, 210.0f);
        displayLength_ = 130.0f;
        autoTurn_ = false;
    }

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
            float limit = std::cos(TURN_STEP);
            if (dp < limit)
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
    DrawLine((int)start.x, (int)start.y, (int)end.x, (int)end.y, color, thickness);
    Vec2 d(end.x - start.x, end.y - start.y);
    d = d.Normalized();
    if (d.Length() == 0.0f) return;
    Vec2 side(-d.y, d.x);
    Vec2 base(end.x - d.x * 12.0f, end.y - d.y * 12.0f);
    Vec2 left = base + side * 7.0f;
    Vec2 right = base - side * 7.0f;
    DrawLine((int)end.x, (int)end.y, (int)left.x, (int)left.y, color, thickness);
    DrawLine((int)end.x, (int)end.y, (int)right.x, (int)right.y, color, thickness);
}
void VectorLab::Draw()
{
    unsigned int axis = GetColor(75, 75, 85);
    unsigned int white = GetColor(240, 240, 240);
    unsigned int yellow = GetColor(250, 215, 60);
    unsigned int cyan = GetColor(60, 210, 255);
    unsigned int green = GetColor(80, 240, 100);
    unsigned int orange = GetColor(255, 120, 75);

    // Axis and unit circle. 0 degrees faces right; +angle clockwise on screen.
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
    bool seen = false;
    seen = forward.IsWithinAngle(dir, HALF_FOV);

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
    float angleToTarget = 0.0f;
    if (dir.Length() > 0.0f) angleToTarget = dir.Angle();
    DrawString(16, 16, L"VECTOR LAB / HOSHU 2026", white);
    DrawString(16, 40, L"A D W S : move target / LEFT RIGHT : rotate / UP DOWN : length", white);
    DrawString(16, 64, L"SPACE : auto-turn ON/OFF / R : reset / ESC : exit", white);
    DrawFormatString(16, 100, white, L"Facing angle: %6.1f deg   Arrow length: %6.1f", angle_ * 180.0f / PI, displayLength_);
    DrawFormatString(16, 124, white, L"Forward  (%6.3f, %6.3f)  Target dir (%6.3f, %6.3f)", forward.x, forward.y, dir.x, dir.y);
    DrawFormatString(16, 148, white, L"Dot: %7.4f   Cross: %7.4f   Target angle: %6.1f deg", dp, cp, angleToTarget * 180.0f / PI);
    DrawFormatString(16, 172, white, L"In FOV +/-30 deg: %s     AutoTurn: %s", seen ? L"YES" : L"NO", autoTurn_ ? L"ON" : L"OFF");
    DrawString(16, HEIGHT - 48, L"YELLOW = angle vector", yellow);
    DrawString(360, HEIGHT - 48, L"CYAN = to-target vector", cyan);
}
