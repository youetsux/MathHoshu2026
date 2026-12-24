#pragma once
#include "Vec2.h"

class VectorLab
{
public:
    VectorLab();
    void Update();
    void Draw();

private:
    Vec2 origin_;
    Vec2 target_;
    float angle_;
    float displayLength_;
    bool autoTurn_;
    int workMode_;

    Vec2 Forward();
    Vec2 ToTarget();
    void DrawArrow(const Vec2& start, const Vec2& end, unsigned int color, int thickness);
};
