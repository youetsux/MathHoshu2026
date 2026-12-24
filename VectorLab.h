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
};