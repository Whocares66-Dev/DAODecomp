#pragma once
#include "Pathfinding/Path.h"
#include <EC/ITimer.h>

namespace Pathfinding {
class Pathfinder {
public:
    __forceinline void BeginStep(EC::ITimer* clock, float limit) { timer = clock; timeLimit = limit; unkD4 = 0.0f; }
    Pathfinder();
    ~Pathfinder();
    int Step(void*, void*, Path**);
    bool CanWalkStraight(const float* from, const float* to, char flagA, char ignoreCounter);
    bool CanWalkStraight(void*, void*, char, char);
    int Collapse(Path* path, int first, int last);  // 0x00A4C2A0
    float Distance2D(float* a, float* b);
    int IsFartherThan2D(float* a, float* b, float r);

    char pad0[0xC0];
    char flag0C0;               // +0xC0
    char padC1[3];
    float moverSize;            // +0xC4
    union {
        float smoothingSize;    // +0xC8
        int unkC8;
    };
    EC::ITimer* timer;          // +0xCC
    float timeLimit;            // +0xD0
    float unkD4;                // +0xD4
    void* areaGrid;             // +0xD8
};
}
