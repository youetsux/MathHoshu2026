#include "Vec2.h"
#include <cmath>

Vec2::Vec2() : x(0.0f), y(0.0f) {}
Vec2::Vec2(float px, float py) : x(px), y(py) {}

Vec2 Vec2::operator+(const Vec2& rhs) const
{
    // TODO 01: 成分ごとの加算
    return Vec2();
}
Vec2 Vec2::operator-(const Vec2& rhs) const
{
    // TODO 02: 成分ごとの減算
    return Vec2();
}
Vec2 Vec2::operator*(float scale) const
{
    // TODO 03: スカラー倍
    return Vec2();
}
Vec2 Vec2::operator/(float scale) const
{
    // TODO 04: 0で割る場合の対処を含む除算
    return Vec2();
}
float Vec2::Length() const
{
    // TODO 05: 三平方の定理
    return 0.0f;
}
Vec2 Vec2::Normalized() const
{
    // TODO 06: 長さで割り単位ベクトルにする（0は別処理）
    return Vec2();
}
float Vec2::Dot(const Vec2& rhs) const
{
    // TODO 07: 成分から内積を求める
    return 0.0f;
}
float Vec2::Cross(const Vec2& rhs) const
{
    // TODO 08: 2D外積（符号付き）
    return 0.0f;
}
float Vec2::Angle() const
{
    // TODO 09: atan2で方向角を求める
    return 0.0f;
}
float Vec2::AngleBetween(const Vec2& rhs) const
{
    // TODO 10: 内積とacosでなす角を求める（acosの入力を[-1,1]へ制限）
    return 0.0f;
}
bool Vec2::IsWithinAngle(const Vec2& rhs, float halfAngle) const
{
    // TODO 11: 角度は求めず cos(halfAngle) と比較
    return false;
}
Vec2 Vec2::FromAngle(float radians)
{
    // TODO 12: cos と sin で方向ベクトルを生成
    return Vec2();
}
