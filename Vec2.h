#pragma once

struct Vec2
{
    // TODO 00: x, y の float メンバを宣言する。
    // 教員用には定義済み。


    Vec2();
    Vec2(float px, float py);
    Vec2 operator+(const Vec2& rhs) const;    // TODO 01
    Vec2 operator-(const Vec2& rhs) const;    // TODO 02
    Vec2 operator*(float scale) const;       // TODO 03
    Vec2 operator/(float scale) const;       // TODO 04
    float Length() const;                    // TODO 05
    Vec2 Normalized() const;                 // TODO 06
    float Dot(const Vec2& rhs) const;        // TODO 07
    float Cross(const Vec2& rhs) const;      // TODO 08（2D外積のZ成分）
    float Angle() const;                     // TODO 09：atan2(y,x) [rad]
    float AngleBetween(const Vec2& rhs) const; // TODO 10：acos(dot/(|A||B|)) [rad]
    bool IsWithinAngle(const Vec2& rhs, float halfAngle) const; // TODO 11：cos比較
    static Vec2 FromAngle(float radians);    // TODO 12：角度から単位ベクトル
};
