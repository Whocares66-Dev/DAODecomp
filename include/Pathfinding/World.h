#pragma once
#include <new>
#include <xmmintrin.h>
#include <math.h>

#include <map>

#include "Pathfinding/AreaGridMap.h"
#include "Pathfinding/Path.h"
#include "Pathfinding/Grid.h"
#include "Math/Vector3.h"
#include <EC/ITimer.h>
#include "Quaternion.h"
#include "Pathfinding/Pathfinder.h"
struct Location;
namespace Pathfinding
{
struct PathEnd;

class World
{
  public:
    World();
    ~World();
    static World *s_instance;
    static World *CreateInstance();
    static void DestroyInstance();
    bool AddAreaGrid(unsigned int areaId, unsigned int arg2, Gff4::StructReader reader, unsigned int arg7);
    bool RemoveAreaGrid(int a0);
    bool CanWalkStraight(void *location, void *goal, int flagA, int flagB);
    bool CanWalkStraightInArea(int areaId, float *from, float *to, int flagA, int flagB);
    int StepPath(const PathEnd &start, const PathEnd &goal, unsigned int params, Path **pathPtr, float timeLimit);
    float GetClearance(int *areaId);
    bool GetCellData(void *location, unsigned char *soundOut, int *lightSubsetOut);
    // The call in CCCreature::OnPositionChanged 0x006B5EF0 is a noalias call (the
    // other callers are not): this typed form of the same function
    __declspec(noalias) bool GetCellData(::Location *location, unsigned char *soundOut, int *lightSubsetOut);
    int GetStampRecordSize(int areaId, float radius);
    float GetCellSize(int areaId);
    void StampCreature(bool lift, float *position, float radius, unsigned char ghost, unsigned char soft, void *record);
    void StampPatch(int a1, unsigned int areaId, Math::Vector4f *position, void *facing, Grid *extra, int mode);
    void StampPlaceablePatch(int a1, int areaId, Math::Vector4f *position, void *orientation, Grid *patch, int mode);
    bool CircleClear(int areaId, const Math::Vector4f *position, float radius, unsigned char flagA, unsigned char flagB);
    bool TriangleClear(int areaId, Math::Vector4f *p0, Math::Vector4f *p1, Math::Vector4f *p2);
    float GetCellHeight(int areaId, const float *position);
    int Step(const PathEnd &start, const PathEnd &goal, unsigned int params, Path **pathPtr, float timeLimit);
    union {
        AreaGridMap *areaGrids;
        AreaGridMap *p;
    }; // +0x0
    Pathfinder pathfinder; // +0x4
    EC::ITimer *timer;     // +0xE0
};
} // namespace Pathfinding
