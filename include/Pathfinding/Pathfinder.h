#pragma once
#include "Pathfinding/Path.h"

namespace Pathfinding {
class Pathfinder {
public:
    int pad0[0x32];
    float smoothingSize;  // +0xC8

    bool CanWalkStraight(const float* from, const float* to, char flagA, char ignoreCounter);
    int Collapse(Path* path, int first, int last);  // 0x00A4C2A0
    float Distance2D(float* a, float* b);
    int IsFartherThan2D(float* a, float* b, float r);
};
}
