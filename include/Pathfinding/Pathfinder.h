#pragma once
#include "Pathfinding/AbstractSearch.h"
#include "Pathfinding/FineSearch.h"
#include "Pathfinding/Path.h"
#include <EC/ITimer.h>

namespace Pathfinding
{
class AreaGridEntry;
}
namespace Pathfinding
{
class Pathfinder
{
  public:
    inline void BeginStep(EC::ITimer *clock, float limit)
    {
        timer = clock;
        timeLimit = limit;
        unkD4 = 0.0f;
    }
    Pathfinder();  // 0x00A4E3A0
    ~Pathfinder(); // 0x00A4E120
    int ShouldCollapseTail(Path *pathSearch,
                           Path **pathSearchHolder);                        // 0x00A4BA70
    bool IsObtuseTurn(int x1, int y1, int x2, int y2, int x3, int y3);      // 0x00A4BAA0
    bool IsGentleTurn(int x1, int y1, int x2, int y2, int x3, int y3);      // 0x00A4C140
    int IsObtuseTurn(const Vector3 *a, const Vector3 *b, const Vector3 *c); // 0x00A4BB00
    bool CanWalkStraight(const Math::Vector4f &from, const Math::Vector4f &to, char flagA,
                         char ignoreCounter);                         // 0x00A4BB80
    float Distance2D(const Vector3 *a, const Vector3 *b);             // 0x00A4BF00
    int IsFartherThan2D(const Vector3 *a, const Vector3 *b, float r); // 0x00A4C020
    float OctileDistance2D(const Vector3 *a, const Vector3 *b);       // 0x00A4C090
    int Collapse(Path *path, int first, int last);                    // 0x00A4C2A0
    bool IsSmoothingDone(Path *pathSearch, Path **pathSearchHolder);  // 0x00A4C4A0
    bool NeedsSmoothing(Path *state, Path **holder);                  // 0x00A4C520
    int CanCornerPass(Path *state, Path **holder);                    // 0x00A4C580
    int CollapseTail(Path *state, Path **holder);                     // 0x00A4C5E0
    void AppendCellPath(Path *state, Path *path, std::vector<unsigned int> &cells, int cut,
                        bool firstLeg);              // 0x00A4C630
    int Smooth(Path *path, int first, int last);     // 0x00A4C790
    void ComputeTailLength(Path *state, Path *path); // 0x00A4C8A0
    void CutCorner(Path *path, int i0, int i1, int i2, float size, int *outAdded,
                   int *outChanged);                  // 0x00A4C930
    int SmoothWindow(Path *state, Path **holder);     // 0x00A4CE40
    bool TailCollapsible(Path *state, Path **holder); // 0x00A4CEE0
    int CutCornersInWindow(Path *state, Path *path, float size,
                           unsigned char *outMore);                                                       // 0x00A4D030
    int CornerPass(Path *state, Path **holder);                                                           // 0x00A4D110
    int RunLeg(Path *state, Path *path);                                                                  // 0x00A4D1F0
    int Setup(const Math::VectorXYZ4f &startPosition, const Math::VectorXYZ4f &goalPosition, Path *path); // 0x00A4D8E0
    int ReplanLongRoute(const Math::VectorXYZ4f &goal, Path *pathSearch);                                 // 0x00A4DDA0
    int Step(const Math::VectorXYZ4f &start, const Math::VectorXYZ4f &goal, Path **holder);               // 0x00A4E1B0

    AbstractSearch abstractSearch; // +0x00
    FineSearch fineSearch;         // +0x64
    int unkBC;                     // +0xBC
    char ghostMover;               // +0xC0
    float moverSize;               // +0xC4
    float smoothingSize;           // +0xC8
    EC::ITimer *timer;             // +0xCC
    float timeLimit;               // +0xD0
    float unkD4;                   // +0xD4
    AreaGridEntry *areaGrid;       // +0xD8

  private:
    static const float s_pathSmoothingSize;
};
} // namespace Pathfinding
