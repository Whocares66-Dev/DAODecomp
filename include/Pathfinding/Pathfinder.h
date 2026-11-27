#pragma once
#include "Pathfinding/AbstractSearch.h"
#include "Pathfinding/FineSearch.h"
#include "Pathfinding/Path.h"
#include <EC/ITimer.h>

namespace Pathfinding {
class Pathfinder {
public:
    __forceinline void BeginStep(EC::ITimer* clock, float limit) { timer = clock; timeLimit = limit; unkD4 = 0.0f; }
    Pathfinder();                                                                // 0x00A4E3A0
    ~Pathfinder();                                                               // 0x00A4E120
    int ShouldCollapseTail(Path* pathSearch, Path** pathSearchHolder);           // 0x00A4BA70
    bool IsObtuseTurn(float* a, float* b, float* c);                             // 0x00A4BB00
    bool CanWalkStraight(const float* from, const float* to, char flagA, char ignoreCounter); // 0x00A4BB80
    bool CanWalkStraight(void*, void*, char, char);
    float Distance2D(float* a, float* b);                                        // 0x00A4BF00
    int IsFartherThan2D(float* a, float* b, float r);                            // 0x00A4C020
    float OctileDistance2D(float* a, float* b);                                  // 0x00A4C090
    int Collapse(Path* path, int first, int last);                               // 0x00A4C2A0
    bool IsSmoothingDone(Path* pathSearch, Path** pathSearchHolder);             // 0x00A4C4A0
    bool NeedsSmoothing(Path* state, Path** holder);            // 0x00A4C520
    int CanCornerPass(Path* state, Path** holder);              // 0x00A4C580
    int CollapseTail(Path* state, Path** holder);                                // 0x00A4C5E0
    void AppendCellPath(Path* state, Path* path, ECBase::ECDynArray<unsigned int>& cells, int cut, bool firstLeg); // 0x00A4C630
    int Smooth(Path* path, int first, int last);                                 // 0x00A4C790
    void ComputeTailLength(Path* state, Path* path);                             // 0x00A4C8A0
    void CutCorner(Path* path, int i0, int i1, int i2, float size, int* outAdded, int* outChanged); // 0x00A4C930
    int SmoothWindow(Path* state, Path** holder);                                // 0x00A4CE40
    bool TailCollapsible(Path* state, Path** holder);                            // 0x00A4CEE0
    int CutCornersInWindow(Path* state, Path* path, float size, unsigned char* outMore); // 0x00A4D030
    int CornerPass(Path* state, Path** holder);                                  // 0x00A4D110
    int RunLeg(Path* state, Path* path);                                         // 0x00A4D1F0
    int Setup(float* start, float* goal, Path* path);                            // 0x00A4D8E0
    int ReplanLongRoute(float* goalPoint, Path* pathSearch);                     // 0x00A4DDA0
    int Step(void*, void*, Path**);                                              // 0x00A4E1B0

    AbstractSearch abstractSearch;  // +0x00
    FineSearch fineSearch;          // +0x64
    int unkBC;                      // +0xBC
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

private:
    static float s_pathSmoothingSize;
};
}
