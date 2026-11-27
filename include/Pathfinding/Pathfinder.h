#pragma once
#include "Pathfinding/Path.h"
#include <EC/ITimer.h>

namespace Pathfinding {
class Pathfinder {
public:
    __forceinline void BeginStep(EC::ITimer* clock, float limit) { timer = clock; timeLimit = limit; unkD4 = 0.0f; }
    Pathfinder();                                                                // 0x00A4E3A0
    ~Pathfinder();                                                               // 0x00A4E120
    int ShouldCollapseTail(void* pathSearch, void* pathSearchHolder);            // 0x00A4BA70
    bool IsObtuseTurn(float* a, float* b, float* c);                             // 0x00A4BB00
    bool CanWalkStraight(const float* from, const float* to, char flagA, char ignoreCounter);  // 0x00A4BB80
    bool CanWalkStraight(void*, void*, char, char);
    float Distance2D(float* a, float* b);                                        // 0x00A4BF00
    int IsFartherThan2D(float* a, float* b, float r);                            // 0x00A4C020
    int Collapse(Path* path, int first, int last);                               // 0x00A4C2A0
    bool IsSmoothingDone(void* pathSearch, void* pathSearchHolder);              // 0x00A4C4A0
    bool NeedsSmoothing(void* self, void* data);                                 // 0x00A4C520
    int CanCornerPass(void* self, void* data);                                   // 0x00A4C580
    int CollapseTail(void* pathSearch, void* pathSearchHolder);                  // 0x00A4C5E0
    void AppendCellPath(void* state, Path* path, void* cells, int cut, bool flag);  // 0x00A4C630
    int Smooth(void* path, int first, int last);                                 // 0x00A4C790
    void ComputeTailLength(void* state, Path* path);                             // 0x00A4C8A0
    void CutCorner(Path* path, int i0, int i1, int i2, float size, int* outAdded, int* outChanged);  // 0x00A4C930
    int SmoothWindow(void* s, Path** holder);                                    // 0x00A4CE40
    bool TailCollapsible(void* s, Path** holder);                                // 0x00A4CEE0
    int CutCornersInWindow(void* state, Path* path, float size, unsigned char* outMore);  // 0x00A4D030
    int CornerPass(void* pathSearch, void* pathSearchHolder);                    // 0x00A4D110
    int Setup(float* start, float* goal, void* path);                            // 0x00A4D8E0
    int ReplanLongRoute(float* goalPoint, void* pathSearch);                     // 0x00A4DDA0
    int Step(void*, void*, Path**);                                              // 0x00A4E1B0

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
